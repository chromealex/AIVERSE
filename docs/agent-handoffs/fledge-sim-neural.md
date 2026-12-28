# fledge-sim: kernels of the neural networks

Owner: engine. Branch `claude/project-thread-gwrynk`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/sim.md.

- The 23 kernels of SYNAPSE for the processor, the folding of constants, and the integer rules of quantized networks are `engine/fledge/neural.fdg`,
  one code for `f32` (a run) and `f64` (constants while a plan is made). `NeuralOps.h` keeps the types of a step; `NeuralQuant.h` is gone.
- A run is cut in parts by `parts`, and the worker pool runs them.
- `QuantizeLinear` of a value that does not fit in 32 bits gives the nearest end of the range. In C++ this was undefined.

Results (Linux container, x64, GCC):

- Old against new side by side: random steps of all kernels with both numbers, 2 to 3 million results for each of two seeds, equal to the bit.
  `tests/fledge/neural.cpp` keeps digests of the old C++.
@TESTS@
NOT RUN: Metal, WebAssembly, MSVC, macOS, iOS, Android.

Next: the planner (`NeuralSession.cpp`), the reader of ONNX files, data sets, pictures and policies.
