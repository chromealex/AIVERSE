// Sound generation: the note renderer. Renders a score (notes played by instruments) into interleaved stereo float.
//
// Every voice is a closed-form function of the note's local sample index: oscillator phase, pitch drop, vibrato,
// envelope and noise are computed analytically (no running phase, no filter state). That makes each output frame
// independent of the others, so the same body runs on the CPU (engine/fledge/sound.fdg, the reference) and on the GPU
// (GpuNoteRender.h, one thread per frame) and the two agree within a stated tolerance.
//
// Notes are bucketed into blocks of kNoteBlockFrames frames (CSR: blockOffsets / blockNotes, in note order). Both
// sides sum the notes of a frame's block in that order, so they differ only by the float math library.
//
// Presentation only: audio never reaches the simulation, so this stays float in both numeric modes.
#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::audio::gen {

inline constexpr uint32_t kNoteBlockFrames = 256;
inline constexpr uint32_t kMaxInstruments = 32;
inline constexpr uint32_t kMaxHarmonics = 16;
inline constexpr uint32_t kMaxScoreFrames = 1u << 23;   // ~174 s at 48 kHz: frame index stays exact in float

// Timbre of a voice. All times in seconds.
struct Instrument {
    uint32_t harmonics = 1;      // additive partials 1..kMaxHarmonics (1 = pure sine)
    uint32_t oddOnly = 0;        // 1: only odd partials (square-like), 0: all (saw-like)
    float rolloff = 1;           // partial k has amplitude k^-rolloff: higher = darker
    float noise = 0;             // 0..1 mix of hashed white noise (drums, breath)
    float attack = 0.005f, decay = 0.1f, sustain = 0.7f, release = 0.1f;   // ADSR; sustain is a level 0..1
    float pitchDrop = 0;         // start at freq * (1 + pitchDrop) and fall to freq (kick, tom); 0 = off
    float dropTime = 0.05f;      // time constant of the pitch drop
    float vibratoRate = 0, vibratoDepth = 0;   // Hz, fraction of the frequency
    float volume = 1;
};

// One note. `start` and `gate` in frames; the voice sounds for gate + release.
struct Note {
    uint32_t start = 0;
    uint32_t gate = 0;
    uint32_t instrument = 0;
    uint32_t seed = 0;           // noise stream of this note
    float freq = 440;            // Hz
    float velocity = 1;          // 0..1
    float pan = 0;               // -1 left .. 1 right
};

struct Score {
    int sampleRate = 32000;
    uint32_t frames = 0;         // output length
    std::vector<Instrument> instruments;
    std::vector<Note> notes;
};

// Frames each note sounds for (gate + release, clipped to the score).
std::vector<uint32_t> noteSpans(const Score& s);

// CSR bucket of note indices per block of kNoteBlockFrames frames; notes listed in ascending index order.
struct NoteBlocks {
    std::vector<uint32_t> offsets;   // blocks + 1
    std::vector<uint32_t> notes;
};
NoteBlocks bucketNotes(const Score& s);

// False with a reason for a score the renderer refuses (too long, bad instrument index, too many partials).
bool validateScore(const Score& s, std::string& error);

// CPU reference: interleaved stereo float, frames * 2 values, not clipped.
std::vector<float> renderScore(const Score& s);
std::vector<float> renderScore(const Score& s, const NoteBlocks& blocks);

// Only `count` frames from `first` on; nothing for a range outside the score.
std::vector<float> renderFrames(const Score& s, const NoteBlocks& blocks, uint32_t first, uint32_t count);

// How far a note turns in a frame, where 2^32 is one turn. Products of it wrap, so late frames and the ends of chunks
// lose nothing. The error of the pitch is at most sampleRate / 2^33 Hz.
uint32_t phaseIncrement(float freq, int sampleRate);

// An Instrument as the kernel reads it (std430, 112 bytes). The strengths of the partials are computed once, 1 together
// and zero above the partial count, so both sides use the same bits.
struct alignas(16) PackedInstrument {
    std::array<float, 4> adsr{};      // attack, decay, sustain, release
    std::array<float, 4> motion{};    // pitchDrop, dropTime, vibratoRate, vibratoDepth
    std::array<float, 4> mix{};       // noise, volume, partial step (1 or 2), partial count
    std::array<float, 16> amps{};     // amplitude of partial k (index k - 1, step applied)
};
static_assert(sizeof(PackedInstrument) == 112);
std::vector<PackedInstrument> packInstruments(const std::vector<Instrument>& list);

// Adds everything after loopFrames to the start (seamless loop) and gives loopFrames * 2 values.
std::vector<float> foldLoop(const std::vector<float>& stereo, uint32_t loopFrames);

// Peak-normalise to `peak` (0 = leave) and convert to 16-bit interleaved PCM.
std::vector<int16_t> toPcm16(const std::vector<float>& stereo, float peak);

// 16-bit PCM WAV bytes (what the music streamer decodes; also what editor tools write to the project).
std::string encodeWav(const std::vector<int16_t>& pcm, int channels, int sampleRate);

} // namespace nemi::audio::gen
