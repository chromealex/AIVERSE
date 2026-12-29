uint32_t hashCell(int f, int x, int y) { uint32_t h = uint32_t(x) * 73856093u ^ uint32_t(y) * 19349663u ^ uint32_t(f) * 83492791u; h ^= h >> 13; h *= 0x5bd1e995u; return h ^ (h >> 15); }
void PR::computeBounds(Body& b, Chunk& c) {
    const PlanetSurface& s = *b.surf;
    {
        const int x1 = std::min(c.x0 + c.size, s.gridSize()), y1 = std::min(c.y0 + c.size, s.gridSize());
        float3 sum{};
        float minR = 1e9f, maxR = -1e9f;
        const int step = std::max(1, (x1 - c.x0) / 8);
        for (int j = c.y0; j <= y1; j += step)
            for (int i = c.x0; i <= x1; i += step) {
                sum += s.gridDir(c.face, i, j);
            }
        // radial range over every corner (heights decide horizon culling)
        for (int j = c.y0; j <= y1; ++j)
            for (int i = c.x0; i <= x1; ++i) { float h = s.gridHeight(c.face, i, j); minR = std::min(minR, h); maxR = std::max(maxR, h); }
        c.dir = normalize(sum);
        float cosA = 1;
        for (int j : {c.y0, y1}) for (int i : {c.x0, x1}) cosA = std::min(cosA, dot(c.dir, s.gridDir(c.face, i, j)));
        for (int j = c.y0; j <= y1; j += step) for (int i = c.x0; i <= x1; i += step) cosA = std::min(cosA, dot(c.dir, s.gridDir(c.face, i, j)));
        c.cosAngle = cosA;
        c.minR = s.radius() + minR - 1.0f;   // skirts
        c.maxR = s.radius() + maxR;
        c.center = c.dir * (0.5f * (c.minR + c.maxR));
        const float sinA = std::sqrt(std::max(0.0f, 1 - cosA * cosA));
        c.boundR = std::max(c.maxR * sinA, 0.0f) + (c.maxR - c.minR * cosA) + 0.5f;
    }
}

float3 PR::cornerColor(const PlanetBody& pb, const PlanetSurface& s, int face, int i, int j, uint32_t& splat) const {
    const int N = s.faceSize();
    float3 sum{};
    float cnt = 0;
    float w[4] = {0, 0, 0, 0};
    for (int k = 0; k < 4; ++k) {
        const int x = i - 1 + (k & 1), y = j - 1 + (k >> 1);
        if (x < 0 || y < 0 || x >= N || y >= N) continue;
        const int kind = terrainCellKind(s.cellFlags(face, x, y));
        const float n = float(hashCell(face, x, y) & 255) / 255.0f;
        float3 c;
        if (look_.hasColor[kind]) c = look_.color[kind] * (0.96f + n * 0.08f);
        else switch (kind) {
            case kKindLakebed: c = {0.32f, 0.40f, 0.30f}; break;
            case kKindBlocked: c = {0.47f + n * 0.05f, 0.45f + n * 0.05f, 0.42f}; break;
            case kKindRock: c = {0.56f + n * 0.04f, 0.50f + n * 0.04f, 0.44f}; break;
            case kKindRamp: c = {0.55f + n * 0.03f, 0.50f, 0.36f}; break;
            case kKindShallows: c = {0.42f, 0.55f, 0.50f}; break;
            case kKindSand: c = {0.60f + n * 0.04f, 0.52f, 0.38f}; break;
            default: c = {0.33f + n * 0.05f, 0.52f + n * 0.06f, 0.24f + n * 0.03f}; break;
        }
        if (pb.kind == PlanetBody::Kind::Moon && !look_.hasColor[kind]) { float g = (c.x + c.y + c.z) / 3.0f; c = float3{g, g, g} * 1.05f; }
        sum += c; cnt += 1;
        w[std::clamp(look_.cellLayer[kind], 0, 3)] += 1;
    }
    if (cnt == 0) { // a cube corner seen from a face with no cell at (i, j): use the neighbour cell
        const int x = std::clamp(i, 0, N - 1), y = std::clamp(j, 0, N - 1);
        uint32_t sp;
        (void)sp;
        const int kind = terrainCellKind(s.cellFlags(face, x, y));
        sum = {0.4f, 0.48f, 0.3f}; cnt = 1; w[std::clamp(look_.cellLayer[kind], 0, 3)] = 1;
    }
    auto q = [&](float v) { return uint32_t(std::clamp(v / cnt, 0.0f, 1.0f) * 255.0f + 0.5f); };
    splat = q(w[0]) | (q(w[1]) << 8) | (q(w[2]) << 16) | (q(w[3]) << 24);
    return sum * (1.0f / cnt);
}

