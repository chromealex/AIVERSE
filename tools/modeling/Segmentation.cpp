#include "Segmentation.h"
#include "engine/pack/Sha256.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>

namespace aiverse::modeling::imaging {
namespace {
using volume::Field;
using V=float3;
bool aligned(const Field& a,const Field& b) {
    const auto& p=a.layout.axes;
    const auto& q=b.layout.axes;
    return a.layout.size==b.layout.size && p.origin==q.origin && p.x==q.x && p.y==q.y && p.z==q.z;
}
template<class F> void each(const Field& f,F fn) {
    const auto s=f.layout.size;
    size_t i=0;
    for (uint32_t z=0;z<s.z;++z)
        for (uint32_t y=0;y<s.y;++y)
            for (uint32_t x=0;x<s.x;++x) fn(i++,x,y,z);
}
}

Masks::Masks(const volume::Layout& source,uint32_t layers) {
    source.validate();
    require(layers && layers<=16 && source.size.count()*layers<=(256u<<20),"Mask storage limit exceeded");
    volume::Layout l;
    l.size=source.size; l.axes=source.axes;
    for (uint32_t i=0;i<layers;++i) layers_.push_back({l,std::vector<uint8_t>(size_t(l.size.count()))});
}
void Masks::toggle(const Change& change) {
    auto& bytes=layers_[change.layer].bytes;
    for (auto i:change.toggles) bytes[i]^=1;
}
bool Masks::undo() {
    if (!cursor_) return false;
    toggle(history_[--cursor_]);return true;
}
bool Masks::redo() {
    if (cursor_==history_.size()) return false;
    toggle(history_[cursor_++]);return true;
}
void Masks::replace(size_t index,const std::vector<uint8_t>& bytes) {
    const auto& current=layer(index).bytes;
    require(bytes.size()==current.size(),"Mask length mismatch");
    Change change{index,{}};
    constexpr size_t maxChanges=16u<<20;
    for (size_t i=0;i<bytes.size();++i) if (current[i]!=bytes[i]) {
        require(change.toggles.size()<maxChanges,"Mask edit exceeds history budget");
        change.toggles.push_back(uint32_t(i));
    }
    if (change.toggles.empty()) return;
    while (history_.size()>cursor_) {
        retained_-=history_.back().toggles.size();
        history_.pop_back();
    }
    while (history_.size()>=128 || retained_+change.toggles.size()>maxChanges) {
        retained_-=history_.front().toggles.size();
        history_.erase(history_.begin());
    }
    history_.push_back(std::move(change));
    retained_+=history_.back().toggles.size();
    cursor_=history_.size();
    toggle(history_.back());
}
void Masks::paint(size_t index,const Brush& brush) {
    const auto& mask=layer(index);
    const auto forward=voxelToMm(mask.layout), inverse=checkedInverse(forward);
    require(brush.radiusMm>0 && brush.radiusMm<=100000 && std::isfinite(length(brush.centreMm)),"Invalid brush");
    V normal{};
    switch (brush.plane) {
    case BrushPlane::Axial:normal.z=1;break;
    case BrushPlane::Coronal:normal.y=1;break;
    case BrushPlane::Sagittal:normal.x=1;break;
    case BrushPlane::Sphere:break;
    default:throw std::invalid_argument("Unknown brush plane");
    }
    const auto d=inverse*float4{normal.x,normal.y,normal.z,0};
    const float half=brush.plane==BrushPlane::Sphere?0:.5f/length(V{d.x,d.y,d.z});
    auto bytes=mask.bytes;
    each(mask,[&](size_t i,uint32_t x,uint32_t y,uint32_t z){
        V delta=forward.transformPoint({float(x),float(y),float(z)})-brush.centreMm;
        float height=dot(delta,normal);
        if (brush.plane!=BrushPlane::Sphere && (height< -half || height>=half)) return;
        if (length(delta-normal*height)<=brush.radiusMm) bytes[i]=brush.erase?0:1;
    });
    replace(index,bytes);
}
void Masks::threshold(size_t index,const Field& source,double low,double high,uint32_t frame,uint32_t channel) {
    source.validate();
    require(aligned(layer(index),source) && std::isfinite(low) && std::isfinite(high) && low<=high,"Invalid threshold or geometry");
    auto bytes=layer(index).bytes;
    each(source,[&](size_t i,uint32_t x,uint32_t y,uint32_t z){
        const auto v=source.sample(x,y,z,channel,frame);
        bytes[i]=v>=low && v<=high;
    });
    replace(index,bytes);
}
Review Masks::review(size_t index,const Field& candidate) const {
    candidate.validate();
    const auto& current=layer(index);
    const auto& l=candidate.layout;
    require(aligned(current,candidate) && l.channels==1 && l.frames==1 && l.scalar==volume::Scalar::U8 &&
            l.scale==1 && l.offset==0,"Expected an aligned binary mask");
    Review result;
    pack::Sha256 hash;
    std::string header;
    Archive archive(&header);
    auto axes=l.axes;
    auto dimensions=l.size;
    uint32_t slot=uint32_t(index);
    archive(slot,dimensions.x,dimensions.y,dimensions.z,axes.origin,axes.x,axes.y,axes.z);
    hash.update(header.data(),header.size());
    hash.update(current.bytes.data(),current.bytes.size());
    hash.update(candidate.bytes.data(),candidate.bytes.size());
    const auto digest=hash.finish();
    result.digest=pack::toHex(digest.data(),digest.size());
    for (size_t i=0;i<current.bytes.size();++i) {
        require(candidate.bytes[i]<=1,"Non-binary suggestion");
        if (candidate.bytes[i]>current.bytes[i]) ++result.added;
        else if (candidate.bytes[i]<current.bytes[i]) ++result.removed;
    }
    return result;
}
void Masks::accept(size_t index,const Field& candidate,std::string_view digest) {
    require(review(index,candidate).digest==digest,"Suggestion changed since review");
    replace(index,candidate.bytes);
}

Mesh Masks::surface(size_t index) const {
    const auto& f=layer(index);
    const auto s=f.layout.size;
    const auto m=voxelToMm(f.layout);
    Mesh mesh;
    auto filled=[&](int x,int y,int z) {
        return x>=0&&y>=0&&z>=0&&x<int(s.x)&&y<int(s.y)&&z<int(s.z)&&f.bytes[(size_t(z)*s.y+y)*s.x+x];
    };
    // Emit only exposed cell faces. Half-index boundaries retain the exact
    // occupied volume, including edge voxels and reflected image axes.
    const V unit[]={{1,0,0},{0,1,0},{0,0,1}};
    each(f,[&](size_t i,int x,int y,int z){
        if (!f.bytes[i]) return;
        V centre{float(x),float(y),float(z)};
        for (int axis=0;axis<3;++axis) for (int sign:{-1,1}) {
            V n=unit[axis]*float(sign);
            if (filled(x+int(n.x),y+int(n.y),z+int(n.z))) continue;
            require(mesh.indices.size()<3000000,"Surface exceeds triangle budget");
            V u=unit[(axis+1)%3]*.5f,v=unit[(axis+2)%3]*.5f;
            V p=centre+n*.5f;
            auto world=[&](V q){return m.transformPoint(q)*.001f;};
            V a=world(p-u-v),b=world(p+u-v),c=world(p+u+v),d=world(p-u+v);
            if (dot(cross(b-a,d-a),world(p)-world(centre))<0) std::swap(b,d);
            const V normal=normalize(cross(b-a,d-a));
            uint32_t base=uint32_t(mesh.vertices.size());
            for (V q:{a,b,c,d}) {
                ModelVertex vertex{}; vertex.pos=q; vertex.nrm=normal;
                mesh.vertices.push_back(vertex);
            }
            for (uint32_t k:{0u,1u,2u,0u,2u,3u}) mesh.indices.push_back(base+k);
        }
    });
    return mesh;
}

std::string exportNifti(const Field& field) {
    field.validate();
    const auto& l=field.layout;
    require(l.channels==1 && l.frames==1 && std::max({l.size.x,l.size.y,l.size.z})<=32767,"Expected one scalar NIfTI frame");
    std::string out(352,'\0');
    auto put=[&](size_t offset,uint32_t value,size_t width=2) {
        for (size_t i=0;i<width;++i) out[offset+i]=char(value>>(8*i));
    };
    auto real=[&](size_t offset,float v) {
        require(std::isfinite(v),"NIfTI metadata overflow");
        put(offset,std::bit_cast<uint32_t>(v),4);
    };
    constexpr uint16_t types[]={2,256,512,4,768,8,16};
    put(0,348,4);put(40,3);put(42,l.size.x);put(44,l.size.y);put(46,l.size.z);
    for (unsigned i=48;i<=54;i+=2) put(i,1);
    put(70,types[unsigned(l.scalar)]);put(72,l.sampleBytes()*8);
    const auto m=voxelToMm(l);
    for (int c=0;c<4;++c) {
        if (c<3) real(80+4*c,length(V{m.at(0,c),m.at(1,c),m.at(2,c)}));
        for (int r=0;r<3;++r) real(280+16*r+4*c,(r==2?1:-1)*m.at(r,c));
    }
    require(float(l.scale)!=0,"NIfTI scale underflow");
    real(108,352);real(112,float(l.scale));real(116,float(l.offset));out[123]=2;
    put(254,1);out.replace(344,3,"n+1");
    out.append(reinterpret_cast<const char*>(field.bytes.data()),field.bytes.size());
    return out;
}
} // namespace aiverse::modeling::imaging
