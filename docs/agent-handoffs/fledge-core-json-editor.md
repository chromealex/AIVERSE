# Observing editor rule reads

Base a3b96dceb2. Registration 0d5b154f75. Implementation 4e54790433.
Shared progress 31.4% switched, 59.3% written.

## Scope

Compared Json.cpp, Json.h, apps/editor/core/SchemaOps.cpp and CheckOps.cpp
with apps/editor/fledge/HeardKeys.cpp and the Fledge loaded_rules reader.
game_listener.open takes resolved rules and a map. loaded_rules.observe
passes this reader through the same validation, rules_game and raid reads
as the ordinary editor loader plus the map raid and grid field readers.
Every rules_doc question in that session is captured automatically.
Errors retain the partial trace for diagnosis. A second session owns its
own arrays. The editor package links to game_document and game_access.

game_listener.unread, collect, page and prune reuse heard_keys. Schema
collection combines multiple sessions in sorted sets. Pruning checks typed
defaults against loaded values before changing the raw document, removes
in reverse row order and returns original values in forward order.

Also corrected game_data.indented. All negative steps use compact write.
As in JsonText::written the estimate caps the step at 64 while actual
multiline output preserves a larger requested indentation.

## Validation

- Built only tests/fledge/compare/old_sums/json_editor.cpp with Json.cpp,
  Fixed.cpp and HeardKeys.cpp plus the existing engine and editor Fledge
  archives. Fixed and float reproduced the original editor_ops.cpp fixture.
  Both readers suggested health for types.a.helth, listed health, range and
  speed under types.*, identified health as undocumented, removed speed=1
  from a and b and preserved range=2. Native checks also covered negative
  indentation and an extreme positive step on a scalar.
- The initial 72-space test fixture fit on one line by design. A nested
  object exercises multiline output. Pinned fledge test --interpret on
  apps/editor/fledge/loaded_rules.fdg passed 49/49 in each mode including
  the failure trace, mixed defaults, member iteration and numeric spelling.
- fledge check passed engine/fledge/game/resource_goal.fdg and the editor,
  nemibuild and programs root entries. Existing f32 precision warnings
  remain in editor and programs. No full build or generated refresh here.

## Remaining boundary

Do not replace the native editor operations which run Simulation::setup
over a wider loader. The Fledge editor listener covers loaded_rules and
its observed books. Direct data.member calls outside those books do not
implicitly register with a thread-local log. Their callers still need to
be routed through the same observed document when consolidating the full
map and simulation setup. Arbitrary NaN payloads and process locales in
Json::toDouble were not established. Json.cpp and Json.h stay outside Ready.
