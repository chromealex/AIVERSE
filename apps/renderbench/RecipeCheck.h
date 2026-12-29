#pragma once
// Renderbench scene recipe (scene.json) check: every problem in one pass (#486). The keys, their ranges and the reference page
// docs/renderbench-scene-reference.md are in engine/fledge/bench_recipe.fdg. Used by Bench at load (all problems are printed before the
// section parsers run and stop at the first) and by the offline tool tools/renderbench/scene_check.cpp. PRISMA effects, physicalSky and
// interiorVolumes are checked with their own engine parsers, so ranges cannot drift.
#include "engine/data/Json.h"
#include "engine/fledge/BenchRules.h"
#include "engine/render/InteriorVolumes.h"
#include "engine/render/PhysicalSky.h"
#include "engine/render/PrismaData.h"
#include <string>
#include <vector>

namespace nemi::bench {

struct RecipeIssue { bool error = true; std::string path, message; };

// All problems of a recipe for a render profile (baseline, hdr, full, low). Errors stop renderbench;
// warnings are settings it ignores or clamps.
inline std::vector<RecipeIssue> checkRecipe(const Json& recipe, const std::string& profile) {
    std::vector<std::string> rooms, effects, sky;
    if (const auto& list = recipe["interiorVolumes"]; list.isArray())
        for (const auto& room : list.items()) {   // one at a time, so every bad entry is reported
            Json one = Json::array(); one.push(room);
            rooms.emplace_back();
            try { (void)render::interior_volume::parse(one); }
            catch (const std::exception& e) { rooms.back() = e.what(); }
        }
    if (const auto& post = recipe["postfx"]; post.isObject() || post.isArray()) {
        try { (void)render::parsePrisma(post, Json(), &effects); }
        catch (const std::exception& e) { effects.push_back(e.what()); }
        (void)render::parsePhysicalSky(post, Json(), &sky);
    }
    std::vector<RecipeIssue> out;
    const auto said = fledge::benchRecipe(recipe.dump(-1), profile, rooms, effects, sky);
    for (size_t i = 0; i + 2 < said.size(); i += 3) out.push_back({said[i] == "error", said[i + 1], said[i + 2]});
    return out;
}

// docs/renderbench-scene-reference.md (tools/renderbench/scene_check --reference).
inline std::string recipeReferenceMarkdown() { return fledge::benchRecipePage(); }

}  // namespace nemi::bench
