#include "Anatomy.h"
#include "Inspector.h"
#include <algorithm>
#include <cmath>

namespace aiverse::modeling::anatomy {
namespace {
Json xyz(float3 v) {
    auto a = Json::array();
    for (float x : {v.x,v.y,v.z}) a.push(Json::number(double(x),7));
    return a;
}
// Locale-independent folding for the two languages of this teaching pack.
std::string folded(std::string s) {
    for (size_t i=0; i<s.size(); ++i) {
        unsigned char c=s[i];
        if (c>='A' && c<='Z') s[i]=char(c+32);
        if (c!=0xd0 || i+1==s.size()) continue;
        unsigned char b=s[i+1];
        if (b==0x81) {s[i]=char(0xd1); s[i+1]=char(0x91);}
        else if (b>=0x90 && b<0xa0) s[i+1]=char(b+32);
        else if (b>=0xa0 && b<0xb0) {s[i]=char(0xd1); s[i+1]=char(b-32);}
        ++i;
    }
    return s;
}
bool valid(float3 p) {return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);}
}

const Structure& Catalog::at(const std::string& id) const {
    auto it=std::find_if(parts.begin(),parts.end(),[&](auto& p){return p.id==id;});
    require(it!=parts.end(),"unknown anatomy structure "+id);
    return *it;
}

void Catalog::validate() const {
    require(!layers.empty() && layers.size()<=64 && !parts.empty() && parts.size()<=512,"invalid anatomy catalog size");
    std::set<std::string> names, ids;
    for (auto& l:layers) {
        require(!l.id.empty() && names.insert(l.id).second && !l.en.empty() && !l.ru.empty(),"invalid layer "+l.id);
        require(valid(l.color) && l.opacity>=0 && l.opacity<=1,"invalid layer material");
    }
    for (auto& p:parts) {
        require(!p.id.empty() && ids.insert(p.id).second && !p.en.empty() && !p.ru.empty(),"invalid structure "+p.id);
        require(names.count(p.layer) && !p.joint.empty() && valid(p.center) && valid(p.radii) &&
                std::min({p.radii.x,p.radii.y,p.radii.z})>0,"invalid binding "+p.id);
        for (auto& g:p.geometry) require(g.isObject() && g.has("kind"),"missing LOD "+p.id);
    }
    for (auto& p:parts) for (auto& key:p.related)
        require(key!=p.id && ids.count(key),"invalid relation "+key);
}

Json Catalog::index(const std::string& language,const std::string& query) const {
    validate();
    require(language=="ru" || language=="en","unsupported anatomy language");
    require(query.size()<=256,"search too long");
    auto out=Json::object(), groups=Json::array(), rows=Json::array();
    auto term=folded(query);
    std::set<std::string> matches;
    auto label=[&](const auto& x) {
        auto j=Json::object();
        j.set("id",Json::string(x.id));
        j.set("name",Json::string(language=="ru"?x.ru:x.en));
        if (folded(x.id+" "+x.en+" "+x.ru).find(term)!=std::string::npos) matches.insert(x.id);
        return j;
    };
    for (auto& l:layers) groups.push(label(l));
    for (auto& p:parts) {
        auto j=label(p);
        if (!matches.count(p.id) && !matches.count(p.layer)) continue;
        auto links=Json::array();
        for (auto& key:p.related) links.push(Json::string(key));
        j.set("related",std::move(links));
        j.set("layer",Json::string(p.layer));
        j.set("joint",Json::string(p.joint));
        rows.push(std::move(j));
    }
    out.set("layers",std::move(groups));out.set("structures",std::move(rows));
    return out;
}

Json document(const Catalog& c,const View& view) {
    c.validate();
    require(view.lod==0 || view.lod==1,"invalid anatomy LOD");
    for (auto& key:view.hidden) c.at(key);
    if (!view.isolate.empty()) c.at(view.isolate);
    auto doc=emptyDocument(), materials=Json::array(), nodes=Json::array(), hidden=Json::array();
    auto remaining=view.hiddenLayers;
    for (auto& l:c.layers) {
        remaining.erase(l.id);
        auto m=Json::object(), color=xyz(l.color);
        color.push(Json::number(double(l.opacity)));
        m.set("id",Json::string(l.id));m.set("color",std::move(color));
        materials.push(std::move(m));
    }
    require(remaining.empty(),"unknown hidden layer");
    for (auto& p:c.parts) {
        auto n=Json::object();
        n.set("id",Json::string(p.id));n.set("material",Json::string(p.layer));
        n.set("translation",xyz(p.center));n.set("scale",xyz(p.radii));
        const bool detailed=view.isolate==p.id && view.lod==0 && p.detail.isObject();
        n.set("geometry",detailed?p.detail:p.geometry[view.isolate.empty()?view.lod:1]);
        nodes.push(std::move(n));
        if (view.isolate!=p.id && (view.hidden.count(p.id)||view.hiddenLayers.count(p.layer)))
            hidden.push(Json::string(p.id));
    }
    auto settings=view.inspector.isNull()?Json::object():view.inspector;
    require(settings.isObject(),"expected inspection settings");
    settings.set("hidden",std::move(hidden));settings.set("isolate",Json::string(view.isolate));
    doc.set("materials",std::move(materials));doc.set("nodes",std::move(nodes));
    doc.set("inspector",std::move(settings));
    return doc;
}

Json inspect(const Json& doc,const Json& sample) {
    auto source=doc;
    source.erase("inspector");
    auto built=build(source);
    return inspectModel(*built.model,doc["inspector"],sample);
}
} // namespace aiverse::modeling::anatomy
