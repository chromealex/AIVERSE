# Stage 4.11F.3C

e9acad0d21511c278fc41ef5ec2732349a0a1a21 adds transactional CPU hash index builder with 32-byte cells, packed uint32 references, support AABB insertion, 50% occupancy, 32-probe hash search bound, per-cell candidate cap and logical output memory budget. Oversized/dense input rejects rather than silently dropping surfaces. Temporary CPU buckets and surfel storage are outside the index budget. GPU upload, lookup shader, real material/light producer and tests remain pending. No main merge.
