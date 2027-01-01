// Files of a build and a pack in parts (apps/editor/fledge/BuildFiles.h, BuildSettings.h). tests/build and tests/webgpu have the rest.
#include "apps/editor/fledge/BuildFiles.h"
#include "apps/editor/fledge/BuildSettings.h"
#include <cstdio>
#include <stdexcept>
using namespace nemi::fledge;
using Texts = std::vector<std::string>;

static int failed = 0;
static void check(bool ok, const char* what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failed;
}
template <class Call> static std::string refusal(Call call) {
    try {
        call();
    } catch (const std::runtime_error& e) {
        return e.what();
    }
    return "";
}

int main() {
    const std::string game = R"({"icon":"i.png","packaging":{"split":true,"chunkSize":"1.5MB","base":["a/*"],"order":["maps/*"],
        "files":[{"match":"art/*","maxSize":512,"compress":"astc4x4","normalMap":true},{"match":"*.png","level":3}],
        "targets":{"web":{"files":[{"match":"art/big*","exclude":true}],"baseSize":2048,"sources":["https://x/"]}}}})";
    const auto orders = fileOrders(game, "web", {"art/big.png", "art/a.png", "art/sheet.png", "b.png", "c.txt"}, {"art/sheet.png"});
    check(orders.size() == 5 && orders[0].excluded && !orders[1].excluded, "a rule of the target comes first");
    check(orders[1].resize && orders[1].block == 4 && !orders[1].srgb && orders[1].mipmaps && orders[1].level == 3, "each key from the first rule");
    check(orders[2].fixed && !orders[2].resize && !orders[2].block, "sheets keep their size");
    check(!orders[3].resize && orders[3].level == 3 && orders[4].level == -1, "others");
    const auto size = orderedSize(2048, 100, orders[1]);
    check(size.w == 512 && size.h == 25, "size");
    check(fileOrders("{}", "web", {"a"}, {}).empty(), "no rules");
    check(refusal([] { fileOrders(R"({"packaging":{"files":[{"match":"x","compress":"dxt"}]}})", "web", {}, {}); }) ==
              "packaging.files: \"compress\" is astc4x4, astc6x6 or none (x)", "a wrong rule");

    check(splitsPack(game, "web", {}) && !splitsPack(game, "web", {"", "", "", 0, -1}) && !splitsPack("{}", "web", {}), "split or not");
    const auto s = packSplit(game, "web", {"", "", "1 GB", -1, 1}, {"s.png"}, {"maps/a.json"});
    check(s.chunk == 1572864 && s.base == 2048 && s.total == 1ull << 30 && s.fill, "sizes");
    check(s.first == Texts{"game.json", "audio.json", "lang/*", "ui/*", "engine/*", "_atlas/*", "rules.json", "i.png", "s.png", "maps/a.json", "a/*"} &&
              s.order == Texts{"maps/*", "*.json"} && s.sources == Texts{"https://x/"}, "lists");
    check(s.key == packSplit(game, "web", {"", "", "1024MB", 1, 1}, {"s.png"}, {"maps/a.json"}).key, "key");
    check(refusal([&] { packSplit(game, "web", {"5 pigs", "", "", -1, -1}, {}, {}); }).find("--chunk-size: ") == 0, "a wrong size");

    check(namedFiles(R"({"tiles":{"tileset":"t.json"}})", Names::TilesetOfMap) == Texts{"t.json"} && namedFiles("{", Names::AtlasOfTileset).empty() &&
              namedFiles(R"({"types":{"a":{"sprite":{"sheet":"a.png"}},"b":1}})", Names::SheetsOfRules) == Texts{"a.png"}, "names in documents");
    check(isNotice("LICENSE") && isNotice("ofl.txt") && isNotice("Notice-x") && !isNotice("licensed"), "licenses");
    for (const bool release : {false, true}) {
        const auto xml = bridgeNetworkSecurityXml(release);
        const auto comment = xml.substr(xml.find("<!--") + 4, xml.find("-->") - xml.find("<!--") - 4);
        check(comment.find("--") == std::string::npos && (xml.find("<base-config>") != std::string::npos) == release, "network security");
    }
    std::printf("%d failed\n", failed);
    return failed != 0;
}
