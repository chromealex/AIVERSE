#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aiverse::lib::strategy {
// Exact nonnegative integers, with a fixed allocation ceiling. No floating-point rounding.
// BigFloat (below) covers signed, fractional and astronomically large values; formatNumber prints both.
class BigNumber {
public:
    static constexpr uint32_t base = 1000000000;
    static constexpr size_t maxLimbs = 456;
    BigNumber(uint64_t n=0) { while(n) { limbs_.push_back(uint32_t(n%base)); n/=base; } }
    static std::optional<BigNumber> parse(std::string_view s) {
        if(s.empty()||s.size()>maxLimbs*9) return {};
        for(char c:s) if(c<'0'||c>'9') return {};
        BigNumber n;
        for(size_t end=s.size();end>0;) {
            size_t begin=end>9?end-9:0;uint32_t part=0;
            for(size_t i=begin;i<end;++i) part=part*10+uint32_t(s[i]-'0');
            n.limbs_.push_back(part);end=begin;
        }
        n.trim();return n;
    }
    std::string decimal() const {
        if(limbs_.empty()) return "0";
        std::string out=std::to_string(limbs_.back());
        for(size_t i=limbs_.size()-1;i>0;--i) {
            auto part=std::to_string(limbs_[i-1]);out.append(9-part.size(),'0');out+=part;
        }
        return out;
    }
    bool zero() const { return limbs_.empty(); }
    int compare(const BigNumber& other) const {
        if(limbs_.size()!=other.limbs_.size()) return limbs_.size()<other.limbs_.size()?-1:1;
        for(size_t i=limbs_.size();i>0;--i) if(limbs_[i-1]!=other.limbs_[i-1]) return limbs_[i-1]<other.limbs_[i-1]?-1:1;
        return 0;
    }
    bool operator==(const BigNumber&) const = default;
    std::optional<BigNumber> plus(const BigNumber& b) const {
        BigNumber out;uint64_t carry=0;size_t n=std::max(limbs_.size(),b.limbs_.size());
        for(size_t i=0;i<n||carry;++i) {
            if(i==maxLimbs) return {};
            uint64_t sum=carry+(i<limbs_.size()?limbs_[i]:0)+(i<b.limbs_.size()?b.limbs_[i]:0);
            out.limbs_.push_back(uint32_t(sum%base));carry=sum/base;
        }
        return out;
    }
    std::optional<BigNumber> minus(const BigNumber& b) const {
        if(compare(b)<0) return {};
        BigNumber out=*this;int64_t borrow=0;
        for(size_t i=0;i<out.limbs_.size();++i) {
            int64_t v=int64_t(limbs_[i])-(i<b.limbs_.size()?b.limbs_[i]:0)-borrow;
            borrow=v<0;out.limbs_[i]=uint32_t(v+(borrow?base:0));
        }
        out.trim();return out;
    }
    std::optional<BigNumber> times(const BigNumber& b) const {
        if(zero()||b.zero()) return BigNumber{};
        if(limbs_.size()+b.limbs_.size()>maxLimbs+1) return {};
        BigNumber out;out.limbs_.assign(limbs_.size()+b.limbs_.size(),0);
        for(size_t i=0;i<limbs_.size();++i) {
            uint64_t carry=0;
            for(size_t j=0;j<b.limbs_.size()||carry;++j) {
                uint64_t v=out.limbs_[i+j]+carry+(j<b.limbs_.size()?uint64_t(limbs_[i])*b.limbs_[j]:0);
                out.limbs_[i+j]=uint32_t(v%base);carry=v/base;
            }
        }
        out.trim();if(out.limbs_.size()>maxLimbs) return {};return out;
    }
    std::optional<BigNumber> dividedBy(uint32_t divisor,uint32_t* remainder=nullptr) const {
        if(!divisor) return {};
        BigNumber out=*this;uint64_t rest=0;
        for(size_t i=limbs_.size();i>0;--i) {uint64_t v=rest*base+limbs_[i-1];out.limbs_[i-1]=uint32_t(v/divisor);rest=v%divisor;}
        out.trim();if(remainder) *remainder=uint32_t(rest);return out;
    }
private:
    void trim(){while(!limbs_.empty()&&!limbs_.back()) limbs_.pop_back();}
    std::vector<uint32_t> limbs_;
};

