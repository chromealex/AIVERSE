// Agent operations for a game's own screens that need the engine: sprites, deformations, and ui_preview, which draws one screen (or the
// start of the game) in the real client. The operations on files are in apps/editor/fledge/ui_ops.fdg.
#include "apps/editor/fledge/Names.h"
#include "UiOps.h"
#include "FledgeOps.h"
#include "engine/render/SpriteDeformation.h"
#include "engine/view/game/DeformationProjection.h"
#include "tools/art2d/UiSprites.h"
#include "ShellCommand.h"
#include "BrandingOps.h"            // base64Encode
#include "apps/editor/Devices.h"
#include "tools/branding/BrandImage.h"

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {

Json str(const std::string& s) { return Json::string(s); }

const fs::path& requireGame(const Workspace& ws, fs::path& out) {
    if (ws.project.dir.empty()) throw std::runtime_error("no game is open (open_game)");
    out = fs::path(ws.project.dir);
    return out;
}

bool screenName(const std::string& n) { return fledge::isName(fledge::NameKind::Screen, n); }

} // namespace

// directory that holds the engine assets as "engine/..." next to the client (the client reads them
// relative to its working directory when NEMI_CONTENT points at a project folder)
fs::path engineAssetsRoot(const Workspace& ws, const std::string& exe) {
    // a folder with only engine/ in it: the client's own content folder also holds a sample game, whose
    // files would fill in for what the project lacks (audio.json, fx) through the relative-path fallback
    fs::path src = fs::path(ws.engineDir) / "engine" / "assets";
    const fs::path dir = fs::path(exe).parent_path();
    for (fs::path c : {dir / "content" / "engine", dir.parent_path() / "Resources" / "content" / "engine"}) {
        std::error_code ec;
        if (fs::exists(c / "ui" / "theme.rcss", ec)) { src = c; break; }   // the client's copy matches its code
    }
    const fs::path root = fs::temp_directory_path() / "rts-ui-preview";
    std::error_code ec;
    fs::create_directories(root, ec);
    fs::copy(src, root / "engine", fs::copy_options::recursive | fs::copy_options::update_existing, ec);
    return root;
}

namespace {

bool readPpm(const fs::path& p, branding::Image& img) {
    std::ifstream f(p, std::ios::binary);
    std::string magic;
    int w = 0, h = 0, maxv = 0;
    if (!(f >> magic >> w >> h >> maxv) || magic != "P6" || w <= 0 || h <= 0) return false;
    f.get();
    std::vector<unsigned char> rgb(size_t(w) * size_t(h) * 3);
    if (!f.read(reinterpret_cast<char*>(rgb.data()), std::streamsize(rgb.size()))) return false;
    img.width = w; img.height = h;
    img.rgba.resize(size_t(w) * size_t(h) * 4);
    for (size_t i = 0, n = size_t(w) * size_t(h); i < n; ++i) {
        img.rgba[i * 4] = rgb[i * 3]; img.rgba[i * 4 + 1] = rgb[i * 3 + 1]; img.rgba[i * 4 + 2] = rgb[i * 3 + 2]; img.rgba[i * 4 + 3] = 255;
    }
    return true;
}

std::string shellArg(const std::string& s) {
#if defined(_WIN32)
    std::string out = "\"";
    for (char c : s) { if (c == '"') out += "\\\""; else out += c; }
    return out + "\"";
#else
    std::string out = "'";
    for (char c : s) { if (c == '\'') out += "'\\''"; else out += c; }
    return out + "'";
#endif
}

std::string luaSyntax(const std::string& code, const std::string& name) {
    lua_State* L = luaL_newstate();
    std::string err;
    if (luaL_loadbufferx(L, code.data(), code.size(), name.c_str(), "t") != LUA_OK) err = lua_tostring(L, -1);
    lua_close(L);
    return err;
}

std::string runCapture(const std::string& cmd, int& rc) {
#if defined(_WIN32)
    FILE* pipe = shellOpen(cmd);
#else
    FILE* pipe = popen(cmd.c_str(), "r");
#endif
    if (!pipe) { rc = -1; return {}; }
    std::string out;
    char buf[512];
    while (std::fgets(buf, sizeof buf, pipe)) out += buf;
#if defined(_WIN32)
    rc = shellClose(pipe);
#else
    rc = pclose(pipe);
#endif
    return out;
}

} // namespace

std::optional<Json> uiAnswer(const std::string& what, const Json& with) {
    if (what != "lua") return {};
    Json out = Json::array();
    for (const auto& piece : with.items()) out.push(str(luaSyntax(piece[size_t(1)].str(), piece[size_t(0)].str())));
    return out;
}

