#include "Rehab.h"
#include "Motion.h"
#include "tools/modeling/Modeling.h"
#include "engine/sim/ScenarioTimeline.h"
#include <algorithm>
#include <cmath>
#include <optional>
#include <set>

namespace aiverse::medical {
namespace {
using modeling::require;
using Value=std::optional<double>;
Json n(double v){return Json::number(v,6);}
double field(const Json& obj,const std::string& key,double lo,double hi,bool whole=false){
    const auto& x=obj[key];
    double v=x.toDouble();
    require(x.isNumber()&&std::isfinite(v)&&v>=lo&&v<=hi&&(!whole||v==std::floor(v)),"Invalid "+key);
    return v;
}
void put(Json& dst,const std::string& key,Value x){if(x)dst.set(key,n(*x));}
double distance(const Json& a,const Json& b,bool horizontal=false){
    return std::hypot(a[0].toDouble()-b[0].toDouble(),horizontal?0.:a[1].toDouble()-b[1].toDouble(),a[2].toDouble()-b[2].toDouble());
}
Value angle(const Json& frame,const std::string& id){
    if(frame["angles"].has(id))return frame["angles"][id].toDouble();
    if(!id.starts_with("shoulder."))return {};
    const auto& p=frame["joints"];
    const auto& a=p[id];const auto& b=p["elbow"+id.substr(id.size()-2)];
    if(!a.isArray()||!b.isArray()||distance(a,b)<.0001)return {};
    return std::acos(std::clamp((a[1].toDouble()-b[1].toDouble())/distance(a,b),-1.,1.))*57.295779513;
}
struct Clip {
    Json frames,stats=Json::object();
    int64_t start=0,duration=0,gap=0;
    int64_t time(size_t i)const{return frames[i].getInt("us")-start;}
    Clip(const Json& session,const std::string& joint){
        auto req=Json::parse(R"({"render":false})");req.set("session",session);
        auto report=analyze(req);
        frames=std::move(report.member("frames"));
        require(frames.size()>1&&report["session"]["settings"].has("source"),"Use a pose recording with at least two frames");
        gap=int64_t(session["settings"]["maxGapMs"].toDouble(150)*1000);
        start=frames[0].getInt("us");duration=time(frames.size()-1);
        const auto other=joint.substr(0,joint.size()-1)+(joint.back()=='L'?"R":"L");
        Value prev,low,high,peak;
        double asym=0,sway=0;
        size_t pairs=0,centers=0,valid=0;
        for(size_t i=0;i<frames.size();++i){
            auto& f=frames.at(i);
            auto a=angle(f,joint),b=angle(f,other);
            put(f,"angle",a);
            const auto dt=i?time(i)-time(i-1):0;
            if(dt>gap)f.set("break",Json::fromBool(true));
            if(a){
                ++valid;low=std::min(low.value_or(*a),*a);high=std::max(high.value_or(*a),*a);
                if(prev&&dt<=gap){
                    auto speed=std::abs(*a-*prev)*1e6/dt;
                    peak=std::max(peak.value_or(0),speed);f.set("speed",n(speed));
                }
                if(b){asym+=std::abs(*a-*b);++pairs;f.set("asymmetry",n(std::abs(*a-*b)));}
            }
            if(i&&dt<=gap&&f.has("center")&&frames[i-1].has("center")){
                auto step=distance(f["center"],frames[i-1]["center"],true);
                sway+=step;++centers;f.set("sway",n(step*1000));
            }
            prev=a;
        }
        stats.set("duration",n(duration/1e6));stats.set("valid",n(valid));stats.set("samples",n(frames.size()));
        if(low){put(stats,"min",low);put(stats,"max",high);stats.set("range",n(*high-*low));}
        put(stats,"peakSpeed",peak);
        if(pairs)stats.set("meanAsymmetry",n(asym/pairs));
        if(centers)stats.set("swayMm",n(sway*1000));
    }
    // Resample only between two valid neighbors. Never bridge a tracker dropout.
    Json sample(double t,size_t& k)const{
        while(k+1<frames.size()&&time(k+1)<=t)++k;
        const auto& a=frames[k];
        auto out=Json::object();
        out.set("us",Json::number(int64_t(std::llround(t))));
        if(t>duration)return out;
        const bool exact=std::abs(t-time(k))<.0001;
        if(!exact&&(k+1==frames.size()||time(k+1)-time(k)>gap))return out;
        const auto& b=frames[exact?k:k+1];
        const double u=exact?0:(t-time(k))/(time(k+1)-time(k));
        auto mix=[&](const Json& x,const Json& y){return n(std::lerp(x.toDouble(),y.toDouble(),u));};
        if(a.has("angle")&&b.has("angle"))out.set("angle",mix(a["angle"],b["angle"]));
        auto pose=Json::object();
        for(const auto& [id,p]:a["joints"].members()){
            const auto& q=b["joints"][id];if(!q.isArray())continue;
            auto point=Json::array();
            for(int j=0;j<3;j++)point.push(mix(p[j],q[j]));
            pose.set(id,std::move(point));
        }
        out.set("joints",std::move(pose));return out;
    }
};
Json compare(const Clip& a,const Clip& b,bool phase){
    auto result=Json::object(),rows=Json::array();
    size_t k=0,count=0;double error=0;
    for(size_t i=0;i<b.frames.size();++i){
        const auto& current=b.frames[i];
        auto row=Json::object();
        const double t=phase?double(b.time(i))*a.duration/b.duration:double(b.time(i));
        auto ref=a.sample(t,k);
        row.set("us",Json::number(b.time(i)));
        for(const auto* key:{"joints","angle","speed","asymmetry","sway","supportN","break"})
            if(current.has(key))row.set(key,current[key]);
        if(current.has("angle")&&ref.has("angle"))
            row.set("delta",n(current["angle"].toDouble()-ref["angle"].toDouble()));
        auto deviations=Json::object();
        for(const auto& [id,p]:current["joints"].members()){
            const auto& q=ref["joints"][id];
            if(!q.isArray())continue;
            double mm=distance(p,q)*1000;deviations.set(id,n(mm));error+=mm*mm;++count;
        }
        row.set("deviations",std::move(deviations));row.set("reference",std::move(ref));
        rows.push(std::move(row));
    }
    if(count)result.set("rmsMm",n(std::sqrt(error/count)));
    result.set("durationRatio",n(double(b.duration)/a.duration));
    result.set("frames",std::move(rows));return result;
}
// The linear graph advances on recorded time. A repetition must leave and return
// to the calibrated start band. An out-of-bounds sample stops the whole run.
void exercise(Json& report,const Json& graph){
    const double lo=field(graph,"min",0,179),hi=field(graph,"max",lo+1,180);
    const double step=field(graph,"step",0,hi-lo);
    const auto& nodes=graph["nodes"];
    require(nodes.isArray()&&nodes.size()>=4&&nodes.size()<=32,"Expected 4–32 exercise nodes");
    bool hasRepeat=false;
    for(size_t i=0;i<nodes.size();++i){
        const auto& node=nodes[i];const auto kind=node.getStr("kind");
        field(node,"x",0,6000);field(node,"y",0,6000);
        if(i==0)require(kind=="Calibrate","Calibrate must be first");
        else if(i==1)require(kind=="Show","Show must follow calibration");
        else if(i+1==nodes.size())require(kind=="Feedback","End with feedback");
        else require(kind=="Repeat"||kind=="Rest"||kind=="Show","Unexpected exercise node");
        if(kind=="Repeat"){
            hasRepeat=true;field(node,"count",1,100,true);field(node,"target",lo+1,hi);
        }
        if(kind=="Rest"||kind=="Show")field(node,"seconds",0,600);
    }
    require(hasRepeat,"Add a repetition block");
    size_t index=0;int done=0,total=0;int64_t entered=0;
    Value baseline,target;bool armed=false,reached=false;
    std::string state="In progress";
    for(auto& row:report.member("frames").itemsMut()){
        const auto time=row.getInt("us");
        const auto& value=row["angle"];
        bool interrupted=row.getBool("break")||!value.isNumber();
        if(interrupted)armed=reached=false;
        if(index+1<nodes.size()&&value.isNumber()&&(value.toDouble()<lo||value.toDouble()>hi))
            state="Stopped at limit";
        if(state=="In progress"){
            while(index+1<nodes.size()){
                const auto& node=nodes[index];
                const auto kind=node.getStr("kind");
                if(kind=="Show"||kind=="Rest"){
                    const auto wait=int64_t(std::llround(node["seconds"].toDouble()*1e6));
                    if(time-entered<wait){
                        row.set("remaining",n((wait-(time-entered))/1e6));
                        break;
                    }
                    entered+=wait;
                }else{
                    if(interrupted)break;
                    const double a=value.toDouble();
                    if(kind=="Calibrate")baseline=a;
                    else{
                        if(!target)target=node["target"].toDouble();
                        if(*target<=*baseline){state="Target below calibration";break;}
                        const bool home=a<=*baseline+.15*(*target-*baseline);
                        if(home)armed=true;
                        if(armed&&a>=*target)reached=true;
                        if(!home||!reached)break;
                        ++done;++total;reached=false;
                        if(done<node.getInt("count")){
                            target=std::min(hi,*target+step);break;
                        }
                        target.reset();done=0;armed=false;
                    }
                    entered=time;
                }
                ++index;
            }
            if(index+1==nodes.size())state="Complete";
        }
        if(state=="In progress"&&target&&!interrupted)
            row.set("cue",Json::string(reached?"Return to start":armed?"Approach target":"Find starting position"));
        row.set("node",n(index));row.set("reps",n(total));put(row,"target",target);
        row.set("feedback",Json::string(state=="In progress"&&interrupted?"Tracking gap":state));
    }
    report.set("outcome",Json::string(state));report.set("repetitions",n(total));
}
} // namespace

Json exampleRehab(){
    auto book=Json::parse(R"({"version":1,"reference":0,"current":1,"joint":"shoulder.L","alignment":"phase",
        "history":[{"name":"Reference","notes":[]},{"name":"Slower replay","notes":[]}],
        "graph":{"min":0,"max":120,"step":3,"nodes":[{"kind":"Calibrate","x":20,"y":48},
        {"kind":"Show","seconds":0.1,"x":196,"y":48},{"kind":"Repeat","target":72,"count":1,"x":372,"y":48},
        {"kind":"Rest","seconds":0.1,"x":548,"y":48},{"kind":"Feedback","x":724,"y":48}]}})");
    auto session=exampleSession();
    session.set("settings",Json::parse(R"({"smoothing":1})"));
    book.member("history").at(0).set("session",session);
    for(auto& stream:session.member("streams").itemsMut()){
        const auto epoch=stream["samples"][0][0].integer();
        for(auto& sample:stream.member("samples").itemsMut())
            sample.at(0)=Json::number(epoch+2*(sample[0].integer()-epoch));
    }
    book.member("history").at(1).set("session",std::move(session));
    return book;
}

