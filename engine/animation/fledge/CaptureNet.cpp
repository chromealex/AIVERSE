#include "engine/animation/fledge/CaptureNet.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/ReflectBytes.h"

namespace nemi::fledge {
using namespace detail;

namespace {
template <class To, class Call> bool numbers(To& to, std::string& error, Call&& call) {
    fl_arr_int out{};
    if (call(&out) != 0) {
        error = nemi_fdg_error();
        return false;
    }
    for (size_t i = 0; i < to.size() && int64_t(i) < out.len; ++i) to[i] = out.ptr[i];
    return true;
}
}

bool readCaptureWishes(const std::map<std::string, std::string>& told, const std::vector<std::string>& sets, CaptureWishes& w, std::string& error) {
    GivenTexts names, values;
    for (const auto& [name, value] : told) {
        names.list.push_back(given(name));
        values.list.push_back(given(value));
    }
    ReflectWriter usual;
    usual.word(w.model);
    usual.word(w.set);
    for (int x : {w.decoder, w.width, w.height, w.runs}) usual.number(x);
    for (float x : {w.ratio, w.padding, w.least}) usual.number(x);
    for (bool x : {w.follows, w.bgr}) usual.number(uint8_t(x));
    for (const auto& three : {w.mean, w.spread}) {
        usual.number(uint32_t(3));
        for (float x : three) usual.number(x);
    }
    const ThreadMemory memory;
    fl_arr_u8 bytes{};
    if (nemi_fdg_capture_net_read(names, values, GivenTexts(sets), items(std::span(usual.bytes)), &bytes) != 0) {
        error = nemi_fdg_error();
        return false;
    }
    ReflectReader r{bytes.ptr, size_t(bytes.len)};
    w.model = r.word();
    w.set = r.word();
    for (int* x : {&w.decoder, &w.width, &w.height, &w.runs}) r.number(*x);
    for (float* x : {&w.ratio, &w.padding, &w.least}) r.number(*x);
    for (bool* x : {&w.follows, &w.bgr}) *x = r.number<uint8_t>() != 0;
    for (auto* three : {&w.mean, &w.spread}) {
        r.count();
        for (float& x : *three) r.number(x);
    }
    return true;
}

bool captureNetSize(std::span<const int64_t> shape, int& width, int& height, std::string& error) {
    const ThreadMemory memory;
    std::array<int, 2> size{width, height};
    if (!numbers(size, error, [&](auto* to) { return nemi_fdg_capture_net_size(items(shape), width, height, to); })) return false;
    width = size[0];
    height = size[1];
    return true;
}

bool captureNetOutputs(int decoder, const std::vector<std::string>& names, std::array<int, 2>& used, std::string& error) {
    const ThreadMemory memory;
    return numbers(used, error, [&](auto* to) { return nemi_fdg_capture_net_outputs(decoder, GivenTexts(names), to); });
}

bool captureNetLayout(int decoder, std::span<const int64_t> first, std::span<const int64_t> second, const std::string& set, int points, std::array<int, 3>& sizes, std::string& error) {
    const ThreadMemory memory;
    return numbers(sizes, error, [&](auto* to) { return nemi_fdg_capture_net_layout(decoder, items(first), items(second), given(set), points, to); });
}

int capturePlaces(std::span<const float> found, std::span<const float, 4> box, int width, int height, float least, std::span<float> points, std::span<float> sure) {
    const SmallMemory memory;
    return nemi_fdg_capture_net_places(items(found), items(box), width, height, least, items(points), items(sure));
}

} // namespace nemi::fledge
