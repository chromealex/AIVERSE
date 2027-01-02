# Running the port landing checks with macOS tools

2026-12-29, base `c2c96b3578`. `python3 tools/fledge/progress.py` measured 31.2% moved and 55.4% written. This change only touches tooling.

The first landing of `c124d43d5f` needed shell adapters for missing mapfile and nproc. Generation completed with `daf7494932`, then BSD xargs refused the long inline syntax command in replacement mode. Nothing was pushed.

Use a Bash 3 read loop for generated directories, sysctl if nproc is absent and one positional path per worker. The real Fledge and C/C++ checks still gate the push. `bash tests/tools/fledge_land.sh` passed on macOS with a disposable local remote. Invalid generated C stopped the push and valid C passed, with the original generated file restored. Next run the same script on the actual port with all libraries.
