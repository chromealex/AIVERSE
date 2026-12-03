#include "PatientFields.h"
#include "tools/modeling/Anatomy.h"
#include <algorithm>
#include <queue>
#include <set>
#include <map>

namespace aiverse::medical {
using namespace fields;
namespace {
// WKWebView may reorder dictionary keys when forwarding a saved checkpoint.
bool equivalent(const Json& a,const Json& b){
    if(a.type()!=b.type()||a.size()!=b.size())return false;
    if(a.isObject()){
        for(auto& [key,value]:a.members())if(!b.has(key)||!equivalent(value,b[key]))return false;
        return true;
    }
    if(a.isArray())return std::equal(a.items().begin(),a.items().end(),b.items().begin(),equivalent);
    if(a.isNumber())return a.toDouble()==b.toDouble();
    return a==b;
}
}
Json pulse(const Json& net,int ticks,const Json& checkpoint){
    require(ticks>=0&&ticks<=600,"Invalid PULSE duration");
    const auto& vars=net["variables"];
    int n=count(vars,1,32),delay=1;
    struct Variable{int lo,hi,initial,drift;};
    struct Link{int a,b,lag,gain;};
    std::vector<Variable> limits;
    std::vector<Link> links;
    std::set<std::string> keys;
    for(auto& v:vars.items()){
        require(keys.insert(label(v["name"],64)).second,"Duplicate variable");
        int lo=integer(v["min"],-1000000,1000000),hi=integer(v["max"],lo,1000000);
        limits.push_back({lo,hi,integer(v["initial"],lo,hi),integer(v["drift"],-1000000,1000000)});
    }
    count(net["links"],0,128);
    for(auto& e:net["links"].items()){
        int lag=integer(e["delay"],1,120);
        delay=std::max(delay,lag);
        links.push_back({integer(e["from"],0,n-1),integer(e["to"],0,n-1),lag,integer(e["gain"],-10000,10000)});
    }
    // External models supply recorded integer deltas. No service is invoked on restore.
    std::map<std::pair<int,int>,int> input;
    count(net["inputs"],0,4096);
    for(auto& e:net["inputs"].items()){
        count(e,3,3);
        auto key=std::make_pair(integer(e[0],1,600),integer(e[1],0,n-1));
        require(input.emplace(key,integer(e[2],-1000000,1000000)).second,"Duplicate external sample");
    }
    int start=0;
    std::vector<std::vector<int>> history;
    if(!checkpoint.isNull()){
        require(equivalent(net,checkpoint["network"]),"Checkpoint network mismatch");
        start=integer(checkpoint["tick"],0,ticks);
        int rows=std::min(delay,start+1);
        count(checkpoint["history"],rows,rows);
        for(auto& row:checkpoint["history"].items()){
            count(row,n,n);auto& values=history.emplace_back();
            for(int j=0;j<n;++j)values.push_back(integer(row[j],limits[j].lo,limits[j].hi));
        }
    }else{
        auto& values=history.emplace_back();
        for(auto v:limits)values.push_back(v.initial);
    }
    const int first=start+1-int(history.size());
    for(int t=start+1;t<=ticks;++t){
        std::vector<int64_t> delta(n);
        for(auto e:links)delta[e.b]+=int64_t(history[std::max(0,t-e.lag)-first][e.a])*e.gain;
        auto next=history.back();
        for(int j=0;j<n;++j){
            auto v=limits[j];auto found=input.find({t,j});
            int64_t sum=next[j]+v.drift+delta[j]/1000+(found==input.end()?0:found->second);
            next[j]=int(std::clamp<int64_t>(sum,v.lo,v.hi));
        }
        history.push_back(std::move(next));
    }
    auto rows=[&](int begin){
        Json out=Json::array();
        for(int t=begin;t<=ticks;++t){
            Json row=Json::array();for(int v:history[t-first])row.push(num(v));
            out.push(std::move(row));
        }
        return out;
    };
    auto out=Json::object(),save=Json::object();
    save.set("network",net);save.set("tick",num(ticks));save.set("history",rows(std::max(0,ticks-delay+1)));
    out.set("checkpoint",std::move(save));out.set("start",num(start));out.set("rows",rows(start));return out;
}

Json neuron(const Json& net,int ticks){
    require(ticks>=0&&ticks<=600,"Invalid NEURON duration");
    const auto& nodes=net["nodes"];int n=count(nodes,1,64);
    std::set<std::string> names;
    for(auto& node:nodes.items()){
        auto id=label(node,64);modeling::anatomy::teachingBody().at(id);
        require(names.insert(id).second,"Duplicate atlas anchor");
    }
    std::vector<std::vector<std::pair<int,int>>> edges(n);
    count(net["links"],0,256);
    for(auto& link:net["links"].items()){
        int a=integer(link["from"],0,n-1),b=integer(link["to"],0,n-1);
        require(a!=b,"Invalid neural loop");
        edges[a].emplace_back(b,integer(link["delay"],1,600));
    }
    // First arrival per node. Ties resolve in node order, including cyclic graphs.
    using Visit=std::pair<int,int>;
    std::priority_queue<Visit,std::vector<Visit>,std::greater<Visit>> queue;
    queue.emplace(integer(net["start"],0,600),integer(net["source"],0,n-1));
    std::vector<bool> seen(n);auto out=Json::array();
    while(!queue.empty()){
        auto [t,i]=queue.top();queue.pop();
        if(t>ticks||seen[i])continue;
        seen[i]=true;
        auto row=Json::object();row.set("tick",num(t));row.set("node",nodes[i]);out.push(std::move(row));
        for(auto [j,d]:edges[i])if(!seen[j])queue.emplace(t+d,j);
    }
    return out;
}
}
