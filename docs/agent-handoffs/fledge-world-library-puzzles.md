# Library demo puzzle startup

Base `449112eeae` on top of `198fb1a974`, implementation `ee5cce7f88`. Latest integrated progress.py reading was 31.4% switched and 58.6% written.

## Scope and comparison

`engine/fledge/game/library_puzzles.fdg` implements `examples/native/libraries/PuzzlesConsumer.cpp`. Call `library_puzzles.fill(x)` for the puzzles part of libraryActionBotsConsumerExample. It loads the three inline levels through puzzle_levels and gives the shared puzzle_bot level-2 preset parameters and a private PCG stream seeded with (42, 1).

- Match-3 calls begin, hint policy and play, stopping on win or after three moves. The sample wins on move 2.
- The Sokoban bot reaches the goal with two pushes. The record includes both prior positions. This fixed level requires no undo or redo.
- Sudoku searches for a second solution within the native 20,000-node budget, resets to the givens, and applies one hint through puzzle_rules.

The body hashes exclude both the uint32 version and uint16 kind as in PuzzlePersistence.h. Both this consumer and `game/library_encounter.fdg` now use stored_bytes.stored for the NativeBytes prefix and refusal of invalid lengths. The encounter hash still includes the kind.

## Evidence

Independent C++20 probes in deterministic and float mode called the original libraryPuzzlesConsumerExample on an empty NativeState. Both reported `mechanics.puzzles_hash` 7372090850780112835. The three arrays had 132, 68 and 36 words. `tests/fledge/modules/library_puzzles_test.fdg` checks every byte against the probe, the hash, preservation of a prior scalar and repeatability.

On Fledge 7e23e18aa9 the staged JIT passed all 5 library_demo, library_encounter and library_puzzles cases in each numeric mode. A separate filter for `bytes come back` passed 2/2 per mode including stored_bytes malformed and empty inputs. No failed checks in this stage. Full project dispatch, the remaining startup consumers and whole-run performance await integration.
