// The C++ side of engine/fledge/splash_file.fdg and splash_play.fdg.
#include "engine/splash/SplashData.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <cstddef>
#include <stdexcept>

namespace nemi::splash {
using namespace fledge::detail;

namespace {

template <class T> Items all(const std::vector<T>& list) { return items(std::span(list)); }
Items letters(const std::string& text) { return items(std::span(reinterpret_cast<const uint8_t*>(text.data()), text.size())); }

SplashLayer row(const Layer& l) {
    const Effects& e = l.fx;
    return {int32_t(l.images.size()), int32_t(l.keys.size()), l.frameW, l.frameH, l.frameCount, int32_t(l.fit), !l.sheet.empty(), l.loopFrames,
            l.isEngineMark(), l.fps, l.scale, l.anchorX, l.anchorY, l.start, l.duration,
            e.fadeIn, e.fadeOut, e.pulseAmount, e.pulsePeriod, e.rotateSpeed, e.slideFromX, e.slideFromY, e.slideTime, e.zoomFrom, e.zoomTime};
}

SplashKey row(const Keyframe& k) {
    int32_t has = 0;
    for (int p = 0; p < kPropCount; ++p) has |= int32_t(k.has[p]) << p;
    return {k.t, k.value[0], k.value[1], k.value[2], k.value[3], k.value[4], has, int32_t(k.ease)};
}

// Stays on the thread, so that a frame needs no new memory.
struct Rows {
    std::vector<SplashLayer> layers;
    std::vector<SplashKey> keys;
};
const Rows& rowsOf(const Spec& s) {
    static thread_local Rows rows;
    rows.layers.clear();
    rows.keys.clear();
    for (const Layer& l : s.layers) {
        rows.layers.push_back(row(l));
        for (const Keyframe& k : l.keys) rows.keys.push_back(row(k));
    }
    return rows;
}

float least(const Spec& s, float seconds, float most) {
    static thread_local std::vector<float> spans;
    spans.clear();
    for (const Layer& l : s.layers) spans.insert(spans.end(), {l.start, l.duration});
    const SmallMemory memory;
    return nemi_fdg_splash_least(all(spans), seconds, most);
}

int32_t kindOf(const Json& j) { // of game_data.fdg
    switch (j.type()) {
    case Json::Type::Null: return 0;
    case Json::Type::Bool: return 1;
    case Json::Type::Number: return 2;
    case Json::Type::String: return 3;
    case Json::Type::Array: return 4;
    default: return 5;
    }
}

} // namespace

uint32_t Color::rgba8() const { return uint32_t(nemi_fdg_splash_packed(r, g, b, a)); }

bool parseColor(const std::string& s, Color& out) {
    float v[4];
    const SmallMemory memory;
    if (!nemi_fdg_splash_colour(letters(s), items(std::span(v)))) return false;
    out = {v[0], v[1], v[2], v[3]};
    return true;
}

bool parseColor(const Json& j, Color& out) {
    JsonRows doc;
    doc.add(j);
    float v[4];
    const ThreadMemory memory;
    if (!nemi_fdg_splash_colour_of(letters(doc.texts), all(doc.rows), items(std::span(v)))) return false;
    out = {v[0], v[1], v[2], v[3]};
    return true;
}

std::string colorHex(const Color& c, bool withAlpha) {
    const SmallMemory memory;
    return text(nemi_fdg_splash_hex(c.r, c.g, c.b, c.a, withAlpha));
}

int Layer::frames() const { return std::max(1, sheet.empty() ? int(images.size()) : frameCount); }

float Spec::sequenceLength() const { return least(*this, -1, 0); }
float Spec::minimumTime() const { return least(*this, minSeconds, maxSeconds); }

std::vector<std::string> Spec::images() const {
    std::vector<std::string> v;
    for (auto& l : layers) {
        for (auto& i : l.images) v.push_back(i);
        if (!l.sheet.empty()) v.push_back(l.sheet);
    }
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
    return v;
}

Spec parseSpec(const Json& j, std::vector<std::string>* warnings) {
    Spec s;
    if (j.isNull()) return s;
    JsonRows doc;
    doc.add(j);
    std::vector<SplashLayer> layers(doc.rows.size());
    std::vector<SplashKey> keys(doc.rows.size());
    int32_t counts[3]{};
    auto& [enabled, back, layers_, least, most, loop, skip, waits, fade, bar] = s;
    SplashScreen n{back.r, back.g, back.b, back.a, bar.color.r, bar.color.g, bar.color.b, bar.color.a, bar.track.r, bar.track.g, bar.track.b, bar.track.a,
                   least, most, fade, bar.width, bar.height, bar.offset, loop, skip, waits, bar.show};
    const ThreadMemory memory;
    const fl_arr_str texts = nemi_fdg_splash_read(letters(doc.texts), all(doc.rows), items(std::span(&n, 1)), all(layers), all(keys), items(std::span(counts)));
    if (!texts.len) throw std::runtime_error("splash: out of memory");
    if (const std::string wrong = text(texts.ptr[0]); !wrong.empty()) throw std::runtime_error(wrong);
    enabled = true;
    back = {n.back_r, n.back_g, n.back_b, n.back_a};
    least = n.least, most = n.most, fade = n.fade;
    loop = n.loops != 0, skip = n.may_skip != 0, waits = n.waits != 0;
    bar = {n.has_bar != 0, {n.r, n.g, n.b, n.a}, {n.track_r, n.track_g, n.track_b, n.track_a}, text(texts.ptr[1]), n.wide, n.high, n.edge};
    const fl_str* next = texts.ptr + 2;
    for (int i = 0; i < counts[2]; ++i, ++next)
        if (warnings) warnings->push_back(text(*next));
    const SplashKey* key = keys.data();
    for (int i = 0; i < counts[0]; ++i) {
        const SplashLayer& from = layers[size_t(i)];
        Layer& l = layers_.emplace_back();
        for (int k = 0; k < from.images; ++k) l.images.push_back(text(*next++));
        if (from.is_sheet) l.sheet = text(*next++);
        l.frameW = from.frame_wide, l.frameH = from.frame_high, l.frameCount = from.count;
        l.fps = from.fps, l.loopFrames = from.loops != 0, l.fit = Fit(from.fit), l.scale = from.scale;
        l.anchorX = from.anchor_x, l.anchorY = from.anchor_y, l.start = from.start, l.duration = from.duration;
        l.fx = {from.fade_in, from.fade_out, from.pulse, from.period, from.spin, from.from_x, from.from_y, from.slide, from.zoom, from.zoom_time};
        for (int k = 0; k < from.keys; ++k, ++key) {
            Keyframe& to = l.keys.emplace_back(Keyframe{key->t, {key->opacity, key->scale, key->x, key->y, key->turn}, {}, Ease(key->ease)});
            for (int p = 0; p < kPropCount; ++p) to.has[p] = (key->has >> p & 1) != 0;
        }
    }
    return s;
}

void layerState(const Layer& l, float local, float out[kPropCount]) {
    static_assert(sizeof(SplashState) == kPropCount * sizeof(float));
    const SplashLayer layer = row(l);
    std::vector<SplashKey> keys;
    for (const Keyframe& k : l.keys) keys.push_back(row(k));
    const SmallMemory memory;
    nemi_fdg_splash_state(items(std::span(&layer, 1)), all(keys), local, fl_arr_SplashState{reinterpret_cast<SplashState*>(out), 1});
}

std::vector<DrawItem> evaluate(const Spec& s, const std::vector<ImageSize>& sizes, float t, float W, float H, float pixelScale) {
    static_assert(sizeof(DrawItem) == sizeof(SplashItem) && offsetof(DrawItem, uv) == offsetof(SplashItem, u0) && sizeof(ImageSize) == 2 * sizeof(int32_t));
    const Rows& rows = rowsOf(s);
    size_t room = 0;
    for (const SplashLayer& l : rows.layers) room += l.is_engine ? size_t(kEngineItems) : 1;
    std::vector<DrawItem> out(room);
    const SmallMemory memory;
    out.resize(size_t(nemi_fdg_splash_items(all(rows.layers), all(rows.keys), items(std::span(reinterpret_cast<const int32_t*>(sizes.data()), sizes.size() * 2)),
                                            t, W, H, pixelScale, items(std::span(out)))));
    return out;
}

float advanceTimeline(const Spec& s, float timeline, float dt, bool stillLoading) {
    const bool repeats = s.loop && stillLoading;
    return nemi_fdg_splash_later(timeline, dt, repeats ? s.sequenceLength() : 0, repeats);
}

bool progressRect(const Spec& s, float W, float H, float pixelScale, float& x, float& y, float& w, float& h) {
    const ProgressStyle& p = s.progress;
    if (!p.show) return false;
    float to[4];
    const SmallMemory memory;
    nemi_fdg_splash_bar(W, H, pixelScale, p.width, p.height, p.offset, p.position == "top" ? 1 : p.position == "center" ? 2 : 0, items(std::span(to)));
    x = to[0], y = to[1], w = to[2], h = to[3];
    return true;
}

bool readyToLeave(const Spec& s, float elapsed, bool loaded, bool skipped) { return loaded && (skipped || elapsed >= s.minimumTime()); }

Json defaultBlock() {
    static const Json block = [] {
        const ThreadMemory memory;
        return Json::parse(text(nemi_fdg_splash_usual()));
    }();
    return block;
}

Choice resolveBlock(const Json& splash) {
    const bool object = splash.isObject();
    const std::string word = object ? splash.getStr("base") : splash.str();
    const bool on = object ? splash.getBool("enabled", true) : splash.boolean();
    const ThreadMemory memory;
    const int which = nemi_fdg_splash_choice(kindOf(splash), letters(word), on);
    Choice c;
    if (which == 0) c.off = true;
    else if (which == 1) c.block = defaultBlock();
    else if (which > 3) throw std::runtime_error(text(nemi_fdg_splash_choice_fault(which, given(word))));
    else {
        c.block = splash;
        for (const char* key : {"enabled", "mapLoading", "base"}) c.block.erase(key);
        if (which == 3) c.block = Json::parse(text(nemi_fdg_splash_changed(given(c.block.dump(-1)))));
    }
    return c;
}

Choice resolveMapBlock(const Json& splash) {
    const Json* value = &splash;
    if (splash.isObject() && splash.has("mapLoading") && splash["mapLoading"].str() != "same") value = &splash["mapLoading"];
    return resolveBlock(*value);
}

Spec projectSpec(const Json& splash, std::vector<std::string>* warnings) {
    const Choice c = resolveBlock(splash);
    return c.off ? Spec{} : parseSpec(c.block, warnings);
}

} // namespace nemi::splash
