#include "FaceShapeBinding.h"

#include "engine/fledge/Call.h"

#include <stdexcept>
#include <unordered_set>

namespace nemi::vivid {
using namespace fledge::detail;

FaceShapeBinding FaceShapeBinding::compile(const SparseMorphLibrary& library,
                                           std::span<const ShapeRoute> routes) {
    FaceShapeBinding result;
    result.targetCount_ = library.targets();
    result.routes_.reserve(routes.size());
    std::unordered_set<std::size_t> seen;
    for (const ShapeRoute& route : routes) {
        const auto fault = nemi_fdg_face_route_usable(int(route.channel), route.gain);
        if (fault == RouteFault_NoChannel) throw std::invalid_argument("VIVID shape binding: invalid semantic channel");
        if (route.targetName.empty()) throw std::invalid_argument("VIVID shape binding: empty morph name");
        if (fault != RouteFault_None) throw std::invalid_argument("VIVID shape binding: invalid gain");
        std::size_t target = 0;
        if (!library.findTarget(route.targetName, target))
            throw std::invalid_argument("VIVID shape binding: morph name not found");
        if (!seen.insert(target).second)
            throw std::invalid_argument("VIVID shape binding: duplicate target destination");
        result.routes_.push_back({std::int32_t(route.channel), 0, std::int32_t(target), route.gain});
    }
    return result;
}

bool FaceShapeBinding::evaluate(const FaceFrame& face, std::span<float> weights,
                                 float influence) const noexcept {
    return weights.size() == targetCount_ && nemi_fdg_face_weigh(items(std::span(routes_)), items(std::span(face.values)), influence, items(weights));
}

} // namespace nemi::vivid
