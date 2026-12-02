# Stage 3D.8.4.16

Commit f6bf174f5b2be56879f0d21d023b9baa52ea8515 adds fused 64-lane signed interval reduction and INT16 packing for MSL/GLSL, 16-byte metadata, unknown sentinel and checked RHI dispatch. Each lane writes distinct packed words. Error bound uses maximum half-width plus two scale units and caller-certified arithmetic/interpolation error. Signed pages must remain distinct from unsigned pages. Signed publication, sampling and native integration pending. No compilation, hardware tests or main merge.
