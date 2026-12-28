#pragma once
// Every variant of the shaders of the ground of a large world that GeometryClipmapGpuRenderer.h can ask for, each with a name.
#include "engine/render/LandProgram.h"
#include <vector>

namespace nemi::test {

struct NamedLand {
    std::string name;
    render::LandVariant variant;
};

inline std::vector<NamedLand> landVariants() {
    using render::LandVariant;
    using Shows = LandVariant::Shows;
    using Relief = LandVariant::Relief;
    std::vector<NamedLand> all;
    for (const bool seam : {false, true}) {
        const std::string end = seam ? "_seam" : "";
        all.push_back({"land_plain" + end, {.shows = Shows::Plain, .seam = seam}});
        all.push_back({"land_depth" + end, {.shows = Shows::Depth, .seam = seam}});
        for (const bool pages : {false, true})
            for (const bool farMaps : {false, true}) {
                const std::string maps = std::string(pages ? "_pages" : "") + (farMaps ? "_far" : "") + end;
                const LandVariant base{.seam = seam, .pages = pages, .farMaps = farMaps};
                const auto add = [&](const std::string& name, auto change) {
                    LandVariant v = base;
                    change(v);
                    all.push_back({"land_" + name + maps, v});
                };
                if (pages) add("asks", [](LandVariant& v) { v.shows = Shows::Pages; });
                for (const bool look : {false, true}) {
                    const std::string fine = look ? "_look" : "";
                    add("light" + fine, [&](LandVariant& v) { v.look = look; });
                    add("lamps" + fine, [&](LandVariant& v) { v.look = look, v.lamps = true; });
                    add("material" + fine, [&](LandVariant& v) { v.look = look, v.shows = Shows::Material; });
                    add("surface" + fine, [&](LandVariant& v) { v.look = look, v.shows = Shows::Surface; });
                    add("tile" + fine, [&](LandVariant& v) { v.look = look, v.tile = true; });
                    add("centre" + fine, [&](LandVariant& v) { v.look = look, v.tile = v.tileCentre = true; });
                }
                for (const auto relief : {Relief::Grains, Relief::Heights, Relief::Rest}) {
                    if (relief == Relief::Rest && seam) continue; // the seam has no points moved by heights
                    const std::string what = relief == Relief::Grains ? "grains" : relief == Relief::Heights ? "heights" : "rest";
                    add(what, [&](LandVariant& v) { v.look = true, v.relief = relief; });
                    add(what + "_centre", [&](LandVariant& v) { v.look = true, v.relief = relief, v.tile = v.tileCentre = true; });
                    add(what + "_tile", [&](LandVariant& v) { v.look = true, v.relief = relief, v.tile = true; });
                    add(what + "_candidate", [&](LandVariant& v) { v.look = true, v.relief = relief, v.tile = v.tileCandidate = true; });
                    if (relief == Relief::Rest || pages || farMaps) continue;
                    add(what + "_material", [&](LandVariant& v) { v.look = true, v.relief = relief, v.shows = Shows::Material; });
                    add(what + "_surface", [&](LandVariant& v) { v.look = true, v.relief = relief, v.shows = Shows::Surface; });
                }
            }
    }
    return all;
}

} // namespace nemi::test
