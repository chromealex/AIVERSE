# Headless actor documents and view-only selection

Plan ac6ef51f99, implementation 06431f4fbe on 31dd29c8bf.

ActorRunner.h passes the documents returned by actor::readProject to setup
without embedding loose scripts. On a shared actor and grid map the previous
Fledge path rewrote the rules with extra script sources. Even a view file
changed the first tick in the fixed comparison (native 3872753653245306886,
standalone 14320800712588531915).

game/headless_actor.fdg now preserves those documents. For a declared user
chunk with no embedded source, retain empty user state and the native missing
source diagnostic. Explicit bindings and already embedded sources use their
existing loaders. Ordinary grid loading stays separate. AUTO accepts view-only
actor projects. Keep actor simulation scripts out of automatic selection until
their loading contract is verified.

The first draft nested an optional in a fallible return (FDG0006). Reusing
headless_rules.Selection fixed it. The initial negative CMake fixture rebuilt
the wrong project. After correcting that setup, tests/tools/fledge_headless_data.py
passed including a same-mtime replacement of a view script with simulation code.
The focused actor suite passed 386 checks per numeric mode. A combined run
including career, progression, pending moves and region archives passed 398
checks per mode.

Run tests/tools/fledge_headless_actor_content.py with the standalone binary
and --native pointing to the original C++ runner. Repeat with --float and the
two float binaries. On Mac arm64 Release, both directions of save exchange,
verification and tick 20 matched for loose, stored and split inputs. Shared
seed 7 view and missing source cases also matched byte for byte, including
after replacing the loose file before resume. Checksums in that order were
9074496246277048313 and 6320791823382133615 in fixed, 18228577992136597985
and 8251407604373878063 in float.

For the shared view fixture with an error-only view file, run --seed 7
--max-seconds 120 --quiet. Eight alternating pairs after two warmup pairs,
2400 ticks per run. Median simulation 11 to 7 ms in both modes. Median
process time 27.69 to 13.43 ms fixed, 27.77 to 13.80 ms float. Original
C++ baseline from 257968fad3. Next check protected content policy separately
before expanding AUTO to protected projects.
