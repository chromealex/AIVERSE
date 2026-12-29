// Worlds of blocks in Fledge (engine/fledge/voxel_*.fdg) against numbers that the C++ gave before: made pieces, light, pictures, bytes, fluids, lines and boxes.
#include "engine/toolkit/voxel/VoxelQuery.h"
#include "engine/toolkit/voxelgen/VoxelGen.h"
#include "engine/toolkit/voxellight/VoxelLight.h"
#include "engine/toolkit/voxelmesh/VoxelMesh.h"
#include "engine/toolkit/voxelticks/VoxelTicks.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <type_traits>
using namespace nemi;
using namespace nemi::lib::systems;

namespace {
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void add(uint64_t v) { h = (h ^ v) * 1099511628211ull, h ^= h >> 29; }
    void bytes(const std::vector<uint8_t>& b) {
        add(b.size());
        for (auto x : b) add(x);
    }
};

uint64_t number(Real r) {
    uint64_t v = 0;
    std::memcpy(&v, &r, sizeof r);
    return v;
}
uint64_t number(float r) {
    uint32_t v = 0;
    std::memcpy(&v, &r, sizeof r);
    return v;
}

BlockRegistry blocks(Random& g) {
    BlockRegistry r;
    for (uint32_t i = 1, n = 6 + g.below(12); i < n; ++i) {
        BlockDef d;
        d.name = "b" + std::to_string(i);
        d.shape = BlockShape(g.below(5) ? 1 + g.below(3) : 1);
        d.layer = RenderLayer(g.below(4));
        d.solid = g.below(3) != 0;
        d.replaceable = g.below(3) == 0;
        d.opacity = uint8_t(g.below(3) ? (g.below(2) ? 15 : 0) : g.below(16));
        d.emission = uint8_t(g.below(4) ? 0 : g.below(16));
        d.falls = g.below(4) == 0;
        if (d.shape == BlockShape::Fluid) {
            d.fluid = uint8_t(g.below(4));
            d.fluidSpread = uint8_t(g.below(8));
            d.fluidTicks = 1 + g.below(6);
            d.infiniteSource = g.below(2);
        }
        d.growChance = g.below(3) ? 0 : g.below(4097);
        d.growInto = BlockId(g.below(n));
        for (auto& t : d.textures) t = uint16_t(g.below(3) ? 7 : g.below(65536));
        r.add(d);
    }
    return r;
}

VoxelChunk piece(Random& g, const BlockRegistry& r) {
    VoxelChunk c;
    const uint32_t kind = g.below(5), some = 1 + g.below(6);
    const auto one = [&] { return BlockId(g.below(uint32_t(r.defs.size()))); };
    const BlockId a = one(), b = one();
    for (int i = 0; i < kVoxelChunkVolume; ++i) {
        const auto at = size_t(i);
        if (kind == 1) c.blocks[at] = i >> 8 < int(some) ? a : kAir;
        if (kind == 2) c.blocks[at] = g.below(some) ? kAir : one();
        if (kind == 3) c.blocks[at] = i / 97 % 3 ? a : b;
        if (kind == 4) c.blocks[at] = g.below(40) ? (i >> 8 < 8 ? a : kAir) : one();
        c.meta[at] = uint8_t(g.below(6) ? 0 : g.below(16));
    }
    c.revision = g.next() >> g.below(32);
    c.nonAir = countNonAir(c);
    return c;
}

void world(Sum& s, const VoxelWorld& w) {
    s.add(w.hash());
    for (const auto& [c, chunk] : w.chunks())
        for (auto l : chunk.light) s.add(l);
    for (const auto& c : w.renderDirty) s.add(uint64_t(c.x * 31 + c.y * 7 + c.z));
    for (const auto& c : w.lightDirty) s.add(uint64_t(c.x * 31 + c.y * 7 + c.z));
}

BlockPos place(Random& g) { return {g.range(-20, 19), g.range(-20, 19), g.range(-20, 19)}; }
Real part(Random& g, int far) {
    const Real whole = Real::fromInt(g.range(-far, far));
    return whole + (g.below(3) ? g.unit() : Real{});
}

