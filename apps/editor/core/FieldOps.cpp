#include "FieldOps.h"
#include "engine/view/game/GameView.h"
#include "SoundGenOps.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace nemi::editor {

namespace {
Json str(const std::string& s) { return Json::string(s); }

Json mapView(const MapDoc& doc) {   // the map keys the field parser reads
    Json m = Json::object();
    if (const Json& g = doc.data.extra["gridFields"]; g.isObject()) m.set("gridFields", g);
    return m;
}
int findDef(const std::vector<game::GridFieldDef>& defs, const std::string& id) {
    for (size_t i = 0; i < defs.size(); ++i) if (defs[i].id == id) return int(i);
    return -1;
}
double units(const game::GridFieldDef& d, int32_t raw) { return d.fixed ? double(raw) / 65536.0 : double(raw); }
Json num(const game::GridFieldDef& d, int32_t raw) { return d.fixed ? Json::number(double(raw) / 65536.0, 4) : Json::number(int64_t(raw)); }
int32_t rawOf(const game::GridFieldDef& d, double v) {
    const double r = d.fixed ? v * 65536.0 : v;
    return int32_t(std::clamp<double>(std::floor(r + (d.fixed ? 0.5 : 0.0)), double(d.min), double(d.max)));
}
// decoded values of one field (all layers) from the map; throws on bad data
std::vector<int32_t> decode(const game::GridFieldDef& d, const MapDoc& doc, int layers) {
    std::vector<int32_t> v;
    std::string err;
    if (!game::buildInitialField(d, doc.data.w, doc.data.h, layers, v, &err)) throw std::runtime_error(err);
    return v;
}
void store(MapDoc& doc, const game::GridFieldDef& d, const std::vector<int32_t>& v, int layers) {
    Json& g = doc.data.extra.member("gridFields");
    Json& e = g.member(d.id);
    e.erase("fill");   // baked into the values
    const size_t cells = v.size() / size_t(std::max(1, layers));
    bool any = false;
    for (int32_t x : v) any = any || x != d.def;
    if (!any) { e.erase("values"); if (e.size() == 0) g.erase(d.id); if (g.size() == 0) doc.data.extra.erase("gridFields"); return; }
    if (!d.perPlayer) { e.set("values", str(game::encodeFieldRle(v))); return; }
    Json per = Json::object();
    for (int l = 0; l < layers; ++l) {
        std::vector<int32_t> one(v.begin() + ptrdiff_t(size_t(l) * cells), v.begin() + ptrdiff_t(size_t(l + 1) * cells));
        if (std::any_of(one.begin(), one.end(), [&](int32_t x) { return x != d.def; })) per.set(std::to_string(l), str(game::encodeFieldRle(one)));
    }
    e.set("values", per);
}
} // namespace

std::vector<game::GridFieldDef> mapFieldDefs(const game::Rules& rules, const MapDoc& doc) {
    std::vector<game::GridFieldDef> defs = rules.gridFields;
    game::applyMapGridFields(defs, mapView(doc), rules);
    return defs;
}

int fieldLayers(const game::GridFieldDef& d, const MapDoc& doc) { return d.perPlayer ? int(doc.data.players.size()) + 1 : 1; }

