# Mac runner prerequisites for standalone matches

Implementation f18fe20c89 on c829a5e523, using 653d5f3f6a.

The runner installer checks for cargo, rustc and an interpreter with
tomllib before attempting installation. Existing remove mode still exits
before tool checks. Keep runner credentials and setup outside CI tests.

Bash syntax passed. The preflight fixture in test-check-headless-runner.py
executes only the dependency checks with tools present, missing Cargo and
missing rustc. All three cases passed after correcting the fixture's shell
line break. The four setup-fledge tests also passed. A clean local run of
setup-fledge.sh resolved the full locked commit, fetched the public source,
built the release compiler, verified its version and fetched locked packages.

No runner was installed or removed. Check the service environment of an
existing Mac runner on its next CI invocation.
