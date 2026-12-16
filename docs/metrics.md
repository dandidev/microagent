# Metric reference

With all four collectors enabled, MicroAgent can emit the following 33 metrics for one process. Availability depends on kernel support, permissions, and the fields present in procfs. Missing or invalid values can be omitted. `PID` in the source paths is the sampled process ID.

The **semantic type** describes how to interpret the sample. A gauge is a current value. A counter is a cumulative process quantity as classified by MicroAgent. Use the same process identity when comparing counter samples. In particular, cancelled writes are the kernel's accounting value and should be interpreted alongside write bytes. The Prometheus encoder emits sample lines without `# HELP` or `# TYPE` records. The types below describe semantics rather than emitted metadata.

See [process visibility and permissions](usage.md#process-visibility-and-permissions)
for permission requirements and partial metric collection.

## STATUS — 20 metrics

Source: `/proc/PID/status`. Memory fields reported as `kB` by procfs are multiplied by 1024 and exported as bytes.

| Exported metric | Source field | Unit | Type | Meaning |
| --- | --- | --- | --- | --- |
| `microagent_fd_size` | `FDSize` | slots | Gauge | Allocated slots in the process descriptor table. |
| `microagent_vm_peak_bytes` | `VmPeak` | bytes | Gauge | Peak virtual memory size. |
| `microagent_vm_size_bytes` | `VmSize` | bytes | Gauge | Current virtual memory size. |
| `microagent_vm_lck_bytes` | `VmLck` | bytes | Gauge | Locked memory. |
| `microagent_vm_pin_bytes` | `VmPin` | bytes | Gauge | Pinned memory. |
| `microagent_vm_hwm_bytes` | `VmHWM` | bytes | Gauge | Peak resident set size. |
| `microagent_vm_rss_bytes` | `VmRSS` | bytes | Gauge | Current resident set size. |
| `microagent_rss_anon_bytes` | `RssAnon` | bytes | Gauge | Resident anonymous memory. |
| `microagent_rss_file_bytes` | `RssFile` | bytes | Gauge | Resident file-backed memory. |
| `microagent_rss_shmem_bytes` | `RssShmem` | bytes | Gauge | Resident shared memory, including shared anonymous mappings. |
| `microagent_vm_data_bytes` | `VmData` | bytes | Gauge | Virtual memory attributed to data. |
| `microagent_vm_stk_bytes` | `VmStk` | bytes | Gauge | Virtual memory attributed to the stack. |
| `microagent_vm_exe_bytes` | `VmExe` | bytes | Gauge | Virtual memory attributed to executable text. |
| `microagent_vm_lib_bytes` | `VmLib` | bytes | Gauge | Virtual memory attributed to shared library code. |
| `microagent_vm_pte_bytes` | `VmPTE` | bytes | Gauge | Memory used for page tables. |
| `microagent_vm_swap_bytes` | `VmSwap` | bytes | Gauge | Swapped anonymous private data as accounted by the kernel. |
| `microagent_hugetlb_bytes` | `HugetlbPages` | bytes | Gauge | Memory backed by hugetlb pages. |
| `microagent_threads` | `Threads` | threads | Gauge | Number of threads in the process. |
| `microagent_voluntary_context_switches` | `voluntary_ctxt_switches` | switches | Counter | Voluntary context switches reported by procfs. |
| `microagent_nonvoluntary_context_switches` | `nonvoluntary_ctxt_switches` | switches | Counter | Involuntary context switches reported by procfs. |

## STAT — 5 metrics

Source: `/proc/PID/stat`. Clock-tick fields are normalized using `_SC_CLK_TCK` and emitted in seconds with nine fractional digits.

| Exported metric | Source field | Unit | Type | Meaning |
| --- | --- | --- | --- | --- |
| `microagent_minor_page_faults_total` | `minflt` (10) | faults | Counter | Minor page faults of the process that did not require loading a page from storage. |
| `microagent_major_page_faults_total` | `majflt` (12) | faults | Counter | Major page faults of the process that required loading a page from storage. |
| `microagent_cpu_user_seconds_total` | `utime` (14) | seconds | Counter | Cumulative user-mode CPU time reported by the kernel. |
| `microagent_cpu_system_seconds_total` | `stime` (15) | seconds | Counter | Cumulative kernel-mode CPU time. |
| `microagent_process_start_seconds` | `starttime` (22) | seconds since boot | Gauge | Process start relative to system boot. |

## IO — 7 metrics

Source: `/proc/PID/io`. Values are exported in the units reported by the kernel.

| Exported metric | Source field | Unit | Type | Meaning |
| --- | --- | --- | --- | --- |
| `microagent_io_rchar_bytes_total` | `rchar` | bytes | Counter | Bytes returned by read-like operations, including data served from cache or non-storage sources. |
| `microagent_io_wchar_bytes_total` | `wchar` | bytes | Counter | Bytes returned by write-like operations. |
| `microagent_io_read_syscalls_total` | `syscr` | calls | Counter | Read-like system calls counted by the kernel. |
| `microagent_io_write_syscalls_total` | `syscw` | calls | Counter | Write-like system calls counted by the kernel. |
| `microagent_io_read_bytes_total` | `read_bytes` | bytes | Counter | Bytes the process caused to be fetched from the storage layer. |
| `microagent_io_write_bytes_total` | `write_bytes` | bytes | Counter | Bytes the process caused, or is expected to cause, to be sent to the storage layer. |
| `microagent_io_cancelled_write_bytes_total` | `cancelled_write_bytes` | bytes | Counter | Writeback bytes the process prevented, for example by truncating dirty data. |

## FD — 1 metric

| Exported metric | Source and derivation | Unit | Type | Meaning |
| --- | --- | --- | --- | --- |
| `microagent_fd_open` | Count entries in `/proc/PID/fd`. In self-monitoring, subtract the directory descriptor opened by the collector. | descriptors | Gauge | Open file descriptors, including files, sockets, and pipes. |

## Labels and encoding

Every sample has `host`, `process`, and `pid` labels, in that order. `host` is the configured source hostname, `process` is the monitored process name, and `pid` identifies the sampled instance. Configured `service` and `instance` labels follow in that order when present. Label values escape backslash, double quote, and newline. The same encoder produces the payload for all three outputs.

Kernel references: [status fields](https://man7.org/linux/man-pages/man5/proc_pid_status.5.html), [stat fields](https://man7.org/linux/man-pages/man5/proc_pid_stat.5.html), [I/O accounting](https://man7.org/linux/man-pages/man5/proc_pid_io.5.html), and [descriptor directory](https://man7.org/linux/man-pages/man5/proc_pid_fd.5.html).

## Memory accounting accuracy

Linux procfs reports approximate memory accounting values.
`VmRSS` and `VmHWM` may fluctuate, and the reported high-water
mark is not guaranteed to be monotonically increasing.

MicroAgent reports the kernel-provided values without smoothing
or maintaining an artificial maximum.

See [proc_pid_status(5)](https://man7.org/linux/man-pages/man5/proc_pid_status.5.html).