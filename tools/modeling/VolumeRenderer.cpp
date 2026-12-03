#include "VolumeRenderer.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace aiverse::modeling::imaging {
namespace {
using V=float3;
bool finite(V p) { return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z); }
bool color(V p) { return finite(p)&&std::min({p.x,p.y,p.z})>=0&&std::max({p.x,p.y,p.z})<=1; }
V rgb(float4 c) { return {c.x,c.y,c.z}; }
V vector(Vec3 p) { return {float(p.x.toDouble()),float(p.y.toDouble()),float(p.z.toDouble())}; }
V bounds(volume::Size size) { return {float(size.x),float(size.y),float(size.z)}; }
float4 transfer(const Layer& layer,double value) {
    const auto& stops=layer.transfer;
    const auto b=std::lower_bound(stops.begin(),stops.end(),value,[](const Stop& s,double v){return s.value<v;});
    if (b==stops.begin()) return b->rgba;
    if (b==stops.end()) return stops.back().rgba;
    const auto& a=*(b-1);
    const float t=float((value-a.value)/(b->value-a.value));
    const V c=lerp(rgb(a.rgba),rgb(b->rgba),t);
    return {c.x,c.y,c.z,std::lerp(a.rgba.w,b->rgba.w,t)};
}

struct Sampler {
    const Layer& layer;
    mat4 forward, inverse;
    V size;
    explicit Sampler(const Layer& l):layer(l) {
        require(l.field && l.frame<l.field->layout.frames && l.channel<l.field->layout.channels,"Invalid volume layer");
        l.field->validate();
        require(l.transfer.size()>=2 && l.transfer.size()<=256 && l.opacity>=0 && l.opacity<=1 &&
                std::isfinite(l.iso),"Invalid transfer function");
        double last=-std::numeric_limits<double>::infinity();
        for (const auto& stop:l.transfer) {
            require(std::isfinite(stop.value)&&stop.value>last&&color(rgb(stop.rgba))&&
                    stop.rgba.w>=0&&stop.rgba.w<=1,"Expected increasing transfer stops and unit RGBA");
            last=stop.value;
        }
        size=bounds(l.field->layout.size);
        forward=l.registration*voxelToMm(l.field->layout);
        inverse=checkedInverse(forward);
    }
    std::optional<double> at(V p) const {
        p=inverse.transformPoint(p);
        if (!finite(p)||p.x<-.5f||p.y<-.5f||p.z<-.5f||p.x>=size.x-.5f||p.y>=size.y-.5f||p.z>=size.z-.5f)
            return {};
        auto get=[&](uint32_t x,uint32_t y,uint32_t z) {
            return layer.field->sample(x,y,z,layer.channel,layer.frame);
        };
        if (layer.nearest) return get(uint32_t(p.x+.5f),uint32_t(p.y+.5f),uint32_t(p.z+.5f));
        struct Pair {uint32_t a,b; double weight;};
        auto pair=[](float v,float n) {
            v=std::clamp(v,0.f,n-1);
            return Pair{uint32_t(v),std::min(uint32_t(v)+1,uint32_t(n)-1),double(v-std::floor(v))};
        };
        const auto x=pair(p.x,size.x),y=pair(p.y,size.y),z=pair(p.z,size.z);
        auto line=[&](uint32_t j,uint32_t k){return std::lerp(get(x.a,j,k),get(x.b,j,k),x.weight);};
        auto plane=[&](uint32_t k){return std::lerp(line(y.a,k),line(y.b,k),y.weight);};
        return std::lerp(plane(z.a),plane(z.b),z.weight);
    }
};

