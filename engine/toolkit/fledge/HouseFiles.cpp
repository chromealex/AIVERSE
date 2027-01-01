// Files of buildings: styles, recipes of buildings with rooms, bridges, houses from boxes. The readers are style_file.fdg and recipe_file.fdg.
#include "engine/toolkit/fledge/HouseRows.h"

namespace nemi::lib::systems {
namespace {

using namespace fledge::detail;

// A document as Fledge gets it.
struct Paper {
    JsonRows all;
    explicit Paper(const Json& json) { all.add(json); }
    Items texts() const { return items(std::span(reinterpret_cast<const uint8_t*>(all.texts.data()), all.texts.size())); }
    Items spots() const { return items(std::span(all.rows)); }
};

// Reads `out` from the row that a reader gives.
template <class T, class Call> T read(Call&& call) {
    const ThreadMemory memory;
    fl_arr_f64 row{};
    if (call(&row) != 0) {
        const std::string wrong = nemi_fdg_error();
        if (wrong.starts_with("Unknown bridge")) throw std::invalid_argument(wrong);
        throw JsonError(wrong);
    }
    T out;
    Back{row.ptr}(out);
    return out;
}

} // namespace

BuildingStyle readBuildingStyle(const Json& j, const std::string& path) {
    const Paper paper(j);
    return read<BuildingStyle>([&](fl_arr_f64* row) { return nemi_fdg_house_read_style(paper.texts(), paper.spots(), kExact, given(path), row); });
}

FunctionalBuildingRecipe readFunctionalBuildingRecipe(const Json& json, const std::string& path) {
    const Paper paper(json);
    return read<FunctionalBuildingRecipe>([&](fl_arr_f64* row) { return nemi_fdg_house_read_rooms(paper.texts(), paper.spots(), given(path), row); });
}

BridgeSpec readBridgeSpec(const Json& json, const std::string& path) {
    const Paper paper(json);
    return read<BridgeSpec>([&](fl_arr_f64* row) { return nemi_fdg_house_read_bridge(paper.texts(), paper.spots(), given(path), row); });
}

BridgeScheme parseBridgeScheme(const std::string& name) {
    const int at = nemi_fdg_house_bridge_word(0, given(name));
    if (at < 0) throw std::invalid_argument("Unknown bridge scheme: '" + name + "'");
    return BridgeScheme(at);
}

BridgeMaterialSystem parseBridgeMaterial(const std::string& name) {
    const int at = nemi_fdg_house_bridge_word(1, given(name));
    if (at < 0) throw std::invalid_argument("Unknown bridge material system: '" + name + "'");
    return BridgeMaterialSystem(at);
}

namespace {

// The numbers of a house in the order of box_house.rules.
template <class Def> auto numbersOf(Def& d) {
    return std::array{&d.width, &d.depth, &d.floorHeight, &d.wall, &d.slab, &d.doorWidth, &d.doorHeight, &d.windowWidth, &d.windowHeight, &d.windowSill,
        &d.windowSpacing, &d.stairWidth, &d.stairRun, &d.maxStepRise, &d.agentRadius, &d.agentHeight};
}

} // namespace

BuildingDef readBuildingDef(const Json& j, const std::string& path) {
    const Paper paper(j);
    BuildingDef d;
    const auto places = numbersOf(d);
    double n[places.size()];
    for (size_t i = 0; i < places.size(); ++i) n[i] = places[i]->toDouble();
    int32_t counts[3] = {int32_t(d.floors), d.partition, d.roof};
    const ThreadMemory memory;
    if (nemi_fdg_house_read_boxes(paper.texts(), paper.spots(), kExact, given(path), items(std::span(n)), items(std::span(counts))) != 0) throw JsonError(nemi_fdg_error());
    for (size_t i = 0; i < places.size(); ++i) *places[i] = number<Real>(n[i]);
    d.floors = uint32_t(counts[0]);
    d.partition = counts[1] != 0;
    d.roof = counts[2] != 0;
    if (!valid(d)) throw JsonError(path + ": does not fit (footprint 6..200 m, floors 1..10, the stairwell, doors and windows must fit the walls and the agent)");
    return d;
}

bool applyBuildingStyle(BuildingDef& d, const BuildingStyle& s) {
    const auto places = numbersOf(d);
    Real n[places.size()];
    for (size_t i = 0; i < places.size(); ++i) n[i] = *places[i];
    const auto& p = s.proportions;
    Real style[] = {p.windowWidth, p.windowHeight, p.windowSill, p.windowSpacing, p.doorWidth, p.doorHeight, p.floor};
    int32_t counts[] = {int32_t(std::min(d.floors, 1000u)), d.partition, d.roof};
    int32_t wants[] = {p.window, p.door, p.floorHeight, int32_t(p.minFloors), int32_t(p.maxFloors)};
    const ThreadMemory memory;
    if (!pick<Real>(nemi_fdg_house_furnish, nemi_fdg_house_furnish_float)(items(std::span(n)), items(std::span(counts)), items(std::span(style)), items(std::span(wants)))) return false;
    for (size_t i = 0; i < places.size(); ++i) *places[i] = n[i];
    d.floors = uint32_t(counts[0]);
    return true;
}

} // namespace nemi::lib::systems
