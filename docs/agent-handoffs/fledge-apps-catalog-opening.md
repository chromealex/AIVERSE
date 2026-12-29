# Opening checksums for all catalog RTS matches

Implementation 0c9a109470.

Base 21b33bc717. Progress 31.3% switched, 56.0% written.
Recorded the 32 seed-one checksums in tests/checksums/headless-tick20.txt
from the existing deterministic C++ nemi_headless with --quiet and
--max-seconds 1. Used the catalog and fixture list from baseline.txt,
including lua_lab and triggerlab. No native rebuild or baseline changes.

tests/fledge/rules/catalog_check.fdg ran the standalone Fledge CLI in
memory with the same arguments. All 32 matched in fixed mode, twice.
To repeat from the repository root with NEMI_TEMPLATES_DIR and FLEDGE set,
run python3 tools/fledge/run.py tests/fledge/rules/catalog_check.fdg .
The run.py wrapper was not exercised. This short check covers one second,
not the full three-seed end states. Next widen the fresh build selection
for the tested packages, then run tests/checksums/check.sh on the binary.