float3 PR::sampleColor(const PlanetBody& pb, const PlanetSurface& s, int face, int i, int j, uint32_t& splat) const {
    const int K = s.detailScale(), N = s.faceSize();
    const int X = std::min(i / K, N - 1), Y = std::min(j / K, N - 1);
    const float fx = float(i - X * K) / float(K), fy = float(j - Y * K) / float(K);
    float3 col{};
    float w4[4] = {0, 0, 0, 0};
    for (int q = 0; q < 4; ++q) {
        const float w = ((q & 1) ? fx : 1 - fx) * ((q >> 1) ? fy : 1 - fy);
        if (w <= 0) continue;
        uint32_t sp = 0;
        col += cornerColor(pb, s, face, X + (q & 1), Y + (q >> 1), sp) * w;
        for (int l = 0; l < 4; ++l) w4[l] += float((sp >> (8 * l)) & 255u) * w;
    }
    splat = 0;
    for (int l = 0; l < 4; ++l) splat |= uint32_t(std::clamp(w4[l] + 0.5f, 0.0f, 255.0f)) << (8 * l);
    return col;
}

void PR::buildChunk(FakeDev& dev, const PlanetBody& pb, Body& b, Chunk& c) {
    const PlanetSurface& s = *b.surf;
    const int N = s.faceSize(), G = s.gridSize(), K = std::max(1, s.detailScale());
    const int step = std::max(1, c.size / kGrid);
    const int x1 = std::min(c.x0 + c.size, G), y1 = std::min(c.y0 + c.size, G);
    std::vector<int> xs, ys;
    for (int x = c.x0; x < x1; x += step) xs.push_back(x);
    xs.push_back(x1);
    for (int y = c.y0; y < y1; y += step) ys.push_back(y);
    ys.push_back(y1);
    const int nx = int(xs.size()), ny = int(ys.size());
    const float3 origin = c.center;   // chunk-relative positions keep float precision on big bodies
    // fog-of-war atlas: faces in a 3 x 2 grid of N x N cells
    auto atlasUV = [&](int face, float a, float bb) { return std::array<float, 2>{(float(face % 3) * N + a) / float(3 * N), (float(face / 3) * N + bb) / float(2 * N)}; };
    auto morphPos = [&](int X, int Y) {
        // position on the next coarser grid (2 * step): odd vertices slide onto the coarse triangle
        const int S = 2 * step;
        const int X0 = c.x0 + ((X - c.x0) / S) * S, Y0 = c.y0 + ((Y - c.y0) / S) * S;
        if (X0 == X && Y0 == Y) return s.gridPos(c.face, X, Y);
        const int X1 = std::min(X0 + S, x1), Y1 = std::min(Y0 + S, y1);
        const float fx = X1 > X0 ? float(X - X0) / float(X1 - X0) : 0.0f, fz = Y1 > Y0 ? float(Y - Y0) / float(Y1 - Y0) : 0.0f;
        const float3 p00 = s.gridPos(c.face, X0, Y0), p10 = s.gridPos(c.face, X1, Y0), p01 = s.gridPos(c.face, X0, Y1), p11 = s.gridPos(c.face, X1, Y1);
        if (fx >= fz) return p00 + (p10 - p00) * fx + (p11 - p10) * fz;
        return p00 + (p11 - p01) * fx + (p01 - p00) * fz;
    };
    std::vector<PV> v;
    std::vector<uint32_t> idx;
    v.reserve(size_t(nx * ny) + size_t(nx + ny) * 8);
    bool sea = false;
    for (int j = 0; j < ny; ++j)
        for (int i = 0; i < nx; ++i) {
            const int X = xs[size_t(i)], Y = ys[size_t(j)];
            uint32_t splat = 0;
            const float3 col = s.detailScale() ? sampleColor(pb, s, c.face, X, Y, splat) : cornerColor(pb, s, c.face, X, Y, splat);
            const float3 p = s.gridPos(c.face, X, Y);
            if (s.gridHeight(c.face, X, Y) < pb.seaLevel + 0.2f) sea = true;
            const auto uv = s.detailScale() ? atlasUV(c.face, float(X) / float(K), float(Y) / float(K)) : atlasUV(c.face, float(X), float(Y));
            PV pv;
            pv.pos = p - origin;
            pv.nrm = s.gridNormal(c.face, X, Y);
            pv.duv[0] = (float((c.face % 3) * (G + 1) + X) + 0.5f) / float(3 * (G + 1));
            pv.duv[1] = (float((c.face / 3) * (G + 1) + Y) + 0.5f) / float(2 * (G + 1));
            pv.rgba = rgbaf({col.x, col.y, col.z, 1});
            pv.morph = (step < c.size ? morphPos(X, Y) : p) - origin;
            pv.uv[0] = uv[0]; pv.uv[1] = uv[1];
            pv.splat = splat;
            v.push_back(pv);
        }
    auto vi = [&](int i, int j) { return uint32_t(j * nx + i); };
    // The same grid diagonal as the planar heightfield. The per-face
    // outward-facing correction immediately below remains unchanged.
    ::nemi::view::appendQuadGridIndices(idx,nx,ny);
    // fix winding once from the first triangle against the outward direction
    if (idx.size() >= 3) {
        const float3 p0 = v[idx[0]].pos, p1 = v[idx[1]].pos, p2 = v[idx[2]].pos;
        if (::nemi::view::orientTriangleTo(p0,p1,p2,c.dir).flip)
            for(size_t k=0;k+2<idx.size();k+=3)
                std::swap(idx[k+1],idx[k+2]);
    }
    // skirts: every chunk edge drops a strip towards the centre (cracks between LODs and across seams)
    const float depth = 0.4f + 0.35f * float(step) / float(K);   // step in cells
    auto skirt = [&](uint32_t ia, uint32_t ib) {
        PV a = v[ia], bb = v[ib];
        PV a2 = a, b2 = bb;
        const float3 da = normalize(a.pos + origin), db = normalize(bb.pos + origin);
        a2.pos = a.pos - da * depth; b2.pos = bb.pos - db * depth;
        a2.morph = a.morph - da * depth; b2.morph = bb.morph - db * depth;
        const uint32_t base = uint32_t(v.size());
        v.push_back(a); v.push_back(bb); v.push_back(a2); v.push_back(b2);
        // face away from the chunk centre (seen from outside the chunk's edge)
        const float3 mid = (a.pos + bb.pos) * 0.5f;
        const float3 out = mid - (c.dir * dot(mid, c.dir));
        const float3 n = cross(bb.pos - a.pos, a2.pos - a.pos);
        if (dot(n, out) >= 0) idx.insert(idx.end(), {base, base + 1, base + 2, base + 1, base + 3, base + 2});
        else idx.insert(idx.end(), {base, base + 2, base + 1, base + 1, base + 2, base + 3});
    };
    for (int i = 0; i + 1 < nx; ++i) { skirt(vi(i, 0), vi(i + 1, 0)); skirt(vi(i, ny - 1), vi(i + 1, ny - 1)); }
    for (int j = 0; j + 1 < ny; ++j) { skirt(vi(0, j), vi(0, j + 1)); skirt(vi(nx - 1, j), vi(nx - 1, j + 1)); }
    c.hasSea = sea && pb.seaLevel > -1e8f;
    dev.destroyBuffer(c.vb); dev.destroyBuffer(c.ib);
    gfx::BufferDesc vb; vb.type = gfx::BufferType::Vertex; vb.size = v.size() * sizeof(PV); vb.data = v.data(); vb.label = "planet";
    c.vb = dev.createBuffer(vb);
    gfx::BufferDesc ib; ib.type = gfx::BufferType::Index; ib.size = idx.size() * sizeof(uint32_t); ib.data = idx.data(); ib.label = "planet";
    c.ib = dev.createBuffer(ib);
    c.indexCount = uint32_t(idx.size());
    c.built = true;
    ++stats_.built;
}

void PR::fillAtlas(Body& b, int face, int i0, int j0, int i1, int j1) {
    const PlanetSurface& s = *b.surf;
    const int G = s.gridSize();
    if (b.detailPx.empty()) return;
    i0 = std::max(i0, 0); j0 = std::max(j0, 0); i1 = std::min(i1, G); j1 = std::min(j1, G);
    for (int j = j0; j <= j1; ++j)
        for (int i = i0; i <= i1; ++i) {
            const float3 n = s.gridNormal(face, i, j);
            uint8_t* px = &b.detailPx[(size_t((face / 3) * (G + 1) + j) * size_t(b.atlasW) + size_t((face % 3) * (G + 1) + i)) * 4];
            px[0] = uint8_t(std::clamp(n.x * 127.5f + 127.5f, 0.0f, 255.0f));
            px[1] = uint8_t(std::clamp(n.y * 127.5f + 127.5f, 0.0f, 255.0f));
            px[2] = uint8_t(std::clamp(n.z * 127.5f + 127.5f, 0.0f, 255.0f));
            px[3] = uint8_t(s.gridCavity(face, i, j) * 255.0f + 0.5f);
        }
}

