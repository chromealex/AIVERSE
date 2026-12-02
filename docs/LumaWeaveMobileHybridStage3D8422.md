# Stage 3D.8.4.22

Commit f830c88e8e7f6ce0202345433388dcd783e8540a adds Metal/Vulkan pipeline creation and checked single-brick ray dispatch. Validates declared buffer sizes, signed/unsigned flags, word range, finite parameters and ray-step budget (1024 steps per ray maximum). Host certifies resident page identity, ray payload, numeric error and lifetime. Multi-brick lookup, continuation, normals and native lighting integration remain pending. No builds/tests or main merge.
