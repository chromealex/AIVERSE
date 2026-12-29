// Calls image_upload.fdg and model_upload.fdg for ModelUploads.h.
#include "engine/render/ModelUploads.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include "engine/render/ModelAlphaSpatialCoverage.h"
#include "engine/render/ModelRows.h"
#include "engine/render/WindRigShader.h"
#include <cstdlib>

namespace nemi::render {
using namespace fledge::detail;
namespace {
using Bytes = std::vector<uint8_t>;
constexpr size_t kMostCopies = 12;

const Bytes& pixelsOf(const Image& img) { return img.sharedRgba ? *img.sharedRgba : img.rgba; }
bool isNormals(const Image& img) { return img.name.ends_with("_normal_bc5.dds") || img.textureKey.ends_with("_normal_bc5.dds"); }

PictureFacts factsOf(const Image& img) {
    const CompressedImage* c = img.compressed.get();
    return {.bytes = int64_t(pixelsOf(img).size()), .radiance = img.sharedRadiance16f ? int64_t(img.sharedRadiance16f->size()) : 0,
            .width = img.width, .height = img.height, .most = img.virtualFallbackMaxDimension, .levels = c ? int(c->levels.size()) : -1,
            .vulkan = c ? int(c->vkFormat) : 0, .threshold = img.alphaCoverageThreshold, .format = Format(c ? c->format : BlockFormat::None),
            .linear = img.importedLinearRadiance, .nearest = img.nearest, .repeat = img.repeat, .keep_alpha = img.virtualFallbackPreserveAlpha,
            .keep_covered = img.preserveAlphaCoverage, .normals = isNormals(img)};
}

// Smaller copies that lie one after another, as the code for rays reads them; none if there are too many for it.
std::vector<ModelAlphaMipView> views(const Bytes& copies, int width, int height, uint32_t pixel) {
    std::vector<ModelAlphaMipView> out;
    for (size_t at = 0; width > 1 || height > 1;) {
        width = std::max(1, width / 2), height = std::max(1, height / 2);
        const size_t bytes = size_t(width) * size_t(height) * pixel;
        out.push_back({uint32_t(width), uint32_t(height), std::span(copies).subspan(at, bytes), pixel, pixel - 1});
        at += bytes;
    }
    return out;
}

// Record alpha only after the actual upload succeeded. The object is shared with those who borrow precisely this texture.
void keepAlpha(Image& img, gfx::TextureHandle texture, std::span<const uint8_t> pixels, bool copies, uint8_t low = 255, uint8_t high = 0,
               std::span<const ModelAlphaMipView> exact = {}) {
    img.invalidateRayAlphaCoverage();
    if (!texture.valid() || runtimeGraphImage(img)) return;
    img.rayAlphaCoverage = retainModelAlphaCoverage(uint32_t(img.width), uint32_t(img.height), pixels, img.nearest, img.repeat, copies, low, high,
                                                    exact.size() <= kMostCopies ? exact : std::span<const ModelAlphaMipView>{});
    if (img.rayAlphaCoverage) img.rayAlphaTexture = texture;
}

// The alpha of the bytes that go to the card, for an image that asks for it. Copies that the driver makes are not known here.
std::shared_ptr<UploadedModelAlphaGeneration> alphaOf(const Image& img, std::span<const uint8_t> base, const std::vector<ModelAlphaMipView>* copies) {
    if (!img.retainAlphaVisibility || img.compressed || img.importedLinearRadiance || img.virtualFallbackMaxDimension || img.width <= 0 || img.height <= 0 ||
        img.width > 4096 || img.height > 4096 || (!img.nearest && !copies) || base.size() != size_t(img.width) * size_t(img.height) * 4u)
        return {};
    auto out = std::make_shared<UploadedModelAlphaGeneration>();
    out->image.filter = img.nearest ? GiCpuAlphaFilter::Nearest : GiCpuAlphaFilter::Trilinear;
    out->image.repeatU = out->image.repeatV = img.repeat;
    const auto add = [&](uint32_t w, uint32_t h, std::span<const uint8_t> rgba) {
        GiCpuAlphaLevel level;
        level.width = w, level.height = h;
        level.alpha.resize(size_t(w) * h);
        imageChannels(rgba, 3, 1, level.alpha);
        out->image.levels.push_back(std::move(level));
    };
    add(uint32_t(img.width), uint32_t(img.height), base);
    if (copies)
        for (const auto& c : *copies) add(c.width, c.height, c.pixels);
    return out;
}

// The heights of the bytes that go to the card, for an image that asks for them.
std::shared_ptr<UploadedMacroHeightGeneration> heightsOf(const Image& img, std::span<const uint8_t> base) {
    const bool derived = bool(img.macroNormalRelief);
    if (!img.retainMacroHeightVisibility || runtimeGraphImage(img) || img.borrowedTexture || img.compressed || img.importedLinearRadiance || img.proceduralLinearRadiance ||
        img.virtualFallbackMaxDimension || img.virtualAlphaMask.valid() || img.gpuNormalXY || !img.repeat || img.nearest != derived || img.width < 2 || img.height < 2 ||
        img.width > int(kUploadedMacroHeightMaxSide) || img.height > int(kUploadedMacroHeightMaxSide) || img.alphaCoverageThreshold ||
        base.size() != size_t(img.width) * size_t(img.height) * 4u)
        return {};
    auto out = std::make_shared<UploadedMacroHeightGeneration>();
    out->width = uint32_t(img.width), out->height = uint32_t(img.height);
    out->encoding = derived ? UploadedMacroHeightEncoding::SignedRG16 : UploadedMacroHeightEncoding::RedUNorm8;
    out->repeat = img.repeat, out->nearest = img.nearest, out->derivation = img.macroNormalRelief;
    const int channels = derived ? 2 : 1;
    out->channels.resize(size_t(img.width) * size_t(img.height) * size_t(channels));
    imageChannels(base, 0, channels, out->channels);
    return out;
}

struct Sender {
    gfx::Device& dev;
    Image& img;
    PictureFacts facts;
    gfx::DeviceDoor door{dev};

