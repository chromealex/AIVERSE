// What the operations speech_* of apps/editor/fledge/voice_ops.fdg need of the host: VOCE itself with the voices of a game (docs/speech.md).
#include "SoundGenOps.h"
#include "BrandingOps.h"
#include "apps/editor/fledge/EditorOps.h"

#include "engine/audio/Audio.h"
#include "engine/audio/NeuralSpeechBackend.h"
#include "engine/audio/SpeechPlayer.h"
#include "engine/audio/gen/NoteRender.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace nemi::editor {
namespace {
namespace fs = std::filesystem;
namespace speech = nemi::audio::speech;

std::string readFile(const fs::path& p) {
    std::ifstream in(p, std::ios::binary);
    std::ostringstream s;
    s << in.rdbuf();
    return s.str();
}

// Inside the game: no path from the root, no "..".
bool inside(const std::string& path) {
    Json params = Json::object();
    params.set("path", Json::string(path));
    return fledge::editorStep("voice_rules", "inside", params).boolean();
}

std::function<bool(const std::string&, std::string&)> projectReader(const Workspace& ws) {
    const fs::path dir = ws.project.dir;
    return [dir](const std::string& rel, std::string& out) {
        if (!inside(rel)) return false;
        const fs::path p = (dir / rel).lexically_normal();
        if (!fs::is_regular_file(p)) return false;
        out = readFile(p);
        return true;
    };
}

// Neural voices stay loaded between previews of the same game (loading a Piper model takes about a second).
std::shared_ptr<audio::SpeechNeuralBackend> neuralFor(const Workspace& ws) {
    static std::string dir;
    static std::shared_ptr<audio::SpeechNeuralBackend> backend;
    if (!backend || dir != ws.project.dir) {
        dir = ws.project.dir;
        backend = audio::makeNeuralSpeechBackend(projectReader(ws));
    }
    return backend;
}

// A silent engine with the game's bank (and the speech section VOCE needs), as the game client loads it.
struct Probe {
    audio::AudioEngine engine;
    std::unique_ptr<audio::SpeechPlayer> player;
    Probe(const Workspace& ws, Json bank) {
        audio::AudioConfig cfg;
        cfg.openDevice = false;
        engine.init(cfg);
        if (!bank.has("speech")) bank.set("speech", Json::object());
        std::string err;
        if (!engine.loadBank(bank, projectReader(ws), &err)) throw std::runtime_error("the engine refuses audio.json: " + err);
        player = std::make_unique<audio::SpeechPlayer>(engine);
        player->setReader(projectReader(ws));
        if (!player->load(bank, &err)) throw std::runtime_error(err);
    }
    void neural(const Workspace& ws) { if (!player->hasNeural()) player->setNeural(neuralFor(ws)); }
};

const char* langName(speech::Lang l) { return l == speech::Lang::Ru ? "ru" : l == speech::Lang::En ? "en" : "auto"; }
const char* visemeName(speech::Viseme v) {
    static const char* n[] = {"silence", "aa", "ee", "oh", "fv", "mbp"};
    return n[int(v)];
}

Json voiceJson(const audio::SpeechVoiceDef& d) {
    Json o = Json::object();
    o.set("name", Json::string(d.name));
    const std::pair<const char*, float> amounts[] = {{"pitch", d.voice.pitch}, {"pitchRange", d.voice.pitchRange}, {"formantScale", d.voice.formantScale},
        {"rate", d.voice.rate}, {"breathiness", d.voice.breathiness}, {"roughness", d.voice.roughness}, {"tilt", d.voice.tilt}, {"volume", d.voice.volume}};
    for (const auto& [key, value] : amounts) o.set(key, exactNumber(value));
    o.set("whisper", Json::fromBool(d.voice.whisper));
    o.set("robot", Json::fromBool(d.voice.robot));
    o.set("seed", Json::number(int64_t(d.voice.seed)));
    o.set("vary", Json::fromBool(d.vary));
    o.set("lang", Json::string(langName(d.lang)));
    o.set("speaker", Json::number(int64_t(d.speaker)));
    const std::pair<const char*, const std::string*> texts[] = {{"sound", &d.sound}, {"baked", &d.baked}, {"neural", &d.neural}, {"style", &d.style}};
    for (const auto& [key, value] : texts) o.set(key, Json::string(*value));
    return o;
}

Json words(const std::vector<std::string>& list) {
    Json a = Json::array();
    for (const auto& x : list) a.push(Json::string(x));
    return a;
}

Json voices(const Workspace& ws, const Json& bank) {
    Probe probe(ws, bank);
    Json list = Json::array(), presets = Json::array(), r = Json::object();
    for (const auto& n : probe.player->voiceNames())
        if (const auto* d = probe.player->voice(n)) list.push(voiceJson(*d));
    for (auto n : speech::voicePresetNames()) presets.push(Json::string(std::string(n)));
    audio::SpeechVoiceDef usual;
    usual.name = "default";
    r.set("voices", std::move(list));
    r.set("usual", voiceJson(usual));
    r.set("presets", std::move(presets));
    r.set("warnings", words(probe.player->warnings()));
    return r;
}

// Nothing for a voice that is not there.
Json line(const Workspace& ws, const Json& with) {
    Probe probe(ws, with["bank"]);
    const std::string text = with.getStr("text");
    std::string voice = with.getStr("voice");
    if (with.has("define")) {
        audio::SpeechVoiceDef d;
        if (auto bad = audio::parseSpeechVoice(with["define"], d); !bad.empty()) throw std::runtime_error("define: " + bad);
        d.name = voice = "__preview";
        probe.player->defineVoice(d);
    } else if (voice != "default" && !probe.player->voice(voice)) {
        return Json::object();
    }
    const size_t bakedBefore = probe.player->bakedHits();
    const auto* vdef = probe.player->voice(voice);
    const bool neuralVoice = vdef && !vdef->neural.empty();
    if (neuralVoice) probe.neural(ws);
    const size_t warnBefore = probe.player->warnings().size();
    auto ln = probe.player->line(voice, text, uint32_t(with.getInt("seed", 0)));
    if (!ln || !ln->clip) throw std::runtime_error("nothing to say");
    Json said = Json::array(), keys = Json::array(), r = Json::object();
    for (const auto& wd : ln->utterance.words) {
        Json o = Json::object();
        o.set("text", Json::string(wd.text));
        o.set("start", exactNumber(wd.start));
        o.set("end", exactNumber(wd.end));
        o.set("lang", Json::string(langName(wd.lang)));
        o.set("phonemes", Json::string(speech::transcribe(wd.text, wd.lang)));
        said.push(std::move(o));
    }
    for (const auto& k : ln->visemes) {
        Json o = Json::object();
        o.set("time", exactNumber(k.time));
        o.set("viseme", Json::string(visemeName(k.viseme)));
        o.set("weight", exactNumber(k.weight));
        keys.push(std::move(o));
    }
    const bool baked = probe.player->bakedHits() > bakedBefore;
    const bool neural = neuralVoice && probe.player->warnings().size() == warnBefore;
    r.set("source", Json::string(neural ? "neural" : baked ? "baked" : "synth"));
    if (neural) {
        speech::SpeakOptions so;
        so.lang = vdef->lang;
        r.set("ipa", Json::string(speech::ipaString(speech::ipaTokens(speech::plan(text, vdef->voice, so), text))));
    }
    if (baked) r.set("bakedKey", Json::string(audio::bakedLineKey(text)));
    r.set("seconds", exactNumber(ln->clip->seconds()));
    r.set("sampleRate", Json::number(int64_t(ln->clip->sampleRate)));
    r.set("words", std::move(said));
    r.set("visemes", std::move(keys));
    r.set("warnings", words(probe.player->warnings()));
    if (const auto most = with.getInt("audio", 0)) {
        const std::string wav = audio::gen::encodeWav(ln->clip->pcm, ln->clip->channels, ln->clip->sampleRate);
        Json kept = Json::object();
        if (int64_t(wav.size()) <= most) kept.set("wav_base64", Json::string(base64Encode(wav)));
        r.set("kept", std::move(kept));
    }
    return r;
}

Json save(Workspace& ws, const Json& with) {
    const Json& bank = with["bank"];
    Probe probe(ws, bank); // the client's loader must accept it
    std::ofstream o(fs::path(ws.project.dir) / "audio.json", std::ios::binary);
    if (!o) throw std::runtime_error("cannot write audio.json");
    o << bank.dump(2) << "\n";
    o.close();
    ws.note({Change::Project, 0, 0, -1, -1, -1, with.getStr("note")});
    Json r = Json::object();
    if (const auto* d = probe.player->voice(with.getStr("name"))) r.set("voice", voiceJson(*d));
    r.set("warnings", words(probe.player->warnings()));
    return r;
}

} // namespace

std::optional<Json> speechAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "speech.voices") return voices(ws, with["bank"]);
    if (what == "speech.line") return line(ws, with);
    if (what == "speech.save") return save(ws, with);
    if (what == "speech.voice") {
        audio::SpeechVoiceDef d;
        return Json::string(audio::parseSpeechVoice(with, d));
    }
    return {};
}

} // namespace nemi::editor
