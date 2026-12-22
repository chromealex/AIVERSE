// Growth forms of known species for TerraWeaveArborGrowth.h. Sizes are those of a grown tree in the open.
#pragma once
#include "engine/world/TerraWeaveArborGrowth.h"
#include <array>
#include <string_view>

namespace aiverse::terraweave {

struct ArborSpecies {
    std::string_view name;      // also the leaf species (leafForm) unless `leaf` says otherwise
    std::string_view leaf;
    std::string_view bark;      // vegetation-pbr stem
    ArborGrowthForm form;
    uint32_t sprigPermille = 1000; // size of a sprig against leafForm's natural one
    std::array<float, 3> barkTint{1, 1, 1};
    uint32_t boughSides = 0, boughPermille = 1000; // cards show a bough of so many side sprigs, so long against a sprig
};

inline const std::array<ArborSpecies, 16>& arborSpecies() {
    static const auto all = [] {
        std::array<ArborSpecies, 16> out;
        ArborGrowthForm f; // oak, Quercus robur
        f.heightCm = 1900; f.crownRadiusCm = 860; f.trunkRadiusCm = 44; f.crownBasePermille = 170; f.bolePermille = 200; f.lights = 6500; f.masses = 26; f.massPermille = 300; f.stepCm = 30; f.limbs = 6; f.limbRisePermille = 420; f.limbLengthPermille = 260; f.wanderPermille = 200;
        out[0] = {"oak", "oak", "oak_bark", f};
        f = {}; // Vachellia tortilis: a flat roof on spreading limbs
        f.crown = ArborCrown::Umbrella; f.heightCm = 760; f.crownRadiusCm = 540; f.trunkRadiusCm = 19; f.crownBasePermille = 690; f.bolePermille = 230;
        f.masses = 26; f.massPermille = 270; f.lights = 5200; f.limbs = 7; f.limbLengthPermille = 520; f.limbRisePermille = 1000; f.stepCm = 19;
        f.wanderPermille = 190; f.droopPermille = 0; f.leanPermille = 90; f.hollowPermille = 300; f.twigCm = 34; f.twigRisePermille = 350;
        out[1] = {"umbrella-acacia", "acacia", "oak_bark", f, 1000, {.80f, .74f, .66f}};
        f = {}; // Vachellia xanthophloea: open crown on a pale bole
        f.heightCm = 1500; f.crownRadiusCm = 590; f.trunkRadiusCm = 26; f.crownBasePermille = 330; f.bolePermille = 260; f.masses = 13; f.massPermille = 330;
        f.lights = 4600; f.limbs = 4; f.limbRisePermille = 1300; f.limbLengthPermille = 260; f.stepCm = 30; f.wanderPermille = 170; f.droopPermille = 20;
        out[2] = {"fever-tree", "acacia", "birch_bark", f, 1100, {.62f, .60f, .30f}};
        f = {}; // spruce
        f.crown = ArborCrown::Whorled; f.heightCm = 2300; f.crownRadiusCm = 480; f.trunkRadiusCm = 27; f.boughsPerWhorl = 7; f.whorlCm = 48; f.taperPermille = 960; f.crownBasePermille = 70;
        f.droopPermille = 620; f.boughRisePermille = 260; f.twigs = 1; f.twigCm = 30; f.twigRisePermille = 0; f.leanPermille = 10;
        out[3] = {"spruce", "spruce", "spruce_bark", f};
        f = {}; // thorn bush
        f.crown = ArborCrown::Bush; f.heightCm = 190; f.crownRadiusCm = 140; f.trunkRadiusCm = 5; f.crownBasePermille = 60; f.masses = 9;
        f.lights = 1700; f.massPermille = 280; f.limbs = 9; f.limbLengthPermille = 330; f.stepCm = 9; f.wanderPermille = 230; f.twigCm = 22; f.hollowPermille = 250;
        out[4] = {"thorn-bush", "acacia", "oak_bark", f, 520, {.75f, .72f, .68f}};
        f.lights = 1100; f.heightCm = 210; f.crownRadiusCm = 135; f.wanderPermille = 150; f.limbs = 8; f.stepCm = 10; f.trunkRadiusCm = 4;
        out[5] = {"shrub", "shrub", "oak_bark", f, 800};
        f = {}; // Scots pine: a bare bole through a high crown of loose pads
        f.heightCm = 2100; f.crownRadiusCm = 360; f.trunkRadiusCm = 25; f.crownBasePermille = 520; f.bolePermille = 860; f.masses = 15; f.massPermille = 360;
        f.lights = 2300; f.hollowPermille = 350; f.limbs = 5; f.limbLengthPermille = 60; f.limbRisePermille = 900; f.stepCm = 30; f.wanderPermille = 190;
        f.droopPermille = 20; f.leanPermille = 30; f.twigCm = 40; f.twigRisePermille = 500;
        out[6] = {"pine", "pine", "pine_bark", f};
        f = {}; // birch: one stem to the top, thin hanging shoots
        f.heightCm = 1700; f.crownRadiusCm = 330; f.trunkRadiusCm = 15; f.crownBasePermille = 250; f.bolePermille = 800; f.masses = 20; f.massPermille = 300;
        f.lights = 3800; f.hollowPermille = 300; f.limbs = 4; f.limbLengthPermille = 90; f.limbRisePermille = 1800; f.stepCm = 26; f.wanderPermille = 120;
        f.droopPermille = 60; f.leanPermille = 40; f.twigs = 2; f.twigCm = 60; f.twigRisePermille = 0;
        out[7] = {"birch", "birch", "birch_bark", f, 900};
        f = {}; // coconut palm
        f.crown = ArborCrown::Palm; f.heightCm = 1300; f.crownRadiusCm = 470; f.trunkRadiusCm = 15; f.crownBasePermille = 620; f.bolePermille = 830; f.limbs = 34;
        f.stepCm = 14; f.wanderPermille = 60; f.droopPermille = 1000; f.leanPermille = 420; f.twigCm = 110;
        out[8] = {"palm", "palm", "palm_bark", f};
        // Trees of streets and squares: a clean bole, a crown shaped by light from all sides.
        f = {}; // small-leaved linden: a dense egg
        f.heightCm = 1400; f.crownRadiusCm = 400; f.trunkRadiusCm = 19; f.crownBasePermille = 200; f.bolePermille = 620; f.masses = 26; f.massPermille = 330; f.lights = 6000; f.hollowPermille = 300;
        f.limbs = 5; f.limbLengthPermille = 120; f.limbRisePermille = 1500; f.stepCm = 24; f.wanderPermille = 120; f.droopPermille = 30; f.leanPermille = 15; f.twigCm = 36;
        out[9] = {"linden", "linden", "oak_bark", f, 450, {1, 1, 1}, 9, 2400};
        f = {}; // Norway maple: a round dome
        f.heightCm = 1300; f.crownRadiusCm = 480; f.trunkRadiusCm = 19; f.crownBasePermille = 220; f.bolePermille = 300; f.masses = 22; f.massPermille = 340; f.lights = 5200; f.hollowPermille = 330;
        f.limbs = 5; f.limbLengthPermille = 200; f.limbRisePermille = 1300; f.stepCm = 26; f.wanderPermille = 130; f.leanPermille = 20;
        out[10] = {"maple", "maple", "oak_bark", f, 430, {1, 1, 1}, 7, 1900};
        f = {}; // London plane: tall pale bole, wide airy crown on long limbs
        f.heightCm = 1800; f.crownRadiusCm = 620; f.trunkRadiusCm = 31; f.crownBasePermille = 280; f.bolePermille = 360; f.masses = 24; f.massPermille = 310; f.lights = 5600; f.hollowPermille = 300;
        f.limbs = 5; f.limbLengthPermille = 270; f.limbRisePermille = 1400; f.stepCm = 32; f.wanderPermille = 200; f.leanPermille = 30;
        out[11] = {"plane", "plane", "birch_bark", f, 430, {.66f, .63f, .50f}, 7, 1900};
        f = {}; // horse chestnut: heavy dome
        f.heightCm = 1400; f.crownRadiusCm = 520; f.trunkRadiusCm = 24; f.crownBasePermille = 190; f.bolePermille = 320; f.masses = 18; f.massPermille = 390; f.lights = 4600; f.hollowPermille = 380;
        f.limbs = 5; f.limbLengthPermille = 210; f.limbRisePermille = 1100; f.stepCm = 30; f.wanderPermille = 140; f.droopPermille = 60; f.leanPermille = 15;
        out[12] = {"chestnut", "chestnut", "oak_bark", f, 440, {1, 1, 1}, 5, 1700};
        f = {}; // Lombardy poplar: a column of rising boughs
        f.heightCm = 2200; f.crownRadiusCm = 210; f.trunkRadiusCm = 27; f.crownBasePermille = 90; f.bolePermille = 900; f.masses = 34; f.massPermille = 420; f.lights = 5200; f.hollowPermille = 250;
        f.limbs = 3; f.limbLengthPermille = 60; f.limbRisePermille = 3500; f.stepCm = 26; f.wanderPermille = 80; f.droopPermille = 0; f.leanPermille = 10; f.twigCm = 40; f.twigRisePermille = 900;
        out[13] = {"poplar", "poplar", "oak_bark", f, 470, {1, 1, 1}, 10, 2500};
        f = {}; // blue spruce: a full cone to the ground
        f.crown = ArborCrown::Whorled; f.heightCm = 1200; f.crownRadiusCm = 300; f.trunkRadiusCm = 16; f.boughsPerWhorl = 8; f.whorlCm = 34; f.taperPermille = 930; f.crownBasePermille = 20;
        f.droopPermille = 260; f.boughRisePermille = 200; f.twigs = 1; f.twigCm = 26; f.twigRisePermille = 80; f.leanPermille = 5;
        out[14] = {"blue-spruce", "spruce", "spruce_bark", f, 850};
        f = {}; // silver birch of a yard: a light veil on hanging shoots
        f.heightCm = 1500; f.crownRadiusCm = 330; f.trunkRadiusCm = 14; f.crownBasePermille = 170; f.bolePermille = 860; f.masses = 26; f.massPermille = 300; f.lights = 5200; f.hollowPermille = 250;
        f.limbs = 5; f.limbLengthPermille = 110; f.limbRisePermille = 1500; f.stepCm = 24; f.wanderPermille = 130; f.droopPermille = 260; f.leanPermille = 30; f.twigs = 2; f.twigCm = 44; f.twigRisePermille = 0;
        out[15] = {"silver-birch", "birch", "birch_bark", f, 470, {1, 1, 1}, 10, 2500};
        return out;
    }();
    return all;
}
inline const ArborSpecies* findArborSpecies(std::string_view name) {
    for (const auto& s : arborSpecies()) if (s.name == name) return &s;
    return nullptr;
}

} // namespace aiverse::terraweave
