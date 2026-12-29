inline Json string(const std::string& v){return Json::string(v);}
Json oldTold(const FunctionalBuildingResult& detailed,const FunctionalBuildingRecipe& R){Json out=Json::object();
        Json sockets=Json::array();
        for(const auto& a:detailed.anchors){
            Json socket=Json::object();
            socket.set("socketId",string(a.socketId));
            socket.set("kind",string(buildingFeatureName(a.kind)));
            socket.set("side",string(buildingFeatureSideName(a.side)));
            socket.set("featureIndex",Json::number(int64_t(a.featureIndex)));
            socket.set("width",Json::number(double(a.width),3));
            socket.set("height",Json::number(double(a.height),3));
            socket.set("open",Json::number(double(a.open),3));
            if(a.featureIndex<R.features.size()){
                const auto& feature=R.features[a.featureIndex];
                if(feature.kind==BuildingFeatureKind::Window||feature.kind==BuildingFeatureKind::PersonnelDoor||feature.kind==BuildingFeatureKind::LargeGate||feature.kind==BuildingFeatureKind::SmallGate)
                    socket.set("floor",Json::number(int64_t(feature.floor)));
            }
            Json point=Json::array();
            point.push(Json::number(a.outside.x.toDouble(),3));
            point.push(Json::number(a.outside.y.toDouble(),3));
            point.push(Json::number(a.outside.z.toDouble(),3));
            socket.set("outside",std::move(point));
            sockets.push(std::move(socket));
        }
        out.set("roofProfile",string(functionalRoofProfileName(R.roofProfile)));
        out.set("roofRise",Json::number(double(R.roofRise),3));
        Json roofSections=Json::array();
        for(const auto& section:detailed.graph.roofSections){
            Json row=Json::object();
            row.set("x0",Json::number(double(section.x0),3));row.set("z0",Json::number(double(section.z0),3));
            row.set("x1",Json::number(double(section.x1),3));row.set("z1",Json::number(double(section.z1),3));
            row.set("base",Json::number(double(section.base),3));row.set("rise",Json::number(double(section.rise),3));
            row.set("ridgeAlongX",Json::fromBool(section.ridgeAlongX));
            roofSections.push(std::move(row));
        }
        out.set("roofSections",std::move(roofSections));
        Json polygon=Json::array();for(const auto& p:detailed.graph.footprintPolygon){
            Json point=Json::array();for(float v:p)point.push(Json::number(double(v),3));polygon.push(std::move(point));}
        out.set("footprintPolygon",std::move(polygon));
        out.set("floors",Json::number(int64_t(R.floors)));
        out.set("roomsX",Json::number(int64_t(R.roomsX)));
        out.set("roomsZ",Json::number(int64_t(R.roomsZ)));
        Json footprint=Json::array();for(const auto& row:R.footprint)footprint.push(string(row));
        out.set("footprint",std::move(footprint));
        Json floorMasks=Json::array();for(const auto& mask:R.floorFootprints){
            Json rows=Json::array();for(const auto& row:mask)rows.push(string(row));floorMasks.push(std::move(rows));}
        out.set("floorFootprints",std::move(floorMasks));
        Json terraces=Json::array(),access=Json::array();
        for(const auto& deck:detailed.graph.terraces){
            Json row=Json::object();row.set("floor",Json::number(int64_t(deck.floor)));
            row.set("x",Json::number(int64_t(deck.x)));row.set("z",Json::number(int64_t(deck.z)));
            row.set("height",Json::number(double(deck.y),3));terraces.push(std::move(row));
        }
        for(const auto& link:detailed.graph.terraceAccess){
            Json row=Json::object();row.set("socketId",string(link.socketId));row.set("roomId",string(link.roomId));
            row.set("floor",Json::number(int64_t(link.floor)));row.set("x",Json::number(int64_t(link.x)));
            row.set("z",Json::number(int64_t(link.z)));access.push(std::move(row));
        }
        out.set("terraces",std::move(terraces));out.set("terraceAccess",std::move(access));
        Json balconies=Json::array();for(const auto& deck:detailed.graph.balconies){
            Json row=Json::object();row.set("socketId",string(deck.socketId));row.set("floor",Json::number(int64_t(deck.floor)));
            row.set("x",Json::number(int64_t(deck.x)));row.set("z",Json::number(int64_t(deck.z)));
            row.set("x0",Json::number(double(deck.x0),3));row.set("z0",Json::number(double(deck.z0),3));
            row.set("x1",Json::number(double(deck.x1),3));row.set("z1",Json::number(double(deck.z1),3));
            row.set("height",Json::number(double(deck.y),3));
            row.set("support",string(deck.support==BuildingBalconySupport::Columns?"columns":"cantilever"));
            balconies.push(std::move(row));
        }
        out.set("balconies",std::move(balconies));
        Json roomUses=Json::array(),furniture=Json::array();
        for(const auto& room:detailed.graph.roomUses){
            Json row=Json::object();row.set("roomId",string(room.roomId));row.set("use",string(buildingRoomUseName(room.use)));roomUses.push(std::move(row));
        }
        for(const auto& item:detailed.graph.furniture){
            Json row=Json::object();row.set("id",string(item.id));row.set("roomId",string(item.roomId));
            row.set("floor",Json::number(int64_t(item.floor)));row.set("kind",string(buildingFurnitureName(item.kind)));
            row.set("x0",Json::number(double(item.x0),3));row.set("z0",Json::number(double(item.z0),3));
            row.set("x1",Json::number(double(item.x1),3));row.set("z1",Json::number(double(item.z1),3));
            row.set("y0",Json::number(double(item.y0),3));row.set("y1",Json::number(double(item.y1),3));
            furniture.push(std::move(row));
        }
        out.set("roomUses",std::move(roomUses));out.set("furniture",std::move(furniture));
        Json damage=Json::array();for(const auto& item:detailed.graph.removedDamage){
            Json row=Json::object(),lo=Json::array(),hi=Json::array();
            row.set("zone",Json::number(int64_t(item.zone)));
            row.set("kind",string(buildingDamageKindName(R.damageZones[item.zone].kind)));
            for(float n:{item.solid.x0,item.solid.y0,item.solid.z0})lo.push(Json::number(double(n),3));
            for(float n:{item.solid.x1,item.solid.y1,item.solid.z1})hi.push(Json::number(double(n),3));
            row.set("minimum",std::move(lo));row.set("maximum",std::move(hi));damage.push(std::move(row));
        }
        out.set("removedDamage",std::move(damage));
        Json interactionSockets=Json::array();for(const auto& item:detailed.graph.furnitureSockets){
            Json row=Json::object();row.set("id",string(item.id));row.set("furnitureId",string(item.furnitureId));
            row.set("roomId",string(item.roomId));row.set("floor",Json::number(int64_t(item.floor)));
            row.set("action",string(buildingFurnitureActionName(item.action)));
            row.set("x",Json::number(double(item.x),3));row.set("y",Json::number(double(item.y),3));row.set("z",Json::number(double(item.z),3));
            interactionSockets.push(std::move(row));
        }
        out.set("furnitureSockets",std::move(interactionSockets));
        Json lights=Json::array(),decor=Json::array();
        for(const auto& item:detailed.graph.interiorLights){
            Json row=Json::object();row.set("id",string(item.id));row.set("roomId",string(item.roomId));row.set("floor",Json::number(int64_t(item.floor)));
            row.set("x",Json::number(double(item.x),3));row.set("z",Json::number(double(item.z),3));
            row.set("y",Json::number(double(item.y),3));
            row.set("intensity",Json::number(double(item.intensity),3));row.set("range",Json::number(double(item.range),3));lights.push(std::move(row));
        }
        for(const auto& item:detailed.graph.interiorDecor){
            Json row=Json::object();row.set("id",string(item.id));row.set("roomId",string(item.roomId));row.set("floor",Json::number(int64_t(item.floor)));
            row.set("x",Json::number(double((item.x0+item.x1)*.5f),3));row.set("z",Json::number(double((item.z0+item.z1)*.5f),3));decor.push(std::move(row));
        }
        out.set("interiorLights",std::move(lights));out.set("interiorDecor",std::move(decor));
        out.set("sockets",std::move(sockets));
        out.set("solids",Json::number(int64_t(detailed.graph.solids.size())));
        out.set("connections",Json::number(int64_t(detailed.graph.connections.size())));
        // Counts of authored geometry and generated preview AABBs only.
        // Dynamic runtime owners can omit panels/platforms from static boxes.
        Json geometry=Json::object(),parts=Json::object();
        const std::pair<BuildingGraphPart,const char*> categories[]={
            {BuildingGraphPart::Floor,"floor"},{BuildingGraphPart::Wall,"wall"},
            {BuildingGraphPart::Trim,"trim"},{BuildingGraphPart::DoorLeaf,"door-leaf"},
            {BuildingGraphPart::Roof,"roof"},{BuildingGraphPart::RoofPanel,"roof-panel"},
            {BuildingGraphPart::WindowPane,"window-pane"},{BuildingGraphPart::Partition,"partition"},
            {BuildingGraphPart::StairTread,"stair-tread"},{BuildingGraphPart::StairLanding,"stair-landing"},
            {BuildingGraphPart::ElevatorPlatform,"elevator-platform"},{BuildingGraphPart::ElevatorGuide,"elevator-guide"}
        };
        size_t movable=0;
        for(const auto& [kind,name]:categories){
            const auto count=std::count_if(detailed.graph.solids.begin(),detailed.graph.solids.end(),[&](const auto& solid){return solid.part==kind;});
            parts.set(name,Json::number(int64_t(count)));
            if(kind==BuildingGraphPart::DoorLeaf||kind==BuildingGraphPart::RoofPanel||kind==BuildingGraphPart::ElevatorPlatform)
                movable+=size_t(count);
        }
        geometry.set("version",Json::number(int64_t(1)));
        geometry.set("parts",std::move(parts));
        geometry.set("previewBoxes",Json::number(int64_t(detailed.building.boxes.size())));
        geometry.set("movableParts",Json::number(int64_t(movable)));
        geometry.set("staticParts",Json::number(int64_t(detailed.graph.solids.size()-movable)));
        out.set("geometry",std::move(geometry));
return out;}
Json oldSaved(const FunctionalBuildingResult& geometry,const FunctionalBuildingRecipe& R){Json saved=Json::object();
{            Json sockets=Json::array();
            const float W=R.width;
            const float H=R.height;
            const float D=R.depth;
            for(const auto& aperture:geometry.graph.sockets){
                if(aperture.kind==BuildingFeatureKind::Window ||
                   aperture.kind==BuildingFeatureKind::Stairs ||
                   aperture.kind==BuildingFeatureKind::Elevator ||
                   aperture.kind==BuildingFeatureKind::FireEscape ||
                   aperture.kind==BuildingFeatureKind::Ladder)continue;
                float x0=0.f,y0=0.f,z0=0.f,x1=0.f,y1=0.f,z1=0.f;
                if(aperture.kind==BuildingFeatureKind::SlidingRoof){
                    x0=aperture.x-aperture.width*.5f;
                    x1=aperture.x+aperture.width*.5f;
                    z0=aperture.z-aperture.depth*.5f;
                    z1=aperture.z+aperture.depth*.5f;
                    y0=H-.28f;y1=H;
                }else{
                    y0=aperture.openingBottom;y1=y0+aperture.height;
                    const float plane=buildingSocketWallPlane(aperture,W,D);
                    switch(aperture.side){
                        case BuildingFeatureSide::Front:
                            x0=aperture.x-aperture.width*.5f;
                            x1=aperture.x+aperture.width*.5f;
                            z0=plane;z1=plane+.36f;break;
                        case BuildingFeatureSide::Back:
                            x0=aperture.x-aperture.width*.5f;
                            x1=aperture.x+aperture.width*.5f;
                            z0=plane-.36f;z1=plane;break;
                        case BuildingFeatureSide::Left:
                            x0=plane;x1=plane+.36f;
                            z0=aperture.z-aperture.width*.5f;
                            z1=aperture.z+aperture.width*.5f;break;
                        case BuildingFeatureSide::Right:
                            x0=plane-.36f;x1=plane;
                            z0=aperture.z-aperture.width*.5f;
                            z1=aperture.z+aperture.width*.5f;break;
                    }
                }
                Json socket=Json::object(),minimum=Json::array(),
                    maximum=Json::array();
                for(float v:{x0,y0,z0})
                    minimum.push(Json::number(double(v),4));
                for(float v:{x1,y1,z1})
                    maximum.push(Json::number(double(v),4));
                socket.set("id",string(aperture.id));
                socket.set("kind",string(buildingFeatureName(aperture.kind)));
                socket.set("featureIndex",Json::number(int64_t(aperture.featureIndex)));
                socket.set("initialOpen",Json::number(double(aperture.open),4));
                socket.set("closedBoundsMin",std::move(minimum));
                socket.set("closedBoundsMax",std::move(maximum));
                sockets.push(std::move(socket));
            }
            saved.set("physicalSockets",std::move(sockets));
        }
        if(true){
            saved.set("roofProfile",string(functionalRoofProfileName(R.roofProfile)));
            saved.set("roofRise",Json::number(double(R.roofRise),3));
            saved.set("floors",Json::number(int64_t(R.floors)));
            saved.set("roomsX",Json::number(int64_t(R.roomsX)));
            saved.set("roomsZ",Json::number(int64_t(R.roomsZ)));
            if(!R.damageZones.empty()){
                Json zones=Json::array();for(const auto& zone:R.damageZones){
                    Json row=Json::object(),lo=Json::array(),hi=Json::array();
                    row.set("kind",string(buildingDamageKindName(zone.kind)));
                    for(float v:zone.minimum)lo.push(Json::number(double(v),3));
                    for(float v:zone.maximum)hi.push(Json::number(double(v),3));
                    row.set("minimum",std::move(lo));row.set("maximum",std::move(hi));zones.push(std::move(row));
                }
                saved.set("damageZones",std::move(zones));
            }
            if(R.interiorProfile!=BuildingInteriorProfile::None){
                saved.set("interiorProfile",string(buildingInteriorProfileName(R.interiorProfile)));
                saved.set("furnitureDensity",Json::number(int64_t(R.furnitureDensity)));
                saved.set("interiorLighting",Json::fromBool(R.interiorLighting));saved.set("interiorDecor",Json::fromBool(R.interiorDecor));
                Json uses=Json::array();for(const auto& edit:R.roomUses){
                    Json row=Json::object();row.set("floor",Json::number(int64_t(edit.floor)));
                    row.set("x",Json::number(int64_t(edit.x)));row.set("z",Json::number(int64_t(edit.z)));
                    if(edit.overrideUse)row.set("use",string(buildingRoomUseName(edit.use)));
                    if(edit.furnitureDensity>=0)row.set("furnitureDensity",Json::number(int64_t(edit.furnitureDensity)));
                    if(edit.lighting>=0)row.set("lighting",Json::fromBool(edit.lighting!=0));
                    if(edit.decor>=0)row.set("decor",Json::fromBool(edit.decor!=0));
                    uses.push(std::move(row));
                }
                saved.set("roomUses",std::move(uses));
            }
            if(R.walkableSetbacks)saved.set("walkableSetbacks",Json::fromBool(true));
            if(std::any_of(R.cornerChamfers.begin(),R.cornerChamfers.end(),[](float c){return c>0.f;})){
                Json cuts=Json::array();for(float c:R.cornerChamfers)cuts.push(Json::number(double(c),3));
                saved.set("cornerChamfers",std::move(cuts));
            }
            if(!R.floorFootprints.empty()){
                Json masks=Json::array();for(const auto& mask:R.floorFootprints){
                    Json rows=Json::array();for(const auto& row:mask)rows.push(string(row));masks.push(std::move(rows));}
                saved.set("floorFootprints",std::move(masks));
            }
            if(!R.footprint.empty()){
                Json footprint=Json::array();for(const auto& row:R.footprint)footprint.push(string(row));
                saved.set("footprint",std::move(footprint));
            }
        }
        if(true){
            if(R.pgsExterior)saved.set("pgsExterior",Json::fromBool(true));
            saved.set("roofParapet",Json::fromBool(R.roofParapet));
            Json features=Json::array();
            for(const auto& feature:R.features){
                Json spec=Json::object();
                spec.set("kind",string(buildingFeatureName(feature.kind)));
                spec.set("side",string(buildingFeatureSideName(feature.side)));
                if(feature.wallLine>=0)spec.set("wallLine",Json::number(int64_t(feature.wallLine)));
                if(feature.balconyDepth>0.f){
                    spec.set("balconyDepth",Json::number(double(feature.balconyDepth),3));
                    spec.set("balconySupport",string(feature.balconySupport==BuildingBalconySupport::Columns?"columns":"cantilever"));
                }
                if(feature.kind==BuildingFeatureKind::Stairs){
                    spec.set("stairKind",string(buildingStairKindName(feature.stairKind)));
                    spec.set("stairMaterial",string(buildingStairMaterialName(feature.stairMaterial)));
                    if(feature.landingDepth>0.f)spec.set("landingDepth",Json::number(double(feature.landingDepth),3));
                }else if(feature.kind==BuildingFeatureKind::Elevator){
                    spec.set("shaftKind",string(buildingElevatorShaftName(feature.shaftKind)));
                }else if(feature.kind==BuildingFeatureKind::FireEscape){
                    spec.set("stairMaterial",string(buildingStairMaterialName(feature.stairMaterial)));
                    spec.set("roofAccess",Json::fromBool(feature.roofAccess));
                }else if(feature.kind==BuildingFeatureKind::Ladder){
                    spec.set("stairMaterial",string(buildingStairMaterialName(feature.stairMaterial)));
                    spec.set("safetyCage",Json::fromBool(feature.safetyCage));
                    spec.set("roofAccess",Json::fromBool(feature.roofAccess));
                }
                spec.set("count",Json::number(int64_t(feature.count)));
                spec.set("width",Json::number(double(feature.width),3));
                spec.set("height",Json::number(double(feature.height),3));
                spec.set("depth",Json::number(double(feature.depth),3));
                spec.set("open",Json::number(double(feature.open),3));
                spec.set("position",Json::number(double(feature.position),3));
                spec.set("positionZ",Json::number(double(feature.positionZ),3));
                spec.set("spacing",Json::number(double(feature.spacing),3));
                spec.set("floor",Json::number(int64_t(feature.floor)));
                spec.set("sill",Json::number(double(feature.sill),3));
                if(feature.operable)spec.set("operable",Json::fromBool(true));
                features.push(std::move(spec));
            }
            saved.set("features",std::move(features));
        }
return saved;}
