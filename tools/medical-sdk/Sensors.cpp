#include "Motion.h"
#include "tools/modeling/Modeling.h"
#include <cmath>
#include <set>

namespace aiverse::medical {
using modeling::require;
namespace {
using units::Unit;
struct Adapter { Unit unit; std::vector<std::string> axes; };
const std::map<std::string,Adapter> adapters{
    {"camera",{Unit::Meter,{}}}, {"body",{Unit::Meter,{}}}, {"vr",{Unit::Meter,{}}},
    {"imu",{Unit::MetersPerSecondSquared,{"x","y","z"}}},
    {"gaze",{Unit::Ratio,{"x","y","z"}}}, {"ecg",{Unit::Millivolt,{"lead"}}},
    {"eeg",{Unit::Microvolt,{"lead"}}}, {"pulse",{Unit::BeatsPerMinute,{"rate"}}},
    {"pressure",{Unit::Kilopascal,{"systolic","diastolic"}}},
    {"plate",{Unit::Newton,{"x","y","z"}}}
};
int64_t timeOf(const Json& v) {
    const auto t=v.toDouble();
    require(v.isNumber() && std::abs(t)<=series::Recording::kTimeLimit/2 && t==std::trunc(t),"Expected integer microseconds");
    return int64_t(t);
}
Json values(std::initializer_list<double> xs) {
    auto a=Json::array();
    for(auto x:xs) a.push(Json::number(x,6));
    return a;
}
Json pose(double t, bool lose) {
    auto out=Json::object();
    out.set("head",values({0,1.61,0,1}));
    for(int s:{1,-1}) {
        std::string side=s>0?".L":".R";
        const double a=(1-std::cos(t))*(s>0?.76:.19)+.19;
        double x=s*(.163+.28*std::sin(a)),y=1.39-.28*std::cos(a);
        out.set("shoulder"+side,values({s*.163,1.39,-.019,1}));
        out.set("elbow"+side,values({x,y,-.018,.98}));
        if(!lose||s<0) out.set("wrist"+side,values({x+s*.25*std::sin(a),y-.25*std::cos(a),.075,.96}));
        out.set("hip"+side,values({s*.096,.89,-.02,1}));
        out.set("knee"+side,values({s*.077,.45,.005,1}));
        out.set("ankle"+side,values({s*.09,.09,-.02,1}));
    }
    return out;
}
}

Json capture(std::string id,std::string kind,const Json& sync,const ReadSample& read) {
    require(adapters.count(kind),"Unknown source type");
    auto stream=Json::object(),rows=Json::array();
    stream.set("id",Json::string(id));stream.set("kind",Json::string(kind));stream.set("sync",sync);
    stream.set("unit",Json::string(std::string(units::symbol(adapters.at(kind).unit))));
    int64_t t=0,prev=-series::Recording::kTimeLimit;
    Json data;
    size_t bytes=0;
    while(read(t,data)) {
        bytes+=data.dump(-1).size()+32;
        require(bytes<=series::Recording::kBytes,"Capture exceeds recording budget");
        require(t>prev && rows.size()<65536,"Capture limit or non-monotonic clock");
        auto row=Json::array();row.push(Json::number(t));row.push(std::move(data));
        rows.push(std::move(row));prev=t;data=Json{};
    }
    stream.set("samples",std::move(rows));
    return stream;
}

Json exampleSession() {
    auto doc=Json::parse(R"({"version":1,"virtual":true,"streams":[]})");
    auto add=[&](std::string kind,int64_t skew,auto fn){
        int i=0;
        auto sync=Json::array();sync.push(values({double(skew),0}));
        doc.member("streams").push(capture("demo-"+kind,kind,sync,[&](int64_t& time,Json& payload){
            if(i>80)return false;
            time=i*50000+skew;
            payload=fn(i*6.283185307179586/80,i);
            ++i;return true;
        }));
    };
    add("camera",0,[](double t,int i){return pose(t,i>=54&&i<=58);});
    add("plate",25000,[](double t,int){return values({0,682+12*std::sin(t),0});});
    add("imu",-4000,[](double t,int){return values({std::sin(t),9.81,std::cos(t)});});
    add("gaze",0,[](double t,int){return values({std::sin(t),0,std::cos(t)});});
    add("ecg",0,[](double t,int){return values({.6*std::sin(5*t)});});
    add("eeg",0,[](double t,int){return values({12*std::cos(7*t)});});
    add("pulse",0,[](double t,int){return values({72+3*std::sin(t)});});
    add("pressure",0,[](double,int){return values({16,10});});
    return doc;
}

std::vector<Stream> synchronize(const Json& session,int64_t maxGapUs) {
    const auto& sources=session["streams"];
    require(session["version"].toDouble()==1 && sources.isArray() && sources.size() && sources.size()<=16,
            "Expected a version 1 session with 1–16 streams");
    std::set<std::string> ids;
    std::vector<Stream> result;
    size_t total=0;
    for(const auto& src:sources.items()){
        auto& s=result.emplace_back();
        s.id=src.getStr("id");s.kind=src.getStr("kind");
        require(!s.id.empty()&&s.id.size()<=40&&s.id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")==std::string::npos
                &&ids.insert(s.id).second,"Invalid or repeated source ID");
        require(adapters.count(s.kind),"Unsupported sensor");
        const auto& spec=adapters.at(s.kind);
        require(src.getStr("unit")==units::symbol(spec.unit),"Incorrect sensor unit for "+s.id);
        std::vector<int64_t> corrections;
        require(src["sync"].isArray()&&src["sync"].size()&&src["sync"].size()<=256,"Supply local/session sync pairs");
        for(const auto& pair:src["sync"].items()){
            require(pair.isArray()&&pair.size()==2,"Invalid clock pair");
            corrections.push_back(timeOf(pair[1])-timeOf(pair[0]));
        }
        std::sort(corrections.begin(),corrections.end());
        s.offsetUs=(corrections[corrections.size()/2]+corrections[(corrections.size()-1)/2])/2;
        s.residualUs=std::max(s.offsetUs-corrections.front(),corrections.back()-s.offsetUs);
        for(const auto& axis:spec.axes)
            require(s.signals.add(s.id+"."+axis,s.id,spec.unit,s.offsetUs,maxGapUs),"Invalid channel");
        const auto& rows=src["samples"];
        require(rows.isArray() && rows.size() && (total+=rows.size())<=65536,"Invalid recording length");
        for(const auto& row:rows.items()){
            require(row.isArray()&&row.size()==2,"Expected [localUs,payload]");
            auto local=timeOf(row[0]),time=local+s.offsetUs;
            require(std::abs(time)<=series::Recording::kTimeLimit && (s.times.empty()||time>s.times.back()),"Non-monotonic or out-of-range clock");
            s.times.push_back(time);
            const auto& data=row[1];
            if(data.isNull()||(data.isObject()&&!data.size())||
               (data.isArray()&&std::any_of(data.items().begin(),data.items().end(),[](const Json& x){return x.isNull();})))++s.missing;
            if(spec.axes.empty()){
                require(data.isNull()||(data.isObject()&&data.size()<=64),"Expected landmarks in metres");
                for(const auto& [name,joint]:data.members()){
                    require(!name.empty()&&name.size()<=48&&joint.isArray()&&joint.size()==4,"Invalid landmark");
                    for(auto& value:joint.items())require(value.isNumber()&&std::abs(value.toDouble())<=100,"Invalid coordinates");
                    require(joint[3].toDouble()>=0&&joint[3].toDouble()<=1,"Invalid confidence");
                }
                s.poses.push_back(data);
            } else {
                require(data.isNull()||(data.isArray()&&data.size()==spec.axes.size()),"Wrong channel count");
                for(size_t k=0;k<spec.axes.size();++k){
                    std::optional<Fixed> value;
                    if(!data[k].isNull()){
                        require(data[k].isNumber()&&std::abs(data[k].toDouble())<1e7,"Invalid channel value");
                        value=data[k].fx();
                    }
                    require(s.signals.record(k,local,value),"Unable to record sample");
                }
            }
        }
    }
    return result;
}
} // namespace aiverse::medical
