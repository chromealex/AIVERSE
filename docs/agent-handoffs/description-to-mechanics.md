# description-to-mechanics

Owner: agents. Branch: `5.2.0`. Tested commit: `4f1377c85`.

**Done.** Reads a description in Russian or English, chooses among 20 effects and five triggers the engine has, writes the rules and plays the match with and without them. No code is generated. Systems and components named in the answer are compared with the access the engine declares for its systems.

**Files.** `engine/playtest/MechanicComposer.h`, `engine/game/MechanicTrial.h`; document `docs/mechanic-composer.md`, skill `aiverse-mechanic-composer`, page `demos/mechanic-composer`.

**Checked.** Tests `mechanic*` and the operations over MCP: `docs/evidence/description-to-mechanics-520.json`, `docs/evidence/systems-520-studio.json`. Run on Linux x64 with gcc and in Chrome. The page ran cold, warm and as a phone, frames looked at.

**Not checked.** Metal, phones, Windows, arm64. 

**Limits.** A word matcher, not a language model; balance is not judged.

**Next.** Mac check through the coordinator, then the item goes out with 5.2.0.
