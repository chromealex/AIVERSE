// Icons and launch screens that nemibuild writes for a game (tools/nemibuild/fledge/brand_files.fdg): settings with faults, pictures that are
// missing and the files of every platform, with the digest of the C++ before the move. Of a PNG its pixels count, not how it is packed.
#include "engine/data/Json.h"
#include "tests/TestCheck.h"
#include "tools/branding/BrandImage.h"
#include "tools/nemibuild/fledge/BrandFiles.h"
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

uint64_t digest = 14695981039346656037ull;
template <class Bytes> void add(const Bytes& bytes) {
    for (const auto b : bytes) digest = (digest ^ uint8_t(b)) * 1099511628211ull;
}

template <size_t N> const char* one(const char* const (&list)[N]) { return list[any(int(N))]; }

Json colour() {
    static const char* const words[] = {"#1b2", "#1b2a", "#1B2a3a", "#1b2a3a80", "#ffeedd", "#000000", "#102030", "#fff"};
    return Json::string(one(words));
}

Json part() { return Json::numberText("0." + std::to_string(10 + any(30))); }

Json path() {
    static const char* const names[] = {"a.png", "b.png", "c.png", "none.png", ""};
    return Json::string(names[any(any(4) ? 3 : 5)]);
}

Json look() {
    if (any(4) == 0) return path();
    Json out = Json::object();
    if (any(2)) out.set("image", path());
    if (any(3) == 0) out.set("background", colour());
    for (const char* name : {"padding", "margin", "cornerRadius"})
        if (any(3) == 0) out.set(name, part());
    return out;
}

Json game() {
    Json out = Json::object(), icons = Json::object();
    if (any(3) == 0) out.set("icon", path());
    if (any(5)) icons.set("default", path());
    if (any(3) == 0) icons.set("background", colour());
    for (const char* name : {"ios", "macos", "windows", "linux", "web"})
        if (any(2)) icons.set(name, look());
    if (any(3)) {
        Json android = Json::object();
        for (const char* name : {"legacy", "round"})
            if (any(2)) android.set(name, look());
        if (any(2)) android.set("foreground", path());
        if (any(2)) android.set("background", any(3) ? colour() : Json::string("b.png"));
        if (any(3) == 0) android.set("monochrome", path());
        if (any(3) == 0) android.set("foregroundPadding", part());
        icons.set("android", android);
    }
    if (any(5)) out.set("icons", icons);
    if (any(5) == 0) {
        out.set("splash", Json::fromBool(any(2) != 0));
        return out;
    }
    Json splash = Json::object();
    if (any(2)) splash.set("background", colour());
    if (any(3)) {
        Json logo = Json::object(), logos = Json::array();
        logo.set("image", Json::string(any(3) ? "b.png" : "none.png"));
        logos.push(logo);
        splash.set("logos", logos);
    } else splash.set("base", Json::string("engine"));
    if (any(2)) {
        Json native = Json::object();
        if (any(2)) native.set("image", path());
        if (any(2)) native.set("background", colour());
        if (any(2)) native.set("scale", part());
        if (any(3) == 0) native.set("androidIcon", Json::string(any(2) ? "icon.xml" : "none.xml"));
        splash.set("native", native);
    }
    out.set("splash", splash);
    return out;
}

std::string read(const fs::path& file) {
    std::ifstream in(file, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
}

// A PNG as its size and pixels, everything else as it is.
void addFile(const std::string& bytes, const fs::path& scratch) {
    if (!bytes.starts_with("\x89PNG")) return add(bytes);
    std::ofstream(scratch, std::ios::binary) << bytes;
    branding::Image image;
    NEMI_TEST_CHECK(branding::loadImageFile(scratch.string(), image));
    add(std::to_string(image.width) + "x" + std::to_string(image.height));
    add(image.rgba);
}

uint32_t number(const std::string& bytes, size_t at, bool big) {
    uint32_t out = 0;
    for (size_t i = 0; i < 4; ++i) out |= uint32_t(uint8_t(bytes.at(at + i))) << (big ? 24 - 8 * i : 8 * i);
    return out;
}

// The parts of .ico and .icns files one by one: their heads have the lengths of the PNGs.
void addParts(const std::string& bytes, const std::string& kind, const fs::path& scratch) {
    if (kind == ".ico") {
        for (size_t i = 0; i < uint8_t(bytes.at(4)); ++i) {
            const size_t head = 6 + 16 * i;
            add(bytes.substr(head, 8));
            addFile(bytes.substr(number(bytes, head + 12, false), number(bytes, head + 8, false)), scratch);
        }
    } else {
        NEMI_TEST_CHECK(number(bytes, 4, true) == bytes.size());
        for (size_t at = 8; at < bytes.size(); at += number(bytes, at + 4, true)) {
            add(bytes.substr(at, 4));
            addFile(bytes.substr(at + 8, number(bytes, at + 4, true) - 8), scratch);
        }
    }
}

} // namespace

