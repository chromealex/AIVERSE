// macOS / iOS: gamepad haptics through GameController (GCController.haptics, macOS 11 / iOS 14) with one
// Core Haptics engine per handle (left = low motor, right = high motor; one default engine when a pad has
// no handle localities), each running a looping continuous player whose intensity follows the mix. The
// iPhone's own Taptic Engine (iOS, CHHapticEngine.capabilitiesForHardware) plays phone waveforms as
// continuous events with intensity and sharpness. Compiled with ARC. Engines that fail to start (pads
// without actuators, a Mac without haptics) leave that device out; nothing throws.
#include "engine/platform/Haptics.h"

#import <CoreHaptics/CoreHaptics.h>
#import <Foundation/Foundation.h>
#import <GameController/GameController.h>
#include <TargetConditionals.h>

#include <algorithm>
#include <cmath>

namespace aiverse::platform::haptics::detail {
namespace {

API_AVAILABLE(macos(11.0), ios(14.0))
CHHapticEngine* startEngine(CHHapticEngine* engine) {
    if (!engine) return nil;
    engine.playsHapticsOnly = YES;
    engine.autoShutdownEnabled = NO;
    NSError* err = nil;
    if (![engine startAndReturnError:&err]) return nil;
    return engine;
}

// A continuous event long enough to loop seamlessly; its intensity is driven by the dynamic parameter.
API_AVAILABLE(macos(11.0), ios(14.0))
id<CHHapticAdvancedPatternPlayer> loopPlayer(CHHapticEngine* engine) {
    if (!engine) return nil;
    NSError* err = nil;
    CHHapticEventParameter* i = [[CHHapticEventParameter alloc] initWithParameterID:CHHapticEventParameterIDHapticIntensity value:1.0f];
    CHHapticEventParameter* s = [[CHHapticEventParameter alloc] initWithParameterID:CHHapticEventParameterIDHapticSharpness value:0.5f];
    CHHapticEvent* e = [[CHHapticEvent alloc] initWithEventType:CHHapticEventTypeHapticContinuous parameters:@[i, s] relativeTime:0 duration:30];
    CHHapticPattern* p = [[CHHapticPattern alloc] initWithEvents:@[e] parameters:@[] error:&err];
    if (!p) return nil;
    id<CHHapticAdvancedPatternPlayer> player = [engine createAdvancedPlayerWithPattern:p error:&err];
    if (player) player.loopEnabled = YES;
    return player;
}

struct Motor {
    id engine = nil;            // CHHapticEngine
    id player = nil;            // id<CHHapticAdvancedPatternPlayer>
    bool running = false;
    float level = 0;
};

struct Pad {
    __weak GCController* controller = nil;
    Motor low, high;             // high.engine nil: one engine (low) for both motors
    bool tried = false, ok = false;
};
Pad g_pads[kMaxGamepadDevices];

API_AVAILABLE(macos(11.0), ios(14.0))
void setMotor(Motor& m, float level) {
    id<CHHapticAdvancedPatternPlayer> player = m.player;
    if (!player || std::fabs(level - m.level) < 0.005f) return;
    m.level = level;
    NSError* err = nil;
    if (level <= 0) {
        if (m.running) [player stopAtTime:CHHapticTimeImmediate error:&err];
        m.running = false;
        return;
    }
    CHHapticDynamicParameter* p = [[CHHapticDynamicParameter alloc] initWithParameterID:CHHapticDynamicParameterIDHapticIntensityControl value:level relativeTime:0];
    if (!m.running) {
        m.running = [player startAtTime:CHHapticTimeImmediate error:&err];
        if (!m.running) {   // the engine stopped (pad slept): restart it once
            [m.engine startAndReturnError:nil];
            m.running = [player startAtTime:CHHapticTimeImmediate error:&err];
        }
    }
    if (m.running) [player sendParameters:@[p] atTime:CHHapticTimeImmediate error:&err];
}

API_AVAILABLE(macos(11.0), ios(14.0))
bool openPad(Pad& pad, GCController* c) {
    pad = Pad{};
    pad.controller = c;
    pad.tried = true;
    GCDeviceHaptics* h = c.haptics;
    if (!h) return false;
    if ([h.supportedLocalities containsObject:GCHapticsLocalityLeftHandle] && [h.supportedLocalities containsObject:GCHapticsLocalityRightHandle]) {
        pad.low.engine = startEngine([h createEngineWithLocality:GCHapticsLocalityLeftHandle]);
        pad.high.engine = startEngine([h createEngineWithLocality:GCHapticsLocalityRightHandle]);
    }
    if (!pad.low.engine || !pad.high.engine) {
        pad.low.engine = startEngine([h createEngineWithLocality:GCHapticsLocalityDefault]);
        pad.high.engine = nil;
    }
    pad.low.player = loopPlayer(pad.low.engine);
    if (pad.high.engine) pad.high.player = loopPlayer(pad.high.engine);
    pad.ok = pad.low.player != nil;
    return pad.ok;
}

Pad* pad(int slot) {
    if (@available(macOS 11.0, iOS 14.0, *)) {
        NSArray<GCController*>* list = GCController.controllers;
        if (slot < 0 || slot >= kMaxGamepadDevices) return nullptr;
        GCController* c = slot < int(list.count) && list[NSUInteger(slot)].extendedGamepad ? list[NSUInteger(slot)] : nil;
        Pad& p = g_pads[slot];
        if (!c) { if (p.tried) p = Pad{}; return nullptr; }
        if (p.controller != c || !p.tried) openPad(p, c);
        return p.ok ? &p : nullptr;
    }
    return nullptr;
}

#if TARGET_OS_IPHONE
id g_phone = nil;   // CHHapticEngine
int g_phoneState = -1;   // -1 unknown, 0 none, 1 ready

API_AVAILABLE(ios(13.0))
CHHapticEngine* phone() {
    if (g_phoneState < 0) {
        g_phoneState = 0;
        if (CHHapticEngine.capabilitiesForHardware.supportsHaptics) {
            NSError* err = nil;
            CHHapticEngine* e = [[CHHapticEngine alloc] initAndReturnError:&err];
            if (e) {
                e.playsHapticsOnly = YES;
                __weak CHHapticEngine* weak = e;
                e.resetHandler = ^{ [weak startAndReturnError:nil]; };
                if ([e startAndReturnError:&err]) { g_phone = e; g_phoneState = 1; }
            }
        }
    }
    return g_phone;
}
#endif

int devices(DeviceInfo* out, int max) {
    int n = 0;
    @autoreleasepool {
        for (int i = 0; i < kMaxGamepadDevices && n < max; i++) {
            Pad* p = pad(i);
            if (!p) continue;
            const char* vendor = p->controller.vendorName.UTF8String;
            out[n].index = i; out[n].kind = DeviceKind::Gamepad; out[n].name = vendor ? vendor : "Gamepad";
            if (@available(macOS 11.0, iOS 14.0, *)) out[n].dualMotor = p->high.engine != nil;
            out[n].amplitude = true;
            n++;
        }
#if TARGET_OS_IPHONE
        if (@available(iOS 13.0, *))
            if (n < max && phone()) {
                out[n].index = kPhoneDevice; out[n].kind = DeviceKind::Phone; out[n].name = "Taptic Engine"; out[n].dualMotor = false; out[n].amplitude = true;
                n++;
            }
#endif
    }
    return n;
}

void motors(int device, float low, float high) {
    if (device < 0 || device >= kMaxGamepadDevices) return;
    if (@available(macOS 11.0, iOS 14.0, *)) {
        @autoreleasepool {
            Pad* p = pad(device);
            if (!p) return;
            low = std::clamp(low, 0.f, 1.f);
            high = std::clamp(high, 0.f, 1.f);
            if (p->high.engine) { setMotor(p->low, low); setMotor(p->high, high); }
            else setMotor(p->low, std::max(low, high));
        }
    }
}

void pattern(int device, const Pattern& pat) {
    if (device != kPhoneDevice || pat.ms.empty()) return;
#if TARGET_OS_IPHONE
    if (@available(iOS 13.0, *)) {
        @autoreleasepool {
            CHHapticEngine* e = phone();
            if (!e) return;
            NSMutableArray<CHHapticEvent*>* events = [NSMutableArray array];
            double at = 0;
            for (size_t k = 0; k < pat.ms.size(); ++k) {
                const double len = pat.ms[k] / 1000.0;
                if (pat.amplitude[k] > 0) {
                    CHHapticEventParameter* i = [[CHHapticEventParameter alloc] initWithParameterID:CHHapticEventParameterIDHapticIntensity value:pat.amplitude[k] / 255.0f];
                    CHHapticEventParameter* s = [[CHHapticEventParameter alloc] initWithParameterID:CHHapticEventParameterIDHapticSharpness value:pat.sharpness[k] / 255.0f];
                    [events addObject:[[CHHapticEvent alloc] initWithEventType:CHHapticEventTypeHapticContinuous parameters:@[i, s] relativeTime:at duration:len]];
                }
                at += len;
            }
            if (events.count == 0) return;
            NSError* err = nil;
            CHHapticPattern* p = [[CHHapticPattern alloc] initWithEvents:events parameters:@[] error:&err];
            id<CHHapticPatternPlayer> player = p ? [e createPlayerWithPattern:p error:&err] : nil;
            if (player) [player startAtTime:CHHapticTimeImmediate error:&err];
        }
    }
#else
    (void)pat;
#endif
}

void stop(int device) {
    if (device >= 0 && device < kMaxGamepadDevices) motors(device, 0, 0);
#if TARGET_OS_IPHONE
    if (device == kPhoneDevice)
        if (@available(iOS 13.0, *))
            if (g_phone) [g_phone stopWithCompletionHandler:nil];
#endif
}
} // namespace

const Backend& platformBackend() {
    static const Backend b{"corehaptics", devices, motors, pattern, stop};
    return b;
}
} // namespace aiverse::platform::haptics::detail
