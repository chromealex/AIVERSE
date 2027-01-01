# Project-local bot settings

Implementation d146406004.

Source engine/bots/Config.h at bf2ab84142. Fledge reader 23b106e84f,
game/bot_config.fdg. Progress before integration 31.4% switched and
58.4% written. This covers the settings reader, including absent values
outside their field limits, integer checks on Q16 data, unknown keys in
source order, and malformed presets.

Tests in tests/fledge/modules/bot_config_test.fdg passed in both numeric
modes. Run tests/tools/fledge_bot_config.py with a matching Release CMake
build containing nemi_engine and nemi_fledge, adding --float for float.
The two readers produced the same values and error messages for 4,010
cases per mode. Clang reported its usual common data alignment warning.

Median time in ms for 10,000 complete small JSON documents, nine samples
after warmup. The first Fledge implementation constructed a list of all
members and took 4.14 vs 3.57 for C++. Comparing keys in the document
directly brought this to 3.48 vs 3.54 deterministic and 3.42 vs 3.45
float. These small differences establish comparable performance only.
Keep schema observation via rules.members for readers with listeners.

The combatant stage connects the reader to the actor host. Native header
consumers still need Config.h.
