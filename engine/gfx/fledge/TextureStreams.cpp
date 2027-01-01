#include "engine/gfx/fledge/TextureStreams.h"
#include "engine/gfx/TextureResidentStreamer.h"
#include "engine/gfx/VirtualTexturePrefetchAdapter.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include <condition_variable>
#include <deque>
#include <fstream>
#include <mutex>
#include <optional>
#include <thread>

namespace nemi::gfx {
using namespace fledge::detail;

int64_t virtualPageNumber(VirtualPageKey k) {
    if (((k.x | k.y) >> 20) || (k.layer >> 16) || (k.mip >> 5)) return -1;
    return ((int64_t(k.mip) << 16 | k.layer) << 20 | k.y) << 20 | k.x;
}

VirtualPageKey virtualPageKey(int64_t n) { return {int(n >> 56), int(n & 0xFFFFF), int(n >> 20 & 0xFFFFF), int(n >> 40 & 0xFFFF)}; }

// ---- the thread that reads

constexpr int64_t kKept = int64_t(16) << 20;   // KEPT of texture_stream.fdg

struct TextureStreams::Reader {
    struct Job { int64_t ticket, key; };
    struct Page { int64_t ticket; std::vector<uint8_t> bytes; };

    std::filesystem::path directory;
    size_t page = 0;
    std::mutex lock;
    std::condition_variable wake;
    std::deque<Job> jobs;
    std::deque<Page> done, given;   // `given`: the owner knows of them
    bool stop = false;
    std::thread thread;