int paintMapField(MapDoc& doc, const game::Rules& rules, const std::string& id, int mx, int mz, int radius, double value, int mode, int player, std::string* err, const int* rect) {
    try {
        auto defs = mapFieldDefs(rules, doc);
        const int fi = findDef(defs, id);
        if (fi < 0) throw std::runtime_error("unknown field '" + id + "' (field_list)");
        const game::GridFieldDef& d = defs[size_t(fi)];
        const int layers = fieldLayers(d, doc);
        const int layer = d.perPlayer ? player : 0;
        if (layer < 0 || layer >= layers || (d.perPlayer && layer == 0)) throw std::runtime_error("field '" + id + "' is per player: pass player 1.." + std::to_string(layers - 1));
        std::vector<int32_t> v = decode(d, doc, layers);
        const int fw = game::fieldCellsW(d, doc.data.w), fh = (doc.data.h + d.resolution - 1) / d.resolution;
        const size_t cells = size_t(fw) * size_t(fh);
        const int cx = mx / d.resolution, cz = mz / d.resolution, r = std::max(0, radius / d.resolution);
        const int32_t raw = rawOf(d, value);
        int n = 0;
        int x0 = cx - r, z0 = cz - r, x1 = cx + r, z1 = cz + r;
        if (rect) { x0 = rect[0] / d.resolution; z0 = rect[1] / d.resolution; x1 = (rect[0] + rect[2] - 1) / d.resolution; z1 = (rect[1] + rect[3] - 1) / d.resolution; }
        for (int z = z0; z <= z1; ++z)
            for (int x = x0; x <= x1; ++x) {
                if (x < 0 || z < 0 || x >= fw || z >= fh || (!rect && (x - cx) * (x - cx) + (z - cz) * (z - cz) > r * r)) continue;
                int32_t& c = v[size_t(layer) * cells + size_t(z * fw + x)];
                const int64_t nv = mode == 3 ? d.def : mode == 1 ? int64_t(c) + raw : mode == 2 ? std::max<int64_t>(c, raw) : raw;
                const int32_t cl = int32_t(std::clamp<int64_t>(nv, d.min, d.max));
                if (cl != c) { c = cl; ++n; }
            }
        if (n) { store(doc, d, v, layers); doc.touched(); }
        return n;
    } catch (const std::exception& e) {
        if (err) *err = e.what();
        return -1;
    }
}

void FieldPreview::fill(const game::Rules& rules, const MapDoc& doc, game::GameScene& scene) {
    scene.fields.clear();
    scene.fieldDefs = nullptr;
    if (rules.gridFields.empty() && !doc.data.extra["gridFields"].isObject()) return;
    size_t sig = rules.gridFields.size();
    for (auto& d : rules.gridFields) sig = sig * 31 + d.kernels.size() * 7 + d.effects.size() + d.view.dump(-1).size();
    if (doc.revision != revision_ || &rules != rules_ || sig != ruleFields_) {
        revision_ = doc.revision; rules_ = &rules; ruleFields_ = sig;
        try {
            defs_ = mapFieldDefs(rules, doc);
            values_.clear();
            for (auto& d : defs_) values_.push_back(decode(d, doc, fieldLayers(d, doc)));
        } catch (const std::exception&) { defs_.clear(); values_.clear(); }
        ++version_;
    }
    if (defs_.empty()) return;
    scene.fieldDefs = &defs_;
    for (size_t i = 0; i < defs_.size(); ++i) {
        const auto& d = defs_[i];
        const int fw = game::fieldCellsW(d, doc.data.w), fh = (doc.data.h + d.resolution - 1) / d.resolution;
        scene.fields.push_back({int(i), fw, fh, d.resolution, fieldLayers(d, doc), values_[i].data(), version_});
    }
}

namespace {

struct FieldOnMap {
    const game::GridFieldDef& def;
    int wide, tall, layers;
    std::vector<int32_t> values;

