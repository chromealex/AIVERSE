#include "engine/spine/SpineRender.h"

TEST(spine_portrait_components_preserve_tracks_and_retire_generations) {
    auto data = ckit::mini();
    World world;
    Entity id = world.create();
    world.add<spine::SpinePlayback>(id, spine::SpinePlayback{
        spine::Skeleton(data), spine::AnimationState(data), {}, {"mini.png"}, {}});
    std::vector<int> events;
    const auto* bones = world.get<spine::SpinePlayback>(id).pose.bones.data();
    {
        auto& playback = world.get<spine::SpinePlayback>(id);
        CHECK(playback.tracks.setAnimation(0, "wave", false));
        CHECK(!playback.tracks.setAnimation(0, "no such animation", false));
        spine::stepPlayback(playback, 0.5f, [&](const spine::TrackEvent& e) {
            if (e.type == spine::TrackEvent::Event) events.push_back(e.mark->intValue);
        });
        CHECK(!playback.list.vertices.empty());
    }
    const auto& view = world.get<spine::SpinePlayback>(id);
    CHECK(view.pose.bones.data() == bones && view.pose.data == data);
    CHECK(view.pagePaths.front() == "mini.png" && view.pose.data->pages.front().pma);
    const auto* vertices = view.list.vertices.data();
    CHECK(events == std::vector<int>{3});
    World copy = world;
    {
        // No listener is kept in the component: this step reports nothing to the first one.
        auto& playback = world.get<spine::SpinePlayback>(id);
        spine::stepPlayback(playback, 0.6f);
        CHECK(playback.list.vertices.data() == vertices);
        CHECK(playback.pose.bones.data() == bones);
    }
    CHECK(events == std::vector<int>{3});
    {
        // The copy kept its own tracks at 0.5 s: crossing 0.75 s fires the second event there only.
        std::vector<int> late;
        auto& playback = copy.get<spine::SpinePlayback>(id);
        spine::stepPlayback(playback, 0.3f, [&](const spine::TrackEvent& e) {
            if (e.type == spine::TrackEvent::Event) late.push_back(e.mark->intValue);
        });
        CHECK(late == std::vector<int>{7});
    }
    {
        auto& playback = world.get<spine::SpinePlayback>(id);
        CHECK(!playback.pose.setSkin("no such skin"));
        const auto bounds = playback.pose.bounds();
        CHECK(bounds[2] > bounds[0] && bounds[3] > bounds[1]);
        CHECK(playback.pose.bones.data() == bones);
    }
    world.destroy(id);
    Entity replacement = world.create();
    CHECK(world.alive(replacement) && !world.alive(id));
    CHECK(world.tryGetConst<spine::SpinePlayback>(id) == nullptr);
}
