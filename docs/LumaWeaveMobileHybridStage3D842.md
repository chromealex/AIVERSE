# Stage 3D.8.4.2

Commit 8a84a3fd40adf28261ad93eca4bf9ef9e2ab2e2e adds CPU signed interval union, intersection and subtraction, sphere, axis-aligned box and capsule primitives. Min/max composition preserves a common Lipschitz bound but is not generally exact Euclidean distance. Caller certifies numeric error and coordinate frame. Unknown input must propagate externally. Native Caverns provider, GPU Metal/Vulkan CSG, signed atlas and tests pending. No builds or main merge.
