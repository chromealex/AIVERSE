// Launch screens (apps/editor/fledge/launch_screens.fdg): the files of iOS, Android and the web for games with and without a logo, and
// the strip of frames of the splash, with the digest of the C++ before the move.
#include "tests/TestCheck.h"
#include "tools/branding/Splash.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>

using namespace nemi;
namespace fs = std::filesystem;

namespace {

uint64_t state = 1;
int any(int count) {
    state = state * 6364136223846793005ull + 1442695040888963407ull;
    return int((state >> 33) % uint64_t(count));
}
branding::Color colour() { return {float(any(256)) / 255.0f, float(any(1001)) / 1000.0f, float(any(3)) / 2.0f, 1}; }

uint64_t digest = 14695981039346656037ull;
template <class Bytes> void add(const Bytes& bytes) {
    for (const auto b : bytes) digest = (digest ^ uint8_t(b)) * 1099511628211ull;
}

std::string read(const std::string& file) {
    std::ifstream in(file, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
}

} // namespace

int main() {
    const fs::path root = fs::temp_directory_path() / ("launch-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    const std::string project = (root / "game").string();
    branding::Image logo = branding::makeImage(150, 60, {0.2f, 0.7f, 0.3f, 0.5f});
    branding::fillRect(logo, 20, 10, 70, 30, {1, 0.4f, 0, 1});
    NEMI_TEST_CHECK(branding::writePng(project + "/logo.png", logo));
    std::string error;
    NEMI_TEST_CHECK(branding::writeFile(project + "/icon.xml", "<animated-vector/>\n", &error));
    for (int run = 0; run < 60; ++run) {
        branding::NativeSplash n;
        n.background = colour();
        n.progress = colour();
        n.scale = run % 3 ? float(5 + any(30)) / 100.0f : 0.05f + float(any(1000)) / 10000.0f;
        n.image = any(4) ? "logo.png" : any(2) ? "none.png" : "";
        n.androidIcon = any(3) ? "" : any(2) ? "icon.xml" : "none.xml";
        const std::string out = (root / std::to_string(run)).string();
        branding::Generated made;
        branding::generateIOSLaunch(n, project, out + "/xc", out + "/ios", made);
        // Pictures of Android take most of the time.
        if (run % 6 == 0 || n.image != "logo.png") branding::generateAndroidLaunch(n, project, out + "/res", made);
        add(branding::generateWebLaunch(n, project, out + "/web", made));
        for (const std::string& file : made.files) {
            add(fs::relative(file, out).generic_string());
            add(read(file));
        }
        add(std::to_string(made.warnings.size()));
    }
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
    NEMI_TEST_CHECK(digest == 0xb8edd78973aca52eull);
    return 0;
}
