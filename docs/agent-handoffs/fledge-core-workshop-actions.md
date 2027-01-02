# Workshop command admission

Implementation 802d3e7cc8.

Base 60fc6154bf. Progress was 31.3% switched and 55.6% written.
Compared ProjectActions.h with game/workshop_actions.fdg. The common
rule_scripts.give code still validates unit selection, arguments, price
and cooldown. Project handlers may receive that validated command before
the script table conversion loses sequence and tick. The workshop cursor
only changes after successful dispatch. Unrelated point and target slots
are cleared. Other rule callbacks retain their original interface.

The first test assumed declaration order, while script_commands.read sorts
command IDs. Corrected the fixture. The pinned compiler then passed both
filtered tests in each numeric mode. Covered the nine-byte schema, forged
flags, zero sequence, duplicate, nonpayment on refusal, unauthorized unit,
point conversion and rollback. Next connect the three action owners and
check the actual workshop with the native build after the quiet period.

Tool terminology for the local port stages since 070e654eea: the default
fledge test compiles in memory. Earlier mentions of interpreter tests
refer to these direct runs unless --interpret was explicitly supplied.
They were not native release builds.
