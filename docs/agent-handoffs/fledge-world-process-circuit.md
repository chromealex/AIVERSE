# CIRCUIT in World Processes

Implementation f9120c2493.

Started at 8ba40de43d. Current migration figures are 31.3% switched and 55.7% written.

## Scope

Compared engine/world/CircuitEcs.h and ProcessTrails.h, the C++ bindings in engine/world/fledge/Processes.cpp and ProcessTrails.cpp, and libraries/include/nemilib/world/CircuitDevices.h, WorldProcessesExtendedAuthoring.h, WorldProcessesExtendedLinks.h and WorldProcessesSuite.h.

engine/fledge/game/process_circuit.fdg expects resolved game/process_map items. The caller selects the circuit flag. Even an empty enabled suite installs circuit.switch_inputs, circuit.power_logic and circuit.device_outputs in this order. The adapter exposes bind for a host that needs the typed ECS pools and set_switch for authoritative input. Logical device outputs are read by consumers after the tick. Game economy, renderer, doors and physics stay with their respective owners.

The five v1 archive payloads use the original field order and widths, with sampled and changed ticks initially UINT32_MAX. switches.drive sets the input drive, circuit.advance operates on staged nodes, and switches.ready protects the output pass against malformed devices and counter overflow. The graph cache follows the native handling of rejected ticks and changes in generation or topology. Only ECS state is saved.

## Checks

fledge check passed. The final filtered process_circuit_test.fdg tests passed 6/6 in fixed and 6/6 with --feature float. Each run used a temporary package-root link removed on exit. The original planet-demo map yielded two nodes and one wire. The station powers the receiver without setting its signal.

The command and device fixture follows tests/world_processes_gamecore_native_test.cpp at ticks 7 and 8. The active light turns off on the next tick as the NOT gate sees the previous drive. The test checks transitions 1 and 2, the changed tick, identical checksums after archive load and shared snapshot replay, and the next switch command. A relay fixture follows tests/world_processes_linked_test.cpp and checks alternating feedback, cached routing, finite supply and directed wire reversal. Additional tests cover conflicting switches and gates, recycled entity generations, stale samples, transition overflow, empty registration, payload sizes and archive rejection.

No native build, renderer or physical device host ran. Next compare a combined World Processes match with the standalone dispatcher and native runner.
