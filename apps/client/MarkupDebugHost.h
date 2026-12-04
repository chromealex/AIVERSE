#pragma once
// Standalone development-build adapter. The engine model is independent of
// the game host; callers supply the existing local pause authority.
#if !defined(NDEBUG)
#include "engine/markup/MarkupSession.h"
#include "engine/markup/MarkupImage.h"
#include "engine/markup/MarkupPixelPicking.h"
#include "engine/markup/MarkupOpaqueCapture.h"
#include "engine/render/CameraPng.h"
#include <filesystem>
#include <fstream>
#include "engine/render/ImGuiLayer.h"
#include "engine/platform/Platform.h"
#include "imgui.h"
#include <array>
#include <chrono>
#include <cstdlib>
#include <cstdio>
#include <functional>
#include <memory>
#include <mutex>

namespace aiverse::client {
class MarkupDebugHost {
public:
    struct Authority {
        std::function<bool()> controllable, paused;
        std::function<bool(bool)> setPaused;
        std::function<std::optional<std::uint64_t>()> tick;
        std::function<void()> clearInput, restoreInput;
        std::function<std::optional<std::uint64_t>()> mapIndex{};
        std::function<std::optional<markup::SceneContext>()> takeSceneContext{};
        std::function<markup::OpaqueMetadataReadback::Ptr()> takeOpaqueContext{};
    };
    void bind(Authority a) { authority_=std::move(a); }
    // Optional real renderer evidence, delivered on the UI/render owner.
    // Native opaque replay results remain explicitly limited to opaque depth.
    bool acceptPixelOwnership(markup::PixelOwnership map) {
        if(!gate_.canDraw(epoch_,authority_.paused()) || !session_.matches(map.frame) ||
           !markup::validPixelOwnership(map,key_)) return false;
        pixelOwnership_=std::move(map);return true;
    }
    std::uint64_t captureEpoch() const noexcept {return epoch_;}
    bool wantsCapture() const noexcept {
        return gate_.phase()==markup::PauseGate::Phase::AwaitFrame && !shot_;
    }

    bool event(const platform::Event& e) {
        using E=platform::EventType;
        const bool toggle=e.type==E::KeyDown && e.key==platform::Key::F9 && !e.repeat;
        if (!gate_.blocksGameplayInput()) {
            const bool touch=e.type==E::TouchBegin && platform::isTouchDevice() &&
                touchButtonVisible() && containsTouchButton(e.x,e.y);
            if (!toggle && !touch) return false;
            enter();
            return true;
        }
        if (toggle || (e.type==E::KeyDown && e.key==platform::Key::Escape && !e.repeat)) {
            leave(); return true;
        }
        if (e.type==E::FocusLost) {focused_=false;if (key_.valid()) session_.cancelStroke(key_);}
        if (e.type==E::FocusGained) focused_=true;
        if (initialized_) {ContextScope scope;layer_.handleEvent(e);}
        // Keep gameplay pointer, keyboard, touch and text events isolated.
        return e.type!=E::QuitRequested && e.type!=E::OpenFile;
    }

