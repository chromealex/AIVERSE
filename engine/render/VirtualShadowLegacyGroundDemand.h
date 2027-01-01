// Bounded CPU discovery for the legacy XZ light map. The scene-depth GPU
// feedback describes different receivers and is still used by Luma.
// Request complete PCF footprints (including point-face seams) at a
// stratified subset of real light-map texel centers; never claim coverage.
#pragma once
#include "Lights.h"
#include "VirtualShadowLocalSampling.h"

namespace nemi::render {
// False: the lamps or the map are not valid, or too many pages are asked for.
bool legacyLocalShadowGroundRequests(std::span<const PointLight> lights,
        const LocalShadowProjectionSet& set,float originX,float originZ,float extent,int mapSize,
        std::vector<LocalShadowRequest>& out);
} // namespace nemi::render
