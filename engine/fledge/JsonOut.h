// Documents that Fledge wrote with json_out.fdg.
#pragma once
#include <cstdint>
#include <string>
#include "engine/data/Json.h"

namespace nemi::fledge {
template <class List> Json jsonFrom(const List& list) {
    Json out;
    if (!list.len) return out;
    const int32_t* at = list.ptr;
    JsonRows::read(out, at, [&at] {
        const auto size = size_t(*at++);
        std::string s(reinterpret_cast<const char*>(at), size);
        at += (size + 3) / 4;
        return s;
    });
    return out;
}
} // namespace nemi::fledge
