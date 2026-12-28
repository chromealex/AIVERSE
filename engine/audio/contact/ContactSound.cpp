// Reads "contact" of audio.json. The sounds themselves are Fledge (engine/fledge/contact_sound.fdg).
#include "ContactSound.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace nemi::audio::contact {
namespace {
[[noreturn]] void fail(const std::string& path, const std::string& what) { throw std::runtime_error(path + ": " + what); }
double number(const Json& j, const std::string& path, double lo, double hi) {
    if (!j.isNumber()) fail(path, "expected a number");
    const double v = j.toDouble();
    if (!(v >= lo && v <= hi)) fail(path, "out of range");
    return v;
}
std::vector<double> numbers(const Json& j, const std::string& path, size_t count, double lo, double hi) {
    if (!j.isArray() || j.size() != count) fail(path, "expected " + std::to_string(count) + " numbers");
    std::vector<double> v;
    for (size_t i = 0; i < count; ++i) v.push_back(number(j[i], path + "[" + std::to_string(i) + "]", lo, hi));
    return v;
}
float length(Vec v) { return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }
Vec unit(Vec v) { const float l = length(v); return l > 1e-9f ? Vec{v[0] / l, v[1] / l, v[2] / l} : Vec{0, 1, 0}; }

} // namespace

Material materialFromJson(const Json& j, const std::string& path) {
    const auto known = [&](const Json& name, const std::string& at) -> const Material& {
        if (name.isString()) if (const auto* m = findMaterial(name.str())) return *m;
        std::string all;
        for (const auto& m : materials()) all += (all.empty() ? "" : ", ") + m.name;
        fail(at, "expected one of " + all);
    };
    if (!j.isObject()) return known(j, path);
    Material m = known(j["base"], path + ".base");
    for (const auto& [k, v] : j.members()) {
        const std::string at = path + "." + k;
        if (k == "base") continue;
        if (k == "name") { if (!v.isString()) fail(at, "expected a string"); m.name = v.str(); }
        else if (k == "density") m.density = float(number(v, at, 10, 25000));
        else if (k == "young") m.young = float(number(v, at, 1e5, 2e12));
        else if (k == "poisson") m.poisson = float(number(v, at, 0, .45));
        else if (k == "loss") m.loss = float(number(v, at, 1e-5, 1));
        else if (k == "grain") m.grain = float(number(v, at, 1e-6, .1));
        else if (k == "rough") m.rough = float(number(v, at, 0, 1));
        else if (k == "friction") m.friction = float(number(v, at, 0, 2));
        else fail(at, "unknown key");
    }
    return m;
}
Shape shapeFromJson(const Json& j, const std::string& path) {
    if (!j.isObject()) fail(path, "expected {\"box\": [x, y, z]}, {\"sphere\": radius}, {\"capsule\": [radius, height]} or {\"cylinder\": [radius, height]}");
    Shape s;
    int kinds = 0;
    for (const auto& [k, v] : j.members()) {
        const std::string at = path + "." + k;
        if (k == "wall") { s.wall = float(number(v, at, 1e-5, 10)); continue; }
        ++kinds;
        if (k == "box") { const auto n = numbers(v, at, 3, .001, 100); s.kind = Shape::Kind::Box; for (size_t i = 0; i < 3; ++i) s.size[i] = float(n[i]); }
        else if (k == "sphere") { s.kind = Shape::Kind::Sphere; s.radius = float(number(v, at, .001, 50)); }
        else if (k == "capsule" || k == "cylinder") { const auto n = numbers(v, at, 2, .001, 100); s.kind = k == "capsule" ? Shape::Kind::Capsule : Shape::Kind::Cylinder; s.radius = float(n[0]); s.height = float(n[1]); }
        else fail(at, "unknown key");
    }
    if (kinds != 1) fail(path, "expected exactly one of box, sphere, capsule, cylinder");
    return s;
}

std::vector<Sound> contactFromJson(const Json& j, const std::string& path, int rate) {
    if (!j.isObject()) fail(path, "expected an object");
    for (const auto& [k, v] : j.members()) {
        static const char* const known[]{"material", "shape", "against", "againstShape", "speed", "at", "variations", "held", "seconds", "seed", "motion", "force"};
        if (std::none_of(std::begin(known), std::end(known), [&](const char* n) { return k == n; })) fail(path + "." + k, "unknown key");
    }
    const Body a = Body::make(materialFromJson(j["material"], path + ".material"), shapeFromJson(j["shape"], path + ".shape"));
    const Material other = j.has("against") ? materialFromJson(j["against"], path + ".against") : *findMaterial("concrete");
    const Body b = j.has("againstShape") ? Body::make(other, shapeFromJson(j["againstShape"], path + ".againstShape")) : Body::ground(other);
    float slow = 2, fast = 2;
    if (const Json& v = j["speed"]; v.isArray()) { const auto n = numbers(v, path + ".speed", 2, .01, 200); slow = float(n[0]); fast = float(n[1]); }
    else if (!v.isNull()) slow = fast = float(number(v, path + ".speed", .01, 200));
    const int variations = j.has("variations") ? int(number(j["variations"], path + ".variations", 1, 8)) : slow == fast ? 1 : 3;
    Touch t;
    t.held = j.has("held") ? float(number(j["held"], path + ".held", 0, 1)) : 0;
    t.seed = j.has("seed") ? uint32_t(number(j["seed"], path + ".seed", 0, 4294967295.0)) : 1;
    const float seconds = j.has("seconds") ? float(number(j["seconds"], path + ".seconds", .05, 10)) : 2;
    const Vec e = a.shape().extents();
    const std::string motion = j.has("motion") ? j["motion"].str("") : "impact";
    if (motion != "impact" && motion != "scrape" && motion != "roll") fail(path + ".motion", "expected impact, scrape or roll");
    const float force = j.has("force") ? float(number(j["force"], path + ".force", .01, 1e6)) : a.mass() * 9.81f;
    std::vector<Sound> out;
    uint32_t h = t.seed * 2654435761u + 77;
    const auto random = [&] { h ^= h << 13; h ^= h >> 17; h ^= h << 5; return float(h >> 8) / 16777216.f - .5f; };
    for (int i = 0; i < variations; ++i) {
        t.speed = slow * std::pow(fast / slow, variations > 1 ? float(i) / float(variations - 1) : 0.f);
        if (j.has("at")) { const auto n = numbers(j["at"], path + ".at", 3, -1, 1); t.point = {float(n[0]) * e[0] / 2, float(n[1]) * e[1] / 2, float(n[2]) * e[2] / 2}; t.normal = unit({-t.point[0], -t.point[1], -t.point[2]}); }
        else { t.point = {random() * e[0], -e[1] / 2, random() * e[2]}; t.normal = {0, 1, 0}; }   // falls on its lower side, a little elsewhere every time
        t.seed = h;
        if (motion == "impact") { out.push_back(impact(a, b, t, rate, seconds)); continue; }
        out.push_back(rubbing(a, b, t, force, motion == "roll", seconds, rate));
    }
    return out;
}

} // namespace nemi::audio::contact
