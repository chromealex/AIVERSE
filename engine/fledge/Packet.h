// Structs of C++ as one list of numbers for Fledge (packet.fdg) and back. A struct says its fields once, for both ways, next to it:
//     template <class F> void fields(RouteRules& r, F&& f) { f(r.lines, r.smooth); }
#pragma once
#include <array>
#include <bit>
#include <concepts>
#include <cstdint>
#include <cstring>
#include <functional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
#include "engine/core/Fixed.h"
#include "engine/data/Json.h"

namespace nemi::fledge {
class Packed {
public:
    std::vector<int64_t> n;
    std::vector<const Json*> kept;   // what the other side only gives back
    template <class... T> void operator()(const T&... all) { (one(all), ...); }

private:
    template <class T> void one(const T& v) {
        if constexpr (std::is_same_v<T, Fixed>) n.push_back(int64_t(v.bits()));
        else if constexpr (std::is_same_v<T, FloatReal>) n.push_back(std::bit_cast<int64_t>(v.v));
        else if constexpr (std::is_integral_v<T> || std::is_enum_v<T>) n.push_back(int64_t(v));
        else fields(const_cast<T&>(v), *this);   // only read by this
    }
    template <class S> void one(const BasicVec2<S>& v) { one(v.x), one(v.y); }
    template <class S> void one(const BasicVec3<S>& v) { one(v.x), one(v.y), one(v.z); }
    void one(const Json& v) {
        if (v.isNull()) return n.push_back(-1);
        kept.push_back(&v);
        n.push_back(-2 - int64_t(kept.size()));
    }
    void one(const std::string& s) {
        n.push_back(int64_t(s.size()));
        const size_t at = n.size();
        n.resize(at + (s.size() + 7) / 8);
        if (!s.empty()) std::memcpy(&n[at], s.data(), s.size());
    }
    template <class T> void one(const std::vector<T>& all) {
        n.push_back(int64_t(all.size()));
        for (const T& v : all) one(v);
    }
    template <class T, size_t N> void one(const std::array<T, N>& all) {
        for (const T& v : all) one(v);
    }
    template <class A, class B> void one(const std::pair<A, B>& v) { one(v.first), one(v.second); }
};

class Unpacked {
public:
    // Values of a document come as their rows: `rows` finds them (RulesDoc::at). Those that went there come back out of `kept`.
    using Rows = std::function<const Json&(int64_t row)>;
    template <class List> explicit Unpacked(const List& list, Rows rows = {}, const Packed* sent = nullptr)
        : at_(list.ptr), rows_(std::move(rows)), sent_(sent) {}
    template <class... T> void operator()(T&... all) { (one(all), ...); }
    template <class T> T get() {
        T v{};
        one(v);
        return v;
    }

private:
    const int64_t* at_;
    Rows rows_;
    const Packed* sent_;
    template <class T> void one(T& v) {
        if constexpr (std::is_same_v<T, Fixed>) v = Fixed::fromRaw(*at_++);
        else if constexpr (std::is_same_v<T, FloatReal>) v.v = std::bit_cast<double>(*at_++);
        else if constexpr (std::is_integral_v<T> || std::is_enum_v<T>) v = T(*at_++);
        else fields(v, *this);
    }
    template <class S> void one(BasicVec2<S>& v) { one(v.x), one(v.y); }
    template <class S> void one(BasicVec3<S>& v) { one(v.x), one(v.y), one(v.z); }
    void one(Json& v) {
        const int64_t row = *at_++;
        if (row == -1) v = Json();
        else if (row == -2) v = Json::parse(get<std::string>());   // made by the other side
        else v = row < 0 ? *sent_->kept[size_t(-3 - row)] : rows_(row);
    }
    void one(std::string& s) {
        s.resize(size_t(*at_++));
        if (!s.empty()) std::memcpy(s.data(), at_, s.size());
        at_ += (s.size() + 7) / 8;
    }
    template <class T> void one(std::vector<T>& all) {
        all.clear();
        all.resize(size_t(*at_++));
        for (T& v : all) one(v);
    }
    template <class T, size_t N> void one(std::array<T, N>& all) {
        for (T& v : all) one(v);
    }
    template <class A, class B> void one(std::pair<A, B>& v) { one(v.first), one(v.second); }
};
} // namespace nemi::fledge
