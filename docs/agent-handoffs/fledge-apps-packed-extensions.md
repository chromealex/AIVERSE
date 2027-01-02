# Public client packs beside headless project extensions

Implementation d4a6ed2bb5.

Base ab51321c5f. Progress 31.4% switched and 58.4% written.

The game and voxel branches of apps/headless/main.cpp read maps,
composed rules, scripts and tiles from loose files. headless_project._wish
uses the same project-relative reader. AUTO now accepts an auxiliary
public pack with checked view dependencies, registered scripts or project
installers. Voxel projects can also use view-only sources. Keep generation
requests limited to game maps, including unlisted files. Actor packs,
protected content and native factories retain their existing policy.

The expanded fledge_headless_extra_pack.py first reproduced the refusal
on the stored Skirmish pack with views. Against deterministic Release
257968fad3 and the standalone runner at ab51321c5f, all 12 combinations
matched checksum, checksum log and save bytes at one second, seed 1.
Skirmish e9ec714dd33473bb, voxel_sandbox 1c36f20908198f7c. The pack
contained deliberately malformed rules. Missing loose rules and invalid
split table offsets remained rejected. Median selection time with views
was 10.2 to 10.6 ms and 0.67 to 0.71 ms respectively across layouts.
The change adds no simulation work.

fledge_headless_data.py passed real CMake configuration and incremental
guards including the Pulse installer alongside a split pack and an
explicit registration alongside a split pack. These two fixtures only
exercise selection. Recheck standalone targets after integrating the
new race and seat implementations. Native-only factories, hot reload
and protected builds still require the fallback.
