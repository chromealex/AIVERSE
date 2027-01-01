#include "RoadNet.h"
#include "Call.h"
#include <stdexcept>
#include "engine/data/Json.h"

namespace nemi::fledge {
using namespace detail;
namespace {

template <class Text> std::vector<fl_str> names(std::span<const Text> list) {
    std::vector<fl_str> out;
    out.reserve(list.size());
    for (const Text& name : list) out.push_back(given(name));
    return out;
}

// The C function of a callback: `N` is the number of the generated header for S.
template <class S, class N> N askGround(void* ground, N x, N z) {
    return value((*static_cast<const std::function<S(BasicVec2<S>)>*>(ground))({value(x), value(z)}));
}

fl_fn_str__void into(std::vector<std::string>& texts) {
    return {[](void* list, fl_str line) { static_cast<std::vector<std::string>*>(list)->push_back(text(line)); }, &texts};
}

void check(int32_t status) {
    if (!status) return;
    const char* why = nemi_fdg_error();
    throw std::runtime_error(status == 1 && why ? why : "the data of the roads is damaged");
}

template <class S> using Row = std::conditional_t<std::is_same_v<S, Fixed>, fl_arr_Fix, fl_arr_Float>;

} // namespace

template <class S>
std::vector<S> roadShapeRow(std::span<const S> net, std::span<const std::string> kinds, const std::function<S(BasicVec2<S>)>& ground,
                            std::vector<std::string>& issues) {
    std::vector<fl_str> words = names(kinds);
    void* asked = const_cast<std::function<S(BasicVec2<S>)>*>(&ground);
    const fl_fn_str__void issue = into(issues);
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

template <class S>
std::vector<S> roadChanged(std::span<const S> net, std::span<const S> order, std::span<const std::string> kinds, std::span<const uint8_t> wet,
                           int wide, std::string& error) {
    std::vector<fl_str> words = names(kinds);
    const ThreadMemory memory;
    Row<S> row{};
    if (const int32_t status = pick<S>(nemi_fdg_road_changed, nemi_fdg_road_changed_float)(items(net), items(order), items(std::span(words)),
                                                                                           items(wet), wide, &row)) {
        const char* why = nemi_fdg_error();
        error = status == 1 && why ? why : "the road network is damaged";
        return {};
    }
    return copiedAs<S>(row);
}

template <class S> std::vector<S> roadTypesRow(std::string_view rules, std::vector<std::string>& texts) {
    const ThreadMemory memory;
    Row<S> row{};
    check(pick<S>(nemi_fdg_road_types, nemi_fdg_road_types_float)(given(rules), into(texts), &row));
    return copiedAs<S>(row);
}

template <class S> std::string roadTypesSaid(std::string_view rules) {
    const ThreadMemory memory;
    fl_str out{};
    check(pick<S>(nemi_fdg_road_types_said, nemi_fdg_road_types_said_float)(given(rules), &out));
    return text(out);
}

template <class S>
std::vector<S> roadNetworkRow(const JsonRows& network, std::span<const std::string_view> kinds, std::span<const int32_t> lanes,
                              std::vector<std::string>& texts) {
    std::vector<fl_str> words = names(kinds);
    const ThreadMemory memory;
    Row<S> row{};
    check(pick<S>(nemi_fdg_road_read, nemi_fdg_road_read_float)(items(std::span(reinterpret_cast<const uint8_t*>(network.texts.data()), network.texts.size())), items(std::span(network.rows)),
                                                                items(std::span(words)), items(lanes), into(texts), &row));
    return copiedAs<S>(row);
}

template <class S> std::string roadNetworkText(std::span<const S> row, std::span<const std::string_view> texts) {
    std::vector<fl_str> words = names(texts);
    const ThreadMemory memory;
    fl_str out{};
    check(pick<S>(nemi_fdg_road_write, nemi_fdg_road_write_float)(items(row), items(std::span(words)), &out));
    return text(out);
}

template std::vector<Fixed> roadTypesRow(std::string_view, std::vector<std::string>&);
template std::vector<FloatReal> roadTypesRow(std::string_view, std::vector<std::string>&);
template std::string roadTypesSaid<Fixed>(std::string_view);
template std::string roadTypesSaid<FloatReal>(std::string_view);
template std::vector<Fixed> roadNetworkRow(const JsonRows&, std::span<const std::string_view>, std::span<const int32_t>, std::vector<std::string>&);
template std::vector<FloatReal> roadNetworkRow(const JsonRows&, std::span<const std::string_view>, std::span<const int32_t>, std::vector<std::string>&);
template std::string roadNetworkText(std::span<const Fixed>, std::span<const std::string_view>);
template std::string roadNetworkText(std::span<const FloatReal>, std::span<const std::string_view>);
template std::vector<Fixed> roadShapeRow(std::span<const Fixed>, std::span<const std::string>, const std::function<Fixed(BasicVec2<Fixed>)>&,
                                         std::vector<std::string>&);
template std::vector<FloatReal> roadShapeRow(std::span<const FloatReal>, std::span<const std::string>,
                                             const std::function<FloatReal(BasicVec2<FloatReal>)>&, std::vector<std::string>&);
template std::vector<uint8_t> roadCells(std::span<const Fixed>, std::span<const std::string>, int, int);
template std::vector<uint8_t> roadCells(std::span<const FloatReal>, std::span<const std::string>, int, int);
template std::vector<Fixed> roadChanged(std::span<const Fixed>, std::span<const Fixed>, std::span<const std::string>, std::span<const uint8_t>, int,
                                        std::string&);
template std::vector<FloatReal> roadChanged(std::span<const FloatReal>, std::span<const FloatReal>, std::span<const std::string>,
                                            std::span<const uint8_t>, int, std::string&);

} // namespace nemi::fledge
