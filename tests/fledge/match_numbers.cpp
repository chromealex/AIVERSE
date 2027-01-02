// Link against the same libraries as the native headless runner in each numeric mode.
#include "engine/game/fledge/MatchSession.h"
#include "tests/TestCheck.h"
#include <bit>
#include <cstdint>

int main() {
    using namespace nemi;
    const Vec3 v{Real::fromRatio(-7, 10), Real::fromRatio(1, 5), Real::fromInt(123456)};
    game::MatchArgs args;
    args.add(v);
    NEMI_TEST_CHECK(args.w.size() == 3);
    size_t i = 0;
    for (Real x : {v.x, v.y, v.z}) {
        const auto word = args.w[i++];
        NEMI_TEST_CHECK(std::bit_cast<int64_t>(x) == word);
        NEMI_TEST_CHECK(game::matchReal(word) == x);
    }
    // Preserve the sign bit even for negative zero in the floating-point build.
    const auto sign = std::bit_cast<int64_t>(uint64_t(1) << 63);
    args.add(game::matchReal(sign));
    NEMI_TEST_CHECK(args.w.back() == sign);
}
