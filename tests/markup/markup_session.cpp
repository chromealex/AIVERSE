#include "engine/markup/MarkupSession.h"
#include "engine/markup/MarkupImage.h"
#include "engine/render/CameraPng.h"
#include <cstdlib>
#include <limits>
#include <iostream>

using namespace aiverse::markup;
static void check(bool result) {
    if (!result) { std::cerr << "MARKUP invariant failed\n"; std::abort(); }
}
int main() {
    const FrameKey a{1, 42, 1920, 1080}, b{2, 42, 1920, 1080};
    const auto p = imagePoint({100, 50, 800, 450}, 500, 275);
    check(p && *p == Point{.5f, .5f});
    check(!imagePoint({100, 50, 800, 450}, 99, 275));
    check(!imagePoint({0, 0, 0, 450}, 0, 0));
    const float nan = std::numeric_limits<float>::quiet_NaN();
    check(!validPoint({nan, .5f}));

    using A = PauseGate::Action;
    PauseGate gate;
    check(gate.enter(1, false, false) == A::Rejected); // remote session
    check(gate.enter(1, true, false) == A::Pause);
    check(gate.blocksGameplayInput() && !gate.canDraw(1, true));
    check(!gate.frameReady(a, true)); // no pause acknowledgement yet
    check(gate.pauseConfirmed(2, true) == A::Rejected);
    check(gate.pauseConfirmed(1, false) == A::Rejected);
    check(gate.pauseConfirmed(1, true) == A::Capture);
    check(!gate.frameReady(b, true) && !gate.frameReady(a, false));
    check(gate.frameReady(a, true) && gate.canDraw(1, true));
    check(!gate.canDraw(1, false) && !gate.canDraw(2, true));
    check(gate.leave(1, true) == A::Resume);
    check(!gate.resumeConfirmed(1, true));
    check(gate.resumeConfirmed(1, false) && !gate.blocksGameplayInput());
    check(gate.enter(1, true, true) == A::Capture); // preexisting pause
    check(gate.frameReady(a, true));
    check(gate.leave(1, true) == A::None);
    check(gate.enter(1, true, false) == A::Pause);
    check(gate.leave(1, false) == A::Rejected); // outstanding pause request
    check(gate.pauseRejected(1));
    check(gate.enter(1, true, false) == A::Pause);
    gate.runtimeReplaced();
    check(gate.leave(1, true) == A::Rejected && !gate.blocksGameplayInput());

    Session s;
    check(!s.beginFrame({}));
    check(s.beginFrame(a));
    check(!s.beginStroke(b, Tool::Pen, {0, 0}));
    check(!s.beginStroke(a, static_cast<Tool>(255), {0, 0}));
    check(!s.beginStroke(a, Tool::Pen, {nan, 0}));
    check(s.beginStroke(a, Tool::Ellipse, {.2f, .2f}));
    check(s.appendPoint(a, {.3f, .3f}));
    check(s.appendPoint(a, {.8f, .7f}));
    check(!s.snapshot(a));
    check(s.finishStroke(a));
    check(s.strokes().size() == 1 && s.strokes()[0].points.size() == 2);
    const auto box = bounds(s.strokes()[0]);
    check(box && box->right == .8f && box->bottom == .7f);
    check(s.setComment(a, "  "));
    check(!s.snapshot(a));
    check(s.setComment(a, "Fix shoreline"));
    check(!s.setComment(a, std::string(Session::MaxCommentBytes + 1, 'x')));
    auto packet = s.snapshot(a);
    check(packet && packet->comment == "Fix shoreline");
    const auto copied = agentClipboardText(*packet, {a, 123, std::string(40, 'a')});
    check(copied && copied->find("Fix shoreline") != std::string::npos);
    check(copied->find("Tick: 123") != std::string::npos);
    check(copied->find("Region 1 (ellipse)") != std::string::npos);
    check(!agentClipboardText(*packet, {b, 123, {}}));
    check(!agentClipboardText(*packet, {a, {}, "invalid"}));
    check(agentClipboardText(*packet, {a, {}, {}})->find("Tick: unknown") != std::string::npos);
    check(s.beginFrame(a) && s.strokes().size() == 1);
    check(s.undo(a) && !s.snapshot(a));
    check(packet->strokes.size() == 1);
    check(s.beginStroke(a, Tool::Pen, {0, 0}));
    check(!s.finishStroke(a));
    check(s.beginStroke(a, Tool::Arrow, {0, 0}));
    check(s.cancelStroke(a));
    check(s.beginStroke(a, Tool::Pen, {0, 0}));
    for (std::size_t i = 1; i < Session::MaxPoints; ++i)
        check(s.appendPoint(a, {float(i) / float(Session::MaxPoints), .5f}));
    check(!s.appendPoint(a, {1, 1}));
    check(s.finishStroke(a));
    for (std::size_t i = 1; i < Session::MaxStrokes; ++i) {
        check(s.beginStroke(a, Tool::Rectangle, {0, 0}));
        check(s.appendPoint(a, {1, 1}));
        check(s.finishStroke(a));
    }
    check(!s.beginStroke(a, Tool::Pen, {0, 0}));
    check(s.beginFrame(b));
    check(s.strokes().empty() && s.comment().empty() && !s.matches(a));
    check(!s.snapshot(a));
    s.invalidate();
    check(!s.matches(b));
    const FrameKey small{3, 5, 64, 32};
    const std::vector<std::uint8_t> pixels(64*32*4, 17);
    auto clean=attachmentImage(small,pixels,{},32);
    check(clean && clean->width==32 && clean->height==16);
    check(clean->rgba[0]==17 && clean->rgba[3]==255);
    const std::vector<Stroke> marks{{Tool::Pen,{{0,.5f},{1,.5f}}}};
    auto marked=attachmentImage(small,pixels,marks,64);
    check(marked && marked->rgba[(16*64+32)*4]==255);
    check(marked->rgba[0]==17 && pixels[0]==17 && pixels[(16*64+32)*4]==17);
    check(!attachmentImage(small,pixels,{{Tool::Arrow,{{0,0},{nan,1}}}}));
    check(!attachmentImage(small,std::span<const std::uint8_t>{},marks));
    for(auto tool:{Tool::Rectangle,Tool::Ellipse,Tool::Arrow})
        check(attachmentImage(small,pixels,{{tool,{{.2f,.2f},{.8f,.8f}}}}).has_value());
    std::vector<std::uint8_t> png;
    check(aiverse::render::cameraEncodePngRgba8(marked->width,marked->height,marked->rgba,png));
    check(png.size()>8 && png[0]==137 && png[1]==80 && png[2]==78 && png[3]==71);
    const auto mapped=agentClipboardText(*packet,{a,123,{},7});
    check(mapped && mapped->find("Map index: 7")!=std::string::npos);
    SceneContext scene;
    scene.serial=a.serial;
    scene.cameraEye={1,2,3};scene.cameraTarget={0,0,0};scene.fovY=.75f;
    scene.candidates={
        {(std::uint64_t(2)<<32)|42,{.5f,.5f},{1,0,2},7},
        {(std::uint64_t(3)<<32)|99,{.95f,.95f},{3,0,4},8}
    };
    check(validSceneContext(scene,a));
    const auto context=agentClipboardText(*packet,{a,123,{},7,&scene});
    check(context && context->find("index=42 generation=2")!=std::string::npos);
    check(context->find("index=99")==std::string::npos);
    check(context->find("Camera render-view eye=")!=std::string::npos);
    scene.serial=a.serial+1;
    const auto stale=agentClipboardText(*packet,{a,123,{},7,&scene});
    check(stale && stale->find("frame serial mismatch")!=std::string::npos);
    check(stale->find("index=42")==std::string::npos);
    scene.serial=a.serial;
    scene.candidates[0].screen.x=nan;
    check(!validSceneContext(scene,a));
    std::cout << "MARKUP session checks passed\n";
}
