// Files, hashes and transfers; what is fetched next and from where is engine/fledge/chunk_loads.fdg.
#include "Chunks.h"
#include "FileCopy.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <exception>
#include <filesystem>

namespace fs = std::filesystem;

namespace nemi::pack {

namespace {
using namespace fledge::detail;

std::string contentName(const Pack& pack) {
    const ThreadMemory memory;
    return text(nemi_fdg_chunk_content_name(int64_t(pack.contentHash())));
}

size_t hashPiece(std::FILE* f, Sha256& sha, size_t most) {
    std::vector<char> buf(most);
    const size_t n = std::fread(buf.data(), 1, buf.size(), f);
    sha.update(buf.data(), n);
    return n;
}

class Finished final : public Download {
public:
    Finished(bool ok, uint64_t bytes, std::string err) : ok_(ok), bytes_(bytes), err_(std::move(err)) {}
    bool done() const override { return true; }
    bool ok() const override { return ok_; }
    uint64_t bytes() const override { return bytes_; }
    std::string error() const override { return err_; }

private:
    bool ok_;
    uint64_t bytes_;
    std::string err_;
};

} // namespace

std::string statusName(ChunkManager::Status s) {
    const ThreadMemory memory;
    return text(nemi_fdg_chunk_state_name(int32_t(s)));
}

std::unique_ptr<Download> fetchFile(const std::string& url, const std::string& destPath, std::string& error) {
    std::string path = url.rfind("file://", 0) == 0 ? url.substr(7) : url;
#if defined(_WIN32)
    if (path.size() > 2 && path[0] == '/' && path[2] == ':') path.erase(0, 1);   // file:///C:/...
#endif
    std::error_code ec;
    if (!fs::is_regular_file(path, ec)) { error = "not found: " + path; return nullptr; }
    copyFileReplace(path, destPath, ec);   // a resumed .part may exist (MinGW: see FileCopy.h)
    if (ec) return std::make_unique<Finished>(false, 0, "copy " + path + ": " + ec.message());
    return std::make_unique<Finished>(true, uint64_t(fs::file_size(destPath, ec)), "");
}

ChunkManager::ChunkManager() {
    registerScheme("file", fetchFile);
    registerScheme("http", fetchHttp);
    registerScheme("https", fetchHttp);
}

void ChunkManager::clear() {
    for (auto& it : items_) if (it->verifyFile) std::fclose(it->verifyFile);
    items_.clear();
    loads_.clear();
}

std::string ChunkManager::cachePath(const Pack& pack, size_t index) const {
    return (fs::path(cacheDir_) / contentName(pack) / pack.chunks()[index - 1].file).string();
}

std::string ChunkManager::url(const std::string& source, const Pack& pack, size_t index) const {
    const std::string content = contentName(pack);
    const ThreadMemory memory;
    return text(nemi_fdg_chunk_address(given(source), given(content), given(pack.chunks()[index - 1].file)));
}

FetchFn ChunkManager::fetcherFor(const std::string& u) const {
    std::string scheme;
    {
        const ThreadMemory memory;
        scheme = text(nemi_fdg_chunk_scheme(given(u)));
    }
    auto it = schemes_.find(scheme);
    return it == schemes_.end() ? FetchFn{} : it->second;
}

void ChunkManager::addPack(Pack& pack) {
    for (size_t i = 1; i <= pack.chunks().size(); ++i) {
        auto it = std::make_unique<Item>();
        it->pack = &pack;
        it->index = i;
        Load load;
        load.size = int64_t(it->info().size);
        if (!cacheDir_.empty()) {
            // A cached chunk was verified when it was downloaded; size + header catch truncation
            // and leftovers of other builds.
            std::string path = cachePath(pack, i);
            std::error_code ec;
            if (fs::is_regular_file(path, ec)) {
                auto src = openFileSource(path);
                std::string err;
                if (src && pack.attachChunk(i, std::move(src), &err)) load.status = Status::Ready;
                else fs::remove(path, ec);
            }
        }
        items_.push_back(std::move(it));
        loads_.push_back(load);
    }
}

void ChunkManager::request(const Pack& pack, size_t index) {
    for (size_t i = 0; i < items_.size(); ++i)
        if (items_[i]->pack == &pack && items_[i]->index == index && nemi_fdg_chunk_wish(items(std::span(loads_)), int32_t(i))) items_[i]->error.clear();
}

void ChunkManager::requestAll() {
    for (auto& it : items_) request(*it->pack, it->index);
}

bool ChunkManager::start(Item& it, size_t source) {
    if (cacheDir_.empty()) return it.error = "no cache folder for downloads", false;
    std::string final = cachePath(*it.pack, it.index);
    std::error_code ec;
    fs::create_directories(fs::path(final).parent_path(), ec);
    it.partPath = final + ".part";
    const std::string u = url(sources_[source], *it.pack, it.index);
    const FetchFn f = fetcherFor(u);
    std::string err;
    it.dl = f ? f(u, it.partPath, err) : nullptr;
    if (!it.dl) it.error = it.info().file + ": " + (f ? err : "no fetcher for " + u);
    return it.dl != nullptr;
}

int64_t ChunkManager::store(Item& it) {
    std::fclose(it.verifyFile);
    it.verifyFile = nullptr;
    const std::string final = cachePath(*it.pack, it.index);
    std::error_code ec;
    fs::rename(it.partPath, final, ec);
    if (ec) { fs::remove(final, ec); fs::rename(it.partPath, final, ec); }
    if (ec) return it.error = "cannot store " + final, 2;
    std::string err;
    auto src = openFileSource(final);
    if (src && it.pack->attachChunk(it.index, std::move(src), &err)) return 1;
    it.error = err.empty() ? "cannot open " + final : err;
    return 0;
}

void ChunkManager::drop(Item& it) {
    if (it.verifyFile) std::fclose(it.verifyFile);
    it.verifyFile = nullptr;
    std::error_code ec;
    fs::remove(it.partPath, ec);
}

int64_t ChunkManager::answer(int what, Item& it, int64_t n) {
    switch (what) {
    case LoadAsk_START: return start(it, size_t(n));
    case LoadAsk_LOADED: {
        if (!it.dl->done()) return 0;
        const bool ok = it.dl->ok();
        if (!ok) it.error = it.info().file + ": " + it.dl->error();
        it.dl.reset();
        return ok ? 1 : 2;
    }
    case LoadAsk_OPEN:
        it.verifyFile = std::fopen(it.partPath.c_str(), "rb");
        it.sha = std::make_unique<Sha256>();
        return it.verifyFile != nullptr;
    case LoadAsk_READ: return int64_t(hashPiece(it.verifyFile, *it.sha, size_t(n)));
    case LoadAsk_MATCHES: return it.sha->finish() == it.info().sha256;
    case LoadAsk_STORE: return store(it);
    default: return drop(it), 0;
    }
}

void ChunkManager::poll() {
    if (std::none_of(loads_.begin(), loads_.end(), [](const Load& l) { return l.status == Status::Queued || l.status == Status::Downloading || l.status == Status::Verifying; })) return;
    struct Round { ChunkManager& all; std::exception_ptr thrown; } round{*this, {}};
    GivenTexts names;
    for (const auto& it : items_) names.list.push_back(given(it->info().file));
    {
        const ThreadMemory memory;
        nemi_fdg_chunk_round(items(std::span(loads_)), names, cacheDir_.empty() ? 1 : int32_t(sources_.size()), maxParallel_, int64_t(verifyStep_),
                             {[](void* r, uint8_t what, int32_t i, int64_t n) -> int64_t {
                                  auto& to = *static_cast<Round*>(r);
                                  try { return to.all.answer(what, *to.all.items_[size_t(i)], n); }
                                  catch (...) { to.thrown = std::current_exception(); return 0; }
                              }, &round},
                             {[](void* r, int32_t i, fl_str why) { static_cast<Round*>(r)->all.items_[size_t(i)]->error = text(why); }, &round});
    }
    if (round.thrown) std::rethrow_exception(round.thrown);
}

std::vector<ChunkManager::Load> ChunkManager::standing() const {
    std::vector<Load> out = loads_;
    for (size_t i = 0; i < out.size(); ++i) {
        Load& l = out[i];
        if (l.status == Status::Ready) l.bytes = l.size;
        else if (l.status != Status::Verifying) l.bytes = items_[i]->dl ? int64_t(items_[i]->dl->bytes()) : 0;
    }
    return out;
}

ChunkManager::Progress ChunkManager::progress() const {
    auto now = standing();
    const ThreadMemory memory;
    const auto t = nemi_fdg_chunk_totals(items(std::span(now)));
    return {size_t(t.chunks), size_t(t.ready), size_t(t.active), size_t(t.failed), uint64_t(t.total), uint64_t(t.here), t.busy};
}

std::vector<ChunkManager::ChunkView> ChunkManager::chunks() const {
    std::vector<ChunkView> out;
    const auto now = standing();
    for (size_t i = 0; i < now.size(); ++i) {
        const Item& it = *items_[i];
        out.push_back({it.pack, it.index, &it.info(), now[i].status, uint64_t(now[i].bytes), it.error});
    }
    return out;
}

size_t attachChunksNextTo(Pack& p, const std::string& packPath, std::vector<std::string>* problems) {
    size_t attached = 0;
    fs::path dir = fs::path(packPath).parent_path();
    for (size_t i = 1; i <= p.chunks().size(); ++i) {
        const ChunkInfo& c = p.chunks()[i - 1];
        std::error_code ec;
        fs::path f = dir / "chunks" / c.file;
        if (!fs::exists(f, ec)) f = dir / c.file;
        if (!fs::exists(f, ec)) { if (problems) problems->push_back(c.file + ": not found next to the pack"); continue; }
        std::FILE* in = std::fopen(f.string().c_str(), "rb");
        if (!in) { if (problems) problems->push_back(c.file + ": cannot open"); continue; }
        Sha256 sha;
        while (hashPiece(in, sha, size_t(1) << 16)) {}
        std::fclose(in);
        if (sha.finish() != c.sha256) { if (problems) problems->push_back(c.file + ": SHA-256 mismatch"); continue; }
        std::string err;
        if (!p.attachChunk(i, openFileSource(f.string()), &err)) { if (problems) problems->push_back(err); continue; }
        ++attached;
    }
    return attached;
}

ChunkManager::Status ChunkManager::status(const Pack& pack, size_t index) const {
    for (size_t i = 0; i < items_.size(); ++i) if (items_[i]->pack == &pack && items_[i]->index == index) return loads_[i].status;
    return Status::NotDownloaded;
}

} // namespace nemi::pack
