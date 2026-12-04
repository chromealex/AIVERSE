# Universal AI — Stage 12b pinned policy gameplay

Parent: 1201c440ad9dc84b5073653eacf9f9301780706e; branch feature/universal-ai-20261204.

## Delivered
- Waypoint Laboratory now includes a fourth agent using the existing Learned ECS decision channel, shared AI budget, actual observed route progression and same GameCore command owner. Both passable destination actions are scored; the explicit route owner rejects out-of-order commands. No fallback planner or direct transform mutation.
- Shared GameCore delivery accepts explicit Planning or Learned channel with existing dispatch arbitration and exact owner receipt. Runtime diagnostics expose learned input, eligible mask, feature vector and canonical pinned model hash.
- Sample model and two **synthetic authored** training examples included. The model was derived offline by the equivalent integer perceptron loop (8 epochs, rate 10); not captured gameplay or held-out accuracy. Canonical model hash 11890929224804131958. Runtime config pins the exact document and identity; published models can be copied into immutable setup, not hot loaded. Learned predictions excluded from teacher capture.
- Existing native waypoint fixture extended to four agents and learned diagnostics. Skill/catalog/manifest updated.

## Verification
Source only. Previous HEAD 0359c0f6 CI run 47414978515 cancelled; parent 1201c440 run 47415511403 queued when inspected. Native/Studio/MCP builds, actual route and four-agent acceptance, model restore and training/export remain NOT RUN. No merge or strategic treaty integration claim.

## Next
Strategic treaty owner integration remains; then stabilize HEAD and run native/TS, catalog generation, MCP, full CTest, performance and mandatory merged-tree Mac acceptance.
