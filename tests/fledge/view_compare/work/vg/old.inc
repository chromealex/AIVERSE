uint32_t hashCell(int x, int y) { uint32_t h = uint32_t(x) * 73856093u ^ uint32_t(y) * 19349663u; h ^= h >> 13; h *= 0x5bd1e995u; return h ^ (h >> 15); }
float noiseOf(int x, int y) { return float(hashCell(x, y) & 255) / 255.0f; }

struct Hasher {
    uint64_t h = 1469598103934665603ull;
    void add(uint64_t v) { for (int i = 0; i < 8; ++i) { h ^= (v >> (i * 8)) & 0xff; h *= 1099511628211ull; } }
};

int TR::kindOf(const MapGrid& g, size_t i, bool flatDig) const {
    return terrainCellKind(g.flags[i],flatDig && g.dig[i]);
}

float3 TR::cellColor(const MapGrid& g, int x, int y, bool flatDig) const {
    const size_t i = terrain::cellIndexClamped(g, x, y);
    const float n = noiseOf(x, y);
    const int kind = kindOf(g, i, flatDig);
    float3 c;
    if (look_.hasColor[kind]) c = look_.color[kind] * (0.96f + n * 0.08f);
    else switch (kind) {
        case kKindLakebed: c = {0.32f, 0.40f, 0.30f}; break;
        case kKindDug: c = {0.46f + n * 0.04f, 0.41f + n * 0.03f, 0.34f}; break;        // under diggable rock: earthen floor once dug
        case kKindBlocked: c = {0.47f + n * 0.05f, 0.45f + n * 0.05f, 0.42f}; break;
        case kKindRock: c = {0.56f + n * 0.04f, 0.50f + n * 0.04f, 0.44f}; break;       // buildable rock plate
        case kKindRamp: c = {0.55f + n * 0.03f, 0.50f, 0.36f}; break;                   // ramp: packed earth
        case kKindShallows: c = {0.42f, 0.55f, 0.50f}; break;
        case kKindSand: c = {0.60f + n * 0.04f, 0.52f, 0.38f}; break;                   // path / sand
        default: c = {0.33f + n * 0.05f, 0.52f + n * 0.06f, 0.24f + n * 0.03f}; break; // grass
    }
    if (!heightfield_) c = c * (1.0f + float(g.level[i]) * 0.05f);   // plateaus a bit brighter
    return c;
}

uint64_t TR::chunkHash(const MapGrid& g, const Chunk& c, bool flatDig) const {
    Hasher h;
    if (heightfield_) {
        for (int y = std::max(0, c.y0 - 1); y <= std::min(g.h, c.y1 + 1); ++y)
            for (int x = std::max(0, c.x0 - 1); x <= std::min(g.w, c.x1 + 1); ++x) h.add(uint64_t(uint16_t(g.corner[size_t(g.cornerIndex(x, y))])));
    }
    for (int y = std::max(0, c.y0 - 2); y < std::min(g.h, c.y1 + 2); ++y)
        for (int x = std::max(0, c.x0 - 2); x < std::min(g.w, c.x1 + 2); ++x) {
            size_t i = size_t(g.index(x, y));
            // cell colour inputs (vertex colours) + geometry inputs (levels mode)
            h.add(uint64_t(g.flags[i] & (kCellGround | kCellWater | kCellNoBuild | kCellRamp | kCellRock)) |
                  (uint64_t(uint8_t(g.level[i])) << 8) | (uint64_t(uint16_t(g.height[i])) << 16) | (uint64_t(flatDig && g.dig[i] ? 1 : 0) << 32));
        }
    return h.h;
}