int main() {
    const fs::path root = fs::temp_directory_path() / ("brand-files-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    const std::string project = (root / "game").string();
    for (int k = 0; k < 3; ++k) {
        branding::Image image = branding::makeImage(k == 0 ? 130 : 200, k == 1 ? 90 : 200, {0.2f * float(k), 0.7f, 0.3f, k == 2 ? 0.0f : 1.0f});
        for (int i = 0; i < 60; ++i) {
            const float r = float(any(100)) / 99.0f, g = float(any(100)) / 99.0f, a = k == 0 ? 1.0f : float(any(100)) / 99.0f;
            const int x = any(200), y = any(200);
            branding::fillRect(image, x, y, 10 + any(60), 40, {r, g, 0.5f, a});
        }
        NEMI_TEST_CHECK(branding::writePng(project + "/" + "abc"[k] + ".png", image));
    }
    std::string error;
    NEMI_TEST_CHECK(branding::writeFile(project + "/icon.xml", "<animated-vector/>\n", &error));
    static const char* const platforms[] = {"ios", "macos", "android", "windows", "web", "linux"};
    double seconds = 0;
    for (int run = 0; run < 48; ++run) {
        const fs::path out = root / std::to_string(run);
        if (run == 20) fs::copy_file(project + "/a.png", project + "/icon.png"); // the name before there were settings
        NEMI_TEST_CHECK(branding::writeFile((out / "app/src/main/AndroidManifest.xml").string(),
                                            run % 3 ? "<a android:icon=\"@mipmap/ic_launcher\" android:theme=\"@android:style/Theme.NoTitleBar.Fullscreen\"/>" : "<a/>", &error));
        if (run % 2) NEMI_TEST_CHECK(branding::writeFile((out / "index.html").string(), "<head></head>", &error));
        const std::string platform = platforms[run % 6];
        const fledge::BrandedGame about{project, game().dump(), run % 4 ? "Game \"x\" & more" : "Замок", "My_Game", "com.example.x", "portrait", branding::pictureAnswer};
        const auto start = std::chrono::steady_clock::now();
        const fledge::BrandFiles made = fledge::brandFiles(about, platform, out.string());
        seconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        add(made.what);
        for (std::string warning : made.warnings) {
            for (size_t at; (at = warning.find(root.string())) != std::string::npos;) warning.erase(at, root.string().size());
            add(warning);
        }
        std::vector<fs::path> files;
        for (const auto& f : fs::recursive_directory_iterator(out))
            if (f.is_regular_file()) files.push_back(f.path());
        std::sort(files.begin(), files.end());
        for (const auto& f : files) {
            add(f.lexically_relative(out).generic_string());
            const std::string kind = f.extension().string();
            if (kind == ".ico" || kind == ".icns") addParts(read(f), kind, root / "part.png");
            else addFile(read(f), root / "part.png");
        }
    }
    // A mistake in the settings: the usual icons, and a warning.
    const fledge::BrandFiles usual = fledge::brandFiles({project, R"({"icons": 3})", "x", "x", "x", "", branding::pictureAnswer}, "linux", (root / "usual").string());
    NEMI_TEST_CHECK(!usual.files.empty() && usual.warnings.at(0).find("icons") == 0);
    std::error_code failed;
    fs::remove_all(root, failed);
    std::printf("brand files: %016llx, %.0f ms\n", static_cast<unsigned long long>(digest), seconds * 1000);
    std::fflush(stdout);
    NEMI_TEST_CHECK(digest == 0x0b44dbb4e8d186beull);
    return 0;
}
