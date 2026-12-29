    if (mip < 0 || mip >= t.mipLevels || mip >= 31 || layer < 0 ||
        layer >= (t.dimension == gfx::TextureDimension::Texture3D ? std::max(1,t.depth >> mip) : t.arrayLayers))
        throw std::runtime_error("Texture subresource changed");
    const size_t pixelBytes = pixelBytes0;
    if (!pixelBytes || t.sampleCount != 1 || t.dimension == gfx::TextureDimension::Texture1D)
        throw std::runtime_error("Unsupported texture readback format or sampling");
    if (uint64_t(std::max(1,t.width >> mip)) * std::max(1,t.height >> mip) > (16u << 20) / pixelBytes)
        throw std::runtime_error("Selected mip exceeds the 16 MiB readback limit");
