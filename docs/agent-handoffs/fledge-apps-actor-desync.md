# Actor desync sections

Implementation fe6dc8be1f.

Base a61ced065e. Progress 31.3% switched and 56.0% written.

GameCore.cpp marks game.hostSystems before ActorModule.cpp feeds
content, the packed character state and optional systems into Hash.h.
The old Fledge path updated only the running FNV value and supplied
no typed words to headless_desync. The new report test first failed
with a missing section. Standalone actors now open that section. Grid
matches already open it. The actor checksum writer forwards the same
integer widths, numeric bits and length-prefixed bytes on the sectioned
pass without changing the order of the normal pass.

Both numeric modes passed 5/5 map host tests and 4/4 existing desync
tests in the interpreter. Compared the actor section to the direct
checksum in both arena and mixed configurations, then changed only
actor health. Fixed mode also checked the existing native report
fixtures. Both nemi_game_fdg.fdg and game/headless_cli.fdg passed
fledge check in default and float. No native build ran. Compare newly
recorded mixed reports against the native CLI after regeneration.
