// Names, versions and files of replays through the headers that the editor uses.
#include "apps/editor/fledge/Names.h"
#include "apps/editor/fledge/Replays.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <stdexcept>

using namespace nemi::fledge;

template <class Call> static std::string error(Call call) {
    try {
        call();
    } catch (const std::runtime_error& e) {
        return e.what();
    }
    return {};
}

int main() {
    NEMI_TEST_CHECK(isName(NameKind::Plugin, "hospital-sdk") && !isName(NameKind::Plugin, "Hospital") && !isName(NameKind::Screen, ""));
    NEMI_TEST_CHECK(isName(NameKind::Page, "panel.html") && !isName(NameKind::Page, "../a.html"));
    NEMI_TEST_CHECK(versionFits("1.5.3", ">=1.0.0 <2.0.0") && !versionFits("2.0.0", ">=1.0.0 <2.0.0") && versionFits("1.5.3", {}));
    NEMI_TEST_CHECK(error([] { versionFits("1.5", {}); }) == "Invalid version");
    NEMI_TEST_CHECK(error([] { versionFits("1.5.3", "~1.0.0"); }) == "Invalid version");
    NEMI_TEST_CHECK(pluginTitle("hospital-sdk") == "Hospital SDK");
    NEMI_TEST_CHECK(meantName({"health", "speed"}, "helth") == "health" && meantName({}, "helth").empty());
    NEMI_TEST_CHECK(missingWords("types.*.health: number", {"heal", "health", "types.*"}) == std::vector<int32_t>{0});
    NEMI_TEST_CHECK(materialFileName("Red paint") == "content/materials/Red%20paint.material.json");

    using Files = std::vector<std::string>;
    NEMI_TEST_CHECK(replayFiles(ReplayText::Json, {}, R"({"a": ["content/b.png", "content/a.png"]})") == (Files{"content/a.png", "content/b.png"}));
    NEMI_TEST_CHECK(replayFiles(ReplayText::Obj, "content/m/a.obj", "mtllib ../a.mtl\nv 1 2 3\n") == Files{"content/a.mtl"});
    NEMI_TEST_CHECK(error([] { replayFiles(ReplayText::Mtl, "content/a.mtl", "map_Kd -s 1 a.png"); }) ==
                    "Unsupported MTL texture reference or options");
    NEMI_TEST_CHECK(replayWithNames(R"({"a": "content/a.png", "n": 1.50})", {{"content/a.png", "content/b.png"}}) ==
                    R"({"a":"content/b.png","n":1.50})");
    NEMI_TEST_CHECK(replayMixed(kReplayMixStart, "a") == 0xaf63dc4c8601ec8cull);
    NEMI_TEST_CHECK(error([] { checkReplayPath("content/../a"); }) == "Unsafe replay resource component");
    NEMI_TEST_CHECK(error([] { checkReplayPath("content/a.png"); }).empty());
    NEMI_TEST_CHECK(isReplayGuid("0123456789abcdef0123456789abcdef") && !isReplayGuid("0123"));
    const uint8_t head[20] = {'g', 'l', 'T', 'F', 2, 0, 0, 0, 40, 0, 0, 0, 16, 0, 0, 0, 'J', 'S', 'O', 'N'};
    NEMI_TEST_CHECK(replayGlbText(head, 40, 100) == 16 && !error([&] { replayGlbText(head, 41, 100); }).empty());
    std::puts("editor names: OK");
}
