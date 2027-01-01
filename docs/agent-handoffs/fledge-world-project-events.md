# Lua event arguments for project callbacks

Base fd521b024f. Implementation 4bfaf51ea6. Regression tests 9a590e4688.
Last shared progress.py 31.4% switched and 59.1% written.

game/project_events.fdg projects rule_scripts.event_of into a fresh record
for each invocation. Compared ScriptEngine.cpp pushEvent and pushSimEvent.
Named callbacks get role-specific handles and fields. Generic events retain
the raw value and optional other handle. Invalid handles stay absent even
when zero is valid. The new transient Event.has_text distinguishes an empty
message from no message. The existing dispatch still resolves entity types,
owners and optional resource names. No stored state layout changes.

Compared tickAreas and tickFieldHooks separately. Area records omit player
and tick. Field records use the field definition to preserve the value type
even when the numeric value is zero.

## Checks

* With Fledge 7e23e18aa9, project_events_test passed 3/3 in deterministic
  mode and 3/3 with float. Includes invalid killer ownership, critical hits,
  handle generations, independent tables, bounty victim ownership, chat,
  invalid message indices, both area directions and both grid value types.
* Ran a native arm64 triggerlab copy (seed 1, workers 0, two seconds).
  A start handler spawned a footman for player 1 at (12,12), applied
  damage without a source and sent a message to player 1. Assertions in
  spawned, damage, message and on_area('west','enter',fn) all ran. The
  callbacks logged 11, 12, 13 and 14 in order. Checksum f69e6c57397b9506.
  A first probe used the Fledge registration name on_enter in Lua and
  omitted the message player. Correcting both produced the reference above.

The host registration and lifetime of the argument inside the VM are
separate integration work. Compare the full fixture after that integration.
No Ready or generated file changes here.
