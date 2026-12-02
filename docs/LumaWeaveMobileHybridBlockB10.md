# Block B10

054dd1efc2111300090bcc671e1a2f37fb3d8e87 adds shared Metal/Vulkan diffuse transport kernel and checked RHI dispatch. Uses Lambertian baseColor*(1-metallic)/pi, emission, direct irradiance and gain-limited previous irradiance. Host must supply actual irradiance integration, certified material/surface and immutable previous snapshot. Gain/cap are stability controls, not proof of convergence. Native feedback loop and material lookup pending. No builds/tests or main merge.
