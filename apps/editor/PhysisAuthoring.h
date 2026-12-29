// The part "physis" of a map: its zones and settings, authored without a running game. What a change makes of the block:
// apps/editor/fledge/zone_edits.fdg. Here the readers of the game check it, and a change is one step of the map's history.
#pragma once
#include "apps/editor/fledge/EditorOps.h"
#include "core/MapDoc.h"
#include "engine/physis/PhysisFieldAssets.h"
#include "engine/physis/PhysisTornadoAssets.h"
#include "engine/physis/PhysisWeatherAssets.h"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::editor::physis_authoring {

inline const Json& read(const MapDoc& doc) {
    return doc.data.extra["physis"];
}

inline Json step(const char* name, const Json& params) {
    return Json::parse(fledge::editorOpStep("zone_edits", name, params.dump(-1), "{}", {}));
}

inline Json defaultConfig() { return step("usual", Json::object()); }

// What the readers of the running game say against a block, "" for nothing: they know IDs, types, limits of places and sizes, and which
// switches a zone needs.
inline std::string readerError(const Json& config) {
    try {
        nemi::physis::InstallOptions options;
        options.enableStorms = config.getBool("enableStorms", false);
        options.enableWindZones = config.getBool("enableWindZones", false);
        options.enableGravityFields = config.getBool("enableGravityFields", false);
        (void)nemi::physis::parseFieldAssets(config, options);
        // The tick rate only scales rates.
        (void)nemi::physis::parseTornadoes(config, 20);
        (void)nemi::physis::parseWeather(config, 20);
    } catch (const std::exception& e) {
        return e.what();
    }
    return {};
}

inline bool refuse(std::string* error, const std::string& why) {
    if (error) *error = why;
    return false;
}

inline bool validate(const Json& config, std::string* error = nullptr) {
    try {
        Json params = Json::object();
        params.set("config", config);
        (void)step("check", params);
    } catch (const std::runtime_error& e) {
        return refuse(error, e.what());
    }
    const auto wrong = readerError(config);
    return wrong.empty() || refuse(error, wrong);
}

inline bool commit(MapDoc& doc, Json config, bool firstEdit, std::string* error) {
    if (!doc.data.extra.isObject()) return refuse(error, "PHYSIS map document storage is not an object");
    if (read(doc) == config) return true;
    if (firstEdit) doc.beginEdit();
    else doc.touched();
    if (config.isNull()) doc.data.extra.erase("physis");
    else doc.data.extra.set("physis", std::move(config));
    return true;
}

// The whole block anew, null to remove it.
inline bool apply(MapDoc& doc, const Json& config, std::string* error = nullptr) {
    return (config.isNull() || validate(config, error)) && commit(doc, config, true, error);
}

// One of the steps of zone_edits.fdg, as a whole or not at all. A drag starts from `baseline` each time, so that nothing adds up, and only
// its first change makes a step of the history. `minds`: the block as it is has to be right too.
inline bool edit(MapDoc& doc, const char* name, Json params, std::string* error, Json* answer = nullptr, bool firstEdit = true,
                 bool minds = false, const Json* baseline = nullptr) {
    const Json& config = baseline ? *baseline : read(doc);
    if (minds) params.set("wrong", Json::string(readerError(config)));
    params.set("config", config);
    Json out;
    try {
        out = step(name, params);
    } catch (const std::runtime_error& e) {
        return refuse(error, e.what());
    }
    if (out.has("config")) {
        if (const auto wrong = readerError(out["config"]); !wrong.empty()) return refuse(error, wrong);
        if (!commit(doc, out["config"], firstEdit, error)) return false;
    }
    if (answer) *answer = std::move(out);
    return true;
}

// All digits; null for a number that no document can have.
inline Json number(double value) {
    if (!std::isfinite(value)) return {};
    char text[32];
    return Json::numberText(std::string(text, std::to_chars(text, text + sizeof text, value).ptr));
}
inline Json place(double x, double y, double z) {
    Json out = Json::array();
    for (const double v : {x, y, z}) out.push(number(v));
    return out;
}
inline Json names(const std::vector<std::string>& ids) {
    Json out = Json::array();
    for (const auto& id : ids) out.push(Json::string(id));
    return out;
}
inline Json with(std::initializer_list<std::pair<const char*, Json>> members) {
    Json out = Json::object();
    for (const auto& [key, value] : members) out.set(key, value);
    return out;
}

inline bool findField(const Json& config, const std::string& id, std::string& collection, std::size_t& index, Json* result = nullptr) {
    const Json found = step("find", with({{"config", config}, {"id", Json::string(id)}}));
    if (!found.has("group")) return false;
    collection = found.getStr("group");
    index = std::size_t(found.getInt("at"));
    if (result) *result = found["zone"];
    return true;
}

