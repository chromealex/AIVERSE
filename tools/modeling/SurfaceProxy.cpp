#include "SurfaceProxy.h"
#include "apps/editor/fledge/SurfaceSides.h"
#include "engine/render/ImpostorMaskBounds.h"
#include <algorithm>
#include <limits>

namespace nemi::modeling {
namespace {
float component(float3 v, int a) { return a == 0 ? v.x : a == 1 ? v.y : v.z; }
void checkTexture(const Model& m, int id) {
    require(size_t(id) < m.images.size(), "surface proxy: invalid texture index");
    const auto& im = m.images[size_t(id)];
    require(im.width > 0 && im.height > 0 && im.rgba.size() == size_t(im.width)*size_t(im.height)*4,
            "surface proxy: texture CPU pixels unavailable");
}
void addLooks(const Model& m, fledge::SurfaceSource& to) {
    std::vector<int32_t> used(m.images.size(), -1);
    const auto picture = [&](int id) {
        if (id < 0) return -1;
        auto& number = used[size_t(id)];
        if (number < 0) {
            const auto& im = m.images[size_t(id)];
            number = int32_t(to.pictures.size());
            to.pictures.push_back({int64_t(to.px.size()), im.width, im.height, im.repeat, im.nearest});
            to.px.insert(to.px.end(), im.rgba.begin(), im.rgba.end());
        }
        return int(number);
    };
    for (const auto& mt : m.materials)
        to.looks.push_back({mt.baseColor.x, mt.baseColor.y, mt.baseColor.z, mt.baseColor.w, mt.metallic, mt.roughness, mt.normalScale,
                            mt.occlusionStrength, mt.alphaCutoff, mt.uvRotation, mt.uvOffset.x, mt.uvOffset.y, mt.uvScale.x,
                            mt.uvScale.y, picture(mt.baseTex), picture(mt.mrTex), picture(mt.normalTex), picture(mt.occlusionTex),
                            mt.alpha == AlphaMode::Mask, mt.doubleSided, mt.vertexColors});
}
struct Face { float3 u,v,n; float loU,hiU,loV,hiV,depth; };
}
Build bakeSurfaceProxy(const Model& src, const Json& options) {
    require(options.isObject(), "surface proxy: options must be an object");
    for(auto& [k,v]:options.members())require(k=="mode"||k=="axis"||k=="resolution"||k=="fit", "surface proxy: unknown option '"+k+"'");
    for(const char* key:{"mode","axis","fit"})require(!options.has(key)||options[key].isString(),std::string("surface proxy: string required for ")+key);
    const auto mode=options.getStr("mode","box"),axis=options.getStr("axis","auto");
    require(mode=="plane"||mode=="box", "surface proxy: mode must be plane or box");
    require(axis=="auto"||axis=="x"||axis=="y"||axis=="z", "surface proxy: axis must be auto, x, y or z");
    const auto fit = parseImpostorFit(options.getStr("fit","auto"));
    int resolution=options.getInt("resolution",128);
    require(!options.has("resolution")||(options["resolution"].isNumber()&&options["resolution"].toDouble()==resolution),"surface proxy: integer resolution required");
    require(resolution>=16&&resolution<=512, "surface proxy: resolution must be 16..512 per face");
    require(src.skins.empty()&&src.clips.empty()&&src.variants.empty(), "surface proxy: animated models and material variants are unsupported");
    require(src.vertices.size()<=2000000&&src.indices.size()<=6000000,"surface proxy: source budget exceeded");
    for(const auto& mt:src.materials){
        require(mt.shading==ShadingModel::Pbr&&!mt.shaderGraph&&!mt.transparent&&!alphaBlended(mt.alpha)&&
                mt.team==TeamMode::None&&mt.fixedLight.w==0,"surface proxy: requires static PBR opaque/masked materials without team colour or graphs");
        require(mt.emissive.x==0&&mt.emissive.y==0&&mt.emissive.z==0&&mt.emissiveTex<0,
                "surface proxy: emissive materials are unsupported");
        for(int id:{mt.baseTex,mt.mrTex,mt.normalTex,mt.occlusionTex})if(id>=0)checkTexture(src,id);
    }
    fledge::SurfaceSource source;
    addLooks(src,source);
    float3 mn{1e30f,1e30f,1e30f},mx{-1e30f,-1e30f,-1e30f};
    for(int ni:src.order){
        const auto& node=src.nodes.at(size_t(ni));if(node.mesh<0)continue;
        const mat4 xf=src.bindWorld.at(size_t(ni)),normal=xf.normalMatrix();
        const float det=dot(xf.transformDir({1,0,0}),cross(xf.transformDir({0,1,0}),xf.transformDir({0,0,1})));
        require(std::isfinite(det)&&std::abs(det)>1e-12f,"surface proxy: degenerate node transform");
        for(const auto& p:src.meshes.at(size_t(node.mesh)).primitives){
            require(!p.morphTargets&&p.jointPalette.empty(),"surface proxy: morph/skin primitives unsupported");
            require(p.indexCount%3==0&&size_t(p.firstIndex)+p.indexCount<=src.indices.size(),"surface proxy: invalid primitive");
            require(p.material>=0&&size_t(p.material)<src.materials.size(),"surface proxy: invalid material");
            for(uint32_t i=0;i<p.indexCount;i+=3){fledge::SurfaceVertex t[3];
                for(int k=0;k<3;++k){auto v=src.vertices.at(src.indices[p.firstIndex+i+k]);
                    v.pos=xf.transformPoint(v.pos);v.nrm=normalize(normal.transformDir(v.nrm));
                    auto tangent=normalize(xf.transformDir({v.tangent.x,v.tangent.y,v.tangent.z}));
                    v.tangent={tangent.x,tangent.y,tangent.z,v.tangent.w*(det<0?-1.f:1.f)};
                    require(std::isfinite(v.pos.x)&&std::isfinite(v.pos.y)&&std::isfinite(v.pos.z)&&length(v.pos)<1e7f&&
                            std::isfinite(v.uv.x)&&std::isfinite(v.uv.y),"surface proxy: nonfinite/out-of-range vertex");
                    const auto part=[&](int shift){return float((v.color>>shift)&255)/255;};
                    t[k]={v.pos.x,v.pos.y,v.pos.z,v.nrm.x,v.nrm.y,v.nrm.z,v.uv.x,v.uv.y,v.tangent.x,v.tangent.y,v.tangent.z,v.tangent.w,
                          part(0),part(8),part(16),part(24)};
                    mn=min3(mn,v.pos);mx=max3(mx,v.pos);
                }
                if(det<0)std::swap(t[1],t[2]);
                source.vertices.insert(source.vertices.end(),t,t+3);source.look.push_back(p.material);
                require(source.look.size()<=1000000,"surface proxy: transformed triangle budget exceeded");
            }
        }
    }
    require(!source.look.empty(),"surface proxy: empty source");
    float3 extent=mx-mn;
    int thin=extent.x<=extent.y&&extent.x<=extent.z?0:extent.y<=extent.z?1:2;
    int selected=axis=="auto"?thin:axis=="x"?0:axis=="y"?1:2;
    if(mode=="plane")require(component(extent,selected)<=std::max({extent.x,extent.y,extent.z})*.25f,
                              "surface proxy: plane requires a thin source (thickness <= 25% of largest extent); use box");
    std::vector<Face> faces;
    const float3 units[3]={{1,0,0},{0,1,0},{0,0,1}};
    for(int a=0;a<3;++a)if(mode=="box"||a==selected)for(int sign:{1,-1}){
        Face f{};f.n=units[a]*float(sign);f.u=units[(a+1)%3];f.v=cross(f.n,f.u);
        f.loU=f.loV=1e30f;f.hiU=f.hiV=f.depth=-1e30f;
        for(int c=0;c<8;++c){float3 p{c&1?mx.x:mn.x,c&2?mx.y:mn.y,c&4?mx.z:mn.z};
            f.loU=std::min(f.loU,dot(p,f.u));f.hiU=std::max(f.hiU,dot(p,f.u));
            f.loV=std::min(f.loV,dot(p,f.v));f.hiV=std::max(f.hiV,dot(p,f.v));f.depth=std::max(f.depth,dot(p,f.n));}
        if(f.hiU-f.loU>1e-6f&&f.hiV-f.loV>1e-6f)faces.push_back(f);
    }
    require(!faces.empty(),"surface proxy: source has no surface area");
    // A four-pixel gutter isolates charts and dilates RGB without closing alpha holes.
    constexpr int gutter=4;const int tile=resolution+2*gutter,cols=3,rows=int((faces.size()+2)/3);
    Build result;result.model=std::make_unique<Model>();auto& out=*result.model;
    for(const char* name:{"baseColor","normal","metallicRoughnessOcclusion"}){
        Image im;im.name=name;im.width=cols*tile;im.height=rows*tile;im.repeat=false;
        im.rgba.resize(size_t(im.width)*im.height*4);out.images.push_back(std::move(im));}
    Material material;material.name="surfaceProxy";material.baseTex=0;material.normalTex=1;material.mrTex=2;material.occlusionTex=2;
    material.metallic=material.roughness=1;material.alpha=AlphaMode::Mask;material.vertexColors=false;
    out.materials.push_back(material);out.nodes.emplace_back();out.nodes[0].mesh=0;
    // RTS LOD maps nodes by name. Baked vertices already include all source transforms.
    std::string rootName="__nemi_surface_proxy";while(src.findNode(rootName)>=0)rootName+="_";
    out.nodes[0].name=rootName;out.meshes.emplace_back();
    Json charts = Json::array();
    double originalArea = 0, chosenArea = 0;
    int64_t work=0;uint64_t covered=0;float maxDepth=0;
    for(size_t fi=0;fi<faces.size();++fi){
        const auto f=faces[fi];const int tx=int(fi%cols)*tile,ty=int(fi/cols)*tile;
        std::vector<float> depth(size_t(resolution)*resolution,-std::numeric_limits<float>::infinity());
        const fledge::SurfaceSheet sheet{out.images[0].width,out.images[0].rgba,out.images[1].rgba,out.images[2].rgba};
        fledge::drawSurfaceSide(source,{f.u.x,f.u.y,f.u.z,f.v.x,f.v.y,f.v.z,f.n.x,f.n.y,f.n.z,f.loU,f.hiU,f.loV,f.hiV},
                                sheet,tx+gutter,ty+gutter,resolution,depth,work);
        ImpostorMaskBounds mask;
        size_t faceCovered=0;
        for (int y=0; y<resolution; ++y) for (int x=0; x<resolution; ++x) {
            const float d=depth[size_t(y)*resolution+x];
            if (!std::isfinite(d)) continue;
            mask.include(x,y);
            ++faceCovered;
            maxDepth=std::max(maxDepth,f.depth-d);
        }
        if(!faceCovered)continue;
        covered+=faceCovered;
        // Dilation propagates attributes only; coverage alpha stays untouched, including holes.
        fledge::growSurfaceSide(sheet,tx,ty,tile,gutter);
        const auto rect=mask.select(resolution,resolution,fit);
        const double area=double(f.hiU-f.loU)*(f.hiV-f.loV);
        originalArea+=area;
        chosenArea+=area*rect.area()/(resolution*resolution);
        Json chart=Json::object();
        chart.set("direction",Json::string(f.n.x>0?"+X":f.n.x<0?"-X":f.n.y>0?"+Y":f.n.y<0?"-Y":f.n.z>0?"+Z":"-Z"));
        auto bounds=Json::array();
        for(int value:{rect.left,rect.top,rect.right,rect.bottom}) bounds.push(Json::number(int64_t(value)));
        chart.set("bounds",bounds);
        chart.set("x",Json::number(int64_t(tx+gutter)));
        chart.set("y",Json::number(int64_t(ty+gutter)));
        charts.push(chart);
        uint32_t first=uint32_t(out.vertices.size());
        for(int corner:{0,1,3,2}) {
            const int x=corner&1?rect.right:rect.left;
            const int y=corner&2?rect.bottom:rect.top;
            const float u=f.loU+(f.hiU-f.loU)*float(x)/resolution;
            const float v=f.loV+(f.hiV-f.loV)*float(y)/resolution;
            ModelVertex vert;vert.pos=f.u*u+f.v*v+f.n*f.depth;vert.nrm=f.n;vert.tangent={f.u.x,f.u.y,f.u.z,1};
            vert.uv={float(tx+gutter+x)/out.images[0].width,float(ty+gutter+y)/out.images[0].height};
            out.vertices.push_back(vert);
        }
        out.indices.insert(out.indices.end(),{first,first+1,first+2,first,first+2,first+3});
    }
    require(!out.indices.empty(),"surface proxy: no visible covered texels");
    Primitive primitive;primitive.indexCount=uint32_t(out.indices.size());primitive.vertexCount=uint32_t(out.vertices.size());out.meshes[0].primitives.push_back(primitive);out.finalize();
    auto& r=result.report;r=Json::object();r.set("sourceTriangles",Json::number(int64_t(source.look.size())));r.set("proxyTriangles",Json::number(int64_t(out.indices.size()/3)));
    r.set("mode",Json::string(mode));r.set("axis",Json::string(selected==0?"x":selected==1?"y":"z"));
    r.set("charts",charts);
    r.set("resolution",Json::number(int64_t(resolution)));
    r.set("fit",Json::string(options.getStr("fit","auto")));
    r.set("originalArea",Json::number(originalArea,9));
    r.set("chosenArea",Json::number(chosenArea,9));
    r.set("areaSaved",Json::number(1-chosenArea/originalArea,6));
    r.set("coverage",Json::number(double(covered)/(faces.size()*resolution*resolution),6));r.set("sampledDepthError",Json::number(double(maxDepth),6));
    r.set("textureBytes",Json::number(int64_t(out.images[0].rgba.size()*3)));
    r.set("warning",Json::string("Directional surface approximation for distant rigid scenery. No parallax or relighting of hidden surfaces. Coverage is sampled; inspect holes, silhouette and oblique views. sampledDepthError is not a certified geometric error bound."));
    return result;
}
}
