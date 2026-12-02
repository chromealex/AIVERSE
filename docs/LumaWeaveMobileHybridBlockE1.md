# Block E1

c35c5907196f3640e9cf17d3fa3e6257fe5ec928 adds Metal/Vulkan temporal reprojection with nearest previous pixel lookup, depth/normal/identity rejection, bounded history weight and luminance moments. Current and history records are 64 bytes each. Host supplies motion in pixel coordinates, expected previous linear depth, matching world/camera/effect/exposure and resets on cuts. Signed bent normals, neighborhood clamp, persistent history and native integration pending. No builds/tests or main merge.
