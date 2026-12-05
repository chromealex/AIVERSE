# Stage 3n — Hospital SDK native preview consumer

Engine source base ac9c8c72832f5f6cf1fadd6e10e91f03cedd1372, branch feature/studio-preview-sessions.

First consumer implementation is in the separate chromealex/AIVERSE-SDK-Hospital repository, branch feature/native-preview-integration, commit 657493737916295ba62896081ab0d9e8dd460a4b.
URL: https://github.com/chromealex/AIVERSE-SDK-Hospital/commit/657493737916295ba62896081ab0d9e8dd460a4b

The consumer provides an explicitly read-only H01 development window with orthographic and perspective cameras on an approved saved map. It uses existing native preview RPC and its actual PNGs, not its own renderer. Camera movement, bounded snapshot extent, local picking and Inspector are implemented in the consumer. Its staging script writes exact preview.html bytes and SHA-256 manifest into a separate development profile; no installation/upgrade manager, native module or release package is introduced.

No engine compatibility pin has changed. Existing Medical SDK dependency baseline is unchanged. No Foundation construction, shift simulation, real facility data or H01 acceptance claimed. Native/TypeScript/browser/GPU and consumer staging tests have not been executed. Next close manager/dependency integration gaps and perform real native builds/acceptance before Hospital owner review. No main merge or catalog publication.
