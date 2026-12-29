#include "nemi_fdg_start.h"
// Made by tools/fledge/generate.py from engine/fledge. Do not edit.
// 32-bit ARM and x86, where only Clang has integers of this size.
#ifndef __SIZEOF_INT128__
#define __int128 _BitInt(128)
#endif
// Android has no ucontext functions. Only coroutines on 32 bits call them, and code of the engine starts none.
#if defined(__ANDROID__) && !defined(__LP64__)
#define getcontext(c) abort()
#define makecontext(...) abort()
#define swapcontext(a, b) abort()
#endif
typedef struct S_game_data_TextSpot S_game_data_TextSpot;
typedef struct S_game_rows_Doc S_game_rows_Doc;
typedef struct S_game_rows_At S_game_rows_At;
typedef struct S_game_rows_Object S_game_rows_Object;
typedef struct S_ui_keyboard__Layout S_ui_keyboard__Layout;
typedef struct S_ui_keyboard_Keyboard S_ui_keyboard_Keyboard;
typedef struct S_ui_keyboard_KeyboardState S_ui_keyboard_KeyboardState;
typedef struct S_ui_keyboard_KeyboardKey S_ui_keyboard_KeyboardKey;
struct S_game_data_TextSpot { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_data_TextSpot) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f3) == 12, "layout");
_Static_assert(sizeof(struct S_game_data_TextSpot) == 16, "layout");
#endif
struct S_game_rows_At { int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_At) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_At, f0) == 0, "layout");
_Static_assert(sizeof(struct S_game_rows_At) == 4, "layout");
#endif
struct S_ui_keyboard_KeyboardState { double f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_keyboard_KeyboardState) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardState, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardState, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardState, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardState, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardState, f4) == 20, "layout");
_Static_assert(sizeof(struct S_ui_keyboard_KeyboardState) == 24, "layout");
#endif
struct S_game_rows_Doc { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_Doc) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f2) == 16, "layout");
#endif
struct S_game_rows_Object { S_game_rows_Doc * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_Object) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Object, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Object, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Object, f2) == 16, "layout");
#endif
struct S_ui_keyboard__Layout { tn_str * f0; tn_str * f1; tn_arr * f2; tn_arr * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_keyboard__Layout) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard__Layout, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard__Layout, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard__Layout, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard__Layout, f3) == 24, "layout");
#endif
struct S_ui_keyboard_Keyboard { tn_arr * f0; tn_arr * f1; tn_str * f2; S_game_rows_Doc * f3; S_game_rows_Object * f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_keyboard_Keyboard) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_Keyboard, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_Keyboard, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_Keyboard, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_Keyboard, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_Keyboard, f4) == 32, "layout");
struct S_ui_keyboard_KeyboardKey { tn_str * f1; tn_str * f2; tn_str * f3; int32_t f0; };
_Static_assert((sizeof(struct S_ui_keyboard_KeyboardKey) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardKey, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardKey, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardKey, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardKey, f0) == 24, "layout");
#else
struct S_ui_keyboard_KeyboardKey { int32_t f0; tn_str * f1; tn_str * f2; tn_str * f3; };
#endif
static S_ui_keyboard_Keyboard * f__open_view_keyboard(tn_arr * v0, tn_arr * v1);
static inline int32_t f_first_view_keyboard(tn_arr * v0, tn_arr * v1);
static inline int32_t f_language(tn_arr * v0, tn_arr * v1, tn_str * v2);
static inline S_ui_keyboard_KeyboardState f_press_view_keyboard(tn_arr * v0, tn_arr * v1, S_ui_keyboard_KeyboardState v2, tn_str * v3, double v4);
static void f_keys_view_keyboard(tn_arr * v0, tn_arr * v1, S_ui_keyboard_KeyboardState v2, void * v3);
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_says(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static S_game_rows_Object * f_object_of(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline S_game_rows_At f_get_game_rows(S_game_rows_Object * v0, tn_str * v1);
static inline S_game_rows_At f_value_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static S_game_rows_Object * f_below_game_rows(S_game_rows_Object * v0, tn_str * v1);
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static S_ui_keyboard_Keyboard * f_open_ui_keyboard(S_game_rows_Doc * v0);
static tn_arr * f__lines_ui_keyboard(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_arr * f__words_ui_keyboard(tn_str * v0);
static inline int32_t f__number_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1);
static inline int32_t f_first_ui_keyboard(S_ui_keyboard_Keyboard * v0);
static inline int32_t f_of_language(S_ui_keyboard_Keyboard * v0, tn_str * v1);
static tn_str * f__after_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1);
static tn_str * f__label_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1);
static inline S_ui_keyboard_KeyboardState f_press_ui_keyboard(S_ui_keyboard_Keyboard * v0, S_ui_keyboard_KeyboardState v1, tn_str * v2, double v3);
static tn_arr * f_keys_ui_keyboard(S_ui_keyboard_Keyboard * v0, S_ui_keyboard_KeyboardState v1);
static tn_str * f_upper_of(tn_str * v0);
struct c_mesh_reduce_615 { tn_str * * p_304; tn_arr * *o_304; };
static void w_mesh_reduce_573(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_615 *c = c_;
tn_str * * p_304 = c->p_304; tn_arr * *o_304 = c->o_304;
tn_str * v10;
for (int64_t i_304 = lo; i_304 < hi; i_304++) {
v10 = p_304[i_304];
tn_arr * t_305 = f__words_ui_keyboard(v10);
o_304[i_304] = t_305;
}
}
struct c_mesh_reduce_616 { S_game_rows_At * p_306; tn_str * *o_306; S_game_rows_Doc * v0; };
static void w_mesh_reduce_574(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_616 *c = c_;
S_game_rows_At * p_306 = c->p_306; tn_str * *o_306 = c->o_306;
S_game_rows_Doc * v0 = c->v0;
S_game_rows_At v11;
for (int64_t i_306 = lo; i_306 < hi; i_306++) {
v11 = p_306[i_306];
static const struct { int32_t len; char d[1]; } s_307 = { 0, { 0 } };
tn_str * t_308 = f_word_game_rows(v0, v11, ((tn_str *)&s_307));
o_306[i_306] = t_308;
}
}
struct c_mesh_reduce_617 { S_game_rows_At * p_309; tn_arr * *o_309; S_game_rows_Doc * v0; };
static void w_mesh_reduce_575(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_617 *c = c_;
S_game_rows_At * p_309 = c->p_309; tn_arr * *o_309 = c->o_309;
S_game_rows_Doc * v0 = c->v0;
S_game_rows_At v2;
S_game_rows_At v3;
for (int64_t i_309 = lo; i_309 < hi; i_309++) {
v2 = p_309[i_309];
tn_arr * t_310;
int32_t t_311 = f_kind_of_game_rows(v0, v2);
uint8_t t_312 = (t_311 == 4);
switch (t_312) {
case INT64_C(1):
{
tn_arr * t_313 = f_list_of_game_rows(v0, v2);
tn_arr *x_314 = t_313;
int64_t n_314 = x_314->len;
S_game_rows_At *p_314 = x_314->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_314 = tn_arr_new(n_314, 8, 35601252407);
#else
tn_arr *t_314 = tn_arr_new(n_314, 4, 35601252407);
#endif
tn_str * *o_314 = t_314->p;
for (int64_t i_314 = 0; i_314 < n_314; i_314++) {
v3 = p_314[i_314];
static const struct { int32_t len; char d[1]; } s_315 = { 0, { 0 } };
tn_str * t_316 = f_word_game_rows(v0, v3, ((tn_str *)&s_315));
o_314[i_314] = t_316;
}
t_310 = t_314;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_317 = { 0, { 0 } };
tn_str * t_318 = f_word_game_rows(v0, v2, ((tn_str *)&s_317));
tn_arr * t_319 = f__words_ui_keyboard(t_318);
t_310 = t_319;
break;
}
}
o_309[i_309] = t_310;
}
}
struct c_mesh_reduce_618 { S_game_rows_At * p_320; tn_str * *o_320; S_game_rows_Doc * v0; };
static void w_mesh_reduce_576(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_618 *c = c_;
S_game_rows_At * p_320 = c->p_320; tn_str * *o_320 = c->o_320;
S_game_rows_Doc * v0 = c->v0;
S_game_rows_At v3;
for (int64_t i_320 = lo; i_320 < hi; i_320++) {
v3 = p_320[i_320];
static const struct { int32_t len; char d[1]; } s_321 = { 0, { 0 } };
tn_str * t_322 = f_word_game_rows(v0, v3, ((tn_str *)&s_321));
o_320[i_320] = t_322;
}
}
struct c_mesh_reduce_619 { tn_str * * p_323; tn_str * *o_323; };
static void w_mesh_reduce_577(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_619 *c = c_;
tn_str * * p_323 = c->p_323; tn_str * *o_323 = c->o_323;
tn_str * v1;
int64_t k_323 = base + *acc;
for (int64_t i_323 = lo; i_323 < hi; i_323++) {
v1 = p_323[i_323];
static const struct { int32_t len; char d[1]; } s_324 = { 0, { 0 } };
o_323[k_323] = v1; k_323 += ((uint8_t)!tn_streq(v1, ((tn_str *)&s_324)));
}
*acc = k_323 - base;
}
static S_ui_keyboard_Keyboard * f__open_view_keyboard(tn_arr * v0, tn_arr * v1) {
S_game_rows_Doc * t_1 = tn_alloc(sizeof(S_game_rows_Doc));
t_1->f0 = v0;
t_1->f1 = v0;
t_1->f2 = v1;
S_ui_keyboard_Keyboard * t_2 = f_open_ui_keyboard(t_1);
return t_2;
}
static inline int32_t f_first_view_keyboard(tn_arr * v0, tn_arr * v1) {
S_ui_keyboard_Keyboard * t_1 = f__open_view_keyboard(v0, v1);
int32_t t_2 = f_first_ui_keyboard(t_1);
return t_2;
}
static inline int32_t f_language(tn_arr * v0, tn_arr * v1, tn_str * v2) {
S_ui_keyboard_Keyboard * t_1 = f__open_view_keyboard(v0, v1);
int32_t t_2 = f_of_language(t_1, v2);
return t_2;
}
static inline S_ui_keyboard_KeyboardState f_press_view_keyboard(tn_arr * v0, tn_arr * v1, S_ui_keyboard_KeyboardState v2, tn_str * v3, double v4) {
S_ui_keyboard_Keyboard * t_1 = f__open_view_keyboard(v0, v1);
S_ui_keyboard_KeyboardState t_2 = f_press_ui_keyboard(t_1, v2, v3, v4);
return t_2;
}
static void f_keys_view_keyboard(tn_arr * v0, tn_arr * v1, S_ui_keyboard_KeyboardState v2, void * v3) {
S_ui_keyboard_KeyboardKey * v4;
S_ui_keyboard_Keyboard * t_1 = f__open_view_keyboard(v0, v1);
tn_arr * t_2 = f_keys_ui_keyboard(t_1, v2);
tn_arr * t_3 = t_2;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) { 
v4 = ((S_ui_keyboard_KeyboardKey * *)t_3->p)[it_3];
int32_t t_4 = v4->f0;
tn_str * t_5 = v4->f1;
tn_str * t_6 = v4->f2;
tn_str * t_7 = v4->f3;
((void (*)(void *, int32_t, tn_str *, tn_str *, tn_str *))*(void **)v3)(v3, t_4, t_5, t_6, t_7);
}


}
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t t_1;
int32_t t_2 = v1.f0;
uint8_t t_3 = (t_2 < 0);
switch (t_3) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824209, t_6, t_4->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6].f0;
t_1 = t_7;
break;
}
}
return t_1;
}
static inline uint8_t f_says(S_game_rows_Doc * v0, int32_t v1, tn_str * v2) {
S_game_data_TextSpot v3;
tn_arr * v4;
int32_t v5;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 81570824212, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f2;
int32_t t_5 = v3.f1;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 81570824213, 0, 0);
int32_t t_7 = v2->len;
if ((t_6 != t_7)) {
return 0;
}
tn_arr * t_8;
int32_t t_9 = v3.f3;
uint8_t t_10 = (t_9 > 0);
switch (t_10) {
case INT64_C(1):
{
tn_arr * t_11 = v0->f1;
t_8 = t_11;
break;
}
default: {
tn_arr * t_12 = v0->f0;
t_8 = t_12;
break;
}
}
v4 = t_8;
int32_t t_13 = v2->len;
int32_t t_14 = t_13;
int64_t l_15 = v4->len; void *d_15 = (void *)v4->p;
int64_t l_16 = v2->len; void *d_16 = (void *)v2->d;
{
for (v5 = 0; v5 < t_14; v5++) { 
int32_t t_17 = v3.f1;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v5, &t_18), 0)) tn_panic(217, 81570824215, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824215, t_19, l_15);
int32_t t_20 = ((tn_u8 *)d_15)[t_19];
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_16, 0)) tn_panic(1, 81570824215, t_21, l_16);
int32_t t_22 = (uint8_t)((char *)d_16)[t_21];
if ((t_20 != t_22)) {
return 0;
}
}

}

