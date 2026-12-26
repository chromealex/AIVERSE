# Melting and freezing: heat that travels through matter

A figure of ice, wax, chocolate, gold or iron stands in a basin. A flame or a frost jet goes where the pointer says. `heat::HeatField`
(docs/heat.md) conducts the heat, takes the latent heat of melting, lets the melt run down and sets it again; lava runs over ice.
`render::heatSurface` draws the matter with the engine's renderer.

`Bench.h` / `Bench.cpp` hold the scene without a device, `View.cpp` draws it. Logic test: CTest `melting_demo`. Frames of a scripted
run: `aiverse_melting_demo_native PREFIX wait:40 shot:ice 0=3 wait:60 shot:gold 3=0 wait:150 shot:lava` (widgets: 0 figure, 1 tool, 2 again, 3 lava).

Build: `bash demos/melting/build.sh "$WEB_BUILD" "$OUT"`. Check and publish: `demos/shared/README.md`.
