// SHA-256 (FIPS 180-4), incremental. The one copy for the engine: engine/fledge/digests.fdg. pack::Sha256 and
// meta::enc::sha256 forward here.
// No GPU twin (outside the GPU-twin rule): digests of files, downloads and signatures (I/O), not simulation or bulk compute.
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace nemi::data {

class Sha256 {
public:
    Sha256();
    void update(const void* data, size_t n);
    std::array<uint8_t, 32> finish();   // once, at the end

private:
    std::array<uint32_t, 8> state_{};
    std::array<uint8_t, 64> kept_{};    // of a block that is not full yet
    int64_t count_ = 0;
};

inline std::array<uint8_t, 32> sha256(const void* data, size_t n) {
    Sha256 s;
    s.update(data, n);
    return s.finish();
}

} // namespace nemi::data
