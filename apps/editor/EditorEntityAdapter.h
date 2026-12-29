// Editor-facing document entity adapter. Genre modules map their native
// serialized objects to this identity; rendering and UI do not own selection.
#pragma once
#include "apps/editor/AuthoringComponents.h"
#include "core/MapDoc.h"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::editor {

struct DocumentEntityRef {
    enum class Source : uint8_t { MapEntity, ActorCollider, ActorSpawn, MapLight, ActorLight };
    Source source = Source::MapEntity;
    size_t index = 0;

    static DocumentEntityRef mapEntity(size_t i) { return {Source::MapEntity, i}; }
    static DocumentEntityRef fpsCollider(size_t i) { return {Source::ActorCollider, i}; }
    static DocumentEntityRef fpsSpawn(size_t i) { return {Source::ActorSpawn, i}; }

    static DocumentEntityRef light(size_t i,bool fps) { return {fps?Source::ActorLight:Source::MapLight,i}; }
    bool isLight() const { return source==Source::MapLight || source==Source::ActorLight; }

    // FPS refs use the high bit for spawns; zero is reserved for no entity.
    uint64_t fpsKey() const {
        if (source == Source::MapEntity || isLight()) return 0;
        if (uint64_t(index) >= (uint64_t(1) << 63) - 1) return 0;
        return (source == Source::ActorSpawn ? (uint64_t(1) << 63) : 0)
               | (uint64_t(index) + 1);
    }
    static bool fromFpsKey(uint64_t key, DocumentEntityRef& out) {
        if (!key || (key & ~(uint64_t(1) << 63)) == 0) return false;
        out.source = (key & (uint64_t(1) << 63)) ? Source::ActorSpawn : Source::ActorCollider;
        out.index = size_t((key & ~(uint64_t(1) << 63)) - 1);
        return true;
    }
};

// RTS map objects and FPS JSON objects resolve through the same document
// reference, without changing either game's existing serialization format.
inline const DocEntity* documentMapEntity(const MapDoc& map, DocumentEntityRef ref) {
    if (ref.source != DocumentEntityRef::Source::MapEntity ||
        ref.index >= map.data.entities.size()) return nullptr;
    return &map.data.entities[ref.index];
}
inline DocEntity* documentMapEntity(MapDoc& map, DocumentEntityRef ref) {
    if (ref.source != DocumentEntityRef::Source::MapEntity ||
        ref.index >= map.data.entities.size()) return nullptr;
    return &map.data.entities[ref.index];
}

inline const char* fpsEntityCollection(DocumentEntityRef::Source source) {
    return source == DocumentEntityRef::Source::ActorSpawn ? "spawns" : "colliders";
}

// Shared JSON component access: a genre adapter can supply a different
// component store without requiring a separate Inspector selection model.
inline const Json* fpsDocumentEntity(const Json& fps, DocumentEntityRef ref) {
    if (ref.source != DocumentEntityRef::Source::ActorCollider &&
        ref.source != DocumentEntityRef::Source::ActorSpawn) return nullptr;
    const Json& entries = fps[fpsEntityCollection(ref.source)];
    if (!entries.isArray() || ref.index >= entries.size()) return nullptr;
    return &entries[ref.index];
}
inline Json* fpsDocumentEntity(Json& fps, DocumentEntityRef ref) {
    if (ref.source != DocumentEntityRef::Source::ActorCollider &&
        ref.source != DocumentEntityRef::Source::ActorSpawn) return nullptr;
    const char* collection = fpsEntityCollection(ref.source);
    if (!fps[collection].isArray() || ref.index >= fps[collection].size()) return nullptr;
    return &fps.member(collection).at(ref.index);
}

// Legacy storage adapter: Transform and Light are views of one light payload.
inline const Json* documentLight(const MapDoc& map,DocumentEntityRef ref) {
    if(!ref.isLight())return nullptr;
    const auto& list=map.data.extra["lights"];
    return list.isArray() && ref.index<list.size() && list[ref.index].isObject()?&list[ref.index]:nullptr;
}
inline Json* documentLight(MapDoc& map,DocumentEntityRef ref) {
    if(!documentLight(static_cast<const MapDoc&>(map),ref))return nullptr;
    return &map.data.extra.member("lights").at(ref.index);
}

struct DocumentTransform {
    double x = 0, y = 0, z = 0;
};

enum class DocumentComponentKind : uint8_t {
    Transform, Renderable, Collider, Spawn, Gameplay, Light
};
struct DocumentComponentDescriptor {
    DocumentComponentKind kind;
    std::string id, title;
    bool editable;
};

// The kind and the document of an object as apps/editor/fledge/scene_objects.fdg takes them, which does all of the work below.
const char* documentKind(DocumentEntityRef ref);
Json documentObject(const MapDoc& map, DocumentEntityRef ref); // null for one that is not there

// A copy, never a pointer into a mutable JSON array; false for an object without a good place.
bool readDocumentTransform(const MapDoc& map, DocumentEntityRef ref, DocumentTransform& out);
bool translateDocumentEntity(MapDoc& map, DocumentEntityRef ref, DocumentTransform delta, bool markDirty = true);
bool setDocumentPosition(MapDoc& map, DocumentEntityRef ref, DocumentTransform position);
// All of the selection or none of it; an object that is named twice moves once.
bool translateDocumentEntities(MapDoc& map, const std::vector<DocumentEntityRef>& refs, DocumentTransform delta);

// Document-backed data, not live ECS pools.
std::vector<DocumentComponentDescriptor> documentComponents(const MapDoc& map, DocumentEntityRef ref);
bool readDocumentComponent(const MapDoc& map, DocumentEntityRef ref, DocumentComponentKind kind, Json& result);
// False, and no change, for a value that is wrong or says what is there.
bool writeDocumentComponent(MapDoc& map, DocumentEntityRef ref, DocumentComponentKind kind, const Json& value);

} // namespace nemi::editor
