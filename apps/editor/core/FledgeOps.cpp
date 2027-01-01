#include "FledgeOps.h"
#include "AiGraphOps.h"
#include "AnimationOps.h"
#include "BalanceOps.h"
#include "BattleNetOps.h"
#include "BrandingOps.h"
#include "BuildingBridgeOps.h"
#include "DataOps.h"
#include "DocumentLightIdentity.h"
#include "FieldOps.h"
#include "FxOps.h"
#include "CaveOps.h"
#include "CheckOps.h"
#include "GameDocuments.h"
#include "GenOps.h"
#include "GameWizard.h"
#include "MaterialOps.h"
#include "GeometryOps.h"
#include "GroundOps.h"
#include "HeatOps.h"
#include "PlanetOps.h"
#include "TimeTravelOps.h"
#include "LensOps.h"
#include "LiquaOps.h"
#include "LocalizationOps.h"
#include "LockstepOps.h"
#include "MapOps.h"
#include "MechanicOps.h"
#include "ModelingOps.h"
#include "ModsOps.h"
#include "MotionDirectorOps.h"
#include "NativeBuildOps.h"
#include "NeuralModelOps.h"
#include "OnlineOps.h"
#include "OverlayOps.h"
#include "PackageTool.h"
#include "PortOps.h"
#include "ProjectFileEdits.h"
#include "RaidOps.h"
#include "RoadOps.h"
#include "RouteOps.h"
#include "ScenarioOps.h"
#include "SceneEntityOps.h"
#include "SchemaOps.h"
#include "ScriptOps.h"
#include "ShellCommand.h"
#include "SimTools.h"
#include "SoundGenOps.h"
#include "StrategicOps.h"
#include "StudioPlugin.h"
#include "SurfaceProxyOps.h"
#include "TerraWeaveOps.h"
#include "TerrainOps.h"
#include "TileOps.h"
#include "UiOps.h"
#include "WaterOps.h"
#include "WorldPersistenceOps.h"
#include "LightBakeOps.h"
#include "ShaderGraphOps.h"
#include "XrOps.h"
#include "apps/editor/fledge/EditorOps.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#if !defined(_WIN32)
#include <sys/stat.h>
#endif

namespace fs = std::filesystem;

