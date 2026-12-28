#include "RoadNet.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;
namespace {

std::vector<fl_str> names(std::span<const std::string> list) {
    std::vector<fl_str> out;
    for (const std::string& name : list) out.push_back(given(name));
    return out;
}

// The C function of a callback: `N` is the number of the generated header for S.
template <class S, class N> N askGround(void* ground, N x, N z) {
    return value((*static_cast<const std::function<S(BasicVec2<S>)>*>(ground))({value(x), value(z)}));
}

} // namespace

template <class S>
std::vector<S> roadShapeRow(std::span<const S> net, std::span<const std::string> kinds, const std::function<S(BasicVec2<S>)>& ground,
                            std::vector<std::string>& issues) {
    std::vector<fl_str> words = names(kinds);
    void* asked = const_cast<std::function<S(BasicVec2<S>)>*>(&ground);
    const fl_fn_str__void issue{[](void* list, fl_str line) { static_cast<std::vector<std::string>*>(list)->push_back(text(line)); }, &issues};
    const ThreadMemory memory;
    if constexpr (std::is_same_v<S, Fixed>)
        return copiedAs<S>(nemi_fdg_road_shape_of(items(net), items(std::span(words)), {askGround<S, Fix>, asked}, bool(ground), issue));
    else
        return copiedAs<S>(nemi_fdg_road_shape_of_float(items(net), items(std::span(words)), {askGround<S, Float>, asked}, bool(ground), issue));
}

template <class S>
std::vector<uint8_t> roadCells(std::span<const S> net, std::span<const std::string> kinds, int wide, int high) {
    if (wide <= 0 || high <= 0 || size_t(wide) * size_t(high) > kMost) return {};
    std::vector<fl_str> words = names(kinds);
    const ThreadMemory memory;
    return copiedAs<uint8_t>(pick<S>(nemi_fdg_road_cells, nemi_fdg_road_cells_float)(items(net), items(std::span(words)), wide, high));
}

template std::vector<Fixed> roadShapeRow(std::span<const Fixed>, std::span<const std::string>, const std::function<Fixed(BasicVec2<Fixed>)>&,
                                         std::vector<std::string>&);
template std::vector<FloatReal> roadShapeRow(std::span<const FloatReal>, std::span<const std::string>,
                                             const std::function<FloatReal(BasicVec2<FloatReal>)>&, std::vector<std::string>&);
template std::vector<uint8_t> roadCells(std::span<const Fixed>, std::span<const std::string>, int, int);
template std::vector<uint8_t> roadCells(std::span<const FloatReal>, std::span<const std::string>, int, int);

} // namespace nemi::fledge
