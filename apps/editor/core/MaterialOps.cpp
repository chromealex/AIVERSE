#include "apps/editor/fledge/Names.h"
#include "engine/view/MaterialLibraryFiles.h"
#include <random>
#include "MaterialOps.h"
#include "apps/editor/fledge/EditorOps.h"
#include "apps/editor/fledge/ResourceRepair.h"
#include "GraphAssetTransaction.h"
#include "TexturePublicationJournal.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <functional>
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>

#include "engine/render/Model.h"
#include "engine/render/Subsurface.h"
#include "engine/render/MacroMaterialAuthoring.h"
#include "engine/render/TextureBcEncode.h"
#include "engine/render/TextureBcGpu.h"
#include "engine/render/DdsTexture.h"
#include "tools/nemibuild/TextureCompress.h"
#include "engine/render/ExrTexture.h"
#include "engine/render/CameraExr.h"
#include "engine/render/EnvironmentIbl.h"
#include "engine/render/graph/TriplanarMaterial.h"
#include "engine/render/neural/NeuralSurface.h"
#include "engine/render/TextureGen.h"
#include "engine/render/graph/TextureGraph.h"
#include "engine/render/graph/TextureGraphContainerSource.h"
#include "engine/render/graph/TextureGraphTemplates.h"
#include "engine/render/MacroSurfaceGraph.h"
#include "engine/render/graph/TextureGraphCache.h"
#include "engine/pack/Sha256.h"
#include <memory>

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"   // stb_image_write uses sprintf (deprecated in Apple's SDK)
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_WRITE_STATIC
#define STBI_WRITE_NO_STDIO
#include "third_party/stb_image_write/stb_image_write.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {

Json okJson() { Json r = Json::object(); r.set("ok", Json::fromBool(true)); return r; }
Json strs(const std::vector<std::string>& v) { Json a = Json::array(); for (const auto& s : v) a.push(Json::string(s)); return a; }

void needProject(const Workspace& ws) {
    if (ws.project.dir.empty()) throw std::runtime_error("no game is open (open_game first)");
}

} // namespace

static Json publishGraphExr(Workspace& ws,const std::string& name,int width,int height,const char* suffix,const char* output,const std::vector<uint8_t>& exr){
    needProject(ws);
    if(!render::texture_graph::safeId(name)||exr.empty())throw std::invalid_argument("invalid EXR publication");
    const auto root=fs::canonical(ws.project.dir),dir=root/"content"/"textures";
    if(fs::is_symlink(root/"content")||fs::is_symlink(dir))throw std::runtime_error("texture destination symlink rejected");
    fs::create_directories(dir);
    const std::string rel="content/textures/"+name+suffix+".exr";
    const auto dest=root/rel,stage=fs::path(dest.string()+".stage");
    if(fs::exists(dest)||fs::is_symlink(dest)||!fs::create_directory(stage))throw std::runtime_error("EXR already exists or staging busy");
    struct Cleanup {fs::path dir;~Cleanup(){std::error_code ec;fs::remove_all(dir,ec);}} cleanup{stage};
    const auto temp=stage/"payload";
    {std::ofstream stream(temp,std::ios::binary);stream.write(reinterpret_cast<const char*>(exr.data()),std::streamsize(exr.size()));stream.close();if(!stream)throw std::runtime_error("EXR write failed");}
    fs::create_hard_link(temp,dest);
    ws.note({Change::Rules,0,0,-1,-1,-1,"Texture graph HDR bake: "+rel});
    Json r=okJson();r.set("path",Json::string(rel));r.set("output",Json::string(output));r.set("size",Json::number(int64_t(width)));r.set("width",Json::number(int64_t(width)));r.set("height",Json::number(int64_t(height)));r.set("format",Json::string("exr-rgba16f"));return r;
}
Json publishTextureGraphRadiance(Workspace& ws,const std::string& name,int size,std::span<const float> rgba){
    needProject(ws);
    if(!render::texture_graph::safeId(name)||size<8||size>1024||rgba.size()!=size_t(size)*size*4)throw std::invalid_argument("invalid HDR texture result");
    for(size_t i=0;i<rgba.size();++i)if(!std::isfinite(rgba[i])||std::abs(rgba[i])>65504.f||(i%4==3&&(rgba[i]<0.f||rgba[i]>1.f)))throw std::invalid_argument("invalid HDR texture sample");
    std::vector<uint8_t> exr;
    if(!render::cameraEncodeExrFloat(size,size,rgba,exr))throw std::runtime_error("EXR encode failed");
    return publishGraphExr(ws,name,size,size,"_radiance","radiance",exr);
}
Json publishTextureGraphEnvironment(Workspace& ws,const std::string& name,int size,std::span<const float> rgba){
    needProject(ws);
    const auto image=render::environment_ibl::fromGraphLatLong(size,rgba);
    std::vector<uint8_t> exr;
    if(!render::cameraEncodeExrHalf(image.width,image.height,image.rgba16f,exr))throw std::runtime_error("HDR environment EXR encode failed");
    return publishGraphExr(ws,name,image.width,image.height,"_environment","environment",exr);
}
Json publishTextureGraphImage(Workspace& ws,const std::string& name,const std::string& output,const render::Image& image){
    needProject(ws);
    ProjectAssetWriteLock projectLock(ws.project.dir);
    if(!render::texture_graph::safeId(name))throw std::invalid_argument("invalid texture name");
    if(render::texture_graph::outputKind(output)==render::texture_graph::Kind::Radiance)throw std::invalid_argument("radiance must be exported as EXR");
    if(image.width<8||image.width>1024||image.height!=image.width||image.rgba.size()!=size_t(image.width)*image.height*4)
        throw std::invalid_argument("invalid completed texture image");
    const auto root=fs::canonical(ws.project.dir),dir=root/"content"/"textures";
    if(fs::is_symlink(root/"content")||fs::is_symlink(dir))throw std::runtime_error("texture destination symlink rejected");
    fs::create_directories(dir);
    const std::string rel="content/textures/"+name+"_"+output+".png";
    const auto dest=root/rel;
    const auto legacyStage=fs::path(dest.string()+".stage");
    if(fs::exists(legacyStage)||fs::is_symlink(legacyStage))throw std::runtime_error("Legacy staging requires offline inspection");
    if(fs::exists(dest)||fs::is_symlink(dest))throw std::runtime_error("texture already exists");
    TexturePublicationJournal journal(root,name,output);
    const auto stage=journal.stage();
    if(!fs::create_directory(stage)){journal.finish();throw std::runtime_error("texture staging busy");}
    struct Cleanup {fs::path dir;~Cleanup(){std::error_code ec;fs::remove_all(dir,ec);}} cleanup{stage};
    std::string png;
    if(!stbi_write_png_to_func([](void* ctx,void* data,int size){static_cast<std::string*>(ctx)->append(static_cast<const char*>(data),size_t(size));},&png,image.width,image.height,4,image.rgba.data(),image.width*4)||png.empty())throw std::runtime_error("PNG encode failed");
    const auto temp=stage/"payload";
    {std::ofstream stream(temp,std::ios::binary);stream.write(png.data(),std::streamsize(png.size()));stream.close();if(!stream)throw std::runtime_error("PNG write failed");}
    Json evidence=Json::array(),record=Json::object();record.set("file",Json::string("payload"));record.set("sha256",Json::string(publicationFileSha256(temp)));evidence.push(record);journal.evidence(evidence);
    fs::create_hard_link(temp,dest);
    journal.finish();
    ws.note({Change::Rules,0,0,-1,-1,-1,"Texture graph bake: "+rel});
    Json r=okJson();r.set("path",Json::string(rel));r.set("output",Json::string(output));r.set("size",Json::number(int64_t(image.width)));return r;
}

