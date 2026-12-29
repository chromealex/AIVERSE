// What a map says about World Processes (engine/fledge/process_forms.fdg): random documents and changes give the digest that the C++
// before it gave.
#include "by_order.h"
#include "nemilib/world/WorldProcessesExtendedLinks.h"
#include <cstdio>
#include <string>
#include <vector>

using namespace nemi;
namespace wp = nemi::lib::worldprocess;

namespace {
uint64_t digest = 14695981039346656037ull;
uint32_t state = 11;
int accepted = 0;

int below(int n) {
    state = state * 1664525u + 1013904223u;
    return int((state >> 8) % uint32_t(n));
}
template <size_t n> const char* one(const char* const (&list)[n]) { return list[below(int(n))]; }
void add(std::string_view text) {
    for (const char c : text) digest = (digest ^ uint8_t(c)) * 1099511628211ull;
    digest = (digest ^ 255u) * 1099511628211ull;
}
void add(bool yes) {
    accepted += yes;
    add(std::string_view(yes ? "1" : "0"));
}

const char* const ids[] = {"EchoZone", "FractureMember", "AetherGasCell", "EchoPortal", "EchoEmitter", "EchoReceiver", "FractureBond", "AetherDuct", "AetherFlux", "MorphNode", "CrowdAgent", "ImprintCell", "CircuitNode", "GranularField", "EvolveRegion", "EvolveArea", "SocietyPerson", "MorphSpring", "MorphForce", "CrowdSlot", "CrowdPreference", "ImprintLink", "ImprintDeposit", "ImprintTracker", "CircuitWire", "CircuitGate", "CircuitSwitch", "CircuitDevice", "GranularSource", "EvolvePressure", "SocietyContact", "SocietyMessage", "SocietyNpcTrigger", "Nothing", ""};
const char* const numbers[] = {"0", "1", "-1", "3", "4", "5", "6", "49", "50", "127", "128", "129", "1000", "1001", "2000", "2001", "50000", "50001", "100000", "100001", "1000000", "1000001", "-1000000", "-1000001", "10000000", "-10000001", "100000000", "-100000001", "1000000000", "1000000001", "4294967295", "4294967296", "9223372036854775807", "9223372036854775808", "1.0", "1e3", "-0"};
const char* const words[] = {"", "one", "two", "three", "0000000000000000", "00000000000000Ff", "000000000000000g", "0000", "a\nb"};
const char* const extra[] = {"gravityImpulseMilli", "gravityRelative", "width", "height", "mass", "solid", "initialMass", "enabled", "x", "detached"};

Json any() {
    switch (below(5)) {
        case 0: return Json::fromBool(below(2) == 1);
        case 1: return Json::string(one(words));
        case 2: return below(9) ? Json() : Json::array();
        default: return Json::numberText(one(numbers));
    }
}
// Mostly of the kind that `like` has.
Json value(const Json& like) {
    if (!below(12)) return any();
    if (like.isNumber()) return below(3) ? Json::number(int64_t(below(60))) : Json::numberText(one(numbers));
    if (like.isString()) return like.str().size() == 16 ? Json::string(words[4 + below(3)]) : Json::string(words[below(4)]);
    return Json::fromBool(below(2) == 1);
}
Json grid() {
    Json out = granular::authoring::create(uint16_t(below(4)), uint16_t(1 + below(3)), 1 + below(20));
    for (const char* list : {"mass", "solid"})
        if (out.isObject() && out["mass"].size() && !below(3)) out.member(list).at(size_t(below(int(out["mass"].size())))) = below(4) ? Json::number(int64_t(below(3))) : any();
    if (out.isObject() && !below(4)) out.set(one(extra), any());
    return out;
}

template <class Defaults, class Validate, class Edit, class Value, class Supports> void form(std::string_view id, Defaults defaults, Validate validate, Edit edit, Value valid, Supports supports) {
    add(bool(supports(id)));
    const Json usual = defaults(id);
    add(std::string_view(usual.dump(-1)));
    Json doc = id == "GranularField" && below(2) ? grid() : usual;
    std::vector<std::string> names;
    if (doc.isObject())
        for (const auto& [name, item] : doc.members()) names.push_back(name);
    for (const auto& name : names) {
        if (below(2)) doc.set(name, value(doc[name]));
        if (!below(60)) doc.erase(name);
    }
    if (!below(5)) doc.set(one(extra), any());
    add(bool(validate(id, doc, nullptr)));
    for (int i = 0; i < 4; ++i) {
        const std::string key = names.empty() || !below(5) ? one(extra) : names[size_t(below(int(names.size())))];
        const Json next = value(doc[key]);
        add(bool(valid(id, key, next)));
        add(bool(edit(id, key, next, doc, nullptr)));
        add(std::string_view(doc.dump(-1)));
        add(bool(wp::linked::isReference(id, key)));
        add(std::string_view(wp::extendedLinks::referenceTarget(id, key)));
    }
}
} // namespace

int main() {
#define FORM(space) form(id, wp::space::defaults, wp::space::validate, wp::space::edit, wp::space::validValue, wp::space::supports)
    for (int i = 0; i < 1500; ++i)
        for (const std::string_view id : ids) {
            FORM(authoring);
            FORM(linked);
            FORM(extended);
            FORM(extendedLinks);
        }
    for (int i = 0; i < 3000; ++i) {
        Json doc = grid();
        add(granular::authoring::validate(doc));
        add(granular::authoring::resize(doc, uint16_t(below(5)), uint16_t(below(5))));
        add(granular::authoring::paint(doc, uint16_t(below(4)), uint16_t(below(4)), below(20) - 2, !below(3)));
        add(std::string_view(doc.dump(-1)));
    }
    const bool same = digest == BY_ORDER(0xb86bfcf3232dbf5bull, 0x7812863863840e41ull);
    std::printf("process forms: %s, %d accepted, digest %016llx\n", same ? "OK" : "DIFFERENT", accepted, static_cast<unsigned long long>(digest));
    return same ? 0 : 1;
}