    PictureWay next(PictureWay last) {
        const ThreadMemory memory;
        return nemi_fdg_picture_way(door.door(), facts, last);
    }
    gfx::TextureHandle whole(gfx::PixelFormat format, std::span<const uint8_t> pixels, std::string_view label) {
        const ThreadMemory memory;
        return {uint32_t(nemi_fdg_picture_send(door.door(), facts, int(format), items(pixels), given(label)))};
    }
    gfx::TextureHandle copies(gfx::PixelFormat format, std::span<const uint8_t> pixels, const Bytes& smaller, std::string_view label) {
        const ThreadMemory memory;
        return {uint32_t(nemi_fdg_picture_send_copies(door.door(), facts, int(format), items(pixels), items(std::span(smaller)), given(label)))};
    }
    gfx::TextureHandle levels(gfx::PixelFormat format, const std::vector<Bytes>& from, bool firstPicture) {
        std::vector<int64_t> at, bytes;
        const CompressedImage& c = *img.compressed;
        for (size_t i = 0; i < from.size(); ++i) {
            at.push_back(reinterpret_cast<intptr_t>(from[i].data()));
            // Shaders of models read flat pictures: of cubes, arrays and volumes only the first one.
            bytes.push_back(int64_t(firstPicture ? levelByteSize(c.format, levelWidth(c, int(i)), levelHeight(c, int(i))) : from[i].size()));
        }
        const ThreadMemory memory;
        return {uint32_t(nemi_fdg_picture_send_levels(door.door(), facts, int(format), items(std::span(at)), items(std::span(bytes)), given(img.name)))};
    }

    void radiance() {
        const auto& half = *img.sharedRadiance16f;
        img.tex = whole(gfx::PixelFormat::RGBA16F, {reinterpret_cast<const uint8_t*>(half.data()), half.size() * 2}, img.name);
    }

