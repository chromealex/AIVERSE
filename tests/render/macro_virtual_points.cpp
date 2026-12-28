#include "engine/render/MacroVirtualPoints.h"
#include <algorithm>
#include "../AlwaysCheck.h"
#include <cmath>

using namespace nemi::render::macro;

int main(){
    PointShape shape{.00025,.0002,.00025,0};
    NEMI_TEST_CHECK(virtualPointCount(0)==6);
    NEMI_TEST_CHECK(virtualPointCount(10)==6291456ULL);
    NEMI_TEST_CHECK(virtualPointCount(20)==6597069766656ULL);
    NEMI_TEST_CHECK(virtualPointCount(24)==1688849860263936ULL);
    NEMI_TEST_CHECK(virtualPointCount(25)==0);
    VirtualPoint a,b;
    NEMI_TEST_CHECK(sampleVirtualPoint(shape,{4,0,0,0},a));
    NEMI_TEST_CHECK(a.offset.z==shape.radiusV&&a.normal.z==1);
    NEMI_TEST_CHECK(sampleVirtualPoint(shape,{4,24,1,1},a));
    NEMI_TEST_CHECK(sampleVirtualPoint(shape,{4,24,2,1},b));
    NEMI_TEST_CHECK(a.offset.x!=b.offset.x);
    NEMI_TEST_CHECK(std::abs(a.normal.x*a.normal.x+a.normal.y*a.normal.y+a.normal.z*a.normal.z-1)<1e-12);
    const auto saved=a;
    NEMI_TEST_CHECK(!sampleVirtualPoint(shape,{6,0,0,0},a)&&a.offset.x==saved.offset.x);

    PointView view;
    view.eye={0,0,.002};view.maxDepth=18;
    view.maxPoints=4096;view.maxVisitedNodes=32768;
    VirtualPointPlan far,close,repeat;
    NEMI_TEST_CHECK(planVirtualPoints(shape,view,far));
    NEMI_TEST_CHECK(!far.frontier.empty()&&far.frontier.size()<=view.maxPoints);
    NEMI_TEST_CHECK(far.visitedNodes<=view.maxVisitedNodes);
    // Extremely close view of only a small portion of the grain.
    view.eye={0,0,.0002501};
    view.halfX=view.halfY=.02;
    view.nearMetres=1e-10;view.minSpacingMetres=1e-11;
    NEMI_TEST_CHECK(planVirtualPoints(shape,view,close));
    NEMI_TEST_CHECK(!close.frontier.empty()&&close.frontier.size()<=view.maxPoints);
    NEMI_TEST_CHECK(close.visitedNodes<=view.maxVisitedNodes&&close.culledNodes>0);
    const auto deepest=[](const VirtualPointPlan& p){
        uint32_t level=0;for(const auto& cell:p.frontier)level=std::max(level,cell.level);return level;
    };
    NEMI_TEST_CHECK(deepest(close)>deepest(far));
    NEMI_TEST_CHECK(planVirtualPoints(shape,view,repeat)&&close.frontier==repeat.frontier);
    // Zero subdivision budget still produces a bounded fallback frontier.
    view.maxPoints=6;view.maxVisitedNodes=6;
    NEMI_TEST_CHECK(planVirtualPoints(shape,view,repeat));
    NEMI_TEST_CHECK(repeat.visitedNodes==6&&repeat.frontier.size()<=6&&repeat.budgetLimited);
    view.maxPoints=4096;view.maxVisitedNodes=32768;view.maxDepth=2;
    NEMI_TEST_CHECK(planVirtualPoints(shape,view,repeat)&&deepest(repeat)<=2);
    view.eye={0,0,-.002};
    NEMI_TEST_CHECK(planVirtualPoints(shape,view,repeat)&&repeat.frontier.empty());
    const auto count=repeat.logicalPointsAtMaxDepth;
    view.nearMetres=0;
    NEMI_TEST_CHECK(!planVirtualPoints(shape,view,repeat)&&repeat.logicalPointsAtMaxDepth==count);
    return 0;
}
