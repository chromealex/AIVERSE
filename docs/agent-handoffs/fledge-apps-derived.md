# Derived match state on the Fledge side

Implementation 1ad3b219a1.

Compared tests/game/ecs_derived.cpp and the drift registration in
engine/game/Planets.cpp. The standalone match now supplies the original
read and write declaration for nereid.sphere.drift. This metadata does
not enter snapshots or hashes.

The native test looks for a harvesting cache in C++ after a Fledge step.
The new Fledge cases inspect the actual cache and check generation reuse,
two workers competing for one mine, fog after observer replacement,
serialization independent of scratch, repeated same-tick loads with and
without orders and both snapshot modes. Sphere cases use six 32-cell
faces and a conserved heightfield. A boat with both components must move
exactly once along with debris. Each case checks twelve steps against
a fresh disk restore and repeats them after rollback, comparing bytes.

JIT passed all four cases in fixed and float. After adding checks on eight
flat system declarations both flat cases passed again under the interpreter
in both modes. Actual runtime access discovery is not reproduced by reading
declarations. The old native ecs_derived failure remains open. Run both
suites in the next build window and keep the native test until its remaining
coverage is accounted for.
