# Library demo card and tactics startup

Base `cf3db29a52`, implementation `c7e9c26612`. Integrated progress.py reading was 31.4% switched and 58.6% written.

`engine/fledge/game/library_cards_turns.fdg` follows `examples/native/libraries/CardsTurnsConsumer.cpp`. The caller supplies the normalized GameplaySettings document to `initialize(x,document)`. The card file overrides the configured variants as in CardGameConfigured.h. Six decisions use the priority seat's view, legal-action check and card_game.act. The tactics bot uses the active unit's team view on the hex grid and the same PCG stream for the first command. Both games use the existing Fledge bot and simulation owners.

The definition and state codecs follow CardGamePersistence.h and TacticsPersistence.h, including repeated map IDs, stack references, ordered initiative and the distinction between record headers and hashed bodies. The projection is changed only after both matches succeed.

Temporary C++20 probes linked the original consumer against the deterministic and float libraries. Both modes agreed on the three scalar checksums and both records (570 and 147 words). The default combined state hash was 2039535311603523574. With starting hand 3, bot depth 1, health 12, round limit 23 and minimum hit chance 100 it was 2607977804379095663. `tests/fledge/modules/library_cards_turns_test.fdg` matched both complete payloads and all scalars for both configurations in Fledge 7e23e18aa9 JIT, 2/2 deterministic and 2/2 float. No failures. These codecs cover the embedded sorted definitions only. The full library_demo startup and release timing remain integration checks.
