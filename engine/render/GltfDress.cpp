// What a material of glTF says about the finest details (MacroMaterial.h). The rest of glTF is read in engine/fledge/model_gltf.fdg; this
// follows when MACRO is in Fledge.
#include "GltfDress.h"
#include "MacroNormalBake.h"
#include "MacroSurfaceGraph.h"
#include <cmath>
#include <utility>

namespace nemi::render {
namespace {

struct Dresser {
    Model* model_;
    const Json& doc_;
    const std::vector<int>& texMap_;
    const std::function<void(const std::string&)>& warn;

    // Optional engine material extras. Bad metadata must preserve ordinary PBR.
    void loadMacro(const Json& j,Material& m) {
        const auto& extra=j["extras"]["aiverseMacro"];
        if(extra.isNull())return;
        if(extra.has("surfaceGraph")){
            macro::MaterialProfile profile;std::string error;
            if(extra.getStr("mode")!="normalHeight"||extra.has("heightTexture")||
               j.has("normalTexture")){
                warn("material '"+m.name+"': MACRO surfaceGraph requires normalHeight and no competing authored normal/height binding");
                return;
            }
            // Index 0 is only a parser placeholder. The adapter publishes
            // actual generated Model image indices after complete validation.
            if(!macro::parseMaterialProfile(extra,0,profile,&error)||
               !macro::prepareMacroSurfaceGraph(*model_,m,extra["surfaceGraph"],profile,&error))
                warn("material '"+m.name+"': "+error+"; retaining ordinary material");
            return;
        }
        int heightImage=-1;
        if(extra.has("heightTexture")) {
            const auto& info=extra["heightTexture"];
            const double index=info["index"].toDouble(-1);
            const auto& coord=info["texCoord"];
            if(info.isObject()&&info["index"].isNumber()&&std::isfinite(index)&&
               index>=0&&index<double(texMap_.size())&&index==std::floor(index)&&
               (!info.has("texCoord")||(coord.isNumber()&&coord.toDouble(-1)==0))&&
               !info.has("extensions"))
                heightImage=texMap_[size_t(index)];
        }
        macro::MaterialProfile profile;
        std::string error;
        if(!macro::parseMaterialProfile(extra,heightImage,profile,&error)){
            warn("material '"+m.name+"': "+error+"; retaining ordinary material");
            return;
        }
        if(profile.mode!=macro::MaterialMode::Off&&m.normalTex<0){
            warn("material '"+m.name+"': MACRO requires a normal texture; retaining ordinary material");
            return;
        }
        m.macro=profile;
        if((profile.mode==macro::MaterialMode::Normal||profile.mode==macro::MaterialMode::Granular)&&profile.heightTex<0&&profile.maxDetail>=2){
            // The engine applies one common transformed UV chart to PBR
            // maps. Reject independently transformed/nonperiodic normals.
            const auto& normalInfo=j["normalTexture"];
            const double index=normalInfo["index"].toDouble(-1);
            const auto& textures=doc_["textures"].items();
            const auto& coord=normalInfo["texCoord"];
            bool periodic=normalInfo.isObject()&&normalInfo["index"].isNumber()&&
                index>=0&&index<double(textures.size())&&index==std::floor(index)&&
                (!normalInfo.has("texCoord")||(coord.isNumber()&&coord.toDouble(-1)==0))&&
                !normalInfo.has("extensions");
            if(periodic){
                const auto& texture=textures[size_t(index)];
                if(texture.has("sampler")){
                    const auto& samplers=doc_["samplers"].items();
                    const auto& sid=texture["sampler"];
                    const double s=sid.toDouble(-1);
                    periodic=sid.isNumber()&&s>=0&&s<double(samplers.size())&&s==std::floor(s);
                    if(periodic){
                        const auto& sampler=samplers[size_t(s)];
                        periodic=sampler.isObject()&&
                            (!sampler.has("wrapS")||(sampler["wrapS"].isNumber()&&sampler["wrapS"].toDouble()==10497))&&
                            (!sampler.has("wrapT")||(sampler["wrapT"].isNumber()&&sampler["wrapT"].toDouble()==10497));
                    }
                }
            }
            if(!periodic)
                warn("material '"+m.name+"': MACRO normal bake requires a common periodic TEXCOORD_0 chart");
            else if(!macro::prepareNormalReliefImage(*model_,m,&error))
                warn("material '"+m.name+"': "+error+"; retaining existing material fallback");
        }
    }
};

} // namespace

void dressGltf(Model& model, const Json& document, size_t material, const std::vector<int>& pictures, Material& m,
               const std::function<void(const std::string&)>& warn) {
    const Json& j = document["materials"][material];
    Dresser dresser{&model, document, pictures, warn};
    dresser.loadMacro(j, m);
}

} // namespace nemi::render
