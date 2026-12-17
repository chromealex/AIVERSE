#pragma once
#include "DeformationProjection.h"
#include "engine/render/PointDeformation.h"
#include "engine/render/SpriteDeformation.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/NativePresentationRetirement.h"
#include "engine/render/ModelVertexStreamOverride.h"
#include <unordered_map>

namespace aiverse::game {
inline std::shared_ptr<const render::SpriteDeformation> bakeSpriteOverride(const DeformationShape& shape){
    if(shape.points.empty()||!shape.valid(true))return {};
    Json recipe=Json::object(),points=Json::array();
    recipe.set("columns",Json::number(int64_t(shape.columns)));
    recipe.set("rows",Json::number(int64_t(shape.rows)));
    recipe.set("byHealth",Json::fromBool(shape.byHealth));
    for(const auto& p:shape.points){
        Json value=Json::object();
        auto put=[&](const char* key,Real v){value.set(key,Json::number(v.toDouble(),8));};
        put("x",p.x);put("y",p.y);put("dx",p.dx);put("dy",p.dy);
        put("strength",p.strength);
        value.set("radius",Json::number(std::max(.15,p.radius.toDouble()),8));
        points.push(std::move(value));
    }
    recipe.set("points",std::move(points));
    return std::make_shared<const render::SpriteDeformation>(render::makeSpriteDeformation(recipe));
}

class ObjectDeformationCache {
    using Shape=std::shared_ptr<const DeformationShape>;
    struct Entry {
        uint64_t frame=0,generation=0,revision=0;
        const render::Model* model=nullptr;
        Shape shape;
        float hp=0;
        gfx::BufferHandle stream{};
        std::vector<uint8_t> mask,closed;
        std::shared_ptr<const render::SpriteDeformation> sprite;
    };
    std::unordered_map<uint64_t,Entry> entries_;
    render::NativePresentationRetirement retired_;
public:
    size_t pending()const{return retired_.pending();}
    bool collect(gfx::Device& dev){return retired_.collect(dev);}
    void sweep(gfx::Device& dev,uint64_t frame){
        for(auto it=entries_.begin();it!=entries_.end();){
            if(it->second.frame+1>=frame){++it;continue;}
            retired_.retireBuffer(dev,it->second.stream);
            it=entries_.erase(it);
        }
    }
    void clear(gfx::Device& dev){
        for(auto& [key,entry]:entries_)retired_.retireBuffer(dev,entry.stream);
        entries_.clear();
    }
    void shutdown(gfx::Device& dev){
        clear(dev);
        if(!retired_.completeForShutdown(dev))
            throw std::runtime_error("Deformation stream retirement failed");
    }
    const std::shared_ptr<const render::SpriteDeformation>* sprite(gfx::Device& dev,uint64_t id,uint64_t frame,const Shape& shape){
        if(!shape)return nullptr;
        auto& entry=entries_[id];
        entry.frame=frame;
        if(entry.shape!=shape||entry.model){
            retired_.retireBuffer(dev,entry.stream);
            entry.sprite=bakeSpriteOverride(*shape);
            entry.shape=shape;
            entry.generation=0;
            entry.model=nullptr;
        }
        return &entry.sprite;
    }
    void apply(gfx::Device& dev,uint64_t id,uint64_t frame,uint64_t generation,
               const Shape& overrideShape,const Json& config,float hp,render::ModelDraw& draw){
        if(!draw.model||!config.isObject())return;
        draw.vertexOverride={};draw.vertexOverrideCount=0;draw.nodeMask=nullptr;
        const auto& model=*draw.model;
        auto& e=entries_[id];
        const float health=(overrideShape?overrideShape->byHealth:config.getBool("byHealth"))?hp:1.f;
        if(e.model!=&model||e.generation!=generation||e.revision!=model.geometryRevision||
           e.shape!=overrideShape||e.hp!=health){
            const auto shape=overrideShape?overrideShape:std::make_shared<const DeformationShape>(readDeformation(config,false));
            const auto pushes=deformationPushes(*shape,health);
            std::vector<uint8_t> mask(model.nodes.size(),1),closed=mask;
            std::vector<bool> interior(model.meshes.size());
            for(const auto& zone:config["interiors"].items()){
                const int node=model.findNode(zone.getStr("node"));
                if(node<0)continue;
                const bool visible=interiorVisible(zone,pushes);
                for(size_t n=0;n<model.nodes.size();++n){
                    for(int parent=int(n);parent>=0;parent=model.nodes[size_t(parent)].parent){
                        if(parent!=node)continue;
                        closed[n]=0;
                        if(!visible)mask[n]=0;
                        if(model.nodes[n].mesh>=0)interior[size_t(model.nodes[n].mesh)]=true;
                        break;
                    }
                }
            }
            gfx::BufferHandle next{};
            if(!pushes.empty()&&!model.vertices.empty()&&render::modelVertexOverrideBackendSupported(dev)){
                auto vertices=model.vertices;
                std::vector<bool> touched(vertices.size());
                for(size_t i=0;i<model.meshes.size();++i)if(!interior[i]){
                    for(const auto& prim:model.meshes[i].primitives){
                        const size_t end=size_t(prim.firstVertex)+prim.vertexCount;
                        if(end>vertices.size())continue;
                        for(size_t v=prim.firstVertex;v<end;++v)if(!touched[v]){
                            render::deformVertex(vertices[v],pushes);
                            touched[v]=true;
                        }
                    }
                }
                gfx::BufferDesc desc{};
                desc.type=gfx::BufferType::Vertex;desc.data=vertices.data();
                desc.size=vertices.size()*sizeof(render::ModelVertex);
                desc.label="Entity deformation";
                next=dev.createBuffer(desc);
            }
            retired_.retireBuffer(dev,e.stream);
            e.stream=next;e.mask=std::move(mask);e.closed=std::move(closed);
            e.shape=overrideShape;e.model=&model;
            e.revision=model.geometryRevision;e.generation=generation;e.hp=health;
            // Retry failed allocation on the next draw, retaining the intact mask meanwhile.
            if(!pushes.empty()&&!next.valid()&&render::modelVertexOverrideBackendSupported(dev)&&
               !model.vertices.empty())e.model=nullptr;
            e.sprite.reset();
        }
        e.frame=frame;
        draw.persistentId=0;draw.staticCache=nullptr;draw.staticPacketRevision=0;
        draw.flags&=~render::kDrawStatic;
        if(!config["interiors"].items().empty())draw.nodeMask=&e.closed;
        if(e.stream.valid()&&render::modelVertexOverrideGpuReady(dev,model,e.stream,uint32_t(model.vertices.size()))){
            if(draw.nodeMask)draw.nodeMask=&e.mask;
            draw.vertexOverride=e.stream;
            draw.vertexOverrideCount=uint32_t(model.vertices.size());
        }
    }
};
} // namespace aiverse::game
