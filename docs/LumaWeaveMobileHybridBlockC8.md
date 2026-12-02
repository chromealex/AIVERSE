# Block C8

9ca34d92fe92a0e59c87e4d310f7e821d0244fca adds shared GLSL/MSL ray-AABB traversal and ray-triangle candidate intersection using existing 48-byte triangle/node layouts. Returns packed triangle index, distance, barycentrics and second-hit separation. Bounded stack and visit budget; incomplete traversal remains unknown. Host must validate topology, conservative bounds, regional precision and independently certify nearest hit. Material metadata mapping, UV evaluation and native integration pending. No builds/tests or main merge.
