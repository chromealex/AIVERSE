// The numbers and texts of styles, recipes and results of the building generators in the order in which house_rows.fdg reads and writes them.
// Only for Houses.cpp and HouseFiles.cpp.
#pragma once
#include "engine/toolkit/BridgeGenerator.h"
#include "engine/toolkit/BuildingFeatureGenerator.h"
#include "engine/fledge/Call.h"

#include <map>

namespace nemi::lib::systems {

template <class R> void each(R& r, BuildingBox& x);
template <class R> void each(R& r, BuildingExteriorAccess& x);
template <class R> void each(R& r, BuildingStairMetrics& x);
template <class R> void each(R& r, BuildingRemovedDamage& x);
template <class R> void each(R& r, BuildingGraphDecor& x);
template <class R> void each(R& r, BuildingGraphInteriorLight& x);
template <class R> void each(R& r, BuildingFurnitureSocket& x);
template <class R> void each(R& r, BuildingGraphFurniture& x);
template <class R> void each(R& r, BuildingGraphRoomUse& x);
template <class R> void each(R& r, BuildingGraphVisualPrism& x);
template <class R> void each(R& r, BuildingRoofSection& x);
template <class R> void each(R& r, BuildingGraphBalcony& x);
template <class R> void each(R& r, BuildingTerraceAccess& x);
template <class R> void each(R& r, BuildingGraphTerrace& x);
template <class R> void each(R& r, BuildingExteriorAperture& x);
template <class R> void each(R& r, BuildingGraphConnection& x);
template <class R> void each(R& r, BuildingGraphRoom& x);
template <class R> void each(R& r, BuildingGraphSocket& x);
template <class R> void each(R& r, BuildingGraphSolid& x);
template <class R> void each(R& r, StructureForm& x);
template <class R> void each(R& r, StyleLight& x);
template <class R> void each(R& r, StyleRange& x);
template <class R> void each(R& r, StyleTextureGuidSlots& x);
template <class R> void each(R& r, BuildingFeatureAnchor& x);
template <class R> void each(R& r, BuildingStructureGraph& x);
template <class R> void each(R& r, BridgePontoonInfo& x);
template <class R> void each(R& r, BridgePierInfo& x);
template <class R> void each(R& r, StyledBuildingLod& x);
template <class R> void each(R& r, BuildingRoomVisualRange& x);
template <class R> void each(R& r, StyledBuildingLight& x);
template <class R> void each(R& r, BuildingDamageZone& x);
template <class R> void each(R& r, BuildingRoomUseOverride& x);
template <class R> void each(R& r, BuildingFeature& x);
template <class R> void each(R& r, BuildingStyle::Proportions& x);
template <class R> void each(R& r, BuildingStyle::RoofStyle& x);
template <class R> void each(R& r, BuildingStyle::Facade& x);
template <class R> void each(R& r, BuildingStyle::Portal& x);
template <class R> void each(R& r, BuildingStyle::Engineering& x);
template <class R> void each(R& r, BuildingStyle::Foundation& x);
template <class R> void each(R& r, BuildingInteriorGrammar& x);
template <class R> void each(R& r, BuildingStyle::Sign& x);
template <class R> void each(R& r, BuildingStyle::Ribs& x);
template <class R> void each(R& r, BuildingStyle::Hazard& x);
template <class R> void each(R& r, BuildingStyle::Pipes& x);
template <class R> void each(R& r, BuildingStyle::Buttresses& x);
template <class R> void each(R& r, BuildingStyle::Skirt& x);
template <class R> void each(R& r, BuildingStyle::Crown& x);
template <class R> void each(R& r, StructureKind& x);
template <class R> void each(R& r, BuildingStyle::StructureMaterials& x);
template <class R> void each(R& r, BuildingStyleProp& x);
template <class R> void each(R& r, BuildingStyle::RoofBlocks& x);
template <class R> void each(R& r, BuildingStyle::Parapet& x);
template <class R> void each(R& r, BuildingStyle::Door& x);
template <class R> void each(R& r, BuildingStyle::Window& x);
template <class R> void each(R& r, BuildingStyle::Corners& x);
template <class R> void each(R& r, BuildingStyle::Band& x);
template <class R> void each(R& r, BuildingStyle::Base& x);
template <class R> void each(R& r, BuildingStyle::Panels& x);
template <class R> void each(R& r, StyleMaterial& x);
template <class R> void each(R& r, FunctionalBuildingResult& x);
template <class R> void each(R& r, GeneratedBridge& x);
template <class R> void each(R& r, StyledStructure& x);
template <class R> void each(R& r, FunctionalBuildingRecipe& x);
template <class R> void each(R& r, BridgeSpec& x);
template <class R> void each(R& r, BuildingGenerationOptions& x);
template <class R> void each(R& r, StructureSize& x);
template <class R> void each(R& r, BuildingStyle& x);

template <class R> void each(R& r, BuildingBox& x) {
    r(x.min, x.max);
}
template <class R> void each(R& r, BuildingExteriorAccess& x) {
    r(x.id, x.kind, x.side, x.featureIndex, x.floorFrom, x.floorTo, x.entryX, x.entryY, x.entryZ, x.exitX, x.exitY, x.exitZ,
        x.width, x.safetyCage);
}
template <class R> void each(R& r, BuildingStairMetrics& x) {
    r(x.featureIndex, x.floor, x.kind, x.material, x.totalSteps, x.riser, x.tread, x.blondelSum, x.landingDepth, x.centerX,
        x.centerZ, x.radius, x.bottomY, x.topY, x.wellX0, x.wellZ0, x.wellX1, x.wellZ1);
}
template <class R> void each(R& r, BuildingRemovedDamage& x) {
    r(x.zone, x.solid);
}
template <class R> void each(R& r, BuildingGraphDecor& x) {
    r(x.id, x.roomId, x.floor, x.x0, x.y0, x.z0, x.x1, x.y1, x.z1);
}
template <class R> void each(R& r, BuildingGraphInteriorLight& x) {
    r(x.id, x.roomId, x.floor, x.x, x.y, x.z, x.ceiling, x.color, x.intensity, x.range);
}
template <class R> void each(R& r, BuildingFurnitureSocket& x) {
    r(x.id, x.furnitureId, x.roomId, x.floor, x.action, x.x, x.y, x.z, x.targetX, x.targetY, x.targetZ);
}
template <class R> void each(R& r, BuildingGraphFurniture& x) {
    r(x.id, x.roomId, x.floor, x.kind, x.x0, x.y0, x.z0, x.x1, x.y1, x.z1);
}
template <class R> void each(R& r, BuildingGraphRoomUse& x) {
    r(x.roomId, x.use);
}
template <class R> void each(R& r, BuildingGraphVisualPrism& x) {
    r(x.part, x.y0, x.y1, x.polygon);
}
template <class R> void each(R& r, BuildingRoofSection& x) {
    r(x.x0, x.z0, x.x1, x.z1, x.base, x.rise, x.ridgeAlongX);
}
template <class R> void each(R& r, BuildingGraphBalcony& x) {
    r(x.socketId, x.floor, x.x, x.z, x.x0, x.y, x.z0, x.x1, x.z1, x.support);
}
template <class R> void each(R& r, BuildingTerraceAccess& x) {
    r(x.socketId, x.roomId, x.floor, x.x, x.z);
}
template <class R> void each(R& r, BuildingGraphTerrace& x) {
    r(x.floor, x.x, x.z, x.x0, x.y, x.z0, x.x1, x.z1);
}
template <class R> void each(R& r, BuildingExteriorAperture& x) {
    r(x.socketId, x.roomId, x.start, x.end);
}
template <class R> void each(R& r, BuildingGraphConnection& x) {
    r(x.id, x.from, x.to, x.floor, x.x, x.y, x.z, x.width, x.height, x.kind);
}
template <class R> void each(R& r, BuildingGraphRoom& x) {
    r(x.id, x.floor, x.x, x.z, x.x0, x.y0, x.z0, x.x1, x.y1, x.z1);
}
template <class R> void each(R& r, BuildingGraphSocket& x) {
    r(x.id, x.kind, x.side, x.featureIndex, x.repeatIndex, x.x, x.y, x.z, x.width, x.height, x.depth, x.open, x.wallPlane,
        x.floor, x.openingBottom, x.operable);
}
template <class R> void each(R& r, BuildingGraphSolid& x) {
    r(x.part, x.x0, x.y0, x.z0, x.x1, x.y1, x.z1, x.featureIndex, x.roofTop, x.collisionOnly, x.furnitureIndex, x.damageCut);
}
template <class R> void each(R& r, StructureForm& x) {
    r(x.kind, x.x, x.z, x.width, x.height, x.depth, x.level, x.taper, x.chance, x.stepX, x.stepZ, x.repeat, x.material);
}
template <class R> void each(R& r, StyleLight& x) {
    r(x.material, x.height, x.chance);
}
template <class R> void each(R& r, StyleRange& x) {
    r(x.lo, x.hi);
}
template <class R> void each(R& r, StyleTextureGuidSlots& x) {
    r(x.baseColor, x.metallicRoughness, x.normal, x.occlusion, x.emissive);
}
template <class R> void each(R& r, BuildingFeatureAnchor& x) {
    r(x.kind, x.side, x.index, x.featureIndex, x.socketId, x.outside, x.width, x.height, x.depth, x.open);
}
template <class R> void each(R& r, BuildingStructureGraph& x) {
    r(x.solids, x.sockets, x.rooms, x.connections, x.error, x.exteriorApertures, x.terraces, x.terraceAccess, x.balconies,
        x.roofSections, x.visualPrisms, x.footprintPolygon, x.roomUses, x.furniture, x.furnitureSockets, x.interiorLights,
        x.interiorDecor, x.removedDamage, x.stairs, x.exteriorAccess);
}
template <class R> void each(R& r, BridgePontoonInfo& x) {
    r(x.x, x.y, x.z, x.length, x.width, x.draft, x.buoyancyAccel, x.immersionHeight);
}
template <class R> void each(R& r, BridgePierInfo& x) {
    r(x.x, x.z, x.bottomY, x.topY, x.width, x.length, x.inWater, x.hasCutwater);
}
template <class R> void each(R& r, StyledBuildingLod& x) {
    r(x.detailLevel, x.maxPixels, x.mesh);
}
template <class R> void each(R& r, BuildingRoomVisualRange& x) {
    r(x.roomId, x.firstVertex, x.vertexCount);
}
template <class R> void each(R& r, StyledBuildingLight& x) {
    r(x.id, x.position, x.color, x.intensity, x.range);
}
template <class R> void each(R& r, BuildingDamageZone& x) {
    r(x.kind, x.minimum, x.maximum);
}
template <class R> void each(R& r, BuildingRoomUseOverride& x) {
    r(x.floor, x.x, x.z, x.use, x.overrideUse, x.furnitureDensity, x.lighting, x.decor);
}
template <class R> void each(R& r, BuildingFeature& x) {
    r(x.kind, x.side, x.count, x.width, x.height, x.depth, x.open, x.position, x.positionZ, x.spacing, x.floor, x.sill,
        x.wallLine, x.balconyDepth, x.balconySupport, x.stairKind, x.stairMaterial, x.shaftKind, x.safetyCage, x.roofAccess,
        x.landingDepth, x.operable);
}
template <class R> void each(R& r, BuildingStyle::Proportions& x) {
    r(x.window, x.door, x.floorHeight, x.minFloors, x.maxFloors, x.windowWidth, x.windowHeight, x.windowSill,
        x.windowSpacing, x.doorWidth, x.doorHeight, x.floor);
}
template <class R> void each(R& r, BuildingStyle::RoofStyle& x) {
    r(x.eaveOverhang, x.gableOverhang, x.thickness, x.trimMaterial, x.gableMaterial, x.chimneyMaterial, x.parapetMaterial,
        x.copingMaterial, x.bargeboard, x.ridgeBeam, x.rafterTails, x.gableTimber, x.chimney, x.dormers, x.parapet,
        x.battlements, x.parapetHeight);
}
template <class R> void each(R& r, BuildingStyle::Facade& x) {
    r(x.groundMaterial, x.upperMaterial, x.corbelMaterial, x.jetty, x.timberFrame, x.timberBraces, x.timberOnGround,
        x.timberMaterial, x.timberWidth, x.timberDepth, x.quoins, x.quoinsUpper, x.quoinMaterial, x.quoinWidth,
        x.quoinHeight, x.quoinDepth, x.pilasters, x.pilasterMaterial, x.pilasterWidth, x.pilasterDepth, x.corniceMaterial,
        x.corniceHeight, x.corniceOut, x.buttresses, x.buttressMaterial, x.buttressWidth, x.buttressOut);
}
template <class R> void each(R& r, BuildingStyle::Portal& x) {
    r(x.kind, x.frame, x.leaf, x.canopy, x.steps, x.accent, x.porchDepth, x.hasPorch, x.hasSteps);
}
template <class R> void each(R& r, BuildingStyle::Engineering& x) {
    r(x.system, x.columnGridMin, x.columnGridMax, x.beamSpanRatio, x.trussSpanRatio, x.columnBaseSize, x.cantileverStep,
        x.scrapIrregularity, x.spiderGlazing, x.corrugatedCladding, x.crossBracing, x.exposedTrusses, x.diagridFacade,
        x.rooftopBillboard, x.frameMaterial, x.secondaryMaterial, x.claddingMaterial);
}
template <class R> void each(R& r, BuildingStyle::Foundation& x) {
    r(x.kind, x.material, x.capMaterial, x.beamMaterial, x.height, x.out, x.pileRadius, x.footingDepth, x.beacons);
}
template <class R> void each(R& r, BuildingInteriorGrammar& x) {
    r(x.form, x.support, x.fixture, x.decor, x.finish, x.frame, x.accent, x.emitter, x.lightTint, x.lightGain);
}
template <class R> void each(R& r, BuildingStyle::Sign& x) {
    r(x.material, x.frame, x.chance, x.width, x.depth, x.height);
}
template <class R> void each(R& r, BuildingStyle::Ribs& x) {
    r(x.material, x.width, x.depth, x.chance, x.light);
}
template <class R> void each(R& r, BuildingStyle::Hazard& x) {
    r(x.material, x.back, x.stripe, x.height);
}
template <class R> void each(R& r, BuildingStyle::Pipes& x) {
    r(x.material, x.bracket, x.radius, x.chance);
}
template <class R> void each(R& r, BuildingStyle::Buttresses& x) {
    r(x.material, x.width, x.out, x.height, x.chance);
}
template <class R> void each(R& r, BuildingStyle::Skirt& x) {
    r(x.material, x.height, x.out, x.plate, x.gap);
}
template <class R> void each(R& r, BuildingStyle::Crown& x) {
    r(x.material, x.height, x.out, x.light);
}
template <class R> void each(R& r, StructureKind& x) {
    r(x.body, x.id, x.massing, x.width, x.depth, x.height, x.taper, x.chamfer, x.roofRise, x.teamChance, x.bands,
        x.modulesMin, x.modulesMax, x.moduleWidth, x.moduleDepth, x.moduleHeight, x.towerChance, x.towerWidth, x.towerDepth,
        x.towerHeight, x.doorWidth, x.doorHeight, x.doors, x.legs, x.thrusters, x.pad, x.props, x.forms, x.facadeBay,
        x.facadeStorey, x.glazingFraction, x.profileRoofScale, x.wallMaterial, x.roofMaterial, x.jetty, x.cantileverStep,
        x.timberFrame, x.quoinsFullHeight, x.buttresses, x.battlements, x.chimney, x.dormers, x.shutters, x.windowArch,
        x.parapet, x.structuralSystem, x.foundationKind, x.portalKind, x.diagridFacade, x.rooftopBillboard, x.facadeSign);
}
template <class R> void each(R& r, BuildingStyle::StructureMaterials& x) {
    r(x.hull, x.plate, x.team, x.dark, x.pad, x.glow, x.beacon, x.exhaust, x.window);
}
template <class R> void each(R& r, BuildingStyleProp& x) {
    r(x.kind, x.material, x.min, x.max, x.x, x.y, x.z, x.tip);
}
template <class R> void each(R& r, BuildingStyle::RoofBlocks& x) {
    r(x.material, x.min, x.max, x.width, x.depth, x.height, x.light);
}
template <class R> void each(R& r, BuildingStyle::Parapet& x) {
    r(x.material, x.height, x.width, x.light);
}
template <class R> void each(R& r, BuildingStyle::Door& x) {
    r(x.frame, x.width, x.depth, x.light, x.canopy, x.canopyDepth, x.canopyHeight);
}
template <class R> void each(R& r, BuildingStyle::Window& x) {
    r(x.frame, x.glass, x.lit, x.width, x.depth, x.litChance, x.hood, x.strip, x.recess, x.sillDepth, x.lintelHeight,
        x.mullionCols, x.mullionRows, x.shutters, x.shutterMaterial, x.arch);
}
template <class R> void each(R& r, BuildingStyle::Corners& x) {
    r(x.material, x.width, x.depth, x.chamfer);
}
template <class R> void each(R& r, BuildingStyle::Band& x) {
    r(x.material, x.height, x.depth, x.light);
}
template <class R> void each(R& r, BuildingStyle::Base& x) {
    r(x.material, x.height, x.depth);
}
template <class R> void each(R& r, BuildingStyle::Panels& x) {
    r(x.material, x.accent, x.width, x.height, x.gap, x.accentChance, x.depth);
}
template <class R> void each(R& r, StyleMaterial& x) {
    r(x.id, x.color, x.metallic, x.roughness, x.emissive, x.emissiveStrength, x.textures, x.uvScale, x.uvOffset,
        x.uvRotation, x.normalScale, x.occlusionStrength, x.surfacePattern, x.surfaceSeed, x.surfaceResolution, x.signText);
}
template <class R> void each(R& r, FunctionalBuildingResult& x) {
    r(x.building, x.graph, x.anchors, x.error);
}
template <class R> void each(R& r, GeneratedBridge& x) {
    r(x.structure, x.piers, x.pontoons, x.trafficPassable, x.deckTopY, x.clearNavigationHeight, x.mainSpan, x.girderDepth,
        x.error);
}
template <class R> void each(R& r, StyledStructure& x) {
    r(x.mesh, x.boxes, x.gates, x.constructionSize, x.fitResidual, x.fitError, x.fitIterations, x.lights, x.roomVisualRanges,
        x.visualLods);
}
template <class R> void each(R& r, FunctionalBuildingRecipe& x) {
    r(x.width, x.height, x.depth, x.seed, x.floors, x.roomsX, x.roomsZ, x.features, x.roofProfile, x.roofRise, x.footprint,
        x.floorFootprints, x.walkableSetbacks, x.cornerChamfers, x.interiorProfile, x.furnitureDensity, x.interiorLighting,
        x.interiorDecor, x.roomUses, x.damageZones, x.pgsExterior, x.footingDepth, x.detailMode, x.targetTriangles,
        x.facadeSign, x.roofParapet); r.exact();
}
template <class R> void each(R& r, BridgeSpec& x) {
    r(x.scheme, x.material, x.length, x.width, x.deckHeight, x.waterLevel, x.footingDepth, x.spans, x.openFraction,
        x.liftClearance, x.sidewalks, x.streetLamps, x.seed, x.detail); r.exact(); r(x.targetTriangles);
}
template <class R> void each(R& r, BuildingGenerationOptions& x) {
    r(x.detail, x.targetTriangles, x.footingDepth, x.windowLighting); r.exact(); r(x.facadeSign);
}
template <class R> void each(R& r, StructureSize& x) {
    r(x.width, x.height, x.depth);
}
template <class R> void each(R& r, BuildingStyle& x) {
    r(x.id, x.name, x.materials, x.palettes, x.shell, x.interior, x.roof, x.panels, x.base, x.band, x.corners, x.window,
        x.door, x.parapet, x.roofBlocks, x.props, x.structure, x.structures, x.crown, x.skirt, x.buttresses, x.pipes,
        x.hazard, x.ribs, x.sign, x.interiorGrammar, x.foundation, x.engineering, x.portal, x.facade, x.roofStyle,
        x.proportions);
}

// Numbers and texts for Fledge.
inline constexpr bool kExact = std::is_same_v<Real, Fixed>;

struct Row {
    std::vector<double> n;
    std::string names;
    Row() { n.reserve(2048); }
    template <class... T> void operator()(const T&... x) { (put(x), ...); }
    void exact() { n.push_back(kExact); }
    fl_arr_f64 numbers() { return {n.data(), int64_t(n.size())}; }
    fl_str text() const { return fledge::detail::given(names); }

private:
    template <class T> void put(const T& x) {
        if constexpr (std::is_same_v<T, uint64_t>) { // as two halves: a double has no 64 bits
            n.push_back(double(x >> 32));
            n.push_back(double(uint32_t(x)));
        } else if constexpr (std::is_arithmetic_v<T>) n.push_back(double(x));
        else if constexpr (std::is_enum_v<T>) n.push_back(double(int(x)));
        else each(*this, const_cast<T&>(x));
    }
    void put(Real x) { n.push_back(x.toDouble()); }
    void put(const Vec3& x) { (*this)(x.x, x.y, x.z); }
    void put(const BuildingBox& x) { (*this)(x.min, x.max); }
    void put(const std::string& x) {
        n.push_back(double(x.size()));
        names += x;
    }
    template <class T, size_t N> void put(const std::array<T, N>& x) { for (const T& i : x) put(i); }
    template <class T> void put(const std::vector<T>& x) {
        n.push_back(double(x.size()));
        for (const T& i : x) put(i);
    }
    template <class K, class T> void put(const std::map<K, T>& x) {
        n.push_back(double(x.size()));
        for (const auto& [k, i] : x) (*this)(k, i);
    }
};

// What Fledge tells while it works (house_mesh.fdg): the triangles of each material, that a mesh is complete, the row at the end.
struct Told {
    struct Mesh {
        size_t vertices;
        std::vector<StyledPart> parts;
    };
    std::vector<Mesh> meshes;
    std::vector<StyledPart> open;
    std::vector<double> row;

