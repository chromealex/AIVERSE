#include "FileRules.h"
#include "TextureCompress.h"
#include "apps/editor/fledge/Call.h"
#include <filesystem>
#include <cstring>
#include <memory>

#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#pragma GCC diagnostic ignored "-Wsign-compare"
#if !defined(__clang__)
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized" // GCC 13 looks into the reading from memory of stb
#endif
#endif
#include "third_party/stb/stb_image.h"
#include "third_party/stb_image_write/stb_image_write.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace nemi::build {

namespace {
void appendBytes(void* ctx, void* data, int size) { static_cast<std::string*>(ctx)->append(static_cast<const char*>(data), size_t(size)); }

// The files of the pack and the pictures, for file_rules.fdg.
struct Host {
    pack::PackWriter& w;
    const std::vector<std::string>& paths;
    FileRulesReport& report;
    const std::string& encoder;
    std::string bytes, png, wrong;
    std::vector<std::string> told;
    std::unique_ptr<unsigned char, void (*)(void*)> open{nullptr, stbi_image_free};
    std::vector<uint8_t> room{};
    int wide = 0, tall = 0;
    static Host& of(void* c) { return *static_cast<Host*>(c); }
};
} // namespace

bool applyFileRules(pack::PackWriter& w, const std::string& game, const std::string& target, std::vector<std::pair<std::string, int>>& levelRules,
                    FileRulesReport& report, std::string* error, const std::vector<std::string>& fixedImages,
                    const TextureCompressContext* compress) {
    using namespace fledge::detail;
    const auto paths = w.paths();
    std::vector<std::string> encoder;
    if (compress) {
        std::error_code ec;
        encoder = {compress->encoder, compress->cacheDir,
                   compress->tmpDir.empty() ? (std::filesystem::temp_directory_path(ec) / "nemi-astc").string() : compress->tmpDir, compress->quality};
    }
    static const std::string none;
    Host host{w, paths, report, compress ? compress->encoder : none, {}, {}, {}, {}};
    GivenTexts all(paths), fixed(fixedImages), about(encoder);
    const EditorMemory memory;
    fl_arr_long made{};
    const int failed = nemi_editor_fdg_build_files(
        given(game), given(target), all, fixed, about,
        {[](void* c, fl_str line) { return runEncoder(Host::of(c).encoder, text(line)); }, &host},
        {[](void* c, int32_t i) {
            Host& h = Host::of(c);
            h.bytes.clear();
            return h.w.readInput(h.paths[size_t(i)], h.bytes) ? int64_t(h.bytes.size()) : int64_t(-1);
        }, &host},
        {[](void* c) { return given(Host::of(c).bytes); }, &host},
        {[](void* c, fl_str from) {
            Host& h = Host::of(c);
            int comp = 0;
            h.open.reset(stbi_load_from_memory(reinterpret_cast<const unsigned char*>(from.ptr), int(from.len), &h.wide, &h.tall, &comp, 4));
            return h.open ? int64_t(h.wide) << 32 | int64_t(h.tall) : int64_t(0);
        }, &host},
        {[](void* c) -> void* { return Host::of(c).open.get(); }, &host},
        {[](void* c, int32_t wide, int32_t tall) -> void* {
            Host& h = Host::of(c);
            h.wide = wide, h.tall = tall;
            h.room.resize(size_t(wide) * size_t(tall) * 4);
            return h.room.data();
        }, &host},
        {[](void* c) {
            Host& h = Host::of(c);
            h.png.clear();
            stbi_write_png_compression_level = 9;
            if (!stbi_write_png_to_func(appendBytes, &h.png, h.wide, h.tall, 4, h.room.data(), h.wide * 4)) h.png.clear();
            return given(h.png);
        }, &host},
        {[](void* c, int32_t i, fl_str bytes) {
            Host& h = Host::of(c);
            const std::string& path = h.paths[size_t(i)];
            h.w.remove({path});
            h.wrong.clear();
            if (!h.w.addData(path, text(bytes), &h.wrong) && h.wrong.empty()) h.wrong = path;
            return given(h.wrong);
        }, &host},
        {[](void* c, fl_str line) { Host::of(c).report.warnings.push_back(text(line)); }, &host},
        {[](void* c, fl_str line) { Host::of(c).told.push_back(text(line)); }, &host}, &made);
    if (failed) {
        if (error) *error = nemi_editor_fdg_error();
        return false;
    }
    const int64_t* at = made.ptr;
    const auto place = [&]() -> const std::string& { return paths[size_t(*at++)]; };
    const size_t items = size_t(*at++);
    for (size_t i = 0; i < items; ++i, at += 2) report.items.push_back({host.told[2 * i], host.told[2 * i + 1], uint64_t(at[0]), uint64_t(at[1])});
    std::vector<std::string> drop;
    for (int64_t left = *at++; left > 0; --left) drop.push_back(place());
    while (at != made.ptr + made.len) {
        const std::string& path = place();
        levelRules.push_back({path, int(*at++)});
    }
    if (!drop.empty()) w.remove(drop);
    return true;
}

} // namespace nemi::build
