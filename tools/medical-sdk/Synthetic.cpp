#include "FacilityFlow.h"
#include "PatientFields.h"
#include "tools/modeling/ProjectionSamples.h"
#include "engine/character/vivid/HumanPreview.h"
#include "engine/core/Random.h"
#include "engine/render/CameraPng.h"
#include "engine/render/CameraExr.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <memory>

namespace aiverse::medical {
namespace {
using namespace fields;
using namespace render;
using V=float3;
constexpr std::array<const char*,17> joints={"nose","eye.L","eye.R","ear.L","ear.R",
    "upperarm_l","upperarm_r","lowerarm_l","lowerarm_r","hand_l","hand_r",
    "thigh_l","thigh_r","calf_l","calf_r","foot_l","foot_r"};
Json xyz(V p){
    auto j=Json::array();for(float v:{p.x,p.y,p.z})j.push(Json::number(v,6));return j;
}
V vector3(const Json& j){
    count(j,3,3);
    for(auto& a:j.items())require(a.isNumber()&&std::abs(a.toDouble())<=500,"Invalid camera coordinate");
    return {float(j[0].toDouble()),float(j[1].toDouble()),float(j[2].toDouble())};
}
struct Pixel {float depth=0;V normal{},rgb{.025f,.04f,.06f};int id=0,category=0;};
struct Lens {
    int w,h;
    Camera camera;
    mat4 view,projection;
    V light;
    std::vector<Pixel> pixels;
    uint64_t budget=120000000;
    explicit Lens(const Json& settings,int variation){
        w=integer(settings["width"],64,640);h=integer(settings["height"],64,480);
        V eye=vector3(settings["eye"]);camera.target=vector3(settings["target"]);
        auto offset=eye-camera.target;
        camera.distance=length(offset);require(camera.distance>.25f&&camera.distance<450,"Invalid camera distance");
        camera.yaw=std::atan2(offset.x,offset.z);
        camera.pitch=std::atan2(offset.y,std::hypot(offset.x,offset.z));
        camera.fovY=integer(settings["fov"],15,110)*.01745329252f;camera.zNear=.05f;
        view=camera.view();projection=camera.proj(float(w)/h,false)*view;
        light=normalize(settings.has("light")?vector3(settings["light"]):V{std::sin(float(variation)),1,.6f});
        pixels.resize(size_t(w)*h);
    }
    V project(V p)const{
        auto c=projection*float4{p.x,p.y,p.z,1};
        return {(c.x/c.w*.5f+.5f)*w-.5f,(.5f-c.y/c.w*.5f)*h-.5f,1.f/c.w};
    }
    // Clip at the near plane before perspective division. All attachments
    // use the same centre sample, reciprocal depth and winning primitive.
    void triangle(V a,V b,V c,V color,int id,int category){
        V n=normalize(cross(b-a,c-a));
        if(dot(n,camera.eye()-a)<0)n=-n;
        V rgb=color*(.32f+.68f*std::max(0.f,dot(n,light)));
        V polygon[4];int size=0;V prev=c;
        auto dist=[&](V p){return -view.transformPoint(p).z-camera.zNear;};
        float before=dist(prev);
        for(V cur:{a,b,c}){
            float after=dist(cur);
            if((before<0)!=(after<0))polygon[size++]=lerp(prev,cur,before/(before-after));
            if(after>=0)polygon[size++]=cur;
            prev=cur;before=after;
        }
        for(int i=2;i<size;++i)
            modeling::triangleSamples(project(polygon[0]),project(polygon[i-1]),project(polygon[i]),w,h,budget,
                [&](int index,float inv){
                    auto& p=pixels[index];
                    if(inv>0&&(!p.depth||inv*p.depth>1.f))p={1.f/inv,n,rgb,id,category};
                });
    }
    void box(V lo,V hi,V color,int id,int category){
        V corners[8];
        for(int i=0;i<8;++i)corners[i]={i&1?hi.x:lo.x,i&2?hi.y:lo.y,i&4?hi.z:lo.z};
        constexpr int faces[6][4]={{0,1,3,2},{4,5,7,6},{0,1,5,4},{2,3,7,6},{0,2,6,4},{1,3,7,5}};
        for(auto& f:faces)for(int j=2;j<4;++j)
            triangle(corners[f[0]],corners[f[j-1]],corners[f[j]],color,id,category);
    }
    void encode(SyntheticFrame& out)const{
        std::vector<uint8_t> rgb,palette,ids,mask;
        std::vector<float> depth,normals;
        auto byte=[](float v){return uint8_t(std::clamp(v,0.f,1.f)*255+.5f);};
        for(const auto& p:pixels){
            for(float v:{p.rgb.x,p.rgb.y,p.rgb.z})rgb.push_back(byte(std::pow(std::max(0.f,v),1.f/2.2f)));
            rgb.push_back(255);
            for(float v:{p.normal.x,p.normal.y,p.normal.z}){
                normals.push_back(v);palette.push_back(byte(.5f+.5f*v));depth.push_back(p.depth);
            }
            normals.push_back(p.depth?1.f:0.f);palette.push_back(255);depth.push_back(p.depth?1.f:0.f);
            ids.insert(ids.end(),{uint8_t(p.id),uint8_t(p.id>>8),uint8_t(p.id>>16),255});
            mask.insert(mask.end(),{uint8_t(p.category),uint8_t(p.category),uint8_t(p.category),255});
        }
        auto png=[&](const char* name,const auto& bytes){require(cameraEncodePngRgba8(w,h,bytes,out.files[name]),"PNG encoding failed");};
        png("rgb.png",rgb);png("ids.png",ids);png("mask.png",mask);png("normals.png",palette);
        require(cameraEncodeExrFloat(w,h,depth,out.files["depth.exr"])&&
                cameraEncodeExrFloat(w,h,normals,out.files["normals.exr"]),"EXR encoding failed");
    }
};

struct Actor {int id,mode,variant;std::array<V,17> points;V gaze;};
Actor submit(Lens& lens,const facility::Sample& who,const Model& model,int variant,float height){
    const float scale=height/(model.boundsMax.y-model.boundsMin.y);
    const float yaw=who.dx||who.dz?std::atan2(float(who.dx),float(who.dz)):0.f;
    V pos{who.x*.01f,who.y*.01f,who.z*.01f};
    auto base=mat4::translate(pos)*mat4::rotateY(yaw);
    auto root=base*mat4::scale({scale,scale,scale})*mat4::translate({0,-model.boundsMin.y,0});
    if(who.mode==1)root=base*mat4::translate({0,.53f-height*.53f,0})*
        mat4::scale({scale,scale,scale})*mat4::translate({0,-model.boundsMin.y,0});
    if(who.mode==2)root=base*mat4::trs({0,.92f,height*.5f},quat::axisAngle({1,0,0},-1.57079633f),
        {scale,scale,scale})*mat4::translate({0,-model.boundsMin.y,0});
    std::vector<mat4> pose(model.nodes.size());
    for(int index:model.order){
        const auto& node=model.nodes[index];auto rotation=node.r;
        if(who.mode==1){
            if(node.name.starts_with("thigh_"))rotation=quat::axisAngle({1,0,0},-1.57079633f);
            if(node.name.starts_with("calf_"))rotation=quat::axisAngle({1,0,0},1.57079633f);
        }
        auto& transform=pose[index];
        transform=(node.parent<0?root:pose[node.parent])*mat4::trs(node.t,rotation,node.s);
        if(node.mesh<0)continue;
        for(auto& primitive:model.meshes[node.mesh].primitives){
            auto color=model.materials.at(primitive.material).baseColor;
            auto point=[&](size_t i){return transform.transformPoint(model.vertices.at(model.indices.at(i)).pos);};
            for(size_t i=primitive.firstIndex;i<primitive.firstIndex+primitive.indexCount;i+=3)
                lens.triangle(point(i),point(i+1),point(i+2),{color.x,color.y,color.z},who.id,1);
        }
    }
    if(who.mode){
        auto support=[&](V a,V b){
            auto x=base.transformPoint(a),y=base.transformPoint(b);
            lens.box(min3(x,y),max3(x,y),{.12f,.28f,.35f},2000+who.id,3);
        };
        if(who.mode==1){
            support({-.34f,.32f,-.18f},{.34f,.43f,.37f});
            support({-.34f,.39f,-.19f},{.34f,.94f,-.12f});
        }else support({-.4f,.59f,-1.04f},{.4f,.75f,1.04f});
    }
    Actor actor{};actor.id=who.id;actor.mode=who.mode;actor.variant=variant;
    for(size_t j=0;j<joints.size();++j){
        int index=model.findNode(joints[j]);require(index>=0,"Missing VIVID landmark");
        actor.points[j]=pose[index].transformPoint({});
    }
    actor.gaze=normalize(root.transformPoint({0,0,1})-root.transformPoint({}));
    return actor;
}

Json annotations(const Lens& lens,const std::vector<Actor>& people,int tick){
    auto data=Json::object(),images=Json::array(),im=Json::object();
    im.set("id",num(tick+1));im.set("width",num(lens.w));im.set("height",num(lens.h));
    im.set("file_name",Json::string("rgb.png"));images.push(im);data.set("images",images);
    auto categories=Json::parse(R"([{"id":1,"name":"person","supercategory":"person","skeleton":[[6,8],[8,10],[7,9],[9,11],[6,7],[6,12],[7,13],[12,13],[12,14],[14,16],[13,15],[15,17]]}])");
    auto labels=Json::array();for(auto j:joints)labels.push(Json::string(j));
    categories.at(0).set("keypoints",labels);data.set("categories",categories);
    auto records=Json::array(),poses=Json::array();
    for(const auto& a:people){
        Json record=Json::object(),world=Json::array(),keys=Json::array();
        int visible=0;
        for(auto p:a.points){
            world.push(xyz(p));float2 uv;
            bool in=lens.camera.worldToScreen(p,float(lens.w),float(lens.h),uv)&&uv.x>=0&&uv.y>=0&&uv.x<lens.w&&uv.y<lens.h;
            int visibility=0;
            if(in){
                const auto& sample=lens.pixels[int(uv.y)*lens.w+int(uv.x)];
                visibility=sample.id==a.id&&std::abs(sample.depth+lens.view.transformPoint(p).z)<.20f?2:1;
                ++visible;
            }
            keys.push(Json::number(in?uv.x:0,5));keys.push(Json::number(in?uv.y:0,5));keys.push(num(visibility));
        }
        record.set("id",num(a.id));record.set("image_id",num(tick+1));record.set("category_id",num(1));
        record.set("keypoints",keys);record.set("num_keypoints",num(visible));
        int xmin=lens.w,ymin=lens.h,xmax=-1,ymax=-1,area=0;
        for(int y=0;y<lens.h;++y)for(int x=0;x<lens.w;++x)if(lens.pixels[y*lens.w+x].id==a.id){
            xmin=std::min(xmin,x);ymin=std::min(ymin,y);xmax=std::max(xmax,x);ymax=std::max(ymax,y);++area;
        }
        if(area){
            auto box=Json::array();for(int v:{xmin,ymin,xmax-xmin+1,ymax-ymin+1})box.push(num(v));
            record.set("bbox",box);record.set("area",num(area));record.set("iscrowd",num(0));records.push(record);
        }
        auto pose=Json::object();pose.set("id",num(a.id));pose.set("mode",Json::string(facility::profiles[a.mode].id));
        pose.set("variant",num(a.variant));pose.set("joints",std::move(world));pose.set("pixels",std::move(keys));
        pose.set("gaze",xyz(a.gaze));pose.set("gazeOrigin",xyz((a.points[1]+a.points[2])*.5f));
        poses.push(std::move(pose));
    }
    data.set("annotations",std::move(records));data.set("poses",std::move(poses));return data;
}
}

SyntheticFrame captureHospital(const Json& doc,int tick){
    using namespace fields;
    integer(doc["version"],1,1);
    const auto& settings=doc["camera"];int variation=integer(settings["variation"],0,1000000);
    int floor=settings.has("floor")?integer(settings["floor"],0,7):0;
    Lens lens(settings,variation);
    facility::Layout layout(doc["layout"]);facility::Stream stream(doc["flow"]);
    const auto run=facility::simulate(doc["layout"],stream,tick,true);
    int tiles=0;float y=3.5f*floor;
    for(const auto& room:layout.rooms)if(room.floor==floor){
        float x=room.x*4.f,z=room.z*4.f;
        lens.box({x+.025f,y-.1f,z+.025f},{x+3.975f,y,z+3.975f},{.22f,.31f,.35f},4000+tiles++,2);
    }
    require(tiles>0,"Camera floor is empty");
    if(settings.has("occluders")){
        count(settings["occluders"],0,32);
        int id=5000;
        for(const auto& item:settings["occluders"].items()){
            auto lo=vector3(item["min"]),hi=vector3(item["max"]);
            require(lo.x<hi.x&&lo.y<hi.y&&lo.z<hi.z,"Invalid occluder");
            lens.box(lo,hi,{.21f,.46f,.49f},id++,4);
        }
    }
    std::array<std::unique_ptr<Model>,3> assets;
    std::vector<Actor> actors;
    for(auto& who:run.frame){
        if(who.y/350!=floor)continue;
        require(actors.size()<64,"More than 64 actors in the selected floor capture");
        int variant=(who.id+variation)%3;
        if(!assets[variant]){
            auto dna=vivid::HumanDNA::preset(variant==0?"warm":variant==1?"cool":"neutral");
            vivid::HumanFigureOutfit outfit;
            outfit.top=variant==0?V{.66f,.25f,.1f}:variant==1?V{.12f,.46f,.56f}:V{.4f,.26f,.55f};
            assets[variant]=vivid::generateHumanFigure(dna,vivid::GroomQuality::Low,vivid::HumanMaterialQuality::Low,outfit).head;
        }
        actors.push_back(submit(lens,who,*assets[variant],variant,1.60f+.09f*variant));
    }
    SyntheticFrame result;
    auto meta=annotations(lens,actors,tick);
    meta.set("tick",num(tick));meta.set("camera",settings);meta.set("light",xyz(lens.light));
    meta.set("tracksCm",run.report["tracks"]);
    auto projection=Json::array();
    for(int r=0;r<4;++r)for(int c=0;c<4;++c)projection.push(Json::number(lens.projection.at(r,c),9));
    meta.set("viewProjectionRowMajor",projection);
    meta.set("classes",Json::parse(R"(["background","person","floor","transport","screen"])"));
    result.metadata=std::move(meta);lens.encode(result);return result;
}
}