void TR::buildLevelsChunk(FakeDev& dev, const MapGrid& g, Chunk& c, bool flatDig) {
    const int W = g.w, H = g.h;
    auto level = [&](int x, int y) { return int(g.level[terrain::cellIndexClamped(g, x, y)]); };
    auto corners = [&](int x, int y, float* o) {
        o[0] = terrain::cellCorner(g, lh_, x, y, 0, 0, flatDig); o[1] = terrain::cellCorner(g, lh_, x, y, 1, 0, flatDig);
        o[2] = terrain::cellCorner(g, lh_, x, y, 0, 1, flatDig); o[3] = terrain::cellCorner(g, lh_, x, y, 1, 1, flatDig);
    };
    // corner heights for the chunk plus one cell east/south (walls)
    const int ex = std::min(W, c.x1 + 1), ey = std::min(H, c.y1 + 1);
    const int cwid = ex - c.x0;
    std::vector<float> ch(size_t(cwid * (ey - c.y0)) * 4);
    for (int y = c.y0; y < ey; ++y) for (int x = c.x0; x < ex; ++x) corners(x, y, &ch[size_t((y - c.y0) * cwid + (x - c.x0)) * 4]);
    auto chAt = [&](int x, int y) { return &ch[size_t((y - c.y0) * cwid + (x - c.x0)) * 4]; };
    // cell colours for the chunk plus a one cell border (corner colour averages)
    const int bx0 = std::max(0, c.x0 - 1), by0 = std::max(0, c.y0 - 1), bx1 = std::min(W, c.x1 + 1), by1 = std::min(H, c.y1 + 1);
    const int bw = bx1 - bx0;
    std::vector<float3> col(size_t(bw * (by1 - by0)));
    for (int y = by0; y < by1; ++y) for (int x = bx0; x < bx1; ++x) col[size_t((y - by0) * bw + (x - bx0))] = cellColor(g, x, y, flatDig);
    auto colAt = [&](int x, int y) { return col[size_t((y - by0) * bw + (x - bx0))]; };

    std::vector<TV> v;
    std::vector<uint32_t> idx;
    v.reserve(size_t((c.x1 - c.x0) * (c.y1 - c.y0)) * 5);
    float3 bmin{1e9f, 1e9f, 1e9f}, bmax{-1e9f, -1e9f, -1e9f};
    auto vert = [&](float3 p, float3 n, uint32_t rgba) {
        bmin = min3(bmin, p); bmax = max3(bmax, p);
        v.push_back({p, n, rgba, {p.y, 0}});
        return uint32_t(v.size() - 1);
    };
    auto quad = [&](float3 p0, float3 p1, float3 p2, float3 p3, float3 n, uint32_t c0, uint32_t c1, uint32_t c2, uint32_t c3) {
        uint32_t base = vert(p0, n, c0); vert(p1, n, c1); vert(p2, n, c2); vert(p3, n, c3);
        // front faces satisfy cross(b - a, c - a) . n > 0; fix the winding per triangle
        auto tri = [&](uint32_t i, uint32_t j, uint32_t k, float3 a, float3 bp, float3 cp) {
            if (dot(cross(bp - a, cp - a), n) >= 0) { idx.push_back(i); idx.push_back(j); idx.push_back(k); }
            else { idx.push_back(i); idx.push_back(k); idx.push_back(j); }
        };
        tri(base, base + 2, base + 1, p0, p2, p1);
        tri(base + 1, base + 2, base + 3, p1, p2, p3);
    };
    auto solid = [](float3 cc) { return rgbaf({cc.x, cc.y, cc.z, 1}); };
    auto wallColor = [&](int x, int y) {
        float n = noiseOf(x * 3, y * 7);
        return solid({0.42f + n * 0.06f, 0.38f + n * 0.05f, 0.33f + n * 0.04f});
    };
    // corner colour: average over the cells around the corner on the same level (soft ground, sharp
    // cliffs). Alpha = bit mask of those cells: the vertex shader adds their dynamic tint.
    auto cornerCol = [&](int x, int y, int cx, int cy) {
        float3 sum{};
        float cnt = 0;
        int mask = 0;
        const int lv = level(x, y);
        for (int dy = cy - 1; dy <= cy; ++dy)
            for (int dx = cx - 1; dx <= cx; ++dx) {
                int nx = x + dx, ny = y + dy;
                if (!g.inside(nx, ny) || level(nx, ny) != lv) continue;
                sum += colAt(nx, ny); cnt += 1;
                mask |= 1 << ((dx - cx + 1) + 2 * (dy - cy + 1));
            }
        float3 cc = cnt > 0 ? sum * (1.0f / cnt) : colAt(x, y);
        uint32_t rgba = rgbaf({cc.x, cc.y, cc.z, 1});
        return (rgba & 0x00ffffffu) | (uint32_t(mask) << 24);
    };
    for (int y = c.y0; y < c.y1; ++y)
        for (int x = c.x0; x < c.x1; ++x) {
            const float* k = chAt(x, y);
            float3 n = normalize({(k[0] + k[2]) - (k[1] + k[3]), 2.0f, (k[0] + k[1]) - (k[2] + k[3])});
            quad({float(x), k[0], float(y)}, {float(x + 1), k[1], float(y)}, {float(x), k[2], float(y + 1)}, {float(x + 1), k[3], float(y + 1)}, n,
                 cornerCol(x, y, 0, 0), cornerCol(x, y, 1, 0), cornerCol(x, y, 0, 1), cornerCol(x, y, 1, 1));
        }
    for (int y = c.y0; y < c.y1; ++y)
        for (int x = c.x0; x < c.x1; ++x) {
            const float* a = chAt(x, y);
            if (x + 1 < W) { // east edge: a(1,0),a(1,1) vs b(0,0),b(0,1)
                const float* bb = chAt(x + 1, y);
                float ta = a[1], tb = a[3], ua = bb[0], ub = bb[2];
                if (std::fabs(ta - ua) > 0.05f || std::fabs(tb - ub) > 0.05f) {
                    bool aHigh = ta + tb > ua + ub;
                    float3 n = aHigh ? float3{1, 0, 0} : float3{-1, 0, 0};
                    float X = float(x + 1);
                    if (aHigh) { uint32_t wc = wallColor(x, y); quad({X, ta, float(y)}, {X, tb, float(y + 1)}, {X, ua, float(y)}, {X, ub, float(y + 1)}, n, wc, wc, wc, wc); }
                    else { uint32_t wc = wallColor(x + 1, y); quad({X, ub, float(y + 1)}, {X, ua, float(y)}, {X, tb, float(y + 1)}, {X, ta, float(y)}, n, wc, wc, wc, wc); }
                }
            }
            if (y + 1 < H) { // south edge: a(0,1),a(1,1) vs b(0,0),b(1,0)
                const float* bb = chAt(x, y + 1);
                float ta = a[2], tb = a[3], ua = bb[0], ub = bb[1];
                if (std::fabs(ta - ua) > 0.05f || std::fabs(tb - ub) > 0.05f) {
                    bool aHigh = ta + tb > ua + ub;
                    float3 n = aHigh ? float3{0, 0, 1} : float3{0, 0, -1};
                    float Z = float(y + 1);
                    if (aHigh) { uint32_t wc = wallColor(x, y); quad({float(x + 1), tb, Z}, {float(x), ta, Z}, {float(x + 1), ub, Z}, {float(x), ua, Z}, n, wc, wc, wc, wc); }
                    else { uint32_t wc = wallColor(x, y + 1); quad({float(x), ua, Z}, {float(x + 1), ub, Z}, {float(x), ta, Z}, {float(x + 1), tb, Z}, n, wc, wc, wc, wc); }
                }
            }
        }
    // skirts down the map border
    for (int x = c.x0; x < c.x1; ++x) {
        if (c.y0 == 0) {
            const float* top = chAt(x, 0);
            uint32_t wc = wallColor(x, 0);
            if (top[0] > 0.0f || top[1] > 0.0f) quad({float(x + 1), top[1], 0}, {float(x), top[0], 0}, {float(x + 1), kApronY, 0}, {float(x), kApronY, 0}, {0, 0, -1}, wc, wc, wc, wc);
        }
        if (c.y1 == H) {
            const float* bot = chAt(x, H - 1);
            uint32_t wc = wallColor(x, H - 1);
            if (bot[2] > 0.0f || bot[3] > 0.0f) quad({float(x), bot[2], float(H)}, {float(x + 1), bot[3], float(H)}, {float(x), kApronY, float(H)}, {float(x + 1), kApronY, float(H)}, {0, 0, 1}, wc, wc, wc, wc);
        }
    }
    for (int y = c.y0; y < c.y1; ++y) {
        if (c.x0 == 0) {
            const float* l = chAt(0, y);
            uint32_t wc = wallColor(0, y);
            if (l[0] > 0.0f || l[2] > 0.0f) quad({0, l[0], float(y)}, {0, l[2], float(y + 1)}, {0, kApronY, float(y)}, {0, kApronY, float(y + 1)}, {-1, 0, 0}, wc, wc, wc, wc);
        }
        if (c.x1 == W) {
            const float* r = chAt(W - 1, y);
            uint32_t wc = wallColor(W - 1, y);
            if (r[1] > 0.0f || r[3] > 0.0f) quad({float(W), r[3], float(y + 1)}, {float(W), r[1], float(y)}, {float(W), kApronY, float(y + 1)}, {float(W), kApronY, float(y)}, {1, 0, 0}, wc, wc, wc, wc);
        }
    }
    c.lods.resize(1);
    upload(dev, v, idx, c.lods[0]);
    c.bmin = bmin; c.bmax = bmax;
}

