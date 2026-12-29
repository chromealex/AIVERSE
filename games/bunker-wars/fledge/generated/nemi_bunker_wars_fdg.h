/* nemi_bunker_wars_fdg.h: the C interface of the Fledge library nemi_bunker_wars_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_bunker_wars_fdg_keep() keeps it until nemi_bunker_wars_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_BUNKER_WARS_FDG_H
#define FLEDGE_NEMI_BUNKER_WARS_FDG_H
#include <stdint.h>
#include <stddef.h>
#ifndef __cplusplus
#include <stdbool.h>
#endif
#ifdef __cplusplus
extern "C" {
#endif

#ifndef FL_STATIC_ASSERT
#ifdef __cplusplus
#define FL_STATIC_ASSERT(x) static_assert(x, #x)
#else
#define FL_STATIC_ASSERT(x) _Static_assert(x, #x)
#endif
#endif

#ifndef FL_ALIGNOF
#ifdef __cplusplus
#define FL_ALIGNOF(T) alignof(T)
#else
#define FL_ALIGNOF(T) _Alignof(T)
#endif
#endif
#ifndef FL_TYPE_fl_str
#define FL_TYPE_fl_str
/* a text: len bytes at ptr, then a zero byte. Given to Fledge, len -1 means up to the zero byte. */
typedef struct { const char *ptr; int64_t len; } fl_str;
static inline fl_str fl_cstr(const char *s) { fl_str r; r.ptr = s; r.len = -1; return r; }
#endif
FL_STATIC_ASSERT(FL_ALIGNOF(fl_str) == FL_ALIGNOF(int64_t));
typedef struct Fix { int64_t raw; } Fix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Fix) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Fix) == 8);
FL_STATIC_ASSERT(offsetof(Fix, raw) == 0);
typedef struct BwState__12 { Fix available; Fix attack_coming; Fix defense_coming; Fix attack; Fix defense; int32_t coming; int32_t attackers; int32_t defenders; int32_t enemy; } BwState__12; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwState__12) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwState__12) == 8);
FL_STATIC_ASSERT(offsetof(BwState__12, available) == 0);
FL_STATIC_ASSERT(offsetof(BwState__12, attack_coming) == 8);
FL_STATIC_ASSERT(offsetof(BwState__12, defense_coming) == 16);
FL_STATIC_ASSERT(offsetof(BwState__12, attack) == 24);
FL_STATIC_ASSERT(offsetof(BwState__12, defense) == 32);
FL_STATIC_ASSERT(offsetof(BwState__12, coming) == 40);
FL_STATIC_ASSERT(offsetof(BwState__12, attackers) == 44);
FL_STATIC_ASSERT(offsetof(BwState__12, defenders) == 48);
FL_STATIC_ASSERT(offsetof(BwState__12, enemy) == 52);
typedef struct BwScene__13 { Fix time; Fix row_distance; Fix release; int32_t rows; int32_t slots; int32_t me; } BwScene__13; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScene__13) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScene__13) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__13, time) == 0);
FL_STATIC_ASSERT(offsetof(BwScene__13, row_distance) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__13, release) == 16);
FL_STATIC_ASSERT(offsetof(BwScene__13, rows) == 24);
FL_STATIC_ASSERT(offsetof(BwScene__13, slots) == 28);
FL_STATIC_ASSERT(offsetof(BwScene__13, me) == 32);
typedef struct BwSpot__14 { Fix defense; Fix next_defense; Fix production; Fix screen_time; int32_t kind; int32_t owner; int32_t role; int32_t level; int32_t units; int32_t room; int32_t leaving; int32_t on_screen; } BwSpot__14; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpot__14) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpot__14) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__14, defense) == 0);
FL_STATIC_ASSERT(offsetof(BwSpot__14, next_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__14, production) == 16);
FL_STATIC_ASSERT(offsetof(BwSpot__14, screen_time) == 24);
FL_STATIC_ASSERT(offsetof(BwSpot__14, kind) == 32);
FL_STATIC_ASSERT(offsetof(BwSpot__14, owner) == 36);
FL_STATIC_ASSERT(offsetof(BwSpot__14, role) == 40);
FL_STATIC_ASSERT(offsetof(BwSpot__14, level) == 44);
FL_STATIC_ASSERT(offsetof(BwSpot__14, units) == 48);
FL_STATIC_ASSERT(offsetof(BwSpot__14, room) == 52);
FL_STATIC_ASSERT(offsetof(BwSpot__14, leaving) == 56);
FL_STATIC_ASSERT(offsetof(BwSpot__14, on_screen) == 60);
typedef struct BwPlan { int32_t upgrading; int32_t dominates; int32_t hill; int32_t next_level; int32_t to_house; int32_t to_tower; int32_t to_smithy; int32_t upgrade_cost; int32_t house_cost; int32_t tower_cost; int32_t smithy_cost; int32_t smithies; } BwPlan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwPlan) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwPlan) == 4);
FL_STATIC_ASSERT(offsetof(BwPlan, upgrading) == 0);
FL_STATIC_ASSERT(offsetof(BwPlan, dominates) == 4);
FL_STATIC_ASSERT(offsetof(BwPlan, hill) == 8);
FL_STATIC_ASSERT(offsetof(BwPlan, next_level) == 12);
FL_STATIC_ASSERT(offsetof(BwPlan, to_house) == 16);
FL_STATIC_ASSERT(offsetof(BwPlan, to_tower) == 20);
FL_STATIC_ASSERT(offsetof(BwPlan, to_smithy) == 24);
FL_STATIC_ASSERT(offsetof(BwPlan, upgrade_cost) == 28);
FL_STATIC_ASSERT(offsetof(BwPlan, house_cost) == 32);
FL_STATIC_ASSERT(offsetof(BwPlan, tower_cost) == 36);
FL_STATIC_ASSERT(offsetof(BwPlan, smithy_cost) == 40);
FL_STATIC_ASSERT(offsetof(BwPlan, smithies) == 44);
typedef struct BwGun__15 { Fix x; Fix height; Fix z; Fix range; Fix cooldown; int32_t shoots; int32_t spare; } BwGun__15; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwGun__15) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwGun__15) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__15, x) == 0);
FL_STATIC_ASSERT(offsetof(BwGun__15, height) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__15, z) == 16);
FL_STATIC_ASSERT(offsetof(BwGun__15, range) == 24);
FL_STATIC_ASSERT(offsetof(BwGun__15, cooldown) == 32);
FL_STATIC_ASSERT(offsetof(BwGun__15, shoots) == 40);
FL_STATIC_ASSERT(offsetof(BwGun__15, spare) == 44);
typedef struct BwSide__16 { Fix damage; Fix speed; Fix morale; int32_t alive; int32_t neutral; int32_t team; int32_t units; int32_t room; int32_t smithies; int32_t morale_level; int32_t unit; } BwSide__16; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSide__16) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSide__16) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__16, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwSide__16, speed) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__16, morale) == 16);
FL_STATIC_ASSERT(offsetof(BwSide__16, alive) == 24);
FL_STATIC_ASSERT(offsetof(BwSide__16, neutral) == 28);
FL_STATIC_ASSERT(offsetof(BwSide__16, team) == 32);
FL_STATIC_ASSERT(offsetof(BwSide__16, units) == 36);
FL_STATIC_ASSERT(offsetof(BwSide__16, room) == 40);
FL_STATIC_ASSERT(offsetof(BwSide__16, smithies) == 44);
FL_STATIC_ASSERT(offsetof(BwSide__16, morale_level) == 48);
FL_STATIC_ASSERT(offsetof(BwSide__16, unit) == 52);
typedef struct BwMarch__17 { Fix nearest; Fix farthest; Fix length; int32_t id; int32_t owner; int32_t from; int32_t to; int32_t outside; int32_t inside; int32_t fake; int32_t spare; } BwMarch__17; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMarch__17) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMarch__17) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__17, nearest) == 0);
FL_STATIC_ASSERT(offsetof(BwMarch__17, farthest) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__17, length) == 16);
FL_STATIC_ASSERT(offsetof(BwMarch__17, id) == 24);
FL_STATIC_ASSERT(offsetof(BwMarch__17, owner) == 28);
FL_STATIC_ASSERT(offsetof(BwMarch__17, from) == 32);
FL_STATIC_ASSERT(offsetof(BwMarch__17, to) == 36);
FL_STATIC_ASSERT(offsetof(BwMarch__17, outside) == 40);
FL_STATIC_ASSERT(offsetof(BwMarch__17, inside) == 44);
FL_STATIC_ASSERT(offsetof(BwMarch__17, fake) == 48);
FL_STATIC_ASSERT(offsetof(BwMarch__17, spare) == 52);
typedef struct Flat__18 { Fix x; Fix y; } Flat__18; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__18) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__18) == 8);
FL_STATIC_ASSERT(offsetof(Flat__18, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__18, y) == 8);
typedef struct BwTimes__19 { Fix first_attack; Fix first_defense; Fix last_attack; Fix last_defense; } BwTimes__19; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwTimes__19) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwTimes__19) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__19, first_attack) == 0);
FL_STATIC_ASSERT(offsetof(BwTimes__19, first_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__19, last_attack) == 16);
FL_STATIC_ASSERT(offsetof(BwTimes__19, last_defense) == 24);
typedef struct BwOrder__20 { Fix wait; int32_t kind; int32_t from; int32_t to; int32_t units; } BwOrder__20; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOrder__20) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOrder__20) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__20, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwOrder__20, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__20, from) == 12);
FL_STATIC_ASSERT(offsetof(BwOrder__20, to) == 16);
FL_STATIC_ASSERT(offsetof(BwOrder__20, units) == 20);
typedef struct BwMind__21 { Fix safety; Fix reserve; Fix scan; Fix defend_time; Fix tower_factor; Fix smithy_factor; Fix distance_factor; Fix upgrade_after; Fix frost_every; Fix frost_rest; Fix develop; Fix near; Fix far; Fix hill_goal; int32_t min_group; int32_t attacks; int32_t defenses; int32_t one_upgrade; int32_t structured; int32_t converts; int32_t frost_attacks; int32_t frost_defenses; int32_t custom; int32_t mode; int32_t state; int32_t target; int32_t attacking; int32_t own_points; int32_t players; } BwMind__21; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMind__21) == 176);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMind__21) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__21, safety) == 0);
FL_STATIC_ASSERT(offsetof(BwMind__21, reserve) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__21, scan) == 16);
FL_STATIC_ASSERT(offsetof(BwMind__21, defend_time) == 24);
FL_STATIC_ASSERT(offsetof(BwMind__21, tower_factor) == 32);
FL_STATIC_ASSERT(offsetof(BwMind__21, smithy_factor) == 40);
FL_STATIC_ASSERT(offsetof(BwMind__21, distance_factor) == 48);
FL_STATIC_ASSERT(offsetof(BwMind__21, upgrade_after) == 56);
FL_STATIC_ASSERT(offsetof(BwMind__21, frost_every) == 64);
FL_STATIC_ASSERT(offsetof(BwMind__21, frost_rest) == 72);
FL_STATIC_ASSERT(offsetof(BwMind__21, develop) == 80);
FL_STATIC_ASSERT(offsetof(BwMind__21, near) == 88);
FL_STATIC_ASSERT(offsetof(BwMind__21, far) == 96);
FL_STATIC_ASSERT(offsetof(BwMind__21, hill_goal) == 104);
FL_STATIC_ASSERT(offsetof(BwMind__21, min_group) == 112);
FL_STATIC_ASSERT(offsetof(BwMind__21, attacks) == 116);
FL_STATIC_ASSERT(offsetof(BwMind__21, defenses) == 120);
FL_STATIC_ASSERT(offsetof(BwMind__21, one_upgrade) == 124);
FL_STATIC_ASSERT(offsetof(BwMind__21, structured) == 128);
FL_STATIC_ASSERT(offsetof(BwMind__21, converts) == 132);
FL_STATIC_ASSERT(offsetof(BwMind__21, frost_attacks) == 136);
FL_STATIC_ASSERT(offsetof(BwMind__21, frost_defenses) == 140);
FL_STATIC_ASSERT(offsetof(BwMind__21, custom) == 144);
FL_STATIC_ASSERT(offsetof(BwMind__21, mode) == 148);
FL_STATIC_ASSERT(offsetof(BwMind__21, state) == 152);
FL_STATIC_ASSERT(offsetof(BwMind__21, target) == 156);
FL_STATIC_ASSERT(offsetof(BwMind__21, attacking) == 160);
FL_STATIC_ASSERT(offsetof(BwMind__21, own_points) == 164);
FL_STATIC_ASSERT(offsetof(BwMind__21, players) == 168);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct BwState__22 { Float available; Float attack_coming; Float defense_coming; Float attack; Float defense; int32_t coming; int32_t attackers; int32_t defenders; int32_t enemy; } BwState__22; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwState__22) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwState__22) == 8);
FL_STATIC_ASSERT(offsetof(BwState__22, available) == 0);
FL_STATIC_ASSERT(offsetof(BwState__22, attack_coming) == 8);
FL_STATIC_ASSERT(offsetof(BwState__22, defense_coming) == 16);
FL_STATIC_ASSERT(offsetof(BwState__22, attack) == 24);
FL_STATIC_ASSERT(offsetof(BwState__22, defense) == 32);
FL_STATIC_ASSERT(offsetof(BwState__22, coming) == 40);
FL_STATIC_ASSERT(offsetof(BwState__22, attackers) == 44);
FL_STATIC_ASSERT(offsetof(BwState__22, defenders) == 48);
FL_STATIC_ASSERT(offsetof(BwState__22, enemy) == 52);
typedef struct BwScene__23 { Float time; Float row_distance; Float release; int32_t rows; int32_t slots; int32_t me; } BwScene__23; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScene__23) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScene__23) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__23, time) == 0);
FL_STATIC_ASSERT(offsetof(BwScene__23, row_distance) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__23, release) == 16);
FL_STATIC_ASSERT(offsetof(BwScene__23, rows) == 24);
FL_STATIC_ASSERT(offsetof(BwScene__23, slots) == 28);
FL_STATIC_ASSERT(offsetof(BwScene__23, me) == 32);
typedef struct BwSpot__24 { Float defense; Float next_defense; Float production; Float screen_time; int32_t kind; int32_t owner; int32_t role; int32_t level; int32_t units; int32_t room; int32_t leaving; int32_t on_screen; } BwSpot__24; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpot__24) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpot__24) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__24, defense) == 0);
FL_STATIC_ASSERT(offsetof(BwSpot__24, next_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__24, production) == 16);
FL_STATIC_ASSERT(offsetof(BwSpot__24, screen_time) == 24);
FL_STATIC_ASSERT(offsetof(BwSpot__24, kind) == 32);
FL_STATIC_ASSERT(offsetof(BwSpot__24, owner) == 36);
FL_STATIC_ASSERT(offsetof(BwSpot__24, role) == 40);
FL_STATIC_ASSERT(offsetof(BwSpot__24, level) == 44);
FL_STATIC_ASSERT(offsetof(BwSpot__24, units) == 48);
FL_STATIC_ASSERT(offsetof(BwSpot__24, room) == 52);
FL_STATIC_ASSERT(offsetof(BwSpot__24, leaving) == 56);
FL_STATIC_ASSERT(offsetof(BwSpot__24, on_screen) == 60);
typedef struct BwGun__25 { Float x; Float height; Float z; Float range; Float cooldown; int32_t shoots; int32_t spare; } BwGun__25; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwGun__25) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwGun__25) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__25, x) == 0);
FL_STATIC_ASSERT(offsetof(BwGun__25, height) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__25, z) == 16);
FL_STATIC_ASSERT(offsetof(BwGun__25, range) == 24);
FL_STATIC_ASSERT(offsetof(BwGun__25, cooldown) == 32);
FL_STATIC_ASSERT(offsetof(BwGun__25, shoots) == 40);
FL_STATIC_ASSERT(offsetof(BwGun__25, spare) == 44);
typedef struct BwSide__26 { Float damage; Float speed; Float morale; int32_t alive; int32_t neutral; int32_t team; int32_t units; int32_t room; int32_t smithies; int32_t morale_level; int32_t unit; } BwSide__26; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSide__26) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSide__26) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__26, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwSide__26, speed) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__26, morale) == 16);
FL_STATIC_ASSERT(offsetof(BwSide__26, alive) == 24);
FL_STATIC_ASSERT(offsetof(BwSide__26, neutral) == 28);
FL_STATIC_ASSERT(offsetof(BwSide__26, team) == 32);
FL_STATIC_ASSERT(offsetof(BwSide__26, units) == 36);
FL_STATIC_ASSERT(offsetof(BwSide__26, room) == 40);
FL_STATIC_ASSERT(offsetof(BwSide__26, smithies) == 44);
FL_STATIC_ASSERT(offsetof(BwSide__26, morale_level) == 48);
FL_STATIC_ASSERT(offsetof(BwSide__26, unit) == 52);
typedef struct BwMarch__27 { Float nearest; Float farthest; Float length; int32_t id; int32_t owner; int32_t from; int32_t to; int32_t outside; int32_t inside; int32_t fake; int32_t spare; } BwMarch__27; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMarch__27) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMarch__27) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__27, nearest) == 0);
FL_STATIC_ASSERT(offsetof(BwMarch__27, farthest) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__27, length) == 16);
FL_STATIC_ASSERT(offsetof(BwMarch__27, id) == 24);
FL_STATIC_ASSERT(offsetof(BwMarch__27, owner) == 28);
FL_STATIC_ASSERT(offsetof(BwMarch__27, from) == 32);
FL_STATIC_ASSERT(offsetof(BwMarch__27, to) == 36);
FL_STATIC_ASSERT(offsetof(BwMarch__27, outside) == 40);
FL_STATIC_ASSERT(offsetof(BwMarch__27, inside) == 44);
FL_STATIC_ASSERT(offsetof(BwMarch__27, fake) == 48);
FL_STATIC_ASSERT(offsetof(BwMarch__27, spare) == 52);
typedef struct Flat__28 { Float x; Float y; } Flat__28; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__28) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__28) == 8);
FL_STATIC_ASSERT(offsetof(Flat__28, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__28, y) == 8);
typedef struct BwTimes__29 { Float first_attack; Float first_defense; Float last_attack; Float last_defense; } BwTimes__29; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwTimes__29) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwTimes__29) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__29, first_attack) == 0);
FL_STATIC_ASSERT(offsetof(BwTimes__29, first_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__29, last_attack) == 16);
FL_STATIC_ASSERT(offsetof(BwTimes__29, last_defense) == 24);
typedef struct BwOrder__30 { Float wait; int32_t kind; int32_t from; int32_t to; int32_t units; } BwOrder__30; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOrder__30) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOrder__30) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__30, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwOrder__30, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__30, from) == 12);
FL_STATIC_ASSERT(offsetof(BwOrder__30, to) == 16);
FL_STATIC_ASSERT(offsetof(BwOrder__30, units) == 20);
typedef struct BwMind__31 { Float safety; Float reserve; Float scan; Float defend_time; Float tower_factor; Float smithy_factor; Float distance_factor; Float upgrade_after; Float frost_every; Float frost_rest; Float develop; Float near; Float far; Float hill_goal; int32_t min_group; int32_t attacks; int32_t defenses; int32_t one_upgrade; int32_t structured; int32_t converts; int32_t frost_attacks; int32_t frost_defenses; int32_t custom; int32_t mode; int32_t state; int32_t target; int32_t attacking; int32_t own_points; int32_t players; } BwMind__31; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMind__31) == 176);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMind__31) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__31, safety) == 0);
FL_STATIC_ASSERT(offsetof(BwMind__31, reserve) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__31, scan) == 16);
FL_STATIC_ASSERT(offsetof(BwMind__31, defend_time) == 24);
FL_STATIC_ASSERT(offsetof(BwMind__31, tower_factor) == 32);
FL_STATIC_ASSERT(offsetof(BwMind__31, smithy_factor) == 40);
FL_STATIC_ASSERT(offsetof(BwMind__31, distance_factor) == 48);
FL_STATIC_ASSERT(offsetof(BwMind__31, upgrade_after) == 56);
FL_STATIC_ASSERT(offsetof(BwMind__31, frost_every) == 64);
FL_STATIC_ASSERT(offsetof(BwMind__31, frost_rest) == 72);
FL_STATIC_ASSERT(offsetof(BwMind__31, develop) == 80);
FL_STATIC_ASSERT(offsetof(BwMind__31, near) == 88);
FL_STATIC_ASSERT(offsetof(BwMind__31, far) == 96);
FL_STATIC_ASSERT(offsetof(BwMind__31, hill_goal) == 104);
FL_STATIC_ASSERT(offsetof(BwMind__31, min_group) == 112);
FL_STATIC_ASSERT(offsetof(BwMind__31, attacks) == 116);
FL_STATIC_ASSERT(offsetof(BwMind__31, defenses) == 120);
FL_STATIC_ASSERT(offsetof(BwMind__31, one_upgrade) == 124);
FL_STATIC_ASSERT(offsetof(BwMind__31, structured) == 128);
FL_STATIC_ASSERT(offsetof(BwMind__31, converts) == 132);
FL_STATIC_ASSERT(offsetof(BwMind__31, frost_attacks) == 136);
FL_STATIC_ASSERT(offsetof(BwMind__31, frost_defenses) == 140);
FL_STATIC_ASSERT(offsetof(BwMind__31, custom) == 144);
FL_STATIC_ASSERT(offsetof(BwMind__31, mode) == 148);
FL_STATIC_ASSERT(offsetof(BwMind__31, state) == 152);
FL_STATIC_ASSERT(offsetof(BwMind__31, target) == 156);
FL_STATIC_ASSERT(offsetof(BwMind__31, attacking) == 160);
FL_STATIC_ASSERT(offsetof(BwMind__31, own_points) == 164);
FL_STATIC_ASSERT(offsetof(BwMind__31, players) == 168);
typedef struct BwStep { int32_t kind; int32_t from; int32_t to; int32_t units; } BwStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwStep) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BwStep) == 4);
FL_STATIC_ASSERT(offsetof(BwStep, kind) == 0);
FL_STATIC_ASSERT(offsetof(BwStep, from) == 4);
FL_STATIC_ASSERT(offsetof(BwStep, to) == 8);
FL_STATIC_ASSERT(offsetof(BwStep, units) == 12);
typedef struct BwScan__32 { Fix damage; Fix defense; Fix near_defense; Fix near_damage; Fix units; Fix holds; Fix attacked; Fix wave; } BwScan__32; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScan__32) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScan__32) == 8);
FL_STATIC_ASSERT(offsetof(BwScan__32, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwScan__32, defense) == 8);
FL_STATIC_ASSERT(offsetof(BwScan__32, near_defense) == 16);
FL_STATIC_ASSERT(offsetof(BwScan__32, near_damage) == 24);
FL_STATIC_ASSERT(offsetof(BwScan__32, units) == 32);
FL_STATIC_ASSERT(offsetof(BwScan__32, holds) == 40);
FL_STATIC_ASSERT(offsetof(BwScan__32, attacked) == 48);
FL_STATIC_ASSERT(offsetof(BwScan__32, wave) == 56);
typedef struct BwOutlook__33 { Fix damage; Fix defense; Fix enemies; Fix allies; int32_t point; int32_t mine; int32_t own; int32_t spare; } BwOutlook__33; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOutlook__33) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOutlook__33) == 8);
FL_STATIC_ASSERT(offsetof(BwOutlook__33, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwOutlook__33, defense) == 8);
FL_STATIC_ASSERT(offsetof(BwOutlook__33, enemies) == 16);
FL_STATIC_ASSERT(offsetof(BwOutlook__33, allies) == 24);
FL_STATIC_ASSERT(offsetof(BwOutlook__33, point) == 32);
FL_STATIC_ASSERT(offsetof(BwOutlook__33, mine) == 36);
FL_STATIC_ASSERT(offsetof(BwOutlook__33, own) == 40);
FL_STATIC_ASSERT(offsetof(BwOutlook__33, spare) == 44);
typedef struct BwErrand__34 { Fix wait; int32_t task; int32_t kind; int32_t from; int32_t to; int32_t units; int32_t spare; } BwErrand__34; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwErrand__34) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwErrand__34) == 8);
FL_STATIC_ASSERT(offsetof(BwErrand__34, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwErrand__34, task) == 8);
FL_STATIC_ASSERT(offsetof(BwErrand__34, kind) == 12);
FL_STATIC_ASSERT(offsetof(BwErrand__34, from) == 16);
FL_STATIC_ASSERT(offsetof(BwErrand__34, to) == 20);
FL_STATIC_ASSERT(offsetof(BwErrand__34, units) == 24);
FL_STATIC_ASSERT(offsetof(BwErrand__34, spare) == 28);
typedef struct BwPlanner__35 { Fix attack_share; Fix defense_share; Fix attack_delay; Fix defense_delay; Fix breeds; Fix pause; Fix mistake; int32_t attack_least; int32_t defense_least; int32_t attack_points; int32_t defense_points; int32_t extra; int32_t most_attacks; int32_t attacks; int32_t everything; int32_t supports; int32_t morale; int32_t picked; int32_t helps; int32_t converts; int32_t denied; } BwPlanner__35; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwPlanner__35) == 112);
FL_STATIC_ASSERT(FL_ALIGNOF(BwPlanner__35) == 8);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, attack_share) == 0);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, defense_share) == 8);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, attack_delay) == 16);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, defense_delay) == 24);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, breeds) == 32);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, pause) == 40);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, mistake) == 48);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, attack_least) == 56);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, defense_least) == 60);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, attack_points) == 64);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, defense_points) == 68);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, extra) == 72);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, most_attacks) == 76);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, attacks) == 80);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, everything) == 84);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, supports) == 88);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, morale) == 92);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, picked) == 96);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, helps) == 100);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, converts) == 104);
FL_STATIC_ASSERT(offsetof(BwPlanner__35, denied) == 108);
typedef struct BwScan__36 { Float damage; Float defense; Float near_defense; Float near_damage; Float units; Float holds; Float attacked; Float wave; } BwScan__36; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScan__36) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScan__36) == 8);
FL_STATIC_ASSERT(offsetof(BwScan__36, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwScan__36, defense) == 8);
FL_STATIC_ASSERT(offsetof(BwScan__36, near_defense) == 16);
FL_STATIC_ASSERT(offsetof(BwScan__36, near_damage) == 24);
FL_STATIC_ASSERT(offsetof(BwScan__36, units) == 32);
FL_STATIC_ASSERT(offsetof(BwScan__36, holds) == 40);
FL_STATIC_ASSERT(offsetof(BwScan__36, attacked) == 48);
FL_STATIC_ASSERT(offsetof(BwScan__36, wave) == 56);
typedef struct BwOutlook__37 { Float damage; Float defense; Float enemies; Float allies; int32_t point; int32_t mine; int32_t own; int32_t spare; } BwOutlook__37; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOutlook__37) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOutlook__37) == 8);
FL_STATIC_ASSERT(offsetof(BwOutlook__37, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwOutlook__37, defense) == 8);
FL_STATIC_ASSERT(offsetof(BwOutlook__37, enemies) == 16);
FL_STATIC_ASSERT(offsetof(BwOutlook__37, allies) == 24);
FL_STATIC_ASSERT(offsetof(BwOutlook__37, point) == 32);
FL_STATIC_ASSERT(offsetof(BwOutlook__37, mine) == 36);
FL_STATIC_ASSERT(offsetof(BwOutlook__37, own) == 40);
FL_STATIC_ASSERT(offsetof(BwOutlook__37, spare) == 44);
typedef struct BwErrand__38 { Float wait; int32_t task; int32_t kind; int32_t from; int32_t to; int32_t units; int32_t spare; } BwErrand__38; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwErrand__38) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwErrand__38) == 8);
FL_STATIC_ASSERT(offsetof(BwErrand__38, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwErrand__38, task) == 8);
FL_STATIC_ASSERT(offsetof(BwErrand__38, kind) == 12);
FL_STATIC_ASSERT(offsetof(BwErrand__38, from) == 16);
FL_STATIC_ASSERT(offsetof(BwErrand__38, to) == 20);
FL_STATIC_ASSERT(offsetof(BwErrand__38, units) == 24);
FL_STATIC_ASSERT(offsetof(BwErrand__38, spare) == 28);
typedef struct BwPlanner__39 { Float attack_share; Float defense_share; Float attack_delay; Float defense_delay; Float breeds; Float pause; Float mistake; int32_t attack_least; int32_t defense_least; int32_t attack_points; int32_t defense_points; int32_t extra; int32_t most_attacks; int32_t attacks; int32_t everything; int32_t supports; int32_t morale; int32_t picked; int32_t helps; int32_t converts; int32_t denied; } BwPlanner__39; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwPlanner__39) == 112);
FL_STATIC_ASSERT(FL_ALIGNOF(BwPlanner__39) == 8);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, attack_share) == 0);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, defense_share) == 8);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, attack_delay) == 16);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, defense_delay) == 24);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, breeds) == 32);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, pause) == 40);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, mistake) == 48);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, attack_least) == 56);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, defense_least) == 60);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, attack_points) == 64);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, defense_points) == 68);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, extra) == 72);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, most_attacks) == 76);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, attacks) == 80);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, everything) == 84);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, supports) == 88);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, morale) == 92);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, picked) == 96);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, helps) == 100);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, converts) == 104);
FL_STATIC_ASSERT(offsetof(BwPlanner__39, denied) == 108);
typedef struct BwAim__40 { Fix x; Fix height; Fix z; int32_t point; int32_t other; } BwAim__40; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwAim__40) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwAim__40) == 8);
FL_STATIC_ASSERT(offsetof(BwAim__40, x) == 0);
FL_STATIC_ASSERT(offsetof(BwAim__40, height) == 8);
FL_STATIC_ASSERT(offsetof(BwAim__40, z) == 16);
FL_STATIC_ASSERT(offsetof(BwAim__40, point) == 24);
FL_STATIC_ASSERT(offsetof(BwAim__40, other) == 28);
typedef struct BwSpell__41 { Fix range; Fix duration; Fix percent; Fix amount; Fix cast_time; Fix tower_range; Fix map_width; Fix map_height; Fix view_x; Fix view_z; Fix view_width; Fix view_height; Fix luck_x; Fix luck_z; int32_t skill; int32_t levels; int32_t role; int32_t level; int32_t most_morale; } BwSpell__41; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpell__41) == 136);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpell__41) == 8);
FL_STATIC_ASSERT(offsetof(BwSpell__41, range) == 0);
FL_STATIC_ASSERT(offsetof(BwSpell__41, duration) == 8);
FL_STATIC_ASSERT(offsetof(BwSpell__41, percent) == 16);
FL_STATIC_ASSERT(offsetof(BwSpell__41, amount) == 24);
FL_STATIC_ASSERT(offsetof(BwSpell__41, cast_time) == 32);
FL_STATIC_ASSERT(offsetof(BwSpell__41, tower_range) == 40);
FL_STATIC_ASSERT(offsetof(BwSpell__41, map_width) == 48);
FL_STATIC_ASSERT(offsetof(BwSpell__41, map_height) == 56);
FL_STATIC_ASSERT(offsetof(BwSpell__41, view_x) == 64);
FL_STATIC_ASSERT(offsetof(BwSpell__41, view_z) == 72);
FL_STATIC_ASSERT(offsetof(BwSpell__41, view_width) == 80);
FL_STATIC_ASSERT(offsetof(BwSpell__41, view_height) == 88);
FL_STATIC_ASSERT(offsetof(BwSpell__41, luck_x) == 96);
FL_STATIC_ASSERT(offsetof(BwSpell__41, luck_z) == 104);
FL_STATIC_ASSERT(offsetof(BwSpell__41, skill) == 112);
FL_STATIC_ASSERT(offsetof(BwSpell__41, levels) == 116);
FL_STATIC_ASSERT(offsetof(BwSpell__41, role) == 120);
FL_STATIC_ASSERT(offsetof(BwSpell__41, level) == 124);
FL_STATIC_ASSERT(offsetof(BwSpell__41, most_morale) == 128);
typedef struct BwAim__42 { Float x; Float height; Float z; int32_t point; int32_t other; } BwAim__42; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwAim__42) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwAim__42) == 8);
FL_STATIC_ASSERT(offsetof(BwAim__42, x) == 0);
FL_STATIC_ASSERT(offsetof(BwAim__42, height) == 8);
FL_STATIC_ASSERT(offsetof(BwAim__42, z) == 16);
FL_STATIC_ASSERT(offsetof(BwAim__42, point) == 24);
FL_STATIC_ASSERT(offsetof(BwAim__42, other) == 28);
typedef struct BwSpell__43 { Float range; Float duration; Float percent; Float amount; Float cast_time; Float tower_range; Float map_width; Float map_height; Float view_x; Float view_z; Float view_width; Float view_height; Float luck_x; Float luck_z; int32_t skill; int32_t levels; int32_t role; int32_t level; int32_t most_morale; } BwSpell__43; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpell__43) == 136);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpell__43) == 8);
FL_STATIC_ASSERT(offsetof(BwSpell__43, range) == 0);
FL_STATIC_ASSERT(offsetof(BwSpell__43, duration) == 8);
FL_STATIC_ASSERT(offsetof(BwSpell__43, percent) == 16);
FL_STATIC_ASSERT(offsetof(BwSpell__43, amount) == 24);
FL_STATIC_ASSERT(offsetof(BwSpell__43, cast_time) == 32);
FL_STATIC_ASSERT(offsetof(BwSpell__43, tower_range) == 40);
FL_STATIC_ASSERT(offsetof(BwSpell__43, map_width) == 48);
FL_STATIC_ASSERT(offsetof(BwSpell__43, map_height) == 56);
FL_STATIC_ASSERT(offsetof(BwSpell__43, view_x) == 64);
FL_STATIC_ASSERT(offsetof(BwSpell__43, view_z) == 72);
FL_STATIC_ASSERT(offsetof(BwSpell__43, view_width) == 80);
FL_STATIC_ASSERT(offsetof(BwSpell__43, view_height) == 88);
FL_STATIC_ASSERT(offsetof(BwSpell__43, luck_x) == 96);
FL_STATIC_ASSERT(offsetof(BwSpell__43, luck_z) == 104);
FL_STATIC_ASSERT(offsetof(BwSpell__43, skill) == 112);
FL_STATIC_ASSERT(offsetof(BwSpell__43, levels) == 116);
FL_STATIC_ASSERT(offsetof(BwSpell__43, role) == 120);
FL_STATIC_ASSERT(offsetof(BwSpell__43, level) == 124);
FL_STATIC_ASSERT(offsetof(BwSpell__43, most_morale) == 128);
typedef struct BwLook { int32_t tick; int32_t point; int32_t kind; } BwLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwLook) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(BwLook) == 4);
FL_STATIC_ASSERT(offsetof(BwLook, tick) == 0);
FL_STATIC_ASSERT(offsetof(BwLook, point) == 4);
FL_STATIC_ASSERT(offsetof(BwLook, kind) == 8);
typedef struct BwMove { int32_t tick; int32_t kind; int32_t from; int32_t to; } BwMove; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMove) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMove) == 4);
FL_STATIC_ASSERT(offsetof(BwMove, tick) == 0);
FL_STATIC_ASSERT(offsetof(BwMove, kind) == 4);
FL_STATIC_ASSERT(offsetof(BwMove, from) == 8);
FL_STATIC_ASSERT(offsetof(BwMove, to) == 12);
typedef struct BwElement { int32_t group; int32_t all; int32_t when; int32_t deeds; } BwElement; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwElement) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BwElement) == 4);
FL_STATIC_ASSERT(offsetof(BwElement, group) == 0);
FL_STATIC_ASSERT(offsetof(BwElement, all) == 4);
FL_STATIC_ASSERT(offsetof(BwElement, when) == 8);
FL_STATIC_ASSERT(offsetof(BwElement, deeds) == 12);
typedef struct BwWhen__44 { Fix value; Fix progress; int32_t kind; int32_t name; int32_t compare; int32_t point; int32_t from; int32_t to; int32_t least; int32_t outside; int32_t who; int32_t spare; } BwWhen__44; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwWhen__44) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwWhen__44) == 8);
FL_STATIC_ASSERT(offsetof(BwWhen__44, value) == 0);
FL_STATIC_ASSERT(offsetof(BwWhen__44, progress) == 8);
FL_STATIC_ASSERT(offsetof(BwWhen__44, kind) == 16);
FL_STATIC_ASSERT(offsetof(BwWhen__44, name) == 20);
FL_STATIC_ASSERT(offsetof(BwWhen__44, compare) == 24);
FL_STATIC_ASSERT(offsetof(BwWhen__44, point) == 28);
FL_STATIC_ASSERT(offsetof(BwWhen__44, from) == 32);
FL_STATIC_ASSERT(offsetof(BwWhen__44, to) == 36);
FL_STATIC_ASSERT(offsetof(BwWhen__44, least) == 40);
FL_STATIC_ASSERT(offsetof(BwWhen__44, outside) == 44);
FL_STATIC_ASSERT(offsetof(BwWhen__44, who) == 48);
FL_STATIC_ASSERT(offsetof(BwWhen__44, spare) == 52);
typedef struct BwDeed__45 { Fix value; int32_t kind; int32_t name; } BwDeed__45; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwDeed__45) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BwDeed__45) == 8);
FL_STATIC_ASSERT(offsetof(BwDeed__45, value) == 0);
FL_STATIC_ASSERT(offsetof(BwDeed__45, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwDeed__45, name) == 12);
typedef struct BwSwitch { int32_t deed; int32_t group; int32_t on; } BwSwitch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSwitch) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSwitch) == 4);
FL_STATIC_ASSERT(offsetof(BwSwitch, deed) == 0);
FL_STATIC_ASSERT(offsetof(BwSwitch, group) == 4);
FL_STATIC_ASSERT(offsetof(BwSwitch, on) == 8);
typedef struct BwClock__46 { Fix left; Fix value; int32_t state; int32_t known; } BwClock__46; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwClock__46) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwClock__46) == 8);
FL_STATIC_ASSERT(offsetof(BwClock__46, left) == 0);
FL_STATIC_ASSERT(offsetof(BwClock__46, value) == 8);
FL_STATIC_ASSERT(offsetof(BwClock__46, state) == 16);
FL_STATIC_ASSERT(offsetof(BwClock__46, known) == 20);
typedef struct BwCheck { int32_t kind; int32_t compare; int32_t by; } BwCheck; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwCheck) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(BwCheck) == 4);
FL_STATIC_ASSERT(offsetof(BwCheck, kind) == 0);
FL_STATIC_ASSERT(offsetof(BwCheck, compare) == 4);
FL_STATIC_ASSERT(offsetof(BwCheck, by) == 8);
typedef struct BwWhen__47 { Float value; Float progress; int32_t kind; int32_t name; int32_t compare; int32_t point; int32_t from; int32_t to; int32_t least; int32_t outside; int32_t who; int32_t spare; } BwWhen__47; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwWhen__47) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwWhen__47) == 8);
FL_STATIC_ASSERT(offsetof(BwWhen__47, value) == 0);
FL_STATIC_ASSERT(offsetof(BwWhen__47, progress) == 8);
FL_STATIC_ASSERT(offsetof(BwWhen__47, kind) == 16);
FL_STATIC_ASSERT(offsetof(BwWhen__47, name) == 20);
FL_STATIC_ASSERT(offsetof(BwWhen__47, compare) == 24);
FL_STATIC_ASSERT(offsetof(BwWhen__47, point) == 28);
FL_STATIC_ASSERT(offsetof(BwWhen__47, from) == 32);
FL_STATIC_ASSERT(offsetof(BwWhen__47, to) == 36);
FL_STATIC_ASSERT(offsetof(BwWhen__47, least) == 40);
FL_STATIC_ASSERT(offsetof(BwWhen__47, outside) == 44);
FL_STATIC_ASSERT(offsetof(BwWhen__47, who) == 48);
FL_STATIC_ASSERT(offsetof(BwWhen__47, spare) == 52);
typedef struct BwDeed__48 { Float value; int32_t kind; int32_t name; } BwDeed__48; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwDeed__48) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BwDeed__48) == 8);
FL_STATIC_ASSERT(offsetof(BwDeed__48, value) == 0);
FL_STATIC_ASSERT(offsetof(BwDeed__48, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwDeed__48, name) == 12);
typedef struct BwClock__49 { Float left; Float value; int32_t state; int32_t known; } BwClock__49; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwClock__49) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwClock__49) == 8);
FL_STATIC_ASSERT(offsetof(BwClock__49, left) == 0);
FL_STATIC_ASSERT(offsetof(BwClock__49, value) == 8);
FL_STATIC_ASSERT(offsetof(BwClock__49, state) == 16);
FL_STATIC_ASSERT(offsetof(BwClock__49, known) == 20);
#ifndef FL_TYPE_fl_arr_BwState__12
#define FL_TYPE_fl_arr_BwState__12
typedef struct { BwState__12 *ptr; int64_t len; } fl_arr_BwState__12;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwState__12) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSpot__14
#define FL_TYPE_fl_arr_BwSpot__14
typedef struct { BwSpot__14 *ptr; int64_t len; } fl_arr_BwSpot__14;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSpot__14) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwPlan
#define FL_TYPE_fl_arr_BwPlan
typedef struct { BwPlan *ptr; int64_t len; } fl_arr_BwPlan;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwPlan) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwGun__15
#define FL_TYPE_fl_arr_BwGun__15
typedef struct { BwGun__15 *ptr; int64_t len; } fl_arr_BwGun__15;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwGun__15) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSide__16
#define FL_TYPE_fl_arr_BwSide__16
typedef struct { BwSide__16 *ptr; int64_t len; } fl_arr_BwSide__16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSide__16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwMarch__17
#define FL_TYPE_fl_arr_BwMarch__17
typedef struct { BwMarch__17 *ptr; int64_t len; } fl_arr_BwMarch__17;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwMarch__17) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Fix
#define FL_TYPE_fl_arr_Fix
typedef struct { Fix *ptr; int64_t len; } fl_arr_Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Fix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Flat__18
#define FL_TYPE_fl_arr_Flat__18
typedef struct { Flat__18 *ptr; int64_t len; } fl_arr_Flat__18;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flat__18) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwTimes__19
#define FL_TYPE_fl_arr_BwTimes__19
typedef struct { BwTimes__19 *ptr; int64_t len; } fl_arr_BwTimes__19;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwTimes__19) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOrder__20
#define FL_TYPE_fl_arr_BwOrder__20
typedef struct { BwOrder__20 *ptr; int64_t len; } fl_arr_BwOrder__20;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOrder__20) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwState__22
#define FL_TYPE_fl_arr_BwState__22
typedef struct { BwState__22 *ptr; int64_t len; } fl_arr_BwState__22;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwState__22) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSpot__24
#define FL_TYPE_fl_arr_BwSpot__24
typedef struct { BwSpot__24 *ptr; int64_t len; } fl_arr_BwSpot__24;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSpot__24) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwGun__25
#define FL_TYPE_fl_arr_BwGun__25
typedef struct { BwGun__25 *ptr; int64_t len; } fl_arr_BwGun__25;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwGun__25) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSide__26
#define FL_TYPE_fl_arr_BwSide__26
typedef struct { BwSide__26 *ptr; int64_t len; } fl_arr_BwSide__26;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSide__26) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwMarch__27
#define FL_TYPE_fl_arr_BwMarch__27
typedef struct { BwMarch__27 *ptr; int64_t len; } fl_arr_BwMarch__27;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwMarch__27) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Flat__28
#define FL_TYPE_fl_arr_Flat__28
typedef struct { Flat__28 *ptr; int64_t len; } fl_arr_Flat__28;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flat__28) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwTimes__29
#define FL_TYPE_fl_arr_BwTimes__29
typedef struct { BwTimes__29 *ptr; int64_t len; } fl_arr_BwTimes__29;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwTimes__29) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOrder__30
#define FL_TYPE_fl_arr_BwOrder__30
typedef struct { BwOrder__30 *ptr; int64_t len; } fl_arr_BwOrder__30;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOrder__30) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwStep
#define FL_TYPE_fl_arr_BwStep
typedef struct { BwStep *ptr; int64_t len; } fl_arr_BwStep;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwStep) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwScan__32
#define FL_TYPE_fl_arr_BwScan__32
typedef struct { BwScan__32 *ptr; int64_t len; } fl_arr_BwScan__32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwScan__32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOutlook__33
#define FL_TYPE_fl_arr_BwOutlook__33
typedef struct { BwOutlook__33 *ptr; int64_t len; } fl_arr_BwOutlook__33;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOutlook__33) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwErrand__34
#define FL_TYPE_fl_arr_BwErrand__34
typedef struct { BwErrand__34 *ptr; int64_t len; } fl_arr_BwErrand__34;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwErrand__34) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwScan__36
#define FL_TYPE_fl_arr_BwScan__36
typedef struct { BwScan__36 *ptr; int64_t len; } fl_arr_BwScan__36;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwScan__36) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOutlook__37
#define FL_TYPE_fl_arr_BwOutlook__37
typedef struct { BwOutlook__37 *ptr; int64_t len; } fl_arr_BwOutlook__37;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOutlook__37) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwErrand__38
#define FL_TYPE_fl_arr_BwErrand__38
typedef struct { BwErrand__38 *ptr; int64_t len; } fl_arr_BwErrand__38;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwErrand__38) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwAim__40
#define FL_TYPE_fl_arr_BwAim__40
typedef struct { BwAim__40 *ptr; int64_t len; } fl_arr_BwAim__40;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwAim__40) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwAim__42
#define FL_TYPE_fl_arr_BwAim__42
typedef struct { BwAim__42 *ptr; int64_t len; } fl_arr_BwAim__42;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwAim__42) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwLook
#define FL_TYPE_fl_arr_BwLook
typedef struct { BwLook *ptr; int64_t len; } fl_arr_BwLook;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwLook) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwMove
#define FL_TYPE_fl_arr_BwMove
typedef struct { BwMove *ptr; int64_t len; } fl_arr_BwMove;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwMove) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwElement
#define FL_TYPE_fl_arr_BwElement
typedef struct { BwElement *ptr; int64_t len; } fl_arr_BwElement;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwElement) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwWhen__44
#define FL_TYPE_fl_arr_BwWhen__44
typedef struct { BwWhen__44 *ptr; int64_t len; } fl_arr_BwWhen__44;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwWhen__44) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwDeed__45
#define FL_TYPE_fl_arr_BwDeed__45
typedef struct { BwDeed__45 *ptr; int64_t len; } fl_arr_BwDeed__45;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwDeed__45) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSwitch
#define FL_TYPE_fl_arr_BwSwitch
typedef struct { BwSwitch *ptr; int64_t len; } fl_arr_BwSwitch;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSwitch) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwClock__46
#define FL_TYPE_fl_arr_BwClock__46
typedef struct { BwClock__46 *ptr; int64_t len; } fl_arr_BwClock__46;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwClock__46) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwCheck
#define FL_TYPE_fl_arr_BwCheck
typedef struct { BwCheck *ptr; int64_t len; } fl_arr_BwCheck;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwCheck) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwWhen__47
#define FL_TYPE_fl_arr_BwWhen__47
typedef struct { BwWhen__47 *ptr; int64_t len; } fl_arr_BwWhen__47;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwWhen__47) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwDeed__48
#define FL_TYPE_fl_arr_BwDeed__48
typedef struct { BwDeed__48 *ptr; int64_t len; } fl_arr_BwDeed__48;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwDeed__48) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwClock__49
#define FL_TYPE_fl_arr_BwClock__49
typedef struct { BwClock__49 *ptr; int64_t len; } fl_arr_BwClock__49;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwClock__49) == FL_ALIGNOF(int64_t));
#endif

