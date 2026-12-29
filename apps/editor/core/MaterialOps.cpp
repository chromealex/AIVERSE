// What the operations of texture_graph_ops.fdg need of the engine: a graph checked and drawn, pictures that it reads, new files in content/textures.
#include "MaterialOps.h"
#include "apps/editor/fledge/EditorOps.h"
#include "apps/editor/fledge/ResourceRepair.h"
#include "TexturePublicationJournal.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <functional>
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>

#include "engine/render/Model.h"
#include "engine/render/Subsurface.h"
#include "engine/render/MacroMaterialAuthoring.h"
#include "engine/render/TextureBcEncode.h"
#include "engine/render/TextureBcGpu.h"
#include "engine/render/DdsTexture.h"
#include "tools/nemibuild/TextureCompress.h"
#include "engine/render/ExrTexture.h"
#include "engine/render/CameraExr.h"
#include "engine/render/EnvironmentIbl.h"
#include "engine/render/graph/TriplanarMaterial.h"
#include "engine/render/neural/NeuralSurface.h"
#include "engine/render/TextureGen.h"
#include "engine/render/graph/TextureGraph.h"
#include "engine/render/graph/TextureGraphContainerSource.h"
#include "engine/render/graph/TextureGraphTemplates.h"
#include "engine/render/MacroSurfaceGraph.h"
#include "engine/render/graph/TextureGraphCache.h"
#include "engine/pack/Sha256.h"
#include <memory>

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"   // stb_image_write uses sprintf (deprecated in Apple's SDK)
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_WRITE_STATIC
#define STBI_WRITE_NO_STDIO
#include "third_party/stb_image_write/stb_image_write.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {

void needProject(const Workspace& ws) {
    if (ws.project.dir.empty()) throw std::runtime_error("no game is open (open_game first)");
}

// A step of texture_graph_files.fdg.
Json step(const char* name, const Json& with) { return fledge::editorStep("texture_graph_files", name, with)["result"]; }

std::string readAll(const fs::path& path) {
    std::ifstream file(path, std::ios::binary);
    std::string out{std::istreambuf_iterator<char>(file), {}};
    if (!file && !file.eof()) throw std::runtime_error("cannot read " + path.filename().string());
    return out;
}

void writeAll(const fs::path& path, std::string_view bytes) {
    std::ofstream file(path, std::ios::binary);
    file.write(bytes.data(), std::streamsize(bytes.size()));
    file.close();
    if (!file) throw std::runtime_error("cannot write " + path.filename().string());
}

std::string pngOf(const render::Image& image) {
    std::string out;
    if (!stbi_write_png_to_func([](void* to, void* data, int size) { static_cast<std::string*>(to)->append(static_cast<const char*>(data), size_t(size)); },
                                &out, image.width, image.height, 4, image.rgba.data(), image.width * 4) || out.empty())
        throw std::runtime_error("PNG encode failed");
    return out;
}

// A new picture, or without `output` a folder of them, that is made in a folder beside it and comes to its place whole, never over another.
// Those with a journal say what they are about to do, so that Studio can finish them after a crash.
class NewTexture {
    Workspace& ws_;
    const ProjectAssetWriteLock held_;
    Json place_;
    std::optional<TexturePublicationJournal> journal_;
    fs::path stage_;

    static Json placeOf(const Workspace& ws, const std::string& name, const std::string& output, const std::string& format, int width, int height) {
        needProject(ws);
        static constexpr const char* kinds[] = {"scalar", "color", "normal", "packed", "radiance"};
        Json with = Json::object();
        with.set("root", Json::string(fs::canonical(ws.project.dir).string()));
        with.set("name", Json::string(name));
        with.set("output", Json::string(output));
        with.set("format", Json::string(format));
        with.set("width", Json::number(int64_t(width)));
        with.set("height", Json::number(int64_t(height)));
        if (output == "environment") with.set("kind", Json::string("radiance"));
        else if (!output.empty()) with.set("kind", Json::string(kinds[size_t(render::texture_graph::outputKind(output))]));
        return step("place", with);
    }

public:
    Json answer;

