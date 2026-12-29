namespace {
static bool studioPlanetOccludesSphere(const render::Camera& view,render::float3 center,float bound,float inner){
    const auto eye=view.eye();
    return fledge::shellHides(eye,render::normalize(view.target-eye),view.ortho,center,bound,inner);
}
std::optional<render::float3> studioForestVec(const Json& value){
    if(!value.isArray()||value.size()!=3)return {};
    const auto& a=value.items();
    render::float3 v{float(a[0].toDouble(NAN)),float(a[1].toDouble(NAN)),float(a[2].toDouble(NAN))};
    if(!std::isfinite(v.x)||!std::isfinite(v.y)||!std::isfinite(v.z))return {};
    return v;
}
std::optional<render::mat4> studioForestFrame(render::float3 origin,render::float3 up,render::float3 east){
    if(render::dot(up,up)<.5f)return {};
    up=render::normalize(up);east=east-up*render::dot(east,up);
    if(render::dot(east,east)<.0001f)return {};
    east=render::normalize(east);
    const auto forward=render::normalize(render::cross(east,up));
    render::mat4 basis;
    const render::float3 axes[3]={east,up,forward};
    for(int i=0;i<3;++i){basis.at(0,i)=axes[i].x;basis.at(1,i)=axes[i].y;basis.at(2,i)=axes[i].z;}
    return render::mat4::translate(origin)*basis;
}
uint32_t studioForestRootTier(const Json& row){
    if(!row.getBool("visibleRoots"))return 0;
    const auto depth=row.getInt("rootDepthCm"),exposed=row.getInt("exposedCm");
    if(depth<=0||depth>10000||exposed<=0||exposed>depth)return 0;
    // Same three depth tiers as ArborForestAdapter::exposedRootTier.
    return uint32_t(std::clamp<int64_t>((exposed*3+depth-1)/depth,1,3));
}
}
void StudioScene::drawPlanetForestFarChunks(const Json& rows,float flora,int width,int height){
    const auto body=planetPreview_->bodyId;
    const auto epoch=planetLiveSnapshot_.getStr("epoch");
    const bool changed=planetForestFarBody_!=body||planetForestFarProject_!=planetLiveProject_||
        planetForestFarPath_!=planetLivePath_||planetForestFarEpoch_!=epoch||planetForestFarRevision_!=planetLiveRevision_;
    bool idle=false;
    const auto acquireIdle=[&](){if(!idle)idle=device_->waitForResourceIdle();return idle;};
    if(changed){
        if(!acquireIdle())return;
        clearPlanetForestFarMesh();planetForestFarBody_=body;planetForestFarProject_=planetLiveProject_;
        planetForestFarPath_=planetLivePath_;planetForestFarEpoch_=epoch;planetForestFarRevision_=planetLiveRevision_;
    }
    std::map<int64_t,Json> requested;
    for(const auto& row:rows.items()){
        const auto cell=row.getInt("cell",-1);if(cell<0)continue;
        auto it=requested.find(cell);
        if(it==requested.end())it=requested.emplace(cell,Json::array()).first;
        it->second.push(row);
    }
    // Bound the actual proxy geometry, rather than culling a cell centre.
    // Clip planes are extracted from the same view/projection as the Scene.
    const auto view=viewCamera();
    const auto clip=view.proj(float(std::max(1,width))/float(std::max(1,height)),false)*view.view();
    const auto eye=view.eye();
    struct Candidate { int64_t cell; bool horizon; float distance; size_t bytes; };
    std::vector<Candidate> order;
    size_t frustumRejected=0,horizonRejected=0;
    const float inner=planetLiveTerrainVisible_?planetLiveOccluderRadius_:planetAuthoredOccluderRadius_;
    constexpr size_t gpuBudget=64u*1024u*1024u;
    // Each proxy is six vertices and twelve uint32 indices. Use the actual
    // CPU upload vertex type and a conservative overhead per resident chunk.
    render::MeshBuilder layout;
    const size_t proxyBytes=6*sizeof(layout.vertices()[0])+12*sizeof(uint32_t);
    for(const auto& [cell,chunkRows]:requested){
        render::float3 lo{INFINITY,INFINITY,INFINITY},hi{-INFINITY,-INFINITY,-INFINITY};
        for(const auto& row:chunkRows.items()){
            const auto p=studioForestVec(row["position"]);if(!p)continue;
            const float h=flora*float(std::clamp<int64_t>(row.getInt("sizePermille"),0,1000))*.006f;
            lo={std::min(lo.x,p->x-h),std::min(lo.y,p->y-h),std::min(lo.z,p->z-h)};
            hi={std::max(hi.x,p->x+h),std::max(hi.y,p->y+h),std::max(hi.z,p->z+h)};
        }
        if(!std::isfinite(lo.x))continue;
        const auto center=(lo+hi)*.5f,half=(hi-lo)*.5f;
        // Small padded frustum to prefetch at viewport boundaries.
        const bool outside=fledge::boxBeside(clip,center,half,planetForestFarChunks_.count(cell)?.08f:.04f,view.distance);
        if(outside){++frustumRejected;continue;}
        if(studioPlanetOccludesSphere(view,center,std::sqrt(render::dot(half,half)),inner)){++horizonRejected;continue;}
        const auto delta=center-eye;
        // Non-occluded back-facing relief remains eligible, at lower priority.
        const bool behind=render::dot(center,view.ortho?eye-view.target:eye-center)<0.f;
        order.push_back({cell,behind,render::dot(delta,delta),chunkRows.size()*proxyBytes+4096u});
    }
    std::sort(order.begin(),order.end(),[](const Candidate& a,const Candidate& b){
        return std::tie(a.horizon,a.distance,a.cell)<std::tie(b.horizon,b.distance,b.cell);
    });
    std::set<int64_t> resident;
    size_t plannedBytes=0,budgetRejected=0;
    for(const auto& c:order){
        if(c.bytes>gpuBudget-plannedBytes){++budgetRejected;continue;}
        plannedBytes+=c.bytes;resident.insert(c.cell);
    }
    // Stable identity order prevents camera ranking alone from invalidating a mesh.
    for(auto& [cell,chunkRows]:requested){
        auto sorted=chunkRows.items();
        std::sort(sorted.begin(),sorted.end(),[](const Json& a,const Json& b){
            return std::make_pair(a.getInt("species"),a.getStr("key"))<std::make_pair(b.getInt("species"),b.getStr("key"));
        });
        chunkRows=Json::array();for(auto& row:sorted)chunkRows.push(std::move(row));
    }
    for(auto it=planetForestFarChunks_.begin();it!=planetForestFarChunks_.end();){
        if(resident.count(it->first)){++it;continue;}
        if(!acquireIdle()){++it;continue;}
        if(it->second.mesh.vb.valid())device_->destroyBuffer(it->second.mesh.vb);
        if(it->second.mesh.ib.valid())device_->destroyBuffer(it->second.mesh.ib);
        it=planetForestFarChunks_.erase(it);
    }
    size_t drawn=0,pending=0,uploads=0;
    constexpr size_t maxUploadsPerFrame=16;
    size_t residentBytes=0;
    for(const auto& [cell,chunk]:planetForestFarChunks_)residentBytes+=chunk.bytes;
    std::vector<int64_t> drawCells,pendingCells;
    for(const auto& candidate:order){
        const auto cell=candidate.cell;if(!resident.count(cell))continue;
        const auto& chunkRows=requested.at(cell);
        auto found=planetForestFarChunks_.find(cell);
        if(found==planetForestFarChunks_.end()||!(found->second.rows==chunkRows)||found->second.scale!=flora){
            if(uploads>=maxUploadsPerFrame||!acquireIdle()){++pending;pendingCells.push_back(cell);continue;}
            // Prefer allocating the replacement before releasing the old mesh.
            if(candidate.bytes>gpuBudget-std::min(gpuBudget,residentBytes)){
                // If temporary double allocation cannot fit, free only this
                // obsolete mesh and use the current-tick fallback until retry.
                if(found!=planetForestFarChunks_.end()){
                    if(found->second.mesh.vb.valid())device_->destroyBuffer(found->second.mesh.vb);
                    if(found->second.mesh.ib.valid())device_->destroyBuffer(found->second.mesh.ib);
                    residentBytes-=found->second.bytes;planetForestFarChunks_.erase(found);
                }
                if(candidate.bytes>gpuBudget-std::min(gpuBudget,residentBytes)){++pending;pendingCells.push_back(cell);continue;}
            }
            render::MeshBuilder builder;
            for(const auto& row:chunkRows.items()){
                const auto p=studioForestVec(row["position"]),up=studioForestVec(row["up"]),east=studioForestVec(row["east"]);
                const auto size=row.getInt("sizePermille");
                if(!p||!up||!east||size<=0||size>1000)continue;
                const auto frame=studioForestFrame(*p,*up,*east);if(!frame)continue;
                const float h=flora*float(size)*.001f*(row.getBool("shrub")?1.5f:6.f);
                const float cover=float(std::clamp<int64_t>(row.getInt("foliagePermille"),0,1000))*.001f;
                const auto u=render::normalize(*up),e=render::normalize(*east),n=render::normalize(render::cross(u,e));
                const float w=h*(.035f+.24f*cover);
                const auto color=cover>0.f?render::rgba(55,105,48):render::rgba(100,72,48);
                // Two crossed, double-sided tapered silhouettes in the local tangent frame.
                for(const auto side:{e,n}){
                    const auto normal=render::normalize(render::cross(side,u));
                    const auto b=uint32_t(builder.vertexCount());
                    builder.addVertex(*p-side*w,normal,color);builder.addVertex(*p+side*w,normal,color);builder.addVertex(*p+u*h,normal,color);
                    builder.addTriangle(b,b+1,b+2);builder.addTriangle(b+2,b+1,b);
                }
            }

            ++uploads;
            if(builder.vertexCount()==0)continue;
            auto next=builder.upload(*device_);
            if(!next.vb.valid()||!next.ib.valid()){
                if(next.vb.valid())device_->destroyBuffer(next.vb);
                if(next.ib.valid())device_->destroyBuffer(next.ib);
                ++pending;pendingCells.push_back(cell);continue;
            }
            auto& chunk=planetForestFarChunks_[cell];
            if(chunk.mesh.vb.valid())device_->destroyBuffer(chunk.mesh.vb);
            if(chunk.mesh.ib.valid())device_->destroyBuffer(chunk.mesh.ib);
            residentBytes-=chunk.bytes;chunk.mesh=next;chunk.rows=chunkRows;chunk.scale=flora;chunk.bytes=candidate.bytes;residentBytes+=chunk.bytes;
            found=planetForestFarChunks_.find(cell);
        }
        if(found!=planetForestFarChunks_.end()&&found->second.mesh.vb.valid()&&found->second.mesh.ib.valid()){
            drawCells.push_back(cell);
            drawn+=chunkRows.size();
        }
    }
    // Do not destroy or upload a chunk after submitting a draw for it.
    for(const auto cell:drawCells)renderer_.drawMesh(planetForestFarChunks_.at(cell).mesh,render::mat4{},{1,1,1,1},render::kDrawNoCastShadow);
    // A stale chunk can contain harvested plants or newly promoted detail.
    // Never draw it while a rebuild is pending. Draw bounded, current-tick
    // tangent proxies using the already resident primitive instead.
    size_t pendingProxies=0;
    constexpr size_t maxPendingProxies=2048;
    for(const auto cell:pendingCells){
        for(const auto& row:requested.at(cell).items()){
            if(pendingProxies>=maxPendingProxies)break;
            const auto p=studioForestVec(row["position"]),up=studioForestVec(row["up"]),east=studioForestVec(row["east"]);
            const auto size=row.getInt("sizePermille");
            if(!p||!up||!east||size<=0||size>1000)continue;
            const auto frame=studioForestFrame(*p,*up,*east);if(!frame)continue;
            const float h=flora*float(size)*.001f*(row.getBool("shrub")?1.5f:6.f);
            const float cover=float(std::clamp<int64_t>(row.getInt("foliagePermille"),0,1000))*.001f;
            const float w=h*(.035f+.24f*cover);
            const render::float4 color=cover>0.f?render::float4{.13f,.31f,.10f,1}:render::float4{.27f,.15f,.08f,1};
            renderer_.drawMesh(cube_,*frame*render::mat4::translate({0,h*.5f,0})*render::mat4::scale({w*2,h,w*2}),color,render::kDrawNoCastShadow);
            ++pendingProxies;
        }
        if(pendingProxies>=maxPendingProxies)break;
    }
    lightingStatus_+=statusText("chunks",{{"drawn",drawn},{"resident",drawCells.size()},{"asked",requested.size()},{"temporary",pendingProxies},
        {"beside",frustumRejected},{"behind",horizonRejected},{"over",budgetRejected},{"kib",residentBytes/1024},{"pending",pending}});
}
void StudioScene::drawLivePlanetForestMeshes(const editor::MapDoc& doc,const std::string& projectPath,int width,int height){
    if(!planetForestLiveCurrent(doc,projectPath)||planetForestModelProject_!=projectPath||
       !(planetForestModelCatalog_==doc.data.worldExtra["terraweaveForest"]))return;
    const auto index=doc.data.findBody(planetPreview_->bodyId);
    if(index<0)return;
    const auto& scale=doc.data.bodies[size_t(index)].meta["visual"]["flora"]["scale"];
    const float flora=scale.isNumber()?std::clamp(float(scale.toDouble()),.001f,10.f):.06f;
    const auto now=clockNow();
    const std::string identity=planetLiveProject_+"\n"+planetLivePath_+"\n"+planetPreview_->bodyId+"\n"+
        planetLiveSnapshot_.getStr("epoch")+"\n"+std::to_string(planetLiveRevision_);
    const bool first=planetForestBlendIdentity_!=identity||planetForestBlendTime_==std::chrono::steady_clock::time_point{}||
        now-planetForestBlendTime_>std::chrono::seconds(1);
    if(first){planetForestDetailWeights_.clear();planetForestBlendIdentity_=identity;}
    const float dt=first?0.f:std::clamp(std::chrono::duration<float>(now-planetForestBlendTime_).count(),0.f,.1f);
    planetForestBlendTime_=now;
    const auto visualId=[](const Json& row){return ForestVisualId{row.getInt("species"),row.getStr("key")};};
    const auto standing=[&](const Json& row){
        return row.getStr("body")==planetPreview_->bodyId&&!row.getBool("spent")&&!row.getBool("physical")&&
            !row.getBool("fallen")&&!row.getBool("harvested")&&row.getStr("habit")!="grass";
    };
    const auto proxyRow=[](const Json& row){
        Json proxy=Json::object();
        for(const char* key:{"cell","species","key","position","up","east","sizePermille","foliagePermille"})proxy.set(key,row[key]);
        proxy.set("shrub",Json::fromBool(row.getStr("habit")=="shrub"));return proxy;
    };
    // Shared unit silhouette. Transitional draws do not rebuild the cell mesh
    // each frame and do not retain any previous ECS pose or retirement state.
    if(!planetForestBlendProxy_.vb.valid()&&device_->waitForResourceIdle()){
        render::MeshBuilder mesh;
        for(const auto side:{render::float3{1,0,0},render::float3{0,0,1}}){
            const auto n=render::normalize(render::cross(side,render::float3{0,1,0}));
            const auto b=uint32_t(mesh.vertexCount());const auto c=render::rgba(255,255,255);
            mesh.addVertex(side*(-1.f),n,c);mesh.addVertex(side,n,c);mesh.addVertex({0,1,0},n,c);
            mesh.addTriangle(b,b+1,b+2);mesh.addTriangle(b+2,b+1,b);
        }
        auto next=mesh.upload(*device_);
        if(next.vb.valid()&&next.ib.valid())planetForestBlendProxy_=next;
        else{if(next.vb.valid())device_->destroyBuffer(next.vb);if(next.ib.valid())device_->destroyBuffer(next.ib);}
    }
    const bool canBlend=planetForestBlendProxy_.vb.valid()&&planetForestBlendProxy_.ib.valid();
    Json far=Json::array(),detail=Json::array();
    std::map<ForestVisualId,float> nextWeights;
    std::vector<std::pair<Json,float>> fadingProxies;
    constexpr size_t maxTransitions=256;
    constexpr float blendSeconds=.30f;
    const auto weight=[&](const ForestVisualId& id,float target){
        const auto it=planetForestDetailWeights_.find(id);
        const float previous=it==planetForestDetailWeights_.end()?0.f:it->second;
        if(first||!canBlend||fadingProxies.size()>=maxTransitions)return target;
        return previous+std::clamp(target-previous,-dt/blendSeconds,dt/blendSeconds);
    };
    size_t fallback=0;
    for(const auto& row:planetLiveSnapshot_["forest"]["plants"].items()){
        if(!standing(row)){detail.push(row);continue;}
        const auto id=visualId(row);
        if(!planetForestModels_.count(uint32_t(id.first))){far.push(proxyRow(row));++fallback;continue;}
        const float w=weight(id,1.f);nextWeights.emplace(id,w);
        if(w<.999f){fadingProxies.emplace_back(proxyRow(row),1.f-w);}
        detail.push(row);
    }
    for(const auto& row:planetLiveSnapshot_["forest"]["farPlants"].items()){
        const auto id=visualId(row);
        const float w=planetForestModels_.count(uint32_t(id.first))?weight(id,0.f):0.f;
        if(w<=.001f){far.push(row);continue;}
        nextWeights.emplace(id,w);
        fadingProxies.emplace_back(row,1.f-w);
        Json outgoing=row;
        outgoing.set("body",Json::string(planetPreview_->bodyId));
        outgoing.set("habit",Json::string(row.getBool("shrub")?"shrub":"tree"));
        outgoing.set("dead",Json::fromBool(row.getInt("foliagePermille")==0));
        detail.push(std::move(outgoing));
    }
    planetForestDetailWeights_=std::move(nextWeights);
    drawPlanetForestFarChunks(far,flora,width,height);
    for(const auto& [row,opacity]:fadingProxies){
        if(opacity<=.001f)continue;
        const auto p=studioForestVec(row["position"]),up=studioForestVec(row["up"]),east=studioForestVec(row["east"]);
        const auto size=row.getInt("sizePermille");if(!p||!up||!east||size<=0||size>1000)continue;
        const auto frame=studioForestFrame(*p,*up,*east);if(!frame)continue;
        const float h=flora*float(size)*.001f*(row.getBool("shrub")?1.5f:6.f);
        const float cover=float(std::clamp<int64_t>(row.getInt("foliagePermille"),0,1000))*.001f;
        const float w=h*(.035f+.24f*cover);
        const render::float4 color=cover>0.f?render::float4{.13f,.31f,.10f,opacity}:render::float4{.27f,.15f,.08f,opacity};
        renderer_.drawMesh(planetForestBlendProxy_,*frame*render::mat4::scale({w,h,w}),color,render::kDrawNoCastShadow);
    }
    static const std::vector<uint8_t> barkOnly{1,0};
    planetForestSeasonMaterials_.clear();
    const auto tick=uint64_t(planetLiveSnapshot_["forest"].getInt("tick",0));
    size_t rendered=0,missing=0;
    for(const auto& row:detail.items()){
        if(row.getStr("body")!=planetPreview_->bodyId||row.getBool("spent"))continue;
        if(row.getBool("physical")){
            const auto& cap=row["capsule"];
            const auto center=studioForestVec(cap["center"]),axis=studioForestVec(cap["axis"]);
            const float radius=float(cap["radius"].toDouble()),half=float(cap["halfHeight"].toDouble());
            const auto species=uint32_t(row.getInt("species"));
            if(!center||!axis||radius<=0||radius>1000||half<=0||half>1000){++missing;continue;}
            const auto right=studioForestVec(cap["right"]);
            const auto frame=studioForestFrame(*center,*axis,right.value_or(std::abs(axis->y)<.9f?render::float3{0,1,0}:render::float3{1,0,0}));
            if(!frame){++missing;continue;}
            const auto trunk=planetForestOverlays_.arborTrunks.find(species);
            const auto prototype=planetForestModels_.find(species);
            if(trunk!=planetForestOverlays_.arborTrunks.end()&&prototype!=planetForestModels_.end()&&right){
                render::ModelDraw draw;
                draw.model=prototype->second.get();
                draw.materialMask=&barkOnly;
                draw.world=studioFallenArborTransform(*frame,trunk->second,radius,half);
                renderer_.drawModel(draw);++rendered;continue;
            }
            const auto log=planetForestLogModels_.find(species);
            if(log==planetForestLogModels_.end()){++missing;continue;}
            // Explicit capsule recipes have no associated structural branches.
            render::ModelDraw draw;draw.model=log->second.get();
            draw.world=*frame*render::mat4::scale({radius*2,(half+radius)*2,radius*2});
            renderer_.drawModel(draw);++rendered;continue;
        }
        if(row.getBool("fallen")||row.getBool("harvested"))continue;
        const auto origin=studioForestVec(row["position"]),up=studioForestVec(row["up"]),east=studioForestVec(row["east"]);
        const auto size=row.getInt("sizePermille",-1);
        if(!origin||!up||!east||size<=0||size>1000){++missing;continue;}
        const auto frame=studioForestFrame(*origin,*up,*east);
        if(!frame){++missing;continue;}
        const auto id=uint32_t(row.getInt("species"));
        if(row.getStr("habit")=="grass"){
            if(row.getBool("dead"))continue;
            const auto clump=planetForestModels_.find(0);
            if(clump==planetForestModels_.end()){++missing;continue;}
            const float scale=flora*float(size)*.001f;
            render::ModelDraw draw;draw.model=clump->second.get();
            draw.world=*frame*render::mat4::scale({scale,scale,scale});
            draw.tint=terraweave::grassClumpTint(float(row.getInt("foliagePermille"))*.001f);
            renderer_.drawModel(draw);++rendered;continue;
        }
        const bool shrub=row.getStr("habit")=="shrub";
        const float factor=flora*float(size)*.001f*(shrub?.25f:1.f);
        const auto model=planetForestModels_.find(id);
        if(model!=planetForestModels_.end()){
            render::ModelDraw draw;draw.model=model->second.get();
            draw.world=*frame*render::mat4::scale({factor,factor,factor});
            const auto transition=planetForestDetailWeights_.find(visualId(row));
            if(transition!=planetForestDetailWeights_.end()&&transition->second<.999f){
                draw.tint.w=transition->second;draw.flags|=render::kDrawKeepShadow;
            }
            if(draw.tint.w<=.001f)continue;
            const auto foliage=std::clamp<int64_t>(row.getInt("foliagePermille",0),0,1000);
            int season=10;
            if(row["seasonPermille"].isNumber())season=int(std::clamp<int64_t>((row.getInt("seasonPermille")+1000)*10/2000,0,10));
            const bool evergreen=planetForestEvergreen_.count(id)&&planetForestEvergreen_.at(id);
            // Preview mapping of the actual PHYSIS seasonal signal, not an
            // independent climate or calendar. Quantized materials shared per species.
            const int cover=int((foliage*(evergreen?1000:season*100)+99999)/100000);
            if(row.getBool("dead")||cover==0)draw.materialMask=&barkOnly;
            if((season<10||cover<10)&&model->second->materials.size()>1){
                const auto materialKey=std::make_tuple(id,season,cover);
                auto it=planetForestSeasonMaterials_.find(materialKey);
                if(it==planetForestSeasonMaterials_.end()){
                    auto materials=model->second->materials;
                    const float cold=1.f-float(season)*.1f;
                    auto& leaf=materials[1];
                    if(evergreen){leaf.baseColor.x*=1.f-.10f*cold;leaf.baseColor.y*=1.f-.20f*cold;}
                    else{leaf.baseColor.x=std::min(1.f,leaf.baseColor.x*(1.f+.65f*cold));leaf.baseColor.y*=1.f-.58f*cold;leaf.baseColor.z*=1.f-.65f*cold;}
                    // Same partial-coverage policy as ArborForestAdapter: alpha fade,
                    // not opaque summer shadows. Fully bare trees skip the leaf primitive.
                    if(cover>0&&cover<10){leaf.baseColor.w*=float(cover)*.1f;leaf.alpha=render::AlphaMode::Blend;leaf.transparent=true;leaf.castShadow=false;}
                    it=planetForestSeasonMaterials_.emplace(materialKey,std::move(materials)).first;
                }
                draw.materials=&it->second;
            }
            // WindRig uses model-local displacement. The snapshot already
            // projects PHYSIS into this tree's tangent frame (metres/sec).
            render::wind::WindDrawParams wind;
            if(!row.getBool("dead")&&row["windLocal"].isArray()&&row["windLocal"].size()==2){
                const auto& v=row["windLocal"].items();
                wind.windX=float(v[0].toDouble())*.035f;
                wind.windZ=float(v[1].toDouble())*.035f;
                const auto key=std::stoull(row.getStr("key","0"));
                constexpr double tau=6.283185307179586;
                wind.phase=float(std::fmod(tau*double(tick%7680)/120.+double(key%1000)*.001*tau,tau*64.));
                wind.gust=0.f; // actual local PHYSIS gust already included
            }
            draw.useVertexParameters=true;draw.vertexParameters=render::wind::windRigVertexParameters(wind);
            draw.maxVertexOffsetMetres=std::max(.01f,render::wind::windRigMaxOffsetMetres(wind)*factor);
            renderer_.drawModel(draw);++rendered;
        }else ++missing;
        if(const auto tier=studioForestRootTier(row);tier){
            const auto root=planetForestRootModels_.find({id,shrub,tier});
            if(root!=planetForestRootModels_.end()){
                render::ModelDraw draw;draw.model=root->second.get();
                // Root support dimensions are actual metres, not flora visual scale.
                draw.world=*frame;renderer_.drawModel(draw);
            }else ++missing;
        }
    }
    lightingStatus_+=statusText("plants",{{"simple",fallback},{"fading",fadingProxies.size()},{"drawn",rendered},{"missing",missing}});
}
