# Script state serialization and lookup

Implementation f27a9556da.

Previous world implementation 1df8658658. Shared progress 31.3% switched,
57.7% written.

## Native comparison

Compared engine/game/Script.cpp lines 644–817 and 976, Json.cpp fx,
ScriptEngine.cpp timer admission and state flush, and the entity key checks
in tests/game/script_data.cpp. Built a disposable probe on the build
volume using the existing fixed and float libnemi_game and libnemi_lua.
The probe created a Lua state, opened a table with boolean keys,
a negative integer, a one-based index, nested count and flag, an embedded
zero byte and steps. It called the original script::serialize, blobHasKey,
deserialize and serialize again. Both libraries produced the same hex
literal recorded in tests/fledge/modules/script_blob_test.fdg. Only
steps matched at top level. For a table t with t.f=t both libraries
returned a 617-byte lenient result and reported 33 consecutive f keys
followed by the table-depth error.

## Fledge changes

- game/tables distinguishes flag keys from integers and emits false, true,
  ascending signed integers, then strings. The first implementation used
  a bool map key and a u8 cast which the compiler rejected. FlagKey and
  checked byte stores resolve these errors. The serializer now drops an
  over-deep child and patches its parent count. strict_bytes reports the
  full path. The decoder and skip walker use the original 40-level limit.
  blob_has_key stops before a matching value and skips nested tables.
- push_json preserves null holes and rejects exponent forms as Json::fx
  does. The existing nonthrowing script call builder logs the conversion
  error and supplies an empty argument table. Typed tables cannot hold
  arbitrary userdata or functions. State serialization omits deep children
  without emitting a new log from the read-only checksum path.
- game/rule_scripts rejects invalid timer arguments before assigning a
  sequence number. Entity lookup checks generation and keeps false-valued
  keys visible without allocating a table. game/script_moment shares the
  recursive in-place restore helper with disk load. Existing references to
  surviving global and entity groups remain attached.

## Checks

Pinned interpreter script_blob 4/4 and script_moment 3/3 in both modes.
Fixed inline checks for key sorting, damaged bytes and JSON conversion
also passed. No CMake changes. Keep Script.cpp open for VM and remaining
host functions. Consider reporting the first omitted state value at a
script flush boundary without changing read-only hash behavior.