// Signed decimal floating number for incremental economies and rates far beyond int64 or the
// 4104 digits of BigNumber: value = sign * mantissa * 10^(exponent-17), where mantissa is 0 or has
// exactly 18 digits. Only integer arithmetic (no libm, no FPU state), so every operation gives the
// same bits on every platform and compiler: safe inside deterministic ECS ticks and replays.
// Rounding is half away from zero at 18 significant digits. Results whose exponent would leave
// [-maxExponent, maxExponent] fail (overflow) or become zero (underflow).
class BigFloat {
public:
    static constexpr int precision = 18;
    static constexpr uint64_t low = 100000000000000000ull;   // 10^17, smallest mantissa
    static constexpr uint64_t high = 1000000000000000000ull; // 10^18, mantissa bound
    static constexpr int64_t maxExponent = 1000000000000000; // |exponent| <= 10^15
    static constexpr size_t maxText = 8192;

    BigFloat() = default;
    BigFloat(int64_t v) {
        if(v) *this = compose(v < 0, v < 0 ? uint64_t(0) - uint64_t(v) : uint64_t(v), 0).value_or(BigFloat{});
    }
    static BigFloat fromUnsigned(uint64_t v) { return compose(false, v, 0).value_or(BigFloat{}); }
    // mantissaDigits * 10^power10, e.g. (15, -1) is 1.5.
    static std::optional<BigFloat> scaled(int64_t mantissaDigits, int64_t power10) {
        if(power10 > 4 * maxExponent || power10 < -4 * maxExponent) return {};
        bool neg = mantissaDigits < 0;
        return compose(neg, neg ? uint64_t(0) - uint64_t(mantissaDigits) : uint64_t(mantissaDigits), power10);
    }
    // Exact integers become BigFloat rounded to 18 significant digits.
    static BigFloat from(const BigNumber& n) { return *parse(n.decimal()); }

    bool zero() const { return !mantissa_; }
    bool negative() const { return negative_; }
    uint64_t mantissa() const { return mantissa_; }
    // Decimal exponent of the leading digit: 1234 -> 3, 0.05 -> -2. Zero has exponent 0.
    int64_t exponent() const { return exponent_; }
    bool operator==(const BigFloat&) const = default;

    // Accepts "-12.5", "1e300", "3.2E-7", "+0.001" and integers of any length (up to 8192 chars).
    static std::optional<BigFloat> parse(std::string_view s) {
        if(s.empty() || s.size() > maxText) return {};
        size_t i = 0; bool neg = false;
        if(s[i] == '+' || s[i] == '-') { neg = s[i] == '-'; ++i; }
        uint64_t digits = 0; int kept = 0; int64_t power = 0; bool any = false, dot = false, roundUp = false, seenNonZero = false;
        for(; i < s.size(); ++i) {
            char c = s[i];
            if(c == '.') { if(dot) return {}; dot = true; continue; }
            if(c < '0' || c > '9') break;
            any = true;
            if(c != '0') seenNonZero = true;
            if(!seenNonZero) { if(dot) --power; continue; }
            if(kept < precision) { digits = digits * 10 + uint64_t(c - '0'); ++kept; if(dot) --power; }
            else { if(kept == precision) { roundUp = c >= '5'; ++kept; } if(!dot) ++power; }
        }
        if(!any) return {};
        if(i < s.size()) {
            if(s[i] != 'e' && s[i] != 'E') return {};
            ++i; bool eneg = false;
            if(i < s.size() && (s[i] == '+' || s[i] == '-')) { eneg = s[i] == '-'; ++i; }
            if(i == s.size() || s.size() - i > 16) return {};
            int64_t e = 0;
            for(; i < s.size(); ++i) { if(s[i] < '0' || s[i] > '9') return {}; e = e * 10 + (s[i] - '0'); }
            power += eneg ? -e : e;
        }
        if(!digits) return BigFloat{};
        if(roundUp) ++digits;
        return compose(neg, digits, power);
    }
    // Canonical text: "0" or "[-]d[.ddd]e<exponent>"; parse(text()) == *this.
    std::string text() const {
        if(zero()) return "0";
        std::string m = std::to_string(mantissa_);
        while(m.size() > 1 && m.back() == '0') m.pop_back();
        std::string out = negative_ ? "-" : "";
        out += m[0];
        if(m.size() > 1) { out += '.'; out.append(m, 1, std::string::npos); }
        return out + "e" + std::to_string(exponent_);
    }
    // Presentation only (bars, curves): not for simulation state. Saturates to +-inf/0.
    double approx() const {
        if(zero()) return 0;
        double v = double(mantissa_) / double(low);
        int64_t e = std::clamp<int64_t>(exponent_, -400, 400);
        v *= std::pow(10.0, double(e));
        return negative_ ? -v : v;
    }

