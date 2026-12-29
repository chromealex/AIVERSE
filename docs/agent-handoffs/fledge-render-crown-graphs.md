# Fledge render — reconnect the three TerraWeave crown graphs

2026-12-29. Base `a69bfb15fc`, isolated header check on `c124d43d5f`. Target `claude/project-thread-85kgdi`.
`python3 tools/fledge/progress.py` at the base gave 31.2% moved, 55.4% written.

## Change

Commit `774b3bd6e7` moved the CPU parameters to `wind_sway.fdg` and also brought back six inline shader strings.
Restore only the graph bindings from `233a2092c2` in `engine/render/TerraWeaveVertexWind.h`. The current CPU declarations stay.
The three material programs now share `engine/render/shaders/crown_wind.fdg` through the existing generated GLSL and Metal functions.
The handwritten Metal expressions used unsuffixed numbers. In the Clang stand-in for Metal, `tw_phase*2.13` becomes a double
and overload resolution for `sin` fails. Fledge emits `2.13f`. No changes to the checker, generated files or renderer inputs.

## Checks

- Extracted all three original MSL vertex bodies and the three replacement calls with their generated functions. The Clang check in
  `tools/fledge/metal_check.py` failed with ambiguous `sin` in all three old cases and passed all three replacements.
  Apple `xcrun metal -c` accepted all six fragments. `glslangValidator` accepted all six equivalent GLSL 330 vertex shaders.
- Temporary CPU comparison with Clang vectors and `-ffp-contract=off`, evaluating the old MSL bodies as 32-bit floats and
  the new MSL functions on the same inputs (seed 12345). Each graph had 20,000 vectors including root and tip weights.
  Maximum absolute component difference was 2.98023e-8 for each graph. All components were within 1e-6.
- `python3 tests/render/crown_graphs.py <nemi_fledge_metal_texts>` verifies the three selected functions, inputs and single
  application of the vertex offset. Passed with an isolated build of the `engineGraphs()` portion of
  `tests/render/fledge_metal_texts.cpp` using the replacement header. The three resulting full model shaders passed the Clang check.
  With the original header the regression test rejected the missing function, and Clang reported ambiguous `sin` on
  lines 686 (near), 692 (far) and 689 (field) of the emitted shaders.
- The standalone runner needed the Shader Graph library. One redundant build attempt picked up a temporary executable
  named `compare` instead of the standard header. The successful isolation used the original include path for the baseline
  and the restored header next to the test translation unit for the new graphs.

## Next

After the whole build, rebuild `nemi_fledge_metal_texts` with the restored header and run the test above and
`ctest -R '^fledge_metal_texts$' --output-on-failure`. Whole-suite status and real GPU rendering were not verified in this isolated check.
