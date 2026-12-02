# Stage 3A.9

32d2c7aa3961302e648658b8c5bff87456d08319 adds stable double-precision Cartesian and planetary tangent frames, absolute/local and floating-origin transforms, triangle conversion and grid identity. The tangent frame is a rigid Cartesian patch, not a flattened spherical surface. Caller assigns persistent unique grid IDs per patch and transforms geometry and camera into the same frame. No patch selection, seam traversal, rotating planet integration or existing float snapshot conversion yet. No builds/tests or main merge. Next: GPU brick pool layout and residency.
