#pragma once
// Generated buildings as .glb files for the building asset pipeline. The file is made in Fledge: engine/fledge/glb_out.fdg.
// No rendering backend, process invocation or Studio dependencies.
#include <engine/toolkit/BuildingStructure.h>
#include "engine/buildings/BuildingTextureAtlas.h"
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace nemi::lib::systems::buildingExport {
class Glb {
public:
    // Studio finds textures by their GUIDs. The bytes of PNG and JPEG go into the file, never a path of a project.
    using TextureReader = std::function<bool(const std::string& guid, std::vector<uint8_t>& bytes, std::string& issue)>;
    TextureReader textureReader;

    // One node, or one for the shell and each room of `source`. Only materials that triangles use are written.
    void add(const StyledMesh& m, const std::string& name, const StyledStructure* source = nullptr);
    void addAtlas(const BuildingAtlas& atlas, const std::string& name, const StyledStructure* source = nullptr);
    // Alternatives are meshes only, never nodes. The glTF importer reads mesh.extras.aiverseLods in descending pixel order; other
    // viewers show the base node without duplicate geometry.
    void addSemanticLods(const StyledStructure& building, const std::string& name);
    void addLights(const std::vector<StyledBuildingLight>& lights);
    // These throw when a texture or a triangle is not valid.
    std::vector<uint8_t> file() const;
    void write(const std::string& path) const;

private:
    struct Mesh {
        std::string name;
        int firstPoint = 0, points = 0, firstPart = 0, parts = 0, levels = 0;
        bool node = true;
        float low[3]{}, high[3]{}, maxPixels = 0;
    };
    struct Part { int look, first, count; };
    struct Look {
        StyleMaterial material;
        int pictures[5];
        bool early;
    };
    void finish(const std::function<void(const uint8_t*, size_t)>& take) const;
    int picture(const std::string& key, const std::function<std::string()>& make);
    int generated(const StyleMaterial& m, int channel);
    int look(const StyleMaterial& m, bool early);
    int points(const StyledMesh& m);
    void part(int look, const std::vector<uint32_t>& corners);
    Mesh& mesh(const StyledMesh& m, const std::string& name, int firstPoint);

    std::vector<float> points_;
    std::vector<int32_t> corners_;
    std::vector<Mesh> meshes_;
    std::vector<Part> parts_;
    std::vector<Look> looks_;
    std::vector<std::string> pictures_;
    std::map<std::string, int> pictureOf_;
    std::vector<StyledBuildingLight> lights_;
    const int* atlas_ = nullptr;   // the four pictures of the atlas that is being added
};
} // namespace nemi::lib::systems::buildingExport
