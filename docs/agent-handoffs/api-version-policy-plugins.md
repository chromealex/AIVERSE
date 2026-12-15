# Studio plugin API versioning · 2026-12-16

Owner build, api-version-policy. Continue the 5.0 P0 version owner in
engine/core/ApiVersion.h and the Studio extension work from 7c9351dbf2.
Use the existing plugin.json, native loader, runtime RPC and Studio plugin
API. Validate a declared minApiVersion before starting any code. Leave
unversioned plugins on numeric apiVersion 1 and expose the shared engine
API on both trusted and sandboxed contexts. Verify reload, malformed and
incompatible declarations and old packages. See docs/features/api-version-policy.json
for paths. E4 owns game native and Lua. No changes to shipped plugins.
