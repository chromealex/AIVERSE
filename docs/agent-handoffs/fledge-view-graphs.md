# fledge-view, stages 6 and 7: graphs of effects and their editor

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/effect_graph.fdg` compiles versions 1 and 2 to the JSON of an effect, over `graph_values.fdg` (values, functions, curves),
  `graph_inputs.fdg` (inputs, sources) and `json_tree.fdg` (JSON that keeps numbers as they are written). Exports `nemi_fdg_effect_graph*`,
  `nemi_fdg_effect_inputs`, `nemi_fdg_effect_sources`; for C++ `engine/fledge/EffectGraph.h`.
- `SpectraGraphV2.h`, `SpectraValueGraph.h` and `SpectraRuntimeCodegen.h` are gone. `fx::compileSpectraGraph` is in `FxEffect.cpp`.
- `fx::vfx2::*` and `fx::vfxgraph_detail::nameOk` became `fledge::graphName` and `fledge::editGraph`.
- Test `tests/fledge/effect_graph.cpp` with `tests/data/effects/graphs.txt` (random graphs with the results of the old C++).

- The editor: `fledge::editGraph` and `fledge::graphNodes` (`graph_edit.fdg`, `graph_nodes.fdg`, `graph_volume.fdg`) for `fx_graph_edit` and
  `fx_graph_node_catalog`; `SpectraModuleSchema.h` and most of `SpectraAuthoring.h` are gone.

Differences and measurements: docs/fledge/view.md.

Next: `SpectraVolumeGraph.h` with the files of volumes and functional volumes, then the rest of `Spectra*`, the keyboard, fonts, `UiRender`.
