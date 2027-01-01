# Sparse ground CLI parity
Apps, claude/project-thread-85kgdi.
Implementation 4960f55097.


tests/tools/fledge_headless_test.py now exercises both samplers on an 8x8
map with just two walkable cells. The old Fledge executable returned one
path query versus two in C++. After 5da652cfc3 the rebuilt root AUTO runner
matches C++ with two successful path queries and a single nav query.
fledge_headless_cli passed. Next retain separate budgets for both samplers.
