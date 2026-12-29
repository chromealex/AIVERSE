// Calls engine/fledge/model_rows.fdg.
#include "engine/render/ModelRows.h"
#include "engine/fledge/Call.h"
#include <stdexcept>

namespace nemi::render {
using namespace fledge::detail;
namespace {
static_assert(sizeof(ModelVertex) == sizeof(DraftVertex) && sizeof(MeshVertex) == sizeof(SolidCorner));
Items sidesOf(std::span<const uint32_t> from) { return items(std::span(reinterpret_cast<const int32_t*>(from.data()), from.size())); }
} // namespace

std::vector<int> modelNodeOrder(std::span<const int> parents) {
    const ThreadMemory memory;
    const fl_arr_int out = nemi_fdg_model_order(items(parents));
    return {out.ptr, out.ptr + out.len};
}

void markKeptNodes(std::span<const int> parents, std::span<uint8_t> marked) {
    const ThreadMemory memory;
    nemi_fdg_model_kept(items(parents), items(marked));
}

int findClipName(const std::vector<std::string>& names, const std::string& name) {
    const ThreadMemory memory;
    return nemi_fdg_model_find_clip(GivenTexts(names), given(name));
}

ModelBox modelPartBox(std::span<const ModelVertex> vertices, std::span<const uint32_t> sides) {
    ModelBox out;
    if (!nemi_fdg_model_box(items(vertices), sidesOf(sides), items(std::span(&out.min, 2)))) throw std::out_of_range("model: a triangle names a vertex that is not there");
    return out;
}

void addFacesBox(ModelBox& box, std::span<const ModelVertex> vertices, std::span<const float> moves) {
    switch (nemi_fdg_model_faces_box(items(vertices), 0, int(vertices.size()), items(moves), items(std::span(&box.min, 2)))) {
    case FaceBox_Good: return;
    case FaceBox_NotFinite: throw std::runtime_error("nonfinite morph displacement");
    default: throw std::runtime_error("morph bounds overflow");
    }
}

bool modelPartWantsTangents(std::span<const ModelVertex> vertices, std::span<const uint32_t> sides) { return nemi_fdg_model_wants_tangents(items(vertices), sidesOf(sides)); }

void solidVertices(std::span<const MeshVertex> corners, std::span<ModelVertex> out) {
    if (out.size() != corners.size()) throw std::invalid_argument("model: a vertex for each corner");
    nemi_fdg_model_solid(items(corners), items(out));
}

void setUprightNode(Node& node, const mat4& m) {
    const UprightNode n = nemi_fdg_model_upright_node(value(m));
    node.t = {n.place.x, n.place.y, n.place.z}, node.r = {n.turn.x, n.turn.y, n.turn.z, n.turn.w}, node.s = {n.size.x, n.size.y, n.size.z};
}

void imageChannels(std::span<const uint8_t> rgba, int at, int many, std::span<uint8_t> out) {
    if (rgba.size() / 4 < out.size() / size_t(many)) throw std::invalid_argument("model: picture without all its pixels");
    nemi_fdg_model_channels(items(rgba), at, many, items(out));
}

void facePixels(std::span<const float> moves, std::span<float> out) {
    if (out.size() / 4 < moves.size() / 3) throw std::invalid_argument("model: no room for the faces");
    nemi_fdg_model_face_pixels(items(moves), items(out));
}
} // namespace nemi::render
