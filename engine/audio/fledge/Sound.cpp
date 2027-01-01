// The code of engine/audio/Synth.h and engine/audio/gen/NoteRender.h is Fledge (sound.fdg).
#include "engine/fledge/Call.h"
#include "engine/audio/Synth.h"
#include "engine/audio/gen/NoteRender.h"

namespace nemi::audio {
using namespace nemi::fledge::detail;

std::vector<int16_t> renderSynth(const std::vector<SynthLayer>& layers, int sampleRate, uint32_t seed) {
    const ThreadMemory memory;
    return copiedAs<int16_t>(nemi_fdg_sound_effect(items(std::span(layers)), sampleRate, seed));
}

namespace gen {
namespace {
Items tools(const Score& s) { return items(std::span(s.instruments)); }
Items notes(const Score& s) { return items(std::span(s.notes)); }
}

std::vector<uint32_t> noteSpans(const Score& s) {
    const ThreadMemory memory;
    return copied(nemi_fdg_notes_spans(tools(s), notes(s), s.frames, s.sampleRate));
}

NoteBlocks bucketNotes(const Score& s) {
    const ThreadMemory memory;
    const auto all = copied(nemi_fdg_notes_blocks(tools(s), notes(s), s.frames, s.sampleRate));
    const size_t offsets = (size_t(s.frames) + kNoteBlockFrames - 1) / kNoteBlockFrames + 1;
    if (all.size() < offsets) return {};
    return {{all.begin(), all.begin() + ptrdiff_t(offsets)}, {all.begin() + ptrdiff_t(offsets), all.end()}};
}

bool validateScore(const Score& s, std::string& error) {
    const ThreadMemory memory;
    const auto why = text(nemi_fdg_notes_refused(tools(s), notes(s), s.frames, s.sampleRate));
    if (why.empty()) return true;
    error = why;
    return false;
}

std::vector<float> renderFrames(const Score& s, const NoteBlocks& blocks, uint32_t first, uint32_t count) {
    std::string why;
    if (!validateScore(s, why) || first > s.frames || count > s.frames - first) return {};
    std::vector<uint32_t> index = blocks.offsets;
    index.insert(index.end(), blocks.notes.begin(), blocks.notes.end());
    std::vector<float> out(size_t(count) * 2);
    const ThreadMemory memory;
    nemi_fdg_notes_play(tools(s), notes(s), s.frames, s.sampleRate, view(index), int32_t(first), view(out));
    return out;
}

std::vector<float> renderScore(const Score& s, const NoteBlocks& blocks) { return renderFrames(s, blocks, 0, s.frames); }
std::vector<float> renderScore(const Score& s) {
    std::string why;
    return validateScore(s, why) ? renderScore(s, bucketNotes(s)) : std::vector<float>();
}

uint32_t phaseIncrement(float freq, int sampleRate) {
    const ThreadMemory memory;
    return uint32_t(nemi_fdg_note_turns(freq, sampleRate));
}

std::vector<PackedInstrument> packInstruments(const std::vector<Instrument>& list) {
    std::vector<PackedInstrument> out(list.size());
    const ThreadMemory memory;
    nemi_fdg_notes_pack(items(std::span(list)), {reinterpret_cast<float*>(out.data()), int64_t(out.size() * sizeof(PackedInstrument) / sizeof(float))});
    return out;
}

std::vector<float> foldLoop(const std::vector<float>& stereo, uint32_t loopFrames) {
    std::vector<float> out(size_t(loopFrames) * 2);
    const ThreadMemory memory;
    nemi_fdg_sound_fold(view(stereo), view(out));
    return out;
}

std::vector<int16_t> toPcm16(const std::vector<float>& stereo, float peak) {
    std::vector<int16_t> out(stereo.size());
    const ThreadMemory memory;
    nemi_fdg_sound_whole(view(stereo), peak, items(std::span(out)));
    return out;
}

std::string encodeWav(const std::vector<int16_t>& pcm, int channels, int sampleRate) {
    std::string out(44 + pcm.size() * 2, '\0');
    const ThreadMemory memory;
    nemi_fdg_sound_wav(items(std::span(pcm)), channels, sampleRate, items(std::span(out)));
    return out;
}

} // namespace gen
} // namespace nemi::audio
