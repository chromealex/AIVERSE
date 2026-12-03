#include "PatientFields.h"
#include "engine/character/vivid/HumanAppearance.h"
#include "engine/character/vivid/HumanFaceShape.h"
#include "tools/modeling/AnatomyAtlas.h"
#include "engine/mechanics/Narrative.h"
#include "engine/sim/TimelinePrefix.h"
#include "engine/audio/Audio.h"
#include <aiverselib/animation/LipSync.h>
#include <set>
#include <functional>
#include <algorithm>

namespace aiverse::medical {
using namespace fields;
namespace story=lib::mechanics;

Json examplePatient(){
    return Json::parse(R"CASE({
      "version":1,"active":0,"branches":[[]],
      "case":{
        "name":"Alex Morgan","bio":"Illustrator, 34. A first visit to the teaching centre.",
        "facts":["I draw diagrams for a living.","I prefer a written summary."],
        "criteria":[{"title":"Invite the patient to speak","points":2},{"title":"Ask about communication preferences","points":3}],
        "pass":4,"trust":40,
        "nodes":[
          {"x":30,"y":150,"line":"I am a bit nervous. Can we take this slowly?","emotion":"fear","gesture":"away","fact":-1,"voice":"",
           "choices":[{"text":"What would help you feel at ease?","to":1,"trust":20,"min":0,"credit":0},{"text":"Let us move on.","to":2,"trust":-20,"min":0,"credit":-1}]},
          {"x":330,"y":20,"line":"Thank you for asking.","emotion":"smile","gesture":"offer","fact":0,"voice":"",
           "choices":[{"text":"How would you like me to explain things?","to":3,"trust":10,"min":50,"credit":1},{"text":"We can finish here.","to":-1,"trust":0,"min":0,"credit":-1}]},
          {"x":330,"y":300,"line":"I still have a question.","emotion":"sad","gesture":"away","fact":-1,"voice":"",
           "choices":[{"text":"Please tell me more.","to":1,"trust":20,"min":0,"credit":0},{"text":"End the visit.","to":-1,"trust":0,"min":0,"credit":-1}]},
          {"x":630,"y":20,"line":"That would be helpful.","emotion":"smile","gesture":"face","fact":1,"voice":"",
           "choices":[{"text":"Thank you. We will do that.","to":-1,"trust":5,"min":0,"credit":-1}]}
        ],
        "pulse":{"variables":[{"name":"Arousal","initial":68,"min":0,"max":100,"drift":-1},{"name":"Attention","initial":22,"min":0,"max":100,"drift":-1}],
          "links":[{"from":0,"to":1,"delay":6,"gain":48}],"inputs":[[14,0,12],[38,0,-9],[45,1,9]]},
        "neuron":{"nodes":["brain","cord","heart","lung.L"],"links":[{"from":0,"to":1,"delay":12},{"from":1,"to":2,"delay":15},{"from":1,"to":3,"delay":23}],"source":0,"start":4}
      }
    })CASE");
}

