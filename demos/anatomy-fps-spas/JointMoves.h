#pragma once
// Puts the moves of fledge/poses.fdg on a pose.
#include "Called.h"
#include "engine/render/Animation.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace nemi::demo::anatomy_fps {

// The nodes of the joints that a "person" or "machine" has, in the order of poses.fdg; -1 for those that the model lacks.
class JointRig {
public:
    void bind(const render::Model& model, const char* who) {
        nodes_.clear();
        for (const std::string& names : called::lines(nemi_anatomy_joints(called::given(who)))) nodes_.push_back(called::findNode(model, names));
    }
    int operator[](int64_t joint) const { return joint >= 0 && size_t(joint) < nodes_.size() ? nodes_[size_t(joint)] : -1; }

private:
    std::vector<int> nodes_;
};

struct JointMoves {
    // Directions are those of the model, so a move means the same for every rig, however its bones are turned.
    static void apply(const render::Model& model, const JointRig& rig, const fl_arr_AnatomyMove& moves, render::Pose& pose) {
        using namespace render;
        std::vector<mat4> world;
        for (int64_t i = 0; i < moves.len; ++i) {
            const AnatomyMove& move = moves.ptr[i];
            const int node = rig[move.joint];
            if (node < 0 || size_t(node) >= pose.size()) continue;
            const float3 by{move.x, move.y, move.z};
            if (move.kind == 0) {
                world.clear();
                const quat parent = parentTurn(model, node);
                const quat back{-parent.x, -parent.y, -parent.z, parent.w};
                pose[size_t(node)].r = qnormalize(back * quat::axisAngle(by, move.angle) * parent * pose[size_t(node)].r);
            } else if (move.kind == 1) {
                world.clear();
                const int parent = model.nodes[size_t(node)].parent;
                const bool known = parent >= 0 && size_t(parent) < model.bindWorld.size();
                pose[size_t(node)].t += (known ? model.bindWorld[size_t(parent)] : mat4::identity()).inverse().transformDir(by);
            } else {
                const int knee = rig[move.joint + 2], foot = rig[move.joint + 4];
                if (knee < 0 || foot < 0 || size_t(foot) >= model.bindWorld.size()) continue;
                if (world.empty()) worldMatrices(model, pose, world);
                const float* bound = model.bindWorld[size_t(foot)].m;
                const float* now = world[size_t(foot)].m;
                float3 place{bound[12], bound[13], bound[14]};
                if (move.kind != 2) place = {now[12], move.kind == 4 ? bound[13] : std::max(0.0f, now[13]), now[14]};
                solveTwoBoneIK(model, pose, world, node, knee, foot, place, place + by, move.angle);
            }
        }
    }

private:
    static render::quat parentTurn(const render::Model& model, int node) {
        const int parent = model.nodes[size_t(node)].parent;
        return parent >= 0 && size_t(parent) < model.bindWorld.size() ? render::rotationOf(model.bindWorld[size_t(parent)]) : render::quat{};
    }
};

} // namespace nemi::demo::anatomy_fps
