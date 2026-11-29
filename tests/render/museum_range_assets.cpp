// Probe for the museum range weapon assets (third-party, not in the repository). Loads each
// glTF/GLB with the engine importer and reports what the range host needs: clips, skins and
// palette sizes, bind/clip bounds, named joints and their model-space positions.
//
//   aiverse_museum_range_assets <file.glb> [more files...]
//   AIVERSE_MUSEUM_RANGE_ASSETS=<folder> ctest -R museum_range_assets   (skips with 77 if unset)
#include "engine/render/Animation.h"
#include "engine/render/Model.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace aiverse::render;

namespace aiverse::platform {
bool readContentFile(const std::string& path, std::string& out) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    std::ostringstream s; s << f.rdbuf(); out = s.str();
    return true;
}
}

static float3 pos(const mat4& m) { return {m.at(0, 3), m.at(1, 3), m.at(2, 3)}; }

static bool probe(const std::string& path) {
    std::vector<std::string> warnings;
    std::unique_ptr<Model> m;
    try { m = loadModel(path, aiverse::platform::readContentFile, &warnings); }
    catch (const std::exception& e) { std::printf("%s: load failed: %s\n", path.c_str(), e.what()); return false; }
    if (!m) { std::printf("%s: load failed\n", path.c_str()); return false; }
    std::printf("== %s\n nodes %zu meshes %zu materials %zu images %zu skins %zu clips %zu vertices %zu\n", path.c_str(),
                m->nodes.size(), m->meshes.size(), m->materials.size(), m->images.size(), m->skins.size(), m->clips.size(),
                m->vertices.size());
    for (const auto& w : warnings) std::printf(" warning: %s\n", w.c_str());
    std::printf(" bounds bind [%.3f %.3f %.3f] .. [%.3f %.3f %.3f]\n", m->boundsMin.x, m->boundsMin.y, m->boundsMin.z,
                m->boundsMax.x, m->boundsMax.y, m->boundsMax.z);
    for (const auto& mat : m->materials)
        std::printf(" material %s base %.2f %.2f %.2f metal %.2f rough %.2f tex %d/%d/%d alpha %d\n", mat.name.c_str(),
                    mat.baseColor.x, mat.baseColor.y, mat.baseColor.z, mat.metallic, mat.roughness, mat.baseTex, mat.mrTex,
                    mat.normalTex, int(mat.alpha));
    for (size_t s = 0; s < m->skins.size(); ++s) std::printf(" skin %zu joints %zu\n", s, m->skins[s].joints.size());
    for (size_t i = 0; i < m->meshes.size(); ++i)
        for (const auto& p : m->meshes[i].primitives)
            std::printf(" mesh %zu %s: %u tris, palette %zu, material %d\n", i, m->meshes[i].name.c_str(), p.indexCount / 3,
                        p.jointPalette.size(), p.material);
    Pose pose; std::vector<mat4> world;
    bindPose(*m, pose); worldMatrices(*m, pose, world);
    for (size_t i = 0; i < m->nodes.size(); ++i) {
        const float3 p = pos(world[i]);
        const float3 x = normalize(float3{world[i].at(0, 0), world[i].at(1, 0), world[i].at(2, 0)});
        const float3 z = normalize(float3{world[i].at(0, 2), world[i].at(1, 2), world[i].at(2, 2)});
        std::printf(" node %3zu %-40s parent %3d mesh %2d skin %2d at [%.3f %.3f %.3f] x[%.2f %.2f %.2f] z[%.2f %.2f %.2f]\n", i,
                    m->nodes[i].name.c_str(), m->nodes[i].parent, m->nodes[i].mesh, m->nodes[i].skin, p.x, p.y, p.z, x.x, x.y,
                    x.z, z.x, z.y, z.z);
    }
    for (const auto& clip : m->clips) {
        float3 lo{1e9f, 1e9f, 1e9f}, hi{-1e9f, -1e9f, -1e9f};
        for (int k = 0; k <= 8; ++k) {
            bindPose(*m, pose);
            sampleClip(clip, clip.duration * float(k) / 8.f, pose);
            worldMatrices(*m, pose, world);
            for (size_t s = 0; s < m->skins.size(); ++s)
                for (int j : m->skins[s].joints) { lo = min3(lo, pos(world[size_t(j)])); hi = max3(hi, pos(world[size_t(j)])); }
        }
        std::printf(" clip %-36s %.3f s, %zu channels, joints [%.3f %.3f %.3f] .. [%.3f %.3f %.3f]\n", clip.name.c_str(),
                    clip.duration, clip.channels.size(), lo.x, lo.y, lo.z, hi.x, hi.y, hi.z);
    }
    if (!m->clips.empty()) {   // joint positions in the first clip at t=0 (where the hands are)
        bindPose(*m, pose); sampleClip(m->clips.front(), 0, pose); worldMatrices(*m, pose, world);
        for (size_t i = 0; i < m->nodes.size(); ++i) {
            const float3 p = pos(world[i]);
            std::printf(" clip0 node %3zu %-40s [%.3f %.3f %.3f]\n", i, m->nodes[i].name.c_str(), p.x, p.y, p.z);
        }
    }
    return true;
}

int main(int argc, char** argv) {
    std::vector<std::string> files(argv + 1, argv + argc);
    if (files.empty()) {
        const char* dir = std::getenv("AIVERSE_MUSEUM_RANGE_ASSETS");
        if (!dir || !std::filesystem::is_directory(dir)) { std::printf("skipped: AIVERSE_MUSEUM_RANGE_ASSETS not set\n"); return 77; }
        for (const char* name : {"fps_pistol_animations.glb", "t77_handgun.glb", "akm.glb"})
            if (std::filesystem::exists(std::filesystem::path(dir) / name)) files.push_back((std::filesystem::path(dir) / name).string());
        if (files.empty()) { std::printf("skipped: no range assets in %s\n", dir); return 77; }
    }
    bool ok = true;
    for (const auto& f : files) ok = probe(f) && ok;
    return ok ? 0 : 1;
}
