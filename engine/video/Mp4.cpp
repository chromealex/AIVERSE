// Files and memory that movies are read from and written to. See Mp4.h.
#include "Mp4.h"

#include <cstring>

namespace nemi::video {

std::string_view codecName(Codec c) {
    switch (c) {
    case Codec::H264: return "h264";
    case Codec::Hevc: return "hevc";
    case Codec::Vp9: return "vp9";
    case Codec::Av1: return "av1";
    case Codec::Mjpeg: return "mjpeg";
    case Codec::Aac: return "aac";
    case Codec::PcmS16LE: return "pcm_s16le";
    case Codec::PcmS16BE: return "pcm_s16be";
    case Codec::PcmF32LE: return "pcm_f32le";
    case Codec::Opus: return "opus";
    default: return "unknown";
    }
}
bool isPcm(Codec c) { return c == Codec::PcmS16LE || c == Codec::PcmS16BE || c == Codec::PcmF32LE; }

// ---------------------------------------------------------------- sources and sinks

bool MemorySource::read(uint64_t offset, void* dst, size_t bytes) {
    if (offset > data_.size() || bytes > data_.size() - offset) return false;
    if (bytes) std::memcpy(dst, data_.data() + offset, bytes);
    return true;
}

FileSource::~FileSource() { if (f_) std::fclose(f_); }
bool FileSource::open(const std::string& path) {
    if (f_) { std::fclose(f_); f_ = nullptr; }
    f_ = std::fopen(path.c_str(), "rb");
    if (!f_) return false;
#if defined(_WIN32)
    if (_fseeki64(f_, 0, SEEK_END) != 0) return false;
    const int64_t end = _ftelli64(f_);
#else
    if (fseeko(f_, 0, SEEK_END) != 0) return false;
    const int64_t end = int64_t(ftello(f_));
#endif
    if (end < 0) return false;
    size_ = uint64_t(end);
    return true;
}
bool FileSource::read(uint64_t offset, void* dst, size_t bytes) {
    if (!f_ || offset > size_ || bytes > size_ - offset) return false;
#if defined(_WIN32)
    if (_fseeki64(f_, int64_t(offset), SEEK_SET) != 0) return false;
#else
    if (fseeko(f_, off_t(offset), SEEK_SET) != 0) return false;
#endif
    return std::fread(dst, 1, bytes, f_) == bytes;
}

bool MemorySink::write(const void* data, size_t n) {
    const auto* p = static_cast<const uint8_t*>(data);
    bytes.insert(bytes.end(), p, p + n);
    return true;
}
bool MemorySink::patch(uint64_t offset, const void* data, size_t n) {
    if (offset > bytes.size() || n > bytes.size() - offset) return false;
    std::memcpy(bytes.data() + offset, data, n);
    return true;
}

FileSink::~FileSink() { close(); }
bool FileSink::open(const std::string& path) {
    close();
    f_ = std::fopen(path.c_str(), "wb");
    pos_ = 0; ok_ = f_ != nullptr;
    return ok_;
}
bool FileSink::close() {
    if (!f_) return ok_;
    ok_ = (std::fclose(f_) == 0) && ok_;
    f_ = nullptr;
    return ok_;
}
bool FileSink::write(const void* data, size_t n) {
    if (!f_ || !ok_) return false;
    if (std::fwrite(data, 1, n, f_) != n) return ok_ = false;
    pos_ += n;
    return true;
}
bool FileSink::patch(uint64_t offset, const void* data, size_t n) {
    if (!f_ || !ok_ || offset > pos_ || n > pos_ - offset) return false;
#if defined(_WIN32)
    const bool ok = _fseeki64(f_, int64_t(offset), SEEK_SET) == 0 && std::fwrite(data, 1, n, f_) == n &&
                    _fseeki64(f_, int64_t(pos_), SEEK_SET) == 0;
#else
    const bool ok = fseeko(f_, off_t(offset), SEEK_SET) == 0 && std::fwrite(data, 1, n, f_) == n &&
                    fseeko(f_, off_t(pos_), SEEK_SET) == 0;
#endif
    return ok_ = ok;
}

} // namespace nemi::video
