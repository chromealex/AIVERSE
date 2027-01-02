# LUMA lamps and GI presentation, 2026-12-30

Implementation ae22f8b1ff.

Base `8a69937aeb`. The two retired headers `engine/render/LumaWeaveLegacyBridge.h` and `engine/render/GiPresentationPolicy.h` account for 75 nonblank lines. No production source called their functions or included the headers. The tracker last measured 31.3% switched and 55.5% written.

The ownership of imported lamps and indirect selection stays with `lamp_sources.fdg`. The CPU and GPU atlas admission policy is `gi_frames.pass_allowed`. The same CTest targets continue to check mobile direct selection, spot cone data, GI texture budgets and authored light validity. The tests of the two removed interfaces moved to `tests/fledge/modules/lamp_presentation_test.fdg`. The renderer comparison driver `tests/fledge/compare/render/seen.cpp` uses the former bridge only when compiled with the C++ reference checkout.

## Verification

A separate native probe used the original headers, configured macOS compiler flags and libraries of `nemi_lighting_lighting_luma_mobile_fallback_test`. Starting at 14695981039346656037, fold each word by xor then multiply by 1099511628211 modulo 2^64. Four combinations of HDR and GPU-written probes come first. The fixture then imports 128 point and cone lights in groups of 16, with stable IDs overriding the old key, clamped priorities, zero intensities and indirect opt-outs. For each import fold key, cone, shadows, indirect and the binary32 fields in the test. For each group fold the two native selection sizes (moving and historical point name), then keys and binary32 fields of selected sources. The Fledge test checks both the 64-source limit and the exact size. It also checks refusal for undersized and oversized budgets.

| Group | Indirect lights | Cumulative checksum |
| ---: | ---: | ---: |
| 0 | 8 | 11561561475741139776 |
| 1 | 10 | 17223798677510947889 |
| 2 | 10 | 6591624694466217216 |
| 3 | 8 | 2366339359444902138 |
| 4 | 9 | 12357376979087006043 |
| 5 | 10 | 18007954073596959526 |
| 6 | 9 | 4642717577433631504 |
| 7 | 9 | 13316912390656453109 |

All eight checksums matched. The mobile fixture retains the remote source in GI, sorts by key and checks that the cone survives. Direct Fledge tests passed 41/41 including imports in each of default and float modes. Recompiled, linked and ran both changed native lighting tests before and after the switch. All four executions exited 0.

The first standalone syntax probe for `seen.cpp` used an unsuitable full header and then an incomplete export set. Using the export selection in `tests/fledge/compare/render/run.py` exposed two old-only declarations. Guarded those declarations with the old call sites. The C++ reference and current branches then passed syntax checks, with existing unused-code warnings. No full comparison suite or physical GPU run. Fledge formatting, whitespace and manifest checks passed.

Next keep the remaining CPU alpha capture header until the real tree, relief and stale-resource tests can move together. The page feedback implementation still defines live RenderTargetSet and VirtualTextureFeedbackRuntime methods.
