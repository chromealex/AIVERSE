#include "PlaceSettings.h"
#include "Call.h"

namespace nemi::fledge::place {
using namespace nemi::fledge::detail;

namespace {
// Of a large scene only what is asked for.
JsonRows only(const Json& scene, const char* name) {
    JsonRows rows;
    const size_t all = rows.object();
    if (scene.has(name)) {
        rows.member(all, name);
        rows.add(scene[name]);
    }
    return rows;
}
auto letters(const JsonRows& of) { return items(std::span(reinterpret_cast<const uint8_t*>(of.texts.data()), of.texts.size())); }
[[noreturn]] void fault() { throw JsonError(std::string("place: ") + nemi_fdg_error()); }
} // namespace

std::vector<float> settings(const Json& scene) {
    const JsonRows rows = only(scene, "place");
    const ThreadMemory memory;
    fl_arr_f32 out{};
    if (nemi_fdg_place_settings(letters(rows), items(std::span(rows.rows)), &out)) fault();
    return copiedAs<float>(out);
}

std::array<int, 3> delivery(const Json& scene, int tickRate) {
    const JsonRows rows = only(scene, "network");
    const ThreadMemory memory;
    fl_arr_int out{};
    if (nemi_fdg_place_delivery(letters(rows), items(std::span(rows.rows)), tickRate, &out)) fault();
    return {out.ptr[0], out.ptr[1], out.ptr[2]};
}
} // namespace nemi::fledge::place
