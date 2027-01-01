#pragma once
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string_view>

namespace nemi::render {
enum class ImpostorFit { Auto, Full, Trim };

inline ImpostorFit parseImpostorFit(std::string_view name) {
    if (name == "auto") return ImpostorFit::Auto;
    if (name == "full") return ImpostorFit::Full;
    if (name == "trim") return ImpostorFit::Trim;
    throw std::invalid_argument("impostor fit must be auto, full or trim");
}

// Coordinates describe pixel edges. The right and bottom edges are exclusive.
struct ImpostorRect {
    int left, top, right, bottom;
    int area() const { return (right-left)*(bottom-top); }
};

struct ImpostorMaskBounds {
    int left = std::numeric_limits<int>::max(), top = left, right = 0, bottom = 0;
    void include(int x, int y) {
        left = std::min(left,x);
        top = std::min(top,y);
        right = std::max(right,x+1);
        bottom = std::max(bottom,y+1);
    }
    // Auto takes all of the picture if that covers at most a fourth more. ModelCards.cpp calls engine/fledge/model_cards.fdg.
    ImpostorRect select(int width, int height, ImpostorFit fit) const;
};
}
