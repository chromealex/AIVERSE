# Handoff: how the C of Fledge is built, and how parts land

2026-12-29, landed in `claude/project-thread-85kgdi`: 952549a6d7, f2477451d6, bc52872d29, 06afe23d4f, 9c8460eff6, 16a56e177e, 37ee8644ff. Written after the stage, from its commits and `docs/fledge/core.md`.

## Done

- `generate.py` cuts the C by area (`generated/nemi_fdg_<area>.c`), so a change of one area leaves the units of the others alone.
- `generate.py` refuses a compiler that `generated/VERSION` does not name, unless `--raise`.
- `tools/fledge/land.sh` merges, generates, checks the syntax of what changed and pushes, without generated files. One thread builds the whole.
- C++ is compiled with `-ffp-contract=off`: products and sums stay two operations, as in the C of Fledge.

## Results

- One file of 48 MB took one core five minutes for every change before the cut.

## Not run, open

- 35 tests with recorded sums still differ between ARM and x86-64.

## Next

- Build the commit that `land.sh` names, and nothing between a merge and its generated files.
