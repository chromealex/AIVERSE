# Stage 3D.8.3.5

Commit bfdc0574bc3743f239118575c108f5e135be7909 adds terrain edit adapter calculating old/new dirty AABBs with adjacent vertex expansion, recording deformation before budgeted pyramid update. Caller must guarantee identical grid/frame to pyramid, complete snapshots, serialized access and suppress generation while deferred update remains unresolved. Journal invalidation must be consumed before sampling stale pages. Native Earthworks/NEREID/PHYSIS call sites, cross-region propagation, planet mapping and GPU updates pending. No builds/tests or main merge.