return 1;
}
static inline tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1) {
S_game_data_TextSpot v2;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 81570824220, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v2 = t_3;
tn_arr * t_4;
int32_t t_5 = v2.f3;
uint8_t t_6 = (t_5 > 0);
switch (t_6) {
case INT64_C(1):
{
tn_arr * t_7 = v0->f1;
t_4 = t_7;
break;
}
default: {
tn_arr * t_8 = v0->f0;
t_4 = t_8;
break;
}
}
int32_t t_9 = v2.f1;
int32_t t_10 = v2.f2;
tn_arr * t_11 = tn_arr_slice(t_4, t_9, (int64_t)t_10, 1, 81570824221);
tn_str * t_12 = tn_str_bytes(t_11);
return t_12;
}
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1) {
tn_arr * v2;
S_game_data_TextSpot v3;
int32_t v4;
int32_t v5;
S_game_data_TextSpot v6;
tn_arr * t_1 = v0->f2;
v2 = t_1;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 81570824227, t_2, v2->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)v2->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f0;
if ((t_4 < 4)) {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_5), 0)) tn_panic(217, 81570824228, 0, 0);
return t_5;
}
int32_t t_6 = v3.f2;
if ((t_6 > v1)) {
int32_t t_7 = v3.f2;
return t_7;
}
v4 = v1;
v5 = 1;
int64_t l_8 = v2->len; void *d_8 = (void *)v2->p;
for (;;) { 
if (!(v5 > 0)) break;
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824233, t_9, l_8);
S_game_data_TextSpot t_10 = ((S_game_data_TextSpot *)d_8)[t_9];
v6 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_11), 0)) tn_panic(217, 81570824234, 0, 0);
v4 = t_11;
int32_t t_12 = v6.f0;
if ((t_12 == 6)) {
continue;
}
v5 = (v5 - 1);
int32_t t_13 = v6.f0;
if ((t_13 >= 4)) {
int32_t t_14 = v6.f3;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v5, t_14, &t_15), 0)) tn_panic(217, 81570824237, 0, 0);
v5 = t_15;
}
}


return v4;
}
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2) {
int32_t t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 == v2);
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824242, t_6, t_4->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6].f3;
t_1 = t_7;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t t_1 = f__count_game_rows(v0, v1, 4);
tn_arr * t_2 = tn_arr_fill(t_1, (S_game_rows_At[]){ v1 }, sizeof(S_game_rows_At), 81570824245);
v2 = t_2;
int32_t t_3 = v1.f0;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 81570824246, 0, 0);
v3 = t_4;
int32_t t_5 = v2->len;
int32_t t_6 = t_5;
int64_t l_7 = v2->len; void *d_7 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_6, l_7), 1, 1.0)) {
for (v4 = 0; v4 < t_6; v4++) { 
int64_t t_8 = (int64_t)v4;
((S_game_rows_At *)d_7)[t_8] = ((S_game_rows_At){ .f0 = v3 });
int32_t t_9 = f_after_game_rows(v0, v3);
v3 = t_9;
}
} else {
for (v4 = 0; v4 < t_6; v4++) { 
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824248, t_10, l_7);
((S_game_rows_At *)d_7)[t_10] = ((S_game_rows_At){ .f0 = v3 });
int32_t t_11 = f_after_game_rows(v0, v3);
v3 = t_11;
}

}

