// The files are in engine/fledge/strata_pages.fdg; here are the threads that read them.
#include "StrataDiskPages.h"
#include "engine/core/HashPrimitives.h"
#include "StrataStreamingCoordinator.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <atomic>
#include <bit>
#include <condition_variable>
#include <deque>
#include <filesystem>
#include <fstream>
#include <limits>
#include <map>
#include <mutex>
#include <set>
#include <system_error>
#include <thread>
#include <utility>

namespace nemi::render::strata {
using namespace fledge::detail;
namespace {
using Key=std::pair<uint32_t,uint32_t>;
constexpr uint32_t kMeshVersion=2, kCompactVersion=3; // of engine/fledge/strata_pages.fdg; 1 has only indices
constexpr int64_t kHeaderSize=40;
constexpr size_t kEntry=7;
constexpr uint64_t kMaximumFileSize=256ull*1024ull*1024ull;
// Vertex records are 60 bytes; whole streamed surfaces need larger archives.
constexpr uint64_t kMaximumMeshFileSize=16ull*1024ull*1024ull*1024ull;
static_assert(std::endian::native==std::endian::little,
              "STRATA archives store little-endian raw vertex records");
static_assert(sizeof(ModelVertex)==60 && sizeof(ClusterNode)==28);
constexpr uint32_t kMaximumPages=2000000;
bool fail(std::string* err,const char* reason) {
    if(err)*err=reason;
    return false;
}
template<class To,class From> fl_arr_int ints(const std::vector<From>& list) {
    static_assert(sizeof(From)%sizeof(To)==0);
    return {reinterpret_cast<int32_t*>(const_cast<From*>(list.data())),int64_t(list.size()*(sizeof(From)/sizeof(To)))};
}
fl_arr_f32 floats(std::span<const ModelVertex> list) {
    return {reinterpret_cast<float*>(const_cast<ModelVertex*>(list.data())),int64_t(list.size()*15)};
}
fl_arr_int ints(std::span<const ModelVertex> list) {
    return {reinterpret_cast<int32_t*>(const_cast<ModelVertex*>(list.data())),int64_t(list.size()*15)};
}
template<class From> fl_arr_u32 words(std::span<const From> list) {
    return {reinterpret_cast<uint32_t*>(const_cast<From*>(list.data())),int64_t(list.size_bytes()/4)};
}
template<class From> fl_arr_u32 words(const std::vector<From>& list) { return words(std::span<const From>(list)); }
fl_arr_u8 bytesOf(std::vector<uint8_t>& list) { return {list.data(),int64_t(list.size())}; }

uint64_t signature(const ModelAsset& asset) {
    const ThreadMemory memory;
    uint64_t hash=nemi_fdg_page_model(int32_t(asset.primitives.size()));
    for(const auto& entry:asset.primitives){
        uint32_t about[3]{entry.mesh,entry.primitive,entry.material};
        const auto& g=entry.geometry;
        hash=nemi_fdg_page_signature(hash,{about,3},words(g.nodes),words(g.roots),words(g.indices));
    }
    return hash;
}
struct Entry {
    uint32_t count=0, vertices=0; // vertices: mesh pages only
    uint64_t offset=0, checksum=0;
    uint64_t stored=0;            // bytes on disk; differs from bytes() in v3
    uint64_t bytes() const {
        return uint64_t(vertices)*sizeof(ModelVertex)+uint64_t(count)*sizeof(uint32_t);
    }
};
using Grid=StrataGrid; // one for the whole archive

bool readPage(const std::string& path,const Entry& entry,MeshPage& out,
              const Grid* compact=nullptr) {
    std::ifstream file(path,std::ios::binary);
    if(!file || entry.count==0)return false;
    file.seekg(std::streamoff(entry.offset),std::ios::beg);
    if(!file)return false;
    MeshPage page;
    page.vertices.resize(entry.vertices);
    page.indices.resize(entry.count);
    const ThreadMemory memory;
    if(compact){
        if(entry.stored<2 || entry.stored>entry.bytes()+1)return false;
        std::vector<uint8_t> stored(size_t(entry.stored));
        file.read(reinterpret_cast<char*>(stored.data()),std::streamsize(stored.size()));
        if(!file || !nemi_fdg_page_unpack(bytesOf(stored),*compact,entry.checksum,floats(page.vertices),ints(std::span<const ModelVertex>(page.vertices)),
                                          view(page.indices),words(page.vertices),words(page.indices)))
            return false;
    }else{
        file.read(reinterpret_cast<char*>(page.vertices.data()),std::streamsize(page.vertices.size()*sizeof(ModelVertex)));
        file.read(reinterpret_cast<char*>(page.indices.data()),std::streamsize(page.indices.size()*sizeof(uint32_t)));
        if(!file || !nemi_fdg_page_good(words(page.vertices),words(page.indices),entry.checksum))return false;
    }
    out=std::move(page);
    return true;
}
bool sourceValid(const ModelAsset& asset) {
    if(asset.primitives.empty() || !asset.skipped.empty())return false;
    return std::all_of(asset.primitives.begin(),asset.primitives.end(),
                       [](const ModelPrimitiveAsset& entry){return complete(entry.geometry);});
}
// Pages of many clusters of one model: the vertices each uses, in the order of its indices.
struct Gatherer {
    std::span<const ModelVertex> vertices;
    std::vector<uint32_t> marks;
    uint32_t mark=0;
    explicit Gatherer(std::span<const ModelVertex> all):vertices(all),marks(all.size()*2) {}
    bool gather(std::span<const uint32_t> indices,MeshPage& page) {
        page.vertices.resize(indices.size());
        page.indices.resize(indices.size());
        const int32_t count=nemi_fdg_page_gather(view(indices),ints(vertices),view(marks),int32_t(++mark),
                                                 ints(std::span<const ModelVertex>(page.vertices)),view(page.indices));
        page.vertices.resize(size_t(std::max(count,0)));
        return count>=0;
    }
};
} // namespace

bool buildMeshPage(std::span<const uint32_t> indices,
                   std::span<const ModelVertex> vertices,MeshPage& out) {
    MeshPage page;
    const ThreadMemory memory;
    if(!Gatherer(vertices).gather(indices,page))return false;
    page.vertices.shrink_to_fit();
    out=std::move(page);
    return true;
}

// A failed read is retried after a request-count backoff (2,4,8,16
// request() calls) and becomes permanent only after kMaxReadAttempts
// consecutive failures; a verified read clears the record. Transient IO
// errors therefore do not pin a page to its coarse parent forever.
constexpr uint32_t kMaxReadAttempts=5;
constexpr uint32_t kPermanentFailure=std::numeric_limits<uint32_t>::max();
struct ReadFailure {
    uint32_t attempts=0;
    uint32_t cooldown=0; // remaining refused request() calls
};

struct DiskIndexPages::State {
    std::string path;
    std::map<Key,Entry> entries;
    mutable std::mutex mutex;
    std::condition_variable cv;
    std::deque<Key> queue;
    std::set<Key> pending;
    std::set<Key> desired;
    std::map<Key,ReadFailure> failures;
    std::map<Key,MeshPage> pages;
    bool meshPages=false;
    bool compact=false; // version 3
    Grid grid;
    const Grid* codec() const { return compact ? &grid : nullptr; }
    size_t readyLimit=0, queuedLimit=0, readyBytes=0;
    std::atomic<bool> cancelled{false};
    // Single flight per archive: the one executing job's key. abortActive
    // is what the job's shared-memory wait observes; close() and a
    // retainRequested() that drops activeKey set it.
    std::atomic<bool> abortActive{false};
    Key activeKey{};
    bool hasActive=false;
    bool stop=false, scheduled=false;
    DiskPageStats counters;
    void recordFailureLocked(const Key& key) {
        auto& f=failures[key];
        ++f.attempts;
        f.cooldown=f.attempts>=kMaxReadAttempts ? kPermanentFailure :
                   (2u<<std::min<uint32_t>(f.attempts-1,3u));
        ++counters.failedReads;
    }
};

// scheduleLocked is called only under State::mutex. A single shared-worker
// task per archive permits fair rotation across many simultaneous worlds.
bool DiskIndexPages::scheduleLocked(const std::shared_ptr<State>& state) {
    if(state->stop || state->scheduled || state->queue.empty())return true;
    state->scheduled=true;
    if(!submitSharedDiskJob([state]{serviceOne(state);})){ 
        state->scheduled=false;
        ++state->counters.queueRefused;
        return false;
    }
    return true;
}

void DiskIndexPages::serviceOne(const std::shared_ptr<State>& state) {
    Key key{};
    Entry entry{};
    size_t bytes=0;
    {
        std::lock_guard lock(state->mutex);
        if(state->stop || state->queue.empty()){
            state->scheduled=false;
            return;
        }
        key=state->queue.front();
        state->queue.pop_front();
        if(!state->desired.count(key)){
            state->pending.erase(key);
            state->scheduled=false;
            (void)scheduleLocked(state);
            return;
        }
        entry=state->entries.at(key);
        bytes=size_t(entry.bytes());
        if(bytes>state->readyLimit-state->readyBytes){
            // Do not hold a globally shared worker blocked on one scene's
            // full CPU cache; consume()/retainRequested() will reschedule.
            state->queue.push_front(key);
            state->scheduled=false;
            return;
        }
        state->activeKey=key;
        state->hasActive=true;
        state->abortActive.store(false,std::memory_order_release);
    }
    if(!acquireSharedDiskReady(bytes,state->abortActive)){
        std::lock_guard lock(state->mutex);
        state->pending.erase(key);
        state->hasActive=false;
        // Closing or no longer wanted is a cancellation, not a read error.
        if(!state->stop && state->desired.count(key))
            state->recordFailureLocked(key);
        state->scheduled=false;
        (void)scheduleLocked(state);
        return;
    }
    MeshPage payload;
    bool okay=false;
    try { okay=readPage(state->path,entry,payload,state->codec()); }
    catch (const std::exception&) { okay=false; }
    bool keep=false;
    {
        std::lock_guard lock(state->mutex);
        state->pending.erase(key);
        state->hasActive=false;
        if(!state->stop){
            if(okay){
                ++state->counters.completedReads;
                state->counters.bytesRead+=bytes;
                state->failures.erase(key); // verified: forget earlier errors
                if(state->desired.count(key)){
                    state->readyBytes+=bytes;
                    state->pages[key]=std::move(payload);
                    keep=true;
                }
            }else if(state->desired.count(key)){
                state->recordFailureLocked(key);
            }
        }
        state->scheduled=false;
        (void)scheduleLocked(state);
    }
    if(!keep)releaseSharedDiskReady(bytes);
}

DiskIndexPages::DiskIndexPages()=default;
DiskIndexPages::~DiskIndexPages(){close();}

std::string DiskIndexPages::archiveFilename(const std::string& sourceKey) {
    const ThreadMemory memory;
    return text(nemi_fdg_strata_file(given(sourceKey),given("strataidx")));
}

size_t DiskIndexPages::vertexBudgetBytes(double mb) {
    return mb>=1 && mb<=1024 ? size_t(mb*1024*1024) : 0;
}

// GPU-TWIN: exempt — archive naming is file I/O.
// SIMD: exempt — reuse the shared streaming file hash.
std::string DiskIndexPages::meshArchiveFilename(const std::string& key,
                                                std::span<const ModelVertex> vertices) {
    // The hierarchy key excludes some attributes, including generated tangents.
    const auto hash=fnv1a64(reinterpret_cast<const uint8_t*>(vertices.data()),vertices.size_bytes());
    return "mesh-"+std::to_string(hash)+"-"+archiveFilename(key);
}


namespace {
bool finishArchive(std::ofstream& file,const std::filesystem::path& temporary,
                   const std::filesystem::path& destination,std::string* error) {
    file.flush();
    const bool good=bool(file);
    file.close();
    std::error_code ec;
    if(!good){
        std::filesystem::remove(temporary,ec);
        return fail(error,"STRATA disk archive write failed");
    }
    std::filesystem::rename(temporary,destination,ec);
    if(ec){
        std::filesystem::remove(temporary,ec);
        return fail(error,"STRATA disk archive atomic rename failed");
    }
    return true;
}
} // namespace

bool DiskIndexPages::writeArchive(const std::string& path,
                                  const ModelAsset& asset,std::string* error,
                                  std::span<const ModelVertex> vertices,
                                  MeshPageCodec codec) {
    if(error)error->clear();
    if(path.empty() || !sourceValid(asset))
        return fail(error,"STRATA disk archive requires valid staged asset");
    const bool mesh=!vertices.empty();
    const bool compact=mesh && codec==MeshPageCodec::Compact;
    const int32_t version=int32_t(compact ? kCompactVersion : mesh ? kMeshVersion : 1);
    const ThreadMemory memory;
    Grid grid{};
    if(compact && nemi_fdg_page_grid(floats(vertices),&grid))return fail(error,nemi_fdg_error());
    // Part, cluster, indices, vertices, place and checksum of each page.
    std::vector<int64_t> pages;
    for(uint32_t p=0;p<asset.primitives.size();++p){
        const auto& nodes=asset.primitives[p].geometry.nodes;
        for(uint32_t n=0;n<nodes.size();++n)
            pages.insert(pages.end(),{p,n,nodes[n].indexCount,0,0,0});
    }
    const uint64_t limit=mesh ? kMaximumMeshFileSize : kMaximumFileSize;
    const uint64_t sign=signature(asset);
    fl_arr_u8 start{};
    const auto writeStart=[&](std::ofstream& file) {
        const ThreadMemory own;
        if(nemi_fdg_pages_start(version,sign,grid,{pages.data(),int64_t(pages.size())},&start))return fail(error,nemi_fdg_error());
        file.write(reinterpret_cast<const char*>(start.ptr),std::streamsize(start.len));
        return true;
    };
    const std::filesystem::path destination(path);
    const std::filesystem::path temporary=destination.string()+".tmp";
    std::ofstream file(temporary,std::ios::binary|std::ios::trunc);
    if(!file)return fail(error,"STRATA archive output cannot be created");
    auto abandon=[&](const char* reason){
        const std::string why=reason;
        file.close();
        std::error_code ec;
        std::filesystem::remove(temporary,ec);
        return fail(error,why.c_str());
    };
    // Sizes and checksums are known only once a page is made: write the
    // pages, then the start with its list of them again.
    if(!writeStart(file))return abandon(error ? error->c_str() : "");
    uint64_t cursor=uint64_t(start.len);
    Gatherer gatherer(vertices);
    MeshPage page,back;
    for(size_t i=0;i<pages.size();i+=6){
        const auto& g=asset.primitives[size_t(pages[i])].geometry;
        const std::span<const uint32_t> source(g.indices.data()+g.nodes[size_t(pages[i+1])].firstIndex,size_t(pages[i+2]));
        const ThreadMemory own;
        uint64_t sum=0;
        fl_arr_u8 stored{};
        if(!mesh){
            sum=nemi_fdg_page_sum({nullptr,0},words(source));
        }else{
            if(!gatherer.gather(source,page))
                return abandon("STRATA mesh page references a missing vertex");
            pages[i+3]=int64_t(page.vertices.size());
            if(compact){
                back.vertices.resize(page.vertices.size());
                back.indices.resize(page.indices.size());
                if(nemi_fdg_page_pack(floats(page.vertices),ints(std::span<const ModelVertex>(page.vertices)),view(page.indices),
                                      floats(back.vertices),ints(std::span<const ModelVertex>(back.vertices)),view(back.indices),
                                      words(back.vertices),words(back.indices),grid,{&sum,1},&stored))
                    return abandon(nemi_fdg_error());
            }else sum=nemi_fdg_page_sum(words(page.vertices),words(page.indices));
        }
        pages[i+4]=int64_t(cursor);
        pages[i+5]=int64_t(sum);
        cursor+=compact ? uint64_t(stored.len) : page.vertices.size()*(mesh ? sizeof(ModelVertex) : 0)+source.size_bytes();
        if(cursor>limit)return abandon("STRATA archive exceeds maximum size");
        if(compact)file.write(reinterpret_cast<const char*>(stored.ptr),std::streamsize(stored.len));
        else{
            if(mesh)file.write(reinterpret_cast<const char*>(page.vertices.data()),std::streamsize(page.vertices.size()*sizeof(ModelVertex)));
            file.write(reinterpret_cast<const char*>(mesh ? page.indices.data() : source.data()),std::streamsize(source.size_bytes()));
        }
        if(!file)return abandon("STRATA disk archive write failed");
    }
    file.seekp(0,std::ios::beg);
    if(!writeStart(file))return abandon("");
    return finishArchive(file,temporary,destination,error);
}

bool DiskIndexPages::open(const std::string& path,const ModelAsset& asset,
                          size_t readyBudgetBytes,size_t maxRequests,
                          std::string* error) {
    if(error)error->clear();
    close();
#if defined(__EMSCRIPTEN__)
    (void)path;(void)asset;(void)readyBudgetBytes;(void)maxRequests;
    return fail(error,"STRATA disk IO is unsupported on WebGL2");
#else
    if(!sourceValid(asset) || !readyBudgetBytes || !maxRequests ||
       readyBudgetBytes>kMaximumMeshFileSize || maxRequests>kMaximumPages)
        return fail(error,"STRATA disk archive invalid limits or source");
    std::error_code ec;
    const uint64_t size=std::filesystem::file_size(path,ec);
    if(ec || size<uint64_t(kHeaderSize) || size>kMaximumMeshFileSize)
        return fail(error,"STRATA archive missing or oversized");
    std::ifstream file(path,std::ios::binary);
    std::vector<uint8_t> start(size_t(kHeaderSize),0);
    const ThreadMemory memory;
    int64_t begin=0;
    if(!file.read(reinterpret_cast<char*>(start.data()),kHeaderSize))
        return fail(error,"STRATA archive header/signature is invalid");
    if(nemi_fdg_pages_start_size(bytesOf(start),int64_t(size),signature(asset),&begin))
        return fail(error,nemi_fdg_error());
    start.resize(size_t(begin));
    if(!file.read(reinterpret_cast<char*>(start.data())+kHeaderSize,begin-kHeaderSize))
        return fail(error,"STRATA archive directory is corrupt");
    std::vector<uint32_t> counts;
    std::vector<ClusterNode> nodes;
    for(const auto& entry:asset.primitives){
        counts.push_back(uint32_t(entry.geometry.nodes.size()));
        nodes.insert(nodes.end(),entry.geometry.nodes.begin(),entry.geometry.nodes.end());
    }
    auto next=std::make_shared<State>();
    double grid[7]{};
    fl_arr_long pages{};
    if(nemi_fdg_pages_open(bytesOf(start),int64_t(size),view(counts),ints<uint32_t>(nodes),int64_t(readyBudgetBytes),{grid,7},&pages))
        return fail(error,nemi_fdg_error());
    for(const int64_t* e=pages.ptr;e!=pages.ptr+pages.len;e+=kEntry)
        next->entries.emplace(Key{uint32_t(e[0]),uint32_t(e[1])},
                              Entry{uint32_t(e[2]),uint32_t(e[3]),uint64_t(e[4]),uint64_t(e[5]),uint64_t(e[6])});
    next->path=path;
    next->readyLimit=readyBudgetBytes;
    next->queuedLimit=maxRequests;
    next->meshPages=start[8]!=1;
    next->compact=start[8]==kCompactVersion;
    next->grid=std::bit_cast<Grid>(grid);

    // No per-source thread. Requests are serviced by the process-wide
    // bounded pool; each archive schedules at most one job at a time.
    state_=std::move(next);
    return true;
#endif
}

bool DiskIndexPages::readRoot(uint32_t primitive,uint32_t node,
                              MeshPage& result,std::string* error) {
    if(error)error->clear();
    if(!state_)return fail(error,"STRATA disk archive not open");
    const auto it=state_->entries.find({primitive,node});
    if(it==state_->entries.end())
        return fail(error,"STRATA root page not in archive");
    MeshPage data;
    if(!readPage(state_->path,it->second,data,state_->codec())){
        std::lock_guard lock(state_->mutex);
        ++state_->counters.failedReads;
        return fail(error,"STRATA pinned root page failed integrity check");
    }
    {
        std::lock_guard lock(state_->mutex);
        ++state_->counters.completedReads;
        state_->counters.bytesRead+=data.bytes();
    }
    result=std::move(data);
    return true;
}
bool DiskIndexPages::readRoot(uint32_t primitive,uint32_t node,
                              std::vector<uint32_t>& result,
                              std::string* error) {
    if(state_ && state_->meshPages)
        return fail(error,"STRATA mesh-page root needs its vertex records");
    MeshPage page;
    if(!readRoot(primitive,node,page,error))return false;
    result=std::move(page.indices);
    return true;
}

void DiskIndexPages::retainRequested(
        const std::vector<std::pair<uint32_t,uint32_t>>& wanted) {
    if(!state_)return;
    const auto shared=state_;
    size_t released=0;
    {
        std::lock_guard lock(shared->mutex);
        shared->desired=std::set<Key>(wanted.begin(),wanted.end());
        // An executing read may finish later. The worker checks desired
        // again before publishing its verified result into the CPU cache.
        for(auto it=shared->queue.begin();it!=shared->queue.end();){
            if(!shared->desired.count(*it)){
                shared->pending.erase(*it);
                it=shared->queue.erase(it);
            }else ++it;
        }
        for(auto it=shared->pages.begin();it!=shared->pages.end();){
            if(!shared->desired.count(it->first)){
                released+=it->second.bytes();
                shared->readyBytes-=it->second.bytes();
                it=shared->pages.erase(it);
            }else ++it;
        }
        // The executing job may be waiting for shared CPU-ready memory for
        // a page nobody wants any more: abort that wait (observed by the
        // acquire predicate) instead of letting it occupy the worker.
        if(shared->hasActive && !shared->desired.count(shared->activeKey))
            shared->abortActive.store(true,std::memory_order_release);
        (void)scheduleLocked(shared);
    }
    if(released)releaseSharedDiskReady(released);
    wakeSharedDiskIo(); // wake waiters to re-check memory and abortActive
}

bool DiskIndexPages::request(uint32_t primitive,uint32_t node) {
    if(!state_)return false;
    auto shared=state_;
    const Key key{primitive,node};
    std::lock_guard lock(shared->mutex);
    const auto it=shared->entries.find(key);
    if(shared->stop||it==shared->entries.end()||!shared->desired.count(key))
        return false;
    if(shared->pages.count(key)||shared->pending.count(key))return true;
    if(const auto failure=shared->failures.find(key);
       failure!=shared->failures.end()){
        // Backoff before retrying; permanent after kMaxReadAttempts.
        if(failure->second.cooldown==kPermanentFailure)return false;
        if(failure->second.cooldown){
            --failure->second.cooldown;
            return false;
        }
    }
    if(shared->pending.size()>=shared->queuedLimit){
        ++shared->counters.queueRefused;
        return false;
    }
    shared->pending.insert(key);
    shared->queue.push_back(key);
    ++shared->counters.requests;
    if(!scheduleLocked(shared)){
        shared->pending.erase(key);
        shared->queue.pop_back();
        return false;
    }
    return true;
}

bool DiskIndexPages::ready(uint32_t primitive,uint32_t node,
                           std::vector<uint32_t>& out) const {
    if(!state_)return false;
    auto& s=*state_;
    std::lock_guard lock(s.mutex);
    const auto it=s.pages.find({primitive,node});
    if(s.meshPages || it==s.pages.end())return false;
    out=it->second.indices;
    return true;
}
bool DiskIndexPages::ready(uint32_t primitive,uint32_t node,MeshPage& out) const {
    if(!state_)return false;
    auto& s=*state_;
    std::lock_guard lock(s.mutex);
    const auto it=s.pages.find({primitive,node});
    if(!s.meshPages || it==s.pages.end())return false;
    out=it->second;
    return true;
}
bool DiskIndexPages::meshPages() const {
    if(!state_)return false;
    std::lock_guard lock(state_->mutex);
    return state_->meshPages;
}
uint32_t DiskIndexPages::pageVertices(uint32_t primitive,uint32_t node) const {
    if(!state_)return 0;
    std::lock_guard lock(state_->mutex);
    const auto it=state_->entries.find({primitive,node});
    return it==state_->entries.end() ? 0 : it->second.vertices;
}
void DiskIndexPages::consume(uint32_t primitive,uint32_t node) {
    if(!state_)return;
    auto shared=state_;
    size_t bytes=0;
    {
        std::lock_guard lock(shared->mutex);
        const auto it=shared->pages.find({primitive,node});
        if(it==shared->pages.end())return;
        bytes=it->second.bytes();
        shared->readyBytes-=bytes;
        shared->pages.erase(it);
        (void)scheduleLocked(shared); // room available for a queued sibling
    }
    releaseSharedDiskReady(bytes);
}
bool DiskIndexPages::failed(uint32_t primitive,uint32_t node) const {
    if(!state_)return true;
    auto& s=*state_;
    std::lock_guard lock(s.mutex);
    // True while the last read failed and no retry is in flight (backoff
    // or permanent failure). A successful retry clears it.
    const Key key{primitive,node};
    return s.failures.count(key)!=0 && !s.pending.count(key);
}
DiskPageStats DiskIndexPages::stats() const {
    if(!state_)return {};
    auto& s=*state_;
    std::lock_guard lock(s.mutex);
    auto result=s.counters;
    result.queued=s.pending.size();
    result.readyBytes=s.readyBytes;
    return result;
}
bool DiskIndexPages::valid() const {return bool(state_);}
void DiskIndexPages::close() {
    auto shared=std::move(state_);
    if(!shared)return;
    size_t released=0;
    {
        std::lock_guard lock(shared->mutex);
        shared->stop=true;
        shared->cancelled.store(true,std::memory_order_release);
        shared->abortActive.store(true,std::memory_order_release);
        shared->desired.clear();
        shared->queue.clear();
        shared->pending.clear();
        for(const auto& [key,page]:shared->pages)
            released+=page.bytes();
        shared->pages.clear();
        shared->readyBytes=0;
    }
    if(released)releaseSharedDiskReady(released);
    wakeSharedDiskIo();
    // The executor job owns State with shared_ptr; close never detaches a
    // thread that accesses this DiskIndexPages object or its ModelAsset.
    // Any queued task sees cancelled and exits without publishing.
}
bool SceneStaging::writeDiskArchives(const std::string& directory, const std::string& key,
                                     const Model& prepared, std::string* error) const {
    const auto* asset=find(key);
    if(directory.empty() || !asset || prepared.vertices.empty()){
        if(error)*error="mesh export needs a directory, staged source and prepared vertices";
        return false;
    }
    std::error_code ec;
    std::filesystem::create_directories(directory,ec);
    if(ec){if(error)*error=ec.message();return false;}
    const auto name=DiskIndexPages::meshArchiveFilename(key,prepared.vertices);
    return DiskIndexPages::writeArchive((std::filesystem::path(directory)/name).string(),
        *asset,error,prepared.vertices,MeshPageCodec::Compact);
}

bool SceneStaging::writeDiskArchives(
        const std::string& directory,
        std::vector<std::string>* failures) const {
    if(failures)failures->clear();
    if(directory.empty())return false;
    std::error_code ec;
    std::filesystem::create_directories(directory,ec);
    if(ec)return false;
    bool success=true;
    for(const auto& [key,asset]:assets_) {
        const auto path=(std::filesystem::path(directory) /
            DiskIndexPages::archiveFilename(key)).string();
        std::string reason;
        if(!DiskIndexPages::writeArchive(path,asset,&reason)) {
            success=false;
            if(failures)
                failures->push_back(key+": "+reason);
        }
    }
    return success;
}
} // namespace nemi::render::strata
