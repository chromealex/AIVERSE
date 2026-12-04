// Shared analytic corrugated volume support; no textures or field history.
#pragma once
#include <algorithm>
#include <cmath>
namespace aiverse::spectra::functional {
struct SheetShape {
    float yaw=0, thickness=.12f, folds=.35f, breakup=.55f, rise=2.8f;
    bool valid()const{
        const auto range=[](float x,float a,float b){return std::isfinite(x)&&x>=a&&x<=b;};
        return range(yaw,-6.284f,6.284f)&&range(thickness,.015f,.8f)&&
            range(folds,0,.8f)&&range(breakup,0,1)&&range(rise,0,12);
    }
};
inline float sheetSmooth(float x){x=std::clamp(x,0.f,1.f);return x*x*(3-2*x);}
// x,z in normalized rotated local space; y in [-1,1]. The sheet is
// an emissive band of finite thickness, not a billboard or a surface mesh.
inline float sheetSupport(float x,float y,float z,float time,float phase,float taper,
                          const SheetShape& s,unsigned detail){
    if(std::abs(y)>=1)return 0;
    const float h=.5f*(y+1), w=1-taper*h;
    const float cs=std::cos(s.yaw),sn=std::sin(s.yaw);
    const float u=cs*x+sn*z,v=-sn*x+cs*z;
    const float t=time*s.rise;
    const float sway=.18f*h*std::sin(5*h-t+phase);
    const float q=(u-sway)/w;
    if(std::abs(q)>=1)return 0;
    float fold=s.folds*(.35f+.65f*h)*std::sin(4.5f*h+3.2f*q-t+phase);
    if(detail>0)fold+=s.folds*.32f*h*std::sin(13*h-5*q-1.6f*t+phase*1.7f);
    if(detail>1)fold+=s.folds*.12f*h*std::sin(29*h+11*q-2.1f*t+phase*2.3f);
    if(detail>2)fold+=s.folds*.055f*h*std::sin(57*h-23*q-2.8f*t+phase);
    const float band=std::abs(v-fold)/(s.thickness*(1-.5f*h));
    if(band>=1)return 0;
    const float edge=sheetSmooth((1-std::abs(q))*4);
    const float axial=sheetSmooth(h*12)*sheetSmooth((1-h)*5);
    float holes=1;
    if(detail>0&&s.breakup>0){
        const float pattern=.5f+.5f*std::sin(17*h+7*q-1.8f*t+phase)*
                                         std::sin(11*h-9*q-1.25f*t+phase*.6f);
        holes=1-s.breakup*sheetSmooth((h-.24f)*1.6f)*sheetSmooth((pattern-.48f)*2.5f);
    }
    return sheetSmooth(1-band)*edge*axial*holes;
}
} // namespace aiverse::spectra::functional