static Json publishBcFile(Workspace& ws,const std::string& name,const std::string& output,int width,const std::string& format,const render::bc_encode::Encoded& encoded,const char* backend){
    const auto kind=render::texture_graph::outputKind(output);
    render::CompressedImage check;std::string error;
    if(!render::parseDdsTexture(encoded.dds,check,error)||check.levels.size()!=size_t(encoded.levels))throw std::runtime_error("BC DDS validation failed: "+error);
    const auto root=fs::canonical(ws.project.dir),dir=root/"content"/"textures";
    if(fs::is_symlink(root/"content")||fs::is_symlink(dir))throw std::runtime_error("texture destination symlink rejected");
    fs::create_directories(dir);
    const auto rel="content/textures/"+name+"_"+output+"_"+format+".dds";
    const auto dest=root/rel,stage=fs::path(dest.string()+".stage");
    if(fs::exists(dest)||fs::is_symlink(dest)||!fs::create_directory(stage))throw std::runtime_error("texture already exists or staging busy");
    struct Cleanup{fs::path dir;~Cleanup(){std::error_code ec;fs::remove_all(dir,ec);}}cleanup{stage};
    const auto temp=stage/"payload";
    {std::ofstream stream(temp,std::ios::binary);stream.write(encoded.dds.data(),std::streamsize(encoded.dds.size()));stream.close();if(!stream)throw std::runtime_error("DDS write failed");}
    fs::create_hard_link(temp,dest);
    ws.note({Change::Rules,0,0,-1,-1,-1,"Texture graph BC bake: "+rel});
    Json r=okJson();r.set("path",Json::string(rel));r.set("output",Json::string(output));r.set("size",Json::number(int64_t(width)));
    r.set("format",Json::string(format));r.set("compressionBackend",Json::string(backend));r.set("mipLevels",Json::number(int64_t(encoded.levels)));
    r.set("compressedBytes",Json::number(int64_t(encoded.payload)));r.set("rgbaBytes",Json::number(int64_t(encoded.rgbaBytes)));
    r.set("sRGB",Json::fromBool(kind==render::texture_graph::Kind::Color));return r;
}

