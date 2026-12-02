# Block C4

133a412add95b9565afe1c393408269addf2028d adds Metal/Vulkan GGX reflection resolve with Schlick Fresnel, height-correlated Smith visibility, matching roughness floor, PDF weighting and bounded HDR contribution. Clamp introduces bias. Host supplies incident radiance, matching receiver/sample data and synchronization. Native composition, temporal accumulation and geometry attribution pending. No builds/tests or main merge.
