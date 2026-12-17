# Multiplayer wave two

From ed349ad757. Integrate registered prefabs, model and sprite children, replicated clip playback, bounded remote events and binary deltas through Place and Studio. Check host and observer, invalid data, late join, Studio and real rendering.

1b60926b19e339998e40722bdbe264698c404fe2 — docs/features/multiplayer-wave-two.json, roadmap and policy. Staged checks passed. Replica agent owns delta transport, events agent owns RPC routes. Next wire up Studio and presentation.

d08be351873c2cb939a7844c607f0e2035ab0215 — engine/net/replica/{EcsEntities,EcsFields,EcsReplica,ReplicaPrefab}.h, apps/place/{PlaceView,StudioSession,PlaceProtocol,PlaceServer,main}.cpp, PlaceLink.h and PlacePrefabs.h. Diff checks passed. Next integrate agents and compile the client.
