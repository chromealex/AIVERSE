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
typedef struct BwState__13 { Fix available; Fix attack_coming; Fix defense_coming; Fix attack; Fix defense; int32_t coming; int32_t attackers; int32_t defenders; int32_t enemy; } BwState__13; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwState__13) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwState__13) == 8);
FL_STATIC_ASSERT(offsetof(BwState__13, available) == 0);
FL_STATIC_ASSERT(offsetof(BwState__13, attack_coming) == 8);
FL_STATIC_ASSERT(offsetof(BwState__13, defense_coming) == 16);
FL_STATIC_ASSERT(offsetof(BwState__13, attack) == 24);
FL_STATIC_ASSERT(offsetof(BwState__13, defense) == 32);
FL_STATIC_ASSERT(offsetof(BwState__13, coming) == 40);
FL_STATIC_ASSERT(offsetof(BwState__13, attackers) == 44);
FL_STATIC_ASSERT(offsetof(BwState__13, defenders) == 48);
FL_STATIC_ASSERT(offsetof(BwState__13, enemy) == 52);
typedef struct BwScene__14 { Fix time; Fix row_distance; Fix release; int32_t rows; int32_t slots; int32_t me; } BwScene__14; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScene__14) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScene__14) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__14, time) == 0);
FL_STATIC_ASSERT(offsetof(BwScene__14, row_distance) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__14, release) == 16);
FL_STATIC_ASSERT(offsetof(BwScene__14, rows) == 24);
FL_STATIC_ASSERT(offsetof(BwScene__14, slots) == 28);
FL_STATIC_ASSERT(offsetof(BwScene__14, me) == 32);
typedef struct BwSpot__15 { Fix defense; Fix next_defense; Fix production; Fix screen_time; int32_t kind; int32_t owner; int32_t role; int32_t level; int32_t units; int32_t room; int32_t leaving; int32_t on_screen; } BwSpot__15; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpot__15) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpot__15) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__15, defense) == 0);
FL_STATIC_ASSERT(offsetof(BwSpot__15, next_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__15, production) == 16);
FL_STATIC_ASSERT(offsetof(BwSpot__15, screen_time) == 24);
FL_STATIC_ASSERT(offsetof(BwSpot__15, kind) == 32);
FL_STATIC_ASSERT(offsetof(BwSpot__15, owner) == 36);
FL_STATIC_ASSERT(offsetof(BwSpot__15, role) == 40);
FL_STATIC_ASSERT(offsetof(BwSpot__15, level) == 44);
FL_STATIC_ASSERT(offsetof(BwSpot__15, units) == 48);
FL_STATIC_ASSERT(offsetof(BwSpot__15, room) == 52);
FL_STATIC_ASSERT(offsetof(BwSpot__15, leaving) == 56);
FL_STATIC_ASSERT(offsetof(BwSpot__15, on_screen) == 60);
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
typedef struct BwGun__16 { Fix x; Fix height; Fix z; Fix range; Fix cooldown; int32_t shoots; int32_t spare; } BwGun__16; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwGun__16) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwGun__16) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__16, x) == 0);
FL_STATIC_ASSERT(offsetof(BwGun__16, height) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__16, z) == 16);
FL_STATIC_ASSERT(offsetof(BwGun__16, range) == 24);
FL_STATIC_ASSERT(offsetof(BwGun__16, cooldown) == 32);
FL_STATIC_ASSERT(offsetof(BwGun__16, shoots) == 40);
FL_STATIC_ASSERT(offsetof(BwGun__16, spare) == 44);
typedef struct BwSide__17 { Fix damage; Fix speed; Fix morale; int32_t alive; int32_t neutral; int32_t team; int32_t units; int32_t room; int32_t smithies; int32_t morale_level; int32_t unit; } BwSide__17; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSide__17) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSide__17) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__17, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwSide__17, speed) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__17, morale) == 16);
FL_STATIC_ASSERT(offsetof(BwSide__17, alive) == 24);
FL_STATIC_ASSERT(offsetof(BwSide__17, neutral) == 28);
FL_STATIC_ASSERT(offsetof(BwSide__17, team) == 32);
FL_STATIC_ASSERT(offsetof(BwSide__17, units) == 36);
FL_STATIC_ASSERT(offsetof(BwSide__17, room) == 40);
FL_STATIC_ASSERT(offsetof(BwSide__17, smithies) == 44);
FL_STATIC_ASSERT(offsetof(BwSide__17, morale_level) == 48);
FL_STATIC_ASSERT(offsetof(BwSide__17, unit) == 52);
typedef struct BwMarch__18 { Fix nearest; Fix farthest; Fix length; int32_t id; int32_t owner; int32_t from; int32_t to; int32_t outside; int32_t inside; int32_t fake; int32_t spare; } BwMarch__18; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMarch__18) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMarch__18) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__18, nearest) == 0);
FL_STATIC_ASSERT(offsetof(BwMarch__18, farthest) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__18, length) == 16);
FL_STATIC_ASSERT(offsetof(BwMarch__18, id) == 24);
FL_STATIC_ASSERT(offsetof(BwMarch__18, owner) == 28);
FL_STATIC_ASSERT(offsetof(BwMarch__18, from) == 32);
FL_STATIC_ASSERT(offsetof(BwMarch__18, to) == 36);
FL_STATIC_ASSERT(offsetof(BwMarch__18, outside) == 40);
FL_STATIC_ASSERT(offsetof(BwMarch__18, inside) == 44);
FL_STATIC_ASSERT(offsetof(BwMarch__18, fake) == 48);
FL_STATIC_ASSERT(offsetof(BwMarch__18, spare) == 52);
typedef struct Flat__19 { Fix x; Fix y; } Flat__19; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__19) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__19) == 8);
FL_STATIC_ASSERT(offsetof(Flat__19, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__19, y) == 8);
typedef struct BwTimes__20 { Fix first_attack; Fix first_defense; Fix last_attack; Fix last_defense; } BwTimes__20; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwTimes__20) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwTimes__20) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__20, first_attack) == 0);
FL_STATIC_ASSERT(offsetof(BwTimes__20, first_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__20, last_attack) == 16);
FL_STATIC_ASSERT(offsetof(BwTimes__20, last_defense) == 24);
typedef struct BwOrder__21 { Fix wait; int32_t kind; int32_t from; int32_t to; int32_t units; } BwOrder__21; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOrder__21) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOrder__21) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__21, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwOrder__21, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__21, from) == 12);
FL_STATIC_ASSERT(offsetof(BwOrder__21, to) == 16);
FL_STATIC_ASSERT(offsetof(BwOrder__21, units) == 20);
typedef struct BwMind__22 { Fix safety; Fix reserve; Fix scan; Fix defend_time; Fix tower_factor; Fix smithy_factor; Fix distance_factor; Fix upgrade_after; Fix frost_every; Fix frost_rest; Fix develop; Fix near; Fix far; Fix hill_goal; int32_t min_group; int32_t attacks; int32_t defenses; int32_t one_upgrade; int32_t structured; int32_t converts; int32_t frost_attacks; int32_t frost_defenses; int32_t custom; int32_t mode; int32_t state; int32_t target; int32_t attacking; int32_t own_points; int32_t players; } BwMind__22; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMind__22) == 176);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMind__22) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__22, safety) == 0);
FL_STATIC_ASSERT(offsetof(BwMind__22, reserve) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__22, scan) == 16);
FL_STATIC_ASSERT(offsetof(BwMind__22, defend_time) == 24);
FL_STATIC_ASSERT(offsetof(BwMind__22, tower_factor) == 32);
FL_STATIC_ASSERT(offsetof(BwMind__22, smithy_factor) == 40);
FL_STATIC_ASSERT(offsetof(BwMind__22, distance_factor) == 48);
FL_STATIC_ASSERT(offsetof(BwMind__22, upgrade_after) == 56);
FL_STATIC_ASSERT(offsetof(BwMind__22, frost_every) == 64);
FL_STATIC_ASSERT(offsetof(BwMind__22, frost_rest) == 72);
FL_STATIC_ASSERT(offsetof(BwMind__22, develop) == 80);
FL_STATIC_ASSERT(offsetof(BwMind__22, near) == 88);
FL_STATIC_ASSERT(offsetof(BwMind__22, far) == 96);
FL_STATIC_ASSERT(offsetof(BwMind__22, hill_goal) == 104);
FL_STATIC_ASSERT(offsetof(BwMind__22, min_group) == 112);
FL_STATIC_ASSERT(offsetof(BwMind__22, attacks) == 116);
FL_STATIC_ASSERT(offsetof(BwMind__22, defenses) == 120);
FL_STATIC_ASSERT(offsetof(BwMind__22, one_upgrade) == 124);
FL_STATIC_ASSERT(offsetof(BwMind__22, structured) == 128);
FL_STATIC_ASSERT(offsetof(BwMind__22, converts) == 132);
FL_STATIC_ASSERT(offsetof(BwMind__22, frost_attacks) == 136);
FL_STATIC_ASSERT(offsetof(BwMind__22, frost_defenses) == 140);
FL_STATIC_ASSERT(offsetof(BwMind__22, custom) == 144);
FL_STATIC_ASSERT(offsetof(BwMind__22, mode) == 148);
FL_STATIC_ASSERT(offsetof(BwMind__22, state) == 152);
FL_STATIC_ASSERT(offsetof(BwMind__22, target) == 156);
FL_STATIC_ASSERT(offsetof(BwMind__22, attacking) == 160);
FL_STATIC_ASSERT(offsetof(BwMind__22, own_points) == 164);
FL_STATIC_ASSERT(offsetof(BwMind__22, players) == 168);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct BwState__23 { Float available; Float attack_coming; Float defense_coming; Float attack; Float defense; int32_t coming; int32_t attackers; int32_t defenders; int32_t enemy; } BwState__23; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwState__23) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwState__23) == 8);
FL_STATIC_ASSERT(offsetof(BwState__23, available) == 0);
FL_STATIC_ASSERT(offsetof(BwState__23, attack_coming) == 8);
FL_STATIC_ASSERT(offsetof(BwState__23, defense_coming) == 16);
FL_STATIC_ASSERT(offsetof(BwState__23, attack) == 24);
FL_STATIC_ASSERT(offsetof(BwState__23, defense) == 32);
FL_STATIC_ASSERT(offsetof(BwState__23, coming) == 40);
FL_STATIC_ASSERT(offsetof(BwState__23, attackers) == 44);
FL_STATIC_ASSERT(offsetof(BwState__23, defenders) == 48);
FL_STATIC_ASSERT(offsetof(BwState__23, enemy) == 52);
typedef struct BwScene__24 { Float time; Float row_distance; Float release; int32_t rows; int32_t slots; int32_t me; } BwScene__24; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScene__24) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScene__24) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__24, time) == 0);
FL_STATIC_ASSERT(offsetof(BwScene__24, row_distance) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__24, release) == 16);
FL_STATIC_ASSERT(offsetof(BwScene__24, rows) == 24);
FL_STATIC_ASSERT(offsetof(BwScene__24, slots) == 28);
FL_STATIC_ASSERT(offsetof(BwScene__24, me) == 32);
typedef struct BwSpot__25 { Float defense; Float next_defense; Float production; Float screen_time; int32_t kind; int32_t owner; int32_t role; int32_t level; int32_t units; int32_t room; int32_t leaving; int32_t on_screen; } BwSpot__25; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpot__25) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpot__25) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__25, defense) == 0);
FL_STATIC_ASSERT(offsetof(BwSpot__25, next_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__25, production) == 16);
FL_STATIC_ASSERT(offsetof(BwSpot__25, screen_time) == 24);
FL_STATIC_ASSERT(offsetof(BwSpot__25, kind) == 32);
FL_STATIC_ASSERT(offsetof(BwSpot__25, owner) == 36);
FL_STATIC_ASSERT(offsetof(BwSpot__25, role) == 40);
FL_STATIC_ASSERT(offsetof(BwSpot__25, level) == 44);
FL_STATIC_ASSERT(offsetof(BwSpot__25, units) == 48);
FL_STATIC_ASSERT(offsetof(BwSpot__25, room) == 52);
FL_STATIC_ASSERT(offsetof(BwSpot__25, leaving) == 56);
FL_STATIC_ASSERT(offsetof(BwSpot__25, on_screen) == 60);
typedef struct BwGun__26 { Float x; Float height; Float z; Float range; Float cooldown; int32_t shoots; int32_t spare; } BwGun__26; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwGun__26) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwGun__26) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__26, x) == 0);
FL_STATIC_ASSERT(offsetof(BwGun__26, height) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__26, z) == 16);
FL_STATIC_ASSERT(offsetof(BwGun__26, range) == 24);
FL_STATIC_ASSERT(offsetof(BwGun__26, cooldown) == 32);
FL_STATIC_ASSERT(offsetof(BwGun__26, shoots) == 40);
FL_STATIC_ASSERT(offsetof(BwGun__26, spare) == 44);
typedef struct BwSide__27 { Float damage; Float speed; Float morale; int32_t alive; int32_t neutral; int32_t team; int32_t units; int32_t room; int32_t smithies; int32_t morale_level; int32_t unit; } BwSide__27; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSide__27) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSide__27) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__27, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwSide__27, speed) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__27, morale) == 16);
FL_STATIC_ASSERT(offsetof(BwSide__27, alive) == 24);
FL_STATIC_ASSERT(offsetof(BwSide__27, neutral) == 28);
FL_STATIC_ASSERT(offsetof(BwSide__27, team) == 32);
FL_STATIC_ASSERT(offsetof(BwSide__27, units) == 36);
FL_STATIC_ASSERT(offsetof(BwSide__27, room) == 40);
FL_STATIC_ASSERT(offsetof(BwSide__27, smithies) == 44);
FL_STATIC_ASSERT(offsetof(BwSide__27, morale_level) == 48);
FL_STATIC_ASSERT(offsetof(BwSide__27, unit) == 52);
typedef struct BwMarch__28 { Float nearest; Float farthest; Float length; int32_t id; int32_t owner; int32_t from; int32_t to; int32_t outside; int32_t inside; int32_t fake; int32_t spare; } BwMarch__28; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMarch__28) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMarch__28) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__28, nearest) == 0);
FL_STATIC_ASSERT(offsetof(BwMarch__28, farthest) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__28, length) == 16);
FL_STATIC_ASSERT(offsetof(BwMarch__28, id) == 24);
FL_STATIC_ASSERT(offsetof(BwMarch__28, owner) == 28);
FL_STATIC_ASSERT(offsetof(BwMarch__28, from) == 32);
FL_STATIC_ASSERT(offsetof(BwMarch__28, to) == 36);
FL_STATIC_ASSERT(offsetof(BwMarch__28, outside) == 40);
FL_STATIC_ASSERT(offsetof(BwMarch__28, inside) == 44);
FL_STATIC_ASSERT(offsetof(BwMarch__28, fake) == 48);
FL_STATIC_ASSERT(offsetof(BwMarch__28, spare) == 52);
typedef struct Flat__29 { Float x; Float y; } Flat__29; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__29) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__29) == 8);
FL_STATIC_ASSERT(offsetof(Flat__29, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__29, y) == 8);
typedef struct BwTimes__30 { Float first_attack; Float first_defense; Float last_attack; Float last_defense; } BwTimes__30; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwTimes__30) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwTimes__30) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__30, first_attack) == 0);
FL_STATIC_ASSERT(offsetof(BwTimes__30, first_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__30, last_attack) == 16);
FL_STATIC_ASSERT(offsetof(BwTimes__30, last_defense) == 24);
typedef struct BwOrder__31 { Float wait; int32_t kind; int32_t from; int32_t to; int32_t units; } BwOrder__31; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOrder__31) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOrder__31) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__31, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwOrder__31, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__31, from) == 12);
FL_STATIC_ASSERT(offsetof(BwOrder__31, to) == 16);
FL_STATIC_ASSERT(offsetof(BwOrder__31, units) == 20);
typedef struct BwMind__32 { Float safety; Float reserve; Float scan; Float defend_time; Float tower_factor; Float smithy_factor; Float distance_factor; Float upgrade_after; Float frost_every; Float frost_rest; Float develop; Float near; Float far; Float hill_goal; int32_t min_group; int32_t attacks; int32_t defenses; int32_t one_upgrade; int32_t structured; int32_t converts; int32_t frost_attacks; int32_t frost_defenses; int32_t custom; int32_t mode; int32_t state; int32_t target; int32_t attacking; int32_t own_points; int32_t players; } BwMind__32; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMind__32) == 176);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMind__32) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__32, safety) == 0);
FL_STATIC_ASSERT(offsetof(BwMind__32, reserve) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__32, scan) == 16);
FL_STATIC_ASSERT(offsetof(BwMind__32, defend_time) == 24);
FL_STATIC_ASSERT(offsetof(BwMind__32, tower_factor) == 32);
FL_STATIC_ASSERT(offsetof(BwMind__32, smithy_factor) == 40);
FL_STATIC_ASSERT(offsetof(BwMind__32, distance_factor) == 48);
FL_STATIC_ASSERT(offsetof(BwMind__32, upgrade_after) == 56);
FL_STATIC_ASSERT(offsetof(BwMind__32, frost_every) == 64);
FL_STATIC_ASSERT(offsetof(BwMind__32, frost_rest) == 72);
FL_STATIC_ASSERT(offsetof(BwMind__32, develop) == 80);
FL_STATIC_ASSERT(offsetof(BwMind__32, near) == 88);
FL_STATIC_ASSERT(offsetof(BwMind__32, far) == 96);
FL_STATIC_ASSERT(offsetof(BwMind__32, hill_goal) == 104);
FL_STATIC_ASSERT(offsetof(BwMind__32, min_group) == 112);
FL_STATIC_ASSERT(offsetof(BwMind__32, attacks) == 116);
FL_STATIC_ASSERT(offsetof(BwMind__32, defenses) == 120);
FL_STATIC_ASSERT(offsetof(BwMind__32, one_upgrade) == 124);
FL_STATIC_ASSERT(offsetof(BwMind__32, structured) == 128);
FL_STATIC_ASSERT(offsetof(BwMind__32, converts) == 132);
FL_STATIC_ASSERT(offsetof(BwMind__32, frost_attacks) == 136);
FL_STATIC_ASSERT(offsetof(BwMind__32, frost_defenses) == 140);
FL_STATIC_ASSERT(offsetof(BwMind__32, custom) == 144);
FL_STATIC_ASSERT(offsetof(BwMind__32, mode) == 148);
FL_STATIC_ASSERT(offsetof(BwMind__32, state) == 152);
FL_STATIC_ASSERT(offsetof(BwMind__32, target) == 156);
FL_STATIC_ASSERT(offsetof(BwMind__32, attacking) == 160);
FL_STATIC_ASSERT(offsetof(BwMind__32, own_points) == 164);
FL_STATIC_ASSERT(offsetof(BwMind__32, players) == 168);
typedef struct BwStep { int32_t kind; int32_t from; int32_t to; int32_t units; } BwStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwStep) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BwStep) == 4);
FL_STATIC_ASSERT(offsetof(BwStep, kind) == 0);
FL_STATIC_ASSERT(offsetof(BwStep, from) == 4);
FL_STATIC_ASSERT(offsetof(BwStep, to) == 8);
FL_STATIC_ASSERT(offsetof(BwStep, units) == 12);
typedef struct BwScan__33 { Fix damage; Fix defense; Fix near_defense; Fix near_damage; Fix units; Fix holds; Fix attacked; Fix wave; } BwScan__33; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScan__33) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScan__33) == 8);
FL_STATIC_ASSERT(offsetof(BwScan__33, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwScan__33, defense) == 8);
FL_STATIC_ASSERT(offsetof(BwScan__33, near_defense) == 16);
FL_STATIC_ASSERT(offsetof(BwScan__33, near_damage) == 24);
FL_STATIC_ASSERT(offsetof(BwScan__33, units) == 32);
FL_STATIC_ASSERT(offsetof(BwScan__33, holds) == 40);
FL_STATIC_ASSERT(offsetof(BwScan__33, attacked) == 48);
FL_STATIC_ASSERT(offsetof(BwScan__33, wave) == 56);
typedef struct BwOutlook__34 { Fix damage; Fix defense; Fix enemies; Fix allies; int32_t point; int32_t mine; int32_t own; int32_t spare; } BwOutlook__34; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOutlook__34) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOutlook__34) == 8);
FL_STATIC_ASSERT(offsetof(BwOutlook__34, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwOutlook__34, defense) == 8);
FL_STATIC_ASSERT(offsetof(BwOutlook__34, enemies) == 16);
FL_STATIC_ASSERT(offsetof(BwOutlook__34, allies) == 24);
FL_STATIC_ASSERT(offsetof(BwOutlook__34, point) == 32);
FL_STATIC_ASSERT(offsetof(BwOutlook__34, mine) == 36);
FL_STATIC_ASSERT(offsetof(BwOutlook__34, own) == 40);
FL_STATIC_ASSERT(offsetof(BwOutlook__34, spare) == 44);
typedef struct BwErrand__35 { Fix wait; int32_t task; int32_t kind; int32_t from; int32_t to; int32_t units; int32_t spare; } BwErrand__35; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwErrand__35) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwErrand__35) == 8);
FL_STATIC_ASSERT(offsetof(BwErrand__35, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwErrand__35, task) == 8);
FL_STATIC_ASSERT(offsetof(BwErrand__35, kind) == 12);
FL_STATIC_ASSERT(offsetof(BwErrand__35, from) == 16);
FL_STATIC_ASSERT(offsetof(BwErrand__35, to) == 20);
FL_STATIC_ASSERT(offsetof(BwErrand__35, units) == 24);
FL_STATIC_ASSERT(offsetof(BwErrand__35, spare) == 28);
typedef struct BwPlanner__36 { Fix attack_share; Fix defense_share; Fix attack_delay; Fix defense_delay; Fix breeds; Fix pause; Fix mistake; int32_t attack_least; int32_t defense_least; int32_t attack_points; int32_t defense_points; int32_t extra; int32_t most_attacks; int32_t attacks; int32_t everything; int32_t supports; int32_t morale; int32_t picked; int32_t helps; int32_t converts; int32_t denied; } BwPlanner__36; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwPlanner__36) == 112);
FL_STATIC_ASSERT(FL_ALIGNOF(BwPlanner__36) == 8);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, attack_share) == 0);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, defense_share) == 8);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, attack_delay) == 16);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, defense_delay) == 24);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, breeds) == 32);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, pause) == 40);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, mistake) == 48);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, attack_least) == 56);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, defense_least) == 60);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, attack_points) == 64);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, defense_points) == 68);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, extra) == 72);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, most_attacks) == 76);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, attacks) == 80);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, everything) == 84);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, supports) == 88);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, morale) == 92);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, picked) == 96);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, helps) == 100);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, converts) == 104);
FL_STATIC_ASSERT(offsetof(BwPlanner__36, denied) == 108);
typedef struct BwScan__37 { Float damage; Float defense; Float near_defense; Float near_damage; Float units; Float holds; Float attacked; Float wave; } BwScan__37; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScan__37) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScan__37) == 8);
FL_STATIC_ASSERT(offsetof(BwScan__37, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwScan__37, defense) == 8);
FL_STATIC_ASSERT(offsetof(BwScan__37, near_defense) == 16);
FL_STATIC_ASSERT(offsetof(BwScan__37, near_damage) == 24);
FL_STATIC_ASSERT(offsetof(BwScan__37, units) == 32);
FL_STATIC_ASSERT(offsetof(BwScan__37, holds) == 40);
FL_STATIC_ASSERT(offsetof(BwScan__37, attacked) == 48);
FL_STATIC_ASSERT(offsetof(BwScan__37, wave) == 56);
typedef struct BwOutlook__38 { Float damage; Float defense; Float enemies; Float allies; int32_t point; int32_t mine; int32_t own; int32_t spare; } BwOutlook__38; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOutlook__38) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOutlook__38) == 8);
FL_STATIC_ASSERT(offsetof(BwOutlook__38, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwOutlook__38, defense) == 8);
FL_STATIC_ASSERT(offsetof(BwOutlook__38, enemies) == 16);
FL_STATIC_ASSERT(offsetof(BwOutlook__38, allies) == 24);
FL_STATIC_ASSERT(offsetof(BwOutlook__38, point) == 32);
FL_STATIC_ASSERT(offsetof(BwOutlook__38, mine) == 36);
FL_STATIC_ASSERT(offsetof(BwOutlook__38, own) == 40);
FL_STATIC_ASSERT(offsetof(BwOutlook__38, spare) == 44);
typedef struct BwErrand__39 { Float wait; int32_t task; int32_t kind; int32_t from; int32_t to; int32_t units; int32_t spare; } BwErrand__39; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwErrand__39) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwErrand__39) == 8);
FL_STATIC_ASSERT(offsetof(BwErrand__39, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwErrand__39, task) == 8);
FL_STATIC_ASSERT(offsetof(BwErrand__39, kind) == 12);
FL_STATIC_ASSERT(offsetof(BwErrand__39, from) == 16);
FL_STATIC_ASSERT(offsetof(BwErrand__39, to) == 20);
FL_STATIC_ASSERT(offsetof(BwErrand__39, units) == 24);
FL_STATIC_ASSERT(offsetof(BwErrand__39, spare) == 28);
typedef struct BwPlanner__40 { Float attack_share; Float defense_share; Float attack_delay; Float defense_delay; Float breeds; Float pause; Float mistake; int32_t attack_least; int32_t defense_least; int32_t attack_points; int32_t defense_points; int32_t extra; int32_t most_attacks; int32_t attacks; int32_t everything; int32_t supports; int32_t morale; int32_t picked; int32_t helps; int32_t converts; int32_t denied; } BwPlanner__40; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwPlanner__40) == 112);
FL_STATIC_ASSERT(FL_ALIGNOF(BwPlanner__40) == 8);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, attack_share) == 0);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, defense_share) == 8);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, attack_delay) == 16);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, defense_delay) == 24);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, breeds) == 32);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, pause) == 40);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, mistake) == 48);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, attack_least) == 56);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, defense_least) == 60);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, attack_points) == 64);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, defense_points) == 68);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, extra) == 72);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, most_attacks) == 76);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, attacks) == 80);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, everything) == 84);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, supports) == 88);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, morale) == 92);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, picked) == 96);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, helps) == 100);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, converts) == 104);
FL_STATIC_ASSERT(offsetof(BwPlanner__40, denied) == 108);
typedef struct BwAim__41 { Fix x; Fix height; Fix z; int32_t point; int32_t other; } BwAim__41; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwAim__41) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwAim__41) == 8);
FL_STATIC_ASSERT(offsetof(BwAim__41, x) == 0);
FL_STATIC_ASSERT(offsetof(BwAim__41, height) == 8);
FL_STATIC_ASSERT(offsetof(BwAim__41, z) == 16);
FL_STATIC_ASSERT(offsetof(BwAim__41, point) == 24);
FL_STATIC_ASSERT(offsetof(BwAim__41, other) == 28);
typedef struct BwSpell__42 { Fix range; Fix duration; Fix percent; Fix amount; Fix cast_time; Fix tower_range; Fix map_width; Fix map_height; Fix view_x; Fix view_z; Fix view_width; Fix view_height; Fix luck_x; Fix luck_z; int32_t skill; int32_t levels; int32_t role; int32_t level; int32_t most_morale; } BwSpell__42; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpell__42) == 136);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpell__42) == 8);
FL_STATIC_ASSERT(offsetof(BwSpell__42, range) == 0);
FL_STATIC_ASSERT(offsetof(BwSpell__42, duration) == 8);
FL_STATIC_ASSERT(offsetof(BwSpell__42, percent) == 16);
FL_STATIC_ASSERT(offsetof(BwSpell__42, amount) == 24);
FL_STATIC_ASSERT(offsetof(BwSpell__42, cast_time) == 32);
FL_STATIC_ASSERT(offsetof(BwSpell__42, tower_range) == 40);
FL_STATIC_ASSERT(offsetof(BwSpell__42, map_width) == 48);
FL_STATIC_ASSERT(offsetof(BwSpell__42, map_height) == 56);
FL_STATIC_ASSERT(offsetof(BwSpell__42, view_x) == 64);
FL_STATIC_ASSERT(offsetof(BwSpell__42, view_z) == 72);
FL_STATIC_ASSERT(offsetof(BwSpell__42, view_width) == 80);
FL_STATIC_ASSERT(offsetof(BwSpell__42, view_height) == 88);
FL_STATIC_ASSERT(offsetof(BwSpell__42, luck_x) == 96);
FL_STATIC_ASSERT(offsetof(BwSpell__42, luck_z) == 104);
FL_STATIC_ASSERT(offsetof(BwSpell__42, skill) == 112);
FL_STATIC_ASSERT(offsetof(BwSpell__42, levels) == 116);
FL_STATIC_ASSERT(offsetof(BwSpell__42, role) == 120);
FL_STATIC_ASSERT(offsetof(BwSpell__42, level) == 124);
FL_STATIC_ASSERT(offsetof(BwSpell__42, most_morale) == 128);
typedef struct BwAim__43 { Float x; Float height; Float z; int32_t point; int32_t other; } BwAim__43; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwAim__43) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwAim__43) == 8);
FL_STATIC_ASSERT(offsetof(BwAim__43, x) == 0);
FL_STATIC_ASSERT(offsetof(BwAim__43, height) == 8);
FL_STATIC_ASSERT(offsetof(BwAim__43, z) == 16);
FL_STATIC_ASSERT(offsetof(BwAim__43, point) == 24);
FL_STATIC_ASSERT(offsetof(BwAim__43, other) == 28);
typedef struct BwSpell__44 { Float range; Float duration; Float percent; Float amount; Float cast_time; Float tower_range; Float map_width; Float map_height; Float view_x; Float view_z; Float view_width; Float view_height; Float luck_x; Float luck_z; int32_t skill; int32_t levels; int32_t role; int32_t level; int32_t most_morale; } BwSpell__44; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpell__44) == 136);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpell__44) == 8);
FL_STATIC_ASSERT(offsetof(BwSpell__44, range) == 0);
FL_STATIC_ASSERT(offsetof(BwSpell__44, duration) == 8);
FL_STATIC_ASSERT(offsetof(BwSpell__44, percent) == 16);
FL_STATIC_ASSERT(offsetof(BwSpell__44, amount) == 24);
FL_STATIC_ASSERT(offsetof(BwSpell__44, cast_time) == 32);
FL_STATIC_ASSERT(offsetof(BwSpell__44, tower_range) == 40);
FL_STATIC_ASSERT(offsetof(BwSpell__44, map_width) == 48);
FL_STATIC_ASSERT(offsetof(BwSpell__44, map_height) == 56);
FL_STATIC_ASSERT(offsetof(BwSpell__44, view_x) == 64);
FL_STATIC_ASSERT(offsetof(BwSpell__44, view_z) == 72);
FL_STATIC_ASSERT(offsetof(BwSpell__44, view_width) == 80);
FL_STATIC_ASSERT(offsetof(BwSpell__44, view_height) == 88);
FL_STATIC_ASSERT(offsetof(BwSpell__44, luck_x) == 96);
FL_STATIC_ASSERT(offsetof(BwSpell__44, luck_z) == 104);
FL_STATIC_ASSERT(offsetof(BwSpell__44, skill) == 112);
FL_STATIC_ASSERT(offsetof(BwSpell__44, levels) == 116);
FL_STATIC_ASSERT(offsetof(BwSpell__44, role) == 120);
FL_STATIC_ASSERT(offsetof(BwSpell__44, level) == 124);
FL_STATIC_ASSERT(offsetof(BwSpell__44, most_morale) == 128);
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
typedef struct BwWhen__45 { Fix value; Fix progress; int32_t kind; int32_t name; int32_t compare; int32_t point; int32_t from; int32_t to; int32_t least; int32_t outside; int32_t who; int32_t spare; } BwWhen__45; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwWhen__45) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwWhen__45) == 8);
FL_STATIC_ASSERT(offsetof(BwWhen__45, value) == 0);
FL_STATIC_ASSERT(offsetof(BwWhen__45, progress) == 8);
FL_STATIC_ASSERT(offsetof(BwWhen__45, kind) == 16);
FL_STATIC_ASSERT(offsetof(BwWhen__45, name) == 20);
FL_STATIC_ASSERT(offsetof(BwWhen__45, compare) == 24);
FL_STATIC_ASSERT(offsetof(BwWhen__45, point) == 28);
FL_STATIC_ASSERT(offsetof(BwWhen__45, from) == 32);
FL_STATIC_ASSERT(offsetof(BwWhen__45, to) == 36);
FL_STATIC_ASSERT(offsetof(BwWhen__45, least) == 40);
FL_STATIC_ASSERT(offsetof(BwWhen__45, outside) == 44);
FL_STATIC_ASSERT(offsetof(BwWhen__45, who) == 48);
FL_STATIC_ASSERT(offsetof(BwWhen__45, spare) == 52);
typedef struct BwDeed__46 { Fix value; int32_t kind; int32_t name; } BwDeed__46; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwDeed__46) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BwDeed__46) == 8);
FL_STATIC_ASSERT(offsetof(BwDeed__46, value) == 0);
FL_STATIC_ASSERT(offsetof(BwDeed__46, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwDeed__46, name) == 12);
typedef struct BwSwitch { int32_t deed; int32_t group; int32_t on; } BwSwitch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSwitch) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSwitch) == 4);
FL_STATIC_ASSERT(offsetof(BwSwitch, deed) == 0);
FL_STATIC_ASSERT(offsetof(BwSwitch, group) == 4);
FL_STATIC_ASSERT(offsetof(BwSwitch, on) == 8);
typedef struct BwClock__47 { Fix left; Fix value; int32_t state; int32_t known; } BwClock__47; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwClock__47) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwClock__47) == 8);
FL_STATIC_ASSERT(offsetof(BwClock__47, left) == 0);
FL_STATIC_ASSERT(offsetof(BwClock__47, value) == 8);
FL_STATIC_ASSERT(offsetof(BwClock__47, state) == 16);
FL_STATIC_ASSERT(offsetof(BwClock__47, known) == 20);
typedef struct BwCheck { int32_t kind; int32_t compare; int32_t by; } BwCheck; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwCheck) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(BwCheck) == 4);
FL_STATIC_ASSERT(offsetof(BwCheck, kind) == 0);
FL_STATIC_ASSERT(offsetof(BwCheck, compare) == 4);
FL_STATIC_ASSERT(offsetof(BwCheck, by) == 8);
typedef struct BwWhen__48 { Float value; Float progress; int32_t kind; int32_t name; int32_t compare; int32_t point; int32_t from; int32_t to; int32_t least; int32_t outside; int32_t who; int32_t spare; } BwWhen__48; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwWhen__48) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwWhen__48) == 8);
FL_STATIC_ASSERT(offsetof(BwWhen__48, value) == 0);
FL_STATIC_ASSERT(offsetof(BwWhen__48, progress) == 8);
FL_STATIC_ASSERT(offsetof(BwWhen__48, kind) == 16);
FL_STATIC_ASSERT(offsetof(BwWhen__48, name) == 20);
FL_STATIC_ASSERT(offsetof(BwWhen__48, compare) == 24);
FL_STATIC_ASSERT(offsetof(BwWhen__48, point) == 28);
FL_STATIC_ASSERT(offsetof(BwWhen__48, from) == 32);
FL_STATIC_ASSERT(offsetof(BwWhen__48, to) == 36);
FL_STATIC_ASSERT(offsetof(BwWhen__48, least) == 40);
FL_STATIC_ASSERT(offsetof(BwWhen__48, outside) == 44);
FL_STATIC_ASSERT(offsetof(BwWhen__48, who) == 48);
FL_STATIC_ASSERT(offsetof(BwWhen__48, spare) == 52);
typedef struct BwDeed__49 { Float value; int32_t kind; int32_t name; } BwDeed__49; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwDeed__49) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BwDeed__49) == 8);
FL_STATIC_ASSERT(offsetof(BwDeed__49, value) == 0);
FL_STATIC_ASSERT(offsetof(BwDeed__49, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwDeed__49, name) == 12);
typedef struct BwClock__50 { Float left; Float value; int32_t state; int32_t known; } BwClock__50; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwClock__50) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwClock__50) == 8);
FL_STATIC_ASSERT(offsetof(BwClock__50, left) == 0);
FL_STATIC_ASSERT(offsetof(BwClock__50, value) == 8);
FL_STATIC_ASSERT(offsetof(BwClock__50, state) == 16);
FL_STATIC_ASSERT(offsetof(BwClock__50, known) == 20);
#ifndef FL_TYPE_fl_arr_BwState__13
#define FL_TYPE_fl_arr_BwState__13
typedef struct { BwState__13 *ptr; int64_t len; } fl_arr_BwState__13;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwState__13) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSpot__15
#define FL_TYPE_fl_arr_BwSpot__15
typedef struct { BwSpot__15 *ptr; int64_t len; } fl_arr_BwSpot__15;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSpot__15) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwPlan
#define FL_TYPE_fl_arr_BwPlan
typedef struct { BwPlan *ptr; int64_t len; } fl_arr_BwPlan;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwPlan) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwGun__16
#define FL_TYPE_fl_arr_BwGun__16
typedef struct { BwGun__16 *ptr; int64_t len; } fl_arr_BwGun__16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwGun__16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSide__17
#define FL_TYPE_fl_arr_BwSide__17
typedef struct { BwSide__17 *ptr; int64_t len; } fl_arr_BwSide__17;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSide__17) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwMarch__18
#define FL_TYPE_fl_arr_BwMarch__18
typedef struct { BwMarch__18 *ptr; int64_t len; } fl_arr_BwMarch__18;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwMarch__18) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_Flat__19
#define FL_TYPE_fl_arr_Flat__19
typedef struct { Flat__19 *ptr; int64_t len; } fl_arr_Flat__19;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flat__19) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwTimes__20
#define FL_TYPE_fl_arr_BwTimes__20
typedef struct { BwTimes__20 *ptr; int64_t len; } fl_arr_BwTimes__20;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwTimes__20) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOrder__21
#define FL_TYPE_fl_arr_BwOrder__21
typedef struct { BwOrder__21 *ptr; int64_t len; } fl_arr_BwOrder__21;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOrder__21) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwState__23
#define FL_TYPE_fl_arr_BwState__23
typedef struct { BwState__23 *ptr; int64_t len; } fl_arr_BwState__23;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwState__23) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSpot__25
#define FL_TYPE_fl_arr_BwSpot__25
typedef struct { BwSpot__25 *ptr; int64_t len; } fl_arr_BwSpot__25;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSpot__25) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwGun__26
#define FL_TYPE_fl_arr_BwGun__26
typedef struct { BwGun__26 *ptr; int64_t len; } fl_arr_BwGun__26;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwGun__26) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSide__27
#define FL_TYPE_fl_arr_BwSide__27
typedef struct { BwSide__27 *ptr; int64_t len; } fl_arr_BwSide__27;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSide__27) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwMarch__28
#define FL_TYPE_fl_arr_BwMarch__28
typedef struct { BwMarch__28 *ptr; int64_t len; } fl_arr_BwMarch__28;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwMarch__28) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Flat__29
#define FL_TYPE_fl_arr_Flat__29
typedef struct { Flat__29 *ptr; int64_t len; } fl_arr_Flat__29;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flat__29) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwTimes__30
#define FL_TYPE_fl_arr_BwTimes__30
typedef struct { BwTimes__30 *ptr; int64_t len; } fl_arr_BwTimes__30;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwTimes__30) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOrder__31
#define FL_TYPE_fl_arr_BwOrder__31
typedef struct { BwOrder__31 *ptr; int64_t len; } fl_arr_BwOrder__31;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOrder__31) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwStep
#define FL_TYPE_fl_arr_BwStep
typedef struct { BwStep *ptr; int64_t len; } fl_arr_BwStep;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwStep) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwScan__33
#define FL_TYPE_fl_arr_BwScan__33
typedef struct { BwScan__33 *ptr; int64_t len; } fl_arr_BwScan__33;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwScan__33) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOutlook__34
#define FL_TYPE_fl_arr_BwOutlook__34
typedef struct { BwOutlook__34 *ptr; int64_t len; } fl_arr_BwOutlook__34;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOutlook__34) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwErrand__35
#define FL_TYPE_fl_arr_BwErrand__35
typedef struct { BwErrand__35 *ptr; int64_t len; } fl_arr_BwErrand__35;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwErrand__35) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwScan__37
#define FL_TYPE_fl_arr_BwScan__37
typedef struct { BwScan__37 *ptr; int64_t len; } fl_arr_BwScan__37;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwScan__37) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOutlook__38
#define FL_TYPE_fl_arr_BwOutlook__38
typedef struct { BwOutlook__38 *ptr; int64_t len; } fl_arr_BwOutlook__38;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOutlook__38) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwErrand__39
#define FL_TYPE_fl_arr_BwErrand__39
typedef struct { BwErrand__39 *ptr; int64_t len; } fl_arr_BwErrand__39;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwErrand__39) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwAim__41
#define FL_TYPE_fl_arr_BwAim__41
typedef struct { BwAim__41 *ptr; int64_t len; } fl_arr_BwAim__41;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwAim__41) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwAim__43
#define FL_TYPE_fl_arr_BwAim__43
typedef struct { BwAim__43 *ptr; int64_t len; } fl_arr_BwAim__43;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwAim__43) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_BwWhen__45
#define FL_TYPE_fl_arr_BwWhen__45
typedef struct { BwWhen__45 *ptr; int64_t len; } fl_arr_BwWhen__45;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwWhen__45) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwDeed__46
#define FL_TYPE_fl_arr_BwDeed__46
typedef struct { BwDeed__46 *ptr; int64_t len; } fl_arr_BwDeed__46;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwDeed__46) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSwitch
#define FL_TYPE_fl_arr_BwSwitch
typedef struct { BwSwitch *ptr; int64_t len; } fl_arr_BwSwitch;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSwitch) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwClock__47
#define FL_TYPE_fl_arr_BwClock__47
typedef struct { BwClock__47 *ptr; int64_t len; } fl_arr_BwClock__47;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwClock__47) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwCheck
#define FL_TYPE_fl_arr_BwCheck
typedef struct { BwCheck *ptr; int64_t len; } fl_arr_BwCheck;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwCheck) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwWhen__48
#define FL_TYPE_fl_arr_BwWhen__48
typedef struct { BwWhen__48 *ptr; int64_t len; } fl_arr_BwWhen__48;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwWhen__48) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwDeed__49
#define FL_TYPE_fl_arr_BwDeed__49
typedef struct { BwDeed__49 *ptr; int64_t len; } fl_arr_BwDeed__49;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwDeed__49) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwClock__50
#define FL_TYPE_fl_arr_BwClock__50
typedef struct { BwClock__50 *ptr; int64_t len; } fl_arr_BwClock__50;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwClock__50) == FL_ALIGNOF(int64_t));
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
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_bunker_wars_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_bunker_wars_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_bunker_wars_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwState__13 nemi_bw_look(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_int reserved, Fix near, fl_arr_int coming, fl_arr_BwTimes__20 times);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwOrder__21 nemi_bw_think(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, BwMind__22 m, fl_arr_BwState__13 states, fl_arr_int coming, fl_arr_Fix attack_after, fl_arr_Fix factor, fl_arr_int slots, fl_arr_Fix hill, fl_arr_int side);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_losses(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to, int32_t count, int32_t owner);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwState__23 nemi_bw_look_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_int reserved, Float near, fl_arr_int coming, fl_arr_BwTimes__30 times);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwOrder__31 nemi_bw_think_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, BwMind__32 m, fl_arr_BwState__23 states, fl_arr_int coming, fl_arr_Float attack_after, fl_arr_Float factor, fl_arr_int slots, fl_arr_Float hill, fl_arr_int side);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_losses_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to, int32_t count, int32_t owner);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwStep nemi_bw_ashley(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_Fix breed, fl_arr_int busy, fl_arr_int needs);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwScan__33 nemi_bw_scan(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, Fix breeds, Fix delay, fl_arr_int ignore, fl_arr_BwOutlook__34 outlook);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_clusters(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, Fix mistake, fl_arr_BwScan__33 scans, fl_arr_BwOutlook__34 outlook);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwErrand__35 nemi_bw_plan(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, BwPlanner__36 m, int32_t job, fl_arr_BwScan__33 scans, fl_arr_BwOutlook__34 outlook, fl_arr_int clusters, fl_arr_int reserved, fl_arr_int tasked, fl_arr_int sources, fl_arr_int targets, fl_arr_int ignore, fl_arr_int tally);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_build(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, BwPlanner__36 m, fl_arr_BwScan__33 scans, fl_arr_BwOutlook__34 outlook, fl_arr_int reserved);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwStep nemi_bw_ashley_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_Float breed, fl_arr_int busy, fl_arr_int needs);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwScan__37 nemi_bw_scan_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, Float breeds, Float delay, fl_arr_int ignore, fl_arr_BwOutlook__38 outlook);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_clusters_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, Float mistake, fl_arr_BwScan__37 scans, fl_arr_BwOutlook__38 outlook);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwErrand__39 nemi_bw_plan_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, BwPlanner__40 m, int32_t job, fl_arr_BwScan__37 scans, fl_arr_BwOutlook__38 outlook, fl_arr_int clusters, fl_arr_int reserved, fl_arr_int tasked, fl_arr_int sources, fl_arr_int targets, fl_arr_int ignore, fl_arr_int tally);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_build_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, BwPlanner__40 m, fl_arr_BwScan__37 scans, fl_arr_BwOutlook__38 outlook, fl_arr_int reserved);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwAim__41 nemi_bw_aim(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, BwSpell__42 spell, fl_arr_BwState__13 states, fl_arr_BwTimes__20 times, fl_arr_Flat__19 units, fl_arr_int first, fl_arr_int charms, fl_arr_int marks, fl_arr_Fix memory, fl_arr_int drawn);
int32_t nemi_bw_clicked(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, Fix x, Fix z);
void nemi_bw_started(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, int32_t skill, int32_t last, fl_arr_int best);
bool nemi_bw_worth_a_gun(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to);
int32_t nemi_bw_lead_away(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_Fix geometry, int32_t from, int32_t owner, int32_t count, Fix far);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwAim__43 nemi_bw_aim_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, BwSpell__44 spell, fl_arr_BwState__23 states, fl_arr_BwTimes__30 times, fl_arr_Flat__29 units, fl_arr_int first, fl_arr_int charms, fl_arr_int marks, fl_arr_Float memory, fl_arr_int drawn);
int32_t nemi_bw_clicked_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, Float x, Float z);
void nemi_bw_started_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, int32_t skill, int32_t last, fl_arr_int best);
bool nemi_bw_worth_a_gun_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to);
int32_t nemi_bw_lead_away_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_Float geometry, int32_t from, int32_t owner, int32_t count, Float far);
int32_t nemi_bw_mode(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_opening(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_BwLook looks, fl_arr_BwMove moves, int32_t next, int32_t now);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_fire(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_BwElement elements, fl_arr_BwWhen__45 when, fl_arr_BwDeed__46 deeds, fl_arr_BwSwitch switches, fl_arr_u8 groups, fl_arr_u8 done, fl_arr_u8 owners, fl_arr_u8 before, fl_arr_BwClock__47 clocks, Fix passed);
bool nemi_bw_gives_up(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_BwCheck checks);
int32_t nemi_bw_develops(BwScene__14 s, fl_arr_BwSpot__15 spots, fl_arr_BwPlan plans, fl_arr_BwGun__16 guns, fl_arr_BwSide__17 sides, fl_arr_BwMarch__18 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__19 corners, fl_arr_int cover, fl_arr_int beside, int32_t state, int32_t target, fl_arr_int side, fl_arr_int bots, fl_arr_u8 taken, bool first);
int32_t nemi_bw_mode_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_opening_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_BwLook looks, fl_arr_BwMove moves, int32_t next, int32_t now);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_fire_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_BwElement elements, fl_arr_BwWhen__48 when, fl_arr_BwDeed__49 deeds, fl_arr_BwSwitch switches, fl_arr_u8 groups, fl_arr_u8 done, fl_arr_u8 owners, fl_arr_u8 before, fl_arr_BwClock__50 clocks, Float passed);
bool nemi_bw_gives_up_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_BwCheck checks);
int32_t nemi_bw_develops_float(BwScene__24 s, fl_arr_BwSpot__25 spots, fl_arr_BwPlan plans, fl_arr_BwGun__26 guns, fl_arr_BwSide__27 sides, fl_arr_BwMarch__28 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__29 corners, fl_arr_int cover, fl_arr_int beside, int32_t state, int32_t target, fl_arr_int side, fl_arr_int bots, fl_arr_u8 taken, bool first);

#ifdef __cplusplus
}
#endif
#endif
