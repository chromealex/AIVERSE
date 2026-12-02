# Stage 4.2D

a98a8ff3f8d596d4d9ab5ed2437a860d20facdd6 adds MSL/GLSL per-ray radiance evaluation. Confirmed clear uses grid-local Z hemisphere gradient; unknown yields zero confidence, not sky. Hit uses provider-supplied diffuse albedo, visibility-weighted incident irradiance and emissive; Lambertian outgoing radiance is confidence-premultiplied. Surface input 48 bytes, output 16 bytes, uniforms 48 bytes. Actual spatial material provider, light visibility, dispatch and atlas remain pending; this is not full PBR shading. Inputs must be finite and initialized. No builds/tests or main merge.
