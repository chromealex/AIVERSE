#pragma once
// Figures that move as others, stand on uneven ground, fall, talk, run along walls, and their bones by name: figure_map.fdg, figure_roles.fdg,
// figure_fall.fdg, root_track.fdg, lipsync.fdg and traversal.fdg. What Fledge refuses is a std::invalid_argument.
#include "engine/data/Json.h"
#include "engine/render/Animation.h"
#include <array>
#include <cstdint>
#include <map>
#include <span>
#include <string>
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

// Bones by name. A role is a number of figureRoleNames(), -1 is no bone.
const std::vector<std::string>& figureRoleNames();
std::string figurePath(const render::Model& model, int node); // "root/Hips/Head"
int figureFind(const render::Model& model, const std::string& path);
// The bone that a path, a name or a role in `paths` means: -1 none, -2 several.
int figureMeant(const render::Model& model, const std::map<std::string, std::string>& paths, const std::string& name);
std::string figureRoleOf(const render::Model& model, const std::map<std::string, std::string>& paths, int node);
std::vector<int> figureSuggested(const render::Model& model); // the bone of each role
Json figureProfile(const std::string& model, const std::vector<std::string>& paths); // a path for each role, or none
std::vector<std::string> figureProfilePaths(const Json& profile);
std::vector<int> figureAvatar(const render::Model& model, std::span<const int> roles, const std::vector<std::string>& paths); // the bone of each role
float figureGrowth(const render::Model& source, std::span<const int> sourceBones, const render::Model& target, std::span<const int> targetBones); // how much taller
std::vector<FigurePair> figurePairs(const render::Model& source, const render::Model& target, const std::map<std::string, std::string>& newPaths);

struct FallOptions {
    float thickness, density, friction, limit;
    int32_t group, ticks, steps;
};
struct FallenBody {
    render::quat turn;
    render::float3 place;
    int32_t solid = -1;
};
struct FigureFall {
    Json scene;
    std::vector<int> roles;             // of the solids, "bone_" and this is the name of one
    std::vector<render::mat4> toBone;
};
FigureFall figureFall(const render::Model& model, std::span<const int> bones, const render::mat4& toWorld, const FallOptions& options);
// `nodes` and `toBone` have a row for each solid.
void figureLie(const render::Model& model, render::Pose& pose, std::span<const int> nodes, std::span<const render::mat4> toBone, std::span<const FallenBody> bodies, const render::mat4& toWorld);

struct RootStep { // how a figure moves in a tick
    render::quat turn;
    render::float3 place;
};
struct RootTrackHead {
    int64_t id = 0;
    int32_t rate = 0, steps = 0;
    bool loop = false;
};
std::vector<int64_t> rootTrackSteps(std::span<const RootStep> moved); // x, y, z, part of a turn in 65536ths
Json rootTrackDocument(std::span<const RootTrackHead> clips, std::span<const int64_t> numbers);
std::vector<int64_t> rootTrackRead(const Json& document); // id, rate, loop, count and its steps for each clip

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