uint64_t making(Random& g) {
    Sum s;
    const auto r = blocks(g);
    const auto id = [&] { return BlockId(g.below(uint32_t(r.defs.size()) + (g.below(40) ? 0 : 1))); };
    VoxelGenConfig c;
    c.seed = uint64_t(g.next()) << 32 | g.next();
    c.seaLevel = g.range(-20, 70), c.baseHeight = g.range(-10, 70), c.heightAmplitude = g.range(0, 40), c.heightScale = g.range(1, 200);
    c.bedrockY = g.range(-40, 10), c.octaves = 1 + g.below(8), c.stone = id(), c.water = id(), c.bedrock = id();
    c.caves = g.below(4) != 0, c.caveScale = g.range(1, 40), c.caveMinY = g.range(-60, 0), c.caveMaxY = g.range(0, 120), c.caveThreshold = g.below(70000);
    c.biomeScale = g.range(1, 300), c.treeMinHeight = 1 + g.below(6), c.treeMaxHeight = c.treeMinHeight + g.below(6);
    uint32_t to = 0;
    for (uint32_t i = 0, n = g.below(30) ? 1 + g.below(4) : 0; i < n; ++i) {
        to = i + 1 == n ? 1000 : to + g.below(400);
        c.biomes.push_back({"", to, id(), id(), id(), g.below(6), g.below(33), id(), id(), g.below(80), id(), g.range(-8, 8)});
    }
    for (uint32_t i = 0, n = g.below(4); i < n; ++i) c.ores.push_back({id(), g.below(3) ? c.stone : id(), g.range(-60, 0), g.range(-3, 90), g.below(12), g.below(20)});
    const auto wrong = validateGen(c, r);
    s.add(wrong.has_value());
    if (wrong) {
        for (char x : *wrong) s.add(uint64_t(x));
        if (c.biomes.empty()) return s.h;
    }
    const VoxelGenerator maker(c);
    for (int i = 0; i < 3; ++i) {
        const int far = g.below(4) ? 6 : 1 << 22;
        const ChunkPos at{g.range(-far, far), g.range(-3, 5), g.range(-far, far)};
        const auto made = maker.generate(at);
        for (auto b : made.blocks) s.add(b);
        s.add(made.nonAir);
        const int64_t x = g.range(-2000000, 2000000), y = g.range(-60, 100), z = g.range(-2000, 2000);
        s.add(uint64_t(maker.heightAt(x, z)));
        s.add(uint64_t(&maker.biomeAt(x, z) - maker.config().biomes.data()));
        s.add(maker.caveAt(x, y, z, g.range(-60, 100)));
        const uint32_t scale = 1 + g.below(90), salt = g.next();
        s.add(uint64_t(voxelNoise2(c.seed, x, z, scale, salt)));
        s.add(uint64_t(voxelNoise3(c.seed, x, y, z, scale, salt)));
    }
    return s.h;
}

VoxelWorld some(Random& g, const BlockRegistry& r) {
    VoxelBounds b;
    b.minChunkY = -2, b.maxChunkY = g.range(0, 1);
    VoxelWorld w(b);
    for (int x = -2; x < 2; ++x)
        for (int y = 1; y >= -2; --y)
            for (int z = -2; z < 2; ++z)
                if (g.below(3)) w.insert({x, y, z}, piece(g, r));
    return w;
}

uint64_t light(Random& g) {
    Sum s;
    const auto r = blocks(g);
    auto w = some(g, r);
    if (g.below(2)) s.add(lightPending(w, r, 1 + g.below(80)));
    world(s, w);
    for (int i = 0; i < 6; ++i) {
        const auto p = place(g);
        w.renderDirty.clear();
        if (const auto old = w.set(p, BlockId(g.below(uint32_t(r.defs.size()))), 0, r)) {
            const auto seen = relightBlock(w, r, p, *old).visited;
            s.add(seen);
        }
        if (g.below(4) == 0) {
            const ChunkPos c{g.range(-3, 2), g.range(-2, 1), g.range(-3, 2)};
            if (g.below(2)) w.unload(c);
            else if (w.insert(c, piece(g, r))) s.add(lightChunk(w, r, c).visited);
        }
        world(s, w);
    }
    return s.h;
}