Json rehabilitation(const Json& request){
    require(request.isObject(),"Expected rehabilitation request");
    auto book=request.has("workbook")?request["workbook"]:exampleRehab();
    const auto& history=book["history"];
    require(book["version"].toDouble()==1&&history.isArray()&&history.size()>=2&&history.size()<=8&&
            book.dump(-1).size()<=8u*1024*1024,"Expected 2–8 recordings in a version 1 workbook up to 8 MiB");
    const auto a=size_t(field(book,"reference",0,history.size()-1,true));
    const auto b=size_t(field(book,"current",0,history.size()-1,true));
    require(a!=b,"Choose distinct recordings");
    const auto joint=book.getStr("joint"),mode=book.getStr("alignment");
    require(mode=="phase"||mode=="elapsed","Unknown time alignment");
    const std::set<std::string> valid{"shoulder.L","shoulder.R","elbow.L","elbow.R","knee.L","knee.R"};
    require(valid.contains(joint),"Select a supported joint");
    std::optional<Clip> ref,cur;
    auto summaries=Json::array();
    for(size_t i=0;i<history.size();++i){
        const auto& item=history[i];
        require(!item.getStr("name").empty()&&item.getStr("name").size()<=120,"Invalid session name");
        Clip clip(item["session"],joint);
        require(item["notes"].isArray()&&item["notes"].size()<=256,"Too many notes");
        for(const auto& note:item["notes"].items()){
            const timeline::Entry entry{uint32_t(field(note,"tick",0,clip.frames.size()-1,true)),"note",note.getStr("text"),true};
            require(!entry.text.empty()&&entry.text.size()<=2048,"Invalid replay note");
        }
        summaries.push(clip.stats);
        if(i==a)ref.emplace(std::move(clip));
        if(i==b)cur.emplace(std::move(clip));
    }
    auto result=compare(*ref,*cur,mode=="phase");
    exercise(result,book["graph"]);
    result.set("summaries",std::move(summaries));result.set("workbook",std::move(book));
    return result;
}
} // namespace aiverse::medical
