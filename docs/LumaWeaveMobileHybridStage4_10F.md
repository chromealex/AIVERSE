# Stage 4.10F

fb03862039c563c3a5aee984d8449260bdca729f adds Metal/GLSL diffuse PBR delta resolve, linear albedo, metallic attenuation, supplied diffuse energy fraction, confidence-weighted baseline replacement, signed RGBA16F output and checked RHI dispatch. Caller must supply exact existing diffuse indirect lobe (or certified zero), finite inputs, actual capacities and apply signed delta once. Weight must exclude metallic attenuation already applied here. No native GBuffer producer, scene composite or end-to-end DDGI runtime yet. No builds/tests or main merge.
