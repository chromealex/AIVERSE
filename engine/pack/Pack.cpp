// Files, keys and what is open; the contents of a pack are read by engine/fledge/pack_file.fdg.
#include "Pack.h"
#include "engine/core/HashPrimitives.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

#include "third_party/monocypher/monocypher.h"
#include "engine/core/Obfuscate.h"
#include "engine/fledge/Zstd.h"

namespace nemi::pack {

namespace {
using namespace fledge::detail;

// 64-bit file offsets: long is 32-bit on Windows (MSVC and MinGW), so plain fseek/ftell stop at 2 GiB.
// Other 32-bit hosts (long 32-bit) remain limited to 2 GiB packs.
#ifdef _WIN32
int seekFile(std::FILE* f, int64_t off, int whence) { return _fseeki64(f, off, whence); }
int64_t tellFile(std::FILE* f) { return _ftelli64(f); }
#else
int seekFile(std::FILE* f, int64_t off, int whence) { return std::fseek(f, long(off), whence); }
int64_t tellFile(std::FILE* f) { return std::ftell(f); }
#endif

class FileSource final : public Source {
public:
    explicit FileSource(std::FILE* f) : f_(f) {
        seekFile(f_, 0, SEEK_END);
        const int64_t n = tellFile(f_);
        size_ = n > 0 ? uint64_t(n) : 0;
    }
    ~FileSource() override { std::fclose(f_); }
    uint64_t size() const override { return size_; }
    bool read(uint64_t off, void* dst, size_t n) override {
        if (off > size_ || n > size_ - off) return false;
        if (seekFile(f_, int64_t(off), SEEK_SET) != 0) return false;
        return std::fread(dst, 1, n, f_) == n;
    }

private:
    std::FILE* f_;
    uint64_t size_ = 0;
};

class MemorySource final : public Source {
public:
    explicit MemorySource(std::string b) : b_(std::move(b)) {}
    uint64_t size() const override { return b_.size(); }
    bool read(uint64_t off, void* dst, size_t n) override {
        if (off > b_.size() || n > b_.size() - off) return false;
        std::memcpy(dst, b_.data() + off, n);
        return true;
    }
    const uint8_t* mapped() const override { return reinterpret_cast<const uint8_t*>(b_.data()); }

private:
    std::string b_;
};

bool fail(std::string* err, const std::string& msg) { if (err) *err = msg; return false; }

fl_arr_u8 bytes(const void* data, size_t size) {
    return {static_cast<uint8_t*>(const_cast<void*>(data)), int64_t(size)};
}

} // namespace

std::unique_ptr<Source> openFileSource(const std::string& path) {
    std::FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return nullptr;
    return std::make_unique<FileSource>(f);
}

std::unique_ptr<Source> memorySource(std::string bytes) { return std::make_unique<MemorySource>(std::move(bytes)); }

std::string normalizePath(std::string_view p) {
    const ThreadMemory memory;
    return text(nemi_fdg_pack_plain_path(given(p)));
}

uint64_t hashBytes(const void* data, size_t n) {
    return fnv1a64(static_cast<const uint8_t*>(data), n);
}

std::unique_ptr<Pack> Pack::openFile(const std::string& path, std::string* error) {
    return openFile(path, nullptr, error);
}

std::unique_ptr<Pack> Pack::openFile(const std::string& path, const Key* key, std::string* error) {
    auto src = openFileSource(path);
    if (!src) { fail(error, "cannot open " + path); return nullptr; }
    auto p = open(std::move(src), key, error);
    if (p) p->setName(path);
    else if (error) *error = path + ": " + *error;
    return p;
}

std::unique_ptr<Pack> Pack::open(std::unique_ptr<Source> src, std::string* error) {
    return open(std::move(src), nullptr, error);
}

std::unique_ptr<Pack> Pack::open(std::unique_ptr<Source> src, const Key* key, std::string* error) {
    if (!src) { fail(error, "no source"); return nullptr; }
    uint8_t h[kHeaderSize]{};
    const uint64_t total = src->size();
    if (total >= kHeaderSize && !src->read(0, h, kHeaderSize)) { fail(error, "file too small for a pack header"); return nullptr; }
    ::PackHead head{};
    std::string reason;
    {
        const ThreadMemory memory;
        reason = text(nemi_fdg_pack_read_head(bytes(h, sizeof h), int64_t(total), {&head, 1}));
    }
    if (!reason.empty()) { fail(error, reason); return nullptr; }
    const auto flags = uint32_t(head.flags);
    const auto tocOff = uint64_t(head.toc_at), tocRaw = uint64_t(head.toc_raw);
    const bool tocSealed = (flags & kFlagTocEncrypted) != 0;

    std::unique_ptr<Pack> p(new Pack());
    std::string stored(size_t(head.toc_stored), '\0');
    if (!src->read(tocOff, stored.data(), stored.size())) { fail(error, "cannot read TOC"); return nullptr; }
    if (tocSealed) {
        // Protected build with a sealed TOC: without the key even the file list stays closed.
        if (!key) { fail(error, "protected pack: the table of contents needs the build's key"); return nullptr; }
        std::string plain;
        if (!openBytes(*key, tocNonce(uint64_t(head.content)), stored, plain)) {
            fail(error, "protected pack: wrong key or tampered table of contents");
            return nullptr;
        }
        wipeString(stored);
        stored = std::move(plain);
    }
    if (flags & kFlagTocZstd) {
        p->toc_.resize(size_t(tocRaw));
        if (!fledge::unzstd(stored.data(), stored.size(), p->toc_.data(), p->toc_.size())) { fail(error, "corrupt TOC (decompression failed)"); return nullptr; }
    } else {
        p->toc_ = std::move(stored);
    }
    if (hashBytes(p->toc_.data(), p->toc_.size()) != uint64_t(head.toc_hash)) { fail(error, "corrupt TOC (hash mismatch)"); return nullptr; }

    std::vector<::PackEntry> rows(size_t(head.count));
    std::vector<::PackChunk> chunks;
    {
        const auto toc = bytes(p->toc_.data(), p->toc_.size());
        const ThreadMemory memory;
        reason = text(nemi_fdg_pack_read_entries(toc, {&head, 1}, int64_t(total), {rows.data(), int64_t(rows.size())}));
        if (reason.empty()) chunks = copiedAs<::PackChunk>(nemi_fdg_pack_read_chunks(toc, head.chunk_table));
    }
    if (!reason.empty()) { fail(error, reason); return nullptr; }
    p->entries_.reserve(rows.size());
    for (const auto& r : rows) {
        p->entries_.push_back({std::string_view(p->toc_).substr(size_t(r.path_at), size_t(r.path_size)), uint64_t(r.offset),
                               uint64_t(r.stored), uint64_t(r.raw), uint64_t(r.content), Codec(r.codec), uint8_t(r.chunk)});
    }
    for (const auto& r : chunks) {
        ChunkInfo& c = p->chunks_.emplace_back();
        c.file = p->toc_.substr(size_t(r.name_at), size_t(r.name_size));
        c.size = uint64_t(r.size);
        std::memcpy(c.sha256.data(), p->toc_.data() + r.digest_at, c.sha256.size());
    }
    p->chunkSrc_.resize(chunks.size());
    p->contentHash_ = uint64_t(head.content);
    p->flags_ = flags;
    if (flags & kFlagEncrypted) {
        crypto_blake2b_ctx ctx;
        crypto_blake2b_init(&ctx, 32);
        const std::string domain = NEMI_OBF("aiverse-protect-toc-v1");
        crypto_blake2b_update(&ctx, reinterpret_cast<const uint8_t*>(domain.data()), domain.size());
        crypto_blake2b_update(&ctx, h, kHeaderSize);
        crypto_blake2b_update(&ctx, reinterpret_cast<const uint8_t*>(p->toc_.data()), p->toc_.size());
        crypto_blake2b_final(&ctx, p->tocDigest_.data());
    }
    if (key) {
        p->keyMask_ = randomKey();
        for (size_t i = 0; i < p->key_.size(); ++i) p->key_[i] = uint8_t((*key)[i] ^ p->keyMask_[i]);
        p->hasKey_ = true;
    }
    p->src_ = std::move(src);
    return p;
}

bool checkChunkHeader(Source& src, const ChunkInfo& info, size_t index, uint64_t contentHash, std::string* error) {
    uint8_t h[kChunkHeaderSize]{};
    if (src.size() == info.size && !src.read(0, h, sizeof h)) h[0] = 0;
    const ThreadMemory memory;
    const auto reason = text(nemi_fdg_pack_check_chunk(bytes(h, sizeof h), int64_t(src.size()), int64_t(info.size), int32_t(index),
                                                       int64_t(contentHash), given(info.file)));
    return reason.empty() || fail(error, reason);
}

bool Pack::chunkAttached(size_t index) const { return index >= 1 && index <= chunkSrc_.size() && chunkSrc_[index - 1] != nullptr; }

bool Pack::attachChunk(size_t index, std::unique_ptr<Source> src, std::string* error) {
    if (index < 1 || index > chunks_.size()) return fail(error, "no chunk " + std::to_string(index));
    if (!src || !checkChunkHeader(*src, chunks_[index - 1], index, contentHash_, error)) return false;
    std::lock_guard<std::mutex> lock(mutex_);
    chunkSrc_[index - 1] = std::move(src);
    return true;
}

const Entry* Pack::find(std::string_view path) const {
    auto it = std::lower_bound(entries_.begin(), entries_.end(), path, [](const Entry& e, std::string_view k) { return e.path < k; });
    return it != entries_.end() && it->path == path ? &*it : nullptr;
}

bool Pack::read(std::string_view path, std::string& out, bool verify) {
    const Entry* e = find(normalizePath(path));
    if (!e) return false;
    return read(*e, out, verify);
}

bool Pack::read(const Entry& e, std::string& out, bool verify) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto failRead = [&](const char* why) { error_ = std::string(e.path) + ": " + why; return false; };
    if (e.rawSize > (uint64_t(1) << 40)) return failRead("entry too large");
    Source* src = src_.get();
    if (e.chunk) {
        src = e.chunk <= chunkSrc_.size() ? chunkSrc_[e.chunk - 1u].get() : nullptr;
        if (!src) return failRead("not downloaded yet (pack chunk)");
    }
    std::string data(size_t(e.rawSize), '\0');
    // Plaintext window: the decrypted intermediate is wiped when this read ends, and so is `data` unless it was
    // handed to the caller.
    std::string plain;
    struct Wipe { std::string& a; std::string& b; ~Wipe() { wipeString(a); wipeString(b); } } wipe{plain, data};
    const uint8_t* m = src->mapped();
    const bool enc = (flags_ & kFlagEncrypted) != 0;
    if (enc && !hasKey_) return failRead("encrypted pack opened without a key");
    // When encrypted, the on-disk storedSize bytes are the sealed payload. Decrypt them into
    // `plain` first; the codec then applies to the decrypted inner bytes.
    const void* inner = nullptr;
    size_t innerLen = 0;
    if (enc) {
        std::string sealed(size_t(e.storedSize), '\0');
        if (m) std::memcpy(sealed.data(), m + e.offset, sealed.size());
        else if (!src->read(e.offset, sealed.data(), sealed.size())) return failRead("read error");
        auto nonce = deriveNonce(contentHash_, e.chunk, e.offset);
        Key k;
        for (size_t i = 0; i < k.size(); ++i) k[i] = uint8_t(key_[i] ^ keyMask_[i]);
        const bool opened = openBytes(k, nonce, sealed, plain);
        wipeBytes(k.data(), k.size());
        if (!opened) return failRead("cannot decrypt (wrong key or corrupt data)");
        inner = plain.data();
        innerLen = plain.size();
    }
    if (e.codec == Codec::Stored) {
        if (enc) {
            if (innerLen != e.rawSize) return failRead("corrupt data (bad plaintext size)");
            std::memcpy(data.data(), inner, data.size());
        } else if (m) std::memcpy(data.data(), m + e.offset, data.size());
        else if (!src->read(e.offset, data.data(), data.size())) return failRead("read error");
    } else {
        const void* in = nullptr;
        size_t inLen = 0;
        if (enc) { in = inner; inLen = innerLen; }
        else if (m) { in = m + e.offset; inLen = size_t(e.storedSize); }
        else {
            staging_.resize(size_t(e.storedSize));
            if (!src->read(e.offset, staging_.data(), staging_.size())) return failRead("read error");
            in = staging_.data();
            inLen = staging_.size();
        }
        const bool decoded = fledge::unzstd(in, inLen, data.data(), data.size());
        if (staging_.capacity() > (size_t(4) << 20)) std::string().swap(staging_); // don't pin big buffers
        if (!decoded) return failRead("corrupt data (decompression failed)");
    }
    if ((verify || verifyAll_) && hashBytes(data.data(), data.size()) != e.hash) return failRead("corrupt data (hash mismatch)");
    out = std::move(data);
    return true;
}

bool PackSet::contains(std::string_view path) const {
    std::string n = normalizePath(path);
    for (auto it = packs_.rbegin(); it != packs_.rend(); ++it) if ((*it)->find(n)) return true;
    return false;
}

PackSet::State PackSet::state(std::string_view path, Pack** pack, const Entry** entry) {
    std::string n = normalizePath(path);
    for (auto it = packs_.rbegin(); it != packs_.rend(); ++it) {
        if (const Entry* e = (*it)->find(n)) {
            if (pack) *pack = it->get();
            if (entry) *entry = e;
            return (*it)->ready(*e) ? State::Ready : State::NotDownloaded;
        }
    }
    return State::Missing;
}

bool PackSet::read(std::string_view path, std::string& out) {
    std::string n = normalizePath(path);
    for (auto it = packs_.rbegin(); it != packs_.rend(); ++it) {
        if (const Entry* e = (*it)->find(n)) return (*it)->read(*e, out);
    }
    return false;
}

} // namespace nemi::pack
