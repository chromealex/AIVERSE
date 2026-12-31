# Directed zone commands and softlock proofs

Base 427493c334, implementation 5ead172c58. Last coordinated progress.py
measurement before integration was 31.4% switched and 59.2% written.

## Scope

Compared engine/strategy/ZoneGraph.h, engine/strategy/fledge/Zones.cpp,
examples/native/strategy/Strategy.cpp and the original inline C++ solver.
The shared zone_graph owner already checked sorted visitation, checkpoint
membership, permanent grants, directed doors and bounded exploration.
It now owns ZoneState with an unsigned last_command outside the packed
row. begin_zones initializes that number to zero. move_zone and respawn_zone
commit a newer number only with a valid new row. The strategy demo uses
these operations and retains the original archive format and overflow
guard. The proof ignores command order, matching the native key.

prove_zones returns the existing status and explored count with a typed
path in start-to-trap order. Invalid reverse BFS input now fails closed.
The existing exported row format is unchanged. The header is marked
ready while C++ callers still use the forwarding implementation.

## Verification

The current native wrapper calls Fledge, so an independent comparison
used the original engine/strategy/ZoneGraph.h, engine/core/Graphs.h and
engine/core/SearchFrontier.h from eace10442d in isolated staging. Compiled
tests/fledge/compare/old_sums/zone_sequence.cpp with C++20 and the staged
include root. Across 2048 graphs, 16384 commands and 4096 proofs, checksum
dbc8e36a453ddd2c covers accepted and rejected commands, sequence numbers,
rows, explored counts and every witness step. Results were 1412 safe,
44 softlocks, 2425 without a final and 215 budget failures.

Fledge 7e23e18aa9 matched the checksum in fixed and float. The final
zone_sequence and strategy_demo selection passed 8/8 per mode, including
save/load and replay, invalid budgets and rows, high-bit grants, repeated
commands and UINT64_MAX. No application rebuild or generated changes.
Next switch remaining native persistence and building adapter callers
before retiring the header.
