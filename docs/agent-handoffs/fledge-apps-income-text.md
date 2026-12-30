# Income twin text parity
Apps, claude/project-thread-85kgdi.
Implementation f34ee99959.


tests/tools/fledge_headless_income.py checks concatenating the fixed payout
and formatting a half through tostring. Compared the native Lua runner and
rebuilt root AUTO executable. Uncapped payments agree through tick 42.
The cap first differs at 21 and the edited twin at 1 as expected. Reset,
payload limits, duplicate selection and fledge_headless_income passed.
The importer counts cumulative concatenated bytes. Check long sessions
before claiming Lua garbage collection equivalence.
