// The kernels of neural networks (neural.fdg) give the same bits as the C++ that they took the place of, for every kernel and operation
// that does not lean on the functions of the C library (exp, log, tanh, ...), whose last bit may differ between systems.
#include "engine/core/HashPrimitives.h"
#include "engine/fledge/Neural.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

namespace kernels = nemi::fledge::neural;

namespace {

uint64_t state;
int failures = 0;

int pick(int low, int high) {
    state = nemi::splitMix64(state);
    return low + int(state % uint64_t(high - low + 1));
}
bool yes() { return pick(0, 1) != 0; }

constexpr uint32_t kConstant = 0x80000000u, kOut = 40000;

struct Step {
    uint32_t kernel = 0, count = 0;
    std::array<uint32_t, 8> slot{};
    std::array<int32_t, 64> i{};
    std::array<float, 8> f{};
};

template<class T> struct Memory {
    std::vector<T> w = std::vector<T>(40000), a = std::vector<T>(80000);
};

// Rows of the shape i[8..] get their strides at i[at..]; some axes repeat when `broadcast` is set.
void strides(Step& s, int at, int rank, bool broadcast) {
    int next = 1;
    for (int d = rank - 1; d >= 0; --d) {
        const bool repeat = broadcast && pick(0, 3) == 0;
        s.i[at + d] = repeat ? 0 : next;
        if (!repeat) next *= s.i[8 + d];
    }
}

int shape(Step& s, int rank, int most) {
    int many = 1;
    for (int d = 0; d < rank; ++d) many *= s.i[8 + d] = pick(1, most);
    return many;
}

Step made(uint32_t kernel) {
    Step s;
    s.kernel = kernel;
    auto& i = s.i;
    for (float& f : s.f) f = float(pick(-20, 20)) / 10.f;
    for (int k = 0; k < 6; ++k) s.slot[k] = uint32_t(pick(0, 8)) | (yes() ? kConstant : 0u);
    s.slot[7] = kOut;
    switch (kernel) {
    case 1: { // items of up to three operands
        const int exact[] = {0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 28, 29, 30, 31, 34, 35, 36, 39, 40, 41, 42, 43, 46, 48};
        const int rank = i[1] = pick(0, 4);
        i[0] = exact[pick(0, int(std::size(exact)) - 1)];
        i[2] = i[0] == 0 || i[0] >= 20 ? 1 : i[0] == 18 || i[0] == 19 ? 3 : 2;
        s.count = uint32_t(shape(s, rank, 9));
        for (int at : {16, 24, 32}) strides(s, at, rank, true);
        break;
    }
    case 2: { // matrices
        i[0] = pick(1, 6), i[1] = pick(1, 30), i[2] = pick(1, 20), i[3] = pick(0, 2);
        s.count = uint32_t(shape(s, i[3], 3) * i[0] * i[1]);
        for (int d = 0; d < i[3]; ++d) i[16 + d] = pick(0, 1) * i[0] * i[2], i[24 + d] = pick(0, 1) * i[1] * i[2];
        i[4] = pick(0, 1), i[5] = pick(0, 1), i[6] = pick(0, 1), i[7] = yes() ? 0 : 20;
        i[30] = pick(0, 1) * i[1], i[31] = pick(0, 1);
        break;
    }
    case 3: case 4: case 5: case 17: { // windows: convolution, transposed, pool, whole numbers
        const int groups = yes() ? 1 : pick(1, 3);
        i[0] = pick(1, 2), i[1] = groups * pick(1, 3), i[2] = pick(3, 8), i[3] = pick(4, 30), i[4] = groups * pick(1, 5);
        i[7] = pick(1, 3), i[8] = pick(1, 4), i[9] = pick(1, 2), i[10] = yes() ? 1 : pick(2, 3), i[11] = pick(1, 2), i[12] = pick(0, 3);
        i[13] = i[14] = 1, i[15] = groups, i[16] = pick(0, 1);
        i[5] = kernel == 4 ? (i[2] - 1) * i[9] + i[7] : (i[2] + 2 * i[11] - i[7]) / i[9] + 1;
        i[6] = kernel == 4 ? (i[3] - 1) * i[10] + i[8] : (i[3] + 2 * i[12] - i[8]) / i[10] + 1;
        s.count = uint32_t(i[0] * i[4] * i[5] * i[6]);
        if (kernel <= 4) i[17] = yes() ? 0 : 20;
        if (kernel == 5) s.count = uint32_t(i[0] * i[5] * i[6]), i[15] = pick(0, 2), i[16] = pick(0, 3), i[17] = pick(0, 3);
        if (kernel == 17) i[17] = pick(-5, 5), i[18] = pick(-5, 5), i[19] = pick(0, 1), i[20] = pick(0, 1);
        break;
    }
    case 6: i[0] = 1, i[1] = pick(1, 40), i[2] = pick(1, 6), s.count = uint32_t(i[2] * pick(1, 8)), s.f[0] = 1e-5f; break;
    case 7: i[0] = pick(2, 3), i[1] = pick(1, 20), i[2] = pick(1, 6), i[3] = pick(0, 1), i[4] = pick(1, 5), s.count = uint32_t(i[1] * i[2] * pick(1, 8)); break;
    case 8: {
        const int modes[] = {0, 1, 2, 3, 4, 5, 6, 7, 9, 10};
        const int rank = i[1] = pick(1, 4);
        i[0] = modes[pick(0, 9)], i[2] = 1, i[3] = pick(0, 1), s.count = 1;
        for (int d = 0; d < rank; ++d) {
            const int many = i[8 + d] = pick(1, 6);
            i[16 + d] = pick(0, 1);
            if (i[16 + d]) i[2] *= many;
            else s.count *= uint32_t(many);
        }
        break;
    }
    case 9: {
        const int rank = i[0] = pick(1, 4);
        s.count = uint32_t(shape(s, rank, 6));
        strides(s, 16, rank, true), strides(s, 24, rank, false);
        const int d = pick(0, rank - 1);
        i[1] = (i[8 + d] - 1) * i[16 + d], i[16 + d] = -i[16 + d], i[2] = pick(0, 3);
        break;
    }
    case 10: i[0] = pick(1, 9), i[1] = pick(1, 9), i[2] = pick(1, 9), s.count = uint32_t(i[1] * i[2] * pick(1, 5)); break;
    case 11: {
        const int rank = i[0] = pick(1, 4);
        i[1] = pick(0, 3), s.count = 1;
        for (int d = 0; d < rank; ++d) i[16 + d] = pick(1, 5), i[24 + d] = pick(-1, 4), s.count *= uint32_t(i[8 + d] = std::max(1, i[16 + d] + i[24 + d] + pick(0, 3)));
        break;
    }
    case 12:
        i[0] = pick(0, 1), i[1] = pick(0, 4), i[2] = pick(0, 3), i[4] = pick(1, 12), i[5] = pick(1, 12), i[6] = pick(1, 20), i[7] = pick(1, 20);
        s.f[0] = float(i[6]) / float(i[4]), s.f[1] = float(i[7]) / float(i[5]), s.count = uint32_t(pick(1, 4) * i[6] * i[7]);
        break;
    case 15: i[0] = pick(0, 1), i[1] = yes() ? 1 : pick(2, 6), i[2] = pick(1, 7), i[3] = pick(0, 1), s.count = uint32_t(i[1] * i[2] * pick(1, 6)); break;
    case 16:
        i[0] = pick(1, 8), i[1] = pick(1, 8), i[2] = pick(1, 20), i[3] = pick(0, 2);
        s.count = uint32_t(shape(s, i[3], 3) * i[0] * i[1]);
        for (int d = 0; d < i[3]; ++d) i[16 + d] = pick(0, 1) * i[0] * i[2], i[24 + d] = pick(0, 1) * i[1] * i[2];
        i[4] = pick(-5, 5), i[5] = pick(-5, 5), i[6] = pick(0, 1), i[7] = pick(0, 1);
        break;
    case 18: i[0] = pick(1, 4), i[1] = pick(0, i[0] - 1), i[2] = pick(1, 6), s.count = uint32_t(shape(s, i[0], 5)), strides(s, 16, i[0], false); break;
    case 19: case 20: {
        i[0] = pick(1, 3), i[1] = pick(1, 5), i[2] = pick(1, 8);
        const int many = shape(s, i[0], 5);
        strides(s, 16, i[0], false);
        s.count = uint32_t(many * i[1]), i[3] = pick(0, 4);
        if (kernel == 20) break;
        for (int d = 0; d < i[0]; ++d) i[16 + d] *= i[1];
        i[3] = many * i[1], s.count = uint32_t(i[1] * i[2] * pick(1, 3));
        break;
    }
    case 21: i[0] = pick(1, 12), i[1] = pick(1, 6), i[2] = pick(0, 1), i[3] = pick(0, 1), s.count = uint32_t(i[0] * i[1] * pick(1, 5)); break;
    case 22: i[0] = pick(1, 4), i[1] = shape(s, i[0], 5), i[2] = pick(0, i[1]), s.count = uint32_t(i[0] * std::max(1, i[2])); break;
    case 23: i[0] = 1, i[1] = pick(0, 1 << 30), s.count = uint32_t(pick(1, 500)); break;
    default: break;
    }
    return s;
}

template<class T> void bits(std::vector<T>& w, size_t at, int32_t v) { std::memcpy(&w[at], &v, 4); }

template<class T> void fill(Step& s, Memory<T>& m) {
    const bool whole = s.kernel >= 15 && s.kernel <= 17, small = s.kernel == 22 || yes();
    for (auto* list : {&m.w, &m.a})
        for (T& v : *list) v = whole ? T(pick(-128, 127)) : small ? T(pick(-3, 3)) : T(pick(-4000, 4000)) / T(1024);
    if (!whole) return;
    for (int k = 0; k < 400; ++k) { // bias, factors, shifts and zero points of the kernels of whole numbers
        if (s.kernel == 17) bits(m.w, size_t(30000 + k), pick(-100000, 100000));
        bits(m.w, size_t(31000 + k), (1 << 30) + pick(0, (1 << 30) - 1));
        bits(m.w, size_t(32000 + k), pick(31, 45));
        m.w[size_t(33000 + k)] = T(pick(-5, 5));
        m.w[size_t(34000 + k)] = T(pick(1, 300)) / T(64);
    }
    s.slot[3] = kConstant | 31000, s.slot[4] = kConstant | 32000, s.slot[5] = kConstant | 33000;
    s.slot[2] = kConstant | (s.kernel == 17 ? 30000u : 33000u);
    if (s.kernel == 15) s.slot[1] = kConstant | 34000;
}

template<class T> uint64_t digest(uint32_t kernel) {
    uint64_t sum = 0;
    Memory<T> m;
    state = kernel;
    for (int round = 0; round < 60; ++round) {
        Step s = made(kernel);
        if constexpr (sizeof(T) == 8)
            for (uint32_t& slot : s.slot) slot &= ~kConstant; // the constants of a plan stand in one memory
        fill(s, m);
        const kernels::Step<T> step{m.w, m.a, s.slot, s.i, s.f, s.kernel, s.count};
        if constexpr (sizeof(T) == 8) {
            kernels::run(step);
        } else { // in two parts, the second one first
            const uint32_t parts = kernels::parts(step), half = uint32_t(pick(0, int(parts)));
            kernels::run(step, half, parts);
            kernels::run(step, 0, half);
        }
        for (T v : m.a) {
            uint64_t b = 0;
            if (v == v) std::memcpy(&b, &v, sizeof(T));
            sum = nemi::splitMix64(sum ^ b);
        }
    }
    return sum;
}

template<class T> void expect(uint32_t kernel, uint64_t want) {
    const uint64_t got = digest<T>(kernel);
    if (got == want) return;
    std::printf("kernel %u of %zu bytes: 0x%llx, not 0x%llx\n", kernel, sizeof(T), (unsigned long long)got, (unsigned long long)want);
    ++failures;
}

} // namespace

