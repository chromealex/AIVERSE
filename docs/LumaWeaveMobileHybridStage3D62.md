# Stage 3D.6.2

Commit 693c55250ccea60fe0c67bbf59bef245c79125d3 adds 48-byte aligned GPU BVH nodes, reordered 48-byte triangles, region-relative FP32 conversion, outward rounded AABBs, coordinate conversion error tracking and payload budget admission. Local coordinates limited to 1e6 meters. Coordinate error does not include shader arithmetic or origin subtraction error; caller must account for those separately. GPU traversal and RHI dispatch remain pending. No builds/tests or main merge.
