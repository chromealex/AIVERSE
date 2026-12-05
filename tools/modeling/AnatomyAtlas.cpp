#include "AnatomyAtlas.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace aiverse::modeling::anatomy {
namespace {
struct Card { const char *target,*en,*ru,*question,*questionRu; };
constexpr Card chest[]={
    {"heart","Isolate the heart between the lungs.","Изолируйте сердце между лёгкими.",
     "Which organ is linked to the aorta?","Какой орган связан с аортой?"},
    {"aorta","Follow the descending vessel behind the heart.","Найдите сосуд позади сердца.",
     "Select the descending aorta.","Выберите нисходящую аорту."},
    {"lung.L","Compare the two lungs from the front.","Сравните лёгкие в виде спереди.",
     "Select the subject’s left lung.","Выберите левое лёгкое модели."}};
constexpr Card arm[]={
    {"humerus.R","Show the right upper arm bone.","Покажите кость правого плеча.",
     "Select the right humerus.","Выберите правую плечевую кость."},
    {"biceps.R","Bend the elbow and observe the muscle.","Согните локоть и проследите за мышцей.",
     "Select the right biceps.","Выберите правую двуглавую мышцу плеча."},
    {"distal.R","Trace the tendon to the radius.","Проследите сухожилие до лучевой кости.",
     "Select the right distal biceps tendon.","Выберите правое дистальное сухожилие бицепса."}};

int64_t integer(const Json& p,const char* key,int64_t fallback,int64_t max) {
    if (!p.has(key)) return fallback;
    auto x=p.getInt(key,-1);
    require(x>=0 && x<=max && p[key].toDouble()==double(x),std::string("invalid ")+key);
    return x;
}
void keys(const Json& array,std::set<std::string>& out) {
    require(array.isNull() || (array.isArray()&&array.size()<=512),"expected visibility list");
    for (auto& id:array.items()) require(id.isString() && out.insert(id.str()).second,"invalid visibility key");
}
}

Json lessonReport(const Catalog& c,const Json& progress,const std::string& language) {
    require(language=="en"||language=="ru","unknown atlas language");
    require(progress.isNull()||progress.isObject(),"invalid lesson progress");
    bool ru=language=="ru";
    auto name=progress.getStr("lesson","chest");
    require(name=="chest"||name=="arm","unknown lesson");
    const auto& cards=name=="arm"?arm:chest;
    auto& studied=progress["studied"];
    auto& answers=progress["answers"];
    for (auto list:{&studied,&answers})
        require(list->isNull()||(list->isArray()&&list->size()<=std::size(chest)),"invalid lesson record");
    require(!answers.size()||studied.size()==std::size(chest),"finish lesson first");
    auto out=Json::object(),review=Json::array();
    int64_t score=0;
    for (size_t i=0;i<studied.size();++i) {
        require(studied[i].str()==cards[i].target,"unexpected lesson step");
        c.at(studied[i].str());
    }
    for (size_t i=0;i<answers.size();++i) {
        const auto& answer=c.at(answers[i].str());
        bool correct=answer.id==cards[i].target;
        score+=correct;
        auto row=Json::object();
        row.set("correct",Json::fromBool(correct));row.set("answer",answers[i]);
        row.set("expected",Json::string(cards[i].target));review.push(std::move(row));
    }
    out.set("lesson",Json::string(name));
    out.set("total",Json::number(int64_t(std::size(chest))));
    if (studied.size()<std::size(chest)) {
        const auto& step=cards[studied.size()];
        out.set("stage",Json::string("study"));out.set("target",Json::string(step.target));
        out.set("text",Json::string(ru?step.ru:step.en));
    } else if (answers.size()<std::size(chest)) {
        const auto& step=cards[answers.size()];
        out.set("stage",Json::string("exam"));out.set("text",Json::string(ru?step.questionRu:step.question));
    } else {
        out.set("stage",Json::string("result"));out.set("score",Json::number(score));
        out.set("review",std::move(review));
    }
    return out;
}

