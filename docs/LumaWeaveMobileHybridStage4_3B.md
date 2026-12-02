# Stage 4.3B

49215eaa9178a2542a7307abc3d2b2cb6f47ab4d adds Metal/GLSL cosine-weighted irradiance integration, confidence-weighted normalization, FP16 range clamp and mirrored octahedral border generation. RGB stores unpremultiplied irradiance estimate, A stores known cosine weight fraction. This is a normalized estimator, potentially biased for missing directional samples. Caller validates batch, capacities and dispatch extent; border mapping needs GPU seam validation. No allocation, RHI dispatch, temporal blending or renderer activation yet. No builds/tests or main merge.