void TR::buildHeightChunk(FakeDev& dev, const MapGrid& g, Chunk& c) {
    const int W = g.w, H = g.h;
    auto hAt = [&](int X, int Y) { return terrain::cornerHeight(g, X, Y); };
    auto normalAt = [&](int X, int Y) { return normalize({hAt(X - 1, Y) - hAt(X + 1, Y), 2.0f, hAt(X, Y - 1) - hAt(X, Y + 1)}); };
    auto colorAt = [&](int X, int Y) {
        float3 sum{};
        float cnt = 0;
        int mask = 0;
        for (int i = 0; i < 4; ++i) {
            int x = X - 1 + (i & 1), y = Y - 1 + (i >> 1);
            if (!g.inside(x, y)) continue;
            sum += cellColor(g, x, y, false); cnt += 1; mask |= 1 << i;
        }
        float3 cc = cnt > 0 ? sum * (1.0f / cnt) : float3{0.3f, 0.45f, 0.24f};
        return (rgbaf({cc.x, cc.y, cc.z, 1}) & 0x00ffffffu) | (uint32_t(mask) << 24);
    };
    auto wallColor = [&](int x, int y) {
        float n = noiseOf(x * 3, y * 7);
        return rgbaf({0.42f + n * 0.06f, 0.38f + n * 0.05f, 0.33f + n * 0.04f, 1});
    };
    c.lods.resize(size_t(lodLevels_));
    float3 bmin{1e9f, 1e9f, 1e9f}, bmax{-1e9f, -1e9f, -1e9f};
    for (int k = 0; k < lodLevels_; ++k) {
        const int s = 1 << k;
        std::vector<TV> v;
        std::vector<uint32_t> idx;
        // vertex grid: multiples of s inside the chunk, plus the chunk's far edge (may not be a multiple at the map edge)
        std::vector<int> xs, ys;
        for (int x = c.x0; x < c.x1; x += s) xs.push_back(x);
        xs.push_back(c.x1);
        for (int y = c.y0; y < c.y1; y += s) ys.push_back(y);
        ys.push_back(c.y1);
        const int nx = int(xs.size()), ny = int(ys.size());
        auto morphAt = [&](int X, int Y) {
            if (k + 1 >= lodLevels_) return hAt(X, Y);
            const int S = 2 * s;
            int X0 = (X / S) * S, Y0 = (Y / S) * S;
            if (X0 == X && Y0 == Y) return hAt(X, Y);
            int X1 = std::min(X0 + S, W), Y1 = std::min(Y0 + S, H);
            float fx = X1 > X0 ? float(X - X0) / float(X1 - X0) : 0.0f, fz = Y1 > Y0 ? float(Y - Y0) / float(Y1 - Y0) : 0.0f;
            return terrain::quadSurface(hAt(X0, Y0), hAt(X1, Y0), hAt(X0, Y1), hAt(X1, Y1), fx, fz);
        };
        v.reserve(size_t(nx * ny) + size_t(nx + ny) * 4);
        for (int j = 0; j < ny; ++j)
            for (int i = 0; i < nx; ++i) {
                int X = xs[size_t(i)], Y = ys[size_t(j)];
                float3 p{float(X), hAt(X, Y), float(Y)};
                if (k == 0) { bmin = min3(bmin, p); bmax = max3(bmax, p); }
                v.push_back({p, normalAt(X, Y), colorAt(X, Y), {morphAt(X, Y), 0}});
            }
        // Shared quad diagonal/winding; terrain LOD skirts are still
        // authored by this host immediately after these indices.
        ::nemi::view::appendQuadGridIndices(idx,nx,ny);
        auto vi = [&](int i, int j) { return uint32_t(j * nx + i); };
        // skirts: hide cracks between chunks on different LOD levels
        if (lodLevels_ > 1) {
            const float depth = 0.3f + 0.25f * float(s);
            auto skirt = [&](uint32_t ia, uint32_t ib, float3 out) {
                TV a = v[ia], b = v[ib];
                TV a2 = a, b2 = b;
                a2.pos.y -= depth; b2.pos.y -= depth; a2.morph[0] -= depth; b2.morph[0] -= depth;
                uint32_t base = uint32_t(v.size());
                v.push_back(a); v.push_back(b); v.push_back(a2); v.push_back(b2);
                float3 e = b.pos - a.pos, dn{0, -1, 0};
                if (dot(cross(e, dn), out) >= 0) idx.insert(idx.end(), {base, base + 2, base + 1, base + 1, base + 2, base + 3});
                else idx.insert(idx.end(), {base, base + 1, base + 2, base + 1, base + 3, base + 2});
            };
            for (int i = 0; i + 1 < nx; ++i) { skirt(vi(i, 0), vi(i + 1, 0), {0, 0, -1}); skirt(vi(i, ny - 1), vi(i + 1, ny - 1), {0, 0, 1}); }
            for (int j = 0; j + 1 < ny; ++j) { skirt(vi(0, j), vi(0, j + 1), {-1, 0, 0}); skirt(vi(nx - 1, j), vi(nx - 1, j + 1), {1, 0, 0}); }
        }
        // walls down the map border to the apron
        auto border = [&](int X0, int Y0, int X1, int Y1, float3 n, int cx, int cy) {
            float h0 = hAt(X0, Y0), h1 = hAt(X1, Y1);
            if (h0 <= 0.0f && h1 <= 0.0f) return;
            uint32_t wc = wallColor(cx, cy);
            uint32_t base = uint32_t(v.size());
            v.push_back({{float(X0), h0, float(Y0)}, n, wc, {h0, 0}});
            v.push_back({{float(X1), h1, float(Y1)}, n, wc, {h1, 0}});
            v.push_back({{float(X0), kApronY, float(Y0)}, n, wc, {kApronY, 0}});
            v.push_back({{float(X1), kApronY, float(Y1)}, n, wc, {kApronY, 0}});
            float3 e = float3{float(X1 - X0), 0, float(Y1 - Y0)};
            if (dot(cross(e, float3{0, -1, 0}), n) >= 0) idx.insert(idx.end(), {base, base + 2, base + 1, base + 1, base + 2, base + 3});
            else idx.insert(idx.end(), {base, base + 1, base + 2, base + 1, base + 3, base + 2});
        };
        if (k == 0) {
            for (int x = c.x0; x < c.x1; ++x) {
                if (c.y0 == 0) border(x, 0, x + 1, 0, {0, 0, -1}, x, 0);
                if (c.y1 == H) border(x, H, x + 1, H, {0, 0, 1}, x, H - 1);
            }
            for (int y = c.y0; y < c.y1; ++y) {
                if (c.x0 == 0) border(0, y, 0, y + 1, {-1, 0, 0}, 0, y);
                if (c.x1 == W) border(W, y, W, y + 1, {1, 0, 0}, W - 1, y);
            }
        } else {
            for (int i = 0; i + 1 < nx; ++i) {
                if (c.y0 == 0) border(xs[size_t(i)], 0, xs[size_t(i + 1)], 0, {0, 0, -1}, xs[size_t(i)], 0);
                if (c.y1 == H) border(xs[size_t(i)], H, xs[size_t(i + 1)], H, {0, 0, 1}, xs[size_t(i)], H - 1);
            }
            for (int j = 0; j + 1 < ny; ++j) {
                if (c.x0 == 0) border(0, ys[size_t(j)], 0, ys[size_t(j + 1)], {-1, 0, 0}, 0, ys[size_t(j)]);
                if (c.x1 == W) border(W, ys[size_t(j)], W, ys[size_t(j + 1)], {1, 0, 0}, W - 1, ys[size_t(j)]);
            }
        }
        upload(dev, v, idx, c.lods[size_t(k)]);
    }
    bmin.y = std::min(bmin.y, kApronY) - 1.0f;   // skirts
    c.bmin = bmin; c.bmax = bmax;
}

void TR::buildApron(FakeDev& dev, const MapGrid& g) {
    const float W = float(g.w), H = float(g.h), A = float(kApron);
    std::vector<TV> v;
    std::vector<uint32_t> idx;
    const uint32_t col = rgbaf({0.30f, 0.45f, 0.24f, 1}); // flat: per-cell noise would show as a checkerboard
    auto rect = [&](float x0, float z0, float x1, float z1) {
        uint32_t b = uint32_t(v.size());
        for (float3 p : {float3{x0, kApronY, z0}, float3{x1, kApronY, z0}, float3{x0, kApronY, z1}, float3{x1, kApronY, z1}})
            v.push_back({p, {0, 1, 0}, col, {kApronY, 0}});
        idx.insert(idx.end(), {b, b + 2, b + 1, b + 1, b + 2, b + 3});
    };
    rect(-A, -A, W + A, 0);
    rect(-A, H, W + A, H + A);
    rect(-A, 0, 0, H);
    rect(W, 0, W + A, H);
    upload(dev, v, idx, apron_);
}

