// The codecs of Windows (engine/video/windows) against played transforms of Media Foundation: what they are told about the stream, the
// samples that reach them, pictures and sound that come back in every way that Windows allows, and every call that may fail. The sums are
// those of the C++ that the Fledge code took the place of.
#include "engine/video/CodecConfig.h"
#include "engine/video/VideoCodecPlatform.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mfapi.h>
#include <mferror.h>
#include <mfidl.h>
#include <mftransform.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>

using namespace nemi::video;

namespace {

uint64_t g_sum;
int g_living, g_failAt, g_calls;
uint32_t g_random;
bool g_say;

void add(const void* data, size_t n) {
    for (size_t i = 0; i < n; ++i) g_sum = (g_sum ^ static_cast<const uint8_t*>(data)[i]) * 0x100000001b3ull;
}
void add(int64_t v) {
    if (g_say) std::printf(" %lld", static_cast<long long>(v));
    add(&v, sizeof v);
}
void step(const char* name) {
    if (g_say) std::printf("\n%s", name);
    add(name, std::strlen(name));
}
uint32_t chance(uint32_t n) {
    g_random = g_random * 1664525u + 1013904223u;
    return (g_random >> 8) % n;
}
bool fails() { return ++g_calls == g_failAt; }

void addKind(IMFAttributes* a) {
    UINT32 n = 0;
    a->GetCount(&n);
    std::vector<std::pair<std::vector<uint8_t>, int64_t>> rows;
    for (UINT32 i = 0; i < n; ++i) {
        GUID key;
        PROPVARIANT v;
        PropVariantInit(&v);
        a->GetItemByIndex(i, &key, &v);
        std::vector<uint8_t> row(reinterpret_cast<uint8_t*>(&key), reinterpret_cast<uint8_t*>(&key) + 16);
        int64_t number = 0;
        if (v.vt == VT_UI4) number = v.ulVal;
        if (v.vt == VT_UI8) number = int64_t(v.uhVal.QuadPart);
        if (v.vt == VT_CLSID) row.insert(row.end(), reinterpret_cast<uint8_t*>(v.puuid), reinterpret_cast<uint8_t*>(v.puuid) + 16);
        if (v.vt == (VT_VECTOR | VT_UI1)) row.insert(row.end(), v.caub.pElems, v.caub.pElems + v.caub.cElems);
        rows.push_back({row, number * 100 + v.vt});
        PropVariantClear(&v);
    }
    std::sort(rows.begin(), rows.end());
    for (const auto& [row, number] : rows) add(row.data(), row.size()), add(number);
}

// What the played codec is: which failures and answers it has comes from g_random.
struct Played final : IMFTransform {
    LONG refs = 1;
    GUID category;
    bool video, encoder, provides, aperture, stride, ranged, header;
    int width = 0, height = 0, padX = 0, padY = 0, changes = 0;
    std::deque<std::pair<LONGLONG, LONGLONG>> ready;
    IMFAttributes* own = nullptr;

    explicit Played(const GUID& c) : category(c) {
        ++g_living;
        video = c == MFT_CATEGORY_VIDEO_DECODER || c == MFT_CATEGORY_VIDEO_ENCODER;
        encoder = c == MFT_CATEGORY_VIDEO_ENCODER || c == MFT_CATEGORY_AUDIO_ENCODER;
        provides = chance(2); aperture = chance(2); stride = chance(2); ranged = chance(2); header = chance(2);
        padX = int(chance(3)) * 16; padY = int(chance(3)) * 2;
        MFCreateAttributes(&own, 1);
    }
    ~Played() { own->Release(); --g_living; }