    // A small picture in place of the whole one, whose colours a virtual texture shows; its alpha may stay whole.
    void reduced() {
        const Bytes& pixels = pixelsOf(img);
        Bytes smaller;
        if (img.virtualFallbackPreserveAlpha) {
            constexpr std::string_view label = "VT full-resolution alpha coverage";
            Bytes alpha(size_t(img.width) * size_t(img.height));
            imageChannels(pixels, 3, 1, alpha);
            if (img.virtualAlphaExplicitMips && !img.nearest && img.width <= 4096 && img.height <= 4096 && alpha.size() > 1) {
                smaller = halves(alpha);
                img.virtualAlphaMask = copies(gfx::PixelFormat::R8, alpha, smaller, label);
            }
            if (!img.virtualAlphaMask.valid()) {
                smaller.clear();
                img.virtualAlphaMask = whole(gfx::PixelFormat::R8, alpha, label);
            }
            if (!img.virtualAlphaMask.valid()) return;
        }
        {
            const ThreadMemory memory;
            img.tex = {uint32_t(nemi_fdg_picture_send_reduced(door.door(), facts, {reinterpret_cast<int32_t*>(const_cast<uint8_t*>(pixels.data())), int64_t(pixels.size() / 4)}, given(img.name)))};
        }
        if (!img.tex.valid() && img.virtualAlphaMask.valid()) {
            dev.destroyTexture(img.virtualAlphaMask);
            img.virtualAlphaMask = {};
        }
        img.gpuCompressed = false;
        if (!img.tex.valid() || !img.virtualAlphaMask.valid()) return;
        const CoverLook look = nemi_fdg_ao_look_one(items(std::span(smaller)));
        const auto exact = smaller.empty() ? std::vector<ModelAlphaMipView>{} : views(smaller, img.width, img.height, 1);
        keepAlpha(img, img.virtualAlphaMask, pixels, !img.nearest, uint8_t(look.low), uint8_t(look.high), exact);
    }
    Bytes halves(const Bytes& alpha) {
        Bytes out(size_t(nemi_fdg_picture_below(img.width, img.height, 1)));
        std::span<const uint8_t> from = alpha;
        int w = img.width, h = img.height;
        for (const auto& v : views(out, w, h, 1)) {
            nemi_fdg_ao_half(items(from), w, h, items(v.pixels));
            from = v.pixels, w = int(v.width), h = int(v.height);
        }
        return out;
    }

    // Blocks stay as they are where the card reads them; shaders undo the sRGB themselves.
    bool blocks() {
        img.tex = levels(gfx::PixelFormat(nemi_fdg_picture_format(facts.format, facts.vulkan, facts.normals)), img.compressed->levels, true);
        img.gpuCompressed = img.tex.valid();
        img.gpuNormalXY = img.gpuCompressed && facts.normals && img.compressed->format == BlockFormat::BC5;
        return img.gpuCompressed;
    }

    bool unpacked() {
        const CompressedImage& c = *img.compressed;
        std::vector<Bytes> made(c.levels.size());
        size_t total = 0;
        for (size_t i = 0; i < made.size(); ++i) {
            const size_t bytes = size_t(levelWidth(c, int(i))) * size_t(levelHeight(c, int(i))) * 4u;
            if (bytes > 96u * 1024u * 1024u - total || !decodeBlocks(c, int(i), made[i]) || made[i].size() != bytes) return false;
            total += bytes;
        }
        img.tex = levels(gfx::PixelFormat::RGBA8, made, false);
        if (!img.tex.valid()) return false;
        img.gpuCompressed = false;
        uint8_t low = 255, high = 0;
        std::vector<ModelAlphaMipView> exact;
        for (size_t i = 1; i < made.size(); ++i) {
            extendModelAlphaEnvelope(made[i], low, high);
            exact.push_back({uint32_t(levelWidth(c, int(i))), uint32_t(levelHeight(c, int(i))), made[i]});
        }
        keepAlpha(img, img.tex, made[0], !exact.empty(), low, high, exact);
        return true;
    }

    // Holes of leaves stay as large in the smaller copies as they are in the picture.
    bool covered() {
        const Bytes& pixels = pixelsOf(img);
        Bytes smaller(size_t(nemi_fdg_picture_below(img.width, img.height, 4)));
        {
            const ThreadMemory memory;
            nemi_fdg_picture_cover(items(std::span(pixels)), img.width, img.height, img.alphaCoverageThreshold, items(std::span(smaller)));
        }
        const auto exact = views(smaller, img.width, img.height, 4);
        auto alpha = alphaOf(img, pixels, &exact);
        img.tex = copies(gfx::PixelFormat::RGBA8, pixels, smaller, img.name);
        if (!img.tex.valid()) return false;
        img.alphaCoverageMipmaps = true;
        uint8_t low = 255, high = 0;
        extendModelAlphaEnvelope(smaller, low, high);
        keepAlpha(img, img.tex, pixels, !exact.empty(), low, high, exact);
        if (alpha) alpha->texture = img.tex, img.uploadedAlphaVisibility = std::move(alpha);
        return true;
    }