inline bool addField(MapDoc& doc, nemi::physis::AuthoredFieldKind kind, double x, double y, double z, std::string& insertedId,
                     std::string* error = nullptr) {
    using Kind = nemi::physis::AuthoredFieldKind;
    const char* name = kind == Kind::Wind ? "wind" : kind == Kind::Storm ? "storm" : "gravity";
    Json answer;
    if (!edit(doc, "add", with({{"kind", Json::string(name)}, {"at", place(x, y, z)}}), error, &answer)) return false;
    insertedId = answer.getStr("id");
    return true;
}

inline bool removeField(MapDoc& doc, const std::string& id, std::string* error = nullptr) {
    return edit(doc, "remove_one", with({{"id", Json::string(id)}}), error);
}

inline bool replaceField(MapDoc& doc, const std::string& id, const Json& entry, std::string* error = nullptr) {
    return edit(doc, "replace", with({{"id", Json::string(id)}, {"entry", entry}}), error);
}

inline bool resizeField(MapDoc& doc, const std::string& id, double radiusMeters, bool firstEdit, std::string* error = nullptr) {
    return edit(doc, "resize", with({{"id", Json::string(id)}, {"radius", number(radiusMeters)}}), error, nullptr, firstEdit);
}

// Editor-only metre-grid snapping. Negative positions round symmetrically.
inline double snapMeters(double value, double step) {
    if (!std::isfinite(value) || !std::isfinite(step) || step <= 0.0) return value;
    return std::clamp(std::round(value / step) * step, -1000000.0, 1000000.0);
}

// Callers of a drag give places counted from its start, not from the last frame.
struct FieldPosition {
    std::string id;
    double x = 0, y = 0, z = 0;
};

inline bool moveFields(MapDoc& doc, const std::vector<FieldPosition>& positions, bool firstEdit, std::string* error = nullptr) {
    Json ids = Json::array(), to = Json::array();
    for (const auto& p : positions) {
        ids.push(Json::string(p.id));
        to.push(place(p.x, p.y, p.z));
    }
    return positions.empty() || edit(doc, "move", with({{"ids", ids}, {"to", to}}), error, nullptr, firstEdit);
}

inline bool moveField(MapDoc& doc, const std::string& id, double x, double y, double z, bool firstEdit, std::string* error = nullptr) {
    return moveFields(doc, {{id, x, y, z}}, firstEdit, error);
}

inline bool duplicateFields(MapDoc& doc, const std::vector<std::string>& ids, double dx, double dy, double dz,
                            std::vector<std::string>& newIds, std::string* error = nullptr) {
    Json answer;
    if (!edit(doc, "duplicate", with({{"ids", names(ids)}, {"by", place(dx, dy, dz)}}), error, &answer, true, true)) return false;
    newIds.clear();
    for (const auto& id : answer["ids"].items()) newIds.push_back(id.str());
    return true;
}

inline bool removeFields(MapDoc& doc, const std::vector<std::string>& ids, std::string* error = nullptr) {
    return edit(doc, "remove", with({{"ids", names(ids)}}), error);
}

inline bool transformFields(MapDoc& doc, const std::vector<std::string>& ids, double pivotX, double pivotY, double pivotZ,
                            double yawDegrees, double uniformScale, std::string* error = nullptr, const Json* baseline = nullptr,
                            bool firstEdit = true) {
    return edit(doc, "transform", with({{"ids", names(ids)}, {"pivot", place(pivotX, pivotY, pivotZ)}, {"yaw", number(yawDegrees)},
                                        {"scale", number(uniformScale)}}), error, nullptr, firstEdit, true, baseline);
}

enum class FieldPivotMode : std::uint8_t { Active, Median, BoundsCenter, WorldOrigin, Custom };
struct FieldPivot {
    double x = 0, y = 0, z = 0;
};

// The result of the caller stays as it is after an error.
inline bool computeFieldPivot(const Json& config, const std::vector<std::string>& ids, const std::string& activeId, FieldPivotMode mode,
                              const FieldPivot& custom, FieldPivot& result, std::string* error = nullptr) {
    static constexpr const char* modes[] = {"active", "mean", "bounds", "origin", "custom"};
    try {
        const Json found = step("pivot", with({{"config", config}, {"ids", names(ids)}, {"active", Json::string(activeId)},
                                               {"mode", Json::string(modes[std::size_t(mode)])}, {"point", place(custom.x, custom.y, custom.z)}}));
        const auto& p = found["point"];
        result = {p[0].toDouble(), p[1].toDouble(), p[2].toDouble()};
    } catch (const std::runtime_error& e) {
        return refuse(error, e.what());
    }
    return true;
}

} // namespace nemi::editor::physis_authoring