    int compare(const BigFloat& b) const {
        if(negative_ != b.negative_) {
            if(zero() && b.zero()) return 0;
            return negative_ ? -1 : 1;
        }
        int magnitude = compareMagnitude(b);
        return negative_ ? -magnitude : magnitude;
    }
    bool operator<(const BigFloat& b) const { return compare(b) < 0; }
    BigFloat negated() const { BigFloat r = *this; if(!zero()) r.negative_ = !negative_; return r; }
    BigFloat abs() const { BigFloat r = *this; r.negative_ = false; return r; }

    std::optional<BigFloat> plus(const BigFloat& b) const {
        if(b.zero()) return *this;
        if(zero()) return b;
        const BigFloat* x = this; const BigFloat* y = &b;
        if(x->compareMagnitude(*y) < 0) std::swap(x, y);
        int64_t d = x->exponent_ - y->exponent_;
        if(d > 19) return *x;
        if(x->negative_ == y->negative_) {
            uint64_t sum = x->mantissa_ + roundDiv(y->mantissa_, pow10(int(d)));
            return compose(x->negative_, sum, x->exponent_ - 17);
        }
        // Different signs: one guard digit keeps cancellation accurate; |x| >= |y| so no underflow.
        uint64_t diff = x->mantissa_ * 10 - roundDiv(y->mantissa_ * 10, pow10(int(d)));
        return compose(x->negative_, diff, x->exponent_ - 18);
    }
    std::optional<BigFloat> minus(const BigFloat& b) const { return plus(b.negated()); }
    std::optional<BigFloat> times(const BigFloat& b) const {
        if(zero() || b.zero()) return BigFloat{};
        constexpr uint64_t base = 1000000000;
        uint64_t a1 = mantissa_ / base, a0 = mantissa_ % base, b1 = b.mantissa_ / base, b0 = b.mantissa_ % base;
        // P = a1*b1*10^18 + (a1*b0 + a0*b1)*10^9 + a0*b0, folded into base-10^9 limbs l3..l0.
        uint64_t c0 = a0 * b0, cx = a1 * b0, cy = a0 * b1;
        uint64_t l0 = c0 % base, m1 = cx % base + cy % base + c0 / base;
        uint64_t l1 = m1 % base, m2 = a1 * b1 + cx / base + cy / base + m1 / base;
        uint64_t l2 = m2 % base, l3 = m2 / base;
        uint64_t top = l3 * base + l2, rest = l1 * base + l0; // P = top*10^18 + rest
        bool neg = negative_ != b.negative_;
        int64_t e = exponent_ + b.exponent_;
        if(top >= low) return compose(neg, top + (rest >= high / 2 ? 1 : 0), e - 16);
        uint64_t m = top * 10 + rest / low, r = rest % low;
        return compose(neg, m + (r >= low / 2 ? 1 : 0), e - 17);
    }
    std::optional<BigFloat> dividedBy(const BigFloat& b) const {
        if(b.zero()) return {};
        if(zero()) return BigFloat{};
        uint64_t d = b.mantissa_, q = mantissa_ / d, r = mantissa_ % d; int64_t p = 0;
        while(q < low) { r *= 10; q = q * 10 + r / d; r %= d; --p; }
        if(r >= d - r) ++q;
        return compose(negative_ != b.negative_, q, p + exponent_ - b.exponent_);
    }
    // Repeated squaring; error grows with log2(n) roundings, still bit-identical everywhere.
    std::optional<BigFloat> pow(uint64_t n) const {
        BigFloat result{1}, base = *this;
        while(n) {
            if(n & 1) { auto r = result.times(base); if(!r) return {}; result = *r; }
            n >>= 1;
            if(n) { auto sq = base.times(base); if(!sq) return {}; base = *sq; }
        }
        return result;
    }
    // n-th root of a nonnegative value (n in 1..64) by Newton iteration from above.
    std::optional<BigFloat> root(uint32_t n) const {
        if(!n || n > 64 || (negative_ && !zero())) return {};
        if(zero() || n == 1) return *this;
        int64_t start = exponent_ >= 0 ? exponent_ / int64_t(n) + 1 : -((-exponent_ - 1) / int64_t(n));
        auto x = scaled(1, start); if(!x) return {};
        BigFloat count{int64_t(n)}, previous{int64_t(n - 1)};
        for(int i = 0; i < 400; ++i) {
            auto power = x->pow(n - 1); if(!power) return {};
            auto quotient = dividedBy(*power); if(!quotient) return {};
            auto weighted = x->times(previous); if(!weighted) return {};
            auto sum = weighted->plus(*quotient); if(!sum) return {};
            auto next = sum->dividedBy(count); if(!next) return {};
            if(next->compare(*x) >= 0) break;
            x = next;
        }
        return x;
    }
    std::optional<BigFloat> sqrt() const { return root(2); }
    // log10 of a positive value, accurate to about 6e-8 (24 fractional bits by repeated squaring).
    std::optional<BigFloat> log10() const {
        if(zero() || negative_) return {};
        BigFloat y = *this; y.exponent_ = 0; // [1, 10)
        const BigFloat ten{10};
        int64_t bits = 0;
        for(int i = 0; i < 24; ++i) {
            auto sq = y.times(y); if(!sq) return {};
            y = *sq; bits <<= 1;
            if(y.compare(ten) >= 0) { y.exponent_ -= 1; bits |= 1; }
        }
        auto fraction = BigFloat{bits}.dividedBy(BigFloat{int64_t(1) << 24});
        return BigFloat{exponent_}.plus(*fraction);
    }
    // Rounds toward minus infinity.
    BigFloat floor() const {
        if(zero() || exponent_ >= 17) return *this;
        if(exponent_ < 0) return negative_ ? BigFloat{-1} : BigFloat{};
        uint64_t unit = pow10(int(17 - exponent_)), kept = mantissa_ / unit * unit;
        if(negative_ && kept != mantissa_) kept += unit;
        return compose(negative_, kept, exponent_ - 17).value_or(BigFloat{});
    }
    // Rounds to `digits` significant digits (1..18), half away from zero.
    BigFloat rounded(int digits) const {
        if(zero() || digits >= precision) return *this;
        digits = std::max(digits, 1);
        uint64_t unit = pow10(precision - digits);
        return compose(negative_, roundDiv(mantissa_, unit) * unit, exponent_ - 17).value_or(*this);
    }
    // Exact integer part of a nonnegative value; fails for negatives or beyond BigNumber capacity.
    std::optional<BigNumber> toBigNumber() const {
        if(negative_ && !zero()) return {};
        BigFloat f = floor();
        if(f.zero()) return BigNumber{};
        if(f.exponent_ + 1 > int64_t(BigNumber::maxLimbs * 9)) return {};
        std::string m = std::to_string(f.mantissa_);
        if(f.exponent_ >= 17) m.append(size_t(f.exponent_ - 17), '0');
        else m.resize(size_t(f.exponent_ + 1));
        return BigNumber::parse(m);
    }

