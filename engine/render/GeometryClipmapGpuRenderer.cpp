// The ground around the eye on the graphics card. Which shaders there are, what a draw may be and which blocks it has is
// engine/fledge/land_passes.fdg; this file holds what callers share: views, materials, masks and the memory behind them.
#include "GeometryClipmapTemporalHistory.h"
#include "GroundCalls.h"
#include "engine/compute/fledge/DeviceDoor.h"

namespace nemi::render {
namespace {
using Pass = GeometryClipmapGpuPass;
using gfx::PixelFormat;

static_assert(int(Pass::ReceiverColour) == LandPass_Receiver && int(Pass::SpotShadow) == LandPass_Spot && int(LandVariant::Shows::Depth) == LandShows_Depth &&
              int(LandVariant::Relief::Rest) == LandRelief_Rest && int(macro::TileModelPass::Candidate) == LandTile_Candidate);
static_assert(sizeof(GeometryClipmapTransitionVertex) == sizeof(SeamVertex) && sizeof(GeometryClipmapBlockDraw) == sizeof(BlockDraw));

bool isNative(const gfx::Device& d) { return d.info().backend == gfx::Backend::Metal || d.info().backend == gfx::Backend::Vulkan; }
bool sampleFormatGood(PixelFormat f) { return f == PixelFormat::RGBA16F || f == PixelFormat::RGBA32F; }
bool mapCurrent(const TerrainControlPbrLease& material) {
    const auto& window = material->atlas->window;
    return window.source && window.source->stamp() == window.stamp;
}
bool onlyPaged(const TerrainControlPbrLease& material) { return material->assets->textureMode == TerrainControlTextureMode::Virtual; }

// In the first square a layer after those of the squares has the heights that the material has not moved.
void nameOriginalHeights(const GeometryClipmapGpuView& view, GeometryClipmapDrawUniforms& u) {
    if (!view.residualReference || !view.displacement) return;
    const auto& l = view.window.plan.levels[0];
    const auto span = view.displacement->terrainTileSpanCm;
    u.mask = {int32_t(span), int32_t(geometryClipmapPositiveMod(l.originXcm, uint32_t(span))), int32_t(geometryClipmapPositiveMod(l.originZcm, uint32_t(span))),
              int32_t(view.window.plan.count)};
}
} // namespace

struct GeometryClipmapGpuRenderer::Look : LandWear {
    static Look plain(LandShows shows, bool seam) {
        Look l{};
        l.shows = shows, l.seam = seam;
        return l;
    }
    static Look of(const TerrainControlPbrLease& material, bool seam, bool pages) {
        Look l{};
        l.seam = seam, l.pages = pages, l.far = bool(material->farControl), l.fine = bool(material->macroAppearance);
        return l;
    }
    Look with(LandShows s) const {
        Look l = *this;
        l.shows = s;
        if (s == LandShows_Pages) l.pages = true, l.fine = false;
        return l;
    }
    Look tiled(macro::TileModelPass phase, PixelFormat samples) const {
        Look l = *this;
        l.tile = LandTile(phase), l.exact = samples == PixelFormat::RGBA32F;
        return l;
    }
    Look raised(bool heights, bool rest) const {
        Look l = *this;
        l.fine = true, l.relief = rest ? LandRelief_Rest : heights ? LandRelief_Heights : LandRelief_Grains;
        return l;
    }
    size_t uniformBytes() const {
        if (relief) return sizeof(TerrainControlMacroGrainGpuUniforms);
        return pages ? sizeof(TerrainControlVirtualUniforms) : lamps ? sizeof(LightUniforms) : 0;
    }
};

struct GeometryClipmapGpuRenderer::Request {
    const GeometryClipmapGpuLease& view;
    const GeometryClipmapMaskedPlan* mask;
    const std::array<float, 16>& vp;
    GeometryClipmapRenderOriginCm origin;
    Pass pass;
    float morphCells;
    std::array<float, 3> colour;
    const TerrainControlPbrLease& material;
    const std::function<void()>& bindSunFrame;
    const TerrainControlFeedbackSelection* feedback;
    const GeometryClipmapDrawRecorder& record;
    const GeometryClipmapMacroGrainLease& grain;
    const GeometryClipmapLocalLighting* lamps;
};

GeometryClipmapGpuRenderer::GeometryClipmapGpuRenderer(GeometryClipmapSettings settings, uint32_t capacity) : settings_(settings) {
    validateGeometryClipmapSettings(settings_);
    if (!capacity || capacity > 32) throw std::invalid_argument("GeometryClipmap GPU atlas capacity");
    slots_.resize(capacity), transitionSlots_.resize(capacity);
}

// ---- variants of the shaders

// Makes a variant once, whether that succeeds or not.
bool GeometryClipmapGpuRenderer::make(const Look& look) {
    const auto [at, fresh] = variants_.try_emplace(nemi_fdg_land_number(look));
    Variant& v = at->second;
    if (!fresh) return v.pipeline.valid();
    used(device_->gpuSubmissionFence());
    v.texts = landTexts({.shows = LandVariant::Shows(look.shows), .seam = look.seam, .pages = look.pages, .farMaps = look.far, .look = look.fine, .lamps = look.lamps,
                         .tile = look.tile != LandTile_None, .tileCentre = look.tile == LandTile_Centre, .relief = LandVariant::Relief(look.relief),
                         .tileCandidate = look.tile == LandTile_Candidate});
    gfx::DeviceDoor door{*device_};
    const ThreadMemory memory;
    const LandMade made = nemi_fdg_land_make(door.door(), look, int(colourFormat_), given(v.texts.vertex), given(v.texts.fragment), given(v.texts.metal));
    v.shader = {uint32_t(made.shader)}, v.pipeline = {uint32_t(made.pipeline)};
    return v.pipeline.valid();
}

// The same for a variant that draws: also ready for its picture now.
bool GeometryClipmapGpuRenderer::prepareLook(const Look& look) {
    auto& d = *device_;
    const LandTarget to = nemi_fdg_land_target(look, int(colourFormat_));
    const auto format = PixelFormat(to.format);
    if (d.maxFragmentTextureSlots() < to.slots || d.maxUniformBytes() < look.uniformBytes() || !d.supports(format) || (look.tile && !d.supports(PixelFormat::RGBA32F)))
        return false;
    const bool made = make(look);
    Variant& v = variants_[nemi_fdg_land_number(look)];
    return v.ready = made && d.warmPipelineColorStatus(v.pipeline, format) == gfx::Device::PipelineColorWarmStatus::Ready;
}
bool GeometryClipmapGpuRenderer::prepareBoth(Look look, bool transition) {
    look.seam = false;
    if (!prepareLook(look)) return false;
    look.seam = true;
    return !transition || prepareLook(look);
}
bool GeometryClipmapGpuRenderer::ready(const Look& look) const {
    const auto at = variants_.find(nemi_fdg_land_number(look));
    return at != variants_.end() && at->second.ready;
}
// A frame with MACRO needs all four, as tiles of the picture are drawn again.
bool GeometryClipmapGpuRenderer::grainsReady(Look look) const {
    for (int tile = LandTile_None; tile <= LandTile_Candidate; ++tile) {
        look.tile = LandTile(tile);
        if (!ready(look)) return false;
    }
    return true;
}
gfx::PipelineHandle GeometryClipmapGpuRenderer::pipeline(const Look& look) const {
    const auto at = variants_.find(nemi_fdg_land_number(look));
    return at == variants_.end() ? gfx::PipelineHandle{} : at->second.pipeline;
}

bool GeometryClipmapGpuRenderer::initialize(gfx::Device& d, PixelFormat format) {
    if (device_) return device_ == &d && ready_ && colourFormat_ == format;
    const auto fence = d.gpuSubmissionFence();
    if (!fence || !d.gpuHealthy() || !d.canUpdateSharedBuffers() || !d.supports(PixelFormat::R32F) || !d.supportsTextureDimension(gfx::TextureDimension::Texture2DArray) ||
        (format != PixelFormat::RGBA8 && format != PixelFormat::RGBA8_sRGB && format != PixelFormat::RGBA16F) || !d.supports(format))
        return false;
    auto topology = std::make_unique<GeometryClipmapBlockTemplates>(settings_.quarterCells);
    const uint32_t side = 4 * settings_.quarterCells + 1;
    std::vector<std::array<float, 2>> points(size_t(side) * side);
    for (uint32_t i = 0; i < points.size(); ++i) {
        const auto v = topology->vertex(i);
        points[i] = {float(v.x), float(v.z)};
    }
    const size_t bytes = points.size() * sizeof(points[0]) + topology->indices().size_bytes();
    auto budget = d.acquireGpuAllocationBudget();
    if (!budget || !budget->reserve(bytes)) return false;
    budget_ = std::move(budget), meshCharge_ = bytes, device_ = &d;
    colourFormat_ = format, lastFence_ = fence;
    gfx::BufferDesc buffer{};
    buffer.type = gfx::BufferType::Vertex, buffer.usage = gfx::Usage::Immutable;
    buffer.size = points.size() * sizeof(points[0]), buffer.data = points.data(), buffer.label = "GeometryClipmap immutable lattice";
    vertex_ = d.createBuffer(buffer);
    if (!vertex_.valid()) return false;
    buffer.type = gfx::BufferType::Index, buffer.label = "GeometryClipmap immutable topology";
    for (uint32_t i = 0; i < index_.size(); ++i) {
        const auto order = topology->indices(GeometryClipmapTopology(i));
        buffer.size = order.size_bytes(), buffer.data = order.data();
        index_[i] = d.createBuffer(buffer), counts_[i] = uint32_t(order.size());
        if (!index_[i].valid()) return false;
    }
    blockTemplates_ = std::move(topology);
    stats_.immutableBufferBytes = bytes;
    return ready_ = make(Look::plain(LandShows_Plain, false)) && make(Look::plain(LandShows_Depth, false));
}

// ---- heights

GeometryClipmapGpuRenderer::Slot* GeometryClipmapGpuRenderer::slotOf(const GeometryClipmapGpuLease& view) {
    for (auto& slot : slots_)
        if (slot.view == view) return &slot;
    return nullptr;
}

bool GeometryClipmapGpuRenderer::owns(const GeometryClipmapGpuLease& view) const noexcept {
    return view && ready_ && std::any_of(slots_.begin(), slots_.end(), [&](const auto& slot) {
        return slot.view == view && slot.window && *slot.window == view->window && slot.texture.valid();
    });
}

GeometryClipmapGpuLease GeometryClipmapGpuRenderer::prepare(gfx::Device& d, GeometryClipmapHeightPages& pages, uint64_t observerId, const GeometryClipmapPlan& plan,
                                                           size_t maxTexels, const GeometryClipmapDisplacementLease& displacement,
                                                           std::optional<GeometryClipmapBakedMorphSettings> bakedMorph) {
    if (!usable(d) || !observerId || !d.canUpdateSharedBuffers()) return defer();
    if (plan.count != settings_.levels || plan.quarterCells != settings_.quarterCells || plan.levels[0].spacingCm != settings_.baseSpacingCm)
        throw std::invalid_argument("GeometryClipmap GPU plan/config mismatch");
    validateGeometryClipmapHeightPlan(plan, pages.worldLimitCm());
    if (displacement && !geometryClipmapDisplacementCurrent(displacement, plan, observerId)) return defer();
    if (bakedMorph && (displacement || !validGeometryClipmapBakedMorphSettings(plan, *bakedMorph))) return defer();
    if (source_ && source_ != &pages) throw std::invalid_argument("GeometryClipmap GPU renderer belongs to another world cache");
    source_ = &pages, sourceIdentity_ = pages.sourceIdentity();
    const auto stamp = pages.stamp();
    if (d.warmPipelineColorStatus(pipeline(Look::plain(LandShows_Plain, false)), colourFormat_) != gfx::Device::PipelineColorWarmStatus::Ready) return defer();
    for (auto& slot : slots_) {
        if (!slot.view || slot.view->observerId != observerId || !slot.window || slot.window->plan != plan || slot.window->stamp != stamp) continue;
        const auto& baked = slot.view->bakedMorph;
        if (slot.view->displacement == displacement && bool(baked) == bool(bakedMorph) && (!baked || baked->settings == *bakedMorph)) return slot.view;
    }
    // Heights that a material has moved, or that are mixed for a change between squares, belong to one plan: they are always made anew.
    const auto changed = [](const GeometryClipmapGpuLease& v) { return v && (v->displacement || v->bakedMorph); };
    std::array<LandRoom, 32> rooms;
    for (size_t i = 0; i < slots_.size(); ++i) {
        const Slot& s = slots_[i];
        const bool scrolls = s.window && s.observerId == observerId && !displacement && !bakedMorph && !changed(s.view) && pages.canReuse(s.window->stamp);
        rooms[i] = {int64_t(s.fence), s.view && s.view.use_count() > 1 ? -1 : scrolls ? 3 : s.texture.valid() ? 2 : 1};
    }
    const int chosen = nemi_fdg_land_free(items(std::span(rooms).first(slots_.size())), int64_t(d.gpuCompletedFence()));
    if (chosen < 0) return defer();
    Slot& slot = slots_[size_t(chosen)];
    const bool anew = displacement || bakedMorph || changed(slot.view);
    auto batch = prepareGeometryClipmapHeights(pages, plan, anew ? std::optional<GeometryClipmapHeightWindow>{} : slot.window, maxTexels);
    if (!batch) return defer();
    GeometryClipmapBakedMorphLease baked;
    if (bakedMorph && !(baked = bakeGeometryClipmapMorph(pages, *batch, *bakedMorph))) return defer();
    const uint32_t side = 4 * plan.quarterCells + 1;
    const size_t square = size_t(side) * side;
    // The heights before the material moved them count among the texels that may be sent. Without room for them the ground is still drawn.
    bool wantOriginal = displacement && displacement->residual && d.maxFragmentTextureSlots() >= kTerrainMacroReliefTextureSlots && batch->metres.size() >= square &&
                        square <= maxTexels - batch->metres.size() && isNative(d);
    std::vector<float> original;
    if (wantOriginal) original.assign(batch->metres.begin(), batch->metres.begin() + ptrdiff_t(square));
    if (displacement && !combineGeometryClipmapDisplacement(*batch, *displacement)) return defer();
    const auto fence = d.gpuSubmissionFence();
    const auto allocate = [&](bool withOriginal) {
        auto desc = geometryClipmapHeightTextureDesc(settings_);
        if (withOriginal) ++desc.arrayLayers;
        const size_t bytes = size_t(desc.width) * desc.height * desc.arrayLayers * sizeof(float);
        if (!budget_->reserve(bytes)) return false;
        gfx::TextureHandle texture{};
        try {
            texture = d.createTexture(desc);
        } catch (...) {
            budget_->retire(bytes, 0);
            throw;
        }
        if (!texture.valid()) return budget_->retire(bytes, 0), false;
        // Nobody reads the old one, which stays until the new one is there.
        if (slot.texture.valid()) {
            d.destroyTexture(slot.texture);
            budget_->retire(slot.bytes, 0), stats_.atlasBytes -= slot.bytes;
        } else ++stats_.residentAtlases;
        slot.texture = texture, slot.bytes = bytes, slot.referenceStorage = withOriginal;
        slot.view.reset(), slot.window.reset(), stats_.atlasBytes += bytes;
        slot.fence = fence, used(fence);
        return true;
    };
    if (wantOriginal && !slot.referenceStorage && !allocate(true)) wantOriginal = false;
    if (!slot.texture.valid() && !allocate(false)) return defer();
    batch->before = slot.window;
    slot.view.reset();
    slot.fence = fence, used(fence);   // also when sending fails halfway
    bool sent = false, originalSent = false;
    try {
        sent = publishGeometryClipmapHeightTexture(d, slot.texture, settings_, pages, *batch, slot.window, true);
        if (sent && wantOriginal && slot.referenceStorage && d.gpuHealthy()) {
            gfx::TextureUploadDesc u{};
            u.arrayLayer = int(plan.count), u.width = u.height = int(side);
            u.rowPitchBytes = int(side * sizeof(float)), u.slicePitchBytes = int(square * sizeof(float)), u.data = original.data();
            originalSent = d.updateTextureRegion(slot.texture, u);
        }
    } catch (...) {
        slot.window.reset();
        throw;
    }
    if (!sent || !d.gpuHealthy()) return slot.window.reset(), defer();
    slot.observerId = observerId;
    slot.view = std::make_shared<const GeometryClipmapGpuView>(GeometryClipmapGpuView{batch->after, observerId, displacement, originalSent, baked});
    stats_.uploadBytes += (batch->metres.size() + (originalSent ? square : 0)) * sizeof(float);
    stats_.uploadRectangles += batch->uploads.size() + originalSent;
    stats_.residualReferenceUploads += originalSent;
    stats_.displacementUploads += bool(displacement);
    stats_.bakedMorphUploads += bool(baked);
    return slot.view;
}

// ---- before a frame

bool GeometryClipmapGpuRenderer::frameReady(const GeometryClipmapGpuLease& view) const {
    return device_ && usable(*device_) && device_->canUpdateSharedBuffers() && owns(view);
}
bool GeometryClipmapGpuRenderer::materialReady(const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material, GeometryClipmapRenderOriginCm origin) const {
    return frameReady(view) && terrainControlPbrMatches(material, origin, view->observerId) && mapCurrent(material);
}
static bool movedGood(const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material, bool transition) {
    const auto& moved = view->displacement;
    return !moved || (!transition && moved->material.lock() == material && geometryClipmapDisplacementCurrent(moved, view->window.plan, view->observerId));
}

bool GeometryClipmapGpuRenderer::preparePbr(const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material, GeometryClipmapRenderOriginCm origin, bool transition) {
    if (!materialReady(view, material, origin) || !movedGood(view, material, transition)) return false;
    auto& d = *device_;
    if (d.maxUniformBytes() < (material->macroAppearance ? std::max(sizeof(TerrainControlMacroGpuUniforms), sizeof(TerrainControlPbrUniforms)) : sizeof(TerrainControlPbrUniforms)))
        return false;
    if (!prepareBoth(Look::of(material, false, false), transition) || !pinTerrainControlPbr(d, material)) return false;
    const bool paged = material->virtualTexture && prepareBoth(Look::of(material, false, true), transition) && pinTerrainControlVirtual(d, material->virtualTexture);
    return paged || !onlyPaged(material);
}

bool GeometryClipmapGpuRenderer::prepareReceivers(const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material, GeometryClipmapRenderOriginCm origin,
                                                  uint8_t mask, bool transition) {
    if (!validGeometryClipmapReceivers(mask) || !geometryClipmapReceiverRouteStable(material) || !device_ || !device_->supports(PixelFormat::RGBA16F) ||
        !preparePbr(view, material, origin, transition))
        return false;
    const Look look = Look::of(material, false, bool(material->virtualTexture));
    return (!(mask & kGeometryClipmapMaterialReceiver) || prepareBoth(look.with(LandShows_Material), transition)) &&
           (!(mask & kGeometryClipmapSurfaceReceiver) || prepareBoth(look.with(LandShows_Surface), transition));
}

bool GeometryClipmapGpuRenderer::prepareCheckedReceivers(const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material, GeometryClipmapRenderOriginCm origin,
                                                         bool transition) {
    return device_ && colourFormat_ == PixelFormat::RGBA16F && isNative(*device_) && prepareReceivers(view, material, origin, kGeometryClipmapReceivers, transition);
}

bool GeometryClipmapGpuRenderer::prepareCheckedMacroReceivers(const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material, GeometryClipmapRenderOriginCm origin,
                                                              const GeometryClipmapMacroGrainLease& grain, bool transition) {
    if (!device_ || !device_->canUpdateSharedBuffers() || !view || view->displacement || !material || !material->assets || material->virtualTexture || material->farControl ||
        material->assets->textureMode != TerrainControlTextureMode::Direct || !grain || grain->residual || grain->sampleColorFormat != PixelFormat::RGBA16F ||
        !macroRaySourceCurrent(*device_, view, material, grain) || !prepareCheckedReceivers(view, material, origin, transition))
        return false;
    const Look look = Look::of(material, false, false).raised(bool(grain->relief), false);
    return prepareBoth(look, transition) && prepareBoth(look.with(LandShows_Material), transition) && prepareBoth(look.with(LandShows_Surface), transition);
}

bool GeometryClipmapGpuRenderer::prepareAuxiliary(const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material, GeometryClipmapRenderOriginCm origin,
                                                  GeometryClipmapAuxiliaryPasses passes, bool transition) {
    if (!passes.any() || !frameReady(view) || !isNative(*device_)) return false;
    if (passes.spotCaster && transition && !pipeline(Look::plain(LandShows_Depth, true)).valid()) return false;
    return !passes.planarMirror ||
           (geometryClipmapMirrorFormat(colourFormat_) && geometryClipmapReceiverRouteStable(material) && preparePbr(view, material, origin, transition));
}

bool GeometryClipmapGpuRenderer::prepareStaticTemporal(const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material, GeometryClipmapRenderOriginCm origin,
                                                       bool transition) {
    return device_ && colourFormat_ == PixelFormat::RGBA16F && geometryClipmapReceiverRouteStable(material) && !material->virtualTexture && isNative(*device_) &&
           preparePbr(view, material, origin, transition);
}

bool GeometryClipmapGpuRenderer::prepareLocalLighting(const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material, GeometryClipmapRenderOriginCm origin,
                                                      bool transition) {
    if (!device_ || !geometryClipmapMirrorFormat(colourFormat_) || !geometryClipmapReceiverRouteStable(material) || !isNative(*device_)) return false;
    Look look = Look::of(material, false, bool(material->virtualTexture));
    look.lamps = true;
    return device_->maxFragmentTextureSlots() >= nemi_fdg_land_target(look, int(colourFormat_)).slots && device_->maxUniformBytes() >= sizeof(LightUniforms) &&
           preparePbr(view, material, origin, transition) && prepareBoth(look, transition);
}

bool GeometryClipmapGpuRenderer::prepareVirtualFeedback(const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material, GeometryClipmapRenderOriginCm origin,
                                                        bool transition) {
    return materialReady(view, material, origin) && movedGood(view, material, transition) && material->virtualTexture && terrainControlVirtualCurrent(material->virtualTexture) &&
           prepareBoth(Look::of(material, false, true).with(LandShows_Pages), transition) && pinTerrainControlPbr(*device_, material) &&
           pinTerrainControlVirtual(*device_, material->virtualTexture);
}

// ---- masks and the meshes between squares

bool GeometryClipmapGpuRenderer::ownsMasked(const GeometryClipmapGpuLease& view, const GeometryClipmapMaskedPlan& mask) const {
    if (!owns(view) || !blockTemplates_ || !mask.selected() || mask.window != view->window) return false;
    const auto count = [](const auto& list) { return int32_t(std::min(list.size(), size_t(INT32_MAX))); };
    const LandMask m{.span = mask.tileSpanCm, .cells = mask.morphCells, .tiles = count(mask.suppressed), .seams = count(mask.transition.indices),
                     .points = count(mask.transition.vertices), .version = mask.coverageVersion != 0};
    if (!nemi_fdg_land_good_mask(m, int32_t(settings_.quarterCells), rings(view->window.plan), fledge::detail::view(blockTemplates_->starts()), items(std::span(mask.blocks)))) return false;
    if (view->displacement && (!mask.transition.empty() || mask.tileSpanCm != view->displacement->terrainTileSpanCm)) return false;
    return !view->bakedMorph || (mask.transition.empty() && !view->displacement &&
                                 geometryClipmapBakedMorphMatches(*view->bakedMorph, view->window, {mask.morphCells, mask.tileSpanCm}));
}

GeometryClipmapGpuLease GeometryClipmapGpuRenderer::prepareSelectedBakedMorph(const GeometryClipmapGpuLease& base, const GeometryClipmapMaskedPlan& mask, size_t maxTexels) {
    if (!device_ || !usable(*device_) || !device_->canUpdateSharedBuffers() || !source_ || maxTexels > kGeometryClipmapMaxHeightTexels || !ownsMasked(base, mask) ||
        source_->stamp() != mask.window.stamp)
        return {};
    if (base->bakedMorph) return base;
    if (mask.morphCells == 0.f || std::none_of(mask.blocks.begin(), mask.blocks.end(), [&](const auto& b) { return b.level + 1 < mask.window.plan.count; })) return base;
    if (base->displacement || !mask.transition.empty()) return {};
    auto selected = prepare(*device_, *source_, base->observerId, base->window.plan, maxTexels, {}, GeometryClipmapBakedMorphSettings{mask.morphCells, mask.tileSpanCm});
    if (!selected || !selected->bakedMorph || selected->observerId != base->observerId || !ownsMasked(selected, mask) || source_->stamp() != mask.window.stamp) return {};
    return selected;
}

void GeometryClipmapGpuRenderer::releaseTransitionSlot(gfx::Device& d, TransitionSlot& slot) {
    if (slot.vertex.valid()) d.destroyBuffer(slot.vertex);
    if (slot.index.valid()) d.destroyBuffer(slot.index);
    if (slot.bytes) budget_->retire(slot.bytes, 0), stats_.transitionBytes -= slot.bytes;
    slot = {};
}

bool GeometryClipmapGpuRenderer::prepareMasked(const GeometryClipmapGpuLease& view, const std::shared_ptr<const GeometryClipmapMaskedPlan>& mask) {
    if (!device_ || !usable(*device_) || !device_->canUpdateSharedBuffers() || !mask || !ownsMasked(view, *mask)) return false;
    const auto& mesh = mask->transition;
    if (mesh.empty()) return true;
    auto& d = *device_;
    const auto refuse = [&] { return ++stats_.deferred, false; };
    const Look seam = Look::plain(LandShows_Plain, true);
    if (!nemi_fdg_land_good_seams(items(std::span(mesh.vertices)), fledge::detail::view(std::span(mesh.indices))) || !make(seam) || !make(seam.with(LandShows_Depth)) ||
        d.warmPipelineColorStatus(pipeline(seam), colourFormat_) != gfx::Device::PipelineColorWarmStatus::Ready)
        return refuse();
    for (auto& slot : transitionSlots_) {
        if (slot.mask == mask) return true;
        // The same mesh again: whoever has the old mask still finds its own.
        if (slot.mask && slot.mask.use_count() == 1 && slot.mask->transition == mesh) return slot.mask = mask, true;
    }
    std::array<LandRoom, 32> rooms;
    for (size_t i = 0; i < transitionSlots_.size(); ++i) {
        const auto& s = transitionSlots_[i];
        rooms[i] = {int64_t(s.fence), s.mask && s.mask.use_count() > 1 ? -1 : s.bytes ? 1 : 2};
    }
    const int chosen = nemi_fdg_land_free(items(std::span(rooms).first(transitionSlots_.size())), int64_t(d.gpuCompletedFence()));
    if (chosen < 0) return refuse();
    auto& slot = transitionSlots_[size_t(chosen)];
    releaseTransitionSlot(d, slot);
    gfx::BufferDesc vertices{}, indices{};
    vertices.type = gfx::BufferType::Vertex, indices.type = gfx::BufferType::Index, vertices.usage = indices.usage = gfx::Usage::Immutable;
    vertices.size = std::span(mesh.vertices).size_bytes(), vertices.data = mesh.vertices.data(), vertices.label = "GeometryClipmap transition vertices";
    indices.size = std::span(mesh.indices).size_bytes(), indices.data = mesh.indices.data(), indices.label = "GeometryClipmap transition indices";
    if (!budget_->reserve(vertices.size + indices.size)) return refuse();
    slot.bytes = vertices.size + indices.size, stats_.transitionBytes += slot.bytes;
    slot.fence = d.gpuSubmissionFence(), used(slot.fence);
    slot.vertex = d.createBuffer(vertices);
    if (!slot.vertex.valid()) return refuse();
    slot.index = d.createBuffer(indices);
    if (!slot.index.valid() || !d.gpuHealthy()) return refuse();
    slot.mask = mask, ++stats_.transitionUploads;
    return true;
}

// ---- drawing

bool GeometryClipmapGpuRenderer::draw(gfx::Device& d, const GeometryClipmapGpuLease& view, const std::array<float, 16>& vp, GeometryClipmapRenderOriginCm origin, Pass pass,
                                      float morphCells, std::array<float, 3> colour, const TerrainControlPbrLease& material, const std::function<void()>& bindSunFrame,
                                      const TerrainControlFeedbackSelection* feedbackSelection, const GeometryClipmapDrawRecorder& record,
                                      const GeometryClipmapMacroGrainLease& grain, const GeometryClipmapLocalLighting* localLighting) {
    return usable(d) && owns(view) && !view->bakedMorph &&
           drawWith(d, {view, nullptr, vp, origin, pass, morphCells, colour, material, bindSunFrame, feedbackSelection, record, grain, localLighting});
}

bool GeometryClipmapGpuRenderer::drawMasked(gfx::Device& d, const GeometryClipmapGpuLease& view, const GeometryClipmapMaskedPlan& mask, const std::array<float, 16>& vp,
                                            GeometryClipmapRenderOriginCm origin, Pass pass, std::array<float, 3> colour, const TerrainControlPbrLease& material,
                                            const std::function<void()>& bindSunFrame, const TerrainControlFeedbackSelection* feedbackSelection,
                                            const GeometryClipmapDrawRecorder& record, const GeometryClipmapMacroGrainLease& grain,
                                            const GeometryClipmapLocalLighting* localLighting) {
    return usable(d) && ownsMasked(view, mask) &&
           drawWith(d, {view, &mask, vp, origin, pass, mask.morphCells, colour, material, bindSunFrame, feedbackSelection, record, grain, localLighting});
}

bool GeometryClipmapGpuRenderer::drawWith(gfx::Device& d, const Request& r) {
    const auto& view = r.view;
    const auto& material = r.material;
    const auto& grain = r.grain;
    const auto& plan = view->window.plan;
    Slot& slot = *slotOf(view);
    TransitionSlot* seams = nullptr;
    if (r.mask && !r.mask->transition.empty()) {
        for (auto& s : transitionSlots_)
            if (s.mask.get() == r.mask) seams = &s;
        if (!seams || !seams->vertex.valid() || !seams->index.valid()) return false;   // the squares alone would leave holes
    }
    if (view->displacement && !geometryClipmapIsDepth(r.pass) && (!material || view->displacement->material.lock() != material)) return false;
    auto uniforms = makeGeometryClipmapLevelUniforms(plan, r.vp, r.origin, view->displacement || view->bakedMorph ? 0.f : r.morphCells, r.colour,
                                                     r.mask ? r.mask->tileSpanCm : 0);
    nameOriginalHeights(*view, uniforms[0]);

    LandAsk ask{};
    ask.pass = LandPass(r.pass), ask.format = int(colourFormat_), ask.native = isNative(d), ask.masked = r.mask, ask.recorded = bool(r.record);
    ask.sun = bool(r.bindSunFrame), ask.lamps = r.lamps, ask.wishes = r.feedback, ask.moved = bool(view->displacement);
    if (material) {
        ask.material = true, ask.steady = geometryClipmapReceiverRouteStable(material), ask.paged = bool(material->virtualTexture);
        ask.direct = material->assets->textureMode == TerrainControlTextureMode::Direct;
        ask.far = bool(material->farControl), ask.fine = bool(material->macroAppearance);
    }
    if (grain) ask.grains = true, ask.heights = bool(grain->relief), ask.rest = bool(grain->residual), ask.exact = grain->sampleColorFormat != PixelFormat::RGBA16F;
    if (!nemi_fdg_land_may(ask) || (r.lamps && !validGeometryClipmapLocalLighting(d, *r.lamps))) return false;
    if (material && !terrainControlPbrMatches(material, r.origin, view->observerId)) return false;
    const bool pages = r.pass == Pass::VirtualFeedback, lit = material && !pages, told = lit && r.record;
    const bool strict = geometryClipmapIsReceiver(r.pass) || geometryClipmapIsAuxiliary(r.pass);
    const bool strictGrains = strict && grain;   // land_passes.fdg has refused where that is not possible
    const auto grainsCurrent = [&] { return grain && grainMatches(d, view, material, r.vp, grain); };
    if (strictGrains && (!grainsCurrent() || !macroRaySourceCurrent(d, view, material, grain))) return false;

    const auto look = [&](bool paged, bool grains, bool seam) { return Look{nemi_fdg_land_look(ask, paged, grains, seam)}; };
    const auto bothReady = [&](Look l) {
        l.seam = false;
        if (!ready(l)) return false;
        l.seam = true;
        return !seams || ready(l);
    };
    bool paged = false;
    std::optional<TerrainControlPbrDrawTextures> textures;
    std::optional<TerrainControlVirtualUniforms> wishes;
    if (pages) {
        if (!bothReady(look(true, false, false))) return false;
        wishes = terrainControlFeedbackUniforms(material->virtualTexture, *r.feedback);
        if (!wishes || !pinTerrainControlVirtual(d, material->virtualTexture)) return false;
    } else if (lit) {
        if (!bothReady(Look::of(material, false, false))) return false;
        paged = material->virtualTexture && bothReady(Look::of(material, false, true)) && pinTerrainControlVirtual(d, material->virtualTexture);
        if (!paged && (onlyPaged(material) || (strict && r.pass != Pass::StaticColour && material->virtualTexture))) return false;
    }
    if (material && !(textures = pinTerrainControlPbr(d, material))) return false;
    // A strict pass never takes another variant than it asked for.
    if (strict && lit && (!bothReady(look(paged, false, false)) || (strictGrains && !bothReady(look(paged, true, false))))) return false;
    bool grains = strictGrains || (lit && !strict && grainsCurrent() && grainsReady(look(paged, true, false)) && (!seams || grainsReady(look(paged, true, true))));

    const auto fence = d.gpuSubmissionFence();
    slot.fence = std::max(slot.fence, fence), used(fence);
    if (seams) seams->fence = std::max(seams->fence, fence);
    // Told draws are those that the card surely has. If MACRO cannot be bound, the ground is drawn without.
    const auto bind = [&](bool seam) -> gfx::PipelineHandle {
        auto p = pipeline(look(paged, grains, seam));
        if (!told && !strict) return d.setPipeline(p), p;
        if (d.setPipelineChecked(p)) return p;
        if (!told || !grains) return {};
        grains = false, p = pipeline(look(paged, false, seam));
        return d.setPipelineChecked(p) ? p : gfx::PipelineHandle{};
    };
    const auto bindMaterial = [&] {
        if (!material) return;
        if (lit) r.bindSunFrame();
        bindTerrainControlPbr(d, *material, *textures, paged);
        if (lit && ask.fine) bindTerrainControlMacroAppearance(d, *material);
        if (grains) {
            d.setUniforms(kLandGrainsUniform, &grain->uniforms, sizeof grain->uniforms);
            if (grain->relief) d.setTexture(kLandReliefSlot, grain->relief->texture);
        }
        if (paged) bindTerrainControlVirtual(d, *material->virtualTexture);
        if (r.lamps) bindGeometryClipmapLocalLighting(d, *r.lamps, paged, ask.far);
        if (pages) {
            d.setUniforms(3, &*wishes, sizeof *wishes);
            d.setTexture(0, slot.texture);   // a reserved slot, not read
        }
    };
    const auto drawn = [&](gfx::PipelineHandle p, gfx::BufferHandle vertex, gfx::BufferHandle index, const GeometryClipmapDrawUniforms& u, uint32_t first, uint32_t count, bool seam) {
        if (!told && !strict) d.drawIndexed(count, first);
        else if (!d.drawIndexedChecked(count, first, 0, 1, false)) return false;
        if (told) r.record({p, vertex, index, u, first, count, seam, paged, ask.far, lit && ask.fine, grains});
        auto& s = stats_;
        static constexpr uint64_t GeometryClipmapGpuStats::*kOf[] = {&GeometryClipmapGpuStats::pbrDraws, nullptr, &GeometryClipmapGpuStats::feedbackDraws,
            &GeometryClipmapGpuStats::materialReceiverDraws, &GeometryClipmapGpuStats::surfaceReceiverDraws, &GeometryClipmapGpuStats::spotShadowDraws, &GeometryClipmapGpuStats::mirrorDraws,
            &GeometryClipmapGpuStats::staticColourDraws, &GeometryClipmapGpuStats::localLightDraws, &GeometryClipmapGpuStats::receiverColourDraws};
        const auto of = kOf[int(r.pass)];
        ++s.drawCalls, s.triangles += count / 3, s.transitionDraws += seam;
        if (of && (r.pass != Pass::Colour || lit)) ++(s.*of);
        s.virtualDraws += paged, s.farControlDraws += ask.far, s.displacementDraws += ask.moved, s.macroAppearanceDraws += lit && ask.fine;
        s.bakedMorphDraws += view->bakedMorph && !seam;
        const bool receiver = geometryClipmapIsReceiver(r.pass);
        s.macroGrainDraws += grains && !receiver;
        s.macroReceiverColourDraws += strictGrains && !receiver, s.macroMaterialReceiverDraws += strictGrains && r.pass == Pass::MaterialReceiver;
        s.macroSurfaceReceiverDraws += strictGrains && r.pass == Pass::SurfaceReceiver;
        return true;
    };

    const auto main = bind(false);
    if ((told || strict) && !main.valid()) return false;
    d.setVertexBuffer(vertex_);
    bindMaterial();
    d.setTexture(kLandHeights, slot.texture);
    std::vector<LandRun> runs;
    if (r.mask) {
        runs.resize(r.mask->blocks.size());
        // Heights of a baked change are only known for all squares together.
        LandSight sight{};
        sight.room = view->displacement ? int32_t(std::ceil(view->displacement->maxOffsetMetres * 100.f)) + 2 : 0;
        sight.low = view->bakedMorph ? view->bakedMorph->minHeightCm : INT32_MAX, sight.high = view->bakedMorph ? view->bakedMorph->maxHeightCm : INT32_MIN;
        sight.x = r.origin.x, sight.y = r.origin.y, sight.z = r.origin.z, sight.half = d.info().clipDepthZeroToOne;
        const auto& mesh = *blockTemplates_;
        const LandRuns made = nemi_fdg_land_runs(rings(plan), items(mesh.blocks()), fledge::detail::view(mesh.starts()), items(std::span(r.mask->blocks)), fledge::detail::view(r.vp), sight,
                                                 items(std::span(runs)));
        runs.resize(size_t(made.runs));
        stats_.blockTests += r.mask->blocks.size(), stats_.blocksOmitted += uint64_t(made.left_out);
    } else
        for (uint32_t i = 0; i < plan.count; ++i) runs.push_back({int32_t(i), 0, int32_t(counts_[size_t(plan.levels[i].topology)])});
    int32_t bound = -1;
    for (const LandRun& run : runs) {
        const auto index = index_[size_t(plan.levels[size_t(run.level)].topology)];
        const auto& u = uniforms[size_t(run.level)];
        if (bound != run.level) d.setIndexBuffer(index), d.setUniforms(0, &u, sizeof u), bound = run.level;
        if (!drawn(main, vertex_, index, u, uint32_t(run.first), uint32_t(run.count), false)) return false;
    }
    if (seams) {
        auto u = makeGeometryClipmapDrawUniforms(plan, 0, r.vp, r.origin, 0, r.colour);
        u.level[0] = int32_t(r.origin.x), u.level[1] = int32_t(r.origin.z);
        const auto between = bind(true);
        if ((told || strict) && !between.valid()) return false;
        bindMaterial();
        if (material) d.setTexture(kLandHeights, slot.texture);
        d.setVertexBuffer(seams->vertex), d.setIndexBuffer(seams->index), d.setUniforms(0, &u, sizeof u);
        if (!drawn(between, seams->vertex, seams->index, u, 0, uint32_t(r.mask->transition.indices.size()), true)) return false;
    }
    return d.gpuHealthy();
}

// ---- MACRO: grains, heights, and tiles of the picture that are drawn again with more pixels

static bool tilesPossible(const gfx::Device& d, size_t uniformBytes) { return d.supportsRenderTargetPasses() && d.maxUniformBytes() >= uniformBytes && isNative(d); }

bool GeometryClipmapGpuRenderer::prepareMacroReplay(const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material, GeometryClipmapRenderOriginCm origin,
                                                    bool transition, PixelFormat sampleFormat) {
    if (!sampleFormatGood(sampleFormat) || colourFormat_ != PixelFormat::RGBA16F || !materialReady(view, material, origin) ||
        !tilesPossible(*device_, sizeof(macro::TileModelUniforms)))
        return false;
    for (const bool paged : {false, true}) {
        const Look look = Look::of(material, false, paged), seam = Look::of(material, true, paged);
        const bool drawable = (!paged || material->virtualTexture) && ready(look) && (!transition || ready(seam));
        if (!drawable && !paged) return false;
        if (!drawable) continue;
        for (const Look& l : {look, seam}) {
            if (l.seam && !transition) continue;
            for (const auto phase : {macro::TileModelPass::Base, macro::TileModelPass::NativeCentre})
                if (!prepareLook(l.tiled(phase, sampleFormat))) return false;
        }
    }
    return true;
}

GeometryClipmapMacroGrainLease GeometryClipmapGpuRenderer::prepareMacroGrains(const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material,
                                                                              GeometryClipmapRenderOriginCm origin, const std::array<float, 16>& vp, float3 towardCamera,
                                                                              bool orthographic, bool transition, PixelFormat sampleFormat) {
    if (!sampleFormatGood(sampleFormat) || colourFormat_ != PixelFormat::RGBA16F || !materialReady(view, material, origin) || !material->macroAppearance || !material->assets ||
        !material->assets->macroPalette || !tilesPossible(*device_, sizeof(TerrainControlMacroGrainGpuUniforms)) ||
        !std::all_of(vp.begin(), vp.end(), [](float x) { return std::isfinite(x); }))
        return {};
    auto& d = *device_;
    const auto& palette = *material->assets->macroPalette;
    const bool half = d.info().clipDepthZeroToOne;
    const auto& moved = view->displacement;
    TerrainDisplacementResidualLease residual;
    if (moved) {
        if (transition || !view->residualReference || !movedGood(view, material, false) || !terrainDisplacementResidualMatches(moved->residual, moved->assets, material) ||
            !moved->seamFadeCells || moved->seamFadeCells > 8 || !(moved->strength > 0.f && moved->strength <= 1.f))
            return {};
        residual = moved->residual;
    }
    const auto onlyGrains = packTerrainControlMacroGrains(palette, material->macroDetailCap, bool(moved), towardCamera, orthographic, half, origin);
    auto packed = onlyGrains.value_or(TerrainControlMacroGrainGpuUniforms{});
    TerrainMacroReliefLease relief;
    const auto& heights = material->assets->macroRelief;
    if (heights && material->macroDetailCap >= 2 && d.maxFragmentTextureSlots() >= kTerrainMacroReliefTextureSlots &&
        terrainMacroReliefPublicationMatches(heights, material->assets->macroPalette, material->assets->arrays, d.textureResources())) {
        const float blend = terrainControlMacroBlendExtent(*material->assets, d.textureResources());
        for (uint32_t i = 0; i < 32; ++i) {
            macro::AnalyticGpuParams q;
            if ((residual && !(residual->slots() & (uint32_t(1) << i))) ||
                !packTerrainMacroReliefSlot(heights->layout, i, material->macroDetailCap, towardCamera, orthographic, half, q))
                continue;
            const auto& slope = heights->slopeUv[i];
            if (std::isfinite(slope[0]) && std::isfinite(slope[1]) && slope[0] > 0.f && slope[1] > 0.f) q.grain[1] = slope[0], q.grain[2] = slope[1], q.shape[3] = blend;
            if (residual) {
                // Only what the mesh left out: neither grains nor all of the heights.
                if (!(q.grain[1] > 0.f && q.grain[2] > 0.f)) continue;
                q.pigment[2] = 2.f, q.pigment[3] = moved->strength, q.shape[3] = float(moved->seamFadeCells);
            } else
                (void)promoteTerrainMacroCompositeSlot(heights->layout, i, material->macroDetailCap, towardCamera, orthographic, half, q);
            packed.slots[i] = q, relief = heights;
        }
    }
    if ((!relief && !onlyGrains) || !packTerrainMacroGrainCharts(packed, palette, origin)) return {};
    const auto prepareAll = [&](bool withHeights) {
        for (const bool paged : {false, true}) {
            const Look look = Look::of(material, false, paged), seam = Look::of(material, true, paged);
            if (paged && !(material->virtualTexture && ready(look) && (!transition || ready(seam)))) continue;
            for (const Look& l : {look, seam}) {
                if (l.seam && !transition) continue;
                using Phase = macro::TileModelPass;
                for (const Phase phase : {Phase::None, Phase::NativeCentre, Phase::Base, Phase::Candidate})
                    if (!prepareLook(l.raised(withHeights, bool(residual)).tiled(phase, sampleFormat))) return false;
            }
        }
        return true;
    };
    if (!ready(Look::of(material, false, false)) || (transition && !ready(Look::of(material, true, false)))) return {};
    // Without the variants for heights there may still be those for grains.
    if (relief && !prepareAll(true)) {
        relief.reset();
        if (!onlyGrains) return {};
        packed = *onlyGrains;
    }
    if (!relief && !prepareAll(false)) return {};
    auto out = std::make_shared<GeometryClipmapMacroGrainView>();
    out->owner = this, out->geometry = view, out->material = material;
    out->projection = vp, out->towardCamera = towardCamera, out->orthographic = orthographic;
    out->uniforms = packed, out->relief = relief, out->residual = residual, out->fence = d.gpuSubmissionFence();
    out->sampleColorFormat = sampleFormat;
    return out;
}

bool GeometryClipmapGpuRenderer::grainMatches(const gfx::Device& d, const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material, const std::array<float, 16>& vp,
                                              const GeometryClipmapMacroGrainLease& grain) const {
    if (!grain || grain->owner != this || grain->geometry != view || grain->material != material || !grain->fence || grain->fence != d.gpuSubmissionFence() ||
        grain->projection != vp || !view || !material || !material->macroAppearance || !material->assets || d.maxUniformBytes() < sizeof(TerrainControlMacroGrainGpuUniforms))
        return false;
    if (grain->relief && (grain->relief != material->assets->macroRelief || d.maxFragmentTextureSlots() < kTerrainMacroReliefTextureSlots)) return false;
    const auto& moved = view->displacement;
    if (!moved) return !grain->residual;
    return view->residualReference && grain->residual == moved->residual && terrainDisplacementResidualMatches(grain->residual, moved->assets, material) &&
           moved->material.lock() == material && grain->relief == grain->residual->relief();
}

bool GeometryClipmapGpuRenderer::macroRaySourceCurrent(const gfx::Device& d, const GeometryClipmapGpuLease& view, const TerrainControlPbrLease& material,
                                                       const GeometryClipmapMacroGrainLease& grain) const {
    return usable(d) && owns(view) && source_ && source_->stamp() == view->window.stamp && grain && grainMatches(d, view, material, grain->projection, grain) &&
           terrainControlPbrMatches(material, material->renderOrigin, view->observerId) && mapCurrent(material);
}

bool GeometryClipmapGpuRenderer::bindMacroReplay(gfx::Device& d, const GeometryClipmapGpuLease& view, const std::shared_ptr<const GeometryClipmapMaskedPlan>& mask,
                                                 const TerrainControlPbrLease& material, const GeometryClipmapReplayDraw& draw, const macro::TileModelUniforms& tile,
                                                 bool nativeCentre, const std::function<bool()>& bindSunFrame, const GeometryClipmapMacroGrainLease& grain, PixelFormat sampleFormat) {
    if (!sampleFormatGood(sampleFormat) || !usable(d) || !owns(view) || !material || !bindSunFrame || !terrainControlPbrMatches(material, material->renderOrigin, view->observerId) ||
        draw.far != bool(material->farControl) || draw.appearance != bool(material->macroAppearance) ||
        (view->displacement && view->displacement->material.lock() != material) || (mask && !ownsMasked(view, *mask)) || !draw.indexCount || draw.indexCount % 3 ||
        draw.firstIndex % 3 || tile.owner[2] != 0.f || (tile.owner[3] != 0.f && tile.owner[3] != 1.f) || (nativeCentre && tile.owner[3] != 1.f))
        return false;
    using Phase = macro::TileModelPass;
    Look look = Look::of(material, draw.transition, draw.virtualColor);
    auto phase = nativeCentre ? Phase::NativeCentre : Phase::Base;
    if (draw.grains) {
        if (!grainMatches(d, view, material, draw.uniforms.viewProjection, grain) || !draw.appearance || grain->sampleColorFormat != sampleFormat) return false;
        if (grain->residual) {
            if (draw.transition) return false;
            auto expected = draw.uniforms;
            expected.mask[3] = 0;
            if (draw.uniforms.level[3] == 0) nameOriginalHeights(*view, expected);
            if (expected.mask != draw.uniforms.mask) return false;
        }
        if (!nativeCentre && tile.owner[3] == 0.f) phase = Phase::Candidate;
        look = look.raised(bool(grain->relief), bool(grain->residual)), look.exact = sampleFormat == PixelFormat::RGBA32F;
        if (!grainsReady(look)) return false;
    }
    if (draw.pipeline != pipeline(look)) return false;
    look = look.tiled(phase, sampleFormat);
    if (!ready(look)) return false;
    Slot& slot = *slotOf(view);
    TransitionSlot* seams = nullptr;
    if (draw.transition) {
        if (!mask || mask->transition.empty() || draw.firstIndex || draw.indexCount != mask->transition.indices.size()) return false;
        for (auto& s : transitionSlots_)
            if (s.mask == mask) seams = &s;
        if (!seams || draw.vertex != seams->vertex || draw.index != seams->index) return false;
    } else {
        const int32_t level = draw.uniforms.level[3];
        if (level < 0 || uint32_t(level) >= view->window.plan.count) return false;
        const auto topology = size_t(view->window.plan.levels[size_t(level)].topology);
        if (draw.vertex != vertex_ || draw.index != index_[topology] || draw.firstIndex > counts_[topology] || draw.indexCount > counts_[topology] - draw.firstIndex) return false;
    }
    const auto textures = pinTerrainControlPbr(d, material);
    if (!textures || (draw.virtualColor && !pinTerrainControlVirtual(d, material->virtualTexture))) return false;
    const auto fence = d.gpuSubmissionFence();
    slot.fence = std::max(slot.fence, fence), used(fence);
    if (seams) seams->fence = std::max(seams->fence, fence);
    if (!d.setPipelineChecked(pipeline(look)) || !bindSunFrame()) return false;
    bindTerrainControlPbr(d, *material, *textures, draw.virtualColor);
    if (draw.appearance) bindTerrainControlMacroAppearance(d, *material);
    if (draw.grains) {
        d.setUniforms(kLandGrainsUniform, &grain->uniforms, sizeof grain->uniforms);
        if (grain->relief) d.setTexture(kLandReliefSlot, grain->relief->texture);
    }
    if (draw.virtualColor) bindTerrainControlVirtual(d, *material->virtualTexture);
    d.setTexture(kLandHeights, slot.texture);
    d.setUniforms(0, &draw.uniforms, sizeof draw.uniforms);
    d.setUniforms(7, &tile, sizeof tile);
    ++stats_.macroReplayBinds, stats_.macroGrainReplayBinds += draw.grains;
    return d.gpuHealthy();
}

bool GeometryClipmapGpuRenderer::shutdown(gfx::Device& d, bool allowIdle) {
    if (!device_) return true;
    if (device_ != &d || d.gpuSubmissionFence()) return false;
    for (const auto& slot : slots_)
        if (slot.view && slot.view.use_count() > 1) return false;
    for (const auto& slot : transitionSlots_)
        if (slot.mask && slot.mask.use_count() > 1) return false;
    if (lastFence_ > d.gpuCompletedFence() && (!allowIdle || !d.waitForResourceIdle())) return false;
    for (auto& slot : slots_) {
        if (slot.texture.valid()) d.destroyTexture(slot.texture);
        if (slot.bytes) budget_->retire(slot.bytes, 0);
        slot = {};
    }
    for (auto& slot : transitionSlots_) releaseTransitionSlot(d, slot);
    for (const auto& [number, v] : variants_) {
        if (v.pipeline.valid()) d.destroyPipeline(v.pipeline);
        if (v.shader.valid()) d.destroyShader(v.shader);
    }
    variants_.clear();
    if (vertex_.valid()) d.destroyBuffer(vertex_);
    for (auto& index : index_)
        if (index.valid()) d.destroyBuffer(index);
    if (meshCharge_) budget_->retire(meshCharge_, 0);
    budget_.reset(), meshCharge_ = 0, lastFence_ = 0;
    vertex_ = {}, index_ = {}, counts_ = {}, source_ = nullptr, sourceIdentity_ = nullptr, device_ = nullptr, ready_ = false;
    stats_ = {}, blockTemplates_.reset();
    return true;
}


std::optional<StaticSurfaceHistoryKey> makeGeometryClipmapTemporalKey(const std::shared_ptr<GeometryClipmapGpuRenderer>& owner, const GeometryClipmapGpuLease& view,
                                                                      const TerrainControlPbrLease& material, GeometryClipmapRenderOriginCm origin, float morphCells,
                                                                      std::array<float, 3> colour, bool castSunShadow, uint64_t coverageVersion, int64_t tileSpanCm,
                                                                      const std::shared_ptr<const GeometryClipmapMaskedPlan>& mask) {
    if (!owner || !owner->owns(view) || !material || !material->assets || material->virtualTexture || !geometryClipmapReceiverRouteStable(material) ||
        !terrainControlPbrMatches(material, origin, view->observerId) || !coverageVersion || tileSpanCm <= 0 || tileSpanCm > 409600 ||
        !(morphCells >= 0.f && morphCells <= float(view->window.plan.quarterCells - 1)) ||
        !std::all_of(colour.begin(), colour.end(), [](float f) { return f >= 0.f && f <= 1.f; }) ||
        (mask && (!owner->ownsMasked(view, *mask) || mask->coverageVersion != coverageVersion || mask->tileSpanCm != tileSpanCm || mask->morphCells != morphCells)))
        return {};
    static const GeometryClipmapMaskedPlan none{};
    const auto& m = mask ? *mask : none;
    const size_t words = 20 + 2 * m.suppressed.size() + 4 * m.blocks.size() + 6 * m.transition.vertices.size() + m.transition.indices.size();
    if (words > kStaticSurfaceHistoryMaxWords) return {};
    static_assert(sizeof(GeometryClipmapTileKey) == 2 * sizeof(int32_t));
    const std::array<int64_t, 5> at{origin.x, origin.y, origin.z, int64_t(coverageVersion), tileSpanCm};
    const std::array<float, 4> look{morphCells, colour[0], colour[1], colour[2]};
    StaticSurfaceHistoryKey key;
    key.generations = {owner, view, material};
    key.words.resize(words);
    const fl_arr_int tiles{reinterpret_cast<int32_t*>(const_cast<GeometryClipmapTileKey*>(m.suppressed.data())), int64_t(2 * m.suppressed.size())};
    const auto written = nemi_fdg_land_words(fl_arr_long{const_cast<int64_t*>(at.data()), int64_t(at.size())}, fledge::detail::view(look), castSunShadow, tiles, items(std::span(m.blocks)),
                                             items(std::span(m.transition.vertices)), fledge::detail::view(std::span(m.transition.indices)), fledge::detail::view(std::span(key.words)));
    if (size_t(written) != words || !key.valid()) return {};
    return key;
}
} // namespace nemi::render
