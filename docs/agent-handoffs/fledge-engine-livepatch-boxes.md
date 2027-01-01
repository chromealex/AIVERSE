# Changes of a running game, quadtrees and boxes in Fledge

- `engine/fledge/patch_payloads.fdg`: the addresses and payloads of `engine/livepatch` (`PatchPayloads.h` for C++). The transactions, the graph
  compilers and `ObjectPatch.h` (needs the running simulation) are still C++. 126,000 random payloads and 132,000 addresses, damaged ones too, were
  read by the old and the new code: 270 differ, all refused now. Those are not JSON (`1e-`, `[1,]`, `005`), name a source of a sound twice, have an
  infinite coordinate or a last version; and an owner written `1e2` made the old code throw. A payload takes 0.65 us (1.7 before), an address
  0.2 us (0.02 before, the cost of a call).
- `engine/fledge/relaunch.fdg`: a paused game that goes on in a new build. 3,000 bundles: same results, but JSON that is not valid is refused.
- `quadtree.fdg`, `turned_boxes.fdg`, `static_boxes.fdg`: same digests as before; 4,000 boxes 17 ms (106 before), four boxes 0.48 us (0.39).
- Not run at the time of writing: `ctest` of the merged branch, real GPUs, macOS, Windows, phones, web.
