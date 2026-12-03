#include "engine/render/MacroFrustumEstimate.h"
#include "../AlwaysCheck.h"
#include <cstdio>
#include <limits>
using namespace aiverse::render::macro;
static bool close(double a,double b,double tol=1e-8){return std::abs(a-b)<=tol*std::max(1.,std::abs(b));}
static GrainEstimateTriangle tri(EstimatePoint a,EstimatePoint b,EstimatePoint c,double area=1.){
    return {{a,b,c},area,39062500.,false,{}};
}
int main(){
    GrainEstimateView v;v.width=1920;v.height=1080;v.nearMetres=.1;v.farMetres=10;
    std::array<GrainEstimateTriangle,2> square={
        tri({-1,-1,-2},{1,-1,-2},{1,1,-2},2),tri({-1,-1,-2},{1,1,-2},{-1,1,-2},2)};
    auto e=estimateGrainsInFrustum(square,v);
    AIVERSE_TEST_CHECK(e.valid&&e.clippedTriangles==2&&close(e.chartAreaM2,4)&&close(e.worldAreaM2,4));
    AIVERSE_TEST_CHECK(close(e.centreChartMetres,2));
    AIVERSE_TEST_CHECK(close(e.expectedSites,156250000)&&close(e.projectedPixels,1920.*1080./4));
    v.tanX=v.tanY=.25;
    e=estimateGrainsInFrustum(square,v);
    AIVERSE_TEST_CHECK(e.valid&&close(e.chartAreaM2,1)&&close(e.expectedSites,39062500)&&close(e.projectedPixels,1920.*1080.));
    v.tanX=v.tanY=.125;
    e=estimateGrainsInFrustum(square,v);
    AIVERSE_TEST_CHECK(e.valid&&close(e.expectedSites,39062500./4));
    v.tanX=v.tanY=1;v.nearMetres=2.1;
    e=estimateGrainsInFrustum(square,v);AIVERSE_TEST_CHECK(e.valid&&e.expectedSites==0);
    v.nearMetres=.1;v.farMetres=1.5;
    e=estimateGrainsInFrustum(square,v);AIVERSE_TEST_CHECK(e.valid&&e.expectedSites==0);
    v.farMetres=10;v.eye={0,0,-4};v.forward={0,0,1};v.right={-1,0,0};
    e=estimateGrainsInFrustum(square,v);AIVERSE_TEST_CHECK(e.valid&&e.expectedSites==0);
    for(auto& t:square)t.doubleSided=true;
    e=estimateGrainsInFrustum(square,v);AIVERSE_TEST_CHECK(e.valid&&close(e.expectedSites,156250000));
    // Near-plane cut retains exactly 3/4 of this triangle's chart area.
    v.eye={};v.forward={0,0,-1};v.right={1,0,0};v.nearMetres=.5;v.tanX=v.tanY=4;
    auto cut=tri({0,0,-.1},{.4,0,-.9},{0,.4,-.9});
    e=estimateGrainsInFrustum(std::span(&cut,1),v);AIVERSE_TEST_CHECK(e.valid&&close(e.chartAreaM2,.75));
    // Millimetre-scale field of view, same density, no precision collapse.
    v.nearMetres=.000025;v.tanX=v.tanY=.5;
    std::array<GrainEstimateTriangle,2> micro={tri({-.001,-.001,-.002},{.001,-.001,-.002},{.001,.001,-.002},.000002),
        tri({-.001,-.001,-.002},{.001,.001,-.002},{-.001,.001,-.002},.000002)};
    e=estimateGrainsInFrustum(micro,v);AIVERSE_TEST_CHECK(e.valid&&close(e.expectedSites,156.25));
    AIVERSE_TEST_CHECK(close(e.centreChartMetres,.002));
    // Frontmost chart wins irrespective of submission order. A triangle
    // in the frustum beside the aim ray changes area but cannot win the ray.
    auto beside=tri({.0002,0,-.001},{.0004,0,-.001},{.0002,.0002,-.001});
    AIVERSE_TEST_CHECK(estimateGrainsInFrustum(std::span(&beside,1),v).centreChartMetres==0);
    std::array layered={square[0],micro[1],beside};
    AIVERSE_TEST_CHECK(close(estimateGrainsInFrustum(layered,v).centreChartMetres,.002));
    AIVERSE_TEST_CHECK(estimateGrainsInFrustum(layered,v).centreTriangle==1);
    std::swap(layered[0],layered[1]);
    AIVERSE_TEST_CHECK(estimateGrainsInFrustum(layered,v).centreTriangle==0);
    std::reverse(layered.begin(),layered.end());
    AIVERSE_TEST_CHECK(close(estimateGrainsInFrustum(layered,v).centreChartMetres,.002));
    // Near clipping removes a low-density corner. Simply averaging the
    // uncut corners would incorrectly return 0.75 instead of 0.875 sites.
    v.nearMetres=.5;v.tanX=v.tanY=4.;
    cut.mixedSitesPerChartM2=std::array<double,3>{0.,3.,0.};
    e=estimateGrainsInFrustum(std::span(&cut,1),v);
    AIVERSE_TEST_CHECK(e.valid&&close(e.expectedSites,.875));
    v.nearMetres=std::numeric_limits<double>::quiet_NaN();AIVERSE_TEST_CHECK(!estimateGrainsInFrustum(micro,v).valid);
    std::puts("MACRO frustum area, clipping, expected sites and projected footprint PASS");
}