return v2;
}
static S_game_rows_Object * f_object_of(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t v2;
tn_arr * v3;
tn_arr * v4;
int32_t v5;
int32_t v6;
int32_t t_1 = f__count_game_rows(v0, v1, 5);
v2 = t_1;
tn_arr * t_2 = tn_arr_fill(v2, &(int32_t){ 0 }, 4, 81570824259);
v3 = t_2;
tn_arr * t_3 = tn_arr_fill(v2, (S_game_rows_At[]){ v1 }, sizeof(S_game_rows_At), 81570824260);
v4 = t_3;
int32_t t_4 = v1.f0;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 81570824261, 0, 0);
v5 = t_5;
int32_t t_6 = v2;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
int64_t l_8 = v4->len; void *d_8 = (void *)v4->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_6, l_7) && tn_fits(INT64_C(0), 0, t_6, l_8), 1, 1.0)) {
for (v6 = 0; v6 < t_6; v6++) { 
int64_t t_9 = (int64_t)v6;
((int32_t *)d_7)[t_9] = v5;
int64_t t_10 = (int64_t)v6;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_11), 0)) tn_panic(217, 81570824264, 0, 0);
((S_game_rows_At *)d_8)[t_10] = ((S_game_rows_At){ .f0 = t_11 });
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_12), 0)) tn_panic(217, 81570824265, 0, 0);
int32_t t_13 = f_after_game_rows(v0, t_12);
v5 = t_13;
}
} else {
for (v6 = 0; v6 < t_6; v6++) { 
int64_t t_14 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824263, t_14, l_7);
((int32_t *)d_7)[t_14] = v5;
int64_t t_15 = (int64_t)v6;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_16), 0)) tn_panic(217, 81570824264, 0, 0);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824264, t_15, l_8);
((S_game_rows_At *)d_8)[t_15] = ((S_game_rows_At){ .f0 = t_16 });
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_17), 0)) tn_panic(217, 81570824265, 0, 0);
int32_t t_18 = f_after_game_rows(v0, t_17);
v5 = t_18;
}

}

S_game_rows_Object * t_19 = tn_alloc(sizeof(S_game_rows_Object));
t_19->f0 = v0;
t_19->f1 = v3;
t_19->f2 = v4;
return t_19;
}
static inline S_game_rows_At f_get_game_rows(S_game_rows_Object * v0, tn_str * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
S_game_data_TextSpot v5;
S_game_rows_Doc * t_1 = v0->f0;
tn_arr * t_2 = t_1->f2;
v2 = t_2;
int32_t t_3 = v1->len;
v3 = t_3;
tn_arr * t_4 = v0->f1;
int32_t t_5 = t_4->len;
int32_t t_6 = t_5;
int64_t l_7 = v2->len; void *d_7 = (void *)v2->p;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->d;
tn_arr *r_9 = v0->f1; int64_t l_9 = r_9 ? r_9->len : 0; void *d_9 = r_9 ? r_9->p : 0;
tn_arr *r_10 = v0->f1; int64_t l_10 = r_10 ? r_10->len : 0; void *d_10 = r_10 ? r_10->p : 0;
tn_arr *r_11 = v0->f2; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_6, l_9) && tn_fits(INT64_C(0), 0, t_6, l_10) && tn_fits(INT64_C(0), 0, t_6, l_11), 1, 1.0)) {
for (v4 = 0; v4 < t_6; v4++) { 
int32_t t_12 = ((int32_t *)d_9)[(int64_t)v4];
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824274, t_13, l_7);
S_game_data_TextSpot t_14 = ((S_game_data_TextSpot *)d_7)[t_13];
v5 = t_14;
int32_t t_15 = v5.f2;
int32_t t_16 = v5.f1;
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(t_15, t_16, &t_17), 0)) tn_panic(217, 81570824275, 0, 0);
uint8_t t_18 = (t_17 == v3);
if (t_18) {
uint8_t t_19 = (v3 == 0);
if (!t_19) {
tn_arr * t_20;
int32_t t_21 = v5.f3;
uint8_t t_22 = (t_21 > 0);
switch (t_22) {
case INT64_C(1):
{
S_game_rows_Doc * t_23 = v0->f0;
tn_arr * t_24 = t_23->f1;
t_20 = t_24;
break;
}
default: {
S_game_rows_Doc * t_25 = v0->f0;
tn_arr * t_26 = t_25->f0;
t_20 = t_26;
break;
}
}
int32_t t_27 = v5.f1;
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_20->len, 0)) tn_panic(1, 81570824275, t_28, t_20->len);
int32_t t_29 = ((tn_u8 *)t_20->p)[t_28];
int64_t t_30 = (int64_t)0;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824275, t_30, l_8);
int32_t t_31 = (uint8_t)((char *)d_8)[t_30];
t_19 = (t_29 == t_31);
}
t_18 = t_19;
}
uint8_t t_32 = t_18;
if (t_32) {
S_game_rows_Doc * t_33 = v0->f0;
int32_t t_34 = ((int32_t *)d_10)[(int64_t)v4];
uint8_t t_35 = f_says(t_33, t_34, v1);
t_32 = t_35;
}
if (t_32) {
S_game_rows_At t_36 = ((S_game_rows_At *)d_11)[(int64_t)v4];
return t_36;
}
}
} else {
for (v4 = 0; v4 < t_6; v4++) { 
tn_arr * t_37 = v0->f1;
int64_t t_38 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 81570824274, t_38, t_37->len);
int32_t t_39 = ((int32_t *)t_37->p)[t_38];
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824274, t_40, l_7);
S_game_data_TextSpot t_41 = ((S_game_data_TextSpot *)d_7)[t_40];
v5 = t_41;
int32_t t_42 = v5.f2;
int32_t t_43 = v5.f1;
int32_t t_44; if (__builtin_expect(__builtin_sub_overflow(t_42, t_43, &t_44), 0)) tn_panic(217, 81570824275, 0, 0);
uint8_t t_45 = (t_44 == v3);
if (t_45) {
uint8_t t_46 = (v3 == 0);
if (!t_46) {
tn_arr * t_47;
int32_t t_48 = v5.f3;
uint8_t t_49 = (t_48 > 0);
switch (t_49) {
case INT64_C(1):
{
S_game_rows_Doc * t_50 = v0->f0;
tn_arr * t_51 = t_50->f1;
t_47 = t_51;
break;
}
default: {
S_game_rows_Doc * t_52 = v0->f0;
tn_arr * t_53 = t_52->f0;
t_47 = t_53;
break;
}
}
int32_t t_54 = v5.f1;
int64_t t_55 = (int64_t)t_54;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_47->len, 0)) tn_panic(1, 81570824275, t_55, t_47->len);
int32_t t_56 = ((tn_u8 *)t_47->p)[t_55];
int64_t t_57 = (int64_t)0;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824275, t_57, l_8);
int32_t t_58 = (uint8_t)((char *)d_8)[t_57];
t_46 = (t_56 == t_58);
}
t_45 = t_46;
}
uint8_t t_59 = t_45;
if (t_59) {
S_game_rows_Doc * t_60 = v0->f0;
tn_arr * t_61 = v0->f1;
int64_t t_62 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 81570824275, t_62, t_61->len);
int32_t t_63 = ((int32_t *)t_61->p)[t_62];
uint8_t t_64 = f_says(t_60, t_63, v1);
t_59 = t_64;
}
if (t_59) {
tn_arr * t_65 = v0->f2;
int64_t t_66 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_65->len, 0)) tn_panic(1, 81570824275, t_66, t_65->len);
S_game_rows_At t_67 = ((S_game_rows_At *)t_65->p)[t_66];
return t_67;
}
}

}

