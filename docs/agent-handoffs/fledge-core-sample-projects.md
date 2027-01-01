# Register the four standalone projects

Implementation f8ab50efaa.

Base 4ec90e33c0. Measured 31.3% switched and 55.7% written.

game/project_modules.fdg installs encounter, courtyard and fogtour with their
own saved field validators. Courtyard also handles orders. The range uses
selection_range. Compared tests/lua_port_parity_test.cpp and the fixed
tests/lua_port/baseline.txt. sample_projects_test.fdg reproduced the three
range seeds at tick 400, zero messages and result, digest ac0494b49bf727c4
in fixed. Fixed and float matched every resumed checksum from the tick 211
snapshot. Both in-memory invocations reported 248 passed including imports.
See the separate module handoffs for the other three project checks.

Pending standalone native executable checks after the disk quiet window.
Retain project factories until native project consumers are switched.
