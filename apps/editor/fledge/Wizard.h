#pragma once
// The decisions of the game wizard (apps/editor/core/GameWizard*.cpp, docs/game-wizard.md): which template fits an idea, the steps
// of the tutorial, hints, levels, menus, shop, ads, texts and the report. Written in Fledge (wizard_*.fdg); reading and writing
// files is up to the caller.
#include <cstdint>
#include <span>
#include <string>
#include <string_view>

namespace nemi {
struct JsonRows;
}

namespace nemi::fledge {

// `game` is an object: {spec, plan, template, idea, lang, rules, manifest, map, mapFile, hasMap, tutorialMap, levels, texts,
// langs, kitLangs, profile, did, warned, assigned, installed, manifests, files, audio, art, icon, edge}, of which a part needs only some.
// The answer: {files: {path: text or document}, maps: {path: what differs from the template's map, null for what goes},
// rules: {member: new value}, manifest: the same, texts, done: [..], warnings: [..]} and what the part made: plan, catalog,
// steps, levels, tutorialMap, pictures, copies, assigned, art, branding.
// Parts: pick plan catalog look import branding names tutorial hints levels meta texts money languages report. Throws when a part is not possible.
std::string wizardPart(std::string_view part, const JsonRows& game);

// Colours of the screens from a small copy of the key art, four bytes for each pixel: {accent, css, backdrop}. `backdrop` is for
// the picture `menu` behind the screens. An empty text when the art has no strong colour.
std::string wizardSkin(std::span<const uint8_t> px, std::string_view keyArt, std::string_view menu);

} // namespace nemi::fledge