return ((S_game_rows_At){ .f0 = (-1) });
}
static inline S_game_rows_At f_value_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
S_game_data_TextSpot v9;
S_game_data_TextSpot v10;
int32_t t_1 = f_kind_of_game_rows(v0, v1);
if ((t_1 != 5)) {
return ((S_game_rows_At){ .f0 = (-1) });
}
tn_arr * t_2 = v0->f2;
v3 = t_2;
int32_t t_3 = v2->len;
v4 = t_3;
int32_t t_4;
uint8_t t_5 = (v4 > 0);
switch (t_5) {
case INT64_C(1):
{
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 81570824285, t_6, v2->len);
int32_t t_7 = (uint8_t)v2->d[t_6];
t_4 = t_7;
break;
}
default: {
t_4 = 0;
break;
}
}
v5 = t_4;
tn_arr * t_8 = v0->f0;
v6 = t_8;
int32_t t_9 = v1.f0;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 81570824287, 0, 0);
v7 = t_10;
int32_t t_11 = v1.f0;
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 81570824288, t_12, v3->len);
int32_t t_13 = ((S_game_data_TextSpot *)v3->p)[t_12].f3;
int32_t t_14 = t_13;
int64_t l_15 = v3->len; void *d_15 = (void *)v3->p;
int64_t l_16 = v6->len; void *d_16 = (void *)v6->p;
{
for (v8 = 0; v8 < t_14; v8++) { 
int64_t t_17 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824289, t_17, l_15);
S_game_data_TextSpot t_18 = ((S_game_data_TextSpot *)d_15)[t_17];
v9 = t_18;
int32_t t_19 = v9.f2;
int32_t t_20 = v9.f1;
int32_t t_21; if (__builtin_expect(__builtin_sub_overflow(t_19, t_20, &t_21), 0)) tn_panic(217, 81570824290, 0, 0);
uint8_t t_22 = (t_21 == v4);
if (t_22) {
uint8_t t_23 = (v4 == 0);
if (!t_23) {
int32_t t_24 = v9.f3;
t_23 = (t_24 > 0);
}
uint8_t t_25 = t_23;
if (!t_25) {
int32_t t_26 = v9.f1;
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_16, 0)) tn_panic(1, 81570824290, t_27, l_16);
int32_t t_28 = ((tn_u8 *)d_16)[t_27];
t_25 = (t_28 == v5);
}
t_22 = t_25;
}
uint8_t t_29 = t_22;
if (t_29) {
uint8_t t_30 = f_says(v0, v7, v2);
t_29 = t_30;
}
if (t_29) {
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_31), 0)) tn_panic(217, 81570824290, 0, 0);
return ((S_game_rows_At){ .f0 = t_31 });
}
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_32), 0)) tn_panic(217, 81570824291, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824291, t_33, l_15);
S_game_data_TextSpot t_34 = ((S_game_data_TextSpot *)d_15)[t_33];
v10 = t_34;
int32_t t_35;
int32_t t_36 = v10.f0;
uint8_t t_37 = (t_36 < 4);
switch (t_37) {
case INT64_C(1):
{
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_38), 0)) tn_panic(217, 81570824292, 0, 0);
t_35 = t_38;
break;
}
default: {
int32_t t_39;
int32_t t_40 = v10.f2;
uint8_t t_41 = (t_40 > v7);
switch (t_41) {
case INT64_C(1):
{
int32_t t_42 = v10.f2;
t_39 = t_42;
break;
}
default: {
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_43), 0)) tn_panic(217, 81570824292, 0, 0);
int32_t t_44 = f_after_game_rows(v0, t_43);
t_39 = t_44;
break;
}
}
t_35 = t_39;
break;
}
}
v7 = t_35;
}

}

