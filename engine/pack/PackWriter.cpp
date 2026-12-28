// Files, compression and encryption; what goes where and the contents of a pack are engine/fledge/pack_file.fdg.
#include "PackWriter.h"
#include "engine/core/WorkerPool.h"

#include <algorithm>
#include <atomic>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <thread>

#include "Sha256.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/Zstd.h"

namespace fs = std::filesystem;

namespace nemi::pack {

namespace {

using namespace fledge::detail;

bool fail(std::string* err, const std::string& msg) { if (err) *err = msg; return false; }

bool readAll(const std::string& path, std::string& out) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    std::ostringstream ss; ss << f.rdbuf();
    out = ss.str();
    return bool(f) || f.eof();
}

// A file that barely shrinks only costs decode time at load.
bool worthIt(size_t raw, size_t packed) { return packed + raw / 32 < raw; }

template <class T, class Array> void copyTo(T* out, const Array& from) {
    if (from.len) std::memcpy(static_cast<void*>(out), from.ptr, size_t(from.len) * sizeof(*from.ptr));
}

} // namespace

bool writeFileAtomic(const std::string& path, const std::string& bytes, std::string* error) {
    std::error_code ec;
    fs::path out(path);
    if (out.has_parent_path()) fs::create_directories(out.parent_path(), ec);
    // Write to a temp file and rename so a failed build never leaves a half-written file behind.
    std::string tmp = path + ".tmp";
    {
        std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
        f.write(bytes.data(), std::streamsize(bytes.size()));
        if (!f) return fail(error, "cannot write " + tmp);
    }
    fs::rename(tmp, out, ec);
    if (ec) { fs::remove(out, ec); fs::rename(tmp, out, ec); }
    if (ec) return fail(error, "cannot write " + path + ": " + ec.message());
    return true;
}

bool globMatch(const char* pattern, const char* path) {
    const ThreadMemory memory;
    return nemi_fdg_pack_matches(given(pattern), given(path));
}

bool alreadyCompressed(const std::string& path) {
    const ThreadMemory memory;
    return nemi_fdg_pack_is_tight(given(path));
}

IgnoreRules::IgnoreRules() {
    for (const char* p : {"*.rpl", "*.rpak", "*~", "Thumbs.db", "desktop.ini", "*.tmp", "*.swp"}) add(p);
}

void IgnoreRules::add(const std::string& pattern) {
    const ThreadMemory memory;
    if (auto p = text(nemi_fdg_pack_ignore_pattern(given(pattern))); !p.empty()) patterns_.push_back(std::move(p));
}

void IgnoreRules::loadFile(const std::string& path) {
    std::ifstream f(path);
    std::string line;
    while (std::getline(f, line)) add(line);
}

bool IgnoreRules::ignored(const std::string& rel, bool isDir) const {
    GivenTexts patterns(patterns_);
    const ThreadMemory memory;
    return nemi_fdg_pack_ignored(patterns, given(rel), isDir);
}

bool PackWriter::addFile(const std::string& packPath, const std::string& diskPath, std::string* error) {
    Input in;
    in.path = normalizePath(packPath);
    in.disk = diskPath;
    if (in.path.empty()) return fail(error, "empty pack path for " + diskPath);
    if (in.path.size() > 0xffff) return fail(error, "path too long: " + in.path);
    if (!paths_.insert(in.path).second) return fail(error, "duplicate path in pack: " + in.path);
    inputs_.push_back(std::move(in));
    return true;
}

bool PackWriter::addData(const std::string& packPath, std::string data, std::string* error) {
    if (!addFile(packPath, "<memory>", error)) return false;
    inputs_.back().data = std::move(data);
    inputs_.back().inMemory = true;
    return true;
}

std::vector<std::string> PackWriter::paths() const {
    std::vector<std::string> v;
    v.reserve(inputs_.size());
    for (const Input& in : inputs_) v.push_back(in.path);
    return v;
}

bool PackWriter::readInput(const std::string& packPath, std::string& out) const {
    std::string p = normalizePath(packPath);
    for (const Input& in : inputs_)
        if (in.path == p) { if (in.inMemory) { out = in.data; return true; } return readAll(in.disk, out); }
    return false;
}

size_t PackWriter::remove(const std::vector<std::string>& packPaths) {
    std::vector<std::string> drop;
    for (auto& p : packPaths) drop.push_back(normalizePath(p));
    std::sort(drop.begin(), drop.end());
    size_t before = inputs_.size();
    inputs_.erase(std::remove_if(inputs_.begin(), inputs_.end(), [&](const Input& in) { return std::binary_search(drop.begin(), drop.end(), in.path); }), inputs_.end());
    for (auto& p : drop) paths_.erase(p);   // a removed path can be added again (replaced content)
    return before - inputs_.size();
}

