// What the block "splash" of a game says about its launch screen (apps/editor/fledge/launch_look.fdg) and the strip of frames of the splash
// (launch_screens.fdg), with the digest of the C++ before the move. The files of a build: brand_files.cpp.
#include "tests/TestCheck.h"
#include "apps/editor/fledge/AppIcons.h"
#include "tools/branding/Splash.h"
#include <chrono>
#include <cstdio>
#include <filesystem>

using namespace nemi;
namespace fs = std::filesystem;

namespace {

uint64_t state = 1;
int any(int count) {
    state = state * 6364136223846793005ull + 1442695040888963407ull;
    return int((state >> 33) % uint64_t(count));
}

template <size_t N> Json one(const char* const (&list)[N]) { return Json::parse(list[any(int(N))]); }

Json block() {
    static const char* const whole[] = {"true", "false", "\"engine\"", "\"none\"", "3", "null"};
    if (any(5) == 0) return one(whole);
    static const char* const colours[] = {"\"#102030\"", "\"#ffeedd80\"", "\"#1b2\"", "[0.5, 0.25, 1]", "\"blue\""};
    static const char* const images[] = {"\"logo.png\"", "\"b.png\"", "\"engine/branding/logo.png\"", "\"\""};
    static const char* const logos[] = {R"([{"image": "logo.png"}])", R"(["b.png", "logo.png"])", R"([{"frames": ["f1.png", "f2.png"], "fps": 5}])",
                                        R"([{"sheet": "s.png", "frame": [8, 8], "count": 4}])", R"([{"image": "a.png", "fit": "cover"}, "b.png"])", R"([{"fps": 3}])"};
    Json out = Json::object();
    if (any(3) == 0) out.set("base", Json::parse(any(4) ? "\"engine\"" : "\"x\""));
    if (any(6) == 0) out.set("enabled", Json::fromBool(any(2) != 0));
    if (any(2)) out.set("background", one(colours));
    if (any(2)) out.set("image", one(images));
    if (any(3)) out.set("logos", one(logos));
    if (any(2)) {
        Json native = Json::object();
        if (any(2)) native.set("image", one(images));
        if (any(2)) native.set("background", one(colours));
        out.set("native", native);
    }
    return out;
}

uint64_t digest = 14695981039346656037ull;
template <class Bytes> void add(const Bytes& bytes) {
    for (const auto b : bytes) digest = (digest ^ uint8_t(b)) * 1099511628211ull;
}

} // namespace

int main() {
    const fs::path root = fs::temp_directory_path() / ("launch-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    const std::string project = (root / "game").string();
    branding::Image logo = branding::makeImage(150, 60, {0.2f, 0.7f, 0.3f, 0.5f});
    branding::fillRect(logo, 20, 10, 70, 30, {1, 0.4f, 0, 1});
    NEMI_TEST_CHECK(branding::writePng(project + "/logo.png", logo));
    int shown = 0;
    for (int run = 0; run < 3000; ++run) {
        Json game = Json::object();
        if (any(20)) game.set("splash", block());
        const fledge::LaunchLook look = fledge::launchLook(game);
        shown += look.on;
        add(look.on ? look.image + "|" + look.colour : "-");
        for (const std::string& file : fledge::firstPictures(game)) add(file);
    }
    NEMI_TEST_CHECK(shown > 500 && shown < 2900);
    const Json game = Json::parse(R"({"splash": {"background": "#102030", "logos": [{"image": "logo.png", "duration": 1.5}], "progress": {"color": "#ff8800"}}})");
    const splash::Spec spec = splash::projectSpec(game["splash"]);
    for (const std::vector<float>& times : {std::vector<float>{}, {0.125f}, {0, 0.375f, 0.995f, 1.005f, 12.5f}}) {
        const branding::Image strip = branding::splashStrip(spec, project, times, 160, 90, nullptr);
        add(std::to_string(strip.width) + "x" + std::to_string(strip.height));
        add(strip.rgba);
    }
    std::error_code failed;
    fs::remove_all(root, failed);
    std::printf("launch screens: %016llx\n", static_cast<unsigned long long>(digest));
    std::fflush(stdout);
    NEMI_TEST_CHECK(digest == 0x4d346b2c64fb31c6ull);
    return 0;
}
