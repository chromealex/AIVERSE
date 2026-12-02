# Stage 2A — depth pyramid

Commit e818460421d40327c56a6fbd182e2da6ac256965 adds a CPU reference with conservative min/max reduction, odd extents and reversed-Z normalization. Depth remains nonlinear device depth. Invalid inputs are rejected and existing levels survive failed builds.

GPU integration must preserve odd-edge coverage: ceil-sized reference levels are not identical to native floor-sized texture mip chains. Use explicit level textures or conservative edge-aware reduction. Background validity and projection-aware thickness must be handled by the traversal consumer. CPU reference is not intended for per-frame mobile execution.

Next: bounded hierarchical cell traversal, hit confidence, background rejection, GPU reduction and traversal shaders, RHI scheduling and per-view resources. Tests and compilation not yet run. No main merge.
