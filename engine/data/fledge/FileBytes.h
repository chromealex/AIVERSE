// Documents and structs of files on their way to Fledge and back.
#pragma once
#include "engine/data/Json.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/ReflectBytes.h"

namespace nemi::fledge::detail {

// A document as Fledge gets it.
struct Paper : JsonRows {
    explicit Paper(const Json& json) { add(json); }
};
inline Items textsOf(const JsonRows& all) { return items(std::span(reinterpret_cast<const uint8_t*>(all.texts.data()), all.texts.size())); }
inline Items spotsOf(const JsonRows& all) { return items(std::span(all.rows)); }
#define PAPER(p) textsOf(p), spotsOf(p)

struct Reading : ReflectReader {
    explicit Reading(const fl_arr_u8& from) : ReflectReader{from.ptr, size_t(from.len)} {}
    bool flag() { return number<uint8_t>() != 0; }
    void floats(void* to, size_t many) { // as many as fit
        const size_t bytes = std::min(count() * sizeof(float), left) / sizeof(float) * sizeof(float);
        std::memcpy(to, at, std::min(bytes, many * sizeof(float)));
        at += bytes;
        left -= bytes;
    }
    // Numbers that lie one after the other, `per` for each item.
    template <class T> void list(std::vector<T>& to, size_t per = 1) {
        const size_t one = sizeof(T) / per;
        ReflectReader peek = *this;
        const size_t many = std::min(peek.count(), peek.left / one) / per;
        to.resize(many);
        count();
        if (many) std::memcpy(static_cast<void*>(to.data()), at, many * sizeof(T));
        at += many * sizeof(T);
        left -= many * sizeof(T);
    }
    std::vector<float> floats() {
        ReflectReader peek = *this;
        std::vector<float> out(std::min(peek.count(), peek.left / sizeof(float)));
        floats(out.data(), out.size());
        return out;
    }
};

struct Writing : ReflectWriter {
    void flag(bool b) { number(uint8_t(b)); }
    void floats(const float* from, size_t many) {
        number(uint32_t(many));
        const auto* b = reinterpret_cast<const uint8_t*>(from);
        bytes.insert(bytes.end(), b, b + many * sizeof(float));
    }
    void count(size_t many) { number(uint32_t(many)); }
    Items items() const { return detail::items(std::span(bytes)); }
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

} // namespace nemi::fledge::detail
