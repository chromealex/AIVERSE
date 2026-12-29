#pragma once
// High-contrast ImGui HUD, 5-weapon tactical reticle (including rotating Schism Slicer cut-line),
// pause-only Demo Control Menu (5 weapons, 5 target/prop archetypes, Showcase Lineup, realism
// presets, gore/cutout tuning, 4 reaction modes), and polymorphic Zone Integrity Inspector.

#include "IRangeTarget.h"
#include "SofArenaLevel.h"
#include "SpasArmoryTypes.h"
#include "SpasAudioSystem.h"
#include "VividEnemyActor.h"
#include "engine/platform/Platform.h"
#include "engine/render/ImGuiLayer.h"
#include "imgui.h"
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
constexpr ImVec4 kPanelBg{0.06f, 0.08f, 0.11f, 0.86f};
constexpr ImVec4 kPanelBorder{0.32f, 0.42f, 0.54f, 0.72f};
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
    ImVec2 menuRectMin{0.0f, 0.0f};
    ImVec2 menuRectMax{0.0f, 0.0f};
};

inline std::string presetLabel(DamageRealismPreset p) {
    return called::nameOf("presets", static_cast<int>(p));
}

// The names of a list of fledge/screen.fdg as a choice.
inline bool choose(const char* label, int& at, std::string_view list) {
    std::string names = called::text(nemi_anatomy_words(called::given(list)));
    std::replace(names.begin(), names.end(), '\n', '\0');
    names.push_back('\0');
    return ImGui::Combo(label, &at, names.c_str());
}

// Lines of fledge/screen.fdg: a letter for the colour, then the text; "+" before them for one beside the line before.
inline void drawLines(const fl_str& from, float gap = -1.0f, bool row = false) {
    static const std::vector<ImVec4> inks = [] {
        const fl_arr_f32 made = nemi_anatomy_inks();
        std::vector<ImVec4> out;
        for (int64_t at = 0; at < made.len; at += 3) out.push_back({made.ptr[at], made.ptr[at + 1], made.ptr[at + 2], 1.0f});
        return out;
    }();
    bool first = true;
    for (const std::string& line : called::lines(from)) {
        const std::size_t at = line[0] == '+' ? 1 : 0;
        if (at == 1 || (row && !first)) ImGui::SameLine(0.0f, gap);
        first = false;
        const ImVec4 ink = line[at] == '_' ? ImGui::GetStyleColorVec4(ImGuiCol_Text) : inks[static_cast<std::size_t>(line[at] - 'a')];
        ImGui::PushStyleColor(ImGuiCol_Text, ink);
        ImGui::TextUnformatted(line.c_str() + at + 1, line.c_str() + line.size());
        ImGui::PopStyleColor();
    }
}

inline void drawReticleAndSlicerOverlay(const SpasHudState& state, ArmoryWeaponKind weapon, float winW, float winH) {
    auto* dl = ImGui::GetForegroundDrawList();
    const fl_arr_AnatomyStroke made = nemi_anatomy_aim(static_cast<int>(weapon), state.gameplayActive, winW * 0.5f, winH * 0.5f, state.slicerRollDeg);
    for (const AnatomyStroke* s = made.ptr; s < made.ptr + made.len; ++s) {
        const ImU32 ink = IM_COL32(s->r, s->g, s->b, s->a);
        switch (s->kind) {
            case 0: dl->AddLine({s->x, s->y}, {s->to_x, s->to_y}, ink, s->wide); break;
            case 1: dl->AddCircle({s->x, s->y}, s->to_x, ink, s->sides, s->wide); break;
            case 2: dl->AddCircleFilled({s->x, s->y}, s->to_x, ink, s->sides); break;
            case 3: dl->AddRectFilled({s->x, s->y}, {s->to_x, s->to_y}, ink, s->wide); break;
            default: dl->AddText({s->x, s->y}, ink, called::text(nemi_anatomy_cut_told(state.slicerRollDeg)).c_str());
        }
    }
}

inline void drawTopTelemetryBar(const SpasHudState& state, ArmoryWeaponKind weapon, int ammo, int room) {
    ImGui::SetNextWindowPos({hud_style::kMarginPx, hud_style::kMarginPx}, ImGuiCond_Always);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, hud_style::kPanelBg);
    ImGui::PushStyleColor(ImGuiCol_Border, hud_style::kPanelBorder);
    constexpr ImGuiWindowFlags kFlags =
        ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar;
    if (ImGui::Begin("Anatomy Telemetry", nullptr, kFlags)) {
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
        drawLines(nemi_anatomy_bar(bar, called::given(state.lastHitSummary ? std::string_view(*state.lastHitSummary) : std::string_view())));
    }
    ImGui::End();
    ImGui::PopStyleColor(2);
}

