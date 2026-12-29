// Bounded, CPU-only procedural texture DAG. No GPU or filesystem dependencies.
// Graphs are read, checked and drawn by engine/fledge/texture_*.fdg; the types here carry them.
#pragma once
#include "engine/render/TextureGen.h"
#include "TextureGraphLiveness.h"
#include "TextureGraphMacroSurface.h"
#include <functional>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::render::texture_graph {
enum class Kind { Scalar, Color, Normal, Packed, Radiance };
inline const char* kindName(Kind k){switch(k){case Kind::Scalar:return "scalar";case Kind::Color:return "color";case Kind::Normal:return "normal";case Kind::Radiance:return "radiance";default:return "packed";}}
struct Op {const char* id;Kind output;std::vector<Kind> inputs;};
const std::vector<Op>& catalog();
inline void require(bool condition,const char* error){if(!condition)throw std::invalid_argument(error);}
const Op& op(const std::string& id); // throws std::invalid_argument, as all here do for what an author got wrong
// Numbers of a property; the fallback if it is null.
float scalar(const Json& j,float fallback,float lo=0,float hi=1);
int integer(const Json& j,int fallback,int lo,int hi);
bool safeId(const std::string& id);
Kind outputKind(const std::string& name);
inline constexpr size_t maxImageSourceBytes=16u*1024u*1024u;
// Packed words are 0xAARRGGBB when hasAlpha is true; legacy RGB resolvers
// leave hasAlpha false and are treated as opaque. Storage remains 4 bytes/pixel.
struct ImageMip {int width=0,height=0;size_t offset=0;};
struct ImageSource {
    int width=0,height=0;std::vector<uint32_t> rgb;bool hasAlpha=false;
    // Alternative linear RGBA float snapshot (four floats per texel).
    // Exactly one representation may be populated; HDR alpha is linear.
    std::vector<float> rgba32f;
    // Derived levels are contiguous after level zero, offsets in texels.
    std::vector<ImageMip> mips;
    bool authoredMips=false; // Standard floor-halved container chain, not derived box levels.
    bool hdr() const{return !rgba32f.empty();}
    size_t bytes() const{return hdr()?rgba32f.size()*sizeof(float):rgb.size()*sizeof(uint32_t);}
    const void* data() const{return hdr()?static_cast<const void*>(rgba32f.data()):static_cast<const void*>(rgb.data());}
};
static_assert(sizeof(float)==4,"texture graph float buffer ABI requires 32-bit floats");
void buildImageMips(ImageSource& s,size_t budget);
float mapRadiance(float v,float gain,bool reinhard);
// Trusted host must verify the exact pinned revision, return identical decoded
// pixels, alpha availability and extent within a project, and obey byte budget.
using ImageResolver=std::function<ImageSource(const std::string&,const std::string&,size_t)>;
// `readsInputs`: its formulas read the inputs at other points than their own.
struct Node {std::string id;const Op* info=nullptr;std::vector<size_t> inputs;Json parameters;std::shared_ptr<const ImageSource> image;bool readsInputs=false;};
inline bool isExternalImageSource(std::string_view id){return id=="imageAsset"||id=="imageAssetChannel"||id=="hdrAsset";}
inline bool isBufferSource(std::string_view id){return id=="bufferScalar"||id=="bufferColor";}
inline bool isImageSource(std::string_view id){return id=="image"||isExternalImageSource(id)||isBufferSource(id);}
struct Program {int size=256;std::vector<Node> nodes;std::vector<size_t> order;std::map<std::string,size_t> outputs;};
inline size_t imageSourceBytes(const Program& p){
    size_t bytes=0;for(const auto& n:p.nodes)if(n.image)bytes+=n.image->bytes();
    return bytes;
}
// Source identity for trusted pinned assets. Encoded SHA-256 is verified by
// host before compilation; dimensions and decoder ABI version guard layout.
std::string imageSourceIdentity(const Node& n);
Json properties(const std::string& id);
bool requiresMaterialized(const Program& p);
// Parameters and functions of the graph are gone from the result. The overrides are values of its parameters.
Program compile(const Json& g,const Json& overrides=Json::object(),const ImageResolver& resolver={});
// Display preview only: HDR targets use a fixed Reinhard display mapping.
// Raw export and native HDR upload use evaluateRadiance instead.
std::vector<Image> evaluateMany(const Program& p,const std::vector<size_t>& targets,int resolution=0);
std::vector<float> evaluateRadiance(const Program& p,size_t target,int resolution=0);
Image evaluate(const Program& p,size_t target,int resolution=0);
Json describeCatalog();
} // namespace nemi::render::texture_graph
