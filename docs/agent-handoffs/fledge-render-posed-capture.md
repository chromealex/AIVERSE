# LUMA capture of deformed shadow casters, 2026-12-30

Implementation 926f7f0bff.

Base `92d699c257`. Port tracker 31.3% switched, 55.4% written. This removes the 49 nonblank C++ lines of `engine/render/LumaRtDeformCasterSource.h` and the unused test include. No production or test source called the template. The native test includes `RtDeformCasterSource.h` directly and continues to exercise its pose and triangle kernels. The existing Fledge entry is `cast_roster.hear_posed`. It submits once, gathers posed batches from the painter, checks their currency and the combined budget through `gi_movers`, then appends the batch on success. No C API, shader or CMake target changes.

## Native comparison

Before removal a temporary C++ driver instantiated the original template with the recording Metal device and skinned three-vertex morph draw from `tests/render/rt_deform_visibility_caster.cpp`. One frame, one deformation owner, scene 42 and revision 7. A previous listener counted each packet and one extra draw after every call to check restoration. The second of three draws in the invalid case had a bad joint palette. The same output list was reused throughout.

| Case | Accepted | Result size | Cumulative submissions | Cumulative packets |
| --- | ---: | ---: | ---: | ---: |
| Scene 0 | 0 | 0 | 1 | 2 |
| Revision 0 | 0 | 0 | 2 | 4 |
| Limit 0 | 0 | 0 | 3 | 6 |
| No draws | 1 | 0 | 4 | 7 |
| One draw | 1 | 1 | 5 | 9 |
| Other owner | 0 | 1 | 6 | 11 |
| Bad second draw | 0 | 1 | 7 | 15 |
| Limit 1, one draw | 0 | 1 | 8 | 17 |
| Limit 2, two draws | 0 | 1 | 9 | 20 |
| Two draws | 1 | 3 | 10 | 23 |
| Revision 8 | 0 | 3 | 11 | 24 |
| Limit 2, no draws | 0 | 3 | 12 | 25 |

The four numeric columns folded row by row from zero with unsigned 64-bit multiply by 31 and add gave `3972045566782131008` on both sides. The Fledge test uses the recording device and a controlled bender to test the capture contract. It also checks refusal for an incompatible device, stale batches, a source alias and a changed frame.

## Checks

- `tests/fledge/modules/posed_capture_test.fdg` passed 55/55 including imports in default and float modes. An initial run correctly refused a device whose fence was zero. Setting the fixture fence to 1 matched the native frame. The imported `crystal.fdg` still reports FDG2003 on its existing float literal.
- Recompiled, linked and ran the changed native `rt_deform_visibility_caster` test with its configured macOS flags and existing libraries. Exit 0. No hardware kernel execution or full engine rebuild.
- Fledge format check, feature gate, skill catalog regeneration and validation (354 skills), and diff whitespace checks passed.

Next keep MACRO virtual points until its acceptance target has an equivalent test runnable without an installed Fledge compiler. No changes were made to that path.
