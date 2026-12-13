# Benchmark provenance and reproduction

The [historical 0.1.0 report](../benchmarks/release-0.1.0/run-20261208T183440Z-7LiNLWQe.md) recorded native x86-64 results from source commit `080fb647b94f15ab616484f83df0e2f3b074a2cb`. It measured GCC's default repository flags, all four collectors, both outputs with DNS, and INFO logging. The measured source predates the published `v0.1.0` tag. The results describe that build and workload. They are separate from measurements of the static musl release executable or any Pull-enabled build.

The benchmark harness requires Linux, Bash, Git, Python 3, GCC, GNU Make, binutils, coreutils, util-linux, and strace. It uses loopback sockets, procfs accounting, and permission to trace a child. Run it in an isolated source directory because it builds and restores the default executable there.

To reproduce the historical source and use the release-era harness, run from the repository root:

```sh
work=$(mktemp -d)
git clone --no-hardlinks . "$work"
git -C "$work" checkout --detach 080fb647b94f15ab616484f83df0e2f3b074a2cb
git -C "$work" archive v0.1.0 benchmarks | tar -x -C "$work"
(
  cd "$work"
  ./benchmarks/run.sh 0.1.0
)
```

The measured source revision predates the committed harness, so the two inputs are pinned separately. The runner records the application checkout at HEAD. The copied benchmark directory is expected to appear as untracked. Record the harness revision with the result as well.

For a new comparison, record the application commit, harness commit, compiler and flags, libc, dependency set, link mode, architecture, workload, repetitions, and measurement method. The existing harness exercises periodic HTTP Push and STDOUT in current source builds. A Pull comparison requires a separately recorded scrape workload and measurements. Keep historical and new results separate and report per-profile variability.
