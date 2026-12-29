// Waters of a scene (water_scene.fdg): what the camera sees, waterfalls that meet lakes and rivers, wind, the camera under water: random numbers give the
// digests of the C++ that the Fledge code took the place of.
#include "engine/world/NereidCascadeScene.h"
#include "engine/world/NereidUnderwaterView.h"
#include "engine/world/NereidWindField.h"
#include <cstdio>
#include <cstring>
#include <limits>
#include <random>
#include <string>
using namespace std;
using namespace nemi;
using namespace nemi::lib::nereid;
namespace W = nemi::world;
namespace R = nemi::render;
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void b(const void* p, size_t n) {
        for (size_t i = 0; i < n; ++i) h = (h ^ ((const uint8_t*)p)[i]) * 1099511628211ull;
    }
    template <class T>
    void one(const T& v) {
        if constexpr (is_floating_point_v<T>) {
            if (v != v) {
                int q = 7;
                b(&q, 4);
                return;
            }
        }
        b(&v, sizeof v);
    }
    template <class... T>
    void add(const T&... v) {
        (one(v), ...);
    }
};
mt19937_64 rng(9);
uint64_t U(uint64_t n) { return rng() % n; }
double D(double a, double b) { return a + (b - a) * double(rng() >> 11) / 9007199254740992.0; }
Real Q(double a, double b) { return fromQ16(int64_t(D(a, b) * kQ16One)); }
// The same on every machine, unlike sin and cos.
double sine(double x) {
    x -= 6.2831853 * floor(x / 6.2831853);
    const double s = x > 3.14159265 ? -1 : 1;
    if (s < 0) x -= 3.14159265;
    const double p = x * (3.14159265 - x);
    return s * 16 * p / (49.3480220 - 4 * p);
}
double cosine(double x) { return sine(x + 1.57079633); }
Real I(int a, int b) { return Real::fromInt(a + int(U(uint64_t(b - a + 1)))); }
W::NereidSceneSurface water() {
    W::NereidSceneSurface s;
    s.id = 1 + U(9);
    auto& b = s.body;
    b.enabled = U(9) != 0;
    b.footprint = WaterFootprint(U(3));
    b.center = {U(2) ? I(-20, 20) : Q(-20, 20), 0_fx, Q(-20, 20)};
    b.surfaceY = Q(-2, 14);
    b.bottomY = b.surfaceY - Q(-1, 9);
    b.halfExtents = {Q(0, 30), Q(0, 30)};
    b.radius = Q(0, 30);
    b.priority = int(U(3));
    s.useGeometry = U(2);
    s.geometry.enabled = U(8) != 0;
    s.geometry.kind = WaterGeometryKind(U(2));
    int n = int(U(9));
    if (U(9)) n += 2;
    double t = D(0, 6);
    double x = D(-20, 20), z = D(-20, 20);
    for (int i = 0; i < n; ++i) {
        WaterGeometryPoint p;
        if (s.geometry.kind == WaterGeometryKind::Polygon) {
            double a = 6.2831853 * i / n + t, r = D(6, 30);
            p.x = Q(r * cosine(a), r * cosine(a));
            p.z = Q(r * sine(a), r * sine(a));
        } else {
            p.x = Q(x, x);
            p.z = Q(z, z);
            p.halfWidth = Q(.2, 7);
            t += D(-.6, .6);
            x += cosine(t) * D(2, 12);
            z += sine(t) * D(2, 12);
        }
        s.geometry.points.push_back(p);
    }
    s.autoLod = U(6) != 0;
    s.mediumDistance = float(D(5, 60));
    s.farDistance = s.mediumDistance + float(D(-3, 60));
    s.lodHysteresis = float(D(0, 8));
    s.mesh.lod = WaterSurfaceLod(U(3));
    s.mesh.useGrade = U(4) == 0;
    s.mesh.grade.risePerMetre = {Q(-.05, .05), Q(-.05, .05)};
    s.style.turbidity = float(D(0, 1));
    s.style.absorption = float(D(0, 2));
    s.waves.enabled = U(9) == 0;
    return s;
}
static int bad = 0;
static void check(const char* what, const Sum& s, uint64_t want) {
    if (s.h == want) return;
    printf("%s %016llx\n", what, (unsigned long long)s.h);
    ++bad;
}
int main() {
    const int n = 20000;
    {
        Sum s;
        for (int i = 0; i < n; ++i) {
            auto w = water();
            Vec3 o{Q(-90, 90), Q(-9, 40), Q(-90, 90)};
            const bool there = U(20) != 0;
            const bool a = W::NereidWaterScene::visibleFrom(w, there ? &o : nullptr, float(D(-3, 60)));
            optional<WaterSurfaceLod> p;
            if (U(4)) p = WaterSurfaceLod(U(3));
            float g = U(9) ? float(D(.3, 1.2)) : NAN;
            auto l = W::NereidWaterScene::selectedLod(w, U(30) ? &o : nullptr, p, g);
            s.add(a, l);
        }
        check("seen", s, 0x5a626f06d581981bull);
    }
    {
        Sum s;
        for (int i = 0; i < n; ++i) {
            W::NereidCascadeSource f;
            f.inletWaterId = U(5) ? 1 : 0;
            f.outletWaterId = U(5) ? 2 : 0;
            f.joinLength = U(20) ? float(D(.05, 12)) : float(D(-1, 60));
            f.joinWidthBlend = float(D(0, 1));
            f.requireFootprint = U(4) != 0;
            int k = U(30) ? 2 + int(U(6)) : int(U(3));
            double x = D(-20, 20), y = 10, z = D(-20, 20), a = D(0, 6);
            for (int j = 0; j < k; ++j) {
                f.cascade.points.push_back({{Q(x, x), Q(y, y), Q(z, z)}, Q(.2, 6)});
                double r = U(5) ? D(0, 5) : 0;
                x += cosine(a) * r;
                z += sine(a) * r;
                y -= D(0, 4);
            }
            if (U(300) == 0) {
                f.cascade.points.resize(124 + U(5));
            }
            switch (U(4)) {
                case 0:
                    f.cascade.widthAxis = {0_fx, 1_fx};
                    break;
                case 1:
                    f.cascade.widthAxis = {1_fx, 0_fx};
                    break;
                default:
                    f.cascade.widthAxis = {Q(.1, 2), Q(-2, 2)};
            }
            auto up = water(), down = water();
            if (U(3)) {
                up.body.center = f.cascade.points.empty() ? Vec3{} : f.cascade.points.front().position;
                up.useGeometry = U(3) == 0;
                up.body.surfaceY = Q(9, 14);
                up.body.bottomY = Q(-3, 8);
            }
            if (U(3) && !f.cascade.points.empty()) {
                down.body.center = f.cascade.points.back().position;
                down.useGeometry = U(3) == 0;
                down.body.surfaceY = Q(-3, y + 2);
                down.body.bottomY = -9_fx;
            }
            auto put = [&](const WaterCascadeComponent& r) {
                s.add(r.points.size());
                for (auto& p : r.points) s.add(p.position.x, p.position.y, p.position.z, p.halfWidth);
            };
            const bool is[]{U(9) != 0, U(9) != 0, U(9) != 0, U(9) != 0};
            put(W::connectedNereidCascade(f, is[0] ? &up : nullptr, is[1] ? &down : nullptr));
            put(W::connectedNereidCascade(f, is[2] ? optional<Real>(up.body.surfaceY) : nullopt, is[3] ? optional<Real>(down.body.surfaceY) : nullopt));
        }
        check("falls", s, 0xba9df3cd8bdba0b1ull);
    }
    {
        Sum s;
        for (int k = 0; k < n / 50; ++k) {
            W::NereidVisualWindField f;
            auto w = [&] {
                return W::NereidVisualWind{float(U(30) ? D(-120, 120) : NAN), float(D(-30, 30)), float(D(-.2, 1.2)), float(U(30) ? D(-.2, 1.2) : INFINITY)};
            };
            f.setBase(w());
            vector<W::NereidWindZone> z(U(12));
            for (auto& x : z) x = {D(-90, 90), D(-90, 90), D(1, 150), w(), float(D(0, 1))};
            if (U(5) == 0 && !z.empty()) {
                auto& x = z[U(z.size())];
                switch (U(5)) {
                    case 0:
                        x.radius = 0;
                        break;
                    case 1:
                        x.x = NAN;
                        break;
                    case 2:
                        x.influence = 1.5f;
                        break;
                    case 3:
                        x.radius = INFINITY;
                        break;
                    default:
                        x.influence = NAN;
                }
            }
            bool ok = true;
            try {
                f.setZones(z);
            } catch (const invalid_argument&) {
                ok = false;
            }
            s.add(ok);
            for (int i = 0; i < 50; ++i) {
                const double at[]{U(90) ? D(-120, 120) : NAN, D(-120, 120)};
                auto a = f.sample(at[0], at[1]);
                s.add(a.east, a.north, a.gust, a.coupling);
            }
        }
        check("wind", s, 0x6a76791f2027643aull);
    }
    {
        Sum s;
        for (int i = 0; i < n / 4; ++i) {
            vector<W::NereidSceneSurface> all(U(5));
            for (auto& x : all) {
                x = water();
                if (U(2)) x.id = 0;
            }
            Vec3 e{Q(-25, 25), Q(-4, 14), Q(-25, 25)};
            auto u = W::sampleNereidUnderwater(all, e);
            s.add(u.submerged, u.waterId, u.depthMetres, u.waterSurfaceY, u.absorption, lround(u.transmission * 1e4), u.deepR, u.turbidity, u.distortion,
                  u.scattering, u.surfaceBlend, u.silt);
        }
        check("under", s, 0x334c66e348a9ea1eull);
    }
    {
        Sum s;
        for (int i = 0; i < n; ++i) {
            double a = U(40) ? D(-1e6, 1e6) : NAN, r = U(9) ? D(.1, 900) : D(-1, 0);
            s.add(R::nereidPatchAnchor64(a, r), R::nereidPatchAnchor(float(a), float(r)), R::nereidPatchAnchor(3.4e38f, float(r)),
                  R::nereidPatchAnchor(-3.4e38f, 1.7e38f));
        }
        check("anchor", s, 0x0e268ebd56612332ull);
    }
    {
        Sum s;
        for (int i = 0; i < n / 50; ++i) {
            WaterCascadeMesh cpu;
            int steps = 1 + int(U(16));
            cpu.vertices.resize(size_t(steps) * 8 * (1 + U(3)));
            if (U(9) == 0) cpu.vertices.pop_back();
            for (auto& x : cpu.vertices) x.foam = float(D(0, 1));
            bool top = U(2), foot = U(2);
            if (top) W::whitenNereidSeam(cpu, steps, false);
            if (foot) W::whitenNereidSeam(cpu, steps, true);
            for (auto& x : cpu.vertices) s.add(x.foam);
        }
        check("seam", s, 0x02d10d98ed14d963ull);
    }
    if (!bad) puts("water of a scene: ok");
    return bad;
}
