#include "VolumeRegistration.h"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace aiverse::modeling::imaging {
namespace {
using V=float3;
void validate(std::span<const Correspondence> pairs) {
    require(pairs.size()<=4096,"Too many landmark pairs");
    for (const auto& p:pairs)
        require(length(p.movingMm)<=2e6f && length(p.referenceMm)<=2e6f,"Invalid landmark coordinates");
}
// Horn's symmetric quaternion matrix. Diagonalize with plane rotations to
// select the largest algebraic eigenvalue even for a half turn.
mat4 rotation(std::span<const Correspondence> pairs,V moving,V reference) {
    double s[3][3]{};
    for (auto& pair:pairs) {
        V u=pair.movingMm-moving,v=pair.referenceMm-reference;
        double x[]={u.x,u.y,u.z},y[]={v.x,v.y,v.z};
        for (int i=0;i<3;++i) for (int j=0;j<3;++j) s[i][j]+=x[i]*y[j];
    }
    double a[4][4]{},vectors[4][4]{};
    for (int i=0;i<4;++i) vectors[i][i]=1;
    a[0][0]=s[0][0]+s[1][1]+s[2][2];
    for (int i=0;i<3;++i) {
        int j=(i+1)%3,k=(i+2)%3;
        a[0][i+1]=a[i+1][0]=s[j][k]-s[k][j];
        for (int c=0;c<3;++c) a[i+1][c+1]=s[i][c]+s[c][i]-(i==c?a[0][0]:0);
    }
    for (int sweep=0;sweep<24;++sweep) for (int p=0;p<3;++p) for (int q=p+1;q<4;++q) {
        if (std::abs(a[p][q])<1e-15) continue;
        double angle=.5*std::atan2(2*a[p][q],a[q][q]-a[p][p]);
        double c=std::cos(angle),sn=std::sin(angle);
        auto rotate=[&](double& x,double& y) {
            const double tmp=c*x-sn*y;
            y=sn*x+c*y;x=tmp;
        };
        for (int i=0;i<4;++i) {rotate(a[i][p],a[i][q]);rotate(vectors[i][p],vectors[i][q]);}
        for (int i=0;i<4;++i) rotate(a[p][i],a[q][i]);
        a[p][q]=a[q][p]=0;
    }
    int best=0;
    for (int i=1;i<4;++i) if (a[i][i]>a[best][best]) best=i;
    for (int i=0;i<4;++i) if (i!=best)
        require(a[best][best]-a[i][i]>std::max(1e-12,std::abs(a[best][best])*1e-9),
                "Ambiguous fit. Choose non-collinear landmarks");
    return mat4::rotate(qnormalize({float(vectors[1][best]),float(vectors[2][best]),
                                    float(vectors[3][best]),float(vectors[0][best])}));
}
}
Registration assess(mat4 transform,std::span<const Correspondence> points) {
    validate(points);
    (void)checkedInverse(transform);
    Registration result;
    result.movingToReference=transform;
    for (auto& p:points) {
        float distance=length(transform.transformPoint(p.movingMm)-p.referenceMm);
        require(std::isfinite(distance),"Invalid registration residual");
        result.residualMm.push_back(distance);
        result.maximumMm=std::max(result.maximumMm,distance);
        result.rmsMm+=double(distance)*distance;
    }
    if (!points.empty()) result.rmsMm=std::sqrt(result.rmsMm/points.size());
    return result;
}
Registration manual(V shift,V degrees,V pivot,std::span<const Correspondence> points) {
    require(length(shift)<=2e6f && length(degrees)<=3600 && length(pivot)<=2e6f,"Invalid manual registration");
    auto r=degrees*(std::numbers::pi_v<float>/180);
    return assess(mat4::translate(pivot+shift)*mat4::rotateZ(r.z)*mat4::rotateY(r.y)*
                  mat4::rotateX(r.x)*mat4::translate(-pivot),points);
}
Registration fitLandmarks(std::span<const Correspondence> points,bool translationOnly) {
    validate(points);
    require(points.size()>=(translationOnly?1u:3u),"Insufficient landmark pairs");
    V moving{},reference{};
    for (const auto& p:points) {moving+=p.movingMm;reference+=p.referenceMm;}
    moving=moving*(1.f/points.size());reference=reference*(1.f/points.size());
    mat4 r=translationOnly?mat4::identity():rotation(points,moving,reference);
    return assess(mat4::translate(reference-r.transformPoint(moving))*r,points);
}
} // namespace aiverse::modeling::imaging
