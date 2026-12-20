# Gameplay 5.2.0 · project authoring

Base 8739de38e571577b031f5e73f458592a30d03eaf. Eleven map components, one document schema, opt-in GameCore native module, Studio and MCP. Verify the whole edit/save/reload flow and native owner restoration. Group owners cover fields, native bindings and persistence fixtures. All eleven mechanics remain in progress. This is a version checkpoint.

## Define the field contract for eleven editable mechanics · a61533d49bbb9784533b97e410d378c1e4321ffb

engine/mechanics/MechanicFields.h passed a standalone Apple Clang arm64 header check with C++20. Updated docs/gameplay/mechanics-5.2.md and eleven docs/features manifests. Next implement shared validation, a setup-only native module, inspector and MCP tools.
