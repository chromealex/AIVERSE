// GPU-TWIN: exempt — hands out slices of the search in SoundSpace.cpp.
#include "SoundPropagation.h"
#include "engine/audio/Audio.h"
#include "engine/data/Json.h"
#include <cmath>
#include <stdexcept>

namespace aiverse::audio {

SoundPropagation::SoundPropagation(AudioEngine& audio, const SoundSpaceConfig& c)
    : audio_(audio), config_(c), space_(c.corner, c.cell, c.size[0], c.size[1], c.size[2]) {}
SoundPropagation::~SoundPropagation() { audio_.setSoundField(nullptr); }

bool SoundPropagation::update() {
    const auto& p = audio_.listener().pos;
    const SoundPoint ear{p[0], p[1], p[2]};
    if (!solver_.running()) {
        const auto at = space_.cellOf(ear);
        if (madeFor_ == space_.version() && at == madeAt_) return false;
        solver_.begin(space_, ear, config_.reach);
        solving_ = space_.version();
        madeAt_ = at;
    }
    if (!solver_.advance(config_.slice)) return false;
    madeFor_ = solving_;
    audio_.setSoundField(solver_.field());
    return true;
}
void SoundPropagation::finish() {
    const int slice = config_.slice;
    config_.slice = 1 << 30;
    if (solver_.running()) update();                  // begun before the last change
    update();
    config_.slice = slice;
}

namespace {
[[noreturn]] void fail(const std::string& path, const std::string& what) { throw std::runtime_error(path + ": " + what); }
float number(const Json& j, const std::string& path, double lo, double hi) {
    if (!j.isNumber() || !(j.toDouble() >= lo && j.toDouble() <= hi)) fail(path, "expected a number from " + std::to_string(lo) + " to " + std::to_string(hi));
    return float(j.toDouble());
}
SoundPoint point(const Json& j, const std::string& path, double lo, double hi) {
    if (!j.isArray() || j.size() != 3) fail(path, "expected [x, y, z]");
    SoundPoint p;
    for (size_t i = 0; i < 3; ++i) p[i] = number(j[i], path + "[" + std::to_string(i) + "]", lo, hi);
    return p;
}
} // namespace

SoundSpaceConfig soundSpaceConfig(const Json& j, const std::string& path) {
    if (!j.isObject()) fail(path, "expected an object");
    for (const auto& [k, v] : j.members()) if (k != "cell" && k != "corner" && k != "size" && k != "reach" && k != "boxes" && k != "openings") fail(path + "." + k, "unknown key");
    SoundSpaceConfig c;
    if (j.has("cell")) c.cell = number(j["cell"], path + ".cell", .1, 8);
    if (j.has("reach")) c.reach = number(j["reach"], path + ".reach", 1, 1000);
    c.corner = point(j["corner"], path + ".corner", -100000, 100000);
    const auto size = point(j["size"], path + ".size", .1, 4000);
    for (size_t i = 0; i < 3; ++i) c.size[i] = std::max(1, int(std::ceil(size[i] / c.cell - 1e-3f)));
    if (int64_t(c.size[0]) * c.size[1] * c.size[2] > 4'000'000) fail(path, "more than 4 million cells: use a larger \"cell\"");
    return c;
}
void paintSoundSpace(SoundSpace& space, const Json& j, const std::string& path) {
    const auto each = [&](const char* key, auto f) {
        const Json& list = j[key];
        if (list.isNull()) return;
        if (!list.isArray()) fail(path + "." + key, "expected an array");
        for (size_t i = 0; i < list.size(); ++i) {
            const std::string at = path + "." + key + "[" + std::to_string(i) + "]";
            if (!list[i].isObject()) fail(at, "expected an object");
            for (const auto& [k, v] : list[i].members()) if (k != "at" && k != "size" && k != "yaw" && k != "surface" && k != "id") fail(at + "." + k, "unknown key");
            const float yaw = list[i].has("yaw") ? number(list[i]["yaw"], at + ".yaw", -100, 100) : 0;
            f(list[i], at, point(list[i]["at"], at + ".at", -100000, 100000), point(list[i]["size"], at + ".size", 0, 4000), yaw);
        }
    };
    each("boxes", [&](const Json& b, const std::string& at, SoundPoint p, SoundPoint size, float yaw) {
        const std::string surface = b.has("surface") ? b["surface"].str("") : "concrete";
        if (space.box(p, size, yaw, surface)) return;
        std::string all;
        for (const auto& s : soundSurfaces()) all += (all.empty() ? "" : ", ") + std::string(s.name);
        fail(at + ".surface", "expected one of " + all);
    });
    each("openings", [&](const Json&, const std::string&, SoundPoint p, SoundPoint size, float yaw) { space.open(p, size, yaw); });
}

} // namespace aiverse::audio
