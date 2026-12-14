# Client splats: unused private field in Release builds

Base: main at 7d8b7b3cdd. Branch `fix/client-splats-unused-field`, code commit
398b07a4c2cf64b23a5cee92fe92777697588e0f.

## Problem

Commit 0ca3cacdf1 ("Splat scans in the client") added `bool auditReported_` to `ClientSplats`
(`apps/client/ClientSplats.h`). `ClientSplats::runSystem` (`apps/client/ClientSplats.cpp`) reads and writes it only
inside `#if !defined(NDEBUG)`, so in every clang Release build the field is unused and `-Werror` stops the build:

```
apps/client/ClientSplats.h:67:10: error: private field 'auditReported_' is not used [-Werror,-Wunused-private-field]
```

Seen in the Emscripten web build of `aiverse_client` on main 7d8b7b3cdd (GitHub Actions run 49392042770, which built
another branch based on that main).

## Change

- `ClientSplats::auditReported_` is `[[maybe_unused]]`, with a comment that names the reason.
- No behaviour change: the debug access audit and its `NDEBUG` guard are unchanged.

## Test

No automated test beyond the `-Werror` build itself.

CI web and linux-clang builds of target `aiverse_client`: GitHub Actions run 49395647779 on the fork, result pending
at the time of writing.

## Not run

- macOS and iOS (also clang, likely the same warning in Release); the Mac quick gate.

## Next step

Wait for the CI builds; review; squash into main.
