#include "AtlasMesh.h"

#include "apps/editor/fledge/Atlas.h"

namespace nemi::atlas {

double polygonArea(const std::vector<float>& poly) { return fledge::polygonArea(poly); }

std::vector<float> buildMesh(const Image& img, int maxVertices, float minSaving) {
    std::vector<uint8_t> alpha;
    alpha.reserve(img.rgba.size() / 4);
    for (size_t i = 3; i < img.rgba.size(); i += 4) alpha.push_back(img.rgba[i]);
    return fledge::atlasOutline(alpha, img.width, img.height, maxVertices, double(minSaving), kMeshUnits);
}

} // namespace nemi::atlas
