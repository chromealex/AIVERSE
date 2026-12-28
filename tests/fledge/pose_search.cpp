// Motion matching (engine/render/AnimationMotion.h). The recorded result is that of the C++ that the Fledge code took the place of: it must not
// change with the platform.
#include "engine/render/AnimationMotion.h"
#include "random_model.h"
#include <chrono>
#include <cstdlib>
using namespace modeldigest;
using nemi::Json;

static float3 arrow() { return {unit(), unit(), unit()}; }

static std::string pick(std::initializer_list<const char*> list) { return *(list.begin() + below(int(list.size()))); }

// Settings, some of them wrong.
static std::string settings(const Model& m, bool faults) {
    const auto wrong = [&] { return faults && !below(25); };
    std::string s = "{\"root\":\"" + (wrong() ? "?" : m.nodes[size_t(below(3) ? 0 : below(int(m.nodes.size())))].name) + "\"";
    const auto put = [&](const char* name, const std::string& value) { if (!below(3)) s += ",\"" + std::string(name) + "\":" + value; };
    put("fps", wrong() ? pick({"0", "\"a\"", "1e9", "null"}) : pick({"10", "30", "24.5"}));
    put("searchInterval", wrong() ? "0.001" : pick({"0.02", "0.3"}));
    put("blend", wrong() ? "-1" : pick({"0", "0.05", "0.4"}));
    put("continuationBias", wrong() ? "-1" : pick({"0", "0.5"}));
    put("stripRoot", pick({"false", "true", "1"}));
    put("maxCandidates", wrong() ? pick({"0", "9000"}) : pick({"1", "7", "20"}));
    put("poseWeight", wrong() ? "-1" : pick({"0", "3"}));
    put("velocityWeight", pick({"0", "0.7"}));
    put("trajectoryWeight", wrong() ? "0" : pick({"1", "0.3"}));
    put("facingWeight", pick({"0", "2"}));
    put("facingAxis", wrong() ? pick({"[0,0,0]", "[1]", "3"}) : pick({"[1,0,0]", "[0.3,0.2,2]"}));
    s += ",\"bones\":[";
    for (int i = below(wrong() ? 12 : 5); i > 0; --i) s += "\"" + (wrong() ? "?" : m.nodes[size_t(below(int(m.nodes.size())))].name) + (i > 1 ? "\"," : "\"");
    s += "],\"trajectory\":[";
    for (int i = wrong() ? below(7) : 1 + below(3); i > 0; --i) {
        s += "{\"parameter\":\"" + (wrong() ? "?" : pick({"a", "b"})) + "\"";
        if (below(2)) s += ",\"time\":" + (wrong() ? pick({"0", "3"}) : pick({"0.2", "0.5", "1.9"}));
        if (below(2)) s += ",\"facing\":" + (wrong() ? pick({"\"?\"", "4"}) : pick({"\"a\"", "\"c\""}));
        s += i > 1 ? "}," : "}";
    }
    s += "],\"clips\":[";
    for (int i = wrong() ? 0 : 1 + below(3); i > 0; --i) {
        const std::string name = "\"" + (wrong() ? "?" : m.clips[size_t(below(int(m.clips.size())))].name) + "\"";
        s += (below(2) ? name : "{\"clip\":" + name + pick({"}", ",\"loop\":false}", ",\"loop\":true}"})) + (i > 1 ? "," : "");
    }
    return s + "]}";
}

static Model named(bool faults) {
    const int bones = 2 + below(12), clips = 1 + below(3);
    Model m = random(bones, clips, 1 + below(12), false);
    for (size_t i = 0; i < m.nodes.size(); ++i) m.nodes[i].name = "n" + std::to_string(i);
    for (size_t i = 0; i < m.clips.size(); ++i) {
        m.clips[i].name = "c" + std::to_string(i);
        if (!faults || below(9)) m.clips[i].duration = std::max(m.clips[i].duration, .3f);
    }
    return m;
}

