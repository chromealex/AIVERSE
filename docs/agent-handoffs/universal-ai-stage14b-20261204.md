# Universal AI — Stage 14b campaign resource deals and tribute

Parent: 87f2880cb1edc7d8073d57dba0f6cd683f882c6b; branch feature/universal-ai-20261204.

## Delivered
- `StrategicTreatyEconomy.h` bounded payment terms and atomic gross-debit/overflow-checked settlement against existing Fixed treasury. Explicit `deal`/`endDeal` operations, one-time and 1–100 installments, actual finite-term AI utility, exact human consent. Existing obligations processed in stable pair order at round opening before new decisions; signed terms and treasury commit at existing owner barrier. No duplicate treasury.
- Directional vassal offer: proposer overlord, subject recipient, mandatory recurring tribute. Flat hierarchy, one parent, no cycles/chains; canonical treaty controls peaceful passage/protection and lifecycle. Ordinary default terminates; tribute defaults recorded and next round retried without arrears. War/break terminates associated obligations. Full terms, remaining counts, hierarchy and payment receipts persist; resource names validated on load.
- Existing MCP strategic_diplomacy schema and docs updated. No genre-specific code in shared AI policies.

## Verification
Feature-first per owner instruction. Compile and tests NOT RUN. No merge or production acceptance. Choices: no arbitrary resource inventory trading, debt, automatic annexation/forced vassalization or vassal war propagation; explicit authored tribute and flat hierarchy. One active recurring contract per pair. Shared trade yield remains separate. Current CTest expectations from prior stages need review at QA.

## Next
Native Studio diplomacy authoring/inspection and remaining functional gap audit, then full tests and fixes.
