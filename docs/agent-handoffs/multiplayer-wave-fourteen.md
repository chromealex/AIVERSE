
47704444e941feba2922779e9f0f1d54c5fe2436 - docs/features/multiplayer-wave-fourteen.json, docs/agents/feature-policy.json and docs/devlog. Feed and staged checks passed. Next add managed worker lifecycle and Studio packaging.

98f2858ef901c046e32f748df817fa488f96a303 - apps/actor/server.cpp and engine/actor, apps/studio-native CMakeLists.txt. Existing makefiles did not yet expose aiverse_authority_worker. Reconfigure via existing server target, then check packaging and supervision.

e727423f0991a717ceabd4604340b5c52d363619 - apps/editor/core/AuthorityPools.h, WorldPersistenceOps.cpp and apps/studio-native/StudioTools.h. Existing server target reconfigured and built successfully. Next verify native worker packaging, crashes and operator controls.
