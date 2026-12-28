#include "BigNumber.h"
#include "Call.h"
#include <algorithm>
#include <array>

namespace nemi::fledge {
using namespace detail;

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

namespace {

Huge huge(const BigFloat& x) { return BigFloatAccess::given(x); }

enum Combine { Plus, Minus, Times, Divide };
enum Change { Power, Root, Log10, Floor, Round };

std::optional<BigFloat> combined(const BigFloat& a, const BigFloat& b, Combine action) {
    const ThreadMemory memory;
    return BigFloatAccess::result(nemi_fdg_huge_combine(huge(a), huge(b), action));
}

std::optional<BigFloat> changed(const BigFloat& x, uint64_t n, Change action) {
    const ThreadMemory memory;
    return BigFloatAccess::result(nemi_fdg_huge_change(huge(x), n, action));
}

bool none(const fl_arr_int& limbs) { return limbs.len == 1 && limbs.ptr[0] < 0; }

std::array<int32_t, 10> counts(const NumberFormat& f) {
    // Below 10^0 there is no suffix to choose.
    const int shortFrom = std::clamp(f.compactFrom, 0, std::numeric_limits<int>::max() - 1) + 1;
    return {int32_t(f.notation), int32_t(f.overflow), f.digits, f.fractionDigits, shortFrom, f.fullMaxDigits,
            f.groupSize, f.groupFrom, f.suffixStep, f.trimZeros};
}

std::vector<fl_str> words(const NumberFormat& f) {
    std::vector<fl_str> out{given(f.decimal), given(f.group), given(f.exponent), given(f.minus)};
    for (const auto& s : f.suffixes) out.push_back(given(s));
    return out;
}

} // namespace

BigNumber::BigNumber(uint64_t n) {
    if (!n) return;
    const ThreadMemory memory;
    limbs_ = copied(nemi_fdg_big_of(n));
}

std::optional<BigNumber> BigNumber::parse(std::string_view digits) {
    const ThreadMemory memory;
    const auto limbs = nemi_fdg_big_parse(given(digits));
    if (none(limbs)) return {};
    BigNumber out;
    out.limbs_ = copied(limbs);
    return out;
}

std::string BigNumber::decimal() const {
    const ThreadMemory memory;
    return text(nemi_fdg_big_text(view(limbs_)));
}

int BigNumber::compare(const BigNumber& other) const {
    const ThreadMemory memory;
    return nemi_fdg_big_compare(view(limbs_), view(other.limbs_));
}

static std::optional<std::vector<uint32_t>> combined(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b, Combine action) {
    const ThreadMemory memory;
    const auto limbs = nemi_fdg_big_combine(view(a), view(b), action);
    if (none(limbs)) return {};
    return copied(limbs);
}

std::optional<BigNumber> BigNumber::plus(const BigNumber& b) const {
    auto limbs = combined(limbs_, b.limbs_, Plus);
    if (!limbs) return {};
    BigNumber out;
    out.limbs_ = std::move(*limbs);
    return out;
}

std::optional<BigNumber> BigNumber::minus(const BigNumber& b) const {
    auto limbs = combined(limbs_, b.limbs_, Minus);
    if (!limbs) return {};
    BigNumber out;
    out.limbs_ = std::move(*limbs);
    return out;
}

std::optional<BigNumber> BigNumber::times(const BigNumber& b) const {
    auto limbs = combined(limbs_, b.limbs_, Times);
    if (!limbs) return {};
    BigNumber out;
    out.limbs_ = std::move(*limbs);
    return out;
}

std::optional<BigNumber> BigNumber::dividedBy(uint32_t divisor, uint32_t* remainder) const {
    if (divisor > uint32_t(std::numeric_limits<int32_t>::max())) return {};
    const ThreadMemory memory;
    const auto limbs = nemi_fdg_big_divide(view(limbs_), int32_t(divisor));
    if (none(limbs)) return {};
    BigNumber out;
    out.limbs_ = copied(limbs);
    if (remainder) *remainder = out.limbs_.back();
    out.limbs_.pop_back();
    return out;
}

BigFloat::BigFloat(int64_t v) {
    if (v) *this = scaled(v, 0).value_or(BigFloat{});
}

std::optional<BigFloat> BigFloat::scaled(int64_t digits, int64_t power10) {
    const ThreadMemory memory;
    return BigFloatAccess::result(nemi_fdg_huge_scaled(digits, power10));
}

BigFloat BigFloat::from(const BigNumber& n) {
    const ThreadMemory memory;
    return BigFloatAccess::result(nemi_fdg_huge_of_big(view(n.limbs_))).value_or(BigFloat{});
}

std::optional<BigFloat> BigFloat::parse(std::string_view text) {
    const ThreadMemory memory;
    return BigFloatAccess::result(nemi_fdg_huge_parse(given(text)));
}

std::string BigFloat::text() const {
    const ThreadMemory memory;
    return detail::text(nemi_fdg_huge_text(huge(*this)));
}

double BigFloat::approx() const {
    const ThreadMemory memory;
    return nemi_fdg_huge_approx(huge(*this));
}

int BigFloat::compare(const BigFloat& b) const {
    const ThreadMemory memory;
    return nemi_fdg_huge_compare(huge(*this), huge(b));
}

BigFloat BigFloat::negated() const {
    BigFloat out = *this;
    if (!zero()) out.negative_ = !negative_;
    return out;
}

BigFloat BigFloat::abs() const {
    BigFloat out = *this;
    out.negative_ = false;
    return out;
}

std::optional<BigFloat> BigFloat::plus(const BigFloat& b) const { return combined(*this, b, Plus); }
std::optional<BigFloat> BigFloat::minus(const BigFloat& b) const { return combined(*this, b, Minus); }
std::optional<BigFloat> BigFloat::times(const BigFloat& b) const { return combined(*this, b, Times); }
std::optional<BigFloat> BigFloat::dividedBy(const BigFloat& b) const { return combined(*this, b, Divide); }
std::optional<BigFloat> BigFloat::pow(uint64_t n) const { return changed(*this, n, Power); }
std::optional<BigFloat> BigFloat::root(uint32_t n) const { return changed(*this, std::min(n, 65u), Root); }
std::optional<BigFloat> BigFloat::log10() const { return changed(*this, 0, Log10); }
BigFloat BigFloat::floor() const { return changed(*this, 0, Floor).value_or(*this); }
BigFloat BigFloat::rounded(int digits) const { return changed(*this, uint64_t(std::max(digits, 1)), Round).value_or(*this); }

std::optional<BigNumber> BigFloat::toBigNumber() const {
    const ThreadMemory memory;
    const auto limbs = nemi_fdg_huge_to_big(huge(*this));
    if (none(limbs)) return {};
    BigNumber out;
    out.limbs_ = copied(limbs);
    return out;
}

std::string formatNumber(const BigFloat& value, const NumberFormat& f) {
    auto numbers = counts(f);
    auto list = words(f);
    const ThreadMemory memory;
    return text(nemi_fdg_huge_shown(huge(value), items(std::span(numbers)), items(std::span(list))));
}

std::string formatNumber(const BigNumber& value, const NumberFormat& f) {
    auto numbers = counts(f);
    auto list = words(f);
    const ThreadMemory memory;
    return text(nemi_fdg_big_shown(view(value.limbs_), items(std::span(numbers)), items(std::span(list))));
}

NumberFormat numberFormatFor(std::string_view tag, Notation notation) {
    std::array<int32_t, 3> numbers{};
    const ThreadMemory memory;
    auto list = texts(nemi_fdg_number_words(given(tag), items(std::span(numbers))));
    NumberFormat f;
    f.notation = notation;
    f.compactFrom = numbers[0] - 1;
    f.groupFrom = numbers[1];
    f.suffixStep = numbers[2];
    f.decimal = std::move(list[0]);
    f.group = std::move(list[1]);
    f.exponent = std::move(list[2]);
    f.minus = std::move(list[3]);
    f.suffixes.assign(std::make_move_iterator(list.begin() + 4), std::make_move_iterator(list.end()));
    return f;
}

} // namespace nemi::fledge
