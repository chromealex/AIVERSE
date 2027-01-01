// The report and the pictures of the check for dead ends (softlock_report.fdg), for engine/game/SoftlockMap.cpp.
#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace nemi::fledge::softlock {

struct Look { // the order is that of softlock_report.look_of; a list begins with its length
    std::vector<int64_t> row;
    std::vector<std::string> names;
    template <class T> void add(T v) { row.push_back(int64_t(v)); }
    template <class List> void list(const List& all) {
        add(all.size());
        for (const auto v : all) add(v);
    }
};
// `place` gives where a cell lies: 0 x, 1 height, 2 z. The answer is JSON.
std::string report(const Look& look, const char* status, const std::function<double(int cell, int axis)>& place);
std::vector<uint8_t> picture(const Look& look, const std::vector<uint8_t>& walkable, int finding, int size, int& width, int& height); // RGBA

} // namespace nemi::fledge::softlock