inline void drawWeaponStrip(ArmoryWeaponKind weapon, float winW, float winH) {
    ImGui::SetNextWindowPos({winW * 0.5f, winH - hud_style::kMarginPx}, ImGuiCond_Always, {0.5f, 1.0f});
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.05f, 0.07f, 0.10f, 0.84f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.32f, 0.42f, 0.54f, 0.65f));
    constexpr ImGuiWindowFlags kFlags =
        ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoInputs;
    if (ImGui::Begin("Armory Strip", nullptr, kFlags)) drawLines(nemi_anatomy_strip(static_cast<int>(weapon)), 12.0f, true);
    ImGui::End();
    ImGui::PopStyleColor(2);
}

inline void drawZoneIntegrityList(const lib::mechanics::AnatomyBodyState& body,
                                  const lib::mechanics::AnatomyProfileDef& profile) {
    if (!ImGui::CollapsingHeader("Zone Integrity Inspector")) return;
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
    if (!of.empty()) drawLines(nemi_anatomy_zone_lines(called::given(names), called::whole(of)));
}

inline void drawZoneInspector(const SpasHudState& state) {
    if (state.nearestTargetStatus) {
        const auto& ts = *state.nearestTargetStatus;
        ImGui::Separator();
        ImGui::Text("Target: %s [%s]", ts.displayName.c_str(), ts.stateTag.c_str());
        if (ts.isProp) {
            ImGui::Text("Fracture Shards: %zu", ts.woundOrShardCount);
        } else {
            ImGui::Text("Wounds: %zu | Move:%d%% | Support:%d/%d",
                        ts.woundOrShardCount, ts.locomotionMilli / 10, ts.supportActive, ts.supportTotal);
        }
        if (state.nearestTargetBody && state.nearestTargetProfile) {
            drawZoneIntegrityList(*state.nearestTargetBody, *state.nearestTargetProfile);
        }
        return;
    }

    if (!state.nearestEnemy || !state.activeProfile) return;
    const VividEnemyActor* target = state.nearestEnemy;
    ImGui::Separator();
    ImGui::Text("Target: %s [%s]", target->archetypeName(), target->stateTag().c_str());
    ImGui::Text("Wounds: %zu | Move:%d%% | Grip:%d%%/%d%%",
                target->woundPatchCount(), target->locomotionMilli() / 10,
                target->gripLMilli() / 10, target->gripRMilli() / 10);
    if (const auto* st = target->anatomyState()) {
        drawZoneIntegrityList(*st, *state.activeProfile);
    }
}

inline void drawPauseMenuControls(SpasHudState& state, ArmoryWeaponKind activeW, SpasHudOutput& out) {
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.16f, 0.52f, 0.24f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.65f, 0.32f, 1.0f));
    if (ImGui::Button("PLAY / LOCK MOUSE (or Click 3D View)", {-1.0f, 30.0f})) out.enterGameplay = true;
    ImGui::PopStyleColor(2);
    ImGui::Separator();

    int presetIdx = static_cast<int>(state.gore.preset);
    if (choose("Damage Preset", presetIdx, "presets")) {
        state.gore.preset = static_cast<DamageRealismPreset>(presetIdx);
        out.presetChanged = true;
    }

    int reactIdx = static_cast<int>(state.gore.reactionMode);
    if (choose("Reaction Mode", reactIdx, "reactions")) {
        state.gore.reactionMode = static_cast<EnemyReactionMode>(reactIdx);
    }

    int weapIdx = static_cast<int>(activeW);
    if (choose("Armory (1-5)", weapIdx, "weapons")) {
        state.activeWeapon = static_cast<ArmoryWeaponKind>(weapIdx);
        state.gore.weapon = legacyWeaponFromArmory(state.activeWeapon);
        out.weaponChanged = true;
    }

    if (ImGui::SliderFloat("Chunks / Gore", &state.gore.goreChunkIntensity, 0.0f, 1.0f, "%.2f")) out.goreConfigChanged = true;
    if (ImGui::Checkbox("Mesh Cutout Holes", &state.gore.meshCutoutHoles)) out.goreConfigChanged = true;
    ImGui::SameLine();
    if (ImGui::Checkbox("Exit Wounds", &state.gore.exitWounds)) out.goreConfigChanged = true;
    if (ImGui::Checkbox("Dismemberment", &state.gore.allowDismemberment)) out.goreConfigChanged = true;
    ImGui::SameLine();
    if (ImGui::Checkbox("Overkill Gibs", &state.gore.allowGibbing)) out.goreConfigChanged = true;
    if (ImGui::Checkbox("Chest Armor Vest", &state.gore.chestArmorVest)) out.armorToggleChanged = true;
    ImGui::SameLine();
    ImGui::Checkbox("Point-Blank Blast", &state.gore.pointBlankBlast);
    ImGui::Separator();
    ImGui::TextColored({0.78f, 0.84f, 0.90f, 1.0f}, "VIVID: %s | Anim: %s | Armory: %s",
                       state.realActorsActive ? "Skinned" : "Proc",
                       state.realMocapActive ? "CMU BVH" : "Proc",
                       state.realWeaponModel ? "PBR" : "Proc");
}