    static uint64_t pow10(int n) { uint64_t v = 1; while(n-- > 0) v *= 10; return v; }

private:
    // Half away from zero; n / d with d > 0.
    static uint64_t roundDiv(uint64_t n, uint64_t d) { uint64_t q = n / d, r = n % d; return r >= d - r ? q + 1 : q; }
    int compareMagnitude(const BigFloat& b) const {
        if(zero() || b.zero()) return zero() == b.zero() ? 0 : (zero() ? -1 : 1);
        if(exponent_ != b.exponent_) return exponent_ < b.exponent_ ? -1 : 1;
        return mantissa_ == b.mantissa_ ? 0 : (mantissa_ < b.mantissa_ ? -1 : 1);
    }
    // value = m * 10^power10 for any uint64 m.
    static std::optional<BigFloat> compose(bool neg, uint64_t m, int64_t power10) {
        if(!m) return BigFloat{};
        int n = 1; for(uint64_t t = m; t >= 10; t /= 10) ++n;
        if(n > precision) {
            int k = n - precision;
            m = roundDiv(m, pow10(k)); power10 += k;
            if(m == high) { m = low; ++power10; }
        } else {
            m *= pow10(precision - n); power10 -= precision - n;
        }
        int64_t e = power10 + 17;
        if(e > maxExponent) return {};
        if(e < -maxExponent) return BigFloat{};
        BigFloat out; out.negative_ = neg; out.mantissa_ = m; out.exponent_ = e;
        return out;
    }
    bool negative_ = false;
    uint64_t mantissa_ = 0;
    int64_t exponent_ = 0;
};

