# Library demo physical interaction

Base `d696e97490`, implementation and test `88fc29a811`. The current progress.py reading for the port was 31.4% switched and 58.6% written.

## Integration

`game/library_interaction.initialize(x, document)?` implements `physicalInteractionConsumerExample` in `examples/native/libraries/ActionBotsConsumer.cpp`. It reads the interaction settings, builds the single floor collider in world_solids and runs carrying, door_moves, platforms and breaking_things at tick zero with the original fixture. The sweep callback uses the sole collider in this example. The door queries the shrunken bounds. Pickup, rider contact and the debris request are checked before storing the projection. The four saved bodies use the field order from InteractionPersistence.h. Hashes of the configuration, definitions and bodies are separate. The archive writers are scoped to this initial tick with one held item and no flights.

## Verification

A C++20 probe called the original function with readGameplaySettings and dumped the resulting NativeState. The float probe also compiled the original SpatialWorld.cpp in that numeric mode. A preliminary reversed impulse pair was rejected by the settings reader before the consumer could run. The comparison below uses documents accepted by that reader.

In each numeric mode the successful inputs were defaults, a lower hold height with slower follow speed, and zero hold height with the ground limiting motion. Each matched all bytes for carry, door, platform and breakable state, as well as all three scalar hashes. A lower mass limit, shorter reach and zero hold height with zero break distance each failed in C++ and Fledge. No partial state was published.

The first check rejected block syntax in callbacks. After switching to named helpers, the staged `tests/fledge/modules/library_interaction_test.fdg` passed 2/2 under `fledge test --filter "library interaction"` in fixed and 2/2 with `--feature float`, including the ground contact cases.

Next verify the complete startup through the library demo host. No application timing or package switch was performed here.
