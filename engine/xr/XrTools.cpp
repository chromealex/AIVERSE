// The host side of engine/fledge/xr_tools.fdg and of the tools in engine/fledge/ar_record.fdg.
#include "engine/xr/XrTools.h"

#include "engine/platform/EnhancedInputConfig.h"
#include "engine/platform/EnhancedInputPresets.h"
#include "engine/xr/ArRows.h"

#include <initializer_list>
#include <map>
#include <stdexcept>

namespace nemi::xr {
namespace {

using rows::fc::given;
using rows::fc::ThreadMemory;

Json answer(const fl_str& from, const std::string& recording) {
    const std::string said = rows::fc::text(from);
    if (said == "?") Json::parse(recording);  // no JSON: the parser of the engine throws and says at which line
    if (said == "!") throw std::runtime_error("direction must be a non-zero vector");
    if (said.size() < 2) throw std::runtime_error("not a Nemi AR recording (format aiverse-ar-recording v1) or no frames");
    return Json::parse(said);
}

Json values(const char* component, std::initializer_list<double> numbers, const std::vector<std::string>& words = {}) {
    const ThreadMemory memory;
    rows::fc::GivenTexts texts(words);
    return Json::parse(rows::fc::text(nemi_fdg_xr_values(given(component), {const_cast<double*>(numbers.begin()), int64_t(numbers.size())}, texts)));
}

} // namespace

Json arRecordingInfo(const std::string& text) {
    const ThreadMemory memory;
    return answer(nemi_fdg_ar_film_info(given(text)), text);
}

Json arRecordingHit(const std::string& text, double time, XrVec3 o, XrVec3 d) {
    const ThreadMemory memory;
    return answer(nemi_fdg_ar_film_meet(given(text), time, o.x, o.y, o.z, d.x, d.y, d.z), text);
}

Json xrReferenceBindings() { return platform::enhanced_config::writeAsset(platform::enhanced_presets::xrReference()); }

const std::vector<XrInspectorField>& xrInspectorFields(const std::string& component) {
    struct Table {
        std::string text;  // the words of `fields`, each with a zero at its end
        std::vector<XrInspectorField> fields;
    };
    static const std::map<std::string, Table> tables = [] {
        std::map<std::string, Table> all;
        for (const char* name : {"XrRig", "XrGrabbable", "XrHeld", "XrTeleporter", "XrWorldPanel", "ArAttached"}) {
            const ThreadMemory memory;
            Table& t = all[name];
            t.text = rows::fc::text(nemi_fdg_xr_fields(given(name)));
            std::vector<const char*> words{t.text.c_str()};
            for (char& c : t.text)
                if (c == '|') {
                    c = 0;
                    words.push_back(&c + 1);
                }
            for (std::size_t i = 0; i + 2 < words.size(); i += 3) t.fields.push_back({words[i], words[i + 1], words[i + 2]});
        }
        return all;
    }();
    static const std::vector<XrInspectorField> none;
    const auto it = tables.find(component);
    return it == tables.end() ? none : it->second.fields;
}

Json xrInspect(const ArAttached& a) {
    // Anchor IDs are opaque uint64 values. Preserve every bit across WebView JSON.
    return values("ArAttached", {a.offset.x, a.offset.y, a.offset.z, a.yawOffsetTurns}, {std::to_string(a.anchor)});
}
Json xrInspect(const XrRig& r) {
    const char* turn = r.turnMode == XrTurnMode::Snap ? "snap" : r.turnMode == XrTurnMode::Smooth ? "smooth" : "off";
    return values("XrRig", {r.moveSpeed.toDouble(), r.snapTurn.toDouble(), r.smoothTurnSpeed.toDouble(), double(r.localUser)}, {turn});
}
Json xrInspect(const XrGrabbable& g) {
    return values("XrGrabbable", {g.nearDistance.toDouble(), double(g.allowRemote), g.remoteDistance.toDouble(), double(g.twoHanded),
                                  g.maxHoldDistance.toDouble(), g.maxThrowSpeed.toDouble(), g.maxThrowSpin.toDouble()});
}
Json xrInspect(const XrHeld& h) {
    const char* by = h.hands == 3 ? "both hands" : h.hands == 1 ? "left hand" : h.hands == 2 ? "right hand" : "none";
    return values("XrHeld", {h.targetPosition.x.toDouble(), h.targetPosition.y.toDouble(), h.targetPosition.z.toDouble()}, {by});
}
Json xrInspect(const XrTeleporter& t) {
    return values("XrTeleporter", {t.maxDistance.toDouble(), t.cooldownSeconds.toDouble(), t.cooldownLeft.toDouble()});
}
Json xrInspect(const XrWorldPanel& p) {
    return values("XrWorldPanel", {p.width.toDouble(), p.height.toDouble(), p.pitch.toDouble(), double(p.pixelWidth), double(p.pixelHeight),
                                   p.density.toDouble(), double(p.ray), double(p.poke)}, {p.document});
}

} // namespace nemi::xr