void registerUiOps(Workspace& ws) {
    registerFledgeOps(ws, "ui");
    const auto spriteSchema = Json::parse(R"({
        "type":"object","additionalProperties":false,
        "properties":{
            "style":{"type":"string","enum":["auto","illustrated","modern","flat","candy","pixel","relic","neon"]},
            "variant":{"type":"integer","minimum":1,"maximum":100,"description":"Illustrated design. Omit to derive from seed."},
            "component":{"type":"object","additionalProperties":false,"required":["kind"],"properties":{
                "kind":{"enum":["frame","button","buttons","checkbox","radio","switch","slider","progress"]},
                "width":{"type":"integer","minimum":1,"maximum":4096},
                "height":{"type":"integer","minimum":1,"maximum":4096},
                "state":{"enum":["normal","hover","pressed","disabled"]},
                "value":{"type":"integer","minimum":0,"maximum":100},
                "horizontal":{"type":"string","enum":["stretch","repeat","round","mirror"]},
                "vertical":{"type":"string","enum":["stretch","repeat","round","mirror"]},
                "centerMode":{"type":"string","enum":["stretch","repeat","round","mirror"]},
                "checked":{"type":"boolean"},"transparent":{"type":"boolean"},
                "border":{"type":"string","pattern":"^#[0-9a-fA-F]{6}$"},
                "ornament":{"type":"string","pattern":"^#[0-9a-fA-F]{6}$"},
                "surface":{"type":"string","pattern":"^#[0-9a-fA-F]{6}$"},
                "mark":{"type":"string","pattern":"^#[0-9a-fA-F]{6}$"}
            }},
            "expanded":{"type":"boolean","description":"Include all 50 resource icons. Default is 10."},
            "seed":{"type":"integer","minimum":0,"maximum":4294967295,"description":"Auto or illustrated. Omit for a new style."},
            "scale":{"type":"integer","enum":[1,2]},
            "accent":{"type":"string","pattern":"^#[0-9a-fA-F]{6}$"}
        },"required":["style"]})");
    auto bake = [](const Json& args) {
        art2d::UiRecipe recipe;
        recipe.style = args.getStr("style");
        if (args.has("expanded") && args["expanded"].type()!=Json::Type::Bool)
            throw std::invalid_argument("expanded must be a boolean");
        recipe.expanded = args.getBool("expanded");
        if (args.has("component")) {
            if (!args["component"].isObject()) throw std::invalid_argument("Expected a control object");
            recipe.component=args["component"];
        }
        if (args.has("variant")) {
            double n = args["variant"].toDouble(-1);
            if (!(n>=1 && n<=100) || n!=int(n)) throw std::invalid_argument("Variant must be 1..100");
            recipe.variant = int(n);
        }
        if (args.has("seed")) {
            const double n = args["seed"].toDouble(-1);
            if (!(n>=0 && n<=UINT32_MAX) || n!=uint32_t(n))
                throw std::invalid_argument("Seed must be an unsigned 32-bit integer");
            recipe.seed = uint32_t(n);
        }
        if (args.has("scale")) {
            const auto& scale = args["scale"];
            if (!scale.isNumber() || (scale.toDouble()!=1 && scale.toDouble()!=2))
                throw std::invalid_argument("Scale must be 1 or 2");
            recipe.scale = int(scale.toDouble());
        }
        if (args.has("accent")) {
            recipe.accent = args.getStr("accent");
            if (recipe.accent.empty()) throw std::invalid_argument("Accent must be #RRGGBB");
        }
        return art2d::bakeUiSprites(recipe);
    };
    ws.registerOp({"object_deformation_preview",
        "Sample a local 3D deformation at interior anchors. Save recipe to types.<id>.view.deformation. Positions and radii use mesh-local units.",
        Json::parse(R"({"type":"object","properties":{"recipe":{"type":"object"},"hp":{"type":"number","minimum":0,"maximum":1}},"required":["recipe"]})"),
        [](const Json& args){
            const auto& recipe=args["recipe"];
            const double hp=args.has("hp")?args["hp"].toDouble(NAN):0;
            if(!(hp>=0&&hp<=1))throw std::invalid_argument("Invalid preview health");
            auto shape=game::readDeformation(recipe,false);
            const auto pushes=game::deformationPushes(shape,float(hp));
            Json out=Json::object(),zones=Json::array();
            for(const auto& zone:recipe["interiors"].items()){
                Json row=Json::object();
                row.set("node",Json::string(zone.getStr("node")));
                row.set("visible",Json::fromBool(game::interiorVisible(zone,pushes)));
                zones.push(std::move(row));
            }
            out.set("interiors",std::move(zones));
            out.set("activePoints",Json::number(int64_t(pushes.size())));
            return out;
        }});
    ws.registerOp({"sprite_deformation_preview",
        "Preview sprite deformation with any number of points [{x,y,radius,dx,dy}] in normalized frame coordinates and optional byHealth, columns and rows (integers 2-48, default 12 by 8). Returns source UV and displaced XY for each point and triangle indices. Save recipe to types.<id>.sprite.deformation via rules_set.",
        Json::parse(R"({"type":"object","properties":{"recipe":{"type":"object"},"hp":{"type":"number","minimum":0,"maximum":1}},"required":["recipe"]})"),
        [](const Json& args){
            const auto mesh=render::makeSpriteDeformation(args["recipe"]);
            const double hp=args.has("hp")?args["hp"].toDouble(NAN):0;
            if(!std::isfinite(hp)||hp<0||hp>1)throw std::invalid_argument("Invalid preview health");
            Json out=Json::object(),points=Json::array(),indices=Json::array();
            const auto amount=mesh.amount(float(hp));
            for(const auto& p:mesh.points){
                Json point=Json::array();
                for(float n:{p.uv.x,p.uv.y,p.uv.x+p.offset.x*amount,p.uv.y+p.offset.y*amount})
                    point.push(Json::number(double(n),7));
                points.push(std::move(point));
            }
            mesh.triangles([&](int a,int b,int c){
                for(int i:{a,b,c})indices.push(Json::number(int64_t(i)));
            });
            out.set("columns",Json::number(int64_t(mesh.columns)));
            out.set("rows",Json::number(int64_t(mesh.rows)));
            out.set("points",std::move(points));out.set("indices",std::move(indices));return out;
        }});
    ws.registerOp({"ui_sprites_preview",
        "Preview a UI atlas. Optional component selects a modular widget or a 16-role button set. Reuse the seed and options for creation.",
        spriteSchema, [bake](const Json& args) {
            auto sheet = bake(args);
            Json reply = sheet.manifest;
            reply.set("png_base64",str(base64Encode(branding::encodePng(sheet.image))));
            return reply;
        }});
    Json createSchema = spriteSchema;
    createSchema.member("properties").set("name",Json::parse(R"({"type":"string","pattern":"^[a-zA-Z0-9_-]{1,48}$"})"));
    createSchema.member("required").push(str("name"));
    ws.registerOp({"ui_sprites_create",
        "Create ui/sprites/<name>/sprites.png, sprites.rcss, sprites.json and optional control parts. Requires a new name. No screen edits.",
        createSchema, [&ws,bake](const Json& args) {
            fs::path game;
            requireGame(ws,game);
            const auto name = args.getStr("name");
            if (!screenName(name)) throw std::invalid_argument("Invalid sprite pack name");
            auto sheet = bake(args);
            auto dir = game;
            for (auto part : {"ui","sprites"}) {
                dir /= part;
                std::error_code ec;
                if (fs::is_symlink(fs::symlink_status(dir,ec)) ||
                    (!fs::create_directory(dir,ec) && ec) || !fs::is_directory(fs::symlink_status(dir,ec)))
                    throw std::runtime_error("Sprite export needs ordinary project directories");
            }
            art2d::exportUiSprites(sheet,dir/name);
            Json reply = sheet.manifest;
            reply.set("stylesheet",str("ui/sprites/"+name+"/sprites.rcss"));
            return reply;
        }});

    ws.registerOp({"ui_preview",
        "Render a screen of the game in the real game client and return a PNG: the game's start screen, or "
        "'screen' (popups open over the start screen) with 'params' (ui.open parameters) and 'profile' (fields merged "
        "into a scratch profile: the player's save is never touched). Size: 'device' (ui_api / device_list ids, e.g. "
        "iphone-x, pixel-7) + 'landscape' (the device's safe area is applied and its cut-out drawn), or width / height; 'lang'. 'lua' runs after the screen opens (switch a tab, "
        "fill a list). Returns the image and the client log (Lua errors, RmlUi warnings). Needs a display (desktop).",
        Json::parse(R"({"properties": {"screen": {"type": "string"}, "params": {"type": "object"}, "profile": {"type": "object"},
            "device": {"type": "string"}, "landscape": {"type": "boolean"}, "width": {"type": "integer"}, "height": {"type": "integer"},
            "lang": {"type": "string"}, "lua": {"type": "string"}, "frames": {"type": "integer"},
            "frame": {"type": "boolean", "description": "draw the device cut-out and home indicator, default true"}}})"),
        [&ws](const Json& p) { return runUiPreview(ws, p, std::string()); }});
}

