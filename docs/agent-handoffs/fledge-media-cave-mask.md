# Unsigned cave trial filters
Media, claude/project-thread-85kgdi.
Implementation ec7bfbc90e.


The module sweep reported FDG0006 in game/cave_trials.fdg:123 for both
modes. Give both arms the CaveWalker u32 type. Preserve the full mask and
the conditional draw in the original comparison. No runtime change.

On Fledge 7e23e18aa9, fledge test game/cave_trials.fdg passed 23/23
from engine/fledge, also 23/23 with --feature float. Both tests retain
the four GCC C++ reference digests per mode from fledge-media-nav.md.
No new GPU, motor or Studio checks. Next finish the module sweep and
review remaining native reference differences. Progress 31.3% switched,
58.3% written.
