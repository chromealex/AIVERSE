fledge::GroundCells TR::cells(const MapGrid& g, bool flatDig) const {
    fledge::GroundCells c{g.w, g.h, g.flags, g.level, g.height, {}, {}, lh_};
    if (flatDig) c.dig = g.dig;
    if (heightfield_) c.corner = g.corner;
    return c;
}

fledge::GroundKinds TR::kindColours() const {
    fledge::GroundKinds out{};
    for (size_t k = 0; k < 8; ++k)
        if (look_.hasColor[k]) { out[k * 4] = look_.color[k].x; out[k * 4 + 1] = look_.color[k].y; out[k * 4 + 2] = look_.color[k].z; out[k * 4 + 3] = 1; }
    return out;
}

uint64_t TR::chunkHash(const MapGrid& g, const Chunk& c, bool flatDig) const {
    return fledge::groundMark(cells(g, flatDig), {c.x0, c.y0, c.x1, c.y1});
}

void TR::buildLevelsChunk(FakeDev& dev, const MapGrid& g, Chunk& c, bool flatDig) {
    fledge::GroundBox box;
    c.lods.resize(1);
    upload(dev, fledge::groundLevels(cells(g, flatDig), {c.x0, c.y0, c.x1, c.y1}, kindColours(), box), c.lods[0]);
    c.bmin = box.low; c.bmax = box.high;
}

void TR::buildHeightChunk(FakeDev& dev, const MapGrid& g, Chunk& c) {
    const fledge::GroundCells ground = cells(g, false);
    const fledge::GroundArea area{c.x0, c.y0, c.x1, c.y1};
    const std::vector<uint32_t> tints = fledge::groundCornerColours(ground, area, kindColours());
    fledge::GroundBox box;
    c.lods.resize(size_t(lodLevels_));
    for (int k = 0; k < lodLevels_; ++k)
        upload(dev, fledge::groundHeights(ground, area, tints, 1 << k, k + 1 >= lodLevels_, lodLevels_ == 1, box), c.lods[size_t(k)]);
    box.low.y = std::min(box.low.y, kApronY) - 1.0f;   // skirts
    c.bmin = box.low; c.bmax = box.high;
}

void TR::buildApron(FakeDev& dev, const MapGrid& g) {
    upload(dev, fledge::groundAround(float(g.w), float(g.h), float(kApron)), apron_);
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
    fledge::cellsPaint(cells(g, flatDig), kindColours(), look_.cellLayer, int(look_.layers.size()), materialLayer_, cellPx_, cellLayerOf_, splatPx_);
    dev.updateTexture(cellTex_, 0, 0, W, H, cellPx_.data(), W * 4);
    dev.updateTexture(splatTex_, 0, 0, W, H, splatPx_.data(), W * 4);
}

void TR::updateDynamic(FakeDev& dev, const MapGrid& g, bool all,
                                    const std::vector<uint8_t>& cover) {
    const int W = g.w, H = g.h;
    if (!dynTex_.valid() || texW_ != W || texH_ != H) return;
    const int rows = all ? H : std::clamp(65536 / std::max(W, 1), 1, H);
    fledge::CellRows changed;
    const bool any = fledge::cellsChange(W, H, g.fieldRes, g.fieldAmt, g.creep, cover, dynPx_, all ? 0 : dynRow_, rows, changed);
    if (!all) dynRow_ = (dynRow_ + rows) % H;
    if (any) dev.updateTexture(dynTex_, 0, changed.first, W, changed.last - changed.first + 1, &dynPx_[size_t(changed.first * W) * 4], W * 4);
}

void TR::updateVision(FakeDev& dev, const std::vector<uint8_t>& vision) {
    if (!visionTex_.valid() || vision.size() != visionPx_.size()) return;
    const int W = texW_, H = texH_;
    fledge::CellRows changed;
    const bool any = fledge::cellsSight(W, H, vision, visionPx_, !visionInit_, changed);
    visionInit_ = true;
    if (any) dev.updateTexture(visionTex_, 0, changed.first, W, changed.last - changed.first + 1, &visionPx_[size_t(changed.first * W)], W);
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
    std::vector<uint8_t> px(size_t(tw) * size_t(th) * 4);
    // As surfaceAt: the published surface, not a map that is being edited.
    const MapGrid& shown = publishedSurfaceGrid_ ? *publishedSurfaceGrid_ : g;
    fledge::GroundCells ground{shown.w, shown.h, shown.flags, shown.level, shown.height, {}, shown.corner, lh_};
    const bool fine = detailOn_ && detail_.valid();
    if (fine) { ground = {}; ground.w = g.w; ground.h = g.h; }
    const auto [mn, mx] = fledge::groundPicture(ground, fine ? detail_.samples() : fledge::GroundSamples{}, tw, th, px);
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
    std::vector<uint32_t> tints(size_t(W + 1) * size_t(g.h + 1));
    for (const auto& body : layout.bodies) {
        const fledge::WaterMesh lake = fledge::waterSurface(W, g.h, g.flags, body.cells, body.level, tints);
        const uint32_t first = uint32_t(wb.vertexCount());
        for (const auto& p : lake.points) wb.addVertex(p.pos, p.nrm, p.rgba);
        for (size_t i = 0; i < lake.corners.size(); i += 3) wb.addTriangle(first + lake.corners[i], first + lake.corners[i + 1], first + lake.corners[i + 2]);
    }
 put(wb.vertices().data(),wb.vertices().size()*sizeof(MeshVertex));put(wb.indices().data(),wb.indices().size()*4);}
