# Stage 4.11F.2

13e5e2149192101239ea4a03b5da58045f98ac06 adds Metal/GLSL depth reconstruction, signed octahedral normal decode, rigid grid-local position/normal/outgoing transform, roughness and grid/revision metadata, invalid query initialization and RHI dispatch. Caller supplies matching full-resolution textures, row-major inverse VP, depth convention and rigid floating-origin transform. Material albedo/metallic buffers and exact diffuse baseline still need a separate producer. No native call site or builds/tests. No main merge.
