#include "apps/editor/core/Workspace.h"
#include "engine/data/Sha256.h"
#include <cstdio>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <algorithm>
using namespace nemi; using namespace nemi::editor;
static std::string hx(const std::string& b){auto h=nemi::data::sha256(b.data(),b.size());std::string o;char t[3];for(auto x:h){std::snprintf(t,3,"%02x",x);o+=t;}return o;}
static std::string slurp(const std::filesystem::path& p){std::ifstream f(p,std::ios::binary);std::stringstream s;s<<f.rdbuf();return s.str();}
static void drop(Json& d){for(const char* n:{"cornersBlob","blob","splatBlob"})if(d.isObject())d.erase(n);if(d.isObject())for(auto&[k,v]:d.membersMut())drop(v);if(d.isArray())for(Json& v:d.itemsMut())drop(v);}
int main(int, char** v) {
    std::ifstream in(v[1]); std::string line, suf = v[2]; int n = 0;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        Json c = Json::parse(line); const std::string dir = c.getStr("dir") + suf;
        std::printf("== %d\n", n++);
        Workspace ws; ws.engineDir = v[3]; std::string err;
        if (!ws.openGame(dir, &err, Workspace::DescriptorPolicy::DeferUntilMigration)) { std::printf("! %s\n", err.c_str()); continue; }
        auto show = [&] {
            for (auto& ch : ws.changes) { std::printf("~%d %s", int(ch.kind), ch.text.c_str()); if (ch.kind == Change::Cells) std::printf(" %d %d %d %d", ch.x0, ch.y0, ch.x1, ch.y1); std::printf("\n"); }
            ws.changes.clear();
            for (auto& a : ws.activity) std::printf("#%s %d %s\n", a.source.c_str(), a.error, a.text.c_str());
            ws.activity.clear();
            Json j = ws.map.toJson(); drop(j);
            std::printf("r%llu d%d u%zu r%zu %s %s %s\n", (unsigned long long)ws.map.revision, ws.map.dirty, ws.map.undoDepth(), ws.map.redoDepth(), hx(j.dump(-1)).substr(0,10).c_str(), hx(ws.project.manifest.dump(-1)).substr(0,10).c_str(), hx(ws.project.rulesJson.dump(-1)).substr(0,10).c_str());
            std::vector<std::string> all;
            for (auto& e : std::filesystem::recursive_directory_iterator(dir)) if (e.is_regular_file()) { auto f = e.path().lexically_relative(dir).generic_string(); if (!f.ends_with(".lock")) all.push_back(f); }
            std::sort(all.begin(), all.end()); std::string h; for (auto& f : all) h += f + hx(slurp(dir + "/" + f)) + "\n";
            std::printf("f%zu %s\n", all.size(), hx(h).substr(0,10).c_str());
            if (v[4]) for (auto& f : all) std::printf("  %s %s\n", f.c_str(), hx(slurp(dir + "/" + f)).substr(0,10).c_str());
        };
        show();
        for (auto& a : c["calls"].items()) {
            const std::string w = a[0].str();
            if (w == "undo project") { std::string e; bool ok = ws.project.historyStep(false, ws.project.historyVersion(), &e); std::printf("%s %d %s\n", w.c_str(), ok, e.c_str()); }
            else { Json r = ws.call(w, a[1], a[2].str()); std::printf("%s %s\n", w.c_str(), r.dump(-1).c_str()); }
            show();
        }
        std::fflush(stdout);
    }
}
