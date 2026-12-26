#include "engine/scene/SceneRuntime.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
#include <memory>
#include <string>

using namespace nemi;
namespace sc = nemi::scene;

static void additiveAndReplacement() {
    World world;
    sc::SceneRuntime scenes(world);
    NEMI_TEST_CHECK(scenes.count() == 0);
    const sc::SceneId global = scenes.beginLoad("scenes/persistent", sc::LoadMode::Additive, true);
    const sc::SceneId town = scenes.beginLoad("scenes/town");
    NEMI_TEST_CHECK(global.valid() && town.valid() && global != town);
    NEMI_TEST_CHECK(scenes.activate(global));
    NEMI_TEST_CHECK(scenes.activate(town));

    Entity oldParent = scenes.createEntity(town);
    Entity foreignChild = scenes.createEntity(global);
    Entity noScene = world.create();
    NEMI_TEST_CHECK(scenes.ownerOf(noScene) == sc::SceneId{});
    SceneHierarchy graph;
    NEMI_TEST_CHECK(graph.attach(world, oldParent));
    NEMI_TEST_CHECK(graph.attach(world, foreignChild));
    NEMI_TEST_CHECK(graph.setParent(world, foreignChild, oldParent));
    graph.update(world);

    const sc::SceneId replacement = scenes.beginLoad("scenes/desert", sc::LoadMode::Replace);
    NEMI_TEST_CHECK(replacement.valid());
    NEMI_TEST_CHECK(!scenes.beginLoad("scenes/concurrent", sc::LoadMode::Replace).valid());
    Entity desert = scenes.createEntity(replacement);
    NEMI_TEST_CHECK(world.alive(oldParent)); // Do not drop the old scene while streaming.
    NEMI_TEST_CHECK(scenes.activate(replacement, &graph));
    NEMI_TEST_CHECK(!world.alive(oldParent) && world.alive(foreignChild));
    NEMI_TEST_CHECK(world.alive(noScene) && world.alive(desert));
    NEMI_TEST_CHECK(!world.has<Parent>(foreignChild)); // Cross-scene child promoted to root.
    NEMI_TEST_CHECK(!graph.contains(oldParent) && graph.contains(foreignChild));
    NEMI_TEST_CHECK(scenes.count() == 2);
    NEMI_TEST_CHECK(scenes.record(global) && scenes.record(replacement));
    NEMI_TEST_CHECK(!scenes.record(town));
    NEMI_TEST_CHECK(!scenes.activate(town));
    NEMI_TEST_CHECK(!scenes.adopt(replacement, foreignChild));
    NEMI_TEST_CHECK(scenes.transfer(foreignChild, replacement));
    NEMI_TEST_CHECK(scenes.ownerOf(foreignChild) == replacement);

    const sc::SceneId failed = scenes.beginLoad("scenes/broken", sc::LoadMode::Replace);
    Entity partial = scenes.createEntity(failed);
    NEMI_TEST_CHECK(world.alive(partial));
    NEMI_TEST_CHECK(scenes.cancel(failed, &graph));
    NEMI_TEST_CHECK(!world.alive(partial) && world.alive(desert));
    NEMI_TEST_CHECK(!scenes.activate(failed));
    const sc::SceneId next = scenes.beginLoad("scenes/next");
    NEMI_TEST_CHECK(next.value > failed.value); // No scene handle recycling.
    NEMI_TEST_CHECK(scenes.cancel(next, &graph));

    NEMI_TEST_CHECK(scenes.unload(replacement, &graph));
    NEMI_TEST_CHECK(!world.alive(desert) && !world.alive(foreignChild));
    NEMI_TEST_CHECK(world.alive(noScene));
    NEMI_TEST_CHECK(scenes.record(global) != nullptr);
    NEMI_TEST_CHECK(!scenes.unload(replacement));
}