    ~Reader() {
        {
            const std::lock_guard hold(lock);
            stop = true;
        }
        wake.notify_all();
        if (thread.joinable()) thread.join();
    }
    std::vector<uint8_t> load(int64_t key) const {
        const auto path = directory / VirtualTextureDiskQueue::relativePath(virtualPageKey(key));
        std::error_code ec;
        std::vector<uint8_t> bytes;
        if (std::filesystem::file_size(path, ec) != page || ec) return bytes;
        std::ifstream in(path, std::ios::binary);
        bytes.resize(page);
        if (!in.read(reinterpret_cast<char*>(bytes.data()), std::streamsize(page))) bytes.clear();
        return bytes;
    }
    void run() {
        std::unique_lock hold(lock);
        for (;;) {
            wake.wait(hold, [this] { return stop || !jobs.empty(); });
            if (stop) return;
            const Job job = jobs.front();
            jobs.pop_front();
            hold.unlock();
            Page read{job.ticket, load(job.key)};
            hold.lock();
            done.push_back(std::move(read));
        }
    }
    void ask(int64_t ticket, int64_t key) {
        const std::lock_guard hold(lock);
        jobs.push_back({ticket, key});
        wake.notify_one();
    }
    int64_t next() {
        const std::lock_guard hold(lock);
        if (done.empty()) return 0;
        given.push_back(std::move(done.front()));
        done.pop_front();
        return given.back().bytes.empty() ? -given.back().ticket : given.back().ticket;
    }
    void take(int64_t ticket, void* to) {
        for (auto it = given.begin(); it != given.end(); ++it) {
            if (it->ticket != ticket) continue;
            if (to) std::memcpy(to, it->bytes.data(), it->bytes.size());
            given.erase(it);
            return;
        }
    }
};

bool TextureStreams::startReader(std::string directory, size_t pageBytes) {
    reader_ = std::make_unique<Reader>();
    reader_->directory = std::filesystem::path(std::u8string(directory.begin(), directory.end()));
    reader_->page = pageBytes;
    try {
        reader_->thread = std::thread([r = reader_.get()] { r->run(); });
    } catch (const std::exception& e) {
        reader_.reset();
        error = std::string("cannot start disk page worker: ") + e.what();
        return false;
    }
    return true;
}

void TextureStreams::stopReader() { reader_.reset(); }

// ---- the object

struct TextureStreams::Self {
    // Calls keep what they make in the memory of the object.
    struct Use {
        explicit Use(fl_memory* m) : before(nemi_fdg_memory_use(m)) {}
        ~Use() { nemi_fdg_memory_use(before); }
        fl_memory* before;
    };
    std::optional<DeviceDoor> door;
    fl_memory* memory = nemi_fdg_memory_new(0);
    fl_fn_StreamOp_long_long_ptr__long object{};
    fl_arr_long head{};
    fl_arr_PageSlot slots{};
    fl_arr_int index{};
    const Sent* sent = nullptr;   // how the parts of the last drain ended
    ~Self() { nemi_fdg_memory_free(memory); }
};

TextureStreams::TextureStreams(Device* device, const TextureStreamConfig& c) : self_(std::make_unique<Self>()) {
    if (device) self_->door.emplace(*device);
    int64_t limits[] = {int64_t(c.gpuBudgetBytes), int64_t(c.stagingBudgetBytes), int64_t(c.uploadBytesPerFrame),
                        int64_t(std::min(c.uploadsPerFrame, kMost))};
    for (int64_t& n : limits) n = n < 0 ? std::numeric_limits<int64_t>::max() : n;
    const Self::Use use(self_->memory);
    self_->object = nemi_fdg_streams_open(device ? self_->door->door() : nullptr, {limits, 4},
        {[](void* p, fl_str why) { static_cast<TextureStreams*>(p)->error.assign(why.ptr ? why.ptr : "", size_t(why.len)); }, this},
        {[](void* p, int64_t key, void* pixels, int64_t bytes) {
             return static_cast<TextureStreams*>(p)->accepts(key, {static_cast<const uint8_t*>(pixels), size_t(bytes)}); }, this},
        {[](void* p, int64_t ticket, int64_t key) { static_cast<TextureStreams*>(p)->reader_->ask(ticket, key); }, this},
        {[](void* p) { auto& r = static_cast<TextureStreams*>(p)->reader_; return r ? r->next() : int64_t(0); }, this},
        {[](void* p, int64_t ticket, void* bytes) { static_cast<TextureStreams*>(p)->reader_->take(ticket, bytes); }, this},
        {[](void* p, void* row, void* seen) {
             static_cast<TextureStreams*>(p)->row = static_cast<int64_t*>(row);
             static_cast<TextureStreams*>(p)->seen_ = static_cast<const int64_t*>(seen); }, this},
        {[](void* p, fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_int cells) {
             Self& s = *static_cast<TextureStreams*>(p)->self_;
             s.head = head;
             s.slots = slots;
             s.index = index;
             static_cast<TextureStreams*>(p)->cells_ = reinterpret_cast<const uint32_t*>(cells.ptr);
             static_cast<TextureStreams*>(p)->cellCount_ = size_t(cells.len); }, this},
        {[](void* p) {
             const auto& list = static_cast<TextureStreams*>(p)->regions;
             static_assert(sizeof(::Region) == sizeof(VirtualTextureVisibleRegion));
             return fl_arr_Region{reinterpret_cast<::Region*>(const_cast<VirtualTextureVisibleRegion*>(list.data())), int64_t(list.size())}; }, this},
        {[](void* p, fl_arr_long list) { static_cast<TextureStreams*>(p)->tickets.assign(list.ptr, list.ptr + list.len); }, this},
        {[](void* p, fl_arr_long total, fl_arr_long names, fl_arr_long tops, fl_arr_Sent sent, fl_arr_long atlas) {
             TextureStreams& s = *static_cast<TextureStreams*>(p);
             s.total_ = total.ptr;
             s.names_ = names.ptr;
             s.places_ = names.len / 2;
             s.tops_ = tops.ptr;
             s.self_->sent = sent.ptr;
             s.atlas_ = atlas.ptr; }, this});
}

TextureStreams::~TextureStreams() = default;

int64_t TextureStreams::call(int op, int64_t a, int64_t b, const void* p) {
    const Self::Use use(self_->memory);
    return self_->object.fn(self_->object.ctx, StreamOp(op), a, b, const_cast<void*>(p));
}

const Sent* TextureStreams::sent() const { return self_->sent; }

int64_t TextureStreams::quick(int op, int64_t a, int64_t b, const void* p) {
    const SmallMemory memory;
    return self_->object.fn(self_->object.ctx, StreamOp(op), a, b, const_cast<void*>(p));
}

VirtualPageAllocation TextureStreams::resolve(VirtualPageKey k, bool orCoarser) const {
    const Self& s = *self_;
    const int slot = orCoarser ? nemi_fdg_pages_resolve_up(s.head, s.slots, s.index, k.mip, k.x, k.y, k.layer)
                               : nemi_fdg_pages_resolve(s.slots, s.index, k.mip, k.x, k.y, k.layer);
    if (slot < 0) return {};
    return {slot, uint64_t(s.slots.ptr[slot].generation), true, false};
}

VirtualPageStats TextureStreams::pages() const {
    VirtualPageStats out;
    const Self& s = *self_;
    out.capacity = size_t(s.slots.len);
    out.evictions = out.capacity ? uint64_t(s.head.ptr[6]) : 0;
    for (const ::PageSlot& slot : std::span(s.slots.ptr, out.capacity)) {
        if (slot.key < 0) { ++out.free; continue; }
        ++(slot.ready ? out.resident : out.pending);
        if (slot.pinned) ++out.pinned;
    }
    return out;
}

namespace {

// A description for CREATE and LEVEL_CREATE; false for what a stream never takes.
bool describe(int64_t* row, const TextureDesc& d) {
    if (d.data || d.levelCount || d.levelData || d.levelSize) return false;
    const int flags = int(d.filter == Filter::Linear) | d.repeat << 1 | d.renderTarget << 2 | d.compare << 3 | d.mipmaps << 4 | d.storage << 5;
    const int64_t cells[] = {d.width, d.height, int(d.format), flags, int(d.dimension), d.depth, d.arrayLayers, d.mipLevels, d.sampleCount};
    std::copy(std::begin(cells), std::end(cells), row);
    return true;
}

} // namespace

// ---- TextureStreamQueue

TextureStreamId TextureStreamQueue::createTexture(TextureDesc desc) {
    if (!describe(streams_.row, desc)) {
        streams_.error = "stream texture requires supported, empty uncompressed sampled storage";
        return {};
    }
    return {uint64_t(streams_.ask(StreamOp_CREATE))};
}
TextureUploadTicket TextureStreamQueue::enqueue(TextureStreamId id, TextureUploadDesc u, const void* source, size_t bytes) {
    const int64_t cells[] = {u.mipLevel, u.arrayLayer, u.x, u.y, u.z, u.width, u.height, u.depth, u.rowPitchBytes, u.slicePitchBytes, !u.checkErrors};
    std::copy(std::begin(cells), std::end(cells), streams_.row);
    const int64_t given = source ? int64_t(std::min<uint64_t>(bytes, uint64_t(1) << 62)) : -1;
    int64_t ticket = streams_.quick(StreamOp_ENQUEUE, int64_t(id.value), given, source);
    if (ticket < 0) {
        streams_.call(StreamOp_MAKE_ROOM, streams_.row[11]);
        ticket = streams_.quick(StreamOp_ENQUEUE, int64_t(id.value), given, source);
    }
    if (ticket) streams_.error.clear();
    return {uint64_t(ticket)};
}
bool TextureStreamQueue::cancel(TextureUploadTicket t) { return streams_.call(StreamOp_CANCEL, int64_t(t.value)); }
bool TextureStreamQueue::destroy(TextureStreamId id) { return streams_.call(StreamOp_DESTROY, int64_t(id.value)); }

size_t TextureStreamQueue::drain(const CompletionFn& completion) {
    if (!streams_.stats(false).pendingUploads) return 0;
    const auto sent = size_t(streams_.quick(StreamOp_DRAIN));
    if (!streams_.stats(false).pendingUploads && streams_.ring() > kKept) streams_.call(StreamOp_TIDY);
    if (!completion || !sent) return sent;
    // The callback may ask for more.
    const std::vector<Sent> ends(streams_.sent(), streams_.sent() + sent);
    for (const Sent& e : ends) completion({uint64_t(e.ticket)}, {uint64_t(e.id)}, e.ok);
    return sent;
}
void TextureStreamQueue::shutdown() { streams_.call(StreamOp_CLOSE); }

// ---- TextureResidentStreamer

TextureStreamId TextureResidentStreamer::create(TextureDesc desc) {
    if (!describe(streams_.row, desc)) {
        streams_.error = "resident textures require empty uncompressed sampled storage";
        return {};
    }
    return {uint64_t(streams_.ask(StreamOp_LEVEL_CREATE))};
}

TextureUploadTicket TextureResidentStreamer::stageNext(TextureStreamId id, const FillFn& producer) {
    if (!producer) {
        streams_.error = "invalid or failed texture residency resource/producer";
        return {};
    }
    const int64_t part = streams_.call(StreamOp_LEVEL_CLAIM, int64_t(id.value));
    const int64_t* row = streams_.row;
    if (part < 0 || !row[5]) return {};
    const auto bytes = size_t(row[5]);
    TextureMipRequest request;
    request.mip = int(row[0]);
    request.layer = int(row[1]);
    request.generation = 1;
    std::vector<uint8_t> pixels;
    const char* wrong = "producer did not provide a complete packed mip/layer image";
    try {
        if (producer(request, int(row[2]), int(row[3]), int(row[4]), pixels) && pixels.size() == bytes) wrong = nullptr;
    } catch (...) {
        wrong = "texture mip producer threw an exception";
    }
    if (wrong) {
        streams_.call(StreamOp_LEVEL_GIVE_UP, int64_t(id.value), part);
        streams_.error = wrong;
        return {};
    }
    streams_.row[5] = int64_t(bytes);   // the producer may have asked for something
    return {uint64_t(streams_.ask(StreamOp_LEVEL_PUT, int64_t(id.value), part, pixels.data()))};
}

size_t TextureResidentStreamer::drain(const CompletionFn& completion) {
    const auto sent = size_t(streams_.call(StreamOp_LEVEL_DRAIN, bool(completion)));
    if (!completion) return sent;
    // One after another: the callback of a face does not see the next one yet.
    for (int64_t i = 0, n = streams_.row[0]; i < n; ++i) {
        const int64_t ok = streams_.call(StreamOp_LEVEL_ARRIVED, i);
        const int64_t* row = streams_.row;
        if (ok >= 0) completion({uint64_t(row[0])}, {int(row[1]), int(row[2]), 1}, ok);
    }
    return sent;
}
bool TextureResidentStreamer::cancel(TextureUploadTicket t) { return streams_.call(StreamOp_LEVEL_CANCEL, int64_t(t.value)); }
bool TextureResidentStreamer::destroy(TextureStreamId id) { return streams_.call(StreamOp_LEVEL_DESTROY, int64_t(id.value)); }
void TextureResidentStreamer::shutdown() { streams_.call(StreamOp_CLOSE); }

bool TextureResidentStreamer::residentSampler(TextureStreamId id, SamplerDesc requested, SamplerDesc& out) const {
    const int finest = finestResidentMip(id);
    if (finest < 0 || !validateSamplerDesc(requested)) return false;
    out = requested;
    out.minLod = float(finest);
    out.maxLod = float((streams_.top(id.value) >> 8 & 0xFF) - 1);
    return true;
}

// ---- VirtualTextureStreamer

void VirtualTextureStreamer::fill(int64_t* row, const VirtualTextureStreamConfig& c) {
    const int64_t cells[] = {c.tilesX, c.tilesY, c.mipLevels, c.virtualLayers, c.physicalPages, c.physicalPageSize, c.physicalMipLevels,
                             c.indexedMipTable, c.physicalFormat == PixelFormat::RGBA8_sRGB, int64_t(c.pageTableBytesPerFlush)};
    std::copy(std::begin(cells), std::end(cells), row);
}

bool VirtualTextureStreamer::initialize(VirtualTextureStreamConfig cfg) {
    config_ = {};
    if (cfg.physicalFormat != PixelFormat::RGBA8 && cfg.physicalFormat != PixelFormat::RGBA8_sRGB) {
        shutdown();
        streams_.error = "virtual texture needs supported RGBA8 array resources";
        return false;
    }
    fill(streams_.row, cfg);
    if (!streams_.ask(StreamOp_ATLAS_OPEN)) return false;
    config_ = cfg;
    return true;
}

TextureUploadTicket VirtualTextureStreamer::stageMipChain(VirtualPageKey key, const std::vector<VirtualTextureMipView>& levels, bool pin) {
    if (!ready() || levels.size() != size_t(config_.physicalMipLevels)) {
        streams_.error = "virtual texture unavailable or incorrect physical mip count";
        return {};
    }
    int64_t* row = streams_.row;
    for (size_t i = 0; i < levels.size(); ++i) {
        const auto side = size_t(std::max(1, config_.physicalPageSize >> i));
        if (!levels[i].data || levels[i].bytes != side * side * 4) {
            streams_.error = "physical mip chain has missing or incorrect payload";
            return {};
        }
        row[1 + i] = reinterpret_cast<intptr_t>(levels[i].data);
        row[33 + i] = int64_t(levels[i].bytes);
    }
    row[0] = int64_t(levels.size());
    return {uint64_t(streams_.ask(StreamOp_ATLAS_STAGE, virtualPageNumber(key), pin, levels[0].data))};
}

TextureUploadTicket VirtualTextureStreamer::stage(VirtualPageKey key, const void* packed, size_t bytes, bool pin) {
    const auto side = size_t(std::max(0, config_.physicalPageSize));
    if (!ready() || !packed || side * side * 4 != bytes) {
        streams_.error = "virtual texture unavailable or base physical page payload invalid";
        return {};
    }
    streams_.row[0] = 1;
    return {uint64_t(streams_.ask(StreamOp_ATLAS_STAGE, virtualPageNumber(key), pin, packed))};
}

size_t VirtualTextureStreamer::drain(const CompletionFn& onCompletion) {
    const auto sent = size_t(streams_.call(StreamOp_ATLAS_DRAIN));
    if (!onCompletion) return sent;
    std::vector<std::pair<VirtualPageKey, bool>> events(size_t(streams_.row[0]));
    for (size_t i = 0; i < events.size(); ++i) {
        events[i].second = streams_.call(StreamOp_ATLAS_EVENT, int64_t(i));
        events[i].first = virtualPageKey(streams_.row[0]);
    }
    for (const auto& [key, ok] : events) onCompletion(key, ok);
    return sent;
}
bool VirtualTextureStreamer::cancel(TextureUploadTicket t) { return streams_.call(StreamOp_ATLAS_CANCEL, int64_t(t.value)); }
bool VirtualTextureStreamer::mark(VirtualPageKey key, int what) { return streams_.call(StreamOp_ATLAS_MARK, virtualPageNumber(key), what); }

size_t VirtualTextureStreamer::estimatedGpuAllocatedBytes() const {
    if (!ready()) return 0;
    return streamStats().gpuAllocatedBytes + size_t(config_.tilesX) * size_t(config_.tilesY) * size_t(config_.virtualLayers) *
                                                 size_t(config_.indexedMipTable ? config_.mipLevels : 1) * 4;
}
void VirtualTextureStreamer::shutdown() {
    streams_.call(StreamOp_ATLAS_CLOSE);
    config_ = {};
}

// ---- VirtualTextureDiskQueue

std::filesystem::path VirtualTextureDiskQueue::relativePath(VirtualPageKey k) {
    return std::filesystem::path("m" + std::to_string(k.mip)) / ("l" + std::to_string(k.layer)) /
           ("x" + std::to_string(k.x) + "_y" + std::to_string(k.y) + ".rgba");
}

namespace {

std::string directoryOf(const VirtualDiskPageConfig& c) {
    const auto text = c.assetRoot.u8string();
    return std::string(text.begin(), text.end());
}
constexpr const char* kNoFile = "missing page or incorrect RGBA8 page byte count";

VirtualDiskPageStats diskStats(const int64_t* row) {
    return {size_t(row[0]), size_t(row[1]), size_t(row[2]), size_t(row[3]), size_t(row[4]), uint64_t(row[5]), uint64_t(row[6]), uint64_t(row[7])};
}

} // namespace

bool VirtualTextureDiskQueue::start(VirtualDiskPageConfig c) {
    shutdown();
    const int64_t cells[] = {c.tilesX, c.tilesY, c.mipLevels, c.virtualLayers, c.pageSize, int64_t(std::min(c.maxOutstanding, kMost)),
                             int64_t(std::min<uint64_t>(c.maxReadyBytes, uint64_t(1) << 62))};
    std::copy(std::begin(cells), std::end(cells), streams_.row);
    if (c.assetRoot.empty()) {
        streams_.error = "invalid disk page dimensions, request or staging budget";
        return false;
    }
    if (!streams_.ask(StreamOp_QUEUE_OPEN)) return false;
    const size_t bytes = size_t(c.pageSize) * size_t(c.pageSize) * 4;
    if (!streams_.startReader(directoryOf(c), bytes)) {
        const std::string why = streams_.error;
        shutdown();
        streams_.error = why;
        return false;
    }
    pageBytes_ = bytes;
    return true;
}
VirtualDiskPageTicket VirtualTextureDiskQueue::request(VirtualPageKey key) { return {uint64_t(streams_.ask(StreamOp_QUEUE_REQUEST, virtualPageNumber(key)))}; }
bool VirtualTextureDiskQueue::cancel(VirtualDiskPageTicket t) { return streams_.call(StreamOp_QUEUE_CANCEL, int64_t(t.id)); }

size_t VirtualTextureDiskQueue::takeReady(std::vector<VirtualDiskPageResult>& out, size_t maxBytes, size_t maxResults) {
    size_t taken = 0;
    while (taken < maxResults) {
        streams_.row[0] = 0;
        streams_.call(StreamOp_QUEUE_TAKE);
        const auto bytes = size_t(streams_.row[2]);
        if (!streams_.row[0] || bytes > maxBytes) break;
        VirtualDiskPageResult result{{uint64_t(streams_.row[0])}, virtualPageKey(streams_.row[1]), std::vector<uint8_t>(bytes), {}};
        if (!bytes) result.error = kNoFile;
        streams_.call(StreamOp_QUEUE_TAKE, 1, int64_t(bytes), result.rgba.data());
        out.push_back(std::move(result));
        maxBytes -= bytes;
        ++taken;
    }
    return taken;
}
VirtualDiskPageStats VirtualTextureDiskQueue::stats() const {
    streams_.call(StreamOp_QUEUE_STATS);
    return diskStats(streams_.row);
}
void VirtualTextureDiskQueue::shutdown() {
    streams_.stopReader();
    streams_.call(StreamOp_QUEUE_CLOSE);
    pageBytes_ = 0;
}

// ---- VirtualTextureFileStreamer

bool VirtualTextureFileStreamer::initialize(VirtualTextureStreamConfig atlas, VirtualDiskPageConfig disk, size_t maxBufferedDiskPages,
                                            std::shared_ptr<const VirtualTexturePageValidator> validator) {
    shutdown();
    TextureStreams& s = atlas_.streams_;
    if (resourceEpoch_ == std::numeric_limits<uint64_t>::max()) {
        s.error = "virtual file streamer resource generation exhausted";
        return false;
    }
    if (atlas.tilesX != disk.tilesX || atlas.tilesY != disk.tilesY || atlas.mipLevels != disk.mipLevels ||
        atlas.virtualLayers != disk.virtualLayers || atlas.physicalPageSize != disk.pageSize || atlas.physicalFormat != PixelFormat::RGBA8 ||
        disk.assetRoot.empty()) {
        s.error = "virtual atlas and disk-page configuration do not match";
        return false;
    }
    VirtualTextureStreamer::fill(s.row, atlas);
    s.row[10] = int64_t(std::min(disk.maxOutstanding, kMost));
    s.row[11] = int64_t(std::min<uint64_t>(disk.maxReadyBytes, uint64_t(1) << 62));
    s.row[12] = int64_t(std::min(maxBufferedDiskPages, kMost));
    s.row[13] = validator != nullptr;
    if (!s.ask(StreamOp_LOADER_OPEN)) return false;
    if (!s.startReader(directoryOf(disk), size_t(disk.pageSize) * size_t(disk.pageSize) * 4)) {
        const std::string why = s.error;
        shutdown();
        s.error = why;
        return false;
    }
    pageValidator_ = std::move(validator);
    s.accepts = [v = pageValidator_.get()](int64_t key, std::span<const uint8_t> rgba) { return v->accepts(virtualPageKey(key), rgba); };
    atlas_.config_ = atlas;
    return true;
}

VirtualDiskPageTicket VirtualTextureFileStreamer::requestPage(VirtualPageKey key, bool pin) {
    return {uint64_t(atlas_.streams_.ask(StreamOp_LOADER_REQUEST, virtualPageNumber(key), pin))};
}
bool VirtualTextureFileStreamer::cancel(VirtualDiskPageTicket t) { return atlas_.streams_.call(StreamOp_LOADER_CANCEL, int64_t(t.id)); }
bool VirtualTextureFileStreamer::pendingPage(VirtualPageKey key) const {
    return atlas_.streams_.quick(StreamOp_LOADER_PENDING, virtualPageNumber(key));
}
bool VirtualTextureFileStreamer::pinPage(VirtualPageKey key, bool pinned) {
    return atlas_.streams_.call(StreamOp_LOADER_PIN, virtualPageNumber(key), pinned);
}

size_t VirtualTextureFileStreamer::pump(size_t maxNewGpuPages, const CompletionFn& callback) {
    TextureStreams& s = atlas_.streams_;
    if (!s.loaderOn()) return 0;
    const auto staged = size_t(s.call(StreamOp_LOADER_PUMP, int64_t(std::min(maxNewGpuPages, kMost))));
    if (!callback) return staged;
    struct End { VirtualDiskPageTicket ticket; VirtualPageKey key; int64_t why; };
    std::vector<End> ends(size_t(s.row[0]));
    for (size_t i = 0; i < ends.size(); ++i) {
        ends[i].why = s.call(StreamOp_LOADER_END, int64_t(i));
        ends[i].ticket = {uint64_t(s.row[0])};
        ends[i].key = virtualPageKey(s.row[1]);
    }
    const std::string gpu = s.error;
    for (const End& e : ends)
        callback(e.ticket, e.key, !e.why, !e.why ? std::string() : e.why == 1 ? kNoFile : e.why == 2 ? "virtual page differs from its source material" : gpu);
    return staged;
}

void VirtualTextureFileStreamer::shutdown() {
    // Invalidate captured domain bindings even if a backend later reuses
    // the same numeric texture handles. Saturate rather than wrap.
    if (resourceEpoch_ != std::numeric_limits<uint64_t>::max()) ++resourceEpoch_;
    TextureStreams& s = atlas_.streams_;
    s.stopReader();
    s.call(StreamOp_LOADER_CLOSE);
    atlas_.config_ = {};
    pageValidator_.reset();
}

VirtualTextureFileStats VirtualTextureFileStreamer::stats() const {
    VirtualTextureFileStats out;
    TextureStreams& s = atlas_.streams_;
    s.call(StreamOp_LOADER_STATS);
    out.gpu = s.stats(true);
    out.disk = diskStats(s.row);
    out.pages = s.pages();
    out.trackedRequests = size_t(s.row[8]);
    out.gpuPendingPages = size_t(s.row[9]);
    return out;
}

VirtualTexturePrefetchDispatch prefetchVisibleVirtualPages(VirtualTextureFileStreamer& streamer, VirtualTexturePrefetchPlanner& planner,
                                                           const std::vector<VirtualTextureVisibleRegion>& views) {
    VirtualTexturePrefetchDispatch out;
    if (!streamer.ready() || !planner.ready()) return out;
    TextureStreams& s = streamer.streams();
    const VirtualTexturePrefetchConfig& c = planner.config_;
    const int64_t cells[] = {c.tilesX, c.tilesY, c.mipLevels, c.virtualLayers, int64_t(c.maxRegions), int64_t(c.maxCandidates),
                             int64_t(c.maxExaminedPages), int64_t(c.maxRequestsPerFrame), c.pinCoarsest};
    std::copy(std::begin(cells), std::end(cells), s.row);
    s.regions = views;
    out.refusedRequests = size_t(s.call(StreamOp_LOADER_SEE));
    s.regions = {};
    const int64_t* n = s.row;
    planner.stats_ = {size_t(n[0]), size_t(n[1]), size_t(n[2]), size_t(n[3]), size_t(n[4]), size_t(n[5]), n[6] != 0};
    out.planning = planner.stats_;
    out.submittedNewRequests = s.tickets.size();
    for (const int64_t t : s.tickets) out.tickets.push_back({uint64_t(t)});
    return out;
}

} // namespace nemi::gfx