namespace {
constexpr int duration=80;
int digit(char c){
    if(c>='0'&&c<='9')return c-'0';
    if(c>='a'&&c<='f')return c-'a'+10;
    throw std::runtime_error("Expected lowercase PCM hex");
}
audio::Clip clip(const Json& node){
    auto s=node.getStr("voice");
    require(node["voice"].isString()&&s.size()%4==0&&s.size()<=320000,"Expected up to ten seconds of mono PCM");
    audio::Clip sound;sound.sampleRate=8000;
    for(size_t i=0;i<s.size();i+=4){
        int v=0;for(int j=0;j<4;++j)v=v*16+digit(s[i+j]);
        sound.pcm.push_back(int16_t(v));
    }
    return sound;
}
Json speech(const Json& node,const std::string& line){
    auto sound=clip(node);
    std::vector<float> samples;
    for(auto v:sound.pcm)samples.push_back(v/32768.f);
    float seconds=samples.empty()?std::clamp(float(line.size())*.055f,1.f,10.f):sound.seconds();
    auto keys=samples.empty()?lib::animation::visemesFromText(line,seconds):lib::animation::analyseSpeech(samples,sound.sampleRate);
    auto track=Json::array();
    for(int t=0;t<seconds*50;++t){
        auto weights=lib::animation::sampleVisemes(keys,t*.02f);
        vivid::FaceController face;
        auto index=std::max_element(weights.begin(),weights.end())-weights.begin();
        face.setViseme(vivid::Viseme(index),weights[index]);face.snap();
        track.push(Json::number(double(face.frame().value(vivid::Channel::JawOpen)),4));
    }
    return track;
}
story::Story compile(const Json& c){
    label(c["name"],100);label(c["bio"],1024);
    if(c.has("character")){
        const auto& actor=c["character"];
        auto name=label(actor["name"],64);
        require(name.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-")==std::string::npos,"Invalid VIVID look name");
        if(actor.has("guid"))label(actor["guid"],128);
        if(actor.has("look"))(void)vivid::HumanAppearance::fromJson(actor["look"]);
        if(actor.has("face"))(void)vivid::HumanFaceShape::fromJson(actor["face"]);
    }
    int facts=count(c["facts"],1,32),criteria=count(c["criteria"],1,32);
    for(auto& v:c["facts"].items())label(v,512);
    int total=0;
    for(auto& k:c["criteria"].items()){label(k["title"]);total+=integer(k["points"],1,100);}
    integer(c["pass"],1,total);integer(c["trust"],0,100);
    int size=count(c["nodes"],1,48);
    story::Story graph;
    for(int i=0;i<size;++i){
        auto& node=c["nodes"][i];
        integer(node["x"],0,6000);integer(node["y"],0,6000);
        auto& n=graph[i+1];n.id=i+1;n.textKey=label(node["line"],1024);
        integer(node["fact"],-1,facts-1);
        const std::set<std::string> emotions={"neutral","smile","sad","fear","surprise","angry","disgust"};
        require(emotions.contains(node.getStr("emotion")),"Invalid VITAL emotion");
        auto g=node.getStr("gesture");require(g=="away"||g=="face"||g=="offer","Invalid gesture");
        clip(node);
        count(node["choices"],1,8);
        bool fallback=false;
        for(auto& a:node["choices"].items()){
            int min=integer(a["min"],0,100);fallback|=min==0;
            int next=integer(a["to"],-1,size-1),credit=integer(a["credit"],-1,criteria-1);
            story::StoryChoice choice;
            choice.id=int64_t(n.choices.size()+1);choice.next=next+1;choice.textKey=label(a["text"]);
            choice.conditions.push_back({1,min,100});choice.changes.push_back({1,integer(a["trust"],-100,100),true});
            if(credit>=0)choice.changes.push_back({100+credit,1,false});
            n.choices.push_back(std::move(choice));
        }
        require(fallback,"Provide a choice available at zero trust");
    }
    // Require a finite interview. A repeated question belongs on a new authored node.
    std::set<int64_t> visiting,done;
    std::function<void(int64_t)> visit=[&](int64_t id){
        if(!id||done.contains(id))return;
        require(visiting.insert(id).second,"Cyclic patient interview");
        for(auto& a:graph.at(id).choices)visit(a.next);
        visiting.erase(id);done.insert(id);
    };
    visit(1);require(done.size()==graph.size(),"Unreachable patient line");
    return graph;
}
Json perform(const Json& c,const story::Story& graph,const Json& actions,bool detail){
    auto state=story::beginStory(graph,1,{{1,c.getInt("trust")}});
    require(bool(state),"Invalid case graph");
    auto out=Json::object(),known=Json::array(),history=Json::array();
    std::set<int> disclosed;
    int length=count(actions,0,48);
    for(int i=0;i<=length;++i){
        if(state->complete){require(i==length,"Input after end of interview");break;}
        auto id=state->node-1;
        auto& node=c["nodes"][id];int fact=node.getInt("fact");
        auto row=Json::object();std::string line=node.getStr("line");
        if(fact>=0){
            line+=" "+c["facts"][fact].str();
            if(disclosed.insert(fact).second)known.push(c["facts"][fact]);
        }
        row.set("node",num(id));row.set("line",Json::string(line));row.set("trust",num(state->facts.at(1)));
        if(i<length){
            auto index=integer(actions[i],0,int(node["choices"].size())-1);
            require(story::chooseStory(graph,*state,index+1,i+1),"Choice blocked by trust");
            state->facts[1]=std::clamp<int64_t>(state->facts[1],0,100);
            row.set("question",node["choices"][index]["text"]);
        }
        history.push(std::move(row));
    }
    auto choices=Json::array();
    for(auto id:story::storyChoices(graph,*state))choices.push(num(id-1));
    int score=0,j=0;
    auto rubric=Json::array();
    for(auto k:c["criteria"].items()){
        bool hit=state->facts.contains(100+j++);
        if(hit)score+=k.getInt("points");
        k.set("earned",Json::fromBool(hit));rubric.push(std::move(k));
    }
    out.set("ended",Json::fromBool(state->complete));out.set("score",num(score));
    out.set("passed",Json::fromBool(state->complete&&score>=c.getInt("pass")));
    out.set("trust",num(state->facts.at(1)));
    if(detail){
        out.set("criteria",std::move(rubric));out.set("choices",std::move(choices));
        out.set("known",std::move(known));out.set("history",std::move(history));
    }
    return out;
}
}
Json patient(const Json& request){
    require(request.isObject()&&request.dump(-1).size()<=4*1024*1024,"Expected a patient request up to 4 MiB");
    Json doc=request.has("document")?request["document"]:examplePatient();
    require(doc.isObject()&&integer(doc["version"],1,1)==1,"Invalid patient document");
    auto& c=doc["case"];auto graph=compile(c);
    int n=count(doc["branches"],1,16);
    int active=integer(doc["active"],0,n-1);
    auto& paths=doc.member("branches").itemsMut();
    auto& source=paths[active];
    int length=count(source,0,48);
    require(!request.has("choose")||!request.has("fork"),"Choose or fork separately");
    if(request.has("fork")){
        require(n<16,"Maximum 16 branches");
        int stop=integer(request["fork"],0,length);
        std::vector<std::pair<uint32_t,Json>> inputs;
        for(int i=0;i<length;++i)inputs.emplace_back(i,source[i]);
        auto branch=Json::array();
        for(auto& entry:timeline::inputPrefix(inputs,stop,[](auto& e){return e.first;}))branch.push(entry.second);
        paths.push_back(std::move(branch));active=n;doc.set("active",num(active));
    }else if(request.has("choose"))source.push(request["choose"]);
    auto summaries=Json::array(),out=Json::object();
    for(size_t i=0;i<paths.size();++i){
        auto result=perform(c,graph,paths[i],int(i)==active);
        if(int(i)==active)out=result;
        for(auto k:{"history","criteria","choices","known"})result.erase(k);
        summaries.push(std::move(result));
    }
    auto& row=out["history"].items().back();auto& node=c["nodes"][row.getInt("node")];
    out.set("jaw",speech(node,row.getStr("line")));
    out.set("summaries",std::move(summaries));
    int ticks=request.has("ticks")?integer(request["ticks"],0,600):duration;
    out.set("pulse",pulse(c["pulse"],ticks,request["checkpoint"]));
    out.set("visits",neuron(c["neuron"],ticks));
    auto pose=Json::parse(R"({"version":1,"language":"en","lod":0,"events":[{"ms":0},{"ms":1000}]})");
    auto gesture=node.getStr("gesture");
    pose.set("head",num(gesture=="away"?-26:0));pose.set("elbow",num(gesture=="offer"?85:0));
    pose.set("arm",num(gesture=="offer"?22:0));
    for(auto& e:pose.member("events").itemsMut())e.set("emotion",node["emotion"]);
    auto atlas=Json::object();atlas.set("document",std::move(pose));atlas.set("compact",Json::fromBool(true));
    atlas.set("render",Json::fromBool(request.getBool("render",false)));
    out.set("atlas",modeling::anatomy::atlasPreview(atlas));
    out.set("document",std::move(doc));return out;
}
} // namespace aiverse::medical
