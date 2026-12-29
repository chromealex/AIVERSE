// What the demo anatomy-fps-spas makes at its start (demos/anatomy-fps-spas/fledge): sizes, places of parts and the mean of pictures and
// sounds, as the C++ before it made them.
#include "demos/anatomy-fps-spas/fledge/generated/nemi_anatomy_fdg.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <cstdio>
#include <cstring>

namespace {
fl_str text(const char* s) {
    return {s, int64_t(std::strlen(s))};
}

struct Digest {
    uint64_t value = 14695981039346656037ull;
    void add(int64_t x) { value = (value ^ uint64_t(x)) * 1099511628211ull; }
};

void things() {
    struct Row {
        const char* name;
        int corners, indices, parts, nodes, looks;
    };
    const Row rows[] = {
        {"shotgun", 1154, 2184, 39, 5, 8},
        {"carbine", 577, 1272, 18, 3, 6},
        {"grenade", 439, 1584, 9, 2, 4},
        {"slicer", 364, 696, 12, 2, 4},
        {"machine", 1392, 3024, 42, 12, 0},
        {"spider", 1200, 2844, 35, 26, 0},
        {"pane_frame", 96, 144, 4, 0, 0},
        {"stump", 419, 2046, 4, 0, 0},
        {"stump_bone", 181, 882, 2, 0, 0},
        {"ribs", 1288, 6258, 13, 0, 0},
        {"piece_0", 445, 2202, 4, 0, 0},
        {"piece_1", 544, 2682, 5, 0, 0},
        {"piece_2", 445, 2202, 4, 0, 0},
        {"machine_stump", 146, 378, 4, 0, 0},
        {"spider_stump", 62, 162, 2, 0, 0},
        {"splat", 4, 6, 1, 0, 0},
        {"dent", 25, 96, 1, 0, 0},
        {"hollow", 136, 672, 1, 0, 0},
        {"ground", 144, 216, 2, 0, 0},
        {"props", 864, 1296, 5, 0, 0},
        {"pane", 24, 36, 1, 0, 0},
        {"wall", 24, 36, 1, 0, 0},
        {"plate", 24, 36, 1, 0, 0},
    };
    Digest digest;
    for (const Row& row : rows) {
        const auto corners = nemi_anatomy_corners(text(row.name), 5);
        const auto indices = nemi_anatomy_indices(text(row.name));
        nemi_anatomy_fdg_keep();
        const auto parts = nemi_anatomy_parts(text(row.name), 5);
        nemi_anatomy_fdg_keep();
        const bool sizes = corners.len == row.corners && indices.len == row.indices && parts.len == row.parts &&
                           nemi_anatomy_nodes(text(row.name)).len == row.nodes && nemi_anatomy_looks(text(row.name)).len == row.looks;
        if (!sizes) {
            std::printf("            {\"%s\", %d, %d, %d, %d, %d},\n", row.name, int(corners.len), int(indices.len), int(parts.len),
                int(nemi_anatomy_nodes(text(row.name)).len), int(nemi_anatomy_looks(text(row.name)).len));
        }
        NEMI_TEST_CHECK(sizes);
        for (int64_t i = 0; i < indices.len; ++i) {
            NEMI_TEST_CHECK(indices.ptr[i] >= 0 && indices.ptr[i] < corners.len);
            digest.add(indices.ptr[i]);
        }
        for (int64_t i = 0; i < parts.len; ++i) digest.add(int64_t(parts.ptr[i].look) * 1000003 + parts.ptr[i].first_corner);
        for (int64_t i = 0; i < corners.len; ++i) {
            const AnatomyCorner& c = corners.ptr[i];
            NEMI_TEST_CHECK(std::abs(std::sqrt(c.nx * c.nx + c.ny * c.ny + c.nz * c.nz) - 1.0f) < 1e-3f);
        }
        nemi_anatomy_fdg_thread_end();
    }
    std::printf("things %016llx\n", (unsigned long long)digest.value);
    NEMI_TEST_CHECK(digest.value == 0x403acd918c47759cull);
}

double meanOf(const char* name, int size, int seed) {
    const auto bytes = nemi_anatomy_picture(text(name), size, seed);
    double sum = 0;
    for (int64_t i = 0; i < bytes.len; ++i) sum += bytes.ptr[i];
    const double out = bytes.len > 0 ? sum / double(bytes.len) : 0;
    nemi_anatomy_fdg_thread_end();
    return out;
}

void picturesAndSounds() {
    const struct {
        const char* name;
        int size, seed;
        double mean;
    } pictures[] = {
        {"flesh", 256, 0, 143.117},
        {"bone", 256, 0, 184.195},
        {"cap_organic", 256, 0, 146.578},
        {"blood_pool", 256, 0, 121.630},
        {"wall_blood_burst", 256, 0, 124.953},
        {"wall_blood_streak", 256, 0, 121.467},
        {"mech_oil", 256, 0, 110.396},
        {"spider_ichor", 256, 0, 138.929},
        {"bullet_hole", 256, 0, 126.832},
        {"exit_wound", 256, 0, 129.567},
        {"concrete", 256, 0, 168.395},
        {"concrete_cap", 256, 0, 174.146},
        {"glass_edge", 256, 0, 189.964},
        {"mech_armor", 256, 0, 166.143},
        {"mech_shear", 256, 0, 168.248},
        {"mech_hole", 256, 0, 146.066},
        {"chitin", 256, 0, 142.315},
        {"ichor_cap", 256, 0, 153.296},
        {"steel", 128, 0, 207.750},
        {"poly", 128, 0, 192.598},
        {"asphalt", 256, 0, 129.345},
        {"grass", 128, 0, 110.310},
        {"crate", 128, 0, 129.405},
        {"bark", 128, 0, 106.573},
        {"container_red", 128, 511, 114.683},
        {"container_blue", 128, 613, 118.139},
        {"leaves", 128, 900, 67.365},
        {"needles", 128, 931, 52.568},
    };
    for (const auto& p : pictures) {
        const double mean = meanOf(p.name, p.size, p.seed);
        if (std::abs(mean - p.mean) > 0.01) std::printf("        {\"%s\", %d, %d, %.3f},\n", p.name, p.size, p.seed, mean);
        NEMI_TEST_CHECK(std::abs(mean - p.mean) <= 0.01);
    }
    const struct {
        const char* name;
        int samples;
        double loud;
    } sounds[] = {
        {"shot_carbine", 14994, 1416.5},
        {"shot_buckshot", 27342, 2449.7},
        {"shot_slug", 24696, 2822.0},
        {"slicer_cut", 15876, 3458.2},
        {"slicer_rotate", 3307, 2204.6},
        {"pump_rack", 12348, 1360.7},
        {"reload_shell", 6174, 1941.8},
        {"mag_reload", 14994, 1250.6},
        {"pin_pull", 7056, 1567.1},
        {"dry_fire", 2646, 1172.4},
        {"flesh_hit", 7938, 2807.1},
        {"armor_hit", 9702, 2640.7},
        {"bone_crack", 8820, 1296.8},
        {"dismember", 15876, 3293.9},
        {"gib_splat", 19404, 3545.5},
        {"limb_thud", 9702, 3757.5},
        {"ricochet", 12348, 2099.2},
        {"glass_shatter", 27342, 1686.6},
        {"concrete_fracture", 24255, 2395.9},
        {"mech_hydraulic_snap", 21168, 2866.9},
        {"chitin_crack", 10584, 1620.1},
        {"blast_boom", 55125, 3828.5},
        {"footstep", 3969, 1838.1},
    };
    for (const auto& s : sounds) {
        const auto pcm = nemi_anatomy_sound(text(s.name));
        double sum = 0;
        for (int64_t i = 0; i < pcm.len; ++i) sum += std::abs(double(pcm.ptr[i]));
        const double loud = pcm.len > 0 ? sum / double(pcm.len) : 0;
        if (pcm.len != s.samples || std::abs(loud - s.loud) > 0.5) std::printf("        {\"%s\", %d, %.1f},\n", s.name, int(pcm.len), loud);
        NEMI_TEST_CHECK(pcm.len == s.samples && std::abs(loud - s.loud) <= 0.5);
        nemi_anatomy_fdg_thread_end();
    }
}

void yard() {
    const auto solids = nemi_anatomy_solids();
    NEMI_TEST_CHECK(solids.len == 26);
    for (int64_t i = 0; i < solids.len; ++i) NEMI_TEST_CHECK(solids.ptr[i].x < solids.ptr[i].to_x && solids.ptr[i].y < solids.ptr[i].to_y);
    NEMI_TEST_CHECK(nemi_anatomy_marks(text("lines")).len == 11 && nemi_anatomy_marks(text("beam")).len == 2);
    NEMI_TEST_CHECK(nemi_anatomy_surfaces().len == 23 * 18);
    nemi_anatomy_fdg_thread_end();
}
} // namespace

int main() {
    yard();
    things();
    picturesAndSounds();
    std::printf("ok\n");
    return 0;
}