Json atlasPreview(const Json& request) {
    require(request.isObject(),"expected atlas request");
    const auto& catalog=teachingBody();
    auto state=request.has("document")?request["document"]:Json::parse(R"({"version":1})");
    require(state.isObject() && integer(state,"version",0,1)==1,"unknown atlas version");
    auto language=state.getStr("language","en");
    auto out=catalog.index(language,request.getStr("query"));
    auto selected=state.getStr("selected","heart");
    catalog.at(selected);
    state.set("selected",Json::string(selected));
    auto progress=state.has("progress")?state["progress"]:Json::parse(R"({"lesson":"chest","studied":[],"answers":[]})");
    require(progress.isObject(),"expected progress object");
    auto lesson=lessonReport(catalog,progress,language);
    for (auto field:{"studied","answers"}) if (progress[field].isNull()) progress.set(field,Json::array());
    progress.set("lesson",lesson["lesson"]);
    if (request.has("submit")) {
        auto stage=lesson.getStr("stage");
        require(stage!="result","exam already complete");
        auto id=request.getStr("submit");
        catalog.at(id);
        auto field=stage=="study"?"studied":"answers";
        if (!progress.has(field)) progress.set(field,Json::array());
        progress.member(field).push(Json::string(id));
        lesson=lessonReport(catalog,progress,language);
    }
    state.set("progress",std::move(progress));out.set("lesson",std::move(lesson));
    View v;
    v.lod=int(integer(state,"lod",1,1));
    keys(state["hidden"],v.hidden);keys(state["hiddenLayers"],v.hiddenLayers);
    if (state.getBool("isolate")) v.isolate=selected;
    v.inspector=Json::object();
    if (state.has("planes")) v.inspector.set("planes",state["planes"]);
    if (state.has("marks")) v.inspector.set("marks",state["marks"]);
    auto dna=state.has("dna")?vivid::HumanDNA::fromJson(state["dna"]):vivid::HumanDNA{};
    Posture pose;
    pose.armDegrees=number(state["arm"],0,"arm");pose.elbowDegrees=number(state["elbow"],0,"elbow");
    pose.kneeDegrees=number(state["knee"],0,"knee");pose.headDegrees=number(state["head"],0,"head");
    if (!state.has("events")) state.set("events",Vital::example());
    Vital timeline(state["events"]);
    auto response=timeline.sample(integer(state,"ms",0,timeline.durationMs()),dna,pose);
    out.set("response",response.report());
    out.set("attribution",Json::string("BodyParts3D, © The Database Center for Life Science licensed under CC Attribution 4.0 International"));
    auto doc=rigDocument(catalog,v,response.dna,response.posture);
    if (request.getBool("model")) out.set("model",doc);
    if (request.getBool("render",true)) {
        auto frame=inspectRig(doc);
        if (request.getBool("compact")) for (auto& part:frame.member("parts").itemsMut())
            for (auto key:{"triangles","caps","contour"}) part.erase(key);
        out.set("frame",std::move(frame));
    }
    out.set("document",std::move(state));
    return out;
}

XrSelection atlasXr(const CameraXrFrame& frame,const Camera& camera,const Json& inspection,float3 origin,float3 ray) {
    XrSelection result;
    require(makeXrCameraViews(frame,camera,result.eyes),"invalid XR eye pair");
    float norm=length(ray);
    require(std::isfinite(length(origin)) && std::isfinite(norm) && norm>1e-7f,"invalid XR ray");
    ray=ray*(1.f/norm);
    float nearest=std::numeric_limits<float>::infinity();
    auto& planes=inspection["planes"];
    require(inspection["parts"].isArray() && planes.isArray() && planes.size()%4==0 && planes.size()<=48,"invalid XR frame");
    auto point=[](const Json& a,size_t i) {
        return float3{float(a[i].toDouble()),float(a[i+1].toDouble()),float(a[i+2].toDouble())};
    };
    for (auto& part:inspection["parts"].items()) {
        if (part["alpha"].toDouble()<=0) continue;
        for (auto key:{"triangles","caps"}) {
            auto& data=part[key];
            require(data.size()%9==0 && (data.isArray()||std::string_view(key)=="caps"),"XR needs full geometry");
            for (size_t i=0;i<data.size();i+=9) {
                auto a=point(data,i),e=point(data,i+3)-a,f=point(data,i+6)-a;
                auto h=cross(ray,f);
                float det=dot(e,h);
                if (std::abs(det)<1e-10f) continue;
                auto d=origin-a,q=cross(d,e);
                float u=dot(d,h)/det,v=dot(ray,q)/det,t=dot(f,q)/det;
                if (u<0 || v<0 || u+v>1 || t<=0 || t>=nearest) continue;
                auto hit=origin+ray*t;
                bool clipped=false;
                for (size_t j=0;j<planes.size();j+=4)
                    if (dot(hit,point(planes,j))>planes[j+3].toDouble()+1e-6) clipped=true;
                if (!clipped) {nearest=t;result.point=hit;result.structure=part.getStr("node");}
            }
        }
    }
    return result;
}
} // namespace aiverse::modeling::anatomy
