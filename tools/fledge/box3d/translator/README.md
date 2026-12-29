# The first translation of Box3D (for the record)

Finished with: `packages/box3d` of chromealex/fledge is edited by hand now, running this again would undo that. `tool/c2f.py` reads the syntax tree that clang gives for
`c/` (a copy of `third_party/box3d` with `c.patch`, which writes out macros) and writes Fledge into `out/`; `tool/*_hand.fdg` replace functions that were written by hand.
`tool/recs.py` and `tool/gen_types.py` make `types.fdg`, `tool/gen_recs.py` recordings and replays from `recording_ops.inl`. `gen.sh` runs all files of `files.txt`.