return ((S_game_rows_At){ .f0 = (-1) });
}
static S_game_rows_Object * f_below_game_rows(S_game_rows_Object * v0, tn_str * v1) {
S_game_rows_Doc * t_1 = v0->f0;
S_game_rows_At t_2 = f_get_game_rows(v0, v1);
S_game_rows_Object * t_3 = f_object_of(t_1, t_2);
return t_3;
}
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2) {
tn_str * t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 == 3);
switch (t_3) {
case INT64_C(1):
{
int32_t t_4 = v1.f0;
tn_str * t_5 = f_text_of_game_rows(v0, t_4);
t_1 = t_5;
break;
}
default: {
t_1 = v2;
break;
}
}
return t_1;
}
static S_ui_keyboard_Keyboard * f_open_ui_keyboard(S_game_rows_Doc * v0) {
S_game_rows_Object * v1;
S_game_rows_Object * v2;
S_game_rows_Object * v3;
tn_arr * v4;
int32_t v5;
tn_str * v6;
S_game_rows_At v7;
uint8_t v8;
tn_arr * v9;
tn_str * v10;
S_game_rows_At v11;
tn_arr * v12;
S_game_rows_Object * t_1 = f_object_of(v0, ((S_game_rows_At){ .f0 = 0 }));
v1 = t_1;
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 110,97,109,101,115,0 } };
S_game_rows_Object * t_3 = f_below_game_rows(v1, ((tn_str *)&s_2));
v2 = t_3;
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 108,97,121,111,117,116,115,0 } };
S_game_rows_Object * t_5 = f_below_game_rows(v1, ((tn_str *)&s_4));
v3 = t_5;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(0, 8, 35601252386);
#else
tn_arr * t_6 = tn_arr_new(0, 4, 35601252386);
#endif
v4 = t_6;
tn_arr * t_7 = v3->f1;
int32_t t_8 = t_7->len;
int32_t t_9 = t_8;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
{
for (v5 = 0; v5 < t_9; v5++) { tn_release(m_10);
tn_arr * t_11 = v3->f1;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 35601252388, t_12, t_11->len);
int32_t t_13 = ((int32_t *)t_11->p)[t_12];
tn_str * t_14 = f_text_of_game_rows(v0, t_13);
v6 = t_14;
tn_arr * t_15 = v3->f2;
int64_t t_16 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 35601252389, t_16, t_15->len);
S_game_rows_At t_17 = ((S_game_rows_At *)t_15->p)[t_16];
v7 = t_17;
int32_t t_18 = f_kind_of_game_rows(v0, v7);
v8 = (t_18 == 5);
S_game_rows_At t_19 = f_get_game_rows(v2, v6);
tn_str * t_20 = f_word_game_rows(v0, t_19, v6);
S_game_rows_At t_21;
uint8_t t_22 = v8;
switch (t_22) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_23 = { 4, { 107,101,121,115,0 } };
S_game_rows_At t_24 = f_value_of_game_rows(v0, v7, ((tn_str *)&s_23));
t_21 = t_24;
break;
}
default: {
t_21 = v7;
break;
}
}
tn_arr * t_25 = f__lines_ui_keyboard(v0, t_21);
tn_arr * t_26;
uint8_t t_27 = v8;
switch (t_27) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_28 = { 5, { 115,104,105,102,116,0 } };
S_game_rows_At t_29 = f_value_of_game_rows(v0, v7, ((tn_str *)&s_28));
tn_arr * t_30 = f__lines_ui_keyboard(v0, t_29);
t_26 = t_30;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_31 = tn_arr_new(0, 8, 35601252393);
#else
tn_arr * t_31 = tn_arr_new(0, 4, 35601252393);
#endif
t_26 = t_31;
break;
}
}
S_ui_keyboard__Layout * t_32 = tn_alloc(sizeof(S_ui_keyboard__Layout));
t_32->f0 = v6;
t_32->f1 = t_20;
t_32->f2 = t_25;
t_32->f3 = t_26;
#if __SIZEOF_POINTER__ == 8
static const int32_t D_33[] = { 0, 3, 32, 4, 0, 12, 8, 12, 16, 13, 24, 13, 1, 2, 8, 16, 2, 8, 12 };
#else
static const int32_t D_33[] = { 0, 3, 16, 4, 0, 12, 4, 12, 8, 13, 12, 13, 1, 2, 4, 16, 2, 4, 12 };
#endif
S_ui_keyboard__Layout * t_34 = tn_keep_made(t_32, &sv0, D_33);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, &sv0);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, &sv0);
#endif
((S_ui_keyboard__Layout * *)v4->p)[v4->len++] = t_34;
}
tn_release(m_10);
}
tn_side_exit(&sv0);
int32_t t_35 = v4->len;
if ((t_35 == 0)) {
static const struct { int32_t len; char d[20]; } s_36 = { 19, { 49,32,50,32,51,32,52,32,53,32,54,32,55,32,56,32,57,32,48,0 } };
static const struct { int32_t len; char d[20]; } s_37 = { 19, { 113,32,119,32,101,32,114,32,116,32,121,32,117,32,105,32,111,32,112,0 } };
static const struct { int32_t len; char d[18]; } s_38 = { 17, { 97,32,115,32,100,32,102,32,103,32,104,32,106,32,107,32,108,0 } };
static const struct { int32_t len; char d[29]; } s_39 = { 28, { 123,115,104,105,102,116,125,32,122,32,120,32,99,32,118,32,98,32,110,32,109,32,123,98,97,99,107,125,0 } };
static const struct { int32_t len; char d[23]; } s_40 = { 22, { 123,115,112,97,99,101,125,32,123,101,110,116,101,114,125,32,123,104,105,100,101,125,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_41 = tn_arr_new(5, 8, 35601252397);
#else
tn_arr * t_41 = tn_arr_new(5, 4, 35601252397);
#endif
((tn_str * *)t_41->p)[0] = ((tn_str *)&s_36);
((tn_str * *)t_41->p)[1] = ((tn_str *)&s_37);
((tn_str * *)t_41->p)[2] = ((tn_str *)&s_38);
((tn_str * *)t_41->p)[3] = ((tn_str *)&s_39);
((tn_str * *)t_41->p)[4] = ((tn_str *)&s_40);
v9 = t_41;
static const struct { int32_t len; char d[3]; } s_42 = { 2, { 101,110,0 } };
static const struct { int32_t len; char d[3]; } s_43 = { 2, { 101,110,0 } };
tn_arr *x_44 = v9;
int64_t n_44 = x_44->len;
tn_str * *p_44 = x_44->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_44 = tn_arr_new(n_44, 8, 35601252398);
#else
tn_arr *t_44 = tn_arr_new(n_44, 4, 35601252398);
#endif
tn_arr * *o_44 = t_44->p;
struct c_mesh_reduce_615 c_mesh_reduce_615 = { p_44, o_44 };
if (tn_par(w_mesh_reduce_573, &c_mesh_reduce_615, sizeof c_mesh_reduce_615, n_44, 0, 0)) {
} else {
for (int64_t i_44 = 0; i_44 < n_44; i_44++) {
v10 = p_44[i_44];
tn_arr * t_45 = f__words_ui_keyboard(v10);
o_44[i_44] = t_45;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_46 = tn_arr_new(0, 8, 35601252398);
#else
tn_arr * t_46 = tn_arr_new(0, 4, 35601252398);
#endif
S_ui_keyboard__Layout * t_47 = tn_alloc(sizeof(S_ui_keyboard__Layout));
t_47->f0 = ((tn_str *)&s_42);
t_47->f1 = ((tn_str *)&s_43);
t_47->f2 = t_44;
t_47->f3 = t_46;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((S_ui_keyboard__Layout * *)v4->p)[v4->len++] = t_47;
}
static const struct { int32_t len; char d[6]; } s_48 = { 5, { 111,114,100,101,114,0 } };
S_game_rows_At t_49 = f_get_game_rows(v1, ((tn_str *)&s_48));
tn_arr * t_50 = f_list_of_game_rows(v0, t_49);
tn_arr *x_51 = t_50;
int64_t n_51 = x_51->len;
S_game_rows_At *p_51 = x_51->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_51 = tn_arr_new(n_51, 8, 35601252400);
#else
tn_arr *t_51 = tn_arr_new(n_51, 4, 35601252400);
#endif
tn_str * *o_51 = t_51->p;
struct c_mesh_reduce_616 c_mesh_reduce_616 = { p_51, o_51, v0 };
if (tn_par(w_mesh_reduce_574, &c_mesh_reduce_616, sizeof c_mesh_reduce_616, n_51, 183, 0)) {
} else {
for (int64_t i_51 = 0; i_51 < n_51; i_51++) {
v11 = p_51[i_51];
static const struct { int32_t len; char d[1]; } s_52 = { 0, { 0 } };
tn_str * t_53 = f_word_game_rows(v0, v11, ((tn_str *)&s_52));
o_51[i_51] = t_53;
}
}
v12 = t_51;
int32_t t_54 = v12->len;
if ((t_54 == 0)) {
int64_t t_55 = (int64_t)0;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v4->len, 0)) tn_panic(1, 35601252401, t_55, v4->len);
S_ui_keyboard__Layout * t_56 = ((S_ui_keyboard__Layout * *)v4->p)[t_55];
tn_str * t_57 = t_56->f0;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 8);
#else
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
#endif
((tn_str * *)v12->p)[v12->len++] = t_57;
}
static const struct { int32_t len; char d[8]; } s_58 = { 7, { 115,121,109,98,111,108,115,0 } };
S_game_rows_At t_59 = f_get_game_rows(v1, ((tn_str *)&s_58));
static const struct { int32_t len; char d[4]; } s_60 = { 3, { 115,121,109,0 } };
tn_str * t_61 = f_word_game_rows(v0, t_59, ((tn_str *)&s_60));
static const struct { int32_t len; char d[7]; } s_62 = { 6, { 108,97,98,101,108,115,0 } };
S_game_rows_Object * t_63 = f_below_game_rows(v1, ((tn_str *)&s_62));
S_ui_keyboard_Keyboard * t_64 = tn_alloc(sizeof(S_ui_keyboard_Keyboard));
t_64->f0 = v4;
t_64->f1 = v12;
t_64->f2 = t_61;
t_64->f3 = v0;
t_64->f4 = t_63;
return t_64;
}
static tn_arr * f__lines_ui_keyboard(S_game_rows_Doc * v0, S_game_rows_At v1) {
S_game_rows_At v2;
S_game_rows_At v3;
tn_arr * t_1 = f_list_of_game_rows(v0, v1);
tn_arr *x_2 = t_1;
int64_t n_2 = x_2->len;
S_game_rows_At *p_2 = x_2->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_2 = tn_arr_new(n_2, 8, 35601252407);
#else
tn_arr *t_2 = tn_arr_new(n_2, 4, 35601252407);
#endif
tn_arr * *o_2 = t_2->p;
struct c_mesh_reduce_617 c_mesh_reduce_617 = { p_2, o_2, v0 };
if (tn_par(w_mesh_reduce_575, &c_mesh_reduce_617, sizeof c_mesh_reduce_617, n_2, 0, 2)) {
} else {
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v2 = p_2[i_2];
tn_arr * t_3;
int32_t t_4 = f_kind_of_game_rows(v0, v2);
uint8_t t_5 = (t_4 == 4);
switch (t_5) {
case INT64_C(1):
{
tn_arr * t_6 = f_list_of_game_rows(v0, v2);
tn_arr *x_7 = t_6;
int64_t n_7 = x_7->len;
S_game_rows_At *p_7 = x_7->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_7 = tn_arr_new(n_7, 8, 35601252407);
#else
tn_arr *t_7 = tn_arr_new(n_7, 4, 35601252407);
#endif
tn_str * *o_7 = t_7->p;
struct c_mesh_reduce_618 c_mesh_reduce_618 = { p_7, o_7, v0 };
if (tn_par(w_mesh_reduce_576, &c_mesh_reduce_618, sizeof c_mesh_reduce_618, n_7, 183, 0)) {
} else {
for (int64_t i_7 = 0; i_7 < n_7; i_7++) {
v3 = p_7[i_7];
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
tn_str * t_9 = f_word_game_rows(v0, v3, ((tn_str *)&s_8));
o_7[i_7] = t_9;
}
}
t_3 = t_7;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
tn_str * t_11 = f_word_game_rows(v0, v2, ((tn_str *)&s_10));
tn_arr * t_12 = f__words_ui_keyboard(t_11);
t_3 = t_12;
break;
}
}
o_2[i_2] = t_3;
}
}
return t_2;
}
static tn_arr * f__words_ui_keyboard(tn_str * v0) {
tn_str * v1;
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 32,0 } };
tn_arr * t_2 = tn_split(v0, ((tn_str *)&s_1), 35601252410);
tn_arr *x_3 = t_2;
int64_t n_3 = x_3->len;
tn_str * *p_3 = x_3->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_3 = tn_arr_new(n_3, 8, 35601252410);
#else
tn_arr *t_3 = tn_arr_new(n_3, 4, 35601252410);
#endif
tn_str * *o_3 = t_3->p;
struct c_mesh_reduce_619 c_mesh_reduce_619 = { p_3, o_3 };
if (tn_par(w_mesh_reduce_577, &c_mesh_reduce_619, sizeof c_mesh_reduce_619, n_3, 24, 0)) {
#if __SIZEOF_POINTER__ == 8
t_3->len = tn_par_pack(o_3, 8);
#else
t_3->len = tn_par_pack(o_3, 4);
#endif
} else {
int64_t k_3 = 0;
for (int64_t i_3 = 0; i_3 < n_3; i_3++) {
v1 = p_3[i_3];
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
o_3[k_3] = v1; k_3 += ((uint8_t)!tn_streq(v1, ((tn_str *)&s_4)));
}
t_3->len = k_3;
}
return t_3;
}
static inline int32_t f__number_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1) {
int32_t v2;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) { 
tn_arr * t_4 = v0->f0;
tn_arr * t_5 = v0->f0;
int32_t t_6 = t_5->len;
int64_t t_7 = (((int64_t)t_6 - (int64_t)1) - (int64_t)v2);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_4->len, 0)) tn_panic(1, 35601252413, t_7, t_4->len);
S_ui_keyboard__Layout * t_8 = ((S_ui_keyboard__Layout * *)t_4->p)[t_7];
tn_str * t_9 = t_8->f0;
if (((uint8_t)tn_streq(t_9, v1))) {
tn_arr * t_10 = v0->f0;
int32_t t_11 = t_10->len;
return ((t_11 - 1) - v2);
}
}

}