int PackWriter::addDirectory(const std::string& dir, const std::string& prefix, const IgnoreRules& base, std::string* error,
                             bool followSymlinks) {
    std::error_code ec;
    if (!fs::is_directory(dir, ec)) { fail(error, "not a directory: " + dir); return -1; }
    IgnoreRules rules = base;
    rules.loadFile((fs::path(dir) / ".rpakignore").string());
    // Collect and sort first: directory iteration order differs between file systems.
    std::vector<std::pair<std::string, std::string>> files;
    for (auto it = fs::recursive_directory_iterator(dir, fs::directory_options::skip_permission_denied, ec);
         !ec && it != fs::recursive_directory_iterator(); it.increment(ec)) {
        std::string rel = fs::relative(it->path(), dir, ec).generic_string();
        if (!followSymlinks && it->is_symlink(ec)) { it.disable_recursion_pending(); continue; }
        bool isDir = it->is_directory(ec);
        if (rules.ignored(rel, isDir)) { if (isDir) it.disable_recursion_pending(); continue; }
        if (!it->is_regular_file(ec)) continue;
        files.emplace_back(rel, it->path().string());
    }
    if (ec) { fail(error, "cannot scan " + dir + ": " + ec.message()); return -1; }
    std::sort(files.begin(), files.end());
    for (auto& [rel, disk] : files)
        if (!addFile(prefix.empty() ? rel : prefix + "/" + rel, disk, error)) return -1;
    return int(files.size());
}

int PackWriter::addPack(Pack& pack, const std::string& prefix, std::string* error) {
    std::string data;
    for (size_t i = 0; i < pack.size(); ++i) {
        const Entry& e = pack.entry(i);
        if (!pack.read(e, data, true)) { fail(error, pack.name() + ": " + pack.lastError()); return -1; }
        std::string path = prefix.empty() ? std::string(e.path) : prefix + "/" + std::string(e.path);
        if (!addData(path, std::move(data), error)) return -1;
    }
    if (pack.external()) external_ = true;
    return int(pack.size());
}

bool PackWriter::write(const std::string& outPath, const WriteOptions& opt, WriteStats* stats, std::string* error) {
    std::string bytes;
    if (!writeToString(bytes, opt, stats, error)) return false;
    return writeFileAtomic(outPath, bytes, error);
}

bool PackWriter::writeToString(std::string& out, const WriteOptions& opt, WriteStats* stats, std::string* error) {
    std::vector<std::string> chunks;
    return build(out, chunks, opt, nullptr, stats, nullptr, error);
}

bool PackWriter::writeSplit(std::string& base, std::vector<std::string>& chunks, const WriteOptions& opt, const SplitOptions& split,
                            WriteStats* stats, SplitResult* result, std::string* error) {
    return build(base, chunks, opt, &split, stats, result, error);
}

bool PackWriter::writeSplitFiles(const std::string& basePath, const std::string& chunkDir, const WriteOptions& opt, const SplitOptions& split,
                                 WriteStats* stats, SplitResult* result, std::string* error) {
    std::string base;
    std::vector<std::string> chunks;
    SplitResult local;
    SplitResult& r = result ? *result : local;
    if (!build(base, chunks, opt, &split, stats, &r, error)) return false;
    if (!writeFileAtomic(basePath, base, error)) return false;
    std::error_code ec;
    if (!chunks.empty()) fs::create_directories(chunkDir, ec);
    for (size_t i = 0; i < chunks.size(); ++i)
        if (!writeFileAtomic((fs::path(chunkDir) / r.chunks[i].file).string(), chunks[i], error)) return false;
    return true;
}