void TR::updateCellTextures(FakeDev& dev, const MapGrid& g, bool flatDig) {
    const int W = g.w, H = g.h;
    if (texW_ != W || texH_ != H) {
        // Allocate all replacements and their CPU storage first. A failed
        // second/third GPU allocation must not destroy the published set.
        std::vector<uint8_t> nextCell(size_t(W)*size_t(H)*4,0);
        std::vector<uint8_t> nextDyn(size_t(W)*size_t(H)*4,0);
        std::vector<uint8_t> nextSplat(size_t(W)*size_t(H)*4,0);
        std::vector<uint8_t> nextVision(size_t(W)*size_t(H),255);
        gfx::TextureHandle nextCellTex{},nextDynTex{},nextSplatTex{},nextVisionTex{};
        try {
            gfx::TextureDesc td;
            td.width=W; td.height=H; td.filter=gfx::Filter::Nearest;
            td.data=nextCell.data(); td.label="terrain cells";
            nextCellTex=createTerrainTexture(dev,td);
            if(!nextCellTex.valid())throw std::runtime_error("terrain cell texture allocation failed");
            td.data=nextDyn.data(); td.label="terrain dynamic";
            nextDynTex=createTerrainTexture(dev,td);
            if(!nextDynTex.valid())throw std::runtime_error("terrain dynamic texture allocation failed");
            td.filter=gfx::Filter::Linear;
            td.data=nextSplat.data(); td.label="terrain splat";
            nextSplatTex=createTerrainTexture(dev,td);
            if(!nextSplatTex.valid())throw std::runtime_error("terrain splat texture allocation failed");
            td.format=gfx::PixelFormat::R8;
            td.data=nextVision.data(); td.label="terrain vision";
            nextVisionTex=createTerrainTexture(dev,td);
            if(!nextVisionTex.valid())throw std::runtime_error("terrain vision texture allocation failed");
        }catch(...) {
            if(nextCellTex.valid())dev.destroyTexture(nextCellTex);
            if(nextDynTex.valid())dev.destroyTexture(nextDynTex);
            if(nextSplatTex.valid())dev.destroyTexture(nextSplatTex);
            if(nextVisionTex.valid())dev.destroyTexture(nextVisionTex);
            throw;
        }
        retiredMeshes_.retireTexture(dev,cellTex_);
        retiredMeshes_.retireTexture(dev,dynTex_);
        retiredMeshes_.retireTexture(dev,splatTex_);
        retiredMeshes_.retireTexture(dev,visionTex_);
        cellTex_=nextCellTex;
        dynTex_=nextDynTex;
        splatTex_=nextSplatTex;
        visionTex_=nextVisionTex;
        cellPx_=std::move(nextCell);
        dynPx_=std::move(nextDyn);
        splatPx_=std::move(nextSplat);
        visionPx_=std::move(nextVision);
        texW_=W; texH_=H;
        visionInit_=false;
    }
    cellLayerOf_.resize(size_t(W * H));
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            size_t i = size_t(y * W + x);
            float3 c = cellColor(g, x, y, flatDig);
            uint32_t px = rgbaf({c.x, c.y, c.z, 1});
            std::memcpy(&cellPx_[i * 4], &px, 4);
            int layer = i < materialLayer_.size() && materialLayer_[i] < 4 ? materialLayer_[i] : look_.cellLayer[kindOf(g, i, flatDig)];
            cellLayerOf_[i] = uint8_t(look_.cellLayer[kindOf(g, i, flatDig)]);
            layer = std::clamp(layer, 0, std::max(0, int(look_.layers.size()) - 1));
            for (int k = 0; k < 4; ++k) splatPx_[i * 4 + size_t(k)] = k == layer ? 255 : 0;
        }
    dev.updateTexture(cellTex_, 0, 0, W, H, cellPx_.data(), W * 4);
    dev.updateTexture(splatTex_, 0, 0, W, H, splatPx_.data(), W * 4);
}

void TR::updateDynamic(FakeDev& dev, const MapGrid& g, bool all,
                                    const std::vector<uint8_t>& cover) {
    const int W = g.w, H = g.h;
    if (!dynTex_.valid() || texW_ != W || texH_ != H) return;
    const int rows = all ? H : std::clamp(65536 / std::max(W, 1), 1, H);
    int lo = H, hi = -1;
    for (int r = 0; r < rows; ++r) {
        int y = all ? r : (dynRow_ + r) % H;
        bool changed = false;
        for (int x = 0; x < W; ++x) {
            size_t i = size_t(y * W + x);
            uint8_t px[4] = {0, 0, 0, i < cover.size() ? cover[i] : uint8_t(0)};
            if (g.fieldRes[i] >= 0 && g.fieldAmt[i] > Real{}) {
                float k = std::min(1.0f, float(g.fieldAmt[i].toDouble()) / 60.0f) * (0.55f + noiseOf(x, y) * 0.25f);
                px[0] = uint8_t(std::clamp(k * 255.0f + 0.5f, 1.0f, 255.0f));
                px[1] = uint8_t((g.fieldRes[i] % 3) * 127);
            }
            if (g.creep[i]) px[2] = 255;
            if (std::memcmp(&dynPx_[i * 4], px, 4) != 0) { std::memcpy(&dynPx_[i * 4], px, 4); changed = true; }
        }
        if (changed) { lo = std::min(lo, y); hi = std::max(hi, y); }
    }
    if (!all) dynRow_ = (dynRow_ + rows) % H;
    if (hi >= lo) dev.updateTexture(dynTex_, 0, lo, W, hi - lo + 1, &dynPx_[size_t(lo * W) * 4], W * 4);
}

void TR::updateVision(FakeDev& dev, const std::vector<uint8_t>& vision) {
    if (!visionTex_.valid() || vision.size() != visionPx_.size()) return;
    const int W = texW_, H = texH_;
    int lo = H, hi = -1;
    for (int y = 0; y < H; ++y) {
        uint8_t* dst = &visionPx_[size_t(y * W)];
        const uint8_t* src = &vision[size_t(y * W)];
        bool changed = !visionInit_;
        for (int x = 0; x < W; ++x) {
            uint8_t v = src[x] >= 2 ? 255 : src[x] == 1 ? 128 : 0;
            if (dst[x] != v) { dst[x] = v; changed = true; }
        }
        if (changed) { lo = std::min(lo, y); hi = std::max(hi, y); }
    }
    visionInit_ = true;
    if (hi >= lo) dev.updateTexture(visionTex_, 0, lo, W, hi - lo + 1, &visionPx_[size_t(lo * W)], W);
}

void TR::updateHeightField(FakeDev& dev, const MapGrid& g) {
    using clock = std::chrono::steady_clock;
    const double now = std::chrono::duration<double>(clock::now().time_since_epoch()).count();
    if (heightField_.tex.valid() && now - heightBuiltAt_ < 0.3) return;   // sculpting: at most ~3 rebuilds per second
    // Only mark the traced surface clean after the replacement GPU image
    // has been allocated and published successfully.
    // two samples per cell, at most 1024 per side (2048-cell maps: one sample per two cells - the
    // long shadows this map serves are a coarse feature anyway); 16-bit heights in R (high) and G (low)
    const int tw = std::max(2, std::min(1024, g.w * 2)), th = std::max(2, std::min(1024, g.h * 2));
    std::vector<float> h(size_t(tw) * size_t(th));
    float mn = 1e9f, mx = -1e9f;
    for (int j = 0; j < th; ++j) {
        const float z = (float(j) + 0.5f) * float(g.h) / float(th);
        for (int i = 0; i < tw; ++i) {
            const float x = (float(i) + 0.5f) * float(g.w) / float(tw);
            const float v = surfaceAt(g, x, z);
            h[size_t(j) * size_t(tw) + size_t(i)] = v;
            mn = std::min(mn, v); mx = std::max(mx, v);
        }
    }
    const float range = std::max(mx - mn, 1e-3f);
    std::vector<uint8_t> px(h.size() * 4);
    for (size_t n = 0; n < h.size(); ++n) {
        const int q = std::clamp(int((h[n] - mn) / range * 65535.0f + 0.5f), 0, 65535);
        px[n * 4 + 0] = uint8_t(q >> 8); px[n * 4 + 1] = uint8_t(q & 255); px[n * 4 + 2] = 0; px[n * 4 + 3] = 255;
    }
    // A queued multi-camera trace may still sample the previous image.
    // Never mutate or destroy it in place while its frame can be in flight.
    gfx::TextureDesc td;
    td.width=tw; td.height=th; td.filter=gfx::Filter::Linear;
    td.data=px.data(); td.label="terrain height field";
    const gfx::TextureHandle newHeight=createTerrainTexture(dev,td);
    if (!newHeight.valid())
        throw std::runtime_error("TerrainRenderer: trace height texture upload failed");
    retiredMeshes_.retireTexture(dev,heightField_.tex);
    heightField_.tex=newHeight;
    heightW_=tw; heightH_=th;
    heightBuiltAt_=now;
    heightDirty_=false;
    heightField_.originX = 0; heightField_.originZ = 0;
    heightField_.extentX = float(g.w); heightField_.extentZ = float(g.h);
    heightField_.heightMin = mn; heightField_.heightRange = mx - mn > 1e-3f ? mx - mn : 0.0f;   // flat map: nothing to shadow
}