return (-1);
}
static inline int32_t f_first_ui_keyboard(S_ui_keyboard_Keyboard * v0) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 35601252417, t_2, t_1->len);
tn_str * t_3 = ((tn_str * *)t_1->p)[t_2];
int32_t t_4 = f__number_ui_keyboard(v0, t_3);
int32_t t_5 = 0 > t_4 ? 0 : t_4;
return t_5;
}
static inline int32_t f_of_language(S_ui_keyboard_Keyboard * v0, tn_str * v1) {
int32_t v2;
tn_str * v3;
int32_t v4;
tn_str * v5;
char *mark = tn_mark();
v2 = 0;
for (;;) { 
int32_t t_1 = v1->len;
uint8_t t_2 = (v2 < t_1);
if (t_2) {
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 35601252422, t_3, v1->len);
int32_t t_4 = (uint8_t)v1->d[t_3];
t_2 = (t_4 != 45);
}
uint8_t t_5 = t_2;
if (t_5) {
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 35601252422, t_6, v1->len);
int32_t t_7 = (uint8_t)v1->d[t_6];
t_5 = (t_7 != 95);
}
if (!t_5) break;
v2 = (v2 + 1);
}


tn_str * t_8 = tn_slice(v1, 0, (int64_t)v2, 35601252423);
v3 = t_8;
tn_arr * t_9 = v0->f0;
int32_t t_10 = t_9->len;
int32_t t_11 = t_10;
tn_arr *r_12 = v0->f0; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_11, l_12), 1, 1.0)) {
for (v4 = 0; v4 < t_11; v4++) { 
S_ui_keyboard__Layout * t_13 = ((S_ui_keyboard__Layout * *)d_12)[(int64_t)v4];
tn_str * t_14 = t_13->f0;
v5 = t_14;
uint8_t t_15 = ((uint8_t)tn_streq(v5, v1));
if (!t_15) {
t_15 = ((uint8_t)tn_streq(v5, v3));
}
uint8_t t_16 = t_15;
if (t_16) {
tn_arr * t_17 = v0->f1;
uint8_t t_18 = tn_index_str(t_17, (int64_t)v5) >= 0;
t_16 = t_18;
}
if (t_16) {
int32_t t_19 = v4;
tn_release(mark); return t_19;
}
}
} else {
for (v4 = 0; v4 < t_11; v4++) { 
tn_arr * t_20 = v0->f0;
int64_t t_21 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 35601252425, t_21, t_20->len);
S_ui_keyboard__Layout * t_22 = ((S_ui_keyboard__Layout * *)t_20->p)[t_21];
tn_str * t_23 = t_22->f0;
v5 = t_23;
uint8_t t_24 = ((uint8_t)tn_streq(v5, v1));
if (!t_24) {
t_24 = ((uint8_t)tn_streq(v5, v3));
}
uint8_t t_25 = t_24;
if (t_25) {
tn_arr * t_26 = v0->f1;
uint8_t t_27 = tn_index_str(t_26, (int64_t)v5) >= 0;
t_25 = t_27;
}
if (t_25) {
int32_t t_28 = v4;
tn_release(mark); return t_28;
}
}

}

