#pragma once
// The kernels of neural networks (engine/neural/NeuralOps.h), written in Fledge: engine/fledge/neural.fdg.
#include <cstdint>
#include <span>

namespace nemi::fledge::neural {

// The memories of a network and the numbers of one step (StepParams).
template<class T> struct Step {
    std::span<const T> w;
    std::span<T> a;
    std::span<const uint32_t, 8> slot;
    std::span<const int32_t, 64> i;
    std::span<const float, 8> f;
    uint32_t kernel = 0, count = 0;
};

// How many parts of the step can run at the same time: rows of a convolution (for up to four channels at once), else items.
uint32_t parts(const Step<float>& s);
// The parts from..to; several threads may call this for different parts of one step.
void run(const Step<float>& s, uint32_t from, uint32_t to);
void run(const Step<float>& s);
// A step of constants while a network is planned: everything stands in `a`.
void run(const Step<double>& s);

struct Factor {
    int32_t m = 0, n = 31;
};
Factor factor(double r);
int32_t requantize(int32_t sum, int32_t m, int32_t n);

} // namespace nemi::fledge::neural
