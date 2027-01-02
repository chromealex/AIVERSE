# Wheel forces for racing

Base 1acf50761a. Implementation and regression tests 2bf80af00f.
Shared progress 31.4% switched, 58.5% written.

## Native contract

engine/mechanics/VehicleControllers.h builds rows, checks wheel counts,
zeros telemetry, passes through engine/fledge/Vehicle.h and only publishes
state on success. engine/fledge/exports/sim.fdg uses the same vehicle.step
for both native number modes. The previous kernel from the base revision
is the reference at that boundary. The ABI and validation are unchanged.

engine/fledge/vehicle.fdg accumulates geometry and driven wheel radius in
one pass, still in wheel order. All driven wheels contribute to radius.
Only touching wheels count for force distribution. Steering rotation is
shared across touching steered wheels. The static model needs no spring
buffers. Static load, traction and braking shares are computed once. Each
wheel still applies its own rolling limit, foot brake then handbrake, grip
curve and slip circle. Suspension substeps, race logic and history are
unchanged.

## Checks

The initial JIT staging folder lacked the newly introduced script_numbers
link. Linking the current source fixed the imports. No build or generation
was needed. tests/fledge/modules/vehicle_forces_test.fdg passed 2/2 in
both fixed and float, including a single touching rear wheel with both
brakes, repeated tick and mismatched contacts.

An independent temporary JIT driver loaded the base vehicle.fdg alongside
the new one. For each of four 360-tick runs it hashed all state columns,
every telemetry value and mark, event count and emitted event words every
tick. All eight old and new digest pairs matched. The test retains the
fixed checksums. Float uses local replay to allow for platform trig.

| Springs | Per wheel contacts | Fixed | Float on this host |
| --- | --- | --- | --- |
| off | no | 9841195845637295570 | 2187085972632308075 |
| off | yes | 16764975599666253967 | 3557764258153615204 |
| on | no | 6756665371218417834 | 14971827823998122734 |
| on | yes | 8186530989646594602 | 10714029239873674957 |

The fixed actor_match_test oracle also matched the original C++ for all
32 matches over 2,147 ticks.

## Isolated JIT timing

Median microseconds over eight pairs, alternating old and new order in
one process. Each arm ran 4,000 flat solver calls with the usual four
wheels, level ground and no suspension, 60 Hz. Steering varied over 91
ticks, with 200 ticks of throttle then 40 of braking and handbrake on
the last 10. The driver reused buffers on both sides.

| Mode | Base | New | Reduction |
| --- | ---: | ---: | ---: |
| fixed | 8376.5 | 7856.5 | 6.2% |
| float | 7703 | 7173.5 | 6.9% |

Regenerate the shared exports at integration and check native vehicle
tests and full racing Release times there. No application timing claimed.