void TR::water(const LegacyWaterLayout& layout,const MapGrid& g){const int W=g.w;(void)W;auto isWater=[&](int x,int y){return (g.flags[size_t(g.index(x,y))]&kCellWater)!=0;};(void)isWater;
    MeshBuilder wb;
    wb.color(rgba(255, 255, 255));
    for (const auto& body : layout.bodies) {
            const auto& cells = body.cells;
            const float y = body.level;
            // rows of cells merged into runs
            for (size_t i = 0; i < cells.size();) {
                size_t j = i + 1;
                while (j < cells.size() && cells[j] == cells[j - 1] + 1 && cells[j] / W == cells[i] / W) ++j;
                float x0f = float(cells[i] % W), x1f = float(cells[j - 1] % W + 1), z0 = float(cells[i] / W), z1 = z0 + 1;
                // shoreline depth tint v1
                auto vertex = [&](float x, float z) {
                    float distance = 3.0f;
                    for (int dz = -3; dz <= 2; ++dz) for (int dx = -3; dx <= 2; ++dx) {
                        int nx = int(x) + dx, nz = int(z) + dz;
                        if (!g.inside(nx,nz) || isWater(nx,nz)) continue;
                        float vx = float(nx)+.5f-x, vz = float(nz)+.5f-z;
                        distance = std::min(distance,std::sqrt(vx*vx+vz*vz));
                    }
                    float depth = std::clamp((distance-.7f)/2.3f,0.f,1.f);
                    return wb.addVertex({x,y,z},{0,1,0},rgba(
                        uint8_t(255-85*depth),uint8_t(255-40*depth),uint8_t(255-24*depth),255));
                };
                for (float x=x0f; x<x1f; x+=1.f) {
                    auto a=vertex(x,z0), b=vertex(x,z1), c=vertex(x+1,z1), d=vertex(x+1,z0);
                    wb.addTriangle(a,b,c); wb.addTriangle(a,c,d);
                }
                i = j;
            }
    }
 put(wb.vertices().data(),wb.vertices().size()*sizeof(MeshVertex));put(wb.indices().data(),wb.indices().size()*4);}
LegacyWaterLayout mapWaterLayout(const MapGrid& g, const TerrainLook& look,
                                 bool heightfield, bool detailSurface,
                                 const std::function<float(float,float)>& groundAt,
                                 const std::function<float(int,int)>& cornerAt) {
    LegacyWaterLayout out;
    const int W = g.w, H = g.h;
    out.width = W; out.height = H; out.apron = float(kApron);
    out.sheet = look.water==TerrainLook::Water::Sheet ||
        (look.water==TerrainLook::Water::Auto && !heightfield);
    out.sheetY = look.waterOffset;
    for (auto f : g.flags) if ((f & kCellWater) && !(f & kCellGround)) { out.any = true; break; }
    if (out.sheet) return out;
    std::vector<int> body(size_t(W * H), -1);
    std::vector<int> stack;
    int bodies = 0;
    auto isWater = [&](int x, int y) { return (g.flags[size_t(g.index(x, y))] & kCellWater) != 0; };
    for (int y0 = 0; y0 < H; ++y0)
        for (int x0 = 0; x0 < W; ++x0) {
            if (!isWater(x0, y0) || body[size_t(g.index(x0, y0))] >= 0) continue;
            const int id = bodies++;
            std::vector<int> cells;
            bool deep = false;
            float rim = 1e9f, top = -1e9f;
            stack.assign(1, g.index(x0, y0));
            body[size_t(g.index(x0, y0))] = id;
            while (!stack.empty()) {
                int i = stack.back(); stack.pop_back();
                cells.push_back(i);
                int x = i % W, y = i / W;
                if (!(g.flags[size_t(i)] & kCellGround)) deep = true;
                for (auto [dx, dy] : {std::pair{1, 0}, std::pair{-1, 0}, std::pair{0, 1}, std::pair{0, -1}}) {
                    int nx = x + dx, ny = y + dy;
                    if (!g.inside(nx, ny)) continue;
                    size_t ni = size_t(g.index(nx, ny));
                    if (isWater(nx, ny)) { if (body[ni] < 0) { body[ni] = id; stack.push_back(int(ni)); } continue; }
                    // shore: the ground of the land cell next to the water (its centre; corners dip into the lake)
                    rim = std::min(rim, groundAt(float(nx) + 0.5f, float(ny) + 0.5f));
                }
                for (int cy = 0; cy <= 1; ++cy) for (int cx = 0; cx <= 1; ++cx) top = std::max(top, cornerAt(x + cx, y + cy));
            }
            if (!deep && look.water == TerrainLook::Water::Auto && !heightfield) continue; // shallows alone: no surface
            LegacyWaterLayout::Body b;
            b.level = (rim < 1e8f ? rim : top) + look.waterOffset;
            b.water = cells;
            // detail surface: the water reaches one cell under the shore, the smooth bank cuts its outline
            if (detailSurface) {
                std::vector<int> grown = cells;
                std::vector<uint8_t> in(size_t(W * H), 0);
                for (int c : cells) in[size_t(c)] = 1;
                for (int c : cells)
                    for (auto [dx, dy] : {std::pair{1, 0}, std::pair{-1, 0}, std::pair{0, 1}, std::pair{0, -1}, std::pair{1, 1}, std::pair{-1, -1}, std::pair{1, -1}, std::pair{-1, 1}}) {
                        const int nx = c % W + dx, ny = c / W + dy;
                        if (!g.inside(nx, ny) || in[size_t(ny * W + nx)]) continue;
                        in[size_t(ny * W + nx)] = 1; grown.push_back(ny * W + nx);
                    }
                cells.swap(grown);
            }
            // terrain.water.floodMax: the surface also spans the low banks a NEREID map water rise can
            // reach, so a flood surge covers them instead of ending at the dry-level outline. At the
            // normal level that ground stays above the surface and hides it.
            if (look.waterLevelMax > 0) {
                std::vector<uint8_t> in(size_t(W * H), 0);
                for (int c : cells) in[size_t(c)] = 1;
                std::vector<int> open = cells;
                while (!open.empty()) {
                    const int c = open.back(); open.pop_back();
                    for (auto [dx, dy] : {std::pair{1, 0}, std::pair{-1, 0}, std::pair{0, 1}, std::pair{0, -1}}) {
                        const int nx = c % W + dx, ny = c / W + dy;
                        if (!g.inside(nx, ny) || in[size_t(ny * W + nx)]) continue;
                        const float peak = b.level + look.waterLevelMax;
                        const bool wetCentre = groundAt(float(nx) + 0.5f, float(ny) + 0.5f) < peak;
                        if (!wetCentre) {
                            // Extend the last quad to the slope when a shared edge dips
                            // below peak water. A dry centre still stops the flood here.
                            if (!heightfield && !detailSurface) continue;
                            const int ex = std::max(c % W, nx), ey = std::max(c / W, ny);
                            const auto edgeHeight = [&](int x, int y) {
                                return detailSurface ? groundAt(float(x), float(y)) : cornerAt(x, y);
                            };
                            if (edgeHeight(ex, ey) >= peak &&
                                edgeHeight(ex + (dy != 0), ey + (dx != 0)) >= peak) continue;
                        }
                        in[size_t(ny * W + nx)] = 1;
                        cells.push_back(ny * W + nx);
                        if (wetCentre) open.push_back(ny * W + nx);
                    }
                }
            }
            std::sort(cells.begin(), cells.end());
            b.cells = std::move(cells);
            out.bodies.push_back(std::move(b));
        }
    return out;
}

