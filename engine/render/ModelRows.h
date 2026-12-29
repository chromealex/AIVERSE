// What a model needs before it is drawn: order of nodes, boxes, colours of built solids, tables for the device. engine/fledge/model_rows.fdg.
#pragma once
#include "engine/render/MeshBuilder.h"
#include "engine/render/Model.h"
#include <span>
#include <string>
#include <vector>

namespace nemi::render {
// Each node after its parent; nodes of a ring are left out.
std::vector<int> modelNodeOrder(std::span<const int> parents);
// Marks the nodes below marked ones too.
void markKeptNodes(std::span<const int> parents, std::span<uint8_t> marked);
int findClipName(const std::vector<std::string>& names, const std::string& name);

struct ModelBox {
    float3 min{1e30f, 1e30f, 1e30f}, max{-1e30f, -1e30f, -1e30f};
};
// Around the vertices that `sides` names. Throws if one of them is not there.
ModelBox modelPartBox(std::span<const ModelVertex> vertices, std::span<const uint32_t> sides);
// Makes `box` hold the vertices with any faces on. Throws for numbers that no box can hold.
void addFacesBox(ModelBox& box, std::span<const ModelVertex> vertices, std::span<const float> moves);

bool modelPartWantsTangents(std::span<const ModelVertex> vertices, std::span<const uint32_t> sides);
void solidVertices(std::span<const MeshVertex> corners, std::span<ModelVertex> out);
// Place, turn around the vertical axis and size of a matrix that has nothing else.
void setUprightNode(Node& node, const mat4& m);

// `many` bytes of each pixel from its byte `at`.
void imageChannels(std::span<const uint8_t> rgba, int at, int many, std::span<uint8_t> out);
void facePixels(std::span<const float> moves, std::span<float> out);
} // namespace nemi::render
