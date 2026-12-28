// Scans of soft points: the work is in Fledge (engine/fledge/splat_*.fdg), and here C++ gets a SplatCloud of it.
#include "SplatAspl.h"
#include "SplatConvert.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <cstring>
#include <exception>
#include <memory>

namespace nemi::render::splat {
using namespace fledge::detail;

namespace {

using Row = ::SplatChunk; // of the generated header
static_assert(sizeof(SplatChunk) == sizeof(Row) && offsetof(SplatChunk, radius) == offsetof(Row, radius) && offsetof(SplatChunk, first) == offsetof(Row, first));

SplatChunk chunkOf(const Row& from) {
    SplatChunk out;
    std::memcpy(static_cast<void*>(&out), &from, sizeof out);
    return out;
}

fl_arr_u8 bytesOf(std::span<const uint8_t> bytes) { return {const_cast<uint8_t*>(bytes.data()), int64_t(bytes.size())}; }
fl_arr_f32 list(const std::vector<float>& from) { return view(std::span<const float>(from)); }

void keep(SplatCloud& c, uint32_t count) {
    c.count = count;
    c.position.resize(size_t(count) * 3);
    c.scale.resize(size_t(count) * 3);
    c.rotation.resize(size_t(count) * 4);
    c.opacity.resize(count);
    c.shDc.resize(size_t(count) * 3);
    c.shRest.resize(size_t(count) * c.restPerSplat());
}

// The lists follow one another, each with room for the same number of points.
void take(SplatCloud& c, const SplatAbout& a, const float* from) {
    c.count = uint32_t(a.count);
    c.shDegree = uint8_t(a.cloud_degree);
    c.antialiased = a.smoothed;
    const auto part = [&](std::vector<float>& to, size_t width) {
        to.assign(from, from + size_t(a.count) * width);
        from += size_t(a.room) * width;
    };
    part(c.position, 3);
    part(c.scale, 3);
    part(c.rotation, 4);
    part(c.opacity, 1);
    part(c.shDc, 3);
    part(c.shRest, c.restPerSplat());
}

// Gets what a reader finds. An exception must not go through Fledge: it is kept and thrown again after the call.
struct Taker {
    const SplatImportOptions& options;
    SplatImportResult result{};
    SplatAbout about{};
    std::string bytes{};
    const SplatRangeRead* range = nullptr;
    const SplatPageReady* ready = nullptr;
    std::vector<float> room{};
    SplatCloud lists{}; // ready for the points if their number was known
    std::exception_ptr error{};

