#include "apps/editor/EditorSceneNodes.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <iostream>

int main() {
    using namespace nemi;
    editor::MapDoc map;
    editor::DocEntity placed;
    placed.id = "alpha";
    placed.type = "tower";
    placed.x = 4.25f;
    placed.z = -2.5f;
    map.data.entities.push_back(placed);
    auto nodes = editor::enumerateDocumentSceneNodes(map);
    NEMI_TEST_CHECK(nodes.size() == 1);
    NEMI_TEST_CHECK(nodes[0].ref.source == editor::DocumentEntityRef::Source::MapEntity);
    NEMI_TEST_CHECK(nodes[0].label == "tower #alpha");
    NEMI_TEST_CHECK(nodes[0].hasPosition && std::abs(nodes[0].position.x - 4.25) < .0001);

    map.data.extra = Json::parse(R"({
        "colliders":[{"min":[0,1,2],"max":[10,11,12]}],
        "spawns":[[2,3,4]]
    })"); map.data.worldSpace = true;
    nodes = editor::enumerateDocumentSceneNodes(map);
    NEMI_TEST_CHECK(nodes.size() == 2);
    NEMI_TEST_CHECK(nodes[0].ref.source == editor::DocumentEntityRef::Source::ActorCollider);
    NEMI_TEST_CHECK(nodes[0].group == "Colliders" && nodes[0].hasPosition);
    NEMI_TEST_CHECK(std::abs(nodes[0].position.x - 5.0) < .0001);
    NEMI_TEST_CHECK(nodes[1].ref.source == editor::DocumentEntityRef::Source::ActorSpawn);
    NEMI_TEST_CHECK(nodes[1].hasPosition && nodes[1].position.y == 3);
    editor::DocumentTransform target = nodes[1].position;
    target.x = 7; target.y = 9;
    NEMI_TEST_CHECK(editor::setDocumentPosition(map,nodes[1].ref,target));
    editor::DocumentTransform read{};
    NEMI_TEST_CHECK(editor::readDocumentTransform(map,nodes[1].ref,read));
    NEMI_TEST_CHECK(read.x == 7 && read.y == 9 && read.z == 4);

    // AABB collider transforms preserve half-extents through the shared adapter.
    const auto collider=nodes[0].ref;
    NEMI_TEST_CHECK(editor::setDocumentPosition(map,collider,{8,7,6}));
    NEMI_TEST_CHECK(editor::readDocumentTransform(map,collider,read));
    NEMI_TEST_CHECK(read.x == 8 && read.y == 7 && read.z == 6);
    NEMI_TEST_CHECK(map.data.extra["colliders"][0]["min"][0].toDouble() == 3);
    NEMI_TEST_CHECK(map.data.extra["colliders"][0]["max"][0].toDouble() == 13);
    std::cout << "Studio scene node contract PASS\n";
    return 0;
}
