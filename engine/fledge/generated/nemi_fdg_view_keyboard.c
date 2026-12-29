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
static inline uint8_t f_says_game_rows(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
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
struct c_mesh_reduce_863 { tn_str * * p_284; tn_arr * *o_284; };
static void w_mesh_reduce_777(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_863 *c = c_;
tn_str * * p_284 = c->p_284; tn_arr * *o_284 = c->o_284;
tn_str * v10;
for (int64_t i_284 = lo; i_284 < hi; i_284++) {
v10 = p_284[i_284];
tn_arr * t_285 = f__words_ui_keyboard(v10);
o_284[i_284] = t_285;
}
}
struct c_mesh_reduce_864 { S_game_rows_At * p_286; tn_str * *o_286; S_game_rows_Doc * v0; };
static void w_mesh_reduce_778(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_864 *c = c_;
S_game_rows_At * p_286 = c->p_286; tn_str * *o_286 = c->o_286;
S_game_rows_Doc * v0 = c->v0;
S_game_rows_At v11;
for (int64_t i_286 = lo; i_286 < hi; i_286++) {
v11 = p_286[i_286];
static const struct { int32_t len; char d[1]; } s_287 = { 0, { 0 } };
tn_str * t_288 = f_word_game_rows(v0, v11, ((tn_str *)&s_287));
o_286[i_286] = t_288;
}
}
struct c_mesh_reduce_865 { S_game_rows_At * p_289; tn_arr * *o_289; S_game_rows_Doc * v0; };
static void w_mesh_reduce_779(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_865 *c = c_;
S_game_rows_At * p_289 = c->p_289; tn_arr * *o_289 = c->o_289;
S_game_rows_Doc * v0 = c->v0;
S_game_rows_At v2;
S_game_rows_At v3;
for (int64_t i_289 = lo; i_289 < hi; i_289++) {
v2 = p_289[i_289];
tn_arr * t_290;
int32_t t_291 = f_kind_of_game_rows(v0, v2);
uint8_t t_292 = (t_291 == 4);
switch (t_292) {
case INT64_C(1):
{
tn_arr * t_293 = f_list_of_game_rows(v0, v2);
tn_arr *x_294 = t_293;
int64_t n_294 = x_294->len;
S_game_rows_At *p_294 = x_294->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_294 = tn_arr_new(n_294, 8, 14814281783);
#else
tn_arr *t_294 = tn_arr_new(n_294, 4, 14814281783);
#endif
tn_str * *o_294 = t_294->p;
for (int64_t i_294 = 0; i_294 < n_294; i_294++) {
v3 = p_294[i_294];
static const struct { int32_t len; char d[1]; } s_295 = { 0, { 0 } };
tn_str * t_296 = f_word_game_rows(v0, v3, ((tn_str *)&s_295));
o_294[i_294] = t_296;
}
t_290 = t_294;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_297 = { 0, { 0 } };
tn_str * t_298 = f_word_game_rows(v0, v2, ((tn_str *)&s_297));
tn_arr * t_299 = f__words_ui_keyboard(t_298);
t_290 = t_299;
break;
}
}
o_289[i_289] = t_290;
}
}
struct c_mesh_reduce_866 { S_game_rows_At * p_300; tn_str * *o_300; S_game_rows_Doc * v0; };
static void w_mesh_reduce_780(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_866 *c = c_;
S_game_rows_At * p_300 = c->p_300; tn_str * *o_300 = c->o_300;
S_game_rows_Doc * v0 = c->v0;
S_game_rows_At v3;
for (int64_t i_300 = lo; i_300 < hi; i_300++) {
v3 = p_300[i_300];
static const struct { int32_t len; char d[1]; } s_301 = { 0, { 0 } };
tn_str * t_302 = f_word_game_rows(v0, v3, ((tn_str *)&s_301));
o_300[i_300] = t_302;
}
}
struct c_mesh_reduce_867 { tn_str * * p_303; tn_str * *o_303; };
static void w_mesh_reduce_781(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_867 *c = c_;
tn_str * * p_303 = c->p_303; tn_str * *o_303 = c->o_303;
tn_str * v1;
int64_t k_303 = base + *acc;
for (int64_t i_303 = lo; i_303 < hi; i_303++) {
v1 = p_303[i_303];
static const struct { int32_t len; char d[1]; } s_304 = { 0, { 0 } };
o_303[k_303] = v1; k_303 += ((uint8_t)!tn_streq(v1, ((tn_str *)&s_304)));
}
*acc = k_303 - base;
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
static inline uint8_t f_says_game_rows(S_game_rows_Doc * v0, int32_t v1, tn_str * v2) {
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
uint8_t t_35 = f_says_game_rows(t_33, t_34, v1);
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
uint8_t t_64 = f_says_game_rows(t_60, t_63, v1);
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
uint8_t t_30 = f_says_game_rows(v0, v7, v2);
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
tn_arr * t_6 = tn_arr_new(0, 8, 14814281762);
#else
tn_arr * t_6 = tn_arr_new(0, 4, 14814281762);
#endif
v4 = t_6;
tn_arr * t_7 = v3->f1;
int32_t t_8 = t_7->len;
int32_t t_9 = t_8;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
{
for (v5 = 0; v5 < t_9; v5++) { tn_release(m_10); tn_del_round(dr_11);
tn_arr * t_12 = v3->f1;
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 14814281764, t_13, t_12->len);
int32_t t_14 = ((int32_t *)t_12->p)[t_13];
tn_str * t_15 = f_text_of_game_rows(v0, t_14);
v6 = t_15;
tn_arr * t_16 = v3->f2;
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 14814281765, t_17, t_16->len);
S_game_rows_At t_18 = ((S_game_rows_At *)t_16->p)[t_17];
v7 = t_18;
int32_t t_19 = f_kind_of_game_rows(v0, v7);
v8 = (t_19 == 5);
S_game_rows_At t_20 = f_get_game_rows(v2, v6);
tn_str * t_21 = f_word_game_rows(v0, t_20, v6);
S_game_rows_At t_22;
uint8_t t_23 = v8;
switch (t_23) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_24 = { 4, { 107,101,121,115,0 } };
S_game_rows_At t_25 = f_value_of_game_rows(v0, v7, ((tn_str *)&s_24));
t_22 = t_25;
break;
}
default: {
t_22 = v7;
break;
}
}
tn_arr * t_26 = f__lines_ui_keyboard(v0, t_22);
tn_arr * t_27;
uint8_t t_28 = v8;
switch (t_28) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_29 = { 5, { 115,104,105,102,116,0 } };
S_game_rows_At t_30 = f_value_of_game_rows(v0, v7, ((tn_str *)&s_29));
tn_arr * t_31 = f__lines_ui_keyboard(v0, t_30);
t_27 = t_31;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_32 = tn_arr_new(0, 8, 14814281769);
#else
tn_arr * t_32 = tn_arr_new(0, 4, 14814281769);
#endif
t_27 = t_32;
break;
}
}
S_ui_keyboard__Layout * t_33 = tn_alloc(sizeof(S_ui_keyboard__Layout));
t_33->f0 = v6;
t_33->f1 = t_21;
t_33->f2 = t_26;
t_33->f3 = t_27;
#if __SIZEOF_POINTER__ == 8
static const int32_t D_34[] = { 0, 3, 32, 4, 0, 12, 8, 12, 16, 13, 24, 13, 1, 2, 8, 16, 2, 8, 12 };
#else
static const int32_t D_34[] = { 0, 3, 16, 4, 0, 12, 4, 12, 8, 13, 12, 13, 1, 2, 4, 16, 2, 4, 12 };
#endif
S_ui_keyboard__Layout * t_35 = tn_keep_made(t_33, &sv0, D_34);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, &sv0);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, &sv0);
#endif
((S_ui_keyboard__Layout * *)v4->p)[v4->len++] = t_35;
}
tn_release(m_10); tn_del_round(dr_11);
}
tn_side_exit(&sv0); tn_del_out(dr_11);
int32_t t_36 = v4->len;
if ((t_36 == 0)) {
static const struct { int32_t len; char d[20]; } s_37 = { 19, { 49,32,50,32,51,32,52,32,53,32,54,32,55,32,56,32,57,32,48,0 } };
static const struct { int32_t len; char d[20]; } s_38 = { 19, { 113,32,119,32,101,32,114,32,116,32,121,32,117,32,105,32,111,32,112,0 } };
static const struct { int32_t len; char d[18]; } s_39 = { 17, { 97,32,115,32,100,32,102,32,103,32,104,32,106,32,107,32,108,0 } };
static const struct { int32_t len; char d[29]; } s_40 = { 28, { 123,115,104,105,102,116,125,32,122,32,120,32,99,32,118,32,98,32,110,32,109,32,123,98,97,99,107,125,0 } };
static const struct { int32_t len; char d[23]; } s_41 = { 22, { 123,115,112,97,99,101,125,32,123,101,110,116,101,114,125,32,123,104,105,100,101,125,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_42 = tn_arr_new(5, 8, 14814281773);
#else
tn_arr * t_42 = tn_arr_new(5, 4, 14814281773);
#endif
((tn_str * *)t_42->p)[0] = ((tn_str *)&s_37);
((tn_str * *)t_42->p)[1] = ((tn_str *)&s_38);
((tn_str * *)t_42->p)[2] = ((tn_str *)&s_39);
((tn_str * *)t_42->p)[3] = ((tn_str *)&s_40);
((tn_str * *)t_42->p)[4] = ((tn_str *)&s_41);
v9 = t_42;
static const struct { int32_t len; char d[3]; } s_43 = { 2, { 101,110,0 } };
static const struct { int32_t len; char d[3]; } s_44 = { 2, { 101,110,0 } };
tn_arr *x_45 = v9;
int64_t n_45 = x_45->len;
tn_str * *p_45 = x_45->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_45 = tn_arr_new(n_45, 8, 14814281774);
#else
tn_arr *t_45 = tn_arr_new(n_45, 4, 14814281774);
#endif
tn_arr * *o_45 = t_45->p;
struct c_mesh_reduce_863 c_mesh_reduce_863 = { p_45, o_45 };
if (tn_par(w_mesh_reduce_777, &c_mesh_reduce_863, sizeof c_mesh_reduce_863, n_45, 0, 0)) {
} else {
for (int64_t i_45 = 0; i_45 < n_45; i_45++) {
v10 = p_45[i_45];
tn_arr * t_46 = f__words_ui_keyboard(v10);
o_45[i_45] = t_46;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_47 = tn_arr_new(0, 8, 14814281774);
#else
tn_arr * t_47 = tn_arr_new(0, 4, 14814281774);
#endif
S_ui_keyboard__Layout * t_48 = tn_alloc(sizeof(S_ui_keyboard__Layout));
t_48->f0 = ((tn_str *)&s_43);
t_48->f1 = ((tn_str *)&s_44);
t_48->f2 = t_45;
t_48->f3 = t_47;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((S_ui_keyboard__Layout * *)v4->p)[v4->len++] = t_48;
}
static const struct { int32_t len; char d[6]; } s_49 = { 5, { 111,114,100,101,114,0 } };
S_game_rows_At t_50 = f_get_game_rows(v1, ((tn_str *)&s_49));
tn_arr * t_51 = f_list_of_game_rows(v0, t_50);
tn_arr *x_52 = t_51;
int64_t n_52 = x_52->len;
S_game_rows_At *p_52 = x_52->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_52 = tn_arr_new(n_52, 8, 14814281776);
#else
tn_arr *t_52 = tn_arr_new(n_52, 4, 14814281776);
#endif
tn_str * *o_52 = t_52->p;
struct c_mesh_reduce_864 c_mesh_reduce_864 = { p_52, o_52, v0 };
if (tn_par(w_mesh_reduce_778, &c_mesh_reduce_864, sizeof c_mesh_reduce_864, n_52, 183, 0)) {
} else {
for (int64_t i_52 = 0; i_52 < n_52; i_52++) {
v11 = p_52[i_52];
static const struct { int32_t len; char d[1]; } s_53 = { 0, { 0 } };
tn_str * t_54 = f_word_game_rows(v0, v11, ((tn_str *)&s_53));
o_52[i_52] = t_54;
}
}
v12 = t_52;
int32_t t_55 = v12->len;
if ((t_55 == 0)) {
int64_t t_56 = (int64_t)0;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v4->len, 0)) tn_panic(1, 14814281777, t_56, v4->len);
S_ui_keyboard__Layout * t_57 = ((S_ui_keyboard__Layout * *)v4->p)[t_56];
tn_str * t_58 = t_57->f0;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 8);
#else
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
#endif
((tn_str * *)v12->p)[v12->len++] = t_58;
}
static const struct { int32_t len; char d[8]; } s_59 = { 7, { 115,121,109,98,111,108,115,0 } };
S_game_rows_At t_60 = f_get_game_rows(v1, ((tn_str *)&s_59));
static const struct { int32_t len; char d[4]; } s_61 = { 3, { 115,121,109,0 } };
tn_str * t_62 = f_word_game_rows(v0, t_60, ((tn_str *)&s_61));
static const struct { int32_t len; char d[7]; } s_63 = { 6, { 108,97,98,101,108,115,0 } };
S_game_rows_Object * t_64 = f_below_game_rows(v1, ((tn_str *)&s_63));
S_ui_keyboard_Keyboard * t_65 = tn_alloc(sizeof(S_ui_keyboard_Keyboard));
t_65->f0 = v4;
t_65->f1 = v12;
t_65->f2 = t_62;
t_65->f3 = v0;
t_65->f4 = t_64;
return t_65;
}
static tn_arr * f__lines_ui_keyboard(S_game_rows_Doc * v0, S_game_rows_At v1) {
S_game_rows_At v2;
S_game_rows_At v3;
tn_arr * t_1 = f_list_of_game_rows(v0, v1);
tn_arr *x_2 = t_1;
int64_t n_2 = x_2->len;
S_game_rows_At *p_2 = x_2->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_2 = tn_arr_new(n_2, 8, 14814281783);
#else
tn_arr *t_2 = tn_arr_new(n_2, 4, 14814281783);
#endif
tn_arr * *o_2 = t_2->p;
struct c_mesh_reduce_865 c_mesh_reduce_865 = { p_2, o_2, v0 };
if (tn_par(w_mesh_reduce_779, &c_mesh_reduce_865, sizeof c_mesh_reduce_865, n_2, 0, 2)) {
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
tn_arr *t_7 = tn_arr_new(n_7, 8, 14814281783);
#else
tn_arr *t_7 = tn_arr_new(n_7, 4, 14814281783);
#endif
tn_str * *o_7 = t_7->p;
struct c_mesh_reduce_866 c_mesh_reduce_866 = { p_7, o_7, v0 };
if (tn_par(w_mesh_reduce_780, &c_mesh_reduce_866, sizeof c_mesh_reduce_866, n_7, 183, 0)) {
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
tn_arr * t_2 = tn_split(v0, ((tn_str *)&s_1), 14814281786);
tn_arr *x_3 = t_2;
int64_t n_3 = x_3->len;
tn_str * *p_3 = x_3->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_3 = tn_arr_new(n_3, 8, 14814281786);
#else
tn_arr *t_3 = tn_arr_new(n_3, 4, 14814281786);
#endif
tn_str * *o_3 = t_3->p;
struct c_mesh_reduce_867 c_mesh_reduce_867 = { p_3, o_3 };
if (tn_par(w_mesh_reduce_781, &c_mesh_reduce_867, sizeof c_mesh_reduce_867, n_3, 24, 0)) {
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
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_4->len, 0)) tn_panic(1, 14814281789, t_7, t_4->len);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 14814281793, t_2, t_1->len);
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
int64_t dr_1 = tn_del_in();
v2 = 0;
for (;;) { 
int32_t t_2 = v1->len;
uint8_t t_3 = (v2 < t_2);
if (t_3) {
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 14814281798, t_4, v1->len);
int32_t t_5 = (uint8_t)v1->d[t_4];
t_3 = (t_5 != 45);
}
uint8_t t_6 = t_3;
if (t_6) {
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 14814281798, t_7, v1->len);
int32_t t_8 = (uint8_t)v1->d[t_7];
t_6 = (t_8 != 95);
}
if (!t_6) break;
v2 = (v2 + 1);
}