int32_t t_29 = (-1);
tn_release(mark); return t_29;
}
static inline tn_str * f__after_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1) {
int32_t v2;
tn_arr * t_1 = v0->f1;
int32_t t_2 = (int32_t)tn_index_str(t_1, (int64_t)v1);
v2 = t_2;
tn_str * t_3;
uint8_t t_4 = (v2 < 0);
if (!t_4) {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_5), 0)) tn_panic(217, 35601252433, 0, 0);
tn_arr * t_6 = v0->f1;
int32_t t_7 = t_6->len;
t_4 = (t_5 >= t_7);
}
uint8_t t_8 = t_4;
switch (t_8) {
case INT64_C(1):
{
tn_arr * t_9 = v0->f1;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 35601252433, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
t_3 = t_11;
break;
}
default: {
tn_arr * t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_13), 0)) tn_panic(217, 35601252433, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 35601252433, t_14, t_12->len);
tn_str * t_15 = ((tn_str * *)t_12->p)[t_14];
t_3 = t_15;
break;
}
}
return t_3;
}
static tn_str * f__label_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1) {
S_game_rows_At v2;
S_game_rows_Object * t_1 = v0->f4;
S_game_rows_At t_2 = f_get_game_rows(t_1, v1);
v2 = t_2;
tn_str * t_3;
int32_t t_4 = v2.f0;
uint8_t t_5 = (t_4 < 0);
switch (t_5) {
case INT64_C(1):
{
t_3 = v1;
break;
}
default: {
S_game_rows_Doc * t_6 = v0->f3;
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
tn_str * t_8 = f_word_game_rows(t_6, v2, ((tn_str *)&s_7));
t_3 = t_8;
break;
}
}
return t_3;
}
static inline S_ui_keyboard_KeyboardState f_press_ui_keyboard(S_ui_keyboard_Keyboard * v0, S_ui_keyboard_KeyboardState v1, tn_str * v2, double v3) {
S_ui_keyboard_KeyboardState v4;
tn_str * v5;
int32_t v6;
int32_t v7;
v4 = v1;
tn_arr * t_1 = v0->f0;
int32_t t_2 = v4.f1;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 35601252444, t_3, t_1->len);
S_ui_keyboard__Layout * t_4 = ((S_ui_keyboard__Layout * *)t_1->p)[t_3];
tn_str * t_5 = t_4->f0;
v5 = t_5;
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 123,115,104,105,102,116,125,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_6)))) {
int32_t t_7 = v4.f4;
if ((t_7 != 0)) {
v4.f4 = 0;
v4.f3 = 0;
} else {
int32_t t_8 = v4.f3;
uint8_t t_9 = (t_8 != 0);
if (t_9) {
double t_10 = v4.f0;
t_9 = ((v3 - t_10) < (0.4));
}
if (t_9) {
v4.f4 = 1;
} else {
int32_t t_11 = v4.f3;
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(1, t_11, &t_12), 0)) tn_panic(217, 35601252449, 0, 0);
v4.f3 = t_12;
}
}
v4.f0 = v3;
} else {
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 123,108,97,110,103,125,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_13)))) {
tn_str * t_14 = f__after_ui_keyboard(v0, v5);
int32_t t_15 = f__number_ui_keyboard(v0, t_14);
v6 = t_15;
if ((v6 >= 0)) {
v4.f1 = v6;
}
} else {
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 123,115,121,109,125,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_16)))) {
tn_str * t_17 = v0->f2;
int32_t t_18 = f__number_ui_keyboard(v0, t_17);
v7 = t_18;
tn_str * t_19 = v0->f2;
if (((uint8_t)tn_streq(v5, t_19))) {
int32_t t_20 = v4.f2;
v4.f1 = t_20;
} else {
if ((v7 >= 0)) {
int32_t t_21 = v4.f1;
v4.f2 = t_21;
v4.f1 = v7;
}
}
} else {
static const struct { int32_t len; char d[1]; } s_22 = { 0, { 0 } };
uint8_t t_23 = ((uint8_t)!tn_streq(v2, ((tn_str *)&s_22)));
if (t_23) {
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 35601252460, t_24, v2->len);
int32_t t_25 = (uint8_t)v2->d[t_24];
t_23 = (t_25 != 123);
}
uint8_t t_26 = t_23;
if (t_26) {
int32_t t_27 = v4.f4;
t_26 = (t_27 == 0);
}
if (t_26) {
v4.f3 = 0;
}
}
}
}
return v4;
}
static tn_arr * f_keys_ui_keyboard(S_ui_keyboard_Keyboard * v0, S_ui_keyboard_KeyboardState v1) {
S_ui_keyboard__Layout * v2;
uint8_t v3;
uint8_t v4;
tn_arr * v5;
int32_t v6;
tn_arr * v7;
int32_t v8;
tn_str * v9;
int32_t v10;
tn_str * v11;
tn_str * v12;
tn_str * v13;
tn_str * v14;
uint8_t v15;
int32_t v16;
int own13 = 0;
tn_arr * t_1 = v0->f0;
int32_t t_2 = v1.f1;
int32_t t_3 = 0 > t_2 ? 0 : t_2;
tn_arr * t_4 = v0->f0;
int32_t t_5 = t_4->len;
int32_t t_6 = (t_5 - 1);
int32_t t_7 = t_6 < t_3 ? t_6 : t_3;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_1->len, 0)) tn_panic(1, 35601252465, t_8, t_1->len);
S_ui_keyboard__Layout * t_9 = ((S_ui_keyboard__Layout * *)t_1->p)[t_8];
v2 = t_9;
int32_t t_10 = v1.f3;
uint8_t t_11 = (t_10 != 0);
if (!t_11) {
int32_t t_12 = v1.f4;
t_11 = (t_12 != 0);
}
v3 = t_11;
tn_arr * t_13 = v2->f3;
int32_t t_14 = t_13->len;
v4 = (t_14 > 0);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(0, 8, 35601252468);
#else
tn_arr * t_15 = tn_arr_new(0, 4, 35601252468);
#endif
v5 = t_15;
v6 = 0;
tn_arr * t_16;
uint8_t t_17 = v3;
if (t_17) {
t_17 = v4;
}
uint8_t t_18 = t_17;
switch (t_18) {
case INT64_C(1):
{
tn_arr * t_19 = v2->f3;
t_16 = t_19;
break;
}
default: {
tn_arr * t_20 = v2->f2;
t_16 = t_20;
break;
}
}
v7 = t_16;
int32_t t_21 = v7->len;
int32_t t_22 = t_21;
tn_side sv0; tn_side_enter(&sv0);
char *m_23 = tn_mark();
{
for (v8 = 0; v8 < t_22; v8++) { tn_release(m_23);
if ((v8 > 0)) {
static const struct { int32_t len; char d[1]; } s_24 = { 0, { 0 } };
tn_str * t_25 = tn_keep_str(((tn_str *)&s_24), &sv0);
static const struct { int32_t len; char d[3]; } s_26 = { 2, { 98,114,0 } };
tn_str * t_27 = tn_keep_str(((tn_str *)&s_26), &sv0);
static const struct { int32_t len; char d[1]; } s_28 = { 0, { 0 } };
tn_str * t_29 = tn_keep_str(((tn_str *)&s_28), &sv0);
S_ui_keyboard_KeyboardKey * t_30 = tn_alloc_in(&sv0, sizeof(S_ui_keyboard_KeyboardKey));
t_30->f0 = (-1);
t_30->f1 = t_25;
t_30->f2 = t_27;
t_30->f3 = t_29;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 8, &sv0);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 4, &sv0);
#endif
((S_ui_keyboard_KeyboardKey * *)v5->p)[v5->len++] = t_30;
}
int64_t t_31 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v7->len, 0)) tn_panic(1, 35601252473, t_31, v7->len);
tn_arr * t_32 = ((tn_arr * *)v7->p)[t_31];
tn_arr * t_33 = t_32;
tn_side sv1; tn_side_enter(&sv1);
char *m_34 = tn_mark();
for (int64_t it_33 = 0; it_33 < t_33->len; it_33++) { tn_release(m_34);
v9 = ((tn_str * *)t_33->p)[it_33];
int32_t t_35 = v9->len;
v10 = t_35;
uint8_t t_36 = (v10 < 3);
if (!t_36) {
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v9->len, 0)) tn_panic(1, 35601252475, t_37, v9->len);
int32_t t_38 = (uint8_t)v9->d[t_37];
t_36 = (t_38 != 123);
}
uint8_t t_39 = t_36;
if (!t_39) {
int64_t t_40 = ((int64_t)v10 - (int64_t)1);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v9->len, 0)) tn_panic(1, 35601252475, t_40, v9->len);
int32_t t_41 = (uint8_t)v9->d[t_40];
t_39 = (t_41 != 125);
}
if (t_39) {
tn_str * t_42;
uint8_t t_43 = v3;
if (t_43) {
t_43 = (!v4);
}
uint8_t t_44 = t_43;
switch (t_44) {
case INT64_C(1):
{
tn_str * t_45 = f_upper_of(v9);
t_42 = t_45;
break;
}
default: {
t_42 = v9;
break;
}
}
v11 = t_42;
tn_str * t_46 = tn_keep_str(v11, &sv0);
static const struct { int32_t len; char d[4]; } s_47 = { 3, { 107,101,121,0 } };
tn_str * t_48 = tn_keep_str(((tn_str *)&s_47), &sv0);
tn_str * t_49 = tn_keep_str(v11, &sv0);
S_ui_keyboard_KeyboardKey * t_50 = tn_alloc_in(&sv0, sizeof(S_ui_keyboard_KeyboardKey));
t_50->f0 = v6;
t_50->f1 = t_46;
t_50->f2 = t_48;
t_50->f3 = t_49;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 8, &sv0);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 4, &sv0);
#endif
((S_ui_keyboard_KeyboardKey * *)v5->p)[v5->len++] = t_50;
} else {
tn_str * t_51 = tn_slice(v9, 1, (int64_t)(v10 - 1), 35601252479);
v12 = t_51;
tn_str * t_52;
static const struct { int32_t len; char d[6]; } s_53 = { 5, { 115,112,97,99,101,0 } };
uint8_t t_54 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_53)));
switch (t_54) {
case INT64_C(1):
{
static const struct { int32_t len; char d[10]; } s_55 = { 9, { 107,101,121,32,115,112,97,99,101,0 } };
t_52 = ((tn_str *)&s_55);
break;
}
default: {
tn_str * t_56;
static const struct { int32_t len; char d[6]; } s_57 = { 5, { 115,104,105,102,116,0 } };
uint8_t t_58 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_57)));
if (!t_58) {
static const struct { int32_t len; char d[5]; } s_59 = { 4, { 98,97,99,107,0 } };
t_58 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_59)));
}
uint8_t t_60 = t_58;
if (!t_60) {
static const struct { int32_t len; char d[6]; } s_61 = { 5, { 101,110,116,101,114,0 } };
t_60 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_61)));
}
uint8_t t_62 = t_60;
switch (t_62) {
case INT64_C(1):
{
static const struct { int32_t len; char d[12]; } s_63 = { 11, { 107,101,121,32,102,110,32,119,105,100,101,0 } };
t_56 = ((tn_str *)&s_63);
break;
}
default: {
static const struct { int32_t len; char d[7]; } s_64 = { 6, { 107,101,121,32,102,110,0 } };
t_56 = ((tn_str *)&s_64);
break;
}
}
t_52 = t_56;
break;
}
}
v13 = t_52;
own13 = 0;
static const struct { int32_t len; char d[6]; } s_65 = { 5, { 115,104,105,102,116,0 } };
uint8_t t_66 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_65)));
if (t_66) {
t_66 = v3;
}
if (t_66) {
static const struct { int32_t len; char d[4]; } s_67 = { 3, { 32,111,110,0 } };
v13 = tn_append(v13, own13, ((tn_str *)&s_67)); own13 = 1;
}
tn_str * t_68 = f__label_ui_keyboard(v0, v12);
v14 = t_68;
v15 = 1;
static const struct { int32_t len; char d[5]; } s_69 = { 4, { 108,97,110,103,0 } };
if (((uint8_t)tn_streq(v12, ((tn_str *)&s_69)))) {
tn_str * t_70 = v2->f0;
tn_str * t_71 = f__after_ui_keyboard(v0, t_70);
int32_t t_72 = f__number_ui_keyboard(v0, t_71);
v16 = t_72;
static const struct { int32_t len; char d[7]; } s_73 = { 6, { 123,110,101,120,116,125,0 } };
uint8_t t_74 = ((uint8_t)tn_streq(v14, ((tn_str *)&s_73)));
if (t_74) {
t_74 = (v16 >= 0);
}
if (t_74) {
tn_arr * t_75 = v0->f0;
int64_t t_76 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)t_75->len, 0)) tn_panic(1, 35601252486, t_76, t_75->len);
S_ui_keyboard__Layout * t_77 = ((S_ui_keyboard__Layout * *)t_75->p)[t_76];
tn_str * t_78 = t_77->f1;
v14 = t_78;
}
tn_arr * t_79 = v0->f1;
int32_t t_80 = t_79->len;
v15 = (t_80 > 1);
} else {
static const struct { int32_t len; char d[4]; } s_81 = { 3, { 115,121,109,0 } };
if (((uint8_t)tn_streq(v12, ((tn_str *)&s_81)))) {
tn_str * t_82 = v2->f0;
tn_str * t_83 = v0->f2;
if (((uint8_t)tn_streq(t_82, t_83))) {
static const struct { int32_t len; char d[4]; } s_84 = { 3, { 97,98,99,0 } };
tn_str * t_85 = f__label_ui_keyboard(v0, ((tn_str *)&s_84));
v14 = t_85;
}
tn_str * t_86 = v0->f2;
int32_t t_87 = f__number_ui_keyboard(v0, t_86);
v15 = (t_87 >= 0);
}
}
if (v15) {
tn_str * t_88 = tn_keep_str(v14, &sv0);
own13 = 0;
tn_str * t_89 = tn_keep_str(v13, &sv0);
tn_str * t_90 = tn_keep_str(v9, &sv0);
S_ui_keyboard_KeyboardKey * t_91 = tn_alloc_in(&sv0, sizeof(S_ui_keyboard_KeyboardKey));
t_91->f0 = v6;
t_91->f1 = t_88;
t_91->f2 = t_89;
t_91->f3 = t_90;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 8, &sv0);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 4, &sv0);
#endif
((S_ui_keyboard_KeyboardKey * *)v5->p)[v5->len++] = t_91;
}
}
int32_t t_92; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_92), 0)) tn_panic(217, 35601252494, 0, 0);
v6 = t_92;
}
tn_release(m_34);
tn_side_exit(&sv1);
}
tn_release(m_23);
}
tn_side_exit(&sv0);
return v5;
}
static tn_str * f_upper_of(tn_str * v0) {
tn_str * v1;
int32_t v2;
int32_t v3;
int32_t v4;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v1 = ((tn_str *)&s_1);
own1 = 0;
v2 = 0;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->d;
for (;;) { 
int32_t t_3 = v0->len;
if (!(v2 < t_3)) break;
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_2, 0)) tn_panic(1, 35601252505, t_4, l_2);
int32_t t_5 = (uint8_t)((char *)d_2)[t_4];
v3 = t_5;
int32_t t_6;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_7), 0)) tn_panic(217, 35601252506, 0, 0);
int32_t t_8 = v0->len;
uint8_t t_9 = (t_7 < t_8);
switch (t_9) {
case INT64_C(1):
{
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_10), 0)) tn_panic(217, 35601252506, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_2, 0)) tn_panic(1, 35601252506, t_11, l_2);
int32_t t_12 = (uint8_t)((char *)d_2)[t_11];
t_6 = t_12;
break;
}
default: {
t_6 = 0;
break;
}
}
v4 = t_6;
uint8_t t_13 = (v3 == 195);
if (t_13) {
t_13 = (v4 >= 160);
}
uint8_t t_14 = t_13;
if (t_14) {
t_14 = (v4 <= 190);
}
uint8_t t_15 = t_14;
if (t_15) {
t_15 = (v4 != 183);
}
if (t_15) {
tn_str * t_16 = tn_chr(v3, 35601252507);
tn_str * t_17 = tn_chr((v4 - 32), 35601252507);
v1 = tn_append(v1, own1, t_16); own1 = 1;
v1 = tn_append(v1, own1, t_17); own1 = 1;
} else {
uint8_t t_18 = (v3 == 208);
if (t_18) {
t_18 = (v4 >= 176);
}
if (t_18) {
tn_str * t_19 = tn_chr(v3, 35601252508);
tn_str * t_20 = tn_chr((v4 - 32), 35601252508);
v1 = tn_append(v1, own1, t_19); own1 = 1;
v1 = tn_append(v1, own1, t_20); own1 = 1;
} else {
uint8_t t_21 = (v3 == 209);
if (t_21) {
t_21 = (v4 >= 128);
}
uint8_t t_22 = t_21;
if (t_22) {
t_22 = (v4 < 160);
}
if (t_22) {
tn_str * t_23 = tn_chr(208, 35601252509);
int32_t t_24;
uint8_t t_25 = (v4 < 144);
switch (t_25) {
case INT64_C(1):
{
t_24 = (v4 + 32);
break;
}
default: {
t_24 = (v4 - 16);
break;
}
}
tn_str * t_26 = tn_chr(t_24, 35601252509);
v1 = tn_append(v1, own1, t_23); own1 = 1;
v1 = tn_append(v1, own1, t_26); own1 = 1;
} else {
int32_t t_27;
uint8_t t_28 = (v3 >= 97);
if (t_28) {
t_28 = (v3 <= 122);
}
uint8_t t_29 = t_28;
switch (t_29) {
case INT64_C(1):
{
t_27 = (v3 - 32);
break;
}
default: {
t_27 = v3;
break;
}
}
tn_str * t_30 = tn_chr(t_27, 35601252510);
v1 = tn_append(v1, own1, t_30); own1 = 1;
v2 = (v2 + 1);
continue;
}
}
}
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_31), 0)) tn_panic(217, 35601252514, 0, 0);
v2 = t_31;
}


