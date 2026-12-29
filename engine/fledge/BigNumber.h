#pragma once
// Numbers beyond 64 bits and their text for players. The code is Fledge, package `bignum`; it uses only integers, so
// every platform gives the same result to the last digit.
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

// Exact whole numbers from 0 to 4104 digits. No result where it would be below 0 or longer.
class BigNumber {
public:
    static constexpr size_t maxLimbs = 456; // of 9 digits
    BigNumber(uint64_t n = 0);
    static std::optional<BigNumber> parse(std::string_view digits);
    std::string decimal() const;
    bool zero() const { return limbs_.empty(); }
    int compare(const BigNumber& other) const; // -1, 0 or 1
    bool operator==(const BigNumber&) const = default;
    std::optional<BigNumber> plus(const BigNumber& b) const;
    std::optional<BigNumber> minus(const BigNumber& b) const;
    std::optional<BigNumber> times(const BigNumber& b) const;
    // By 1 to 2147483647.
    std::optional<BigNumber> dividedBy(uint32_t divisor, uint32_t* remainder = nullptr) const;

private:
    friend class BigFloat;
    friend struct BigNumberAccess;
    friend std::string formatNumber(const BigNumber&, const struct NumberFormat&);
    std::vector<uint32_t> limbs_; // the lowest first, no 0 at the end
};

// Signed numbers with 18 digits and an exponent of up to 10^15 either way, for growing economies. Rounded half away from
// zero. No result where it would be too large or has no value; too small gives 0.
class BigFloat {
public:
    static constexpr int precision = 18;
    BigFloat() = default;
    BigFloat(int64_t v);
    static std::optional<BigFloat> scaled(int64_t digits, int64_t power10); // (15, -1) is 1.5
    static BigFloat from(const BigNumber& n);
    static std::optional<BigFloat> parse(std::string_view text); // "-12.5", "1e300", up to 8192 bytes

    bool zero() const { return !mantissa_; }
    bool negative() const { return negative_; }
    uint64_t mantissa() const { return mantissa_; } // 18 digits, or 0
    int64_t exponent() const { return exponent_; }  // of the first digit: 3 for 1234, -2 for 0.05
    bool operator==(const BigFloat&) const = default;
    std::string text() const; // "0" or "-1.25e7"; parse gives the same number again
    double approx() const;    // for bars and curves, never for state

    int compare(const BigFloat& b) const; // -1, 0 or 1
    bool operator<(const BigFloat& b) const { return compare(b) < 0; }
    BigFloat negated() const;
    BigFloat abs() const;
    std::optional<BigFloat> plus(const BigFloat& b) const;
    std::optional<BigFloat> minus(const BigFloat& b) const;
    std::optional<BigFloat> times(const BigFloat& b) const;
    std::optional<BigFloat> dividedBy(const BigFloat& b) const;
    std::optional<BigFloat> pow(uint64_t n) const;
    std::optional<BigFloat> root(uint32_t n) const; // n from 1 to 64, of a number that is not below 0
    std::optional<BigFloat> sqrt() const { return root(2); }
    std::optional<BigFloat> log10() const; // with an error of 6e-8
    BigFloat floor() const;
    BigFloat rounded(int digits) const;             // to 1 to 18 digits in all
    std::optional<BigNumber> toBigNumber() const;   // the whole part of a number that is not below 0

private:
    friend struct BigFloatAccess;
    bool negative_ = false;
    uint64_t mantissa_ = 0;
    int64_t exponent_ = 0;
};

enum class Notation : uint8_t { Full, Suffix, Scientific, Engineering, Letters };

struct NumberFormat {
    Notation notation = Notation::Suffix;
    Notation overflow = Notation::Scientific; // after the last suffix: Scientific, Engineering or Letters ("aa", "ab", ...)
    int digits = 3;         // 1 to 18; a short number shows this many, or all of its whole part
    int fractionDigits = 2; // Full: digits after the point
    int compactFrom = 3;    // numbers below 10^compactFrom are not shortened
    int fullMaxDigits = 36; // Full: longer numbers become Scientific
    std::string decimal = ".";
    std::string group = ","; // empty for no groups
    int groupSize = 3;
    int groupFrom = 4;  // whole parts of this many digits are grouped
    int suffixStep = 3; // digits per suffix: 3, or 4 for man and oku
    std::vector<std::string> suffixes = {"", "K", "M", "B", "T", "Qa", "Qi", "Sx", "Sp", "Oc", "No", "Dc"};
    std::string exponent = "e";
    std::string minus = "-";
    bool trimZeros = true; // no zeros at the end of a fraction
};

std::string formatNumber(const BigFloat& value, const NumberFormat& f = {});
// Full shows every digit, up to fullMaxDigits of them.
std::string formatNumber(const BigNumber& value, const NumberFormat& f = {});
// The format of a language such as "ru", "pt-BR" or "ja"; English for others.
NumberFormat numberFormatFor(std::string_view tag, Notation notation = Notation::Suffix);

// A game's own words: `lookup` gives an optional text for number.decimal, number.group, number.exponent,
// number.suffixStep (3 or 4) and number.suffixes (from the first shortened tier on, such as "K|M|B|T").
template <class Lookup> NumberFormat applyNumberOverrides(NumberFormat f, Lookup&& lookup) {
    if (auto v = lookup(std::string_view("number.decimal"))) f.decimal = *v;
    if (auto v = lookup(std::string_view("number.group"))) f.group = *v;
    if (auto v = lookup(std::string_view("number.exponent"))) f.exponent = *v;
    if (auto v = lookup(std::string_view("number.suffixStep")))
        if (*v == "3" || *v == "4") f.suffixStep = (*v)[0] - '0';
    if (auto v = lookup(std::string_view("number.suffixes"))) {
        f.suffixes = {"", ""};
        for (char c : *v) {
            if (c == '|') f.suffixes.emplace_back();
            else f.suffixes.back() += c;
        }
    }
    return f;
}

} // namespace nemi::fledge
