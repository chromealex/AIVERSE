# Stage 3C.4B

ca2f9cb0bbeedc5f16615e1f977490a3fdb75ed5 adds 64-byte GPU query ABI and shared Metal/GLSL reconstruction helper. Uses the same rigid frame as fallback tracing; reconstructs hit position and outgoing direction, retains normal validity, receiver roughness and grid/revision metadata. Position.w is validity, not calibrated confidence. Caller must validate finite inputs and frame, provide metadata and invoke helper from resolve. No GPU dispatch or provider yet. No builds/tests or main merge.
