#pragma once
// A block of soft matter that a sphere presses, written in Fledge (volume.fdg); engine/cloth/Volume.h is what other code uses.
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge::volume {
struct Layer { float density, young, viscosity, recovery, fiber, x, y, z; };
struct Lattice { int32_t cells; float side, bulk; bool held, apart; };
// The structs of the kernel press of engine/compute/shaders/volume.fdg too.
struct Point { float place[3], weight, from[3], calm, rest[3], back, speed[3], force, shift[3]; uint32_t hits, pairs; };
struct Rule { uint32_t a, b, c, d; float rest, soft, pull; };
struct Control { uint32_t points, rules, groups, frame; float step, scale, apart, near_, sphere[4]; };
struct Sample { float place[3], speed, force; uint32_t hits, pairs; };
struct Frame { float force, volume, least, speed; uint32_t hits, pairs; };

struct Block {
    Lattice lattice;
    Layer layers[2]; // the lower and the upper one
    std::span<const float> start = {}; // places to begin from, else those at rest
};
std::string problem(const Block& block); // empty when the block is sound; the others need a sound one
std::vector<Point> points(const Block& block);
std::vector<Rule> rules(const Block& block);
std::vector<uint32_t> groups(const Block& block);
std::vector<uint32_t> solids(const Block& block); // four points each
Control control(const Block& block);
// A step for each sphere {place, radius}, a sample for each point and step.
std::vector<Sample> run(const Block& block, std::span<const float> spheres);
std::vector<Frame> frames(const Block& block, std::span<const Sample> samples); // empty when a step went wild
} // namespace nemi::fledge::volume
