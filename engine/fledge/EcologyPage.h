// The picture of the evolve-forest example (ecology_page.fdg).
#pragma once
#include <cstdint>
#include <span>
#include <string>

namespace nemi::fledge {

struct GroundPatch { int64_t left, top, right, bottom, fertile, dirty; }; // centimetres, both states of a thousand
struct TreeSpot { int64_t x, z; bool dead; };
std::string ecologyPage(std::span<const GroundPatch> grounds, std::span<const TreeSpot> trees);

} // namespace nemi::fledge