// ---------------------------------------------------------------- display formatting
// UI text for BigFloat. Pure string building from the integer digits, so the same number gives
// the same text on every platform. Formatting never changes simulation state.
enum class Notation : uint8_t { Full, Suffix, Scientific, Engineering, Letters };

struct NumberFormat {
    Notation notation = Notation::Suffix;
    // Notation once the suffix table ends: Scientific, Engineering or Letters ("aa", "ab", ...).
    Notation overflow = Notation::Scientific;
    int digits = 3;                 // significant digits in compact notations (1..18)
    int fractionDigits = 2;         // Full: decimal places (trailing zeros trimmed when trimZeros)
    int compactFrom = 3;            // compact notations print |x| < 10^compactFrom in full
    int fullMaxDigits = 36;         // Full falls back to Scientific above this many integer digits
    std::string decimal = ".";
    std::string group = ",";        // empty: no grouping
    int groupSize = 3;
    int groupFrom = 4;              // group integer parts with at least this many digits (5 for "1000")
    int suffixStep = 3;             // digits per suffix tier: 3 (K, M) or 4 (ja/zh/ko: man, oku)
    std::vector<std::string> suffixes = {"", "K", "M", "B", "T", "Qa", "Qi", "Sx", "Sp", "Oc", "No", "Dc"};
    std::string exponent = "e";
    std::string minus = "-";
    bool trimZeros = true;
};

namespace number_detail {
inline std::string grouped(const std::string& integer, const NumberFormat& f) {
    if(f.group.empty() || f.groupSize <= 0 || int(integer.size()) < f.groupFrom) return integer;
    std::string out;
    size_t first = integer.size() % size_t(f.groupSize);
    if(!first) first = size_t(f.groupSize);
    out.append(integer, 0, first);
    for(size_t i = first; i < integer.size(); i += size_t(f.groupSize)) { out += f.group; out.append(integer, i, size_t(f.groupSize)); }
    return out;
}
// Digits of |x| with `intDigits` digits before the separator (may be <= 0 for 0.00ddd) and
// `fraction` digits after it. x must already be rounded so the digits are exact.
inline std::string fixed(const BigFloat& x, int64_t intDigits, int fraction, const NumberFormat& f) {
    std::string m = x.zero() ? std::string(size_t(BigFloat::precision), '0') : std::to_string(x.mantissa());
    std::string integer, frac;
    for(int64_t i = 0; i < intDigits; ++i) integer += i < int64_t(m.size()) ? m[size_t(i)] : '0';
    if(integer.empty()) integer = "0";
    for(int64_t i = intDigits; i < intDigits + fraction; ++i) frac += i >= 0 && i < int64_t(m.size()) ? m[size_t(i)] : '0';
    if(f.trimZeros) while(!frac.empty() && frac.back() == '0') frac.pop_back();
    std::string out = grouped(integer, f);
    if(!frac.empty()) out += f.decimal + frac;
    return out;
}
inline std::string letters(int64_t index) {
    // 0 -> "aa", 25 -> "az", 26 -> "ba", 675 -> "zz", 676 -> "aaa".
    int width = 2; int64_t span = 26 * 26;
    while(index >= span && width < 14) { index -= span; span *= 26; ++width; }
    std::string out(size_t(width), 'a');
    for(int i = width - 1; i >= 0; --i) { out[size_t(i)] = char('a' + index % 26); index /= 26; }
    return out;
}
inline int clampDigits(int d) { return std::clamp(d, 1, BigFloat::precision); }
} // namespace number_detail

