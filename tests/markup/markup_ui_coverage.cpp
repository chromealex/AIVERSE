#include "engine/markup/MarkupUiCoverage.h"
#include <cstdlib>
#include <limits>
#include <iostream>
using namespace aiverse::markup;
static void check(bool result) {
    if (!result) { std::cerr << "MARKUP UI coverage invariant failed\n"; std::abort(); }
}
int main() {
    const FrameKey uiFrame{7,55,100,100};
    UiCoverage ui;ui.frame=uiFrame;ui.recorded=true;
    const Stroke uiMark{Tool::Rectangle,{{.1f,.1f},{.2f,.2f}}};
    const Stroke clearMark{Tool::Rectangle,{{.7f,.7f},{.8f,.8f}}};
    check(ui.possibleOverlap(uiFrame,uiMark)==false);
    ui.add(12,12,16,16);
    check(ui.possibleOverlap(uiFrame,uiMark)==true);
    check(ui.possibleOverlap(uiFrame,clearMark)==false);
    auto staleUi=uiFrame;++staleUi.serial;
    check(!ui.possibleOverlap(staleUi,uiMark).has_value());
    check(!ui.possibleOverlap(uiFrame,{static_cast<Tool>(255),{{.1f,.1f},{.2f,.2f}}}));
    check(!ui.possibleOverlap(uiFrame,{Tool::Rectangle,{{.1f,.1f},{.2f,.2f},{.3f,.3f}}}));
    check(uiCoverageReport({uiFrame,{uiMark,clearMark},"test"},ui)->find("possible RmlUi overlap")!=std::string::npos);
    ui.add(0,0,1,1,true);
    check(ui.fullFrame&&ui.possibleOverlap(uiFrame,clearMark)==true);
    UiCoverage capped;capped.frame=uiFrame;capped.recorded=true;
    for(std::size_t i=0;i<=UiCoverage::MaxBounds;++i)capped.add(1,1,2,2);
    check(capped.fullFrame&&capped.regions.empty());
    UiCoverage offscreen;offscreen.frame=uiFrame;offscreen.recorded=true;
    offscreen.add(-20,-20,-10,-10);
    check(offscreen.possibleOverlap(uiFrame,uiMark)==false);
    offscreen.add(0,0,std::numeric_limits<double>::quiet_NaN(),1);
    check(offscreen.fullFrame);
    UiCoverage arrows;arrows.frame=uiFrame;arrows.recorded=true;
    arrows.add(47,47,48,48);
    check(arrows.possibleOverlap(uiFrame,{Tool::Arrow,{{0.f,0.f},{.5f,.5f}}})==true);
    check(arrows.possibleOverlap(uiFrame,{Tool::Arrow,{{.5f,.5f},{.9f,.9f}}})==false);
    auto epoch=uiFrame;++epoch.epoch;check(!arrows.possibleOverlap(epoch,uiMark));
    auto resize=uiFrame;++resize.width;check(!arrows.possibleOverlap(resize,uiMark));
    std::cout << "MARKUP UI coverage: 15 checks passed\n";
}
