# Display copy of match rules

Implementation 6cfbc2e7d3.

Compared Localize.cpp and Localize.h. The generated translation still
called three stops for lookups and map stems. Route display labels
directly to game_texts and string_table. Remove those unused stop
functions from outside. This remains a presentation operation and
does not modify the live rules of the headless simulation.

Both tests passed in the interpreter in fixed and float. They check
resource, type, ability, tech and faction names, fallback language,
untouched source names, one-based player numbers, explicit and escaped
keys and map stems on both path styles. The native UI caller remains.
Use this helper on the client display copy when that caller switches.