uint64_t pictures(Random& g) {
    Sum s;
    const auto r = blocks(g);
    auto w = some(g, r);
    for (auto& [c, chunk] : w.chunks()) {
        const uint32_t kind = g.below(3);
        for (auto& l : w.chunk(c)->light) l = uint8_t(kind == 0 ? 0xf0 : kind == 1 ? g.next() : g.below(9) ? 0xf0 : g.next());
    }
    for (int i = 0; i < 3; ++i) {
        const VoxelMeshOptions o{g.below(4) != 0, g.below(4) != 0, g.below(4) != 0, g.below(2) != 0};
        auto in = voxelMeshInput(w, {g.range(-2, 1), g.range(-2, 1), g.range(-2, 1)});
        if (g.below(5) == 0) in.blocks[g.below(5832)] = 60000;
        auto m = meshChunk(in, r, o);
        s.add(m.revision), s.add(m.empty());
        const uint32_t layer = g.below(3);
        const float eye[]{float(g.range(-20, 20)) * 0.5f, float(g.range(-20, 20)) * 0.37f, float(g.range(-20, 20))};
        sortTranslucent(m.layers[layer], eye[0], eye[1], eye[2]);
        for (const auto& l : m.layers) {
            s.add(l.vertices.size()), s.add(l.quads());
            for (const auto& v : l.vertices) {
                for (float f : {v.x, v.y, v.z, v.u, v.v}) s.add(number(f));
                s.add(v.texture), s.add(v.blockId), s.add(uint8_t(v.nx)), s.add(uint8_t(v.ny)), s.add(uint8_t(v.nz)), s.add(v.ao), s.add(v.sky), s.add(v.block);
            }
            for (auto n : l.indices) s.add(n);
        }
    }
    return s.h;
}

void spoil(Random& g, std::vector<uint8_t>& b) {
    switch (g.below(5)) {
    case 0: b.resize(g.below(uint32_t(b.size()) + 1)); break;
    case 1: b.push_back(uint8_t(g.next())); break;
    case 2: b[g.below(uint32_t(b.size()))] = uint8_t(g.next()); break;
    case 3: b[g.below(std::min<uint32_t>(24, uint32_t(b.size())))] ^= uint8_t(1u << g.below(8)); break;
    default: {
        const auto more = uint8_t(g.next());
        b.insert(b.begin() + g.below(uint32_t(b.size())), more);
    }
    }
}
void seal(std::vector<uint8_t>& b) { // the right sum below a broken region
    if (b.size() < 8) return;
    VoxelHasher h;
    for (size_t i = 0; i + 8 < b.size(); ++i) h.byte(b[i]);
    for (size_t i = 0; i < 8; ++i) b[b.size() - 8 + i] = uint8_t(h.h >> (8 * i));
}

uint64_t files(Random& g) {
    Sum s;
    const auto r = blocks(g);
    std::map<ChunkPos, std::vector<uint8_t>> all;
    for (uint32_t i = 0, n = 1 + g.below(4); i < n; ++i) {
        auto c = piece(g, r);
        if (g.below(8) == 0)
            for (auto& b : c.blocks) b = BlockId(g.next());
        const auto b = encodeChunk(c);
        s.bytes(b);
        const int far = g.below(6) ? 40 : 1 << 27;
        all[{g.range(-far, far), g.range(-far, far), g.range(-far, far + (g.below(9) == 0))}] = b;
        for (int k = 0; k < 6; ++k) {
            auto x = b;
            if (k) spoil(g, x);
            const auto back = decodeChunk(x, k > 3 ? 70000 : r.defs.size());
            s.add(back.has_value());
            if (!back) continue;
            s.add(back->revision), s.add(back->nonAir);
            for (auto v : back->blocks) s.add(v);
            for (auto v : back->meta) s.add(v);
        }
    }
    const auto region = encodeRegion(all);
    s.bytes(region);
    for (int k = 0; k < 6; ++k) {
        auto x = region;
        if (k) spoil(g, x);
        if (k > 1) seal(x);
        const auto back = decodeRegion(x, k == 5 ? 70000 : r.defs.size(), g.below(5) ? 1 << 16 : 2);
        s.add(back.has_value());
        if (back)
            for (const auto& [c, b] : *back) s.add(uint64_t(c.x)), s.add(uint64_t(c.y)), s.add(uint64_t(c.z)), s.bytes(b);
    }
    return s.h;
}

