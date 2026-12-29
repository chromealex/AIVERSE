#pragma once
// Figures that move as others, stand on uneven ground, talk, run along walls: figure_map.fdg, lipsync.fdg and traversal.fdg.
#include "engine/render/Animation.h"
#include <array>
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct FigurePair {
    int source = -1, target = -1;
    float scale = 1;
};
struct FigureChoice {
    bool places = true, sizes = false;
};
float figureRatio(render::float3 source, render::float3 target);
// `to` is the target at rest before. 0: done, 1: numbers that are not finite, 2: a size of nothing at the source.
int mapFigure(const render::Model& source, const render::Model& target, std::span<const FigurePair> pairs, FigureChoice choice, const render::Pose& from, render::Pose& to);
// The turns of all nodes in the space of the model.
std::vector<render::quat> figureTurns(const render::Model& model, const render::Pose& pose);
struct FigureRest {
    std::span<const render::quat> turns;
    std::span<const int> parents, order;
};
// The turns of a figure by those of another one; `sourceOf` has -1 for a node that follows none. `to` is at rest before.
void actFigure(const FigureRest& source, const FigureRest& target, std::span<const int> sourceOf, const render::Pose& from, render::Pose& to);

struct FigureLeg {
    int hip = -1, knee = -1, foot = -1;
};
// `heights`: the ground under each foot over the figure; becomes what the foot follows. Gives how far the hips go down.
float standFigure(const render::Model& model, render::Pose& pose, std::vector<render::mat4>& world, int hips, std::span<const FigureLeg> legs, std::span<float> heights,
                  float raise, float drop);

struct LipKey { // lipsync.MouthKey
    double time = 0, weight = 0; // seconds; 0 to 1
    int32_t mouth = 0;
};
struct LipRules { // lipsync.MouthSettings
    double frame, quiet, loud, noisy, bright, dark, gap, attack, release;
};
std::vector<LipKey> lipsFromSound(std::span<const float> sound, int rate, const LipRules& rules);
std::vector<LipKey> lipsFromText(std::string_view line, double seconds);
std::array<float, 6> lipsAt(std::span<const LipKey> keys, double time);

struct TraversalShow {
    float wall = 0, pull = 0, phase = 0, lift = 0;
};
TraversalShow traversalNext(const TraversalShow& show, int move, render::float3 velocity, float seconds);
render::float3 traversalBody(const TraversalShow& show); // turns about z and x, and how much wider a camera sees

} // namespace nemi::fledge
