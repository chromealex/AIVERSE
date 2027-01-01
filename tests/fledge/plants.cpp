// Leaves, sprigs, grass, close-ups, far plants and rocks look as the C++ drew them that Fledge took the place of: the numbers are from
// that C++. Pictures and meshes are compared by sums, because the last bit of a sine is another one on each system; rocks are whole
// numbers and must be the same everywhere.
#include "engine/world/TerraWeaveGrassTuft.h"
#include "engine/world/TerraWeavePlantImpostor.h"
#include "engine/world/TerraWeavePlantMacro.h"
#include "engine/world/TerraWeaveRocks.h"
#include <cmath>
#include <cstdio>
#include <map>
#include <string>
using namespace nemi::terraweave;

static std::map<std::string, double> made;

static double sum(const std::vector<uint8_t>& bytes) {
    double out = 0;
    for (const uint8_t b : bytes) out += b;
    return out;
}
static void add(const std::string& name, const SprigAtlas& a) {
    made[name + " colour"] = sum(a.colour);
    made[name + " normal"] = sum(a.normal);
    made[name + " surface"] = sum(a.surface);
}
static void add(const std::string& name, const ArborMesh& m) {
    double place = 0, normal = 0, picture = 0;
    for (const auto& v : m.vertices) {
        place += std::hypot(v.x, v.z) + v.y;
        normal += std::abs(v.nx) + v.ny + std::abs(v.nz);
        picture += v.u + v.v + double(v.color & 255) + double(v.color >> 8 & 255) + double(v.color >> 24) + v.material;
    }
    made[name + " corners"] = double(m.indices.size());
    made[name + " place"] = place;
    made[name + " normal"] = normal;
    made[name + " picture"] = picture;
}

static void leaves() {
    for (const std::string species : {"oak", "maple", "chestnut", "acacia", "spruce", "palm", "apple"}) {
        const auto sprig = makeSprig(species, 98), bough = makeBough(species, 99, 4, .8f);
        made[species + " size"] = sprig.sizeCm;
        made[species + " bough"] = bough.sizeCm;
        SprigAtlas a(128);
        paintSprig(a, sprig, {0, 0, 64, 128}, sprig.sizeCm, 2);
        // The old C++ took the skin of an acacia leaflet a little off its edge.
        if (species != "acacia") add(species, a);
        else made[species + " cover"] = [&] { double n = 0; for (size_t i = 3; i < a.colour.size(); i += 4) n += a.colour[i]; return n; }();
        add(species + " mesh", sprigMacroMesh(sprig));
        SprigAtlas sheet(64);
        paintLeafSheet(sheet, sprig, 0, 32);
        paintLeafSheet(sheet, sprig, 32, 64);
        add(species + " sheet", sheet);
        if (species == "oak") {
            bleedSprigAtlas(a);
            add("filled", a);
            SprigAtlas far(128);
            const auto p = bakePlantImpostor(sprigMacroMesh(sprig), a, 128, 4);
            add("far", p.pictures);
            made["far radius"] = p.radius;
            made["far cover"] = p.topCover;
            made["far light"] = p.topLight;
        }
    }
    const auto d = impostorDirection(1, 2, 5);
    made["direction"] = d[0] + 10 * d[1] + 100 * d[2];
}

static void skins() {
    for (const bool blade : {false, true}) {
        SprigAtlas a(64);
        paintLeafMicro(a, blade);
        add(blade ? "blade skin" : "leaf skin", a);
    }
    SprigAtlas rough(64), smooth(64), palm(64);
    paintBarkMicro(rough, 1);
    paintBarkMicro(smooth, .1f, 11);
    paintPalmBark(palm, 60, 8, 11);
    add("rough bark", rough);
    add("smooth bark", smooth);
    add("palm bark", palm);
    std::vector<uint8_t> colour, surface;
    colourBark(rough, kPalmWood, colour, surface);
    made["bark colour"] = sum(colour);
    made["bark surface"] = sum(surface);
}

static void grass() {
    for (const std::string name : {"savanna-tussock", "savanna-plume", "sedge", "plantain", "daisy", "meadow-flower"})
        for (const int level : {-2, 0, 2}) add(name + " " + std::to_string(level), buildGrassTuft(*findGrassTuft(name), 9, grassTuftTier(level)));
    SprigAtlas a(64);
    paintGrassAtlas(a, "daisy", 4, 1);
    add("grass", a);
}

