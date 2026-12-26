# Tracks in soft ground

Four beds side by side: snow, mud, sand and clay. A walker of 80 kg and a wheel under 350 kg cross all four, a stone and soft blocks drop where
the pointer says. `ground::GroundField` carries the load and moves what gives way, `ground::SoftBody` bends the blocks (docs/soft-ground.md),
`render::GroundMeshes` draws both with the engine's renderer.

`Beds.h` / `Beds.cpp` hold the scene without a device, `View.cpp` draws it. Logic test: CTest `soft_ground_demo`. Frames of a scripted
run: `aiverse_soft_ground_demo_native PREFIX wait:120 shot:steps 1=0.9 wait:200 shot:wheel` (widgets: 0 walk, 1 wheel, 2 drop, 3 smooth).

Build: `bash demos/soft-ground/build.sh "$WEB_BUILD" "$OUT"`. Check and publish: `demos/shared/README.md`.
