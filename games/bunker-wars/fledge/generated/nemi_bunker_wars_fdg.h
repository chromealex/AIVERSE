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
typedef struct BwState__5 { Fix available; Fix attack_coming; Fix defense_coming; Fix attack; Fix defense; int32_t coming; int32_t attackers; int32_t defenders; int32_t enemy; } BwState__5; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwState__5) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwState__5) == 8);
FL_STATIC_ASSERT(offsetof(BwState__5, available) == 0);
FL_STATIC_ASSERT(offsetof(BwState__5, attack_coming) == 8);
FL_STATIC_ASSERT(offsetof(BwState__5, defense_coming) == 16);
FL_STATIC_ASSERT(offsetof(BwState__5, attack) == 24);
FL_STATIC_ASSERT(offsetof(BwState__5, defense) == 32);
FL_STATIC_ASSERT(offsetof(BwState__5, coming) == 40);
FL_STATIC_ASSERT(offsetof(BwState__5, attackers) == 44);
FL_STATIC_ASSERT(offsetof(BwState__5, defenders) == 48);
FL_STATIC_ASSERT(offsetof(BwState__5, enemy) == 52);
typedef struct BwScene__6 { Fix time; Fix row_distance; Fix release; int32_t rows; int32_t slots; int32_t me; } BwScene__6; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScene__6) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScene__6) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__6, time) == 0);
FL_STATIC_ASSERT(offsetof(BwScene__6, row_distance) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__6, release) == 16);
FL_STATIC_ASSERT(offsetof(BwScene__6, rows) == 24);
FL_STATIC_ASSERT(offsetof(BwScene__6, slots) == 28);
FL_STATIC_ASSERT(offsetof(BwScene__6, me) == 32);
typedef struct BwSpot__7 { Fix defense; Fix next_defense; Fix production; Fix screen_time; int32_t kind; int32_t owner; int32_t role; int32_t level; int32_t units; int32_t room; int32_t leaving; int32_t on_screen; } BwSpot__7; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpot__7) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpot__7) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__7, defense) == 0);
FL_STATIC_ASSERT(offsetof(BwSpot__7, next_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__7, production) == 16);
FL_STATIC_ASSERT(offsetof(BwSpot__7, screen_time) == 24);
FL_STATIC_ASSERT(offsetof(BwSpot__7, kind) == 32);
FL_STATIC_ASSERT(offsetof(BwSpot__7, owner) == 36);
FL_STATIC_ASSERT(offsetof(BwSpot__7, role) == 40);
FL_STATIC_ASSERT(offsetof(BwSpot__7, level) == 44);
FL_STATIC_ASSERT(offsetof(BwSpot__7, units) == 48);
FL_STATIC_ASSERT(offsetof(BwSpot__7, room) == 52);
FL_STATIC_ASSERT(offsetof(BwSpot__7, leaving) == 56);
FL_STATIC_ASSERT(offsetof(BwSpot__7, on_screen) == 60);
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
typedef struct BwGun__8 { Fix x; Fix z; Fix range; Fix cooldown; int32_t shoots; int32_t spare; } BwGun__8; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwGun__8) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwGun__8) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__8, x) == 0);
FL_STATIC_ASSERT(offsetof(BwGun__8, z) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__8, range) == 16);
FL_STATIC_ASSERT(offsetof(BwGun__8, cooldown) == 24);
FL_STATIC_ASSERT(offsetof(BwGun__8, shoots) == 32);
FL_STATIC_ASSERT(offsetof(BwGun__8, spare) == 36);
typedef struct BwSide__9 { Fix damage; Fix speed; Fix morale; int32_t alive; int32_t neutral; int32_t team; int32_t units; int32_t room; int32_t smithies; int32_t morale_level; int32_t unit; } BwSide__9; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSide__9) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSide__9) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__9, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwSide__9, speed) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__9, morale) == 16);
FL_STATIC_ASSERT(offsetof(BwSide__9, alive) == 24);
FL_STATIC_ASSERT(offsetof(BwSide__9, neutral) == 28);
FL_STATIC_ASSERT(offsetof(BwSide__9, team) == 32);
FL_STATIC_ASSERT(offsetof(BwSide__9, units) == 36);
FL_STATIC_ASSERT(offsetof(BwSide__9, room) == 40);
FL_STATIC_ASSERT(offsetof(BwSide__9, smithies) == 44);
FL_STATIC_ASSERT(offsetof(BwSide__9, morale_level) == 48);
FL_STATIC_ASSERT(offsetof(BwSide__9, unit) == 52);
typedef struct BwMarch__10 { Fix nearest; Fix farthest; Fix length; int32_t id; int32_t owner; int32_t from; int32_t to; int32_t outside; int32_t inside; int32_t fake; int32_t spare; } BwMarch__10; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMarch__10) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMarch__10) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__10, nearest) == 0);
FL_STATIC_ASSERT(offsetof(BwMarch__10, farthest) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__10, length) == 16);
FL_STATIC_ASSERT(offsetof(BwMarch__10, id) == 24);
FL_STATIC_ASSERT(offsetof(BwMarch__10, owner) == 28);
FL_STATIC_ASSERT(offsetof(BwMarch__10, from) == 32);
FL_STATIC_ASSERT(offsetof(BwMarch__10, to) == 36);
FL_STATIC_ASSERT(offsetof(BwMarch__10, outside) == 40);
FL_STATIC_ASSERT(offsetof(BwMarch__10, inside) == 44);
FL_STATIC_ASSERT(offsetof(BwMarch__10, fake) == 48);
FL_STATIC_ASSERT(offsetof(BwMarch__10, spare) == 52);
typedef struct Flat__11 { Fix x; Fix y; } Flat__11; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__11) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__11) == 8);
FL_STATIC_ASSERT(offsetof(Flat__11, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__11, y) == 8);
typedef struct BwTimes__12 { Fix first_attack; Fix first_defense; Fix last_attack; Fix last_defense; } BwTimes__12; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwTimes__12) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwTimes__12) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__12, first_attack) == 0);
FL_STATIC_ASSERT(offsetof(BwTimes__12, first_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__12, last_attack) == 16);
FL_STATIC_ASSERT(offsetof(BwTimes__12, last_defense) == 24);
typedef struct BwOrder__13 { Fix wait; int32_t kind; int32_t from; int32_t to; int32_t units; } BwOrder__13; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOrder__13) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOrder__13) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__13, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwOrder__13, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__13, from) == 12);
FL_STATIC_ASSERT(offsetof(BwOrder__13, to) == 16);
FL_STATIC_ASSERT(offsetof(BwOrder__13, units) == 20);
typedef struct BwMind__14 { Fix safety; Fix reserve; Fix scan; Fix defend_time; Fix tower_factor; Fix smithy_factor; Fix distance_factor; Fix upgrade_after; Fix frost_every; Fix frost_rest; Fix develop; Fix near; Fix far; Fix hill_goal; int32_t min_group; int32_t attacks; int32_t defenses; int32_t one_upgrade; int32_t structured; int32_t converts; int32_t frost_attacks; int32_t frost_defenses; int32_t custom; int32_t mode; int32_t state; int32_t target; int32_t attacking; int32_t own_points; int32_t players; } BwMind__14; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMind__14) == 176);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMind__14) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__14, safety) == 0);
FL_STATIC_ASSERT(offsetof(BwMind__14, reserve) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__14, scan) == 16);
FL_STATIC_ASSERT(offsetof(BwMind__14, defend_time) == 24);
FL_STATIC_ASSERT(offsetof(BwMind__14, tower_factor) == 32);
FL_STATIC_ASSERT(offsetof(BwMind__14, smithy_factor) == 40);
FL_STATIC_ASSERT(offsetof(BwMind__14, distance_factor) == 48);
FL_STATIC_ASSERT(offsetof(BwMind__14, upgrade_after) == 56);
FL_STATIC_ASSERT(offsetof(BwMind__14, frost_every) == 64);
FL_STATIC_ASSERT(offsetof(BwMind__14, frost_rest) == 72);
FL_STATIC_ASSERT(offsetof(BwMind__14, develop) == 80);
FL_STATIC_ASSERT(offsetof(BwMind__14, near) == 88);
FL_STATIC_ASSERT(offsetof(BwMind__14, far) == 96);
FL_STATIC_ASSERT(offsetof(BwMind__14, hill_goal) == 104);
FL_STATIC_ASSERT(offsetof(BwMind__14, min_group) == 112);
FL_STATIC_ASSERT(offsetof(BwMind__14, attacks) == 116);
FL_STATIC_ASSERT(offsetof(BwMind__14, defenses) == 120);
FL_STATIC_ASSERT(offsetof(BwMind__14, one_upgrade) == 124);
FL_STATIC_ASSERT(offsetof(BwMind__14, structured) == 128);
FL_STATIC_ASSERT(offsetof(BwMind__14, converts) == 132);
FL_STATIC_ASSERT(offsetof(BwMind__14, frost_attacks) == 136);
FL_STATIC_ASSERT(offsetof(BwMind__14, frost_defenses) == 140);
FL_STATIC_ASSERT(offsetof(BwMind__14, custom) == 144);
FL_STATIC_ASSERT(offsetof(BwMind__14, mode) == 148);
FL_STATIC_ASSERT(offsetof(BwMind__14, state) == 152);
FL_STATIC_ASSERT(offsetof(BwMind__14, target) == 156);
FL_STATIC_ASSERT(offsetof(BwMind__14, attacking) == 160);
FL_STATIC_ASSERT(offsetof(BwMind__14, own_points) == 164);
FL_STATIC_ASSERT(offsetof(BwMind__14, players) == 168);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct BwState__15 { Float available; Float attack_coming; Float defense_coming; Float attack; Float defense; int32_t coming; int32_t attackers; int32_t defenders; int32_t enemy; } BwState__15; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwState__15) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwState__15) == 8);
FL_STATIC_ASSERT(offsetof(BwState__15, available) == 0);
FL_STATIC_ASSERT(offsetof(BwState__15, attack_coming) == 8);
FL_STATIC_ASSERT(offsetof(BwState__15, defense_coming) == 16);
FL_STATIC_ASSERT(offsetof(BwState__15, attack) == 24);
FL_STATIC_ASSERT(offsetof(BwState__15, defense) == 32);
FL_STATIC_ASSERT(offsetof(BwState__15, coming) == 40);
FL_STATIC_ASSERT(offsetof(BwState__15, attackers) == 44);
FL_STATIC_ASSERT(offsetof(BwState__15, defenders) == 48);
FL_STATIC_ASSERT(offsetof(BwState__15, enemy) == 52);
typedef struct BwScene__16 { Float time; Float row_distance; Float release; int32_t rows; int32_t slots; int32_t me; } BwScene__16; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScene__16) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScene__16) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__16, time) == 0);
FL_STATIC_ASSERT(offsetof(BwScene__16, row_distance) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__16, release) == 16);
FL_STATIC_ASSERT(offsetof(BwScene__16, rows) == 24);
FL_STATIC_ASSERT(offsetof(BwScene__16, slots) == 28);
FL_STATIC_ASSERT(offsetof(BwScene__16, me) == 32);
typedef struct BwSpot__17 { Float defense; Float next_defense; Float production; Float screen_time; int32_t kind; int32_t owner; int32_t role; int32_t level; int32_t units; int32_t room; int32_t leaving; int32_t on_screen; } BwSpot__17; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpot__17) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpot__17) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__17, defense) == 0);
FL_STATIC_ASSERT(offsetof(BwSpot__17, next_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__17, production) == 16);
FL_STATIC_ASSERT(offsetof(BwSpot__17, screen_time) == 24);
FL_STATIC_ASSERT(offsetof(BwSpot__17, kind) == 32);
FL_STATIC_ASSERT(offsetof(BwSpot__17, owner) == 36);
FL_STATIC_ASSERT(offsetof(BwSpot__17, role) == 40);
FL_STATIC_ASSERT(offsetof(BwSpot__17, level) == 44);
FL_STATIC_ASSERT(offsetof(BwSpot__17, units) == 48);
FL_STATIC_ASSERT(offsetof(BwSpot__17, room) == 52);
FL_STATIC_ASSERT(offsetof(BwSpot__17, leaving) == 56);
FL_STATIC_ASSERT(offsetof(BwSpot__17, on_screen) == 60);
typedef struct BwGun__18 { Float x; Float z; Float range; Float cooldown; int32_t shoots; int32_t spare; } BwGun__18; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwGun__18) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwGun__18) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__18, x) == 0);
FL_STATIC_ASSERT(offsetof(BwGun__18, z) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__18, range) == 16);
FL_STATIC_ASSERT(offsetof(BwGun__18, cooldown) == 24);
FL_STATIC_ASSERT(offsetof(BwGun__18, shoots) == 32);
FL_STATIC_ASSERT(offsetof(BwGun__18, spare) == 36);
typedef struct BwSide__19 { Float damage; Float speed; Float morale; int32_t alive; int32_t neutral; int32_t team; int32_t units; int32_t room; int32_t smithies; int32_t morale_level; int32_t unit; } BwSide__19; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSide__19) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSide__19) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__19, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwSide__19, speed) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__19, morale) == 16);
FL_STATIC_ASSERT(offsetof(BwSide__19, alive) == 24);
FL_STATIC_ASSERT(offsetof(BwSide__19, neutral) == 28);
FL_STATIC_ASSERT(offsetof(BwSide__19, team) == 32);
FL_STATIC_ASSERT(offsetof(BwSide__19, units) == 36);
FL_STATIC_ASSERT(offsetof(BwSide__19, room) == 40);
FL_STATIC_ASSERT(offsetof(BwSide__19, smithies) == 44);
FL_STATIC_ASSERT(offsetof(BwSide__19, morale_level) == 48);
FL_STATIC_ASSERT(offsetof(BwSide__19, unit) == 52);
typedef struct BwMarch__20 { Float nearest; Float farthest; Float length; int32_t id; int32_t owner; int32_t from; int32_t to; int32_t outside; int32_t inside; int32_t fake; int32_t spare; } BwMarch__20; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMarch__20) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMarch__20) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__20, nearest) == 0);
FL_STATIC_ASSERT(offsetof(BwMarch__20, farthest) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__20, length) == 16);
FL_STATIC_ASSERT(offsetof(BwMarch__20, id) == 24);
FL_STATIC_ASSERT(offsetof(BwMarch__20, owner) == 28);
FL_STATIC_ASSERT(offsetof(BwMarch__20, from) == 32);
FL_STATIC_ASSERT(offsetof(BwMarch__20, to) == 36);
FL_STATIC_ASSERT(offsetof(BwMarch__20, outside) == 40);
FL_STATIC_ASSERT(offsetof(BwMarch__20, inside) == 44);
FL_STATIC_ASSERT(offsetof(BwMarch__20, fake) == 48);
FL_STATIC_ASSERT(offsetof(BwMarch__20, spare) == 52);
typedef struct Flat__21 { Float x; Float y; } Flat__21; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__21) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__21) == 8);
FL_STATIC_ASSERT(offsetof(Flat__21, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__21, y) == 8);
typedef struct BwTimes__22 { Float first_attack; Float first_defense; Float last_attack; Float last_defense; } BwTimes__22; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwTimes__22) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwTimes__22) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__22, first_attack) == 0);
FL_STATIC_ASSERT(offsetof(BwTimes__22, first_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__22, last_attack) == 16);
FL_STATIC_ASSERT(offsetof(BwTimes__22, last_defense) == 24);
typedef struct BwOrder__23 { Float wait; int32_t kind; int32_t from; int32_t to; int32_t units; } BwOrder__23; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOrder__23) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOrder__23) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__23, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwOrder__23, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__23, from) == 12);
FL_STATIC_ASSERT(offsetof(BwOrder__23, to) == 16);
FL_STATIC_ASSERT(offsetof(BwOrder__23, units) == 20);
typedef struct BwMind__24 { Float safety; Float reserve; Float scan; Float defend_time; Float tower_factor; Float smithy_factor; Float distance_factor; Float upgrade_after; Float frost_every; Float frost_rest; Float develop; Float near; Float far; Float hill_goal; int32_t min_group; int32_t attacks; int32_t defenses; int32_t one_upgrade; int32_t structured; int32_t converts; int32_t frost_attacks; int32_t frost_defenses; int32_t custom; int32_t mode; int32_t state; int32_t target; int32_t attacking; int32_t own_points; int32_t players; } BwMind__24; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMind__24) == 176);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMind__24) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__24, safety) == 0);
FL_STATIC_ASSERT(offsetof(BwMind__24, reserve) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__24, scan) == 16);
FL_STATIC_ASSERT(offsetof(BwMind__24, defend_time) == 24);
FL_STATIC_ASSERT(offsetof(BwMind__24, tower_factor) == 32);
FL_STATIC_ASSERT(offsetof(BwMind__24, smithy_factor) == 40);
FL_STATIC_ASSERT(offsetof(BwMind__24, distance_factor) == 48);
FL_STATIC_ASSERT(offsetof(BwMind__24, upgrade_after) == 56);
FL_STATIC_ASSERT(offsetof(BwMind__24, frost_every) == 64);
FL_STATIC_ASSERT(offsetof(BwMind__24, frost_rest) == 72);
FL_STATIC_ASSERT(offsetof(BwMind__24, develop) == 80);
FL_STATIC_ASSERT(offsetof(BwMind__24, near) == 88);
FL_STATIC_ASSERT(offsetof(BwMind__24, far) == 96);
FL_STATIC_ASSERT(offsetof(BwMind__24, hill_goal) == 104);
FL_STATIC_ASSERT(offsetof(BwMind__24, min_group) == 112);
FL_STATIC_ASSERT(offsetof(BwMind__24, attacks) == 116);
FL_STATIC_ASSERT(offsetof(BwMind__24, defenses) == 120);
FL_STATIC_ASSERT(offsetof(BwMind__24, one_upgrade) == 124);
FL_STATIC_ASSERT(offsetof(BwMind__24, structured) == 128);
FL_STATIC_ASSERT(offsetof(BwMind__24, converts) == 132);
FL_STATIC_ASSERT(offsetof(BwMind__24, frost_attacks) == 136);
FL_STATIC_ASSERT(offsetof(BwMind__24, frost_defenses) == 140);
FL_STATIC_ASSERT(offsetof(BwMind__24, custom) == 144);
FL_STATIC_ASSERT(offsetof(BwMind__24, mode) == 148);
FL_STATIC_ASSERT(offsetof(BwMind__24, state) == 152);
FL_STATIC_ASSERT(offsetof(BwMind__24, target) == 156);
FL_STATIC_ASSERT(offsetof(BwMind__24, attacking) == 160);
FL_STATIC_ASSERT(offsetof(BwMind__24, own_points) == 164);
FL_STATIC_ASSERT(offsetof(BwMind__24, players) == 168);
#ifndef FL_TYPE_fl_arr_BwState__5
#define FL_TYPE_fl_arr_BwState__5
typedef struct { BwState__5 *ptr; int64_t len; } fl_arr_BwState__5;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwState__5) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSpot__7
#define FL_TYPE_fl_arr_BwSpot__7
typedef struct { BwSpot__7 *ptr; int64_t len; } fl_arr_BwSpot__7;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSpot__7) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwPlan
#define FL_TYPE_fl_arr_BwPlan
typedef struct { BwPlan *ptr; int64_t len; } fl_arr_BwPlan;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwPlan) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwGun__8
#define FL_TYPE_fl_arr_BwGun__8
typedef struct { BwGun__8 *ptr; int64_t len; } fl_arr_BwGun__8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwGun__8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSide__9
#define FL_TYPE_fl_arr_BwSide__9
typedef struct { BwSide__9 *ptr; int64_t len; } fl_arr_BwSide__9;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSide__9) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwMarch__10
#define FL_TYPE_fl_arr_BwMarch__10
typedef struct { BwMarch__10 *ptr; int64_t len; } fl_arr_BwMarch__10;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwMarch__10) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_Flat__11
#define FL_TYPE_fl_arr_Flat__11
typedef struct { Flat__11 *ptr; int64_t len; } fl_arr_Flat__11;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flat__11) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwTimes__12
#define FL_TYPE_fl_arr_BwTimes__12
typedef struct { BwTimes__12 *ptr; int64_t len; } fl_arr_BwTimes__12;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwTimes__12) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOrder__13
#define FL_TYPE_fl_arr_BwOrder__13
typedef struct { BwOrder__13 *ptr; int64_t len; } fl_arr_BwOrder__13;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOrder__13) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwState__15
#define FL_TYPE_fl_arr_BwState__15
typedef struct { BwState__15 *ptr; int64_t len; } fl_arr_BwState__15;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwState__15) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSpot__17
#define FL_TYPE_fl_arr_BwSpot__17
typedef struct { BwSpot__17 *ptr; int64_t len; } fl_arr_BwSpot__17;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSpot__17) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwGun__18
#define FL_TYPE_fl_arr_BwGun__18
typedef struct { BwGun__18 *ptr; int64_t len; } fl_arr_BwGun__18;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwGun__18) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSide__19
#define FL_TYPE_fl_arr_BwSide__19
typedef struct { BwSide__19 *ptr; int64_t len; } fl_arr_BwSide__19;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSide__19) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwMarch__20
#define FL_TYPE_fl_arr_BwMarch__20
typedef struct { BwMarch__20 *ptr; int64_t len; } fl_arr_BwMarch__20;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwMarch__20) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Flat__21
#define FL_TYPE_fl_arr_Flat__21
typedef struct { Flat__21 *ptr; int64_t len; } fl_arr_Flat__21;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flat__21) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwTimes__22
#define FL_TYPE_fl_arr_BwTimes__22
typedef struct { BwTimes__22 *ptr; int64_t len; } fl_arr_BwTimes__22;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwTimes__22) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOrder__23
#define FL_TYPE_fl_arr_BwOrder__23
typedef struct { BwOrder__23 *ptr; int64_t len; } fl_arr_BwOrder__23;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOrder__23) == FL_ALIGNOF(int64_t));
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
fl_arr_BwState__5 nemi_bw_look(BwScene__6 s, fl_arr_BwSpot__7 spots, fl_arr_BwPlan plans, fl_arr_BwGun__8 guns, fl_arr_BwSide__9 sides, fl_arr_BwMarch__10 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__11 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_int reserved, Fix near, fl_arr_int coming, fl_arr_BwTimes__12 times);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwOrder__13 nemi_bw_think(BwScene__6 s, fl_arr_BwSpot__7 spots, fl_arr_BwPlan plans, fl_arr_BwGun__8 guns, fl_arr_BwSide__9 sides, fl_arr_BwMarch__10 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__11 corners, fl_arr_int cover, fl_arr_int beside, BwMind__14 m, fl_arr_BwState__5 states, fl_arr_int coming, fl_arr_Fix attack_after, fl_arr_Fix factor, fl_arr_int slots, fl_arr_Fix hill, fl_arr_int side);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_losses(BwScene__6 s, fl_arr_BwSpot__7 spots, fl_arr_BwGun__8 guns, fl_arr_BwSide__9 sides, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__11 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to, int32_t count, int32_t owner);
int32_t nemi_bw_ways_beside(BwScene__6 s, fl_arr_BwSpot__7 spots, fl_arr_BwGun__8 guns, fl_arr_BwSide__9 sides, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__11 corners, fl_arr_int cover, fl_arr_int beside, int32_t tower);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwState__15 nemi_bw_look_float(BwScene__16 s, fl_arr_BwSpot__17 spots, fl_arr_BwPlan plans, fl_arr_BwGun__18 guns, fl_arr_BwSide__19 sides, fl_arr_BwMarch__20 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__21 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_int reserved, Float near, fl_arr_int coming, fl_arr_BwTimes__22 times);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwOrder__23 nemi_bw_think_float(BwScene__16 s, fl_arr_BwSpot__17 spots, fl_arr_BwPlan plans, fl_arr_BwGun__18 guns, fl_arr_BwSide__19 sides, fl_arr_BwMarch__20 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__21 corners, fl_arr_int cover, fl_arr_int beside, BwMind__24 m, fl_arr_BwState__15 states, fl_arr_int coming, fl_arr_Float attack_after, fl_arr_Float factor, fl_arr_int slots, fl_arr_Float hill, fl_arr_int side);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_losses_float(BwScene__16 s, fl_arr_BwSpot__17 spots, fl_arr_BwGun__18 guns, fl_arr_BwSide__19 sides, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__21 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to, int32_t count, int32_t owner);
int32_t nemi_bw_ways_beside_float(BwScene__16 s, fl_arr_BwSpot__17 spots, fl_arr_BwGun__18 guns, fl_arr_BwSide__19 sides, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__21 corners, fl_arr_int cover, fl_arr_int beside, int32_t tower);

#ifdef __cplusplus
}
#endif
#endif