uint64_t ticks(Random& g) {
    Sum s;
    const auto r = blocks(g);
    auto w = some(g, r);
    VoxelTickRules rules;
    rules.randomTicksPerChunk = g.below(20), rules.maxUpdatesPerStep = g.below(4) ? 4096 : 20, rules.fallTicks = 1 + g.below(4);
    for (uint32_t i = 0, n = g.below(4); i < n; ++i)
        rules.reactions.push_back({uint8_t(1 + g.below(3)), uint8_t(g.below(4)), BlockId(g.below(uint32_t(r.defs.size()))), BlockId(g.below(uint32_t(r.defs.size())))});
    VoxelTickState t;
    Random chance(g.next(), 3);
    std::set<ChunkPos> active{{0, 0, 0}, {-1, -1, 0}, {5, 0, 0}};
    uint64_t now = 0;
    for (int i = 0; i < 12; ++i) {
        for (int k = 0; k < 10; ++k) {
            const auto p = place(g);
            const auto block = BlockId(g.below(uint32_t(r.defs.size())));
            const auto carried = uint8_t(g.below(3) ? 0 : g.below(16));
            if (w.set(p, block, carried, r)) notifyVoxelChange(t, w, r, rules, p, now);
        }
        now += g.below(8) ? 1 + g.below(3) : 0;
        const auto out = stepVoxelTicks(rules, t, w, r, now, chance, g.below(2) ? &active : nullptr);
        s.add(out.has_value());
        if (out) {
            s.add(out->processed), s.add(out->randomTicks), s.add(out->budgetHit);
            for (const auto& c : out->changed) s.add(uint64_t(c.pos.x)), s.add(uint64_t(c.pos.y)), s.add(uint64_t(c.pos.z)), s.add(c.oldBlock);
        }
        s.add(voxelTicksHash(t)), s.add(chance.state());
    }
    world(s, w);
    return s.h;
}

uint64_t ways(Random& g) {
    Sum s;
    const auto r = blocks(g);
    const auto w = some(g, r);
    for (int i = 0; i < 40; ++i) {
        const Vec3 a{part(g, 18), part(g, 18), part(g, 18)};
        const Vec3 d{g.below(4) ? part(g, 30) : Real{}, g.below(4) ? part(g, 30) : Real{}, part(g, 2)};
        const int most = g.below(4) ? 1024 : int(g.below(20));
        const auto h = i % 2 ? voxelRaycastSolid(w, r, a, d) : voxelRaycast(w, r, a, d, [](BlockId id, const BlockDef&) { return id == 2; }, most);
        s.add(h.hit), s.add(h.unloaded), s.add(uint64_t(h.face)), s.add(number(h.t));
        for (const auto& p : {h.block, h.before}) s.add(uint64_t(p.x)), s.add(uint64_t(p.y)), s.add(uint64_t(p.z));
        const Real high = g.below(2) ? 1_fx : Real{};
        const VoxelBox box{a, {a.x + g.unit(), a.y + g.unit() + high, a.z + g.unit()}};
        const bool closed = g.below(2);
        s.add(voxelOverlapsSolid(w, r, box, closed)), s.add(voxelGrounded(w, r, box, fromQ16(64), closed));
        const Vec3 by{part(g, 3), g.below(4) ? part(g, 17) : Real{}, part(g, 3)};
        const auto m = voxelMoveBox(w, r, box, by, closed);
        s.add(m.hit[0]), s.add(m.hit[1]), s.add(m.hit[2]), s.add(m.grounded), s.add(m.ceiling), s.add(m.tooFar);
        s.add(number(m.delta.x)), s.add(number(m.delta.y)), s.add(number(m.delta.z));
    }
    return s.h;
}

using Part = uint64_t (*)(Random&);
constexpr Part parts[] = {making, light, pictures, files, ticks, ways};
constexpr const char* names[] = {"making", "light", "pictures", "files", "ticks", "ways"};
} // namespace

int main(int argc, char** argv) {
    if (argc > 2) { // each case by itself: runs, seed
        for (int i = 0; i < std::atoi(argv[1]); ++i)
            for (size_t k = 0; k < 6; ++k) {
                Random g(uint64_t(i) + uint64_t(std::atoi(argv[2])) * 1000003, k);
                std::printf("%s %d %016llx\n", names[k], i, static_cast<unsigned long long>(parts[k](g)));
            }
        return 0;
    }
    constexpr uint64_t expected[] = {0x7109a829c579466d, 0x28336af52076cd6a, 0x5feb847511aefaf4, 0x0e9d8761e765f8b2, 0x727ac5e9b2dd15eb,
                                     std::is_same_v<Real, Fixed> ? 0x7016c8111818e1c9 : 0x9ad4b8d0815005be};
    int failed = 0;
    for (size_t k = 0; k < 6; ++k) {
        Sum s;
        for (uint64_t i = 0; i < 40; ++i) {
            Random g(i, k);
            s.add(parts[k](g));
        }
        const bool good = s.h == expected[k];
        std::printf("%s %s 0x%016llx\n", good ? "ok  " : "FAIL", names[k], static_cast<unsigned long long>(s.h));
        failed += !good;
    }
    return failed ? 1 : 0;
}
