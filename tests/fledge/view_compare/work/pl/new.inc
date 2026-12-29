void PR::computeBounds(Body& b, Chunk& c) {
    const fledge::OrbPiece p = fledge::orbPiece(b.surf->grid(), c.face, c.x0, c.y0, c.size);
    c.center = p.center; c.dir = p.dir;
    c.boundR = p.size; c.cosAngle = p.turn; c.minR = p.low; c.maxR = p.high;
}

fledge::OrbLook PR::lookOf(const PlanetBody& pb, const PlanetSurface& s) const {
    fledge::OrbLook out;
    out.flags = s.flags();
    out.moon = pb.kind == PlanetBody::Kind::Moon;
    for (size_t k = 0; k < out.materials.size(); ++k) {
        out.materials[k] = std::clamp(int(look_.cellLayer[k]), 0, 3);
        if (look_.hasColor[k]) { out.kinds[k * 4] = look_.color[k].x; out.kinds[k * 4 + 1] = look_.color[k].y; out.kinds[k * 4 + 2] = look_.color[k].z; out.kinds[k * 4 + 3] = 1; }
    }
    return out;
}

float3 PR::colorAt(const PlanetBody& pb, const PlanetSurface& s, int face, int i, int j, uint32_t& splat) const {
    const auto c = fledge::orbColours(lookOf(pb, s), s.faceSize(), std::max(1, s.detailScale()), face, i, j);
    splat = c.mix;
    return {c.r, c.g, c.b};
}

void PR::buildChunk(FakeDev& dev, const PlanetBody& pb, Body& b, Chunk& c) {
    const int step = std::max(1, c.size / kGrid);
    const fledge::OrbPiece piece{c.center, c.dir, c.boundR, c.cosAngle, c.minR, c.maxR};
    const fledge::OrbMesh m = fledge::orbMesh(b.surf->grid(), lookOf(pb, *b.surf), c.face, c.x0, c.y0, c.size, step, piece, pb.seaLevel);
    c.hasSea = m.sea && pb.seaLevel > -1e8f;
    dev.destroyBuffer(c.vb); dev.destroyBuffer(c.ib);
    gfx::BufferDesc vb; vb.type = gfx::BufferType::Vertex; vb.size = m.points.size_bytes(); vb.data = m.points.data(); vb.label = "planet";
    c.vb = dev.createBuffer(vb);
    gfx::BufferDesc ib; ib.type = gfx::BufferType::Index; ib.size = m.corners.size_bytes(); ib.data = m.corners.data(); ib.label = "planet";
    c.ib = dev.createBuffer(ib);
    c.indexCount = uint32_t(m.corners.size());
    c.built = true;
    ++stats_.built;
}

void PR::fillAtlas(Body& b, int face, int i0, int j0, int i1, int j1) {
    if (!b.detailPx.empty()) fledge::orbPicture(b.surf->grid(), b.detailPx, face, {i0, j0, i1, j1});
}

