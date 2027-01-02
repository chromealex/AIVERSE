# Detach the unused traffic priority header

Implementation 703deb3268.

switch.py free listed TrafficPriority.h with one stale include. Checked
the native names activeResponse, beaconEnabled and syncTrafficSignals
across source, build and test paths. No C++ caller remains. Traffic.cpp
uses DrivingData and ServiceLedger directly, so include Driving.h and
ServiceState.h in place of the old header.

The Fledge equivalent in game/traffic_priority.fdg keeps the emergency
task, driver, carry, health and explicit override checks in native order.
Added the disabled and absent driving cases. All five traffic_headless
tests passed in the interpreter in both numeric modes.

The original header remains on disk pending approval of removal.
Before landing, rebuild the native game with Traffic.cpp and rerun traffic
tests. No native compilation during the quiet window.
