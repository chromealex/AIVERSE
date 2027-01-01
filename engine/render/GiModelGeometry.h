#pragma once
#include "Animation.h"
#include "Model.h"
#include "StaticPointShadows.h"
namespace nemi::render {
// Presentation-only opaque caster snapshot. Retain CPU vertex/index/morph data
// (uploadModel keepCpu=true) for live poses. Skin palettes share Animation APIs.
// Output is independent immutable geometry; no renderer/GPU handles or ECS writes.
StaticShadowGeometry giModelGeometry(const Model& model, const mat4& transform = {}, const Pose* pose = nullptr);
}