inline void drawPauseMenuSpawnerAndEnv(SpasHudState& state, SpasHudOutput& out) {
    int targetIdx = static_cast<int>(state.spawnTargetKind);
    if (choose("Target (F8)", targetIdx, "targets")) {
        state.spawnTargetKind = static_cast<RangeTargetKind>(targetIdx);
        out.targetKindChanged = true;
    }
    if (state.spawnTargetKind == RangeTargetKind::HumanoidVivid) {
        int comboIdx = state.selectedArchetype + 1;
        if (choose("VIVID Actor", comboIdx, "actors")) {
            state.selectedArchetype = comboIdx - 1;
        }
    }

    constexpr float kBtnW = hud_style::kMenuButtonHalfWidthPx;
    if (ImGui::Button("+ Spawn Target (F5)", {kBtnW, 0.0f})) out.spawnEnemy = true;
    ImGui::SameLine();
    if (ImGui::Button("Showcase All (F9)", {kBtnW, 0.0f})) out.spawnShowcaseLineup = true;
    if (ImGui::Button("Reset Range (F6)", {kBtnW, 0.0f})) out.resetScene = true;
    ImGui::SameLine();
    if (ImGui::Button("Clear Debris (F7)", {kBtnW, 0.0f})) out.clearGore = true;

    int behIdx = static_cast<int>(state.enemyBehavior);
    if (choose("AI Behavior", behIdx, "behaviours")) {
        state.enemyBehavior = static_cast<EnemyBehaviorMode>(behIdx);
    }

    ImGui::Checkbox("Infinite Ammo", &state.infiniteAmmo);
    ImGui::SameLine();
    ImGui::Checkbox("Hitboxes (H)", &state.showHitboxes);
    ImGui::Checkbox("Slow-Mo 0.25x (T)", &state.slowMo);
    ImGui::SameLine();
    if (ImGui::Button("Throw Grenade (G)")) out.throwGrenade = true;

    int atmIdx = static_cast<int>(state.atmosphere);
    if (choose("Sky & Light", atmIdx, "skies")) {
        state.atmosphere = static_cast<YardAtmosphere>(atmIdx);
    }
    if (state.audio) {
        float vol = state.audio->masterVolume();
        if (ImGui::SliderFloat("Sound Vol", &vol, 0.0f, 1.0f, "%.2f")) state.audio->setMasterVolume(vol);
    }
}

inline void drawPauseMenu(SpasHudState& state, ArmoryWeaponKind activeW, float winW, SpasHudOutput& out) {
    ImGui::SetNextWindowPos({winW - hud_style::kMenuWidthPx - hud_style::kMarginPx, hud_style::kMarginPx}, ImGuiCond_Always);
    ImGui::SetNextWindowSize({hud_style::kMenuWidthPx, 0.0f}, ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.92f);
    const bool menuOpen = ImGui::Begin("Schism Range & Armory Menu (Esc)", nullptr,
                                       ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    const ImVec2 winPos = ImGui::GetWindowPos();
    const ImVec2 winSize = ImGui::GetWindowSize();
    out.menuRectMin = winPos;
    out.menuRectMax = {winPos.x + winSize.x, winPos.y + winSize.y};
    out.menuRectValid = true;
    if (menuOpen) {
        drawPauseMenuControls(state, activeW, out);
        drawPauseMenuSpawnerAndEnv(state, out);
        drawZoneInspector(state);
    }
    ImGui::End();
}

inline SpasHudOutput drawSpasDemoHud(render::ImGuiLayer& ui, float dt, SpasHudState& state) {
    SpasHudOutput out;
    ui.newFrame(dt);

    const ArmoryWeaponKind activeW = state.useArmoryState
        ? state.activeWeapon
        : armoryWeaponFromLegacy(state.gore.weapon);
    const int curAmmo = state.useArmoryState ? state.ammoInMag : state.shells;
    const int curCap = state.useArmoryState
        ? state.ammoCapacity
        : nemi_anatomy_gun_holds(static_cast<int>(ArmoryWeaponKind::SpasBuckshot));

    const float winW = platform::windowWidth();
    const float winH = platform::windowHeight();
    drawReticleAndSlicerOverlay(state, activeW, winW, winH);
    drawTopTelemetryBar(state, activeW, curAmmo, curCap);
    drawWeaponStrip(activeW, winW, winH);

    out.anyPopupOpen = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId);
    if (state.gameplayActive) {
        ImGui::SetNextWindowPos({winW - hud_style::kMarginPx, hud_style::kMarginPx}, ImGuiCond_Always, {1.0f, 0.0f});
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.06f, 0.09f, 0.12f, 0.88f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.42f, 0.88f, 0.52f, 0.80f));
        constexpr ImGuiWindowFlags kHintFlags =
            ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoInputs;
        if (ImGui::Begin("FPS Menu Hint", nullptr, kHintFlags)) {
            ImGui::TextColored({0.78f, 1.0f, 0.82f, 1.0f}, "ESC: Pause / Menu");
        }
        ImGui::End();
        ImGui::PopStyleColor(2);
    } else {
        drawPauseMenu(state, activeW, winW, out);
    }

    ui.render();
    return out;
}

} // namespace nemi::demo::anatomy_fps
