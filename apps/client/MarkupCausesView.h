#pragma once
#include "engine/i18n/Localization.h"
#include "engine/markup/MarkupRepro.h"
#include "imgui.h"
#include <algorithm>
#include <optional>

namespace nemi::client {

// Inside the existing MARKUP More popup. Only ordinary widget operations here:
// frame picking, pause and gameplay actions keep the host's InputFlow owners.
struct MarkupCausesView {
    using Report=markup::CauseReport;
    using Kind=Report::Kind;
    using Args=i18n::Args;
    using Language=i18n::Localization;
    std::optional<markup::ReproSelection> target;
    std::string message;

    static void line(const std::string& text) { ImGui::TextWrapped("%s",text.c_str()); }
    static std::string state(const Language& loc,Report::Stop status) {
        switch(status) {
            case Report::Stop::Recording:return loc.tr("markup.trace.recording");
            case Report::Stop::User:return loc.tr("markup.trace.stopped");
            case Report::Stop::TickLimit:return loc.tr("markup.trace.tickLimit");
            case Report::Stop::Unavailable:return loc.tr("markup.trace.unavailable");
            case Report::Stop::ReaderFailed:return loc.tr("markup.trace.readerFailed");
            case Report::Stop::DepthLimit:return loc.tr("markup.trace.depthLimit");
        }
        return {};
    }
    static void drawChain(const Report& report,const Report::Node& start,const Language& loc) {
        for(const auto& told:report.trail(start)) {
            if(told[0]=='=') { ImGui::TextWrapped("%s",told.c_str()+1);continue; }
            std::vector<std::string> words;
            for(std::size_t at=0;at!=std::string::npos;) {
                const auto end=told.find('\n',at);
                words.push_back(told.substr(at,end-at));
                at=end==std::string::npos?end:end+1;
            }
            Args a;
            for(std::size_t i=1;i+1<words.size();i+=2) {
                if(words[i][0]=='#')a.num(words[i].substr(1),std::stoll(words[i+1]));
                else a.str(words[i],words[i+1]);
            }
            line(loc.tr(words[0],a));
        }
    }

    static void drawHistory(const Report& report,const Language& loc) {
        ImGui::TextWrapped("%s   %s.%s",markup::entityTarget(report.entity.packed())->c_str(),
                           report.component.c_str(),report.field.c_str());
        ImGui::PushStyleColor(ImGuiCol_Text,ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        line(loc.tr("markup.trace.range",Args().num("start",report.start).num("end",report.end)
                    .str("state",state(loc,report.status))));
        ImGui::PopStyleColor();
        if(report.evicted||report.gaps)
            line(loc.tr("markup.trace.gaps",Args().num("evicted",report.evicted).num("gaps",report.gaps)));
        unsigned shown=0;
        for(auto it=report.nodes.rbegin();it!=report.nodes.rend();++it) {
            if(it->kind!=Kind::Change)continue;
            ImGui::PushID(int(it->id));
            const auto label=loc.tr("markup.trace.change",Args().num("tick",it->tick).num("id",it->id));
            if(ImGui::TreeNodeEx("##write",shown<2?ImGuiTreeNodeFlags_DefaultOpen:0,"%s",label.c_str())) {
                line(loc.tr("markup.trace.before",Args().str("value",report.value(it->before))));
                line(loc.tr("markup.trace.after",Args().str("value",report.value(it->after))));
                ImGui::Spacing();
                drawChain(report,*it,loc);
                ImGui::TreePop();
            }
            ImGui::PopID();++shown;
        }
        if(!shown)line(loc.tr("markup.trace.empty"));
    }

    template<class Pick>
    void draw(Simulation& sim,const markup::ReproPoint& capture,const Language& loc,Pick&& pick) {
        if(!ImGui::CollapsingHeader(loc.tr("markup.trace.title").c_str()))return;
        const float em=ImGui::GetFontSize();
        const auto display=ImGui::GetIO().DisplaySize;
        const float width=std::min(em*28.f,display.x*.78f);
        if(ImGui::BeginChild("##watch",ImVec2(width,std::min(em*20.f,display.y*.48f)))) {
            if(capture.causes) {
                drawHistory(*capture.causes,loc);
                line(loc.tr("markup.trace.save"));
                ImGui::Separator();
            }
            const auto* trace=sim.executionTrace();
            if(trace&&trace->status()==ExecutionTrace::Stop::Recording) {
                line(loc.tr("markup.trace.watch",Args().str("property",trace->component()+"."+trace->field())
                            .str("entity",*markup::entityTarget(trace->entity().packed()))));
                if(ImGui::Button(loc.tr("markup.trace.stop").c_str())) {
                    sim.stopTracing();
                    message=loc.tr("markup.trace.stopped");
                }
            }
            if(ImGui::Button(loc.tr("markup.trace.pick").c_str())) {
                target=pick();
                message=target?"":loc.tr("markup.trace.missingPick");
            }
            if(target) {
                const auto e=Entity::fromPacked(target->packed);
                if(e.valid()&&sim.world().alive(e)) {
                    const auto match=target->projected?loc.tr("markup.trace.projection"):loc.tr("markup.trace.pixel");
                    ImGui::TextWrapped("%s   %s",markup::entityTarget(target->packed)->c_str(),match.c_str());
                    line(loc.tr("markup.trace.arm",Args().num("limit",ExecutionTrace::tickLimit)));
                    bool available=false;
                    for(const auto& f:sim.liveEditFields()) {
                        if(!f.read)continue;
                        available=true;
                        const auto label=f.component+"."+f.field;
                        if(ImGui::Button(label.c_str())) {
                            message=sim.traceField(e,f.component,f.field)
                                ?loc.tr("markup.trace.armed"):loc.tr("markup.trace.unreadable");
                        }
                    }
                    if(!available)line(loc.tr("markup.trace.noFields"));
                } else line(loc.tr("markup.trace.stale"));
            }
            if(!message.empty())line(message);
        }
        ImGui::EndChild();
    }
};

} // namespace nemi::client
