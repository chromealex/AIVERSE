#include "FacilityFlow.h"
#include "PatientFields.h"

namespace aiverse::medical {
using namespace fields;
Json exampleHospital(){
    // Four-metre bays on two aligned floors. Two independent lift shafts.
    auto doc=Json::parse(R"FAC({
      "version":1,
      "journey":{"from":"entry","to":"imaging","mode":"wheelchair"},
      "layout":{"name":"Teaching centre","rooms":[],"edges":[],"resources":[
        {"id":"team-a","kind":"staff","room":"imaging","start":0,"end":120},
        {"id":"team-b","kind":"staff","room":"imaging","start":80,"end":360},
        {"id":"scanner","kind":"equipment","room":"imaging","start":0,"end":360},
        {"id":"chair","kind":"wheelchair","room":"entry","start":0,"end":360},
        {"id":"cart","kind":"stretcher","room":"entry","start":0,"end":360}
      ]},
      "flow":{"seed":17,"count":24,"horizon":180,"interval":4,"peakStart":20,"peakEnd":44,
        "service":8,"evacuate":-1,"exit":"entry","origin":"entry","destination":"imaging","appointments":[]},
      "camera":{"width":320,"height":240,"eye":[6,9,13],"target":[6,1,4],"fov":55,"variation":0}
    })FAC");
    auto& layout=doc.member("layout");
    const char* ids[]={"entry","hall","east","west","waiting","supply","ward","upper","imaging","therapy","office","store"};
    const char* names[]={"Reception","Hall","East lift","West lift","Waiting area","Supplies",
        "Ward","Landing","Imaging","Therapy","Office","Storage"};
    for(int i=0;i<12;++i){
        auto r=Json::object();r.set("id",Json::string(ids[i]));r.set("name",Json::string(names[i]));
        r.set("floor",num(i/6));r.set("x",num(i%3));r.set("z",num(i%6/3));r.set("clearance",num(240));
        layout.member("rooms").push(std::move(r));
    }
    auto add=[&](const std::string& id,int a,int b,int width,const std::string& kind="door"){
        auto e=Json::object();e.set("id",Json::string(id));e.set("kind",Json::string(kind));
        e.set("from",Json::string(ids[a]));e.set("to",Json::string(ids[b]));
        e.set("width",num(width));e.set("closed",Json::fromBool(false));
        if(kind=="lift")e.set("depth",num(245));
        layout.member("edges").push(std::move(e));
    };
    for(int k:{0,6}){
        const std::string prefix=k?"upper-":"lower-";
        add(prefix+"front",k,k+1,160);add(prefix+"east",k+1,k+2,155);
        add(prefix+"west",k,k+3,150);add(prefix+"rear",k+3,k+4,150);
        add(prefix+"back",k+4,k+5,140);add(prefix+"side",k+2,k+5,145);
        add(prefix+"centre",k+1,k+4,100);
    }
    add("east-lift",2,8,145,"lift");add("west-lift",3,9,135,"lift");add("stair",1,7,120,"stairs");
    return doc;
}
Json hospital(const Json& request){
    require(request.isObject(),"Expected facility request");
    auto doc=request.has("document")?request["document"]:exampleHospital();
    integer(doc["version"],1,1);
    auto out=Json::object();
    out.set("route",hospitalRoute(doc["layout"],request.has("journey")?request["journey"]:doc["journey"]));
    const auto action=request.getStr("action","route");
    if(action=="flow"){
        facility::Stream stream(doc["flow"]);
        int t=request.has("tick")?integer(request["tick"],0,stream.horizon):stream.horizon;
        auto run=facility::simulate(doc["layout"],stream,t,true);
        run.report.set("arrivals",stream.journal());
        out.set("flow",std::move(run.report));
    }else if(action=="compare"){
        out.set("lab",compareHospitals(doc,request.has("repeats")?integer(request["repeats"],1,12):1));
    }else require(action=="route","Unknown hospital action");
    out.set("document",std::move(doc));return out;
}
}
