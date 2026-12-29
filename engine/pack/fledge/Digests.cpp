// What engine/data/{Sha256,Base64,Checksums,PngWriter}.h declare and the codes of engine/meta/Encoding.h and
// engine/pack/Sha256.h: digests.fdg.
#include "engine/fledge/Call.h"
#include "engine/data/Base64.h"
#include "engine/data/Checksums.h"
#include "engine/data/PngWriter.h"
#include "engine/data/Sha256.h"
#include "engine/meta/Encoding.h"
#include "engine/pack/Sha256.h"
#include <algorithm>
#include <stdexcept>

namespace nemi {
namespace {
using namespace fledge::detail;

fl_arr_u8 bytes(const void* data, size_t size) {
    if (size > kMost) throw std::length_error("2 GB at most");
    return {static_cast<uint8_t*>(const_cast<void*>(data)), int64_t(size)};
}
fl_arr_u8 bytes(std::string_view s) { return bytes(s.data(), s.size()); }

std::string characters(const fl_arr_u8& list) {
    return list.len ? std::string(reinterpret_cast<const char*>(list.ptr), size_t(list.len)) : std::string();
}

std::array<uint8_t, 32> digest(const fl_arr_u8& list) {
    std::array<uint8_t, 32> out{};
    std::copy_n(list.ptr, std::min<size_t>(out.size(), size_t(list.len)), out.data());
    return out;
}
} // namespace

namespace data {

Sha256::Sha256() {
    const ThreadMemory memory;
    const auto first = nemi_fdg_sha_start();
    std::copy_n(first.ptr, state_.size(), state_.data());
}

void Sha256::update(const void* data, size_t n) {
    const auto* at = static_cast<const uint8_t*>(data);
    const ThreadMemory memory;
    while (n) {
        const size_t part = std::min(n, size_t(1) << 30);
        nemi_fdg_sha_add(items(std::span(state_)), items(std::span(kept_)), count_, bytes(at, part));
        count_ += int64_t(part);
        at += part;
        n -= part;
    }
}

std::array<uint8_t, 32> Sha256::finish() {
    const ThreadMemory memory;
    return digest(nemi_fdg_sha_end(items(std::span(state_)), items(std::span(kept_)), count_));
}

uint32_t crc32(const uint8_t* data, size_t size) {
    const ThreadMemory memory;
    return uint32_t(nemi_fdg_crc32(bytes(data, size)));
}

uint32_t adler32(const uint8_t* data, size_t size) {
    const ThreadMemory memory;
    return uint32_t(nemi_fdg_adler32(bytes(data, size)));
}

std::string base64Encode(const uint8_t* p, size_t n, bool url, bool pad) {
    const ThreadMemory memory;
    return characters(nemi_fdg_base64(bytes(p, n), url, pad));
}

bool base64DecodeLenient(std::string_view in, std::string& out, bool skipWhitespace) {
    std::array<int32_t, 1> ok{};
    const ThreadMemory memory;
    out = characters(nemi_fdg_from_base64(bytes(in), false, skipWhitespace, items(std::span(ok))));
    return ok[0] != 0;
}

std::optional<std::vector<uint8_t>> base64DecodeStrict(std::string_view s) {
    std::array<int32_t, 1> ok{};
    const ThreadMemory memory;
    auto out = copiedAs<uint8_t>(nemi_fdg_from_base64(bytes(s), true, false, items(std::span(ok))));
    if (!ok[0]) return {};
    return out;
}

std::vector<uint8_t> pngEncodeRgba8Stored(uint32_t width, uint32_t height, std::span<const uint8_t> rgba) {
    if (rgba.size() / 4 * 5 > kMost) return {};
    const ThreadMemory memory;
    return copiedAs<uint8_t>(nemi_fdg_png(bytes(rgba.data(), rgba.size()), int32_t(width), int32_t(height)));
}

} // namespace data

std::string pack::toHex(const uint8_t* data, size_t n) {
    const ThreadMemory memory;
    return characters(nemi_fdg_hex(bytes(data, n), false));
}

namespace meta::enc {

std::string hexUpper(const uint8_t* p, size_t n) {
    const ThreadMemory memory;
    return characters(nemi_fdg_hex(bytes(p, n), true));
}

std::optional<std::vector<uint8_t>> unhex(std::string_view s) {
    std::array<int32_t, 1> ok{};
    const ThreadMemory memory;
    auto out = copiedAs<uint8_t>(nemi_fdg_from_hex(bytes(s), items(std::span(ok))));
    if (!ok[0]) return {};
    return out;
}

std::array<uint8_t, 32> hmacSha256(std::string_view key, std::string_view message) {
    const ThreadMemory memory;
    return digest(nemi_fdg_hmac_sha256(bytes(key), bytes(message)));
}

bool equalBytes(const uint8_t* a, size_t an, const uint8_t* b, size_t bn) {
    return nemi_fdg_bytes_equal(bytes(a, an), bytes(b, bn));
}

} // namespace meta::enc
} // namespace nemi
