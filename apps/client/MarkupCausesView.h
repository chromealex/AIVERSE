#pragma once
#include "engine/i18n/Localization.h"
#include "engine/markup/MarkupRepro.h"
#include "engine/render/FlatWindow.h"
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

    static void line(render::FlatWindow& ui,const std::string& text) {
        ui.nextWide(wide(ui));
        ui.wrapped(text);
    }
    static float wide(const render::FlatWindow& ui) { return std::min(ui.fontSize()*28.f,ui.width()*.78f); }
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
    static void drawChain(render::FlatWindow& ui,const Report& report,const Report::Node& start,const Language& loc) {
        for(const auto& told:report.trail(start)) {
            if(told[0]=='=') { line(ui,told.substr(1));continue; }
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
            line(ui,loc.tr(words[0],a));
        }
    }

    static void drawHistory(render::FlatWindow& ui,const Report& report,const Language& loc) {
        line(ui,*markup::entityTarget(report.entity.packed())+"   "+report.component+"."+report.field);
        ui.lookOfText(ui.kDim);
        line(ui,loc.tr("markup.trace.range",Args().num("start",report.start).num("end",report.end)
                    .str("state",state(loc,report.status))));
        ui.lookOfText(0);
        if(report.evicted||report.gaps)
            line(ui,loc.tr("markup.trace.gaps",Args().num("evicted",report.evicted).num("gaps",report.gaps)));
        unsigned shown=0;
        for(auto it=report.nodes.rbegin();it!=report.nodes.rend();++it) {
            if(it->kind!=Kind::Change)continue;
            ui.push(int(it->id));
            const auto label=loc.tr("markup.trace.change",Args().num("tick",it->tick).num("id",it->id));
            if(ui.openTree(label,shown<2)) {
                line(ui,loc.tr("markup.trace.before",Args().str("value",report.value(it->before))));
                line(ui,loc.tr("markup.trace.after",Args().str("value",report.value(it->after))));
                ui.space();
                drawChain(ui,report,*it,loc);
                ui.closeTree();
            }
            ui.pop();++shown;
        }
        if(!shown)line(ui,loc.tr("markup.trace.empty"));
    }

    template<class Pick>
    void draw(render::FlatWindow& ui,Simulation& sim,const markup::ReproPoint& capture,const Language& loc,Pick&& pick) {
        if(!ui.header(loc.tr("markup.trace.title")))return;
        {
            if(capture.causes) {
                drawHistory(ui,*capture.causes,loc);
                line(ui,loc.tr("markup.trace.save"));
                ui.separator();
            }
            const auto* trace=sim.executionTrace();
            if(trace&&trace->status()==ExecutionTrace::Stop::Recording) {
                line(ui,loc.tr("markup.trace.watch",Args().str("property",trace->component()+"."+trace->field())
                            .str("entity",*markup::entityTarget(trace->entity().packed()))));
                if(ui.button(loc.tr("markup.trace.stop"))) {
                    sim.stopTracing();
                    message=loc.tr("markup.trace.stopped");
                }
            }
            if(ui.button(loc.tr("markup.trace.pick"))) {
                target=pick();
                message=target?"":loc.tr("markup.trace.missingPick");
            }
            if(target) {
                const auto e=Entity::fromPacked(target->packed);
                if(e.valid()&&sim.world().alive(e)) {
                    const auto match=target->projected?loc.tr("markup.trace.projection"):loc.tr("markup.trace.pixel");
                    line(ui,*markup::entityTarget(target->packed)+"   "+match);
                    line(ui,loc.tr("markup.trace.arm",Args().num("limit",ExecutionTrace::tickLimit)));
                    bool available=false;
                    for(const auto& f:sim.liveEditFields()) {
                        if(!f.read)continue;
                        available=true;
                        const auto label=f.component+"."+f.field;
                        if(ui.button(label)) {
                            message=sim.traceField(e,f.component,f.field)
                                ?loc.tr("markup.trace.armed"):loc.tr("markup.trace.unreadable");
                        }
                    }
                    if(!available)line(ui,loc.tr("markup.trace.noFields"));
                } else line(ui,loc.tr("markup.trace.stale"));
            }
            if(!message.empty())line(ui,message);
        }
    }
};

} // namespace nemi::client
