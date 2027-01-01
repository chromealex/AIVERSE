# Loads and directions for the world kernels

Implementation 4ce9123507.

Base 701f41ca07. Before this stage 31.3% switched and 55.7% written.

Compared Processes.cpp advanceWithLoad, advanceWithLean and granular::advance.
game/process_morph.fdg skips anchored and disabled inputs. game/process_aether.fdg
consumes one bias per substance per active directed duct. game/process_granular.fdg
handles all four directions and zero gravity, publishing only after all
fields have a direction. The standard wrappers retain their old defaults.
The supplying PHYSIS and Surface adapters are a separate step.

process_loads_test.fdg passed 3/3 fixed and 3/3 float. Rejected incomplete
samples without changing the last tick. Checked displacement 10, biased
transport 90/110, horizontal motion and zero gravity. The ready list now
covers the base headers with ECS adapters and archive checks. C++ consumers
remain in place until their programs switch. No fresh native comparison.