namespace nemi::editor {
namespace {

std::string quoted(const std::string& s) {
    if (s.find_first_of("\r\n") != std::string::npos) throw std::runtime_error("newline in argument");
#if defined(_WIN32)
    if (s.find_first_of("\"%!^&|<>") != std::string::npos) throw std::runtime_error("unsupported shell character in argument");
    return "\"" + s + "\"";
#else
    std::string o = "'";
    for (char c : s) o += c == '\'' ? std::string("'\\''") : std::string(1, c);
    return o + "'";
#endif
}

std::string python() {
    const char* env = std::getenv("NEMI_PYTHON");
    if (env && *env) return env;
#if defined(_WIN32)
    return "python";
#else
    return "python3";
#endif
}

// A secret never goes on a command line: the script reads it from a file for this user alone, and deletes that.
std::string privateFile(const std::string& value) {
    static std::atomic<unsigned> counter{0};
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path p = fs::temp_directory_path() / ("nemi-op-" + std::to_string(stamp) + "-" + std::to_string(counter++) + ".txt");
    std::ofstream f(p, std::ios::binary | std::ios::trunc);
    if (!f) throw std::runtime_error("cannot write a temp file");
#if !defined(_WIN32)
    ::chmod(p.string().c_str(), S_IRUSR | S_IWUSR);
#endif
    f << value;
    return p.string();
}

std::vector<std::string> arguments(const Json& list) {
    std::vector<std::string> out;
    for (const auto& a : list.items()) out.push_back(a.isObject() ? privateFile(a.getStr("secret")) : a.str());
    return out;
}

// An operation gives documents to a script as {"file": JSON}, so none of it gets onto the command line.
Json askScript(const Workspace& ws, const std::string& script, const Json& list) {
    struct Files {
        std::vector<fs::path> paths;
        ~Files() { std::error_code ec; for (const auto& p : paths) fs::remove(p, ec); }
    } files;
    std::vector<std::string> args;
    for (const auto& a : list.items()) {
        if (a.isObject()) files.paths.emplace_back(privateFile(a["file"].dump(-1)));
        args.push_back(a.isObject() ? files.paths.back().string() : a.str());
    }
    return runPythonJsonTool(ws.engineDir, script, args);
}

// The analyzer of recordings. Which files it reads is only in the environment of this program ("needs"); "args" are a view and whole numbers.
Json askPulse(const Workspace& ws, const Json& with) {
    for (const auto& name : with["needs"].items())
        if (!std::getenv(name.str().c_str())) throw std::runtime_error("Set " + name.str() + " on the server");
    if (ws.engineDir.empty()) throw std::runtime_error("Missing engine root");
    std::error_code ec;
    const auto script = fs::absolute(fs::path(ws.engineDir) / "tools/pulse/query.py", ec);
    if (ec || !fs::is_regular_file(script, ec)) throw std::runtime_error("PULSE analyzer unavailable");
    std::string cmd = quoted(python()) + " -I -B " + quoted(script.string());
    for (const auto& arg : with["args"].items()) cmd += " " + arg.str();
#if defined(_WIN32)
    cmd = "\"" + cmd + "\"";
#endif
    std::FILE* pipe = shellOpen(cmd);
    if (!pipe) throw std::runtime_error("PULSE analyzer unavailable");
    std::string out;
    constexpr size_t most = 256 * 1024;
    char part[4096];
    while (const size_t n = std::fread(part, 1, sizeof part, pipe))
        if (out.size() <= most) out.append(part, n);
    if (shellClose(pipe) != 0 || out.empty() || out.size() > most)
        throw std::runtime_error("PULSE query failed. Check Python, capture, limits and requested frame");
    return Json::parse(out);
}

Json find(Workspace& ws, const std::string& what, Json with, const Json& params) {
    if (with.has("from")) with.set("text", params[with.getStr("from")]);
    if (what == "fights") return balanceFights(ws, with);
    if (what == "matches") return balanceMatches(ws, with);
    if (what == "trial") return balanceTrial(ws, with);
    if (what == "advice") return balanceAdvice(with);
    if (what == "online") return onlineClient(ws, with);
    if (what == "operation") return ws.call(with[size_t(0)].str(), with[size_t(1)], with.size() > 2 ? with[size_t(2)].str() : "editor");
    if (what == "pulse") return askPulse(ws, with);
    if (auto answer = projectAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = fxAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = fxFileAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = bakeAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = shaderAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = uiAnswer(what, with)) return *std::move(answer);
    if (auto answer = soundAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = speechAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = voiceAnswer(what, with)) return *std::move(answer);
    if (auto answer = brandingAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = neuralAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = lensAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = overlayAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = raidAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = heatAnswer(what, with)) return *std::move(answer);
    if (auto answer = liquaAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = softGroundAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = geometryAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = proxyAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = languageAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = modelAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = modelPartAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = materialAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = textureAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = wizardAnswer(ws, what, with)) return *std::move(answer);
#ifdef NEMI_MOTION_DIRECTOR
    if (auto answer = motionAnswer(ws, what, with)) return *std::move(answer);
#endif
    if (auto answer = fieldAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = gameAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = generatorAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = planetAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = aiAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = mechanicAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = animationAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = checkAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = timeAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = mapAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = groundAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = terraWeaveAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = caveAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = worldSaveAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = roadAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = routeAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = tileAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = waterAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = sceneAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = campaignAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = scenarioAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = schemaAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = scriptAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = modsAnswer(ws, what, with)) return *std::move(answer);
#ifdef NEMI_BATTLE_OPS
    if (what == "battle") return simulateBattles(with);
#endif
    if (auto answer = netAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = xrAnswer(ws, what, with)) return *std::move(answer);
    if (auto answer = buildingAnswer(ws, what, with)) return *std::move(answer);
    return askScript(ws, what, with);
}

void inBackground(Workspace& ws, const std::string& name, const Json& step) {
    if (ws.building()) throw std::runtime_error("another build or download is running (build_status, build_cancel)");
    const auto script = fs::absolute(fs::path(ws.engineDir) / name);
    if (!fs::is_regular_file(script)) throw std::runtime_error(name + " not found in the engine directory");
    std::string cmd = quoted(python()) + " " + quoted(script.string());
    for (const auto& a : arguments(step["args"])) cmd += " " + quoted(a);
    ws.startCommand(cmd, step.getStr("shown"), step.getStr("label"));
}

std::string engineFile(const Workspace& ws, const std::string& path) {
    std::ifstream f(fs::path(ws.engineDir) / path, std::ios::binary);
    if (!f) throw std::runtime_error(path + " not found in the engine directory");
    return std::string(std::istreambuf_iterator<char>(f), {});
}

Json namesIn(const Workspace& ws, const std::string& folder) {
    std::vector<std::string> names;
    std::error_code ec;
    for (const auto& e : fs::directory_iterator(fs::path(ws.engineDir) / folder, ec)) names.push_back(e.path().filename().string());
    std::sort(names.begin(), names.end());
    Json out = Json::array();
    for (auto& name : names) out.push(Json::string(std::move(name)));
    return out;
}

// Into game.json, or with "doc" as "rules" into rules.json; "checked" there: the game has to load with the new rules, and does so.
void save(Workspace& ws, const Json& step, const ProjectFileEdit* with) {
    Project& project = ws.project;
    const bool rules = step.getStr("doc") == "rules", checked = step.getBool("checked");
    Json& document = rules ? project.rulesJson : project.manifest;
    Json next = document;
    const auto put = [&next](const std::string& key, const Json& value) {
        if (value.isNull()) next.erase(key);
        else next.set(key, value);
    };
    const Json &keys = step["save"], &values = step["value"];
    if (keys.isString()) put(keys.str(), values);
    for (size_t i = 0; i < keys.items().size(); ++i) put(keys[i].str(), values[i]);
    if (rules && checked) game::loadRules(next);
    std::swap(next, document);
    std::string error;
    if (rules ? !project.saveRules(&error, step.getStr("history"), with) : !project.saveManifest(&error, step.getStr("history"))) {
        document = std::move(next);
        throw std::runtime_error(error);
    }
    if (rules && (checked || step.getBool("reload"))) project.reloadRules();
    if (step.has("saved")) ws.note({rules ? Change::Rules : Change::Project, 0, 0, -1, -1, -1, step.getStr("saved")});
}

// A text file, and what the step saves with it: a new file comes with that or not at all.
void write(Workspace& ws, const Json& step, const std::string& text) {
    const std::string path = step.getStr("write");
    if (!step.getBool("new")) {
        writeProjectText(ws, path, text);
        if (step.has("save")) save(ws, step, nullptr);
        return;
    }
    ProjectFileEdit file{newProjectFile(ws, path), {}, text};
    file.createOnly = true;
    if (step.has("save")) save(ws, step, &file);
    else applyProjectFileEdits(ws.project.dir, {file});
}

// Parts of the map and its things, as one step to undo.
void changeMap(Workspace& ws, const Json& step) {
    const Json &names = step["map"], &values = step["value"];
    if (ws.map.data.worldSpace && step.has("checked")) {
        Json document = ws.map.toJson(), with = Json::object();
        if (values.isNull()) document.erase(names.str());
        else document.set(names.str(), values);
        with.set("map", std::move(document));
        const Json made = ws.call("actor_set", with, step.getStr("checked"));
        if (made.has("error")) throw std::runtime_error(made.getStr("error"));
        return;
    }
    if (!step.getBool("stroke")) ws.map.beginEdit();
    for (const auto& named : step["ids"].items()) ws.map.data.entities.at(size_t(named[size_t(0)].integer())).id = named[size_t(1)].str(); // those that had none
    if (names.isString()) changeMapPart(ws.map, names.str(), values);
    for (size_t i = 0; i < names.size(); ++i) changeMapPart(ws.map, names[i].str(), values[i]);
    changeThings(ws.map, step["things"]);
    ws.map.touched();
}

// Tells the windows what a step changed.
void tell(Workspace& ws, const Json& step) {
    const std::string note = step.getStr("note");
    if (note.empty()) return;
    Change change{step.has("save") || step.has("write") ? Change::Project : Change::Rules, 0, 0, -1, -1, -1, note};
    const std::string kind = step.getStr("kind");
    if (kind == "fx") change.kind = Change::Fx;
    if (kind == "project") change.kind = Change::Project;
    if (kind == "rules") change.kind = Change::Rules;
    if (kind == "map" || step.has("map")) change.kind = Change::Map;
    if (step["cells"].size() == 4) {
        const auto at = [&step](size_t i) { return int(step["cells"][i].integer()); };
        change = {Change::Cells, at(0), at(1), at(2), at(3), -1, note};
    }
    ws.note(std::move(change));
}

// Long texts of an answer, such as sound, do not go through an operation: they get into its result here.
void giveKept(Json& out, const Json& where, const Json& kept) {
    if (kept.isObject()) for (const auto& [name, text] : kept.members()) out.set(name, text);
    if (!kept.isArray()) return;
    Json& list = out.member(where[size_t(0)].str());
    for (size_t i = 0; i < std::min(list.size(), kept.size()); ++i)
        if (kept[i].isString()) list.at(i).set(where[size_t(1)].str(), kept[i]);
}

// `params` lose the texts that stay here.
Json around(Workspace& ws, const std::string& needs, Json& params, std::string& file) {
    Json out = Json::object();
    out.set("dir", Json::string(ws.project.dir));
    const bool open = !ws.project.dir.empty(); // without a project the operations see none of the last one
    std::istringstream words(needs);
    for (std::string need; words >> need;) {
        if (const bool bytes = need.starts_with("bytes:"); bytes || need.starts_with("held:")) {
            const std::string name = need.substr(need.find(':') + 1);
            if (!params[name].isString()) continue;
            if (bytes) file = params.getStr(name);
            params.set(name, Json::string(""));
        } else if (need.starts_with("file:")) file = engineFile(ws, need.substr(5));
        else if (need.starts_with("names:")) out.set(need, namesIn(ws, need.substr(6)));
        else if (need == "map.relief") out.set(need, mapRelief(ws.map.data));
        else if (need == "stamp") out.set(need, newLightStamp());
        else if (need == "lifetime") out.set(need, Json::string(std::to_string(ws.projectLifetime())));
        else if (need == "map.entities") out.set(need, mapEntities(ws));
        else if (need.starts_with("map.")) out.set(need, mapNeed(ws, need.substr(4)));
        else if (!open || need == "simulation" || need == "window" || need == "link") continue;
        else if (need.starts_with("text:")) out.set(need, projectAnswer(ws, "texts", Json::parse("[" + Json::string(need.substr(5)).dump(-1) + "]"))->items()[0]);
        else if (need == "manifest") out.set(need, ws.project.manifest);
        else if (need == "original") out.set(need, Json::string(ws.project.manifest.dump()));
        else if (need == "unsaved") out.set(need, Json::fromBool(ws.project.manifestDirty));
        else if (need == "game.types") out.set(need, balanceTypes(ws));
        else if (need == "game.armorTypes") out.set(need, balanceArmorTypes(ws));
        else if (need.starts_with("rules.")) out.set(need, ws.project.rulesJson[need.substr(6)]);
        else out.set(need, ws.project.manifest[need.substr(9)]); // "manifest."
    }
    return out;
}

Json make(Workspace& ws, const Json& step, const Json& params) {
    const auto first = [&step](const char* kind) { return step[kind].items()[0].str(); };
    const auto with = [&step](const char* kind) -> const Json& { return step[kind].items()[1]; };
    if (step.has("tool")) return runPythonJsonTool(ws.engineDir, step.getStr("tool"), arguments(step["args"]));
    if (step.has("call")) return ws.call(first("call"), with("call"));
    if (step.has("port")) return runProjectPort(ws.engineDir, first("port"), with("port"));
    if (step.has("plugins"))
        return first("plugins") == "runtime" ? studioPluginRuntime() : manageStudioPlugins(ws.engineDir, first("plugins"), with("plugins").str());
    if (step.has("background")) inBackground(ws, step.getStr("background"), step);
    if (step.has("write")) write(ws, step, step.has("from") ? params.getStr(step.getStr("from")) : step.getStr("text"));
    else if (step.has("save")) save(ws, step, nullptr);
    if (step.has("publish")) publishProjectTexts(ws, step["publish"], step.getStr("lock"), step["still"]);
    if (step.has("remove")) removeProjectFile(ws, step.getStr("remove"));
    if (step.has("map") || step.has("things")) changeMap(ws, step);
    if (step.has("log")) ws.log("mcp", step.getStr("log"));
    Json out = step["result"];
    if (step.has("revision")) out.set(step.getStr("revision"), mapNeed(ws, "revision"));
    if (step.has("file")) out.set("text", Json::string(engineFile(ws, step.getStr("file"))));
    if (step.has("read")) out.set("text", Json::string(readProjectText(ws, step.getStr("read"))));
    return out;
}

} // namespace

void registerFledgeOps(Workspace& ws, const char* group) {
    for (auto& op : fledge::editorOps(group)) {
        const auto run = [&ws, group = std::string(group), name = op.name, needs = op.needs](const Json& p) {
            std::string file;
            Json asked = p;
            Json project = around(ws, needs, asked, file);
            const auto next = [&] { return fledge::editorStep(group, name, asked, project, file); };
            Json step = next(), got = Json::array(), kept;
            for (; step.has("ask"); step = next()) {
                const auto& ask = step["ask"].items();
                Json answer = find(ws, ask[0].str(), ask[1], p);
                if (answer.has("kept")) {
                    kept = answer["kept"];
                    answer.erase("kept");
                }
                got.push(std::move(answer));
                project.set("got", got);
            }
            Json out = make(ws, step, p);
            if (step.has("kept")) giveKept(out, step["kept"], kept);
            tell(ws, step);
            return out;
        };
        Workspace::Op made{std::move(op.name), withSimNames(std::move(op.about)), Json::parse(op.schema), run, op.needs == "window", op.needs == "link"};
        if (op.needs.starts_with("simulation")) registerNativeSimulationCheck(ws, std::move(made));
        else ws.registerOp(std::move(made));
    }
}

} // namespace nemi::editor
