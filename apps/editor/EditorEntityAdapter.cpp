#include "EditorEntityAdapter.h"

#include "apps/editor/core/SoundGenOps.h"
#include "apps/editor/fledge/EditorOps.h"

#include <algorithm>
#include <cmath>

namespace nemi::editor {
namespace {
using Source = DocumentEntityRef::Source;
using Kind = DocumentComponentKind;

Json step(const char* name, const Json& params) { return fledge::editorStep("scene_objects", name, params); }

Json about(const MapDoc& map, DocumentEntityRef ref) {
    Json with = Json::object();
    with.set("kind", Json::string(documentKind(ref)));
    with.set("of", documentObject(map, ref));
    return with;
}

// A step about an object; nothing where there is no such object.
Json ask(const char* name, const Json& with) { return with["of"].isNull() ? Json() : step(name, with); }

Json listOf(double x, double y, double z) {
    Json out = Json::array();
    for (double v : {x, y, z}) out.push(exactNumber(v));
    return out;
}

const char* idOf(Kind kind) {
    switch (kind) {
    case Kind::Transform: return "Transform";
    case Kind::Renderable: return "Renderable";
    case Kind::Collider: return "BoxCollider";
    case Kind::Spawn: return "SpawnPoint";
    case Kind::Gameplay: return "Gameplay";
    case Kind::Light: return "Light";
    }
    return "";
}

// Puts what a step made in its place; false without a change.
bool put(MapDoc& map, DocumentEntityRef ref, const Json& next, bool markDirty = true) {
    if (next.isNull()) return false;
    if (ref.isLight()) *documentLight(map, ref) = next;
    else if (ref.source != Source::MapEntity) *fpsDocumentEntity(map.data.extra, ref) = next;
    else {
        DocEntity& e = *documentMapEntity(map, ref);
        const float x = next.has("x") ? float(next["x"].toDouble()) : e.x, z = next.has("z") ? float(next["z"].toDouble()) : e.z;
        if (next.has("components") && !authoredFits(x, z, next["components"])) return false;
        e.x = x;
        e.z = z;
        if (next.has("at")) e.at = next["at"];
        for (const char* key : {"facing", "components"}) if (next.has(key)) e.extra.set(key, next[key]);
    }
    if (markDirty) map.touched();
    return true;
}

std::array<double, 3> three(const Json& list) { return {list[size_t(0)].toDouble(), list[size_t(1)].toDouble(), list[size_t(2)].toDouble()}; }

Json movedBy(const MapDoc& map, DocumentEntityRef ref, DocumentTransform by) {
    if (!std::isfinite(by.x) || !std::isfinite(by.y) || !std::isfinite(by.z)) return {};
    Json with = about(map, ref);
    with.set("by", listOf(by.x, by.y, by.z));
    return ask("moved", with);
}
} // namespace

const char* documentKind(DocumentEntityRef ref) {
    return ref.isLight() ? "light" : ref.source == Source::MapEntity ? "entity" : ref.source == Source::ActorSpawn ? "spawn" : "collider";
}

Json documentObject(const MapDoc& map, DocumentEntityRef ref) {
    if (ref.isLight()) { const Json* light = documentLight(map, ref); return light ? *light : Json(); }
    if (ref.source != Source::MapEntity) { const Json* object = fpsDocumentEntity(map.data.extra, ref); return object ? *object : Json(); }
    const DocEntity* e = documentMapEntity(map, ref);
    if (!e || !std::isfinite(e->x) || !std::isfinite(e->z)) return {};
    Json out = Json::object();
    out.set("type", Json::string(e->type));
    out.set("owner", Json::number(int64_t(e->owner)));
    out.set("x", exactNumber(e->x));
    out.set("z", exactNumber(e->z));
    if (e->at.isObject()) out.set("at", e->at);
    for (const char* key : {"facing", "components"}) if (e->extra.has(key)) out.set(key, e->extra[key]);
    try { if (authoredEntity(*e)) out.set("height", exactNumber(authoredLocalTransform(*e).position.y.toDouble())); }
    catch (const std::exception&) {}   // no height: the object has no good place
    return out;
}

bool readDocumentTransform(const MapDoc& map, DocumentEntityRef ref, DocumentTransform& out) {
    if (const DocEntity* e = documentMapEntity(map, ref); e && !authoredEntity(*e)) { // the most objects of a map
        out = {e->x, 0, e->z};
        return std::isfinite(e->x) && std::isfinite(e->z);
    }
    const Json at = ask("spot", about(map, ref));
    if (at.size() != 3) return false;
    const auto v = three(at);
    out = {v[0], v[1], v[2]};
    return true;
}

bool translateDocumentEntity(MapDoc& map, DocumentEntityRef ref, DocumentTransform delta, bool markDirty) {
    return put(map, ref, movedBy(map, ref, delta), markDirty);
}

bool setDocumentPosition(MapDoc& map, DocumentEntityRef ref, DocumentTransform to) {
    DocumentTransform now;
    return readDocumentTransform(map, ref, now) && translateDocumentEntity(map, ref, {to.x - now.x, to.y - now.y, to.z - now.z});
}

bool translateDocumentEntities(MapDoc& map, const std::vector<DocumentEntityRef>& refs, DocumentTransform delta) {
    std::vector<std::pair<DocumentEntityRef, Json>> all;
    for (const auto& ref : refs) {
        if (std::any_of(all.begin(), all.end(), [&](const auto& one) { return one.first.source == ref.source && one.first.index == ref.index; })) continue;
        if (ref.source == Source::MapEntity && delta.y != 0) return false;
        Json next = movedBy(map, ref, delta);
        if (next.isNull()) return false;
        all.emplace_back(ref, std::move(next));
    }
    for (const auto& [ref, next] : all) put(map, ref, next, false);
    if (!all.empty()) map.touched();
    return !all.empty();
}

std::vector<DocumentComponentDescriptor> documentComponents(const MapDoc& map, DocumentEntityRef ref) {
    std::vector<DocumentComponentDescriptor> out;
    const Json found = ask("components", about(map, ref));
    for (const Json& one : found.items()) {
        const std::string id = one[size_t(0)].str();
        Kind kind = Kind::Collider;
        for (Kind k : {Kind::Transform, Kind::Renderable, Kind::Spawn, Kind::Light}) if (id == idOf(k)) kind = k;
        out.push_back({kind, id, one[size_t(1)].str(), one[size_t(2)].str() == "true"});
    }
    return out;
}

bool readDocumentComponent(const MapDoc& map, DocumentEntityRef ref, Kind kind, Json& result) {
    Json with = about(map, ref);
    with.set("id", Json::string(idOf(kind)));
    Json found = ask("component", with);
    if (found.isNull()) return false;
    result = std::move(found);
    return true;
}

bool writeDocumentComponent(MapDoc& map, DocumentEntityRef ref, Kind kind, const Json& value) {
    Json with = about(map, ref);
    with.set("id", Json::string(idOf(kind)));
    with.set("value", value);
    try { return put(map, ref, ask("changed", with)); }
    catch (const std::exception&) { return false; }   // a Transform that an authored entity cannot have
}

std::array<double, 3> authoredRotationDegrees(const DocEntity& e) { return three(step("turns", e.extra["components"])); }
std::array<double, 3> authoredScale3(const DocEntity& e) { return three(step("sizes", e.extra["components"])); }

bool authoredFits(float x, float z, const Json& components) {
    DocEntity e;
    e.x = x;
    e.z = z;
    e.extra.set("components", components);
    try { (void)authoredLocalTransform(e); return true; }
    catch (const std::exception&) { return false; }
}

bool authoredTransformKey(const std::string& key) {
    Json with = Json::object();
    with.set("key", Json::string(key));
    return step("placed_key", with).boolean();
}

DocEntity editAuthoredPlacement(const DocEntity& source, const std::string& key, const Json& value) {
    Json with = Json::object();
    with.set("of", source.extra["components"]);
    with.set("key", Json::string(key));
    with.set("value", value);
    DocEntity out = source;
    out.extra.set("components", step("placed", with));
    (void)authoredLocalTransform(out);   // says what is wrong
    return out;
}

} // namespace nemi::editor
