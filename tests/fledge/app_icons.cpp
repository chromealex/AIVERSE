// Icons of a game (apps/editor/fledge/app_icons.fdg): settings with faults, warnings, the files of every platform and the sheet of
// previews, with the digest of the C++ before the move.
#include "tests/TestCheck.h"
#include "tools/branding/Icons.h"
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
void add(float v) { add(std::to_string(v)); }

template <size_t N> const char* one(const char* const (&list)[N]) { return list[any(int(N))]; }

Json colour() {
    static const char* const words[] = {"#1b2", "#1b2a", "#1B2a3a", "#1b2a3a80", "#ffeedd", "#000000", "#102030", "#fff", "#12", "#zzzzzz", "#1234567", "blue"};
    if (any(6)) return Json::string(any(8) ? words[any(8)] : one(words));
    Json out = Json::array();
    const int count = 3 + any(2);
    for (int i = 0; i < count; ++i) out.push(any(5) ? Json::numberText("0." + std::to_string(any(99))) : Json::string("x"));
    return out;
}

Json part() { return any(8) ? Json::numberText((any(9) ? "0." : "-0.") + std::to_string(any(60))) : Json::string("0.1"); }

Json path() {
    static const char* const names[] = {"a.png", "b.png", "c.png", "none.png", ""};
    return Json::string(names[any(any(4) ? 3 : 5)]);
}

Json look() {
    if (any(4) == 0) return path();
    if (any(40) == 0) return Json::number(int64_t(3));
    Json out = Json::object();
    if (any(2)) out.set("image", path());
    if (any(3) == 0) out.set("background", colour());
    for (const char* name : {"padding", "margin", "cornerRadius"})
        if (any(3) == 0) out.set(name, part());
    if (any(4) == 0) out.set("circle", any(4) ? Json::fromBool(any(2) != 0) : Json::string("true"));
    return out;
}

Json game() {
    Json out = Json::object();
    if (any(3) == 0) out.set("icon", path());
    if (any(12) == 0) {
        out.set("icons", look());
        return out;
    }
    Json icons = Json::object();
    if (any(5)) icons.set("default", path());
    if (any(3) == 0) icons.set("background", colour());
    if (any(3) == 0) icons.set("padding", part());
    if (any(3) == 0) icons.set("cornerRadius", part());
    for (const char* name : {"ios", "macos", "windows", "linux", "web"})
        if (any(2)) icons.set(name, look());
    if (icons["web"].isObject())
        for (const char* name : {"appleTouch", "maskable"})
            if (any(2)) icons.member("web").set(name, look());
    if (any(3)) {
        Json android = Json::object();
        for (const char* name : {"legacy", "round"})
            if (any(2)) android.set(name, look());
        if (any(2)) android.set("foreground", path());
        if (any(2)) android.set("background", any(3) ? colour() : path());
        if (any(3) == 0) android.set("monochrome", path());
        if (any(3) == 0) android.set("foregroundPadding", part());
        icons.set("android", any(20) ? android : Json::string("x"));
    }
    out.set("icons", icons);
    return out;
}

void add(const branding::Color& c) {
    for (const float v : {c.r, c.g, c.b, c.a}) add(v);
}

void add(const branding::IconSpec& s) {
    for (const auto* l : {&s.ios, &s.macos, &s.windows, &s.web, &s.webMaskable, &s.appleTouch, &s.linux, &s.android.legacy, &s.android.round}) {
        add(l->image);
        add(l->background);
        for (const float v : {float(l->hasBackground), float(l->opaque), float(l->circle), l->padding, l->margin, l->cornerRadius}) add(v);
    }
    for (const auto* image : {&s.master, &s.android.foreground, &s.android.backgroundImage, &s.android.monochrome}) add(*image);
    add(s.android.backgroundColor);
    add(float(s.android.hasBackgroundColor));
    add(s.android.foregroundPadding);
}

std::string read(const std::string& file) {
    std::ifstream in(file, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
}

} // namespace

int main() {
    const fs::path root = fs::temp_directory_path() / ("app-icons-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    const std::string project = (root / "game").string(), out = (root / "out").string();
    for (int k = 0; k < 3; ++k) {
        branding::Image image = branding::makeImage(k == 0 ? 130 : 200, k == 1 ? 90 : 200, {0.2f * float(k), 0.7f, 0.3f, k == 2 ? 0.0f : 1.0f});
        for (int i = 0; i < 60; ++i) {
            const float r = float(any(100)) / 99.0f, g = float(any(100)) / 99.0f, a = k == 0 ? 1.0f : float(any(100)) / 99.0f;
            const int x = any(200), y = any(200);
            branding::fillRect(image, x, y, 10 + any(60), 40, {r, g, 0.5f, a});
        }
        NEMI_TEST_CHECK(branding::writePng(project + "/" + "abc"[k] + ".png", image));
    }
    int refused = 0;
    for (int run = 0; run < 400; ++run) {
        try {
            const branding::IconSpec spec = branding::parseIcons(game());
            add(spec);
            for (std::string warning : branding::validateIcons(spec, project)) {
                if (const size_t at = warning.find("cannot open"); at != std::string::npos) warning.resize(at);
                add(warning);
            }
            if (run % 80) continue;
            branding::GameMeta meta;
            meta.name = run % 160 ? "Game \"x\" & more" : "Замок";
            meta.backgroundColor = run % 160 ? "#123456" : "";
            meta.exe = "My_Game";
            branding::Generated made;
            branding::generateIOS(spec, project, out + "/ios", made);
            branding::generateMac(spec, project, out + "/mac", made);
            branding::generateAndroid(spec, project, out + "/res", out + "/play.png", made);
            branding::generateWindows(spec, project, out + "/win", made);
            branding::generateWeb(spec, project, out + "/web", meta, made);
            branding::generateLinux(spec, project, out + "/linux", meta, made);
            add(branding::webIconHead(meta));
            for (const std::string& file : made.files) add(read(file));
            add(branding::iconsContactSheet(spec, project, nullptr).rgba);
        } catch (const std::exception& e) {
            add(std::string_view(e.what()));
            ++refused;
        }
    }
    std::error_code error;
    fs::remove_all(root, error);
    std::printf("icons: %d refused, %016llx\n", refused, static_cast<unsigned long long>(digest));
    std::fflush(stdout);
    NEMI_TEST_CHECK(digest == 0xcd2b4a1208705f55ull);
    return 0;
}
