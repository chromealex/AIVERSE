// Curves over the life of a particle for the graphics card (engine/fledge/graph_on_card.fdg): sizes, colours and drags with up to 64 keys.
#pragma once
#include "FxEffect.h"
#include <cstring>
#include <vector>
namespace nemi::spectra {
inline constexpr uint32_t kLegacyCurveSamples=32;
// Buffer 13 starts with four existing graph material source selectors.
// The optional tail is 32 rows (size + RGBA), drag count, then drag keys.
// No overlap with SDF/depth payloads: those combinations are rejected.
inline constexpr size_t kLegacyDragCountWord=4+5*kLegacyCurveSamples;
inline size_t legacyCurveTailBytes(bool enabled,size_t dragKeys)noexcept{
    return enabled?(5*kLegacyCurveSamples+1+2*dragKeys)*sizeof(uint32_t):0;
}
inline uint32_t legacyCurveWord(float f)noexcept{uint32_t bits;std::memcpy(&bits,&f,4);return bits;}
// Adds the tail to the four selectors; false for keys that are not sound. In fledge/GraphOnCard.cpp.
bool appendLegacyCurvePayload(std::vector<uint32_t>& words,const std::vector<fx::FxSizeKey>& size,const std::vector<fx::FxColorKey>& color,
                              const std::vector<fx::FxSizeKey>& drag);
} // namespace nemi::spectra
