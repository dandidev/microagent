#!/usr/bin/env python3
"""Measure the production agent, keeping syscall traces separate from CPU runs."""
import argparse
from collections import Counter
import concurrent.futures
from contextlib import contextmanager, ExitStack
import itertools
import json
import os
from pathlib import Path
import re
import selectors
import socket
import statistics
import subprocess
import tempfile
import threading
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent


def request(stream, path=b"/api/v1/import/prometheus"):
    assert stream.readline() == b"POST " + path + b" HTTP/1.1\r\n"
    headers = {}
    for line in iter(stream.readline, b"\r\n"):
        assert line
        key, value = line.split(b":", 1)
        headers[key.lower()] = value.strip()
    size = int(headers[b"content-length"])
    data = stream.read(size)
    assert len(data) == size and data.startswith(b"microagent_") and data.endswith(b"\n")
    return data


OK = b"HTTP/1.1 204 No Content\r\n\r\n"

FAMILIES = (b"microagent_vm_rss_bytes{", b"microagent_minor_page_faults_total{",
            b"microagent_io_rchar_bytes_total{", b"microagent_fd_open{")
MODES = tuple(itertools.product(("stdout", "http-push"), ("self", "external")))
WINDOW_CYCLES = {100: 20, 1000: 5, 10000: 3}
ENV = {key: value for key, value in os.environ.items() if not key.startswith("MICROAGENT_")}
ENV["LC_ALL"] = "C"


class StdoutSamples:
    def __init__(self, stream, timeout):
        self.stream = stream
        self.timeout = timeout
        self.pending = b""

    def read(self):
        with selectors.DefaultSelector() as selector:
            selector.register(self.stream, selectors.EVENT_READ)
            deadline = time.monotonic() + self.timeout
            while True:
                offset = self.pending.find(b"\nmicroagent_fd_open{")
                end = self.pending.find(b"\n", offset + 1) if offset >= 0 else -1
                if end >= 0:
                    sample, self.pending = self.pending[:end + 1], self.pending[end + 1:]
                    return sample
                if not selector.select(max(0, deadline - time.monotonic())):
                    raise TimeoutError("waiting for a complete STDOUT sample")
                block = os.read(self.stream.fileno(), 65536)
                if not block:
                    raise EOFError("STDOUT closed")
                self.pending += block


def samples_read(payload, expected_pid):
    assert all(family in payload for family in FAMILIES), payload
    assert f'pid="{expected_pid}"'.encode() in payload, payload


def runtime_ns(pid):
    return int(Path(f"/proc/{pid}/schedstat").read_text().split()[0])


def memory_kib(pid):
    base = Path(f"/proc/{pid}")
    status = {line.split(":")[0]: line.split()[1] for line in (base / "status").read_text().splitlines()
              if line.startswith(("VmRSS:", "VmHWM:"))}
    rss = next(line for line in (base / "smaps_rollup").read_text().splitlines() if line.startswith("Rss:"))
    return {"rss_kib": int(rss.split()[1]), "status_rss_kib": int(status["VmRSS"]),
            "peak_rss_kib": int(status["VmHWM"])}


def stop(proc):
    if proc.poll() is None:
        proc.terminate()
        try:
            proc.wait(timeout=3)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait(timeout=3)
            raise


def tracee(proc, binary):
    children = Path(f"/proc/{proc.pid}/task/{proc.pid}/children")
    deadline = time.monotonic() + 3
    while time.monotonic() < deadline and proc.poll() is None:
        for value in children.read_text().split():
            executable = Path(f"/proc/{value}/exe")
            try:
                if executable.readlink() == binary:
                    return int(value)
            except FileNotFoundError:
                continue
        time.sleep(0.002)
    raise RuntimeError("could not identify the MicroAgent tracee")


