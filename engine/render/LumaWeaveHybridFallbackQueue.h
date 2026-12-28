#pragma once
#include <string>
#include <cstdint>
namespace nemi::render::hybrid {
struct alignas(16) FallbackQueueUniforms {
 uint32_t extent[4]{}; // width,height,capacity,reserved
 float params[4]{}; // minimum screen confidence
};
static_assert(sizeof(FallbackQueueUniforms)==32);
// Counter must be reset to zero in ordered GPU work before dispatch.
// Queue records: origin, direction, source index (uint4).
}