    NewTexture(Workspace& ws, const std::string& name, const std::string& output, const std::string& format, int width, int height)
        : ws_(ws), held_((needProject(ws), ws.project.dir)), place_(placeOf(ws, name, output, format, width, height)), stage_(place_["stage"].str()), answer(place_["answer"]) {
        if (output.empty() || format == "png") {
            journal_.emplace(fs::canonical(ws.project.dir), name, output);
            stage_ = journal_->stage();
        }
        if (fs::create_directory(stage_)) return;
        if (journal_) journal_->finish();
        throw std::runtime_error("texture staging busy");
    }
    NewTexture(const NewTexture&) = delete;
    ~NewTexture() {
        std::error_code ignored;
        fs::remove_all(stage_, ignored);
    }
    const fs::path& stage() const { return stage_; }

    // `files` are in the stage: the one file of a picture, or all of a folder.
    void publish(const std::vector<std::string>& files, const std::string& note) {
        if (journal_) {
            Json evidence = Json::array();
            for (const auto& file : files) {
                Json row = Json::object();
                row.set("file", Json::string(file));
                row.set("sha256", Json::string(publicationFileSha256(stage_ / file)));
                evidence.push(row);
            }
            journal_->evidence(evidence);
        }
        const fs::path to = place_["file"].str();
        if (answer.has("path")) fs::create_hard_link(stage_ / files.front(), to);
        else if (fs::exists(fs::symlink_status(to))) throw std::runtime_error("destination appeared during bake");
        else fs::rename(stage_, to);
        if (journal_) journal_->finish();
        ws_.note({Change::Rules, 0, 0, -1, -1, -1, note});
    }
    Json publish(std::string_view bytes, const char* note) {
        writeAll(stage_ / "payload", bytes);
        publish({"payload"}, note + answer.getStr("path"));
        return answer;
    }
};

Json compressed(NewTexture& to, std::string_view bytes, const char* by, int levels, uint64_t packed, uint64_t raw, bool color, const char* note) {
    to.answer.set("compressionBackend", Json::string(by));
    to.answer.set("mipLevels", Json::number(int64_t(levels)));
    to.answer.set("compressedBytes", Json::number(int64_t(packed)));
    to.answer.set("rgbaBytes", Json::number(int64_t(raw)));
    to.answer.set("sRGB", Json::fromBool(color));
    return to.publish(bytes, note);
}

Json publishExr(Workspace& ws, const std::string& name, const char* output, int width, int height, const std::vector<uint8_t>& exr) {
    NewTexture to(ws, name, output, "exr", width, height);
    return to.publish({reinterpret_cast<const char*>(exr.data()), exr.size()}, "Texture graph HDR bake: ");
}

Json publishBcFile(Workspace& ws, const std::string& name, const std::string& output, int width, const std::string& format,
                   const render::bc_encode::Encoded& encoded, const char* backend) {
    render::CompressedImage check;
    std::string error;
    if (!render::parseDdsTexture(encoded.dds, check, error) || check.levels.size() != size_t(encoded.levels))
        throw std::runtime_error("BC DDS validation failed: " + error);
    NewTexture to(ws, name, output, format, width, width);
    const bool color = render::texture_graph::outputKind(output) == render::texture_graph::Kind::Color;
    return compressed(to, encoded.dds, backend, encoded.levels, encoded.payload, encoded.rgbaBytes, color, "Texture graph BC bake: ");
}

