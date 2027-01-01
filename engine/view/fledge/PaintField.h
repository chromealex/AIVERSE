// Pictures of what covers a map, RGBA. Written in Fledge: paint_field.fdg. Used by engine/view/game/GamePaintLayers.cpp.
#pragma once
#include "ViewGround.h"

namespace nemi::fledge {

void paintCells(std::span<const uint8_t> numbers, std::span<const uint8_t> palette, int across, int down, int fine, std::span<uint8_t> out);
uint64_t paintShoreMark(std::span<const uint8_t> picture, int sea);
void paintShore(std::span<const uint8_t> picture, int sea, int w, int h, std::span<uint8_t> out);

// `sight` of a player: 2 in sight, 0 never seen; null: all.
bool paintKnown(std::span<uint8_t> memory, std::span<const uint8_t> owners, const std::vector<uint8_t>* sight);
void paintLand(std::span<const uint8_t> memory, int w, int h, int owner, std::span<float> target);
ViewArea paintFade(std::span<float> value, std::span<const float> target, float most, int w, int h, std::span<uint8_t> picture); // what changed
uint64_t paintGroundMark(std::span<const uint8_t> kinds, const std::vector<uint8_t>* sight);

} // namespace nemi::fledge
