// What the operations of apps/editor/fledge/fx_ops.fdg ask of the host: the files of the open game's fx/ folder, and what the engine's
// own loader makes of an effect or of the bindings. The importer of Unity effects only reads its source and writes into the game.
#include "FxOps.h"
#include "FledgeOps.h"
#include "ShellCommand.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <set>
#include <stdexcept>
#include "engine/fx/ParticleSystem.h"
#include "engine/fx/GameFx.h"

namespace fs = std::filesystem;

namespace nemi::editor {

// SpectraFX graph authoring is in a separate translation unit.
void registerSpectraGraphOps(Workspace& ws);
void registerSpectraGpuFileOps(Workspace& ws);

namespace {

struct FxCheck { std::vector<std::string> errors, warnings; int emitters = 0; };

Json str(const std::string& s) { return Json::string(s); }
Json strings(const std::vector<std::string>& v) { Json a = Json::array(); for (auto& s : v) a.push(str(s)); return a; }

fs::path fxDir(const Workspace& ws) { return fs::path(ws.project.dir) / "fx"; }
fs::path fxFile(const Workspace& ws, const std::string& n) { return fxDir(ws) / (n + ".json"); }

bool readText(const fs::path& p, std::string& out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    return true;
}

Json fileText(const Workspace& ws, const std::string& name) {
    std::string text;
    return readText(fxFile(ws, name), text) ? str(text) : Json();
}

std::vector<std::string> effectNames(const Workspace& ws) {
    std::vector<std::string> out;
    std::error_code ec;
    for (auto it = fs::directory_iterator(fxDir(ws), ec); !ec && it != fs::directory_iterator(); it.increment(ec))
        if (it->is_regular_file(ec) && it->path().extension() == ".json" && it->path().stem() != "fx") out.push_back(it->path().stem().string());
    std::sort(out.begin(), out.end());
    return out;
}

// Headless particle system reading the game's files: what the game would load.
struct Loader {
    fx::ParticleSystem ps;
    explicit Loader(const Workspace& ws) {
        ps.init(nullptr);
        const std::string dir = ws.project.dir;
        ps.setFileReader([dir](const std::string& path, std::string& out) { return readText(fs::path(dir) / path, out); });
    }
};

std::vector<std::string> bindingWarnings(const Workspace& ws, const Json& bank) {
    Loader l(ws);
    game::GameFx bridge;
    std::string err;
    std::vector<std::string> w;
    if (!bridge.init(l.ps, ws.project.rules, bank, &err)) w.push_back(err);
    for (auto& x : bridge.warnings()) w.push_back(x);
    return w;
}

// "#rrggbb" multiply + uniform scale of everything with a length in it (templates).
void tintAndScale(fx::EffectDef& d, fx::float4 tint, float k) {
    auto mulc = [&](std::vector<fx::FxColorKey>& keys) { for (auto& c : keys) { c.rgba.x *= tint.x; c.rgba.y *= tint.y; c.rgba.z *= tint.z; } };
    for (auto& f : d.forceFields) { f.position = f.position * k; f.radius *= k; f.startRadius *= k; f.length *= k; f.direction = f.direction * k; f.gravity *= k; }
    for (auto& e : d.emitters) {
        mulc(e.color);
        mulc(e.trail.color);
        if (e.light.enabled) { e.light.color.x *= tint.x; e.light.color.y *= tint.y; e.light.color.z *= tint.z; e.light.radius *= k; }
        e.size.scale(k);
        e.speed.scale(k);
        e.radius *= k; e.gravity = e.gravity * k; e.offset = e.offset * k; e.box = e.box * k; e.velocity = e.velocity * k;
        e.noise.strength.scale(k); e.noise.frequency /= k; e.speedLimit.scale(k); e.collision.height *= k;
        if (e.perMeter.max > 0 || e.perMeter.curved()) e.perMeter.scale(1 / k);
        e.colorSpeed.scale(k);
        e.sizeSpeed.scale(k);
        // the rest of Unity's modules (lengths and speeds)
        e.donutRadius *= k; e.length *= k; e.randomPosition *= k;
        if (e.size3D) { e.sizeY.scale(k); e.sizeZ.scale(k); }
        auto& v = e.velocityOverLife;
        v.x.scale(k); v.y.scale(k); v.z.scale(k); v.radial.scale(k); v.orbitalOffset = v.orbitalOffset * k;
        e.force.x.scale(k); e.force.y.scale(k); e.force.z.scale(k);
        if (e.speedLimitAxes.enabled) { e.speedLimitAxes.x.scale(k); e.speedLimitAxes.y.scale(k); e.speedLimitAxes.z.scale(k); }
        e.spinBySpeed.speed.scale(k); e.lifeBySpeed.speed.scale(k); e.framesBySpeed.scale(k);
        for (auto& pl : e.collision.planes) pl.point = pl.point * k;
        for (auto& sv : e.trigger.volumes) { sv.center = sv.center * k; sv.radius *= k; }
        if (e.trail.minDistance > 0) e.trail.minDistance *= k;
    }
}

std::string shellQuote(const std::string& s) {
#if defined(_WIN32)
    // cmd.exe has no escape for a quote inside a quoted argument: one would end the quoting and let the rest
    // run as commands (& | < >), so refuse it (Windows paths cannot contain one anyway)
    if (s.find('"') != std::string::npos) throw std::runtime_error("a command line argument cannot contain '\"': " + s);
    return "\"" + s + "\"";
#else
    std::string o = "'";
    for (char c : s) { if (c == '\'') o += "'\\''"; else o += c; }
    return o + "'";
#endif
}

std::string runCommand(const std::string& cmd, int& rc) {
#if defined(_WIN32)
    // cmd.exe strips the outer quotes of a command that starts with one
    FILE* pipe = shellOpen("\"" + cmd + "\"");
#else
    FILE* pipe = popen(cmd.c_str(), "r");
#endif
    if (!pipe) { rc = -1; return {}; }
    std::string out;
    char buf[4096];
    while (size_t n = std::fread(buf, 1, sizeof buf, pipe)) out.append(buf, n);
#if defined(_WIN32)
    rc = shellClose(pipe);
#else
    rc = pclose(pipe);
#endif
    return out;
}

std::string pythonExe() {
    if (const char* p = std::getenv("NEMI_PYTHON")) return p;
#if defined(_WIN32)
    return "python";
#else
    return "python3";
#endif
}

} // namespace

bool validFxName(const std::string& n) {
    if (n.empty() || n.size() > 48) return false;
    for (char c : n) if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) return false;
    return true;
}

