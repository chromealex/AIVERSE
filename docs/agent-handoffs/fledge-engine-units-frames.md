# Units, frames, recordings and volumes in Fledge

- `engine/fledge/units.fdg`, `frames.fdg`, `recordings.fdg`, `volumes.fdg` with tests in `tests/fledge/modules`. No C++ of the engine used
  what they replace, so there are no C functions. The Studio operation `time_series_preview` is `apps/editor/fledge/time_series.fdg`.
- `FixedMatrix/Linear/QR/Numerical/Curves.h` are gone: package `linear` has all of it in fixed.Q32. `CurveKernels.h` stays for `engine/game`
  and `engine/view`.
- Files: recordings keep the text AITS1. Calibrations and the index of a volume are version 2 with 32 bits behind the point; version 1 is
  still read. The blocks of a volume are the same bytes as before (hashes of the old C++ in `volumes_test.fdg`).
- Other limits than before: `frames.calibrate` refuses axes whose inverse has a number above 512, but takes long axes next to short ones,
  which 16 bits could not hold. In the float mode a recording is interpolated in steps of 1/65536 as in the other mode.
- `EcsTransmute.h` has its own two units.
- SDK code outside of this repository that includes `engine/pack/Volume.h` or `engine/core/CoordinateFrames.h` has to use the modules.
- Not run: Studio, `tests/time_series_mcp.py`, Windows, macOS, phones, web.
