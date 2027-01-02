# JSON tool numbers

Base 7e61aefff2. Registrations 70fe84424e and ce0bc89aeb. Implementation
89c843f7cc. Shared progress measurement 31.4% switched, 59.3% written.

## Native comparison

In engine/data/Json.cpp, numberText preserves arbitrary input and
toDouble uses strtod for every number. Only other kinds return the
caller's default. The former game_document reader rejected numeric
prefixes and returned zero on overflow. node_values could report infinity
even for malformed input without a number.

The decimal prefix reader moved out of model_draft into number_prefix.
The model cursor still consumes exactly the matched decimal span.
game_document handles leading whitespace, signed special values and
hexadecimal significands with nearest-even rounding through subnormals.
game_rows retains its short-number fast path and delegates the rest to
the decimal reader for already scanned JSON. node_values uses the shared
decimal writer and reader. mechanic_plan and game/mechanic_trial use the
same document conversion. JSON source syntax itself remains strict.

## Checks

Linked tests/fledge/compare/old_sums/json_prefix.cpp with the original
engine/data/Json.cpp, engine/core/Fixed.cpp and the existing Fledge
archive in both numeric modes. Both runs agreed on the 23 binary64 bit
patterns in tests/fledge/modules/json_prefix_test.fdg and checked NaN,
embedded NUL and the default for non-numbers. The first interpreter run
caught an increment followed by a semicolon. After correction, the pinned
interpreter passed the two json prefix tests in each mode. A separate
entry importing game_document_test, model_draft, node_values and
mechanic_plan passed 33/33 in each mode. Both runs were repeated after
widening the exponent accumulator.

No generated refresh or full build. NaN payload and locale-specific
behavior were not compared. Json.cpp and Json.h still lack complete
evidence for Ready. In particular, audit the C++ schema, lint and prune
callers relying on thread-local JsonAccessLog before switching those
readers to the explicit log.
