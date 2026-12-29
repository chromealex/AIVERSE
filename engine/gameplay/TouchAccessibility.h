#pragma once
// touch-accessibility: touch controls and accessibility settings for the host input and UI layers (presentation side,
// float math; the simulation receives ordinary commands from InputFlow actions).
// - Touch: virtual sticks (fixed or floating, dead zone, radius), buttons with hit circles and hold/toggle mode,
//   gesture recognition (tap, double tap, long press, swipe with direction, pinch zoom, two-finger rotate, pan) from
//   raw touch points with ids. Output: stick vectors, button states and gesture events per frame.
// - Accessibility: colour-blind simulation/compensation matrices (protanopia, deuteranopia, tritanopia), text and UI
//   scale, subtitle style, reduced motion (camera shake / flash scale), hold-to-toggle, aim assist strength, and an
//   input remap table with conflict detection. validate() names the first invalid field.
#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <vector>
namespace nemi::lib::gameplay::touch {
struct Touch {int64_t id=0;float x=0,y=0;bool down=true;};                        // screen pixels; down=false on release frame
struct Stick {std::string action;float centerX=0,centerY=0,radius=80,deadZone=0.15f;bool floating=true;float areaX0=0,areaY0=0,areaX1=0,areaY1=0;};   // area: where a floating stick may start
struct Button {std::string action;float x=0,y=0,radius=48;bool toggle=false;};
struct Layout {std::vector<Stick> sticks;std::vector<Button> buttons;float doubleTapSeconds=0.3f,longPressSeconds=0.5f,swipeDistance=80,tapSlop=12;};
enum class GestureKind:uint8_t {Tap,DoubleTap,LongPress,Swipe,Pinch,Rotate,Pan};
struct Gesture {GestureKind kind{};float x=0,y=0,dx=0,dy=0,scale=1,angle=0;};
struct StickValue {std::string action;float x=0,y=0;bool active=false;float centerX=0,centerY=0;};   // centre: where it stands now
struct ButtonValue {std::string action;bool held=false,pressed=false,released=false;};
struct TouchFrame {std::vector<StickValue> sticks;std::vector<ButtonValue> buttons;std::vector<Gesture> gestures;};
// owner: stick/button index, -1 for a free finger. The fields stand as Fledge has them (TouchTrack).
struct Tracked {int64_t id=0;float startX=0,startY=0,x=0,y=0,start=0;int button=-1,stick=-1;bool longFired=false;};
struct TouchState {std::vector<Tracked> touches;                          // in the order of their ids
    std::vector<uint8_t> marks;                                            // two for each button: switched on, held in the last frame
    float now[6]={0,-10,0,0,0,0};};                                        // time, last tap (time, x, y), start of pinch and rotate
// The rules are in engine/fledge/touch_screen.fdg.
TouchFrame updateTouch(const Layout& l,TouchState& s,std::span<const Touch> touches,float dt);
}
namespace nemi::lib::gameplay::accessibility {
enum class ColorVision:uint8_t {Normal,Protanopia,Deuteranopia,Tritanopia};
using Mat3=std::array<float,9>;
// Simulation matrices (linear RGB, Machado et al. 2009, severity 1.0).
Mat3 simulationMatrix(ColorVision v);
// Daltonize: shift the colour error the viewer cannot see into channels they can (strength 0..1).
std::array<float,3> compensate(ColorVision v,std::array<float,3> rgb,float strength=1);
struct SubtitleStyle {bool enabled=true,speakerNames=true,background=true;float scale=1,backgroundOpacity=0.6f;};
struct Settings {ColorVision colorVision=ColorVision::Normal;float colorStrength=1,textScale=1,uiScale=1,cameraShake=1,flashIntensity=1,aimAssist=0;
    bool reducedMotion=false,holdToToggle=false,monoAudio=false;SubtitleStyle subtitles{};std::map<std::string,std::vector<std::string>> bindings;};   // action -> keys/buttons
// The rules are in engine/fledge/player_access.fdg. Gives the first invalid field.
std::optional<std::string> validate(const Settings& s);
// Keys bound to more than one action: (key, actions) in key order.
std::vector<std::pair<std::string,std::vector<std::string>>> bindingConflicts(const Settings& s);
bool rebind(Settings& s,const std::string& action,std::size_t slot,const std::string& key);
// Effective camera shake / flash after reduced motion.
float shakeScale(const Settings& s);
float flashScale(const Settings& s);
}