own1 = 0;
return v1;
}
typedef struct TextSpot { int32_t kind; int32_t from; int32_t to; int32_t count; } TextSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TextSpot) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TextSpot) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, kind) == 0);
FL_STATIC_ASSERT(offsetof(TextSpot, from) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, to) == 8);
FL_STATIC_ASSERT(offsetof(TextSpot, count) == 12);
typedef struct KeyboardState { double since; int32_t layout; int32_t before; int32_t shift; int32_t caps; } KeyboardState; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(KeyboardState) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(KeyboardState) == 8);
FL_STATIC_ASSERT(offsetof(KeyboardState, since) == 0);
FL_STATIC_ASSERT(offsetof(KeyboardState, layout) == 8);
FL_STATIC_ASSERT(offsetof(KeyboardState, before) == 12);
FL_STATIC_ASSERT(offsetof(KeyboardState, shift) == 16);
FL_STATIC_ASSERT(offsetof(KeyboardState, caps) == 20);
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TextSpot
#define FL_TYPE_fl_arr_TextSpot
typedef struct { TextSpot *ptr; int64_t len; } fl_arr_TextSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TextSpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_str_str_str__void
#define FL_TYPE_fl_fn_int_str_str_str__void
typedef struct { void (*fn)(void *ctx, int32_t, fl_str, fl_str, fl_str); void *ctx; } fl_fn_int_str_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str_str_str__void) == FL_ALIGNOF(void *));
#endif
int32_t nemi_fdg_keyboard_first(fl_arr_u8 texts, fl_arr_TextSpot spots);
int32_t nemi_fdg_keyboard_language(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_str tag);
KeyboardState nemi_fdg_keyboard_press(fl_arr_u8 texts, fl_arr_TextSpot spots, KeyboardState was, fl_str gives, double now);
void nemi_fdg_keyboard_keys(fl_arr_u8 texts, fl_arr_TextSpot spots, KeyboardState state, fl_fn_int_str_str_str__void tell);
static inline KeyboardState fl_out_KeyboardState(S_ui_keyboard_KeyboardState v) { KeyboardState r; memcpy(&r, &v, sizeof r); return r; }
static inline S_ui_keyboard_KeyboardState fl_in_KeyboardState(KeyboardState v) { S_ui_keyboard_KeyboardState r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(KeyboardState) == sizeof(S_ui_keyboard_KeyboardState));
static void fl_tramp_3e86350d(void *self, int32_t b0, tn_str * b1, tn_str * b2, tn_str * b3) {
	((void (*)(void *, int32_t, fl_str, fl_str, fl_str))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (fl_str){ tn_lib_cstr(b1), (b1)->len }, (fl_str){ tn_lib_cstr(b2), (b2)->len }, (fl_str){ tn_lib_cstr(b3), (b3)->len });
}
__attribute__((visibility("default"))) int32_t nemi_fdg_keyboard_first(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		int32_t x = f_first_view_keyboard(q0, q1);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_keyboard_language(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_str fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		int32_t x = f_language(q0, q1, q2);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) KeyboardState nemi_fdg_keyboard_press(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, KeyboardState fl_a2, fl_str fl_a3, double fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_ui_keyboard_KeyboardState q2 = fl_in_KeyboardState(fl_a2);
		tn_str * q3 = tn_lib_str((fl_a3).ptr, (fl_a3).len);
		double q4 = (double)(fl_a4);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		S_ui_keyboard_KeyboardState x = f_press_view_keyboard(q0, q1, q2, q3, q4);
		tn_lib_ok();
		KeyboardState r = fl_out_KeyboardState(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	KeyboardState r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_keyboard_keys(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, KeyboardState fl_a2, fl_fn_int_str_str_str__void fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_ui_keyboard_KeyboardState q2 = fl_in_KeyboardState(fl_a2);
		void * q3 = tn_lib_closure((void *)fl_tramp_3e86350d, (void *)(fl_a3).fn, (fl_a3).ctx);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		f_keys_view_keyboard(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