int main() {
    struct Want {
        uint32_t kernel;
        uint64_t single, folded; // f32 and f64; no kernel of whole numbers is folded
    };
    constexpr Want wants[] = {
        {1, 0xcfd16d3a007e3e4e, 0xbb567b7a2a1c3bd4},
        {2, 0x230f5e9f97219776, 0x81bd0fdf7d90936e},
        {3, 0x5fd8b269c87e818c, 0x316b5008229f6a4d},
        {4, 0xd167a1d9682e3390, 0xd6cfe0b77f975a2b},
        {5, 0xf8bc7dd2371a18d1, 0x5f1e386a7d8c7fc9},
        {6, 0xa7f58c932ea46b4a, 0xe509d0424d399a10},
        {7, 0x1c9998f6fc5bc79f, 0xca6879399847194d},
        {8, 0xc93cd7797d408281, 0xc86aae9d77c5cd93},
        {9, 0x5f68e06a3f266e57, 0xfb2410ee1acfbe15},
        {10, 0x5e5b8f575ae6b325, 0x4d817db002a6bd6e},
        {11, 0x930c62d0f59eaac3, 0x8ffba52ac4d4787c},
        {12, 0x9caf92a73969c6d8, 0x494eacaed88ee894},
        {15, 0xd071786e15888954, 0},
        {16, 0x6a0066b63e1b1b64, 0},
        {17, 0x2c79539e2360c85d, 0},
        {18, 0xa2b28e84c10bdab1, 0xdac2644225877a47},
        {19, 0xddaf694401c39d7c, 0x4ca5788bdd6d47a8},
        {20, 0x17f3ca71f0f37d11, 0xade6e5e42adfb596},
        {21, 0xa49236d0d6f74da2, 0x6b98f09a343fb26c},
        {22, 0xb4cbaa51464586ac, 0xf3b22a864d6341b4},
        {23, 0x3d3aaf492da3cf25, 0xecebb807e7d29919},
    };
    for (const Want& w : wants) {
        expect<float>(w.kernel, w.single);
        if (w.folded) expect<double>(w.kernel, w.folded);
    }
    const auto factor = kernels::factor(0.75);
    if (std::ldexp(double(factor.m), -factor.n) != 0.75 || kernels::requantize(-6, factor.m, factor.n) != -4) ++failures;
    if (!failures) std::puts("neural kernels over Fledge: PASS");
    return failures != 0;
}