static void once(bool faults) {
    const Model m = named(faults);
    AnimationParameters p;
    for (const char* name : {"a", "b", "c"}) p.vectors[name] = arrow();
    std::shared_ptr<const MotionDatabase> db;
    try {
        db = MotionDatabase::compile(m, Json::parse(settings(m, faults)), p);
    } catch (const std::exception& e) {
        add(std::string(e.what()));
        return;
    }
    add(int64_t(db->frames.size())); add(int64_t(db->maxCandidates)); add(int64_t(db->root)); add(int64_t(db->stripRoot * 2 + db->morphFree));
    for (float v : {db->fps, db->interval, db->blend, db->continuationBias, db->facingAxis.x, db->facingAxis.y, db->facingAxis.z}) add(v);
    for (float w : db->weights) add(w);
    std::vector<float> row;
    for (int i = 0; i < 4; ++i) {
        const auto& f = db->frames[size_t(below(int(db->frames.size())))];
        db->features(f.clip, f.time + (below(3) ? 0 : std::fabs(unit()) * .1f), row);
        for (float v : row) add(v);
        for (float& v : row) v += below(3) ? 0 : unit();
        float cost = 0;
        const int clip = below(int(m.clips.size()) + 1) - 1;
        add(int64_t(db->search(row, clip, std::fabs(unit()), cost)));
        add(cost);
        db->poseFeatures(f.clip, f.time, row);
        for (float v : row) add(v);
    }
    MotionPlayback play;
    MotionPlayer::reset(play, db);
    Pose pose;
    for (int i = 0; i < 25; ++i) {
        for (auto& [name, v] : p.vectors) {
            if (below(4)) continue;
            const float3 to = arrow();
            v = to * float(below(4));
        }
        if (faults && !below(20)) p.vectors.erase("c");
        MotionPlayer::update(play, float(below(6)) * .03f, p);
        MotionPlayer::evaluate(play, pose);
        add(int64_t(play.clip())); add(play.time()); add(play.cost());
        add(pose, hash);
    }
}

int main(int argc, char** argv) {
    if (std::getenv("NEMI_TIME")) {
        Model m = random(60, 4, 150, false);
        for (size_t i = 0; i < m.nodes.size(); ++i) m.nodes[i].name = "n" + std::to_string(i);
        for (size_t i = 0; i < m.clips.size(); ++i) { m.clips[i].name = "c" + std::to_string(i); m.clips[i].duration = 10; }
        AnimationParameters p;
        p.vectors["a"] = {0, 0, 1};
        const Json j = Json::parse(R"({"root":"n0","bones":["n20","n30"],"trajectory":[{"parameter":"a","facing":"a"},{"parameter":"a","time":0.6}],"clips":["c0","c1","c2","c3"]})");
        std::shared_ptr<const MotionDatabase> db;
        MotionPlayback play;
        std::vector<float> row;
        Pose pose;
        float cost = 0, sum = 0;
        const auto time = [](const char* name, int times, auto&& f) {
            double best = 1e9;
            for (int round = 0; round < 7; ++round) {
                const auto start = std::chrono::steady_clock::now();
                for (int i = 0; i < times; ++i) f(i);
                best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count() / times);
            }
            std::printf("%-8s %9.2f us\n", name, best);
        };
        time("compile", 1, [&](int) { db = MotionDatabase::compile(m, j, p); });
        time("features", 500, [&](int i) { db->features(1, float(i % 200) * .03f, row); });
        time("search", 500, [&](int i) { row[size_t(i) % row.size()] += .01f; db->search(row, 0, 1, cost); sum += cost; });
        MotionPlayer::reset(play, db);
        time("update", 500, [&](int i) { p.vectors["a"].x = float(i % 9) - 4; MotionPlayer::update(play, .016f, p); });
        time("evaluate", 500, [&](int) { MotionPlayer::evaluate(play, pose); });
        return sum > 0 ? 0 : 2;
    }
    const int rounds = argc > 1 ? std::atoi(argv[1]) : 600;
    if (argc > 2) state = uint64_t(std::atoll(argv[2]));
    for (int i = 0; i < rounds; ++i) once(i % 3 == 0);
    std::printf("%08x\n", hash);
    return argc > 1 || hash == 0x086acf08u ? 0 : 1;
}