/* the library: nemi_bunker_wars_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_BUNKER_WARS_FDG_ABI_VERSION 1u
uint32_t nemi_bunker_wars_fdg_abi_version(void); /* compare before calling the library */
void nemi_bunker_wars_fdg_init(void);
void nemi_bunker_wars_fdg_keep(void); /* what calls on this thread made so far stays until nemi_bunker_wars_fdg_thread_end */
void nemi_bunker_wars_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_bunker_wars_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_bunker_wars_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_bunker_wars_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */

/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwState__12 nemi_bw_look(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_int reserved, Fix near, fl_arr_int coming, fl_arr_BwTimes__19 times);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwOrder__20 nemi_bw_think(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, BwMind__21 m, fl_arr_BwState__12 states, fl_arr_int coming, fl_arr_Fix attack_after, fl_arr_Fix factor, fl_arr_int slots, fl_arr_Fix hill, fl_arr_int side);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_losses(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to, int32_t count, int32_t owner);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwState__22 nemi_bw_look_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_int reserved, Float near, fl_arr_int coming, fl_arr_BwTimes__29 times);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwOrder__30 nemi_bw_think_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, BwMind__31 m, fl_arr_BwState__22 states, fl_arr_int coming, fl_arr_Float attack_after, fl_arr_Float factor, fl_arr_int slots, fl_arr_Float hill, fl_arr_int side);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_losses_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to, int32_t count, int32_t owner);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwStep nemi_bw_ashley(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_Fix breed, fl_arr_int busy, fl_arr_int needs);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwScan__32 nemi_bw_scan(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, Fix breeds, Fix delay, fl_arr_int ignore, fl_arr_BwOutlook__33 outlook);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_clusters(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, Fix mistake, fl_arr_BwScan__32 scans, fl_arr_BwOutlook__33 outlook);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwErrand__34 nemi_bw_plan(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, BwPlanner__35 m, int32_t job, fl_arr_BwScan__32 scans, fl_arr_BwOutlook__33 outlook, fl_arr_int clusters, fl_arr_int reserved, fl_arr_int tasked, fl_arr_int sources, fl_arr_int targets, fl_arr_int ignore, fl_arr_int tally);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_build(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, BwPlanner__35 m, fl_arr_BwScan__32 scans, fl_arr_BwOutlook__33 outlook, fl_arr_int reserved);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwStep nemi_bw_ashley_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_Float breed, fl_arr_int busy, fl_arr_int needs);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwScan__36 nemi_bw_scan_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, Float breeds, Float delay, fl_arr_int ignore, fl_arr_BwOutlook__37 outlook);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_clusters_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, Float mistake, fl_arr_BwScan__36 scans, fl_arr_BwOutlook__37 outlook);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwErrand__38 nemi_bw_plan_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, BwPlanner__39 m, int32_t job, fl_arr_BwScan__36 scans, fl_arr_BwOutlook__37 outlook, fl_arr_int clusters, fl_arr_int reserved, fl_arr_int tasked, fl_arr_int sources, fl_arr_int targets, fl_arr_int ignore, fl_arr_int tally);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_build_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, BwPlanner__39 m, fl_arr_BwScan__36 scans, fl_arr_BwOutlook__37 outlook, fl_arr_int reserved);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwAim__40 nemi_bw_aim(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, BwSpell__41 spell, fl_arr_BwState__12 states, fl_arr_BwTimes__19 times, fl_arr_Flat__18 units, fl_arr_int first, fl_arr_int charms, fl_arr_int marks, fl_arr_Fix memory, fl_arr_int drawn);
int32_t nemi_bw_clicked(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, Fix x, Fix z);
void nemi_bw_started(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, int32_t skill, int32_t last, fl_arr_int best);
bool nemi_bw_worth_a_gun(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to);
int32_t nemi_bw_lead_away(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_Fix geometry, int32_t from, int32_t owner, int32_t count, Fix far);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwAim__42 nemi_bw_aim_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, BwSpell__43 spell, fl_arr_BwState__22 states, fl_arr_BwTimes__29 times, fl_arr_Flat__28 units, fl_arr_int first, fl_arr_int charms, fl_arr_int marks, fl_arr_Float memory, fl_arr_int drawn);
int32_t nemi_bw_clicked_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, Float x, Float z);
void nemi_bw_started_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, int32_t skill, int32_t last, fl_arr_int best);
bool nemi_bw_worth_a_gun_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to);
int32_t nemi_bw_lead_away_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_Float geometry, int32_t from, int32_t owner, int32_t count, Float far);
int32_t nemi_bw_mode(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_opening(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_BwLook looks, fl_arr_BwMove moves, int32_t next, int32_t now);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_fire(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_BwElement elements, fl_arr_BwWhen__44 when, fl_arr_BwDeed__45 deeds, fl_arr_BwSwitch switches, fl_arr_u8 groups, fl_arr_u8 done, fl_arr_u8 owners, fl_arr_u8 before, fl_arr_BwClock__46 clocks, Fix passed);
bool nemi_bw_gives_up(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_BwCheck checks);
int32_t nemi_bw_develops(BwScene__13 s, fl_arr_BwSpot__14 spots, fl_arr_BwPlan plans, fl_arr_BwGun__15 guns, fl_arr_BwSide__16 sides, fl_arr_BwMarch__17 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__18 corners, fl_arr_int cover, fl_arr_int beside, int32_t state, int32_t target, fl_arr_int side, fl_arr_int bots, fl_arr_u8 taken, bool first);
int32_t nemi_bw_mode_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_opening_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_BwLook looks, fl_arr_BwMove moves, int32_t next, int32_t now);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_fire_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_BwElement elements, fl_arr_BwWhen__47 when, fl_arr_BwDeed__48 deeds, fl_arr_BwSwitch switches, fl_arr_u8 groups, fl_arr_u8 done, fl_arr_u8 owners, fl_arr_u8 before, fl_arr_BwClock__49 clocks, Float passed);
bool nemi_bw_gives_up_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_BwCheck checks);
int32_t nemi_bw_develops_float(BwScene__23 s, fl_arr_BwSpot__24 spots, fl_arr_BwPlan plans, fl_arr_BwGun__25 guns, fl_arr_BwSide__26 sides, fl_arr_BwMarch__27 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__28 corners, fl_arr_int cover, fl_arr_int beside, int32_t state, int32_t target, fl_arr_int side, fl_arr_int bots, fl_arr_u8 taken, bool first);

#ifdef __cplusplus
}
#endif
#endif
