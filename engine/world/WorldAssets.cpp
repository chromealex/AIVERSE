#include "engine/mechanics/world/WorldAssets.h"
#include "engine/pack/Sha256.h"
#include <algorithm>
#include <limits>

namespace nemi::world {
int64_t worldInteger(const Json& j,const char* key,int64_t fallback,int64_t low,int64_t high) {
    if(!j.has(key))return fallback;
    const auto& v=j[key];
    if(!v.isNumber()||q16(v.fx())%kQ16One||v.integer()<low||v.integer()>high)throw JsonError(std::string("world.")+key+": invalid integer");
    return v.integer();
}
Vec3 worldVector(const Json& j,Real limit) {
    if(!j.isArray()||j.size()!=3)throw JsonError("world: expected vector");
    Vec3 v;Real* a[]={&v.x,&v.y,&v.z};
    for(size_t i=0;i<3;++i){if(!j[i].isNumber()||j[i].fx()< -limit||j[i].fx()>limit)throw JsonError("world: coordinate out of range");*a[i]=j[i].fx();}return v;
}
AssetReader WorldAssets::verifiedReader(const AssetReader& reader)const {
    auto hashes=std::make_shared<const std::map<std::string,std::string>>(this->hashes);
    return [hashes,reader](const std::string& file,std::string& bytes){
        const auto it=hashes->find(file);if(it==hashes->end()||!reader)return false;
        std::string staged;
        if(!reader(file,staged)||staged.size()>32*1024*1024)return false;
        auto hash=pack::sha256(staged.data(),staged.size());
        if(pack::toHex(hash.data(),hash.size())!=it->second)return false;
        bytes.swap(staged);return true;
    };
}
bool WorldAssets::verifyAll(const AssetReader& reader,std::string* error)const{
    auto verified=verifiedReader(reader);
    for(const auto& [file,digest]:hashes){
        (void)digest;
        std::string bytes;
        try{
            if(verified(file,bytes))continue;
        }catch(...){}
        if(error)*error="world asset missing, oversized or SHA-256 mismatch: "+file;
        return false;
    }
    if(error)error->clear();
    return true;
}
std::string WorldAssets::persistenceIdentity(const Json& rules,const Json& map){
    // Length-delimit every field; do not rely on concatenated JSON boundaries.
    pack::Sha256 sha;
    auto field=[&](const std::string& value){
        uint8_t length[8];
        for(unsigned i=0;i<8;++i)length[i]=uint8_t(uint64_t(value.size())>>(8*i));
        sha.update(length,sizeof(length));sha.update(value.data(),value.size());
    };
    field("aiverse.actor.portable.stream.v1");
    field(rules.dump(-1));field(map.dump(-1));
    const auto digest=sha.finish();
    return "aiverse.actor.portable.stream.v1:"+pack::toHex(digest.data(),digest.size());
}
Cell WorldAssets::cell(Vec3 p)const {
    auto f=[&](Real x){const int64_t size=int64_t(cellSize)*kQ16One;auto q=q16(x)/size;if(q16(x)%size<0)--q;return int32_t(std::clamp(q,int64_t(INT32_MIN),int64_t(INT32_MAX)));};
    return {f(p.x),0,f(p.z)};
}
std::vector<Cell> WorldAssets::intersecting(std::span<const Bounds> regions)const {
    std::set<Cell> result;
    for(auto region:regions) {
        auto lo=cell(region.min),hi=cell(region.max);
        // Range scan only populated X columns; large weapon ranges never enumerate empty space.
        for(auto it=chunks.lower_bound({lo.x,0,INT32_MIN});it!=chunks.end()&&it->first.x<=hi.x;++it)
            if(it->first.z>=lo.z&&it->first.z<=hi.z)result.insert(it->first);
    }
    return {result.begin(),result.end()};
}
}
