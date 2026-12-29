static bool scalableEvolveRegion(const editor::DocEntity& entity) {
    const auto& components = entity.extra["components"];
    return components["EvolveRegion"].isObject() &&
           lib::worldprocess::extended::validate("EvolveArea",components["EvolveArea"]);
}

struct S : Base {
Json brush(const Json& params){Json reply=Json::object();
            auto next=brush_;auto& b=next;
            static const std::set<std::string> kinds={"sparse","terrain","paint","tiles","region","field","objects","scatter","road","river","caverns"};
            static const std::set<std::string> ops={"set","raise","lower","smooth","flatten","noise","erode","stamp"};
            static const std::set<std::string> modes={"set","add","max","erase"};
            auto number=[&](const char* k,double lo,double hi){const double v=params[k].toDouble();
                if(!params[k].isNumber()||!std::isfinite(v)||v<lo||v>hi)throw std::runtime_error(std::string(k)+" must be "+std::to_string(lo)+".."+std::to_string(hi));return v;};
            auto text=[&](const char* k){const std::string v=params.getStr(k);if(v.size()>128)throw std::runtime_error(std::string(k)+" is too long");return v;};
            if (params.has("kind")) { const std::string k=params.getStr("kind"); if(!kinds.count(k))throw std::runtime_error("Unknown brush tool"); b.kind=k; }
            if(params.has("sparseMode")){
                const auto mode=params.getStr("sparseMode");
                if(mode!="create" && mode!="raise" && mode!="lower")throw std::runtime_error("Unknown sparse terrain operation");
                b.sparseMode=mode;
            }
            if(params.has("chunkMetres") || params.has("depthCm")){
                auto integer=[&](const char* key,int lo,int hi){
                    const double value=number(key,lo,hi);
                    if(value!=std::floor(value))throw std::runtime_error(std::string(key)+" requires a whole number");
                    return int(value);
                };
                if(params.has("chunkMetres"))b.chunkMetres=integer("chunkMetres",16,1024);
                if(params.has("depthCm"))b.depthCm=integer("depthCm",1,20000);
            }
            if (params.has("op")) { const std::string op=params.getStr("op"); if(!ops.count(op))throw std::runtime_error("Unknown brush op"); b.op=op; }
            if(params.has("terrainGrid")){
                const auto grid=params.getStr("terrainGrid");
                if(grid!="auto" && grid!="base" && grid!="detail")throw std::runtime_error("Unknown terrain grid");
                b.terrainGrid=grid;
            }
            if(b.kind=="terrain" && b.terrainGrid=="base" && (b.op=="stamp" || b.op=="erode"))
                throw std::runtime_error("Stamp and erosion require the detail grid");
            if(params.has("targetHeight"))b.targetHeight=number("targetHeight",-2048,2047.9375);
            if(params.has("pickHeight")){
                if(params["pickHeight"].type()!=Json::Type::Bool)throw std::runtime_error("Invalid height picker flag");
                b.pickHeight=params.getBool("pickHeight");
            }
            if (params.has("radius")) b.radius=number("radius",0.25,64);
            if (params.has("strength")) {
                if (b.kind=="terrain" && b.op=="stamp") b.stampHeight=number("strength",-20,20);
                else b.strength=number("strength",0,20);
            }
            if (params.has("layer")) b.layer=int(number("layer",0,15));
            if (params.has("stamp")) {
                const auto name=params.getStr("stamp");
                if(name!="crater" && name!="mesa" && name!="dunes" && name!="rocks")throw std::runtime_error("Unknown terrain stamp");
                b.stamp=name;
            }
            if(params.has("angle")) b.angle=number("angle",0,360);
            if(params.has("hardness")) b.hardness=number("hardness",0,1);
            if(params.has("seed")) {
                const auto seed=number("seed",0,UINT32_MAX);
                if(seed!=std::floor(seed))throw std::runtime_error("Choose a whole stamp seed");
                b.seed=uint32_t(seed);
            }
            if (params.has("fixedTile")) {
                const double tile=number("fixedTile",-1,INT32_MAX);
                if(std::floor(tile)!=tile)throw std::runtime_error("Choose a whole atlas tile number");
                b.fixedTile=int(tile);
            }
            if (params.has("tile")) b.tile=text("tile");
            if (params.has("field")) b.field=text("field");
            if(params.has("regionBorders")){
                if(params["regionBorders"].type()!=Json::Type::Bool)throw std::runtime_error("Expected a border visibility flag");
                b.regionBorders=params.getBool("regionBorders");
            }
            if (params.has("regionLetter")) {
                const auto letter=params.getStr("regionLetter");
                if(letter.size()!=1 || (letter!="." && (letter[0]<'A' || letter[0]>'Z')))
                    throw std::runtime_error("Choose a region A–Z or erase");
                b.regionLetter=letter;
            }
            if (params.has("fieldPlayer")) {
                const double player=number("fieldPlayer",1,ws_.map.data.players.size());
                if(std::floor(player)!=player)throw std::runtime_error("Choose a whole player number");
                b.fieldPlayer=int(player);
            }
            if (params.has("fieldMode")) { const std::string m=params.getStr("fieldMode"); if(!modes.count(m))throw std::runtime_error("Unknown field mode"); b.fieldMode=m; }
            if (params.has("value")) b.value=number("value",INT32_MIN,INT32_MAX);
            if (params.has("type")) b.type=text("type");
            if (params.has("owner")) b.owner=int(number("owner",-1,16));
            if (params.has("count")) b.count=int(number("count",1,50));
            if (params.has("spread")) b.spread=number("spread",0,32);
            if (params.has("roadType")) b.roadType=text("roadType");
            if (params.has("width")) b.width=number("width",1,200);
            if(params.has("scatterTypes")){
                const auto& list=params["scatterTypes"];
                if(!list.isArray()||list.size()>32)throw std::runtime_error("scatterTypes: at most 32 object types");
                b.scatterTypes.clear();
                for(const auto& t:list.items()){
                    if(!t.isString()||t.str().empty()||t.str().size()>128)throw std::runtime_error("scatterTypes: type names");
                    if(ws_.project.rules.findType(t.str())<0)throw std::runtime_error("Unknown type '"+t.str()+"'");
                    b.scatterTypes.push_back(t.str());
                }
            }
            if(params.has("density"))b.density=number("density",0,400);
            if(params.has("spacing"))b.spacing=number("spacing",0,100);
            if(params.has("maxSlope"))b.maxSlope=number("maxSlope",0,90);
            if(params.has("minHeight"))b.minHeight=number("minHeight",-100000,100000);
            if(params.has("maxHeight"))b.maxHeight=number("maxHeight",-100000,100000);
            if(params.has("scaleMin"))b.scaleMin=number("scaleMin",.01,100);
            if(params.has("scaleMax"))b.scaleMax=number("scaleMax",.01,100);
            if(params.has("randomYaw")){if(params["randomYaw"].type()!=Json::Type::Bool)throw std::runtime_error("randomYaw is a flag");b.randomYaw=params.getBool("randomYaw");}
            if(params.has("scatterErase")){if(params["scatterErase"].type()!=Json::Type::Bool)throw std::runtime_error("scatterErase is a flag");b.scatterErase=params.getBool("scatterErase");}
            if(b.armed&&b.kind=="scatter"&&(ws_.map.data.worldSpace||ws_.map.data.planet()))
                throw std::runtime_error("The vegetation & objects brush requires a flat map");
            if(params.has("caveMode")){const auto mode=params.getStr("caveMode");if(mode!="carve"&&mode!="fill"&&mode!="shaft")throw std::runtime_error("Unknown cave brush mode");b.caveMode=mode;}
            if(params.has("caveY"))b.caveY=number("caveY",-10000000,10000000);
            if(params.has("caveSurface"))b.caveSurface=params.getBool("caveSurface");
            if(params.has("caveDepth"))b.caveDepth=number("caveDepth",.01,10000);
            if (params.has("armed")) b.armed=params.getBool("armed")&&!ws_.project.dir.empty();
            if(!b.armed || b.kind!="terrain" || b.op!="set")b.pickHeight=false;
            if(b.kind=="terrain" && ws_.map.data.planet() && (b.op=="erode" || b.op=="stamp")){
                if(params.has("op"))throw std::runtime_error("Erosion and stamps require a flat detail surface");
                b.op="raise";
            }
            if(b.armed && b.kind=="terrain" && (b.op=="stamp" || b.op=="set") && ws_.map.data.worldSpace && !ws_.map.data.planet())
                throw std::runtime_error("This terrain brush requires a flat heightmap");
            if(b.armed && b.kind=="region" && (ws_.map.data.worldSpace || ws_.map.data.planet()))
                throw std::runtime_error("Region painting requires a flat map");
            if(b.armed&&b.kind=="caverns"){
                if(params.getBool("armed",false)&&(params.getStr("expectedProject")!=ws_.project.dir||
                   !params["expectedMap"].isString()||params.getStr("expectedMap")!=(ws_.map.path.empty()?"":ws_.relative(ws_.map.path))))
                    throw std::runtime_error("Caverns brush project/map changed");
                bool paint=false,pick=false;
                for(const auto& op:ws_.ops()){paint|=op.name=="terraweave_caverns_paint";pick|=op.name=="terraweave_caverns_pick";}
                if(!paint||!pick)throw std::runtime_error("Caverns native backend unavailable");
                if(ws_.map.data.planet()){
                    (void)editor::planet_caves::read(ws_.map.data);
                    b.caveRegionId=editor::planet_caves::activeRegionId(ws_.map.data);
                }
                else if(b.caveMode=="shaft")throw std::runtime_error("Planetary chart required for shaft brush");
            }
            brush_=std::move(next);

return reply["result"];}
Json sceneBrushJson() const {
    const auto& b=brush_;
    Json o=Json::object();
    o.set("armed",Json::fromBool(b.armed));o.set("kind",str(b.kind));o.set("op",str(b.op));
    o.set("radius",Json::number(b.radius,3));o.set("strength",Json::number(b.kind=="terrain" && b.op=="stamp"?b.stampHeight:b.strength,3));
    const auto& sparse=ws_.map.data.extra["terraweaveSparse"];
    o.set("planet",Json::fromBool(ws_.map.data.planet()));
    if(b.kind=="paint"){
        game::TerrainLook look;
        game::applyTerrainLook(look,ws_.project.rulesJson["terrain"]);
        game::applyTerrainLook(look,ws_.project.manifest["terrain"]);
        Json names=Json::array();
        for(const auto& layer:look.layers)names.push(str(layer.id));
        o.set("layerNames",std::move(names));
    }
    o.set("terrainGrid",str(b.terrainGrid));
    o.set("detailScale",num(int64_t(ws_.map.data.detailScale)));
    o.set("targetHeight",Json::number(b.targetHeight,6));o.set("pickHeight",Json::fromBool(b.pickHeight));
    o.set("sparseMode",str(b.sparseMode));
    o.set("chunkMetres",num(sparse.getInt("chunkMetres",b.chunkMetres)));
    o.set("sparseChunks",num(int64_t(sparse["chunks"].size())));
    o.set("depthCm",num(int64_t(b.depthCm)));
    o.set("stamp",str(b.stamp));o.set("angle",Json::number(b.angle,2));
    o.set("hardness",Json::number(b.hardness,3));o.set("seed",num(int64_t(b.seed)));
    o.set("layer",num(int64_t(b.layer)));o.set("tile",str(b.tile));o.set("fixedTile",num(int64_t(b.fixedTile)));o.set("field",str(b.field));o.set("fieldMode",str(b.fieldMode));o.set("fieldPlayer",num(int64_t(b.fieldPlayer)));
    o.set("regionBorders",Json::fromBool(b.regionBorders));
    o.set("regionLetter",str(b.regionLetter));
    o.set("value",Json::number(b.value,3));o.set("type",str(b.type));o.set("owner",num(int64_t(b.owner)));
    o.set("count",num(int64_t(b.count)));o.set("spread",Json::number(b.spread,3));
    o.set("roadType",str(b.roadType));o.set("width",Json::number(b.width,3));
    {Json types=Json::array();for(const auto& t:b.scatterTypes)types.push(str(t));o.set("scatterTypes",std::move(types));}
    o.set("density",Json::number(b.density,3));o.set("spacing",Json::number(b.spacing,3));o.set("maxSlope",Json::number(b.maxSlope,2));
    o.set("minHeight",Json::number(b.minHeight,3));o.set("maxHeight",Json::number(b.maxHeight,3));
    o.set("scaleMin",Json::number(b.scaleMin,3));o.set("scaleMax",Json::number(b.scaleMax,3));
    o.set("randomYaw",Json::fromBool(b.randomYaw));o.set("scatterErase",Json::fromBool(b.scatterErase));
    o.set("caveMode",str(b.caveMode));o.set("caveY",Json::number(b.caveY,3));o.set("caveSurface",Json::fromBool(b.caveSurface));o.set("caveDepth",Json::number(b.caveDepth,3));
    return o;
}
Json resize(const Json& params){Json reply=Json::object();
            const auto& ids=params["entityIds"];
            const auto& numerator=params["scaleNumerator"];
            const auto& denominator=params["scaleDenominator"];
            const std::string pivot=params.getStr("pivot");
            const std::string axis=params.getStr("axis");
            if(!ids.isArray()||ids.size()<2||ids.size()>256||
               (pivot!="individual"&&pivot!="shared"&&pivot!="custom")||
               (axis!="x"&&axis!="z"&&axis!="both")||
               !numerator.isNumber()||!denominator.isNumber())
                throw std::runtime_error("Invalid EVOLVE group resize request");
            const int64_t n=numerator.integer(),d=denominator.integer();
            if(n<1||n>1000000||d<1||d>1000000||
               numerator.numberLiteral()!=std::to_string(n)||
               denominator.numberLiteral()!=std::to_string(d))
                throw std::runtime_error("Invalid EVOLVE group scale ratio");
            const auto& nzValue=params["scaleNumeratorZ"];
            const auto& dzValue=params["scaleDenominatorZ"];
            int64_t nz=axis=="both"?nzValue.integer(-1):n;
            int64_t dz=axis=="both"?dzValue.integer(-1):d;
            if(axis=="both"&&(!nzValue.isNumber()||!dzValue.isNumber()||
               nz<1||nz>1000000||dz<1||dz>1000000||
               nzValue.numberLiteral()!=std::to_string(nz)||
               dzValue.numberLiteral()!=std::to_string(dz)))
                throw std::runtime_error("Invalid EVOLVE Z scale ratio");
            const auto& pivotX=params["pivotXcm"];
            const auto& pivotZ=params["pivotZcm"];
            if(pivot=="custom"&&(!pivotX.isNumber()||!pivotZ.isNumber()||
               pivotX.numberLiteral()!=std::to_string(pivotX.integer())||
               pivotZ.numberLiteral()!=std::to_string(pivotZ.integer())||
               std::abs(pivotX.integer())>evolve::kAreaCoordinateCm||
               std::abs(pivotZ.integer())>evolve::kAreaCoordinateCm))
                throw std::runtime_error("Invalid custom EVOLVE pivot");
            std::set<std::string> seen;
            std::vector<std::pair<std::size_t,editor::DocEntity>> pending;

            // Shared pivot is the arithmetic mean of selected authored
            // area centers on the active axis, in integer centimetres.
            std::vector<std::int64_t> centersX,centersZ;
            for(const auto& idValue:ids.items()){
                if(!idValue.isString())throw std::runtime_error("Invalid EVOLVE ID");
                const auto id=idValue.str();
                if(id.rfind("entity:@",0)!=0||!seen.insert(id).second||
                   lockedIds().contains(id)||hiddenIds().contains(id))
                    throw std::runtime_error("Duplicate or locked EVOLVE entity");
                const int index=indexFor(id);
                auto candidate=ws_.map.data.entities[std::size_t(index)];
                Json area=candidate.extra["components"]["EvolveArea"];
                if(!scalableEvolveRegion(candidate))
                    throw std::runtime_error("Selected entity lacks valid EVOLVE area");
                if(!area.has("offsetXcm"))area.set("offsetXcm",Json::number(int64_t(0)));
                if(!area.has("offsetZcm"))area.set("offsetZcm",Json::number(int64_t(0)));
                centersX.push_back(std::llround(double(candidate.x)*100.)+
                                   area["offsetXcm"].integer());
                centersZ.push_back(std::llround(double(candidate.z)*100.)+
                                   area["offsetZcm"].integer());
                Json components=candidate.extra["components"];
                components.set("EvolveArea",std::move(area));
                candidate.extra.set("components",std::move(components));
                pending.emplace_back(std::size_t(index),std::move(candidate));
            }
            const std::int64_t sharedX=pivot=="custom"?pivotX.integer():fledge::middleOf(centersX);
            const std::int64_t sharedZ=pivot=="custom"?pivotZ.integer():fledge::middleOf(centersZ);
            for(std::size_t i=0;i<pending.size();++i){
                auto& candidate=pending[i].second;
                Json components=candidate.extra["components"];
                Json area=components["EvolveArea"];
                for(int dim=0;dim<2;++dim){
                    if(axis!="both"&&((axis=="x")!=(dim==0)))continue;
                    const bool x=dim==0;
                    const char* halfKey=x?"halfWidthCm":"halfDepthCm";
                    const char* offsetKey=x?"offsetXcm":"offsetZcm";
                    const auto scaleN=x?n:(axis=="both"?nz:n);
                    const auto scaleD=x?d:(axis=="both"?dz:d);
                    const auto half=area[halfKey].integer();
                    const auto oldCenter=x?centersX[i]:centersZ[i];
                    const auto pivotCenter=x?sharedX:sharedZ;
                    const auto transformed=fledge::scaledArea({oldCenter,half},{pivotCenter,scaleN,scaleD},pivot=="individual");
                    if(!transformed)
                        throw std::runtime_error("Invalid EVOLVE group scale");
                    const auto newHalf=transformed.half;
                    const auto nextCenter=transformed.center;
                    if(newHalf<50||newHalf>evolve::kAreaMaxHalfExtentCm)
                        throw std::runtime_error("EVOLVE group size outside bounds");
                    const std::int64_t origin=std::llround(double(x?candidate.x:candidate.z)*100.);
                    area.set(halfKey,Json::number(newHalf));
                    area.set(offsetKey,Json::number(nextCenter-origin));
                }
                if(!lib::worldprocess::extended::validate("EvolveArea",area))
                    throw std::runtime_error("Invalid resized EVOLVE area");
                const auto cx=std::llround(double(candidate.x)*100.)+area["offsetXcm"].integer();
                const auto cz=std::llround(double(candidate.z)*100.)+area["offsetZcm"].integer();
                if(!fledge::areaIsInside(cx,area["halfWidthCm"].integer())||
                   !fledge::areaIsInside(cz,area["halfDepthCm"].integer()))
                    throw std::runtime_error("EVOLVE resized area exceeds world bounds");
                components.set("EvolveArea",std::move(area));
                candidate.extra.set("components",std::move(components));
            }
            if(n!=d||(axis=="both"&&nz!=dz)){
                ws_.map.beginEdit();
                for(auto& entry:pending)
                    ws_.map.data.entities[entry.first]=std::move(entry.second);
                ws_.map.touched();
            }
            reply.set("result",Json::number(int64_t(pending.size())));

return reply["result"];}
Json move(const Json& params){Json reply=Json::object();
            // One validated, all-or-nothing MapDoc edit for selected regions.
            // The caller supplies stable map IDs, never transient ECS slots.
            const auto& ids=params["entityIds"];
            const std::string axis=params.getStr("axis");
            const auto& amount=params["deltaCm"];
            if(!ids.isArray()||ids.size()<2||ids.size()>256||
               (axis!="x"&&axis!="z")||!amount.isNumber())
                throw std::runtime_error("Invalid EVOLVE batch center request");
            const int64_t delta=amount.integer();
            if(amount.numberLiteral()!=std::to_string(delta)||
               delta < -2*evolve::kAreaCoordinateCm||
               delta > 2*evolve::kAreaCoordinateCm)
                throw std::runtime_error("Invalid EVOLVE batch delta");
            std::vector<std::pair<std::size_t,editor::DocEntity>> pending;
            std::set<std::string> seen;
            const std::string key=axis=="x"?"offsetXcm":"offsetZcm";
            for(const auto& idValue:ids.items()){
                if(!idValue.isString())throw std::runtime_error("Invalid EVOLVE batch ID");
                const auto id=idValue.str();
                if(id.rfind("entity:@",0)!=0||!seen.insert(id).second||
                   lockedIds().contains(id)||hiddenIds().contains(id))
                    throw std::runtime_error("Duplicate, hidden or locked EVOLVE batch entity");
                const auto index=indexFor(id);
                auto candidate=ws_.map.data.entities[std::size_t(index)];
                Json area=candidate.extra["components"]["EvolveArea"];
                if(!lib::worldprocess::extended::validate("EvolveArea",area)||
                   !candidate.extra["components"]["EvolveRegion"].isObject())
                    throw std::runtime_error("Batch entity lacks valid EVOLVE region area");
                if(!area.has("offsetXcm"))area.set("offsetXcm",Json::number(int64_t(0)));
                if(!area.has("offsetZcm"))area.set("offsetZcm",Json::number(int64_t(0)));
                const auto old=area[key].integer();
                if((delta>0&&old>evolve::kAreaCoordinateCm-delta)||
                   (delta<0&&old< -evolve::kAreaCoordinateCm-delta))
                    throw std::runtime_error("EVOLVE batch offset outside bounds");
                area.set(key,Json::number(old+delta));
                if(!lib::worldprocess::extended::validate("EvolveArea",area))
                    throw std::runtime_error("Invalid EVOLVE batch area");
                const auto cx=std::llround(double(candidate.x)*100.)+
                              area["offsetXcm"].integer();
                const auto cz=std::llround(double(candidate.z)*100.)+
                              area["offsetZcm"].integer();
                if(!fledge::areaIsInside(cx,area["halfWidthCm"].integer())||
                   !fledge::areaIsInside(cz,area["halfDepthCm"].integer()))
                    throw std::runtime_error("EVOLVE batch world bounds exceeded");
                Json components=candidate.extra["components"];
                components.set("EvolveArea",std::move(area));
                candidate.extra.set("components",std::move(components));
                pending.emplace_back(std::size_t(index),std::move(candidate));
            }
            if(delta!=0){
                ws_.map.beginEdit();
                for(auto& entry:pending)
                    ws_.map.data.entities[entry.first]=std::move(entry.second);
                ws_.map.touched();
            }
            reply.set("result",Json::number(int64_t(pending.size())));

return reply["result"];}
Json areaSet(const Json& params){Json reply=Json::object();
            // Exactly one MapDoc Undo snapshot for one final gizmo release.
            // Runtime EVOLVE region bounds are not inferred from this visual radius.
            const std::string entityId=params.getStr("entityId");
            const std::string area=params.getStr("componentId");
            const std::string key=params.getStr("key");
            if(entityId.rfind("entity:@",0)!=0)
                throw std::runtime_error("World-process resize requires stable map ID");
            if(lockedIds().contains(entityId)||hiddenIds().contains(entityId))
                throw std::runtime_error("World-process resize requires an editable entity");
            const int index=indexFor(entityId);
            const auto& source=ws_.map.data.entities[size_t(index)];
            if(params.has("expectedRevision")&&
               (!params["expectedRevision"].isNumber()||params["expectedRevision"].integer(-1)!=int64_t(ws_.map.revision)))
                throw std::runtime_error("Stale world-process edit revision");
            if(area=="EvolveArea"&&key=="bounds"){
                if(!ws_.map.data.planet()||!source.at.isObject())
                    throw std::runtime_error("Atomic surface bounds require a planet entity");
                const auto& original=source.extra["components"]["EvolveArea"];
                if(!lib::worldprocess::extended::validate("EvolveArea",original))
                    throw std::runtime_error("EVOLVE spatial Area missing or malformed");
                const auto& values=params["value"];
                if(!values.isObject()||values.size()!=4)
                    throw std::runtime_error("Expected four EVOLVE bounds");
                Json next=original;
                for(const char* field:{"offsetXcm","offsetZcm","halfWidthCm","halfDepthCm"}){
                    const auto& v=values[field];
                    if(!v.isNumber()||v.numberLiteral()!=std::to_string(v.integer()))
                        throw std::runtime_error("Expected integer centimetres");
                    next.set(field,v);
                }
                if(!lib::worldprocess::extended::validate("EvolveArea",next))
                    throw std::runtime_error("Invalid EVOLVE surface bounds");
                const evolve::Area bounds{next["offsetXcm"].integer(),next["offsetZcm"].integer(),
                    next["halfWidthCm"].integer(),next["halfDepthCm"].integer(),next.getBool("enabled",true)};
                if(!evolve::valid(bounds))throw std::runtime_error("EVOLVE bounds outside coordinate budget");
                if(original!=next){
                    auto candidate=source;Json components=candidate.extra["components"];
                    components.set("EvolveArea",std::move(next));candidate.extra.set("components",std::move(components));
                    ws_.map.beginEdit();ws_.map.data.entities[size_t(index)]=std::move(candidate);ws_.map.touched();
                }
            }else if(area=="EvolveArea"&&(key=="halfWidthCm"||key=="halfDepthCm"||
                                    key=="offsetXcm"||key=="offsetZcm")){
                const Json& original=source.extra["components"]["EvolveArea"];
                if(!lib::worldprocess::extended::validate("EvolveArea",original))
                    throw std::runtime_error("EVOLVE spatial Area missing or malformed");
                const auto& value=params["value"];
                if(!value.isNumber())throw std::runtime_error("Expected EVOLVE integer centimetres");
                const int64_t extent=value.integer(-1);
                if(value.numberLiteral()!=std::to_string(extent))
                    throw std::runtime_error("Invalid EVOLVE integer value");
                Json next=original;
                if(!next.has("offsetXcm"))next.set("offsetXcm",Json::number(int64_t(0)));
                if(!next.has("offsetZcm"))next.set("offsetZcm",Json::number(int64_t(0)));
                const std::string side=params.getStr("edgeSide");
                if(!side.empty()){
                    if((key!="halfWidthCm"&&key!="halfDepthCm")||
                       (side!="positive"&&side!="negative"))
                        throw std::runtime_error("Invalid EVOLVE edge operation");
                    const bool xAxis=key=="halfWidthCm";
                    const char* centerKey=xAxis?"offsetXcm":"offsetZcm";
                    const int64_t center=next[centerKey].integer();
                    const int64_t half=next[key].integer();
                    const auto [newCenter,newHalf]=fledge::draggedArea({center,half},side=="positive"?1:-1,extent,false);
                    if(newCenter < -evolve::kAreaCoordinateCm ||
                       newCenter > evolve::kAreaCoordinateCm)
                        throw std::runtime_error("EVOLVE edge exceeds coordinate budget");
                    next.set(centerKey,Json::number(newCenter));
                    next.set(key,Json::number(newHalf));
                }else{
                    const bool offset=key=="offsetXcm"||key=="offsetZcm";
                    if(extent<(offset?-evolve::kAreaCoordinateCm:50)||
                       extent>(offset?evolve::kAreaCoordinateCm:evolve::kAreaMaxHalfExtentCm))
                        throw std::runtime_error("Invalid EVOLVE area value");
                    next.set(key,Json::number(extent));
                }
                if(!lib::worldprocess::extended::validate("EvolveArea",next))
                    throw std::runtime_error("Invalid EVOLVE area update");
                // Check ECS world limits against map position before mutation.
                // Full authoritative quantization is repeated by hydration.
                const auto worldX=ws_.map.data.planet()?0ll:std::llround(double(source.x)*100.);
                const auto worldZ=ws_.map.data.planet()?0ll:std::llround(double(source.z)*100.);
                const auto centerX=worldX+next["offsetXcm"].integer();
                const auto centerZ=worldZ+next["offsetZcm"].integer();
                const auto halfX=next["halfWidthCm"].integer();
                const auto halfZ=next["halfDepthCm"].integer();
                if(!fledge::areaIsInside(centerX,halfX)||
                   !fledge::areaIsInside(centerZ,halfZ))
                    throw std::runtime_error("EVOLVE area exceeds world coordinate budget");
                if(!(original==next)){
                    auto candidate=source;
                    Json components=candidate.extra["components"];
                    components.set("EvolveArea",std::move(next));
                    candidate.extra.set("components",std::move(components));
                    ws_.map.beginEdit();
                    ws_.map.data.entities[std::size_t(index)]=std::move(candidate);
                    ws_.map.touched();
                }
            }else if(area=="EvolveRegion"&&key=="radiusMetres"){
                if(!source.extra["components"]["EvolveRegion"].isObject())
                    throw std::runtime_error("EVOLVE region missing from map entity");
                if(!params["value"].isNumber())throw std::runtime_error("Expected numeric radius");
                const double radius=params["value"].toDouble();
                if(!std::isfinite(radius)||radius<.5||radius>500)
                    throw std::runtime_error("Invalid EVOLVE gizmo radius");
                auto candidate=source;
                Json meta=candidate.extra["worldProcessGizmo"];
                if(!meta.isObject())meta=Json::object();
                const Json next=Json::number(radius,3);
                if(!(meta["radiusMetres"]==next)){
                    meta.set("radiusMetres",next);
                    candidate.extra.set("worldProcessGizmo",std::move(meta));
                    ws_.map.beginEdit();
                    ws_.map.data.entities[std::size_t(index)]=std::move(candidate);
                    ws_.map.touched();
                }
}else throw std::runtime_error("Unsupported world-process gizmo edit");
return reply["result"];}
Json rulesDocument(const std::string& method,const Json& params){Json reply=Json::object();
            if (ws_.project.dir.empty()) throw std::runtime_error("Open a project first");
            const auto section=params.getStr("section");
            const bool simulation=section=="actorSimulation";
            const bool movement=section=="actorMovement";
            const bool actorSettings=simulation || movement;
            const bool loadout=section=="actorLoadout";
            if((actorSettings || loadout) && !ws_.project.actorSession())throw std::runtime_error("Open an actor project to edit actor settings.");
            if(!actorSettings && !loadout && section!="global"&&section!="document") throw std::runtime_error("Unknown rules section");
            const auto separate=[](const std::string& key){
                return key=="types"||key=="resources"||key=="techs"||key=="factions"||key=="triggers";
            };
            const bool weaponList=ws_.project.rulesJson["actor"]["weapons"].isArray();
            const auto readSection=[&](){
                if(loadout){
                    Json result=Json::object();
                    const char* field=weaponList?"weapons":"weapon";
                    result.set(field,ws_.project.rulesJson["actor"][field]);
                    return result;
                }
                if(actorSettings){
                    const auto config=actor::readConfig(ws_.project.rulesJson);
                    Json result=Json::object();
                    if(movement){
                        result.set("speed",Json::number(config.motor.speed));result.set("sprintSpeed",Json::number(config.motor.sprintSpeed));
                        return result;
                    }
                    result.set("tickRate",num(config.tickRate));result.set("snapshotRate",num(config.snapshotRate));
                    result.set("maxPlayers",num(config.maxPlayers));return result;
                }
                if(section=="document")return ws_.project.rulesJson;
                Json global=Json::object();
                for(const auto& [key,value]:ws_.project.rulesJson.members())
                    if(!separate(key))global.set(key,value);
                return global;
            };
            Json current=readSection();
            if(method=="studio.rulesDocumentSave"){
                if(params.getStr("projectPath")!=ws_.project.dir || params.getStr("original")!=current.dump())
                    throw std::runtime_error("The project or rules changed. Reload this section before saving.");
                const auto& edited=params["value"];
                if(!edited.isObject())throw std::runtime_error("Expected a rules object");
                Json candidate=edited;
                if(section=="global"){
                    for(const auto& [key,value]:edited.members())
                        if(separate(key))throw std::runtime_error("Edit "+key+" in the complete rules document");
                    for(const auto& [key,value]:ws_.project.rulesJson.members())
                        if(separate(key))candidate.set(key,value);
                }
                if(actorSettings){
                    Json patch=Json::object();
                    for(const auto& [key,value]:edited.members()){
                        if(!current.has(key)||!value.isNumber()||(simulation && value.toDouble()!=value.integer()))
                            throw std::runtime_error("Invalid actor setting: "+key);
                        if(value!=current[key])patch.set(key,value);
                    }
                    if(patch.has("maxPlayers") && patch.getInt("maxPlayers")<int64_t(ws_.map.data.extra["players"].size()))
                        throw std::runtime_error("Player limit is below the number of players in the open scene.");
                    candidate=std::move(patch);
                }
                if(loadout){
                    const char* field=weaponList?"weapons":"weapon";
                    Json updated=current[field];
                    const size_t count=weaponList?updated.size():1;
                    const auto& slots=edited["slots"];
                    if(!slots.isArray() || slots.size()!=count)throw std::runtime_error("Loadout slot count changed.");
                    for(size_t i=0;i<count;++i){
                        if(!slots[i].isObject())throw std::runtime_error("Expected loadout slot edits.");
                        auto& slot=weaponList?updated.at(i):updated;
                        for(const auto& [key,value]:slots[i].members()){
                            if((key!="damage" && key!="magazine") || !value.isNumber() || value.toDouble()!=value.integer())
                                throw std::runtime_error("Invalid loadout setting: "+key);
                            if(slot.isNull())slot=Json::object();
                            slot.set(key,value);
                        }
                    }
                    if(updated!=current[field]){
                        Json args=Json::object();args.set("path",str(weaponList?"actor.weapons":"actor.weapon"));args.set("value",updated);
                        const auto changed=ws_.call("rules_set",args,"studio");
                        if(changed.has("error"))throw std::runtime_error(changed.getStr("error"));
                    }
                }else{
                    Json args=Json::object();args.set("path",str(movement?"actor.motor":simulation?"actor":""));args.set("value",candidate);
                    const auto changed=actorSettings && !candidate.size()?Json::object():ws_.call(actorSettings?"rules_merge":"rules_set",args,"studio");
                    if(changed.has("error"))throw std::runtime_error(changed.getStr("error"));
                }
                current=readSection();
            }
            Json out=Json::object();out.set("text",str(current.dump()));reply.set("result",std::move(out));
return reply["result"];}
Json rulesSet(const Json& params){Json reply=Json::object();
                const std::string path=params.getStr("path");
                static const std::regex allowed(R"(^types\.[A-Za-z0-9_\-]+((\.[A-Za-z0-9_]+)|(\[[0-9]{1,4}\])){0,6}$)");
                const bool triggers=path=="triggers", damage=path=="damageTable";
                if (triggers || damage) {
                    if (triggers ? !params["value"].isArray() : !params["value"].isObject())
                        throw std::runtime_error(triggers?"Expected a trigger array":"Expected a damage table object");
                    if (damage) for (const auto& attack:params["value"].members()) {
                        if (!attack.second.isObject()) throw std::runtime_error("Expected a row for "+attack.first);
                        for (const auto& armor:attack.second.members())
                            if (!armor.second.isNumber()) throw std::runtime_error("Expected a damage multiplier for "+attack.first+" / "+armor.first);
                    }
                } else if (path != "targeting.acquireOrder" && (path.size()>200 || !std::regex_match(path,allowed)))
                    throw std::runtime_error("Unsupported rule field");
                Json args=Json::object();args.set("path",str(path));
                const bool erase=params["value"].isNull();
                if (!erase) args.set("value",params["value"]);
                const Json changed=ws_.call(erase?"rules_delete":"rules_set",args,"studio");
                if (changed.has("error")) throw std::runtime_error(changed.getStr("error"));

return reply["result"];}
Json stats(const Json& params){Json reply=Json::object();
            if (ws_.project.dir.empty()) throw std::runtime_error("Open a project first");
            const auto& d=ws_.map.data;
            std::map<std::string,int64_t> byType;std::map<int,int64_t> byOwner;
            for (const auto& e:d.entities){++byType[e.type];++byOwner[e.owner];}
            Json types=Json::array();
            std::vector<std::pair<std::string,int64_t>> sorted(byType.begin(),byType.end());
            std::sort(sorted.begin(),sorted.end(),[](const auto& a,const auto& b){return a.second>b.second||(a.second==b.second&&a.first<b.first);});
            for (const auto& [t,n]:sorted){Json o=Json::object();o.set("type",str(t));o.set("count",num(n));types.push(std::move(o));}
            Json owners=Json::array();
            for (const auto& [o,n]:byOwner){
                Json j=Json::object();j.set("owner",num(int64_t(o)));j.set("count",num(n));
                j.set("name",str(o==0?std::string("Neutral"):o<0?std::string("Hostile"):o<=int(d.players.size())?d.players[size_t(o-1)].name:"Player "+std::to_string(o)));
                owners.push(std::move(j));
            }
            Json out=Json::object();
            out.set("types",types);out.set("owners",owners);
return out;}
Json estimate(const Json& rep){Json out=Json::object();
    std::vector<const Json*> all;
    for (const auto& f : rep["files"].items()) all.push_back(&f);
    std::stable_sort(all.begin(), all.end(), [](const Json* a, const Json* b) { return (*a)["storedBytes"].integer() > (*b)["storedBytes"].integer(); });
    Json files = Json::array();
    for (size_t i = 0; i < all.size() && i < 25; ++i) files.push(*all[i]);
    out.set("heaviest", files);
    Json inventory = Json::array();
    for (const auto* file : all) inventory.push(*file);
    out.set("files",std::move(inventory));
    return out;
}Json keep(const Json& params){Json reply=Json::object();
            // Play → map: positions and resource amounts of map entities as the running game has them now,
            // optionally removing the ones that died. Matched by index AND type (a map edited during play
            // is not touched where they disagree). One History step "Keep play changes".
            const Json& states=params["entities"];
            if (!states.isArray() || states.size()>200000) throw std::runtime_error("Invalid play state");
            const bool removeDead=params.getBool("removeDead");
            const bool positions=params.getBool("positions",true),amountsEnabled=params.getBool("amounts",true);
            const bool dryRun=params.getBool("dryRun");
            auto staged=ws_.map.data;auto& d=staged;
            std::vector<size_t> dead;
            int moved=0,amounts=0,skipped=0;
            bool begun=false;
            auto begin=[&]{begun=true;};
            Json spawnPreview;
            if(params.has("actorSpawn")) {
                const auto& spawn=params["actorSpawn"];
                const auto slot=spawn["slot"].integer(0);
                auto points=d.extra["spawns"];
                const auto& next=spawn["position"];
                if(!ws_.project.actorSession() || !d.worldSpace || !points.isArray() ||
                   slot<1 || slot>int64_t(points.size()) || !next.isArray() || next.size()!=3 ||
                   states.size() || positions || amountsEnabled || removeDead)
                    throw std::runtime_error("Invalid actor spawn review");
                const auto& old=points[size_t(slot-1)];
                if(!old.isArray() || old.size()!=3)throw std::runtime_error("Invalid map spawn");
                bool changed=false;
                for(size_t axis=0;axis<3;++axis) {
                    if(!old[axis].isNumber() || !next[axis].isNumber() ||
                       !std::isfinite(next[axis].toDouble()) || std::abs(next[axis].toDouble())>100000)
                        throw std::runtime_error("Invalid spawn coordinate");
                    changed |= old[axis].fx()!=next[axis].fx();
                }
                spawnPreview=Json::object();
                spawnPreview.set("slot",spawn["slot"]);
                spawnPreview.set("before",old);
                spawnPreview.set("after",next);
                if(changed) {
                    points.at(size_t(slot-1))=next;
                    d.extra.set("spawns",std::move(points));
                    begin();++moved;
                }
            }
            for (const auto& st:states.items()) {
                const int64_t i=st["index"].integer(-1);
                if (i<0 || i>=int64_t(d.entities.size())) {++skipped;continue;}
                auto& e=d.entities[size_t(i)];
                if (st.getBool("removed")) { if(removeDead)dead.push_back(size_t(i)); continue; }
                if (st.has("type") && st.getStr("type")!=e.type) {++skipped;continue;}
                if (positions&&st["x"].isNumber() && st["z"].isNumber()) {
                    const float x=float(st["x"].toDouble()),z=float(st["z"].toDouble());
                    if (std::isfinite(x)&&std::isfinite(z)&&std::hypot(x-e.x,z-e.z)>0.01f) {
                        begin();e.x=x;e.z=z;
                        if (e.extra["components"]["Transform"].isObject()) {
                            Json comps=e.extra["components"],tr=comps["Transform"];
                            tr.set("x",Json::number(double(x),3));tr.set("z",Json::number(double(z),3));
                            comps.set("Transform",std::move(tr));e.extra.set("components",std::move(comps));
                        }
                        ++moved;
                    }
                }
                if (amountsEnabled&&st["amount"].isNumber()) {
                    const float a=float(st["amount"].toDouble());
                    // A map entity without an amount uses its type's default: only a real change is kept.
                    const float current=e.amount>=0?e.amount:float(st["defaultAmount"].toDouble(double(a)));
                    if (std::isfinite(a)&&a>=0&&std::abs(a-current)>0.01f) {begin();e.amount=a;++amounts;}
                }
            }
            int removed=0;
            if (!dead.empty()) {
                // Map each original ordinal once so every surviving road keeps its endpoints.
                const size_t originalCount=d.entities.size();
                std::vector<int> remap(originalCount);
                for(size_t index:dead)remap[index]=-1;
                size_t kept=0;
                for(size_t index=0;index<originalCount;++index){
                    if(remap[index]<0)continue;
                    remap[index]=static_cast<int>(kept);
                    if(kept!=index)d.entities[kept]=std::move(d.entities[index]);
                    ++kept;
                }
                removed=static_cast<int>(originalCount-kept);
                d.entities.resize(kept);
                auto deleted=[&](int index){
                    return index>=0&&size_t(index)<originalCount&&remap[size_t(index)]<0;
                };
                auto newIndex=[&](int index){
                    if(index<0)return index;
                    return size_t(index)<originalCount?remap[size_t(index)]:index-removed;
                };
                d.roads.eraseIf([&](const auto& road){
                    return deleted(road.first)||deleted(road.second);
                });
                for(auto& [a,b]:d.roads){a=newIndex(a);b=newIndex(b);}
                begin();
            }
            if(begun&&!dryRun){
                ws_.map.beginEdit();ws_.map.data=std::move(staged);
                if(removed){clearSelection();dropOrdinalFlags();}
                ws_.map.touched();ws_.log("studio","Keep play changes: "+std::to_string(moved)+" moved, "+std::to_string(amounts)+" amounts, "+std::to_string(removed)+" removed");
            }
            Json out=Json::object();
            if(spawnPreview.isObject())out.set("spawn",std::move(spawnPreview));
            out.set("moved",num(int64_t(moved)));out.set("amounts",num(int64_t(amounts)));out.set("removed",num(int64_t(removed)));
            out.set("skipped",num(int64_t(skipped)));if(!dryRun)out.set("snapshot",snapshot());
            reply.set("result",std::move(out));

return reply["result"];}
};
