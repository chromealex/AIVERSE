// What a build says about its pack (apps/editor/fledge/BuildReport.h).
#include "apps/editor/fledge/BuildReport.h"
#include <cstdio>
using namespace nemi::fledge;

static int failed = 0;
static void check(bool ok, const char* what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failed;
}
static bool has(const std::string& all, const char* part) { return all.find(part) != std::string::npos; }

int main() {
    AtlasReport atlas;
    check(has(atlasText(atlas), "выключены") && has(atlasJson(atlas), "\"enabled\":false"), "no atlas");
    atlas.enabled = true;
    check(has(atlasText(atlas), "нет подходящих"), "nothing for an atlas");
    atlas.profile = "web", atlas.largestPage = 2048, atlas.textures = 12, atlas.pages = 1, atlas.used = 1, atlas.area = 8;
    atlas.source = 3 << 20, atlas.made = 1 << 20, atlas.gpuBefore = 2048;
    atlas.groups.push_back({"ui", 12, 11, 1, 1, 2});
    for (int i = 0; i < 12; ++i) atlas.leftOut.push_back({"big" + std::to_string(i) + ".png", "too large", i ? -1 : 512});
    const std::string text = atlasText(atlas), json = atlasJson(atlas);
    check(has(text, "12 текстур -> 1 стр., заполнение 12.5%, дубликатов 0\n") && has(text, "было 3.0 MB -> стало 1.0 MB (экономия 2.0 MB)\n"), "the texts");
    check(has(text, "  группа ui                 12 текстур (11 уник.) -> 1 стр., 50.0%\n") && has(text, "  ... ещё 2 не в атласе\n"), "groups and pictures");
    check(has(json, "\"bytesSaved\":2097152,") && has(json, "\"occupancyPercent\":50}") && has(json, "\"reason\":\"too large\",\"fixMaxSize\":512},"), "the document");

    SplitReport split{1024, 4096, 2048, {{"content.001.rpkc", "ab", 3072, 7}}, {}};
    check(has(splitText(split, "0f"), "докачка 1 част. (до 2.0 KB), всего 4.0 KB\n  content.001.rpkc  3.0 KB, файлов 7\nВНИМАНИЕ"), "parts without an address");
    split.sources = {"https://a/", "https://b/"};
    check(has(splitText(split, "0f"), "по адресу: https://a/ https://b/  ({hash} = 0f)\n"), "parts with addresses");

    PackReport pack;
    pack.files = {{"a", 10, 2, true, false}, {"b", 10, 9, false, true}};
    pack.changed = {{"c.png", "resize", 5, 4}};
    pack.whole = 20, pack.packed = 11, pack.copies = 1, pack.target = "android", pack.level = 9;
    const std::string whole = packJson(pack, atlas, &split);
    const size_t big = whole.find("\"b\""), small = whole.find("\"a\"");
    check(big < small && has(whole, "\"entries\": 2,") && has(whole, "\"duplicate\": true"), "the largest first");
    check(has(whole, "\"target\": \"android\"") && has(whole, "\"split\": {") && !has(packJson(pack, atlas, nullptr), "\"split\""), "with and without parts");
    if (!failed) std::puts("ok");
    return failed != 0;
}
