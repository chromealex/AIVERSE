# Universal AI stage 7c — isolated editor adapter evidence

Date: 2026-12-04. Isolated Node v22.16.0 and TypeScript 5.8.3. All seven files below were verified against the branch by local git hash-object and GitHub blob SHA:

| Source | Git blob SHA |
|---|---|
| apps/studio-web/src/graphs/aiGraphEdits.ts | 0325a6310ced6dbb60889b7785f384b711b238e1 |
| apps/studio-web/tests/aiGraphEdits.test.mjs | ab2f58bc7388e590ef563853e6a49ce1cb1ed2be |
| apps/studio-web/src/graphs/aiGraphProjection.ts | f052140bea3a8adf109f4f050e247519f58766f9 |
| apps/studio-web/tests/aiGraphProjection.test.mjs | 9d72c58f37a5a40022027c75a4cc5d092b80b618 |
| apps/studio-web/src/graphs/graphFramework.ts | b70d0a6c1126f080b10f0411cea421ee201cb286 |
| apps/studio-web/src/graphs/aiRuntimeSettings.ts | f4231ed9420b35d289bd9b77550e7a2d49fd9017 |
| apps/studio-web/tests/aiRuntimeSettings.test.mjs | dbbe4451270284d7542b49bce09747bbf44f6891 |

Executed in equivalent isolated Studio root:

~~~sh
tsc --noEmit --target ES2022 --module ESNext --moduleResolution Bundler --strict --noUnusedLocals --noUnusedParameters src/graphs/aiGraphEdits.ts src/graphs/aiGraphProjection.ts src/graphs/aiRuntimeSettings.ts
node --experimental-strip-types --test tests/aiGraphEdits.test.mjs tests/aiGraphProjection.test.mjs tests/aiRuntimeSettings.test.mjs
~~~

TypeScript exited zero. Node TAP: 13 tests, 13 pass, 0 fail. New suite (4/4) checks exact high-bit GOAP facts, contradictory relation refusal, action IDs, immutable edits, repeated ordered HTN subtasks, root and method orphan refusal. Existing projection (5/5) and settings (4/4) regressions passed in the same run.

NOT RUN: C++ BehaviorDiagnostics compilation and shared-channel runtime fixture, full React/Studio build and visual acceptance, actual hosted runtime inspection, MCP stdio/registry audit, catalog generator/check, saved graph history, production game host or Mac merged-tree gate. Local git ls-remote failed DNS resolution of github.com; GitHub connector operations succeeded. No complete checkout or full release claim.
