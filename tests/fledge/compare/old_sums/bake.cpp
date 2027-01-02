// Native input and checkpoints for engine/fledge/bake.fdg. Use the same
// translation unit with the old CPU kernel or the last C++ adapter.
#include <engine/bake/BakeScene.h>
#include <iostream>
using namespace nemi::bake;
using namespace std;
uint64_t state = 5;
int pick(int n) {
    state = state * 6364136223846793005ull + 1442695040888963407ull;
    return (state >> 33) % n;
}
float some(int a, int n) {
    return (a + pick(n)) / 64.f;
}
float3 v(int a, int n) {
    return {some(a, n), some(a, n), some(a, n)};
}
void quad(BakeMesh &m, float3 a, float3 u, float3 v, float3 normal, int mat, int cell, int cells) {
    int first = m.pos.size();
    for (int i = 0; i < 4; i++) {
        float s = i % 2, t = i / 2;
        m.pos.push_back(a + u * s + v * t);
        m.nrm.push_back(normal);
        m.uv.push_back({s * 2, t * 2});
        m.uv2.push_back({(cell + .0625f + .875f * s) / cells, .0625f + .875f * t});
    }
    for (int i : {0, 1, 3, 0, 3, 2})
        m.idx.push_back(first + i);
    m.triMaterial.push_back(mat);
    m.triMaterial.push_back(mat);
}
BakeMesh box(int mat) {
    BakeMesh m;
    float3 x{1, 0, 0}, y{0, 1, 0}, z{0, 0, 1}, o{-.5f, 0, -.5f};
    quad(m, o, y, x, {0, 0, -1}, mat, 0, 6);
    quad(m, o + z, x, y, z, mat, 1, 6);
    quad(m, o, z, y, {-1, 0, 0}, mat, 2, 6);
    quad(m, o + x, y, z, x, mat, 3, 6);
    quad(m, o, x, z, {0, -1, 0}, mat, 4, 6);
    quad(m, o + y, z, x, y, mat, 5, 6);
    return m;
}
BakeScene scene() {
    BakeScene s;
    for (int i = 0; i < 4; i++) {
        BakeMaterial m;
        m.albedo = v(0, 65);
        if (i == 2)
            m.emissive = v(0, 200);
        if (i % 2) {
            auto p = make_shared<nemi::render::Image>();
            p->width = 1 + pick(5);
            p->height = 1 + pick(5);
            for (int j = 0; j < 4 * p->width * p->height; j++)
                p->rgba.push_back(pick(256));
            m.texture = p;
        }
        m.alphaCutoff = i == 3 ? .5f : -1.f;
        m.doubleSided = i > 1;
        m.vertexColors = i == 0;
        s.materials.push_back(m);
    }
    BakeMesh ground;
    quad(ground, {-4, 0, -4}, {0, 0, 8}, {8, 0, 0}, {0, 1, 0}, 1, 0, 1);
    s.meshes.push_back(ground);
    for (int i = 1; i < 4; i++)
        s.meshes.push_back(box(i));
    auto p = box(0);
    for (size_t i = 0; i < p.pos.size(); ++i)
        p.colors.push_back(pick(1 << 24) | 0xff000000);
    s.meshes.push_back(p);
    int count = 3 + pick(5);
    for (int i = 0; i < count; i++) {
        BakeInstance inst;
        auto &m = inst.world.m;
        if (i > 0) {
            for (int k = 0; k < 3; k++) {
                m[5 * k] = some(32, 128);
                m[12 + k] = some(k == 1 ? 0 : -192, k == 1 ? 64 : 384);
            }
            m[1] = some(-16, 32);
            m[8] = some(-16, 32);
        }
        if (i == 2)
            inst.materials = {3, 2, 1, 0};
        inst.mesh = i == 0 ? 0 : 1 + pick(4);
        inst.receive = i == 0 || pick(5) > 0;
        inst.cast = i == 0 || pick(5) > 0;
        inst.scale = some(32, 64);
        inst.name = "n" + to_string(i);
        inst.key = lightmapRegionKey("a.glb", i / 2, i % 4 == 3 ? s.instances[i - 1].world : inst.world);
        s.instances.push_back(inst);
    }
    if (pick(2) == 0)
        s.terrain = {0, {-4, -4}, {8, 8}};
    s.sun.on = pick(4) > 0;
    s.sun.angle = some(0, 256);
    int lights = pick(3);
    for (int i = 0; i < lights; i++) {
        BakeLight l;
        l.pos = v(64, 64);
        l.color = v(0, 256);
        l.radius = some(128, 256);
        l.cosOuter = i ? .5f : -2.f;
        l.cosInner = i ? .75f : -2.f;
        l.bakedOnly = i;
        s.lights.push_back(l);
    }
    s.sourceHash = pick(1000000);
    return s;
}
BakeSettings settings() {
    BakeSettings t;
    t.mode = BakedMode(pick(3));
    t.directional = pick(2);
    t.followDaylight = pick(2);
    t.denoise = pick(2);
    t.samples = 1 + pick(6);
    t.bounces = pick(3);
    t.maskSamples = 1 + pick(4);
    t.pageSize = 64 + 32 * pick(3);
    t.texelsPerUnit = .5f + .5f * pick(6);
    t.probeSpacing = 3 * pick(2);
    t.probeSamples = 16;
    t.aoDistance = .5f * pick(2);
    t.seed = pick(1000);
    t.threads = 1;
    return t;
}
struct H {
    uint64_t h = 1469598103934665603ull;
    template <typename T> void add(T x) { h = fnv1a(&x, sizeof x, h); }
    void text(const string &s) {
        add(uint64_t(s.size()));
        h = fnv1a(s.data(), s.size(), h);
    }
    void sum(const LightmapData &b) {
        auto &t = b.terrain;
        auto &p = b.probes;
        add(b.hash);
        for (float x : {b.referenceDaylight, b.rgbmRange, t.origin[0], t.origin[1], t.extent[0], t.extent[1],
                        p.origin.x, p.origin.y, p.origin.z, p.cell.x, p.cell.y, p.cell.z})
            add(x);
        for (int x : {int(b.mode), int(b.directional), t.page, p.nx, p.ny, p.nz})
            add(x);
        if (t.page >= 0)
            for (float x : t.st)
                add(x);
        for (auto &page : b.pages) {
            add(page.width);
            add(page.height);
            for (auto x : page.rgbm)
                add(x);
            for (auto x : page.mask)
                add(x);
        }
        uint64_t all = 0;
        for (auto &[key, spot] : b.regions) {
            H one;
            one.add(key);
            one.add(int(spot.page));
            for (float x : spot.st)
                one.add(x);
            all += one.h;
        }
        add(all);
        cout << b.hash << " " << h << " ";
        for (float x : p.coeffs)
            add(x);
        cout << h << " ";
        text(b.settingsJson);
        text(b.statsJson);
    }
};
int main() {
    H h;
    for (int i = 0; i < 12; i++) {
        auto s = scene();
        auto t = settings();
        LightmapData out;
        string err;
        if (!bakeLighting(s, t, out, err)) {
            cerr << err;
            return 1;
        }
        h.sum(out);
        cout << h.h << "\n";
    }
}
