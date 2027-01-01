// The C++ side of engine/fledge/lift_layout.fdg and lift_model.fdg.
#include "engine/buildings/BuildingLiftAuthoredModels.h"
#include "engine/fledge/Call.h"

namespace nemi::building {
using namespace fledge::detail;

namespace {
Items letters(const JsonRows& of) { return items(std::span(reinterpret_cast<const uint8_t*>(of.texts.data()), of.texts.size())); }
enum { Stand, Thick, Left, Near, Right, Far, Floors, Parts, Head, Part = 9 }; // lift_layout.fdg
}

std::optional<BuildingLiftAuthoredLayout> BuildingLiftAuthoredLayout::read(const Json& j, uint32_t feature, std::string* error) {
    JsonRows rows;
    rows.add(j);
    const ThreadMemory memory;
    fl_arr_long row{};
    if (nemi_fdg_lift_layout(letters(rows), items(std::span(rows.rows)), 0, &row)) {
        if (error) *error = nemi_fdg_error();
        return {};
    }
    BuildingLiftAuthoredLayout out;
    out.row_ = copiedAs<int64_t>(row);
    const int64_t* n = out.row_.data();
    out.floors_.assign(n + Head, n + Head + n[Floors]);
    for (int64_t i = 0; i < n[Parts]; ++i) out.names_.push_back(j["nodes"][size_t(n[Head + n[Floors] + i * Part])]["id"].str());
    const auto metres = [n](int at) { return float(double(n[at]) / 1000.); };
    out.platform_ = {feature, out.floors_.front(), metres(Left), metres(Near), metres(Right), metres(Far), metres(Thick), 1};
    if (error) error->clear();
    return out;
}

bool BuildingLiftAuthoredLayout::supportsPassenger(const Controller& controller, Vec3 minimum, Vec3 maximum, Real feetTolerance) const {
    const auto& state = controller.snapshot();
    if (!controller.readyAt(state.currentFloor) || !project(controller) || minimum.x >= maximum.x || minimum.y >= maximum.y || minimum.z >= maximum.z ||
        feetTolerance < Real{} || feetTolerance > Real::fromRatio(100, 1000))
        return false;
    const auto mm = [](int64_t n) { return Real::fromRatio(n, 1000); };
    return minimum.x >= mm(row_[Left]) && maximum.x <= mm(row_[Right]) && minimum.z >= mm(row_[Near]) && maximum.z <= mm(row_[Far]) &&
           fxAbs(minimum.y - mm(state.platformYmm + row_[Thick])) <= feetTolerance;
}

std::optional<BuildingLiftAuthoredLayout::DoorPair> BuildingLiftAuthoredLayout::landingDoorPair(uint32_t floor) const {
    if (floor >= floors_.size()) return {};
    const LiftLeaves pair = nemi_fdg_lift_leaves(items(std::span(row_)), int32_t(floor));
    if (pair.less < 0) return {};
    return DoorPair{names_[size_t(pair.less)], names_[size_t(pair.more)], pair.along_x};
}

std::optional<BuildingLiftAuthoredFrame> BuildingLiftAuthoredLayout::project(const Controller& controller) const {
    static_assert(Controller::kDoorTimeMs == 650);
    if (controller.floorCount() != floors_.size()) return {};
    for (uint32_t i = 0; i < controller.floorCount(); ++i)
        if (controller.floorHeightMm(i) != floors_[i]) return {};
    const auto& p = controller.platformPose();
    const auto& s = controller.snapshot();
    if (s.featureIndex != platform_.featureIndex || p.x0 != platform_.x0 || p.z0 != platform_.z0 || p.x1 != platform_.x1 || p.z1 != platform_.z1 ||
        p.thickness != platform_.thickness || p.yMm != s.platformYmm || s.currentFloor > 7 || s.targetFloor > 7 || s.phaseElapsedMs > 650)
        return {};
    int64_t at[4 * 82];
    if (!nemi_fdg_lift_places(items(std::span(row_)), {.height = s.platformYmm, .revision = s.revision, .phase = int32_t(s.phase), .elapsed = int32_t(s.phaseElapsedMs),
                               .floor = int32_t(s.currentFloor), .wanted = int32_t(s.targetFloor)},
                              items(std::span(at))))
        return {};
    BuildingLiftAuthoredFrame frame;
    frame.revision = s.revision;
    frame.nodes.reserve(names_.size());
    for (size_t i = 0; i < names_.size(); ++i) {
        const int64_t* n = at + 4 * i;
        const auto metres = [](int64_t x) { return double(x) / 650000.; };
        const auto exact = [](int64_t x) { return Real::fromRatio(x, 650000); };
        frame.nodes.push_back({names_[i], {metres(n[0]), metres(n[1]), metres(n[2])}, float(n[3]) / 650.f, {exact(n[0]), exact(n[1]), exact(n[2])}});
    }
    return frame;
}

std::optional<BuildingLiftAuthoredCollision::LocalBoxes> BuildingLiftAuthoredCollision::readBoxes(const Json& doc, const BuildingLiftAuthoredLayout& layout) {
    JsonRows rows;
    rows.add(doc);
    const ThreadMemory memory;
    fl_arr_long row{};
    if (nemi_fdg_lift_boxes(letters(rows), items(std::span(rows.rows)), int32_t(layout.parts().size()), &row)) return {};
    LocalBoxes out;
    const int64_t* at = row.ptr;
    const auto next = [&at] { return Real::fromRatio(*at++, 1000); };
    for (const auto& part : doc["boxes"].items()) {
        auto& own = out[part["id"].str()];
        for (int64_t left = *at++; left > 0; --left) {
            world::Bounds b;
            for (Real* side : {&b.min.x, &b.min.y, &b.min.z, &b.max.x, &b.max.y, &b.max.z}) *side = next();
            own.push_back(b);
        }
    }
    for (const auto& name : layout.parts())
        if (!out.contains(name)) return {};
    return out;
}

std::string authoredLiftModelFault(const Json& model, const Json& resource, int64_t binaryBytes) {
    JsonRows rows, lift;
    rows.add(model);
    lift.add(resource);
    const ThreadMemory memory;
    bool good = false;
    return nemi_fdg_lift_model(letters(rows), items(std::span(rows.rows)), letters(lift), items(std::span(lift.rows)), binaryBytes, &good) ? nemi_fdg_error() : "";
}

} // namespace nemi::building
