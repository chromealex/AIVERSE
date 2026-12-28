#include "engine/core/CoordinateFrames.h"
#include "tests/AlwaysCheck.h"
#include <iostream>

using namespace nemi;
using namespace nemi::frames;

int main() {
    const Vec3 o{100_fx, -20_fx, 30_fx};
    const Real half = Real::fromRatio(1, 2);
    const Landmarks marks{o, o + Vec3{0_fx, half, 0_fx}, o + Vec3{2_fx, 0_fx, 0_fx},
                         o + Vec3{0_fx, 0_fx, 3_fx}};
    const auto image = Frame::calibrate(7, marks);
    const auto device = Frame::aligned(7, o, units::Unit::Meter);
    const auto other = Frame::aligned(8, o, units::Unit::Meter);
    NEMI_TEST_CHECK(image && device && other);
    const Vec3 index{20_fx, -5_fx, 10_fx};
    const Vec3 delta{-10_fx, 10_fx, 30_fx};
    NEMI_TEST_CHECK(image->toWorld(index) == o + delta);
    NEMI_TEST_CHECK(image->toWorld(index, Kind::Displacement) == delta);
    NEMI_TEST_CHECK(image->fromWorld(delta, Kind::Displacement) == index);
    NEMI_TEST_CHECK(image->fromWorld(o + delta) == index);
    NEMI_TEST_CHECK(image->mapTo(*device, index) == delta / 1000_fx);
    NEMI_TEST_CHECK(!image->mapTo(*other, index));
    const auto cm = Frame::aligned(7, {}, units::Unit::Centimeter);
    NEMI_TEST_CHECK(cm);
    NEMI_TEST_CHECK(device->mapTo(*cm, {1_fx, 0_fx, 0_fx}, Kind::Displacement) == (Vec3{100_fx, 0_fx, 0_fx}));
    NEMI_TEST_CHECK(device->mapTo(*cm, {}) == o / 10_fx);
    NEMI_TEST_CHECK(!Frame::aligned(7, {}, units::Unit::Second));
    NEMI_TEST_CHECK(!Frame::calibrate(0, marks));
    NEMI_TEST_CHECK(!Frame::calibrate(7, {o, o, marks.y, marks.z}));
    NEMI_TEST_CHECK(!Frame::calibrate(7, {o, marks.x, marks.y, marks.x + marks.y - o}));
    NEMI_TEST_CHECK(!Frame::calibrate(7, {o, marks.x, marks.y, marks.x + Vec3{0_fx, 0_fx, fromQ16(1)}}));
    // Non-axis-aligned long step leaks into a tiny second axis after Q16 normalization.
    if constexpr (kDeterministicSimulation)
        NEMI_TEST_CHECK(!Frame::calibrate(7, {{}, {10000_fx, 3333_fx, {}},
                                                 {{}, half, {}}, {{}, {}, 1_fx}}));
    const Vec3 bad{fromQ16(INT64_MIN), {}, {}};
    NEMI_TEST_CHECK(!Frame::aligned(7, bad, units::Unit::Meter));
    NEMI_TEST_CHECK(!image->fromWorld(bad) && !image->toWorld(bad));
    NEMI_TEST_CHECK(!device->toWorld({2000_fx, {}, {}}));
    NEMI_TEST_CHECK(!image->fromWorld({{}, 600000_fx, {}}));

    const auto oblique = Frame::calibrate(7, {{}, {3_fx, 4_fx, {}}, {-4_fx, 3_fx, {}}, {1_fx, {}, 2_fx}});
    NEMI_TEST_CHECK(oblique);
    int64_t worst = 0;
    for (int x = -8; x <= 8; ++x) {
        for (int y = -8; y <= 8; ++y) {
            const Vec3 p{Real::fromInt(x), Real::fromInt(y), 3_fx};
            const auto world = oblique->toWorld(p);
            NEMI_TEST_CHECK(world);
            const auto restored = oblique->fromWorld(*world);
            NEMI_TEST_CHECK(restored);
            const auto err = *restored - p;
            for (auto d : {err.x, err.y, err.z}) worst = std::max(worst, q16(fxAbs(d)));
        }
    }
    NEMI_TEST_CHECK(worst <= 32);

    History history;
    NEMI_TEST_CHECK(!history.at(0));
    NEMI_TEST_CHECK(history.append(5, *image));
    NEMI_TEST_CHECK(!history.append(5, *device) && !history.append(4, *device));
    NEMI_TEST_CHECK(!history.append(8, *other));
    NEMI_TEST_CHECK(history.append(9, *device));
    NEMI_TEST_CHECK(!history.at(4) && history.at(5) && history.at(8) && history.at(9));
    NEMI_TEST_CHECK(history.at(8)->toWorld(index) == o + delta);
    NEMI_TEST_CHECK(history.at(9)->toWorld(index) == device->toWorld(index));
    const auto bytes = history.encode();
    History copy;
    NEMI_TEST_CHECK(copy.restore(bytes) && copy.encode() == bytes);
    NEMI_TEST_CHECK(copy.at(UINT32_MAX) && copy.at(UINT32_MAX)->toWorld(index) == device->toWorld(index));
    for (size_t n = 0; n < bytes.size(); ++n) NEMI_TEST_CHECK(!copy.restore(bytes.substr(0, n)));
    NEMI_TEST_CHECK(!copy.restore(bytes + "x"));
    for (size_t offset : {0, 4, 8 + 104, 8 + 104 + 4}) {
        auto corrupt = bytes;
        corrupt[offset] = 0;
        NEMI_TEST_CHECK(!copy.restore(corrupt));
    }
    auto singular = bytes;
    singular.replace(8 + 104 + 8 + 24, 24, bytes, 8 + 104 + 8, 24);
    NEMI_TEST_CHECK(!copy.restore(singular) && copy.encode() == bytes);
    History full;
    for (size_t i = 0; i < History::kCapacity; ++i) NEMI_TEST_CHECK(full.append(uint32_t(i), *image));
    NEMI_TEST_CHECK(!full.append(UINT32_MAX, *device));
    NEMI_TEST_CHECK(copy.restore(full.encode()) && copy.encode() == full.encode());
    std::cout << "289 oblique round trips, worst error " << worst
              << " Q16 steps. Frame mapping, bounds and transactional history passed.\n";
}