struct PinnedRaster {std::string revision;render::texture_graph::ImageSource source;};
float decodeGraphHalf(uint16_t h){
    const unsigned exponent=(h>>10)&31u,mantissa=h&1023u;
    if(exponent==31)throw std::invalid_argument("nonfinite HDR texel");
    const float v=exponent?std::ldexp(1.f+float(mantissa)/1024.f,int(exponent)-15):std::ldexp(float(mantissa),-24);
    return (h&0x8000u)?-v:v;
}
PinnedRaster readPinnedRaster(const Workspace& ws,const std::string& rel,const std::string& expected,size_t maxBytes){
    needProject(ws);
    Json with=Json::object();with.set("root",Json::string(ws.project.dir));with.set("path",Json::string(rel));
    const auto bytes=readAll(step("picture",with).str());
    PinnedRaster result;const auto digest=pack::sha256(bytes.data(),bytes.size());result.revision=pack::toHex(digest.data(),digest.size());
    if(!expected.empty()&&expected!=result.revision)throw std::runtime_error("image asset revision changed; explicitly reselect or refresh source");
    const bool hdr=bytes.compare(0,10,"#?RADIANCE")==0||bytes.compare(0,6,"#?RGBE")==0;
    const bool exr=bytes.size()>=4&&bytes.compare(0,4,"\x76\x2f\x31\x01",4)==0;
    auto& source=result.source;
    source.hasAlpha=true;
    if(hdr||exr){
        render::RadianceImage image;std::string error;
        // Decoder uses 8 bytes/pixel, graph snapshot uses 16.
        const bool ok=hdr?render::parseRadianceHdr(bytes,image,error,maxBytes/2):render::parseOpenExr(bytes,image,error,maxBytes/2);
        if(!ok)throw std::runtime_error(error);
        if(image.width>4096||image.height>4096)throw std::runtime_error("HDR image extent exceeds graph limit");
        source.width=image.width;source.height=image.height;
        source.rgba32f.reserve(image.rgba16f.size());
        for(uint16_t h:image.rgba16f)source.rgba32f.push_back(decodeGraphHalf(h));
    }else if(render::isKtx2(bytes)||bytes.compare(0,4,"DDS ")==0){
        source=render::texture_graph::decodeContainerSource(bytes,maxBytes);
    }else{
        render::Image image;
        if(!render::decodeTextureGraphRaster(bytes,maxBytes/4,image))throw std::runtime_error("unsupported PNG/JPEG/HDR/EXR/DDS/KTX2 or image source exceeds decoded budget");
        source.width=image.width;source.height=image.height;
        const auto& rgba=image.rgba;source.rgb.resize(rgba.size()/4);
        for(size_t i=0;i<source.rgb.size();++i)source.rgb[i]=(uint32_t(rgba[i*4+3])<<24)|(uint32_t(rgba[i*4])<<16)|(uint32_t(rgba[i*4+1])<<8)|rgba[i*4+2];
    }
    return result;
}

void finiteOrThrow(int size, std::span<const float> rgba, bool opaque, bool positive) {
    if (rgba.size() != size_t(size) * size_t(size) * 4) throw std::invalid_argument("invalid HDR texture result");
    for (size_t i = 0; i < rgba.size(); ++i) {
        const float v = rgba[i];
        const bool alpha = i % 4 == 3;
        if (!std::isfinite(v) || std::abs(v) > 65504.f || (alpha && (opaque ? v != 1.f : v < 0.f || v > 1.f)) || (!alpha && positive && v < 0.f))
            throw std::invalid_argument(opaque ? "BC6H requires opaque alpha and unsigned BC6H requires nonnegative RGB; use EXR or signed BC6H" : "invalid HDR texture sample");
    }
}