namespace {
struct CoverSources { const FieldSceneLayer* snow = nullptr; const FieldSceneLayer* ice = nullptr; };
CoverSources coverSources(const TerrainLook::Cover& C, const std::vector<GridFieldDef>& defs,
                          const std::vector<FieldSceneLayer>& fields) {
    CoverSources out;
    for (const auto& L : fields) {
        if (L.field < 0 || size_t(L.field) >= defs.size() || !L.v || L.w <= 0 || L.h <= 0) continue;
        const std::string& id = defs[size_t(L.field)].id;
        if (!C.field.empty() && id == C.field) out.snow = &L;
        if (!C.iceField.empty() && id == C.iceField) out.ice = &L;
    }
    return out;
}
} // namespace

float SeasonSurface::mean(const std::vector<float>& v) const {
    if (empty() || v.size() != snowpack.size()) return 0.0f;
    double sum = 0;
    for (float x : v) sum += std::isfinite(x) ? double(x) : 0.0;
    return float(sum / double(v.size()));
}

float SeasonSurface::at(const std::vector<float>& v, float x, float z) const {
    if (empty() || v.size() != snowpack.size() || !(cellSize > 0)) return 0.0f;
    // cell centres sit at x0 + (i + 0.5) x cellSize
    const float u = std::clamp((x - x0) / cellSize - 0.5f, 0.0f, float(width - 1));
    const float w = std::clamp((z - z0) / cellSize - 0.5f, 0.0f, float(height - 1));
    const int i0 = int(u), j0 = int(w), i1 = std::min(i0 + 1, width - 1), j1 = std::min(j0 + 1, height - 1);
    const float fu = u - float(i0), fw = w - float(j0);
    const auto c = [&](int i, int j) { const float f = v[size_t(j) * size_t(width) + size_t(i)]; return std::isfinite(f) ? f : 0.0f; };
    return (c(i0, j0) * (1 - fu) + c(i1, j0) * fu) * (1 - fw) + (c(i0, j1) * (1 - fu) + c(i1, j1) * fu) * fw;
}

namespace {
// threshold byte of the PHYSIS mode: t' = threshold - (level - mean) over 2 x range, 1..127; 0 = never covered
inline int physisThresholdByte(float amount, float range, float deviation) {
    if (amount <= 0.0f) return 0;
    const float t = std::clamp(amount * range - deviation, 0.0f, 2.0f * range);
    return 1 + int(t / (2.0f * range) * 126.0f + 0.5f);
}
} // namespace

std::vector<uint8_t> composeSeasonCover(const TerrainLook::Cover& C, const MapGrid& g,
                                        const std::vector<GridFieldDef>& defs,
                                        const std::vector<FieldSceneLayer>& fields,
                                        const SeasonSurface& surface) {
    const size_t count = size_t(std::max(g.w, 0)) * size_t(std::max(g.h, 0));
    if (!C.on() || !count || g.flags.size() < count) return {};
    const CoverSources src = coverSources(C, defs, fields);
    std::vector<uint8_t> out(count, 0);
    // amount 0..1 of a field cell: raw / max (bounded fields), else raw / 1 (fixed) or / 100 (int)
    const auto amount = [&](const FieldSceneLayer* L, int x, int y) -> float {
        if (!L) return 0.0f;
        const GridFieldDef& d = defs[size_t(L->field)];
        const int res = std::max(1, L->res);
        const int fx = std::min(x / res, L->w - 1), fy = std::min(y / res, L->h - 1);
        const double raw = double(L->v[size_t(fy) * size_t(L->w) + size_t(fx)]);
        const double hi = d.max != INT32_MAX && d.max > 0 ? double(d.max) : (d.fixed ? 65536.0 : 100.0);
        const float a = float(raw / hi);
        return std::isfinite(a) ? std::clamp(a, 0.0f, 1.0f) : 0.0f;
    };
    const float meanSnow = surface.meanSnow(), meanIce = surface.meanIce();
    for (int y = 0; y < g.h; ++y)
        for (int x = 0; x < g.w; ++x) {
            const size_t i = size_t(y) * size_t(g.w) + size_t(x);
            const bool water = (g.flags[i] & kCellWater) != 0;
            const float a = amount(water ? src.ice : src.snow, x, y);
            int b;
            if (water ? C.icePhysis : C.physis) {
                const float cx = float(x) + 0.5f, cz = float(y) + 0.5f;
                const float deviation = surface.empty() ? 0.0f
                    : water ? surface.iceAt(cx, cz) - meanIce : surface.snowAt(cx, cz) - meanSnow;
                b = physisThresholdByte(a, water ? C.iceRange : C.range, deviation);
            } else {
                b = int(a * 127.0f + 0.5f);   // amount mode
            }
            out[i] = uint8_t(b | (water ? 128 : 0));
        }
    return out;
}

uint32_t hashI(int x, int y, uint32_t s) {
    uint32_t h = uint32_t(x) * 374761393u + uint32_t(y) * 668265263u + s * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}