@contextmanager
def session(binary, output, target, interval, cpu=None, trace=None):
    timeout = max(4, interval / 1000 + 4)
    with ExitStack() as stack:
        logs = stack.enter_context(tempfile.TemporaryFile())
        cmd = [str(binary), "--output", output, "--interval", str(interval)]
        if target is not None:
            cmd += ["--pid", str(target)]
        if output == "http-push":
            listener = stack.enter_context(socket.socket())
            listener.bind(("127.0.0.1", 0))
            listener.listen()
            listener.settimeout(timeout)
            cmd += ["--target-port", str(listener.getsockname()[1])]
        if cpu is not None:
            cmd = ["taskset", "-c", str(cpu), *cmd]
        if trace is not None:
            cmd = ["strace", "-qq", "-s", "64", "-o", str(trace), *cmd]

        started = time.monotonic_ns()
        proc = subprocess.Popen(cmd, cwd=ROOT, env=ENV, stdin=subprocess.DEVNULL,
                                stdout=subprocess.PIPE if output == "stdout" else subprocess.DEVNULL,
                                stderr=logs)
        pid = proc.pid
        try:
            if trace is not None:
                pid = tracee(proc, binary)
            if output == "http-push":
                peer = stack.enter_context(listener.accept()[0])
                peer.settimeout(timeout)
                stream = stack.enter_context(peer.makefile("rb"))

                def read():
                    data = request(stream)
                    received = time.monotonic_ns()
                    peer.sendall(OK)
                    replied = time.monotonic_ns()
                    return data, replied, replied - received
            else:
                reader = StdoutSamples(proc.stdout, timeout)

                def read():
                    return reader.read(), time.monotonic_ns(), None

            yield proc, pid, started, read
            # A local response may have been queued just before the consumer
            # returned. Let MicroAgent finish its response path before signalling.
            time.sleep(0.005)
            if trace is None:
                stop(proc)
            else:
                os.kill(pid, 15)
                proc.wait(timeout=4)
            assert proc.returncode == 0, proc.returncode
            logs.seek(0)
            messages = logs.read().decode(errors="replace")
            assert "Metrics transmission active" in messages, messages
            assert not re.search(r"\[(WARN|ERROR)\]", messages), messages
        finally:
            if proc.poll() is None:
                if trace is not None and pid != proc.pid:
                    try:
                        os.kill(pid, 9)
                    except ProcessLookupError:
                        pass
                stop(proc)
            if proc.stdout is not None:
                proc.stdout.close()


def startup(binary, output, target, interval):
    with session(binary, output, target, interval) as (_proc, pid, started, read):
        payload, timestamp, _reply = read()
        samples_read(payload, target or pid)
    return {"startup_ms": (timestamp - started) / 1e6}


def steady(binary, output, target, interval, cpu, cycles):
    with session(binary, output, target, interval, cpu) as (_proc, pid, _started, read):
        payload, warmup, _ = read()
        samples_read(payload, target or pid)
        # Observe CPU after sending/receiving the payload and entering the wait.
        time.sleep(0.003)
        start_ns = time.monotonic_ns()
        start_cpu = runtime_ns(pid)
        timestamps = [warmup]
        replies = []
        sizes = []
        for _ in range(cycles):
            payload, timestamp, reply = read()
            samples_read(payload, target or pid)
            timestamps.append(timestamp)
            sizes.append(len(payload))
            if reply is not None:
                replies.append(reply / 1000)
        time.sleep(0.003)
        end_cpu = runtime_ns(pid)
        end_ns = time.monotonic_ns()
        memory = memory_kib(pid)
    elapsed = (end_ns - start_ns) / 1e9
    cpu_time = end_cpu - start_cpu
    assert cpu_time > 0 and elapsed > 0
    return {"cycles": cycles, "duration_sec": elapsed, "cpu_time_ns": cpu_time,
            "cpu_avg_pct_one_core": cpu_time / (end_ns - start_ns) * 100,
            "cpu_us_per_cycle": cpu_time / cycles / 1000,
            "sample_gaps_ms": [(b - a) / 1e6 for a, b in zip(timestamps, timestamps[1:])],
            "payload_bytes": sizes, "backend_reply_us": replies, **memory}


def trace_cycles(binary, output, target, interval, cpu, cycles, path):
    with session(binary, output, target, interval, cpu, path) as (_proc, pid, _started, read):
        for _ in range(cycles + 1):
            payload, _timestamp, _reply = read()
            samples_read(payload, target or pid)
    lines = path.read_text().splitlines()
    marker = ('write(1, "microagent_' if output == "stdout"
              else 'recvfrom(')
    boundaries = [index for index, line in enumerate(lines) if line.startswith(marker)]
    assert len(boundaries) == cycles + 1, (path, boundaries)
    intervals = []
    for left, right in zip(boundaries, boundaries[1:]):
        names = Counter(match[1] for line in lines[left + 1:right + 1]
                        if (match := re.match(r"^(\w+)\(", line)))
        assert names["pselect6"] == 1, (path, names)
        intervals.append(dict(names))
    return {"cycles": cycles, "syscalls_per_cycle": [sum(row.values()) for row in intervals],
            "syscall_counts": intervals, "trace_file": path.name}


