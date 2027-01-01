#pragma once
// What the demo makes at its start, in Fledge (fledge/): pictures, sounds, weapons, the machine and the spider, what is left after a
// hit, and the yard. The things have the names of fledge/models.fdg, pictures.fdg, sounds.fdg and arena.fdg.
#include "engine/audio/Audio.h"
#include "engine/fledge/Breaking.h"
#include "engine/render/Model.h"
#include "engine/render/Renderer3D.h"
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::demo::anatomy_fps::drawn {

// Its colours, directions and roughness, those of the three that it has.
std::vector<render::Image> picture(std::string_view name, int size, uint32_t seed = 0);
std::shared_ptr<audio::Clip> sound(std::string_view name);

struct Node {
    int zone = 0;
    bool cover = false; // armour that comes off
};
struct Thing {
    std::unique_ptr<render::Model> model; // not uploaded; on failure of the upload nothing
    std::vector<Node> nodes; // those of the model that move by themselves
};
// `material` gives the place of a look in model.materials: a SchismMaterialId, or the number of a surface of the yard. `look` is for
// "splat", "dent" and "hollow".
Thing thing(std::string_view name, const std::function<int(render::Model&, int look)>& material, int look = 0);
// Brings its materials and their pictures along.
std::unique_ptr<render::Model> weapon(std::string_view name);
// Makes the tangents that a model of `thing` lacks when its pictures are not made for them.
void addTangents(render::Model& model);
void keepApart(render::Model& model); // never joined with others: its parts move
fledge::BreakMesh breakable(std::string_view name); // "pane", "wall", "plate"

struct Solid {
    render::float3 low{}, top{};
    bool metallic = false;
};
std::vector<Solid> yardSolids();
render::Mesh marks(gfx::Device& device, std::string_view name);

// The materials of SchismMaterialId in its order; `picture` is where the colours come from, `parts` 1 colour, 2 relief, 4 gloss.
struct Surface {
    render::Material material;
    std::string picture;
    int parts = 0;
    bool repeat = true;
};
std::vector<Surface> surfaces();

// Turns a weapon from a file the way the demo holds its own; `muzzle` is where its barrel ends then.
render::mat4 fit(const render::Model& weapon, render::float3& muzzle);

} // namespace nemi::demo::anatomy_fps::drawn
