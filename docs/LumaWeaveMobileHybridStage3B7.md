# Stage 3B.7

b67f17f25a9b7c52ed7069acf1aaa8f7b7f474c5 adds shared MSL/GLSL incident-side finite-difference normal reconstruction with missing-sample rejection, gradient magnitude/error threshold and ray-facing orientation. This is approximate for unsigned fields, especially thin or intersecting surfaces; not a material or exact mesh normal. No standalone kernels or RHI dispatch yet. No builds/tests or main merge. Next: standalone compute entrypoints and dispatch.