// Formats that a program outside makes (astcenc, Compressonator), in the stage of the new file. What it made is read back and checked.
Json publishExternalTexture(Workspace& ws, const std::string& name, const std::string& output, int size, const std::string& format, bool mipmaps,
                            const render::Image* image, std::span<const float> radiance) {
    using namespace render;
    const auto kind = texture_graph::outputKind(output);
    const bool hdr = format.starts_with("bc6h"), astc = format.starts_with("astc"), color = kind == texture_graph::Kind::Color;
    NewTexture to(ws, name, output, format, size, size);
    if (hdr) finiteOrThrow(size, radiance, true, format == "bc6h");
    else if (!image || image->width != size || image->height != size || image->rgba.size() != size_t(size) * size_t(size) * 4)
        throw std::invalid_argument("Invalid LDR extent");
    const auto stage = to.stage().string();
    std::string made, error;
    if (astc) {
        nemi::build::AstcOptions options;
        options.block = format == "astc4x4" ? 4 : 6;
        options.srgb = color;
        options.mipmaps = mipmaps;
        options.semanticMips = true;
        options.normal = kind == texture_graph::Kind::Normal;
        if (!nemi::build::encodeAstcKtx2(image->rgba.data(), size, size, options, nemi::build::findAstcenc(), stage, made, error)) throw std::runtime_error(error);
    } else {
        std::string source;
        if (hdr) {
            std::vector<uint8_t> bytes;
            if (!cameraEncodeExrFloat(size, size, radiance, bytes)) throw std::runtime_error("BC6H source EXR encode failed");
            source.assign(bytes.begin(), bytes.end());
        } else source = pngOf(*image);
        if (!nemi::build::encodeCompressonatorDds(source, hdr ? ".exr" : ".png", size, size, format, mipmaps, nemi::build::findCompressonator(), stage, made, error))
            throw std::runtime_error(error);
        // The blocks of BC7 are the same for colours and for numbers: the header says what they are, 99 and 98.
        if (format == "bc7" && made.size() >= 148 && made.compare(0, 4, "DDS ") == 0 && made.compare(84, 4, "DX10") == 0 &&
            (made[128] == 98 || made[128] == 99) && !made[129] && !made[130] && !made[131])
            made[128] = char(color ? 99 : 98);
    }
    CompressedImage check;
    const auto expected = hdr ? (format == "bc6h" ? BlockFormat::BC6H_UFloat : BlockFormat::BC6H_SFloat)
                              : astc ? (format == "astc4x4" ? BlockFormat::ASTC_4x4 : BlockFormat::ASTC_6x6) : BlockFormat::BC7;
    int levels = 1;
    for (int n = size; mipmaps && n > 1; n /= 2) ++levels;
    if (!(astc ? parseKtx2(made, check, error) : parseDdsTexture(made, check, error)) || check.format != expected || check.width != size || check.height != size ||
        check.depth != 1 || check.arrayLayers != 1 || check.faces != 1 || check.oneDimensional || check.threeDimensional || check.levels.size() != size_t(levels) ||
        check.srgb != color)
        throw std::runtime_error("External texture codec result rejected: " + error);
    uint64_t packed = 0, raw = 0;
    for (int i = 0; i < levels; ++i) {
        packed += check.levels[size_t(i)].size();
        raw += uint64_t(levelWidth(check, i)) * uint64_t(levelHeight(check, i)) * (hdr ? 8u : 4u);
    }
    return compressed(to, made, astc ? "astcenc" : "compressonator", levels, packed, raw, color, "Texture graph external codec: ");
}

render::texture_graph::Program programOf(const Workspace& ws, const Json& with) {
    return render::texture_graph::compile(with["graph"], with.has("overrides") ? with["overrides"] : Json::object(), textureGraphImageResolver(ws));
}

render::texture_graph::EvaluationCache& cacheOf(Workspace& ws) {
    if (!ws.textureCache) ws.textureCache = std::make_shared<render::texture_graph::EvaluationCache>();
    ws.textureCache->selectProject(ws.project.dir);
    return *ws.textureCache;
}

std::vector<float> radianceOf(const render::texture_graph::Program& program) {
    const auto it = program.outputs.find("radiance");
    if (it == program.outputs.end()) throw std::invalid_argument("Bind a radiance output first");
    return render::texture_graph::evaluateRadiance(program, it->second);
}

