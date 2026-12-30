# Map-driven actor hosts in regular games

Implementation 76c1e554b0.

Base 65940c111e. Tracker 31.3% switched and 56.0% written.

Compared engine/game/HostSystems.cpp, GameCore.h and the play and
replaySimulation paths of apps/headless/main.cpp. Game and voxel
manifests can both select world-space maps. Check the two required
arrays before voxel registration. Mixed maps have a size and either
object or list types. Voxel hosts refuse both grid formats.

Share actor setup between the dedicated FPS path and regular projects.
Preserve the caller's rate, delay, role, rule handlers and recording
options. Replay assets follow the recorded rules directory. Pass the
same scoped reader through playtest, softlock and twin setup.

The initial mixed test missed the actor and the arena tried to parse
voxel blocks. Corrected test syntax during development. Final interpreter
tests in fixed and float passed map_hosts 4/4, headless_project 3/3,
actor shared 2/2 and twin baseline 4/4 per mode. The game CLI recorded,
verified and replayed 20 ticks with and without a grid after the manifest
was removed. Also checked replay delays and incompatible tick rates.
No native build, streamed collision map or full playtest run. Next verify
the section-level desync reports of world-space recordings.
