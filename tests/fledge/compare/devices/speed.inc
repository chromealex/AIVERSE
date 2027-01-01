
template<class F> static void timed(const char* n, int times, F&& f) {
    if (const char* o = getenv("ONLY"); o && !strstr(n, o)) return;
    double best = 1e18;
    for (int r = 0; r < 9; ++r) { const auto a = std::chrono::steady_clock::now(); for (int i = 0; i < times; ++i) f(i); best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - a).count() / times); }
    printf("%-44s %10.1f ns\n", n, best);
}
static int speed() {
    Gpu g; g.quiet = true; volatile int64_t sink = 0;
    std::vector<uint8_t> px(1 << 20, 7);
    { TextureStreamQueue q(g, {}); TextureDesc d; d.width = d.height = 128; const auto id = q.createTexture(d); TextureUploadDesc u; u.width = u.height = 128; TextureUploadDesc s; s.width = s.height = 8;
      timed("queue: 32 parts 128x128, drain", 200, [&](int) { for (int i = 0; i < 32; ++i) q.enqueue(id, u, px.data(), px.size()); q.drain(); });
      timed("queue: 32 parts 8x8, drain", 2000, [&](int) { for (int i = 0; i < 32; ++i) q.enqueue(id, s, px.data(), px.size()); q.drain(); });
      timed("queue: 32 parts 8x8, drain with callback", 2000, [&](int) { for (int i = 0; i < 32; ++i) q.enqueue(id, s, px.data(), px.size()); q.drain([&](TextureUploadTicket, TextureStreamId, bool) { sink = sink + 1; }); });
      timed("queue: drain of nothing", 200000, [&](int) { sink = sink + q.drain(); });
      timed("queue: texture()", 200000, [&](int) { sink = sink + q.texture(id).id; });
      timed("queue: stats()", 200000, [&](int) { sink = sink + q.stats().liveResources; });
      timed("queue: create + destroy", 20000, [&](int) { q.destroy(q.createTexture(d)); }); }
    { TextureResidentStreamer q(g, {}); TextureDesc d; d.width = d.height = 64; d.mipLevels = 7;
      timed("levels: texture 64x64 with 7 levels", 2000, [&](int) { const auto id = q.create(d); for (int i = 0; i < 7; ++i) q.stageNext(id, [&](TextureMipRequest, int w, int h, int, std::vector<uint8_t>& o) { o.assign(size_t(w) * h * 4, 1); return true; }); q.drain(); q.destroy(id); });
      const auto id = q.create(d); for (int i = 0; i < 7; ++i) q.stageNext(id, [&](TextureMipRequest, int w, int h, int, std::vector<uint8_t>& o) { o.assign(size_t(w) * h * 4, 1); return true; }); q.drain();
      timed("levels: sampledTexture()", 200000, [&](int) { sink = sink + q.sampledTexture(id).id; });
      timed("levels: finestResidentMip()", 200000, [&](int) { sink = sink + q.finestResidentMip(id); }); }
    { VirtualTextureStreamer q(g, {}); VirtualTextureStreamConfig c; c.tilesX = c.tilesY = 32; c.mipLevels = 6; c.physicalPages = 128; c.physicalPageSize = 136; c.physicalMipLevels = 3; q.initialize(c);
      std::vector<VirtualTextureMipView> v; for (int m = 0; m < 3; ++m) { size_t s = size_t(136 >> m); v.push_back({px.data(), s * s * 4}); }
      timed("atlas: 16 new pages 136x136, drain", 300, [&](int r) { static int n = 0; for (int i = 0; i < 16; ++i, ++n) q.stageMipChain({0, n % 32, n / 32 % 32, 0}, v); q.drain(); (void)r; });
      timed("atlas: drain of nothing", 200000, [&](int) { sink = sink + q.drain(); });
      timed("atlas: resolve()", 1000000, [&](int i) { sink = sink + q.resolve({0, i & 31, i >> 5 & 31, 0}).physicalSlice; });
      timed("atlas: resolveExact()", 1000000, [&](int i) { sink = sink + q.resolveExact({0, i & 31, i >> 5 & 31, 0}).physicalSlice; });
      timed("atlas: touch()", 1000000, [&](int i) { sink = sink + q.touch({0, i & 31, i >> 5 & 31, 0}); });
      timed("atlas: encodedPageTable()", 1000000, [&](int i) { sink = sink + q.encodedPageTable(i & 31, i >> 5 & 31, 0)[0]; });
      timed("atlas: pageStats()", 100000, [&](int) { sink = sink + q.pageStats().resident; }); }
    { VirtualTextureFileStreamer q(g, {}); VirtualTextureStreamConfig c; c.tilesX = c.tilesY = 32; c.mipLevels = 6; c.physicalPages = 128; c.physicalPageSize = 136;
      VirtualDiskPageConfig d; d.assetRoot = "none"; d.tilesX = d.tilesY = 32; d.mipLevels = 6; d.pageSize = 136; q.initialize(c, d);
      VirtualTexturePrefetchPlanner pl; VirtualTexturePrefetchConfig pc; pc.tilesX = pc.tilesY = 32; pc.mipLevels = 6; pc.maxRequestsPerFrame = 8; pl.initialize(pc); std::vector<VirtualTextureVisibleRegion> v(8); for (int i = 0; i < 8; ++i) { v[size_t(i)].u0 = i * 0.1; v[size_t(i)].v0 = 0.2; v[size_t(i)].u1 = i * 0.1 + 0.3; v[size_t(i)].v1 = 0.7; v[size_t(i)].desiredMip = 1; }
      timed("files: prefetch of 8 rectangles", 300, [&](int) { sink = sink + prefetchVisibleVirtualPages(q, pl, v).tickets.size(); q.pump(); });
      timed("files: pump of nothing", 200000, [&](int) { sink = sink + q.pump(); });
      timed("files: exactResidentPage()", 1000000, [&](int i) { sink = sink + q.exactResidentPage({0, i & 31, i >> 5 & 31, 0}); });
      timed("files: pendingPage()", 200000, [&](int i) { sink = sink + q.pendingPage({0, i & 31, i >> 5 & 31, 0}); });
      timed("files: stats()", 200000, [&](int) { sink = sink + q.stats().trackedRequests; }); }
    return 0;
}
