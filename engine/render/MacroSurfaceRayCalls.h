#pragma once
// Rays through reliefs and their receivers as Fledge takes them. Only for .cpp files that call Fledge.
#include "MacroFlat.h"
#include "MacroSurfaceRayTriangleReplay.h"
#include <cstring>
#include <optional>

namespace nemi::render::macro {
template <class To, class From> To same(const From& x) {
    static_assert(sizeof(To) == sizeof(From));
    To out;
    std::memcpy(static_cast<void*>(&out), &x, sizeof out);
    return out;
}
inline mat4 matrix(const ::mat4& m) { return same<mat4>(m); }

fl_arr_ReliefStep flatSteps(std::span<const SurfaceRayInstruction> code);
ReliefGraph flatGraph(const SurfaceRayProgram& p);
ReliefPatch flatPatch(const SurfaceRayTrianglePatch& p);
ReliefScale flatScale(const SurfaceRayProgram& p);
fl_arr_ReliefFace flatFaces(std::span<const SurfaceRayTriangleFacet> faces);

// Receivers for one call. What C++ owns becomes numbers from 1 on, in the order in which it is met: the same number is the same object.
struct FlatReceivers {
    std::vector<ReliefReceiver> all;
    std::vector<const SurfaceRayHistoryProof*> graphs, charts, patches, programs; // the first one with each number

    void add(const SurfaceRayHistoryProof& p, const mat4& world);
    void add(const TemporalReceiverSource& s);
    void add(std::span<const TemporalReceiverSource> list) {
        for (const auto& s : list) add(s);
    }
};
// An empty list of this thread, for the next call only: its memory is used again.
FlatReceivers& receivers();
} // namespace nemi::render::macro