std::string runGameClient(const Workspace& ws, const std::vector<std::pair<std::string, std::string>>& env,
                          const std::vector<std::string>& args, int& rc) {
    if (ws.gameExe.empty() || !fs::exists(ws.gameExe)) throw std::runtime_error("game client (NemiGame) not found next to the editor / nemimcp");
    if (ws.project.dir.empty()) throw std::runtime_error("no game is open: call open_game first");
    const fs::path cwd = engineAssetsRoot(ws, ws.gameExe);
    std::string argText;
    for (const auto& a : args) argText += " " + shellArg(a);
#if defined(_WIN32)
    _putenv_s("NEMI_CONTENT", ws.project.dir.c_str());
    for (const auto& [k, v] : env) _putenv_s(k.c_str(), v.c_str());
    const std::string cmd = "cd /d " + shellArg(cwd.string()) + " && " + shellArg(ws.gameExe) + argText + " 2>&1";
    std::string out = runCapture(cmd, rc);
    for (const auto& kv : env) _putenv_s(kv.first.c_str(), "");
    return out;
#else
    std::string cmd = "cd " + shellArg(cwd.string()) + " && NEMI_CONTENT=" + shellArg(ws.project.dir);
    for (const auto& [k, v] : env) cmd += " " + k + "=" + shellArg(v);
    cmd += " " + shellArg(ws.gameExe) + argText + " 2>&1";
    return runCapture(cmd, rc);
#endif
}

