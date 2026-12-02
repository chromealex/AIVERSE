# Block C20

9da3328a47447ad266001548fedc2b2ec2824f85 composes BVH attribution, metadata, material gather callback, PBR evaluation, lighting gather callback and diffuse transport with checked buffer extents, nonaliasing, shared work budget and explicit ordering. Host supplies actual texture gathers, certified hits, direct/previous irradiance, GPU barriers and leases. Native renderer invocation, alpha continuation, transmission and HDR composition pending. No builds/tests or main merge.
