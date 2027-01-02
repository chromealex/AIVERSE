# Bind scripts declared by the map

Implementation 153f1aecd1.

Compared engine/game/Script.cpp scriptFiles, requiredFiles and embedScripts.
The simulation and view lists each keep the first occurrence across rules
and map. Keep successfully embedded sources on a listed-file error. Local
and network registration now use the same list. Custom builds can select
a map using NEMI_FLEDGE_RULES_MAP or --rules-map. The binding is still
specific to one ordered set of entry points and their imported sources.
Arbitrary Lua execution remains with the old host.

Two filtered headless_rules tests passed in both numeric modes. The five
Python map staging cases passed, as did fledge_headless_default.cmake and
the builder argument check. No compiled integration run in this window.
Next rebuild a project with an additional map script, then change its
source and check that registration refuses the mismatch.
