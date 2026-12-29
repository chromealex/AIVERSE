// The code of engine/audio/gen/SoundDescribe.h and MusicCompose.h is Fledge (sound_words.fdg, music.fdg).
#include "engine/fledge/Call.h"
#include "engine/audio/gen/MusicCompose.h"
#include "engine/audio/gen/SoundDescribe.h"

namespace nemi::audio::gen {
using namespace nemi::fledge::detail;

namespace {
// The words after the first `skip`: `known` that were understood, then those that were not.
void part(const std::vector<std::string>& all, size_t skip, size_t known, std::vector<std::string>& yes, std::vector<std::string>& no) {
    const auto middle = all.begin() + ptrdiff_t(skip + known);
    yes.assign(all.begin() + ptrdiff_t(skip), middle);
    no.assign(middle, all.end());
}
Numbers numbers(const MusicPlan& p) {
    Numbers n{};
    n.pace = p.bpm;
    n.beats = p.beatsPerBar;
    n.bars = p.bars;
    n.root = p.root;
    n.swing = p.swing;
    n.drums = p.drums;
    return n;
}
}

std::vector<std::string> describeWords(const std::string& text) {
    const ThreadMemory memory;
    return texts(nemi_fdg_sound_words(given(text)));
}

std::vector<std::string> effectArchetypes() {
    const ThreadMemory memory;
    return texts(nemi_fdg_sound_shapes());
}

EffectRecipe describeEffect(const std::string& text, uint32_t seed, int variation, float duration) {
    EffectRecipe out;
    out.layers.resize(32);
    std::vector<uint32_t> counts(3);
    const ThreadMemory memory;
    const auto names = texts(nemi_fdg_sound_describe(given(text), seed, variation, duration, view(counts), items(std::span(out.layers))));
    out.layers.resize(counts[0]);
    out.archetype = names[0];
    out.loop = counts[2] != 0;
    part(names, 1, counts[1], out.matched, out.ignored);
    return out;
}

std::vector<std::string> musicMoods() {
    const ThreadMemory memory;
    return texts(nemi_fdg_music_moods());
}

std::vector<std::string> musicStyles() {
    const ThreadMemory memory;
    return texts(nemi_fdg_music_styles());
}

MusicPlan planMusic(const SoundRequest& q) {
    Numbers n{};
    const ThreadMemory memory;
    const auto names = texts(nemi_fdg_music_plan(given(q.text), q.seed, q.duration, q.bpm, q.bars, q.beatsPerBar, given(q.key), given(q.scale), {&n, 1}));
    MusicPlan p;
    p.mood = names[0];
    p.style = names[1];
    p.scaleName = names[2];
    p.summary = names[3];
    p.bpm = n.pace;
    p.beatsPerBar = n.beats;
    p.bars = n.bars;
    p.root = n.root;
    p.swing = n.swing;
    p.drums = n.drums;
    part(names, 4, size_t(n.known), p.matched, p.ignored);
    return p;
}

MusicScore composeMusic(const MusicPlan& plan, uint32_t seed, int sampleRate) {
    Numbers n = numbers(plan);
    const ThreadMemory memory;
    std::vector<Note> notes(size_t(nemi_fdg_music_most({&n, 1})));
    std::vector<Instrument> tools(7);
    StemSize sizes[4]{};
    const auto names = texts(nemi_fdg_music_compose(given(plan.mood), given(plan.style), given(plan.scaleName), {&n, 1}, seed, sampleRate, {sizes, 4},
                                                    items(std::span(tools)), items(std::span(notes))));
    MusicScore out;
    out.loopFrames = uint32_t(nemi_fdg_music_length({&n, 1}, sampleRate));
    auto tool = tools.begin();
    auto note = notes.begin();
    for (size_t i = 0; i < names.size(); ++i) {
        Score s;
        s.sampleRate = sampleRate;
        s.frames = out.loopFrames + uint32_t(2.5 * sampleRate); // the last notes fade
        s.instruments.assign(tool, tool + sizes[i].tools);
        s.notes.assign(note, note + sizes[i].notes);
        tool += sizes[i].tools;
        note += sizes[i].notes;
        out.stems.push_back({names[i], sizes[i].intensity, std::move(s)});
    }
    return out;
}

} // namespace nemi::audio::gen