// Explicit external codec invocation. Stage is exclusive; only validated
// complete containers are published via hard link. No fallback/re-encoding.
static Json publishExternalTexture(Workspace& ws,const std::string& name,const std::string& output,int size,
    const std::string& format,bool mipmaps,const render::Image* image,std::span<const float> radiance){
    needProject(ws);
    using namespace render;
    if(!texture_graph::safeId(name)||size<8||size>1024)throw std::invalid_argument("Invalid external texture export");
    const auto kind=texture_graph::outputKind(output);
    const bool hdr=format=="bc6h"||format=="bc6hs";
    const bool astc=format=="astc4x4"||format=="astc6x6";
    if((!hdr&&!astc&&format!="bc7")||(hdr!=(kind==texture_graph::Kind::Radiance)))throw std::invalid_argument("Incompatible external codec format");
    if(hdr){
        if(radiance.size()!=size_t(size)*size*4u)throw std::invalid_argument("Invalid HDR extent");
        for(size_t i=0;i<radiance.size();++i){
            const float v=radiance[i];
            if(!std::isfinite(v)||std::abs(v)>65504.f||(i%4==3&&v!=1.f)||(i%4!=3&&format=="bc6h"&&v<0.f))
                throw std::invalid_argument("BC6H requires opaque alpha and unsigned BC6H requires nonnegative RGB; use EXR or signed BC6H");
        }
    }else if(!image||image->width!=size||image->height!=size||image->rgba.size()!=size_t(size)*size*4u)throw std::invalid_argument("Invalid LDR extent");
    const auto root=fs::canonical(ws.project.dir),dir=root/"content"/"textures";
    if(fs::is_symlink(root/"content")||fs::is_symlink(dir))throw std::runtime_error("texture destination symlink rejected");
    fs::create_directories(dir);
    const auto rel="content/textures/"+name+"_"+output+"_"+format+(astc?".ktx2":".dds");
    const auto dest=root/rel,stage=fs::path(dest.string()+".stage");
    if(fs::exists(dest)||fs::is_symlink(dest)||!fs::create_directory(stage))throw std::runtime_error("texture already exists or staging busy");
    struct Cleanup{fs::path dir;~Cleanup(){std::error_code ec;fs::remove_all(dir,ec);}}cleanup{stage};
    const bool color=kind==texture_graph::Kind::Color;
    std::string container,error;
    if(astc){
        nemi::build::AstcOptions opt;opt.block=format=="astc4x4"?4:6;opt.srgb=color;opt.mipmaps=mipmaps;opt.semanticMips=true;opt.normal=kind==texture_graph::Kind::Normal;
        if(!nemi::build::encodeAstcKtx2(image->rgba.data(),size,size,opt,nemi::build::findAstcenc(),stage.string(),container,error))throw std::runtime_error(error);
    }else{
        std::string source;
        if(hdr){
            std::vector<uint8_t> bytes;
            if(!cameraEncodeExrFloat(size,size,radiance,bytes))throw std::runtime_error("BC6H source EXR encode failed");
            source.assign(reinterpret_cast<const char*>(bytes.data()),bytes.size());
        }else if(!stbi_write_png_to_func([](void* ctx,void* data,int count){static_cast<std::string*>(ctx)->append(static_cast<const char*>(data),size_t(count));},&source,size,size,4,image->rgba.data(),size*4)||source.empty())throw std::runtime_error("BC7 source PNG encode failed");
        if(!nemi::build::encodeCompressonatorDds(source,hdr?".exr":".png",size,size,format,mipmaps,nemi::build::findCompressonator(),stage.string(),container,error))throw std::runtime_error(error);
        if(format=="bc7"&&container.size()>=148&&container.compare(0,4,"DDS ")==0&&container.compare(84,4,"DX10")==0){
            // BC7 UNORM/SRGB have identical block bytes. Set authored channel intent.
            const auto dxgi=uint32_t(uint8_t(container[128]))|(uint32_t(uint8_t(container[129]))<<8)|(uint32_t(uint8_t(container[130]))<<16)|(uint32_t(uint8_t(container[131]))<<24);
            if(dxgi==98||dxgi==99){container[128]=char(color?99:98);}
        }
    }
    CompressedImage check;
    const auto expected=hdr?(format=="bc6h"?BlockFormat::BC6H_UFloat:BlockFormat::BC6H_SFloat):astc?(format=="astc4x4"?BlockFormat::ASTC_4x4:BlockFormat::ASTC_6x6):BlockFormat::BC7;
    int levels=1;for(int n=size;mipmaps&&n>1;n/=2)++levels;
    if(!(astc?parseKtx2(container,check,error):parseDdsTexture(container,check,error))||check.format!=expected||
       check.width!=size||check.height!=size||check.depth!=1||check.arrayLayers!=1||check.faces!=1||check.oneDimensional||check.threeDimensional||
       check.levels.size()!=size_t(levels)||check.srgb!=color)
        throw std::runtime_error("External texture codec result rejected: "+error);
    uint64_t compressed=0,raw=0;for(int i=0;i<levels;++i){compressed+=check.levels[size_t(i)].size();raw+=uint64_t(levelWidth(check,i))*levelHeight(check,i)*(hdr?8u:4u);}
    const auto temp=stage/"payload";
    {std::ofstream stream(temp,std::ios::binary);stream.write(container.data(),std::streamsize(container.size()));stream.close();if(!stream)throw std::runtime_error("Container write failed");}
    fs::create_hard_link(temp,dest);
    ws.note({Change::Rules,0,0,-1,-1,-1,"Texture graph external codec: "+rel});
    Json result=okJson();result.set("path",Json::string(rel));result.set("output",Json::string(output));result.set("size",Json::number(int64_t(size)));
    result.set("format",Json::string(format));result.set("compressionBackend",Json::string(astc?"astcenc":"compressonator"));
    result.set("mipLevels",Json::number(int64_t(levels)));result.set("compressedBytes",Json::number(int64_t(compressed)));result.set("rgbaBytes",Json::number(int64_t(raw)));result.set("sRGB",Json::fromBool(color));return result;
}
Json publishTextureGraphRadianceFormat(Workspace& ws,const std::string& name,int size,std::span<const float> rgba,const std::string& format,bool mipmaps){
    if(format=="exr"||format=="png"||format.empty())return publishTextureGraphRadiance(ws,name,size,rgba);
    return publishExternalTexture(ws,name,"radiance",size,format,mipmaps,nullptr,rgba);
}
Json publishTextureGraphCompressed(Workspace& ws,const std::string& name,const std::string& output,const render::Image& image,const std::string& format,bool mipmaps){
    needProject(ws);
    using namespace render::bc_encode;
    using render::texture_graph::Kind;
    if(!render::texture_graph::safeId(name))throw std::invalid_argument("invalid texture name");
    const auto kind=render::texture_graph::outputKind(output);
    if(format=="astc4x4"||format=="astc6x6"||format=="bc7")return publishExternalTexture(ws,name,output,image.width,format,mipmaps,&image,{});
    const auto f=parseFormat(format);
    if(kind==Kind::Radiance||(f==Format::BC4&&kind!=Kind::Scalar)||(f==Format::BC5&&kind!=Kind::Normal))
        throw std::invalid_argument("BC4 is scalar-only, BC5 is normal-only; radiance must remain HDR");
    const auto encoded=encodeDds(image.rgba,image.width,image.height,f,kind==Kind::Color,kind==Kind::Normal,mipmaps);
    return publishBcFile(ws,name,output,image.width,format,encoded,"cpu");
}
Json publishTextureGraphBcBlocks(Workspace& ws,const std::string& name,const std::string& output,int size,const std::string& format,std::span<const uint8_t> blocks){
    needProject(ws);using namespace render::bc_encode;using render::texture_graph::Kind;
    if(!render::texture_graph::safeId(name))throw std::invalid_argument("invalid texture name");
    const auto kind=render::texture_graph::outputKind(output);const auto f=parseFormat(format);
    if(kind==Kind::Radiance||(f==Format::BC4&&kind!=Kind::Scalar)||(f==Format::BC5&&kind!=Kind::Normal))throw std::invalid_argument("Invalid GPU BC output");
    const bool mips=blocks.size()!=gpuBcBytes(size,f,false);
    const auto encoded=wrapGpuBcChain(size,f,kind==Kind::Color,mips,blocks);
    return publishBcFile(ws,name,output,size,format,encoded,"gpu");
}