Json journalled(Workspace& ws, const std::string& action, const std::string& id) {
    const auto root = fs::canonical(ws.project.dir);
    if (action == "inspect") return TexturePublicationJournal::inspect(root);
    if (action == "quarantined") return TexturePublicationJournal::inspectQuarantine(root);
    if (action == "quarantine") return Json::string(TexturePublicationJournal::quarantine(root, id));
    if (action == "restore") return Json::string(TexturePublicationJournal::restoreQuarantine(root, id));
    if (action == "finalize") TexturePublicationJournal::finalize(root, id);
    if (action == "resume") TexturePublicationJournal::resume(root, id);
    return {};
}

Json described(const render::texture_graph::Program& program) {
    Json out = Json::object(), nodes = Json::array(), outputs = Json::object();
    for (const auto& node : program.nodes) nodes.push(Json::string(node.id));
    for (const auto& [name, node] : program.outputs) outputs.set(name, Json::number(int64_t(node)));
    out.set("nodes", nodes);
    out.set("outputs", outputs);
    out.set("size", Json::number(int64_t(program.size)));
    return out;
}

// What the graph is as a MACRO surface, and whether a ray can go through it without a bake.
Json surfaceOf(const render::texture_graph::Program& program) {
    Json out = Json::object(), profile;
    std::string why;
    if (render::macro::surfaceGraphProfile(program, profile, &why)) {
        out.set("profile", profile);
        out.set("direct", Json::fromBool(render::macro::SurfaceRayProgram::compile(program, &why).has_value()));
    }
    out.set("why", Json::string(why));
    return out;
}

Json image(const Workspace& ws, const std::string& path) {
    const auto [revision, source] = readPinnedRaster(ws, path, "", render::texture_graph::maxImageSourceBytes);
    Json out = Json::object();
    out.set("revision", Json::string(revision));
    out.set("width", Json::number(int64_t(source.width)));
    out.set("height", Json::number(int64_t(source.height)));
    out.set("format", Json::string(source.hdr() ? "rgba32f-linear" : source.authoredMips ? "rgba8-container" : "rgba8"));
    out.set("mipLevels", Json::number(int64_t(source.authoredMips ? source.mips.size() : 1)));
    out.set("decodedBytes", Json::number(int64_t(source.bytes())));
    return out;
}

Json preview(Workspace& ws, const Json& with) {
    const auto program = programOf(ws, with);
    bool hit = false;
    const auto picture = cacheOf(ws).evaluate(program, {size_t(with["node"].integer())}, std::min(program.size, 32), hit).front();
    Json out = Json::object();
    out.set("width", Json::number(int64_t(picture.width)));
    out.set("height", Json::number(int64_t(picture.height)));
    out.set("rgbaHex", Json::string(fledge::bytesToHex({reinterpret_cast<const char*>(picture.rgba.data()), picture.rgba.size()})));
    out.set("cacheHit", Json::fromBool(hit));
    return out;
}

Json bake(Workspace& ws, const Json& with) {
    const auto program = programOf(ws, with);
    const auto name = with.getStr("name"), output = with.getStr("output"), format = with.getStr("format");
    const bool mipmaps = with.getBool("mipmaps");
    const auto it = program.outputs.find(output);
    if (it == program.outputs.end()) throw std::invalid_argument("unknown output");
    if (output == "radiance") {
        Json out = publishTextureGraphRadianceFormat(ws, name, program.size, radianceOf(program), format, mipmaps);
        out.set("backend", Json::string("cpu"));
        return out;
    }
    bool hit = false;
    const auto picture = cacheOf(ws).evaluate(program, {it->second}, 0, hit).front();
    Json out = format == "png" ? publishTextureGraphImage(ws, name, output, picture) : publishTextureGraphCompressed(ws, name, output, picture, format, mipmaps);
    out.set("cacheHit", Json::fromBool(hit));
    return out;
}

Json bakeSet(Workspace& ws, const Json& with) {
    const auto program = programOf(ws, with);
    if (program.outputs.contains("radiance")) throw std::invalid_argument("Export radiance separately as EXR before baking normalized PBR outputs");
    std::vector<size_t> targets;
    for (const auto& [name, node] : program.outputs) targets.push_back(node);
    bool hit = false;
    const auto pictures = cacheOf(ws).evaluate(program, targets, 0, hit);
    Json out = publishTextureGraphSet(ws, with.getStr("name"), with["graph"], with["overrides"], pictures, std::vector<std::string>(pictures.size(), "cpu"));
    out.set("cacheHit", Json::fromBool(hit));
    return out;
}

