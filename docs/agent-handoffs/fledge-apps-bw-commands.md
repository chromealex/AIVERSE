# BW command reservations

Implementation 9710fcdf7f.

Compared game/bw_ai_commands.fdg with BwAIWorld.cpp submit, send, sendPercent, upgrade and cast. Reserve the full requested amount through the returned tick, reduce the current snapshot to no less than zero, and distinguish an upgrade. Percentage orders skip storm checks and ability preparation, with a minimum of one for a nonempty source.

Initially the test plan lacked smithy_cost and the aim vector needed a mutable local. Corrected both. The staged bw commands interpreter suite passed 2/2 fixed and 2/2 float. Tests inject the queue, weather and ability callbacks. Next provide these from the actual running match and compare the replay. Before integration 31.3% switched, 56.0% written.
