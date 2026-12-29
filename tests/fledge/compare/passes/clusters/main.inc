static mat4 M4() { mat4 m; for (int k = 0; k < 16; ++k) m.m[k] = F(); return m; }
static GpuIndexedSelectionPacket packet(strata::GpuClusterCulling* chooser) {
    GpuIndexedSelectionPacket x; if (!I()) return x;
    x.exclusive = true; x.commands.id = uint32_t(I()); x.sourceMesh = uint32_t(I()); x.sourcePrimitive = uint32_t(I()); x.expectedMaterial = uint32_t(I()); x.sourceFirstIndex = uint32_t(I()); x.sourceIndexCount = uint32_t(I()); x.sourceBaseVertex = int(I());
    x.vertex.id = uint32_t(I()); x.index.id = uint32_t(I()); x.geometryRevision = uint64_t(I()); x.materialRevision = uint64_t(I());
    const GpuIndexedPass kinds[4] = {GpuIndexedPass::MainOpaque, GpuIndexedPass::SunShadow, GpuIndexedPass::SpotShadow, GpuIndexedPass::PlanarReflection}; x.pass = kinds[I()];
    x.viewWidth = int(I()); x.viewHeight = int(I()); x.frameSerial = uint64_t(I()); x.commandCapacity = uint32_t(I()); x.selector = I() < 0 ? nullptr : chooser; x.metadata.id = uint32_t(I()); x.instanceToken = uint32_t(I()); x.temporalNodeCount = uint32_t(I()); x.temporalRevision = uint64_t(I());
    x.errorThresholdPixels = F(); x.lodHysteresisFraction = F(); x.allowSpotShadow = B(); x.allowReflection = B(); x.spatialBatch = B(); x.selectedWorld = M4(); x.viewProjection = M4(); return x;
}
int main(int argc, char** argv) {
    void* so = dlopen(argv[3], RTLD_NOW); if (!so) return puts(dlerror()), 2;
    auto cases = (Row(*)(int))dlsym(so, "cl_case"); auto run = (Words(*)(int, void*, const void*))dlsym(so, "cl_run");
    auto a1 = std::make_shared<GraphImagePin::element_type>(), a2 = std::make_shared<GraphImagePin::element_type>(); GraphImagePin pins[3] = {{}, a1, a2};
    static const compute::Kernel any = compute::scene_draws::choose(); size_t wrong = 0; std::map<std::string, size_t> seen; std::deque<Model> keep;
    for (int seed = atoi(argv[1]); seed < atoi(argv[2]); ++seed) {
        const Row in = cases(seed); const std::vector<double> v(in.ptr, in.ptr + in.len); at = v.data();
        Dev dev, dev2; static Renderer3D* held = nullptr; if (!held) held = new Renderer3D(); Renderer3D& R = *held; R.~Renderer3D(); new (held) Renderer3D(); R.dev_ = &dev;
        const int phase = int(I()), backend = int(I()); const uint64_t frame = uint64_t(I()); const int thingsAsked = int(I()), checked = int(I()); strata::GpuPassConfig view{}; view.width = int(I()); view.height = int(I()); R.strataDiagnosticViewFrame_ = uint64_t(I());
        const bool lamp = I() == 2; const int asideSize = int(I()); R.sceneW_ = int(I()); R.sceneH_ = int(I()); R.sunShadow_.shadowSize_ = int(I()); R.geometryShadowSize_ = int(I()); const int modelCount = int(I()), count = int(I()); const bool checks = I();
        const gfx::Backend bs[] = {gfx::Backend::Metal, gfx::Backend::Vulkan, gfx::Backend::GL33, gfx::Backend::GLES3, gfx::Backend::WebGPU}; dev.about.backend = bs[backend];
        R.gpuDraws_.gpuModelCommandsReady_ = B(); dev.about.clipDepthZeroToOne = B(); dev.luck = B(); view.clipDepthZeroToOne = B(); R.geometryMainView_ = B(); R.auxiliaryModelPass_ = B(); R.drawCallDebug_ = B(); R.studioDebugMode_ = B() ? 10 : 0;
        R.modelEnvironment_.id = B() ? 5 : 0; R.pipelines_.warmProbeVariant_ = B(); R.dynamicGiAtlas_.id = B() ? 6 : 0; const bool paged = B(); R.rayTracing_.rtReflectionsFrame_ = B(); R.surfaces_.aoReplayExecuting_ = B(); R.sunShadow_.quality_ = B() ? ShadowQuality::High : ShadowQuality::Off;
        gfx::PassDesc none; auto& S = R.surfaces_; auto& M = R.macro_; bool lampMirror = false;
        for (int i = 0; i < 15; ++i) if (B()) switch (i) {
            case 0: M.macroReceiverMrtPass_ = &none; break; case 1: lampMirror = true; break; case 2: R.lumaMaterialCapture_ = true; break; case 3: R.lumaSurfaceCapture_ = true; break; case 4: S.surfaceGBufferRequested_ = true; break;
            case 5: S.surfaceGBufferPass_ = true; break; case 6: R.selectionOutline_.sceneSelectionOutline_ = true; break; case 7: R.selectionOutline_.selectionMaskPass_ = true; break; case 8: M.macroSurfaceRayEnabled_ = true; break; case 9: M.macroTemporalTracking_ = true; break;
            case 10: M.macroSurfaceRayMainPass_ = true; break; case 11: M.macroSelectedCommands_.begin(); break; case 12: S.aoReplayCapture_ = true; break; case 13: S.aoMotionRasterPass_ = true; break; case 14: S.aoMotionDeformedRasterPass_ = true; break; }
        if (lampMirror) { R.lights.reflectOn_ = true; R.lights.quality_ = LightQuality::High; R.lights.dev_ = &dev; } else { R.lights.reflectOn_ = false; }
        if (paged) R.modelVirtualTextureResolver_ = [](const Model&, const Material&, ModelVirtualTextureBinding&) { return true; };
        R.viewProj_ = M4(); R.sunShadow_.lightViewProj_ = M4(); view.viewProjection = M4(); const mat4 place = M4(); const mat4 light = R.sunShadow_.lightViewProj_;
        std::deque<Model> models(static_cast<size_t>(modelCount));
        for (Model& m : models) {
            if (I()) m.geometryPoolPage = made<GeometryPoolPage>(&models); m.vb.id = uint32_t(I()); m.ib.id = uint32_t(I()); m.gpuBaseVertex = uint32_t(I()); m.gpuFirstIndex = uint32_t(I()); m.geometryRevision = uint64_t(I()); m.materialRevision = uint64_t(I());
            m.nodes.resize(size_t(I())); m.meshes.resize(size_t(I())); const int64_t parts = I(), looks = I(); if (B()) m.geometry = made<GeometryData>(&models);
            for (int64_t i = 0; i < parts; ++i) { Primitive p; p.firstIndex = uint32_t(I()); p.indexCount = uint32_t(I()); p.material = int(I()); m.meshes[0].primitives.push_back(p); }
            for (size_t i = 1; i < m.meshes.size(); ++i) m.meshes[i] = m.meshes[0];
            for (int64_t i = 0; i < looks; ++i) { const double* from = at; const int64_t n = I(); const bool graph = B(); m.images.clear(); pictures(m, pins); Material t = material(pins); const bool ray = B(); t.castShadow = B(); if (at != from + n) return puts("look does not fit"), 2;
                if (graph) t.shaderGraph = std::make_shared<graph::Program>(); if (ray) t.macroSurfaceRay = made<macro::SurfaceRayBinding>(&models); m.materials.push_back(t); }
        }
        strata::GpuClusterCulling chooser; R.modelItems_.clear(); std::vector<Material> other{Material{}};
        for (int i = 0; i < count; ++i) {
            renderer3d_detail::ModelItem it{}; Model& m = models[size_t(I() - 1)]; it.model = &m; it.meshIndex = uint32_t(I()); it.primitiveIndex = uint32_t(I()); it.materialIndex = int(I()); it.nodeIndex = uint32_t(I()); it.firstIndex = uint32_t(I()); it.indexCount = uint32_t(I());
            it.joints = int(I()); it.morph = int(I()); it.gi = uint8_t(I()); it.materialRole = uint8_t(I()); it.shadowRole = uint8_t(I()); it.particleSide = uint8_t(I()); it.flags = uint32_t(I()); it.gpuLodAvailable = I() != 0; if (I()) it.paletteMaterials = &m.materials;
            it.prim = &m.meshes[it.meshIndex].primitives[it.primitiveIndex]; it.mat = &m.materials[size_t(it.materialIndex)];
            it.inView = B(); it.rigid = B(); it.baked = B(); it.geometry.occlusion = B(); it.lodInvert = B(); it.displacedVertexSource = B(); it.castShadow = B(); if (B()) { other.assign(1, *it.mat); it.mat = &other[0]; } if (B()) it.vertexOverride.id = 9000;
            it.lodThreshold = F(); it.dissolve = F(); it.tint.w = F(); it.outline.w = F(); it.world = M4(); it.gpuIndexed = packet(&chooser); it.gpuShadowIndexed = packet(&chooser); R.modelItems_.push_back(it);
        }
        if (at != v.data() + v.size()) return printf("case does not fit %td\n", at - v.data() - (ptrdiff_t)v.size()), 2;
        dev.salt = uint32_t(seed) * 77; dev.lists_ = true; dev2.salt = dev.salt; dev2.luck = dev.luck; dev2.about = dev.about; dev2.lists_ = true; dev.fence = dev2.fence = frame;
        std::vector<int64_t> o;
        if (!checks) {
            for (auto& it : R.modelItems_) for (auto* p : {&it.gpuIndexed, &it.gpuShadowIndexed}) { if (!p->exclusive) { o.push_back(-1); continue; } const bool ok = R.canSubmitStrataGpuPacket(it, *p, phase); o.push_back(ok); ++seen[ok ? "drawn " + std::to_string(int(p->pass)) : "refused"]; }
            R.prepareStrataAuxiliaryGpuPackets(lamp ? GpuIndexedPass::SpotShadow : GpuIndexedPass::PlanarReflection, light, asideSize, asideSize);
            for (auto& it : R.modelItems_) { auto& p = lamp ? it.gpuSpotShadowIndexed : it.gpuReflectionIndexed; if (!p.exclusive) { o.push_back(-1); continue; } ++seen["chosen aside"]; for (int64_t w : {int64_t(p.commands.id), int64_t(p.viewWidth), int64_t(p.viewHeight), int64_t(p.commandCapacity), int64_t(p.pass == (lamp ? GpuIndexedPass::SpotShadow : GpuIndexedPass::PlanarReflection))}) o.push_back(w); }
        } else {
            strata::StrataMetalRendererRequest q; q.model = R.modelItems_[size_t(checked)].model; q.view = view; q.rosterSize = size_t(thingsAsked); std::memcpy(q.instance.objectToWorld, place.m, sizeof place.m);
            const uint32_t found = strata::uniqueMetalIcbItem(R.modelItems_.size(), q.model, q.instance.objectToWorld, [&](uint32_t i) { return strata::MetalIcbRosterEntry{R.modelItems_[i].model, R.modelItems_[i].world.m}; });
            o.push_back(found == UINT32_MAX ? -1 : int64_t(found)); ++seen[found == UINT32_MAX ? "not found" : "found"];
            for (uint32_t i = 0; i < R.modelItems_.size(); ++i) { q.item = i; const bool ok = R.strataProbe_.itemEligible(R, i, q); o.push_back(ok); ++seen[ok ? "fits" : "does not fit"]; }
        }
        gfx::DeviceDoor door(dev2); const Words n = run(seed, door.door(), &any); const std::vector<int64_t> p(n.ptr, n.ptr + n.len);
        ++seen["seeds"];
        if (p != o || dev.log != dev2.log) if (++wrong < 9) {
            printf("seed %d phase %d backend %d checks %d:", seed, phase, backend, int(checks)); for (size_t i = 0; i < std::max(o.size(), p.size()); ++i) printf(" %lld/%lld", i < o.size() ? (long long)o[i] : -9, i < p.size() ? (long long)p[i] : -9); puts("");
            for (size_t k = 0, left = 6; k < std::max(dev.log.size(), dev2.log.size()) && left; ++k) { const std::string a = k < dev.log.size() ? dev.log[k] : "-", b = k < dev2.log.size() ? dev2.log[k] : "-"; if (a != b) --left, printf("   call %zu OLD %.200s\n   NEW %.200s\n", k, a.c_str(), b.c_str()); }
        }
        R.modelItems_.clear(); R.lastItem_ = nullptr; R.modelVirtualTextureResolver_ = {}; R.cpuBatches_.clearLayouts();
    }
    printf("%zu wrong;", wrong); for (auto& [k, n] : seen) printf(" %s %zu,", k.c_str(), n); puts(""); fflush(stdout); _exit(wrong != 0);
}
