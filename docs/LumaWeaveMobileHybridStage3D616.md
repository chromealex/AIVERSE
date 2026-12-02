# Stage 3D.6.16

Commit b405ec2d7081053c05e98db464852aabc318e895 adds automatic retained-copy and missing-request planning by spatial key, confirmed source residency, generation and geometry revision. Retained blocks keep physical slots; copy budget and free slots bound requests. Missing requests use camera priority; retained selection is scan order. Requires fresh destination clipmap, matching grid metrics, stable revision callback and confirmed CPU mirror of GPU pages. No slot remapping, LRU integration, actual execution or GPU mirror reconciliation yet. No builds/tests or main merge.
