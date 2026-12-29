// What the pages of Studio may send (apps/editor/fledge/studio_forms.fdg): random requests give the digest that the C++ before it gave.
#include "apps/studio-native/StudioActorLightingDocument.h"
#include "apps/studio-native/StudioFacialRigDocument.h"
#include "apps/studio-native/StudioMacroMaterialPatch.h"
#include "apps/studio-native/StudioMaterialValidation.h"
#include <cstdio>
#include <cstdlib>
#include <string>

using namespace nemi;
using namespace nemi::studio;

namespace {
uint64_t digest = 14695981039346656037ull;
uint32_t state = 7;
int accepted = 0;

int below(int n) {
    state = state * 1664525u + 1013904223u;
    return int((state >> 8) % uint32_t(n));
}
template <size_t n> const char* one(const char* const (&list)[n]) { return list[below(int(n))]; }

void add(const std::string& text) {
    for (const char c : text) digest = (digest ^ uint8_t(c)) * 1099511628211ull;
    digest = (digest ^ 255u) * 1099511628211ull;
}
void add(bool yes) {
    accepted += yes;
    add(std::string(yes ? "1" : "0"));
}
template <class Make> void tried(Make make) {
    std::string text = "!";
    try {
        text = make().dump(-1);
        ++accepted;
    } catch (const std::exception&) {}
    add(text);
}

const char* const numbers[] = {"0", "1", "0.5", "2", "-1", "5", "30", "170", "0.01", "0.00001", "10000", "4", "1.001", "32", "32.5", "1000001", "1e400", "0.065", "100", "-90"};
const char* const words[] = {"", "none", "tint", "blend", "steady", "spot", "mixed", "vsm", "desert", "1,0.5,0", " 1 , 0.2,1", "1,2", "0.5,0.25", "1,,2", "1,2x", "inf,1", "normal", "granular", "matte", "18446744073709551615", "a\nb"};
const char* const keys[] = {"time", "storm", "dayLength", "sunVsmPageJobs", "x", "height", "radius", "rate", "angle", "yaw", "intensity", "pattern", "name", "type", "bake", "shadowMode", "nightOnly", "metallic", "emissiveStrength", "normalScale", "unlit", "sssColor", "alpha", "team", "preset", "color", "weather", "sunVsmMode", "remove", "", "x z"};
const char* const macro[] = {"mode", "tileMetres", "maxDetail", "density", "heightTexture", "grain.seed", "grain.cellMetres", "grain.maxDiameter", "grain.layoutVersion", "appearance.strength", "appearance.pattern", "transmission.ior", "coating.kind", "version", "grain.x"};

Json number() { return Json::numberText(one(numbers)); }
Json any() {
    switch (below(6)) {
        case 0: return Json::string(one(words));
        case 1: return Json::fromBool(below(2) == 1);
        case 2: return Json();
        case 3: {
            Json list = Json::array();
            for (int i = 0; i < 3; ++i) list.push(number());
            return list;
        }
        default: return number();
    }
}

Json rig() {
    static const char* const ops[] = {"aim", "copy", "twoBoneIK", "limit", "x"};
    Json out = Json::object(), morphs = Json::array(), units = Json::array();
    out.set("version", below(20) ? Json::number(int64_t(1)) : any());
    for (int i = below(4); i > 0; --i) {
        Json m = Json::object();
        for (const char* name : {"parameter", "node", "target"}) m.set(name, below(30) ? Json::string("n" + std::to_string(below(9))) : any());
        if (!below(3)) m.set("gain", number());
        if (!below(5)) m.set("blend", Json::string(below(4) ? "additive" : "x"));
        morphs.push(std::move(m));
    }
    for (int i = below(3); i > 0; --i) {
        Json u = Json::object();
        u.set("bone", Json::string("jaw"));
        u.set("op", Json::string(one(ops)));
        for (const char* name : {"target", "knee", "end", "pole", "source"})
            if (below(9)) u.set(name, Json::string("t"));
        if (!below(4)) u.set("weight", number());
        if (!below(4)) u.set("axis", any());
        units.push(std::move(u));
    }
    out.set("morphs", std::move(morphs));
    if (below(4)) out.set("rig", std::move(units));
    return out;
}
} // namespace

int main() {
    for (int i = 0; i < 20000; ++i) {
        const std::string key = one(keys), word = one(words);
        const double value = std::strtod(one(numbers), nullptr);
        add(validLightingScalar(key, value));
        add(validLightScalar(key, value));
        add(validLightText(key, word));
        add(validLightBoolean(key));
        add(validStudioMaterialNumber(key, value));
        add(validStudioMaterialText(key, word));
        add(validStudioMaterialBoolean(key));
        add(validStudioMaterialPreset(word));
        add(validStudioMaterialName(word));
        Json asked = Json::object();
        asked.set("key", Json::string(key));
        asked.set("value", any());
        tried([&] { return studioMapLightingPatch(asked); });
        add(validStudioLightProperty(key, asked["value"]));
    }
    for (int i = 0; i < 6000; ++i) {
        Json now;
        for (int step = 0; step < 3; ++step) {
            Json patch = Json::object();
            for (int j = below(3); j >= 0; --j) {
                const std::string key = one(macro);
                patch.set(key, key == "tileMetres" ? Json::string("0.125 , 2") : key == "mode" ? Json::string(below(2) ? "granular" : "normal") : below(3) ? number() : any());
            }
            tried([&] {
                now = mergeStudioMacroPatch(now, patch, [](const Json& guid) {
                    if (guid.str() != "matte") throw std::runtime_error("unknown texture");
                    return Json::string("content/textures/sand_h.png");
                });
                return now;
            });
        }
        std::string problem;
        add(validStudioFacialRigDraft(rig(), &problem));
        add(problem);
    }
    const bool same = digest == 0xba3ec70c92ed635eull;
    std::printf("studio forms: %s, %d accepted, digest %016llx\n", same ? "OK" : "DIFFERENT", accepted, static_cast<unsigned long long>(digest));
    return same ? 0 : 1;
}