inline std::string formatNumber(const BigFloat& value, const NumberFormat& f = {}) {
    using namespace number_detail;
    if(value.zero()) return "0";
    const std::string sign = value.negative() ? f.minus : "";
    const BigFloat x = value.abs();
    const int sig = clampDigits(f.digits);
    auto scientific = [&](BigFloat r, bool engineering) {
        int64_t e = r.exponent(), shift = engineering ? ((e % 3) + 3) % 3 : 0;
        int64_t shown = e - shift;
        std::string text = fixed(r, shift + 1, std::max<int>(0, sig - int(shift) - 1), f);
        return sign + text + f.exponent + std::to_string(shown);
    };
    if(f.notation == Notation::Full) {
        const int fraction = std::clamp(f.fractionDigits, 0, BigFloat::precision);
        if(x.exponent() + 1 > f.fullMaxDigits) return scientific(x.rounded(sig), false);
        // Round at the last shown decimal place.
        int keep = int(std::clamp<int64_t>(x.exponent() + 1 + fraction, 0, BigFloat::precision));
        if(keep == 0) {
            // Below the last place: rounds to 0 or to one unit of the last place.
            auto half = BigFloat::scaled(5, -int64_t(fraction) - 1);
            if(half && x.compare(*half) >= 0) {
                BigFloat unit = *BigFloat::scaled(1, -int64_t(fraction));
                return sign + fixed(unit, unit.exponent() + 1, fraction, f);
            }
            return "0";
        }
        BigFloat r = x.rounded(keep);
        return sign + fixed(r, r.exponent() + 1, fraction, f);
    }
    // Small values print plainly (every integer digit kept); very small ones use scientific notation.
    BigFloat r = x.rounded(std::max<int>(sig, int(std::clamp<int64_t>(x.exponent() + 1, 1, BigFloat::precision))));
    if(r.exponent() < f.compactFrom) {
        if(r.exponent() < -6) return scientific(x.rounded(sig), f.notation == Notation::Engineering);
        int fraction = int(std::max<int64_t>(0, int64_t(sig) - 1 - r.exponent()));
        return sign + fixed(r, r.exponent() + 1, fraction, f);
    }
    if(f.notation == Notation::Scientific) return scientific(x.rounded(sig), false);
    if(f.notation == Notation::Engineering) return scientific(x.rounded(sig), true);
    // Suffix tiers; keep every integer digit of the scaled value, at least `sig` digits.
    const int step = std::clamp(f.suffixStep, 1, 9);
    // Round once; a carry (999.7 -> 1000) only adds an integer digit, which is shown exactly.
    BigFloat s = x.rounded(std::max(sig, int(x.exponent() % step) + 1));
    int64_t tier = s.exponent() / step;
    int intDigits = int(s.exponent() % step) + 1;
    int fraction = std::max(0, sig - intDigits);
    std::string body = fixed(s, intDigits, fraction, f);
    if(tier < int64_t(f.suffixes.size())) return sign + body + f.suffixes[size_t(tier)];
    Notation over = f.notation == Notation::Letters ? Notation::Letters : f.overflow;
    if(over == Notation::Letters) return sign + body + letters(tier - int64_t(f.suffixes.size()));
    return scientific(x.rounded(sig), over == Notation::Engineering);
}

// Exact integers: Full notation prints every digit (up to fullMaxDigits); compact ones round.
inline std::string formatNumber(const BigNumber& value, const NumberFormat& f = {}) {
    std::string digits = value.decimal();
    if(f.notation == Notation::Full && int(digits.size()) <= f.fullMaxDigits) return number_detail::grouped(digits, f);
    return formatNumber(BigFloat::from(value), f);
}

