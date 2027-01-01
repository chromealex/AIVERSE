// The words of the ground as the exports of engine/fledge/ground_words.fdg take them.
#pragma once
#include "engine/fledge/Call.h"
#include "engine/world/TerrainControlMap.h"

namespace nemi::render {
// Only read by the functions that get it.
struct GroundWords {
    fl_arr_long keys;
    fl_arr_int words;
    int32_t usual;
    explicit GroundWords(const TerrainControlMap& m)
        : keys(fledge::detail::items(std::span(m.keys()))), words(fledge::detail::view(std::span(m.words()))), usual(int32_t(m.defaultWord())) {}
};
} // namespace nemi::render
