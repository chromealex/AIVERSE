// Spine 2D skeletons: the setup from the editor's JSON (4.0, 4.1; .skel through tools/importers/spine/skel2json.py) and a texture atlas, a
// pose of it, animations in tracks and the triangles to draw. No GPU and no simulation: presentation only.
//
//   auto data = spine::readSkeleton(json, atlasText);
//   spine::Skeleton sk(data);  spine::AnimationState st(data);
//   st.setAnimation(0, "idle", true);
//   every frame: st.play(sk, list, dt);
//
// The code is Fledge: engine/fledge/spine_rig.fdg (what is read and what is not), spine_pose.fdg, spine_play.fdg. The rows here are those of the
// Fledge structs, which read and write them in place, so poses and tracks are plain data that components keep and copy.
#pragma once
#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace nemi::spine {

enum class BlendMode : int32_t { Normal, Additive, Multiply, Screen };

struct Bone {
    float x, y, rotation, scaleX, scaleY, shearX, shearY;           // its own
    float ax, ay, arotation, ascaleX, ascaleY, ashearX, ashearY;    // with the constraints
    float a, b, c, d, worldX, worldY;                               // axes and place in the world
    int32_t active;
    int32_t kept;                                                   // for spine_pose.fdg, with the next four
    float ownA, ownB, ownC, ownD;
};

struct Slot {
    float r, g, b, a;
    int32_t part;    // -1: shows nothing
    int32_t moved;   // of its points in Skeleton::moved, 0: they are where they were at first
};

struct DrawVertex { float x, y, u, v; uint32_t color; };   // RGBA8 (r in the low byte), straight alpha
struct DrawBatch { int32_t page; BlendMode blend; uint32_t firstIndex, indexCount, baseVertex; };
struct DrawList {
    std::vector<DrawVertex> vertices;
    std::vector<uint16_t> indices;   // relative to baseVertex of the batch
    std::vector<DrawBatch> batches;
};

struct AtlasPage {
    std::string name;   // image file, relative to the atlas file
    int32_t width = 0, height = 0;
    bool pma = false, linear = true;
};

struct Mark {   // an event at a time of an animation
    std::string name, string;
    int32_t intValue = 0;
    float floatValue = 0;
};

struct Rows;   // the setup as rows (SpineSkeleton.cpp)
struct SkeletonData {
    std::shared_ptr<const Rows> rows;
    std::string name;
    std::vector<std::string> bones, slots, skins, animations, warnings;
    std::vector<AtlasPage> pages;
    std::vector<Mark> marks;
    float frame[4] = {};   // left, bottom, right, top as the editor saw it, often stale
};

// Throws std::runtime_error with a readable message. `scale`: times every length.
std::shared_ptr<SkeletonData> readSkeleton(const std::string& json, const std::string& atlas, float scale = 1);

struct Skeleton {
    Skeleton() = default;
    explicit Skeleton(std::shared_ptr<const SkeletonData> data);   // the setup pose with the first skin

    std::shared_ptr<const SkeletonData> data;
    std::vector<Bone> bones;
    std::vector<Slot> slots;
    std::vector<int32_t> drawOrder;   // slots, back to front
    std::vector<float> limbs;         // what tracks change of constraints: 5 numbers for each IK, 6 for a transform, 5 for a path
    std::vector<float> moved;         // points that tracks moved
    struct Root { float x = 0, y = 0, scaleX = 1, scaleY = 1, r = 1, g = 1, b = 1, a = 1; } root;   // skeleton space: x right, y up
    int32_t skin = 0;

    bool setSkin(const std::string& name);   // false: no such skin (keeps the current one)
    void setBonesToSetupPose();
    void setSlotsToSetupPose();
    void updateWorldTransform();
    std::vector<float> worldVertices(int slot) const;   // x and y of what the slot draws, empty for nothing
    std::array<float, 4> bounds() const;                // left, bottom, right, top of all that is drawn
    void buildDrawList(DrawList& out) const;            // one batch for neighbours with the same page and blending
    int findBone(const std::string& name) const;
    int findSlot(const std::string& name) const;
};

struct TrackEvent {
    enum Type { Start, Complete, End, Event } type = Event;
    int track = 0;
    const std::string& animation;
    const Mark* mark = nullptr;   // Event
};
using TrackListener = std::function<void(const TrackEvent&)>;

// Up to 16 tracks, a later one over the ones before.
struct AnimationState {
    struct Track {
        int32_t motion = -2, loops = 0, started = 0, completed = 0, from = -1, fromLoops = 0, fading = 0;
        float time = 0, last = -1, fromTime = 0, mixed = 0, mixLong = 0;
    };
    struct Next { int32_t track, motion, loops; float delay; };
    struct Mix { int32_t from, to; float seconds; };

    AnimationState() = default;
    explicit AnimationState(std::shared_ptr<const SkeletonData> of) : data(std::move(of)) {}

    std::shared_ptr<const SkeletonData> data;
    float defaultMix = 0.2f, timeScale = 1;
    std::vector<Track> tracks;   // up to the last one that was used
    std::vector<Next> queue;
    std::vector<Mix> mixes;

    void setMix(const std::string& from, const std::string& to, float seconds);
    // What a call ends is told to its listener. false: unknown animation (nothing changes)
    bool setAnimation(int track, const std::string& name, bool loop, const TrackListener& listener = {});
    // Plays after the current one: delay <= 0 = when the current one ends (minus the mix), > 0 = seconds after it started.
    bool addAnimation(int track, const std::string& name, bool loop, float delay = 0);
    void setEmptyAnimation(int track, float mix, const TrackListener& listener = {});   // fades the track out
    void clearTrack(int track);
    void clearTracks();
    std::string current(int track) const;   // "" = none
    float trackTime(int track) const;
    bool finished(int track) const;         // an animation that does not loop reached its end, or there is none
    void update(float dt, const TrackListener& listener = {});
    void apply(Skeleton& sk) const;         // the setup pose and every track over it
    // A frame in one call: update, apply, updateWorldTransform, buildDrawList. The listener hears at the end what happened, so it may change
    // the tracks for the next frame.
    void play(Skeleton& sk, DrawList& out, float dt, const TrackListener& listener = {});

private:
    bool has(int track) const { return track >= 0 && size_t(track) < tracks.size(); }
    void run(int task, int track, int motion, bool loop, float seconds, const TrackListener& listener);
    void go(Skeleton& sk, DrawList* out, float dt, int parts, const TrackListener& listener);
};

// Column-major orthographic mvp that puts `bounds` (with `pad` pixels) into a width x height viewport, keeping the aspect (UI portraits,
// previews). flipY: draw upside down (GL render targets shown by the UI).
void fitMatrix(const float bounds[4], int width, int height, float pad, bool flipY, float out[16]);

} // namespace nemi::spine
