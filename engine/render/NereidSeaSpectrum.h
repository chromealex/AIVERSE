#pragma once
// Spectrum of the spectral sea, worked out on the CPU a few rows at a time: wind waves and swell (Elfouhaily et al. 1997) in five
// bands of wavelength, the starting amplitudes the GPU transform moves on from (NereidSeaWaves.h) and the largest waves for what
// rides on them (NereidSeaHeight.h). A third of a million points held a page for a seventh of a second whenever the eye came
// into another belt of wind; in steps no frame waits for it. The steps count work, not time, so every machine takes as many.
//
// Presentation only: never an input of the deterministic simulation.
#include "NereidSeaHeight.h"
#include <array>
#include <cstdint>

namespace aiverse::render::nereidsea {

inline constexpr int kSeaBands=5;
inline constexpr double kSeaLong[kSeaBands]={2311,367,58.7,9.31,1.483},kSeaTurn[kSeaBands]={0,.42,-.31,.83,-.67};
inline constexpr double kSeaLoop=1024;                  // seconds until the sea repeats

struct SeaWind {
    double gravity=9.81,windMS=7,swell=1,heading=0;     // heading: where the wind blows to, radians from east to north
    uint32_t seed=1;
    bool operator==(const SeaWind&)const=default;
};

class SeaSpectrum {
public:
    static constexpr int kStep=8000;                    // points with a wave in a step: seventeen steps or so with 256 points to a band

    // The result, whole once step() has said so.
    std::vector<float> start;                           // of every point of all bands side by side: its wave and the one that runs against it
    std::array<WaveList,3> big;
    float scale[kSeaBands]{},steep[kSeaBands]{};
    double shortest=370,rest=0;                         // wave number where water skin takes over from gravity; slopes shorter than the last band

    bool busy()const{return n_>0;}
    const SeaWind& wind()const{return wind_;}
    void stop(){if(n_||!start.empty())*this={};}       // its memory too

    /// n: points of a band, a power of two.
    void begin(const SeaWind& wind,int n) {
        wind_=wind;n_=n;band_=row_=0;seed_=1234567u+wind.seed%100003u;sum_=slope_=0;large_.clear();big={};
        const double g=wind.gravity,U=std::max(wind.windMS,.5);shortest=370*std::sqrt(g/9.81);
        // Elfouhaily et al. 1997, waves in balance with the wind; gravity enters through the dispersion.
        kp_=g*(kO/U)*(kO/U);cp_=pace(kp_)/kp_;
        const double z0=3.7e-5*U*U/g*std::pow(U/cp_,.9);us_=.41*U/std::log(10/z0);cm_=std::sqrt(2*g/shortest);
        am_=.01*std::max(.05,us_<cm_?1+std::log(us_/cm_):1+3*std::log(us_/cm_));sg_=.08*(1+4/(kO*kO*kO));
        // A swell from a wind far away: long, even, from another side.
        ks_=kp_*.36;wide_=ks_*.16;rms_=U*U/g*.035*wind.swell;
        start.resize(size_t(n)*size_t(n)*kSeaBands*4);one_.resize(size_t(n)*size_t(n)*2);far_.resize(size_t(n/2+1)*size_t(n/2+1));
    }
    /// Some of the work; true when the result is whole. all: to the end at once.
    bool step(bool all=false) {
        if(!busy())return false;
        for(int left=kStep*kWave;all||left>0;) {
            if(band_==kSeaBands){finish();n_=0;return true;}
            if(!row_)std::fill(far_.begin(),far_.end(),Ring{-1,0,0});
            if(row_<n_)left-=row(row_++);
            else {pair();++band_;row_=0;left=0;}
        }
        return false;
    }

private:
    static constexpr double kPi_=3.14159265358979323846,kTau=2*kPi_,kO=.84;
    static constexpr int kWave=16;                      // what a point with a wave costs, in points without one
    struct Ring {double all,along,swell;};              // what depends on the length of a wave only: eight points of a band share it
    struct Wave {double kx,ky,k,pace,phase,height;int band;};
    struct Curve {double all,along;};

