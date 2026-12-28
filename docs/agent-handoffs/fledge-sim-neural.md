# fledge-sim: neural networks

Owner: engine. Branch `claude/project-thread-gwrynk`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/sim.md.

- The 23 kernels of SYNAPSE for the processor, the folding of constants, and the integer rules of quantized networks are `engine/fledge/neural.fdg`,
  one code for `f32` (a run) and `f64` (constants while a plan is made). `NeuralOps.h` keeps the types of a step; `NeuralQuant.h` is gone.
- A run is cut in parts by `parts`, and the worker pool runs them.
- `QuantizeLinear` of a value that does not fit in 32 bits gives the nearest end of the range. In C++ this was undefined.
- The reader and writer of ONNX files is `engine/fledge/neural_onnx.fdg`, the planner `neural_plan.fdg`, their common types `neural_model.fdg`.
  A network crosses as one row of numbers (`engine/neural/NeuralRow.h`), and plain floats stay in the file. When a plan needs a number of a run,
  the planner starts again with the answers.
- A broken network that made the C++ read past the end of an array, or crash, is refused: "the network is damaged or too large". A tensor with an
  absurd size is refused with another text than before.

Results (Linux container, x64, GCC):

- Old against new side by side: random steps of all kernels with both numbers, 2 to 3 million results for each of two seeds, equal to the bit.
  `tests/fledge/neural.cpp` keeps digests of the old C++.
- CTest: `neural_tests` (the networks of `tests/neural/fixtures` against the answers of onnxruntime), `neural_policy_test`, `neural_motion_test`,
  `neural_image_test`, `speech`, `speech_neural`, `compute_twin_catalog`, `fledge_neural` passed.
- Files and plans, old against new: the 17 networks of `tests/neural/fixtures`, and for each of three seeds 24 thousand damaged files and 6 thousand
  random networks with 24 thousand plans. All equal, except the refusals named above; the C++ crashed on about 1 % of the random networks.
  A plan takes the same time (1.8 ms for all fixtures). `tests/neural/plan_digests.inc` keeps digests of the old C++.

- Speed, second round: every kernel is as fast as its C++ or faster, the numbers are in docs/fledge/sim.md. A convolution and a product of
  matrices work on tiles of four results times eight columns (`tile`, `Way`); the parts of a convolution are now rows of up to four channels.
  Equal to the bit with the C++ for all kernels, sizes and parts of a step in random tests of about 8 million numbers.

NOT RUN: `neural_surface`, `neural_mcp`, the GPU twins of the kernels (their code did not change), Metal, WebAssembly, MSVC, macOS, iOS, Android.

Next: data sets, pictures and policies, then the shell of a session.
