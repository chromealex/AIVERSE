# Blocks E3-E4

6f6767c78a2cc8a1053ab81295cb79bb97489be1 adds shared Metal/Vulkan 5x5 atrous filtering with temporal luminance variance, depth/normal/identity/confidence weights, power-of-two step and checked 25-tap work budget. Fixed temporal moments guide iterations; host extracts values and ping-pongs separate buffers. Nonnegative scalar/RGB only. Native integration, persistent history and GPU validation pending. No builds/tests or main merge.