    // Return true when the frozen image replaces normal gameplay rendering.
    // Called inside the platform frame but before any render pass.
    bool frame(gfx::Device& dev, double dt) {
        if (!gate_.blocksGameplayInput()) {
            if (texture_.valid() && cleanupPending_) {
                cleanupPending_=false;
                if (dev.waitForResourceIdle()) {dev.destroyTexture(texture_);texture_={};}
                else std::fputs("[markup] GPU retirement unavailable; retry after next activation\n",stderr);
            }
            return false;
        }
        ContextScope scope;
        if (!authority_.controllable() || !authority_.paused()) {
            leave(); return false;
        }
        if (gate_.phase()==markup::PauseGate::Phase::AwaitFrame) {
            if (shot_) {
                std::vector<std::uint8_t> pixels;
                markup::FrameKey ready;
                bool done=false;
                {
                    std::lock_guard lock(shot_->mutex);
                    done=shot_->done; ready=shot_->frame;
                    if (done) pixels=std::move(shot_->pixels);
                }
                if (done) {
                    shot_.reset();
                    if (!ready.valid() || pixels.size()!=std::size_t(ready.width)*ready.height*4 ||
                        !gate_.frameReady(ready,true)) { leave(); return false; }
                    // Capture is straight RGBA8; screenshot alpha is not UI coverage.
                    for (std::size_t i=3;i<pixels.size();i+=4) pixels[i]=255;
                    gfx::TextureDesc desc;
                    desc.width=int(ready.width);desc.height=int(ready.height);
                    desc.data=pixels.data();desc.label="MARKUP frozen frame";
                    texture_=dev.createTexture(desc);
                    if (!texture_.valid()) { leave(); return false; }
                    if (!ensureLayer(dev)) { leave(); return false; }
                    key_=ready;session_.beginFrame(key_);
                    if(sceneContext_ && !markup::validSceneContext(*sceneContext_,key_)) sceneContext_.reset();
                    original_=std::move(pixels);
                } else if (std::chrono::steady_clock::now()-requested_>std::chrono::seconds(5)) {
                    leave();return false;
                }
            }
        }
        if (!gate_.canDraw(epoch_,authority_.paused()) || !texture_.valid()) return false;
        if(opaqueReadback_&&opaqueReadback_->ready()) {
            if(auto map=opaqueReadback_->take(key_))acceptPixelOwnership(std::move(*map));
            opaqueReadback_.reset();
        } else if(opaqueReadback_&&std::chrono::steady_clock::now()-requested_>std::chrono::seconds(5)) {
            // Callback owns its result; dropping the UI reference never frees an in-flight texture.
            opaqueReadback_.reset();
        }
        layer_.newFrame(dt);
        draw();
        gfx::PassDesc pass;
        pass.clearColor[0]=.08f;pass.clearColor[1]=.08f;pass.clearColor[2]=.09f;
        dev.beginPass(pass);layer_.render();dev.endPass();
        return true;
    }

    // Schedule once after the paused game's ordinary render pass. Never
    // capture the MARKUP UI itself. Tagged serial is required.
    void afterGameFrame(gfx::Device& dev) {
        if (!gate_.blocksGameplayInput()) {
            if (touchButtonVisible()) drawTouchButton(dev);
            return;
        }
        if (gate_.phase()!=markup::PauseGate::Phase::AwaitFrame || shot_ ||
            !authority_.paused()) return;
        tick_=authority_.tick();
        sceneContext_=authority_.takeSceneContext ? authority_.takeSceneContext() : std::nullopt;
        opaqueReadback_=authority_.takeOpaqueContext ? authority_.takeOpaqueContext() : nullptr;
        mapIndex_=authority_.mapIndex ? authority_.mapIndex() : std::nullopt;
        auto shot=std::make_shared<Shot>();shot_=shot;
        requested_=std::chrono::steady_clock::now();
        const auto epoch=epoch_;
        dev.captureNextFrameTagged([shot,epoch](std::uint64_t serial,int w,int h,
                                             std::vector<std::uint8_t> rgba) {
            std::lock_guard lock(shot->mutex);
            if (w>0 && h>0 && w<=4096 && h<=4096 && serial &&
                rgba.size()==std::size_t(w)*std::size_t(h)*4) {
                shot->frame={epoch,serial,std::uint32_t(w),std::uint32_t(h)};
                shot->pixels=std::move(rgba);
            }
            shot->done=true;
        });
    }