static void rocks() {
    RockScatterSettings s;
    s.seed = 77;
    uint64_t digest = 0;
    const auto found = scatterRocks({-60000, -50000, 40000, 70000}, s,
        [](int64_t x, int64_t z) -> std::optional<int32_t> {
            if ((x ^ z) % 97 == 0) return {};
            return int32_t((x * 3 + z * 5) / 11 + x % 50);
        },
        [](const RockInstance& r) { return r.key % 5 != 0; });
    for (const auto& r : found)
        for (const uint64_t v : {r.key, uint64_t(r.variant), uint64_t(r.yawMilliDegrees), uint64_t(r.xCm), uint64_t(r.zCm), uint64_t(r.groundCm), uint64_t(r.radiusCm)})
            digest = nemi::terraweave::detail::mix64(digest ^ v);
    made["rocks"] = double(found.size());
    made["rocks digest"] = double(digest >> 16);
}

static const std::map<std::string, double> kWanted{
    {"acacia bough", 65.0482025},
    {"acacia cover", 175700},
    {"acacia mesh corners", 47760},
    {"acacia mesh normal", 16769.3517},
    {"acacia mesh picture", 11118300.7},
    {"acacia mesh place", 332001.189},
    {"acacia sheet colour", 2366900},
    {"acacia sheet normal", 3027402},
    {"acacia sheet surface", 2175061},
    {"acacia size", 34},
    {"apple bough", 63.6796455},
    {"apple colour", 880751},
    {"apple mesh corners", 22770},
    {"apple mesh normal", 11300.598},
    {"apple mesh picture", 6418673.53},
    {"apple mesh place", 182347.73},
    {"apple normal", 6291781},
    {"apple sheet colour", 2459448},
    {"apple sheet normal", 3130992},
    {"apple sheet surface", 2266069},
    {"apple size", 31.5900021},
    {"apple surface", 451955},
    {"bark colour", 2111606},
    {"bark surface", 2883216},
    {"blade skin colour", 1619608},
    {"blade skin normal", 3132480},
    {"blade skin surface", 0},
    {"chestnut bough", 96.808548},
    {"chestnut colour", 602906},
    {"chestnut mesh corners", 26352},
    {"chestnut mesh normal", 7830.28841},
    {"chestnut mesh picture", 4695883.98},
    {"chestnut mesh place", 215226.353},
    {"chestnut normal", 6263565},
    {"chestnut sheet colour", 2393976},
    {"chestnut sheet normal", 3132752},
    {"chestnut sheet surface", 2263733},
    {"chestnut size", 58},
    {"chestnut surface", 312038},
    {"daisy -2 corners", 67110},
    {"daisy -2 normal", 22778.3648},
    {"daisy -2 picture", 12347710.6},
    {"daisy -2 place", 318709.804},
    {"daisy 0 corners", 10686},
    {"daisy 0 normal", 4433.76176},
    {"daisy 0 picture", 1494332.74},
    {"daisy 0 place", 52078.3822},
    {"daisy 2 corners", 258},
    {"daisy 2 normal", 152.920294},
    {"daisy 2 picture", 34390.8216},
    {"daisy 2 place", 1360.75498},
    {"direction", -33.0681114},
    {"far colour", 908095},
    {"far cover", 0.032118056},
    {"far light", 1},
    {"far normal", 12392086},
    {"far radius", 22.7022038},
    {"far surface", 9704393},
    {"filled colour", 7671292},
    {"filled normal", 10894332},
    {"filled surface", 5308246},
    {"grass colour", 2975052},
    {"grass normal", 3130912},
    {"grass surface", 2234920},
    {"leaf skin colour", 1592089},
    {"leaf skin normal", 3133772},
    {"leaf skin surface", 0},
    {"maple bough", 110.396904},
    {"maple colour", 725079},
    {"maple mesh corners", 14784},
    {"maple mesh normal", 4557.58377},
    {"maple mesh picture", 2656820.59},
    {"maple mesh place", 136016.835},
    {"maple normal", 6272219},
    {"maple sheet colour", 2268852},
    {"maple sheet normal", 3133301},
    {"maple sheet surface", 2257733},
    {"maple size", 54},
    {"maple surface", 362446},
    {"meadow-flower -2 corners", 38721},
    {"meadow-flower -2 normal", 17531.6317},
    {"meadow-flower -2 picture", 6114030.11},
    {"meadow-flower -2 place", 420126.775},
    {"meadow-flower 0 corners", 6624},
    {"meadow-flower 0 normal", 2900.97266},
    {"meadow-flower 0 picture", 850941.429},
    {"meadow-flower 0 place", 71899.5462},
    {"meadow-flower 2 corners", 111},
    {"meadow-flower 2 normal", 82.3276366},
    {"meadow-flower 2 picture", 25474.3668},
    {"meadow-flower 2 place", 2574.37805},
    {"oak bough", 87.2646866},
    {"oak colour", 847141},
    {"oak mesh corners", 20496},
    {"oak mesh normal", 7022.16761},
    {"oak mesh picture", 3687690.1},
    {"oak mesh place", 145206.288},
    {"oak normal", 6294001},
    {"oak sheet colour", 2430714},
    {"oak sheet normal", 3135228},
    {"oak sheet surface", 2282885},
    {"oak size", 43.2900009},
    {"oak surface", 419976},
    {"palm bark colour", 1639089},
    {"palm bark normal", 3131221},
    {"palm bark surface", 0},
    {"palm bough", 218.567947},
    {"palm colour", 1173780},
    {"palm mesh corners", 10272},
    {"palm mesh normal", 3742.9487},
    {"palm mesh picture", 1899253.28},
    {"palm mesh place", 196369.853},
    {"palm normal", 6286053},
    {"palm sheet colour", 2788521},
    {"palm sheet normal", 3134013},
    {"palm sheet surface", 1938972},
    {"palm size", 110},
    {"palm surface", 458428},
    {"plantain -2 corners", 44058},
    {"plantain -2 normal", 13891.2191},
    {"plantain -2 picture", 8205488.2},
    {"plantain -2 place", 359356.264},
    {"plantain 0 corners", 2472},
    {"plantain 0 normal", 1602.31507},
    {"plantain 0 picture", 603190.232},
    {"plantain 0 place", 28291.1906},
    {"plantain 2 corners", 198},
    {"plantain 2 normal", 112.869089},
    {"plantain 2 picture", 24595.1275},
    {"plantain 2 place", 1348.61523},
    {"rocks", 4686},
    {"rough bark colour", 1739945},
    {"rough bark normal", 3089079},
    {"rough bark surface", 0},
    {"savanna-plume -2 corners", 690924},
    {"savanna-plume -2 normal", 205748.65},
    {"savanna-plume -2 picture", 129357742},
    {"savanna-plume -2 place", 10199008.3},
    {"savanna-plume 0 corners", 36852},
    {"savanna-plume 0 normal", 20921.1706},
    {"savanna-plume 0 picture", 11596749.1},
    {"savanna-plume 0 place", 893739.853},
    {"savanna-plume 2 corners", 324},
    {"savanna-plume 2 normal", 250.15514},
    {"savanna-plume 2 picture", 96060.808},
    {"savanna-plume 2 place", 7594.97067},
    {"savanna-tussock -2 corners", 178623},
    {"savanna-tussock -2 normal", 80374.8394},
    {"savanna-tussock -2 picture", 28613818.5},
    {"savanna-tussock -2 place", 2687852.49},
    {"savanna-tussock 0 corners", 25002},
    {"savanna-tussock 0 normal", 11686.702},
    {"savanna-tussock 0 picture", 4195695.56},
    {"savanna-tussock 0 place", 366687.473},
    {"savanna-tussock 2 corners", 303},
    {"savanna-tussock 2 normal", 255.975681},
    {"savanna-tussock 2 picture", 72662.9052},
    {"savanna-tussock 2 place", 7113.93274},
    {"sedge -2 corners", 111636},
    {"sedge -2 normal", 56034.9255},
    {"sedge -2 picture", 19474870.9},
    {"sedge -2 place", 1461129.43},
    {"sedge 0 corners", 7626},
    {"sedge 0 normal", 4276.2833},
    {"sedge 0 picture", 1313503.83},
    {"sedge 0 place", 95822.8419},
    {"sedge 2 corners", 120},
    {"sedge 2 normal", 97.4712892},
    {"sedge 2 picture", 28951.3815},
    {"sedge 2 place", 2348.23149},
    {"smooth bark colour", 1805577},
    {"smooth bark normal", 3130402},
    {"smooth bark surface", 0},
    {"spruce bough", 73.9373627},
    {"spruce colour", 617182},
    {"spruce mesh corners", 79788},
    {"spruce mesh normal", 30960.0672},
    {"spruce mesh picture", 20762266.9},
    {"spruce mesh place", 697411.082},
    {"spruce normal", 6272143},
    {"spruce sheet colour", 2740254},
    {"spruce sheet normal", 3133565},
    {"spruce sheet surface", 1669516},
    {"spruce size", 40},
    {"spruce surface", 233952},
    {"rocks digest", 232485199190397},
};

int main(int argc, char**) { // with an argument it writes the table
    leaves();
    skins();
    grass();
    rocks();
    if (argc > 1) {
        for (const auto& [name, value] : made) std::printf("    {\"%s\", %.9g},\n", name.c_str(), value);
        std::printf("    {\"rocks digest\", %.17g},\n", made["rocks digest"]);
        return 0;
    }
    int bad = made.size() != kWanted.size();
    for (const auto& [name, wanted] : kWanted) {
        const double got = made[name];
        const bool same = name.starts_with("rocks") || name.ends_with("corners") ? got == wanted : std::abs(got - wanted) <= std::abs(wanted) * .002 + .01;
        if (same) continue;
        std::printf("%s: %.9g in place of %.9g\n", name.c_str(), got, wanted);
        ++bad;
    }
    std::printf("plants: %zu numbers, %d wrong\n", kWanted.size(), bad);
    return bad ? 1 : 0;
}
