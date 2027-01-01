// What the operations audio_generate_* and audio_contact_* of apps/editor/fledge/sound_ops.fdg need of the host: the makers of sounds
// (engine/audio/gen, and the programs that a game brings), the engine that checks audio.json, and files.
#include "SoundGenOps.h"
#include "BrandingOps.h"
#include "FledgeOps.h"
#include "ShellCommand.h"
#include "apps/editor/fledge/EditorOps.h"

#include "engine/audio/Audio.h"
#include "engine/audio/Synth.h"
#include "engine/audio/contact/ContactSound.h"
#include "engine/audio/gen/ProceduralSound.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <random>
#include <sstream>
#include <stdexcept>

namespace nemi::editor {
namespace {
namespace fs = std::filesystem;
namespace gen = nemi::audio::gen;

std::string readFile(const fs::path& p) {
    std::ifstream in(p, std::ios::binary);
    std::ostringstream s;
    s << in.rdbuf();
    return s.str();
}

void writeFile(const fs::path& p, const std::string& bytes) {
    std::error_code ec;
    fs::create_directories(p.parent_path(), ec);
    std::ofstream o(p, std::ios::binary);
    if (!o) throw std::runtime_error("cannot write " + p.filename().string());
    o << bytes;
}

Json rule(const char* name, std::initializer_list<std::pair<const char*, const std::string*>> with) {
    Json params = Json::object();
    for (const auto& [key, value] : with) params.set(key, Json::string(*value));
    return fledge::editorStep("sound_rules", name, params);
}

Json words(const std::vector<std::string>& w) {
    Json a = Json::array();
    for (const auto& x : w) a.push(Json::string(x));
    return a;
}

// ---------------------------------------------------------------- programs of a game that make sounds
struct ProcessProviderDef {
    std::string id, name;
    std::vector<std::string> command;
    std::vector<std::string> kinds;
    int timeout = 120;
};

std::vector<ProcessProviderDef> processProviders(const Workspace& ws) {
    std::vector<ProcessProviderDef> out;
    if (ws.project.dir.empty()) return out;
    const fs::path f = fs::path(ws.project.dir) / "audio" / "providers.json";
    if (!fs::is_regular_file(f)) return out;
    const std::string text = readFile(f);
    for (const Json rows = rule("programs", {{"text", &text}}); const Json& row : rows.items()) {
        ProcessProviderDef d{row.getStr("id"), row.getStr("name"), {}, {}, int(row.getInt("seconds", 120))};
        for (const auto& c : row["command"].items()) d.command.push_back(c.str());
        for (const auto& k : row["kinds"].items()) d.kinds.push_back(k.str());
        out.push_back(std::move(d));
    }
    return out;
}

std::string quoteArg(const std::string& a) {
#if defined(_WIN32)
    std::string q = "\"";
    for (char c : a) { if (c == '"') q += "\\\""; else q += c; }
    return q + "\"";
#else
    std::string q = "'";
    for (char c : a) { if (c == '\'') q += "'\\''"; else q += c; }
    return q + "'";
#endif
}

class ProcessSoundProvider final : public gen::SoundProvider {
public:
    ProcessSoundProvider(ProcessProviderDef def, std::string projectDir) : def_(std::move(def)), dir_(std::move(projectDir)) {}
    gen::SoundProviderInfo info() const override {
        gen::SoundProviderInfo i;
        i.id = def_.id;
        i.name = def_.name;
        i.version = "process";
        i.caps.remote = true;
        for (const auto& k : def_.kinds) {
            if (k == "effect") i.caps.effects = true;
            else if (k == "ambient") i.caps.ambient = true;
            else if (k == "music") i.caps.music = true;
        }
        return i;
    }
    gen::SoundResult generate(const gen::SoundRequest& q, gen::SoundProgress* progress) const override {
        gen::SoundResult r;
        r.provider = def_.id;
        const auto caps = info().caps;
        if ((q.kind == gen::SoundKind::Music && !caps.music) || (q.kind == gen::SoundKind::Effect && !caps.effects) ||
            (q.kind == gen::SoundKind::Ambient && !caps.ambient && !caps.effects)) {
            r.error = def_.id + " does not make " + gen::soundKindName(q.kind);
            return r;
        }
        std::mt19937_64 rng(uint64_t(std::chrono::steady_clock::now().time_since_epoch().count()));
        const fs::path tmp = fs::temp_directory_path() / ("nemi-soundgen-" + std::to_string(rng()));
        std::error_code ec;
        fs::create_directories(tmp / "out", ec);
        Json req = gen::soundRequestToJson(q);
        req.set("kind", Json::string(gen::soundKindName(q.kind)));
        req.set("variations", Json::number(int64_t(std::max(1, q.variations))));
        req.set("outDir", Json::string((tmp / "out").string()));
        writeFile(tmp / "request.json", req.dump(2));
        std::string cmd;
#if !defined(_WIN32)
        cmd = "cd " + quoteArg(dir_) + " && ";
#else
        cmd = "cd /d " + quoteArg(dir_) + " && ";
#endif
        for (const auto& a : def_.command) cmd += quoteArg(a) + " ";
        cmd += quoteArg((tmp / "request.json").string());
        std::FILE* pipe = shellOpen(cmd);
        if (!pipe) { r.error = "cannot start " + def_.id; fs::remove_all(tmp, ec); return r; }
        std::string out;
        char buf[4096];
        const auto start = std::chrono::steady_clock::now();
        while (size_t n = std::fread(buf, 1, sizeof buf, pipe)) {
            out.append(buf, n);
            if (out.size() > (1u << 20)) break;
            if (progress && progress->cancelled()) { shellCancel(pipe, true); r.cancelled = true; break; }
            if (std::chrono::steady_clock::now() - start > std::chrono::seconds(def_.timeout)) { shellCancel(pipe, true); r.error = def_.id + ": timed out"; break; }
        }
        const int status = shellClose(pipe);
        if (r.cancelled || !r.error.empty()) { fs::remove_all(tmp, ec); if (r.cancelled) r.error = "cancelled"; return r; }
        if (status != 0) { r.error = def_.id + " failed (exit " + std::to_string(status) + "): " + out.substr(0, 400); fs::remove_all(tmp, ec); return r; }
        Json res;
        try {
            res = rule("reply", {{"said", &out}, {"provider", &def_.id}, {"title", &def_.name}});
        } catch (const std::exception& e) {
            r.error = e.what();
            fs::remove_all(tmp, ec);
            return r;
        }
        for (const auto& st : res["stems"].items()) {
            const fs::path f = (tmp / "out" / fs::path(st.getStr("file")).filename());
            if (!fs::is_regular_file(f) || fs::file_size(f) > (64u << 20)) { r.error = def_.id + ": missing output file " + st.getStr("file"); break; }
            auto clip = std::make_shared<audio::Clip>();
            std::string why;
            if (!audio::decodeClipAs(readFile(f), 0, 0, *clip, why) || clip->pcm.empty()) { r.error = def_.id + ": cannot decode " + st.getStr("file") + ": " + why; break; }
            clip->rms = audio::measureRms(*clip);
            r.stems.push_back({st.getStr("name"), float(st["intensity"].toDouble(0)), std::move(clip)});
        }
        fs::remove_all(tmp, ec);
        if (!r.error.empty()) { r.stems.clear(); return r; }
        r.bpm = float(res["bpm"].toDouble(0));
        r.beatsPerBar = int(res.getInt("beatsPerBar", 4));
        r.loopSeconds = float(res["loopSeconds"].toDouble(0));
        r.summary = res.getStr("summary");
        r.ok = true;
        return r;
    }
private:
    ProcessProviderDef def_;
    std::string dir_;
};

// The registry for one call: built-ins plus the project's process providers.
std::unique_ptr<gen::SoundProviderRegistry> registryFor(const Workspace& ws) {
    auto reg = std::make_unique<gen::SoundProviderRegistry>();
    gen::registerBuiltinSoundProviders(reg.get());
    for (auto& d : processProviders(ws)) reg->add(std::make_shared<ProcessSoundProvider>(d, ws.project.dir));
    for (const auto& i : gen::SoundProviderRegistry::global().list())   // plugins that registered globally
        if (!reg->find(i.id)) reg->add(gen::SoundProviderRegistry::global().find(i.id));
    return reg;
}

gen::SoundRequest requestOf(const Json& with) {
    gen::SoundKind kind = gen::SoundKind::Effect;
    gen::soundKindFromName(with.getStr("kind"), kind);
    gen::SoundRequest q;
    std::string provider, err;
    if (!gen::soundRequestFromJson(with["request"], kind, q, provider, err)) throw std::runtime_error(err);
    return q;
}

Json stemInfo(const gen::SoundStem& s) {
    Json o = Json::object();
    o.set("name", Json::string(s.name));
    o.set("intensity", exactNumber(s.intensity));
    o.set("seconds", exactNumber(s.clip->seconds()));
    o.set("channels", Json::number(int64_t(s.clip->channels)));
    o.set("sampleRate", Json::number(int64_t(s.clip->sampleRate)));
    int peak = 0;
    for (auto v : s.clip->pcm) peak = std::max(peak, std::abs(int(v)));
    o.set("peak", Json::number(int64_t(peak)));
    o.set("rms", exactNumber(s.clip->rms));
    return o;
}

Json providers(const Workspace& ws) {
    Json list = Json::array();
    for (const auto& i : registryFor(ws)->list()) {
        Json o = Json::object();
        o.set("id", Json::string(i.id));
        o.set("name", Json::string(i.name));
        const std::pair<const char*, bool> marks[] = {{"effect", i.caps.effects}, {"ambient", i.caps.ambient}, {"music", i.caps.music},
            {"deterministic", i.caps.deterministic}, {"runtime", i.caps.runtime}, {"remote", i.caps.remote}};
        for (const auto& [key, is] : marks) o.set(key, Json::fromBool(is));
        list.push(std::move(o));
    }
    Json r = Json::object();
    r.set("list", std::move(list));
    r.set("archetypes", words(gen::effectArchetypes()));
    r.set("moods", words(gen::musicMoods()));
    r.set("styles", words(gen::musicStyles()));
    return r;
}

Json make(const Workspace& ws, const Json& with) {
    const gen::SoundRequest q = requestOf(with);
    const auto reg = registryFor(ws);
    const gen::SoundResult res = gen::generateSound(q, with.getStr("provider"), nullptr, reg.get());
    if (!res.ok) throw std::runtime_error(res.error.empty() ? "generation failed" : res.error);
    const std::string bake = with.getStr("bake");
    const size_t most = size_t(with.getInt("audio", 0));
    size_t bytes = 0;
    Json stems = Json::array(), kept = Json::array();
    for (const auto& s : res.stems) {
        bytes += s.clip->pcm.size() * 2;
        Json one = stemInfo(s);
        if (!bake.empty()) {
            const std::string file = bake + (q.kind == gen::SoundKind::Music ? s.name : std::to_string(stems.size() + 1)) + ".wav";
            writeFile(fs::path(ws.project.dir) / file, gen::encodeWav(s.clip->pcm, s.clip->channels, s.clip->sampleRate));
            one.set("file", Json::string(file));
        }
        kept.push(bytes <= most ? Json::string(wavBase64(s.clip->pcm, s.clip->channels, s.clip->sampleRate)) : Json());
        stems.push(std::move(one));
    }
    Json r = Json::object();
    r.set("provider", Json::string(res.provider));
    r.set("summary", Json::string(res.summary));
    r.set("matched", words(res.matched));
    r.set("ignored", words(res.ignored));
    r.set("stems", std::move(stems));
    r.set("bytes", Json::number(int64_t(bytes)));
    r.set("bpm", exactNumber(res.bpm));
    r.set("beatsPerBar", Json::number(int64_t(res.beatsPerBar)));
    r.set("loopSeconds", exactNumber(res.loopSeconds));
    r.set("request", gen::soundRequestToJson(q));
    if (q.kind != gen::SoundKind::Music) r.set("synth", gen::synthToJson(gen::describeEffect(q.text, q.seed, 0, q.duration).layers));
    if (most) r.set("kept", std::move(kept));
    return r;
}

void saveBank(Workspace& ws, const Json& bank, const std::string& what) {
    // the engine must accept the result: load it into a silent engine before saving
    audio::AudioEngine probe;
    audio::AudioConfig cfg;
    cfg.openDevice = false;
    probe.init(cfg);
    const fs::path dir = ws.project.dir;
    std::string err;
    if (!probe.loadBank(bank, [&](const std::string& rel, std::string& out) {
            const fs::path p = (dir / rel).lexically_normal();
            if (!fs::is_regular_file(p)) return false;
            out = readFile(p);
            return true;
        }, &err))
        throw std::runtime_error("not saved, the engine refuses the bank: " + err);
    writeFile(dir / "audio.json", bank.dump(2) + "\n");
    ws.note({Change::Project, 0, 0, -1, -1, -1, what});
}

Json contact(const Json& with) {
    using namespace audio::contact;
    const Json& c = with["contact"];
    const Body body = Body::make(materialFromJson(c["material"], "material"), shapeFromJson(c["shape"], "shape"));
    const bool audio = with.getBool("audio");
    Json stems = Json::array(), tones = Json::array(), kept = Json::array();
    for (const auto& sound : contactFromJson(c, "contact")) {
        gen::SoundStem st;
        float volume = 1;
        st.clip = audio::contact::toClip(sound, &volume);
        Json o = stemInfo(st);
        o.set("decibels", exactNumber(sound.decibels()));
        o.set("volume", exactNumber(volume));
        o.set("length", exactNumber(double(sound.pressure.size()) / sound.sampleRate));
        if (audio) kept.push(Json::string(wavBase64(st.clip->pcm, st.clip->channels, st.clip->sampleRate)));
        stems.push(std::move(o));
    }
    for (int k = 0; k < std::min(body.modes(), 12); ++k) {
        Json tone = Json::array();
        tone.push(exactNumber(body.frequency(k)));
        tone.push(exactNumber(body.ring(k)));
        tones.push(std::move(tone));
    }
    Json r = Json::object();
    r.set("name", Json::string(body.material().name));
    r.set("mass", exactNumber(body.mass()));
    r.set("count", Json::number(int64_t(body.modes())));
    r.set("tones", std::move(tones));
    r.set("stems", std::move(stems));
    if (audio) r.set("kept", std::move(kept));
    return r;
}

Json contactMaterials() {
    Json list = Json::array();
    for (const auto& m : audio::contact::materials()) {
        Json o = Json::object();
        o.set("name", Json::string(m.name));
        const std::pair<const char*, double> values[] = {{"density", m.density}, {"young", m.young}, {"poisson", m.poisson}, {"loss", m.loss},
            {"grain", m.grain}, {"rough", m.rough}, {"friction", m.friction}};
        for (const auto& [key, value] : values) o.set(key, exactNumber(value));
        list.push(std::move(o));
    }
    return list;
}

} // namespace

Json exactNumber(double v) {
    char text[40];
    std::snprintf(text, sizeof text, "%.17g", std::isfinite(v) ? v : 0.0);
    return Json::numberText(text);
}

std::string wavBase64(const std::vector<int16_t>& pcm, int channels, int rate) { return base64Encode(gen::encodeWav(pcm, channels, rate)); }

std::optional<Json> soundAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "sound.providers") return providers(ws);
    if (what == "sound.make") return make(ws, with);
    if (what == "sound.request") return gen::soundRequestToJson(requestOf(with));
    if (what == "sound.contact") return contact(with);
    if (what == "sound.materials") return contactMaterials();
    if (what == "sound.synth") {
        std::vector<audio::SynthLayer> layers;
        std::string err;
        if (!audio::parseSynth(with, layers, err)) throw std::runtime_error(err);
        return Json::fromBool(true);
    }
    if (what == "sound.save") {
        saveBank(ws, with["bank"], with.getStr("note"));
        return Json::fromBool(true);
    }
    return soundSpaceAnswer(ws, what, with);
}

} // namespace nemi::editor
