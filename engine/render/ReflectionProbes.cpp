// Calls engine/fledge/mirror_rooms.fdg.
#include "ReflectionProbes.h"
#include "engine/fledge/Call.h"
#include <bit>
#include <cmath>
#include <stdexcept>

namespace nemi::render::reflection_probe {
using namespace fledge::detail;
namespace {

vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
MirrorRoom flat(const ReflectionProbe& p) {
    return {flat(p.position), flat(p.boxMin), flat(p.boxMax), p.blendDistance, p.intensity, p.resolution, p.enabled};
}

std::vector<MirrorRoom> flat(const std::vector<ReflectionProbe>& probes) {
    std::vector<MirrorRoom> out;
    out.reserve(probes.size());
    for (const ReflectionProbe& p : probes) out.push_back(flat(p));
    return out;
}

fl_arr_int numbers(const std::vector<int>& list) { return items(std::span(list)); }

} // namespace

float volume(const ReflectionProbe& p) { return nemi_fdg_mirror_volume(flat(p)); }
bool contains(const ReflectionProbe& p, float3 x) { return nemi_fdg_mirror_inside(flat(p), flat(x)); }
float weight(const ReflectionProbe& p, float3 x) { return nemi_fdg_mirror_share(flat(p), flat(x)); }

float3 boxProject(const ReflectionProbe& p, float3 x, float3 R, float rough) {
    const vec3 d = nemi_fdg_mirror_look(flat(p), flat(x), flat(R), rough);
    return {d.x, d.y, d.z};
}

Blend blendAt(const std::vector<ReflectionProbe>& probes, const std::vector<int>& active, float3 x) {
    const SmallMemory memory;
    std::vector<MirrorRoom> rooms = flat(probes);
    RoomShare shares[kMaxActive]{};
    Blend b;
    b.count = nemi_fdg_mirror_shares({rooms.data(), int64_t(rooms.size())}, numbers(active), flat(x), {shares, kMaxActive});
    for (int i = 0; i < b.count; ++i) {
        b.index[size_t(i)] = shares[i].room;
        b.weight[size_t(i)] = shares[i].share;
        b.total += shares[i].share;
    }
    return b;
}

std::vector<int> selectActive(const std::vector<ReflectionProbe>& probes, const std::vector<uint8_t>& baked, float3 camera,
                              const std::function<bool(const ReflectionProbe&)>& visible) {
    std::vector<MirrorRoom> rooms = flat(probes);
    std::vector<uint8_t> seen(probes.size());
    for (size_t i = 0; i < probes.size(); ++i)
        seen[i] = probes[i].enabled && i < baked.size() && baked[i] && (!visible || visible(probes[i]));
    const SmallMemory memory;
    std::vector<int> out(kMaxActive);
    out.resize(size_t(nemi_fdg_mirror_choose({rooms.data(), int64_t(rooms.size())}, items(std::span(seen)), flat(camera), numbers(out))));
    return out;
}

void packUniforms(const std::vector<ReflectionProbe>& probes, const std::vector<int>& active, const std::vector<int>& tiles, int atlasProbes,
                  float out[kUniformVec4 * 4]) {
    const SmallMemory memory;
    std::vector<MirrorRoom> rooms = flat(probes);
    nemi_fdg_mirror_write({rooms.data(), int64_t(rooms.size())}, numbers(active), numbers(tiles), atlasProbes, {out, kUniformVec4 * 4});
}

std::string validate(const ReflectionProbe& p) {
    const SmallMemory memory;
    return text(nemi_fdg_mirror_wrong(flat(p)));
}

std::vector<ReflectionProbe> parse(const Json& j) {
    std::vector<ReflectionProbe> out;
    if (j.isNull()) return out;
    if (!j.isArray()) throw std::runtime_error("reflectionProbes: expected an array");
    if (j.size() > size_t(kMaxProbes))
        throw std::runtime_error("reflectionProbes: at most " + std::to_string(kMaxProbes) + " probes");
    const auto vec3 = [](const Json& v, const std::string& key) {
        if (!v.isArray() || v.size() != 3) throw std::runtime_error("reflectionProbes." + key + ": expected [x,y,z]");
        for (size_t k = 0; k < 3; ++k)
            if (!v[k].isNumber()) throw std::runtime_error("reflectionProbes." + key + ": expected numbers");
        return float3{float(v[0].toDouble()), float(v[1].toDouble()), float(v[2].toDouble())};
    };
    const auto number = [](const Json& o, const char* key, double def) {
        if (!o.has(key)) return def;
        if (!o[key].isNumber()) throw std::runtime_error(std::string("reflectionProbes.") + key + ": expected a number");
        return o[key].toDouble(def);
    };
    for (size_t i = 0; i < j.size(); ++i) {
        const Json& o = j[i];
        const std::string at = "reflectionProbes[" + std::to_string(i) + "]";
        if (!o.isObject()) throw std::runtime_error(at + ": expected an object");
        static const char* known[] = {"id", "position", "boxMin", "boxMax", "blendDistance", "resolution", "intensity", "enabled"};
        for (const auto& [k, v] : o.members())
            if (std::none_of(std::begin(known), std::end(known), [&](const char* n) { return k == n; }))
                throw std::runtime_error("reflectionProbes: unknown key '" + k + "'");
        if (!o.has("boxMin") || !o.has("boxMax")) throw std::runtime_error(at + ": boxMin and boxMax are required");
        ReflectionProbe p;
        p.id = o.getStr("id", "probe" + std::to_string(i));
        p.boxMin = vec3(o["boxMin"], "boxMin");
        p.boxMax = vec3(o["boxMax"], "boxMax");
        p.position = o.has("position") ? vec3(o["position"], "position") : (p.boxMin + p.boxMax) * 0.5f;
        p.blendDistance = float(number(o, "blendDistance", p.blendDistance));
        const double res = number(o, "resolution", p.resolution);
        if (res != std::floor(res)) throw std::runtime_error(at + ".resolution: expected an integer");
        p.resolution = int(std::clamp(res, -1.0, 1e6));
        p.intensity = float(number(o, "intensity", p.intensity));
        if (o.has("enabled") && o["enabled"].type() != Json::Type::Bool)
            throw std::runtime_error(at + ".enabled: expected true/false");
        p.enabled = o.getBool("enabled", true);
        if (auto issue = validate(p); !issue.empty()) throw std::runtime_error(at + " '" + p.id + "': " + issue);
        for (const auto& q : out)
            if (q.id == p.id) throw std::runtime_error(at + ": duplicate id '" + p.id + "'");
        out.push_back(p);
    }
    return out;
}

Json toJson(const std::vector<ReflectionProbe>& probes) {
    Json a = Json::array();
    auto vec = [](float3 v) {
        Json r = Json::array();
        r.push(Json::number(double(v.x), 4)); r.push(Json::number(double(v.y), 4)); r.push(Json::number(double(v.z), 4));
        return r;
    };
    for (const auto& p : probes) {
        Json o = Json::object();
        o.set("id", Json::string(p.id));
        o.set("position", vec(p.position));
        o.set("boxMin", vec(p.boxMin));
        o.set("boxMax", vec(p.boxMax));
        o.set("blendDistance", Json::number(double(p.blendDistance), 4));
        o.set("resolution", Json::number(int64_t(p.resolution)));
        o.set("intensity", Json::number(double(p.intensity), 4));
        o.set("enabled", Json::fromBool(p.enabled));
        a.push(std::move(o));
    }
    return a;
}

} // namespace nemi::render::reflection_probe
