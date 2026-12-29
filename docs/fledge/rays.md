# Movement, rays, reflections and shadows of the scene renderer in Fledge

What `engine/render/Renderer3D*` does beside drawing models: how things moved, what is seen through, rays, probes, mirrors and shadows. Models and their
draws are in [passes.md](passes.md). Nothing here is connected yet: the C++ stays until the renderer of scenes is Fledge.

| Module | What it does |
| --- | --- |
| `trail_pass` | where each thing was on the screen in the picture before, by view: things that stay whole (in groups of 16), cut out ones, bent ones, clips from a picture; pictures of a view that nobody draws any more wait for the card |
| `cover_pass` | the picture of what is seen through, fades, dissolves or stands before the actor, so that PRISMA does not drag old colours there; sheets of water; draws of others |
| `trail_trial` | random pictures for both |

`trail_pass.run` is `ObjectMotionPass::renderVectors` with `renderReactiveMask` in it. It takes the things of `model_queue`, and gives the pictures and the
numbers of `objectMotionStats_` back; whoever owns the frame gives them to PRISMA. `retire_view`, `retire_others`, `collect`, `collect_all` and `drop_view`
are what the owner of views called on the pass.

Differences: groups of one model, first index and count are drawn in the order of the number of the model, not of its address. The read-back of the picture
for MARKUP (`scheduleReactiveReadback`) and `Renderer3D::resolvePrisma` in the same file, the order of the end of a frame, are not here: they come with the
owner of the frame, so `Renderer3DMotion.cpp` is not in the list below yet.

## How it was compared

The files of the C++ are compiled from the tree alone, without the engine. `trail_trial.cells` tells a random scene as numbers; the old pass gets it in a
`Renderer3D` of which only the read fields are filled, the new one gets the scene itself. Both draw on `tests/fledge/trace_device.h`, which sums every call
and sometimes refuses to make something. Every call, all numbers told, and what waits for the card have to be equal.

The comparison itself: `tests/fledge/compare/trail/build.sh`.

## Ready, waits for its callers

- `engine/render/Renderer3DReactive.cpp`: `cover_pass.fdg`
