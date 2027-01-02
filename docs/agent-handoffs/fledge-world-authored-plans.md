# Shared project planning and order checks

Implementation 8215e2a1b9.

Baseline 7874739ec8. Before integration the progress counter reported 31.3% migrated and 55.5% written.

The new engine/fledge/game/authored_plans.fdg reads the existing rule_minds rows in BehaviorData.h order. It retains the original work limits, sort order, validation of contiguous action IDs and graph checks. Each installer supplies its vocabulary size and error message. The two-point semantic checks remain in waypoint_module.fdg. engine/fledge/game/ai_orders.fdg holds the eligibility and idle checks from BehaviorGameOrders.h. Neither extraction adds simulation state.

tests/fledge/modules/authored_plans_test.fdg covers out-of-order declarations, one and two actions and invalid action counts and IDs. The existing waypoint_module_test covers the C++ checksums and all planner kinds. The focused authored_plans test passed in the interpreter. Repeat the waypoint integration suite after the quiet window before landing.
