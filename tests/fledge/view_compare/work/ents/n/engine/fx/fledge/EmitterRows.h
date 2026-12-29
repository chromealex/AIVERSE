#pragma once
#include "engine/fledge/Call.h"
#include <array>
#include <bit>
namespace nemi::fx::rows { using namespace fledge::detail;
inline int64_t bits(float x) { return std::bit_cast<int32_t>(x); }
struct Inside {
    explicit Inside(fl_memory* m) : before(nemi_fdg_memory_use(m)) {}
    ~Inside() { nemi_fdg_memory_use(before); }
    fl_memory* before;
};
}
