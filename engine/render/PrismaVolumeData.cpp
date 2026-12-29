#include "PrismaVolumeData.h"
#include "engine/fledge/Call.h"
#include <stdexcept>
#include <string>
#include <utility>

namespace nemi::render {
using namespace fledge::detail;

namespace {

vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
float3 back(vec3 v) { return {v.x, v.y, v.z}; }

enum Flag { kOn = 1, kSaysOn = 2, kSaysHdr = 4, kEffectsOn = 8 };       // of PostZone
enum Said { kEnabled = 1, kLeast = 2, kText = 4, kGraph = 8, kSaid = 16 }; // of PostUse

PostZone flat(const PrismaVolume& v) {
    PostZone z{};
    z.at = flat(v.center), z.half = flat(v.halfExtents);
    z.radius = v.radius, z.fade = v.blendDistance, z.weight = v.weight;
    z.priority = v.priority, z.layers = int(v.layerMask), z.shape = int(v.shape), z.hdr = int(v.profile.hdr);
    z.flags = (v.enabled ? kOn : 0) | (v.overrideEnabled ? kSaysOn : 0) | (v.overrideHdr ? kSaysHdr : 0) | (v.profile.enabled ? kEffectsOn : 0);
    return z;
}

// All effects of a call one after another.
struct Uses {
    std::vector<const PrismaEffect*> from;
    std::vector<PostUse> list;
    std::vector<float> values;
    std::vector<uint8_t> marks; // of the numbers: whether an author wrote them
    void add(const PrismaEffect& e, const PrismaVolumeEffectMask* m) {
        PostUse u{};
        u.kind = int(e.type), u.least = int(e.minQuality), u.on = e.enabled;
        u.values = int(values.size()), u.count = int(e.values.size()), u.text = u.graph = int(from.size());
        if (m) u.said = kSaid | (m->enabled ? kEnabled : 0) | (m->minQuality ? kLeast : 0) | (m->text ? kText : 0) | (m->graph ? kGraph : 0);
        values.insert(values.end(), e.values.begin(), e.values.end());
        if (m) marks.insert(marks.end(), m->numeric.begin(), m->numeric.begin() + long(std::min(m->numeric.size(), e.values.size())));
        marks.resize(values.size(), 0);
        list.push_back(u);
        from.push_back(&e);
    }
};

[[noreturn]] void refuse() { throw std::runtime_error(nemi_fdg_error()); }

std::vector<PrismaVolumeEffectMask> authoredEffects(const Json& profile) {
    std::vector<PrismaVolumeEffectMask> out;
    const std::string document = profile.dump(-1);
    const ThreadMemory memory;
    fl_arr_int list{};
    if (nemi_fdg_post_said(given(document), &list)) refuse();
    for (const int32_t *at = list.ptr, *end = at + list.len; at < end; at += 3 + at[2]) {
        const int said = at[1];
        out.push_back({PrismaType(at[0]), std::vector<uint8_t>(at + 3, at + 3 + at[2]), (said & kEnabled) != 0, (said & kLeast) != 0, (said & kText) != 0, (said & kGraph) != 0});
    }
    return out;
}

} // namespace

float PrismaVolumeStack::influence(const PrismaVolume& v, float3 camera, uint32_t cameraMask) {
    return nemi_fdg_post_influence(flat(v), flat(camera), int(cameraMask));
}

PrismaSettings PrismaVolumeStack::resolve(const PrismaSettings& base, float3 camera, uint32_t cameraMask) const {
    Uses uses;
    std::vector<PostZone> zones;
    for (const auto& e : base.effects) uses.add(e, nullptr);
    for (const auto& v : volumes) {
        PostZone z = flat(v);
        z.first = int(uses.list.size()), z.count = int(v.profile.effects.size());
        for (const auto& e : v.profile.effects) {
            const auto m = std::find_if(v.effectMasks.begin(), v.effectMasks.end(), [&](const auto& x) { return x.type == e.type; });
            uses.add(e, m == v.effectMasks.end() ? nullptr : &*m);
        }
        zones.push_back(z);
    }
    PrismaSettings out;
    out.compositor = base.compositor;
    int32_t head[2] = {base.enabled, int(base.hdr)};
    std::vector<float> values(uses.list.size() * 64); // MOST of post_effects.fdg
    const ThreadMemory memory;
    const fl_arr_PostUse list = nemi_fdg_post_mix(items(std::span(zones)), flat(camera), int(cameraMask), items(std::span(uses.list)), int(base.effects.size()),
                                                  items(std::span(uses.values)), items(std::span(uses.marks)), {head, 2}, items(std::span(values)));
    out.enabled = head[0] != 0, out.hdr = HdrMode(head[1]);
    out.effects.reserve(size_t(list.len));
    for (const PostUse& u : std::span(list.ptr, size_t(list.len))) {
        PrismaEffect& e = out.effects.emplace_back();
        e.type = PrismaType(u.kind), e.enabled = u.on != 0, e.minQuality = PrismaQuality(u.least);
        e.values.assign(values.begin() + u.values, values.begin() + u.values + u.count);
        if (u.text >= 0) e.text = uses.from[size_t(u.text)]->text;
        else if (e.type == PrismaType::RayTracedReflections) e.text = "hybrid";
        if (u.graph >= 0) e.shaderGraph = uses.from[size_t(u.graph)]->shaderGraph;
    }
    return out;
}

Json makePrismaVolumeJson(const std::string& id, PrismaVolumeShape shape, float3 center) {
    const ThreadMemory memory;
    fl_str out{};
    if (nemi_fdg_post_new_zone(given(id), int(shape), flat(center), &out)) throw std::invalid_argument(nemi_fdg_error());
    return Json::parse(text(out));
}

PrismaVolumeStack parsePrismaVolumes(const Json& game, const Json& map, std::vector<std::string>* issues) {
    PrismaVolumeStack stack;
    const auto say = [&](const std::string& s) { if (issues) issues->push_back(s); };
    const auto parseBlock = [&](const Json& block, bool mapScope) {
        if (block.isNull()) return;
        if (!block.isObject()) return say("prismaVolumes: expected {volumes:[...]} object");
        if (mapScope && block.getBool("replace", false)) stack.volumes.clear();
        const Json& list = block["volumes"];
        if (list.isNull()) return;
        if (!list.isArray()) return say("prismaVolumes.volumes must be an array");
        std::vector<PostZone> zones(list.size());
        std::vector<int32_t> again(list.size());
        std::vector<std::string> names;
        {
            const std::string document = block.dump(-1);
            const ThreadMemory memory;
            fl_arr_str found{};
            if (nemi_fdg_post_zones(given(document), given(mapScope ? "map:" : "game:"), items(std::span(zones)), items(std::span(again)), &found)) refuse();
            names = texts(found);
        }
        for (size_t i = 0; i < list.size(); ++i) {
            const std::string where = "prismaVolumes[" + std::to_string(i) + "]: ";
            if (!names[2 * i + 1].empty()) {
                say(where + names[2 * i + 1]);
                continue;
            }
            const PostZone& z = zones[i];
            const Json& profile = list[i]["profile"];
            PrismaVolume v;
            v.id = names[2 * i];
            v.overrideEnabled = z.flags & kSaysOn, v.overrideHdr = z.flags & kSaysHdr, v.enabled = z.flags & kOn;
            v.shape = PrismaVolumeShape(z.shape), v.center = back(z.at), v.halfExtents = back(z.half);
            v.radius = z.radius, v.blendDistance = z.fade, v.weight = z.weight, v.priority = z.priority, v.layerMask = uint32_t(z.layers);
            v.profile = parsePrisma(profile, Json(), issues);
            v.effectMasks = authoredEffects(profile);
            if (again[i]) {
                say(where + "duplicate id in same scope: " + v.id);
                continue;
            }
            const auto it = std::find_if(stack.volumes.begin(), stack.volumes.end(), [&](const PrismaVolume& x) { return x.id == v.id; });
            if (it != stack.volumes.end()) *it = std::move(v);
            else stack.volumes.push_back(std::move(v));
        }
    };
    parseBlock(game, false);
    parseBlock(map, true);
    return stack;
}

} // namespace nemi::render
