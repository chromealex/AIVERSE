# Stage 4.11F.3J

30dec40e3722fd3343794b1b5407bf03826ec2b4 adds GI-eligible Luma registry conversion, point/direction transforms, source cap and reference BVH visibility with normal bias. Existing registry contributesToGi defaults false, so caller must explicitly mark eligible sources. All admitted lights currently treated as shadow casting; castsShadows flag not preserved. Directional source must be supplied separately. CPU reference only, no GPU direct lighting or native producer call site. No builds/tests or main merge.
