# fledge-view, stage 60: shader graphs

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/shader_graph.fdg`: reads and checks a graph of nodes and writes its lines for GLSL and Metal; `fill` puts them into a shader of particles.
- `engine/fledge/shader_nodes.fdg`: the text of every node. `shader_sums.fdg`: the language of the node "expression".
- `engine/render/graph/ShaderGraph.cpp` only passes the data on; `ShaderGraphNodes.h` and `ShaderGraphExpression.h` are gone. Fledge calls
  `shader_graph.compile` with a `game_data.Node`; particles, materials and the effects after the scene need it for a renderer without C++.
- `Program::glslFunctions` and `mslFunctions` stay with who sets them in C++.

Checked here: 400,000 random graphs against the old C++, and all graphs of `examples`, `engine`, `apps`: equal texts, numbers and errors (docs/fledge/render.md has the
one that differs); own tests of the modules, every node in both languages; 0.7 of the time.
Not run at this commit: the full build, `tests/shader_graph/compiler.cpp`, a compiler for Metal.

Next: who owns the effects of a scene (`ParticleSystem.cpp`, `SpectraFxSceneHost.h`, `SpectraBatchWorld.cpp`), in Fledge.
