#pragma once
// Renderbench-only importer of the existing universal WindRig data.
// The renderer and WindRig library retain all texture packing and evaluation.
#include "engine/render/WindRigShader.h"
#include "engine/render/Model.h"
#include "engine/render/Renderer3D.h"
#include "engine/platform/Platform.h"
#include <set>
#include <stdexcept>

namespace aiverse::bench {
struct ModelWindRigHost {
    render::wind::SceneWind settings;
    size_t nodes=0,materials=0;
    bool enabled=false;
    static float finite(const Json& j,float lo,float hi,const char* key){
        const double v=j.toDouble(-1e30);
        if(!j.isNumber()||!std::isfinite(v)||v<lo||v>hi)
            throw std::runtime_error(std::string("modelWindRig invalid ")+key);
        return float(v);
    }
    static render::wind::V3 xyz(const Json& j){
        if(!j.isArray()||j.size()!=3)throw std::runtime_error("modelWindRig expected xyz");
        return {finite(j[0],-1000,1000,"x"),finite(j[1],-1000,1000,"y"),finite(j[2],-1000,1000,"z")};
    }
    void load(render::Model& model,const Json& j){
        using namespace render;
        if(!j.isObject())throw std::runtime_error("modelWindRig expected object");
        settings.x=finite(j["windX"],-30,30,"windX");
        settings.z=finite(j["windZ"],-30,30,"windZ");
        settings.gust=finite(j["gust"],0,1,"gust");
        settings.metresPerMps=finite(j["metresPerMps"],.00001f,.02f,"metresPerMps");
        std::string source;
        const auto path=j.getStr("rigFile");
        if(path.empty()||!platform::readContentFile(path,source))throw std::runtime_error("modelWindRig cannot read rigFile");
        const auto data=Json::parse(source);
        if(data["version"].toDouble()!=1||!data["nodes"].isArray()||
           data["nodes"].size()==0||data["nodes"].size()>wind::kMaxNodes)
            throw std::runtime_error("modelWindRig node count/version");
        std::vector<wind::WindNodeDesc> desc;
        desc.reserve(data["nodes"].size());
        for(const auto& item:data["nodes"].items()){
            wind::WindNodeDesc n;n.pivot=xyz(item["pivot"]);n.tip=xyz(item["tip"]);
            // Independently rooted parts are sufficient for this import path.
            if(item.has("parent")){
                const auto p=finite(item["parent"],-1,float(desc.size())-1,"parent");
                if(std::floor(p)!=p)throw std::runtime_error("modelWindRig integral parent required");
                n.parent=int(p);
            }
            if(item.has("flex"))n.flex=finite(item["flex"],0,2,"flex");
            if(item.has("stiffness"))n.stiffness=finite(item["stiffness"],0,1,"stiffness");
            n.mask=item.getStr("mask");
            desc.push_back(std::move(n));
        }
        wind::WindMaskLibrary masks;
        const auto profile=wind::WindProfile::fromJson(j["profile"]);
        const auto rig=wind::buildWindRig(desc,profile,masks,20261201u);
        std::set<int> selected;
        if(!j["materials"].isArray()||j["materials"].size()==0)
            throw std::runtime_error("modelWindRig needs material names");
        for(const auto& item:j["materials"].items()){
            const int i=model.findMaterial(item.str());
            if(i<0||!selected.insert(i).second||model.materials[size_t(i)].shaderGraph)
                throw std::runtime_error("modelWindRig unknown/duplicate/conflicting material");
        }
        size_t usedIndices=0;
        for(const auto& mesh:model.meshes)for(const auto& primitive:mesh.primitives){
            if(!selected.count(primitive.material))continue;
            const size_t first=primitive.firstIndex,count=primitive.indexCount;
            if(first>model.indices.size()||count>model.indices.size()-first)
                throw std::runtime_error("modelWindRig primitive range");
            for(size_t i=first;i<first+count;++i){
                const size_t v=model.indices[i];
                if(v>=model.vertices.size())throw std::runtime_error("modelWindRig vertex range");
                if((model.vertices[v].color&65535u)>=desc.size())
                    throw std::runtime_error("modelWindRig vertex node ID outside rig");
            }
            usedIndices+=count;
        }
        if(!usedIndices)throw std::runtime_error("modelWindRig unused material binding");
        Image table,atlas;
        table.name="#renderbench-wind-rig";atlas.name="#renderbench-wind-masks";
        for(auto* img:{&table,&atlas}){
            img->nearest=true;img->repeat=false;img->preserveAlphaCoverage=false;
        }
        wind::packWindRig(rig,table.rgba,table.width,table.height);
        masks.packAtlas(atlas.rgba,atlas.width,atlas.height);
        const int base=int(model.images.size());
        model.images.push_back(std::move(table));model.images.push_back(std::move(atlas));
        for(int i:selected){
            auto& m=model.materials[size_t(i)];
            m.shaderGraph=wind::windRigGraph();m.graphTextures[0]=base;
            m.graphTextures[1]=base+1;m.vertexColors=false;m.vertexOcclusion=false;
        }
        model.markMaterialChanged();
        nodes=desc.size();materials=selected.size();enabled=settings.enabled();
    }
    void apply(render::Renderer3D& renderer,double seconds)const{
        auto s=settings;s.seconds=float(std::fmod(seconds,100000.));
        renderer.setSceneWind(s);
    }
};
}
