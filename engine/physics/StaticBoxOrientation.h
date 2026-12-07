#pragma once
#include <algorithm>
#include <array>
#include <cmath>

namespace aiverse::physics {
using StaticBoxAxes=std::array<std::array<double,3>,3>;
inline constexpr StaticBoxAxes kStaticBoxIdentity{{{1,0,0},{0,1,0},{0,0,1}}};

namespace static_box_detail {
using V=std::array<double,3>;
inline double dot(const V& a,const V& b) {
    return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
}
inline V cross(const V& a,const V& b) {
    return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};
}
inline bool validAxes(const StaticBoxAxes& a) {
    for(const auto& u:a)for(double v:u)if(!std::isfinite(v))return false;
    for(int i=0;i<3;++i)for(int j=0;j<3;++j)
        if(std::abs(dot(a[i],a[j])-(i==j?1.:0.))>1e-8)return false;
    return std::abs(dot(cross(a[0],a[1]),a[2])-1.)<=1e-8;
}
// Axes are columns of the local-to-world rotation. Quaternion order x,y,z,w.
inline bool rotation(const StaticBoxAxes& a,std::array<float,4>& out,StaticBoxAxes& reconstructed) {
    if(!validAxes(a))return false;
    const auto m=[&](int row,int col){return a[col][row];};
    std::array<double,4> q{};
    const double trace=m(0,0)+m(1,1)+m(2,2);
    if(trace>0) {
        const double s=2*std::sqrt(1+trace);
        q={(m(2,1)-m(1,2))/s,(m(0,2)-m(2,0))/s,(m(1,0)-m(0,1))/s,s/4};
    } else {
        int i=0;
        if(m(1,1)>m(i,i))i=1;
        if(m(2,2)>m(i,i))i=2;
        const int j=(i+1)%3,k=(i+2)%3;
        const double s=2*std::sqrt(1+m(i,i)-m(j,j)-m(k,k));
        q[i]=s/4;q[j]=(m(j,i)+m(i,j))/s;q[k]=(m(k,i)+m(i,k))/s;
        q[3]=(m(k,j)-m(j,k))/s;
    }
    const double n=std::sqrt(q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3]);
    if(!std::isfinite(n)||n<=0)return false;
    // Canonical sign (including half turns), independent of matrix branch.
    for(int i=3;i>=0;--i)if(q[i]!=0){if(q[i]<0)for(auto& x:q)x=-x;break;}
    for(int i=0;i<4;++i)out[i]=static_cast<float>(q[i]/n);
    // Model the Scene's float quaternion normalization; precision check below
    // compares corners in double from the quantized, normalized descriptor.
    const float l=std::sqrt(out[0]*out[0]+out[1]*out[1]+out[2]*out[2]+out[3]*out[3]);
    if(!std::isfinite(l)||l<=0)return false;
    const double x=out[0]/l,y=out[1]/l,z=out[2]/l,w=out[3]/l;
    reconstructed={{{1-2*(y*y+z*z),2*(x*y+w*z),2*(x*z-w*y)},
                    {2*(x*y-w*z),1-2*(x*x+z*z),2*(y*z+w*x)},
                    {2*(x*z+w*y),2*(y*z-w*x),1-2*(x*x+y*y)}}};
    return true;
}
inline double projectedRadius(const StaticBoxAxes& a,const V& h,const V& n) {
    return h[0]*std::abs(dot(a[0],n))+h[1]*std::abs(dot(a[1],n))+h[2]*std::abs(dot(a[2],n));
}
// Source OBB SAT, with the original 1 nm shared-face tolerance. No contact
// margin or solver claim. Fast world-axis rejection precedes the 15 axes.
inline bool interiorsOverlap(const V& c,const StaticBoxAxes& a,const V& h,
                             const V& d,const StaticBoxAxes& b,const V& k) {
    const V delta{d[0]-c[0],d[1]-c[1],d[2]-c[2]};
    if(a==kStaticBoxIdentity&&b==kStaticBoxIdentity) {
        for(int i=0;i<3;++i)
            if(std::min(c[i]+h[i],d[i]+k[i])-std::max(c[i]-h[i],d[i]-k[i])<=1e-9)return false;
        return true;
    }
    const auto separated=[&](const V& axis) {
        const double len=std::sqrt(dot(axis,axis));
        if(len<=1e-12)return false;
        const V n{axis[0]/len,axis[1]/len,axis[2]/len};
        return projectedRadius(a,h,n)+projectedRadius(b,k,n)-std::abs(dot(delta,n))<=1e-9;
    };
    for(const auto& n:a)if(separated(n))return false;
    for(const auto& n:b)if(separated(n))return false;
    for(const auto& u:a)for(const auto& v:b)if(separated(cross(u,v)))return false;
    return true;
}
} // namespace static_box_detail
} // namespace aiverse::physics
