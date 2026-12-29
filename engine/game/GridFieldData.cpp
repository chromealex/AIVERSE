// Fields of a grid in rules and maps (GridFieldData.h). In Fledge: engine/fledge/rules_fields.fdg.
#include "GameData.h"
#include "fledge/RulesRead.h"
#include "engine/fledge/MapFields.h"
#include <algorithm>
#include <cstdlib>

namespace nemi::game {
int32_t GridFieldDef::raw(Real v) const { return int32_t(std::clamp<int64_t>(fixed ? q16(v) : v.floorInt(), INT32_MIN, INT32_MAX)); }
Real GridFieldDef::toFixed(int32_t v) const { return fixed ? fromQ16(v) : Real::fromInt(v); }

void applyMapGridFields(std::vector<GridFieldDef>& defs, const Json& map, const Rules& r) {
    if (!map["gridFields"].isObject() && !map["fields"].isObject()) return;
    defs = readRules<std::vector<GridFieldDef>>(map, NEMI_RULES_READER(rules_map_fields), rulesPacked(r, defs));
}

bool buildInitialField(const GridFieldDef& d, int mapW, int mapH, int layers, std::vector<int32_t>& v, std::string* err) {
    const int fw = (mapW + d.resolution - 1) / d.resolution, fh = (mapH + d.resolution - 1) / d.resolution;
    const size_t cells = size_t(fw) * size_t(fh);
    v.assign(cells * size_t(std::max(1, layers)), d.def);
    const Json& ini = d.initial;
    if (!ini.isObject()) return true;
    const std::string w = "map gridFields '" + d.id + "'";
    auto bad = [&](const std::string& m) { if (err) *err = w + ": " + m; return false; };
    auto clampV = [&](int64_t x) { return int32_t(std::clamp<int64_t>(x, d.min, d.max)); };
    auto layerRle = [&](int layer, const std::string& text) {
        if (layer < 0 || layer >= layers) return bad("layer " + std::to_string(layer) + " out of range");
        std::vector<int32_t> vals;
        if (!decodeFieldRle(text, cells, vals)) return bad("values must be RLE text of " + std::to_string(cells) + " cells (\"v*n v ...\")");
        for (size_t i = 0; i < cells; ++i) v[size_t(layer) * cells + i] = clampV(vals[i]);
        return true;
    };
    if (const Json& vv = ini["values"]; vv.isString()) { if (!layerRle(0, vv.str())) return false; }
    else if (vv.isObject()) { for (auto& [k, t] : vv.members()) if (!layerRle(int(std::strtol(k.c_str(), nullptr, 10)), t.str())) return false; }
    const fledge::FieldBoard board{.w = fw, .h = fh, .layers = layers, .usual = d.def, .least = d.min, .most = d.max, .values = v};
    for (auto& fl : ini["fill"].items()) {
        const int32_t val = d.raw(fl.getFx("value"));
        const int layer = int(fl.getInt("layer", 0));
        if (layer < 0 || layer >= layers) return bad("fill layer out of range");
        const std::string mode = fl.getStr("mode", "set");
        const int how = mode == "add" ? 1 : mode == "max" ? 2 : 0;
        if (const Json& r = fl["rect"]; r.isArray() && r.size() == 4) {
            const int x0 = int(r[size_t(0)].integer()), z0 = int(r[size_t(1)].integer());
            fledge::fieldBox(board, x0, z0, x0 + int(r[size_t(2)].integer()) - 1, z0 + int(r[size_t(3)].integer()) - 1, layer, val, how);
        } else if (const Json& c = fl["circle"]; c.isArray() && c.size() == 3) {
            fledge::fieldCircle(board, c[size_t(0)].fx(), c[size_t(1)].fx(), c[size_t(2)].fx(), d.resolution, layer, val, how);
        } else return bad("fill entries need \"rect\": [x, y, w, h] (field cells) or \"circle\": [x, z, r] (world)");
    }
    return true;
}

std::string encodeFieldRle(const std::vector<int32_t>& v) { return fledge::fieldText(v); }
bool decodeFieldRle(const std::string& s, size_t n, std::vector<int32_t>& out) {
    out.assign(n, 0);
    return fledge::fieldFromText(s, out);
}

} // namespace nemi::game
