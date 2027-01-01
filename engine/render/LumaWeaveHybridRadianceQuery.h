#pragma once
#include <string>
#include <cstdint>
namespace nemi::render::hybrid {
struct alignas(16) GpuSpatialRadianceQuery {
 float position[4]{}; // xyz grid local, w validity
 float normal[4]{}; // xyz grid local, w normal validity
 float outgoing[4]{}; // xyz grid local, w receiver roughness
 uint32_t metadata[4]{}; // source pixel, grid slot, revision low/high
};
static_assert(sizeof(GpuSpatialRadianceQuery)==64);
// Shared helper for GPU providers. Inputs use the same rigid frame as SDF trace.
// Unknown normal is retained as invalid, not fabricated.
}
