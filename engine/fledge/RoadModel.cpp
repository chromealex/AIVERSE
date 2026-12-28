#include "RoadModel.h"
#include "Call.h"
#include <exception>
#include <stdexcept>

namespace nemi::fledge {
using namespace detail;
namespace {

std::vector<fl_str> names(std::span<const std::string> list) {
    std::vector<fl_str> out;
    for (const std::string& name : list) out.push_back(given(name));
    return out;
}

// What the functions that Fledge calls work on. Exceptions wait here, they may not pass through Fledge.
template <class S> struct Host {
    const RoadLooks& looks;
    std::vector<S>& shape;
    std::vector<std::string>& issues;
    std::vector<float> bridge;
    std::exception_ptr failed;

    template <class Work> void safely(const Work& work) {
        if (failed) return;
        try { work(); }
        catch (...) { failed = std::current_exception(); }
    }

    static Host& of(void* host) { return *static_cast<Host*>(host); }
    static float ground(void* host, float x, float z) {
        float y = 0;
        of(host).safely([&] { y = of(host).looks.ground(x, z); });
        return y;
    }
    static int32_t makeBridge(void* host, int32_t road, float length, float wide, float high) {
        Host& h = of(host);
        h.bridge.clear();
        h.safely([&] { if (h.looks.bridge) h.bridge = h.looks.bridge(road, length, wide, high); });
        return int32_t(h.bridge.size());
    }
    static float number(void* host, int32_t i) { return of(host).bridge[size_t(i)]; }
    static void issue(void* host, fl_str line) {
        of(host).safely([&] { of(host).issues.push_back(text(line)); });
    }
    template <class N> static void tell(void* host, N x) {
        const S number = value(x);
        of(host).safely([&] { of(host).shape.push_back(number); });
    }
};

struct Reader {
    std::span<const float> row;
    size_t at = 0;

    float number() { return row[at++]; }
    int count() { return int(number()); }
    std::vector<float> numbers(size_t n) {
        const auto from = row.subspan(at, n);
        at += n;
        return {from.begin(), from.end()};
    }
    std::vector<uint32_t> colors(size_t n) {
        std::vector<uint32_t> out(n);
        for (uint32_t& c : out) {
            c = uint32_t(number()) << 16;
            c |= uint32_t(number());
        }
        return out;
    }
    RoadPaper paper() {
        const size_t n = size_t(count());
        RoadPaper out;
        out.corners = numbers(n * 5);
        out.colors = colors(n);
        return out;
    }
};

} // namespace

template <class S>
RoadParts roadParts(std::span<const S> net, std::span<const std::string> kinds, const RoadLooks& looks, std::vector<S>& shape,
                    std::vector<std::string>& issues) {
    Host<S> host{looks, shape, issues, {}, {}};
    std::vector<fl_str> words = names(kinds), named = names(looks.names);
    const ThreadMemory memory;
    const auto made = pick<S>(nemi_fdg_road_model, nemi_fdg_road_model_float)(items(net), items(std::span(words)),
        items(std::span(looks.numbers)), items(std::span(named)), looks.cell, {Host<S>::ground, &host}, bool(looks.ground),
        {Host<S>::makeBridge, &host}, {Host<S>::number, &host}, looks.signals, looks.single, looks.group, {Host<S>::issue, &host},
        {Host<S>::tell, &host});
    if (host.failed) std::rethrow_exception(host.failed);
    if (made.len < 3) throw std::runtime_error("roads: the network could not be made into triangles");

    Reader from{{made.ptr, size_t(made.len)}};
    RoadParts out;
    out.parts = from.count();
    out.group = from.count();
    out.paints.resize(size_t(from.count()));
    for (auto& [kind, variant] : out.paints) {
        kind = from.count();
        variant = from.count();
    }
    out.pieces.resize(size_t(from.count()));
    for (RoadPiece& p : out.pieces) {
        p.part = from.count();
        p.material = from.count();
        const size_t n = size_t(from.count());
        const bool colored = from.count() != 0;
        p.corners = from.numbers(n * 8);
        if (colored) p.colors = from.colors(n);
    }
    for (RoadPaper* p : {&out.marks, &out.verges, &out.film}) *p = from.paper();
    const size_t puddles = size_t(from.count());
    out.puddles = from.numbers(puddles * 9);
    out.heights.resize(size_t(from.count()));
    for (RoadHeights& h : out.heights) {
        h.x = from.count();
        h.z = from.count();
        h.steps.resize(64 * 64);
        for (int16_t& y : h.steps) y = int16_t(from.count());
    }
    out.things.resize(size_t(from.count()));
    for (RoadThing& t : out.things) {
        t.model = looks.names[size_t(from.count())];
        for (float& x : t.axes) x = from.number();
        for (float& x : t.at) x = from.number();
    }
    return out;
}

template RoadParts roadParts(std::span<const Fixed>, std::span<const std::string>, const RoadLooks&, std::vector<Fixed>&,
                             std::vector<std::string>&);
template RoadParts roadParts(std::span<const FloatReal>, std::span<const std::string>, const RoadLooks&, std::vector<FloatReal>&,
                             std::vector<std::string>&);

} // namespace nemi::fledge
