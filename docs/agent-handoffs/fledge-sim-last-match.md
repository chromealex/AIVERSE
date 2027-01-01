# Standings and lobby in the last-standing match

Plan 8ea714409a, implementation 0cbfadb123 on 0946418fe4.

The C++ adapter in engine/mechanics/fledge/LastStanding.cpp copies the maps and only publishes a successful report. The Fledge actor shares rows. A bad second victim could previously leave a kill, score and elimination from the first row. last_table.out now validates the entire request, including duplicate victims, before emitting any event. The actor admits sorted competitors through the shared table, and allocates an event buffer only when it needs to report an action. Lobby countdown and team queries use the native conventions.

Compiled tests/fledge/compare/old_sums/last_match.cpp using the old deterministic and float Release headless libraries in place of their main object. Eight scoring configurations including an out-of-order roster, same-tick draw, invalid batches, revives, friendly credit and rankings produced 331492068. Eight countdown and bot-fill combinations brought the cumulative value to 686415043 in both modes. tests/fledge/modules/last_match_test.fdg passed 2/2 per mode in JIT and interpreter, also checking the 1024-seat limit, incomplete pairs, invalid actors and unsigned countdown rollover.

Standings.h and Lobby.h are Ready. Native consumers still include both. The independent Persistence.h record envelope and the other policy headers are outside this step. Next verify fps_survival against the original executable after merging the gameplay work.
