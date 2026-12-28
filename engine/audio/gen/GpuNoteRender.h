// Sound generation: GPU twin of the note renderer (NoteRender.h / NoteRenderMath.h), Vulkan / GLES 3.1 / Metal from
// one kernel body. One thread per output frame: it walks the notes of its 256-frame block in the CPU's CSR order and
// evaluates the same closed-form voice (phase, pitch drop, vibrato, ADSR, additive partials, hashed noise).
//
// Check: Tolerance (presentation audio, never simulation state). The integer parts (block lists, spans, noise hash)
// are bit-identical; the float parts differ only by the GPU math library (sin, cos, exp) and contraction. Stated
// bound, per stem before the mix gain: max |gpu - cpu| <= 2e-3 and PSNR >= 70 dB against the stem's peak (fixture
// tests/render/compute_gpu_audio_fixture.h; measured values are printed by the fixture and recorded in the handoff).
// Large scores are dispatched in chunks of at most kMaxGpuQueryEntries frames (`first`).
#pragma once
#include "NoteRenderMath.h"
#include "engine/compute/shaders/generated/note_voices.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>
#include <vector>

namespace nemi::audio::gen {

struct alignas(16) GpuNote {
    std::array<uint32_t, 4> a{};   // start, gate, instrument, seed
    std::array<float, 3> b{};      // freq, velocity, pan
    uint32_t increment{};          // unsigned turns per frame, scaled by 2^32
};
static_assert(sizeof(GpuNote) == 32);

struct alignas(16) GpuNoteRenderParams {
    std::array<uint32_t, 4> info{};   // first frame of this dispatch, total frames, blocks, threads
    std::array<float, 4> values{};    // sample rate
};

// Everything the kernel reads, packed from a Score (identical integers to the CPU: noteSpan, bucketNotes).
struct GpuScorePack {
    std::vector<GpuNote> notes;
    std::vector<uint32_t> spans;
    std::vector<PackedInstrument> instruments;
    std::vector<uint32_t> offsets, blockNotes;
};
inline GpuScorePack gpuPackScore(const Score& s) {
    GpuScorePack p;
    p.notes.reserve(s.notes.size());
    p.spans.reserve(s.notes.size());
    for (const auto& n : s.notes) {
        GpuNote g;
        g.a = {n.start, n.gate, n.instrument, n.seed};
        g.b = {n.freq, n.velocity, n.pan};
        g.increment = math::phaseIncrement(n.freq, s.sampleRate);
        p.notes.push_back(g);
        p.spans.push_back(noteSpan(s, n));
    }
    for (const auto& in : s.instruments) p.instruments.push_back(packInstrument(in));
    NoteBlocks b = bucketNotes(s);
    p.offsets = std::move(b.offsets);
    p.blockNotes = std::move(b.notes);
    if (p.notes.empty()) { p.notes.push_back({}); p.spans.push_back(0); }      // buffers are never empty
    if (p.blockNotes.empty()) p.blockNotes.push_back(0);
    return p;
}

// Four contiguous vectors follow the three instrument parameter vectors.
static_assert(kMaxHarmonics == 16 && sizeof(PackedInstrument) == 7 * 16);

static_assert(kNoteBlockFrames == 256, "the kernel divides by 256");

class GpuNoteRender {
    spatial::GpuKernelSet set_;
public:
    static constexpr uint32_t kBuffers = 6;
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, kBuffers); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::note_voices::render()}, "GPU note render");
    }
    // Renders frames [first, first + count) of a score with `frames` frames into `out` (vec2 per frame, frames long).
    bool render(gfx::Device& d, gfx::BufferHandle notes, gfx::BufferHandle spans, gfx::BufferHandle instruments, gfx::BufferHandle offsets,
                gfx::BufferHandle blockNotes, gfx::BufferHandle out, uint32_t frames, uint32_t blocks, int sampleRate, uint32_t first, uint32_t count) {
        if (!set_.ready(d) || !d.frameSerial() || !count || count > spatial::kMaxGpuQueryEntries || frames == 0 || frames > kMaxScoreFrames ||
            first >= frames || count > frames - first || sampleRate < 8000 || sampleRate > 96000 ||
            !spatial::gpuBuffersDistinct({notes, spans, instruments, offsets, blockNotes, out}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, out, size_t(frames) * 8) || !bufferFits(d, offsets, size_t(blocks + 1) * 4)) return false;
        GpuNoteRenderParams p;
        p.info = {first, frames, blocks, count};
        p.values = {float(sampleRate), 0, 0, 0};
        return set_.encode(d, 0, {notes, spans, instruments, offsets, blockNotes, out}, &p, sizeof p, count);
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::audio::gen
