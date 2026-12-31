# Offline game and Gather in one engine source ZIP

Implementation 39c6b212d5.

Base 0bfcd91803. Selection 5443633a21. Progress at integration 31.4%
switched and 58.7% written.

Pass --headless-kit twice to package_engine.py, once for the generic game
and once for the trusted host built with headless_kit.py create --app
community for the same platform, CPU and mode. Either order works. The
host uses the -community suffix. Its manifest, sources and payload are
verified independently. Refuse orphan hosts, duplicates, project bindings
and modified payloads. Generic-only packaging is unchanged.

All six distribution ZIP tests and six source checks passed, as did
tools/release/test_release.py. A real pair from the selection branch
(1fd740d88a, arm64 deterministic) initially failed against a checkout with
different line endings in VERSION and build_battle.py. Retried with the
original producer tree. The first filtered archive omitted the shader
link targets. Included both shader source folders and reran without
changing the verifier. The 68607612-byte ZIP round trip verified 2204
inputs for each entry. With the selection fixture copied into the extracted
tree, CMake selected both and both kit check targets passed with the
Fledge environment unset. The separate host build, C++ comparison and
cross-playback are in fledge-apps-community-distribution.md.

This was a filtered source archive, without a Studio build or publication.
New engine inputs invalidate pre-integration kits by design. Regenerate
both together for a shipping tree. Next exercise the pair on Linux and
float before expanding platform defaults.
