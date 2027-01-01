// The readers of model files that are in Fledge (engine/fledge/model_*.fdg): a reader gives what it finds piece by piece, and here a
// Model is made of it.
#include "fledge/ModelTaker.h"
#include "GltfDress.h"
#include "ModelInterchange.h"
#include "engine/core/WorkerPool.h"
#include <algorithm>
#include <atomic>
#include <optional>
#include <thread>
#include <cstring>
#include <exception>
#include <memory>
#include <stdexcept>

namespace nemi::render {
using namespace taking;
using namespace fledge::detail;

namespace {
// Has besides the pieces what a reader asks for: files and pictures.
struct Taker : ModelTaker {
    Taker(const std::string& path, const FileReader& read, std::vector<std::string>* warnings, Model& m) : ModelTaker(m), path(path), read(read), warnings(warnings) {}
    const std::string& path;
    const FileReader& read;
    std::vector<std::string>* warnings;
    interchange::TextureLoader near{path, interchange::dirOf(path), read, warnings, m, {}};
    std::map<std::string, int> exact{};
    std::string file{}; // the last one that was read, or pixels

    std::vector<std::string> said{};
    bool once = false; // no warning twice
    void warn(std::string_view text) {
        if (!warnings) return;
        if (once && std::find(said.begin(), said.end(), text) != said.end()) return;
        warnings->push_back(path + ": " + std::string(said.emplace_back(text)));
    }

    int picture(std::string name, bool only) {
        if (!only) return near.load(std::move(name));
        if (const auto known = exact.find(name); known != exact.end()) return known->second;
        const std::string at = near.dir + name;
        std::string bytes;
        Image image;
        image.name = name;
        int number = -1;
        if (!read(at, bytes)) warn("texture '" + at + "' not found");
        else if (!decodeImage(bytes, image)) warn("texture '" + name + "': unsupported format");
        else {
            number = int(m.images.size());
            m.images.push_back(std::move(image));
        }
        exact[name] = number;
        return number;
    }

    // The picture in the file at `path`; pictures that several models use are kept decoded.
    int exactly(const std::string& at, std::string name) {
        Image image;
        image.name = std::move(name);
        return readModelImage(at, read, image) ? keep(std::move(image)) : -1;
    }
    // The last file that was read, as a picture.
    int decode(std::string name, bool repeat) {
        Image image;
        image.name = std::move(name);
        if (!decodeImage(file, image)) return -1;
        image.repeat = repeat;
        return keep(std::move(image));
    }
    const std::string& pixels(int of) {
        const auto& from = m.images.at(size_t(of)).rgba;
        return file.assign(from.begin(), from.end());
    }
    // Pictures inside of a file of glTF, unpacked side by side when the first is asked for.
    struct Embedded {
        int source;
        std::string bytes;
        Image image{};
        bool good = false;
    };
    std::vector<Embedded> embedded{};
    bool unpacked = false;
    std::map<int, Image> pictures{}; // from files, by their number in glTF

    void unpack() {
        unpacked = true;
        std::atomic<size_t> next{0};
        const size_t workers = std::min<size_t>({embedded.size(), 8, std::max(1u, std::thread::hardware_concurrency())});
        const auto work = [&](size_t) {
            for (size_t i; (i = next.fetch_add(1)) < embedded.size();) {
                embedded[i].good = decodeImage(embedded[i].bytes, embedded[i].image);
                embedded[i].bytes = {};
            }
        };
        if (workers > 1) runOnThreads(workers, work);
        else work(0);
    }

    // A texture of glTF is an image of its own. The last that uses a picture takes its pixels.
    int texture(const DraftTexture& t, const std::string& at, std::string name, const std::string& suffix) {
        if (!unpacked) unpack();
        Image* from = nullptr;
        if (t.inside) {
            const auto it = std::find_if(embedded.begin(), embedded.end(), [&](const Embedded& e) { return e.source == t.source; });
            if (it != embedded.end() && it->good) from = &it->image;
        } else if (const auto known = pictures.find(t.source); known != pictures.end()) from = &known->second;
        else {
            Image image;
            image.name = std::move(name);
            if (readModelImage(at, read, image)) from = &pictures.emplace(t.source, std::move(image)).first->second;
        }
        if (!from) return -1;
        Image image = t.last ? std::move(*from) : *from;
        image.nearest = t.near;
        image.repeat = t.repeats;
        image.name += suffix;
        return keep(std::move(image));
    }

    // What GltfDress.cpp adds to a material before it is given.
    std::optional<Json> document{};
    std::map<int, Material> dressed{};
    int dress(int number, const DraftMaterial& from, const fl_str& name, const fl_str& json, std::string_view textures) {
        if (!document) document = Json::parse(text(json));
        std::vector<int> images(textures.size() / sizeof(int));
        if (!images.empty()) std::memcpy(images.data(), textures.data(), textures.size());
        Material out = made(from, name);
        once = true;
        dressGltf(m, *document, size_t(number), images, out, [&](const std::string& what) { warn(what); });
        const int normals = out.normalTex;
        dressed.insert_or_assign(number, std::move(out));
        return normals;
    }

