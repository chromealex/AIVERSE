# Order processing temporaries

Implementation 0ea77171cc.

Base 7a5dc2f7b0. Last measurement 31.3% switched, 56.0% written.

Compared sysOrders in d5df4972c4^ engine/game/Units.cpp.
engine/fledge/game/units.fdg now passes the same two coordinate
outputs through both sequential soft-obstacle scans. Both branches
of map_grid.cell_xy overwrite both coordinates, including misses.
Retain the C++ local copy before run_order because execution may
replace the queue. Completed commands are removed without copying
them back. Move commands can give the queue their private copy since
the move handler only passes fields to path planning.

tests/fledge/modules/orders_workspace_test.fdg passed before and after
in fixed and float interpreter modes. The test shares an initial move
between three entries, checks independent state and parameters, completes
one move and verifies clearing and repopulation of soft obstacles.
An automated approval check rejected a further memory profile. No
estimate for the saving. Next check full catalog results in the binary.
