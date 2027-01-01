# Rigid scenes integrated with the pinned compiler

4866c08819 merges 7e53934830 with the engine's refreshed lock. The old
branch pin is superseded by 7e23e18aa9. See fledge-sim-rigid-scenes.md
for the original comparison and limitations.

Mac ARM64, 150 cases per group, seed 7. The C++ side of by_script used
clang, scalar Box3D, FP contraction off and Darwin dead stripping instead
of the Linux linker options. Compared Release Fledge scenes, files and
forces with cases.py. No differences in 450 cases on either 82c0dd9f or
7e23e18aa9. rigid_trial.fdg passed 88/88 JIT and 88/88 Release on both.
tools/fledge/module_tests.py rigid_trial also passed with the new fixture
for stale body handles after slot reuse. The full module sweep started
before this merge and is separate from the fixture check.

31.3% switched, 58.3% written. Physics is available to Fledge callers.
The old C++ world snapshots remain incompatible and the worker and audit
paths are outstanding. These checks do not establish a speedup over
SIMD Box3D. Keep existing clients on their proven path until the
corresponding save and performance checks pass. Next build the merged
tree and compare the actual planet host.
