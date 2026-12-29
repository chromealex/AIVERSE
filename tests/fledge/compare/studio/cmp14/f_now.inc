namespace {
std::optional<render::float3> studioForestVec(const Json& value){
    if(!value.isArray()||value.size()!=3)return {};
    const auto& a=value.items();
    render::float3 v{float(a[0].toDouble(NAN)),float(a[1].toDouble(NAN)),float(a[2].toDouble(NAN))};
    if(!std::isfinite(v.x)||!std::isfinite(v.y)||!std::isfinite(v.z))return {};
    return v;
}
std::optional<render::mat4> studioForestFrame(render::float3 origin,render::float3 up,render::float3 east){
    const fledge::LivingPlant plant{origin,up,east,1000,1000,0,2};
    const auto shape=fledge::forestShapes({&plant,1},1.f)[0];
    if(!shape.seen)return {};
    return shape.frame(origin,{1,1,1});
}
fledge::LivingPlant studioForestPlant(const Json& row,bool shrub){
    const auto small=[&](const char* key){return int32_t(std::clamp<int64_t>(row.getInt(key),-1,1001));};
    const auto at=studioForestVec(row["position"]),up=studioForestVec(row["up"]),east=studioForestVec(row["east"]);
    return {at.value_or(render::float3{}),up.value_or(render::float3{}),east.value_or(render::float3{}),
        small("sizePermille"),small("foliagePermille"),shrub,at?(up&&east?2:1):0};
}
render::float4 studioForestColor(bool leafy,float opacity){
    return leafy?render::float4{.13f,.31f,.10f,opacity}:render::float4{.27f,.15f,.08f,opacity};
}
uint32_t studioForestRootTier(const Json& row){
    if(!row.getBool("visibleRoots"))return 0;
    return fledge::forestRoots(row.getInt("rootDepthCm"),row.getInt("exposedCm"));
}
}
void StudioScene::drawPlanetForestFarChunks(std::vector<ForestFarPlant> rows,float flora,int width,int height){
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
    // The same order of plants every time, so that a chunk is not made again for nothing.
    std::erase_if(rows,[](const auto& row){return row.cell<0;});
    std::sort(rows.begin(),rows.end(),[](const auto& a,const auto& b){return std::tie(a.cell,a.species,a.key)<std::tie(b.cell,b.species,b.key);});
    std::vector<fledge::LivingPlant> plants;
    std::vector<fledge::LivingChunk> chunks;
    std::vector<int64_t> cells;
    for(const auto& row:rows){
        if(cells.empty()||cells.back()!=row.cell){
            cells.push_back(row.cell);
            chunks.push_back({int32_t(plants.size()),0,planetForestFarChunks_.count(row.cell)>0});
        }
        plants.push_back(row.plant);++chunks.back().count;
    }
    const auto plantsOf=[&](const fledge::LivingChunk& c){return std::span<const fledge::LivingPlant>(plants).subspan(size_t(c.first),size_t(c.count));};
    // Each plant is six vertices and twelve indices; some more for each chunk.
    render::MeshBuilder layout;
    const auto order=fledge::forestPlan(viewCamera(),float(std::max(1,width))/float(std::max(1,height)),
        planetLiveTerrainVisible_?planetLiveOccluderRadius_:planetAuthoredOccluderRadius_,plants,chunks,flora,
        int(6*sizeof(layout.vertices()[0])+12*sizeof(uint32_t)),4096);
    constexpr size_t gpuBudget=64u*1024u*1024u;
    std::set<int64_t> resident;
    size_t frustumRejected=0,horizonRejected=0,budgetRejected=0;
    for(const auto& pick:order)switch(pick.state){
        case fledge::LivingChunkState::Stays:resident.insert(cells[size_t(pick.chunk)]);break;
        case fledge::LivingChunkState::Over:++budgetRejected;break;
        case fledge::LivingChunkState::Beside:++frustumRejected;break;
        case fledge::LivingChunkState::Behind:++horizonRejected;break;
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
    std::vector<int64_t> drawCells;
    std::vector<fledge::LivingChunk> pendingChunks;
    for(const auto& candidate:order){
        if(candidate.state!=fledge::LivingChunkState::Stays)continue;
        const auto cell=cells[size_t(candidate.chunk)];
        const auto& asked=chunks[size_t(candidate.chunk)];
        const auto chunkPlants=plantsOf(asked);
        const auto bytes=size_t(candidate.bytes);
        auto found=planetForestFarChunks_.find(cell);
        const auto same=[&](const std::vector<fledge::LivingPlant>& old){
            return old.size()==chunkPlants.size()&&!std::memcmp(old.data(),chunkPlants.data(),chunkPlants.size_bytes());
        };
        if(found==planetForestFarChunks_.end()||!same(found->second.plants)||found->second.scale!=flora){
            if(uploads>=maxUploadsPerFrame||!acquireIdle()){++pending;pendingChunks.push_back(asked);continue;}
            // Prefer allocating the replacement before releasing the old mesh.
            if(bytes>gpuBudget-std::min(gpuBudget,residentBytes)){
                // If temporary double allocation cannot fit, free only this
                // obsolete mesh and use the current-tick fallback until retry.
                if(found!=planetForestFarChunks_.end()){
                    if(found->second.mesh.vb.valid())device_->destroyBuffer(found->second.mesh.vb);
                    if(found->second.mesh.ib.valid())device_->destroyBuffer(found->second.mesh.ib);
                    residentBytes-=found->second.bytes;planetForestFarChunks_.erase(found);
                }
                if(bytes>gpuBudget-std::min(gpuBudget,residentBytes)){++pending;pendingChunks.push_back(asked);continue;}
            }
            render::MeshBuilder builder;
            // Two crossed triangles for each plant, seen from both sides.
            const auto corners=fledge::forestCorners(chunkPlants,flora);
            for(size_t i=0;i+2<corners.size();i+=3){
                const auto first=uint32_t(builder.vertexCount());
                for(size_t k=i;k<i+3;++k)
                    builder.addVertex(corners[k].at,corners[k].facing,corners[k].leafy?render::rgba(55,105,48):render::rgba(100,72,48));
                builder.addTriangle(first,first+1,first+2);builder.addTriangle(first+2,first+1,first);
            }
            ++uploads;
            if(builder.vertexCount()==0)continue;
            auto next=builder.upload(*device_);
            if(!next.vb.valid()||!next.ib.valid()){
                if(next.vb.valid())device_->destroyBuffer(next.vb);
                if(next.ib.valid())device_->destroyBuffer(next.ib);
                ++pending;pendingChunks.push_back(asked);continue;
            }
            auto& chunk=planetForestFarChunks_[cell];
            if(chunk.mesh.vb.valid())device_->destroyBuffer(chunk.mesh.vb);
            if(chunk.mesh.ib.valid())device_->destroyBuffer(chunk.mesh.ib);
            residentBytes-=chunk.bytes;chunk.mesh=next;chunk.plants.assign(chunkPlants.begin(),chunkPlants.end());chunk.scale=flora;chunk.bytes=bytes;residentBytes+=chunk.bytes;
            found=planetForestFarChunks_.find(cell);
        }
        if(found!=planetForestFarChunks_.end()&&found->second.mesh.vb.valid()&&found->second.mesh.ib.valid()){
            drawCells.push_back(cell);
            drawn+=chunkPlants.size();
        }
    }
    // Do not destroy or upload a chunk after submitting a draw for it.
    for(const auto cell:drawCells)renderer_.drawMesh(planetForestFarChunks_.at(cell).mesh,render::mat4{},{1,1,1,1},render::kDrawNoCastShadow);
    // A stale chunk can contain harvested plants or newly promoted detail.
    // Never draw it while a rebuild is pending. Draw bounded, current-tick
    // tangent proxies using the already resident primitive instead.
    size_t pendingProxies=0;
    constexpr size_t maxPendingProxies=2048;
    for(const auto& asked:pendingChunks){
        if(pendingProxies>=maxPendingProxies)break;
        const auto chunkPlants=plantsOf(asked);
        const auto shapes=fledge::forestShapes(chunkPlants,flora);
        for(size_t i=0;i<shapes.size()&&pendingProxies<maxPendingProxies;++i){
            const auto& shape=shapes[i];if(!shape.seen)continue;
            renderer_.drawMesh(cube_,shape.frame(chunkPlants[i].at+shape.up*(shape.h*.5f),{shape.w*2,shape.h,shape.w*2}),
                studioForestColor(shape.leafy,1),render::kDrawNoCastShadow);
            ++pendingProxies;
        }
    }
    lightingStatus_+=statusText("chunks",{{"drawn",drawn},{"resident",drawCells.size()},{"asked",cells.size()},{"temporary",pendingProxies},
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
    const auto farPlant=[](const Json& row,bool shrub){
        return ForestFarPlant{row.getInt("cell",-1),row.getInt("species"),row.getStr("key"),studioForestPlant(row,shrub)};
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
    std::vector<ForestFarPlant> far;
    Json detail=Json::array();
    std::map<ForestVisualId,float> nextWeights;
    std::vector<fledge::LivingPlant> fadingPlants;
    std::vector<float> fadingOpacity;
    constexpr int maxTransitions=256;
    constexpr float blendSeconds=.30f;
    std::vector<fledge::LivingFade> fades;
    std::vector<std::pair<const Json*,bool>> fadeRows; // the row; does the plant stand
    const auto fade=[&](const Json& row,bool isFar,bool stands){
        const auto it=planetForestDetailWeights_.find(visualId(row));
        fades.push_back({it==planetForestDetailWeights_.end()?0.f:it->second,isFar,stands&&planetForestModels_.count(uint32_t(row.getInt("species")))>0});
        fadeRows.push_back({&row,stands});
    };
    for(const auto& row:planetLiveSnapshot_["forest"]["plants"].items())fade(row,false,standing(row));
    for(const auto& row:planetLiveSnapshot_["forest"]["farPlants"].items())fade(row,true,true);
    const auto weights=fledge::forestFades(fades,dt/blendSeconds,first||!canBlend,maxTransitions);
    size_t fallback=0;
    for(size_t i=0;i<fades.size();++i){
        const Json& row=*fadeRows[i].first;
        if(!fadeRows[i].second){detail.push(row);continue;}
        const float w=weights[i];
        const bool shrub=fades[i].far?row.getBool("shrub"):row.getStr("habit")=="shrub";
        if(!fades[i].known||(fades[i].far&&w<=.001f)){
            far.push_back(farPlant(row,shrub));fallback+=!fades[i].far;continue;
        }
        nextWeights.emplace(visualId(row),w);
        if(fades[i].far||w<.999f){fadingPlants.push_back(studioForestPlant(row,shrub));fadingOpacity.push_back(1.f-w);}
        if(!fades[i].far){detail.push(row);continue;}
        Json outgoing=row;
        outgoing.set("body",Json::string(planetPreview_->bodyId));
        outgoing.set("habit",Json::string(shrub?"shrub":"tree"));
        outgoing.set("dead",Json::fromBool(row.getInt("foliagePermille")==0));
        detail.push(std::move(outgoing));
    }
    planetForestDetailWeights_=std::move(nextWeights);
    drawPlanetForestFarChunks(std::move(far),flora,width,height);
    const auto fadingShapes=fledge::forestShapes(fadingPlants,flora);
    for(size_t i=0;i<fadingShapes.size();++i){
        const auto& shape=fadingShapes[i];
        if(!shape.seen||fadingOpacity[i]<=.001f)continue;
        renderer_.drawMesh(planetForestBlendProxy_,shape.frame(fadingPlants[i].at,{shape.w,shape.h,shape.w}),
            studioForestColor(shape.leafy,fadingOpacity[i]),render::kDrawNoCastShadow);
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
            fledge::LivingTrunk lying{*center,*axis,right.value_or(render::float3{}),radius,half,right.has_value(),0,0};
            if(!fledge::forestTrunk(lying)){++missing;continue;}
            const auto trunk=planetForestOverlays_.arborTrunks.find(species);
            const auto prototype=planetForestModels_.find(species);
            if(trunk!=planetForestOverlays_.arborTrunks.end()&&prototype!=planetForestModels_.end()&&right){
                render::ModelDraw draw;
                draw.model=prototype->second.get();
                draw.materialMask=&barkOnly;
                lying.trunkRadius=int32_t(trunk->second.radiusCm);lying.trunkHeight=int32_t(trunk->second.heightCm);
                draw.world=*fledge::forestTrunk(lying);
                renderer_.drawModel(draw);++rendered;continue;
            }
            const auto log=planetForestLogModels_.find(species);
            if(log==planetForestLogModels_.end()){++missing;continue;}
            // Explicit capsule recipes have no associated structural branches.
            render::ModelDraw draw;draw.model=log->second.get();
            draw.world=*fledge::forestTrunk(lying);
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
            const bool evergreen=planetForestEvergreen_.count(id)&&planetForestEvergreen_.at(id);
            // Preview mapping of the actual PHYSIS seasonal signal, not an
            // independent climate or calendar. Quantized materials shared per species.
            const auto look=fledge::forestSeason(row.getInt("foliagePermille",0),
                row["seasonPermille"].isNumber()?std::optional(row.getInt("seasonPermille")):std::nullopt,evergreen);
            const int season=look.season,cover=look.cover;
            if(row.getBool("dead")||cover==0)draw.materialMask=&barkOnly;
            if((season<10||cover<10)&&model->second->materials.size()>1){
                const auto materialKey=std::make_tuple(id,season,cover);
                auto it=planetForestSeasonMaterials_.find(materialKey);
                if(it==planetForestSeasonMaterials_.end()){
                    auto materials=model->second->materials;
                    auto& leaf=materials[1];
                    leaf.baseColor=fledge::forestLeaves(leaf.baseColor,look,evergreen);
                    // Leaves with holes between them let the light through; a bare tree draws no leaves at all.
                    if(cover>0&&cover<10){leaf.alpha=render::AlphaMode::Blend;leaf.transparent=true;leaf.castShadow=false;}
                    it=planetForestSeasonMaterials_.emplace(materialKey,std::move(materials)).first;
                }
                draw.materials=&it->second;
            }
            // WindRig uses model-local displacement. The snapshot already
            // projects PHYSIS into this tree's tangent frame (metres/sec).
            render::wind::WindDrawParams wind;
            if(!row.getBool("dead")&&row["windLocal"].isArray()&&row["windLocal"].size()==2){
                const auto& v=row["windLocal"].items();
                const auto sway=fledge::forestSway(v[0].toDouble(),v[1].toDouble(),tick,std::stoull(row.getStr("key","0")));
                wind.windX=sway.x;wind.windZ=sway.z;wind.phase=sway.phase;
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
    lightingStatus_+=statusText("plants",{{"simple",fallback},{"fading",fadingPlants.size()},{"drawn",rendered},{"missing",missing}});
}
