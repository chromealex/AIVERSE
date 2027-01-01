// Which pictures of a game go to atlases, and their pages, with the digest of the C++ before the move.
#include "tests/TestCheck.h"
#include "tools/atlas/AtlasBuild.h"
#include <cstdio>
#include <stdexcept>

using namespace nemi;
using namespace nemi::atlas;

static uint64_t state = 0xcbf29ce484222325ull;
static void add(const std::string& text) {
    for (unsigned char c : text) state = (state ^ c) * 0x100000001b3ull;
}
static void add(int64_t n) { add(std::to_string(n) + ";"); }

static Image picture(int w, int h, int kind) {
    Image out;
    out.width = w, out.height = h;
    out.rgba.assign(size_t(w) * size_t(h) * 4, 0);
    for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
        uint8_t* p = out.px(x, y);
        p[0] = uint8_t(x * 7), p[1] = uint8_t(y * 5), p[2] = uint8_t(w);
        p[3] = kind == 0 || (kind == 1 && x * h > y * w) || (kind == 2 && x > 3 && y > 2 && x < w - 2) ? 255 : 0;
    }
    return out;
}

int main() {
    static const char* const games[] = {
        R"({})", R"({"atlas": {"pageFormat": "png", "padding": 3, "extrude": 2, "maxPage": {"web": 256, "default": 512}}})",
        R"({"atlas": {"pageFormat": "png", "pageSize": "pow2", "maxPage": 256, "mipLevels": 1, "groups": {"ui": {"mips": true}, "units": {"tight": true, "rotate": true}},
                      "files": {"models/*": {"group": "units", "padding": 0}, "*/key*": {"noAtlas": true}, "sprites/walk*": {"frames": true}}}})",
        R"({"atlas": 5})", R"({"atlas": {"maxPage": 100, "pageSize": "pow2"}})", R"({"atlas": {"maxPage": "a"}})", R"({"atlas": {"color": 1}})",
        R"({"atlas": {"files": {"a": {"b": 1}}}})", R"({"atlas": {"groups": {"ui": 1}}})", R"({"atlas": {"extrude": 40}})", R"({"atlas": {"pageFormat": "gif"}})"};
    static const char* const paths[] = {"ui/a.png", "UI/Key.png", "ui/icon_n.png", "icons/b.png", "sprites/walk.png", "sprites/run.png", "units/orc/a.png", "units/orc/b.png",
                                        "tiles/grass.png", "tiles/sand.png", "tiles/water_tiling.png", "models/a.png", "models/b.png", "engine/ui/c.png", "d.png", "fx/a_mask.png"};
    const Json sheets = Json::parse(R"([{"sheet": "./sprites//walk.png", "frame": [8, 16]}, {"sheet": "sprites\\run.png", "frame": [8]}, {"more": {"sheet": "sprites/run.png"}}, {"sheet": 3}])");
    std::vector<SourceImage> input;
    for (int i = 0; const char* path : paths) {
        input.push_back({path, encodePng(i % 5 == 4 ? picture(32, 32, 2) : picture(9 + i * 5 % 31, 7 + i * 7 % 29, i % 3))});
        ++i;
    }
    for (const char* game : games) for (const char* profile : {"web", "macos"}) {
        try {
            AtlasConfig config = AtlasConfig::fromGame(Json::parse(game), profile);
            config.pageFormat = "png";
            collectSheets(sheets, config.sheets);
            for (auto& [path, size] : config.sheets) add(path), add(size.first), add(size.second);
            for (int v : {config.pack.maxPage, config.pack.padding, config.pack.extrude, int(config.pack.pow2), config.mipLevels, config.maxTextureSize, int(config.trim)}) add(v);
            for (const char* path : paths) {
                const FileProps p = config.classify(path);
                add(p.group + "/" + p.kind);
                for (int v : {int(p.noAtlas), int(p.repeat), int(p.rotate), int(p.mips), int(p.trim), int(p.splitAlpha), int(p.mesh), int(p.tight), int(p.frames), p.padding, p.extrude, p.meshVertices}) add(v);
            }
            AtlasOutput out;
            std::string error;
            NEMI_TEST_CHECK(buildAtlas(input, config, out, &error));
            NEMI_TEST_CHECK(out.stats.atlased > 8);
            for (auto& page : out.pageImages) add(page.width), add(page.height), add(std::string(page.rgba.begin(), page.rgba.end()));
            add(out.manifest.serialize());
            for (auto& [path, why] : out.stats.excluded) add(path + why);
        } catch (const std::exception& e) {
            add(e.what());
        }
    }
    std::printf("atlas rules: %016llx\n", static_cast<unsigned long long>(state));
    std::fflush(stdout);
    NEMI_TEST_CHECK(state == 0x167fc8db07dc85f7ull);
}
