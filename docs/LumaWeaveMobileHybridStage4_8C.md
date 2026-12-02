# Stage 4.8C

827a539174c4aaa42ea87f097f28e1a85a404e0b adds shared Metal/GLSL atlas remap kernels and checked RHI dispatch. Copies full padded tiles using new-to-old probe index map; exposed and unused tiles clear to zero. Requires distinct matching source/destination atlases, uploaded remap buffer, actual capacities and ordered synchronization. No metadata remap, history owner publication, remap upload owner or native camera integration yet. Full atlas bandwidth cost. No builds/tests or main merge.
