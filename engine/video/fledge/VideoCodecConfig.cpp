// The code of engine/video/CodecConfig.h is Fledge (video_codec.fdg).
#include "engine/fledge/Call.h"
#include "engine/video/CodecConfig.h"
#include <algorithm>

namespace nemi::video {
using namespace nemi::fledge::detail;

namespace {
using Bytes = std::span<const uint8_t>;

Items all(Bytes b) { return items(b.size() > kMost ? Bytes() : b); }
template <class List> std::vector<uint8_t> bytes(const List& list) { return copiedAs<uint8_t>(list); }

bool parseSets(Bytes c, bool hevc, ParameterSets& out, std::string* error) {
    out = {};
    const ThreadMemory memory;
    const auto at = copiedAs<int32_t>(nemi_fdg_codec_sets(all(c), hevc));
    if (at[0] < 0) {
        if (error) *error = text(nemi_fdg_codec_refusal(at[0], hevc));
        return false;
    }
    out.nalLengthSize = at[0];
    for (size_t i = 1; i + 2 < at.size(); i += 3) {
        const auto set = c.subspan(size_t(at[i + 1]), size_t(at[i + 2]));
        std::vector<Nal>* const lists[] = {&out.sps, &out.pps, &out.vps, &out.sps, &out.pps, &out.sei, &out.sei};
        const int kinds[] = {7, 8, 32, 33, 34, 39, 40};
        for (size_t k = hevc ? 2 : 0; k < (hevc ? 7u : 2u); ++k)
            if (kinds[k] == at[i]) lists[k]->emplace_back(set.begin(), set.end());
    }
    return true;
}

bool parsePicture(Bytes nal, bool hevc, SpsInfo& o) {
    o = {};
    CodedPicture p{};
    const ThreadMemory memory;
    if (!nemi_fdg_codec_picture(all(nal), hevc, {&p, 1})) return false;
    o.width = p.width;
    o.height = p.height;
    o.codedWidth = p.coded_width;
    o.codedHeight = p.coded_height;
    o.profile = p.profile;
    o.level = p.level;
    o.chromaFormat = p.chroma;
    o.bitDepth = p.depth;
    o.colourDescription = p.coloured;
    o.fullRange = p.full;
    o.primaries = p.primaries;
    o.transfer = p.transfer;
    o.matrix = p.matrix;
    return true;
}

// The units that pairs of start and size name.
std::vector<Bytes> cut(Bytes d, const std::vector<uint32_t>& at, size_t first) {
    std::vector<Bytes> out;
    for (size_t i = first; i + 1 < at.size(); i += 2) out.push_back(d.subspan(at[i], at[i + 1]));
    return out;
}

void join(const std::vector<Nal>& nals, std::vector<uint8_t>& d, std::vector<uint32_t>& sizes) {
    for (const auto& n : nals) {
        d.insert(d.end(), n.begin(), n.end());
        sizes.push_back(uint32_t(n.size()));
    }
}
} // namespace

std::vector<uint8_t> unescapeRbsp(Bytes nal) {
    const ThreadMemory memory;
    return bytes(nemi_fdg_codec_plain(all(nal)));
}

bool parseAvcC(Bytes c, ParameterSets& out, std::string* error) { return parseSets(c, false, out, error); }
bool parseHvcC(Bytes c, ParameterSets& out, std::string* error) { return parseSets(c, true, out, error); }
bool parseH264Sps(Bytes nal, SpsInfo& o) { return parsePicture(nal, false, o); }
bool parseHevcSps(Bytes nal, SpsInfo& o) { return parsePicture(nal, true, o); }

std::vector<uint8_t> makeAvcC(const ParameterSets& ps) {
    std::vector<uint8_t> d;
    std::vector<uint32_t> sizes;
    join(ps.sps, d, sizes);
    join(ps.pps, d, sizes);
    const ThreadMemory memory;
    return bytes(nemi_fdg_codec_avc_record(all(d), view(sizes), int32_t(ps.sps.size())));
}

std::vector<uint8_t> lengthPrefixedFromAnnexB(Bytes stream, ParameterSets* take) {
    if (take) {
        for (const auto nal : splitAnnexB(stream)) {
            const int type = h264NalType(nal);
            if (type != 7 && type != 8) continue;
            auto& list = type == 7 ? take->sps : take->pps;
            Nal copy(nal.begin(), nal.end());
            if (std::find(list.begin(), list.end(), copy) == list.end()) list.push_back(std::move(copy));
        }
    }
    if (stream.size() > kMost / 2) return {};
    std::vector<uint8_t> out(stream.size() + stream.size() / 3 + 4);
    const ThreadMemory memory;
    out.resize(size_t(nemi_fdg_codec_to_picture(all(stream), take != nullptr, items(std::span(out)))));
    return out;
}

bool splitLengthPrefixed(Bytes s, int lengthSize, std::vector<Bytes>& nals) {
    const ThreadMemory memory;
    const auto at = copied(nemi_fdg_codec_units(all(s), lengthSize));
    nals = cut(s, at, 1);
    return at[0] != 0;
}

std::vector<Bytes> splitAnnexB(Bytes s) {
    const ThreadMemory memory;
    return cut(s, copied(nemi_fdg_codec_stream_units(all(s))), 0);
}

bool appendAnnexB(Bytes sample, int lengthSize, std::vector<uint8_t>& out, const ParameterSets* prefix) {
    const ThreadMemory memory;
    auto at = copied(nemi_fdg_codec_units(all(sample), lengthSize));
    if (at[0] == 0) return false;
    at.erase(at.begin());
    if (prefix) {
        const auto ps = annexBParameterSets(*prefix);
        out.insert(out.end(), ps.begin(), ps.end());
    }
    const auto more = nemi_fdg_codec_to_stream(all(sample), view(at));
    out.insert(out.end(), more.ptr, more.ptr + more.len);
    return true;
}

std::vector<uint8_t> annexB(const std::vector<Nal>& nals) {
    std::vector<uint8_t> d;
    std::vector<uint32_t> sizes, at;
    join(nals, d, sizes);
    uint32_t start = 0;
    for (const uint32_t n : sizes) {
        at.insert(at.end(), {start, n});
        start += n;
    }
    const ThreadMemory memory;
    return bytes(nemi_fdg_codec_to_stream(all(d), view(at)));
}

std::vector<uint8_t> annexBParameterSets(const ParameterSets& ps) {
    std::vector<Nal> every;
    for (const auto* list : {&ps.vps, &ps.sps, &ps.pps, &ps.sei}) every.insert(every.end(), list->begin(), list->end());
    return annexB(every);
}

bool isKeyframeSample(Bytes sample, int lengthSize, bool hevc) {
    const ThreadMemory memory;
    return nemi_fdg_codec_key(all(sample), lengthSize, hevc);
}

YuvColorSpace colorSpaceFor(const SpsInfo& s) {
    YuvColorSpace cs;
    cs.range = s.fullRange ? YuvRange::Full : YuvRange::Limited;
    const ThreadMemory memory;
    cs.matrix = nemi_fdg_codec_is_709(s.matrix, s.height) ? YuvMatrix::Bt709 : YuvMatrix::Bt601;
    return cs;
}

bool parseAudioSpecificConfig(Bytes asc, AacConfig& o) {
    o = {};
    AacSound a{};
    const ThreadMemory memory;
    if (!nemi_fdg_codec_aac(all(asc), {&a, 1})) return false;
    o = {a.kind, a.rate, a.channels};
    return true;
}

std::vector<uint8_t> makeAudioSpecificConfig(int objectType, int sampleRate, int channels) {
    const ThreadMemory memory;
    return bytes(nemi_fdg_codec_aac_record(objectType, sampleRate, channels));
}

std::string codecString(Codec codec, Bytes c) {
    if (codec != Codec::H264 && codec != Codec::Hevc) return {};
    const ThreadMemory memory;
    return text(nemi_fdg_codec_name(all(c), codec == Codec::Hevc));
}

std::vector<uint8_t> esdsDescriptor(Bytes asc) {
    const ThreadMemory memory;
    return bytes(nemi_fdg_codec_esds(all(asc)));
}

} // namespace nemi::video
