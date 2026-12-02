# Block C2

2f553950e5b478f44fb2cd8bff5d2fc1a167b62f adds shared Metal/GLSL GGX NDF reflection direction sampling and PDF, finite input checks, roughness floor and below-horizon rejection. Rejected samples contribute zero; no uncorrected resampling. Not VNDF. GPU ray batch generation, BRDF resolve, nearest-hit attribution and native integration pending. No builds/tests or main merge.