tn_str * t_9 = tn_slice(v1, 0, (int64_t)v2, 14814281799);
v3 = t_9;
tn_arr * t_10 = v0->f0;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
tn_arr *r_13 = v0->f0; int64_t l_13 = r_13 ? r_13->len : 0; void *d_13 = r_13 ? r_13->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_12, l_13), 1, 1.0)) {
for (v4 = 0; v4 < t_12; v4++) { 
S_ui_keyboard__Layout * t_14 = ((S_ui_keyboard__Layout * *)d_13)[(int64_t)v4];
tn_str * t_15 = t_14->f0;
v5 = t_15;
uint8_t t_16 = ((uint8_t)tn_streq(v5, v1));
if (!t_16) {
t_16 = ((uint8_t)tn_streq(v5, v3));
}
uint8_t t_17 = t_16;
if (t_17) {
tn_arr * t_18 = v0->f1;
uint8_t t_19 = tn_index_str(t_18, (int64_t)v5) >= 0;
t_17 = t_19;
}
if (t_17) {
int32_t t_20 = v4;
tn_release(mark); tn_del_out(dr_1); return t_20;
}
}
} else {
for (v4 = 0; v4 < t_12; v4++) { 
tn_arr * t_21 = v0->f0;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 14814281801, t_22, t_21->len);
S_ui_keyboard__Layout * t_23 = ((S_ui_keyboard__Layout * *)t_21->p)[t_22];
tn_str * t_24 = t_23->f0;
v5 = t_24;
uint8_t t_25 = ((uint8_t)tn_streq(v5, v1));
if (!t_25) {
t_25 = ((uint8_t)tn_streq(v5, v3));
}
uint8_t t_26 = t_25;
if (t_26) {
tn_arr * t_27 = v0->f1;
uint8_t t_28 = tn_index_str(t_27, (int64_t)v5) >= 0;
t_26 = t_28;
}
if (t_26) {
int32_t t_29 = v4;
tn_release(mark); tn_del_out(dr_1); return t_29;
}
}

}