float vnoise(float x, float y, uint32_t s) {
    const int xi = int(std::floor(x)), yi = int(std::floor(y));
    float fx = x - float(xi), fy = y - float(yi);
    fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy);
    auto v = [&](int a, int b) { return float(hashI(a, b, s) & 0xffff) * (2.0f / 65535.0f) - 1.0f; };
    const float a = v(xi, yi) + (v(xi + 1, yi) - v(xi, yi)) * fx;
    const float b = v(xi, yi + 1) + (v(xi + 1, yi + 1) - v(xi, yi + 1)) * fx;
    return a + (b - a) * fy;
}
void TR::updateDetailTextures(FakeDev& dev, int i0, int j0, int i1, int j1) {
    const int SW = detail_.sw(), SH = detail_.sh(), W = detail_.w, H = detail_.h, k = detail_.k;
    const int TW = std::min(SW, maxTexSide()), TH = std::min(SH, maxTexSide());
    if (TW != nrmW_ || TH != nrmH_ ||
        !detailNrmTex_.valid() || !detailSplatTex_.valid()) {
        // Staged same-resolution updates inherit the last published CPU
        // pixel caches. Keep unchanged texels and compute only the dirty
        // rectangle. GPU images remain private until the transaction commits.
        const size_t pixelBytes=size_t(TW)*size_t(TH)*4;
        const bool preservePixels=(nrmW_==TW && nrmH_==TH &&
            nrmPx_.size()==pixelBytes && dsplatPx_.size()==pixelBytes);
        if (!preservePixels) {
            nrmPx_.assign(pixelBytes,128);
            dsplatPx_.assign(pixelBytes,0);
        }
        if(detailNrmTex_.valid())retiredMeshes_.retireTexture(dev,detailNrmTex_);
        if(detailSplatTex_.valid())retiredMeshes_.retireTexture(dev,detailSplatTex_);
        nrmW_=TW; nrmH_=TH;
        gfx::TextureDesc td;
        td.width=TW; td.height=TH; td.filter=gfx::Filter::Linear; td.mipmaps=true;
        td.data=nrmPx_.data(); td.label="terrain detail normals";
        detailNrmTex_=createTerrainTexture(dev,td);
        if (!detailNrmTex_.valid())
            throw std::runtime_error("TerrainRenderer: detail normal texture allocation failed");
        td.data=dsplatPx_.data(); td.label="terrain detail splat";
        detailSplatTex_=createTerrainTexture(dev,td);
        if (!detailSplatTex_.valid())
            throw std::runtime_error("TerrainRenderer: detail splat texture allocation failed");
        dsplatW_=TW; dsplatH_=TH;
        if (!preservePixels) {i0=0; j0=0; i1=SW; j1=SH;}
    }
    // texel t <-> sample t * (S - 1) / (T - 1)
    const float sx = float(SW - 1) / float(std::max(TW - 1, 1)), sz = float(SH - 1) / float(std::max(TH - 1, 1));
    const int t0 = std::max(0, int(std::floor(float(i0 - 2) / sx))), t1 = std::min(TW, int(std::ceil(float(i1 + 2) / sx)) + 1);
    const int u0 = std::max(0, int(std::floor(float(j0 - 2) / sz))), u1 = std::min(TH, int(std::ceil(float(j1 + 2) / sz)) + 1);
    if (t1 <= t0 || u1 <= u0) return;
    const float e = 1.0f / float(k);             // one sample in world units
    const int layers = std::max(1, int(look_.layers.size()));
    auto cellLayer = [&](int cx, int cy) {
        cx = std::clamp(cx, 0, W - 1); cy = std::clamp(cy, 0, H - 1);
        const size_t i = size_t(cy * W + cx);
        int l = i < materialLayer_.size() && materialLayer_[i] < 4 ? materialLayer_[i] : cellLayerOf_[i];
        return std::clamp(l, 0, layers - 1);
    };
    const bool fileSplat = fileSplat_.size() == size_t(SW) * size_t(SH) * 4;
    for (int v = u0; v < u1; ++v)
        for (int t = t0; t < t1; ++t) {
            const float x = float(t) * sx * e, z = float(v) * sz * e;
            // nearest sample (texel ~ sample): central differences on the grid
            const int si = int(float(t) * sx + 0.5f), sj = int(float(v) * sz + 0.5f);
            const float hc = detail_.at(si, sj);
            const float hx0 = detail_.at(si - 1, sj), hx1 = detail_.at(si + 1, sj), hz0 = detail_.at(si, sj - 1), hz1 = detail_.at(si, sj + 1);
            float3 n = normalize({hx0 - hx1, 2.0f * e, hz0 - hz1});
            // cavity: how far the point lies below its neighbours at two radii (0.5 = flat)
            const float ring = (detail_.at(si - 3, sj) + detail_.at(si + 3, sj) + detail_.at(si, sj - 3) + detail_.at(si, sj + 3)) * 0.25f;
            const float cav = std::clamp(0.5f + ((hx0 + hx1 + hz0 + hz1) * 0.25f - hc) * 3.0f + (ring - hc) * 0.8f, 0.0f, 1.0f);
            const float macro = 0.5f + 0.5f * (vnoise(x * 0.07f, z * 0.07f, 91) * 0.6f + vnoise(x * 0.23f, z * 0.23f, 93) * 0.4f);
            uint8_t* px = &nrmPx_[(size_t(v) * size_t(TW) + size_t(t)) * 4];
            px[0] = uint8_t(std::clamp(n.x * 127.5f + 127.5f, 0.0f, 255.0f));
            px[1] = uint8_t(std::clamp(n.z * 127.5f + 127.5f, 0.0f, 255.0f));
            px[2] = uint8_t(cav * 255.0f + 0.5f);
            px[3] = uint8_t(std::clamp(macro, 0.0f, 1.0f) * 255.0f + 0.5f);
            uint8_t* sp = &dsplatPx_[(size_t(v) * size_t(TW) + size_t(t)) * 4];
            if (fileSplat) {
                const int si = std::min(int(float(t) * sx + 0.5f), SW - 1), sj = std::min(int(float(v) * sz + 0.5f), SH - 1);
                std::memcpy(sp, &fileSplat_[(size_t(sj) * size_t(SW) + size_t(si)) * 4], 4);
                continue;
            }
            // cell layers mixed bilinearly between cell centres at a warped position: soft, organic borders
            const float wx = x - 0.5f + 0.35f * vnoise(x * 1.3f, z * 1.3f, 31), wz = z - 0.5f + 0.35f * vnoise(x * 1.3f, z * 1.3f, 37);
            const int cx = int(std::floor(wx)), cz = int(std::floor(wz));
            const float fx = std::clamp(wx - float(cx), 0.0f, 1.0f), fz = std::clamp(wz - float(cz), 0.0f, 1.0f);
            float wl[4] = {0, 0, 0, 0};
            wl[cellLayer(cx, cz)] += (1 - fx) * (1 - fz); wl[cellLayer(cx + 1, cz)] += fx * (1 - fz);
            wl[cellLayer(cx, cz + 1)] += (1 - fx) * fz; wl[cellLayer(cx + 1, cz + 1)] += fx * fz;
            for (int l = 0; l < 4; ++l) {
                const float s = std::clamp((wl[l] - 0.5f) * 2.2f + 0.5f, 0.0f, 1.0f);  // sharpen the blend band
                sp[l] = uint8_t(s * 255.0f + 0.5f);
            }
            if (sp[0] + sp[1] + sp[2] + sp[3] == 0) sp[cellLayer(int(x), int(z))] = 255;
        }
    dev.updateTexture(detailNrmTex_, 0, u0, TW, u1 - u0, &nrmPx_[size_t(u0) * size_t(TW) * 4], TW * 4);
    dev.updateTexture(detailSplatTex_, 0, u0, TW, u1 - u0, &dsplatPx_[size_t(u0) * size_t(TW) * 4], TW * 4);
}

