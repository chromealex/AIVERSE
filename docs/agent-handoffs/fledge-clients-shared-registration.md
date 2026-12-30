# System registration for shared actor and grid matches

Implementation 1b7e5082ab.

Base `a980145c95`. Latest progress before landing was 31.3% switched and 56.0% written.

Compared the nested callbacks in `engine/sim/SystemRegistration.h`, signed character damage in `engine/game/SharedMatch.cpp` and sight dispatch in `engine/game/fledge/MatchSession.cpp`. The match owns a registration with closures for characters, damage, line of sight, results, commands, minimum version, pool count, save and hash. `game/system_registration.fdg` has no actor dependency. `game/outside.fdg` leaves the existing archive and hash dispatch available to external hosts. `game/shared_match.fdg` asks the local provider for a character's feet and raises both endpoints by one for the chest ray. Without a local registration the existing script.SIGHT path remains.

The registration is outside `game/crossing.fdg`. The historical translator excludes systems from core fields in `tools/fledge/game_translator/glue.py`. Its README names the maintained game modules as authoritative and prohibits overwriting them with the original translation. No regeneration or generated C edits were performed.

Pinned Fledge checked `nemi_game_fdg.fdg` in default and float modes, and `game/actor_run.fdg` in default mode. Initial checks caught an identifier collision with the call module and an accidental packet helper rename, both corrected. Linked `tests/fledge/modules/system_registration_test.fdg` passed 3/3 in each mode with the filter `shared registration`. Fake callbacks checked healing and damage, chest positions, order ownership and arguments, archive failure, hash, pool count and minimum version. Every crossing word matched before and after registration, and the callback still worked after refreshing from the old words.

No native binary, C export generation or full actor integration ran in this stage. Next compare the combined match and both save directions with native, then include the C and C++ syntax checks in the coordinated generation run.
