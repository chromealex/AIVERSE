#include "apps/editor/core/Workspace.h"
#include "engine/data/Sha256.h"
#include <cstdio>
#include <fstream>
#include <sstream>
#include <filesystem>
using namespace nemi; using namespace nemi::editor;
static std::string hx(const std::string& b){auto h=nemi::data::sha256(b.data(),b.size());std::string o;char t[3];for(auto x:h){std::snprintf(t,3,"%02x",x);o+=t;}return o;}
static std::string slurp(const std::string& p){std::ifstream f(p,std::ios::binary);std::stringstream s;s<<f.rdbuf();return f?s.str():std::string("-");}
int main(int, char** v) {
    std::ifstream in(v[1]); std::string line, suffix = v[2]; int n = 0;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        Json c = Json::parse(line); const std::string dir = c.getStr("dir") + suffix;
        std::printf("== %d\n", n++);
        Project p; std::string err;
        auto show = [&] {
            Json s = p.historyStatus(); std::string ver = s.getStr("version"); s.erase("version"); s.erase("bytes"); s.erase("persistenceWarning");
            std::printf("%s %s w%d|", s.dump(-1).c_str(), ver.substr(ver.rfind(':')).c_str(), int(!p.historyPersistenceWarning.empty()));
            for (auto& f : p.rulesFiles()) std::printf("%s:%s ", f.c_str(), hx(slurp(dir + "/" + f)).substr(0, 12).c_str());
            std::printf("g:%s h:%s n:%s\n", hx(slurp(dir + "/game.json")).substr(0, 12).c_str(), hx(slurp(dir + "/.aiverse-cache/project-history.json")).substr(0, 12).c_str(), hx(slurp(dir + "/maps/zznew.json")).substr(0, 12).c_str());
            std::printf("%s %s\n", hx(p.manifest.dump(-1)).c_str(), hx(p.rulesJson.dump(-1)).c_str());
        };
        if (!p.load(dir, &err)) { std::printf("! %s\n", err.c_str()); continue; }
        show(); std::string old = p.historyVersion();
        for (auto& a : c["steps"].items()) {
            const std::string w = a[0].str(); err.clear(); bool ok = true;
            if (w == "rules") { Json* at = jsonPath(p.rulesJson, a[1].str(), true); *at = a[2]; }
            if (w == "game") { Json* at = jsonPath(p.manifest, a[1].str(), true); *at = a[2]; }
            if (w == "norules") p.rulesJson.erase(a[1].str());
            if (w == "nogame") p.manifest.erase(a[1].str());
            if (w == "save") ok = p.saveRules(&err, a[1].str());
            if (w == "savenew") { ProjectFileEdit e{std::filesystem::path(dir) / "maps/zznew.json", {}, a[2].str()}; e.createOnly = true; ok = p.saveRules(&err, a[1].str(), &e); }
            if (w == "savegame") ok = p.saveManifest(&err, a[1].str());
            if (w == "undo") ok = p.historyStep(false, p.historyVersion(), &err);
            if (w == "redo") ok = p.historyStep(true, p.historyVersion(), &err);
            if (w == "stale") { ok = p.historyStep(false, old, &err); }
            if (w == "reload") { ok = p.reloadRules(); }
            if (w == "dirty") p.rulesDirty = true;
            if (w == "dirtygame") p.manifestDirty = true;
            if (w == "hurt") { auto h = dir + "/.aiverse-cache/project-history.json"; auto t = slurp(h); if (t.size() > 1) { t[t.size()*size_t(a[1].toDouble())/10000] = a[2].str()[0]; std::ofstream(h, std::ios::binary) << t; } }
            if (w == "staged") try { auto es = p.stageDirtySave(); std::string all; for (auto& e : es) { std::ofstream(e.path, std::ios::binary) << e.after; all += hx(e.before) + hx(e.after); } err = hx(all); } catch (const std::exception& x) { ok = false; err = x.what(); }
            if (w == "open") ok = p.load(dir, &err);
            if (w == "touch") { std::ofstream(dir + "/" + a[1].str(), std::ios::app | std::ios::binary) << "\n"; }
            if (w == "rmnew") std::filesystem::remove(dir + "/maps/zznew.json");
            old = p.historyVersion();
            std::printf("%s %d %s\n", w.c_str(), ok, err.c_str()); show();
        }
        std::fflush(stdout);
    }
}
