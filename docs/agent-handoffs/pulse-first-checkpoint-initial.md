# PULSE first checkpoint

Client diagnostics, branch feature/aiv_pulse_first_snapshot at
affc2c4b13399ef2a48d1397e686e646b932b2d8. The
[Linux Clang failure](https://github.com/chromealex/AIVERSE/actions/runs/49755269159/job/153276405301)
on #565 concerns the unchanged pulse_recovery test. Its very first offer
can race with the writer acquiring its mutex to enter the wait loop.
The nonblocking producer then drops the sample before any write starts.

Before the fix, macOS AppleClang C++20 with -O2 -DNDEBUG passed 100/100
sequential runs. Four workers running 500 copies failed the first-checkpoint
assertion three times. The inspected PULSE sources matched main.
Make the worker ready before returning from setup. Keep frame offers
nonblocking, the original timeout and the recovery format unchanged.
Check a single completed interval and immediate shutdown as well.
