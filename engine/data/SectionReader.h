// Checks the values of a section of a map or rules file and names the bad one: "heat.volumes[0]: size: expected [x, y, z] in metres".
#pragma once
#include "engine/core/FixedMath.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <initializer_list>
#include <stdexcept>
#include <string>

namespace aiverse {

struct SectionReader {
    std::string path;
    [[noreturn]] void fail(const std::string& what) const { throw std::runtime_error(path + ": " + what); }
    void keys(const Json& j, std::initializer_list<const char*> known) const {
        if (!j.isObject()) fail("expected an object");
        for (const auto& [k, unused] : j.members()) if (std::none_of(known.begin(), known.end(), [&](const char* x) { return k == x; })) fail("unknown key '" + k + "'");
    }
    double number(const Json& j, const char* key, double fallback, double low, double high) const {
        const Json& v = j[key];
        if (v.isNull()) return fallback;
        if (!v.isNumber() || !(v.toDouble() >= low && v.toDouble() <= high)) fail(std::string(key) + ": expected a number from " + std::to_string(int64_t(low)) + " to " + std::to_string(int64_t(high)));
        return v.toDouble();
    }
    std::array<double, 3> triple(const Json& j, const char* key, bool positive) const {
        const Json& v = j[key];
        if (!v.isArray() || v.size() != 3) fail(std::string(key) + ": expected [x, y, z] in metres");
        for (const Json& n : v.items()) if (!n.isNumber() || std::abs(n.toDouble()) > 100000 || (positive && !(n.toDouble() > 0))) fail(std::string(key) + (positive ? ": expected numbers above 0" : ": expected numbers"));
        return {v[0].toDouble(), v[1].toDouble(), v[2].toDouble()};
    }
    Vec3 point(const Json& j, const char* key, bool positive) const {
        triple(j, key, positive);
        return {j[key][0].fx(), j[key][1].fx(), j[key][2].fx()};
    }
    SectionReader at(const char* list, size_t i) const { return {path + "." + list + "[" + std::to_string(i) + "]"}; }
};

} // namespace aiverse
