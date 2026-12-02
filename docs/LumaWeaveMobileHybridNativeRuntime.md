# Native runtime tranche

4a41069b5c05aa3af47f68c8ae69d6cf04763672 adds persistent native batch resources, 224 bytes/ray logical budget, fence leases and explicit idle teardown. 4f50babc8e968793e81b3654ead1c73bb241a7c2 connects AO ray generation, native batch and weighted AO reduction through a conversion callback. Caller must finish acquired lease even on failure. Native receiver extraction, conversion GPU kernel, effect composition and automatic renderer activation remain pending. No builds/tests or main merge.