    static void hear(void* self, void* data, int32_t what, int32_t count) {
        auto& told = *static_cast<Told*>(self);
        if (what >= 0) {
            const auto* first = static_cast<const uint32_t*>(data);
            told.open.push_back({what, std::vector<uint32_t>(first, first + count)});
        } else if (what == -1) {
            told.meshes.push_back({size_t(count), std::move(told.open)});
            told.open.clear();
        } else {
            const auto* first = static_cast<const double*>(data);
            told.row.assign(first, first + count);
        }
    }
};

template <class T> T number(double x) {
    if constexpr (kExact) return T::fromRatio(int64_t(x * 65536.0), 65536);
    else return T::fromDouble(x);
}

// Reads a row back. Meshes come in the order in which they were told.
struct Back {
    const double* n;
    Told* told = nullptr;
    const StyledVertex* v = nullptr;
    size_t mesh = 0;

    template <class... T> void operator()(T&... x) { (get(x), ...); }
    void exact() {}

private:
    template <class T> void get(T& x) {
        if constexpr (std::is_same_v<T, uint64_t>) {
            x = uint64_t(n[0]) << 32 | uint64_t(n[1]);
            n += 2;
        } else if constexpr (std::is_same_v<T, bool>) x = *n++ != 0;
        else if constexpr (std::is_unsigned_v<T>) x = T(int64_t(*n++));
        else if constexpr (std::is_arithmetic_v<T>) x = T(*n++);
        else if constexpr (std::is_enum_v<T>) x = T(int(*n++));
        else each(*this, x);
    }
    void get(Real& x) {
        x = number<Real>(*n++);
    }
    void get(Vec3& x) { (*this)(x.x, x.y, x.z); }
    void get(BuildingBox& x) { (*this)(x.min, x.max); }
    void get(std::string& x) {
        x.resize(size_t(*n++));
        for (char& c : x) c = char(*n++);
    }
    template <class T, size_t N> void get(std::array<T, N>& x) { for (T& i : x) get(i); }
    template <class T> void get(std::vector<T>& x) {
        x.resize(size_t(*n++));
        for (T& i : x) get(i);
    }
    template <class K, class T> void get(std::map<K, T>& x) {
        for (size_t count = size_t(*n++); count > 0; --count) {
            const K key = K(*n++);
            get(x[key]);
        }
    }
    void get(StyledMesh& x) {
        Told::Mesh& from = told->meshes[mesh++];
        x.vertices.assign(v, v + from.vertices);
        v += from.vertices;
        x.parts = std::move(from.parts);
        n += 2; // how many vertices and corners
        (*this)(x.materials);
        for (float& c : x.boundsMin) get(c);
        for (float& c : x.boundsMax) get(c);
    }
};

} // namespace nemi::lib::systems
