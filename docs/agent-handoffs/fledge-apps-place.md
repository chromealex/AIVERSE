# Fledge, apps: stage 56, the network of a Place group in Studio

- `apps/editor/fledge/place_samples.fdg` reads the samples that the player writes (server and two clients) and makes the status for Studio.
  `StudioPlaceGroup.h` keeps the process and its files. C++ side: `apps/editor/fledge/PlaceSamples.{h,cpp}`.
- Files of the clients are read only for version 2 of the sample, the only one that has them.

Compared outside of the tree with the C++ from before: 30000 random samples, a part of them damaged: no difference (12022 whole ones, 1116
with clients). A whole sample with its three files: 10.9 us before, 10.1 us now.

Not run: the full build, CTest, `StudioSessionTests` (its checks of the samples cover this code), Studio, Windows, macOS.

Next: other rules of the editor and `tools`.
