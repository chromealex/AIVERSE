# Imported normal reproducibility, 2026-12-04

Base ba272ffcb. The same castle pack loaded in WebGL but was rejected
on arm64 Android as changed vertices. The Android importer emitted fused
multiply-adds before square root. Changing only the generated build's glTF
translation unit to disable contraction let the device accept the same
archive in 129.4 ms. Preserve exact cook-key validation and test a real
glTF normal whose normalized bits differ with contraction. No schema change.
