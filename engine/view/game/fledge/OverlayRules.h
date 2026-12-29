#pragma once
// When the elements that help a player are seen and where they stand, what happened as texts that rise, and the words of labels. Written in
// Fledge: overlay_rules.fdg, its rows have the same fields. Used by engine/view/game/GameOverlays*.cpp, which looks up the units.
#include "engine/view/game/fledge/OverlayShapes.h"

#include <functional>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace nemi::fledge {

struct OverlayKind {
    uint64_t tags = 0;
    float base = -1;   // how far around it its owner may build, below 0: not at all
    int32_t flags = 0; // OvEntityFlag, those that a kind of unit always has
};

struct OverlayThing {
    enum Bit : int32_t { Moving = 1, Producing = 2, Ordered = 4, Aiming = 8, Seen = 16, Selected = 32, Hovered = 64 };
    render::float3 pos;
    float hp = 1, build = 1, carry = 0;
    int32_t garrison = -1, kind = -1, owner = 0, kin = 0, bits = 0; // kin: OvRelation
    int32_t statusesFrom = 0, statuses = 0;
};

struct OverlayFilterRow {
    uint64_t tags = 0;
    int32_t kindsFrom = 0, kinds = 0, statusesFrom = 0, statuses = 0, relations = 0, on = 0, off = 0;
    float hpMin = -1, hpMax = 2;
};

struct OverlayTestRow {
    OverlayFilterRow filter;
    int32_t kind = 0, want = 0, after = 0, keysFrom = 0, keys = 0, namesFrom = 0, names = 0, states = 0, compare = 0;
    float amount = 0, low = 0, high = 0;
};

struct OverlayParts {
    OverlayFilterRow of, event;
    int32_t when = 0, eventsFrom = 0, events = 0;
};

struct OverlayNow {
    double time = 0;
    uint64_t placeTags = 0;
    render::float3 cursor, placeAt, camera, middle;
    float zoom = 30;
    int32_t player = 0, place = -1, placeOk = true, hasCursor = false, state = 1, hovered = -1, kinds = 0, resources = 0, quality = 2;
};

// Conditions, each before its parts, and their lists.
struct OverlayTests {
    std::vector<OverlayTestRow> rows;
    std::vector<int32_t> lists;
    std::vector<std::pair<std::string, bool>> names; // variables (true) and modes of the client
    std::vector<double> values;                      // of the names now: of a mode 1 if it is this one
    bool statuses = false;                           // a condition asks for them

    int32_t add(const game::OvCondition&);
    OverlayFilterRow add(const game::OvFilter&);
    OverlayParts add(const game::OverlayDef&);
};

// The game in a frame.
struct OverlayScene {
    std::span<const OverlayKind> kinds;
    std::span<const uint8_t> keys;
    std::vector<OverlayThing> things; // the objects of the scene
    std::vector<int32_t> statuses, selected;
    OverlayNow now;
};

struct OverlayFade {
    double since = -1, last = -1;
    int32_t on = false;
};

// One place of an element.
struct OverlaySpot {
    render::float3 pos;
    float area[4] = {0, 0, 0, 0};
    float x = 0, y = 0; // of the screen, in points
    float alpha = 1, age = 0;
    int32_t thing = -1, popup = -1, kind = -1, owner = 0, ok = true;
    int32_t wayFrom = 0, way = 0;
};

struct OverlayPopup {
    double born = 0;
    int64_t value = 0;
    render::float3 pos;
    float amount = 0, asideX = 0, asideZ = 0;
    int32_t item = 0, resource = -1, owner = 0, player = 0, kind = -1, event = 0, critical = false;
};

// What a death gave, in 1/65536; those of one popup stand together, in the order of the popups.
struct OverlayBounty {
    int64_t amount = 0;
    int32_t resource = 0, popup = 0;
};

struct OverlayNews {
    int64_t value = 0;
    uint64_t subject = UINT64_MAX;
    render::float3 pos;
    float carried = 0;
    int32_t event = 0, player = 0, playerKin = 0, owner = 0, ownerKin = 0, kind = -1, resource = -1, critical = false, cellX = 0, cellZ = 0, salt = 0;
};

struct OverlayFacts {
    int64_t value = 0;
    double amount = 0, energy = 0, mostHp = 0, build = 0, carry = 0;
    int32_t selected = 0, garrison = 0;
    float hp = 0;
    int32_t owner = 0, player = 0, resource = -1, kind = -1, event = -1, critical = false, thing = false, live = false;
};

int overlayKin(int player, int owner, bool allied); // OvRelation
// The selected objects and the one under the cursor go into the scene.
void overlayAround(OverlayScene&, std::vector<render::float3>& bases);
bool overlayHolds(const OverlayTests&, const OverlayScene&, int at, int thing); // thing -1: the game as a whole
// `shown`: without its condition, for the editor. `area`: empty if the map does not have it. The caller adds the ways of units.
void overlaySpots(const OverlayTests&, const OverlayScene&, const OverlayRows&, const OverlayParts&, size_t at, bool shown, std::span<OverlayFade>,
                  std::span<const OverlayPopup>, std::span<const render::float3> markers, std::span<const float> area, std::vector<OverlaySpot>& to);
size_t overlayMost(bool builtin, int quality); // places of one element, of those that have a way
// Elements `items` of units on the screen, object by object: `visit(object, element)`.
void overlayOnUnits(const OverlayTests&, const OverlayScene&, const OverlayRows&, std::span<const OverlayParts>, std::span<const int32_t> items,
                    std::span<const uint8_t> shown, const std::function<void(size_t, size_t)>& visit);
void overlayExpire(const OverlayRows&, double time, std::vector<OverlayPopup>&, std::vector<OverlayBounty>&);
// The new popups go behind the others. `seen`: the cells of a map `w` wide that the player sees, null: all of them.
void overlayHappened(const OverlayTests&, const OverlayScene&, const OverlayRows&, std::span<const OverlayParts>, std::span<const OverlayNews>, int w, int h,
                     const std::vector<uint8_t>* seen, std::span<const uint8_t> shown, std::vector<OverlayPopup>&, std::vector<OverlayBounty>&);
// `words`: a list of the names of the resources, of their ids and of the names of the kinds of units.
std::string overlaySaid(const std::string& text, const OverlayFacts&, const JsonRows& words, std::span<const OverlayBounty>,
                        const std::function<double(const std::string&)>& variable);

} // namespace nemi::fledge
