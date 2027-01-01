# Pinned Fledge in Linux and macOS Actions jobs

Base c829a5e523. Registration 041e5598af. Implementation 75fcc76d33.
Latest shared progress reading was 31.4% switched and 59.1% written.

Run `bash .github/scripts/setup-fledge.sh` as its own step after checkout
with persisted credentials disabled. The runner needs Git, Cargo, a C compiler
and Python 3.11 or newer. The script tries python3 and versioned Python
executables through 3.15. No token, release job or publication is involved.
Only the existing headless distribution job in
`.github/workflows/nemi-postmerge-full-validation.yml` uses it at this stage.
The separate consumer still strips compiler and package settings.

Every invocation uses its own directory in RUNNER_TEMP, including its own
compiler checkout, target and FLEDGE_HOME. The public commit from the lock
must be unique for VERSION, and both the entire checked out SHA and resulting
compiler version must match. Only after a successful locked fetch in
`engine/fledge` does the script append NEMI_FLEDGE_SOURCE, FLEDGE_HOME and
FLEDGE to GITHUB_ENV for subsequent steps. Actions masks the temporary
installation prefix. Do not copy GITHUB_ENV into job artifacts.

Local checks passed on macOS. Bash parsed the installer, Ruby parsed the
workflow and the resolver read the actual 7e23e18aa90dd9f0094718d8a5a196d803fc169c
pin. All four `python3 -B .github/scripts/test-setup-fledge.py` cases passed.
They use a local Git repository with network protocols disabled, a Cargo
stand-in and an isolated job environment. Coverage includes repeat installs
in a path containing spaces, CRLF VERSION, unrelated and ambiguous revisions,
a wrong full HEAD matching the short suffix, and version and package failures
that leave the job environment untouched.

The [previous kit check](fledge-apps-distribution-ci.md) exercised the real
compiler separately. This refactor has not run a remote workflow or repeated
the public Cargo build. Check the producer and consumer in the next scheduled
job before treating Linux as verified.