    STDMETHODIMP QueryInterface(REFIID id, void** out) override {
        if (id == __uuidof(IUnknown) || id == __uuidof(IMFTransform)) { *out = this; AddRef(); return S_OK; }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ULONG(++refs); }
    STDMETHODIMP_(ULONG) Release() override {
        const LONG left = --refs;
        if (!left) delete this;
        return ULONG(left);
    }
    STDMETHODIMP GetStreamLimits(DWORD*, DWORD*, DWORD*, DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP GetStreamCount(DWORD* in, DWORD* out) override { *in = *out = 1; return S_OK; }
    STDMETHODIMP GetStreamIDs(DWORD, DWORD*, DWORD, DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP GetInputStreamInfo(DWORD, MFT_INPUT_STREAM_INFO*) override { return E_NOTIMPL; }
    STDMETHODIMP GetOutputStreamInfo(DWORD, MFT_OUTPUT_STREAM_INFO* info) override {
        if (fails()) return E_FAIL;
        *info = {provides ? DWORD(chance(2) ? MFT_OUTPUT_STREAM_PROVIDES_SAMPLES : MFT_OUTPUT_STREAM_CAN_PROVIDE_SAMPLES) : 0, chance(2) ? DWORD(300000) : 0, 0};
        return S_OK;
    }
    STDMETHODIMP GetAttributes(IMFAttributes** out) override {
        if (fails()) return E_NOTIMPL;
        *out = own;
        own->AddRef();
        return S_OK;
    }
    STDMETHODIMP GetInputStreamAttributes(DWORD, IMFAttributes**) override { return E_NOTIMPL; }
    STDMETHODIMP GetOutputStreamAttributes(DWORD, IMFAttributes**) override { return E_NOTIMPL; }
    STDMETHODIMP DeleteInputStream(DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP AddInputStreams(DWORD, DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP GetInputAvailableType(DWORD, DWORD, IMFMediaType**) override { return E_NOTIMPL; }
    STDMETHODIMP GetOutputAvailableType(DWORD, DWORD i, IMFMediaType** out) override {
        if (fails()) return E_FAIL;
        const GUID offers[] = {video ? MFVideoFormat_YV12 : MFAudioFormat_PCM, video ? MFVideoFormat_NV12 : MFAudioFormat_Float};
        if (i >= 2) return MF_E_NO_MORE_TYPES;
        MFCreateMediaType(out);
        (*out)->SetGUID(MF_MT_SUBTYPE, offers[i]);
        if (video) {
            MFSetAttributeSize(*out, MF_MT_FRAME_SIZE, UINT32(width + padX), UINT32(height + padY));
            if (stride) (*out)->SetUINT32(MF_MT_DEFAULT_STRIDE, changes == 1 ? UINT32(-64) : UINT32(width + padX + 32));
            if (aperture) {
                MFVideoArea a{};
                a.OffsetX.value = SHORT(padX / 2); a.OffsetX.fract = 7; a.OffsetY.value = SHORT(padY / 2);
                a.Area = {width, height};
                (*out)->SetBlob(MF_MT_MINIMUM_DISPLAY_APERTURE, reinterpret_cast<UINT8*>(&a), sizeof a);
            }
            if (ranged) (*out)->SetUINT32(MF_MT_VIDEO_NOMINAL_RANGE, chance(2) ? MFNominalRange_0_255 : MFNominalRange_16_235);
        } else if (ranged) {
            (*out)->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, 48000);
            (*out)->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, aperture ? 2 : 0);
        }
        return S_OK;
    }
    STDMETHODIMP SetInputType(DWORD, IMFMediaType* kind, DWORD) override {
        if (fails()) return E_FAIL;
        step("input"); addKind(kind);
        UINT32 w = 0, h = 0;
        if (video && SUCCEEDED(MFGetAttributeSize(kind, MF_MT_FRAME_SIZE, &w, &h))) width = int(w), height = int(h);
        return S_OK;
    }
    STDMETHODIMP SetOutputType(DWORD, IMFMediaType* kind, DWORD) override {
        if (fails()) return E_FAIL;
        step("output"); addKind(kind);
        UINT32 profile = 0;
        if (video && encoder && stride && SUCCEEDED(kind->GetUINT32(MF_MT_MPEG2_PROFILE, &profile))) return MF_E_INVALIDMEDIATYPE;
        return S_OK;
    }
    STDMETHODIMP GetInputCurrentType(DWORD, IMFMediaType**) override { return E_NOTIMPL; }
    STDMETHODIMP GetOutputCurrentType(DWORD, IMFMediaType** out) override {
        if (fails()) return E_FAIL;
        step("own"); addKind(own);
        MFCreateMediaType(out);
        const uint8_t sets[] = {0, 0, 0, 1, 0x67, 100, 0, 31, 0xac, 0, 0, 1, 0x68, 0xee, 0x3c, 0x80};
        if (header) (*out)->SetBlob(MF_MT_MPEG_SEQUENCE_HEADER, sets, sizeof sets);
        return S_OK;
    }
    STDMETHODIMP GetInputStatus(DWORD, DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP GetOutputStatus(DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP SetOutputBounds(LONGLONG, LONGLONG) override { return E_NOTIMPL; }
    STDMETHODIMP ProcessEvent(DWORD, IMFMediaEvent*) override { return E_NOTIMPL; }
    STDMETHODIMP ProcessMessage(MFT_MESSAGE_TYPE m, ULONG_PTR p) override {
        step("message"); add(int64_t(m)); add(int64_t(p));
        if (m == MFT_MESSAGE_COMMAND_FLUSH) ready.clear();
        return S_OK;
    }
    STDMETHODIMP ProcessInput(DWORD, IMFSample* s, DWORD) override {
        if (fails()) return E_FAIL;
        if (ready.size() >= 3) { step("full"); return MF_E_NOTACCEPTING; }
        step("sample");
        LONGLONG time = -1, length = -1;
        UINT32 clean = 7;
        s->GetSampleTime(&time);
        s->GetSampleDuration(&length);
        s->GetUINT32(MFSampleExtension_CleanPoint, &clean);
        add(time); add(length); add(int64_t(clean));
        IMFMediaBuffer* b = nullptr;
        s->ConvertToContiguousBuffer(&b);
        BYTE* data;
        DWORD size;
        b->Lock(&data, nullptr, &size);
        add(int64_t(size)); add(data, size);
        b->Unlock();
        b->Release();
        ready.push_back({time, length});
        return S_OK;
    }
    STDMETHODIMP ProcessOutput(DWORD, DWORD, MFT_OUTPUT_DATA_BUFFER* o, DWORD* status) override {
        *status = 0;
        if (fails()) return E_FAIL;
        if (ready.empty() || chance(4) == 0) return MF_E_TRANSFORM_NEED_MORE_INPUT;
        if (changes < 2 && chance(3) == 0) { ++changes; padY += 2; return MF_E_TRANSFORM_STREAM_CHANGE; }
        if (chance(5) == 0) MFCreateCollection(&o->pEvents);
        IMFSample* s = o->pSample;
        IMFMediaBuffer* b = nullptr;
        size_t size = 0;
        std::vector<uint8_t> bytes;
        if (encoder && video) {
            const uint8_t whole[] = {0, 0, 0, 1, 0x67, 100, 0, 31, 0xac, 0, 0, 0, 1, 0x68, 0xee, 0x3c, 0x80, 0, 0, 1, 0x65};
            bytes.assign(whole, whole + sizeof whole);
            if (chance(8) == 0) bytes.clear();
        }
        if (!encoder && video) {
            const int row = stride && changes != 1 ? width + padX + 32 : width + padX, rows = height + padY;
            size = size_t(row) * size_t(rows + (rows + 1) / 2);
            if (chance(12) == 0) size -= 1;
        } else {
            size = bytes.size() + chance(200) * 4 + (video ? 0 : chance(2));
        }
        while (bytes.size() < size) bytes.push_back(uint8_t(chance(256)));
        if (provides) {
            if (chance(15) == 0) { ready.pop_front(); return S_OK; }   // no sample at all
            MFCreateSample(&s);
            MFCreateMemoryBuffer(DWORD(bytes.size()), &b);
            s->AddBuffer(b);
            o->pSample = s;
        } else {
            s->GetBufferByIndex(0, &b);
        }
        BYTE* data;
        b->Lock(&data, nullptr, nullptr);
        std::memcpy(data, bytes.data(), bytes.size());
        b->Unlock();
        b->SetCurrentLength(DWORD(bytes.size()));
        b->Release();
        if (chance(6)) s->SetSampleTime(ready.front().first);
        if (chance(6)) s->SetSampleDuration(ready.front().second);
        if (chance(2)) s->SetUINT64(MFSampleExtension_DecodeTimestamp, UINT64(ready.front().first - 400000));
        if (chance(2)) s->SetUINT32(MFSampleExtension_CleanPoint, chance(2));
        ready.pop_front();
        return S_OK;
    }
};

struct Factory final : IClassFactory {
    GUID category;
    explicit Factory(const GUID& c) : category(c) {}
    STDMETHODIMP QueryInterface(REFIID id, void** out) override {
        if (id == __uuidof(IUnknown) || id == __uuidof(IClassFactory)) { *out = this; return S_OK; }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return 2; }
    STDMETHODIMP_(ULONG) Release() override { return 1; }
    STDMETHODIMP CreateInstance(IUnknown*, REFIID id, void** out) override {
        *out = nullptr;
        if (fails()) return E_FAIL;
        Played* p = new Played(category);
        const HRESULT hr = p->QueryInterface(id, out);
        p->Release();
        return hr;
    }
    STDMETHODIMP LockServer(BOOL) override { return S_OK; }
};

void add(const std::vector<VideoFrame>& frames) {
    for (const VideoFrame& f : frames) {
        step("frame");
        add(f.ptsUs); add(f.durationUs); add(int64_t(f.width)); add(int64_t(f.height));
        add(int64_t(f.yuv.colorSpace.range)); add(int64_t(f.yuv.colorSpace.matrix));
        add(f.yuv.y.data(), f.yuv.y.size()); add(f.yuv.u.data(), f.yuv.u.size());
    }
}
void add(const std::vector<EncodedSample>& samples) {
    for (const EncodedSample& s : samples) {
        step("encoded");
        add(s.ptsUs); add(s.dtsUs); add(s.durationUs); add(int64_t(s.sync)); add(int64_t(s.data.size())); add(s.data.data(), s.data.size());
    }
}

void decodePictures(bool hevc) {
    nemi::video::Track t;
    t.codec = hevc ? Codec::Hevc : Codec::H264;
    t.width = 64 + 2 * chance(40);
    t.height = 32 + 2 * chance(20);
    ParameterSets ps;
    ps.sps = {{0x67, 100, 0, 31, 0xac, 0xd9, 0x40, 0x50, 0x05, 0xbb, 0x01, 0x10}};
    ps.pps = {{0x68, 0xee, 0x3c, 0x80}};
    t.codecConfig = makeAvcC(ps);
    if (hevc) {
        t.codecConfig.assign(23, 0);
        t.codecConfig[0] = 1; t.codecConfig[21] = 3; t.codecConfig[22] = 3;
        for (const uint8_t kind : {uint8_t(32), uint8_t(33), uint8_t(34)}) {
            const uint8_t nal[] = {uint8_t(0x80 | kind), 0, 1, 0, 4, uint8_t(kind << 1), 1, 5, 6};
            t.codecConfig.insert(t.codecConfig.end(), nal, nal + sizeof nal);
        }
    }
    const auto d = windowsVideoDecoder(t);
    step("open"); add(int64_t(d != nullptr));
    if (!d) return;
    for (int i = 0; i < 12; ++i) {
        std::vector<uint8_t> sample = {0, 0, 0, uint8_t(5 + chance(9)), uint8_t(hevc ? (chance(2) ? 0x26 : 0x02) : (chance(2) ? 0x65 : 0x41))};
        while (sample.size() < size_t(sample[3]) + 4) sample.push_back(uint8_t(chance(256)));
        if (chance(15) == 0) sample.pop_back();
        std::vector<VideoFrame> out;
        const bool ok = d->decode(sample, i * 16667 - 5000, 16667, out);
        step("decode"); add(int64_t(ok)); add(out);
        if (chance(9) == 0) d->reset();
    }
    std::vector<VideoFrame> out;
    d->flush(out);
    step("flush"); add(out);
}

void decodeSound() {
    nemi::video::Track t;
    t.codec = Codec::Aac;
    t.channels = 1;
    t.codecConfig = makeAudioSpecificConfig(2, 44100, int(chance(3)));
    const auto d = windowsAudioDecoder(t);
    step("open"); add(int64_t(d != nullptr));
    if (!d) return;
    for (int i = 0; i < 12; ++i) {
        std::vector<uint8_t> sample(1 + chance(300));
        for (uint8_t& b : sample) b = uint8_t(chance(256));
        std::vector<AudioBlock> out;
        const bool ok = d->decode(sample, i * 23220, out);
        step("decode"); add(int64_t(ok));
        for (const AudioBlock& b : out) {
            step("block");
            add(b.ptsUs); add(int64_t(b.sampleRate)); add(int64_t(b.channels)); add(b.samples.data(), b.samples.size() * 4);
        }
        if (chance(9) == 0) d->reset();
    }
}

void encodePictures() {
    const auto e = windowsVideoEncoder(Codec::H264);
    VideoEncoderConfig c;
    c.width = int(32 + 2 * chance(30)); c.height = int(16 + 2 * chance(20));
    c.fpsNum = int(chance(3)) * 30; c.fpsDen = int(chance(3)); c.bitrateKbps = int(chance(9000)); c.keyframeInterval = int(chance(90));
    const bool begun = e->begin(c);
    step("begin"); add(int64_t(begun));
    if (!begun) return;
    for (int i = 0; i < 12; ++i) {
        VideoFrame f;
        f.width = c.width + (chance(15) == 0 ? 2 : 0); f.height = c.height;
        f.ptsUs = i * 33333;
        if (chance(3)) {
            f.layout = PixelLayout::Nv12;
            f.yuv = YuvImage::allocate(f.width, f.height, YuvLayout::Nv12, {});
            for (uint8_t& b : f.yuv.y) b = uint8_t(chance(256));
            for (uint8_t& b : f.yuv.u) b = uint8_t(chance(256));
        } else {
            f.rgba.resize(size_t(f.width) * size_t(f.height));
            for (uint32_t& p : f.rgba) p = chance(1 << 24);
        }
        std::vector<EncodedSample> out;
        const bool ok = e->encode(f, out);
        step("encode"); add(int64_t(ok)); add(out);
    }
    std::vector<EncodedSample> out;
    const bool ok = e->finish(out);
    step("finish"); add(int64_t(ok)); add(out);
    const auto config = e->codecConfig();
    add(config.data(), config.size());
}

void encodeSound() {
    const auto e = windowsAudioEncoder(Codec::Aac);
    const auto channels = uint16_t(1 + chance(2));
    const bool begun = e->begin(chance(2) ? 48000 : 44100, channels);
    step("begin"); add(int64_t(begun));
    if (!begun) return;
    for (int i = 0; i < 12; ++i) {
        std::vector<float> in(chance(600) * channels + (chance(9) == 0 ? 1 : 0));
        for (float& v : in) {
            v = (float(chance(1 << 16)) - 32768.f) / 30000.f;
            if (chance(20) == 0) v = (float(chance(2000)) + .5f) / 32767.f * (chance(2) ? 1.f : -1.f);
        }
        std::vector<EncodedSample> out;
        const bool ok = e->encode(in, out);
        step("encode"); add(int64_t(ok)); add(out);
    }
    std::vector<EncodedSample> out;
    const bool ok = e->finish(out);
    step("finish"); add(int64_t(ok)); add(out);
}

} // namespace

int main(int argc, char** argv) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(MFStartup(MF_VERSION, MFSTARTUP_LITE))) {
        std::puts("no Media Foundation here");
        return 0;
    }
    static Factory factories[] = {Factory(MFT_CATEGORY_VIDEO_DECODER), Factory(MFT_CATEGORY_AUDIO_DECODER), Factory(MFT_CATEGORY_VIDEO_ENCODER), Factory(MFT_CATEGORY_AUDIO_ENCODER)};
    MFT_REGISTER_TYPE_INFO pictures[] = {{MFMediaType_Video, MFVideoFormat_H264}, {MFMediaType_Video, MFVideoFormat_HEVC}}, sound[] = {{MFMediaType_Audio, MFAudioFormat_AAC}};
    MFTRegisterLocal(&factories[0], MFT_CATEGORY_VIDEO_DECODER, L"played", 0, 2, pictures, 0, nullptr);
    MFTRegisterLocal(&factories[1], MFT_CATEGORY_AUDIO_DECODER, L"played", 0, 1, sound, 0, nullptr);
    MFTRegisterLocal(&factories[2], MFT_CATEGORY_VIDEO_ENCODER, L"played", 0, 0, nullptr, 1, pictures);
    MFTRegisterLocal(&factories[3], MFT_CATEGORY_AUDIO_ENCODER, L"played", 0, 0, nullptr, 1, sound);

    struct Part { const char* name; void (*run)(); uint64_t want; };
    const Part parts[] = {{"h264", [] { decodePictures(false); }, 0xc3fa8dbd4535c370}, {"hevc", [] { decodePictures(true); }, 0x1d8c37580f6daef0}, {"aac", decodeSound, 0x70da21a61c301d84},
                          {"to h264", encodePictures, 0xa2d25d95aab86dfb}, {"to aac", encodeSound, 0x238da190374b9504}};
    int bad = 0;
    const int only = argc > 1 ? std::atoi(argv[1]) : -1;
    g_say = argc > 1;
    for (const Part& part : parts) {
        uint64_t all = 0xcbf29ce484222325ull;
        for (int round = 0; round < 400; ++round) {
            if (g_say && only != round) continue;
            g_sum = 0xcbf29ce484222325ull;
            g_random = uint32_t(round) * 7919u + 17u;
            g_calls = 0;
            g_failAt = round % 2 ? 1 + (round / 2) % 60 : 0;
            part.run();
            if (g_living) std::printf("%s round %d: %d transforms are left\n", part.name, round, g_living), bad = 1, g_living = 0;
            all = (all ^ g_sum) * 0x100000001b3ull;
            if (argc > 1 && only == round) std::printf("\n%s round %d 0x%016llx\n", part.name, round, static_cast<unsigned long long>(g_sum));
        }
        if (!g_say && all != part.want) std::printf("%s 0x%016llx\n", part.name, static_cast<unsigned long long>(all)), bad = 1;
    }
    MFShutdown();
    CoUninitialize();
    return bad;
}
