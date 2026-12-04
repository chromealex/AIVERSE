---
name: aiverse-diplomacy
description: Relations from decaying modifiers, treaties with truce and break penalties, defensive alliances that join wars, deal evaluation and a strategy advisor for AI factions.
---

# Diplomacy and strategy AI

Header: `<aiverselib/mechanics/Diplomacy.h>`. Library catalog id `diplomacy`, CMake target `AIVERSE::lib_diplomacy`.
Capability area T3 in `docs/capability-status.json`. Tests: `tests/libraries/policy_mechanics_tests.cpp`.

Deterministic policy: Fixed/integer math, ascending ids, strictly increasing ticks; repeated or invalid input returns nullopt and leaves state untouched. Works in any project: the owner reports facts and applies outputs.

## Use

1. Each turn `stepDiplomacy(config, state, turn, commands, facts, values)`; commands add factions, modifiers, proposals, breaks and war declarations.
2. AI factions accept a deal when `dealUtility` >= 0 (relation, power, threats, value of items).
3. `adviseStrategy(state, config, facts, faction)` gives a stance and proposals for the AI turn.
4. Persist DiplomacyState (kind 217).

## Limits

No espionage or vassal tribute flows; the economic value of items comes from the owner.

## AI treaty-only integration

Behavior's `BehaviorTreaty.h` uses this package's existing dealUtility and prepares an ordinary DiploCommand::Propose at the owner's turn boundary, with exact offer/revision and bilateral AI authorization/utility revalidation. No forced accept, resources or directional treaty support. The existing owner advances stepDiplomacy once and verifies Accepted events; quoting does not mutate diplomacy. Native and treaty-specific policy acceptance NOT RUN.

## Strategic campaign owner (stage 14a, source)

StrategicGame optionally binds the shared policy once per campaign round. Five symmetric treaties have owner effects: conquest protection, peaceful passage, border-connected commerce income and defensive alliance. Explicit current-seat requests and recipient consent use strategic_diplomacy; no implicit human acceptance. Break/war enforce minimum terms and truces, exact reputation modifiers persist in campaign JSON. Shared defensive war clears incompatible treaties and does not override an active truce. General goods transfer and vassalage are separate scope. Native verification pending.

## Campaign payments (stage 14b, source)

Campaign owner validates all gross debits against treasury snapshots, commits bilateral transfers atomically only on accepted deal, persists recurring obligations and receipts. Directional vassal offer requires recurring subject-to-overlord tribute and single-level hierarchy. Shared diplomacy policy still owns treaty state; canonical break/war removes obligations. Native acceptance deferred.

## Studio campaign sandbox (stage 14c, source)

AI Graph → Campaign diplomacy exposes canonical campaign state and reviewed-token actions through strategic_campaign_state/apply. Local owner only; exact version/seat, no direct resource writes, explicit save JSON export. Built UI and native acceptance pending.
