#pragma once
// High-contrast HUD, 5-weapon tactical reticle (including rotating Schism Slicer cut-line),
// pause-only Demo Control Menu (5 weapons, 5 target/prop archetypes, Showcase Lineup, realism
// presets, gore/cutout tuning, 4 reaction modes), and polymorphic Zone Integrity Inspector.

#include "IRangeTarget.h"
#include "SofArenaLevel.h"
#include "SpasArmoryTypes.h"
#include "SpasAudioSystem.h"
#include "VividEnemyActor.h"
#include "engine/platform/Platform.h"
#include "engine/render/FlatWindow.h"
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::demo::anatomy_fps {

namespace hud_style {
constexpr float kMarginPx = 14.0f;
constexpr float kMenuWidthPx = 330.0f;
constexpr float kMenuButtonHalfWidthPx = 152.0f;
constexpr uint32_t kPanelBg = 0x1C140F;   // blue, green, red
} // namespace hud_style

struct SpasHudState {
    bool gameplayActive = false;
    bool infiniteAmmo = false;
    bool showHitboxes = false;
    bool slowMo = false;
    DemoGoreSettings gore{};
    int selectedArchetype = -1;
    EnemyBehaviorMode enemyBehavior = EnemyBehaviorMode::StandTarget;
    YardAtmosphere atmosphere = YardAtmosphere::Daylight;
    int shells = 0;
    bool reloading = false;
    bool realActorsActive = false;
    bool realMocapActive = false;
    bool realWeaponModel = false;
    std::size_t enemyCount = 0;
    std::size_t pieceCount = 0;
    std::size_t poolCount = 0;
    const std::string* lastHitSummary = nullptr;
    const lib::mechanics::AnatomyProfileDef* activeProfile = nullptr;
    const VividEnemyActor* nearestEnemy = nullptr;
    SpasAudioSystem* audio = nullptr;

    // Schism Showcase Armory & polymorphic target fields.
    bool useArmoryState = false;
    ArmoryWeaponKind activeWeapon = ArmoryWeaponKind::SpasBuckshot;
    int ammoInMag = -1;
    int ammoCapacity = 8;
    float slicerRollDeg = 0.0f;
    RangeTargetKind spawnTargetKind = RangeTargetKind::HumanoidVivid;
    std::size_t propCount = 0;
    int cumulativeWounds = -1;
    const RangeTargetHudStatus* nearestTargetStatus = nullptr;
    const lib::mechanics::AnatomyBodyState* nearestTargetBody = nullptr;
    const lib::mechanics::AnatomyProfileDef* nearestTargetProfile = nullptr;
};

struct SpasHudOutput {
    bool enterGameplay = false;
    bool presetChanged = false;
    bool goreConfigChanged = false;
    bool armorToggleChanged = false;
    bool spawnEnemy = false;
    bool spawnShowcaseLineup = false;
    bool targetKindChanged = false;
    bool weaponChanged = false;
    bool resetScene = false;
    bool clearGore = false;
    bool throwGrenade = false;
    bool menuRectValid = false;
    bool anyPopupOpen = false;
    render::FlatDraw::Size menuRectMin;
    render::FlatDraw::Size menuRectMax;
};

inline std::string presetLabel(DamageRealismPreset p) {
    return called::nameOf("presets", static_cast<int>(p));
}

// The names of a list of fledge/screen.fdg as a choice.
inline bool choose(render::FlatWindow& ui, const char* label, int& at, std::string_view list) {
    return ui.list(label, &at, called::lines(nemi_anatomy_words(called::given(list))));
}

// Lines of fledge/screen.fdg: a letter for the colour, then the text; "+" before them for one beside the line before.
inline void drawLines(render::FlatWindow& ui, const fl_str& from, float gap = -1.0f, bool row = false) {
    static const std::vector<uint32_t> inks = [] {
        const fl_arr_f32 made = nemi_anatomy_inks();
        std::vector<uint32_t> out;
        for (int64_t at = 0; at < made.len; at += 3) out.push_back(render::rgbaf({made.ptr[at], made.ptr[at + 1], made.ptr[at + 2], 1.0f}));
        return out;
    }();
    bool first = true;
    for (const std::string& line : called::lines(from)) {
        const std::size_t at = line[0] == '+' ? 1 : 0;
        if (at == 1 || (row && !first)) ui.sameLine(gap);
        first = false;
        ui.label(std::string_view(line).substr(at + 1), line[at] == '_' ? 0 : inks[static_cast<std::size_t>(line[at] - 'a')]);
    }
}

inline void drawReticleAndSlicerOverlay(render::FlatWindow& ui, const SpasHudState& state, ArmoryWeaponKind weapon, float winW, float winH) {
    const fl_arr_AnatomyStroke made = nemi_anatomy_aim(static_cast<int>(weapon), state.gameplayActive, winW * 0.5f, winH * 0.5f, state.slicerRollDeg);
    for (const AnatomyStroke* s = made.ptr; s < made.ptr + made.len; ++s) {
        const uint32_t ink = render::rgba(s->r, s->g, s->b, s->a);
        switch (s->kind) {
            case 0: ui.line(s->x, s->y, s->to_x, s->to_y, ink, s->wide); break;
            case 1: ui.circle(s->x, s->y, s->to_x, ink, s->sides, s->wide); break;
            case 2: ui.disc(s->x, s->y, s->to_x, ink, s->sides); break;
            case 3: ui.rect(s->x, s->y, s->to_x, s->to_y, ink, s->wide); break;
            default: ui.text(ui.fontSize(), s->x, s->y, ink, called::text(nemi_anatomy_cut_told(state.slicerRollDeg)));
        }
    }
}

inline void drawTopTelemetryBar(render::FlatWindow& ui, const SpasHudState& state, ArmoryWeaponKind weapon, int ammo, int room) {
    ui.nextPlace(hud_style::kMarginPx, hud_style::kMarginPx);
    ui.nextAlpha(0.86f, hud_style::kPanelBg);
    if (ui.begin("Anatomy Telemetry", ui.Fits | ui.Plain | ui.Still)) {
        AnatomyBar bar{};
        bar.preset = static_cast<int>(state.gore.preset);
        bar.reaction = static_cast<int>(state.gore.reactionMode);
        bar.weapon = static_cast<int>(weapon);
        bar.ammo = ammo;
        bar.room = room;
        bar.targets = static_cast<int>(state.enemyCount);
        bar.props = static_cast<int>(state.propCount);
        bar.pieces = static_cast<int>(state.pieceCount);
        bar.pools = static_cast<int>(state.poolCount);
        bar.wounds = state.cumulativeWounds;
        bar.roll = state.slicerRollDeg;
        bar.slow = state.slowMo;
        bar.endless = state.infiniteAmmo;
        bar.loads = state.reloading;
        drawLines(ui, nemi_anatomy_bar(bar, called::given(state.lastHitSummary ? std::string_view(*state.lastHitSummary) : std::string_view())));
    }
    ui.end();
}

inline void drawWeaponStrip(render::FlatWindow& ui, ArmoryWeaponKind weapon, float winW, float winH) {
    ui.nextPlace(winW * 0.5f, winH - hud_style::kMarginPx, false, 0.5f, 1.0f);
    ui.nextAlpha(0.84f, 0x1A120D);
    if (ui.begin("Armory Strip", ui.Fits | ui.Plain | ui.Looks)) drawLines(ui, nemi_anatomy_strip(static_cast<int>(weapon)), 12.0f, true);
    ui.end();
}

inline void drawZoneIntegrityList(render::FlatWindow& ui, const lib::mechanics::AnatomyBodyState& body,
                                  const lib::mechanics::AnatomyProfileDef& profile) {
    if (!ui.header("Zone Integrity Inspector")) return;
    std::string names;
    std::vector<int32_t> of;
    for (const auto& [id, zone] : profile.zones) {
        const auto it = body.zones.find(id);
        if (it == body.zones.end()) continue;
        const auto& now = it->second;
        if (!of.empty()) names += '\n';
        names += zone.name;
        of.push_back(now.gibbed ? 4 : now.detached ? 3 : now.fractured ? 2 : now.exposedLayerIndex > 0 ? 1 : 0);
        of.push_back(std::accumulate(now.layerIntegrity.begin(), now.layerIntegrity.end(), 0));
    }
    if (!of.empty()) drawLines(ui, nemi_anatomy_zone_lines(called::given(names), called::whole(of)));
}

inline void drawZoneInspector(render::FlatWindow& ui, const SpasHudState& state) {
    if (state.nearestTargetStatus) {
        const auto& ts = *state.nearestTargetStatus;
        ui.separator();
        ui.format("Target: %s [%s]", ts.displayName.c_str(), ts.stateTag.c_str());
        if (ts.isProp) {
            ui.format("Fracture Shards: %zu", ts.woundOrShardCount);
        } else {
            ui.format("Wounds: %zu | Move:%d%% | Support:%d/%d",
                        ts.woundOrShardCount, ts.locomotionMilli / 10, ts.supportActive, ts.supportTotal);
        }
        if (state.nearestTargetBody && state.nearestTargetProfile) {
            drawZoneIntegrityList(ui, *state.nearestTargetBody, *state.nearestTargetProfile);
        }
        return;
    }

    if (!state.nearestEnemy || !state.activeProfile) return;
    const VividEnemyActor* target = state.nearestEnemy;
    ui.separator();
    ui.format("Target: %s [%s]", target->archetypeName(), target->stateTag().c_str());
    ui.format("Wounds: %zu | Move:%d%% | Grip:%d%%/%d%%",
                target->woundPatchCount(), target->locomotionMilli() / 10,
                target->gripLMilli() / 10, target->gripRMilli() / 10);
    if (const auto* st = target->anatomyState()) {
        drawZoneIntegrityList(ui, *st, *state.activeProfile);
    }
}

inline void drawPauseMenuControls(render::FlatWindow& ui, SpasHudState& state, ArmoryWeaponKind activeW, SpasHudOutput& out) {
    if (ui.button("PLAY / LOCK MOUSE (or Click 3D View)", 0xFF3D8529, -1.0f, 30.0f)) out.enterGameplay = true;
    ui.separator();

    int presetIdx = static_cast<int>(state.gore.preset);
    if (choose(ui, "Damage Preset", presetIdx, "presets")) {
        state.gore.preset = static_cast<DamageRealismPreset>(presetIdx);
        out.presetChanged = true;
    }

    int reactIdx = static_cast<int>(state.gore.reactionMode);
    if (choose(ui, "Reaction Mode", reactIdx, "reactions")) {
        state.gore.reactionMode = static_cast<EnemyReactionMode>(reactIdx);
    }

    int weapIdx = static_cast<int>(activeW);
    if (choose(ui, "Armory (1-5)", weapIdx, "weapons")) {
        state.activeWeapon = static_cast<ArmoryWeaponKind>(weapIdx);
        state.gore.weapon = legacyWeaponFromArmory(state.activeWeapon);
        out.weaponChanged = true;
    }

    if (ui.slider("Chunks / Gore", &state.gore.goreChunkIntensity, 0.0f, 1.0f, "%.2f")) out.goreConfigChanged = true;
    if (ui.check("Mesh Cutout Holes", &state.gore.meshCutoutHoles)) out.goreConfigChanged = true;
    ui.sameLine();
    if (ui.check("Exit Wounds", &state.gore.exitWounds)) out.goreConfigChanged = true;
    if (ui.check("Dismemberment", &state.gore.allowDismemberment)) out.goreConfigChanged = true;
    ui.sameLine();
    if (ui.check("Overkill Gibs", &state.gore.allowGibbing)) out.goreConfigChanged = true;
    if (ui.check("Chest Armor Vest", &state.gore.chestArmorVest)) out.armorToggleChanged = true;
    ui.sameLine();
    ui.check("Point-Blank Blast", &state.gore.pointBlankBlast);
    ui.separator();
    ui.format(0xFFE6D6C7u, "VIVID: %s | Anim: %s | Armory: %s",
                       state.realActorsActive ? "Skinned" : "Proc",
                       state.realMocapActive ? "CMU BVH" : "Proc",
                       state.realWeaponModel ? "PBR" : "Proc");
}

inline void drawPauseMenuSpawnerAndEnv(render::FlatWindow& ui, SpasHudState& state, SpasHudOutput& out) {
    int targetIdx = static_cast<int>(state.spawnTargetKind);
    if (choose(ui, "Target (F8)", targetIdx, "targets")) {
        state.spawnTargetKind = static_cast<RangeTargetKind>(targetIdx);
        out.targetKindChanged = true;
    }
    if (state.spawnTargetKind == RangeTargetKind::HumanoidVivid) {
        int comboIdx = state.selectedArchetype + 1;
        if (choose(ui, "VIVID Actor", comboIdx, "actors")) {
            state.selectedArchetype = comboIdx - 1;
        }
    }

    constexpr float kBtnW = hud_style::kMenuButtonHalfWidthPx;
    if (ui.button("+ Spawn Target (F5)", 0, kBtnW)) out.spawnEnemy = true;
    ui.sameLine();
    if (ui.button("Showcase All (F9)", 0, kBtnW)) out.spawnShowcaseLineup = true;
    if (ui.button("Reset Range (F6)", 0, kBtnW)) out.resetScene = true;
    ui.sameLine();
    if (ui.button("Clear Debris (F7)", 0, kBtnW)) out.clearGore = true;

    int behIdx = static_cast<int>(state.enemyBehavior);
    if (choose(ui, "AI Behavior", behIdx, "behaviours")) {
        state.enemyBehavior = static_cast<EnemyBehaviorMode>(behIdx);
    }

    ui.check("Infinite Ammo", &state.infiniteAmmo);
    ui.sameLine();
    ui.check("Hitboxes (H)", &state.showHitboxes);
    ui.check("Slow-Mo 0.25x (T)", &state.slowMo);
    ui.sameLine();
    if (ui.button("Throw Grenade (G)")) out.throwGrenade = true;

    int atmIdx = static_cast<int>(state.atmosphere);
    if (choose(ui, "Sky & Light", atmIdx, "skies")) {
        state.atmosphere = static_cast<YardAtmosphere>(atmIdx);
    }
    if (state.audio) {
        float vol = state.audio->masterVolume();
        if (ui.slider("Sound Vol", &vol, 0.0f, 1.0f, "%.2f")) state.audio->setMasterVolume(vol);
    }
}

inline void drawPauseMenu(render::FlatWindow& ui, SpasHudState& state, ArmoryWeaponKind activeW, float winW, SpasHudOutput& out) {
    ui.nextPlace(winW - hud_style::kMenuWidthPx - hud_style::kMarginPx, hud_style::kMarginPx);
    ui.nextSize(hud_style::kMenuWidthPx, 0.0f);
    ui.nextAlpha(0.92f);
    const bool menuOpen = ui.begin("Schism Range & Armory Menu (Esc)", ui.Still);
    const auto r = ui.room();
    out.menuRectMin = {r.x, r.y};
    out.menuRectMax = {r.x + r.windowWide, r.y + r.windowHigh};
    out.menuRectValid = true;
    if (menuOpen) {
        drawPauseMenuControls(ui, state, activeW, out);
        drawPauseMenuSpawnerAndEnv(ui, state, out);
        drawZoneInspector(ui, state);
    }
    ui.end();
}

inline SpasHudOutput drawSpasDemoHud(render::FlatWindow& ui, SpasHudState& state) {
    SpasHudOutput out;
    ui.newFrame();

    const ArmoryWeaponKind activeW = state.useArmoryState
        ? state.activeWeapon
        : armoryWeaponFromLegacy(state.gore.weapon);
    const int curAmmo = state.useArmoryState ? state.ammoInMag : state.shells;
    const int curCap = state.useArmoryState
        ? state.ammoCapacity
        : nemi_anatomy_gun_holds(static_cast<int>(ArmoryWeaponKind::SpasBuckshot));

    const float winW = platform::windowWidth();
    const float winH = platform::windowHeight();
    drawReticleAndSlicerOverlay(ui, state, activeW, winW, winH);
    drawTopTelemetryBar(ui, state, activeW, curAmmo, curCap);
    drawWeaponStrip(ui, activeW, winW, winH);

    out.anyPopupOpen = ui.listOpen();
    if (state.gameplayActive) {
        ui.nextPlace(winW - hud_style::kMarginPx, hud_style::kMarginPx, false, 1.0f, 0.0f);
        ui.nextAlpha(0.88f, 0x1F170F);
        if (ui.begin("FPS Menu Hint", ui.Fits | ui.Plain | ui.Looks)) ui.label("ESC: Pause / Menu", 0xFFD1FFC7);
        ui.end();
    } else {
        drawPauseMenu(ui, state, activeW, winW, out);
    }

    ui.render();
    return out;
}

} // namespace nemi::demo::anatomy_fps
