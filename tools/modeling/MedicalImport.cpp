#include "MedicalImport.h"
#include "Modeling.h"
#include <algorithm>
#include <bit>
#include <locale>
#include <sstream>
#include <cmath>
#include <set>

namespace aiverse::modeling::imaging {
namespace {
using namespace volume;
using V=float3;
using Bytes=std::string_view;
constexpr size_t limit=512u<<20;

struct Input {
    Bytes bytes;
    bool big=false;
    Bytes take(size_t pos,size_t length) const {
        require(pos<=bytes.size() && length<=bytes.size()-pos,"Truncated local image");
        return bytes.substr(pos,length);
    }
    uint32_t get(size_t pos,size_t width) const {
        auto s=take(pos,width);
        uint32_t n=0;
        for (size_t i=0;i<width;++i) n|=uint32_t(uint8_t(s[big?width-i-1:i]))<<(8*i);
        return n;
    }
    uint32_t u16(size_t pos) const { return get(pos,2); }
    uint32_t u32(size_t pos) const { return get(pos,4); }
    float real(size_t pos) const {
        const float v=std::bit_cast<float>(u32(pos));
        require(std::isfinite(v),"Non-finite NIfTI metadata");
        return v;
    }
};

Vec3 fixedPoint(V v) {
    auto fixed=[](float n){
        require(std::isfinite(n)&&std::abs(n)<=1048576,"Image coordinate out of range");
        return Fixed::fromRaw(std::llround(double(n)*Fixed::kOne));
    };
    return {fixed(v.x),fixed(v.y),fixed(v.z)};
}
void calibrate(Layout& layout,V origin,V x,V y,V z) {
    const auto o=fixedPoint(origin);
    layout.axes={o,o+fixedPoint(x),o+fixedPoint(y),o+fixedPoint(z)};
    layout.validate();
}

Bytes trim(Bytes s) {
    while (!s.empty() && (s.back()==' ' || s.back()=='\0')) s.remove_suffix(1);
    while (!s.empty() && s.front()==' ') s.remove_prefix(1);
    return s;
}
double decimal(Bytes s) {
    s=trim(s);
    require(!s.empty() && s.size()<=16,"Invalid DICOM decimal length");
    double value=0;
    std::istringstream parsed{std::string(s)};
    parsed.imbue(std::locale::classic());
    parsed>>std::noskipws>>value;
    require(!parsed.fail() && parsed.eof() && std::isfinite(value),
            "Invalid DICOM number");
    return value;
}
template<size_t N> std::array<float,N> components(Bytes s) {
    std::array<float,N> v{};
    for (size_t i=0;i<N;++i) {
        auto end=s.find('\\');
        require((end==Bytes::npos)==(i+1==N),"DICOM vector length mismatch");
        v[i]=float(decimal(s.substr(0,end)));
        require(std::isfinite(v[i])&&std::abs(v[i])<=1048576,"Invalid DICOM coordinate");
        if (end!=Bytes::npos) s.remove_prefix(end+1);
    }
    return v;
}
struct Slice {
    Bytes study,series,instance,reference,pixels;
    V origin,x,y;
    float spacing=0;
    uint32_t bits=0;
    Layout layout;
};
Slice readSlice(Bytes file) {
    Input in{file};
    require(in.take(128,4)=="DICM","Expected DICOM Part 10 file");
    std::map<uint32_t,Bytes> tags;
    bool explicitVr=true,syntax=false,body=false;
    size_t pos=132;
    while (pos<file.size()) {
        uint32_t group=in.u16(pos), tag=(group<<16)|in.u16(pos+2);
        pos+=4;
        if (group!=2) {
            require(syntax,"Missing DICOM transfer syntax");
            body=true;
        } else require(!body,"Unexpected file meta element");
        uint32_t count;
        if (group==2 || explicitVr) {
            auto vr=in.take(pos,2); pos+=2;
            constexpr Bytes shortVR=" AE AS AT CS DA DS DT FL FD IS LO LT PN SH SL SS ST TM UI UL US ";
            constexpr Bytes longVR=" OB OD OF OL OV OW SQ SV UC UN UR UT UV ";
            auto key=" "+std::string(vr)+" ";
            if (longVR.find(key)!=Bytes::npos) {
                require(in.u16(pos)==0,"Malformed explicit DICOM element");
                count=in.u32(pos+2); pos+=6;
            } else {
                require(shortVR.find(key)!=Bytes::npos,"Unsupported DICOM value representation");
                count=in.u16(pos); pos+=2;
            }
        } else { count=in.u32(pos); pos+=4; }
        require(count!=UINT32_MAX && !(count&1),"Unsupported undefined length or odd DICOM element");
        auto value=in.take(pos,count); pos+=count;
        if (tag==0x00020010) {
            auto uid=trim(value);
            require(uid=="1.2.840.10008.1.2" || uid=="1.2.840.10008.1.2.1",
                    "Only uncompressed little-endian DICOM is supported");
            explicitVr=uid=="1.2.840.10008.1.2.1";
            syntax=true;
        }
        require(tags.size()<65536 && tags.emplace(tag,value).second,"Duplicate or excessive DICOM elements");
    }
    auto raw=[&](uint32_t tag) {
        auto it=tags.find(tag);
        require(it!=tags.end()&&!it->second.empty(),"Required DICOM image attribute missing");
        return it->second;
    };
    auto us=[&](uint32_t tag) {
        auto value=raw(tag);
        require(value.size()==2,"Invalid DICOM integer");
        return Input{value}.u16(0);
    };
    auto uid=[&](uint32_t tag) {
        auto value=trim(raw(tag));
        require(!value.empty() && value.size()<=64 && value.find_first_not_of("0123456789.")==Bytes::npos,
                "Invalid DICOM UID");
        return value;
    };
    require(trim(raw(0x00280301))=="NO","DICOM needs explicit Burned In Annotation NO and prior pixel review");
    require(!tags.contains(0x00282110)||trim(raw(0x00282110))=="00","Lossy DICOM is unsupported");
    require(!tags.contains(0x00102210)||trim(raw(0x00102210))=="BIPED","Unsupported DICOM anatomical orientation");
    require(!tags.contains(0x00280008)||trim(raw(0x00280008))=="1","Enhanced or multiframe DICOM is unsupported");
    require(us(0x00280002)==1&&trim(raw(0x00280004))=="MONOCHROME2","Expected a monochrome DICOM image");
    Slice s;
    s.study=uid(0x0020000d);s.series=uid(0x0020000e);s.instance=uid(0x00080018);
    if (tags.contains(0x00200052)) s.reference=uid(0x00200052);
    auto& l=s.layout;
    l.size={us(0x00280011),us(0x00280010),1};
    auto allocated=us(0x00280100),rep=us(0x00280103);
    s.bits=us(0x00280101);
    require((allocated==8||allocated==16||allocated==32)&&rep<=1&&s.bits>0&&s.bits<=allocated&&
            us(0x00280102)==s.bits-1,"Unsupported DICOM pixel packing");
    l.scalar=allocated==8?(rep?Scalar::I8:Scalar::U8):allocated==16?(rep?Scalar::I16:Scalar::U16):
        (rep?Scalar::I32:Scalar::U32);
    const auto orientation=components<6>(raw(0x00200037));
    const auto position=components<3>(raw(0x00200032));
    const auto spacing=components<2>(raw(0x00280030));
    s.origin={position[0],position[1],position[2]};
    V row{orientation[0],orientation[1],orientation[2]},col{orientation[3],orientation[4],orientation[5]};
    require(std::abs(dot(row,col))<1e-4f && std::abs(length(row)-1)<1e-4f && std::abs(length(col)-1)<1e-4f &&
            spacing[0]>0&&spacing[1]>0,"Invalid DICOM orientation or spacing");
    s.x=row*spacing[1]; s.y=col*spacing[0];
    if (tags.contains(0x00180088)) {
        s.spacing=float(decimal(raw(0x00180088)));
        require(s.spacing>0 && std::isfinite(s.spacing),"Invalid DICOM slice spacing");
    }
    require(tags.contains(0x00281053)==tags.contains(0x00281052),"Incomplete DICOM rescale pair");
    require(!tags.contains(0x00283000),"DICOM modality LUT is unsupported");
    if (tags.contains(0x00281053)) l.scale=decimal(raw(0x00281053));
    if (tags.contains(0x00281052)) l.offset=decimal(raw(0x00281052));
    l.validate();
    s.pixels=raw(0x7fe00010);
    require(s.pixels.size()==l.frameBytes()+(l.frameBytes()&1),"DICOM pixel count mismatch");
    return s;
}

Field assemble(std::vector<Slice>& slices) {
    const Slice ref=slices.front();
    V normal=normalize(cross(normalize(ref.x),normalize(ref.y)));
    auto depth=[&](const Slice& s){return dot(normal,s.origin);};
    for (const auto& s:slices) {
        require(s.reference==ref.reference && s.layout.size==ref.layout.size && s.layout.scalar==ref.layout.scalar &&
                s.bits==ref.bits && s.layout.scale==ref.layout.scale && s.layout.offset==ref.layout.offset &&
                length(s.x-ref.x)<1e-5f&&length(s.y-ref.y)<1e-5f,"Inconsistent DICOM geometry or scaling");
    }
    std::sort(slices.begin(),slices.end(),[&](auto& a,auto& b){return depth(a)<depth(b);});
    float step=ref.spacing;
    if (slices.size()>1) step=(depth(slices.back())-depth(slices.front()))/float(slices.size()-1);
    require(std::isfinite(step)&&step>0,"Missing spacing or duplicate DICOM positions");
    Field out{ref.layout,{}};
    out.layout.size.z=uint32_t(slices.size());
    const V origin=slices.front().origin;
    calibrate(out.layout,origin,ref.x,ref.y,normal*step);
    const auto width=out.layout.sampleBytes();
    const bool sign=out.layout.scalar==Scalar::I8||out.layout.scalar==Scalar::I16||out.layout.scalar==Scalar::I32;
    const auto mask=uint32_t((uint64_t(1)<<ref.bits)-1);
    out.bytes.reserve(size_t(out.layout.frameBytes()));
    for (size_t i=0;i<slices.size();++i) {
        const auto& s=slices[i];
        const float tolerance=std::min(.01f,step*.01f);
        require(length(s.origin-(origin+normal*(float(i)*step)))<=tolerance &&
                (!s.spacing||std::abs(s.spacing-step)<=tolerance),"Irregular, incomplete or tilted DICOM stack");
        Input in{s.pixels};
        for (size_t j=0;j<s.layout.frameBytes();j+=width) {
            uint32_t value=in.get(j,width)&mask;
            if (sign && (value&(1u<<(ref.bits-1)))) value|=~mask;
            for (unsigned b=0;b<width;++b) out.bytes.push_back(uint8_t(value>>(8*b)));
        }
    }
    out.validate();
    return out;
}
} // namespace

std::vector<volume::Field> importDicom(std::span<const std::string_view> files) {
    require(!files.empty()&&files.size()<=8192,"Expected 1–8192 DICOM images");
    std::map<std::pair<Bytes,Bytes>,std::vector<Slice>> groups;
    std::set<Bytes> instances;
    size_t budget=limit;
    for (auto file:files) {
        require(file.size()<=budget,"DICOM import exceeds 512 MiB");
        budget-=file.size();
        auto s=readSlice(file);
        require(instances.insert(s.instance).second,"Duplicate DICOM instance");
        groups[{s.study,s.series}].push_back(s);
    }
    std::vector<volume::Field> result;
    for (auto& [id,slices]:groups) result.push_back(assemble(slices));
    return result;
}

volume::Field importNifti(std::string_view file) {
    require(file.size()>=352 && file.size()<=limit,"Expected an uncompressed NIfTI-1 .nii up to 512 MiB");
    Input in{file};
    if (in.u32(0)!=348) in.big=true;
    require(in.u32(0)==348 && in.take(344,4)==Bytes("n+1\0",4),"Unsupported NIfTI version or container");
    Field out;
    auto& l=out.layout;
    const auto dim=in.u16(40);
    require(dim==3||dim==4,"Only 3D or 4D scalar NIfTI is supported");
    l.size={in.u16(42),in.u16(44),in.u16(46)};
    l.frames=dim==4?in.u16(48):1;
    require(l.frames<=32767&&std::max({l.size.x,l.size.y,l.size.z})<=32767,"Invalid NIfTI dimensions");
    switch (in.u16(70)) {
    case 2:l.scalar=Scalar::U8;break;
    case 256:l.scalar=Scalar::I8;break;
    case 4:l.scalar=Scalar::I16;break;
    case 512:l.scalar=Scalar::U16;break;
    case 8:l.scalar=Scalar::I32;break;
    case 768:l.scalar=Scalar::U32;break;
    case 16:l.scalar=Scalar::F32;break;
    default:throw std::runtime_error("Unsupported NIfTI datatype");
    }
    const unsigned width=l.sampleBytes();
    require(in.u16(72)==8*width,"NIfTI bit depth mismatch");
    const auto units=uint8_t(file[123])&7;
    require(units>=1&&units<=3,"Unknown NIfTI distance unit");
    const float mm=units==1?1000:units==2?1:.001f;
    if (float slope=in.real(112);slope!=0) {l.scale=slope;l.offset=in.real(116);}
    mat4 m;
    if (in.u16(254)) {
        require(in.u16(254)<=5,"Unsupported NIfTI sform");
        for (int r=0;r<3;++r) for (int c=0;c<4;++c) m.at(r,c)=in.real(280+r*16+c*4);
    } else {
        require(in.u16(252)>0&&in.u16(252)<=5,"NIfTI needs a valid sform or qform");
        const float b=in.real(256),c=in.real(260),d=in.real(264);
        float a2=1-b*b-c*c-d*d;
        require(a2>=-1e-5f,"Invalid NIfTI quaternion");
        const float q=in.real(76);
        require(q==1||q==-1||q==0,"Invalid NIfTI handedness");
        V spacing{in.real(80),in.real(84),in.real(88)};
        require(std::min({spacing.x,spacing.y,spacing.z})>0,"Invalid NIfTI voxel spacing");
        if (q<0) spacing.z=-spacing.z;
        m=mat4::translate({in.real(268),in.real(272),in.real(276)})*
            mat4::rotate(qnormalize({b,c,d,std::sqrt(std::max(0.f,a2))}))*mat4::scale(spacing);
    }
    auto column=[&](int col){return V{-mm*m.at(0,col),-mm*m.at(1,col),mm*m.at(2,col)};};
    calibrate(l,column(3),column(0),column(1),column(2));
    const auto offset=in.real(108);
    require(offset>=352 && offset<=float(file.size()) && std::floor(offset)==offset &&
            size_t(offset)<=file.size() && file.size()-size_t(offset)==l.frameBytes()*l.frames,"NIfTI payload size mismatch");
    auto payload=in.take(size_t(offset),size_t(l.frameBytes()*l.frames));
    out.bytes.assign(payload.begin(),payload.end());
    if (in.big) for (size_t i=0;i<out.bytes.size();i+=width)
        std::reverse(out.bytes.begin()+i,out.bytes.begin()+i+width);
    if (l.scalar==Scalar::F32)
        for (size_t i=0;i<out.bytes.size();i+=width) (void)l.decode(std::span(out.bytes).subspan(i),0);
    out.validate();
    return out;
}
} // namespace aiverse::modeling::imaging
