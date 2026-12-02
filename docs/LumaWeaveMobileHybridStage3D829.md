# Stage 3D.8.2.9

Commit b2aa7cb178b22671baee3d577046372770e75310 adds canonical little-endian FP64 triangle and policy digest inputs, domain/version separation, signed zero normalization and finite validation. Ordered geometry in final certified coordinate frame must be supplied; reordered triangles intentionally change keys. Digest implementation injected by cook owner, SHA-256 implementation not included. Native cook integration, disk cache orchestration and tests pending. No main merge.
