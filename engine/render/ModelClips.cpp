// Calls engine/fledge/pose_cut.fdg for the numbers of clips.
#include "ModelClips.h"
#include "PoseCalls.h"
#include "../data/Json.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <stdexcept>

namespace nemi::render {
namespace {
std::vector<std::string> split(const std::string& path) {
    std::vector<std::string> out;
    size_t a = 0;
    while (a <= path.size()) {
        size_t b = path.find('/', a);
        if (b == std::string::npos) b = path.size();
        if (b > a) out.push_back(path.substr(a, b - a));
        a = b + 1;
    }
    return out;
}
std::string normalizePath(std::string p) {   // "a/b/../c" -> "a/c" (pack and asset readers expect clean paths)
    std::replace(p.begin(), p.end(), '\\', '/');   // Windows sidecar dirs use '\' ("C:\out\models\Bot\")
    std::vector<std::string> out;
    const bool abs = !p.empty() && p[0] == '/';
    for (auto& s : split(p)) {
        if (s == ".") continue;
        if (s == ".." && !out.empty() && out.back() != "..") out.pop_back();
        else out.push_back(s);
    }
    std::string r = abs ? "/" : "";
    for (size_t i = 0; i < out.size(); ++i) r += (i ? "/" : "") + out[i];
    return r;
}
std::string nodePath(const Model& m, int n) {
    std::string p;
    for (; n >= 0; n = m.nodes[size_t(n)].parent) p = p.empty() ? m.nodes[size_t(n)].name : m.nodes[size_t(n)].name + "/" + p;
    return p;
}
void rootMotion(Model& m, AnimClip& clip, const Json& j, std::vector<std::string>* warnings) {
    const int node = findNodePath(m, j.getStr("node"));
    if (node < 0) { if (warnings) warnings->push_back(m.path + ": clip '" + clip.name + "': root motion node '" + j.getStr("node") + "' not found"); return; }
    const bool bakeXZ = j.getBool("bakeXZ", false), bakeY = j.getBool("bakeY", false), bakeRot = j.getBool("bakeRotation", false);
    // "Up" of the motion in the node's parent space (the model is Y up).
    const int parent = m.nodes[size_t(node)].parent;
    float3 up{0, 1, 0};
    if (parent >= 0 && size_t(parent) < m.bindWorld.size()) {
        const quat pr = rotationOf(m.bindWorld[size_t(parent)]);
        const quat inv{-pr.x, -pr.y, -pr.z, pr.w};
        up = normalize(inv.rotate(up));
    }
    for (auto& c : clip.channels) {
        if (c.node != node || c.times.empty() || c.interp == AnimChannel::CubicSpline) continue;
        if (c.path == AnimChannel::Translation && !(bakeXZ && bakeY)) {
            const float far = nemi_fdg_clip_stay(view(c.values), given(up), bakeXZ, bakeY);
            if (clip.duration > 0) clip.rootSpeed = far / clip.duration;
        }
        if (c.path == AnimChannel::Rotation && !bakeRot) nemi_fdg_clip_face_ahead(view(c.values), given(up));
    }
}
// Channels of an external clip model retargeted onto `m` by node path (suffix match).
bool bindExternal(const Model& m, const Model& src, const AnimClip& in, AnimClip& out, std::string& missing) {
    std::map<int, int> map;
    out.channels.clear();
    int unbound = 0;
    for (const auto& c : in.channels) {
        if (c.node < 0) continue;
        auto it = map.find(c.node);
        if (it == map.end()) {
            it = map.emplace(c.node, findNodePath(m, nodePath(src, c.node))).first;
            if (it->second < 0 && ++unbound <= 3) missing += (missing.empty() ? "" : ", ") + nodePath(src, c.node);
        }
        if (it->second < 0) continue;
        AnimChannel k = c;
        k.node = it->second;
        out.channels.push_back(std::move(k));
    }
    out.duration = in.duration;
    if (unbound > 3) missing += ", +" + std::to_string(unbound - 3) + " more";
    return !out.channels.empty();
}
} // namespace

int findNodePath(const Model& m, const std::string& path) {
    const auto parts = split(path);
    if (parts.empty()) return -1;
    // Pass 0: the node's ancestor chain ends with every segment. Pass 1: the path has extra leading
    // segments above the model's root (an Animator placed on a parent of the model instance).
    for (int pass = 0; pass < 2; ++pass)
        for (size_t i = 0; i < m.nodes.size(); ++i) {
            if (m.nodes[i].name != parts.back()) continue;
            int n = m.nodes[i].parent;
            size_t k = parts.size() - 1;
            bool ok = true;
            while (k > 0) {
                if (n < 0) { ok = pass == 1; break; }
                if (m.nodes[size_t(n)].name != parts[k - 1]) { ok = false; break; }
                n = m.nodes[size_t(n)].parent; --k;
            }
            if (ok && (pass == 0 ? k == 0 : true)) return int(i);
        }
    return -1;
}

AnimClip sliceClip(const AnimClip& src, float start, float end) {
    AnimClip out;
    out.name = src.name;
    out.sourceStart = src.sourceStart; out.sourceFps = src.sourceFps;
    end = std::max(end, start);
    out.duration = end - start;
    PackedChannels made;
    const PackedChannels& all = channelsOf(src, made);
    const ThreadMemory memory;
    const auto list = view(all.numbers);
    const fl_arr_f32 cut = nemi_fdg_clip_cut(items(std::span(all.tracks)), list, threes(all.numbers), fours(all.numbers), start, end);
    if (!cut.ptr && !src.channels.empty()) throw std::runtime_error(std::string("clip: ") + nemi_fdg_error());
    const float* at = cut.ptr;
    for (const auto& c : src.channels) {
        const auto keys = size_t(*at++);
        if (!keys) continue;
        AnimChannel k;
        k.node = c.node; k.path = c.path; k.comps = c.comps;
        k.interp = c.interp == AnimChannel::Step ? AnimChannel::Step : AnimChannel::Linear;
        const size_t each = c.path == AnimChannel::Rotation ? 4 : c.path == AnimChannel::Weights ? size_t(std::min<int>(c.comps, kMaxMorphTargets)) : 3;
        k.times.assign(at, at + keys);
        at += keys;
        k.values.assign(at, at + keys * each);
        at += keys * each;
        out.channels.push_back(std::move(k));
    }
    return out;
}

void applyClipSidecar(Model& m, const std::string& dir, const std::string& text, const FileReader& read, std::vector<std::string>* warnings) {
    auto warn = [&](const std::string& s) { if (warnings) warnings->push_back(m.path + ".clips.json: " + s); };
    Json j;
    try { j = Json::parse(text); } catch (const std::exception& e) { warn(e.what()); return; }
    if (!j.isObject() || !j["clips"].isArray()) { warn("expected {\"clips\": [...]}"); return; }
    std::vector<AnimClip> made;
    std::map<std::string, std::unique_ptr<Model>> files;
    for (const auto& cj : j["clips"].items()) {
        const std::string name = cj.getStr("name");
        if (name.empty()) { warn("clip without a name skipped"); continue; }
        AnimClip clip;
        if (cj.has("file")) {
            const std::string file = normalizePath(dir + cj.getStr("file"));
            auto it = files.find(file);
            if (it == files.end()) {
                std::unique_ptr<Model> src;
                try { std::vector<std::string> w; src = loadModel(file, read, &w); }
                catch (const std::exception& e) { warn(std::string("clip '") + name + "': " + e.what()); }
                it = files.emplace(file, std::move(src)).first;
            }
            if (!it->second) continue;
            const Model& src = *it->second;
            const int ci = cj.has("clip") ? src.findClip(cj.getStr("clip")) : (src.clips.empty() ? -1 : 0);
            if (ci < 0) { warn("clip '" + name + "': no clip '" + cj.getStr("clip") + "' in " + file); continue; }
            std::string missing;
            if (!bindExternal(m, src, src.clips[size_t(ci)], clip, missing)) { warn("clip '" + name + "': no node of " + file + " exists in the model (" + missing + ")"); continue; }
            if (!missing.empty()) warn("clip '" + name + "': nodes not in the model: " + missing);
        } else {
            const int ti = m.findClip(cj.getStr("take"));
            if (ti < 0) { warn("clip '" + name + "': take '" + cj.getStr("take") + "' not found"); continue; }
            const AnimClip& take = m.clips[size_t(ti)];
            clip = take;
            const Json& fr = cj["frames"];
            const Json& sec = cj["seconds"];
            if (fr.isArray() && fr.size() == 2) {
                const float fps = cj.has("fps") ? float(cj["fps"].toDouble(30)) : (take.sourceFps > 0 ? take.sourceFps : 30.f);
                clip = sliceClip(take, float(fr[0].toDouble()) / fps - take.sourceStart, float(fr[1].toDouble()) / fps - take.sourceStart);
            } else if (sec.isArray() && sec.size() == 2) {
                clip = sliceClip(take, float(sec[0].toDouble()), float(sec[1].toDouble()));
            }
        }
        clip.name = name;
        if (cj["rootMotion"].isObject()) rootMotion(m, clip, cj["rootMotion"], warnings);
        made.push_back(std::move(clip));
    }
    if (!j.getBool("keepSource", true)) m.clips.clear();
    for (auto& c : made) {
        auto same = std::find_if(m.clips.begin(), m.clips.end(), [&](const AnimClip& x) { return x.name == c.name; });
        if (same != m.clips.end()) *same = std::move(c);
        else m.clips.push_back(std::move(c));
    }
    packClips(m);
}

bool applyClipSidecar(Model& m, const std::string& path, const FileReader& read, std::vector<std::string>* warnings) {
    std::string text;
    if (!read(path + ".clips.json", text)) return false;
    const size_t slash = path.find_last_of("/\\");
    applyClipSidecar(m, slash == std::string::npos ? std::string() : path.substr(0, slash + 1), text, read, warnings);
    return true;
}
} // namespace nemi::render