    void start(const SplatAbout& a) {
        about = a;
        result = {};
        result.format = SplatFormat(a.kind);
        result.sourceFrame = SplatFrame(a.frame);
        result.declaredCount = uint32_t(a.declared);
        result.sourceShDegree = a.degree;
        result.dropped = uint32_t(a.dropped);
    }
    bool load(int64_t at, int32_t count) {
        bytes.resize(size_t(count));
        return (*range)(uint64_t(at), bytes.data(), bytes.size());
    }
    void first() {
        take(result.cloud, about, room.data());
        result.ok = true;
        room = {};
        (*ready)(std::move(result));
        result = {};
    }
    SplatImportResult end(int status, const fl_arr_f32& numbers) {
        if (error) std::rethrow_exception(error);
        if (status) result.error = nemi_fdg_error();
        else if (about.count) {
            if (numbers.len) take(result.cloud, about, numbers.ptr);
            else {
                SplatCloud& c = result.cloud = std::move(lists);
                c.shDegree = uint8_t(about.cloud_degree);
                c.antialiased = about.smoothed;
                keep(c, uint32_t(about.count));
            }
            result.ok = true;
        }
        return std::move(result);
    }
};

template <auto Do, class Out, class... In> Out call(void* of, In... in) {
    auto& t = *static_cast<Taker*>(of);
    try {
        if (!t.error) return Do(t, in...);
    } catch (...) { t.error = std::current_exception(); }
    return Out();
}
template <auto Do> struct Function {
    Taker& t;
    template <class F> operator F() const { return {pointer(decltype(F::fn){}), &t}; }
    template <class Out, class... In> static auto pointer(Out (*)(void*, In...)) { return &call<Do, Out, In...>; }
};
template <auto Do> Function<Do> function(Taker& t) { return {t}; }

SplatAsk ask(const SplatImportOptions& o) {
    SplatAsk out{};
    out.most = int32_t(std::min<uint32_t>(o.maxSplats, uint32_t(kMost)));
    out.degree = std::clamp(o.maxShDegree, 0, kMaxShDegree);
    out.convert = o.convertToEngineAxes;
    out.clean = o.dropInvalid;
    return out;
}

SplatImportResult read(SplatFormat format, std::string_view name, std::span<const uint8_t> bytes, const SplatImportOptions& options) {
    Taker taker{options};
    if (bytes.size() > kMost) {
        taker.result.error = "the scan is larger than 2 GB";
        return std::move(taker.result);
    }
    const ThreadMemory memory;
    const SplatSize size = nemi_fdg_splat_size(SplatKind(format), given(name), bytesOf(bytes), ask(options));
    SplatCloud& to = taker.lists;
    to.resize(uint32_t(size.count), uint8_t(size.degree));
    fl_arr_f32 numbers{};
    const int status = nemi_fdg_splat_read(
        SplatKind(format), given(name), bytesOf(bytes), ask(options), size.degree, list(to.position), list(to.scale), list(to.rotation),
        list(to.opacity), list(to.shDc), list(to.shRest), function<[](Taker& t, SplatAbout a) { t.start(a); }>(taker),
        function<[](Taker& t, fl_str path) { return bool(t.options.readBuffer && t.options.readBuffer(text(path), t.bytes) && t.bytes.size() <= kMost); }>(taker),
        function<[](Taker& t) { return given(t.bytes); }>(taker), function<[](Taker& t, fl_str s) { t.result.warnings.push_back(text(s)); }>(taker),
        function<[](Taker& t, Row c) { t.result.chunks.push_back(chunkOf(c)); }>(taker), &numbers);
    return taker.end(status, numbers);
}

} // namespace

const char* splatFormatName(SplatFormat f) {
    constexpr const char* names[] = {"unknown", "ply", "splat", "spz", "aspl", "gltf"};
    return size_t(f) < std::size(names) ? names[size_t(f)] : names[0];
}

bool isGaussianSplatPly(std::span<const uint8_t> bytes) {
    const ThreadMemory memory;
    return bytes.size() <= kMost && nemi_fdg_splat_in_ply(bytesOf(bytes));
}

SplatFormat detectSplatFormat(std::string_view fileName, std::span<const uint8_t> bytes) {
    const ThreadMemory memory;
    return bytes.size() <= kMost ? SplatFormat(nemi_fdg_splat_kind(given(fileName), bytesOf(bytes))) : SplatFormat::Unknown;
}

SplatImportResult decodeSplatPly(std::span<const uint8_t> bytes, const SplatImportOptions& options) { return read(SplatFormat::Ply, {}, bytes, options); }
SplatImportResult decodeDotSplat(std::span<const uint8_t> bytes, const SplatImportOptions& options) { return read(SplatFormat::DotSplat, {}, bytes, options); }
SplatImportResult decodeSplatGltf(std::span<const uint8_t> bytes, const SplatImportOptions& options) { return read(SplatFormat::Gltf, {}, bytes, options); }
SplatImportResult decodeSpz(std::span<const uint8_t> bytes, const SplatImportOptions& options) { return read(SplatFormat::Spz, {}, bytes, options); }
SplatImportResult decodeSplatAspl(std::span<const uint8_t> bytes, const SplatImportOptions& options) { return read(SplatFormat::Aspl, {}, bytes, options); }

SplatImportResult importSplats(std::string_view fileName, std::span<const uint8_t> bytes, const SplatImportOptions& options) {
    return read(SplatFormat::Unknown, fileName, bytes, options);
}

std::optional<SplatImportResult> streamSplatAspl(uint64_t fileBytes, const SplatRangeRead& readRange, const SplatImportOptions& options,
                                                 const SplatPageReady& firstPage, uint32_t chunksPerPage) {
    Taker taker{options};
    taker.range = &readRange;
    taker.ready = &firstPage;
    if (!readRange || fileBytes > uint64_t(INT64_MAX) || chunksPerPage > 4096) {
        taker.result.error = "cannot read .aspl header or invalid page size";
        return std::move(taker.result);
    }
    // A point has fewer numbers than bytes in the file.
    if (firstPage) taker.room.resize(size_t(std::min<uint64_t>(fileBytes, uint64_t(chunksPerPage) * kSplatChunkSize * (14 + 45))));
    const ThreadMemory memory;
    fl_arr_f32 numbers{};
    const int status = nemi_fdg_splat_stream(
        int64_t(fileBytes), ask(options), int32_t(chunksPerPage), function<[](Taker& t, SplatAbout a) { t.start(a); }>(taker), list(taker.room),
        function<[](Taker& t, int64_t at, int32_t count) { return t.load(at, count); }>(taker), function<[](Taker& t) { return given(t.bytes); }>(taker),
        function<[](Taker& t, fl_str s) { t.result.warnings.push_back(text(s)); }>(taker), function<[](Taker& t, Row c) { t.result.chunks.push_back(chunkOf(c)); }>(taker),
        function<[](Taker& t) { if (*t.ready) t.first(); }>(taker), &numbers);
    if (!status && !taker.error && !numbers.len) return std::nullopt;
    return taker.end(status, numbers);
}

bool writeSplatAspl(const SplatCloud& c, std::vector<uint8_t>& out, std::string* error, const SplatAsplWriteOptions& options) {
    const auto fail = [&](std::string why) {
        if (error) *error = std::move(why);
        return false;
    };
    if (!c.sizesConsistent() || !c.count) return fail("cloud is empty or inconsistent");
    if (c.count > kMaxSplatsPerCloud) return fail("the cloud is too large for one .aspl file");
    const ThreadMemory memory;
    fl_str file{};
    if (nemi_fdg_splat_write(int32_t(c.count), c.shDegree, c.antialiased, list(c.position), list(c.scale), list(c.rotation), list(c.opacity), list(c.shDc),
                             list(c.shRest), options.compress ? std::clamp(options.zstdLevel, 1, 9) : 0, &file))
        return fail(nemi_fdg_error());
    out.assign(file.ptr, file.ptr + file.len);
    return true;
}

SplatChunkOrder buildSplatChunkOrder(const SplatCloud& c) {
    SplatChunkOrder out;
    out.order.resize(c.count);
    out.chunks.resize((size_t(c.count) + kSplatChunkSize - 1) / kSplatChunkSize);
    const ThreadMemory memory;
    nemi_fdg_splat_arrange(list(c.position), list(c.scale), list(c.opacity), view(std::span<const uint32_t>(out.order)),
                           {reinterpret_cast<Row*>(out.chunks.data()), int64_t(out.chunks.size())});
    return out;
}

void reflectAxes(SplatCloud& c, std::array<float, 3> f) {
    const ThreadMemory memory;
    nemi_fdg_splat_mirror(c.shDegree, {f[0], f[1], f[2]}, list(c.position), list(c.rotation), list(c.shRest));
}

void canonicaliseRotations(SplatCloud& c) {
    const ThreadMemory memory;
    nemi_fdg_splat_turns(list(c.rotation));
}

uint32_t dropInvalidSplats(SplatCloud& c) {
    const ThreadMemory memory;
    const uint32_t was = c.count;
    keep(c, uint32_t(nemi_fdg_splat_drop(int32_t(was), c.shDegree, list(c.position), list(c.scale), list(c.rotation), list(c.opacity), list(c.shDc), list(c.shRest))));
    return was - c.count;
}

bool prepareSplatConversion(SplatImportResult& scan, const SplatConvertOptions& options, std::string& error) {
    auto& c = scan.cloud;
    if (!scan.ok || !c.count || !c.sizesConsistent()) {
        error = "expected a loaded scan";
        return false;
    }
    if (!options.active()) return true;
    SplatEdit e{};
    const auto& box = options.crop;
    e.low = {box.lo[0], box.lo[1], box.lo[2]};
    e.high = {box.hi[0], box.hi[1], box.hi[2]};
    e.boxed = box.valid;
    e.cover = options.minOpacity;
    e.size = options.scale;
    e.grounded = options.alignGround;
    const ThreadMemory memory;
    int32_t gone = 0;
    if (nemi_fdg_splat_edit(int32_t(c.count), c.shDegree, list(c.position), list(c.scale), list(c.rotation), list(c.opacity), list(c.shDc), list(c.shRest), e, &gone)) {
        error = nemi_fdg_error();
        return false;
    }
    scan.chunks.clear();
    scan.dropped += uint32_t(gone);
    keep(c, c.count - uint32_t(gone));
    return true;
}

} // namespace nemi::render::splat
