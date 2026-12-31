# Spatial parity in the independent library build

Implementation f8559fb708.

The bot checks run tests/libraries/run.py. Its standalone CMake project
still required spatium.cpp, removed with AdaptiveSpatial.h by e7e67f6e37.
Use the replacement tests/fledge/box_index.cpp against the current
box_search.fdg through BoxIndex.h. Retain the CTest name and the target
name. The test compares query results with brute force and exercises
updates and concurrent reads. The linked implementation is nemi_fledge.

The first header run hit storage exhaustion. The next reached the missing
source after compiling the headers. After the change a fresh Release
configuration of tests/libraries, the nemi_spatium_tests build, and CTest
spatium_cpu_parity passed (1/1, 1.77 s). The complete run.py build and
suite were not repeated. The next library pass should run them in full.
Progress 31.4% switched, 58.4% written.