namespace {
FxCheck checkFx(const Workspace& ws, const std::string& name, const Json& j) {
    FxCheck c;
    if (name == "fx") {
        if (!j.isObject()) { c.errors.push_back("fx/fx.json: expected an object { \"events\": ..., \"types\": ..., \"weapons\": ..., \"abilities\": ... }"); return c; }
        c.warnings = bindingWarnings(ws, j);
        return c;
    }
    fx::EffectDef d;
    fx::parseEffect(j, "fx/" + name + ".json", d, c.errors);
    c.emitters = int(d.emitters.size());
    std::set<std::string> seenTex;
    int burst = 0;
    for (size_t i = 0; i < d.emitters.size(); ++i) {
        const auto& e = d.emitters[i];
        const std::string where = "emitters[" + std::to_string(i) + "]";
        for (const std::string* t : {&e.texture, e.trail.enabled ? &e.trail.texture : nullptr}) {
            if (!t || t->rfind("builtin:", 0) == 0 || !seenTex.insert(*t).second) continue;
            std::error_code ec;
            if (!fs::exists(fs::path(ws.project.dir) / *t, ec)) c.warnings.push_back(where + ": texture '" + *t + "' is not in the game folder (fine only if an atlas provides it)");
        }
        for (auto& s : e.subEmitters)
            if (s.effect != name && !fs::exists(fxFile(ws, s.effect))) c.warnings.push_back(where + ": sub-emitter effect '" + s.effect + "' does not exist (fx/" + s.effect + ".json)");
        burst += e.burst;
        for (auto& b : e.bursts) burst += int(b.count.max) * b.cycles;
        if (e.size.max * (e.sizeOverLife.empty() ? 1.0f : std::max_element(e.sizeOverLife.begin(), e.sizeOverLife.end(), [](auto& a, auto& b) { return a.k < b.k; })->k) > 12)
            c.warnings.push_back(where + ": particles grow beyond 12 m: heavy fill rate on phones");
        if (e.trail.enabled && e.trail.minQuality == fx::FxQuality::Low) c.warnings.push_back(where + ": trail on the low tier: ribbons cost fill rate on weak GPUs");
    }
    if (burst > 600) c.warnings.push_back("bursts total " + std::to_string(burst) + " particles: the default low-tier budget is 600 for the whole screen");
    return c;
}


Json checked(const Workspace& ws, const std::string& name, const std::string& text) {
    const FxCheck c = checkFx(ws, name, Json::parse(text));
    Json out = Json::object();
    out.set("errors", strings(c.errors));
    out.set("warnings", strings(c.warnings));
    out.set("emitters", Json::number(int64_t(c.emitters)));
    return out;
}

// Effects that an import has written, as the game loads them.
Json checkedFiles(const Workspace& ws, const Json& names) {
    Json out = Json::array();
    for (const auto& name : names.items()) {
        Json row = Json::object();
        row.set("name", name);
        std::string text;
        if (readText(fxFile(ws, name.str()), text)) {
            const FxCheck c = checkFx(ws, name.str(), Json::parse(text));
            if (!c.errors.empty()) row.set("errors", strings(c.errors));
            if (!c.warnings.empty()) row.set("warnings", strings(c.warnings));
        } else row.set("errors", strings({"not written"}));
        out.push(row);
    }
    return out;
}

Json effects(const Workspace& ws) {
    Json list = Json::array(), out = Json::object();
    Loader l(ws);
    for (auto& n : effectNames(ws)) {
        Json e = Json::object();
        e.set("name", str(n));
        l.ps.clearErrors();
        if (const fx::EffectDef* d = l.ps.def(l.ps.effect(n))) {
            e.set("emitters", Json::number(int64_t(d->emitters.size())));
            e.set("looping", Json::fromBool(d->looping()));
            if (!d->looping()) e.set("lifetime", Json::number(double(d->lifetime()), 2));
            std::set<std::string> tex;
            for (auto& em : d->emitters) { tex.insert(em.texture); if (em.trail.enabled) tex.insert(em.trail.texture); }
            e.set("textures", strings(std::vector<std::string>(tex.begin(), tex.end())));
        } else e.set("errors", strings(l.ps.errors()));
        list.push(e);
    }
    out.set("bindings", fileText(ws, "fx"));
    out.set("effects", list);
    return out;
}

Json mentions(const Workspace& ws, const std::string& name) {
    Json out = Json::object();
    std::vector<std::string> others;
    for (auto& other : effectNames(ws)) {
        std::string text;
        if (other != name && readText(fxFile(ws, other), text) && text.find("\"" + name + "\"") != std::string::npos) others.push_back(other);
    }
    out.set("exists", Json::fromBool(fs::exists(fxFile(ws, name))));
    out.set("bindings", fileText(ws, "fx"));
    out.set("others", strings(others));
    return out;
}

// Whether the effect, the type, its weapon and its ability are there; without a type any type will do.
Json place(const Workspace& ws, const Json& asked) {
    const auto& R = ws.project.rules;
    const std::string type = asked.getStr("type"), weapon = asked.getStr("weapon"), ability = asked.getStr("ability");
    const int t = R.findType(type);
    const auto any = [&](const auto& test) { return type.empty() ? std::any_of(R.types.begin(), R.types.end(), test) : t >= 0 && test(R.types[size_t(t)]); };
    const auto armed = [&](const game::UnitType& u) { return std::any_of(u.weapons.begin(), u.weapons.end(), [&](auto& w) { return w.id == weapon; }); };
    const auto able = [&](const game::UnitType& u) { return std::any_of(u.abilities.begin(), u.abilities.end(), [&](auto& a) { return a.id == ability; }); };
    Json out = Json::object(), cues = Json::array();
    for (size_t i = 0; i < size_t(game::FxCue::Count); ++i) cues.push(str(game::fxCueName(game::FxCue(i))));
    out.set("exists", Json::fromBool(fs::exists(fxFile(ws, asked.getStr("effect")))));
    out.set("cues", cues);
    out.set("type", Json::fromBool(t >= 0));
    out.set("weapon", Json::fromBool(any(armed)));
    out.set("ability", Json::fromBool(any(able)));
    out.set("bindings", fileText(ws, "fx"));
    return out;
}

Json tinted(const Json& asked) {
    fx::float4 tint{1, 1, 1, 1};
    if (asked.has("color") && !fx::parseColor(asked["color"], tint)) throw std::runtime_error("color must be \"#rrggbb\"");
    fx::EffectDef d;
    std::vector<std::string> errors;
    fx::parseEffectText(asked.getStr("text"), "template", d, errors);
    tintAndScale(d, tint, float(asked["scale"].toDouble(1)));
    return fx::effectToJson(d);
}

Json fromUnity(const Workspace& ws, const Json& asked) {
    std::string source = asked[size_t(0)].str();
    if (source.rfind("~/", 0) == 0) if (const char* h = std::getenv("HOME")) source = std::string(h) + source.substr(1);
    std::error_code ec;
    if (!fs::exists(source, ec)) throw std::runtime_error("source not found: " + source);
    const fs::path script = fs::path(ws.engineDir) / "tools" / "importers" / "unity_vfx" / "import.py";
    if (!fs::exists(script, ec)) throw std::runtime_error("importer not found: " + script.string());
    std::string cmd = shellQuote(pythonExe()) + " " + shellQuote(script.string()) + " --source " + shellQuote(source) + " --game " +
                      shellQuote(ws.project.dir) + " --json";
    for (size_t i = 1; i < asked.size(); ++i) cmd += " " + shellQuote(asked[i].str());
    int rc = 0;
    const std::string out = runCommand(cmd + " 2>&1", rc);
    size_t brace = out.rfind('{', 0) == 0 ? 0 : out.find("\n{");
    if (brace != std::string::npos && brace > 0) ++brace;
    if (brace == std::string::npos) throw std::runtime_error("the importer failed (is Python 3 installed? set NEMI_PYTHON):\n" + out.substr(0, 3000));
    try { return Json::parse(out.substr(brace)); }
    catch (const std::exception&) { throw std::runtime_error("the importer failed:\n" + out.substr(0, 3000)); }
}

} // namespace

std::optional<Json> fxAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (what == "fx.file") return fileText(ws, with.str());
    if (what == "fx.effects") return effects(ws);
    if (what == "fx.mentions") return mentions(ws, with.str());
    if (what == "fx.place") return place(ws, with);
    if (what == "fx.warnings") return strings(bindingWarnings(ws, with));
    if (what == "fx.check") return checked(ws, with.getStr("name"), with.getStr("text"));
    if (what == "fx.checks") return checkedFiles(ws, with);
    if (what == "fx.tinted") return tinted(with);
    if (what == "fx.import") return fromUnity(ws, with);
    return {};
}

void registerFxOps(Workspace& ws) {
    registerFledgeOps(ws, "fx");
    registerSpectraGraphOps(ws);
    registerSpectraGpuFileOps(ws);
}

} // namespace nemi::editor
