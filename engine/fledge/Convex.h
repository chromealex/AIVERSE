#pragma once
// How far apart two convex bodies are, or how deep in each other. The code is Fledge, package `geometry`. A body is given
// by its corners, at most a million, each coordinate at most 1e9 either way.
#include <array>
#include <span>

namespace nemi::fledge {

enum class Convex { Invalid, Apart, Together, Uncertain }; // Uncertain: `rounds` or rounding ended the search
struct ConvexPair {
    Convex state = Convex::Invalid;
    double distance = 0; // the depth when they are together
    std::array<double, 3> a{}, b{}; // apart: the nearest point of each
    std::array<double, 3> normal{}; // together: moving b by normal * distance parts them
};

// The tolerances are lengths above 0 and at most 1. `rounds`, from 1 to 1024, bounds the work; the depth takes up to twice as many.
ConvexPair convexPair(std::span<const std::array<double, 3>> a, std::span<const std::array<double, 3>> b,
                      double tolerance = 1e-9, double depthTolerance = 1e-7, int rounds = 64);

} // namespace nemi::fledge
