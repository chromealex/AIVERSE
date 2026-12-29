#include "apps/editor/core/MapDoc.h"
#include "engine/data/Sha256.h"
#include <cstdio>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <filesystem>
using namespace nemi; using namespace nemi::editor;
static std::vector<std::pair<std::string,std::string>> files;
static std::string hx(const std::string& b){auto h=nemi::data::sha256(b.data(),b.size());std::string o;char t[3];for(auto x:h){std::snprintf(t,3,"%02x",x);o+=t;}return o;}
static void take(Json& o, const char* f, const char* b) { if (o.has(b)) { files.push_back({o.getStr(f), o[b].str()}); o.erase(b); } }
static void say(MapDoc& m) { std::printf("r%llu d%s u%zu r%zu n%zu/%zu %dx%d\n", (unsigned long long)m.revision, m.dirty ? "true" : "false", m.undoDepth(), m.redoDepth(), m.data.entities.size(), m.data.roads.size(), m.data.w, m.data.h); }
int main(int, char** v) {
    std::ifstream in(v[1]); std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        Json c = Json::parse(line);
        const std::string root = c.getStr("root"), file = c.getStr("file");
        std::printf("== %s\n", file.c_str());
        MapDoc m; std::string err;
        if (!m.load(root + "/" + file, &err)) { std::printf("! %s\n", err.c_str()); continue; }
        std::printf("missing %s\n", err.c_str());
        auto run = [&](const Json& a) {
            const std::string w = a[0].str(); std::string said;
            auto I = [&](int k) { return int(a[size_t(k)].integer()); }; auto S = [&](int k) { return a[size_t(k)].str(); };
            auto& d = m.data;
            static std::optional<MapDoc::CompoundEdit> ce;
            try {
                if (w == "begin") m.beginEdit();
                else if (w == "begin_compound") { if (ce) throw 1; ce.emplace(m); }
                else if (w == "commit") { if (!ce) throw 1; ce->commit(); ce.reset(); }
                else if (w == "cancel") ce.reset();
                else if (w == "undo") m.undo(); else if (w == "redo") m.redo();
                else if (w == "merge") m.mergeUndoSince(size_t(I(1))); else if (w == "abandon") m.abandonSince(size_t(I(1)));
                else if (w == "add") { MapData t; std::string e2; Json j = Json::object(), l = Json::array(); l.push(a[1]); j.set("entities", l); if (!MapDoc::parseJson(j, t, &e2)) throw 1; said = std::to_string(m.addEntity(t.entities[0])); }
                else if (w == "remove") m.removeEntity(I(1));
                else if (w == "road") said = m.toggleRoad(I(1), I(2)) ? "true" : "false";
                else if (w == "noroad") m.removeRoad(size_t(I(1)));
                else if (w == "resize") m.resize(I(1), I(2)); else if (w == "corners") m.setCorners(I(1) != 0);
                else if (w == "paint") m.paint(I(1), I(2), I(3), S(4)[0]); else if (w == "paintrect") m.paintRect(I(1), I(2), I(3), I(4), S(5)[0]);
                else if (w == "level") m.setLevel(I(1), I(2), I(3), I(4)); else if (w == "levelrect") m.setLevelRect(I(1), I(2), I(3), I(4), I(5));
                else if (w == "field") m.paintField(I(1), I(2), I(3), S(4), I(5)); else if (w == "fieldrect") m.paintFieldRect(I(1), I(2), I(3), I(4), S(5), I(6));
                else if (w == "region") m.paintRegion(I(1), I(2), I(3), S(4)[0]); else if (w == "regionrect") m.paintRegionRect(I(1), I(2), I(3), I(4), S(5)[0]);
                else if (w == "raise") m.raise(I(1), I(2), I(3), I(4)); else if (w == "ramps") m.autoRamps();
                else if (w == "mirror") { if (I(1)) m.mirrorPoint(); else m.mirrorHorizontal(); }
                else if (w == "label") m.setHistoryLabel(m.historyMark(), S(1));
                else if (w == "labels") { for (size_t i = 0; i < m.undoDepth(); ++i) said += (i ? "|" : "") + m.historyLabel(m.undoId(i)); said += "/"; for (size_t i = 0; i < m.redoDepth(); ++i) said += (i ? "|" : "") + m.historyLabel(m.redoId(i)); }
            } catch (...) { said = "!"; }
            (void)d; std::printf("%s %s ", w.c_str(), said.c_str()); say(m);
        };
        for (auto& a : c["steps"].items()) run(a);
        run(Json::parse("[\"cancel\"]"));
        const std::string n = std::to_string(c.getInt("n"));
        auto slurp = [](const std::filesystem::path& p) { std::ifstream f(p, std::ios::binary); std::stringstream t; t << f.rdbuf(); return t.str(); };
        auto show = [&] {
            say(m); std::printf("w %s\n", m.historyPersistenceWarning().c_str());
            Json j = m.toJson(false); if (auto* w = j.find("world"); w && w->find("bodies")) for (size_t i = 0; i < w->find("bodies")->size(); ++i) if (auto* t = w->find("bodies")->at(i).find("terrain")) { take(*t, "cornersFile", "cornersBlob"); if (auto* e = t->find("detail")) take(*e, "file", "blob"); }
            std::printf("%s\n", hx(j.dump(-1)).c_str());
            std::vector<std::string> all;
            for (auto& e : std::filesystem::directory_iterator(root + "/maps")) { auto f = e.path().filename().string(); if (f.starts_with("m" + n + ".") || f.starts_with("s" + n + ".")) all.push_back(f); }
            for (auto k : {"m", "s"}) for (auto x : {".json", ".dirty", ".json.tmp"}) { auto f = ".aiverse-cache/map-history-" + hx(k + n + ".json") + x; if (std::filesystem::exists(root + "/maps/" + f)) all.push_back(f); }
            std::sort(all.begin(), all.end());
            for (auto& f : all) std::printf("%s:%s ", f.c_str(), hx(slurp(root + "/maps/" + f)).substr(0, 10).c_str());
            std::printf("\n");
        };
        for (auto& a : c["files"].items()) {
            const std::string w = a[0].str(); err.clear(); bool ok = true;
            if (w == "edit") run(a[1]);
            if (w == "save") ok = m.save(root + "/" + a[1].str(), &err);
            if (w == "load") ok = m.load(root + "/" + a[1].str(), &err);
            if (w == "touch") std::ofstream(root + "/" + a[1].str(), std::ios::app) << " ";
            if (w == "mark") { std::filesystem::create_directories(root + "/maps/.aiverse-cache"); std::ofstream(root + "/maps/.aiverse-cache/map-history-" + hx("m" + n + ".json") + ".dirty") << "x"; }
            if (w == "rmside") for (auto x : {".r16", ".d.r16", ".detail.r16", ".b0.r16"}) std::filesystem::remove(root + "/maps/m" + n + x);
            if (w == "reset") m.reset(9, 7);
            std::printf("%s %d %s\n", w.c_str(), ok, err.c_str()); show();
        }
        std::fflush(stdout);
    }
}
