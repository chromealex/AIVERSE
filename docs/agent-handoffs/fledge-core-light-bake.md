# Fledge, core: baked light

`engine/fledge/light_bake.fdg` has the algorithms of the light baker, `ray_tree.fdg` the tree of triangles for rays, `vectors.fdg` the vectors that
`road_mesh.fdg` had. `engine/bake/Baker.cpp` keeps threads, progress and the rows of a scene; `GpuBaker.h` takes the same rows.

- Deleted: `engine/bake/{Bvh.h,BakerProbes.cpp,Denoise.cpp}`, `engine/spatial/TriangleBvh.h`. VIVID garments and `fur_frame` use `fledge::RayTree`.
- The two random numbers of a direction were drawn in the order that the C++ compiler chose. Now the first is first, as in the GPU kernel: lightmaps baked
  before have other noise.
- A picture with too few bytes counts as no picture, also for holes, as on the GPU.
- Still C++ in `engine/bake`: scenes from models, settings and files (`engine/data/Json.h`), PNG by stb_image_write, half floats, mesh distances.

Checks on Linux x64, old C++ (with the new order of random numbers) against Fledge, 1200 random scenes: 9505920 texels, none differs; probes differ by
less than 0.000001, since their grid begins at the root of the tree. One and three threads give the same bytes. Time 13.1 s before, 14.6 s now.
