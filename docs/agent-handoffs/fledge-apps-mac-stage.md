# Preserve successful standalone generation after Finder metadata races
Apps, claude/project-thread-85kgdi.
Implementation eccb033422.


The normal macOS build twice lost a successful emission during Python
temporary directory cleanup. The failed battle staging root contained
only .DS_Store. Use a hidden staging directory and report an unexpected
metadata file without discarding the output. This exception is limited
to ENOTEMPTY on the exact staging root after a completed build on macOS
and one regular metadata file. Other failures propagate. No manual cleanup.

tests/tools/fledge_headless_ai_staging.py passed 6/6, including a simulated
Finder race, an unfinished C source and a build exception. Rebuilt headless,
server, battle, netbot, actor server and nemi_tests on Mac. Next check
the remaining programs and repeated module cases. Progress 31.3% switched,
58.3% written.
