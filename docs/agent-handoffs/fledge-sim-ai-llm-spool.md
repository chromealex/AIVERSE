# Private AI worker spool

Implementation d807a7ab86.

Base `c94b6a8303`. `engine/fledge/game/ai_llm_spool.fdg` adapts
`libraries/include/nemilib/BehaviorLlmSpoolTransport.h` to the callbacks in
`game/ai_llm_host.fdg`. The module is host-only. A single owner calls
`open(path, capacity, timeout)`, passes `transport(s)` to the pump, and calls
`close(s)` on all exits. Limits match the native constructor (1–32 jobs,
1–300000 ms). The caller must supply a new directory name inside an
existing trusted private parent. Never point it at content or a shared
writable location. The regular headless runner is unchanged.

## Files and platform limits

The pinned standard filesystem accepts existing directories, truncates
files on write, and follows links on reads. The locked packages supply
no descriptor-relative filesystem API. This module calls POSIX directly
from Fledge. No C sources were added. It checks directory ownership and
identity, exclusively creates directories with mode 0700, writes a
`mkstemp` file in the trusted parent, and publishes it using `linkat`
without replacing a destination. Parent and job must share a filesystem
with hard-link and POSIX permission support. Replies require matching
path and descriptor metadata, one link, a regular file owned by the user,
and 1–1024 bytes with EOF. The protocol is the one used by
`tools/ai-llm-ollama-worker.py`. Cleanup only removes named protocol
entries in a bound job. Unknown contents or substituted directories can
be left behind. The caller must keep the parent and its ancestors trusted
for the lifetime of the host.

The ABI branches cover macOS arm64 and Linux arm64 and x86_64. Other
targets explicitly fail to open the spool. The Darwin SDK headers and
Linux libc definitions supplied the stat layouts and flags, including
the different Linux arm64 directory and no-follow bits. As in
`kept_file.fdg`, reads use only the mandatory arguments to the POSIX
open function. A future standard library extension could supply exclusive
directory creation, descriptor-relative operations, bounded no-follow
regular file reads, and no-replace publication without per-target layouts.

## Verification

The source comparison covered ordered polling, capacity, session and actor
deduplication, independent deadlines, validation of requests and replies,
cancellation and explicit shutdown. `tests/fledge/modules/ai_llm_spool_test.fdg`
covers these cases plus symlinks, hard links, FIFO, oversized replies and
directory replacement. Fixed a byte-array type error in the test and
a constant expression in the Linux branch. The pinned `fledge check`
accepted the test on the three supported targets and the macOS x86_64
and Windows x86_64 refusal branches. No filesystem test, runtime ABI
check, provider call, full build or performance comparison was run under
the build hold. Next run the isolated test in a private POSIX temporary
directory and compare it to the native transport before a host switch.

Port progress was 31.3% switched and 55.6% written.
