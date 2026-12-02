#pragma once
#include "../gfx/Gfx.h"
#include <cstdint>
namespace aiverse::render::hybrid {
// The host certifies stable scene transport/revisions through the temporal
// settings. Rigid raster admission additionally limits CPU rows and the
// optional fourth RGBA16F attachment. Row zero is always invalid.
struct HybridAoRigidMotionSettings {
 bool enabled{};
 uint32_t maxRows{4096};
 uint64_t targetBudget{},memoryBudget{},workBudget{};
 bool includeDeformed{};
 uint32_t maxDeformedRows{128};
 uint32_t targetStride()const{return includeDeformed?16u:8u;}
 bool valid()const{return enabled&&maxRows&&maxRows<=(includeDeformed?4095u:1048575u)&&targetBudget>=targetStride()&&memoryBudget>=144&&workBudget&&
  (!includeDeformed||(maxDeformedRows&&maxDeformedRows<=256));}
};
// Combined RT reflection + AO uses a bounded exact opaque draw replay.
// targetBudget covers lobe, output and independent replay surface (24 B/pixel).
struct HybridAoReflectionReplayRequest {
 uint64_t targetBudget{},triangleBudget{};
 uint32_t maxDraws{},maxInstances{};
 bool valid()const{return targetBudget>=24&&triangleBudget&&maxDraws&&maxDraws<=16384&&maxInstances&&maxInstances<=262144;}
 bool admits(int w,int h)const{return valid()&&w>0&&h>0&&uint64_t(w)*uint64_t(h)<=targetBudget/24;}
};
struct HybridAoMotionRasterRequest {
 uint64_t world{},camera{},epoch{},sceneRevision{},sequence{};
 uint32_t maxRows{};
 uint64_t targetBudget{};
 bool includeDeformed{};
 uint32_t maxDeformedRows{};
 uint32_t targetStride()const{return includeDeformed?16u:8u;}
 bool valid()const{return world&&camera&&epoch&&sceneRevision&&sequence&&maxRows&&maxRows<=(includeDeformed?4095u:1048575u)&&targetBudget>=targetStride()&&
  (!includeDeformed||(maxDeformedRows&&maxDeformedRows<=256));}
};
// Row ID is encoded as two exact half-float base-1024 digits. The actual
// entity/surface identity and previous pose never pass through float IDs.
struct alignas(16) HybridAoRigidMotionRow {
 float previousFromCurrent[16]{};
 uint32_t identity[4]{};
 uint32_t flags[4]{}; // previous correspondence, deformed surface, reserved
};
static_assert(sizeof(HybridAoRigidMotionRow)==96);
// Vertex U6/U7, exactly the visible model's palette and sparse morph ABI.
struct alignas(16) HybridAoPreviousPose {
 float world[16]{},anim[4]{},flags[4]{},joints[960]{};
};
struct alignas(16) HybridAoPreviousMorph {float values[136]{};};
static_assert(sizeof(HybridAoPreviousPose)==3936);
static_assert(sizeof(HybridAoPreviousMorph)==544);
}
