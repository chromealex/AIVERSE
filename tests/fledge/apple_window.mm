// The window of macOS (engine/platform/apple/fledge/apple/mac.fdg): opened beyond all screens, given events of its own making, and what the program
// gets for them, with what AppKit then says of the window. The text is the one that the C++ of before 6.0.0 gave. `--print` shows it.
#include "engine/gfx/Gfx.h"
#include "engine/platform/GraphicsSettings.h"
#include "engine/platform/PlatformCommon.h"
#include "engine/platform/SystemSpeech.h"
#include "engine/platform/Gamepad.h"

#import <Cocoa/Cocoa.h>
#import <QuartzCore/CAMetalLayer.h>
#import <objc/runtime.h>

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

using namespace nemi;
using namespace nemi::platform;

namespace {
int g_events = 0;   // how many events with a Witness there are
}
@interface Witness : NSObject
@end
@implementation Witness
- (instancetype)init {
    ++g_events;
    return [super init];
}
- (void)dealloc { --g_events; }
@end

namespace {
std::string g_said;
bool g_print = false;

void say(const char* form, ...) {
    char line[400];
    va_list a;
    va_start(a, form);
    std::vsnprintf(line, sizeof line, form, a);
    va_end(a);
    g_said += line;
    g_said += '\n';
}

NSEvent* mouse(NSEventType type, double x, double y, NSEventModifierFlags mods) {
    return [NSEvent mouseEventWithType:type location:NSMakePoint(x, y) modifierFlags:mods timestamp:0 windowNumber:NSApp.windows.firstObject.windowNumber
                               context:nil eventNumber:0 clickCount:1 pressure:1];
}
NSEvent* key(NSEventType type, unsigned short code, NSString* text, NSEventModifierFlags mods, bool again = false) {
    return [NSEvent keyEventWithType:type location:NSZeroPoint modifierFlags:mods timestamp:0 windowNumber:NSApp.windows.firstObject.windowNumber
                             context:nil characters:text charactersIgnoringModifiers:text isARepeat:again keyCode:code];
}

void rect(const char* what, NSRect r) { say("%s %.1f %.1f", what, r.size.width, r.size.height); }

void window() {
    NSWindow* w = NSApp.windows.firstObject;
    NSView* v = w.contentView;
    say("window %s title '%s' style %lx behavior %lx key %d visible %d released %d moves %d", w.className.UTF8String, w.title.UTF8String,
        (unsigned long)w.styleMask, (unsigned long)w.collectionBehavior, int(w.canBecomeKeyWindow), int(w.visible), int(w.releasedWhenClosed),
        int(w.acceptsMouseMovedEvents));
    rect("frame", w.frame);
    say("least %.1f %.1f aspect %.1f %.1f", w.contentMinSize.width, w.contentMinSize.height, w.contentAspectRatio.width, w.contentAspectRatio.height);
    NSColor* c = [w.backgroundColor colorUsingColorSpace:NSColorSpace.sRGBColorSpace];
    say("color %.3f %.3f %.3f %.3f", c.redComponent, c.greenComponent, c.blueComponent, c.alphaComponent);
    bool beyond = true;
    for (NSScreen* s in NSScreen.screens) beyond = beyond && !NSIntersectsRect(s.frame, w.frame);
    say("beyond all screens %d", int(beyond));
    say("view %s layer %s areas %d flipped %d first %d redraw %ld", v.className.UTF8String, v.layer.className.UTF8String, int(v.trackingAreas.count),
        int(v.flipped), int(w.firstResponder == v), long(v.layerContentsRedrawPolicy));
    say("scale %d size %.1f %.1f pixels %d %d", int(((CAMetalLayer*)v.layer).contentsScale == w.backingScaleFactor), windowWidth(), windowHeight(),
        int(framebufferWidth() == int(windowWidth() * dpiScale())), int(framebufferHeight() == int(windowHeight() * dpiScale())));
    say("policy %ld menu %d '%s' last %d", long(NSApp.activationPolicy), int(NSApp.mainMenu.itemArray.count),
        NSApp.mainMenu.itemArray.firstObject.submenu.itemArray.firstObject.keyEquivalent.UTF8String,
        int([NSApp.delegate applicationShouldTerminateAfterLastWindowClosed:NSApp]));
}

void events() {
    NSView* v = NSApp.windows.firstObject.contentView;
    [v mouseDown:mouse(NSEventTypeLeftMouseDown, 10, 20, 0)];
    [v mouseDragged:mouse(NSEventTypeLeftMouseDragged, 11.5, 22.25, NSEventModifierFlagShift)];
    [v mouseUp:mouse(NSEventTypeLeftMouseUp, 12, 23, NSEventModifierFlagCommand | NSEventModifierFlagOption)];
    [v rightMouseDown:mouse(NSEventTypeRightMouseDown, 1, 2, NSEventModifierFlagControl)];
    [v rightMouseDragged:mouse(NSEventTypeRightMouseDragged, 3, 4, 0)];
    [v rightMouseUp:mouse(NSEventTypeRightMouseUp, 5, 6, 0)];
    [v otherMouseDown:mouse(NSEventTypeOtherMouseDown, 7, 8, 0)];
    [v otherMouseDragged:mouse(NSEventTypeOtherMouseDragged, 9, 10, 0)];
    [v otherMouseUp:mouse(NSEventTypeOtherMouseUp, 11, 12, 0)];
    [v mouseMoved:mouse(NSEventTypeMouseMoved, 100, 50, NSEventModifierFlagCapsLock)];
    CGEventRef line = CGEventCreateScrollWheelEvent(nullptr, kCGScrollEventUnitLine, 2, 3, -2), pixel = CGEventCreateScrollWheelEvent(nullptr, kCGScrollEventUnitPixel, 2, 30, 7);
    for (CGEventRef e : {line, pixel}) {
        CGEventSetFlags(e, kCGEventFlagMaskShift);
        CGEventSetLocation(e, CGPointZero);
        const size_t before = g_said.size();
        [v scrollWheel:[NSEvent eventWithCGEvent:e]];
        g_said.erase(std::min(g_said.size(), g_said.find(" at ", before)), g_said.find(" way ", before) - g_said.find(" at ", before));   // the place depends on the screen
        CFRelease(e);
    }
    [v keyDown:key(NSEventTypeKeyDown, 0, @"a", 0)];
    [v keyDown:key(NSEventTypeKeyDown, 0, @"a", 0, true)];
    [v keyUp:key(NSEventTypeKeyUp, 0, @"a", 0)];
    [v keyDown:key(NSEventTypeKeyDown, 1, @"\u0444\u00e9\U0001F600", NSEventModifierFlagShift)];
    [v keyDown:key(NSEventTypeKeyDown, 126, @"\uF700", NSEventModifierFlagFunction)];
    [v keyDown:key(NSEventTypeKeyDown, 53, @"\x1b", 0)];
    [v keyDown:key(NSEventTypeKeyDown, 51, @"\x7f", 0)];
    [v keyDown:key(NSEventTypeKeyDown, 12, @"q", NSEventModifierFlagCommand)];
    [v keyDown:key(NSEventTypeKeyDown, 200, @"z", 0)];
    const NSEventModifierFlags flags[] = {NSEventModifierFlagShift, NSEventModifierFlagControl, NSEventModifierFlagOption, NSEventModifierFlagCommand, NSEventModifierFlagCapsLock};
    for (unsigned short code : {56, 60, 59, 62, 58, 61, 55, 54, 57, 63})
        for (NSEventModifierFlags f : flags) [v flagsChanged:key(NSEventTypeFlagsChanged, code, @"", f)];
    [v flagsChanged:key(NSEventTypeFlagsChanged, 56, @"", 0)];
    [NSApp.windows.firstObject setContentSize:NSMakeSize(500, 400)];
    rect("content", v.frame);
    id<NSWindowDelegate> d = NSApp.windows.firstObject.delegate;
    NSNotification* n = [NSNotification notificationWithName:@"test" object:nil];
    [d windowDidBecomeKey:n];
    [d windowDidResignKey:n];
    [d windowDidEnterFullScreen:n];
    say("full %d", int(isFullscreen()));
    [d windowDidExitFullScreen:n];
    say("full %d asks %d", int(isFullscreen()), int([d windowShouldClose:NSApp.windows.firstObject]));
    [NSApp.delegate application:NSApp openURLs:@[[NSURL fileURLWithPath:@"/one file.txt"], [NSURL URLWithString:@"https://example.com/x"], [NSURL fileURLWithPath:@"/\u0434\u0432\u0430"]]];
}

// Nothing may hold an event, or an object of a call that the program makes in its turn, after it: they come all the time.
void many() {
    static char name;
    NSView* v = NSApp.windows.firstObject.contentView;
    for (int i = 0; i < 100; i++) @autoreleasepool {
        NSEvent* e = i % 2 ? key(NSEventTypeKeyUp, 0, @"a", 0) : mouse(NSEventTypeMouseMoved, i, 50, 0);
        objc_setAssociatedObject(e, &name, [Witness new], OBJC_ASSOCIATION_RETAIN);
        const size_t before = g_said.size();
        if (i % 2) [v keyUp:e];
        else [v mouseMoved:e];
        g_said.resize(before);
    }
}

void small() {
    setTitle("Имя 2");
    say("title '%s'", NSApp.windows.firstObject.title.UTF8String);
    uint8_t px[8 * 4 * 4];
    for (size_t i = 0; i < sizeof px; i++) px[i] = uint8_t(i * 7);
    say("cursor %d %d %d", int(setCursorImage(px, 8, 4, 2, 3)), int(setCursorImage(px, 8, 4, 8, 3)), int(setCursorImage(px, 0, 4, 0, 0)));
    NSCursor* c = NSCursor.currentCursor;
    say("cursor %.0f %.0f at %.0f %.0f", c.image.size.width, c.image.size.height, c.hotSpot.x, c.hotSpot.y);
    NSBitmapImageRep* rep = (NSBitmapImageRep*)c.image.representations.firstObject;
    say("cursor pixels %d", int([rep isKindOfClass:NSBitmapImageRep.class] && std::memcmp(rep.bitmapData, px, sizeof px) == 0));
    say("cursor %d arrow %d", int(setCursorImage(nullptr, 0, 0, 0, 0)), int(NSCursor.currentCursor == NSCursor.arrowCursor));
    say("links %d %d", int(openUrl("file:///etc/hosts")), int(openUrl("")));
    say("speech %d %d", int(systemSpeechAvailable()), int(systemSpeak("", "en", true)));
    say("lock %d", int(pointerLocked()));
    say("content '%s' folder %d", contentRoot().c_str(), int(platform::detail::state().userDir.ends_with("/Application Support/Test")));
    pollGamepads();
}

void event(const Event& e) {
    say("event %d at %.2f %.2f way %.2f %.2f wheel %.2f %.2f button %d key %d mods %d repeat %d letter %x touch %lld file '%s'", int(e.type), e.x, e.y, e.deltaX, e.deltaY,
        e.wheelX, e.wheelY, e.button, int(e.key), e.mods, int(e.repeat), unsigned(e.codepoint), (long long)e.touchId, e.path.c_str());
}
} // namespace