    void material(const DraftMaterial& from, const fl_str& name) {
        Material out = made(from, name);
        if (const auto more = dressed.find(int(m.materials.size())); more != dressed.end()) {
            const Material& d = more->second;
            out.macro = d.macro;
            out.macroDerivedHeightTex = d.macroDerivedHeightTex;
            out.macroSurfaceRay = d.macroSurfaceRay;
            out.normalScale = d.normalScale;
        }
        m.materials.push_back(std::move(out));
    }
};

std::unique_ptr<Model> load(ModelFormat format, const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    if (bytes.size() > kMost) throw std::runtime_error(path + ": the file is larger than 2 GB");
    auto model = std::make_unique<Model>();
    Taker taker{path, read, warnings, *model};
    {
        const ThreadMemory memory;
        const fl_arr_u8 data{reinterpret_cast<uint8_t*>(const_cast<char*>(bytes.data())), int64_t(bytes.size())};
        model->vertices.resize(size_t(nemi_fdg_model_vertices(format, data)));
        fl_arr_DraftVertex vertices{};
        const int status = pieces(taker, [&](auto... piece) { return nemi_fdg_model_file(
            format, data, given(path), {reinterpret_cast<DraftVertex*>(model->vertices.data()), int64_t(model->vertices.size())}, function<[](Taker& t, fl_str s) { t.warn(text(s)); }>(taker),
            function<[](Taker& t, fl_str s, bool only) { return int32_t(t.picture(text(s), only)); }>(taker),
            function<[](Taker& t, fl_str at, fl_str s) { return int32_t(t.exactly(text(at), text(s))); }>(taker),
            function<[](Taker& t, fl_str s) { return bool(t.read(text(s), t.file)); }>(taker),
            function<[](Taker& t) { return given(t.file); }>(taker),
            function<[](Taker& t, fl_str s, bool repeat) { return int32_t(t.decode(text(s), repeat)); }>(taker),
            function<[](Taker& t, int32_t of) { return int32_t(t.m.images.at(size_t(of)).width); }>(taker),
            function<[](Taker& t, int32_t of) { return given(t.pixels(of)); }>(taker),
            function<[](Taker& t, int32_t of, fl_str pixels) {
                const std::string to = text(pixels);
                t.m.images.at(size_t(of)).rgba.assign(to.begin(), to.end());
            }>(taker),
            function<[](Taker& t, fl_str s, int32_t width, bool repeat, fl_str pixels) {
                return int32_t(t.draw(text(s), width, repeat, text(pixels)));
            }>(taker),
            function<[](Taker& t, int32_t source, fl_str s, fl_str bytes) {
                auto& e = t.embedded.emplace_back(Taker::Embedded{source, text(bytes)});
                e.image.name = text(s);
            }>(taker),
            function<[](Taker& t, DraftTexture p, fl_str at, fl_str s, fl_str suffix) { return int32_t(t.texture(p, text(at), text(s), text(suffix))); }>(taker),
            function<[](Taker& t, fl_str s, int32_t picture) { t.m.imageAliases.emplace(text(s), picture); }>(taker),
            function<[](Taker& t, int32_t i, DraftMaterial m, fl_str s, fl_str json, fl_str pictures) {
                return int32_t(t.dress(i, m, s, json, text(pictures)));
            }>(taker),
            piece..., &vertices); });
        if (taker.error) std::rethrow_exception(taker.error);
        if (status) {
            const std::string what = nemi_fdg_error();
            throw std::runtime_error(what.starts_with(path) ? what : path + ": " + what);
        }
        taker.finish(vertices);
    }
    model->finalize();
    return model;
}
} // namespace

std::unique_ptr<Model> loadGltf(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Gltf, path, bytes, read, warnings);
}

#if !defined(NEMI_NO_OBJ)
std::unique_ptr<Model> loadObj(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Obj, path, bytes, read, warnings);
}
#endif

#if !defined(NEMI_NO_FBX)
std::unique_ptr<Model> loadFbx(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Fbx, path, bytes, read, warnings);
}
#endif

#if !defined(NEMI_NO_LEGACY_MODELS)
std::unique_ptr<Model> load3do(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Ta3do, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadDae(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Dae, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadBsp(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Bsp, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadMdl(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Mdl, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadMdx(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Mdx, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadPly(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Ply, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadStl(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Stl, path, bytes, read, warnings);
}
std::unique_ptr<Model> load3ds(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Max3ds, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadVox(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Vox, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadW3d(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_W3d, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadVxl(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Vxl, path, bytes, read, warnings);
}
#endif

void generateTangents(std::vector<ModelVertex>& v, const std::vector<uint32_t>& idx, uint32_t first, uint32_t count) {
    const ThreadMemory memory;
    nemi_fdg_model_tangents({reinterpret_cast<DraftVertex*>(v.data()), int64_t(v.size())}, view(std::span(idx)), int32_t(first), int32_t(count));
}
} // namespace nemi::render
