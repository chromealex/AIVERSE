struct Floats { const float* ptr; int64_t len; };
template <class T> static std::shared_ptr<T> made(void* p) { static auto one = std::make_shared<int>(); return std::shared_ptr<T>(one, static_cast<T*>(p)); }
struct Dev : Pass3, gfx::MetalOrderedRuns, gfx::MetalIndirectEncoder {
    bool icb = true, never = false; std::map<uint32_t, gfx::BufferInfo> sizes; uint32_t tokens = 0, turns = 0, boxes = 0;
    static std::string s(uint64_t v) { return std::to_string(v); }
    static std::string blob(const void* p, size_t n) { return s(sum({static_cast<const char*>(p), n})); }
    bool no(uint32_t of) { return luck && dice(++turns * 97) % of == 0; }
    bool supportsGpuEncodedIcb() const override { return icb; } bool supportsMultiDrawIndirect() const override { return lists_; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d) override { const bool bad = no(40); log.push_back((bad ? "no buffer " : "buffer ") + s(uint64_t(d.type)) + s(uint64_t(d.usage)) + " " + s(d.size) + " " + d.label); if (bad) return {}; const uint32_t h = 500 + ++boxes; sizes[h] = {d.size, 1, true}; return {h}; }
    bool bufferInfo(gfx::BufferHandle h, gfx::BufferInfo& o) const override { const auto i = sizes.find(h.id); if (i == sizes.end()) return false; o = i->second; return true; }
    bool put(const char* w, gfx::BufferHandle b, const void* p, size_t n, size_t o) { const bool bad = no(40); log.push_back(std::string(w) + (bad ? "- " : " ") + s(b.id) + " " + s(n) + "+" + s(o) + " " + blob(p, n)); return !bad; }
    bool updateSharedBufferChecked(gfx::BufferHandle b, const void* p, size_t n, size_t o) override { return put("shared", b, p, n, o); }
    bool updateStorageBufferChecked(gfx::BufferHandle b, const void* p, size_t n, size_t o) override { return put("storage", b, p, n, o); }
    void destroyBuffer(gfx::BufferHandle h) override { log.push_back("gone " + s(h.id)); }
    gfx::ComputeHandle createCompute(const gfx::ComputeDesc& d) override { if (getenv("LAST")) printf("CREATE %s\n", d.label); return {uint32_t(uint64_t(sum(d.label)) % 1000003)}; }
    bool beginCompute(gfx::ComputeHandle h) override { const bool bad = no(40); log.push_back((bad ? "no kernel " : "kernel ") + s(h.id)); return !bad; }
    void setComputeBuffer(int slot, gfx::BufferHandle h) override { log.push_back("bind " + s(uint64_t(slot)) + " " + s(h.id)); }
    void setComputeUniforms(const void* p, size_t n) override { std::string o = "numbers"; for (size_t i = 0; i < n / 4; ++i) o += " " + s(static_cast<const uint32_t*>(p)[i]); log.push_back(o); }
    bool dispatchChecked(uint32_t x, uint32_t y) override { const bool bad = no(40); log.push_back((bad ? "no run " : "run ") + s(x) + "x" + s(y)); return !bad; }
    void dispatch(uint32_t x, uint32_t y) override { log.push_back("go " + s(x) + "x" + s(y)); }
    void endCompute() override { log.push_back("end"); }
    bool drawIndexedGpuIndirect(gfx::BufferHandle b, size_t o) override { const bool bad = no(12); drew((bad ? "no one " : "one ") + s(b.id) + "+" + s(o)); return !bad; }
    uint32_t token(const std::string& what) { const bool bad = no(9) || never; log.push_back(what + (bad ? " refused" : "")); return bad ? 0 : ++tokens; }
    std::string head(const char* k, gfx::BufferHandle a, gfx::BufferHandle v, gfx::BufferHandle i, const uint32_t* sl, uint32_t n, const void* p, size_t b) { return std::string(k) + " " + s(a.id) + " " + s(v.id) + " " + s(i.id) + " n" + s(n) + " " + blob(sl, 4 * n) + " " + s(b) + ":" + blob(p, b) + (getenv("DUMP") ? " {" + words(p, b) + "}" : ""); }
    template <class M> static std::string rest(const M& m, const std::array<gfx::TextureHandle, 6>& t, const std::array<float, 36>& u) { std::string o; for (auto x : t) o += "," + s(x.id); o += " " + blob(u.data(), 144) + (getenv("DUMP") ? words(u.data(), 144) : "") + " g" + s(m.graphTextureCount); for (auto x : m.graphTextures) o += "," + s(x.id); return o + (m.valid() ? "" : " BAD"); }
    uint32_t prepareGpuEncodedIndexedIcb(gfx::BufferHandle a, gfx::BufferHandle v, gfx::BufferHandle i, const uint32_t* sl, uint32_t n, const void* p, size_t b) override { return token(head("icb", a, v, i, sl, n, p, b)); }
    uint32_t prepareGpuEncodedIndexedIcbWithVirtualMaterials(gfx::BufferHandle a, gfx::BufferHandle v, gfx::BufferHandle i, const uint32_t* sl, uint32_t n, const void* p, size_t b, const gfx::GpuIcbVirtualMaterial* m) override {
        std::string o = head("paged", a, v, i, sl, n, p, b); for (uint32_t k = 0; k < n; ++k) o += " (" + s(m[k].physicalAtlas.id) + "," + s(m[k].pageTable.id) + "," + s(m[k].alphaCoverage.id) + " " + words(m[k].params, 16) + s(m[k].hasVirtualTexture) + s(m[k].hasPbr) + rest(m[k], m[k].pbrTextures, m[k].pbrU2) + ")"; return token(o); }
    uint32_t prepareGpuEncodedIndexedIcbWithPbrMaterials(gfx::BufferHandle a, gfx::BufferHandle v, gfx::BufferHandle i, const uint32_t* sl, uint32_t n, const void* p, size_t b, const gfx::GpuIcbPbrMaterial* m) override {
        std::string o = head("own", a, v, i, sl, n, p, b); for (uint32_t k = 0; k < n; ++k) o += " (" + rest(m[k], m[k].textures, m[k].u2) + ")"; return token(o); }
    void finishGpuEncodedIcbPreparation() override { log.push_back("lists end"); }
    uint32_t prepareOrderedRuns(gfx::BufferHandle a, gfx::BufferHandle i, uint32_t f, uint32_t n, size_t o, std::span<const gfx::MetalOrderedRange> r) override { std::string t = "runs " + s(a.id) + " " + s(i.id) + " " + s(f) + " " + s(n) + " " + s(o); for (auto& x : r) t += " " + s(x.first) + ":" + s(x.count); return token(t); }
    bool drawOrderedRuns(uint32_t t, uint32_t f, uint32_t n) override { const bool bad = no(9); drew((bad ? "no runs " : "runs ") + s(t) + " " + s(f) + ":" + s(n)); return !bad; }
    bool drawIndirectSlots(gfx::BufferHandle b, const uint32_t* sl, size_t n) override { const bool bad = no(3); drew((bad ? "no slots " : "slots ") + s(b.id) + " " + s(n) + ":" + blob(sl, 4 * n)); return !bad; }
    bool drawIndirectInstances(gfx::BufferHandle, size_t, size_t, size_t) override { return false; }
    bool drawCookedMeshInstances(uint32_t, uint32_t, int32_t, const void*, size_t, gfx::MeshletRange, const float*, size_t, uint32_t) override { return false; }
};
static Dev* now;
extern "C" { __attribute__((visibility("default"))) int32_t test_next(int32_t step) { now->fence += uint64_t(step); return 0; }
__attribute__((visibility("default"))) int32_t test_slots(int32_t b, const int32_t* s, int64_t n) { return now->drawIndirectSlots({uint32_t(b)}, reinterpret_cast<const uint32_t*>(s), size_t(n)); }
__attribute__((visibility("default"))) int64_t test_make(const int64_t* r, const int32_t* p, int64_t n) { return now->prepareOrderedRuns({uint32_t(r[0])}, {uint32_t(r[1])}, uint32_t(r[2]), uint32_t(r[3]), size_t(r[4]), {reinterpret_cast<const gfx::MetalOrderedRange*>(p), size_t(n / 2)}); }
__attribute__((visibility("default"))) int32_t test_draw(int64_t t, int64_t f, int64_t n) { return now->drawOrderedRuns(uint32_t(t), uint32_t(f), uint32_t(n)); } }
int main(int argc, char** argv) {
    void* so = dlopen(argv[3], RTLD_NOW); if (!so) return puts(dlerror()), 2;
    auto cells = (Words(*)(int))dlsym(so, "card_cells"); auto looks = (Row(*)(int, int, int, int))dlsym(so, "card_look"); auto modelsOf = (Row(*)(int))dlsym(so, "card_models"); auto things = (Row(*)(int, int))dlsym(so, "card_things"); auto nameOf = (Text(*)(int))dlsym(so, "card_name");
    auto run = (Words(*)(int, void*, Text, Floats, const void*, const void*))dlsym(so, "card_run");
    auto a1 = std::make_shared<GraphImagePin::element_type>(), a2 = std::make_shared<GraphImagePin::element_type>(); GraphImagePin pins[3] = {{}, a1, a2};
    std::string all; const auto put = [&](const char* s) { all += s; all += '\r'; };
    for (const char* s : {model_draw::whole::kVertex, model_draw::whole::kFragment, model_draw::whole::kMetal, model_draw::macro::kVertex, model_draw::macro::kFragment, model_draw::macro::kMetal, model_shadow::whole::kVertex, model_shadow::whole::kFragment, model_shadow::whole::kMetal, model_draw_text::kMesh}) put(s);
    static const char* names[] = {"roughness", "metallic", "occlusion", "emission", "normal", "subsurfaceColor", "transmission", "vertexOffset", "vertexNormal", "alpha"};
    std::string flags[16]; for (int i = 0; i < 16; ++i) { const Text t = nameOf(i); flags[i].assign(t.ptr, size_t(t.len)); }
    static const compute::Kernel choose = compute::scene_draws::choose(), packs = compute::scene_draws::runs();
    size_t wrong = 0, sick = 0; std::map<std::string, size_t> seen;
    for (int seed = atoi(argv[1]); seed < atoi(argv[2]); ++seed) {
        const Words cw = cells(seed); const std::vector<int64_t> cv(cw.ptr, cw.ptr + cw.len); const int64_t* q = cv.data(); const auto N = [&] { return *q++; };
        Dev dev, dev2; static Renderer3D* held = nullptr; if (!held) held = new Renderer3D(); Renderer3D& R = *held; R.~Renderer3D(); new (held) Renderer3D(); q = setState(R, dev, q);
        const int pages = int(cv[28]); R.modelVirtualTextureResolver_ = {}; if (pages) R.modelVirtualTextureResolver_ = [pages](const Model&, const Material& t, ModelVirtualTextureBinding& o) { o.physicalAtlas.id = 5; o.pageTable.id = 6; o.layer = t.baseTex + 1; o.gutterPixels = 4; o.addressU = gfx::SamplerAddressMode(1); o.addressV = gfx::SamplerAddressMode(2); o.indexedMipTable = pages == 2; o.virtualMipLevels = 4; o.virtualWidthPixels = o.virtualHeightPixels = 512; return true; };
        const int64_t* tail = cv.data() + 75; const int graphPictures = int(tail[-4]); const bool paged = tail[-3]; const int quality = int(tail[-2]), gives = int(tail[-1]); q = tail;
        R.sceneW_ = int(N()); R.sceneH_ = int(N()); auto& M = R.macro_; M.macroSurfaceRayWidth_ = uint32_t(N()); M.macroSurfaceRayHeight_ = uint32_t(N()); M.macroAutoDetail_ = N(); M.macroTemporalTracking_ = N(); R.submissions_.modelSubmissionMainEncoded_ = N();
        auto& S = R.surfaces_; S.aoReplayCapture_ = N(); S.aoReplayDeformed_ = N(); S.aoReplayComplete_ = true; testPooled = N(); R.cpuBatches_.staticCrossModelBatchesEnabled_ = N(); R.cpuBatches_.mdiLayoutCacheEnabled_ = N(); sunWorks = N(); lampsWork = N(); testReceives = N(); N(); const int tallest = int(N());
        R.lighting.snowCoat = N() ? .5f : 0.f; R.actorReveal = N() ? float4{1, 2, 3, 4} : float4{}; R.modelEnvironmentRotation_ = float(N()) * .125f; R.modelEnvironmentIntensity_ = .75f; M.macroSurfaceRayMainPass_ = N(); const bool oldRows = N(); testLeast = int(N());
        for (auto& f : flags) { const int64_t v = N(); if (v < 0) unsetenv(f.c_str()); else setenv(f.c_str(), std::to_string(v).c_str(), 1); }
        auto& G = R.gpuDraws_; G.gpuAuthoredDrawEnabled_ = N(); R.cpuBatches_.modelMultiDrawEnabled_ = N(); R.modelInstancingEnabled_ = N(); dev.icb = N(); R.modelLod_.modelLodScale_ = float(N()) * .01f; dev.fence = uint64_t(N()); const int modelCount = int(N()), rounds = int(N());
        M.macroSelectedCommands_.begin(); R.profiling_ = true; R.submissions_.trackedModelCount_ = 1; R.virtualShadows_.sunVsmColourPass_ = testSun;
        R.white_.id = 21; R.black_.id = 22; R.flatNormal_.id = 23; if (R.dynamicGiAtlas_.valid()) R.dynamicGiAtlas_.id = 24; if (R.modelEnvironment_.valid()) R.modelEnvironment_.id = 25; R.probes_.probeAtlas_.id = 26; for (int i = 0; i < 36; ++i) R.dynamicGiUniforms_[size_t(i)] = float(i) * .5f;
        for (int i = 0; i < 4 * 960; ++i) R.jointData_.push_back(float(i) * .125f); for (int i = 0; i < 400; ++i) R.morphData_.push_back(float(i) * .25f);
        auto own = std::make_shared<graph::Program>(); own->textures.assign(size_t(graphPictures), "x"); own->usesVirtualTexture = paged; own->minQuality = quality; own->outputs["color"] = "v0"; for (int i = 0; i < 10; ++i) if (gives >> i & 1) own->outputs[names[i]] = "v" + std::to_string(i + 1);
        own->domain = "material"; own->glsl = "vec4 v0=SG_SAMPLE(sg_uv);\n"; own->msl = "float4 v0=SG_SAMPLE(sg_uv);\n"; own->glslFunctions = "vec4 own_gl();\n"; own->mslFunctions = "float4 own_metal();\n";
        std::deque<Model> models(static_cast<size_t>(modelCount)); auto coverage = std::make_shared<ModelAlphaCoverage>(); coverage->baseRedMax = uint8_t(std::max(tallest, 0));
        const auto look = [&](int round, int i, int k) {
            const Row in = looks(seed, round, i, k); const std::vector<double> copy(in.ptr, in.ptr + in.len); at = copy.data(); Model& m = models[size_t(i)]; const bool graphed = B(); m.images.clear(); pictures(m, pins);
            for (auto& im : m.images) { im.width = 512; im.height = 256; if (tallest >= 0) im.rayAlphaCoverage = coverage, im.rayAlphaTexture.id = uint32_t(testHeight); }
            Material t = material(pins); B(); t.castShadow = B(); if (at != copy.data() + copy.size()) puts("looks do not fit"), exit(2); if (graphed) t.shaderGraph = own; return t;
        };
        for (int i = 0; i < modelCount; ++i) for (int k = 0; k < 4; ++k) models[size_t(i)].materials.push_back(look(0, i, k));
        const Row mr = modelsOf(seed); const std::vector<double> mv(mr.ptr, mr.ptr + mr.len); at = mv.data(); ranks.clear(); uint64_t id = 0;
        for (Model& m : models) {
            ++id; if (I()) m.geometryPoolPage = made<GeometryPoolPage>(&models); m.vb.id = uint32_t(I()); m.ib.id = uint32_t(I()); m.gpuBaseVertex = uint32_t(I()); m.gpuFirstIndex = uint32_t(I()); m.baked.tex.id = uint32_t(I()); m.morphTex.id = uint32_t(I()); m.morphTexWidth = 512; m.geometryRevision = uint64_t(I()); m.materialRevision = uint64_t(I());
            if (B()) m.portableImageAliasProof = made<const PortableImageAliasProof>(&models); if (B()) m.geometry = made<GeometryData>(&models);
            for (int e = 0; e < 4; ++e) { m.meshes.emplace_back(); m.nodes.emplace_back(); m.nodes.back().mesh = e; for (int k = 0; k < 2; ++k) { Primitive p; p.firstIndex = uint32_t(I()); p.indexCount = uint32_t(I()); p.firstVertex = p.firstIndex; p.vertexCount = 30; p.boundsMin = V3(); p.boundsMax = V3(); m.meshes.back().primitives.push_back(p); } for (int64_t j = I(); j > 0; --j) { ModelLod l; l.mesh = int(I()); l.maxPixels = F(); m.meshes.back().lods.push_back(l); } }
            for (auto& e : m.meshes) for (auto& p : e.primitives) ranks[&p] = id << 32 | p.firstIndex;
        }
        if (at != mv.data() + mv.size()) return puts("models do not fit"), 2;
        dev.salt = uint32_t(seed) * 77; dev.luck = seed % 3 == 0; dev.about.clipDepthZeroToOne = seed & 1; dev.lists_ = true; dev2.salt = dev.salt; dev2.luck = dev.luck; dev2.about = dev.about; dev2.slots = dev.slots; dev2.lists_ = dev.lists_; dev2.icb = dev.icb; dev2.fence = dev.fence; dev.never = dev2.never = seed % 25 == 3;
        std::mt19937 rng(uint32_t(seed) * 31u + 5); const auto part1 = [&] { return float(rng() % 4096) / 4096.f; }; auto& C = R.cam_; C.target = {part1() * 8 - 4, part1() * 2, part1() * 8 - 4}; C.distance = .5f + part1() * part1() * 40; C.pitch = part1() * 1.4f; C.yaw = part1() * 6; C.ortho = rng() % 4 == 0; R.viewProj_ = C.proj(1280.f / 720.f, dev.about.clipDepthZeroToOne) * C.view(); R.camPos_ = C.eye();
        const auto cv3 = C.view(); const float3 toward = normalize(float3{cv3.at(2, 0), cv3.at(2, 1), cv3.at(2, 2)}), eye = C.eye(); std::vector<float> cam(R.viewProj_.m, R.viewProj_.m + 16); for (float x : {eye.x, eye.y, eye.z, C.target.x, C.target.y, C.target.z, toward.x, toward.y, toward.z, C.ortho ? 1.f : 0.f, dev.about.clipDepthZeroToOne ? 1.f : 0.f, 0.f}) cam.push_back(x);
        auto& P = R.pipelines_; P.modelPipes_.clear(); P.modelShaders_.clear(); P.pendingModelPipes_.clear(); R.modelError_.clear();
        std::vector<std::vector<int64_t>> rows; std::vector<size_t> ends, ends2;
        std::deque<std::vector<Material>> lists;
        for (int round = 0; round < rounds; ++round) {
            const int64_t step = N(), count = N(), changed = N(), early = N(), source = N(), late = N(); std::vector<uint32_t> order; order.resize(size_t(N())); std::vector<int64_t> starts; starts.resize(size_t(N())); for (auto& x : order) x = uint32_t(N()); for (auto& x : starts) x = N();
            if (changed >= 0) { models[size_t(changed)].materials[2] = look(round, int(changed), 2); ++models[size_t(changed)].materialRevision; }
            dev.fence += uint64_t(step);
            const Row tr = things(seed, round); const std::vector<double> tv(tr.ptr, tr.ptr + tr.len); at = tv.data(); R.modelItems_.clear();
            for (int64_t i = 0; i < count; ++i) {
                renderer3d_detail::ModelItem it{}; Model& m = models[size_t(I() - 1)]; it.model = &m; it.materialIndex = int(I()); it.mat = &m.materials[size_t(it.materialIndex)]; it.nodeIndex = uint32_t(I()); it.meshIndex = uint32_t(I()); it.primitiveIndex = uint32_t(I());
                it.firstIndex = uint32_t(I()); it.indexCount = uint32_t(I()); it.flags = uint32_t(I()); it.flashColor = uint32_t(I()); it.joints = int(I()); it.morph = int(I()); it.gi = uint8_t(I()); it.materialRole = uint8_t(I()); it.shadowRole = uint8_t(I()); it.particleSide = uint8_t(I());
                const uint32_t nearCount = uint32_t(I()), nearFirst = uint32_t(I()); it.gpuLodAvailable = nearCount != 0; if (nearCount) it.gpuLodNear = {nearCount, 1, nearFirst, int32_t(m.gpuBaseVertex), 0}; it.gpuLodBaseMesh = uint32_t(I()); it.gpuLodPart = uint8_t(I()); it.lmPage = int16_t(I());
                for (auto& e : m.meshes) for (auto& p : e.primitives) if (p.firstIndex == it.firstIndex) it.prim = &p;
                if (I()) lists.push_back({m.materials[0], m.materials[2], m.materials[3]}), it.paletteMaterials = &lists.back(); it.vertexOverride.id = uint32_t(I()); if (const int64_t c = I()) { auto& g = it.gpuIndexed; g.commands.id = uint32_t(c); g.vertex.id = g.index.id = 1; g.frameSerial = 1; g.commandCapacity = 1; g.sourceIndexCount = 3; g.viewWidth = g.viewHeight = 64; g.exclusive = true; }
                it.drawInvocation = uint64_t(I()); it.lodInvert = B(); it.displacedVertexSource = B(); it.rigid = B(); it.castShadow = B(); it.baked = B(); it.inView = B(); it.inShadow = B(); it.geometry.occlusion = B();
                it.flash = F(); it.dissolve = F(); it.teamGlow = F(); it.lodThreshold = F(); it.lodTintLevel = F(); it.gpuLodFadeWidth = F(); it.gpuLodMaxPixels = F(); it.gpuLodError = F(); it.gpuLodShadowPixels = F(); it.team = V3(); it.gpuLodBoundsMin = V3(); it.gpuLodBoundsMax = V3(); for (float& x : it.world.m) x = F(); it.tint = V4(); it.anim = V4(); it.outline = V4(); it.particleParams = V4(); if (oldRows) it.opaqueAoMotionRow = uint32_t(i % 3); R.modelItems_.push_back(it);
            }
            if (at != tv.data() + tv.size()) return puts("things do not fit"), 2; if (getenv("LAST") && round == atoi(getenv("LAST"))) { for (size_t i = 0; i < models.size(); ++i) for (size_t k = 0; k < 4; ++k) for (size_t j = 0; j < models.size(); ++j) for (size_t l = 0; l < 4; ++l) if (i * 4 + k < j * 4 + l) printf("same %zu/%zu %zu/%zu: %d hash %d\n", i + 1, k, j + 1, l, int(equivalentGpuMaterial(models[i], models[i].materials[k], models[j], models[j].materials[l])), int(gpuMaterialStateHash(models[i], models[i].materials[k]) == gpuMaterialStateHash(models[j], models[j].materials[l]))); printf("env"); for (auto& f : flags) printf(" %s=%s", f.c_str() + 5, getenv(f.c_str()) ? getenv(f.c_str()) : "-"); puts(""); for (size_t i = 0; i < R.modelItems_.size() ; ++i) { auto& x = R.modelItems_[i]; auto& t = *x.mat; printf("item %zu model %ld mat %d alpha %d shade %d transp %d sub %d fine %d graph %d alias %d geo %d gi %d role %d/%d pal %d outline %g diss %g fade %g lod %d flags %x view %d rigid %d joints %d norm %d base %d mr %d cover %u\n", i, long(x.prim ? ranks[x.prim] >> 32 : 0), x.materialIndex, int(t.alpha), int(t.shading), int(t.transparent), int(subsurfaceShaderActive(t)), int(macro::fusedMacroMaterialEnabled(t)), int(!!t.shaderGraph), int(x.model->hasPortableImageAlias()), int(!!x.model->geometry), x.gi, x.materialRole, x.shadowRole, int(!!x.paletteMaterials), x.outline.w, x.dissolve, x.gpuLodFadeWidth, int(x.gpuLodAvailable), x.flags, x.inView, x.rigid, x.joints, t.normalTex, t.baseTex, t.mrTex, resolvedMaterialAlphaCoverage(*x.model, t).id); } }
            R.currentPipe_ = {}; R.lastItem_ = nullptr; R.debugMainDrawId_ = 0; R.drawCalls_ = 0; R.profile_ = {}; sentNow.clear();
            rows.emplace_back(); auto& o = rows.back(); const auto add = [&](std::initializer_list<int64_t> v) { o.insert(o.end(), v); };
            G.prepare(R); auto t = G.stats(); const auto whole = G.gpuModelCommandsReady_ ? G.gpuModelCommands_.output(G.gpuModelFrame_, G.gpuModelSubmission_) : gfx::BufferHandle{};
            add({t.eligible, t.dynamicRigidEligible, t.gpuLodEligible, t.gpuIcbCandidates, t.gpuIcbPrepared, t.gpuIcbRejected, t.gpuIcbExecuteFailed, t.preflightGroups, t.adaptiveInstancing, t.prepared, t.compacted, whole.id, G.gpuIcbAutoMinimum_, G.gpuIcbAutoMisses_, t.uploadedRecords, t.uploadRanges, int64_t(t.uploadBytes)});
            add({int64_t(G.gpuModelSlots_.size())}); for (uint32_t s : G.gpuModelSlots_) add({s == UINT32_MAX ? -1 : int64_t(s)});
            const uint32_t* w = reinterpret_cast<const uint32_t*>(G.gpuModelRecords_.data()); const size_t wn = G.gpuModelRecords_.size() * 44; add({int64_t(wn)}); for (size_t i = 0; i < wn; ++i) add({w[i]});
            add({int64_t(G.gpuEncodedBatches_.size())});
            for (auto& e : G.gpuEncodedBatches_) { add({int64_t(e.items.size())}); for (auto i : e.items) add({i}); add({e.token, e.macroReceiverOwnerMask, e.fusedMacro, e.macroNormalTexture.id, e.macroHeightTexture.id, int64_t(e.macroGeometryRevision), int64_t(e.macroMaterialRevision), e.usesVirtualTexture, e.alphaCoverage.id, e.perCommandVt, e.perCommandPbr, e.mixedVtResources, e.mixedPbrResources, e.mixedGraphSources, e.shaderGraph, e.materialResources.index, int64_t(e.perCommandTickets.size())}); for (auto& k : e.perCommandTickets) add({k.index});
                ++seen[e.perCommandVt ? "paged lists" : e.perCommandPbr ? "own lists" : e.fusedMacro ? "fine lists" : "lists"]; if (e.mixedPbrResources) ++seen["mixed"]; if (e.mixedGraphSources) ++seen["mixed graphs"]; if (e.mixedVtResources) ++seen["mixed pages"]; if (e.shaderGraph) ++seen["graphs"]; if (e.macroReceiverOwnerMask) ++seen["receivers"]; }
            if (getenv("LAST")) printf("round %d fence %llu ready %d log %zu frame %llu\n", round, (unsigned long long)dev.fence, int(t.prepared), dev.log.size(), (unsigned long long)G.gpuModelFrame_); if (t.prepared) ++seen["prepared"]; if (t.adaptiveInstancing) ++seen["plain"]; if (t.compacted) ++seen["compact"]; if (t.batchCacheHits) ++seen["kept"]; if (t.gpuIcbRejected) ++seen["refused"]; if (G.gpuIcbAutoMinimum_ != 64) ++seen["learned"];
            G.gpuHiZReplay_.clear(); G.gpuHiZRetests_ = 0; GpuLodRuns none; GpuLodRuns* lr = G.gpuModelCommandsReady_ ? G.gpuModelCommands_.lodRuns(G.gpuModelFrame_, G.gpuModelSubmission_) : nullptr;
            const auto tellRuns = [&] { auto t = G.stats(); add({t.gpuIcbCandidates, t.gpuIcbPrepared, t.gpuIcbRejected}); if (!lr) return add({-1}); add({int64_t(lr->items.size())}); if (lr->items.empty()) return; for (auto i : lr->items) add({i}); add({int64_t(lr->pages.size())}); for (auto& p : lr->pages) add({p.begin, p.end, p.first, p.slots, p.logical}); add({lr->slots, lr->rowsPerLane, lr->early, lr->late}); ++seen["runs"]; if (lr->pages.size() > 1) ++seen["runs of many pages"]; if (lr->rowsPerLane == 1) ++seen["narrow runs"]; };
            const auto drawnNow = [&] { add({int64_t(R.drawCalls_), R.profile_.draws[1], G.gpuModelDrawn_, G.gpuIcbExecuteFailed_, G.gpuEncodedDrawCalls_, G.gpuHiZRetests_, int64_t(G.gpuHiZReplay_.size())}); };
            if (early && lr) G.prepareOrderedLod(R, *lr, {uint32_t(early)}, {uint32_t(source)}, false);
            tellRuns(); for (uint32_t p = 0; p < 3; ++p) { const bool ok = lr && G.drawOrderedLod(R, *lr, p, false); if (ok) ++seen["pages drawn"]; add({ok}); } drawnNow();
            if (!G.gpuModelRecords_.empty()) for (int64_t from : starts) { const size_t n = G.submitLodRun(R, std::span<const uint32_t>(order).subspan(size_t(from)), {}, {uint32_t(early)}, whole); if (n) ++seen["rows drawn"]; add({int64_t(n)}); drawnNow(); }
            for (auto& p : G.gpuHiZReplay_) add({p.item, p.slot, p.mask == GpuOcclusionSpan::orderedMask ? -2 : p.mask == GpuOcclusionSpan::batchMask ? -1 : int64_t(p.mask)});
            if (late) {
                if (lr) G.prepareOrderedLod(R, *lr, {uint32_t(late)}, {uint32_t(source)}, true); tellRuns();
                const auto later = G.gpuHiZReplay_;
                for (size_t i = 0; i < later.size();) { if (later[i].mask == GpuOcclusionSpan::orderedMask) { const bool ok = G.drawOrderedLod(R, *lr, later[i].slot, true); if (ok) ++seen["pages again"]; add({ok}); ++i; } else { const size_t n = G.submitLodRun(R, {}, std::span<const GpuOcclusionSpan>(later).subspan(i), {uint32_t(late)}, whole); if (n) ++seen["rows again"]; add({int64_t(n)}); i += std::max<size_t>(n, 1); } drawnNow(); }
            }
            add({-7}); add({}); o.insert(o.end(), sentNow.begin(), sentNow.end()); ends.push_back(dev.log.size());
            if (!dev.healthy) { ++sick; break; }
        }
        now = &dev2; gfx::DeviceDoor door(dev2); const Words n = run(seed, door.door(), {all.data(), int64_t(all.size())}, {cam.data(), int64_t(cam.size())}, &choose, &packs);
        std::vector<std::vector<int64_t>> rows2; for (const int64_t* w = n.ptr; w < n.ptr + n.len;) { const int64_t c = *w++; rows2.emplace_back(w, w + c); w += c; }
        for (auto& r : rows2) { size_t z = r.size(); (void)z; const auto m = std::find(r.rbegin(), r.rend(), -7); for (auto k = r.end() - (m - r.rbegin()); k < r.end(); k += 3) { auto& kind = *(k + 1); kind = kind == 4 ? 3 : kind == 6 ? 4 : 0; } }
        const bool same = rows == rows2 && dev.log == dev2.log; ++seen["seeds"];
        if (!same && ++wrong < (getenv("MANY") ? 100u : 8u)) {
            for (size_t r = 0; r < std::min(rows.size(), rows2.size()); ++r) if (rows[r] != rows2[r]) { auto &a = rows[r], &b = rows2[r]; if (a.size() > 18 && a[17] == b[17]) for (int64_t i = 0; i < a[17]; ++i) if ((a[size_t(18 + i)] < 0) != (b[size_t(18 + i)] < 0)) printf("item %lld is chosen by one side\n", (long long)i); break; }
            printf("seed %d backend %d rounds %zu/%zu:", seed, int(cv[0]), rows.size(), rows2.size());
            for (size_t r = 0; r < std::min(rows.size(), rows2.size()); ++r) if (rows[r] != rows2[r]) { auto &a = rows[r], &b = rows2[r]; printf(" round %zu %zu/%zu", r, a.size(), b.size()); int left = 5; for (size_t k = 0; k < std::max(a.size(), b.size()) && left; ++k) { const int64_t x = k < a.size() ? a[k] : -99, y = k < b.size() ? b[k] : -99; if (x != y) --left, printf(" [%zu] %lld/%lld", k, (long long)x, (long long)y); } const size_t S0 = size_t(a[17]); printf(" (slots %zu, records at %zu, lists at %zu)", S0, 18 + S0, 19 + S0 + size_t(a[18 + S0])); break; }
            puts("");
            for (size_t k = 0; k < std::max(dev.log.size(), dev2.log.size()); ++k) { const std::string a = k < dev.log.size() ? dev.log[k] : "-", b = k < dev2.log.size() ? dev2.log[k] : "-"; if (a == b) continue; printf("   call %zu of round %zu\n   OLD %s\n   NEW %s\n", k, size_t(std::upper_bound(ends.begin(), ends.end(), k) - ends.begin()), a.substr(0, getenv("DUMP") ? 9000 : 700).c_str(), b.substr(0, getenv("DUMP") ? 9000 : 700).c_str()); break; }
        }
        if (getenv("LAST")) for (auto& l : dev.log) puts(l.substr(0, 300).c_str());
        R.modelItems_.clear(); R.lastItem_ = nullptr; R.modelVirtualTextureResolver_ = {}; R.cpuBatches_.clearLayouts(); R.dev_ = &dev;
    }
    printf("%zu wrong, %zu cards got sick;", wrong, sick); for (auto& [k, n] : seen) printf(" %s %zu,", k.c_str(), n); puts(""); fflush(stdout); _exit(wrong != 0);
}
