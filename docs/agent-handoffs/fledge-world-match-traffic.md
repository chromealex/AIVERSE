# Match traffic and road queries

Base 0946418fe4. Registration beaf0976c2. Implementation ce108f06cd.
Shared reading 31.4% switched, 59.4% written.

## Scope

Compared engine/mechanics/Traffic.h with engine/fledge/traffic.fdg,
game/traffic.fdg and game/traffic_setup.fdg. Grid network discovery,
curved geometry and lane sampling, driver commands, pursuit, walking
fields and A* already used the shared policy. Exposed build_traffic_net
to callers and reject mismatched tile counts before the scan, retaining
dimensions and a copy of the input config on failure as in C++.
Route requests now check the 64-bit product before touching scratch.

The typed API now exposes arms, side, piece start and length, asymmetric
kerb offset and point, curve append via the shared bend operation and
time until green. Preserve uint32 wrap for walk margin and green plus
yellow. Widen phase tick and offset after narrowing each separately.

## Evidence

- tests/fledge/compare/old_sums/traffic_match.cpp compiled against
  Traffic.h, Fixed.cpp and the existing x86_64 nemi_fledge archive.
  Native digests were 443803838624548163 fixed and 10202009884536205702
  float. The pinned 7e23e18aa9 interpreter reproduced both with
  tests/fledge/modules/traffic_match_test.fdg. Checks include road and
  junction indices, both driving sides, asymmetric curved lane geometry,
  kerb, bend append, pursuit, driver, stopping speed, 88 timing cases
  including overflowing margins and zeros, and three bounded walking
  searches. The public adapters share the underlying policy.
- The native traffic_network_lanes_and_signal_phases case from
  tests/tests_traffic.inc (lines 6–27 and 89–117 in a standalone harness)
  passed fixed and float. The new Fledge test includes the same 28x28 city.
  All three new tests and five existing traffic_headless_test.fdg checks
  passed per mode. Fixed an initial missing newline between two statements
  in the test. The compiler checked game/traffic_setup.fdg successfully.
- tests/fledge/streets.cpp passed in fixed. Both historical Traffic.h
  groups matched in float (streets 0x58985492899ebad3 and driving
  0xdfb7235756d61fe3). The overall float executable failed six independent
  ride() checks in VehicleControllers.h. Observed car 0xba5b9cc140fac474,
  springs 0xabd6a250f2a9b11d, manual 0x18a4a9f6921ee087, tracks
  0x4861870fd1978726, hover 0x9e56356b195e9a54 and aircraft
  0xc0909ac584367f20. The unchanged native test and existing archive
  exercise makeVehicleState and stepVehicle there. Neither calls Traffic.h
  or the changed game modules. Preserved the historical expectations.

## Integration

Traffic.h is Ready. Native users still include the header. Investigate
float vehicle results separately before marking VehicleControllers.h.
No generated changes, full suite, performance run or integration here.
