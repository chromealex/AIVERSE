#include "engine/core/PhysicalUnits.h"
#include "tests/AlwaysCheck.h"
#include <iostream>

using aiverse::Fixed;
using namespace aiverse::units;

int main() {
    using enum Unit;
    constexpr auto length = convert({Fixed::fromInt(1250), Millimeter}, Meter);
    static_assert(length && length->value == Fixed::fromRatio(5, 4));
    constexpr auto lo = std::numeric_limits<int64_t>::min();
    constexpr auto hi = std::numeric_limits<int64_t>::max();
    auto check = [](Fixed value, Unit from, Unit to, Fixed expected) {
        auto result = convert({value, from}, to);
        AIVERSE_TEST_CHECK(result && result->unit == to && result->value == expected);
    };
    auto pair = [&](Unit large, Unit small, int64_t factor) {
        check(Fixed::fromInt(1), large, small, Fixed::fromInt(factor));
        check(Fixed::fromInt(-factor), small, large, Fixed::fromInt(-1));
    };
    pair(Meter, Millimeter, 1000);
    pair(Centimeter, Millimeter, 10);
    pair(Kilogram, Gram, 1000);
    pair(Minute, Second, 60);
    pair(Second, Millisecond, 1000);
    pair(Turn, Degree, 360);
    pair(Kilopascal, Pascal, 1000);
    pair(Newton, Millinewton, 1000);
    pair(MetersPerSecond, MillimetersPerSecond, 1000);
    pair(MetersPerSecondSquared, MillimetersPerSecondSquared, 1000);
    pair(Kilohertz, Hertz, 1000);
    pair(Hertz, BeatsPerMinute, 60);
    pair(Millivolt, Microvolt, 1000);
    pair(SquareMeter, SquareCentimeter, 10000);
    pair(SquareCentimeter, SquareMillimeter, 100);
    pair(CubicMeter, CubicMillimeter, 1000000000);
    pair(Liter, Milliliter, 1000);
    pair(CubicCentimeter, Milliliter, 1);
    check({}, Celsius, Kelvin, Fixed::fromRatio(27315, 100));
    check(Fixed::fromRatio(23315, 100), Kelvin, Celsius, Fixed::fromInt(-40));
    check(Fixed::fromInt(90), Degree, Turn, Fixed::fromRatio(1, 4));
    check(Fixed::fromRaw(5), Millimeter, Centimeter, Fixed::fromRaw(1));
    check(Fixed::fromRaw(-5), Millimeter, Centimeter, Fixed::fromRaw(-1));
    check(Fixed::fromRaw(-4), Millimeter, Centimeter, {});
    check(Fixed::fromRaw(lo), Millimeter, Meter, Fixed::fromRaw(-9223372036854776LL));
    for (auto bound : {lo, hi}) {
        for (unsigned i = 0; i < static_cast<unsigned>(Count); ++i) {
            const auto u = static_cast<Unit>(i);
            AIVERSE_TEST_CHECK(parseUnit(symbol(u)) == u);
            auto saved = Quantity{Fixed::fromRaw(bound), u};
            const auto name = symbol(saved.unit);
            const auto raw = saved.value.raw;
            auto restored = Quantity{Fixed::fromRaw(raw), *parseUnit(name)};
            check(restored.value, restored.unit, u, saved.value);
        }
        const auto limit = bound / 1000000000;
        check(Fixed::fromRaw(limit), CubicMeter, CubicMillimeter, Fixed::fromRaw(limit * 1000000000));
        AIVERSE_TEST_CHECK(!convert({Fixed::fromRaw(limit + (bound < 0 ? -1 : 1)), CubicMeter}, CubicMillimeter));
    }
    AIVERSE_TEST_CHECK(!convert({Fixed::fromRaw(hi), Celsius}, Kelvin));
    AIVERSE_TEST_CHECK(!convert({Fixed::fromRaw(lo), Kelvin}, Celsius));
    AIVERSE_TEST_CHECK(!convert({{}, Meter}, SquareMeter));
    AIVERSE_TEST_CHECK(!convert({{}, Hertz}, Second));
    AIVERSE_TEST_CHECK(!convert({{}, Count}, Count));
    AIVERSE_TEST_CHECK(!convert({{}, Meter}, static_cast<Unit>(255)));
    AIVERSE_TEST_CHECK(!parseUnit("ML") && !parseUnit("") && symbol(Count).empty());
    std::cout << "Physical units: 12 dimensions, 30 symbols, reference conversions and bounds passed\n";
}
