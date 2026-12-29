#include "apps/editor/core/MapDoc.h"
#include "engine/data/Sha256.h"
#include <cstdio>
#include <fstream>
#include <sstream>
using namespace nemi; using namespace nemi::editor;
static std::vector<std::pair<std::string,std::string>> files;
static std::string hx(const std::string& b){auto h=nemi::data::sha256(b.data(),b.size());std::string o;char t[3];for(auto x:h){std::snprintf(t,3,"%02x",x);o+=t;}return o;}
static void take(Json& o, const char* f, const char* b) { if (o.has(b)) { files.push_back({o.getStr(f), o[b].str()}); o.erase(b); } }
static void say(MapDoc& m) { std::printf("r%llu d%s u%zu r%zu n%zu/%zu %dx%d\n", (unsigned long long)m.revision, m.dirty ? "true" : "false", m.undoDepth(), m.redoDepth(), m.data.entities.size(), m.data.roads.size(), m.data.w, m.data.h); }
static int cases = 0;
int main(int, char** v) {
    std::ifstream in(v[1]); std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        Json c = Json::parse(line);
        const std::string root = c.getStr("root"), file = c.getStr("file"), name = std::filesystem::path(file).filename().string();
        std::printf("== %s %d\n", file.c_str(), cases++);
        const std::string dir = root + "/maps/.aiverse-cache"; std::filesystem::create_directories(dir);
        { std::ofstream(dir + "/map-history-" + hx(name) + ".json", std::ios::binary) << c.getStr("text"); std::filesystem::remove(dir + "/map-history-" + hx(name) + ".dirty"); }
        MapDoc m; std::string err;
        if (!m.load(root + "/" + file, &err)) { std::printf("no load\n"); continue; }
        std::printf("w %s\n", m.historyPersistenceWarning().c_str());
        for (size_t i = 0; i < m.undoDepth(); ++i) std::printf("%s|", m.historyLabel(m.undoId(i)).c_str());
        for (size_t i = 0; i < m.redoDepth(); ++i) std::printf("%s|", m.historyLabel(m.redoId(i)).c_str());
        std::printf("\n"); say(m);
        auto j = [&] { std::printf("%s\n", m.toJson(false).dump(-1).c_str()); std::string b = m.ascii(64); std::printf("%s\n", hx(b).c_str()); };
        while (m.canUndo()) { m.undo(); j(); }
        while (m.canRedo()) { m.redo(); } j();
        std::fflush(stdout);
    }
}