    void plain() {
        const Bytes& pixels = pixelsOf(img);
        auto alpha = alphaOf(img, pixels, nullptr);
        img.tex = whole(gfx::PixelFormat::RGBA8, pixels, img.name);
        if (!img.tex.valid()) return;
        keepAlpha(img, img.tex, pixels, !img.nearest);
        if (alpha) alpha->texture = img.tex, img.uploadedAlphaVisibility = std::move(alpha);
    }

    // What the texture was made of, for those who work out something else from exactly these pixels.
    void certify(std::shared_ptr<UploadedMacroHeightGeneration> heights) {
        if (!img.tex.valid() || !dev.gpuHealthy()) return;
        if (!img.compressed && img.sharedRgba && img.width > 0 && img.height > 0 && img.sharedRgba->size() == size_t(img.width) * size_t(img.height) * 4u)
            img.sourcePixelGeneration = img.sharedRgba;
        if (heights) heights->device = &dev, heights->texture = img.tex, img.uploadedMacroHeightVisibility = std::move(heights);
    }
};
} // namespace

void uploadImage(gfx::Device& dev, Image& img) {
    if (img.tex.valid()) return;
    img.sourcePixelGeneration.reset();
    img.invalidateRayAlphaCoverage();
    img.uploadedAlphaVisibility.reset();
    img.uploadedMacroHeightVisibility.reset();
    img.alphaCoverageMipmaps = false;
    if (!img.importedLinearRadiance && img.virtualFallbackMaxDimension <= 0) img.gpuNormalXY = false;
    Sender to{dev, img, factsOf(img)};
    for (PictureWay way = to.next(PictureWay_Nothing);; way = to.next(way)) {
        switch (way) {
        case PictureWay_Nothing: return;
        case PictureWay_Radiance: return to.radiance();
        case PictureWay_Reduced: return to.reduced();
        case PictureWay_Blocks:
            if (to.blocks()) return;
            break;
        case PictureWay_Unpacked:
            if (to.unpacked()) return;
            break;
        default: {
            auto heights = heightsOf(img, pixelsOf(img));
            if (way == PictureWay_Covered && !to.covered()) break;
            if (way == PictureWay_Pixels) to.plain();
            return to.certify(std::move(heights));
        }
        }
    }
}

namespace {
struct Faces {
    std::vector<ModelFaces> parts;
    std::vector<int> starts;
};
Faces facesOf(const Model& m) {
    Faces out;
    for (size_t i = 0; i < m.meshes.size(); ++i) {
        out.starts.push_back(int(out.parts.size()));
        for (const Primitive& p : m.meshes[i].primitives) {
            const bool known = p.morphAliasMesh >= 0 && size_t(p.morphAliasMesh) < m.meshes.size();
            out.parts.push_back({.numbers = int64_t(p.morphDeltas.size()), .first_vertex = p.firstVertex, .vertices = p.vertexCount, .mesh = int(i), .faces = p.morphTargets,
                                 .like_mesh = p.morphAliasMesh, .like_part = p.morphAliasPrimitive,
                                 .same_names = !known || m.meshes[size_t(p.morphAliasMesh)].morphTargetNames == m.meshes[i].morphTargetNames});
        }
    }
    out.starts.push_back(int(out.parts.size()));
    return out;
}
} // namespace

bool modelFacesGood(const Model& m) {
    const Faces f = facesOf(m);
    return nemi_fdg_faces_good(items(std::span(f.parts)), items(std::span(f.starts)), m.morphTex.valid());
}

bool uploadFaces(gfx::Device& dev, Model& m) {
    constexpr int kRow = 2048;
    // A smaller budget of a project rejects a model as a whole: faces are never cut off.
    const char* asked = std::getenv("NEMI_MORPH_TEXTURE_MIB");
    const int64_t room = nemi_fdg_faces_room(given(asked ? asked : "256"));
    const Faces f = facesOf(m);
    std::vector<int64_t> places(f.parts.size());
    const int64_t pixels = room < 0 ? -1 : nemi_fdg_faces_place(items(std::span(f.parts)), room, items(std::span(places)));
    if (pixels < 0) return false;
    if (pixels > 0 && !m.morphTex.valid()) {
        const int rows = int((pixels + kRow - 1) / kRow);
        std::vector<float> data(size_t(kRow) * size_t(rows) * 4u, 0.0f);
        size_t i = 0;
        for (auto& mesh : m.meshes)
            for (auto& p : mesh.primitives) {
                const int64_t at = places[i++];
                if (at < 0) continue;
                p.morphTexel = uint32_t(at);
                facePixels(p.morphDeltas, std::span(data).subspan(size_t(at) * 4));
            }
        gfx::TextureDesc d;
        d.width = kRow, d.height = rows, d.format = gfx::PixelFormat::RGBA32F, d.filter = gfx::Filter::Nearest, d.data = data.data(), d.label = "morph targets";
        m.morphTex = dev.createTexture(d);
        if (!m.morphTex.valid()) return false;
        m.morphTexWidth = kRow;
    }
    for (auto& mesh : m.meshes)
        for (auto& p : mesh.primitives)
            if (p.morphAliasMesh >= 0) p.morphTexel = m.meshes[size_t(p.morphAliasMesh)].primitives[size_t(p.morphAliasPrimitive)].morphTexel;
    return true;
}

ModelImageUses modelImageUses(const Model& m, bool forClicks) {
    static_assert(int(AlphaMode::Mask) == MaterialAlpha_Mask && int(AlphaMode::AdditiveUnweighted) == MaterialAlpha_AddedWhole && sizeof(bool) == 1);
    const size_t n = m.images.size();
    std::vector<int> threshold(n);
    const auto clicks = std::make_unique<bool[]>(n * 3);
    const auto flags = [&](size_t which) { return std::span<bool>(clicks.get() + which * n, n); };
    const ThreadMemory memory;
    for (const Material& a : m.materials) {
        PictureUses u{.base = a.baseTex, .metal = a.mrTex, .normal = a.normalTex, .occlusion = a.occlusionTex, .glow = a.emissiveTex, .team = a.teamTex,
                      .height = a.macro.heightTex, .made_height = a.macroDerivedHeightTex, .graph0 = a.graphTextures[0], .graph1 = a.graphTextures[1],
                      .graph2 = a.graphTextures[2], .graph3 = a.graphTextures[3], .cutoff = a.alphaCutoff, .opacity = a.baseColor.w, .relief = 0,
                      .alpha = MaterialAlpha(a.alpha), .sways = forClicks && a.shaderGraph == wind::windRigGraph()};
        if (forClicks && a.macro.mode != macro::MaterialMode::Off && a.macro.maxDetail >= 2 && macro::validMaterialProfile(a.macro) && a.alpha == AlphaMode::Opaque &&
            !a.transparent && !a.shaderGraph && a.shading == ShadingModel::Pbr)
            u.relief = a.macro.mode == macro::MaterialMode::NormalHeight ? 1 : 2;
        nemi_fdg_pictures_include(items(std::span(threshold)), items(flags(0)), items(flags(1)), items(flags(2)), u, forClicks);
    }
    ModelImageUses out;
    for (size_t i = 0; i < n; ++i) out.push_back({uint8_t(std::max(threshold[i], 0)), flags(0)[i], flags(1)[i], flags(2)[i]});
    return out;
}

ModelHeightRoom::ModelHeightRoom(const Model& m) {
    HeightRoom r{};
    for (const Image& img : m.images)
        if (img.uploadedMacroHeightVisibility) r = nemi_fdg_height_kept(r, int64_t(img.uploadedMacroHeightVisibility->channels.size()));
    bytes_ = r.bytes, pictures_ = r.pictures;
}
bool ModelHeightRoom::take(const Image& img) {
    const HeightRoom r = nemi_fdg_height_wanted({bytes_, pictures_}, img.width, img.height, img.macroNormalRelief ? 2 : 1);
    const bool taken = r.pictures != pictures_;
    bytes_ = r.bytes, pictures_ = r.pictures;
    return taken;
}

size_t modelImagePlace(size_t count, std::span<const int> free, std::span<const int> taken) {
    return size_t(nemi_fdg_picture_place(int(count), items(free), items(taken)));
}
int modelImagesAfter(size_t count, std::span<const int> taken) { return nemi_fdg_pictures_after(int(count), items(taken)); }
} // namespace nemi::render
