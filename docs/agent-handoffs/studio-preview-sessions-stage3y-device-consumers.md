# Stage 3y — touch/gamepad consumers

Engine implementation 918703641aa315c2805dd0e0cfe0db9ce32e356b; branch feature/studio-preview-sessions; native actions 60df4b2bfb0002c1beea25d1911b53d46b61ef6c, React adapter b06c76037076c28090a4c76099e83babd43cff7b. Hospital implementation cbd679d9e1eced845ca03134c65df04f8aa4a997, handoff aff2ca37cba54ac3c8baa75b9272c8b25f474b49.

Both consumers forward physical contact and standard browser gamepad snapshots. Shared InputFlowAdapter owns touch gesture normalization; per-session InputFlow resolves tap, pan/orbit/pinch and pad navigation/focus. Mixed mouse/touch selection suppressed. Added regression source for adapter lifetime across session move, dual-finger pan, neutral deadzone and malformed batch rejection. Existing camera setters, exact-frame picks, package grants and keyboard profile unchanged.

Verification: Hospital inline JS syntax parsed without execution. Actual git ls-remote in build container failed DNS (exit 128). Native C++/TS/package staging/WebView/GPU tests NOT RUN. Standard browser Gamepad API is conditional; native device fallback and full profile remapping still needed. Next integrate mouse/pad remapping and main Scene with canonical InputFlow, verify real device ownership and dual-camera native/GPU tests. No main merge, engine pin or release claim.
