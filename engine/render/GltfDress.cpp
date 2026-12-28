// What a material of glTF says about light inside of things (Subsurface.h) and about the finest details (MacroMaterial.h). The rest of glTF
// is read in engine/fledge/model_gltf.fdg; this follows when those two are in Fledge.
#include "GltfDress.h"
#include "MacroNormalBake.h"
#include "MacroSurfaceGraph.h"
#include "Subsurface.h"
#include <algorithm>
#include <cmath>
#include <utility>

namespace nemi::render {
namespace {

double num(const Json& j, double def) { return j.isNumber() ? j.toDouble(def) : def; }
int inum(const Json& j, int def = -1) { return j.isNumber() ? int(j.toDouble(def)) : def; }

struct Dresser {
    Model* model_;
    const Json& doc_;
    const std::vector<int>& texMap_;
    const std::function<void(const std::string&)>& warn;

    int texRef(const Json& info, Material& m) {
        if (!info.isObject()) return -1;
        int t = inum(info["index"]);
        if (t < 0 || t >= int(texMap_.size())) return -1;
        if (inum(info["texCoord"], 0) != 0) warn("material '" + m.name + "': TEXCOORD_1 is not supported, using TEXCOORD_0");
        return texMap_[size_t(t)];
    }

    // KHR_materials_diffuse_transmission, KHR_materials_volume, the diffuse part of KHR_materials_transmission
    // and extras.aiverseSubsurface -> the universal subsurface block (Subsurface.h, docs/subsurface.md).
    void loadSubsurface(const Json& j, Material& m) {
        const Json& ext = j["extensions"];
        const Json& diffuse = ext["KHR_materials_diffuse_transmission"];
        const Json& volume = ext["KHR_materials_volume"];
        const Json& specular = ext["KHR_materials_transmission"];
        Subsurface s;
        float through = 0;
        float3 tint{1, 1, 1};
        if (diffuse.isObject()) {
            through = float(num(diffuse["diffuseTransmissionFactor"], 0));
            if (const Json& c = diffuse["diffuseTransmissionColorFactor"]; c.size() == 3)
                tint = {float(num(c[0], 1)), float(num(c[1], 1)), float(num(c[2], 1))};
            if (diffuse.has("diffuseTransmissionTexture") || diffuse.has("diffuseTransmissionColorTexture"))
                warn("material '" + m.name + "': diffuse transmission textures use their factors only");
        }
        if (specular.isObject()) {
            // Rough specular transmission scatters like a diffuse sheet; the refracted (glass) part has no
            // equivalent in the raster model path and is dropped.
            const float factor = float(num(specular["transmissionFactor"], 0));
            const float diffusePart = factor * std::clamp(m.roughness, 0.0f, 1.0f);
            through = std::max(through, diffusePart);
            if (factor > 0) warn("material '" + m.name + "': KHR_materials_transmission imported as diffuse transmission " +
                                 std::to_string(diffusePart) + " (no refraction)");
            if (specular.has("transmissionTexture")) warn("material '" + m.name + "': transmissionTexture uses its factor only");
        }
        through = std::isfinite(through) ? std::clamp(through, 0.0f, 1.0f) : 0.0f;
        const bool thick = volume.isObject() && num(volume["thicknessFactor"], 0) > 0;
        if (through > 0 && thick) {
            s.mode = SubsurfaceMode::Volume;
            s.strength = through;
            s.backlight = 1;
            s.wrap = 0.3f;
            s.thickness = std::clamp(float(num(volume["thicknessFactor"], 0)), 0.0f, 100.0f);
            const float distance = float(num(volume["attenuationDistance"], 0));
            float3 color{1, 1, 1};
            if (const Json& c = volume["attenuationColor"]; c.size() == 3)
                color = {float(num(c[0], 1)), float(num(c[1], 1)), float(num(c[2], 1))};
            // Beer-Lambert: transmitted colour c after distance d -> mean free path d / -ln(c) per channel.
            auto mfp = [&](float c) {
                if (!(distance > 0) || !std::isfinite(distance)) return 10.0f;
                c = std::clamp(c, 1e-4f, 1.0f);
                return c >= 0.9999f ? 10.0f : std::clamp(distance / -std::log(c), 1e-4f, 10.0f);
            };
            s.mfp = {mfp(color.x), mfp(color.y), mfp(color.z)};
            s.color = color;
            s.transmissionTint = tint;
            if (const Json& t = volume["thicknessTexture"]; t.isObject()) { s.thicknessTex = texRef(t, m); s.thicknessChannel = 1; }
        } else if (through > 0) {
            s.mode = SubsurfaceMode::Thin;
            s.thinTransmission = through;
            s.transmissionTint = tint;
        }
        if (const Json& extra = j["extras"]["aiverseSubsurface"]; !extra.isNull()) {
            Json fields = extra;
            if (fields.isObject() && fields.has("thicknessTexture")) {
                const int tex = texRef(fields["thicknessTexture"], m);
                if (tex >= 0) s.thicknessTex = tex;
                fields.erase("thicknessTexture");
            }
            const int thicknessTex = s.thicknessTex;
            applySubsurfaceJson(s, fields, [&](const std::string& message) { warn("material '" + m.name + "': " + message); });
            if (s.thicknessTex < 0) s.thicknessTex = thicknessTex;
        }
        if (s.thicknessTex >= 0 && s.thicknessTex != m.occlusionTex && s.thicknessTex != m.mrTex && m.occlusionTex >= 0) {
            warn("material '" + m.name + "': thickness texture differs from the occlusion and metallic-roughness images "
                 "while an occlusion texture is set; thickness uses its factor only");
            s.thicknessTex = -1;
        }
        m.subsurface = s;
    }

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

void dressGltf(Model& model, const Json& document, size_t material, const std::vector<int>& pictures, Material& m, bool details,
               const std::function<void(const std::string&)>& warn) {
    const Json& j = document["materials"][material];
    Dresser dresser{&model, document, pictures, warn};
    if (details) dresser.loadMacro(j, m);
    else dresser.loadSubsurface(j, m);
}

} // namespace nemi::render
