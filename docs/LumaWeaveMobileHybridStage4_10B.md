# Stage 4.10B

bd3cfd4500173bed0ae9e62a7068dcbc93bb2082 adds shared Metal/GLSL explicit bilinear padded-tile sampling with confidence premultiplication/unpremultiplication and fine/coarse confidence-aware blend. Requires valid tile layout, populated mirrored borders, finite initialized samples and caller-provided spatial edge weight. No concrete sampling kernel, PBR integration or multi-camera runtime yet. No builds/tests or main merge. Next: GPU DDGI sampling pass.
