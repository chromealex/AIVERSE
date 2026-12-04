# Stage 3t — InputFlow physical selection consumers

Engine implementation 7e14a48ddba3ce27f8cfb3612831d8275dad69ed; branch feature/studio-preview-sessions; native selection 1765d73e1362f138072df259d2826e25b4dab519, React 7aabed7d2cd97f40a252325772469490c7884bd8. Hospital implementation cc7256099cbdcfaefc09641b672f1ab71d3edf50 and handoff d3cd9a38294ab5d9e64a7e49a918293da950eff3.

Both consumers submit press/motion/release to InputFlow with optional exact-frame candidate; no direct physical pick RPC. Native Select distinguishes click and drag, verifies grant and stale-frame conditions. Queue overflow cancels gesture; Hospital does not retire the image for pure press. Programmatic pick and camera API retained. No project data or dependency changes.

Verification: Hospital JS syntax parsed without executing it; inspected committed engine source. Native C++/TS/package staging/browser/GPU tests NOT RUN (container git fetch cannot resolve GitHub). Next: connect canonical user profiles/rebinding with stable mapping IDs, then touch/gamepad and main Scene migration; run native focused tests and real two-camera acceptance. No main merge or release.