// ui_preview's client run, shared with the localization fit check (i18n_fit_check): `textReport` set
// makes the client write UiLayer::textOverflows() of its last frames there (NEMI_UI_TEXT_REPORT).
Json runUiPreview(Workspace& ws, const Json& p, const std::string& textReport) {
    fs::path g; requireGame(ws, g);
    if (ws.gameExe.empty() || !fs::exists(ws.gameExe)) throw std::runtime_error("game client (NemiGame) not found next to the editor / nemimcp");
    int w = int(p["width"].integer(0)), h = int(p["height"].integer(0));
    std::string devName;
    if (p.has("device")) {
        const DeviceProfile* d = findDevice(p.getStr("device"));
        if (!d || d->w <= 0) throw std::runtime_error("unknown device '" + p.getStr("device") + "' (device_list)");
        w = d->w; h = d->h; devName = d->name;
        const bool portraitNative = d->w < d->h;
        if (p.getBool("landscape") == portraitNative) std::swap(w, h);
    }
    if (w <= 0 || h <= 0) {
        const bool portrait = ws.project.manifest.getStr("orientation") == "portrait";
        w = portrait ? 390 : 1280; h = portrait ? 844 : 720;
    }
    w = std::clamp(w, 200, 3000); h = std::clamp(h, 200, 3000);
    const fs::path tmp = fs::temp_directory_path() / ("rts-ui-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directories(tmp / "save");
    const fs::path shot = tmp / "shot.ppm";
    std::string args = " --size " + std::to_string(w) + "x" + std::to_string(h);
    if (p.has("lang")) args += " --lang " + shellArg(p.getStr("lang"));
    if (p.has("screen")) {
        if (!screenName(p.getStr("screen"))) throw std::runtime_error("bad screen name");
        if (!fs::exists(g / "ui" / "screens" / (p.getStr("screen") + ".rml"))) throw std::runtime_error("no screen '" + p.getStr("screen") + "' (ui_screen_list)");
        args += " --ui-screen " + shellArg(p.getStr("screen"));
        if (p.has("params")) args += " --ui-params " + shellArg(p["params"].dump(-1));
        if (p.has("profile")) args += " --ui-profile " + shellArg(p["profile"].dump(-1));
        if (p.has("lua")) args += " --ui-lua " + shellArg(p.getStr("lua"));
    }
    // the device's safe area (notch, home indicator) reaches the screens as game.safeArea()
    Insets4 safe{};
    const DeviceProfile* dev = p.has("device") ? findDevice(p.getStr("device")) : nullptr;
    if (dev) safe = (w > h) == (dev->w < dev->h) ? dev->landscape : dev->portrait;
    char safeEnv[96];
    std::snprintf(safeEnv, sizeof safeEnv, "%g,%g,%g,%g", safe.left, safe.top, safe.right, safe.bottom);
    const int frames = int(std::clamp<int64_t>(p["frames"].integer(30), 5, 600));
    const fs::path cwd = engineAssetsRoot(ws, ws.gameExe);
    std::string cmd;
#if defined(_WIN32)
    _putenv_s("NEMI_CONTENT", g.string().c_str());
    _putenv_s("NEMI_UI_SAVE_DIR", (tmp / "save").string().c_str());
    _putenv_s("NEMI_SCREENSHOT", shot.string().c_str());
    _putenv_s("NEMI_EXIT_AFTER_FRAMES", std::to_string(frames).c_str());
    _putenv_s("NEMI_SPLASH", "off");
    _putenv_s("NEMI_AUDIO", "off");
    _putenv_s("NEMI_UI_SAFE_AREA", safeEnv);
    _putenv_s("NEMI_UI_TEXT_REPORT", textReport.c_str());
    cmd = "cd /d " + shellArg(cwd.string()) + " && " + shellArg(ws.gameExe) + args + " 2>&1";
#else
    cmd = "cd " + shellArg(cwd.string()) + " && NEMI_CONTENT=" + shellArg(g.string()) + " NEMI_UI_SAVE_DIR=" + shellArg((tmp / "save").string()) +
          " NEMI_SCREENSHOT=" + shellArg(shot.string()) + " NEMI_EXIT_AFTER_FRAMES=" + std::to_string(frames) +
          " NEMI_SPLASH=off NEMI_AUDIO=off NEMI_UI_SAFE_AREA=" + shellArg(safeEnv) +
          (textReport.empty() ? std::string() : " NEMI_UI_TEXT_REPORT=" + shellArg(textReport)) + " " + shellArg(ws.gameExe) + args + " 2>&1";
#endif
    int rc = 0;
    const std::string out = runCapture(cmd, rc);
    Json log = Json::array();
    std::istringstream ls(out);
    for (std::string line; std::getline(ls, line);)
        if (line.find("[lua]") != std::string::npos || line.find("[ui warning]") != std::string::npos || line.find("[ui error]") != std::string::npos ||
            line.rfind("error", 0) == 0 || line.rfind("Error", 0) == 0)
            if (log.items().size() < 60) log.push(str(line));
    branding::Image img;
    const bool ok = readPpm(shot, img);
    std::error_code ec;
    fs::remove_all(tmp, ec);
    if (!ok) throw std::runtime_error("the client did not produce a screenshot (exit " + std::to_string(rc) + "):\n" + out.substr(out.size() > 3000 ? out.size() - 3000 : 0));
    if (dev && p.getBool("frame", true)) {   // the cut-out and home indicator over the picture: what covers the UI
        const splash::Color black{0, 0, 0, 255}, bar{235, 235, 235, 255};
        const bool landscape = w > h;
        const float k = float(img.width) / float(w);   // points -> screenshot pixels (Retina: 2)
        auto rect = [&](float x, float y, float rw, float rh, splash::Color c) {
            branding::fillRect(img, int(x * k), int(y * k), std::max(1, int(rw * k)), std::max(1, int(rh * k)), c);
        };
        if (dev->cutout != Cutout::None && dev->cutW > 0) {
            const float cw = dev->cutW, ch = std::max(dev->cutH, 8.0f), cy = dev->cutY;
            if (!landscape) rect((float(w) - cw) / 2, cy, cw, ch, black);
            else rect(cy, (float(h) - cw) / 2, ch, cw, black);
        }
        if (dev->touch && (landscape ? dev->landscape.bottom : dev->portrait.bottom) > 0) {
            const float bw = std::min(134.0f, float(w) / 3);
            rect((float(w) - bw) / 2, float(h) - 9, bw, 5, bar);
        }
    }
    if (std::max(img.width, img.height) > 1600) {   // a reasonable MCP payload
        const float k = 1600.0f / float(std::max(img.width, img.height));
        img = branding::resize(img, std::max(1, int(img.width * k)), std::max(1, int(img.height * k)));
    }
    Json r = Json::object();
    r.set("png_base64", str(base64Encode(branding::encodePng(img))));
    r.set("width", Json::number(int64_t(w)));
    r.set("height", Json::number(int64_t(h)));
    r.set("log", log);
    r.set("summary", str("Превью " + (p.has("screen") ? "экрана " + p.getStr("screen") : std::string("стартового экрана")) +
                         (devName.empty() ? "" : " на " + devName) + " " + std::to_string(w) + "×" + std::to_string(h)));
    return r;
}

} // namespace nemi::editor
