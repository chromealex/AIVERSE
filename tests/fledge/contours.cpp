// Text and SVG as flat outlines (engine/fledge/Contours.h). The recorded results are those of the C++ that it took the
// place of; they leave out what sine and cosine take part in, which differ between systems. The first argument is the
// source folder of the engine.
#include "engine/fledge/Contours.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iterator>
using namespace nemi::fledge;

static int failures = 0;
static void check(bool ok, const std::string& what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what.c_str());
        ++failures;
    }
}

static void recorded(const std::string& what, const FlatOutlines& o, uint32_t wanted) {
    uint32_t hash = 2166136261u;
    const auto add = [&](uint32_t v) { hash = (hash ^ v) * 16777619u; };
    for (const auto& p : o.points) add(std::bit_cast<uint32_t>(p.x)), add(std::bit_cast<uint32_t>(p.y));
    for (uint32_t e : o.ends) add(e);
    if (hash != wanted) std::fprintf(stderr, "%s: 0x%08x %s\n", what.c_str(), hash, o.failure.c_str());
    check(o.failure.empty() && hash == wanted, what);
}

static FlatPoint corner(const FlatOutlines& o, bool high) {
    FlatPoint out{high ? -1e30f : 1e30f, high ? -1e30f : 1e30f};
    for (const auto& p : o.points)
        out = high ? FlatPoint{std::max(out.x, p.x), std::max(out.y, p.y)} : FlatPoint{std::min(out.x, p.x), std::min(out.y, p.y)};
    return out;
}

static bool near(float a, float b, float eps = 1e-4f) { return std::abs(a - b) <= eps; }

static void texts(const std::string& root) {
    std::ifstream in(root + "/third_party/fonts/inter/Inter-Regular.ttf", std::ios::binary);
    const std::string file((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    Font font;
    check(font.open(file), "the font opens");
    const auto draw = [&](const char* text, TextSide side) { return drawText(font, text, {.5f, .05f, 1.2f, side, .004f}); };
    recorded("letters", draw("AVg&8 To", TextSide::Left), 0x42e2efceu);
    recorded("lines", draw("Nemi\n\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82", TextSide::Middle), 0x2803c30eu);

    const auto h = draw("H", TextSide::Left);
    check(h.ends.size() == 1 && h.points.size() == 12 && near(corner(h, false).y, 0) && near(corner(h, true).y, .5f), "H has the size asked for");
    const auto o = draw("O", TextSide::Right);
    check(o.ends.size() == 2 && corner(o, true).x < 0, "O has a hole and ends at 0");
    const auto unknown = draw("a\xff \t\xf0\x9f\x98\x80", TextSide::Left);
    check(unknown.missing.size() == 1 + (font.glyph(0xfffd) == 0) && unknown.missing.back() == 0x1f600, "characters that the font has not");
    check(draw("", TextSide::Left).points.empty() && draw(" \n ", TextSide::Left).failure.empty(), "text without letters");
    check(!drawText(font, std::string(4096, '@'), {1, 0, 1, TextSide::Left, 1e-6f}).failure.empty(), "too many points are refused");
}

static SvgOutlines draw(const std::string& inside, float width = 0, float height = 0) {
    return drawSvg("<svg viewBox='0 0 100 100'>" + inside + "</svg>", width, height, .002f);
}

static void documents() {
    recorded("paths",
             draw("<path d='M10-20.5.5.5c1 2 3,4 5e1 6s-7 80 9 10ZM5 5H40v30h-9z'/><g transform='translate(3 4) scale(2,-1.5)'>"
                  "<path fill='red' d='M0 0Q10 20 30 0T60 0t9-9L60-40z'/></g><polygon transform='matrix(1 .5 0 1 7 7)' points='0,0 9,0 9 9'/>"),
             0xceb6b50du);
    const auto square = draw("<rect x='10' y='10' width='40' height='20'/>", 2);
    check(square.points.size() == 4 && near(corner(square, false).x, -1) && near(corner(square, true).x, 1) && near(corner(square, false).y, 0) &&
              near(corner(square, true).y, 1),
          "a rectangle gets the width asked for and stands on 0");
    const auto disc = draw("<circle r='5'/>");
    bool round = disc.points.size() >= 8;
    for (const auto& p : disc.points) round = round && near(std::hypot(p.x, p.y - .5f), .5f);
    check(round, "a circle is round");
    const auto arcs = draw("<path d='M0 0a5 5 0 1110 0 5 5 0 01-10 0z'/>");
    check(arcs.failure.empty() && near(corner(arcs, true).y, 1) && near(corner(arcs, true).x, .5f, 1e-2f), "flags of arcs without spaces");
    const auto turned = draw("<g transform='rotate(90 5 5)'><rect width='40' height='10'/></g>");
    check(near(corner(turned, true).x, .125f), "a turned rectangle stands upright");
    const auto softened = draw("<rect width='40' height='20' rx='5'/>");
    check(softened.points.size() > 12 && near(corner(softened, true).x, 1) && near(corner(softened, true).y, 1), "a rectangle with round corners");

    const auto left = draw("<!-- <rect> --><defs><rect width='900' height='1'/></defs><rect width='1' height='1'/><rect style='fill: none' width='9'/>"
                           "<line/><use/><text>a</text><image/><foreignObject/><g fill='none'><path d='bad'/><path fill='#fff' d='M0 0h1v1'/></g>"
                           "<g display='none'><path d='bad'/></g>");
    check(left.ends.size() == 2 && left.unfilled == 2 && left.lines == 1 && left.uses == 1 && left.texts == 1 && left.images == 1 &&
              left.foreignObjects == 1,
          "what is left out is counted");
}

static void broken() {
    const auto refused = [](const std::string& path, const char* why) {
        const auto o = draw("<path d='" + path + "'/>");
        check(o.failure.find(why) != std::string::npos && o.points.empty(), path.substr(0, 40) + ": " + why + " (" + o.failure + ")");
    };
    refused("5 5", "must start with a command");
    refused("M0 0 L5", "missing number after 'L'");
    refused("M0 0h9v9z 5", "missing command after 'Z'"); // the C++ never came back from this one
    refused("M0 0 a5 5 0 2 0 1 1", "bad arc arguments");
    refused("M0 0 X", "unsupported command 'X'");
    refused("M0 1e400", "out of range");
    refused("M0 1" + std::string(5000, '0'), "out of range");
    refused("M0 0", "no filled shapes");
    refused("M0 0h9h-4", "no area");
    recorded("tiny numbers are 0", draw("<path d='M0 1e-999999999999h.0000009e7V0" + std::string(4000, '0') + "9e0z'/>"), 0x972a7dbau);
    check(drawSvg("<html/>", 0, 0, .002f).failure.find("not an SVG") != std::string::npos, "another document");
    check(drawSvg("", 0, 0, .002f).failure.find("not an SVG") != std::string::npos, "an empty document");
    check(draw("<rect width='5").failure.find("unterminated") != std::string::npos, "a value without its end");
    std::string deep;
    for (int i = 0; i < 300; ++i) deep += "<g>";
    check(draw(deep).failure.find("nesting") != std::string::npos, "too deep");
    const std::string whole = "<svg><g transform='rotate(5)'><path d='M0 0h9v9a1 1 0 0 1 5 5z'/></g></svg>";
    for (size_t n = 0; n < whole.size(); ++n) drawSvg(whole.substr(0, n), 0, 0, .002f);
}

int main(int count, char** arguments) {
    texts(count > 1 ? arguments[1] : ".");
    documents();
    broken();
    std::printf("contours: %s\n", failures ? "FAILED" : "OK");
    return failures ? 1 : 0;
}
