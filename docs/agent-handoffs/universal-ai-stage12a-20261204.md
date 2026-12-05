# Universal AI — Stage 12a frozen model publication

Parent: 0359c0f661cf1da0326f02d9cf5fee5495e2aee3; branch feature/universal-ai-20261204.

## Delivered
- Separate exact safe project directory ai-models/<name>.json with native schema-1 validation, canonical model hash and original-document CAS. ai_model_list/get/validate/set; explicit confirmed publication requires the existing shared Asset History owner, so no untracked model write. Existing graph paths retain graph schema validation, model paths validate model schema. Creation/replacement use the coordinated history journal, individual Undo/Redo and shared standalone MCP owner; history boundary reports kind. No filesystem writes during training or model activation.
- BehaviorModelBinding.h offers stable canonical FNV identity and setup-only installPinnedAiModel after adaptive schema registration. The project supplies exact model document, expected hash and ordered action vocabulary; persistent load validator checks exact weights. No path read during simulation, live weight edits or implicit runtime binding.
- AI Graph panel includes frozen model publication, explicit offline training from pasted Runtime export, validation/hash, and guarded publishing with history. History-version changes fence publishing until explicit reload/new model. Source registry/policy/catalog updated.

## Verification
Source changes only. Previous HEAD PR CI run 47414978515 was queued when inspected; no successful build inferred. Container git ls-remote failed DNS, so full native checkout unavailable. Native/TS/MCP compile, journal recovery, model binding rollback, authoring and offline training integration remain NOT RUN. No strategic campaign richer treaty integration, automatic project binding or merge claim.

## Next
Finish strategic treaty owner and pinned model playable integration as appropriate; prioritize native compilation and fix all accumulated errors. Full catalog generation/check, CTest, Studio/MCP, performance, platform and merged-tree Mac gate before merge. Existing PR remains draft.
