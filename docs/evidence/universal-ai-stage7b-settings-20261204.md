# Universal AI stage 7b — focused runtime settings evidence

Date: 2026-12-04. Isolated local TypeScript/Node check; the entire repository was not checked out. Exact Git blob hashes computed with git hash-object locally and compared to GitHub:

| Source | Git blob SHA |
|---|---|
| apps/studio-web/src/graphs/aiRuntimeSettings.ts | f4231ed9420b35d289bd9b77550e7a2d49fd9017 |
| apps/studio-web/tests/aiRuntimeSettings.test.mjs | dbbe4451270284d7542b49bce09747bbf44f6891 |

Executed in equivalent isolated Studio root:

~~~sh
tsc --noEmit --target ES2022 --module ESNext --moduleResolution Bundler --strict --noUnusedLocals --noUnusedParameters src/graphs/aiRuntimeSettings.ts
node --experimental-strip-types --test tests/aiRuntimeSettings.test.mjs
git hash-object src/graphs/aiRuntimeSettings.ts tests/aiRuntimeSettings.test.mjs
~~~

TypeScript exited zero; Node v22.16.0 TAP reported 4 tests, 4 pass, 0 fail. Checks: legacy assets remain opt-in, immutable shared/capture settings roundtrip, integer syntax and range refusal, aggregate budget and adapter minima, unique capture labels and explicit disabling. The two hashes match uploaded files.

NOT RUN: C++ authored settings loader/setup and shared runtime fixture, expanded schema preflight, common graph facade, built MCP stdio/registry audit, full Studio typecheck/build/WebView and captures, saved-asset history, production game host, catalog generator/check, merged-tree Mac quick gate. Local git ls-remote failed Could not resolve host: github.com; GitHub connector operations succeeded. These are isolated TypeScript tests only.
