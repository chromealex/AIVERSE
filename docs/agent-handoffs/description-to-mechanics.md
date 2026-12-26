# description-to-mechanics

Owner: agents. Branch: `5.2.0`. Tested commit: `4f1377c85`.

**Done.** Reads a description in Russian or English, chooses among 20 effects and five triggers the engine has, writes the rules and plays the match with and without them. No code is generated. Systems and components named in the answer are compared with the access the engine declares for its systems.

**Files.** `engine/playtest/MechanicComposer.h`, `engine/game/MechanicTrial.h`; document `docs/mechanic-composer.md`, skill `aiverse-mechanic-composer`, page `demos/mechanic-composer`.

**Checked.** Tests `mechanic*` and the operations over MCP: `docs/evidence/description-to-mechanics-520-utf8.json`, `docs/evidence/description-to-mechanics-520-studio.json`. Run on Linux x64 with gcc and in Chrome. The page ran cold, warm and as a phone, frames looked at.

**Not checked.** Metal, phones, Windows, arm64. 

**Limits.** A word matcher, not a language model; balance is not judged.

**Next.** Mac check through the coordinator, then the item goes out with 5.2.0.

**CI.** Run 51433133696 on `521ce39ab`: 1 of 1102 tests failed with MSVC, `mechanic_mcp`, which wrote Russian rules in the code page of Windows.
It writes UTF-8 now; the failure and the fix were reproduced with an ASCII locale on Linux. Not run on Windows again yet.