// Separators and short suffixes for a language tag ("ru", "pt-BR", "ja"). Unknown tags get English.
inline NumberFormat numberFormatFor(std::string_view tag, Notation notation = Notation::Suffix) {
    std::string base;
    for(char c : tag) { if(c == '-' || c == '_') break; base += char(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c); }
    NumberFormat f; f.notation = notation;
    // Suffix tables are UTF-8 bytes, escaped so the header compiles without a source-charset flag.
    const std::string nbsp = "\xC2\xA0", narrow = "\xE2\x80\xAF";
    if(base == "ru") { f.decimal = ","; f.group = nbsp; f.groupFrom = 5; f.suffixes = {"", nbsp + "\xD1\x82\xD1\x8B\xD1\x81.", nbsp + "\xD0\xBC\xD0\xBB\xD0\xBD", nbsp + "\xD0\xBC\xD0\xBB\xD1\x80\xD0\xB4", nbsp + "\xD1\x82\xD1\x80\xD0\xBB\xD0\xBD"}; }
    else if(base == "uk") { f.decimal = ","; f.group = nbsp; f.groupFrom = 5; f.suffixes = {"", nbsp + "\xD1\x82\xD0\xB8\xD1\x81.", nbsp + "\xD0\xBC\xD0\xBB\xD0\xBD", nbsp + "\xD0\xBC\xD0\xBB\xD1\x80\xD0\xB4", nbsp + "\xD1\x82\xD1\x80\xD0\xBB\xD0\xBD"}; }
    else if(base == "de") { f.decimal = ","; f.group = "."; f.suffixes = {"", nbsp + "Tsd.", nbsp + "Mio.", nbsp + "Mrd.", nbsp + "Bio.", nbsp + "Brd."}; }
    else if(base == "fr") { f.decimal = ","; f.group = narrow; f.suffixes = {"", nbsp + "k", nbsp + "M", nbsp + "Md", nbsp + "Bn"}; }
    else if(base == "es") { f.decimal = ","; f.group = "."; f.groupFrom = 5; f.suffixes = {"", nbsp + "mil", nbsp + "M", nbsp + "mil" + nbsp + "M", nbsp + "B"}; }
    else if(base == "pt") { f.decimal = ","; f.group = "."; f.suffixes = {"", nbsp + "mil", nbsp + "mi", nbsp + "bi", nbsp + "tri"}; }
    else if(base == "it") { f.decimal = ","; f.group = "."; f.suffixes = {"", "", nbsp + "Mln", nbsp + "Mrd", nbsp + "Bln"}; }
    else if(base == "pl") { f.decimal = ","; f.group = nbsp; f.groupFrom = 5; f.suffixes = {"", nbsp + "tys.", nbsp + "mln", nbsp + "mld", nbsp + "bln"}; }
    else if(base == "tr") { f.decimal = ","; f.group = "."; f.suffixes = {"", nbsp + "B", nbsp + "Mn", nbsp + "Mr", nbsp + "Tn"}; }
    else if(base == "ja") { f.suffixStep = 4; f.suffixes = {"", "\xE4\xB8\x87", "\xE5\x84\x84", "\xE5\x85\x86", "\xE4\xBA\xAC", "\xE5\x9E\x93"}; }
    else if(base == "zh") { f.suffixStep = 4; f.suffixes = {"", "\xE4\xB8\x87", "\xE4\xBA\xBF", "\xE4\xB8\x87\xE4\xBA\xBF"}; }
    else if(base == "ko") { f.suffixStep = 4; f.suffixes = {"", "\xEB\xA7\x8C", "\xEC\x96\xB5", "\xEC\xA1\xB0", "\xEA\xB2\xBD"}; }
    // it has no short form for thousands: tier 1 prints in full digits instead of a suffix.
    if(base == "it") f.compactFrom = 6;
    return f;
}

// Hook for the game's localization tables (engine/i18n stays independent of libraries): pass a
// lookup such as [&](std::string_view k) -> std::optional<std::string> { if(loc.has(k)) return loc.tr(k); return {}; }.
// Keys: number.decimal, number.group, number.exponent, number.suffixStep, number.suffixes
// (tiers from 10^step upwards separated by '|', e.g. "K|M|B|T").
template<class Lookup> NumberFormat applyNumberOverrides(NumberFormat f, Lookup&& lookup) {
    if(auto v = lookup(std::string_view("number.decimal"))) f.decimal = *v;
    if(auto v = lookup(std::string_view("number.group"))) f.group = *v;
    if(auto v = lookup(std::string_view("number.exponent"))) f.exponent = *v;
    if(auto v = lookup(std::string_view("number.suffixStep"))) { if(*v == "3" || *v == "4") f.suffixStep = (*v)[0] - '0'; }
    if(auto v = lookup(std::string_view("number.suffixes"))) {
        std::vector<std::string> list{""}; std::string part;
        for(char c : *v) { if(c == '|') { list.push_back(part); part.clear(); } else part += c; }
        list.push_back(part);
        f.suffixes = std::move(list);
    }
    return f;
}
}
