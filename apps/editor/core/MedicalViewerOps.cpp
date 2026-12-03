#include "MedicalViewerOps.h"
#include "BrandingOps.h"
#include "engine/fx/SpectraParticleVolumeTexture.h"
#include "PrismaOps.h"
#include "engine/pack/Sha256.h"
#include "tools/modeling/MedicalImport.h"
#include "tools/modeling/Segmentation.h"
#include "tools/modeling/VolumeComparison.h"
#include "tools/modeling/VolumeRegistration.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <filesystem>
#include <fstream>

namespace aiverse::editor {
namespace {
using namespace modeling::imaging;
using modeling::require;
using volume::Field;
using V=render::float3;
namespace fs=std::filesystem;

Json real(double value) {return Json::number(value,8);}
Json point(V p) {
    auto a=Json::array();
    for (auto x:{p.x,p.y,p.z}) a.push(real(x));
    return a;
}
uint32_t integer(const Json& p,const char* key,uint32_t fallback,uint32_t maximum) {
    const auto n=p.has(key)?p[key].toDouble(-1):double(fallback);
    require(n>=0 && n<=maximum && n==std::floor(n),std::string("Invalid ")+key);
    return uint32_t(n);
}
V position(const Json& a,V fallback={}) {
    if (a.isNull()) return fallback;
    require(a.isArray()&&a.size()==3&&a[0].isNumber()&&a[1].isNumber()&&a[2].isNumber(),"Expected three coordinates");
    return modeling::vector3(a,{},"physical position");
}
Field phantom(bool followup) {
    Field f;
    f.layout.size={64,64,64};
    f.layout.axes={{-32_fx,-32_fx,-32_fx},{-31_fx,-32_fx,-32_fx},{-32_fx,-31_fx,-32_fx},{-32_fx,-32_fx,-31_fx}};
    f.bytes.resize(64*64*64);
    for (int k=0;k<64;++k) for (int j=0;j<64;++j) for (int i=0;i<64;++i) {
        const int x=i-32,y=j-32,z=k-32;
        auto sq=[](double t){return t*t;};
        double r=sq(x/24.)+sq(y/28.)+sq(z/25.);
        int value=r<1?88:0;
        if (r<.94) value=214;
        if (r<.83) {
            const double wave=std::sin(.44*x+.17*z)+std::cos(.56*y-.21*z)+std::sin(.12*x*y);
            value=100+int(8*wave);
            if (r>.53 && wave<-.65) value=56;
            if (std::abs(x)<1 && y<18) value=45;
            if (sq((std::abs(x)-5)/3.5)+sq((y+.18*x)/9.)+sq(z/6.)<1) value=22;
            if (sq(x-12)+sq(y+6)+sq(z-1)<=sq(followup?6:4)) value=166;
        }
        f.bytes[(k*64+j)*64+i]=uint8_t(value);
    }
    return f;
}

fs::path localPath(const std::string& directory,const std::string& name) {
    require(!directory.empty()&&!name.empty()&&name.size()<=160,"Expected a local image name");
    const fs::path relative(name);
    require(relative.is_relative()&&!relative.has_root_path()&&name.find('\0')==std::string::npos,"Expected a relative image name");
    auto root=fs::canonical(directory)/".medical";
    require(!fs::is_symlink(root)&&fs::is_directory(root),"Create a local .medical folder in the project");
    fs::path file=root;
    for (const auto& part:relative) {
        require(part!=".."&&part!="."&&!part.empty(),"Invalid local image path");
        file/=part;
        require(!fs::is_symlink(file),"Linked image paths are unsupported");
    }
    require(fs::is_regular_file(file),"Local image not found");
    return file;
}
struct Inputs {
    const std::string& directory;
    size_t left=256u<<20;
    std::string file(const std::string& name) {
        const auto path=localPath(directory,name);
        const auto n=fs::file_size(path);
        require(n>0 && n<=left,"Local inputs exceed 256 MiB");
        left-=n;
        std::string bytes(size_t(n),char{});
        std::ifstream in(path,std::ios::binary);
        require(bool(in.read(bytes.data(),std::streamsize(n))),"Cannot read local input");
        return bytes;
    }
    Field load(const Json& spec,bool followup) {
        if (spec.isNull()) return phantom(followup);
        require(spec.isObject()&&spec.getBool("reviewed"),"Confirm prior review of local pixels");
        const auto& files=spec["files"];
        require(files.isArray() && files.size() && files.size()<=8192,"Expected local input files");
        if (files.size()==1 && files[0].str().ends_with(".nii")) return importNifti(file(files[0].str()));
        if (files.size()==1 && files[0].str().ends_with(".rpak")) {
            auto path=localPath(directory,files[0].str());
            volume::Reader reader(pack::Pack::openFile(path.string()));
            const auto level=integer(spec,"level",0,reader.layout().levels()-1);
            auto f=reader.frame(integer(spec,"frame",0,reader.layout().frames-1),level,left);
            left-=f.bytes.size();
            return f;
        }
        std::vector<std::string> bytes;
        for (const auto& item:files.items()) {
            require(item.str().ends_with(".dcm"),"Expected .nii, .rpak or .dcm input");
            bytes.push_back(file(item.str()));
        }
        std::vector<std::string_view> views(bytes.begin(),bytes.end());
        auto groups=importDicom(views);
        return std::move(groups[integer(spec,"series",0,uint32_t(groups.size()-1))]);
    }
};

Registration registration(const Json& p) {
    std::vector<Correspondence> pairs;
    require(!p.has("pairs") || (p["pairs"].isArray() && p["pairs"].size()<=4096),"Expected paired landmarks");
    for (const auto& item:p["pairs"].items()) {
        require(item.isArray() && item.size()==2 && item[0].isArray() && item[1].isArray(),"Expected [moving,reference]");
        pairs.push_back({position(item[0]),position(item[1])});
    }
    auto fit=p.getStr("fit","manual");
    if (fit=="manual") return manual(position(p["shift"]),position(p["angles"]),position(p["pivot"]),pairs);
    require(fit=="rigid"||fit=="translation","Unknown fit mode");
    return fitLandmarks(pairs,fit=="translation");
}
Json frameJson(const Image& image) {
    auto j=Json::object();
    j.set("png",Json::string(base64Encode(encodePngRgba(int(image.side),int(image.side),image.rgba))));
    j.set("origin",point(image.originMm));j.set("right",point(image.rightMm));j.set("down",point(image.downMm));
    j.set("x",real(image.cursorPixel.x));j.set("y",real(image.cursorPixel.y));
    return j;
}
Layer maskLayer(const Field& field, V color) {
    Layer l;l.field=&field;l.nearest=true;
    l.transfer={{0,{0,0,0,0}},{1,{color.x,color.y,color.z,1}}};
    l.opacity=.56f;l.iso=.5;
    return l;
}
void applyEdit(Masks& masks,const Field& f,Inputs& inputs,const Json& edit) {
    auto index=integer(edit,"layer",0,2);
    auto type=edit.getStr("kind");
    if (type=="range") {
        require(edit["low"].isNumber()&&edit["high"].isNumber(),"Expected mask interval");
        masks.threshold(index,f,edit["low"].toDouble(),edit["high"].toDouble(),
            integer(edit,"frame",0,f.layout.frames-1),integer(edit,"channel",0,f.layout.channels-1));
    } else if (type=="brush") {
        require(edit["centre"].isArray(),"Missing brush position");
        masks.paint(index,{position(edit["centre"]),modeling::number(edit["radius"],2,"radius"),
                           BrushPlane(integer(edit,"plane",0,3)),edit.getBool("erase")});
    } else if (type=="accept") {
        require(edit["candidate"].isObject(),"Missing reviewed mask");
        masks.accept(index,inputs.load(edit["candidate"],false),edit.getStr("digest"));
    } else throw std::invalid_argument("Unknown mask edit");
}

Json viewer(const std::string& directory,const Json& p) {
    require(!directory.empty(),"Open a project first");
    for (const auto* key:{"source","followup","candidate"})
        require(!p.has(key)||p[key].isObject(),"Invalid local input description");
    require(p.dump(-1).size()<=512*1024,"Viewer request exceeds 512 KiB");
    Inputs inputs{directory};
    auto source=inputs.load(p["source"],false);
    pack::Sha256 content;
    auto identify=[&](const Field& f) {
        auto l=f.layout;
        std::string header;
        Archive a(&header);
        auto& m=l.axes;
        auto scale=std::bit_cast<uint64_t>(l.scale),offset=std::bit_cast<uint64_t>(l.offset);
        a(l.size.x,l.size.y,l.size.z,l.channels,l.frames,l.scalar,m.origin,m.x,m.y,m.z,scale,offset);
        content.update(header.data(),header.size());
        content.update(f.bytes.data(),f.bytes.size());
    };
    identify(source);
    auto size=source.layout.size;
    require(size.count()<=(16u<<20),"Choose a coarser volume level for interactive review");
    auto out=Json::object();
    uint32_t side=integer(p,"side",144,320);
    require(side>=32,"Image side below 32 pixels");
    const auto centre=voxelToMm(source.layout).transformPoint({(size.x-1)*.5f,(size.y-1)*.5f,(size.z-1)*.5f});
    const auto cursor=position(p["cursor"],centre);
    const auto level=integer(p,"layer",0,2);
    Layer base;base.field=&source;
    base.frame=integer(p,"frame",0,source.layout.frames-1);
    base.channel=integer(p,"channel",0,source.layout.channels-1);
    const double low=modeling::number(p["black"],0,"black"),high=modeling::number(p["white"],255,"white");
    require(low<high,"Window maximum must exceed minimum");
    base.iso=modeling::number(p["iso"],150,"iso");
    base.transfer={{low,{0,0,0,0}},{low+(high-low)*.08,{.07f,.09f,.11f,.25f}},{high,{1,1,1,1}}};
    if (p.has("transfer")) {
        require(p["transfer"].isArray(),"Expected transfer stops");
        base.transfer.clear();
        for (const auto& stop:p["transfer"].items()) {
            require(stop.isArray()&&stop.size()==5,"Expected [value,r,g,b,a]");
            for (auto& v:stop.items()) require(v.isNumber(),"Expected numeric transfer stop");
            base.transfer.push_back({stop[0].toDouble(),{float(stop[1].toDouble()),float(stop[2].toDouble()),
                float(stop[3].toDouble()),float(stop[4].toDouble())}});
        }
    }
    const auto value=sampleAt(base,cursor);
    if (value) out.set("value",real(*value));
    out.set("cursor",point(cursor));out.set("dimensions",point({float(size.x),float(size.y),float(size.z)}));
    out.set("frames",real(source.layout.frames));out.set("channels",real(source.layout.channels));
    Masks masks(source.layout,3);
    require(!p.has("edits")||(p["edits"].isArray()&&p["edits"].size()<=128&&
            p["edits"].size()*size.count()<=(128u<<20)),"Mask edit budget exceeded");
    for (const auto& edit:p["edits"].items()) applyEdit(masks,source,inputs,edit);
    auto counts=Json::array();
    for (int i=0;i<3;++i) {
        const auto& b=masks.layer(i).bytes;
        counts.push(real(double(std::count(b.begin(),b.end(),1))));
    }
    out.set("counts",counts);
    std::optional<Field> proposed;
    if (p.has("candidate")) {
        proposed=inputs.load(p["candidate"],false);
        identify(*proposed);
        const auto review=masks.review(level,*proposed);
        auto info=Json::object();
        info.set("digest",Json::string(review.digest));info.set("added",real(review.added));info.set("removed",real(review.removed));
        out.set("review",info);
    }
    const auto reg=registration(p);
    auto errors=Json::array(),matrix=Json::array();
    for (float x:reg.residualMm) errors.push(real(x));
    for (float x:reg.movingToReference.m) matrix.push(real(x));
    out.set("errors",errors);out.set("matrix",matrix);out.set("rms",real(reg.rmsMm));out.set("maximum",real(reg.maximumMm));
    auto display=p.getStr("display","baseline");
    require(display=="baseline"||display=="followup"||display=="fusion"||display=="difference","Unknown display");
    const auto artifact=p.getStr("export");
    std::optional<Field> other;
    std::optional<Comparison> changes;
    Layer next=base;
    if (display!="baseline"||p.has("followup")||p.getBool("compare")||artifact=="delta"||artifact=="coverage") {
        require(p.has("followup")||!p.has("source"),"Choose a second image before comparing local data");
        other=inputs.load(p["followup"],true);
        identify(*other);
        next.field=&*other;next.registration=reg.movingToReference;
        next.frame=integer(p,"nextFrame",0,other->layout.frames-1);
        next.channel=integer(p,"nextChannel",0,other->layout.channels-1);
        if (auto v=sampleAt(next,cursor)) out.set("nextValue",real(*v));
        if (display=="difference"||p.getBool("compare")||artifact=="delta"||artifact=="coverage") {
            changes=compareExams({p.getStr("date","2026-01-01"),base},{p.getStr("nextDate","2026-02-01"),next},
                modeling::number(p["low"],160,"low"),modeling::number(p["high"],180,"high"),
                modeling::number(p["tolerance"],0,"tolerance"));
            auto& c=*changes;
            out.set("csv",Json::string(c.csv));out.set("changed",real(c.changed));out.set("compared",real(c.compared));
            out.set("before",real(c.baselineMm3));out.set("after",real(c.followupMm3));
            out.set("peakAbsolute",real(c.peakAbsolute));
            if (c.peakMm) out.set("peak",point(*c.peakMm));
        }
    }
    const auto hash=content.finish();
    const auto fingerprint=pack::toHex(hash.data(),hash.size());
    require(!p.has("expected") || p.getStr("expected")==fingerprint,"Source content changed since save");
    out.set("fingerprint",Json::string(fingerprint));
    if (!artifact.empty()) {
        const Field* f=nullptr;
        if (artifact=="mask") f=&masks.layer(level);
        if (artifact=="delta") f=&changes->delta;
        if (artifact=="coverage") f=&changes->coverage;
        if (artifact=="source") f=&source;
        require(f && f->bytes.size()<=(8u<<20),"Unknown export or NIfTI exceeds 8 MiB");
        out.set("nii",Json::string(base64Encode(exportNifti(*f))));
    }
    std::vector<Layer> layers;
    if (proposed) layers.push_back(maskLayer(*proposed,{1,.72f,.12f}));
    if (p.getBool("showMasks",true)) {
        const V colors[]={{.16f,.96f,.8f},{.95f,.48f,.31f},{.6f,.58f,1}};
        for (int i=0;i<3;++i) if (counts[i].toDouble()>0) layers.push_back(maskLayer(masks.layer(i),colors[i]));
    }
    if (display=="difference") {
        Layer missing;missing.field=&changes->coverage;missing.nearest=true;
        missing.transfer={{0,{.95f,.72f,.2f,.65f}},{1,{0,0,0,0}}};
        layers.push_back(missing);
        Layer delta;delta.field=&changes->delta;delta.nearest=true;
        double extent=std::max(changes->peakAbsolute,1.);
        delta.transfer={{-extent,{.12f,.55f,1,1}},{0,{0,0,0,0}},{extent,{1,.36f,.1f,1}}};
        delta.iso=extent*.3;
        layers.push_back(delta);
        base.opacity=.35f;
    }
    if (display=="fusion") {
        next.opacity=modeling::number(p["opacity"],.5f,"opacity");
        for (auto& s:next.transfer) {s.rgba.x*=.25f;s.rgba.z*=.8f;}
        layers.push_back(next);
    }
    layers.push_back(display=="followup"?next:base);
    auto images=Json::array();
    View view;view.side=side;view.cursorMm=cursor;
    view.steps=integer(p,"steps",80,256);
    view.direction=position(p["direction"],{.5f,.7f,.4f});
    const auto mode=p.getStr("mode","composite");
    require(mode=="composite"||mode=="maximum"||mode=="iso","Unknown projection mode");
    for (auto plane:{Mode::Axial,Mode::Coronal,Mode::Sagittal}) {
        view.mode=plane;
        images.push(frameJson(project(view,layers)));
    }
    view.mode=mode=="maximum"?Mode::Maximum:mode=="iso"?Mode::Iso:Mode::Composite;
    if (!p.has("transfer")&&view.mode==Mode::Composite) {
        auto& main=layers.back();
        main.transfer={{low,{0,0,0,0}},{low+.32*(high-low),{.22f,.34f,.37f,.012f}},
            {low+.68*(high-low),{.82f,.72f,.58f,.10f}},{high,{1,.98f,.88f,.3f}}};
    }
    modeling::Mesh mesh;
    std::vector<Surface> surfaces;
    if (p.getBool("surface")) {
        mesh=masks.surface(level);
        surfaces.push_back({&mesh});
        out.set("triangles",real(mesh.indices.size()/3));
    }
    const auto projection=project(view,layers,surfaces);
    images.push(frameJson(projection));
    // Opt-in local Studio canvas. Only lossless, single-channel SpectraFX R8 frames.
    // Never substitute quantized display samples for measured data.
    const auto& primary=layers.front();
    const auto& f=*primary.field;
    const auto n=f.layout.size;
    if (p.getBool("texture") && layers.size()==1 && surfaces.empty() && view.mode!=Mode::Iso &&
        n.x==n.y && n.y==n.z && n.x>=4 && n.x<=64 && f.layout.scalar==volume::Scalar::U8 &&
        f.layout.scale==1 && f.layout.offset==0 && f.layout.channels==1 && primary.transfer.size()<=16) {
        spectra::ParticleVolumeTexture texture;
        texture.dimension=n.x;texture.frames=1;
        const auto begin=f.bytes.begin()+primary.frame*n.count();
        texture.density.assign(begin,begin+n.count());
        require(texture.valid(),"Invalid Spectra density frame");
        auto gpu=Json::object(),inv=Json::array(),stops=Json::array();
        const auto matrix=checkedInverse(primary.registration*voxelToMm(f.layout));
        for (auto x:matrix.m) inv.push(real(x));
        for (const auto& s:primary.transfer) {
            auto row=Json::array();row.push(real(s.value));
            for (float x:{s.rgba.x,s.rgba.y,s.rgba.z,s.rgba.w}) row.push(real(x));
            stops.push(row);
        }
        gpu.set("dimension",real(n.x));gpu.set("inverse",inv);gpu.set("stops",stops);
        gpu.set("start",real(projection.depthStart));gpu.set("step",real(projection.depthStep));
        gpu.set("steps",real(view.steps));gpu.set("ray",point(projection.ray));
        gpu.set("density",Json::string(base64Encode(std::string(texture.density.begin(),texture.density.end()))));
        out.set("texture",gpu);
    }
    out.set("views",images);
    return out;
}
} // namespace
Workspace::Op medicalViewerOp(const std::string& directory) {
    return {"medical_viewer_preview",
        "Calibrated four-view projection. Empty request opens a synthetic phantom. "
        "Local source and followup use {files:[names in .medical],reviewed:true}. "
        "Render at cursor in mm. Ordered edits support range, brush, reviewed accept. "
        "Returns PNG views, residuals, comparison CSV and optional base64 NIfTI. See docs/medical-viewer.md.",
        Json::parse(R"({"type":"object","properties":{
          "texture":{"type":"boolean"},"expected":{"type":"string"},"source":{"type":"object"},"followup":{"type":"object"},"candidate":{"type":"object"},
          "cursor":{"type":"array"},"side":{"type":"integer"},"steps":{"type":"integer"},
          "frame":{"type":"integer"},"nextFrame":{"type":"integer"},"channel":{"type":"integer"},"nextChannel":{"type":"integer"},
          "layer":{"type":"integer"},"edits":{"type":"array"},"surface":{"type":"boolean"},"showMasks":{"type":"boolean"},
          "shift":{"type":"array"},"angles":{"type":"array"},"pivot":{"type":"array"},"pairs":{"type":"array"},"fit":{"type":"string"},
          "display":{"type":"string"},"mode":{"type":"string"},"direction":{"type":"array"},"opacity":{"type":"number"},
          "black":{"type":"number"},"white":{"type":"number"},"iso":{"type":"number"},"transfer":{"type":"array"},
          "compare":{"type":"boolean"},"low":{"type":"number"},"high":{"type":"number"},"tolerance":{"type":"number"},
          "date":{"type":"string"},"nextDate":{"type":"string"},"export":{"type":"string"}}})"),
        [&directory](const Json& p){return viewer(directory,p);}};
}
} // namespace aiverse::editor