    double pace(double k)const{return std::sqrt(wind_.gravity*k*(1+(k/shortest)*(k/shortest)));}
    double cut(int i)const{return kTau/kSeaLong[i]*n_*(i==0?.25:.21);}
    Curve curve(double k)const {
        const double c=pace(k)/k,l=std::exp(-1.25*(kp_/k)*(kp_/k)),r=std::sqrt(k/kp_)-1;
        const double low=.5*.006*std::sqrt(kO)*cp_/c*l*std::pow(1.7,std::exp(-r*r/(2*sg_*sg_)))*std::exp(-kO/std::sqrt(10)*r);
        const double high=.5*am_*cm_/c*std::exp(-.25*(k/shortest-1)*(k/shortest-1))*l;
        return {low+high,std::tanh(std::log(2.0)/4+4*std::pow(c/cp_,2.5)+.13*us_/cm_*std::pow(cm_/c,2.5))};
    }
    double random() {
        seed_+=0x6D2B79F5u;uint32_t t=(seed_^seed_>>15)*(1|seed_);t=(t+(t^t>>7)*(61|t))^t;return (t^t>>14)/4294967296.0;
    }
    static double dir(double x,double m) {
        const double c=std::cos(std::clamp(std::atan2(std::sin(x),std::cos(x))*m,-kPi_/2,kPi_/2));return c*c;
    }
    const Ring& ring(int x,int y,double k) {
        Ring& r=far_[size_t(std::max(x,y)*(n_/2+1)+std::min(x,y))];
        if(r.all<0) {
            const Curve b=curve(k);const double q=(k-ks_)/wide_;
            r={b.all/(kTau*k*k*k*k),b.along,std::fabs(q)<13?rms_*rms_*std::exp(-q*q/2)/(wide_*2.5066*ks_)*4/kPi_:0};
        }
        return r;
    }
    // Points without a wave only draw their two numbers, so that the others stay what they are.
    int row(int y) {
        const int b=band_,half=n_/2;const double d=kTau/kSeaLong[b],c=std::cos(kSeaTurn[b]),s=std::sin(kSeaTurn[b]);
        const double from=b?cut(b-1):0,to=b<kSeaBands-1?cut(b):1e9,wc=std::cos(wind_.heading),ws=std::sin(wind_.heading);
        const double Y=(y<half?y:y-n_)*d;double* one=one_.data()+size_t(y)*size_t(n_)*2;int cost=n_;
        for(int x=0;x<n_;++x,one+=2) {
            const double X=(x<half?x:x-n_)*d,kk=X*X+Y*Y;
            if(x==half||y==half||kk<=from*from||kk>to*to||kk<=0){seed_+=2*0x6D2B79F5u;one[0]=one[1]=0;continue;}
            const double k=std::sqrt(kk),r=std::sqrt(-2*std::log(1-random()*.9999)),t=kTau*random(),kx=c*X-s*Y,ky=s*X+c*Y;
            const Ring& e=ring(std::min(x,n_-x),std::min(y,n_-y),k);const double f=(kx*wc+ky*ws)/k;        // cosine of the way between wave and wind
            double p=e.all*(1+e.along*(2*f*f-1))*(1+std::clamp(f*1.6,-.94,.94));
            if(e.swell>0)p+=e.swell*dir(std::atan2(ky,kx)-(wind_.heading+.75),4);
            p*=d*d;const double a=std::sqrt(p)/2;sum_+=p;slope_+=p*kk;cost+=kWave;
            one[0]=a*r*std::cos(t);one[1]=a*r*std::sin(t);
            // A point of the sheet stands in its middle, half a step from the corner the transform counts from.
            if(b<3&&a>0)large_.push_back({kx,ky,k,std::floor(pace(k)/(kTau/kSeaLoop)+.5)*(kTau/kSeaLoop),t-(X+Y)*kSeaLong[b]/(2*n_),2*a*r,b});
        }
        return cost;
    }
    // Every point beside the one that runs against it, scaled to a few units.
    void pair() {
        const int b=band_;scale[b]=sum_>0?float(4/std::sqrt(sum_)):1.f;steep[b]=slope_>0?float(std::sqrt(sum_/slope_)):1.f;sum_=slope_=0;
        for(int y=0;y<n_;++y)for(int x=0;x<n_;++x) {
            const size_t j=size_t(y*n_+x)*2,m=size_t(((n_-y)%n_)*n_+(n_-x)%n_)*2,o=size_t(y*n_*kSeaBands+b*n_+x)*4;
            start[o]=float(one_[j]*scale[b]);start[o+1]=float(one_[j+1]*scale[b]);start[o+2]=float(one_[m]*scale[b]);start[o+3]=float(-one_[m+1]*scale[b]);
        }
    }
    // The waves a body rides on: from the largest down to where half a hundredth of their strength is left out.
    void finish() {
        std::sort(large_.begin(),large_.end(),[](const Wave& a,const Wave& b){return a.height>b.height;});
        double all=0,sum=0;for(const Wave& w:large_)all+=w.height*w.height;
        for(size_t i=0;i<large_.size()&&sum<all*.995;++i) {
            const Wave& w=large_[i];auto& l=big[size_t(w.band)];sum+=w.height*w.height;
            l.add(w.kx/kTau,w.ky/kTau,w.kx/w.k,w.ky/w.k,w.pace/kTau,w.phase/kTau,w.height);
            if(i<800)++l.near;
        }
        for(auto& b:big)b.pad();
        rest=0;for(double k=kTau/kSeaLong[kSeaBands-1]*n_/2;k<4000;k*=1.03)rest+=curve(k).all/k*k*.03/2;      // waves shorter than the last band: always roughness
    }

    SeaWind wind_;int n_=0,band_=0,row_=0;uint32_t seed_=0;
    double sum_=0,slope_=0,kp_=0,cp_=0,us_=0,cm_=0,am_=0,sg_=0,ks_=0,wide_=0,rms_=0;
    std::vector<double> one_;std::vector<Ring> far_;std::vector<Wave> large_;
};

} // namespace aiverse::render::nereidsea
