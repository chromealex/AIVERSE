# fledge-apps, stage 31: atlases come from the packages of Fledge

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-names.md, target `6.0.0`.

Placing pictures on the pages of an atlas is now the package `atlas` of chromealex/fledge, and the polygon around a picture is
`geometry/outline` there (PR 82). `atlas_pack.fdg` and `atlas_mesh.fdg` are gone from `apps/editor/fledge`; `fledge.toml` names the commit.
The packages check what they get, so an order without sense is an error now instead of a wrong page.

Checks: tests/fledge/atlas.cpp, built by hand, gives the digest of the C++ (261e5af0, 54 refused) with the packages, in the same time as
before (0.25 s). The tests of both packages pass with `run`, `--interpret` and `--release`. Not run on this commit: the full build.

Next step: rules of tools/audiopack and tools/nemibuild, operations of the editor.