struct Hit { float depth=std::numeric_limits<float>::infinity(); V color; };
void rasterize(const Surface& surface,const Image& image,std::vector<Hit>& pixels,uint64_t& budget) {
    require(surface.mesh && color(surface.color),"Invalid mesh overlay");
    const auto& mesh=*surface.mesh;
    require(mesh.indices.size()%3==0 && mesh.indices.size()<=3000000,"Invalid mesh index count");
    auto vertex=[&](uint32_t i) {
        require(i<mesh.vertices.size(),"Mesh index out of range");
        const V d=mesh.vertices[i].pos*1000-image.originMm;
        V screen{dot(d,image.rightMm)/dot(image.rightMm,image.rightMm),
                 dot(d,image.downMm)/dot(image.downMm,image.downMm),dot(d,image.ray)};
        require(finite(screen)&&length(screen)<1e8f,"Invalid projected vertex");
        return screen;
    };
    auto edge=[](V a,V b,V p){return (b.x-a.x)*(p.y-a.y)-(b.y-a.y)*(p.x-a.x);};
    const int last=int(image.side)-1;
    for (size_t i=0;i<mesh.indices.size();i+=3) {
        V a=vertex(mesh.indices[i]),b=vertex(mesh.indices[i+1]),c=vertex(mesh.indices[i+2]);
        float area=edge(a,b,c);
        if (std::abs(area)<1e-7f) continue;
        int xmax=std::min(last,int(std::ceil(std::max({a.x,b.x,c.x}))));
        int ymax=std::min(last,int(std::ceil(std::max({a.y,b.y,c.y}))));
        const int ymin=std::max(0,int(std::floor(std::min({a.y,b.y,c.y}))));
        const int xmin=std::max(0,int(std::floor(std::min({a.x,b.x,c.x}))));
        if (ymin>ymax || xmin>xmax) continue;
        const uint64_t work=uint64_t(ymax-ymin+1)*(xmax-xmin+1);
        require(work<=budget,"Mesh overlay exceeds projection budget");
        budget-=work;
        for (int y=ymin;y<=ymax;++y)
            for (int x=xmin;x<=xmax;++x) {
                V p{float(x),float(y),0};
                float u=edge(b,c,p)/area,v=edge(c,a,p)/area,w=1-u-v;
                if (std::min({u,v,w})<0) continue;
                auto& pixel=pixels[y*image.side+x];
                float depth=u*a.z+v*b.z+w*c.z;
                if (depth<pixel.depth) pixel={depth,surface.color};
            }
    }
}
} // namespace

mat4 voxelToMm(const volume::Layout& layout) {
    const auto p=layout.coordinates().landmarks();
    mat4 m;
    int col=0;
    for (V v:{vector(p.x-p.origin),vector(p.y-p.origin),vector(p.z-p.origin),vector(p.origin)}) {
        m.at(0,col)=v.x; m.at(1,col)=v.y; m.at(2,col)=v.z; ++col;
    }
    return m;
}
mat4 checkedInverse(const mat4& m) {
    for (float x:m.m) require(std::isfinite(x),"Non-finite volume transform");
    require(m.at(3,0)==0&&m.at(3,1)==0&&m.at(3,2)==0&&m.at(3,3)==1,"Expected affine volume transform");
    V a{m.m[0],m.m[1],m.m[2]},b{m.m[4],m.m[5],m.m[6]},c{m.m[8],m.m[9],m.m[10]};
    require(std::abs(dot(a,cross(b,c)))>1e-12f,"Singular volume transform");
    const auto inverse=m.inverse();
    for (float x:inverse.m) require(std::isfinite(x),"Invalid inverse volume transform");
    return inverse;
}
std::optional<double> sampleAt(const Layer& layer,V mm) { return Sampler(layer).at(mm); }

void withSampler(const Layer& layer,const std::function<void(const SampleFunction&)>& visit) {
    const Sampler sampler(layer);
    visit([&](float3 mm){return sampler.at(mm);});
}

