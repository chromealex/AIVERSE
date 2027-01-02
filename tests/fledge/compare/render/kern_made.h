gfx::ComputeHandle made(gfx::Device& d, int32_t which) {
    namespace k = compute::luma_direct;
    namespace c = compute::ray_casters;
    switch (which) {
    case 0: return compute::createPipeline(d, k::direct(), "LumaWeave screen direct");
    case 1: return compute::createPipeline(d, compute::luma_denoise::denoise(), "LumaWeave screen denoiser");
    case 2: return compute::createPipeline(d, k::directShaded(), "LumaWeave screen direct GGX");
    case 3: return compute::createPipeline(d, compute::luma_denoise::denoiseShaded(), "LumaWeave GGX surface-normal temporal resolve");
    case 4: return compute::createPipeline(d, k::directMaps(), "Luma VSM hybrid diffuse");
    case 5: return compute::createPipeline(d, k::directShadedMaps(), "Luma VSM hybrid GGX");
    case 6: return compute::createPipeline(d, k::directMapsCounted(), "Luma VSM hybrid diffuse");
    case 7: return compute::createPipeline(d, k::directShadedMapsCounted(), "Luma VSM hybrid GGX");
    case Expand: return compute::createPipeline(d, c::fromVertices(), "Luma GPU caster expansion");
    case Refit: return compute::createPipeline(d, c::refit(), "Luma GPU caster refit");
    case ShadedState: return compute::createPipeline(d, k::directShadedStatus(), "Luma GPU status-gated direct GGX");
    case Alpha: return compute::createPipeline(d, k::directAlpha(), "Luma UV-aware checked direct GGX");
    case AlphaState: return compute::createPipeline(d, k::directAlphaStatus(), "Luma UV-aware status-gated direct GGX");
    case Relief: return compute::createPipeline(d, k::directRelief(), "Luma ALR2 checked direct GGX");
    case ReliefState: return compute::createPipeline(d, k::directReliefStatus(), "Luma ALR2 status-gated direct GGX");
    case Land: return compute::createPipeline(d, k::directTerrain(), "Luma ALR3 checked direct GGX");
    case LandState: return compute::createPipeline(d, k::directTerrainStatus(), "Luma ALR3 status-gated direct GGX");
    case Scan: return compute::createPipeline(d, c::scan(), "Luma GPU cluster caster scan");
    default: return compute::createPipeline(d, c::fromClusters(), "Luma GPU cluster caster expansion");
    }
}
