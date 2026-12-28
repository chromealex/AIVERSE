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
typedef struct BwState__7 { Fix available; Fix attack_coming; Fix defense_coming; Fix attack; Fix defense; int32_t coming; int32_t attackers; int32_t defenders; int32_t enemy; } BwState__7; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwState__7) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwState__7) == 8);
FL_STATIC_ASSERT(offsetof(BwState__7, available) == 0);
FL_STATIC_ASSERT(offsetof(BwState__7, attack_coming) == 8);
FL_STATIC_ASSERT(offsetof(BwState__7, defense_coming) == 16);
FL_STATIC_ASSERT(offsetof(BwState__7, attack) == 24);
FL_STATIC_ASSERT(offsetof(BwState__7, defense) == 32);
FL_STATIC_ASSERT(offsetof(BwState__7, coming) == 40);
FL_STATIC_ASSERT(offsetof(BwState__7, attackers) == 44);
FL_STATIC_ASSERT(offsetof(BwState__7, defenders) == 48);
FL_STATIC_ASSERT(offsetof(BwState__7, enemy) == 52);
typedef struct BwScene__8 { Fix time; Fix row_distance; Fix release; int32_t rows; int32_t slots; int32_t me; } BwScene__8; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScene__8) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScene__8) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__8, time) == 0);
FL_STATIC_ASSERT(offsetof(BwScene__8, row_distance) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__8, release) == 16);
FL_STATIC_ASSERT(offsetof(BwScene__8, rows) == 24);
FL_STATIC_ASSERT(offsetof(BwScene__8, slots) == 28);
FL_STATIC_ASSERT(offsetof(BwScene__8, me) == 32);
typedef struct BwSpot__9 { Fix defense; Fix next_defense; Fix production; Fix screen_time; int32_t kind; int32_t owner; int32_t role; int32_t level; int32_t units; int32_t room; int32_t leaving; int32_t on_screen; } BwSpot__9; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpot__9) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpot__9) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__9, defense) == 0);
FL_STATIC_ASSERT(offsetof(BwSpot__9, next_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__9, production) == 16);
FL_STATIC_ASSERT(offsetof(BwSpot__9, screen_time) == 24);
FL_STATIC_ASSERT(offsetof(BwSpot__9, kind) == 32);
FL_STATIC_ASSERT(offsetof(BwSpot__9, owner) == 36);
FL_STATIC_ASSERT(offsetof(BwSpot__9, role) == 40);
FL_STATIC_ASSERT(offsetof(BwSpot__9, level) == 44);
FL_STATIC_ASSERT(offsetof(BwSpot__9, units) == 48);
FL_STATIC_ASSERT(offsetof(BwSpot__9, room) == 52);
FL_STATIC_ASSERT(offsetof(BwSpot__9, leaving) == 56);
FL_STATIC_ASSERT(offsetof(BwSpot__9, on_screen) == 60);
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
typedef struct BwGun__10 { Fix x; Fix height; Fix z; Fix range; Fix cooldown; int32_t shoots; int32_t spare; } BwGun__10; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwGun__10) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwGun__10) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__10, x) == 0);
FL_STATIC_ASSERT(offsetof(BwGun__10, height) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__10, z) == 16);
FL_STATIC_ASSERT(offsetof(BwGun__10, range) == 24);
FL_STATIC_ASSERT(offsetof(BwGun__10, cooldown) == 32);
FL_STATIC_ASSERT(offsetof(BwGun__10, shoots) == 40);
FL_STATIC_ASSERT(offsetof(BwGun__10, spare) == 44);
typedef struct BwSide__11 { Fix damage; Fix speed; Fix morale; int32_t alive; int32_t neutral; int32_t team; int32_t units; int32_t room; int32_t smithies; int32_t morale_level; int32_t unit; } BwSide__11; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSide__11) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSide__11) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__11, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwSide__11, speed) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__11, morale) == 16);
FL_STATIC_ASSERT(offsetof(BwSide__11, alive) == 24);
FL_STATIC_ASSERT(offsetof(BwSide__11, neutral) == 28);
FL_STATIC_ASSERT(offsetof(BwSide__11, team) == 32);
FL_STATIC_ASSERT(offsetof(BwSide__11, units) == 36);
FL_STATIC_ASSERT(offsetof(BwSide__11, room) == 40);
FL_STATIC_ASSERT(offsetof(BwSide__11, smithies) == 44);
FL_STATIC_ASSERT(offsetof(BwSide__11, morale_level) == 48);
FL_STATIC_ASSERT(offsetof(BwSide__11, unit) == 52);
typedef struct BwMarch__12 { Fix nearest; Fix farthest; Fix length; int32_t id; int32_t owner; int32_t from; int32_t to; int32_t outside; int32_t inside; int32_t fake; int32_t spare; } BwMarch__12; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMarch__12) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMarch__12) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__12, nearest) == 0);
FL_STATIC_ASSERT(offsetof(BwMarch__12, farthest) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__12, length) == 16);
FL_STATIC_ASSERT(offsetof(BwMarch__12, id) == 24);
FL_STATIC_ASSERT(offsetof(BwMarch__12, owner) == 28);
FL_STATIC_ASSERT(offsetof(BwMarch__12, from) == 32);
FL_STATIC_ASSERT(offsetof(BwMarch__12, to) == 36);
FL_STATIC_ASSERT(offsetof(BwMarch__12, outside) == 40);
FL_STATIC_ASSERT(offsetof(BwMarch__12, inside) == 44);
FL_STATIC_ASSERT(offsetof(BwMarch__12, fake) == 48);
FL_STATIC_ASSERT(offsetof(BwMarch__12, spare) == 52);
typedef struct Flat__13 { Fix x; Fix y; } Flat__13; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__13) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__13) == 8);
FL_STATIC_ASSERT(offsetof(Flat__13, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__13, y) == 8);
typedef struct BwTimes__14 { Fix first_attack; Fix first_defense; Fix last_attack; Fix last_defense; } BwTimes__14; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwTimes__14) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwTimes__14) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__14, first_attack) == 0);
FL_STATIC_ASSERT(offsetof(BwTimes__14, first_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__14, last_attack) == 16);
FL_STATIC_ASSERT(offsetof(BwTimes__14, last_defense) == 24);
typedef struct BwOrder__15 { Fix wait; int32_t kind; int32_t from; int32_t to; int32_t units; } BwOrder__15; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOrder__15) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOrder__15) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__15, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwOrder__15, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__15, from) == 12);
FL_STATIC_ASSERT(offsetof(BwOrder__15, to) == 16);
FL_STATIC_ASSERT(offsetof(BwOrder__15, units) == 20);
typedef struct BwMind__16 { Fix safety; Fix reserve; Fix scan; Fix defend_time; Fix tower_factor; Fix smithy_factor; Fix distance_factor; Fix upgrade_after; Fix frost_every; Fix frost_rest; Fix develop; Fix near; Fix far; Fix hill_goal; int32_t min_group; int32_t attacks; int32_t defenses; int32_t one_upgrade; int32_t structured; int32_t converts; int32_t frost_attacks; int32_t frost_defenses; int32_t custom; int32_t mode; int32_t state; int32_t target; int32_t attacking; int32_t own_points; int32_t players; } BwMind__16; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMind__16) == 176);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMind__16) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__16, safety) == 0);
FL_STATIC_ASSERT(offsetof(BwMind__16, reserve) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__16, scan) == 16);
FL_STATIC_ASSERT(offsetof(BwMind__16, defend_time) == 24);
FL_STATIC_ASSERT(offsetof(BwMind__16, tower_factor) == 32);
FL_STATIC_ASSERT(offsetof(BwMind__16, smithy_factor) == 40);
FL_STATIC_ASSERT(offsetof(BwMind__16, distance_factor) == 48);
FL_STATIC_ASSERT(offsetof(BwMind__16, upgrade_after) == 56);
FL_STATIC_ASSERT(offsetof(BwMind__16, frost_every) == 64);
FL_STATIC_ASSERT(offsetof(BwMind__16, frost_rest) == 72);
FL_STATIC_ASSERT(offsetof(BwMind__16, develop) == 80);
FL_STATIC_ASSERT(offsetof(BwMind__16, near) == 88);
FL_STATIC_ASSERT(offsetof(BwMind__16, far) == 96);
FL_STATIC_ASSERT(offsetof(BwMind__16, hill_goal) == 104);
FL_STATIC_ASSERT(offsetof(BwMind__16, min_group) == 112);
FL_STATIC_ASSERT(offsetof(BwMind__16, attacks) == 116);
FL_STATIC_ASSERT(offsetof(BwMind__16, defenses) == 120);
FL_STATIC_ASSERT(offsetof(BwMind__16, one_upgrade) == 124);
FL_STATIC_ASSERT(offsetof(BwMind__16, structured) == 128);
FL_STATIC_ASSERT(offsetof(BwMind__16, converts) == 132);
FL_STATIC_ASSERT(offsetof(BwMind__16, frost_attacks) == 136);
FL_STATIC_ASSERT(offsetof(BwMind__16, frost_defenses) == 140);
FL_STATIC_ASSERT(offsetof(BwMind__16, custom) == 144);
FL_STATIC_ASSERT(offsetof(BwMind__16, mode) == 148);
FL_STATIC_ASSERT(offsetof(BwMind__16, state) == 152);
FL_STATIC_ASSERT(offsetof(BwMind__16, target) == 156);
FL_STATIC_ASSERT(offsetof(BwMind__16, attacking) == 160);
FL_STATIC_ASSERT(offsetof(BwMind__16, own_points) == 164);
FL_STATIC_ASSERT(offsetof(BwMind__16, players) == 168);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct BwState__17 { Float available; Float attack_coming; Float defense_coming; Float attack; Float defense; int32_t coming; int32_t attackers; int32_t defenders; int32_t enemy; } BwState__17; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwState__17) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwState__17) == 8);
FL_STATIC_ASSERT(offsetof(BwState__17, available) == 0);
FL_STATIC_ASSERT(offsetof(BwState__17, attack_coming) == 8);
FL_STATIC_ASSERT(offsetof(BwState__17, defense_coming) == 16);
FL_STATIC_ASSERT(offsetof(BwState__17, attack) == 24);
FL_STATIC_ASSERT(offsetof(BwState__17, defense) == 32);
FL_STATIC_ASSERT(offsetof(BwState__17, coming) == 40);
FL_STATIC_ASSERT(offsetof(BwState__17, attackers) == 44);
FL_STATIC_ASSERT(offsetof(BwState__17, defenders) == 48);
FL_STATIC_ASSERT(offsetof(BwState__17, enemy) == 52);
typedef struct BwScene__18 { Float time; Float row_distance; Float release; int32_t rows; int32_t slots; int32_t me; } BwScene__18; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScene__18) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScene__18) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__18, time) == 0);
FL_STATIC_ASSERT(offsetof(BwScene__18, row_distance) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__18, release) == 16);
FL_STATIC_ASSERT(offsetof(BwScene__18, rows) == 24);
FL_STATIC_ASSERT(offsetof(BwScene__18, slots) == 28);
FL_STATIC_ASSERT(offsetof(BwScene__18, me) == 32);
typedef struct BwSpot__19 { Float defense; Float next_defense; Float production; Float screen_time; int32_t kind; int32_t owner; int32_t role; int32_t level; int32_t units; int32_t room; int32_t leaving; int32_t on_screen; } BwSpot__19; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpot__19) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpot__19) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__19, defense) == 0);
FL_STATIC_ASSERT(offsetof(BwSpot__19, next_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__19, production) == 16);
FL_STATIC_ASSERT(offsetof(BwSpot__19, screen_time) == 24);
FL_STATIC_ASSERT(offsetof(BwSpot__19, kind) == 32);
FL_STATIC_ASSERT(offsetof(BwSpot__19, owner) == 36);
FL_STATIC_ASSERT(offsetof(BwSpot__19, role) == 40);
FL_STATIC_ASSERT(offsetof(BwSpot__19, level) == 44);
FL_STATIC_ASSERT(offsetof(BwSpot__19, units) == 48);
FL_STATIC_ASSERT(offsetof(BwSpot__19, room) == 52);
FL_STATIC_ASSERT(offsetof(BwSpot__19, leaving) == 56);
FL_STATIC_ASSERT(offsetof(BwSpot__19, on_screen) == 60);
typedef struct BwGun__20 { Float x; Float height; Float z; Float range; Float cooldown; int32_t shoots; int32_t spare; } BwGun__20; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwGun__20) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwGun__20) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__20, x) == 0);
FL_STATIC_ASSERT(offsetof(BwGun__20, height) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__20, z) == 16);
FL_STATIC_ASSERT(offsetof(BwGun__20, range) == 24);
FL_STATIC_ASSERT(offsetof(BwGun__20, cooldown) == 32);
FL_STATIC_ASSERT(offsetof(BwGun__20, shoots) == 40);
FL_STATIC_ASSERT(offsetof(BwGun__20, spare) == 44);
typedef struct BwSide__21 { Float damage; Float speed; Float morale; int32_t alive; int32_t neutral; int32_t team; int32_t units; int32_t room; int32_t smithies; int32_t morale_level; int32_t unit; } BwSide__21; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSide__21) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSide__21) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__21, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwSide__21, speed) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__21, morale) == 16);
FL_STATIC_ASSERT(offsetof(BwSide__21, alive) == 24);
FL_STATIC_ASSERT(offsetof(BwSide__21, neutral) == 28);
FL_STATIC_ASSERT(offsetof(BwSide__21, team) == 32);
FL_STATIC_ASSERT(offsetof(BwSide__21, units) == 36);
FL_STATIC_ASSERT(offsetof(BwSide__21, room) == 40);
FL_STATIC_ASSERT(offsetof(BwSide__21, smithies) == 44);
FL_STATIC_ASSERT(offsetof(BwSide__21, morale_level) == 48);
FL_STATIC_ASSERT(offsetof(BwSide__21, unit) == 52);
typedef struct BwMarch__22 { Float nearest; Float farthest; Float length; int32_t id; int32_t owner; int32_t from; int32_t to; int32_t outside; int32_t inside; int32_t fake; int32_t spare; } BwMarch__22; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMarch__22) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMarch__22) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__22, nearest) == 0);
FL_STATIC_ASSERT(offsetof(BwMarch__22, farthest) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__22, length) == 16);
FL_STATIC_ASSERT(offsetof(BwMarch__22, id) == 24);
FL_STATIC_ASSERT(offsetof(BwMarch__22, owner) == 28);
FL_STATIC_ASSERT(offsetof(BwMarch__22, from) == 32);
FL_STATIC_ASSERT(offsetof(BwMarch__22, to) == 36);
FL_STATIC_ASSERT(offsetof(BwMarch__22, outside) == 40);
FL_STATIC_ASSERT(offsetof(BwMarch__22, inside) == 44);
FL_STATIC_ASSERT(offsetof(BwMarch__22, fake) == 48);
FL_STATIC_ASSERT(offsetof(BwMarch__22, spare) == 52);
typedef struct Flat__23 { Float x; Float y; } Flat__23; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__23) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__23) == 8);
FL_STATIC_ASSERT(offsetof(Flat__23, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__23, y) == 8);
typedef struct BwTimes__24 { Float first_attack; Float first_defense; Float last_attack; Float last_defense; } BwTimes__24; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwTimes__24) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwTimes__24) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__24, first_attack) == 0);
FL_STATIC_ASSERT(offsetof(BwTimes__24, first_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__24, last_attack) == 16);
FL_STATIC_ASSERT(offsetof(BwTimes__24, last_defense) == 24);
typedef struct BwOrder__25 { Float wait; int32_t kind; int32_t from; int32_t to; int32_t units; } BwOrder__25; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOrder__25) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOrder__25) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__25, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwOrder__25, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__25, from) == 12);
FL_STATIC_ASSERT(offsetof(BwOrder__25, to) == 16);
FL_STATIC_ASSERT(offsetof(BwOrder__25, units) == 20);
typedef struct BwMind__26 { Float safety; Float reserve; Float scan; Float defend_time; Float tower_factor; Float smithy_factor; Float distance_factor; Float upgrade_after; Float frost_every; Float frost_rest; Float develop; Float near; Float far; Float hill_goal; int32_t min_group; int32_t attacks; int32_t defenses; int32_t one_upgrade; int32_t structured; int32_t converts; int32_t frost_attacks; int32_t frost_defenses; int32_t custom; int32_t mode; int32_t state; int32_t target; int32_t attacking; int32_t own_points; int32_t players; } BwMind__26; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMind__26) == 176);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMind__26) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__26, safety) == 0);
FL_STATIC_ASSERT(offsetof(BwMind__26, reserve) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__26, scan) == 16);
FL_STATIC_ASSERT(offsetof(BwMind__26, defend_time) == 24);
FL_STATIC_ASSERT(offsetof(BwMind__26, tower_factor) == 32);
FL_STATIC_ASSERT(offsetof(BwMind__26, smithy_factor) == 40);
FL_STATIC_ASSERT(offsetof(BwMind__26, distance_factor) == 48);
FL_STATIC_ASSERT(offsetof(BwMind__26, upgrade_after) == 56);
FL_STATIC_ASSERT(offsetof(BwMind__26, frost_every) == 64);
FL_STATIC_ASSERT(offsetof(BwMind__26, frost_rest) == 72);
FL_STATIC_ASSERT(offsetof(BwMind__26, develop) == 80);
FL_STATIC_ASSERT(offsetof(BwMind__26, near) == 88);
FL_STATIC_ASSERT(offsetof(BwMind__26, far) == 96);
FL_STATIC_ASSERT(offsetof(BwMind__26, hill_goal) == 104);
FL_STATIC_ASSERT(offsetof(BwMind__26, min_group) == 112);
FL_STATIC_ASSERT(offsetof(BwMind__26, attacks) == 116);
FL_STATIC_ASSERT(offsetof(BwMind__26, defenses) == 120);
FL_STATIC_ASSERT(offsetof(BwMind__26, one_upgrade) == 124);
FL_STATIC_ASSERT(offsetof(BwMind__26, structured) == 128);
FL_STATIC_ASSERT(offsetof(BwMind__26, converts) == 132);
FL_STATIC_ASSERT(offsetof(BwMind__26, frost_attacks) == 136);
FL_STATIC_ASSERT(offsetof(BwMind__26, frost_defenses) == 140);
FL_STATIC_ASSERT(offsetof(BwMind__26, custom) == 144);
FL_STATIC_ASSERT(offsetof(BwMind__26, mode) == 148);
FL_STATIC_ASSERT(offsetof(BwMind__26, state) == 152);
FL_STATIC_ASSERT(offsetof(BwMind__26, target) == 156);
FL_STATIC_ASSERT(offsetof(BwMind__26, attacking) == 160);
FL_STATIC_ASSERT(offsetof(BwMind__26, own_points) == 164);
FL_STATIC_ASSERT(offsetof(BwMind__26, players) == 168);
typedef struct BwStep { int32_t kind; int32_t from; int32_t to; int32_t units; } BwStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwStep) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BwStep) == 4);
FL_STATIC_ASSERT(offsetof(BwStep, kind) == 0);
FL_STATIC_ASSERT(offsetof(BwStep, from) == 4);
FL_STATIC_ASSERT(offsetof(BwStep, to) == 8);
FL_STATIC_ASSERT(offsetof(BwStep, units) == 12);
typedef struct BwScan__27 { Fix damage; Fix defense; Fix near_defense; Fix near_damage; Fix units; Fix holds; Fix attacked; Fix wave; } BwScan__27; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScan__27) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScan__27) == 8);
FL_STATIC_ASSERT(offsetof(BwScan__27, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwScan__27, defense) == 8);
FL_STATIC_ASSERT(offsetof(BwScan__27, near_defense) == 16);
FL_STATIC_ASSERT(offsetof(BwScan__27, near_damage) == 24);
FL_STATIC_ASSERT(offsetof(BwScan__27, units) == 32);
FL_STATIC_ASSERT(offsetof(BwScan__27, holds) == 40);
FL_STATIC_ASSERT(offsetof(BwScan__27, attacked) == 48);
FL_STATIC_ASSERT(offsetof(BwScan__27, wave) == 56);
typedef struct BwOutlook__28 { Fix damage; Fix defense; Fix enemies; Fix allies; int32_t point; int32_t mine; int32_t own; int32_t spare; } BwOutlook__28; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOutlook__28) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOutlook__28) == 8);
FL_STATIC_ASSERT(offsetof(BwOutlook__28, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwOutlook__28, defense) == 8);
FL_STATIC_ASSERT(offsetof(BwOutlook__28, enemies) == 16);
FL_STATIC_ASSERT(offsetof(BwOutlook__28, allies) == 24);
FL_STATIC_ASSERT(offsetof(BwOutlook__28, point) == 32);
FL_STATIC_ASSERT(offsetof(BwOutlook__28, mine) == 36);
FL_STATIC_ASSERT(offsetof(BwOutlook__28, own) == 40);
FL_STATIC_ASSERT(offsetof(BwOutlook__28, spare) == 44);
typedef struct BwErrand__29 { Fix wait; int32_t task; int32_t kind; int32_t from; int32_t to; int32_t units; int32_t spare; } BwErrand__29; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwErrand__29) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwErrand__29) == 8);
FL_STATIC_ASSERT(offsetof(BwErrand__29, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwErrand__29, task) == 8);
FL_STATIC_ASSERT(offsetof(BwErrand__29, kind) == 12);
FL_STATIC_ASSERT(offsetof(BwErrand__29, from) == 16);
FL_STATIC_ASSERT(offsetof(BwErrand__29, to) == 20);
FL_STATIC_ASSERT(offsetof(BwErrand__29, units) == 24);
FL_STATIC_ASSERT(offsetof(BwErrand__29, spare) == 28);
typedef struct BwPlanner__30 { Fix attack_share; Fix defense_share; Fix attack_delay; Fix defense_delay; Fix breeds; Fix pause; Fix mistake; int32_t attack_least; int32_t defense_least; int32_t attack_points; int32_t defense_points; int32_t extra; int32_t most_attacks; int32_t attacks; int32_t everything; int32_t supports; int32_t morale; int32_t picked; int32_t helps; int32_t converts; int32_t denied; } BwPlanner__30; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwPlanner__30) == 112);
FL_STATIC_ASSERT(FL_ALIGNOF(BwPlanner__30) == 8);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, attack_share) == 0);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, defense_share) == 8);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, attack_delay) == 16);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, defense_delay) == 24);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, breeds) == 32);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, pause) == 40);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, mistake) == 48);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, attack_least) == 56);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, defense_least) == 60);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, attack_points) == 64);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, defense_points) == 68);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, extra) == 72);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, most_attacks) == 76);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, attacks) == 80);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, everything) == 84);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, supports) == 88);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, morale) == 92);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, picked) == 96);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, helps) == 100);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, converts) == 104);
FL_STATIC_ASSERT(offsetof(BwPlanner__30, denied) == 108);
typedef struct BwScan__31 { Float damage; Float defense; Float near_defense; Float near_damage; Float units; Float holds; Float attacked; Float wave; } BwScan__31; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScan__31) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScan__31) == 8);
FL_STATIC_ASSERT(offsetof(BwScan__31, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwScan__31, defense) == 8);
FL_STATIC_ASSERT(offsetof(BwScan__31, near_defense) == 16);
FL_STATIC_ASSERT(offsetof(BwScan__31, near_damage) == 24);
FL_STATIC_ASSERT(offsetof(BwScan__31, units) == 32);
FL_STATIC_ASSERT(offsetof(BwScan__31, holds) == 40);
FL_STATIC_ASSERT(offsetof(BwScan__31, attacked) == 48);
FL_STATIC_ASSERT(offsetof(BwScan__31, wave) == 56);
typedef struct BwOutlook__32 { Float damage; Float defense; Float enemies; Float allies; int32_t point; int32_t mine; int32_t own; int32_t spare; } BwOutlook__32; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOutlook__32) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOutlook__32) == 8);
FL_STATIC_ASSERT(offsetof(BwOutlook__32, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwOutlook__32, defense) == 8);
FL_STATIC_ASSERT(offsetof(BwOutlook__32, enemies) == 16);
FL_STATIC_ASSERT(offsetof(BwOutlook__32, allies) == 24);
FL_STATIC_ASSERT(offsetof(BwOutlook__32, point) == 32);
FL_STATIC_ASSERT(offsetof(BwOutlook__32, mine) == 36);
FL_STATIC_ASSERT(offsetof(BwOutlook__32, own) == 40);
FL_STATIC_ASSERT(offsetof(BwOutlook__32, spare) == 44);
typedef struct BwErrand__33 { Float wait; int32_t task; int32_t kind; int32_t from; int32_t to; int32_t units; int32_t spare; } BwErrand__33; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwErrand__33) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwErrand__33) == 8);
FL_STATIC_ASSERT(offsetof(BwErrand__33, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwErrand__33, task) == 8);
FL_STATIC_ASSERT(offsetof(BwErrand__33, kind) == 12);
FL_STATIC_ASSERT(offsetof(BwErrand__33, from) == 16);
FL_STATIC_ASSERT(offsetof(BwErrand__33, to) == 20);
FL_STATIC_ASSERT(offsetof(BwErrand__33, units) == 24);
FL_STATIC_ASSERT(offsetof(BwErrand__33, spare) == 28);
typedef struct BwPlanner__34 { Float attack_share; Float defense_share; Float attack_delay; Float defense_delay; Float breeds; Float pause; Float mistake; int32_t attack_least; int32_t defense_least; int32_t attack_points; int32_t defense_points; int32_t extra; int32_t most_attacks; int32_t attacks; int32_t everything; int32_t supports; int32_t morale; int32_t picked; int32_t helps; int32_t converts; int32_t denied; } BwPlanner__34; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwPlanner__34) == 112);
FL_STATIC_ASSERT(FL_ALIGNOF(BwPlanner__34) == 8);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, attack_share) == 0);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, defense_share) == 8);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, attack_delay) == 16);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, defense_delay) == 24);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, breeds) == 32);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, pause) == 40);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, mistake) == 48);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, attack_least) == 56);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, defense_least) == 60);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, attack_points) == 64);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, defense_points) == 68);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, extra) == 72);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, most_attacks) == 76);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, attacks) == 80);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, everything) == 84);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, supports) == 88);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, morale) == 92);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, picked) == 96);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, helps) == 100);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, converts) == 104);
FL_STATIC_ASSERT(offsetof(BwPlanner__34, denied) == 108);
typedef struct BwAim__35 { Fix x; Fix height; Fix z; int32_t point; int32_t other; } BwAim__35; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwAim__35) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwAim__35) == 8);
FL_STATIC_ASSERT(offsetof(BwAim__35, x) == 0);
FL_STATIC_ASSERT(offsetof(BwAim__35, height) == 8);
FL_STATIC_ASSERT(offsetof(BwAim__35, z) == 16);
FL_STATIC_ASSERT(offsetof(BwAim__35, point) == 24);
FL_STATIC_ASSERT(offsetof(BwAim__35, other) == 28);
typedef struct BwSpell__36 { Fix range; Fix duration; Fix percent; Fix amount; Fix cast_time; Fix tower_range; Fix map_width; Fix map_height; Fix view_x; Fix view_z; Fix view_width; Fix view_height; Fix luck_x; Fix luck_z; int32_t skill; int32_t levels; int32_t role; int32_t level; int32_t most_morale; } BwSpell__36; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpell__36) == 136);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpell__36) == 8);
FL_STATIC_ASSERT(offsetof(BwSpell__36, range) == 0);
FL_STATIC_ASSERT(offsetof(BwSpell__36, duration) == 8);
FL_STATIC_ASSERT(offsetof(BwSpell__36, percent) == 16);
FL_STATIC_ASSERT(offsetof(BwSpell__36, amount) == 24);
FL_STATIC_ASSERT(offsetof(BwSpell__36, cast_time) == 32);
FL_STATIC_ASSERT(offsetof(BwSpell__36, tower_range) == 40);
FL_STATIC_ASSERT(offsetof(BwSpell__36, map_width) == 48);
FL_STATIC_ASSERT(offsetof(BwSpell__36, map_height) == 56);
FL_STATIC_ASSERT(offsetof(BwSpell__36, view_x) == 64);
FL_STATIC_ASSERT(offsetof(BwSpell__36, view_z) == 72);
FL_STATIC_ASSERT(offsetof(BwSpell__36, view_width) == 80);
FL_STATIC_ASSERT(offsetof(BwSpell__36, view_height) == 88);
FL_STATIC_ASSERT(offsetof(BwSpell__36, luck_x) == 96);
FL_STATIC_ASSERT(offsetof(BwSpell__36, luck_z) == 104);
FL_STATIC_ASSERT(offsetof(BwSpell__36, skill) == 112);
FL_STATIC_ASSERT(offsetof(BwSpell__36, levels) == 116);
FL_STATIC_ASSERT(offsetof(BwSpell__36, role) == 120);
FL_STATIC_ASSERT(offsetof(BwSpell__36, level) == 124);
FL_STATIC_ASSERT(offsetof(BwSpell__36, most_morale) == 128);
typedef struct BwAim__37 { Float x; Float height; Float z; int32_t point; int32_t other; } BwAim__37; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwAim__37) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwAim__37) == 8);
FL_STATIC_ASSERT(offsetof(BwAim__37, x) == 0);
FL_STATIC_ASSERT(offsetof(BwAim__37, height) == 8);
FL_STATIC_ASSERT(offsetof(BwAim__37, z) == 16);
FL_STATIC_ASSERT(offsetof(BwAim__37, point) == 24);
FL_STATIC_ASSERT(offsetof(BwAim__37, other) == 28);
typedef struct BwSpell__38 { Float range; Float duration; Float percent; Float amount; Float cast_time; Float tower_range; Float map_width; Float map_height; Float view_x; Float view_z; Float view_width; Float view_height; Float luck_x; Float luck_z; int32_t skill; int32_t levels; int32_t role; int32_t level; int32_t most_morale; } BwSpell__38; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpell__38) == 136);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpell__38) == 8);
FL_STATIC_ASSERT(offsetof(BwSpell__38, range) == 0);
FL_STATIC_ASSERT(offsetof(BwSpell__38, duration) == 8);
FL_STATIC_ASSERT(offsetof(BwSpell__38, percent) == 16);
FL_STATIC_ASSERT(offsetof(BwSpell__38, amount) == 24);
FL_STATIC_ASSERT(offsetof(BwSpell__38, cast_time) == 32);
FL_STATIC_ASSERT(offsetof(BwSpell__38, tower_range) == 40);
FL_STATIC_ASSERT(offsetof(BwSpell__38, map_width) == 48);
FL_STATIC_ASSERT(offsetof(BwSpell__38, map_height) == 56);
FL_STATIC_ASSERT(offsetof(BwSpell__38, view_x) == 64);
FL_STATIC_ASSERT(offsetof(BwSpell__38, view_z) == 72);
FL_STATIC_ASSERT(offsetof(BwSpell__38, view_width) == 80);
FL_STATIC_ASSERT(offsetof(BwSpell__38, view_height) == 88);
FL_STATIC_ASSERT(offsetof(BwSpell__38, luck_x) == 96);
FL_STATIC_ASSERT(offsetof(BwSpell__38, luck_z) == 104);
FL_STATIC_ASSERT(offsetof(BwSpell__38, skill) == 112);
FL_STATIC_ASSERT(offsetof(BwSpell__38, levels) == 116);
FL_STATIC_ASSERT(offsetof(BwSpell__38, role) == 120);
FL_STATIC_ASSERT(offsetof(BwSpell__38, level) == 124);
FL_STATIC_ASSERT(offsetof(BwSpell__38, most_morale) == 128);
#ifndef FL_TYPE_fl_arr_BwState__7
#define FL_TYPE_fl_arr_BwState__7
typedef struct { BwState__7 *ptr; int64_t len; } fl_arr_BwState__7;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwState__7) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSpot__9
#define FL_TYPE_fl_arr_BwSpot__9
typedef struct { BwSpot__9 *ptr; int64_t len; } fl_arr_BwSpot__9;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSpot__9) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwPlan
#define FL_TYPE_fl_arr_BwPlan
typedef struct { BwPlan *ptr; int64_t len; } fl_arr_BwPlan;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwPlan) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwGun__10
#define FL_TYPE_fl_arr_BwGun__10
typedef struct { BwGun__10 *ptr; int64_t len; } fl_arr_BwGun__10;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwGun__10) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSide__11
#define FL_TYPE_fl_arr_BwSide__11
typedef struct { BwSide__11 *ptr; int64_t len; } fl_arr_BwSide__11;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSide__11) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwMarch__12
#define FL_TYPE_fl_arr_BwMarch__12
typedef struct { BwMarch__12 *ptr; int64_t len; } fl_arr_BwMarch__12;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwMarch__12) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_Flat__13
#define FL_TYPE_fl_arr_Flat__13
typedef struct { Flat__13 *ptr; int64_t len; } fl_arr_Flat__13;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flat__13) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwTimes__14
#define FL_TYPE_fl_arr_BwTimes__14
typedef struct { BwTimes__14 *ptr; int64_t len; } fl_arr_BwTimes__14;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwTimes__14) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOrder__15
#define FL_TYPE_fl_arr_BwOrder__15
typedef struct { BwOrder__15 *ptr; int64_t len; } fl_arr_BwOrder__15;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOrder__15) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwState__17
#define FL_TYPE_fl_arr_BwState__17
typedef struct { BwState__17 *ptr; int64_t len; } fl_arr_BwState__17;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwState__17) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSpot__19
#define FL_TYPE_fl_arr_BwSpot__19
typedef struct { BwSpot__19 *ptr; int64_t len; } fl_arr_BwSpot__19;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSpot__19) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwGun__20
#define FL_TYPE_fl_arr_BwGun__20
typedef struct { BwGun__20 *ptr; int64_t len; } fl_arr_BwGun__20;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwGun__20) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSide__21
#define FL_TYPE_fl_arr_BwSide__21
typedef struct { BwSide__21 *ptr; int64_t len; } fl_arr_BwSide__21;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSide__21) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwMarch__22
#define FL_TYPE_fl_arr_BwMarch__22
typedef struct { BwMarch__22 *ptr; int64_t len; } fl_arr_BwMarch__22;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwMarch__22) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Flat__23
#define FL_TYPE_fl_arr_Flat__23
typedef struct { Flat__23 *ptr; int64_t len; } fl_arr_Flat__23;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flat__23) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwTimes__24
#define FL_TYPE_fl_arr_BwTimes__24
typedef struct { BwTimes__24 *ptr; int64_t len; } fl_arr_BwTimes__24;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwTimes__24) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOrder__25
#define FL_TYPE_fl_arr_BwOrder__25
typedef struct { BwOrder__25 *ptr; int64_t len; } fl_arr_BwOrder__25;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOrder__25) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwStep
#define FL_TYPE_fl_arr_BwStep
typedef struct { BwStep *ptr; int64_t len; } fl_arr_BwStep;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwStep) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwScan__27
#define FL_TYPE_fl_arr_BwScan__27
typedef struct { BwScan__27 *ptr; int64_t len; } fl_arr_BwScan__27;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwScan__27) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOutlook__28
#define FL_TYPE_fl_arr_BwOutlook__28
typedef struct { BwOutlook__28 *ptr; int64_t len; } fl_arr_BwOutlook__28;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOutlook__28) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwErrand__29
#define FL_TYPE_fl_arr_BwErrand__29
typedef struct { BwErrand__29 *ptr; int64_t len; } fl_arr_BwErrand__29;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwErrand__29) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwScan__31
#define FL_TYPE_fl_arr_BwScan__31
typedef struct { BwScan__31 *ptr; int64_t len; } fl_arr_BwScan__31;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwScan__31) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOutlook__32
#define FL_TYPE_fl_arr_BwOutlook__32
typedef struct { BwOutlook__32 *ptr; int64_t len; } fl_arr_BwOutlook__32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOutlook__32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwErrand__33
#define FL_TYPE_fl_arr_BwErrand__33
typedef struct { BwErrand__33 *ptr; int64_t len; } fl_arr_BwErrand__33;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwErrand__33) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwAim__35
#define FL_TYPE_fl_arr_BwAim__35
typedef struct { BwAim__35 *ptr; int64_t len; } fl_arr_BwAim__35;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwAim__35) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwAim__37
#define FL_TYPE_fl_arr_BwAim__37
typedef struct { BwAim__37 *ptr; int64_t len; } fl_arr_BwAim__37;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwAim__37) == FL_ALIGNOF(int64_t));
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
fl_arr_BwState__7 nemi_bw_look(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwPlan plans, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_BwMarch__12 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_int reserved, Fix near, fl_arr_int coming, fl_arr_BwTimes__14 times);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwOrder__15 nemi_bw_think(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwPlan plans, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_BwMarch__12 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, BwMind__16 m, fl_arr_BwState__7 states, fl_arr_int coming, fl_arr_Fix attack_after, fl_arr_Fix factor, fl_arr_int slots, fl_arr_Fix hill, fl_arr_int side);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_losses(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to, int32_t count, int32_t owner);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwState__17 nemi_bw_look_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwPlan plans, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_BwMarch__22 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_int reserved, Float near, fl_arr_int coming, fl_arr_BwTimes__24 times);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwOrder__25 nemi_bw_think_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwPlan plans, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_BwMarch__22 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, BwMind__26 m, fl_arr_BwState__17 states, fl_arr_int coming, fl_arr_Float attack_after, fl_arr_Float factor, fl_arr_int slots, fl_arr_Float hill, fl_arr_int side);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_losses_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to, int32_t count, int32_t owner);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwStep nemi_bw_ashley(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwPlan plans, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_BwMarch__12 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_Fix breed, fl_arr_int busy, fl_arr_int needs);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwScan__27 nemi_bw_scan(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwPlan plans, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_BwMarch__12 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, Fix breeds, Fix delay, fl_arr_int ignore, fl_arr_BwOutlook__28 outlook);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_clusters(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwPlan plans, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_BwMarch__12 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, Fix mistake, fl_arr_BwScan__27 scans, fl_arr_BwOutlook__28 outlook);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwErrand__29 nemi_bw_plan(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwPlan plans, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_BwMarch__12 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, BwPlanner__30 m, int32_t job, fl_arr_BwScan__27 scans, fl_arr_BwOutlook__28 outlook, fl_arr_int clusters, fl_arr_int reserved, fl_arr_int tasked, fl_arr_int sources, fl_arr_int targets, fl_arr_int ignore, fl_arr_int tally);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_build(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwPlan plans, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_BwMarch__12 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, BwPlanner__30 m, fl_arr_BwScan__27 scans, fl_arr_BwOutlook__28 outlook, fl_arr_int reserved);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwStep nemi_bw_ashley_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwPlan plans, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_BwMarch__22 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_Float breed, fl_arr_int busy, fl_arr_int needs);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwScan__31 nemi_bw_scan_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwPlan plans, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_BwMarch__22 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, Float breeds, Float delay, fl_arr_int ignore, fl_arr_BwOutlook__32 outlook);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_clusters_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwPlan plans, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_BwMarch__22 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, Float mistake, fl_arr_BwScan__31 scans, fl_arr_BwOutlook__32 outlook);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwErrand__33 nemi_bw_plan_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwPlan plans, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_BwMarch__22 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, BwPlanner__34 m, int32_t job, fl_arr_BwScan__31 scans, fl_arr_BwOutlook__32 outlook, fl_arr_int clusters, fl_arr_int reserved, fl_arr_int tasked, fl_arr_int sources, fl_arr_int targets, fl_arr_int ignore, fl_arr_int tally);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_build_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwPlan plans, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_BwMarch__22 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, BwPlanner__34 m, fl_arr_BwScan__31 scans, fl_arr_BwOutlook__32 outlook, fl_arr_int reserved);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwAim__35 nemi_bw_aim(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwPlan plans, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_BwMarch__12 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, BwSpell__36 spell, fl_arr_BwState__7 states, fl_arr_BwTimes__14 times, fl_arr_Flat__13 units, fl_arr_int first, fl_arr_int charms, fl_arr_int marks, fl_arr_Fix memory, fl_arr_int drawn);
int32_t nemi_bw_clicked(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwPlan plans, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_BwMarch__12 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, Fix x, Fix z);
void nemi_bw_started(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwPlan plans, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_BwMarch__12 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, int32_t skill, int32_t last, fl_arr_int best);
bool nemi_bw_worth_a_gun(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwPlan plans, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_BwMarch__12 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to);
int32_t nemi_bw_lead_away(BwScene__8 s, fl_arr_BwSpot__9 spots, fl_arr_BwPlan plans, fl_arr_BwGun__10 guns, fl_arr_BwSide__11 sides, fl_arr_BwMarch__12 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__13 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_Fix geometry, int32_t from, int32_t owner, int32_t count, Fix far);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwAim__37 nemi_bw_aim_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwPlan plans, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_BwMarch__22 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, BwSpell__38 spell, fl_arr_BwState__17 states, fl_arr_BwTimes__24 times, fl_arr_Flat__23 units, fl_arr_int first, fl_arr_int charms, fl_arr_int marks, fl_arr_Float memory, fl_arr_int drawn);
int32_t nemi_bw_clicked_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwPlan plans, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_BwMarch__22 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, Float x, Float z);
void nemi_bw_started_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwPlan plans, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_BwMarch__22 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, int32_t skill, int32_t last, fl_arr_int best);
bool nemi_bw_worth_a_gun_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwPlan plans, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_BwMarch__22 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to);
int32_t nemi_bw_lead_away_float(BwScene__18 s, fl_arr_BwSpot__19 spots, fl_arr_BwPlan plans, fl_arr_BwGun__20 guns, fl_arr_BwSide__21 sides, fl_arr_BwMarch__22 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__23 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_Float geometry, int32_t from, int32_t owner, int32_t count, Float far);

#ifdef __cplusplus
}
#endif
#endif