LegacyWaterLayout mapWaterLayout(const MapGrid& g, const TerrainLook& look,
                                 bool heightfield, bool detailSurface,
                                 const std::function<float(float,float)>& groundAt,
                                 const std::function<float(int,int)>& cornerAt) {
    LegacyWaterLayout out;
    const fledge::GroundWater water{int32_t(look.water), look.waterOffset, look.waterLevelMax, heightfield, detailSurface};
    out.width = g.w; out.height = g.h; out.apron = float(kApron);
    out.sheet = fledge::waterIsSheet(water);
    out.sheetY = look.waterOffset;
    out.any = fledge::waterHasDeep(g.flags);
    if (out.sheet) return out;
    for (auto& lake : fledge::waterLakes(g.w, g.h, g.flags, water, groundAt, cornerAt)) {
        LegacyWaterLayout::Body b;
        b.level = lake.level;
        b.water = std::move(lake.water);
        b.cells = std::move(lake.cells);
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
    return empty() || v.size() != snowpack.size() ? 0.0f : fledge::seasonMean(v);
}

float SeasonSurface::at(const std::vector<float>& v, float x, float z) const {
    return empty() || v.size() != snowpack.size() ? 0.0f : fledge::seasonAt({x0, z0, cellSize, width, height}, v, x, z);
}

std::vector<uint8_t> composeSeasonCover(const TerrainLook::Cover& C, const MapGrid& g,
                                        const std::vector<GridFieldDef>& defs,
                                        const std::vector<FieldSceneLayer>& fields,
                                        const SeasonSurface& surface) {
    const size_t count = size_t(std::max(g.w, 0)) * size_t(std::max(g.h, 0));
    if (!C.on() || !count || g.flags.size() < count) return {};
    const CoverSources src = coverSources(C, defs, fields);
    std::vector<uint8_t> out(count, 0);
    // How much is all covered: the largest value of a field that has one, else 1 (fixed) or 100 (int).
    const auto field = [&](const FieldSceneLayer* L, bool physis, float range, float mean) {
        fledge::SeasonField f;
        if (!L) return f;
        const GridFieldDef& d = defs[size_t(L->field)];
        f = {d.max != INT32_MAX && d.max > 0 ? double(d.max) : (d.fixed ? 65536.0 : 100.0), L->w, L->h, std::max(1, L->res), physis ? range : 0.0f, mean};
        return f;
    };
    const auto values = [](const FieldSceneLayer* L) { return L ? std::span(L->v, size_t(L->w) * size_t(L->h)) : std::span<const int32_t>{}; };
    const auto season = [&](const std::vector<float>& v) { return surface.empty() || v.size() != surface.snowpack.size() ? std::span<const float>{} : std::span(v); };
    fledge::seasonCover(g.w, g.h, g.flags, field(src.snow, C.physis, C.range, surface.meanSnow()), values(src.snow), field(src.ice, C.icePhysis, C.iceRange, surface.meanIce()),
                        values(src.ice), {surface.x0, surface.z0, surface.cellSize, surface.width, surface.height}, season(surface.snowpack), season(surface.ice), out);
    return out;
}

void TR::updateDetailTextures(FakeDev& dev, int i0, int j0, int i1, int j1) {
    const int SW = detail_.sw(), SH = detail_.sh();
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
    fledge::GroundPictures p{TW, TH, {t0, u0, t1, u1}, nrmPx_, dsplatPx_, {}, materialLayer_, cellLayerOf_, std::max(1, int(look_.layers.size()))};
    if (fileSplat_.size() == size_t(SW) * size_t(SH) * 4) p.ownMix = fileSplat_;
    fledge::groundFinePaint(detail_.samples(), p);
    dev.updateTexture(detailNrmTex_, 0, u0, TW, u1 - u0, &nrmPx_[size_t(u0) * size_t(TW) * 4], TW * 4);
    dev.updateTexture(detailSplatTex_, 0, u0, TW, u1 - u0, &dsplatPx_[size_t(u0) * size_t(TW) * 4], TW * 4);
}

void TR::buildDetailLod(FakeDev& dev,const MapGrid& g,
                                    Chunk& c,int L,size_t* stagedBytes) {
    (void)g;
    const fledge::GroundMesh mesh = fledge::groundFineMesh(detail_.samples(), cellCol_, {c.x0, c.y0, c.x1, c.y1}, 1 << L, L + 1 >= lodLevels_);
    Lod& l = c.lods[size_t(L)];
    upload(dev, mesh, l);
    l.vertexCount = uint32_t(mesh.points.size());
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
        fledge::GroundArea area;
        if (fledge::groundFineDiffers(fileDetail_.hgt, d->hgt, fileSplat_, sp, d->sw(), area)) {
            fileDetail_.hgt = d->hgt; fileSplat_ = std::move(sp);
            dirtyI0_ = std::min(dirtyI0_, area.x0); dirtyJ0_ = std::min(dirtyJ0_, area.y0); dirtyI1_ = std::max(dirtyI1_, area.x1 + 1); dirtyJ1_ = std::max(dirtyJ1_, area.y1 + 1);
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

