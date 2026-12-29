#pragma once
// The digits of BigNumber and BigFloat for calls into Fledge.
#include "BigNumber.h"
#include "Call.h"
#include <optional>

namespace nemi::fledge {

struct BigFloatAccess {
    static Huge given(const BigFloat& x) {
        Huge out{};
        out.digits = x.mantissa_;
        out.exponent = x.exponent_;
        out.negative = x.negative_;
        return out;
    }
    static std::optional<BigFloat> result(const Huge& x) {
        if (x.digits == 1) return {};
        BigFloat out;
        out.negative_ = x.negative;
        out.mantissa_ = x.digits;
        out.exponent_ = x.exponent;
        return out;
    }
};

struct BigNumberAccess {
    static std::vector<uint32_t>& limbs(BigNumber& x) { return x.limbs_; }
    static const std::vector<uint32_t>& limbs(const BigNumber& x) { return x.limbs_; }
};

} // namespace nemi::fledge
