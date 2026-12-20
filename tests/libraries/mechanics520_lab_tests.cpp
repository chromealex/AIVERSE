#include "demos/mechanics520/Runtime.h"
#include "tests/AlwaysCheck.h"
#include "imgui.h"
#include <iostream>
#include <set>

namespace {
void render(lab::Runtime& run,bool ru) {
    ImGui::NewFrame();
    run.draw(ru);
    ImGui::Render();
    AIVERSE_TEST_CHECK(ImGui::GetDrawData()->TotalVtxCount > 100);
}

void exercise(int index,int device) {
    lab::Runtime run;
    AIVERSE_TEST_CHECK(!run.start(-1));
    AIVERSE_TEST_CHECK(run.start(index));
    const auto& sim = run.simulation();
    AIVERSE_TEST_CHECK(sim.accessAudit() && sim.commandAccess());
    const auto initial = run.status(false);
    AIVERSE_TEST_CHECK(!initial.empty() && initial != run.status(true));
    run.pulse(-1,0);
    run.pulse(4,1);
    run.pulse(device,14);
    run.pulse(device,-1);
    AIVERSE_TEST_CHECK(run.status(false)==initial && index==run.index());
    run.cancel();
    render(run,false);
    auto advance = [&](int widget) {
        run.pulse(device,widget);
        for (int i=0;i<180;++i) run.step();
        AIVERSE_TEST_CHECK(sim.accessViolations().empty());
        render(run,true);
        return run.status(false);
    };
    auto first = advance(0);
    AIVERSE_TEST_CHECK(first!=initial);
    if (&run.current()==&lab::glyph) first=advance(0);
    const auto second = advance(1);
    AIVERSE_TEST_CHECK(second!=first);
    if (&run.current()==&lab::chronos) AIVERSE_TEST_CHECK(second.find("Vault open")!=std::string::npos);
    if (&run.current()==&lab::glyph) AIVERSE_TEST_CHECK(second=="Gate open");
    if (&run.current()==&lab::fold) AIVERSE_TEST_CHECK(advance(0).starts_with("Crossing denied"));
    run.pulse(device,0);
    run.pulse(device,2);
    AIVERSE_TEST_CHECK(run.simulation().tick()==0 && run.status(false)==initial);
    run.step();
    AIVERSE_TEST_CHECK(run.simulation().accessViolations().empty());
    run.pulse(device,0);
    const int next = (index+1)%int(lab::exhibits.size());
    run.pulse(device,next+3);
    AIVERSE_TEST_CHECK(run.index()==next && run.simulation().tick()==0);
    run.step();
    lab::Runtime clean;
    AIVERSE_TEST_CHECK(clean.start(next));
    clean.step();
    AIVERSE_TEST_CHECK(clean.status(false)==run.status(false));
}
}
int main() {
    ImGui::CreateContext();
    auto& io=ImGui::GetIO();
    io.DisplaySize={800,400};
    io.IniFilename=nullptr;
    unsigned char* pixels=nullptr;
    int width=0,height=0;
    io.Fonts->GetTexDataAsRGBA32(&pixels,&width,&height);
    std::set<std::string> ids;
    for (int i=0;i<int(lab::exhibits.size());++i) {
        std::cout << lab::exhibits[i]->id << std::endl;
        AIVERSE_TEST_CHECK(ids.emplace(lab::exhibits[i]->id).second);
        for (int device=0;device<4;++device) exercise(i,device);
    }
    ImGui::DestroyContext();
}