// Whether a baked light is what its name says.
void checkLight(const Workspace& ws, const std::string& path, const std::string& format) {
    const auto bytes = readAll(fs::path(ws.project.dir) / path);
    std::string error;
    if (format == "exr") {
        render::RadianceImage light;
        if (!render::parseOpenExr(bytes, light, error, 32u * 1024u * 1024u)) throw std::runtime_error(error);
        return;
    }
    render::CompressedImage made;
    if (!render::parseDdsTexture(bytes, made, error) || made.format != (format == "bc6h" ? render::BlockFormat::BC6H_UFloat : render::BlockFormat::BC6H_SFloat) ||
        made.faces != 1 || made.arrayLayers != 1 || made.depth != 1 || made.oneDimensional || made.threeDimensional)
        throw std::runtime_error("Invalid BC6H variant source: " + error);
}

} // namespace

Json publishTextureGraphRadiance(Workspace& ws, const std::string& name, int size, std::span<const float> rgba) {
    finiteOrThrow(size, rgba, false, false);
    std::vector<uint8_t> exr;
    if (!render::cameraEncodeExrFloat(size, size, rgba, exr)) throw std::runtime_error("EXR encode failed");
    return publishExr(ws, name, "radiance", size, size, exr);
}

Json publishTextureGraphEnvironment(Workspace& ws, const std::string& name, int size, std::span<const float> rgba) {
    const auto sky = render::environment_ibl::fromGraphLatLong(size, rgba);
    std::vector<uint8_t> exr;
    if (!render::cameraEncodeExrHalf(sky.width, sky.height, sky.rgba16f, exr)) throw std::runtime_error("HDR environment EXR encode failed");
    return publishExr(ws, name, "environment", sky.width, sky.height, exr);
}

Json publishTextureGraphRadianceFormat(Workspace& ws, const std::string& name, int size, std::span<const float> rgba, const std::string& format, bool mipmaps) {
    if (format == "exr" || format == "png" || format.empty()) return publishTextureGraphRadiance(ws, name, size, rgba);
    return publishExternalTexture(ws, name, "radiance", size, format, mipmaps, nullptr, rgba);
}

Json publishTextureGraphImage(Workspace& ws, const std::string& name, const std::string& output, const render::Image& image) {
    if (image.height != image.width || image.rgba.size() != size_t(image.width) * size_t(image.height) * 4) throw std::invalid_argument("invalid completed texture image");
    NewTexture to(ws, name, output, "png", image.width, image.height);
    return to.publish(pngOf(image), "Texture graph bake: ");
}

Json publishTextureGraphCompressed(Workspace& ws, const std::string& name, const std::string& output, const render::Image& image, const std::string& format, bool mipmaps) {
    using namespace render::bc_encode;
    using render::texture_graph::Kind;
    if (format.starts_with("astc") || format == "bc7") return publishExternalTexture(ws, name, output, image.width, format, mipmaps, &image, {});
    const auto kind = render::texture_graph::outputKind(output);
    const auto encoded = encodeDds(image.rgba, image.width, image.height, parseFormat(format), kind == Kind::Color, kind == Kind::Normal, mipmaps);
    return publishBcFile(ws, name, output, image.width, format, encoded, "cpu");
}

Json publishTextureGraphBcBlocks(Workspace& ws, const std::string& name, const std::string& output, int size, const std::string& format, std::span<const uint8_t> blocks) {
    using namespace render::bc_encode;
    const auto f = parseFormat(format);
    const bool color = render::texture_graph::outputKind(output) == render::texture_graph::Kind::Color, mipmaps = blocks.size() != gpuBcBytes(size, f, false);
    return publishBcFile(ws, name, output, size, format, wrapGpuBcChain(size, f, color, mipmaps, blocks), "gpu");
}

