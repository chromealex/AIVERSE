#pragma once
// The weapons by name, ejected-shell visuals, and
// Schism plane-cutter query types for the 5-weapon interactive range armory.

#include "VividEnemyTypes.h"
#include "engine/render/Math3D.h"
#include <cstdint>

namespace nemi::demo::anatomy_fps {

enum class ArmoryWeaponKind : int {
    TacticalCarbine = 0, // [1] 5.56mm tactical rifle: 30-rd mag, neat holes, RMB ADS
    SpasBuckshot = 1,    // [2] SPAS-12 00 buckshot: 8-shell tube, real sliding pump forend
    SpasSlug = 2,        // [3] SPAS-12 heavy slug: deep cavities, limb sever, high impulse
    FragGrenade = 3,     // [4] M67 frag grenade: LMB throw, RMB short lob
    SchismSlicer = 4,    // [5] Schism plasma plane-cutter: LMB exact plane cut, RMB/Q/E/Wheel angle
    Count = 5
};

inline constexpr int kArmoryWeaponCount = static_cast<int>(ArmoryWeaponKind::Count);

inline ArmoryWeaponKind armoryWeaponFromLegacy(DemoWeaponKind legacy) noexcept {
    switch (legacy) {
        case DemoWeaponKind::TacticalCarbine: return ArmoryWeaponKind::TacticalCarbine;
        case DemoWeaponKind::SpasBuckshot:    return ArmoryWeaponKind::SpasBuckshot;
        case DemoWeaponKind::SpasSlug:        return ArmoryWeaponKind::SpasSlug;
        case DemoWeaponKind::FragGrenade:     return ArmoryWeaponKind::FragGrenade;
    }
    return ArmoryWeaponKind::SpasBuckshot;
}

inline DemoWeaponKind legacyWeaponFromArmory(ArmoryWeaponKind weapon) noexcept {
    switch (weapon) {
        case ArmoryWeaponKind::TacticalCarbine: return DemoWeaponKind::TacticalCarbine;
        case ArmoryWeaponKind::SpasBuckshot:    return DemoWeaponKind::SpasBuckshot;
        case ArmoryWeaponKind::SpasSlug:        return DemoWeaponKind::SpasSlug;
        case ArmoryWeaponKind::FragGrenade:     return DemoWeaponKind::FragGrenade;
        case ArmoryWeaponKind::SchismSlicer:
        case ArmoryWeaponKind::Count:           return DemoWeaponKind::SpasSlug;
    }
    return DemoWeaponKind::SpasBuckshot;
}

inline const char* armoryWeaponLabel(ArmoryWeaponKind w) noexcept {
    switch (w) {
        case ArmoryWeaponKind::TacticalCarbine: return "[1] 5.56 Carbine (Neat Holes)";
        case ArmoryWeaponKind::SpasBuckshot:    return "[2] SPAS-12 Buckshot";
        case ArmoryWeaponKind::SpasSlug:        return "[3] SPAS-12 Heavy Slug";
        case ArmoryWeaponKind::FragGrenade:     return "[4] M67 Frag Grenade";
        case ArmoryWeaponKind::SchismSlicer:    return "[5] Schism Plane-Cutter";
        case ArmoryWeaponKind::Count:           break;
    }
    return "SPAS-12";
}

inline const char* armoryWeaponShortName(ArmoryWeaponKind w) noexcept {
    switch (w) {
        case ArmoryWeaponKind::TacticalCarbine: return "5.56 Carbine";
        case ArmoryWeaponKind::SpasBuckshot:    return "SPAS Buckshot";
        case ArmoryWeaponKind::SpasSlug:        return "SPAS Slug";
        case ArmoryWeaponKind::FragGrenade:     return "M67 Grenade";
        case ArmoryWeaponKind::SchismSlicer:    return "Schism Slicer";
        case ArmoryWeaponKind::Count:           break;
    }
    return "SPAS-12";
}

struct ArmoryAudioCues {
    bool playPumpRack = false;
    bool playReloadShell = false;
    bool playMagReload = false;
    bool playPinPull = false;
    bool playSlicerRotate = false;
    bool playWeaponSwitch = false;
};

struct SlicerPlaneQuery {
    render::float3 origin{};
    render::float3 aimDir{0.0f, 0.0f, -1.0f};
    render::float3 planeNormal{0.0f, 1.0f, 0.0f}; // Unit normal of cut plane in world space
    render::float3 planeTangent{1.0f, 0.0f, 0.0f};
    float rollRad = 0.0f;                         // 0 = horizontal cut, pi/2 = vertical cut
    float maxRangeMeters = 18.0f;
    float impulseScale = 2.6f;
};

struct EjectedShellVisual {
    render::float3 pos{};
    render::float3 vel{};
    render::float3 rot{};
    render::float3 angVel{};
    float age = 0.0f;
    float maxAge = 2.6f;
    uint8_t shellKind = 0; // 0 = red 12ga buckshot, 1 = green 12ga slug, 2 = 5.56 brass casing
};

} // namespace nemi::demo::anatomy_fps
