# Twin selection in sibling folders

Implementation 5656080ef8.

LuaTwinParity.h compares filesystem paths one component at a time.
With an original income.twin.lua in a and a diverging edit in a.b the
native reference passed all 42 ticks. The old Fledge runner chose the
edit and diverged at tick one. The final full-string sort incorrectly
compared the slash against a dot. Keep sorted traversal at each level
and register only the first source for each module as it is discovered.

The extended Income test reproduced this failure on the earlier Skirmish
binary. The rebuilt Strategy fixture passed Income, CLI and Strategy.
Progress 31.3% switched and 57.5% written.

Repeated the two-binary Income comparison against the native reference.
All four reports matched including duplicate source selection. Rebuilding
the generic Skirmish fixture also brought its full CTest set to 13/13.
