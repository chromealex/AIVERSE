# Block D6

 a71b43bc8a6847426485c26096f61e4bab1a7693 adds stratified disk emitter ray batches for local lights and directional tangent-cone sampling (light.w is tangent angular radius for directional, world radius for local). 1–256 rays per receiver, frame rotation, bounded dispatch. Local disk faces receiver; not arbitrary oriented area emitter. Host supplies range mapping, visibility reduction and temporal filtering. No builds/tests or main merge.
