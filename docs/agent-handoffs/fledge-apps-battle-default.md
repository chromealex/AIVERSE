# Build hosted battles without the obsolete native steering call
Apps, claude/project-thread-85kgdi.
Implementation ef61604c0a.


Compared apps/battle/UnitBattle.cpp and tests/net_mobile/battle_tests.cpp
with game/battle_bot.fdg and the 21-case Fledge suite. Native steering
still calls the removed directControlBotCommand. The native harness stays
available to the editor. The standalone battle target and tests now work
with a native server and netbot. NEMI_FLEDGE_NETWORK=ON still selects all
three. For auto selection use a pinned checkout, deterministic desktop
Darwin or Linux, no protection or native project. NEMI_FLEDGE_BATTLE=OFF
opts out of automatic selection. The old native unit target still cannot
build against the removed GameCore method.

Root macOS x86_64 build with FLEDGE and NEMI_FLEDGE_NETWORK=OFF verified
battle.c and no nemi_game or nemi_battle_units linkage, plus C++ server.
The first compile caught a concurrent invalid write in map_grid. After
the fix nemi_battle built, fledge_battle_cli and nemi_battle_tests passed
2/2 (21 named scenarios checked against the native source). The dedicated
battle AUTO fixture, combined network configure and headless AUTO passed.
No full server rebuild. Next replace the Bunker Wars acceptance target.
