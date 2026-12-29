// The sounds of a game in a build (apps/editor/fledge/AudioBank.h).
#include "apps/editor/fledge/AudioBank.h"
#include <cstdio>
#include <stdexcept>
using namespace nemi::fledge;

static int failed = 0;
static void check(bool ok, const char* what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failed;
}

int main() {
    const std::string bank = R"({"build":{"web":{"sounds":"pcm","maxRate":22050}},"sounds":{"rain":{"file":"rain.wav","bus":"ambient","loop":true},
        "click":{"file":"click.wav","bus":"ui","compress":"vorbis","quality":3},"tune":{"file":"rain.wav","bus":"music"}},
        "music":{"calm":{"files":["calm.wav",{"file":"b/calm.wav","volume":0.50}],"layers":["drums.wav"]}}})";
    const AudioChoice c = audioChoice(bank, "web");
    check(c.sounds == 1 && c.music == 3 && c.musicQuality == 0.25f && c.maxRate == 22050 && c.mono == 1, "choice");
    const AudioPlan p = audioPlan(bank, c);
    check(p.paths == std::vector<std::string>{"b/calm.wav", "calm.wav", "click.wav", "drums.wav", "rain.wav"} && p.files.size() == 5, "paths");
    check(p.files[2].codec == 3 && p.files[2].forced == 1 && p.files[2].quality == 1.0f && p.files[2].mono == 0, "a sound with its own codec");
    check(p.files[4].codec == 1 && p.files[4].longCodec == 3 && p.files[4].mono == 1 && p.files[4].repeats == 1, "the first entry of a file counts");
    check(p.warnings == std::vector<std::string>{"sound 'tune': 'rain.wav' is shared with another entry; the first one's settings are used"}, "warning");
    check(bankWithNames(R"({"music":{"calm":["a.wav",{"file":"b.wav","volume":0.50}]}})", {{"b.wav", "b.ogg"}}) ==
              "{\n  \"music\": {\n    \"calm\": [\n      \"a.wav\",\n      {\"file\": \"b.ogg\", \"volume\": 0.50}\n    ]\n  }\n}", "new names");
    check(audioFileName("a.b/hit", 3, false) == "a.b/hit.ogg" && audioFileName("hit.flac", 2, true) == "hit.adpcm.wav", "names of files");
    check(isLossyAudio("a.Mp3", "") && isLossyAudio("a", "OggS...") && !isLossyAudio("a.wav", "RIFF"), "lossy files");
    check(audioReport({{"a.wav"}, {"a.ogg"}, {audioLabel(3, 0.125f, true, 32000)}, {2097152, 1025}, {"x"}}) ==
              "  a.wav -> a.ogg [vorbis q0.12, моно, 32 кГц] 2.0 МБ -> 2 КБ\n  звук всего: 2.0 МБ -> 2 КБ\n  предупреждение: x\n", "report");
    try {
        audioChoice(R"({"build":{"web":{"sound":"pcm"}}})", "web");
        check(false, "an unknown key");
    } catch (const std::runtime_error&) {}
    std::printf("audio bank: %d failed\n", failed);
    return failed != 0;
}