def summarize(values):
    return {"median": statistics.median(values), "min": min(values), "max": max(values),
            "stdev": statistics.stdev(values) if len(values) > 1 else 0}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--binary", type=Path, default=ROOT / "microagent")
    parser.add_argument("--results", type=Path, required=True)
    parser.add_argument("--harness-cpu", type=int, default=3)
    parser.add_argument("--agent-cpus", type=int, nargs="+", default=[0, 1, 2])
    parser.add_argument("--repeats", type=int, default=3)
    parser.add_argument("--startup-repeats", type=int, default=9)
    parser.add_argument("--trace-repeats", type=int, default=3)
    parser.add_argument("--trace-cycles", type=int, default=2)
    parser.add_argument("--quick", action="store_true", help="Run a single 100 ms smoke trial per case.")
    args = parser.parse_args()
    args.binary = args.binary.resolve()
    args.results.mkdir(parents=True, exist_ok=True)
    intervals = (100,) if args.quick else (100, 1000, 10000)
    cases = [(output, target, interval) for interval in intervals for output, target in MODES]
    repeats = 1 if args.quick else args.repeats
    startup_repeats = 1 if args.quick else args.startup_repeats
    trace_repeats = 1 if args.quick else args.trace_repeats
    os.sched_setaffinity(0, {args.harness_cpu})

    with subprocess.Popen(["sleep", "infinity"], stdin=subprocess.DEVNULL,
                          stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL) as stable:
        try:
            time.sleep(0.04)
            rows = []
            for output, target, interval in cases:
                pid = stable.pid if target == "external" else None
                for index in range(startup_repeats):
                    rows.append({"kind": "startup", "output": output, "target": target,
                                 "interval_ms": interval, "repeat": index + 1,
                                 **startup(args.binary, output, pid, interval)})
            lock = threading.Lock()
            with (args.results / "raw.jsonl").open("w") as raw:
                for row in rows:
                    print(json.dumps(row), file=raw)
                raw.flush()

                def worker(cpu, jobs, kind):
                    for case, index in jobs:
                        output, target, interval = case
                        pid = stable.pid if target == "external" else None
                        if kind == "steady":
                            data = steady(args.binary, output, pid, interval, cpu,
                                          2 if args.quick else WINDOW_CYCLES[interval])
                        else:
                            path = args.results / f"strace-{output}-{target}-{interval}-r{index}.log"
                            data = trace_cycles(args.binary, output, pid, interval, cpu,
                                                args.trace_cycles, path)
                        row = {"kind": kind, "output": output, "target": target,
                               "interval_ms": interval, "repeat": index, "agent_cpu": cpu, **data}
                        with lock:
                            rows.append(row)
                            print(json.dumps(row), file=raw, flush=True)
                            if kind == "trace" or index == repeats:
                                print(kind, *case, f"repeat={index}", flush=True)

                with concurrent.futures.ThreadPoolExecutor(max_workers=len(args.agent_cpus)) as executor:
                    for kind, count in (("steady", repeats), ("trace", trace_repeats)):
                        jobs = [(case, index + 1) for interval in reversed(intervals)
                                for index in range(count) for case in cases if case[2] == interval]
                        futures = [executor.submit(worker, cpu, jobs[offset::len(args.agent_cpus)], kind)
                                   for offset, cpu in enumerate(args.agent_cpus)]
                        for future in futures:
                            future.result()

            results = []
            for output, target, interval in cases:
                match = [row for row in rows if (row["output"], row["target"], row["interval_ms"])
                         == (output, target, interval)]
                record = {"output": output, "target": target, "interval_ms": interval}
                for key in ("startup_ms", "cpu_avg_pct_one_core", "cpu_us_per_cycle", "rss_kib",
                            "status_rss_kib", "peak_rss_kib", "duration_sec"):
                    record[key] = summarize([row[key] for row in match if key in row])
                record["syscalls_per_cycle"] = summarize(
                    [value for row in match for value in row.get("syscalls_per_cycle", [])])
                replies = [reply for row in match for reply in row.get("backend_reply_us", [])]
                if replies:
                    record["backend_reply_us"] = summarize(replies)
                results.append(record)
            (args.results / "summary.json").write_text(json.dumps(results, indent=2) + "\n")
        finally:
            stop(stable)


if __name__ == "__main__":
    main()
