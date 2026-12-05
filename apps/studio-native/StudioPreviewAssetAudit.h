#pragma once
#include <string>
#include <utility>
#include <vector>

namespace aiverse::studio {
// First error is retained for an entire model synchronization pass.
// Streaming work is not failure; a missing/unsupported dependency is.
class StudioPreviewAssetAudit {
public:
    void begin(){error_.clear();}
    void fail(const std::string& context,const std::string& reason){
        if(error_.empty())error_=context+": "+reason;
    }
    const std::string& error()const{return error_;}
    template<class Images> void texture(const std::string& context,int index,const Images& images){
        if(index==-1)return; // explicitly absent optional texture
        if(index<0||static_cast<size_t>(index)>=images.size()||
           !images[static_cast<size_t>(index)].tex.valid())
            fail(context,"Referenced texture is not GPU resident");
    }
private:
    std::string error_;
};
}
