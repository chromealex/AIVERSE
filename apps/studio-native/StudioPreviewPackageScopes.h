#pragma once
#include "StudioPreviewWebOwners.h"
#include "apps/editor/core/PreviewMapReadScope.h"
#include <map>
#include <set>
#include <string>
#include <utility>

namespace aiverse::studio {
// Native-only policy for a dedicated package WebView. The package loader
// establishes the principal and approved map set before any JS can execute.
// Never construct a grant from bridge JSON. Native modules and code sharing
// the trusted Studio shell realm are outside this application-level boundary.
class StudioPreviewPackageScopes {
public:
    using View=StudioPreviewWebOwners::View;
    struct Grant {
        std::string package,project;
        std::set<std::string> maps;
        bool picking=false;
    };
    static constexpr size_t maxViews=16,maxMaps=32,maxPerPackage=2;
    void reserve(View view){
        if(!view||views_.contains(view)||views_.size()>=maxViews)
            throw std::invalid_argument("Invalid or exhausted package preview view");
        views_.emplace(view,Entry{});
    }
    void authorize(View view,Grant grant){
        auto it=views_.find(view);
        if(it==views_.end()||it->second.active||!validPackage(grant.package)||
           grant.project.empty()||grant.project.size()>4096||
           grant.maps.empty()||grant.maps.size()>maxMaps)
            throw std::invalid_argument("Invalid preview package grant");
        for(const auto& map:grant.maps){
            const auto p=editor::PreviewMapReadScope::relative(map);
            // Canonical form: lexically_normal collapses repeated separators (libc++
            // generic_string keeps "maps//a.json", libstdc++ does not).
            if(*p.begin()!="maps"||p.extension()!=".json"||
               p.lexically_normal().generic_string()!=map||p.parent_path().empty())
                throw std::invalid_argument("Package preview map must be canonical project-relative maps/*.json");
        }
        it->second.grant=std::move(grant);it->second.active=true;
    }
    bool restricted(View view)const{return views_.contains(view);}
    const Grant& require(View view,const std::string& project)const{
        auto it=views_.find(view);
        if(it==views_.end()||!it->second.active||it->second.grant.project!=project)
            throw std::invalid_argument("Package preview authorization revoked or project changed");
        return it->second.grant;
    }
    void check(View view,const std::string& project,const std::string& action)const{
        const auto& g=require(view,project);
        if(action=="open"||action=="update"||action=="input"||action=="reload"||
           action=="submit"||action=="poll"||action=="close")return;
        if(action=="pick"&&g.picking)return;
        throw std::invalid_argument("Package preview capability denied");
    }
    void checkOpen(View view,const std::string& project,const std::string& map,
                   bool extensionWidget,const StudioPreviewWebOwners& owners)const{
        const auto& g=require(view,project);
        // Current authored map is mutable and may switch to a different
        // document; package access is deliberately only to named saved maps.
        if(extensionWidget||!g.maps.contains(map))
            throw std::invalid_argument("Package preview map or Lua callback denied");
        size_t active=0;
        for(const auto& [id,entry]:views_)if(entry.active&&entry.grant.package==g.package)
            active+=owners.sessions(id).size();
        if(active>=maxPerPackage)throw std::invalid_argument("Package preview session budget exceeded");
    }
    void revoke(View view){
        auto it=views_.find(view);
        if(it!=views_.end()){it->second.active=false;it->second.grant={};}
    }
    void revokeAll(){for(auto& [id,entry]:views_){(void)id;entry.active=false;entry.grant={};}}
    // Only after the dedicated native WebView is disconnected/destroyed.
    // Until then revoked senders remain restricted, never become shell senders.
    void forgetDestroyed(View view){views_.erase(view);}
private:
    struct Entry{Grant grant;bool active=false;};
    std::map<View,Entry> views_;
    static bool validPackage(const std::string& name){
        if(name.empty()||name.size()>128)return false;
        for(char c:name)if(!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='-'||c=='_'||c=='.'))return false;
        return true;
    }
};
}
