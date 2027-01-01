// The binary form of the Fledge package `reflect`: numbers with the lowest byte first, bool as a byte, a count of 4 bytes before texts and lists.
#pragma once
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace nemi::fledge {

struct ReflectReader {
    const uint8_t* at;
    size_t left;

    template <class T> void number(T& to) {
        if (left < sizeof(T)) return;
        std::memcpy(&to, at, sizeof(T));
        at += sizeof(T);
        left -= sizeof(T);
    }
    template <class T> T number() {
        T v{};
        number(v);
        return v;
    }
    size_t count() {
        const auto n = number<uint32_t>();
        return n <= left ? n : 0;
    }
    std::string word() {
        const size_t n = count();
        std::string s(reinterpret_cast<const char*>(at), n);
        at += n;
        left -= n;
        return s;
    }
};

struct ReflectWriter {
    std::vector<uint8_t> bytes;

    template <class T> void number(const T& from) {
        const auto* b = reinterpret_cast<const uint8_t*>(&from);
        bytes.insert(bytes.end(), b, b + sizeof(T));
    }
    void word(const std::string& s) {
        number(uint32_t(s.size()));
        bytes.insert(bytes.end(), s.begin(), s.end());
    }
};

} // namespace nemi::fledge
