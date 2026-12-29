// TerraWeave multi-azimuth tree impostors. All azimuths share ONE GPU
// texture, with separate bark and leaf mask pages in the same atlas.
// Two co-located model primitives keep trunks opaque in winter; per-view
// MATERIAL overrides select the right image tile without shader changes.
// This preserves Renderer3D's normal model instancing/material grouping.
// The pictures are made in engine/fledge/model_cards.fdg.
#pragma once

#include "engine/render/TerraWeaveArborBillboard.h"
#include <cstdint>
#include <memory>
#include <vector>

namespace nemi::terraweave {

struct ArborImpostorAtlasSettings {
    ArborBillboardSettings tile{};
    uint32_t azimuthViews = 8; // 4, 8, or 16
    // Bake a second picture with the normals of the tree and leave the light to the frame. Off: light is
    // baked into the colour and the card is lit once more as a flat board.
    bool relief = false;
};

// Keep two materials (bark, foliage) per azimuth in ModelDraw::materials.
// These overrides MUST outlive all Renderer3D submissions of the frame.
struct ArborImpostorAtlas {
    std::unique_ptr<render::Model> model;
    std::vector<std::vector<render::Material>> viewMaterials;
    uint32_t views = 0;
    bool trimBakedLayers = false;
};

ArborImpostorAtlas makeArborImpostorAtlas(const TreeProfile& profile, uint64_t seed, ArborImpostorAtlasSettings settings = {});


// Opt in before upload/prepare: the raster draw and checked visibility
// must see identical castShadow flags in every actual azimuth override.
void enableArborImpostorCasters(ArborImpostorAtlas& atlas);

// Re-bake an impostor atlas from the REAL near tree: CPU rasterization of
// `nearModel` (every node's base mesh, model space in metres, identity node
// transforms as built by Arbor) with its base-colour textures and alpha
// cutout, 2x2 supersampled, simple wrap lighting. Bark triangles (material 0)
// go to the bark page, foliage (material 1) to the foliage page, so seasons
// and winter bark-only draws keep working. The quad is resized to the mesh's
// real extent. Images must still hold CPU pixels (call before GPU upload).
// Deterministic: same model -> same atlas bytes.
void bakeArborImpostorFromModel(ArborImpostorAtlas& out, const render::Model& nearModel, ArborImpostorAtlasSettings settings = {});

// Build once, after the final atlas bake and before upload. A shared envelope
// over all azimuths keeps the same model and two material slots for instancing.
void trimArborImpostorCards(ArborImpostorAtlas& atlas, int bands);

// Nearest captured azimuth relative to the *tree's local yaw*.
// The quad itself always faces the camera; the captured view determines
// which side of the deterministic original tree is visible on the card.
uint32_t selectArborImpostorAzimuth(uint32_t instanceYawMilliDegrees, int64_t treeXcm, int64_t treeZcm, int64_t cameraXcm, int64_t cameraZcm, uint32_t views);

} // namespace nemi::terraweave