int nemiMain(int argc, char** argv) {
    g_print = argc > 1 && std::strcmp(argv[1], "--print") == 0;
    setenv("NEMI_BACKGROUND", "1", 1);
    unsetenv("NEMI_CONTENT");
    AppConfig cfg;
    cfg.title = "Test";
    static int frame = 0;
    AppCallbacks cb;
    cb.configure = [](AppConfig& c) { c.width = 640, c.height = 360, c.minWidth = 100, c.minHeight = 50, c.keepAspect = true; c.clearColor[0] = 0.25f; };
    cb.init = [](gfx::Device& d) { say("device %d", int(d.info().name.empty())); };
    cb.event = event;
    cb.frame = [](gfx::Device& d, double dt) {
        gfx::PassDesc pass{};
        d.beginPass(pass);
        d.endPass();
        switch (++frame) {
        case 2: say("step %d", int(dt > 0 && dt <= 0.1)); window(); events(); break;
        case 3: many(); break;
        case 4: say("events left %d", g_events), small(); break;
        case 6: platform::detail::state().quit = true; break;
        default:;
        }
    };
    cb.shutdown = [] {
        say("end %d", frame);
        if (g_print) { std::fputs(g_said.c_str(), stdout); return; }
        uint64_t sum = 14695981039346656037ull;
        for (const char c : g_said) sum = (sum ^ uint8_t(c)) * 1099511628211ull;
        constexpr uint64_t kSum = 0x58a1dea6a4551497;
        std::printf("window of macOS: %016llx %s\n", (unsigned long long)sum, sum == kSum ? "ok" : "is not the one of before");
        std::fflush(stdout);
        if (sum != kSum) std::_Exit(1);
    };
    return run(cfg, std::move(cb));
}