    FieldOnMap(const game::GridFieldDef& d, const MapDoc& doc)
        : def(d), wide(game::fieldCellsW(d, doc.data.w)), tall((doc.data.h + d.resolution - 1) / d.resolution), layers(fieldLayers(d, doc)),
          values(decode(d, doc, layers)) {}
    Json size() const {
        Json out = Json::array();
        out.push(Json::number(int64_t(wide)));
        out.push(Json::number(int64_t(tall)));
        return out;
    }
};

Json list(const Workspace& ws) {
    static constexpr const char* kernels[] = {"decay", "diffuse", "spread", "flow", "consume"};
    static constexpr const char* effects[] = {"damage", "speed", "blockMove", "blockVision", "status", "yield", "reveal"};
    Json out = Json::array();
    for (const auto& d : mapFieldDefs(ws.project.rules, ws.map)) {
        Json j = Json::object(), k = Json::array(), e = Json::array();
        j.set("id", str(d.id));
        j.set("type", str(d.fixed ? "fixed" : "int"));
        j.set("resolution", Json::number(int64_t(d.resolution)));
        j.set("perPlayer", Json::fromBool(d.perPlayer));
        j.set("default", num(d, d.def));
        if (d.min != INT32_MIN) j.set("min", num(d, d.min));
        if (d.max != INT32_MAX) j.set("max", num(d, d.max));
        for (const auto& x : d.kernels) k.push(str(kernels[int(x.kind)]));
        for (const auto& x : d.effects) e.push(str(effects[int(x.kind)]));
        j.set("kernels", std::move(k));
        j.set("effects", std::move(e));
        const FieldOnMap field(d, ws.map);
        const auto& v = field.values;
        j.set("size", field.size());
        j.set("layers", Json::number(int64_t(field.layers)));
        j.set("initialCells", Json::number(int64_t(v.size()) - int64_t(std::count(v.begin(), v.end(), d.def))));
        j.set("initialMax", num(d, v.empty() ? d.def : std::max(d.def, *std::max_element(v.begin(), v.end()))));
        out.push(std::move(j));
    }
    return out;
}

// The cells of "rect" [x, z, w, h] as they are shown, or the greatest value of each square, "columns" of them at most, as it is.
Json values(const Workspace& ws, const Json& with) {
    const auto defs = mapFieldDefs(ws.project.rules, ws.map);
    const std::string id = with.getStr("id");
    const int at = findDef(defs, id);
    if (at < 0) throw std::runtime_error("unknown field '" + id + "' (field_list)");
    const auto& d = defs[size_t(at)];
    const int layer = d.perPlayer ? int(with.getInt("player")) : 0;
    if (layer < 0 || layer >= fieldLayers(d, ws.map)) throw std::runtime_error("player out of range");
    const FieldOnMap field(d, ws.map);
    const int32_t* v = field.values.data() + size_t(layer) * size_t(field.wide) * size_t(field.tall);
    const bool picture = with.has("columns");
    const auto side = [&with](size_t i) { return int(with["rect"][i].integer()); };
    const int step = picture ? std::max(1, int((field.wide + with.getInt("columns") - 1) / with.getInt("columns"))) : 1;
    const int x0 = picture ? 0 : side(0), z0 = picture ? 0 : side(1);
    const int x1 = picture ? field.wide : int(std::min<int64_t>(field.wide, int64_t(x0) + side(2)));
    const int z1 = picture ? field.tall : int(std::min<int64_t>(field.tall, int64_t(z0) + side(3)));
    Json rows = Json::array(), out = Json::object();
    for (int z = z0; z < z1; z += step) {
        Json row = Json::array();
        for (int x = x0; x < x1; x += step) {
            int32_t best = v[z * field.wide + x];
            for (int j = z; j < std::min(z + step, field.tall); ++j)
                for (int i = x; i < std::min(x + step, field.wide); ++i) best = std::max(best, v[j * field.wide + i]);
            row.push(picture ? exactNumber(units(d, std::max(best, d.def))) : num(d, best));
        }
        rows.push(std::move(row));
    }
    out.set("id", str(d.id));
    out.set("size", field.size());
    out.set("rows", std::move(rows));
    out.set("default", exactNumber(units(d, d.def)));
    if (d.max != INT32_MAX) out.set("max", exactNumber(units(d, d.max)));
    return out;
}

Json paint(Workspace& ws, const Json& p) {
    const std::string mode = p.getStr("mode", "set");
    const Json& given = p["rect"];
    const bool whole = given.isArray() && given.size() == 4;
    int rect[4] = {};
    for (size_t i = 0; whole && i < 4; ++i) rect[i] = std::max(int(given[i].integer()), i < 2 ? INT32_MIN : 1);
    ws.map.beginEdit();
    std::string error;
    const int cells = paintMapField(ws.map, ws.project.rules, p.getStr("id"), int(p.getInt("x")), int(p.getInt("z")), int(p.getInt("radius", 0)), p["value"].toDouble(0),
                                    mode == "add" ? 1 : mode == "max" ? 2 : mode == "erase" ? 3 : 0, int(p.getInt("player", 1)), &error, whole ? rect : nullptr);
    if (cells < 0) throw std::runtime_error(error);
    return Json::number(int64_t(cells));
}

} // namespace

std::optional<Json> fieldAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "field.list") return list(ws);
    if (what == "field.get") return values(ws, with);
    if (what == "field.paint") return paint(ws, with);
    if (what != "field.check") return std::nullopt;
    auto defs = ws.project.rules.gridFields;
    Json map = Json::object();
    if (with.isObject()) map.set("gridFields", with);
    game::applyMapGridFields(defs, map, ws.project.rules); // says what is wrong
    return Json::object();
}

} // namespace nemi::editor