namespace {
struct PinnedRaster {std::string revision;render::texture_graph::ImageSource source;};
float decodeGraphHalf(uint16_t h){
    const unsigned exponent=(h>>10)&31u,mantissa=h&1023u;
    if(exponent==31)throw std::invalid_argument("nonfinite HDR texel");
    const float v=exponent?std::ldexp(1.f+float(mantissa)/1024.f,int(exponent)-15):std::ldexp(float(mantissa),-24);
    return (h&0x8000u)?-v:v;
}
std::string readPinnedEncoded(const Workspace& ws,const std::string& rel,size_t cap=16u*1024u*1024u){
    needProject(ws);
    const fs::path relative(rel);
    if(rel.size()>512||rel.find('\0')!=std::string::npos||rel.find('\\')!=std::string::npos||rel.find(':')!=std::string::npos||relative.is_absolute()||relative.empty()||*relative.begin()!="content")throw std::invalid_argument("image asset must be inside project content");
    auto path=fs::canonical(ws.project.dir);
    for(const auto& part:relative){
        if(part==".."||part=="."||part.empty())throw std::invalid_argument("invalid image asset path");
        path/=part;if(fs::is_symlink(path))throw std::invalid_argument("image asset symlink rejected");
    }
    if(!fs::is_regular_file(path))throw std::runtime_error("image asset missing");
    const auto length=fs::file_size(path);
    if(!length||length>16u*1024u*1024u||length>cap)throw std::runtime_error("image asset exceeds encoded read budget");
    std::string bytes(size_t(length),'\0');std::ifstream stream(path,std::ios::binary);
    if(!stream.read(bytes.data(),std::streamsize(bytes.size()))||stream.peek()!=std::char_traits<char>::eof())throw std::runtime_error("image asset changed during read");
    return bytes;
}
std::string encodedRevision(const std::string& bytes){
    const auto digest=pack::sha256(bytes.data(),bytes.size());
    return pack::toHex(digest.data(),digest.size());
}
PinnedRaster readPinnedRaster(const Workspace& ws,const std::string& rel,const std::string& expected,size_t maxBytes){
    const auto bytes=readPinnedEncoded(ws,rel);
    PinnedRaster result;result.revision=encodedRevision(bytes);
    if(!expected.empty()&&expected!=result.revision)throw std::runtime_error("image asset revision changed; explicitly reselect or refresh source");
    const bool hdr=bytes.compare(0,10,"#?RADIANCE")==0||bytes.compare(0,6,"#?RGBE")==0;
    const bool exr=bytes.size()>=4&&bytes.compare(0,4,"\x76\x2f\x31\x01",4)==0;
    auto& source=result.source;
    source.hasAlpha=true;
    if(hdr||exr){
        render::RadianceImage image;std::string error;
        // Decoder uses 8 bytes/pixel, graph snapshot uses 16.
        const bool ok=hdr?render::parseRadianceHdr(bytes,image,error,maxBytes/2):render::parseOpenExr(bytes,image,error,maxBytes/2);
        if(!ok)throw std::runtime_error(error);
        if(image.width>4096||image.height>4096)throw std::runtime_error("HDR image extent exceeds graph limit");
        source.width=image.width;source.height=image.height;
        source.rgba32f.reserve(image.rgba16f.size());
        for(uint16_t h:image.rgba16f)source.rgba32f.push_back(decodeGraphHalf(h));
    }else if(render::isKtx2(bytes)||bytes.compare(0,4,"DDS ")==0){
        source=render::texture_graph::decodeContainerSource(bytes,maxBytes);
    }else{
        render::Image image;
        if(!render::decodeTextureGraphRaster(bytes,maxBytes/4,image))throw std::runtime_error("unsupported PNG/JPEG/HDR/EXR/DDS/KTX2 or image source exceeds decoded budget");
        source.width=image.width;source.height=image.height;
        const auto& rgba=image.rgba;source.rgb.resize(rgba.size()/4);
        for(size_t i=0;i<source.rgb.size();++i)source.rgb[i]=(uint32_t(rgba[i*4+3])<<24)|(uint32_t(rgba[i*4])<<16)|(uint32_t(rgba[i*4+1])<<8)|rgba[i*4+2];
    }
    return result;
}
}
render::texture_graph::ImageResolver textureGraphImageResolver(const Workspace& ws){
    return [&ws](const std::string& path,const std::string& revision,size_t budget){
        return readPinnedRaster(ws,path,revision,budget).source;
    };
}

Json publishTextureGraphSet(Workspace& ws,const std::string& name,const Json& graph,const Json& overrides,const std::vector<render::Image>& images,const std::vector<std::string>& backends){
    needProject(ws);ProjectAssetWriteLock projectLock(ws.project.dir);const auto program=render::texture_graph::compile(graph,overrides,textureGraphImageResolver(ws));
    if(program.outputs.count("radiance"))throw std::invalid_argument("mixed HDR/PNG sets require separate EXR export");
    if(images.size()!=program.outputs.size()||backends.size()!=images.size())throw std::invalid_argument("incomplete texture set");
    for(size_t i=0;i<images.size();++i){
        const auto& image=images[i];const auto& backend=backends[i];
        if(image.width!=program.size||image.height!=program.size||image.rgba.size()!=size_t(program.size)*program.size*4||
           (backend!="cpu"&&backend!="metal"&&backend!="vulkan"))throw std::invalid_argument("invalid completed texture set image");
    }
        if(!render::texture_graph::safeId(name))throw std::invalid_argument("invalid texture set name");
        const auto root=fs::canonical(ws.project.dir),dir=root/"content"/"textures";
        if(fs::is_symlink(root/"content")||fs::is_symlink(dir))throw std::runtime_error("texture directory symlink rejected");
        fs::create_directories(dir);const auto dest=dir/name;
        const auto legacyStage=dir/("."+name+".stage");
        if(fs::exists(legacyStage)||fs::is_symlink(legacyStage))throw std::runtime_error("Legacy staging requires offline inspection");
        if(fs::exists(dest)||fs::is_symlink(dest))throw std::runtime_error("texture set exists");
        TexturePublicationJournal journal(root,name,"");
        const auto stage=journal.stage();
        if(!fs::create_directory(stage)){journal.finish();throw std::runtime_error("texture set staging busy");}
        struct Cleanup {fs::path dir;~Cleanup(){std::error_code ec;fs::remove_all(dir,ec);}} cleanup{stage};
        Json files=Json::array();size_t i=0;
        for(const auto& [output,index]:program.outputs){
            (void)index;const auto& img=images[i];const auto& backend=backends[i++];std::string png;
            if(!stbi_write_png_to_func([](void* ctx,void* data,int size){static_cast<std::string*>(ctx)->append(static_cast<const char*>(data),size_t(size));},&png,img.width,img.height,4,img.rgba.data(),img.width*4)||png.empty())throw std::runtime_error("PNG encode failed");
            std::ofstream stream(stage/(output+".png"),std::ios::binary);stream.write(png.data(),std::streamsize(png.size()));stream.close();if(!stream)throw std::runtime_error("PNG stage write failed");
            Json row=Json::object();row.set("output",Json::string(output));row.set("path",Json::string("content/textures/"+name+"/"+output+".png"));
            row.set("backend",Json::string(backend));row.set("sRGB",Json::fromBool(render::texture_graph::outputKind(output)==render::texture_graph::Kind::Color));files.push(row);
        }
        Json manifest=Json::object();manifest.set("version",Json::number(int64_t(1)));manifest.set("graph",graph);manifest.set("overrides",overrides);manifest.set("files",files);manifest.set("size",Json::number(int64_t(program.size)));
        {std::ofstream stream(stage/"texture-set.json",std::ios::binary);stream<<manifest.dump(2)<<"\n";stream.close();if(!stream)throw std::runtime_error("texture set manifest write failed");}
        // Cooperating publishers share the exclusive stage directory.
        // No promise against an external process creating an empty destination.
        if(fs::exists(dest)||fs::is_symlink(dest))throw std::runtime_error("destination appeared during bake");
        Json evidence=Json::array();
        auto recordFile=[&](const std::string& file){Json record=Json::object();record.set("file",Json::string(file));record.set("sha256",Json::string(publicationFileSha256(stage/file)));evidence.push(record);};
        for(const auto& [output,index]:program.outputs){(void)index;recordFile(output+".png");}
        recordFile("texture-set.json");journal.evidence(evidence);
        fs::rename(stage,dest);
        journal.finish();
        ws.note({Change::Rules,0,0,-1,-1,-1,"Texture graph set: "+name});
        Json r=okJson();r.set("files",files);r.set("size",Json::number(int64_t(program.size)));r.set("manifest",Json::string("content/textures/"+name+"/texture-set.json"));return r;

}