Image project(const View& view,std::span<const Layer> layers,std::span<const Surface> surfaces) {
    require(!layers.empty()&&layers.size()<=8&&surfaces.size()<=8&&view.side>=2&&view.side<=1024&&
            view.steps>=2&&view.steps<=1024&&finite(view.cursorMm),"Invalid volume view");
    V right,down;
    bool slice=true;
    switch (view.mode) {
    case Mode::Axial: right={1,0,0}; down={0,1,0}; break;
    case Mode::Coronal: right={1,0,0}; down={0,0,-1}; break;
    case Mode::Sagittal: right={0,1,0}; down={0,0,-1}; break;
    case Mode::Composite: case Mode::Maximum: case Mode::Iso: {
        slice=false;
        require(finite(view.direction)&&length(view.direction)>1e-6f&&length(view.direction)<1e8f,"Invalid camera direction");
        V d=normalize(view.direction);
        right=normalize(cross(d,std::abs(d.z)>.99f?V{0,1,0}:V{0,0,1}));
        down=cross(d,right);
        break;
    }
    default: throw std::invalid_argument("Unknown projection mode");
    }
    require(!slice||surfaces.empty(),"Mesh compositing requires a 3D view");
    const unsigned steps=slice?1:view.steps;
    require(uint64_t(view.side)*view.side*steps*layers.size()<=128000000,"Volume projection exceeds sample budget");
    const V ray=normalize(cross(right,down));
    std::vector<Sampler> samplers;
    V lo{1e30f,1e30f,1e30f},hi=-lo;
    for (const auto& l:layers) {
        auto& s=samplers.emplace_back(l);
        for (unsigned i=0;i<8;++i) {
            V p=s.forward.transformPoint({(i&1?s.size.x:0)-.5f,(i&2?s.size.y:0)-.5f,(i&4?s.size.z:0)-.5f});
            V d=p-view.cursorMm;
            V q{dot(right,d),dot(down,d),dot(ray,d)};
            require(finite(q)&&length(q)<1e8f,"Volume outside projection range");
            lo={std::min(lo.x,q.x),std::min(lo.y,q.y),std::min(lo.z,q.z)};
            hi={std::max(hi.x,q.x),std::max(hi.y,q.y),std::max(hi.z,q.z)};
        }
    }
    const float span=std::max(hi.x-lo.x,hi.y-lo.y), pixel=span/view.side;
    require(pixel>0&&hi.z>lo.z,"Empty volume bounds");
    const float left=(lo.x+hi.x-span+pixel)*.5f,top=(lo.y+hi.y-span+pixel)*.5f;
    Image image;
    image.side=view.side; image.ray=ray;
    image.rightMm=right*pixel; image.downMm=down*pixel;
    image.originMm=view.cursorMm+right*left+down*top;
    image.cursorPixel={-left/pixel,-top/pixel};
    std::vector<Hit> hits(view.side*view.side);
    uint64_t meshBudget=64000000;
    for (const auto& surface:surfaces) rasterize(surface,image,hits,meshBudget);
    image.rgba.reserve(4*hits.size());
    const float step=(hi.z-lo.z)/steps;
    image.depthStart=lo.z+step*.5f;image.depthStep=step;
    for (uint32_t y=0;y<view.side;++y) for (uint32_t x=0;x<view.side;++x) {
        const V start=image.point(float(x),float(y));
        const auto& hit=hits[y*view.side+x];
        V result{};
        float remaining=1;
        std::array<bool,8> inside{};
        std::array<double,8> maxima;
        maxima.fill(-std::numeric_limits<double>::infinity());
        auto blend=[&](float4 c,float opacity) {
            const float a=opacity*c.w;
            result+=rgb(c)*(a*remaining);
            remaining*=1-a;
        };
        for (unsigned i=0;i<steps && remaining>.001f;++i) {
            const float depth=slice?0:lo.z+(i+.5f)*step;
            if (depth>=hit.depth) break;
            const V p=start+ray*depth;
            for (size_t j=0;j<samplers.size();++j) {
                const auto& s=samplers[j];
                const auto value=s.at(p);
                if (!value) continue;
                if (view.mode==Mode::Maximum) { maxima[j]=std::max(maxima[j],*value); continue; }
                auto c=transfer(s.layer,*value);
                if (view.mode==Mode::Iso) {
                    const bool entering=!inside[j] && *value>=s.layer.iso;
                    inside[j]=*value>=s.layer.iso;
                    if (!entering || !s.layer.opacity) continue;
                    auto sample=[&](V delta){return s.at(p+delta).value_or(*value);};
                    auto diff=[&](V v){return float(sample(-v)-sample(v));};
                    V normal=normalize({diff({pixel,0,0}),diff({0,pixel,0}),diff({0,0,pixel})});
                    float shade=.25f+.75f*std::abs(dot(ray,normal));
                    blend({c.x*shade,c.y*shade,c.z*shade,1},s.layer.opacity);
                    continue;
                }
                if (!slice) c.w=1-std::pow(1-c.w,step);
                blend(c,s.layer.opacity);
            }
        }
        if (view.mode==Mode::Maximum) for (size_t j=0;j<layers.size();++j)
            if (std::isfinite(maxima[j])) blend(transfer(layers[j],maxima[j]),layers[j].opacity);
        if (std::isfinite(hit.depth)) {result+=hit.color*remaining;remaining=0;}
        const float alpha=1-remaining;
        if (alpha>0) result=result*(1/alpha);
        for (float v:{result.x,result.y,result.z,alpha}) image.rgba.push_back(uint8_t(std::lround(std::clamp(v,0.f,1.f)*255)));
    }
    return image;
}
} // namespace aiverse::modeling::imaging