int32_t t_30 = (-1);
tn_release(mark); tn_del_out(dr_1); return t_30;
}
static inline tn_str * f__after_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1) {
int32_t v2;
tn_arr * t_1 = v0->f1;
int32_t t_2 = (int32_t)tn_index_str(t_1, (int64_t)v1);
v2 = t_2;
tn_str * t_3;
uint8_t t_4 = (v2 < 0);
if (!t_4) {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_5), 0)) tn_panic(217, 14814281809, 0, 0);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 14814281809, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
t_3 = t_11;
break;
}
default: {
tn_arr * t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_13), 0)) tn_panic(217, 14814281809, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 14814281809, t_14, t_12->len);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 14814281820, t_3, t_1->len);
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
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(1, t_11, &t_12), 0)) tn_panic(217, 14814281825, 0, 0);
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
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 14814281836, t_24, v2->len);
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
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_1->len, 0)) tn_panic(1, 14814281841, t_8, t_1->len);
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
tn_arr * t_15 = tn_arr_new(0, 8, 14814281844);
#else
tn_arr * t_15 = tn_arr_new(0, 4, 14814281844);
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
int64_t dr_24 = tn_del_in();
{
for (v8 = 0; v8 < t_22; v8++) { tn_release(m_23); tn_del_round(dr_24);
if ((v8 > 0)) {
static const struct { int32_t len; char d[1]; } s_25 = { 0, { 0 } };
tn_str * t_26 = tn_keep_str(((tn_str *)&s_25), &sv0);
static const struct { int32_t len; char d[3]; } s_27 = { 2, { 98,114,0 } };
tn_str * t_28 = tn_keep_str(((tn_str *)&s_27), &sv0);
static const struct { int32_t len; char d[1]; } s_29 = { 0, { 0 } };
tn_str * t_30 = tn_keep_str(((tn_str *)&s_29), &sv0);
S_ui_keyboard_KeyboardKey * t_31 = tn_alloc_in(&sv0, sizeof(S_ui_keyboard_KeyboardKey));
t_31->f0 = (-1);
t_31->f1 = t_26;
t_31->f2 = t_28;
t_31->f3 = t_30;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 8, &sv0);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 4, &sv0);
#endif
((S_ui_keyboard_KeyboardKey * *)v5->p)[v5->len++] = t_31;
}
int64_t t_32 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v7->len, 0)) tn_panic(1, 14814281849, t_32, v7->len);
tn_arr * t_33 = ((tn_arr * *)v7->p)[t_32];
tn_arr * t_34 = t_33;
tn_side sv1; tn_side_enter(&sv1);
char *m_35 = tn_mark();
int64_t dr_36 = tn_del_in();
for (int64_t it_34 = 0; it_34 < t_34->len; it_34++) { tn_release(m_35); tn_del_round(dr_36);
v9 = ((tn_str * *)t_34->p)[it_34];
int32_t t_37 = v9->len;
v10 = t_37;
uint8_t t_38 = (v10 < 3);
if (!t_38) {
int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v9->len, 0)) tn_panic(1, 14814281851, t_39, v9->len);
int32_t t_40 = (uint8_t)v9->d[t_39];
t_38 = (t_40 != 123);
}
uint8_t t_41 = t_38;
if (!t_41) {
int64_t t_42 = ((int64_t)v10 - (int64_t)1);
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v9->len, 0)) tn_panic(1, 14814281851, t_42, v9->len);
int32_t t_43 = (uint8_t)v9->d[t_42];
t_41 = (t_43 != 125);
}
if (t_41) {
tn_str * t_44;
uint8_t t_45 = v3;
if (t_45) {
t_45 = (!v4);
}
uint8_t t_46 = t_45;
switch (t_46) {
case INT64_C(1):
{
tn_str * t_47 = f_upper_of(v9);
t_44 = t_47;
break;
}
default: {
t_44 = v9;
break;
}
}
v11 = t_44;
tn_str * t_48 = tn_keep_str(v11, &sv0);
static const struct { int32_t len; char d[4]; } s_49 = { 3, { 107,101,121,0 } };
tn_str * t_50 = tn_keep_str(((tn_str *)&s_49), &sv0);
tn_str * t_51 = tn_keep_str(v11, &sv0);
S_ui_keyboard_KeyboardKey * t_52 = tn_alloc_in(&sv0, sizeof(S_ui_keyboard_KeyboardKey));
t_52->f0 = v6;
t_52->f1 = t_48;
t_52->f2 = t_50;
t_52->f3 = t_51;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 8, &sv0);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 4, &sv0);
#endif
((S_ui_keyboard_KeyboardKey * *)v5->p)[v5->len++] = t_52;
} else {
tn_str * t_53 = tn_slice(v9, 1, (int64_t)(v10 - 1), 14814281855);
v12 = t_53;
tn_str * t_54;
static const struct { int32_t len; char d[6]; } s_55 = { 5, { 115,112,97,99,101,0 } };
uint8_t t_56 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_55)));
switch (t_56) {
case INT64_C(1):
{
static const struct { int32_t len; char d[10]; } s_57 = { 9, { 107,101,121,32,115,112,97,99,101,0 } };
t_54 = ((tn_str *)&s_57);
break;
}
default: {
tn_str * t_58;
static const struct { int32_t len; char d[6]; } s_59 = { 5, { 115,104,105,102,116,0 } };
uint8_t t_60 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_59)));
if (!t_60) {
static const struct { int32_t len; char d[5]; } s_61 = { 4, { 98,97,99,107,0 } };
t_60 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_61)));
}
uint8_t t_62 = t_60;
if (!t_62) {
static const struct { int32_t len; char d[6]; } s_63 = { 5, { 101,110,116,101,114,0 } };
t_62 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_63)));
}
uint8_t t_64 = t_62;
switch (t_64) {
case INT64_C(1):
{
static const struct { int32_t len; char d[12]; } s_65 = { 11, { 107,101,121,32,102,110,32,119,105,100,101,0 } };
t_58 = ((tn_str *)&s_65);
break;
}
default: {
static const struct { int32_t len; char d[7]; } s_66 = { 6, { 107,101,121,32,102,110,0 } };
t_58 = ((tn_str *)&s_66);
break;
}
}
t_54 = t_58;
break;
}
}
v13 = t_54;
own13 = 0;
static const struct { int32_t len; char d[6]; } s_67 = { 5, { 115,104,105,102,116,0 } };
uint8_t t_68 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_67)));
if (t_68) {
t_68 = v3;
}
if (t_68) {
static const struct { int32_t len; char d[4]; } s_69 = { 3, { 32,111,110,0 } };
v13 = tn_append(v13, own13, ((tn_str *)&s_69)); own13 = 1;
}
tn_str * t_70 = f__label_ui_keyboard(v0, v12);
v14 = t_70;
v15 = 1;
static const struct { int32_t len; char d[5]; } s_71 = { 4, { 108,97,110,103,0 } };
if (((uint8_t)tn_streq(v12, ((tn_str *)&s_71)))) {
tn_str * t_72 = v2->f0;
tn_str * t_73 = f__after_ui_keyboard(v0, t_72);
int32_t t_74 = f__number_ui_keyboard(v0, t_73);
v16 = t_74;
static const struct { int32_t len; char d[7]; } s_75 = { 6, { 123,110,101,120,116,125,0 } };
uint8_t t_76 = ((uint8_t)tn_streq(v14, ((tn_str *)&s_75)));
if (t_76) {
t_76 = (v16 >= 0);
}
if (t_76) {
tn_arr * t_77 = v0->f0;
int64_t t_78 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 14814281862, t_78, t_77->len);
S_ui_keyboard__Layout * t_79 = ((S_ui_keyboard__Layout * *)t_77->p)[t_78];
tn_str * t_80 = t_79->f1;
v14 = t_80;
}
tn_arr * t_81 = v0->f1;
int32_t t_82 = t_81->len;
v15 = (t_82 > 1);
} else {
static const struct { int32_t len; char d[4]; } s_83 = { 3, { 115,121,109,0 } };
if (((uint8_t)tn_streq(v12, ((tn_str *)&s_83)))) {
tn_str * t_84 = v2->f0;
tn_str * t_85 = v0->f2;
if (((uint8_t)tn_streq(t_84, t_85))) {
static const struct { int32_t len; char d[4]; } s_86 = { 3, { 97,98,99,0 } };
tn_str * t_87 = f__label_ui_keyboard(v0, ((tn_str *)&s_86));
v14 = t_87;
}
tn_str * t_88 = v0->f2;
int32_t t_89 = f__number_ui_keyboard(v0, t_88);
v15 = (t_89 >= 0);
}
}
if (v15) {
tn_str * t_90 = tn_keep_str(v14, &sv0);
own13 = 0;
tn_str * t_91 = tn_keep_str(v13, &sv0);
tn_str * t_92 = tn_keep_str(v9, &sv0);
S_ui_keyboard_KeyboardKey * t_93 = tn_alloc_in(&sv0, sizeof(S_ui_keyboard_KeyboardKey));
t_93->f0 = v6;
t_93->f1 = t_90;
t_93->f2 = t_91;
t_93->f3 = t_92;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 8, &sv0);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 4, &sv0);
#endif
((S_ui_keyboard_KeyboardKey * *)v5->p)[v5->len++] = t_93;
}
}
int32_t t_94; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_94), 0)) tn_panic(217, 14814281870, 0, 0);
v6 = t_94;
}
tn_release(m_35); tn_del_round(dr_36);
tn_side_exit(&sv1); tn_del_out(dr_36);
}
tn_release(m_23); tn_del_round(dr_24);
}
tn_side_exit(&sv0); tn_del_out(dr_24);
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
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_2, 0)) tn_panic(1, 14814281881, t_4, l_2);
int32_t t_5 = (uint8_t)((char *)d_2)[t_4];
v3 = t_5;
int32_t t_6;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_7), 0)) tn_panic(217, 14814281882, 0, 0);
int32_t t_8 = v0->len;
uint8_t t_9 = (t_7 < t_8);
switch (t_9) {
case INT64_C(1):
{
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_10), 0)) tn_panic(217, 14814281882, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_2, 0)) tn_panic(1, 14814281882, t_11, l_2);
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
tn_str * t_16 = tn_chr(v3, 14814281883);
tn_str * t_17 = tn_chr((v4 - 32), 14814281883);
v1 = tn_append(v1, own1, t_16); own1 = 1;
v1 = tn_append(v1, own1, t_17); own1 = 1;
} else {
uint8_t t_18 = (v3 == 208);
if (t_18) {
t_18 = (v4 >= 176);
}
if (t_18) {
tn_str * t_19 = tn_chr(v3, 14814281884);
tn_str * t_20 = tn_chr((v4 - 32), 14814281884);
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
tn_str * t_23 = tn_chr(208, 14814281885);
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
tn_str * t_26 = tn_chr(t_24, 14814281885);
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
tn_str * t_30 = tn_chr(t_27, 14814281886);
v1 = tn_append(v1, own1, t_30); own1 = 1;
v2 = (v2 + 1);
continue;
}
}
}
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_31), 0)) tn_panic(217, 14814281890, 0, 0);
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
