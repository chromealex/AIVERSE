#include "MacroNormal.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>

namespace aiverse::render::macro {
namespace {

bool finite(float3 n) {
    return std::isfinite(n.x)&&std::isfinite(n.y)&&std::isfinite(n.z);
}
bool decodeNormal(const uint8_t* rgba, bool xyOnly, float scale, float3& out) {
    constexpr float unorm=2.f/255.f;
    float x=rgba[0]*unorm-1.f, y=rgba[1]*unorm-1.f;
    float z=xyOnly?std::sqrt(std::max(0.f,1.f-x*x-y*y)):rgba[2]*unorm-1.f;
    if(z<0.f) return false; // a tangent height field cannot face backwards
    x*=scale; y*=scale;
    const float len=std::sqrt(x*x+y*y+z*z);
    if(!(len>1e-8f)||!std::isfinite(len)) return false;
    out={x/len,y/len,z/len};
    return true;
}
bool metric(float value) {
    return std::isfinite(value)&&value>=1e-5f&&value<=1e4f;
}
double inner(const std::vector<double>& a,const std::vector<double>& b) {
    double sum=0;
    for(size_t i=0;i<a.size();++i)sum+=a[i]*b[i];
    return sum;
}
void removeMean(std::vector<double>& a) {
    double mean=0;
    for(double x:a)mean+=x;
    mean/=double(a.size());
    for(double& x:a)x-=mean;
}
struct Lattice {
    uint32_t w,h;
    size_t index(uint32_t x,uint32_t y) const {return size_t(y)*w+x;}
    size_t left(uint32_t x,uint32_t y) const {return index(x?x-1:w-1,y);}
    size_t right(uint32_t x,uint32_t y) const {return index(x+1==w?0:x+1,y);}
    size_t up(uint32_t x,uint32_t y) const {return index(x,y?y-1:h-1);}
    size_t down(uint32_t x,uint32_t y) const {return index(x,y+1==h?0:y+1);}
    void laplacian(const std::vector<double>& p,std::vector<double>& q,
                   double a,double b) const {
        for(uint32_t y=0;y<h;++y)for(uint32_t x=0;x<w;++x) {
            const size_t i=index(x,y);
            q[i]=a*((p[i]-p[left(x,y)])+(p[i]-p[right(x,y)]))
                +b*((p[i]-p[up(x,y)])+(p[i]-p[down(x,y)]));
        }
    }
};

} // namespace

bool buildNormalHeightTile(const NormalTileInput& in, NormalHeightTile& out,
                           std::string* error) {
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    if(in.width<2||in.height<2||in.width>maxNormalTileSide||in.height>maxNormalTileSide||
       !metric(in.tileMetresU)||!metric(in.tileMetresV)||
       !std::isfinite(in.normalScale)||std::abs(in.normalScale)>16.f||
       !std::isfinite(in.maxDisplacementMetres)||in.maxDisplacementMetres<=0||
       in.maxDisplacementMetres>10.f||!in.maxIterations||in.maxIterations>2048||
       !std::isfinite(in.relativeTolerance)||in.relativeTolerance<1e-9||in.relativeTolerance>1e-2)
        return fail("invalid MACRO normal tile configuration");
    const size_t n=size_t(in.width)*in.height;
    if(in.normalRgba.size()!=n*4||(!in.heightRgba.empty()&&in.heightRgba.size()!=n*4))
        return fail("MACRO normal/height tile byte size mismatch");

    NormalHeightTile next;
    next.width=in.width;next.height=in.height;
    next.heights.resize(n);next.normals.resize(n);
    for(size_t i=0;i<n;++i)
        if(!decodeNormal(in.normalRgba.data()+i*4,in.normalXY,in.normalScale,next.normals[i]))
            return fail("MACRO normal map is not a finite upper-hemisphere tangent field");
    if(!in.heightRgba.empty()) {
        next.explicitHeight=true;
        for(size_t i=0;i<n;++i)
            next.heights[i]=(float(in.heightRgba[i*4])*(2.f/255.f)-1.f)*in.maxDisplacementMetres;
    } else {
        const Lattice grid{in.width,in.height};
        const double dx=double(in.tileMetresU)/in.width,dy=double(in.tileMetresV)/in.height;
        const double step=std::min(dx,dy),a=(step/dx)*(step/dx),b=(step/dy)*(step/dy);
        // Finite slopes near grazing. Periodic boundary conditions remove the
        // unobservable DC height and any non-periodic mean tilt.
        std::vector<double> su(n),sv(n),rhs(n),height(n,0.0),residual(n),direction(n),product(n);
        for(size_t i=0;i<n;++i){
            const auto v=next.normals[i];
            const double nz=std::max(.05,double(v.z));
            su[i]=-double(v.x)/nz;sv[i]=-double(v.y)/nz;
        }
        // Least-squares fit to the average slopes on each directed lattice edge.
        // Weighted positive semidefinite Laplacian: A*h = div(-slope).
        for(uint32_t y=0;y<grid.h;++y)for(uint32_t x=0;x<grid.w;++x){
            const size_t i=grid.index(x,y);
            rhs[i]=.5*a*dx*(su[grid.left(x,y)]-su[grid.right(x,y)])
                  +.5*b*dy*(sv[grid.up(x,y)]-sv[grid.down(x,y)]);
        }
        removeMean(rhs);
        residual=rhs;direction=residual;
        double rr=inner(residual,residual);
        const double initial=rr;
        const double target=std::max(1e-30,initial*in.relativeTolerance*in.relativeTolerance);
        while(rr>target&&next.iterations<in.maxIterations){
            grid.laplacian(direction,product,a,b);
            const double denom=inner(direction,product);
            if(!(denom>0)||!std::isfinite(denom))
                return fail("MACRO normal integration lost positive curvature");
            const double alpha=rr/denom;
            for(size_t i=0;i<n;++i){
                height[i]+=alpha*direction[i];
                residual[i]-=alpha*product[i];
            }
            removeMean(residual);
            const double updated=inner(residual,residual);
            if(!std::isfinite(updated))return fail("MACRO normal integration diverged");
            ++next.iterations;
            if(updated<=target){rr=updated;break;}
            const double beta=updated/rr;
            for(size_t i=0;i<n;++i)direction[i]=residual[i]+beta*direction[i];
            removeMean(direction);
            rr=updated;
        }
        // Check the actual residual, rather than relying solely on recursive CG residual.
        removeMean(height);
        grid.laplacian(height,product,a,b);
        for(size_t i=0;i<n;++i)residual[i]=rhs[i]-product[i];
        rr=inner(residual,residual);
        next.relativeResidual=initial>0?std::sqrt(rr/initial):0;
        if(!std::isfinite(rr)||rr>target*4)
            return fail("MACRO normal integration did not converge within budget");
        double peak=0;
        for(double value:height){
            if(!std::isfinite(value))return fail("MACRO reconstructed height is nonfinite");
            peak=std::max(peak,std::abs(value));
        }
        const double scale=peak>in.maxDisplacementMetres?in.maxDisplacementMetres/peak:1.0;
        next.appliedHeightScale=float(scale);
        for(size_t i=0;i<n;++i)next.heights[i]=float(height[i]*scale);
    }
    out=std::move(next);if(error)error->clear();return true;
}

bool sampleNormalHeight(const NormalHeightTile& tile,float2 uv,ReliefSample& out) {
    if(tile.width<2||tile.height<2||tile.width>maxNormalTileSide||tile.height>maxNormalTileSide||
       !std::isfinite(uv.x)||!std::isfinite(uv.y))return false;
    const size_t count=size_t(tile.width)*tile.height;
    if(tile.heights.size()!=count||tile.normals.size()!=count)return false;
    const auto coord=[](float u,uint32_t size,int& i,float& f){
        const double wrapped=double(u)-std::floor(double(u));
        const double texel=wrapped*size-.5;
        const int base=int(std::floor(texel));
        i=(base+int(size))%int(size);f=float(texel-base);
    };
    int x,y;float fx,fy;coord(uv.x,tile.width,x,fx);coord(uv.y,tile.height,y,fy);
    const int x1=(x+1)%int(tile.width),y1=(y+1)%int(tile.height);
    const size_t i[]={size_t(y)*tile.width+x,size_t(y)*tile.width+x1,
                      size_t(y1)*tile.width+x,size_t(y1)*tile.width+x1};
    for(size_t j:i)if(!std::isfinite(tile.heights[j])||!finite(tile.normals[j]))return false;
    const auto interp=[](float a,float b,float t){return a+(b-a)*t;};
    ReliefSample s;
    s.heightMetres=interp(interp(tile.heights[i[0]],tile.heights[i[1]],fx),
                          interp(tile.heights[i[2]],tile.heights[i[3]],fx),fy);
    const auto n=lerp(lerp(tile.normals[i[0]],tile.normals[i[1]],fx),
                      lerp(tile.normals[i[2]],tile.normals[i[3]],fx),fy);
    const float len=length(n);
    if(!std::isfinite(s.heightMetres)||!std::isfinite(len)||len<=1e-8f||n.z<0)return false;
    s.tangentNormal=n*(1.f/len);out=s;return true;
}

} // namespace aiverse::render::macro