     void shutdown(gfx::Device& dev) {
        shot_.reset();gate_.runtimeReplaced();session_.invalidate();pixelOwnership_.reset();opaqueReadback_.reset();
        if (dev.waitIdle()) {
            if (texture_.valid()) dev.destroyTexture(texture_);
            if (layerCreated_) layer_.shutdown();
        }
        texture_={};initialized_=false;layerCreated_=false;
    }

private:
    struct ContextScope {
        ImGuiContext* previous=ImGui::GetCurrentContext();
        ~ContextScope() {ImGui::SetCurrentContext(previous);}
    };
    bool ensureLayer(gfx::Device& dev) {
        if (!layerCreated_) {layerCreated_=true;initialized_=layer_.init(dev);}
        return initialized_;
    }
    bool touchButtonVisible() const {
        return platform::isTouchDevice() && authority_.controllable &&
            authority_.controllable() && !std::getenv("AIVERSE_SCREENSHOT") &&
            !std::getenv("AIVERSE_EXIT_AFTER_FRAMES");
    }
    static markup::ViewRect touchButtonRect() {
        const auto insets=platform::safeAreaInsets();
        return {std::max(0.f,platform::windowWidth()-insets.right-120.f),
                insets.top+8.f,112,42};
    }
    static bool containsTouchButton(float x,float y) {
        return markup::imagePoint(touchButtonRect(),x,y).has_value();
    }
    void drawTouchButton(gfx::Device& dev) {
        ContextScope scope;
        if (!ensureLayer(dev)) return;
        layer_.newFrame(1./60.);
        const auto r=touchButtonRect();
        const ImVec2 a(float(r.x),float(r.y)),b(float(r.x+r.width),float(r.y+r.height));
        auto* dl=ImGui::GetForegroundDrawList();
        dl->AddRectFilled(a,b,IM_COL32(32,32,36,225),6);
        const auto size=ImGui::CalcTextSize("MARKUP");
        dl->AddText(ImVec2(a.x+(float(r.width)-size.x)*.5f,
                          a.y+(float(r.height)-size.y)*.5f),IM_COL32_WHITE,"MARKUP");
        gfx::PassDesc pass;pass.clearColorEnabled=false;pass.clearDepthEnabled=false;
        dev.beginPass(pass);layer_.render();dev.endPass();
    }
    struct Shot {
        std::mutex mutex;
        bool done=false;
        markup::FrameKey frame;
        std::vector<std::uint8_t> pixels;
    };
    void enter() {
        // Do not compete for the single readback slot with screenshot harnesses.
        if (texture_.valid()) {cleanupPending_=true;return;}
        if (std::getenv("AIVERSE_SCREENSHOT") ||
            std::getenv("AIVERSE_EXIT_AFTER_FRAMES") || !authority_.controllable ||
            !authority_.controllable()) return;
        ++epoch_;
        auto action=gate_.enter(epoch_,true,authority_.paused());
        if (action==markup::PauseGate::Action::Pause) {
            if (!authority_.setPaused(true)) {gate_.pauseRejected(epoch_);return;}
            if (gate_.pauseConfirmed(epoch_,authority_.paused())!=markup::PauseGate::Action::Capture) {
                authority_.setPaused(false);gate_.runtimeReplaced();return;
            }
        }
        focused_=true;
        authority_.clearInput();
        platform::setPointerLock(false);
        comment_.fill(0);status_.clear();key_={};
        tool_=markup::Tool::Pen;
    }
    void leave() {
        if (!gate_.blocksGameplayInput()) return;
        const auto action=gate_.leave(epoch_,authority_.paused());
        if (action==markup::PauseGate::Action::Resume) {
            if (!authority_.setPaused(false) || !gate_.resumeConfirmed(epoch_,authority_.paused())) {
                // Do not silently resume another authority or claim success.
                gate_.runtimeReplaced();
            }
        } else if (action==markup::PauseGate::Action::Rejected) gate_.runtimeReplaced();
        if (textInput_) {platform::stopTextInput();textInput_=false;}
        authority_.clearInput();
        if (focused_ && authority_.restoreInput) authority_.restoreInput();
        shot_.reset();session_.invalidate();key_={};cleanupPending_=true;
        std::vector<std::uint8_t>().swap(original_);
        sceneContext_.reset();pixelOwnership_.reset();opaqueReadback_.reset();
    }
    std::optional<std::string> taskText(const markup::Annotation& a) const {
        auto text=markup::agentClipboardText(a,{key_,tick_,{},mapIndex_,sceneContext_?&*sceneContext_:nullptr});
        if(text && pixelOwnership_) {
            if(auto report=markup::pixelOwnershipReport(a,*pixelOwnership_)) {
                *text+="\nOpaque replay checked against main depth; transparency, HUD and equal-depth ownership are not certified.\n";
                *text+=*report;
            }
        }
        return text;
    }
    bool encodeImage(const std::vector<markup::Stroke>& strokes,std::vector<std::uint8_t>& png) const {
        auto image=markup::attachmentImage(key_,original_,strokes);
        return image && render::cameraEncodePngRgba8(image->width,image->height,image->rgba,png);
    }
    bool saveBundle(const markup::Annotation& a) {
        const auto text=taskText(a);
        std::vector<std::uint8_t> clean,marked;
        if (!text || !encodeImage({},clean) || !encodeImage(a.strokes,marked)) return false;
        namespace fs=std::filesystem;
        std::error_code ec;
        const auto root=fs::path(platform::userDataDir())/"markup";
        if (platform::userDataDir().empty()) return false;
        fs::create_directories(root,ec);if(ec)return false;
        const auto stamp=std::chrono::system_clock::now().time_since_epoch().count();
        const auto id=std::to_string(stamp)+"-"+std::to_string(epoch_);
        const auto temp=root/(id+".pending"),dest=root/id;
        if(!fs::create_directory(temp,ec)||ec)return false;
        auto write=[&](const char* name,const char* data,std::size_t n) {
            std::ofstream out(temp/name,std::ios::binary|std::ios::trunc);
            out.write(data,std::streamsize(n));out.close();return bool(out);
        };
        if(write("task.txt",text->data(),text->size()) &&
           write("original.png",reinterpret_cast<const char*>(clean.data()),clean.size()) &&
           write("marked.png",reinterpret_cast<const char*>(marked.data()),marked.size()) &&
           !fs::exists(dest,ec) && !ec) {
            fs::rename(temp,dest,ec);
            if(!ec){platform::syncUserData();status_="Saved: markup/"+id;return true;}
        }
        fs::remove_all(temp,ec);return false;
    }
    static void stroke(ImDrawList* dl,const markup::Stroke& s,ImVec2 origin,ImVec2 size) {
        if (s.points.empty()) return;
        const auto map=[&](markup::Point p){return ImVec2(origin.x+p.x*size.x,origin.y+p.y*size.y);};
        const auto a=map(s.points.front()),b=map(s.points.back());
        constexpr ImU32 color=IM_COL32(255,66,66,255);
        if (s.tool==markup::Tool::Pen) {
            for (std::size_t i=1;i<s.points.size();++i)
                dl->AddLine(map(s.points[i-1]),map(s.points[i]),color,3.f);
        } else if (s.tool==markup::Tool::Rectangle) {
            dl->AddRect(ImVec2(std::min(a.x,b.x),std::min(a.y,b.y)),
                        ImVec2(std::max(a.x,b.x),std::max(a.y,b.y)),color,0,0,3.f);
        } else if (s.tool==markup::Tool::Ellipse) {
            const ImVec2 center((a.x+b.x)*.5f,(a.y+b.y)*.5f);
            const float rx=std::abs(a.x-b.x)*.5f,ry=std::abs(a.y-b.y)*.5f;
            ImVec2 last(center.x+rx,center.y);
            for (int i=1;i<=48;++i) {
                const float t=6.283185307f*float(i)/48.f;
                const ImVec2 next(center.x+rx*std::cos(t),center.y+ry*std::sin(t));
                dl->AddLine(last,next,color,3.f);last=next;
            }
        } else {
            dl->AddLine(a,b,color,3.f);
            const float dx=b.x-a.x,dy=b.y-a.y,len=std::hypot(dx,dy);
            if (len>1.f) {
                const float ux=dx/len,uy=dy/len;
                dl->AddTriangleFilled(b,ImVec2(b.x-14*ux+6*uy,b.y-14*uy-6*ux),
                    ImVec2(b.x-14*ux-6*uy,b.y-14*uy+6*ux),color);
            }
        }
    }
    void draw() {
        const auto display=ImGui::GetIO().DisplaySize;
        ImGui::SetNextWindowPos(ImVec2(0,0));
        ImGui::SetNextWindowSize(display);
        ImGui::Begin("MARKUP##debug",nullptr,ImGuiWindowFlags_NoDecoration|
            ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoScrollbar);
        ImGui::TextUnformatted("MARKUP | PAUSED");
        ImGui::TextUnformatted(opaqueReadback_?"GPU opaque ownership: pending":
            pixelOwnership_?"GPU opaque ownership: available (not final colour)":
            "GPU opaque ownership: unavailable; projected candidates only");
        const auto avail=ImGui::GetContentRegionAvail();
        const float controls=platform::isTouchDevice()?260.f:205.f;
        const float h=std::max(1.f,avail.y-controls-platform::softKeyboardHeight());
        const float scale=std::max(0.001f,std::min(avail.x/float(key_.width),h/float(key_.height)));
        const ImVec2 size(float(key_.width)*scale,float(key_.height)*scale);
        const auto cursor=ImGui::GetCursorScreenPos();
        const ImVec2 origin(cursor.x+std::max(0.f,(avail.x-size.x)*.5f),cursor.y);
        ImGui::SetCursorScreenPos(origin);
        auto* dl=ImGui::GetWindowDrawList();
        dl->AddImage(ImTextureID(texture_.id),origin,ImVec2(origin.x+size.x,origin.y+size.y));
        ImGui::InvisibleButton("##markup-image",size);
        const auto mouse=ImGui::GetIO().MousePos;
        const auto p=markup::imagePoint({origin.x,origin.y,size.x,size.y},mouse.x,mouse.y);
        if (ImGui::IsItemActivated() && p) session_.beginStroke(key_,tool_,*p);
        if (session_.activeStroke()) {
            if (p) session_.appendPoint(key_,*p);
            if (!ImGui::IsMouseDown(0)) session_.finishStroke(key_);
        }
        for (const auto& s:session_.strokes()) stroke(dl,s,origin,size);
        if (session_.activeStroke()) stroke(dl,*session_.activeStroke(),origin,size);
        const auto toolButton=[&](const char* label,markup::Tool tool) {
            if (ImGui::RadioButton(label,tool_==tool)) tool_=tool;
            ImGui::SameLine();
        };
        toolButton("Pen",markup::Tool::Pen);toolButton("Box",markup::Tool::Rectangle);
        toolButton("Oval",markup::Tool::Ellipse);toolButton("Arrow",markup::Tool::Arrow);
        if (ImGui::Button("Undo")) session_.undo(key_);
        ImGui::InputTextMultiline("##comment",comment_.data(),comment_.size(),ImVec2(-1,55));
        const bool active=ImGui::IsItemActive();
        if (platform::isTouchDevice() && active!=textInput_) {
            if (active) {
                const auto p0=ImGui::GetItemRectMin(),p1=ImGui::GetItemRectMax();
                platform::startTextInput({p0.x,p0.y,p1.x-p0.x,p1.y-p0.y});
            } else platform::stopTextInput();
            textInput_=active;
        }
        session_.setComment(key_,comment_.data());
        if (ImGui::Button("Copy for agent")) {
            auto a=session_.snapshot(key_);
            if (a) {
                const auto text=taskText(*a);
                if (text) {platform::setClipboardText(*text);status_=std::string(platform::name())=="linux" ? "Linux clipboard may be process-local; external paste is not verified." : "Text copy requested. Paste in your chat."; }
            } else status_="Draw a region and enter a comment first.";
        }
        ImGui::SameLine();
        if (ImGui::Button("Copy image")) {
            std::vector<std::uint8_t> png;
            if (session_.strokes().empty() || session_.activeStroke()) status_="Finish a mark first.";
            else if (!encodeImage(session_.strokes(),png)) status_="Image encoding failed.";
            else if (platform::setClipboardPng(png)) status_="Image clipboard requested. Paste as an attachment.";
            else status_="Image clipboard unavailable; use Save bundle.";
        }
        if (ImGui::Button("Save bundle")) {
            auto a=session_.snapshot(key_);
            if (!a) status_="Draw a region and enter a comment first.";
            else if (!saveBundle(*a)) status_="Bundle export failed.";
        }
        ImGui::SameLine();const bool close=ImGui::Button("Close / resume");
        ImGui::TextWrapped("%s",status_.c_str());
        ImGui::End();
        if (close) leave();
    }
    Authority authority_;
    markup::PauseGate gate_;
    markup::Session session_;
    markup::FrameKey key_;
    markup::Tool tool_=markup::Tool::Pen;
    std::uint64_t epoch_=0;
    std::optional<std::uint64_t> tick_,mapIndex_;
    std::optional<markup::SceneContext> sceneContext_;
    std::optional<markup::PixelOwnership> pixelOwnership_;
    markup::OpaqueMetadataReadback::Ptr opaqueReadback_;
    std::vector<std::uint8_t> original_;
    std::shared_ptr<Shot> shot_;
    std::chrono::steady_clock::time_point requested_;
    gfx::TextureHandle texture_;
    render::ImGuiLayer layer_;
    bool initialized_=false,layerCreated_=false,textInput_=false,cleanupPending_=false,focused_=true;
    std::array<char,markup::Session::MaxCommentBytes+1> comment_{};
    std::string status_;
};
} // namespace aiverse::client
#endif
