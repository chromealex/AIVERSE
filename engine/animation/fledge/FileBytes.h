// What MotionFiles.cpp and CaptureFiles.cpp share: documents and structs on their way to Fledge and back.
#pragma once
#include "engine/data/Json.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/ReflectBytes.h"

namespace nemi::animation {

// A document as Fledge gets it.
struct Paper {
    JsonRows all;
    explicit Paper(const Json& json) { all.add(json); }
    fledge::detail::Items texts() const { return fledge::detail::items(std::span(reinterpret_cast<const uint8_t*>(all.texts.data()), all.texts.size())); }
    fledge::detail::Items spots() const { return fledge::detail::items(std::span(all.rows)); }
};
#define PAPER(p) (p).texts(), (p).spots()

struct Reading : fledge::ReflectReader {
    explicit Reading(const fl_arr_u8& from) : ReflectReader{from.ptr, size_t(from.len)} {}
    bool flag() { return number<uint8_t>() != 0; }
    void floats(void* to, size_t many) { // as many as fit
        const size_t bytes = std::min(count() * sizeof(float), left) / sizeof(float) * sizeof(float);
        std::memcpy(to, at, std::min(bytes, many * sizeof(float)));
        at += bytes;
        left -= bytes;
    }
    std::vector<float> floats() {
        fledge::ReflectReader peek = *this;
        std::vector<float> out(std::min(peek.count(), peek.left / sizeof(float)));
        floats(out.data(), out.size());
        return out;
    }
};

struct Writing : fledge::ReflectWriter {
    void flag(bool b) { number(uint8_t(b)); }
    void floats(const float* from, size_t many) {
        number(uint32_t(many));
        const auto* b = reinterpret_cast<const uint8_t*>(from);
        bytes.insert(bytes.end(), b, b + many * sizeof(float));
    }
    void count(size_t many) { number(uint32_t(many)); }
    fledge::detail::Items items() const { return fledge::detail::items(std::span(bytes)); }
};

// Calls something that gives a value or fails; the reason goes to `error`. Only inside of a ThreadMemory.
template <class Out, class Call> bool worked(Out& out, std::string& error, Call&& call) {
    if (call(&out) == 0) return true;
    error = nemi_fdg_error();
    return false;
}
template <class Out, class Call> Out need(Call&& call) {
    Out out{};
    std::string error;
    if (!worked(out, error, call)) throw JsonError(error);
    return out;
}

} // namespace nemi::animation