Json publishTextureGraphSet(Workspace& ws, const std::string& name, const Json& graph, const Json& overrides, const std::vector<render::Image>& images,
                            const std::vector<std::string>& backends) {
    needProject(ws);
    const auto program = render::texture_graph::compile(graph, overrides, textureGraphImageResolver(ws));
    if (program.outputs.contains("radiance")) throw std::invalid_argument("mixed HDR/PNG sets require separate EXR export");
    if (images.size() != program.outputs.size() || backends.size() != images.size()) throw std::invalid_argument("incomplete texture set");
    for (size_t i = 0; i < images.size(); ++i)
        if (images[i].width != program.size || images[i].height != program.size || images[i].rgba.size() != size_t(program.size) * size_t(program.size) * 4 ||
            (backends[i] != "cpu" && backends[i] != "metal" && backends[i] != "vulkan"))
            throw std::invalid_argument("invalid completed texture set image");
    NewTexture to(ws, name, "", "", program.size, program.size);
    const std::string folder = "content/textures/" + name + "/";
    Json files = Json::array(), manifest = Json::object();
    std::vector<std::string> names;
    size_t i = 0;
    for (const auto& [output, node] : program.outputs) {
        names.push_back(output + ".png");
        writeAll(to.stage() / names.back(), pngOf(images[i]));
        Json row = Json::object();
        row.set("output", Json::string(output));
        row.set("path", Json::string(folder + names.back()));
        row.set("backend", Json::string(backends[i++]));
        row.set("sRGB", Json::fromBool(render::texture_graph::outputKind(output) == render::texture_graph::Kind::Color));
        files.push(row);
    }
    const Json size = Json::number(int64_t(program.size));
    manifest.set("version", Json::number(int64_t(1)));
    manifest.set("graph", graph);
    manifest.set("overrides", overrides);
    manifest.set("files", files);
    manifest.set("size", size);
    names.push_back("texture-set.json");
    writeAll(to.stage() / names.back(), manifest.dump(2) + "\n");
    to.publish(names, "Texture graph set: " + name);
    to.answer.set("files", files);
    to.answer.set("size", size);
    to.answer.set("manifest", Json::string(folder + names.back()));
    return to.answer;
}

render::texture_graph::ImageResolver textureGraphImageResolver(const Workspace& ws) {
    return [&ws](const std::string& path, const std::string& revision, size_t budget) { return readPinnedRaster(ws, path, revision, budget).source; };
}

std::optional<Json> textureAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("texture.")) return std::nullopt;
    const auto part = what.substr(8);
    if (part == "journal") return journalled(ws, with.getStr("action"), with.getStr("id"));
    if (part == "cache") {
        auto& cache = cacheOf(ws);
        if (with.boolean()) cache.clear();
        return cache.status();
    }
    if (part == "catalog") return render::texture_graph::describeCatalog();
    if (part == "templates") return render::texture_graph::templates();
    if (part == "image") return image(ws, with.str());
    if (part == "program") return described(programOf(ws, with));
    if (part == "surface") return surfaceOf(programOf(ws, with));
    if (part == "save") {
        const ProjectAssetWriteLock held(ws.project.dir);
        Json all = with;
        all.set("root", Json::string(ws.project.dir));
        return step("save", all);
    }
    if (part == "preview") return preview(ws, with);
    if (part == "bake") return bake(ws, with);
    if (part == "set") return bakeSet(ws, with);
    if (part == "environment") {
        const auto program = programOf(ws, with);
        Json out = publishTextureGraphEnvironment(ws, with.getStr("name"), program.size, radianceOf(program));
        out.set("backend", Json::string("cpu"));
        return out;
    }
    if (part == "light") return checkLight(ws, with.getStr("path"), with.getStr("format")), Json();
    return std::nullopt;
}

} // namespace nemi::editor