static void cowRollback() {
    World world;
    sc::SceneRuntime scenes(world);
    const auto island = scenes.beginLoad("scenes/island");
    const Entity tree = scenes.createEntity(island);
    NEMI_TEST_CHECK(scenes.activate(island));
    world.enableCowSnapshots(true);
    const World before = world;

    const auto cave = scenes.beginLoad("scenes/cave");
    const Entity rock = scenes.createEntity(cave);
    NEMI_TEST_CHECK(scenes.activate(cave));
    NEMI_TEST_CHECK(scenes.unload(island));
    NEMI_TEST_CHECK(!world.alive(tree));
    NEMI_TEST_CHECK(world.alive(rock));

    world.copyFrom(before);
    NEMI_TEST_CHECK(world.alive(tree));
    NEMI_TEST_CHECK(!world.alive(rock));
    NEMI_TEST_CHECK(scenes.record(island) != nullptr);
    NEMI_TEST_CHECK(scenes.record(cave) == nullptr);
    NEMI_TEST_CHECK(scenes.ownerOf(tree) == island);
    NEMI_TEST_CHECK(scenes.count() == 1);
}

static void archiveRoundtrip() {
    sc::SceneState state;
    state.nextId = 3;
    state.pendingReplace = 2;
    state.scenes.emplace(1, sc::SceneRecord{"city", sc::ScenePhase::Active, false});
    state.scenes.emplace(2, sc::SceneRecord{"level2", sc::ScenePhase::Loading, false});
    std::string data;
    Archive write(&data);
    write(state);
    NEMI_TEST_CHECK(write.ok());
    sc::SceneState restored;
    Archive read(data);
    read(restored);
    NEMI_TEST_CHECK(read.ok() && read.remaining() == 0);
    NEMI_TEST_CHECK(restored.pendingReplace == 2);
    NEMI_TEST_CHECK(restored.scenes.at(1).asset == "city");
    NEMI_TEST_CHECK(restored.scenes.at(2).phase == sc::ScenePhase::Loading);
}

class NativeSceneModule final {
public:
    std::string name() const { return "scene-native-test"; }
    void setup(Simulation& sim, const Json&, const Json&) {
        sc::registerScenePersistence(sim);
        sc::SceneRuntime runtime(sim.world());
        const sc::SceneId scene = runtime.beginLoad("scenes/arena");
        NEMI_TEST_CHECK(scene.valid());
        Entity actor = runtime.createEntity(scene);
        NEMI_TEST_CHECK(actor.valid());
        NEMI_TEST_CHECK(runtime.activate(scene));
    }
    void applyCommand(Simulation&, const Command&) {}
    void hashState(Simulation&, Hasher&) {}
    bool serializeState(Simulation&, Archive&) { return true; }
    int result(Simulation&) { return 0; }
};

static void simulationPersistence() {
    Simulation original({777, 20, 0, true}, std::make_unique<NativeSceneModule>());
    original.setup(Json::object(), Json::object());
    sc::SceneRuntime runtime(original.world());
    NEMI_TEST_CHECK(runtime.count() == 1);
    const uint64_t checksum = original.checksum();
    const std::string serialized = original.serialize();
    NEMI_TEST_CHECK(!serialized.empty());

    SimSnapshot saved;
    original.saveState(saved);
    const auto pending = runtime.beginLoad("scenes/temporary", sc::LoadMode::Replace);
    const Entity temporary = runtime.createEntity(pending);
    NEMI_TEST_CHECK(runtime.cancel(pending));
    NEMI_TEST_CHECK(!original.world().alive(temporary));
    original.loadState(saved);
    NEMI_TEST_CHECK(original.checksum() == checksum && runtime.count() == 1);

    Simulation loaded({777, 20, 0, true}, std::make_unique<NativeSceneModule>());
    loaded.setup(Json::object(), Json::object());
    std::string error;
    NEMI_TEST_CHECK(loaded.deserialize(serialized, &error));
    NEMI_TEST_CHECK(loaded.checksum() == original.checksum());
    sc::SceneRuntime loadedScenes(loaded.world());
    NEMI_TEST_CHECK(loadedScenes.count() == 1);
}

int main() {
    additiveAndReplacement();
    cowRollback();
    archiveRoundtrip();
    simulationPersistence();
    std::cout << "PASS scene additive/replace/cancel, hierarchy, COW, binary persistence\n";
}
