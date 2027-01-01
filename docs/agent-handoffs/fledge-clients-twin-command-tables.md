# NativeLua command tables and hook results

Base 1e3d3999dd merged at 14c4eddacc. Implementation 6246bc2cc3.
Latest progress.py reading 31.4% switched and 59.1% written.

## Native comparison

NativeLua.cpp pushCommand creates an ordinary mutable table with seven
integer fields (including the signed packed target), three fx coordinates
and two one-based integer lists. Each call receives a fresh copy.
LuaTwin::command and tick ignore the results. scriptCommand defaults to
false on nil or failure. filterCommand defaults to true on nil or failure.
The first return value is decisive, including zero, empty text, tables
and fx zero as true. The existing Fledge _invoke already matches this.

Built tests/fledge/compare/old_sums/twin_command_tables.cpp against the
x86_64 deterministic nemi_livepatch_object_tests libraries. The C++ twin
returned 0 from the probe, printing 1 27 51 24 2 00011110 11011111 and
exactly two expected errors from deliberately failing hooks.

## Changes and tests

game/twin_tick.fdg keeps the lazy direct lookup on unmodified rows.
A non-integer key on a pristine array yields nil. A computed key can
edit the original row and then replace it. The outer read must see the
edited row, while the next read sees the replacement. game/twin_syntax.fdg
handles optional fields, nested lookups and length on the selected item
or an alias. Simple #c.args and #c.units still avoid constructing a table.
The syntax and discarded-body checks now reject malformed fields and
unbound indexes. Unknown but legal field names belong to runtime lookup.

With the previous dispatcher the new tests failed on integer expected
and unsupported command field. The truth defaults already passed.
Pinned JIT passed 34/34 deterministic and 34/34 float across twin_commands,
twin_command_tables, twin_copies, twin_redefine, twin_syntax, twin_orders and
twin_bridge. No changes to state registration, command scheduling or Ready.

Next run the combined command and state changes against the compiled
host. Native float and the compiled standalone were not run here.
