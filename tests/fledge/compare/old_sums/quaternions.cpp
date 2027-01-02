// Reference for quaternions.fdg. Build twice with NEMI_NUMERIC_FLOAT=0,1.
#include "engine/core/FixedQuaternion.h"
#include <bit>
#include <cstdio>

using namespace nemi;

int main() {
    uint64_t state = 5, sum = 14695981039346656037ull;
    auto roll = [&](int64_t count) {
        state = state * 6364136223846793005ull + 1442695040888963407ull;
        return int64_t(state >> 33) % count;
    };
    auto mix = [&](uint64_t word) { sum = (sum ^ word) * 1099511628211ull; };
    auto feed = [&](Real v) { mix(v == Real{} ? 0 : std::bit_cast<uint64_t>(v)); };
    auto add = [&](std::optional<FixedQuaternion> q) {
        if (!q) return mix(7);
        feed(q->x); feed(q->y); feed(q->z); feed(q->w);
    };
    auto vector = [&](std::optional<Vec3> v) {
        if (!v) return mix(7);
        feed(v->x); feed(v->y); feed(v->z);
    };
    constexpr int sizes[] = {200, 65536, 65536, 65536, 140000};
    for (int i = 0; i < 20000; ++i) {
        Real n[8];
        int limit = sizes[roll(5)];
        for (auto& x : n) x = fromQ16(roll(2 * limit) - limit);
        auto t = fromQ16(roll(80000) - 7000);
        FixedQuaternion p{n[0], n[1], n[2], n[3]};
        auto q = roll(4) == 0 ? FixedQuaternion{n[0], n[1] + fromQ16(60), n[2], n[3]}
                              : FixedQuaternion{n[4], n[5], n[6], n[7]};
        Vec3 v{n[4] * Real::fromInt(90), n[5] * Real::fromInt(3), n[6]};
        add(fxQuaternionNormalize(p));
        add(fxQuaternionMultiply(p, q));
        add(fxQuaternionAxisAngle(v, t * Real::fromInt(5)));
        add(fxQuaternionNlerp(p, q, t));
        add(fxQuaternionSlerp(p, q, t));
        add(fxQuaternionInverse(p));
        vector(fxQuaternionRotate(p, v));
        if (auto axes = fxQuaternionBasis(p)) {
            vector(axes->right);
            add(fxQuaternionFromBasis(*axes));
        }
        add(fxQuaternionLookRotation(v, {n[0], n[1], n[2]}));
        if ((i + 1) % 5000 == 0) std::printf("%d %llu\n", i + 1, (unsigned long long)sum);
    }
}