void TR::buildDetailLod(FakeDev& dev,const MapGrid& g,
                                    Chunk& c,int L,size_t* stagedBytes) {
    const int k = detail_.k, s = 1 << L, W = g.w, H = g.h;
    const int si0 = c.x0 * k, sj0 = c.y0 * k, si1 = c.x1 * k, sj1 = c.y1 * k;
    std::vector<int> is, js;
    for (int i = si0; i < si1; i += s) is.push_back(i);
    is.push_back(si1);
    for (int j = sj0; j < sj1; j += s) js.push_back(j);
    js.push_back(sj1);
    const int nx = int(is.size()), ny = int(js.size());
    const float inv = 1.0f / float(k);
    auto morphAt = [&](int i, int j) {
        if (L + 1 >= lodLevels_) return detail_.at(i, j);
        const int S = 2 * s;
        const int i0 = (i / S) * S, j0 = (j / S) * S;
        if (i0 == i && j0 == j) return detail_.at(i, j);
        const int i1 = std::min(i0 + S, detail_.sw() - 1), j1 = std::min(j0 + S, detail_.sh() - 1);
        const float fx = i1 > i0 ? float(i - i0) / float(i1 - i0) : 0.0f, fz = j1 > j0 ? float(j - j0) / float(j1 - j0) : 0.0f;
        return terrain::quadSurface(detail_.at(i0, j0), detail_.at(i1, j0), detail_.at(i0, j1), detail_.at(i1, j1), fx, fz);
    };
    auto colorAt = [&](float x, float z) {
        const float fx = x - 0.5f, fz = z - 0.5f;
        const int cx = int(std::floor(fx)), cz = int(std::floor(fz));
        const float u = fx - float(cx), v = fz - float(cz);
        auto cc = [&](int a, int b) { return cellCol_[size_t(std::clamp(b, 0, H - 1) * W + std::clamp(a, 0, W - 1))]; };
        float3 col = (cc(cx, cz) * (1 - u) + cc(cx + 1, cz) * u) * (1 - v) + (cc(cx, cz + 1) * (1 - u) + cc(cx + 1, cz + 1) * u) * v;
        return (rgbaf({col.x, col.y, col.z, 1}) & 0x00ffffffu) | (15u << 24);   // all 4 cells around: dynamic tint
    };
    std::vector<TV> v;
    std::vector<uint32_t> idx;
    v.reserve(size_t(nx * ny) + size_t(nx + ny) * 8);
    for (int b = 0; b < ny; ++b)
        for (int a = 0; a < nx; ++a) {
            const int i = is[size_t(a)], j = js[size_t(b)];
            const float x = float(i) * inv, z = float(j) * inv, h = detail_.at(i, j);
            float3 n = normalize({detail_.at(i - 1, j) - detail_.at(i + 1, j), 2.0f * inv, detail_.at(i, j - 1) - detail_.at(i, j + 1)});
            v.push_back({{x, h, z}, n, colorAt(x, z), {morphAt(i, j), 0}});
        }
    auto vi = [&](int a, int b) { return uint32_t(b * nx + a); };
    for (int b = 0; b + 1 < ny; ++b)
        for (int a = 0; a + 1 < nx; ++a) {
            uint32_t p0 = vi(a, b), p1 = vi(a + 1, b), p2 = vi(a, b + 1), p3 = vi(a + 1, b + 1);
            idx.insert(idx.end(), {p0, p3, p1, p0, p2, p3});
        }
    // skirts against cracks between levels, and walls down to the apron at the map border
    const float depth = 0.15f + 0.2f * float(s) * inv * 4.0f;
    auto skirt = [&](uint32_t ia, uint32_t ib, float3 out, float bottom, bool wall) {
        TV a = v[ia], b2 = v[ib];
        TV a2 = a, b3 = b2;
        if (wall) {
            a2.pos.y = b3.pos.y = a2.morph[0] = b3.morph[0] = bottom;
            const uint32_t wc = rgbaf({0.42f, 0.38f, 0.33f, 1});
            a.rgba = b2.rgba = a2.rgba = b3.rgba = wc;
            a.nrm = b2.nrm = a2.nrm = b3.nrm = out;
            if (a.pos.y <= bottom + 1e-3f && b2.pos.y <= bottom + 1e-3f) return;
        } else { a2.pos.y -= depth; b3.pos.y -= depth; a2.morph[0] -= depth; b3.morph[0] -= depth; }
        const uint32_t base = uint32_t(v.size());
        v.push_back(a); v.push_back(b2); v.push_back(a2); v.push_back(b3);
        const float3 e = b2.pos - a.pos;
        if (dot(cross(e, float3{0, -1, 0}), out) >= 0) idx.insert(idx.end(), {base, base + 2, base + 1, base + 1, base + 2, base + 3});
        else idx.insert(idx.end(), {base, base + 1, base + 2, base + 1, base + 3, base + 2});
    };
    for (int a = 0; a + 1 < nx; ++a) {
        skirt(vi(a, 0), vi(a + 1, 0), {0, 0, -1}, kApronY, c.y0 == 0);
        skirt(vi(a, ny - 1), vi(a + 1, ny - 1), {0, 0, 1}, kApronY, c.y1 == H);
    }
    for (int b = 0; b + 1 < ny; ++b) {
        skirt(vi(0, b), vi(0, b + 1), {-1, 0, 0}, kApronY, c.x0 == 0);
        skirt(vi(nx - 1, b), vi(nx - 1, b + 1), {1, 0, 0}, kApronY, c.x1 == W);
    }
    Lod& l = c.lods[size_t(L)];
    upload(dev, v, idx, l);
    l.vertexCount = uint32_t(v.size());
    const size_t footprint=size_t(l.indexCount)*sizeof(uint32_t)+
                           size_t(l.vertexCount)*sizeof(TV);
    if(stagedBytes)*stagedBytes+=footprint;
    else geoBytes_+=footprint;
}

void TR::setDetail(const terrain::DetailSurface* d, const std::vector<uint8_t>* splat) {
    ++publicationRevision_;
    const bool has = d && d->valid();
    std::vector<uint8_t> sp = splat ? *splat : std::vector<uint8_t>{};
    // same size as the drawn surface: only the changed samples are rebuilt (editor sculpting)
    if (has && hasFileDetail_ && !fileDetailChanged_ && d->w == fileDetail_.w && d->h == fileDetail_.h && d->k == fileDetail_.k && sp.size() == fileSplat_.size()) {
        const int SW = d->sw(), SH = d->sh();
        int i0 = SW, j0 = SH, i1 = -1, j1 = -1;
        for (int j = 0; j < SH; ++j)
            for (int i = 0; i < SW; ++i) {
                const size_t n = size_t(j) * size_t(SW) + size_t(i);
                if (d->hgt[n] == fileDetail_.hgt[n] && (sp.empty() || std::memcmp(&sp[n * 4], &fileSplat_[n * 4], 4) == 0)) continue;
                i0 = std::min(i0, i); j0 = std::min(j0, j); i1 = std::max(i1, i); j1 = std::max(j1, j);
            }
        if (i1 >= 0) {
            fileDetail_.hgt = d->hgt; fileSplat_ = std::move(sp);
            dirtyI0_ = std::min(dirtyI0_, i0); dirtyJ0_ = std::min(dirtyJ0_, j0); dirtyI1_ = std::max(dirtyI1_, i1 + 1); dirtyJ1_ = std::max(dirtyJ1_, j1 + 1);
        }
        return;
    }
    if (!has && !hasFileDetail_) return;
    hasFileDetail_ = has;
    if (has) fileDetail_ = *d; else fileDetail_ = {};
    fileSplat_ = std::move(sp);
    fileDetailChanged_ = true;
}

float TR::surfaceAt(const MapGrid& g,float x,float z) const {
    if(detailOn_ && detail_.valid())
        return detail_.sample(x,z);
    // MapGrid may have been edited in place before buildTerrainAtomic().
    // Query the LAST SUCCESSFULLY PUBLISHED height geometry, not mutable
    // input. This also keeps road/shore and camera heights coherent when
    // a pending GPU map candidate fails and is discarded.
    if(publishedSurfaceGrid_)
        return terrain::heightAt(*publishedSurfaceGrid_,lh_,x,z);
    return terrain::heightAt(g,lh_,x,z);
}

uint64_t TR::detailHash(const Chunk& c) const {
    uint64_t h = 1469598103934665603ull;
    const int k = detail_.k;
    for (int j = c.y0 * k; j <= c.y1 * k; ++j)
        for (int i = c.x0 * k; i <= c.x1 * k; ++i) {
            uint32_t b; float v = detail_.at(i, j); std::memcpy(&b, &v, 4);
            h = (h ^ b) * 1099511628211ull;
        }
    return h;
}