bool PackWriter::build(std::string& out, std::vector<std::string>& chunkData, const WriteOptions& opt, const SplitOptions* split,
                       WriteStats* stats, SplitResult* result, std::string* error) {
    WriteStats local;
    WriteStats& st = stats ? *stats : local;
    st = WriteStats{};
    chunkData.clear();

    // In the order of the pack from here on.
    const size_t n = inputs_.size();
    std::vector<int32_t> order;
    std::vector<std::string> paths = this->paths();
    {
        GivenTexts list(paths);
        const ThreadMemory memory;
        order = copiedAs<int32_t>(nemi_fdg_pack_order(list));
    }
    for (size_t k = 0; k < n; ++k) paths[k] = inputs_[size_t(order[k])].path;
    GivenTexts names(paths);
    {
        const ThreadMemory memory;
        st.warnings = texts(nemi_fdg_pack_alike(names));
    }

    struct Blob { std::string raw, stored; Codec codec = Codec::Stored; };
    std::vector<Blob> blobs(n);
    std::vector<int64_t> sizes(n), hashes(n);
    for (size_t k = 0; k < n; ++k) {
        const Input& in = inputs_[size_t(order[k])];
        if (in.inMemory) blobs[k].raw = in.data;
        else if (!readAll(in.disk, blobs[k].raw)) return fail(error, "cannot read " + in.disk);
        sizes[k] = int64_t(blobs[k].raw.size());
        hashes[k] = int64_t(hashBytes(blobs[k].raw.data(), blobs[k].raw.size()));
    }
    // Files with the same bytes share the first blob.
    std::vector<int32_t> same, levels(n);
    {
        GivenTexts contents;
        for (const Blob& b : blobs) contents.list.push_back(given(b.raw));
        const ThreadMemory memory;
        same = copiedAs<int32_t>(nemi_fdg_pack_same(contents, items(std::span(sizes)), items(std::span(hashes))));
    }
    if (opt.compress) {
        GivenTexts rules;
        std::vector<int32_t> ruleLevels;
        for (const auto& [glob, level] : opt.levelRules) { rules.list.push_back(given(glob)); ruleLevels.push_back(level); }
        const ThreadMemory memory;
        levels = copiedAs<int32_t>(nemi_fdg_pack_levels(names, items(std::span(sizes)), opt.level, rules, items(std::span(ruleLevels))));
    }

    // Compress in parallel; each file is compressed independently, so output doesn't depend on
    // the thread count.
    std::atomic<size_t> next{0};
    auto worker = [&]() {
        for (size_t k; (k = next++) < n;) {
            if (same[k] >= 0 || !levels[k]) continue;
            Blob& b = blobs[k];
            std::string z = fledge::zstd(b.raw, levels[k]);
            if (!z.empty() && worthIt(b.raw.size(), z.size())) { b.stored = std::move(z); b.codec = Codec::Zstd; }
        }
    };
    unsigned nt = opt.threads ? opt.threads : std::max(1u, std::thread::hardware_concurrency());
    nt = unsigned(std::min<size_t>(nt, std::max<size_t>(1, n)));
    runOnThreads(nt, [&](size_t) { worker(); });
    auto storedOf = [&](const Blob& b) -> const std::string& { return b.codec == Codec::Zstd ? b.stored : b.raw; };

    std::vector<::PackBlob> places(n);
    for (size_t k = 0; k < n; ++k) places[k] = {int64_t(storedOf(blobs[k]).size() + (opt.encrypt ? kPackMacSize : 0)), same[k], 0};
    const fl_arr_PackBlob placeRow{places.data(), int64_t(n)};
    if (split) {
        GivenTexts base(split->base), priority(split->priority);
        const ThreadMemory memory;
        const auto notes = texts(nemi_fdg_pack_place(names, placeRow, base, priority, int64_t(split->chunkSize), int64_t(split->baseSize), split->fillBase));
        st.warnings.insert(st.warnings.end(), notes.begin() + 1, notes.end());
        if (!notes[0].empty()) return fail(error, notes[0]);
    }
    std::vector<int64_t> offsets;
    uint64_t content = 0;   // names the build and seeds the nonces
    {
        const ThreadMemory memory;
        offsets = copiedAs<int64_t>(nemi_fdg_pack_offsets(placeRow));
        content = uint64_t(nemi_fdg_pack_content_hash(names, items(std::span(hashes))));
    }

    // ---- data: base blobs into `out`, chunked blobs into their chunk files
    out.assign(size_t(offsets[n]), '\0');
    for (size_t c = n + 1; c < offsets.size(); ++c) chunkData.emplace_back(size_t(offsets[c]), '\0');
    std::vector<::PackEntry> entries(n);
    std::vector<uint8_t> copies(n);
    for (size_t k = 0; k < n; ++k) {
        const size_t owner = same[k] >= 0 ? size_t(same[k]) : k;
        const auto chunk = uint8_t(places[k].chunk);
        const Blob& b = blobs[owner];
        entries[k] = {offsets[k], places[owner].stored, sizes[k], hashes[k], 0, 0, int32_t(b.codec), chunk};
        copies[k] = owner != k;
        st.items.push_back({paths[k], uint64_t(sizes[k]), uint64_t(places[owner].stored), b.codec, owner != k, chunk});
        st.rawBytes += uint64_t(sizes[k]);
        if (owner != k) { ++st.duplicates; continue; }
        std::string& dst = chunk ? chunkData[chunk - 1u] : out;
        if (opt.encrypt) {
            const auto sealed = sealBytes(opt.key, deriveNonce(content, chunk, uint64_t(offsets[k])), storedOf(b));
            dst.replace(size_t(offsets[k]), sealed.size(), sealed);
        } else dst.replace(size_t(offsets[k]), storedOf(b).size(), storedOf(b));
    }

    std::string toc;
    auto append = [](std::string& to, const fl_arr_u8& list) { to.append(reinterpret_cast<const char*>(list.ptr), size_t(list.len)); };
    {
        const ThreadMemory memory;
        append(toc, nemi_fdg_pack_table(names, {entries.data(), int64_t(n)}));
    }
    // Chunk headers need the content hash; the chunk table needs the finished chunks.
    uint64_t chunkTable = 0;
    if (!chunkData.empty()) {
        chunkTable = toc.size();
        std::vector<std::string> files;
        std::vector<int64_t> chunkSizes;
        std::vector<uint8_t> shas;
        if (result) *result = SplitResult{};
        for (size_t c = 0; c < chunkData.size(); ++c) {
            {
                const ThreadMemory memory;
                files.push_back(text(nemi_fdg_pack_chunk_name(given(split->chunkPrefix), int32_t(c + 1))));
                copyTo(chunkData[c].data(), nemi_fdg_pack_chunk_head(int32_t(c + 1), int64_t(content)));
            }
            const auto sha = sha256(chunkData[c].data(), chunkData[c].size());
            shas.insert(shas.end(), sha.begin(), sha.end());
            chunkSizes.push_back(int64_t(chunkData[c].size()));
            if (result) {
                const auto inside = std::count_if(st.items.begin(), st.items.end(), [&](const auto& it) { return it.chunk == c + 1 && !it.duplicate; });
                result->chunks.push_back({files[c], chunkData[c].size(), size_t(inside), toHex(sha.data(), sha.size())});
            }
        }
        GivenTexts list(files);
        const ThreadMemory memory;
        append(toc, nemi_fdg_pack_chunk_table(list, items(std::span(chunkSizes)), items(std::span(shas))));
    }

    uint32_t flags = (opt.external || external_) ? kFlagExternal : 0;
    if (opt.encrypt) flags |= kFlagEncrypted;
    std::string tocStored = toc;
    if (opt.compress && toc.size() >= 64) {
        std::string z = fledge::zstd(toc, opt.level);
        if (!z.empty() && z.size() < toc.size()) { tocStored = std::move(z); flags |= kFlagTocZstd; }
    }
    if (opt.encrypt && opt.encryptToc) {
        tocStored = sealBytes(opt.key, tocNonce(content), tocStored);
        flags |= kFlagTocEncrypted;
    }
    while (out.size() % 16) out += '\0';
    ::PackHead head{int64_t(out.size()), int64_t(tocStored.size()), int64_t(toc.size()), int64_t(hashBytes(toc.data(), toc.size())),
                    int64_t(content), int64_t(chunkTable), chunkData.empty() ? kPackVersion : kPackVersionSplit, flags, int64_t(n)};
    out += tocStored;
    {
        const ThreadMemory memory;
        copyTo(out.data(), nemi_fdg_pack_head({&head, 1}));
    }

    st.packBytes = out.size();
    st.contentHash = content;
    uint64_t total = out.size();
    for (auto& c : chunkData) total += c.size();
    if (result) {
        result->baseBytes = out.size();
        result->totalBytes = total;
    }
    if (split && split->totalBudget && total > split->totalBudget)
        return fail(error, "split: the whole content takes " + formatBytes(total) + ", more than the limit " + formatBytes(split->totalBudget));
    return true;
}

std::string formatBytes(uint64_t n) {
    const ThreadMemory memory;
    return text(nemi_fdg_pack_bytes_text(int64_t(n)));
}

std::string sizeReport(const WriteStats& st, size_t top) {
    GivenTexts names;
    std::vector<::PackEntry> entries;
    std::vector<uint8_t> copies;
    for (const auto& it : st.items) {
        names.list.push_back(given(it.path));
        entries.push_back({0, int64_t(it.storedSize), int64_t(it.rawSize), 0, 0, 0, int32_t(it.codec), it.chunk});
        copies.push_back(it.duplicate);
    }
    const ThreadMemory memory;
    return text(nemi_fdg_pack_report(names, {entries.data(), int64_t(entries.size())}, items(std::span(copies)), int64_t(st.packBytes),
                                     int32_t(std::min<size_t>(top, st.items.size()))));
}

} // namespace nemi::pack