void registerMaterialOps(Workspace& ws) {
    Workspace* w = &ws;
    auto add = [&ws](const char* name, const std::string& desc, const std::string& schema, Workspace::OpFn fn) {
        ws.registerOp({name, desc, Json::parse(schema), std::move(fn), false});
    };

    // Graph source documents and baked images have independent publication.
    // Fixed safe names, canonical parent check and exclusive staging directory.
    auto graphPath=[w](const std::string& name){
        needProject(*w);if(!render::texture_graph::safeId(name))throw std::invalid_argument("invalid texture graph name");
        auto root=fs::canonical(w->project.dir);auto dir=root/"texturegraphs";
        if(fs::is_symlink(dir))throw std::runtime_error("texturegraphs directory is a symlink");
        return dir/(name+".json");
    };
    auto readGraph=[](const fs::path& file){
        if(fs::is_symlink(file)||!fs::is_regular_file(file)||fs::file_size(file)>256*1024)throw std::runtime_error("texture graph missing or invalid");
        return Json::parseFile(file.string());
    };
    auto publish=[](const fs::path& file,const std::string& bytes,bool overwrite,const Json* expected=nullptr){
        fs::create_directories(file.parent_path());
        if(fs::is_symlink(file)||fs::is_symlink(file.parent_path()))throw std::runtime_error("symlink destination rejected");
        const auto staging=fs::path(file.string()+".stage");
        if(!fs::create_directory(staging))throw std::runtime_error("publication already in progress or stale staging directory");
        struct Cleanup {fs::path dir;~Cleanup(){std::error_code ec;fs::remove_all(dir,ec);}} cleanup{staging};
        if(overwrite&&(!expected||!fs::is_regular_file(file)||fs::is_symlink(file)||fs::file_size(file)>256*1024||!(Json::parseFile(file.string())==*expected)))throw std::runtime_error("texture graph changed before publication");
        auto temp=staging/"payload";
        {std::ofstream stream(temp,std::ios::binary);stream.write(bytes.data(),std::streamsize(bytes.size()));stream.close();if(!stream)throw std::runtime_error("texture graph publication write failed");}
        if(overwrite)fs::rename(temp,file);
        else fs::create_hard_link(temp,file); // exclusive creation, never overwrite existing asset
    };
    add("texture_graph_publications_get","Inspect pending CPU/GPU texture publication intents; never delete or repair assets.",R"({"type":"object","additionalProperties":false})",[w](const Json&){needProject(*w);Json r=okJson();r.set("publications",TexturePublicationJournal::inspect(fs::canonical(w->project.dir)));return r;});
    add("texture_graph_publication_finalize","Archive verified texture publication journal; no asset deletion.",R"({"type":"object","properties":{"id":{"type":"string"}},"required":["id"],"additionalProperties":false})",[w](const Json& p){needProject(*w);TexturePublicationJournal::finalize(fs::canonical(w->project.dir),p.getStr("id"));return okJson();});
    add("texture_graph_publication_quarantine","Move an isolated unpublished texture intent to project-local quarantine; never move published assets.",R"({"type":"object","properties":{"id":{"type":"string"}},"required":["id"],"additionalProperties":false})",[w](const Json& p){needProject(*w);Json r=okJson();r.set("quarantineId",Json::string(TexturePublicationJournal::quarantine(fs::canonical(w->project.dir),p.getStr("id"))));return r;});
    add("texture_graph_quarantine_get","List isolated texture publication quarantine entries.",R"({"type":"object","additionalProperties":false})",[w](const Json&){needProject(*w);Json r=okJson();r.set("quarantine",TexturePublicationJournal::inspectQuarantine(fs::canonical(w->project.dir)));return r;});
    add("texture_graph_quarantine_restore","Restore quarantined journal to pending state without publishing files.",R"({"type":"object","properties":{"id":{"type":"string"}},"required":["id"],"additionalProperties":false})",[w](const Json& p){needProject(*w);Json r=okJson();r.set("publicationId",Json::string(TexturePublicationJournal::restoreQuarantine(fs::canonical(w->project.dir),p.getStr("id"))));return r;});
    add("texture_graph_publication_resume","Publish a complete verified isolated stage to a vacant destination.",R"({"type":"object","properties":{"id":{"type":"string"}},"required":["id"],"additionalProperties":false})",[w](const Json& p){needProject(*w);TexturePublicationJournal::resume(fs::canonical(w->project.dir),p.getStr("id"));w->note({Change::Rules,0,0,-1,-1,-1,"Recovered texture publication"});return okJson();});
    auto textureCache=std::make_shared<render::texture_graph::EvaluationCache>();
    const std::string graphSchema=R"({"type":"object","properties":{"name":{"type":"string"},"graph":{"type":"object"},"expected":{"type":"object"},"node":{"type":"string"},"output":{"type":"string"},"textureName":{"type":"string"},"overrides":{"type":"object"},"format":{"enum":["png","bc1","bc3","bc4","bc5","bc7","astc4x4","astc6x6","exr","bc6h","bc6hs"]},"mipmaps":{"type":"boolean"}}})";
    add("texture_graph_cache","Inspect or clear this Workspace texture evaluation cache.",R"({"properties":{"clear":{"type":"boolean"}}})",[w,textureCache](const Json& p){textureCache->selectProject(w->project.dir);if(p.getBool("clear"))textureCache->clear();return textureCache->status();});
    add("texture_graph_image_asset","Inspect a project PNG/JPEG/HDR/uncompressed EXR/DDS/KTX2 and return its immutable source revision, dimensions and format.",R"({"type":"object","properties":{"asset":{"type":"string"}},"required":["asset"]})",[w](const Json& p){
        auto image=readPinnedRaster(*w,p.getStr("asset"),"",render::texture_graph::maxImageSourceBytes);
        Json r=okJson();r.set("asset",Json::string(p.getStr("asset")));r.set("revision",Json::string(image.revision));
        r.set("width",Json::number(int64_t(image.source.width)));r.set("height",Json::number(int64_t(image.source.height)));
        r.set("format",Json::string(image.source.hdr()?"rgba32f-linear":image.source.authoredMips?"rgba8-container":"rgba8"));
        r.set("mipLevels",Json::number(int64_t(image.source.authoredMips?image.source.mips.size():1)));
        r.set("decodedBytes",Json::number(int64_t(image.source.bytes())));return r;
    });
    add("texture_graph_dependency_revisions","Read current SHA-256 revisions of bounded project image dependencies, without decoding or writing.",R"({"type":"object","properties":{"assets":{"type":"array","items":{"type":"string"}}},"required":["assets"]})",[w](const Json& p){
        needProject(*w);
        const auto& assets=p["assets"];
        if(!assets.isArray()||assets.size()>64)throw std::invalid_argument("dependency scan requires at most 64 assets");
        size_t remaining=64u*1024u*1024u;std::set<std::string> seen;Json revisions=Json::array();
        for(const auto& v:assets.items()){
            if(!v.isString()||!seen.insert(v.str()).second)throw std::invalid_argument("invalid or duplicate dependency asset");
            Json row=Json::object();row.set("asset",v);
            try{
                const auto bytes=readPinnedEncoded(*w,v.str(),remaining);remaining-=bytes.size();
                row.set("revision",Json::string(encodedRevision(bytes)));row.set("status",Json::string("ready"));
            }catch(const std::exception& e){row.set("status",Json::string("unavailable"));row.set("error",Json::string(e.what()));}
            revisions.push(row);
        }
        Json r=okJson();r.set("revisions",revisions);return r;
    });
    add("texture_graph_catalog","Native typed procedural CPU node catalog.",R"({"type":"object"})",[](const Json&){return render::texture_graph::describeCatalog();});
    add("texture_graph_templates","Validated native PBR starter graph documents.",R"({"type":"object"})",[](const Json&){Json r=okJson();r.set("templates",render::texture_graph::templates());return r;});
    add("macro_material_templates", "List editable native MACRO starter graphs with validated metric tile and displacement profiles.", R"({"type":"object","properties":{}})", [](const Json&) {
        const auto templates = render::texture_graph::templates();
        Json compatible = Json::array();
        for (const auto& entry : templates.items()) {
            Json profile;
            if (render::macro::surfaceGraphProfile(render::texture_graph::compile(entry["graph"]), profile)) {
                Json row = entry;
                row.set("profile", std::move(profile));
                compatible.push(std::move(row));
            }
        }
        Json result = okJson();
        result.set("templates", std::move(compatible));
        return result;
    });
    add("texture_graph_list","List saved texture graph documents.",R"({"type":"object"})",[graphPath](const Json&){
        auto dir=graphPath("placeholder").parent_path();std::vector<std::string> names;
        if(fs::exists(dir))for(const auto& e:fs::directory_iterator(dir))if(!e.is_symlink()&&e.is_regular_file()&&e.path().extension()==".json"&&render::texture_graph::safeId(e.path().stem().string()))names.push_back(e.path().stem().string());
        std::sort(names.begin(),names.end());Json r=okJson();r.set("graphs",strs(names));return r;
    });
    add("texture_graph_get","Read saved source graph.",graphSchema,[graphPath,readGraph](const Json& p){Json r=okJson();r.set("graph",readGraph(graphPath(p.getStr("name"))));return r;});
    add("texture_graph_validate","Validate types, topology, parameters and work budget without evaluating or writing.",graphSchema,[w](const Json& p){
        auto program=render::texture_graph::compile(p["graph"],p.has("overrides")?p["overrides"]:Json::object(),textureGraphImageResolver(*w));Json r=okJson();r.set("nodes",Json::number(int64_t(program.nodes.size())));r.set("size",Json::number(int64_t(program.size)));return r;
    });
    // Both paths publish the same editable Texture Graph document under its project lock.
    auto graphResult = [w](const Json& p, bool macroSurface) {
        auto program = render::texture_graph::compile(p["graph"], Json::object(), textureGraphImageResolver(*w));
        Json result = okJson();
        if (macroSurface) {
            Json profile;
            std::string reason;
            if (!render::macro::surfaceGraphProfile(program, profile, &reason))
                throw std::invalid_argument(reason);
            const bool direct = render::macro::SurfaceRayProgram::compile(program, &reason).has_value();
            result.set("profile", std::move(profile));
            result.set("evaluation", Json::string(direct ? "surfaceRay" : "bakedOnly"));
            if (!direct) result.set("reason", Json::string(reason));
        }
        return result;
    };
    auto saveGraph = [w,graphPath,readGraph,publish,graphResult](const Json& p, bool macroSurface) {
        needProject(*w);
        ProjectAssetWriteLock projectLock(w->project.dir);
        Json r = graphResult(p, macroSurface);
        auto file = graphPath(p.getStr("name"));
        if (macroSurface && p.has("expected") && !fs::exists(file))
            throw std::runtime_error("texture graph removed; reload before save");
        bool exists=fs::exists(file);
        if(exists&&(!p["expected"].isObject()||!(readGraph(file)==p["expected"])))throw std::runtime_error("texture graph changed; reload before save");
        const auto bytes=p["graph"].dump(2)+"\n";
        if(bytes.size()>256*1024)throw std::invalid_argument("saved texture graph exceeds 256 KiB file limit");
        publish(file,bytes,exists,&p["expected"]);
        r.set("graph", p["graph"]);
        return r;
    };
    add("texture_graph_set","Save validated graph; existing source requires matching expected document. No texture bake.",graphSchema,
        [saveGraph](const Json& p){ return saveGraph(p, false); });
    add("macro_surface_validate", "Check physical height and normal outputs and report SurfaceRay eligibility without writing.",
        R"({"type":"object","properties":{"graph":{"type":"object"}},"required":["graph"],"additionalProperties":false})",
        [graphResult](const Json& p){ return graphResult(p, true); });
    add("macro_surface_save", "Save an editable metric MACRO graph. Updates require the original expected document. No bake or material change.",
        R"({"type":"object","properties":{"name":{"type":"string"},"graph":{"type":"object"},"expected":{"type":"object"}},"required":["name","graph"],"additionalProperties":false})",
        [saveGraph](const Json& p){ return saveGraph(p, true); });
    add("texture_graph_preview","Evaluate one node or output at up to 32x32, return actual RGBA8 hex without disk writes.",graphSchema,[w,textureCache](const Json& p){
        auto program=render::texture_graph::compile(p["graph"],p.has("overrides")?p["overrides"]:Json::object(),textureGraphImageResolver(*w));size_t target=program.nodes.size();
        if(p.has("node")){for(size_t i=0;i<program.nodes.size();++i)if(program.nodes[i].id==p.getStr("node"))target=i;}
        else {auto it=program.outputs.find(p.getStr("output"));if(it!=program.outputs.end())target=it->second;}
        textureCache->selectProject(w->project.dir);bool cacheHit=false;
        auto img=textureCache->evaluate(program,{target},std::min(program.size,32),cacheHit).front();
        const auto hex=fledge::bytesToHex({reinterpret_cast<const char*>(img.rgba.data()),img.rgba.size()});
        Json r=okJson();r.set("width",Json::number(int64_t(img.width)));r.set("height",Json::number(int64_t(img.height)));r.set("rgbaHex",Json::string(hex));r.set("cacheHit",Json::fromBool(cacheHit));return r;
    });
    add("texture_graph_bake","Evaluate one declared output at full resolution and publish new PNG or linear HALF EXR under content/textures; never overwrite.",graphSchema,[w,textureCache](const Json& p){
        needProject(*w);auto program=render::texture_graph::compile(p["graph"],p.has("overrides")?p["overrides"]:Json::object(),textureGraphImageResolver(*w));auto output=p.getStr("output"),name=p.getStr("textureName");
        if(!render::texture_graph::safeId(name))throw std::invalid_argument("invalid texture name");
        auto it=program.outputs.find(output);if(it==program.outputs.end())throw std::invalid_argument("unknown output");
        if(output=="radiance"){
            const auto rgba=render::texture_graph::evaluateRadiance(program,it->second);
            auto r=publishTextureGraphRadianceFormat(*w,name,program.size,std::span<const float>(rgba.data(),rgba.size()),p.getStr("format","exr"),p.getBool("mipmaps",true));
            r.set("backend",Json::string("cpu"));return r;
        }
        textureCache->selectProject(w->project.dir);bool cacheHit=false;
        auto img=textureCache->evaluate(program,{it->second},0,cacheHit).front();
        const auto format=p.getStr("format","png");
        auto r=format=="png"?publishTextureGraphImage(*w,name,output,img):
            publishTextureGraphCompressed(*w,name,output,img,format,p.getBool("mipmaps",true));
        r.set("cacheHit",Json::fromBool(cacheHit));return r;
    });

    add("texture_graph_bake_environment","Bake graph radiance into a new 2:1 linear EXR lat-long environment; never overwrite.",graphSchema,[w](const Json& p){
        needProject(*w);
        const auto program=render::texture_graph::compile(p["graph"],p.has("overrides")?p["overrides"]:Json::object(),textureGraphImageResolver(*w));
        const auto target=program.outputs.find("radiance");
        if(target==program.outputs.end())throw std::invalid_argument("Bind a radiance output first");
        const auto rgba=render::texture_graph::evaluateRadiance(program,target->second);
        auto r=publishTextureGraphEnvironment(*w,p.getStr("textureName"),program.size,rgba);
        r.set("backend",Json::string("cpu"));return r;
    });

    add("texture_graph_bake_set","Bake all declared outputs into a new named directory; stage all PNGs before publication, no overwrite of existing set.",graphSchema,[w,textureCache](const Json& p){
        needProject(*w);const auto overrides=p.has("overrides")?p["overrides"]:Json::object();const auto program=render::texture_graph::compile(p["graph"],overrides,textureGraphImageResolver(*w));
        if(program.outputs.count("radiance"))throw std::invalid_argument("Export radiance separately as EXR before baking normalized PBR outputs");
        std::vector<size_t> targets;for(const auto& [output,index]:program.outputs)targets.push_back(index);
        textureCache->selectProject(w->project.dir);bool cacheHit=false;
        auto images=textureCache->evaluate(program,targets,0,cacheHit);
        auto r=publishTextureGraphSet(*w,p.getStr("textureName"),p["graph"],overrides,images,std::vector<std::string>(images.size(),"cpu"));
        r.set("cacheHit",Json::fromBool(cacheHit));return r;
    });

    add("texture_graph_hdr_material_variant","Create an inherited persistent PBR material referencing an existing linear EXR or BC6H bake; does not overwrite assets.",R"({"properties":{"textureName":{"type":"string"},"materialName":{"type":"string"},"base":{"type":"string"},"channel":{"enum":["color","emissive"]},"format":{"enum":["exr","bc6h","bc6hs"]}},"required":["textureName","materialName","base","channel"]})",[w](const Json& p){
        needProject(*w);
        const auto set=p.getStr("textureName"),name=p.getStr("materialName"),base=p.getStr("base"),channel=p.getStr("channel");
        if(!render::texture_graph::safeId(set)||!render::texture_graph::safeId(name)||!render::texture_graph::safeId(base)||name==base||(channel!="color"&&channel!="emissive"))throw std::invalid_argument("invalid HDR variant arguments");
        const auto root=fs::canonical(w->project.dir);
        const auto format=p.getStr("format","exr");
        if(format!="exr"&&format!="bc6h"&&format!="bc6hs")throw std::invalid_argument("Invalid HDR variant format");
        const auto rel="content/textures/"+set+(format=="exr"?"_radiance.exr":"_radiance_"+format+".dds");
        const auto file=root/rel;
        if(fs::is_symlink(root/"content")||fs::is_symlink(root/"content"/"textures")||fs::is_symlink(file)||!fs::is_regular_file(file)||fs::file_size(file)>32u*1024u*1024u)throw std::runtime_error("missing or invalid HDR bake");
        std::ifstream stream(file,std::ios::binary);
        const std::string bytes((std::istreambuf_iterator<char>(stream)),std::istreambuf_iterator<char>());
        render::RadianceImage hdr;std::string error;
        if(format=="exr"){if(!render::parseOpenExr(bytes,hdr,error,32u*1024u*1024u))throw std::runtime_error(error);}
        else {render::CompressedImage image;if(!render::parseDdsTexture(bytes,image,error)||image.format!=(format=="bc6h"?render::BlockFormat::BC6H_UFloat:render::BlockFormat::BC6H_SFloat)||image.faces!=1||image.arrayLayers!=1||image.depth!=1||image.oneDimensional||image.threeDimensional)throw std::runtime_error("Invalid BC6H variant source: "+error);}
        const auto lib=loadMaterialLibrary(*w);
        if(lib.has(name)||!lib[base].isObject())throw std::runtime_error("variant name exists or base material missing");
        Json material=Json::object();material.set("base",Json::string(base));
        material.set(channel=="color"?"texture":"emissiveMap",Json::string(rel));
        if(channel=="emissive"){material.set("emissive",Json::parse("[1,1,1]"));material.set("emissiveStrength",Json::number(1.0));}
        Json args=Json::object();args.set("name",Json::string(name));args.set("material",material);
        return w->call("material_set",args,"texture-graph-hdr");
    });

    add("texture_graph_material_variant","Create a new inherited library material from a baked set manifest. Optional macroSurface binds validated metric height+normal outputs. Requires explicit new material and base names; no regeneration or overwrite.",R"({"properties":{"textureName":{"type":"string"},"materialName":{"type":"string"},"base":{"type":"string"},"macroSurface":{"type":"boolean"}},"required":["textureName","materialName","base"]})",[w](const Json& p){
        needProject(*w);
        const auto set=p.getStr("textureName"),name=p.getStr("materialName"),base=p.getStr("base");
        if(!render::texture_graph::safeId(set)||!render::texture_graph::safeId(name)||!render::texture_graph::safeId(base)||name==base)throw std::invalid_argument("invalid variant names");
        const auto root=fs::canonical(w->project.dir),dir=root/"content"/"textures"/set,file=dir/"texture-set.json";
        if(fs::is_symlink(root/"content")||fs::is_symlink(root/"content"/"textures")||fs::is_symlink(dir)||fs::is_symlink(file)||!fs::is_regular_file(file)||fs::file_size(file)>512*1024)throw std::runtime_error("invalid texture set manifest");
        const auto manifest=Json::parseFile(file.string());
        if(manifest.getInt("version")!=1)throw std::runtime_error("unsupported texture set manifest");
        const auto program=render::texture_graph::compile(manifest["graph"],manifest["overrides"],textureGraphImageResolver(*w));
        if(!manifest["files"].isArray()||manifest["files"].size()!=program.outputs.size())throw std::runtime_error("incomplete texture set manifest");
        const std::map<std::string,std::string> channels={{"color","texture"},{"normal","normalMap"},{"metallicRoughness","metallicRoughnessMap"},{"ao","occlusionMap"},{"emissive","emissiveMap"},{"mask","teamMask"}};
        Json material=Json::object();material.set("base",Json::string(base));
        std::set<std::string> seen;
        for(const auto& row:manifest["files"].items()){
            const auto output=row.getStr("output");
            const auto path="content/textures/"+set+"/"+output+".png";
            if(!program.outputs.count(output)||!seen.insert(output).second||row.getStr("path")!=path||fs::is_symlink(root/path)||!fs::is_regular_file(root/path))throw std::runtime_error("invalid or missing baked texture");
            if(auto it=channels.find(output);it!=channels.end())material.set(it->second,Json::string(path));
        }
        if(p.has("macroSurface")&&p["macroSurface"].type()!=Json::Type::Bool)
            throw std::invalid_argument("macroSurface must be boolean");
        if(p.getBool("macroSurface")){
            Json profile;std::string error;
            if(!render::macro::surfaceGraphProfile(program,profile,&error))throw std::runtime_error(error);
            if(!seen.contains("height")||!seen.contains("normal"))
                throw std::runtime_error("MACRO bake set is missing physical height/normal");
            for(const auto& row:manifest["files"].items()){
                const auto output=row.getStr("output");
                if((output=="normal"||output=="height")&&
                   (row["sRGB"].type()!=Json::Type::Bool||row.getBool("sRGB")))
                    throw std::runtime_error("MACRO height/normal bake manifest must declare linear data");
            }
            profile.set("heightTexture",Json::string("content/textures/"+set+"/height.png"));
            material.set("aiverseMacro",std::move(profile));
            material.set("normalScale",Json::number(1.0));
            // Do not change alpha, roughness, transmission, subsurface or
            // any optical setting beyond the existing chosen bake outputs.
        }
        if(material.size()<2)throw std::runtime_error("no material-compatible outputs");
        const auto lib=loadMaterialLibrary(*w);
        if(lib.has(name)||!lib[base].isObject())throw std::runtime_error("variant name exists or base material missing");
        // Reuse the native library writer, not a separate runtime material format.
        Json args=Json::object();args.set("name",Json::string(name));args.set("material",material);args.set("createOnly",Json::fromBool(true));
        auto r=w->call("material_set",args,"texture-graph");
        if(r.getBool("ok"))r.set("note",Json::string("Baked variant; configure texture importer metadata separately. Existing material library owner concurrency applies."));
        return r;
    });

}

} // namespace nemi::editor
