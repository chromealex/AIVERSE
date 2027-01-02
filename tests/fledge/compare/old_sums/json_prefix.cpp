// Link with engine/data/Json.cpp and engine/core/Fixed.cpp.
// Corresponding raw binary64 results in tests/fledge/modules/json_prefix_test.fdg.
#include "engine/data/Json.h"
#include <bit>
#include <cmath>
#include <cstdint>
#include <iostream>

int main() {
    using nemi::Json;
    std::cout << std::hex;
    for (const auto* s : {"", ".x", " -x", " -0x", "\t+.5 tail", "12e-?", "-1E2!",
                          "1_2", " -InfinitY!", "1e9999", "-1e-9999", "0x.8p+2z",
                          "0X1.fP-", "0x1.00000000000008p0", "0x1.00000000000008001p0",
                          "0x1.fffffffffffff8p1023", "-0x1p-1075", "0x3p-1075",
                          "0x1p-1022", "0x1.fffffffffffffp1023", "5e-324", "1.7976931348623157e308",
                          "0.1000000000000000055511151231257827021181583404541015625"})
        std::cout << std::bit_cast<uint64_t>(Json::numberText(s).toDouble(42)) << '\n';
    return !(std::isnan(Json::numberText(" +NaN(foo)").toDouble(42)) &&
             Json::numberText(std::string("3\0e2",4)).toDouble(42)==3 && Json().toDouble(42)==42);
}
