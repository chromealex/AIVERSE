// For the .cpp files that call the pose code in Fledge: the types of the engine as those of the library.
#pragma once
#include "Animation.h"
#include "engine/fledge/Call.h"

namespace nemi::render {
using namespace fledge::detail;
using fledge::detail::given;

struct PackedChannels {
    std::vector<ClipTrack> tracks;
    std::vector<float> numbers;
};

static_assert(sizeof(NodePose) == sizeof(Row) && offsetof(NodePose, r) == offsetof(Row, turn) && offsetof(NodePose, s) == offsetof(Row, size) &&
              offsetof(NodePose, w) == offsetof(Row, bends));
static_assert(sizeof(mat4) == sizeof(::mat4) && alignof(mat4) >= alignof(::mat4));
static_assert(int(AnimChannel::Translation) == Path_Place && int(AnimChannel::Rotation) == Path_Turn && int(AnimChannel::Scale) == Path_Size &&
              int(AnimChannel::Weights) == Path_Bend);
static_assert(int(AnimChannel::Step) == Join_Steps && int(AnimChannel::Linear) == Join_Lines && int(AnimChannel::CubicSpline) == Join_Curves);

inline fl_arr_f32 numbers(std::span<const NodePose> pose) {
    return {const_cast<float*>(reinterpret_cast<const float*>(pose.data())), int64_t(pose.size() * (sizeof(NodePose) / sizeof(float)))};
}

inline ::mat4 given(const mat4& m) {
    ::mat4 out;
    std::memcpy(&out, &m, sizeof out);
    return out;
}

inline vec3 given(float3 v) { return {v.x, v.y, v.z}; }

// The values of a clip once more, in threes and in fours.
inline fl_arr_vec3 threes(std::span<const float> list) {
    return {reinterpret_cast<vec3*>(const_cast<float*>(list.data())), int64_t(list.size() / 3)};
}

inline fl_arr_vec4 fours(std::span<const float> list) {
    return {reinterpret_cast<vec4*>(const_cast<float*>(list.data())), int64_t(list.size() / 4)};
}

inline fl_arr_int whole(std::span<const int> list) {
    return {const_cast<int*>(list.data()), int64_t(list.size())};
}

// The channels of a clip in one piece (AnimClip::packed).
PackedChannels packed(const AnimClip& clip);

// What a clip plays from: what it was packed to before, or `made`, which this fills then.
inline const PackedChannels& channelsOf(const AnimClip& clip, PackedChannels& made) {
    if (const PackedChannels* ready = clip.packed.get()) return *ready;
    made = packed(clip);
    return made;
}

inline fl_arr_Row rows(std::span<const NodePose> pose) { return items(pose); }
} // namespace nemi::render
