// See GltfDress.cpp.
#pragma once
#include "../data/Json.h"
#include "Model.h"
#include <functional>
#include <string>
#include <vector>

namespace nemi::render {

// `pictures`: for each texture of the document the image of the model, or -1. `details`: MACRO, else subsurface.
void dressGltf(Model& model, const Json& document, size_t material, const std::vector<int>& pictures, Material& m, bool details,
               const std::function<void(const std::string&)>& warn);

} // namespace nemi::render
