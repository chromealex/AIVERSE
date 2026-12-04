# Universal AI — Stage 10a reversible creation

Parent: f6f82cfd6369982dd274059149ce0f69f3cacc9c; branch feature/universal-ai-20261204.

## Delivered
- Native Workspace routes new validated ai/<safe-name>.json through existing Studio Asset History publisher after project lifetime/CAS checks and graph/project writer locks. Records a forward exact document-presence transition, not an empty JSON file. Undo removes only the expected graph bytes; Redo creates without clobbering an occupied destination using the existing ProjectDocumentJournal create-only path. AI creation uses owner read/write permissions and refuses changes to this mode.
- Coordinated journal format 7 (base 4/5) carries one explicitly tagged presence transition and the current/next Asset History checkpoint. Durable pending marker precedes removal; recovery verifies exact before/after presence and rolls back through the same transition helper. Inner create-only journal is recovered first. Checkpoint version 2 records presence and fingerprints the absent graph as JSON null when the history cursor is before creation. Legacy version 1 and coordinated formats 1–6 remain readable.
- All targets are restricted to exact ai/<safe-name>.json. Symlink/nonregular/occupied paths and changed bytes fence the transaction. The generic document journal refuses unconverted reversible-presence edits. Asset History individual Undo/Redo supported; mixed or multi-step agent batches containing creation are refused rather than pretending they are existing-file edits. The ai/ directory may remain empty after Undo. No automatic discovery of arbitrary native-code references to a graph.
- Existing saved AI replacement history retained. Standalone MCP still uses guarded non-history writes; Studio-linked MCP shares the publisher. UI and skill updated.

## Verification
NOT RUN by feature-first instruction. Native compilation, first-create/undo/redo after reopen, crash at each pending/inner/ready/commit boundary, occupied targets, permission/symlink refusal, later replacement then undo, branch truncation, legacy checkpoint decode, linked MCP and Studio acceptance pending. No PASS or merge claim.

## Next
Complete standalone history strategy, robust graph/asset selection refresh after undo, production navigation/event/interaction/capture bindings and playable examples. Then run full native, Studio, MCP, performance and merged-tree Mac acceptance.
