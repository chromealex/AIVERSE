// Links between the files of a project (AssetLinks.h): paths in models, moves, documents that name files, what leads on to what.
#include "apps/editor/fledge/AssetLinks.h"
#include "tests/TestCheck.h"
#include <stdexcept>
using namespace nemi::fledge;

int main() {
    // paths
    const std::string ship = "content/Pack/ship.gltf";
    NEMI_TEST_CHECK(linkedPath(LinkKind::Gltf, ship, "../t%20x.png") == "content/t x.png");
    NEMI_TEST_CHECK(linkedPath(LinkKind::Gltf, ship, "../../secret.png").empty());
    NEMI_TEST_CHECK(linkedPath(LinkKind::Gltf, ship, "https://a/b.png").empty());
    NEMI_TEST_CHECK(linkedPath(LinkKind::Obj, "content/Pack/ship.obj", "tex/a.png") == "content/Pack/tex/a.png");
    NEMI_TEST_CHECK(linkTo(LinkKind::Gltf, ship, "content/t x.png") == "../t%20x.png");
    NEMI_TEST_CHECK(linkTo(LinkKind::Obj, "content/Pack/ship.obj", "content/a.png") == "../a.png");

    // moves
    const AssetLink link[] = {{LinkKind::Gltf, ship, "content/Pack/tex.png", "tex.png"}};
    const auto stays = [&](const FileMove& move) { return linksStay(link, {&move, 1})[0] != 0; };
    NEMI_TEST_CHECK(stays({"content/Pack", "content/New", true}));
    NEMI_TEST_CHECK(stays({ship, "content/Pack/other.gltf", false}));
    NEMI_TEST_CHECK(!stays({"content/Pack/tex.png", "content/Pack/b.png", false}));
    const FileMove away[] = {{"content/Pack/tex.png", "content/b.png", false}};
    const int32_t free[] = {1};
    const auto broken = brokenLinks(link, away, free, away, true);
    NEMI_TEST_CHECK(broken.size() == 1 && broken[0].link == 0);
    NEMI_TEST_CHECK(broken[0].bits == (BrokenLink::kTargetMoves | BrokenLink::kTouched));

    // models
    const auto model = gltfLinks(ship, R"({"buffers":[{"uri":"m.bin"},{"uri":"data:,a"},{}],"images":[{"uri":"../a.png"}]})");
    NEMI_TEST_CHECK(model.links.size() == 3 && model.inside == 1);
    NEMI_TEST_CHECK(model.links[2].field == "/images/0/uri" && model.links[2].path == "content/a.png");
    bool named = false;
    try { gltfLinks(ship, "{", "ship.gltf: "); } catch (const std::runtime_error& e) { named = std::string_view(e.what()).starts_with("ship.gltf: "); }
    NEMI_TEST_CHECK(named);
    const auto libraries = wavefrontLinks("v 1 2 3\nmtllib ship.mtl\n", true);
    NEMI_TEST_CHECK(libraries.size() == 1 && libraries[0].line == "2" && libraries[0].name == "ship.mtl");
    const auto pictures = wavefrontLinks("newmtl a\n map_Kd t.png\r\n", false);
    NEMI_TEST_CHECK(pictures.size() == 1 && pictures[0].key == "map_Kd" && pictures[0].name == "t.png");

    // documents
    JoinedDocuments documents;
    documents.add(R"({"a":["nothing"]})");
    documents.add(R"({"model":"Pack/ship.gltf","x/y":[0,"content/lost.png"]})", "maps/b.json");
    const std::pair<std::string, bool> asked[] = {{"Pack/ship", false}, {"Pack", true}};
    NEMI_TEST_CHECK((documents.firstNamed(asked) == std::pair(1, 1)));
    NEMI_TEST_CHECK((documents.firstNamed({asked, 1}) == std::pair(-1, -1)));
    const std::string_view files[] = {ship};
    const auto places = documents.candidates(files, 10);
    NEMI_TEST_CHECK(places.size() == 2 && places[0].path == ship && places[0].document == 1);
    NEMI_TEST_CHECK(places[1].pointer == "/x~1y/1" && places[1].path == "content/lost.png");

    // what leads on
    const AssetLink graph[] = {{LinkKind::Gltf, "content/a", "content/b", "b"}, {LinkKind::Gltf, "content/b", "content/a", "a"},
                               {LinkKind::Other, "maps/m.json", "content/a", ""}};
    const auto on = reachedLinks(graph, "content/a", false, false, 16);
    NEMI_TEST_CHECK(on.size() == 2 && on[0].link == 0 && on[0].depth == 1 && on[1].depth == 2 && on[1].cycle);
    NEMI_TEST_CHECK(reachedLinks(graph, "content/a", false, true, 1).size() == 2);
}
