#pragma once
// The components of a World as arrays for Fledge code: engine/fledge/ecs.fdg says what they mean. Only for the .cpp files that
// call Fledge. How to write a system: docs/fledge-in-engine.md, "Systems".
//
//     auto* places = world.writeColumn<WorldTransform>();
//     nemi_fdg_...(fledge::slots(places), fledge::owners(places), ... places->values() ...);
//     world.columnTouched<WorldTransform>(rows);   // the rows that changed; or places->prepareParallelWrite() before, for all of them
#include "engine/core/ECS.h"
#include "engine/fledge/Call.h"
#include <span>

namespace nemi::fledge {

static_assert(sizeof(Entity) == sizeof(::Entity) && offsetof(Entity, gen) == offsetof(::Entity, gen));

inline ::Entity entity(Entity e) {
    ::Entity out;
    out.index = int32_t(e.index);
    out.gen = int32_t(e.gen);
    return out;
}
inline Entity entity(const ::Entity& e) { return {uint32_t(e.index), uint32_t(e.gen)}; }

inline fl_arr_Entity entities(std::span<const Entity> list) {
    return {reinterpret_cast<::Entity*>(const_cast<Entity*>(list.data())), int64_t(list.size())};
}
inline fl_arr_u8 flags(std::span<const uint8_t> list) { return {const_cast<uint8_t*>(list.data()), int64_t(list.size())}; }

// Of a pool that may not be there.
template <class T> fl_arr_int slots(const Pool<T>* pool) { return detail::view(pool ? pool->slots() : std::span<const uint32_t>()); }
template <class T> fl_arr_Entity owners(const Pool<T>* pool) { return entities(pool ? pool->owners() : std::span<const Entity>()); }

} // namespace nemi::fledge
