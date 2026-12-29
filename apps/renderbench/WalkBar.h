// Bottom control bar for renderbench --walk: a row of groups, each with a title, buttons (optional
// number-key shortcut) and at most one slider. Labels and actions are data supplied by the host;
// drawn with the engine's FlatWindow (engine UI font, Latin + Cyrillic).
// Input contract: while the mouse is released, clicks over the bar go to the bar and never capture the
// mouse-look; while mouse-look is captured, the bar is shown but only its keyboard shortcuts work.
#pragma once
#include "engine/render/FlatWindow.h"
#include "engine/platform/Platform.h"
#include <cmath>
#include <functional>
#include <string>
#include <vector>

namespace nemi::bench {
struct WalkBar {
    struct Button {
        std::string label;
        int key=0;                              // 1..9: number key (0: none)
        std::function<void()> press;
        std::function<bool()> active;           // highlighted when true (optional)
    };
    struct Slider {
        std::string label, format="%.2f";
        float min=0, max=1, value=0;
        std::function<void(float)> change;      // called on every change by the user
    };
    struct Group {
        std::string id, title;
        std::vector<Button> buttons;
        bool hasSlider=false; Slider slider;
        bool visible=true;
    };
    std::vector<Group> groups;
    std::string help;                           // one line under the controls
    std::string hint;                           // centre-screen prompt (e.g. "E — свет"), empty: none
    std::function<void()> extra;               // host widgets on their own row (e.g. the tree timeline)
    std::function<void()> overlay;             // host window drawn even without the bar (walk stats)
    bool crosshair=true;                        // small dot in the centre while mouse-look is captured
    bool hideWhenLocked=false;                  // recipe walk.hideBarWhenLocked: only the crosshair while looking
    render::FlatWindow ui;
    bool ready=false, shown=true;
    struct {float x0=0,y0=0,x1=0,y1=0;} panel;
    int64_t panelFinger=-1;

    bool init(gfx::Device& d,const std::string& fontPath) { ready=ui.init(d,fontPath.c_str(),17.0f);return ready; }
    void shutdown() { if(ready)ui.shutdown();ready=false; }
    Group& group(const std::string& id,const std::string& title) {
        for(auto& g:groups)if(g.id==id){g.title=title;return g;}
        groups.push_back({});groups.back().id=id;groups.back().title=title;return groups.back();
    }
    Group* find(const std::string& id) { for(auto& g:groups)if(g.id==id)return &g;return nullptr; }
    // Returns true when the event belongs to the bar (the host must not act on it).
    bool event(const platform::Event& e) {
        using platform::EventType;
        if(!ready||!shown)return false;
        if(e.type==EventType::KeyDown&&!e.repeat&&e.key>=platform::Key::Num1&&e.key<=platform::Key::Num9) {
            const int n=int(e.key)-int(platform::Key::Num0);
            for(auto& g:groups)if(g.visible)for(auto& b:g.buttons)if(b.key==n&&b.press){b.press();return true;}
        }
        const bool mouse=e.type==EventType::MouseMove||e.type==EventType::MouseDown||e.type==EventType::MouseUp||e.type==EventType::MouseWheel;
        const bool touch=e.type==EventType::TouchBegin||e.type==EventType::TouchMove||
                         e.type==EventType::TouchEnd||e.type==EventType::TouchCancel;
        if(touch) {
            if(e.type==EventType::TouchBegin) {
                if(panelFinger!=-1||e.x<panel.x0||e.x>panel.x1||e.y<panel.y0||e.y>panel.y1)return false;
                panelFinger=e.touchId;
            }
            if(e.touchId!=panelFinger)return false;
            ui.handleEvent(e);
            if(e.type==EventType::TouchEnd||e.type==EventType::TouchCancel)panelFinger=-1;
            return true;
        }
        if(e.type==EventType::FocusLost)panelFinger=-1;
        if(!mouse)return false;
        if(platform::pointerLocked())return false;   // mouse-look owns the pointer
        const bool wanted=ui.handleEvent(e);
        return wanted&&e.type!=EventType::MouseMove;
    }
    // Inside the open screen pass, after the post-processed scene.
    void draw() {
        if(!ready||(!shown&&!overlay))return;
        ui.newFrame();
        const float W=ui.width(),H=ui.height();
        const bool locked=platform::pointerLocked();
        const bool bar=shown&&!(locked&&hideWhenLocked);
        if(!bar)panel={};   // hidden: no panel area takes pointer events
        if(bar) {
            ui.nextPlace(W*.5f,H-10-platform::safeAreaInsets().bottom,false,.5f,1);
            ui.nextAlpha(locked?.35f:.6f);
            ui.begin("##walkbar",ui.Fits|ui.Plain|ui.Still|(locked?int(ui.Looks):0));
            bool first=true;
            auto next=[&]{if(!first)ui.sameLine();first=false;};   // one row of items
            for(auto& g:groups) {
                if(!g.visible)continue;
                if(platform::isTouchDevice()) {
                    if(g.id!="quality" && g.id!="time")continue;
                    first=true;
                } else if(!first){ui.sameLine();ui.dim("|");}
                ui.push(g.id);
                if(!g.title.empty()){next();ui.beside(g.title);}
                for(size_t i=0;i<g.buttons.size();++i) {
                    auto& b=g.buttons[i];
                    const bool on=b.active&&b.active();
                    next();
                    const std::string text=b.key>0?b.label+"  ["+std::to_string(b.key)+"]":b.label;
                    ui.push(int(i));
                    if(ui.button(text,on?0xFFFA870F:0)&&b.press)b.press();
                    ui.pop();
                }
                if(g.hasSlider) {
                    auto& s=g.slider;
                    if(!s.label.empty()){next();ui.beside(s.label);}
                    next();ui.nextWide(220);
                    if(ui.slider("##slider",&s.value,s.min,s.max,s.format.c_str())&&s.change)s.change(s.value);
                }
                ui.pop();
            }
            if(extra&&!platform::isTouchDevice())extra();
            if(!platform::isTouchDevice()&&!help.empty())ui.dim(help);
            const auto r=ui.room();
            panel={r.x,r.y,r.x+r.windowWide,r.y+r.windowHigh};
            ui.end();
        }
        if(shown&&locked&&crosshair)ui.disc(W*.5f,H*.5f,2.5f,render::rgba(255,255,255,170));
        if(shown&&!hint.empty()) {
            ui.openPanel(std::floor((W-ui.textSize(ui.fontSize(),hint).x)*.5f-8),H*.5f+28,.55f);
            ui.row(hint);
            ui.closePanel();
        }
        if(overlay)overlay();
        ui.render();
    }
};
}
