# Block E2

1646748775b38e157b6e555bb20918d7eb38a8c9 adds fused 3x3 compatible-neighborhood RGB min/max history clipping, depth/normal/identity filtering, clipped luminance moment adjustment and nine-tap work budget. Shared Metal/GLSL body. RGB box clipping may suppress legitimate sparse highlights; variance-guided filtering and native integration pending. No builds/tests or main merge.
