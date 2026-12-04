# Universal AI stage 7a — isolated Studio graph adapter evidence

Date: 2026-12-04. Isolated Node v22.16.0 and TypeScript 5.8.3 (not the full repository's pinned dependency tree). The following exact Git blob hashes were verified against the branch after copying the files into an isolated repository-relative layout:

| Source | Git blob SHA |
|---|---|
| apps/studio-web/src/graphs/aiGraphProjection.ts | f052140bea3a8adf109f4f050e247519f58766f9 |
| apps/studio-web/tests/aiGraphProjection.test.mjs | 9d72c58f37a5a40022027c75a4cc5d092b80b618 |
| apps/studio-web/src/graphs/graphFramework.ts | b70d0a6c1126f080b10f0411cea421ee201cb286 |

Executed from equivalent Studio web root:

~~~sh
tsc --noEmit --target ES2022 --module ESNext --moduleResolution Bundler --strict --noUnusedLocals --noUnusedParameters src/graphs/aiGraphProjection.ts
node --experimental-strip-types --test tests/aiGraphProjection.test.mjs
~~~

Both exited zero. Node TAP: 5 tests, 5 pass, 0 fail. Covers bit 63 and positive/negative fact links, HTN method/task projection, immutable BT reparent, stable action IDs, visible bounds/duplicate refusal, leaf insertion/deletion with index remapping and invalid root/composite refusal.

NOT RUN: full React/TypeScript/Vite build, actual Studio panel interaction/captures, native Workspace C++ build, built-server `ai_graph_mcp_stdio`, `tools/mcp/audit_registry.py`, saved-asset history, native gameplay graph binding, catalog generator/check and merged-tree Mac quick gate. Local `git ls-remote` failed with DNS resolution error for github.com. GitHub connector writes succeeded. No complete source checkout or full acceptance claim.
