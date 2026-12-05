# Universal AI — Stage 14a strategic treaty effects and explicit requests

Parent: 0f2bae7ba0c3796ed1262b33acc06100fb5dc4c8; branch feature/universal-ai-20261204.

## Delivered
- StrategicGame owns all five symmetric treaty effects, actual peaceful movement and battle admission, bounded border-connected trade income through treasury, and shared policy defensive alliance response. No duplicate diplomacy state. Trade income is an authored commerce yield (not arbitrary resource transfers); requires declared resource and live territorial route.
- Current-seat `strategic_diplomacy` queues offer/accept/reject/cancel/break/war. Persisted one request per faction pair; oldest ready request processed at one round boundary, max one command; explicit recipient consent or AI utility only; no human auto-turn. Minimum durations and active truces fence termination and war. Shared policy clears incompatible treaties on defensive war and respects active truce.
- Persist exact modifiers including reputation/decay, treaty dates, truce, requests and last events; old schema-1 relation shorthand remains. Movement classifies peaceful transit vs conquest; protected guests prevent mixed battles. Treasury and treaty state commit together before existing income step. Documentation, example, MCP registry and catalog/skills updated.

## Verification
Feature implementation only by owner request. Native build, policy tests, actual trade/passages, campaign save/load and UI/MCP acceptance NOT RUN. No merge. No claim that arbitrary asymmetric vassalage, per-item resource exchange, network-authenticated diplomacy or automatic guest withdrawal is implemented; those were not part of the symmetric AI treaty adapter. Existing guests may leave after termination, not forcibly teleported.

## Next
Audit remaining feature gaps and complete explicit campaign trade deals or wider owner integration if required; only after functional scope is closed, return to full QA, deterministic save/load, layer/catalog, MCP and Mac acceptance. Keep current CI results separate from new HEAD.
