#include "PrismaData.h"
#include "PrismaCompositor.h"
#include "graph/ShaderGraph.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string_view>

namespace nemi::render {
using namespace fledge::detail;

namespace {

constexpr size_t kNumbers = 64; // MOST of post_effects.fdg

// The texts that Fledge gives stay as long as the program, as the catalog has pointers to them.
struct Catalog {
    std::vector<std::string> texts;
    std::vector<PrismaTypeDef> effects;
    std::array<const PrismaTypeDef*, size_t(PrismaType::Count)> of{};
    Catalog() {
        std::vector<int32_t> order;
        {
            const ThreadMemory memory;
            const fl_arr_int list = nemi_fdg_post_order();
            order.assign(list.ptr, list.ptr + list.len);
        }
        effects.reserve(order.size());
        std::vector<std::vector<std::string>> all;
        std::vector<std::array<int32_t, kNumbers>> numbers(order.size());
        std::vector<std::array<float, 5 * kNumbers>> ranges(order.size());
        size_t count = 0;
        for (size_t i = 0; i < order.size(); ++i) {
            const ThreadMemory memory;
            all.push_back(fledge::detail::texts(nemi_fdg_post_effect(order[i], items(std::span(numbers[i])), items(std::span(ranges[i])))));
            count += all.back().size();
        }
        texts.reserve(count);
        const auto kept = [&](std::string& s) { return texts.emplace_back(std::move(s)).c_str(); };
        for (size_t i = 0; i < order.size(); ++i) {
            auto& t = all[i];
            PrismaTypeDef d{PrismaType(order[i]), kept(t[0]), kept(t[1]), kept(t[2]), PrismaCostClass(numbers[i][0]), PrismaQuality(numbers[i][1]), {}};
            for (size_t k = 3; k < t.size(); k += 3) {
                const float* r = &ranges[i][5 * (k / 3 - 1)];
                const char* name = kept(t[k]);
                const char* help = kept(t[k + 1]);
                d.params.push_back({name, PrismaParamKind(numbers[i][k / 3 + 1]), {r[0], r[1], r[2]}, r[3], r[4], help, kept(t[k + 2])});
            }
            effects.push_back(std::move(d));
        }
        for (const auto& d : effects) of[size_t(d.type)] = &d;
    }
};
const Catalog& catalog() {
    static const Catalog c;
    return c;
}

int floatsOf(const PrismaParamDef& p) { return p.kind == PrismaParamKind::Color ? 3 : p.kind == PrismaParamKind::Text ? 0 : 1; }
int offsetOf(const PrismaTypeDef& t, std::string_view name) {
    int off = 0;
    for (const auto& p : t.params) {
        if (name == p.name) return off;
        off += floatsOf(p);
    }
    return -1;
}
[[noreturn]] void refuse() { throw std::runtime_error(nemi_fdg_error()); }
int nodes(const PrismaEffect& e) { return e.type == PrismaType::ShaderGraph ? int(e.shaderGraph["nodes"].size()) : 0; }
std::string written(const Json& j) { return j.isNull() ? std::string() : j.dump(-1); }

} // namespace

float prismaLensAutoScale(float distortion) { return nemi_fdg_post_lens_zoom(distortion); }
const std::vector<PrismaTypeDef>& prismaCatalog() { return catalog().effects; }
const PrismaTypeDef* prismaType(const std::string& id) {
    for (auto& t : prismaCatalog()) if (id == t.id) return &t;
    return nullptr;
}
const PrismaTypeDef& prismaType(PrismaType t) {
    const PrismaTypeDef* d = size_t(t) < catalog().of.size() ? catalog().of[size_t(t)] : nullptr;
    return d ? *d : prismaCatalog().front();
}
const char* prismaQualityName(PrismaQuality q) {
    constexpr const char* names[] = {"off", "low", "medium", "high"};
    return names[std::min(size_t(q), size_t(3))];
}
bool parsePrismaQuality(const std::string& s, PrismaQuality& out) {
    for (int i = 0; i < 4; ++i) if (s == prismaQualityName(PrismaQuality(i))) {
        out = PrismaQuality(i);
        return true;
    }
    return false;
}
const char* prismaCostName(PrismaCostClass c) { return c == PrismaCostClass::Cheap ? "cheap" : c == PrismaCostClass::Medium ? "medium" : "heavy"; }

float PrismaEffect::get(const char* name) const {
    const int o = offsetOf(prismaType(type), name);
    return o >= 0 && size_t(o) < values.size() ? values[size_t(o)] : 0.0f;
}
const float* PrismaEffect::color(const char* name) const {
    static const float kZero[3] = {0, 0, 0};
    const int o = offsetOf(prismaType(type), name);
    return o >= 0 && size_t(o) + 3 <= values.size() ? &values[size_t(o)] : kZero;
}

PrismaEffect defaultPrismaEffect(PrismaType t) {
    const PrismaTypeDef& d = prismaType(t);
    PrismaEffect e;
    if (t == PrismaType::ShaderGraph) e.shaderGraph = graph::makeDefault("postfx");
    e.type = t;
    e.minQuality = d.defaultMinQuality;
    for (auto& p : d.params) e.values.insert(e.values.end(), p.def, p.def + floatsOf(p));
    if (t == PrismaType::RayTracedReflections) e.text = "hybrid";
    return e;
}

void sanitizePrismaSettings(PrismaSettings& settings) {
    const SmallMemory memory;
    for (auto& e : settings.effects) {
        size_t count = 0;
        for (const auto& p : prismaType(e.type).params) count += size_t(floatsOf(p));
        e.values.resize(count, std::numeric_limits<float>::quiet_NaN()); // what is missing gets its usual value
        if (count) nemi_fdg_post_clean(int(e.type), items(std::span(e.values)));
    }
}

bool parseRtReflectionQuality(const std::string& name, int& level) {
    const SmallMemory memory;
    const int found = nemi_fdg_post_quality(given(name));
    if (found >= 0) level = found;
    return found >= 0;
}
const char* rtReflectionQualityName(int level) {
    constexpr const char* names[] = {"", "low", "medium", "high", "ultra"};
    return level >= 1 && level <= 4 ? names[level] : "";
}
void applyRtReflectionQuality(PrismaEffect& e, int level) {
    if (e.type != PrismaType::RayTracedReflections) return;
    const SmallMemory memory;
    const std::string mode = text(nemi_fdg_post_choose(items(std::span(e.values)), level));
    if (!mode.empty()) e.text = mode;
}

PrismaEffect parsePrismaEffect(const Json& j, bool strict, std::vector<std::string>* issues) {
    const auto problem = [&](const std::string& m) {
        if (strict) throw std::runtime_error(m);
        if (issues) issues->push_back(m);
    };
    if (!j.isObject()) { problem("postfx: an effect must be an object {\"type\": ...}"); return {}; }
    PrismaEffect e;
    std::string trouble;
    if (j.getStr("type") == "shaderGraph") {
        e.shaderGraph = j.has("graph") ? j["graph"] : graph::makeDefault("postfx");
        try { graph::compile(e.shaderGraph, "postfx"); }
        catch (const std::exception& ex) { trouble = ex.what(), e.shaderGraph = {}; }
        if (e.shaderGraph.isNull() && trouble.empty()) trouble = "postfx 'shaderGraph': no graph";
    }
    std::vector<std::string> said;
    {
        const std::string document = j.dump(-1);
        std::array<float, kNumbers> values;
        int32_t head[4] = {};
        const ThreadMemory memory;
        fl_arr_str list{};
        if (nemi_fdg_post_read(given(document), given(trouble), {head, 4}, items(std::span(values)), &list)) refuse();
        said = texts(list);
        e.type = PrismaType(head[0]), e.enabled = head[1] != 0, e.minQuality = PrismaQuality(head[2]);
        e.values.assign(values.begin(), values.begin() + head[3]);
        e.text = said[0];
    }
    for (size_t i = 1; i < said.size(); ++i) {
        if (said[i][0] == '!') problem(said[i].substr(1)); // WRONG of post_settings.fdg
        else if (issues) issues->push_back(said[i].substr(1));
    }
    return e;
}

Json prismaEffectJson(const PrismaEffect& e) {
    enum { kText, kNumber, kTrue, kFalse, kColour }; // of post_settings.fdg
    Json out = Json::object();
    std::array<int32_t, kNumbers> kinds;
    const ThreadMemory memory;
    const fl_arr_str rows = nemi_fdg_post_write(int(e.type), e.enabled, int(e.minQuality), items(std::span(e.values)), given(e.text), items(std::span(kinds)));
    const fl_str* at = rows.ptr;
    for (size_t i = 0; at != rows.ptr + rows.len; ++i) {
        Json& value = out.set(text(*at++), Json());
        const int kind = kinds[i];
        if (kind == kText) value = Json::string(text(*at++));
        else if (kind == kNumber) value = Json::numberText(text(*at++));
        else if (kind == kColour) for (int k = 0; k < 3; ++k) value.push(Json::numberText(text(*at++)));
        else value = Json::fromBool(kind == kTrue), ++at;
        if (i == 0 && e.type == PrismaType::ShaderGraph) out.set("graph", e.shaderGraph);
    }
    return out;
}

const PrismaEffect* PrismaSettings::find(PrismaType t) const {
    for (auto& e : effects) if (e.type == t) return &e;
    return nullptr;
}
std::vector<const PrismaEffect*> PrismaSettings::activeAt(PrismaQuality q) const {
    std::vector<const PrismaEffect*> out;
    if (!enabled || q == PrismaQuality::Off) return out;
    for (auto& e : effects) if (e.enabled && int(q) >= int(e.minQuality)) out.push_back(&e);
    return out;
}

PrismaSettings parsePrisma(const Json& game, const Json& map, std::vector<std::string>* issues) {
    constexpr size_t kHead = 6, kRow = 5; // of nemi_fdg_post_merge
    PrismaSettings s;
    std::vector<std::string> said;
    std::vector<int32_t> head(kHead + kRow * size_t(PrismaType::Count));
    std::vector<float> values(kNumbers * size_t(PrismaType::Count));
    {
        const std::string first = written(game), second = written(map);
        const ThreadMemory memory;
        fl_arr_str list{};
        if (nemi_fdg_post_merge(given(first), given(second), items(std::span(head)), items(std::span(values)), &list)) refuse();
        said = texts(list);
    }
    s.enabled = head[0] != 0, s.hdr = HdrMode(head[1]);
    auto next = said.begin();
    const auto say = [&](int32_t count, size_t from) {
        if (issues) for (auto i = next; i != next + count; ++i) issues->push_back(i->substr(from));
        next += count;
    };
    say(head[4], 0);
    const Json& compositor = (head[2] ? map : game)["compositor"];
    if (!compositor.isNull()) {
        try { s.compositor = PrismaCompositor::compile(compositor); }
        catch (const std::invalid_argument& ex) { if (issues) issues->push_back(ex.what()); }
    }
    const auto strangers = next;
    next += head[5];
    s.effects.reserve(size_t(head[3]));
    for (size_t i = 0; i < size_t(head[3]); ++i) {
        const int32_t* row = &head[kHead + kRow * i];
        if (PrismaType(row[0]) == PrismaType::ShaderGraph) {
            s.effects.push_back(parsePrismaEffect(Json::parse(*next++), false, issues));
            continue;
        }
        PrismaEffect& e = s.effects.emplace_back();
        e.type = PrismaType(row[0]), e.enabled = row[1] != 0, e.minQuality = PrismaQuality(row[2]);
        e.values.assign(&values[kNumbers * i], &values[kNumbers * i] + row[3]);
        e.text = std::move(*next++);
        say(row[4], 1); // the first letter: WRONG or CHANGED of post_settings.fdg
    }
    next = strangers;
    say(head[5], 0);
    return s;
}

const std::vector<PrismaPreset>& prismaPresets() {
    static const std::vector<std::string> kept = [] {
        const ThreadMemory memory;
        return texts(nemi_fdg_post_presets());
    }();
    static const std::vector<PrismaPreset> all = [] {
        std::vector<PrismaPreset> v;
        for (size_t i = 0; i < kept.size(); i += 4) v.push_back({kept[i].c_str(), kept[i + 1].c_str(), kept[i + 2].c_str(), kept[i + 3].c_str()});
        return v;
    }();
    return all;
}
const PrismaPreset* prismaPreset(const std::string& id) {
    for (auto& p : prismaPresets()) if (id == p.id) return &p;
    return nullptr;
}

const std::vector<PrismaDeviceProfile>& prismaProfiles() {
    static int32_t sizes[24];
    static float times[16];
    static const std::vector<std::string> kept = [] {
        const ThreadMemory memory;
        return texts(nemi_fdg_post_devices(items(std::span(sizes)), items(std::span(times))));
    }();
    static const std::vector<PrismaDeviceProfile> all = [] {
        std::vector<PrismaDeviceProfile> v;
        for (size_t i = 0; i < kept.size() / 2; ++i)
            v.push_back({kept[2 * i].c_str(), kept[2 * i + 1].c_str(), sizes[3 * i], sizes[3 * i + 1], times[2 * i], times[2 * i + 1], PrismaQuality(sizes[3 * i + 2])});
        return v;
    }();
    return all;
}

namespace {
const PostPlan& plan(PrismaQuality tier) {
    static const std::array<PostPlan, 4> all = [] {
        std::array<PostPlan, 4> p{};
        for (int i = 0; i < 4; ++i) p[size_t(i)] = nemi_fdg_post_plan(i);
        return p;
    }();
    return all[std::min(size_t(tier), size_t(3))];
}
} // namespace

BloomPlan bloomPlan(PrismaQuality t) { const auto p = plan(t); return {p.bloom_div, p.bloom_levels}; }
BlurPlan tiltBlurPlan(PrismaQuality t) { const auto p = plan(t); return {p.blur_div, p.blur_passes}; }
ShaftsPlan shaftsPlan(PrismaQuality t) { const auto p = plan(t); return {p.shafts_div, p.shafts_samples}; }
AoPlan aoPlan(PrismaQuality t) { const auto p = plan(t); return {p.corner_div, p.corner_directions, p.corner_steps}; }
SsrPlan ssrPlan(PrismaQuality t) { const auto p = plan(t); return {p.mirror_div, p.mirror_steps, p.mirror_refine}; }
FlarePlan flarePlan(PrismaQuality t) { const auto p = plan(t); return {p.flare_div, p.flare_blurs}; }
StreakPlan streakPlan(PrismaQuality t) { const auto p = plan(t); return {p.streak_div, p.streak_passes}; }
int smaaSearchSteps(PrismaQuality t) { return plan(t).edge_steps; }
float shaftsOffscreenFade(float clipX, float clipY, float clipW) { return nemi_fdg_post_shafts_fade(clipX, clipY, clipW); }
std::pair<int, int> prismaScaledRenderSize(int w, int h, float scale) {
    const PostSize s = nemi_fdg_post_scaled(w, h, scale);
    return {s.width, s.height};
}
RtReflectionPlan rtReflectionPlan(const PrismaEffect& e, int sceneWidth, int sceneHeight, PrismaQuality tier) {
    const SmallMemory memory;
    const PostRays r = nemi_fdg_post_rays(int(e.type), items(std::span(e.values)), e.text == "full", sceneWidth, sceneHeight, int(tier));
    return {r.width, r.height, r.mixed, r.samples, r.bounces, r.wanted_bounces, r.roughest, r.glass, r.layers};
}

PrismaWork prismaBaseWork() {
    const PostWork w = nemi_fdg_post_base();
    return {w.reads, w.passes};
}
PrismaWork prismaEffectWork(const PrismaEffect& e, PrismaQuality tier, bool ignoreMin) {
    const SmallMemory memory;
    const PostWork w = nemi_fdg_post_work(int(e.type), e.enabled, int(e.minQuality), items(std::span(e.values)), given(e.text), nodes(e), int(tier), ignoreMin);
    return {w.reads, w.passes};
}
float prismaMs(const PrismaWork& w, const PrismaDeviceProfile& p) { return nemi_fdg_post_ms({w.units, w.passes}, p.width, p.height, p.msPerMpixUnit, p.msPerPass); }

std::vector<std::string> prismaEffectWarnings(const PrismaEffect& e) {
    const ThreadMemory memory;
    const std::string w = text(nemi_fdg_post_warning(int(e.type), int(e.minQuality), items(std::span(e.values)), given(e.text), nodes(e)));
    return w.empty() ? std::vector<std::string>{} : std::vector<std::string>{w};
}

Json prismaCostReport(const PrismaSettings& s) {
    std::vector<int32_t> heads, passes;
    std::vector<float> values;
    std::vector<std::string> said;
    for (const auto& e : s.effects) {
        heads.insert(heads.end(), {int(e.type), int(e.enabled), int(e.minQuality), int(e.values.size())});
        values.insert(values.end(), e.values.begin(), e.values.end());
        said.push_back(e.text), said.push_back(written(e.shaderGraph));
    }
    if (s.compositor) for (const auto id : s.compositor->plan().order) {
        const auto op = s.compositor->commands()[id].op;
        passes.push_back(op == PrismaCompositorOp::Add ? 9 : op == PrismaCompositorOp::Bright ? 4 : 5);
        passes.push_back(int(s.compositor->divisor(s.compositor->graph().passes()[id].writes[0])));
    }
    GivenTexts list(said);
    const ThreadMemory memory;
    fl_str out{};
    if (nemi_fdg_post_report(s.enabled, int(s.hdr), items(std::span(heads)), items(std::span(values)), list, bool(s.compositor), items(std::span(passes)), &out)) refuse();
    return Json::parse(text(out));
}

} // namespace nemi::render
