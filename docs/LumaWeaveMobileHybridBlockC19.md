# Block C19

63788165fb3ededc2c6f3ab4db69767250f712cb adds shared GLSL/MSL PBR evaluation with base/alpha factors, ORM, HDR emission, tangent-space normal mapping and required/available texture masks. Input 160 bytes, output 80 bytes. Host supplies linear samples, certified surface identity and tangent frame. Alpha output does not implement cutout continuation or transmission. Texture batch assembly and native renderer integration pending. No builds/tests or main merge.
