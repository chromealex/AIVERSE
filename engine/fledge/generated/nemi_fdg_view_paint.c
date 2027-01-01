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
typedef struct S_ivec4 S_ivec4;
struct S_ivec4 { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ivec4) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec4, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec4, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec4, f3) == 12, "layout");
_Static_assert(sizeof(struct S_ivec4) == 16, "layout");
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern int64_t x_llroundf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "llroundf");
static void f_cells_view_paint(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5);
static inline uint64_t f_shore_mark_view_paint(tn_arr * v0, int32_t v1);
static void f_shore_view_paint(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static inline uint8_t f_known_view_paint(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3);
static void f_land_view_paint(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static inline S_ivec4 f_fade_view_paint(tn_arr * v0, tn_arr * v1, float v2, int32_t v3, int32_t v4, tn_arr * v5);
static inline uint64_t f_ground_mark_view_paint(tn_arr * v0, tn_arr * v1, uint8_t v2);
static inline int64_t f_llroundf_paint_field(float v0);
static inline uint64_t f__mark_paint_field(uint64_t v0, int64_t v1);
static void f_cells_paint_field(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5);
static inline uint64_t f_shore_mark_paint_field(tn_arr * v0, int32_t v1);
static void f_shore_paint_field(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static void f__nearer_paint_field(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static inline uint8_t f_known_paint_field(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3);
static void f_land_paint_field(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static inline S_ivec4 f_fade_paint_field(tn_arr * v0, tn_arr * v1, float v2, int32_t v3, int32_t v4, tn_arr * v5);
static inline uint64_t f_ground_mark_paint_field(tn_arr * v0, tn_arr * v1, uint8_t v2);
static inline S_ivec4 f_shader_new_ivec4_int_int_int_int(int32_t v0, int32_t v1, int32_t v2, int32_t v3);
static void f_cells_view_paint(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5) {
f_cells_paint_field(v0, v1, v2, v3, v4, v5);
}
static inline uint64_t f_shore_mark_view_paint(tn_arr * v0, int32_t v1) {
uint64_t t_1 = f_shore_mark_paint_field(v0, v1);
return t_1;
}
static void f_shore_view_paint(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
f_shore_paint_field(v0, v1, v2, v3, v4);
}
static inline uint8_t f_known_view_paint(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3) {
uint8_t t_1 = f_known_paint_field(v0, v1, v2, v3);
return t_1;
}
static void f_land_view_paint(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
f_land_paint_field(v0, v1, v2, v3, v4);
}
static inline S_ivec4 f_fade_view_paint(tn_arr * v0, tn_arr * v1, float v2, int32_t v3, int32_t v4, tn_arr * v5) {
S_ivec4 t_1 = f_fade_paint_field(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline uint64_t f_ground_mark_view_paint(tn_arr * v0, tn_arr * v1, uint8_t v2) {
uint64_t t_1 = f_ground_mark_paint_field(v0, v1, v2);
return t_1;
}
static inline int64_t f_llroundf_paint_field(float v0) { return x_llroundf(v0); }
static inline uint64_t f__mark_paint_field(uint64_t v0, int64_t v1) {
return ((v0 ^ ((uint64_t)v1)) * ((uint64_t)UINT64_C(1099511628211)));
}
static void f_cells_paint_field(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5) {
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v2, v4, &t_1), 0)) tn_panic(217, 16475226127, 0, 0);
v6 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(v3, v4, &t_2), 0)) tn_panic(217, 16475226128, 0, 0);
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t l_5 = v5->len; void *d_5 = (void *)v5->p;
int64_t l_6 = v1->len; void *d_6 = (void *)v1->p;
{
for (v7 = 0; v7 < t_3; v7++) {
int32_t t_7 = v6;
{
for (v8 = 0; v8 < t_7; v8++) {
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 16475226130, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow((v7 / v4), v2, &t_8), 0)) tn_panic(217, 16475226130, 0, 0);
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 16475226130, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, (v8 / v4), &t_9), 0)) tn_panic(217, 16475226130, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_4, 0)) tn_panic(1, 16475226130, t_10, l_4);
int32_t t_11 = ((tn_u8 *)d_4)[t_10];
v9 = t_11;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v7, v6, &t_12), 0)) tn_panic(217, 16475226131, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, v8, &t_13), 0)) tn_panic(217, 16475226131, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(t_13, 4, &t_14), 0)) tn_panic(217, 16475226131, 0, 0);
v10 = t_14;
int64_t t_15 = (int64_t)v10;
int64_t t_16 = ((int64_t)v9 * (int64_t)4);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_6, 0)) tn_panic(1, 16475226132, t_16, l_6);
int32_t t_17 = ((tn_u8 *)d_6)[t_16];
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_5, 0)) tn_panic(1, 16475226132, t_15, l_5);
((tn_u8 *)d_5)[t_15] = t_17;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_18), 0)) tn_panic(217, 16475226133, 0, 0);
int64_t t_19 = (int64_t)t_18;
int64_t t_20 = (((int64_t)v9 * (int64_t)4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_6, 0)) tn_panic(1, 16475226133, t_20, l_6);
int32_t t_21 = ((tn_u8 *)d_6)[t_20];
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_5, 0)) tn_panic(1, 16475226133, t_19, l_5);
((tn_u8 *)d_5)[t_19] = t_21;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v10, 2, &t_22), 0)) tn_panic(217, 16475226134, 0, 0);
int64_t t_23 = (int64_t)t_22;
int64_t t_24 = (((int64_t)v9 * (int64_t)4) + (int64_t)2);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_6, 0)) tn_panic(1, 16475226134, t_24, l_6);
int32_t t_25 = ((tn_u8 *)d_6)[t_24];
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_5, 0)) tn_panic(1, 16475226134, t_23, l_5);
((tn_u8 *)d_5)[t_23] = t_25;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v10, 3, &t_26), 0)) tn_panic(217, 16475226135, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_5, 0)) tn_panic(1, 16475226135, t_27, l_5);
((tn_u8 *)d_5)[t_27] = v9;
}

}

}

}

}
static inline uint64_t f_shore_mark_paint_field(tn_arr * v0, int32_t v1) {
uint64_t v2;
int32_t v3;
v2 = UINT64_C(14695981039346656037);
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 / 4);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t t_4 = INT64_C(0) * 4;
int64_t t_5 = 3;
int64_t t_6 = t_4 + t_5;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_6, (int64_t)(0) * 4, ((int64_t)(t_2) - 1) * 4 + 1, l_3), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_2; v3++) {
int64_t t_7;
int32_t t_8 = ((tn_u8 *)d_3)[(((int64_t)v3 * (int64_t)4) + (int64_t)3)];
uint8_t t_9 = (t_8 == v1);
switch (t_9) {
case INT64_C(1):
{
t_7 = INT64_C(1);
break;
}
default: {
t_7 = INT64_C(0);
break;
}
}
uint64_t t_10 = f__mark_paint_field(v2, t_7);
v2 = t_10;
}
} else {
for (v3 = 0; v3 < t_2; v3++) {
int64_t t_11;
int64_t t_12 = (((int64_t)v3 * (int64_t)4) + (int64_t)3);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_3, 0)) tn_panic(1, 16475226143, t_12, l_3);
int32_t t_13 = ((tn_u8 *)d_3)[t_12];
uint8_t t_14 = (t_13 == v1);
switch (t_14) {
case INT64_C(1):
{
t_11 = INT64_C(1);
break;
}
default: {
t_11 = INT64_C(0);
break;
}
}
uint64_t t_15 = f__mark_paint_field(v2, t_11);
v2 = t_15;
}

}

return v2;
}
static void f_shore_paint_field(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
int32_t v5;
tn_arr * v6;
int32_t v7;
tn_arr * v8;
int32_t v9;
int32_t v10;
int32_t v11;
uint8_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
int32_t v22;
int32_t v23;
int32_t v24;
float v25;
int32_t v26;
int32_t v27;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(v2, v3, &t_2), 0)) tn_panic(217, 16475226149, 0, 0);
v5 = t_2;
tn_arr * t_3 = tn_del_arr_fill(v5, &(uint8_t){ 0 }, 1, 5188, 16475226150);
v6 = t_3;
int32_t t_4 = v5;
int64_t l_5 = v6->len; void *d_5 = (void *)v6->p;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->p;
int64_t t_7 = INT64_C(0) * 4;
int64_t t_8 = 3;
int64_t t_9 = t_7 + t_8;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits_int(t_7, (int64_t)(0) * 4, ((int64_t)(t_4) - 1) * 4 + 1) && tn_fits_int(t_9, (int64_t)(0) * 4, ((int64_t)(t_4) - 1) * 4 + 1) && tn_fits(t_9, (int64_t)(0) * 4, ((int64_t)(t_4) - 1) * 4 + 1, l_6), 1), 1, 1.0)) {
for (v7 = 0; v7 < t_4; v7++) {
int64_t t_10 = (int64_t)v7;
int32_t t_11 = ((tn_u8 *)d_6)[(((int64_t)v7 * (int64_t)4) + (int64_t)3)];
((tn_u8 *)d_5)[t_10] = (t_11 == v1);
}
} else {
for (v7 = 0; v7 < t_4; v7++) {
int64_t t_12 = (int64_t)v7;
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v7, 4, &t_13), 0)) tn_panic(217, 16475226151, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, 3, &t_14), 0)) tn_panic(217, 16475226151, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_6, 0)) tn_panic(1, 16475226151, t_15, l_6);
int32_t t_16 = ((tn_u8 *)d_6)[t_15];
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_5, 0)) tn_panic(1, 16475226151, t_12, l_5);
((tn_u8 *)d_5)[t_12] = (t_16 == v1);
}

}

tn_arr * t_17 = tn_del_arr_fill(v5, &(float){ (32.0f) }, 4, 5184, 16475226152);
v8 = t_17;
int32_t t_18 = v3;
int64_t l_19 = v6->len; void *d_19 = (void *)v6->p;
int64_t l_20 = v8->len; void *d_20 = (void *)v8->p;
{
for (v9 = 0; v9 < t_18; v9++) {
int32_t t_21 = v2;
{
for (v10 = 0; v10 < t_21; v10++) {
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(v9, v2, &t_22), 0)) tn_panic(217, 16475226155, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v10, &t_23), 0)) tn_panic(217, 16475226155, 0, 0);
v11 = t_23;
int64_t t_24 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_19, 0)) tn_panic(1, 16475226156, t_24, l_19);
uint8_t t_25 = ((tn_u8 *)d_19)[t_24];
v12 = t_25;
uint8_t t_26 = (v10 > 0);
if (t_26) {
int32_t t_27; if (__builtin_expect(__builtin_sub_overflow(v11, 1, &t_27), 0)) tn_panic(217, 16475226157, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_19, 0)) tn_panic(1, 16475226157, t_28, l_19);
uint8_t t_29 = ((tn_u8 *)d_19)[t_28];
t_26 = (t_29 != v12);
}
uint8_t t_30 = t_26;
if (!t_30) {
uint8_t t_31 = ((v10 + 1) < v2);
if (t_31) {
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_32), 0)) tn_panic(217, 16475226157, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_19, 0)) tn_panic(1, 16475226157, t_33, l_19);
uint8_t t_34 = ((tn_u8 *)d_19)[t_33];
t_31 = (t_34 != v12);
}
t_30 = t_31;
}
uint8_t t_35 = t_30;
if (!t_35) {
uint8_t t_36 = (v9 > 0);
if (t_36) {
int32_t t_37; if (__builtin_expect(__builtin_sub_overflow(v11, v2, &t_37), 0)) tn_panic(217, 16475226157, 0, 0);
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_19, 0)) tn_panic(1, 16475226157, t_38, l_19);
uint8_t t_39 = ((tn_u8 *)d_19)[t_38];
t_36 = (t_39 != v12);
}
t_35 = t_36;
}
uint8_t t_40 = t_35;
if (!t_40) {
uint8_t t_41 = ((v9 + 1) < v3);
if (t_41) {
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v11, v2, &t_42), 0)) tn_panic(217, 16475226157, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_19, 0)) tn_panic(1, 16475226157, t_43, l_19);
uint8_t t_44 = ((tn_u8 *)d_19)[t_43];
t_41 = (t_44 != v12);
}
t_40 = t_41;
}
if (t_40) {
int64_t t_45 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_20, 0)) tn_panic(1, 16475226157, t_45, l_20);
((float *)d_20)[t_45] = (0.5f);
}
}

}

}

}

int32_t t_46 = v3;
{
for (v13 = 0; v13 < t_46; v13++) {
int32_t t_47 = v2;
{
for (v14 = 0; v14 < t_47; v14++) {
f__nearer_paint_field(v8, v2, v3, v14, v13, 1);
}

}

}

}

int32_t t_48 = v3;
{
for (v15 = 0; v15 < t_48; v15++) {
int32_t t_49 = v2;
{
for (v16 = 0; v16 < t_49; v16++) {
int32_t t_50; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_50), 0)) tn_panic(217, 16475226161, 0, 0);
int32_t t_51; if (__builtin_expect(__builtin_sub_overflow(t_50, v16, &t_51), 0)) tn_panic(217, 16475226161, 0, 0);
int32_t t_52; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_52), 0)) tn_panic(217, 16475226161, 0, 0);
int32_t t_53; if (__builtin_expect(__builtin_sub_overflow(t_52, v15, &t_53), 0)) tn_panic(217, 16475226161, 0, 0);
f__nearer_paint_field(v8, v2, v3, t_51, t_53, (-1));
}

}

}

}

int32_t t_54 = v5;
int64_t l_55 = v6->len; void *d_55 = (void *)v6->p;
int64_t l_56 = v8->len; void *d_56 = (void *)v8->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_54, l_55) && tn_fits(INT64_C(0), 0, t_54, l_56), 1), 1, 1.0)) {
for (v17 = 0; v17 < t_54; v17++) {
uint8_t t_57 = ((tn_u8 *)d_55)[(int64_t)v17];
if ((!t_57)) {
int64_t t_58 = (int64_t)v17;
float t_59 = ((float *)d_56)[(int64_t)v17];
((float *)d_56)[t_58] = (- t_59);
}
}
} else {
for (v17 = 0; v17 < t_54; v17++) {
int64_t t_60 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_55, 0)) tn_panic(1, 16475226162, t_60, l_55);
uint8_t t_61 = ((tn_u8 *)d_55)[t_60];
if ((!t_61)) {
int64_t t_62 = (int64_t)v17;
int64_t t_63 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_56, 0)) tn_panic(1, 16475226162, t_63, l_56);
float t_64 = ((float *)d_56)[t_63];
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_56, 0)) tn_panic(1, 16475226162, t_62, l_56);
((float *)d_56)[t_62] = (- t_64);
}
}

}

int32_t t_65 = v3;
int64_t l_66 = v8->len; void *d_66 = (void *)v8->p;
int64_t l_67 = v4->len; void *d_67 = (void *)v4->p;
{
for (v18 = 0; v18 < t_65; v18++) {
int32_t t_68 = (v18 - 1);
int32_t t_69 = 0 > t_68 ? 0 : t_68;
int32_t t_70; if (__builtin_expect(__builtin_mul_overflow(t_69, v2, &t_70), 0)) tn_panic(217, 16475226164, 0, 0);
v19 = t_70;
int32_t t_71; if (__builtin_expect(__builtin_mul_overflow(v18, v2, &t_71), 0)) tn_panic(217, 16475226165, 0, 0);
v20 = t_71;
int32_t t_72; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_72), 0)) tn_panic(217, 16475226166, 0, 0);
int32_t t_73 = (v18 + 1);
int32_t t_74 = t_72 < t_73 ? t_72 : t_73;
int32_t t_75; if (__builtin_expect(__builtin_mul_overflow(t_74, v2, &t_75), 0)) tn_panic(217, 16475226166, 0, 0);
v21 = t_75;
int32_t t_76 = v2;
int64_t t_77 = v19;
int64_t t_78 = INT64_C(0) + t_77;
int64_t t_79 = v20;
int64_t t_80 = INT64_C(0) + t_79;
int64_t t_81 = v21;
int64_t t_82 = INT64_C(0) + t_81;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_78, 0, t_76) && tn_fits(t_78, 0, t_76, l_66) && tn_fits_int(t_80, 0, t_76) && tn_fits(t_80, 0, t_76, l_66) && tn_fits_int(t_82, 0, t_76) && tn_fits(t_82, 0, t_76, l_66), 1), 1, 1.0)) {
for (v22 = 0; v22 < t_76; v22++) {
int32_t t_83 = (v22 - 1);
int32_t t_84 = 0 > t_83 ? 0 : t_83;
v23 = t_84;
int32_t t_85; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_85), 0)) tn_panic(217, 16475226169, 0, 0);
int32_t t_86 = (v22 + 1);
int32_t t_87 = t_85 < t_86 ? t_85 : t_86;
v24 = t_87;
int32_t t_88; if (__builtin_expect(__builtin_add_overflow(v19, v23, &t_88), 0)) tn_panic(217, 16475226171, 0, 0);
int64_t t_89 = (int64_t)t_88;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226171, t_89, l_66);
float t_90 = ((float *)d_66)[t_89];
v25 = ((t_90 * (1.0f)) / (16.0f));
float t_91 = ((float *)d_66)[((int64_t)v19 + (int64_t)v22)];
v25 = (v25 + ((t_91 * (2.0f)) / (16.0f)));
int32_t t_92; if (__builtin_expect(__builtin_add_overflow(v19, v24, &t_92), 0)) tn_panic(217, 16475226173, 0, 0);
int64_t t_93 = (int64_t)t_92;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226173, t_93, l_66);
float t_94 = ((float *)d_66)[t_93];
v25 = (v25 + ((t_94 * (1.0f)) / (16.0f)));
int32_t t_95; if (__builtin_expect(__builtin_add_overflow(v20, v23, &t_95), 0)) tn_panic(217, 16475226174, 0, 0);
int64_t t_96 = (int64_t)t_95;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226174, t_96, l_66);
float t_97 = ((float *)d_66)[t_96];
v25 = (v25 + ((t_97 * (2.0f)) / (16.0f)));
float t_98 = ((float *)d_66)[((int64_t)v20 + (int64_t)v22)];
v25 = (v25 + ((t_98 * (4.0f)) / (16.0f)));
int32_t t_99; if (__builtin_expect(__builtin_add_overflow(v20, v24, &t_99), 0)) tn_panic(217, 16475226176, 0, 0);
int64_t t_100 = (int64_t)t_99;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226176, t_100, l_66);
float t_101 = ((float *)d_66)[t_100];
v25 = (v25 + ((t_101 * (2.0f)) / (16.0f)));
int32_t t_102; if (__builtin_expect(__builtin_add_overflow(v21, v23, &t_102), 0)) tn_panic(217, 16475226177, 0, 0);
int64_t t_103 = (int64_t)t_102;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226177, t_103, l_66);
float t_104 = ((float *)d_66)[t_103];
v25 = (v25 + ((t_104 * (1.0f)) / (16.0f)));
float t_105 = ((float *)d_66)[((int64_t)v21 + (int64_t)v22)];
v25 = (v25 + ((t_105 * (2.0f)) / (16.0f)));
int32_t t_106; if (__builtin_expect(__builtin_add_overflow(v21, v24, &t_106), 0)) tn_panic(217, 16475226179, 0, 0);
int64_t t_107 = (int64_t)t_106;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226179, t_107, l_66);
float t_108 = ((float *)d_66)[t_107];
v25 = (v25 + ((t_108 * (1.0f)) / (16.0f)));
float t_109 = tn_max_f32(((0.5f) + (v25 / (64.0f))), (0.0f));
float t_110 = tn_min_f32(t_109, (1.0f));
int64_t t_111 = f_llroundf_paint_field((t_110 * (255.0f)));
if (__builtin_expect((int32_t)t_111 != t_111, 0)) tn_panic(17, 16475226180, t_111, 4);
v26 = ((int32_t)t_111);
int32_t t_112; if (__builtin_expect(__builtin_add_overflow(v20, v22, &t_112), 0)) tn_panic(217, 16475226181, 0, 0);
int32_t t_113; if (__builtin_expect(__builtin_mul_overflow(t_112, 4, &t_113), 0)) tn_panic(217, 16475226181, 0, 0);
v27 = t_113;
int64_t t_114 = (int64_t)v27;
if (__builtin_expect((uint8_t)v26 != v26, 0)) tn_panic(17, 16475226182, v26, 1);
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)l_67, 0)) tn_panic(1, 16475226182, t_114, l_67);
((tn_u8 *)d_67)[t_114] = v26;
int32_t t_115; if (__builtin_expect(__builtin_add_overflow(v27, 1, &t_115), 0)) tn_panic(217, 16475226183, 0, 0);
int64_t t_116 = (int64_t)t_115;
if (__builtin_expect((uint8_t)v26 != v26, 0)) tn_panic(17, 16475226183, v26, 1);
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)l_67, 0)) tn_panic(1, 16475226183, t_116, l_67);
((tn_u8 *)d_67)[t_116] = v26;
int32_t t_117; if (__builtin_expect(__builtin_add_overflow(v27, 2, &t_117), 0)) tn_panic(217, 16475226184, 0, 0);
int64_t t_118 = (int64_t)t_117;
if (__builtin_expect((uint8_t)v26 != v26, 0)) tn_panic(17, 16475226184, v26, 1);
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)l_67, 0)) tn_panic(1, 16475226184, t_118, l_67);
((tn_u8 *)d_67)[t_118] = v26;
int32_t t_119; if (__builtin_expect(__builtin_add_overflow(v27, 3, &t_119), 0)) tn_panic(217, 16475226185, 0, 0);
int64_t t_120 = (int64_t)t_119;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)l_67, 0)) tn_panic(1, 16475226185, t_120, l_67);
((tn_u8 *)d_67)[t_120] = 255;
}
} else {
for (v22 = 0; v22 < t_76; v22++) {
int32_t t_121 = (v22 - 1);
int32_t t_122 = 0 > t_121 ? 0 : t_121;
v23 = t_122;
int32_t t_123; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_123), 0)) tn_panic(217, 16475226169, 0, 0);
int32_t t_124 = (v22 + 1);
int32_t t_125 = t_123 < t_124 ? t_123 : t_124;
v24 = t_125;
int32_t t_126; if (__builtin_expect(__builtin_add_overflow(v19, v23, &t_126), 0)) tn_panic(217, 16475226171, 0, 0);
int64_t t_127 = (int64_t)t_126;
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226171, t_127, l_66);
float t_128 = ((float *)d_66)[t_127];
v25 = ((t_128 * (1.0f)) / (16.0f));
int32_t t_129; if (__builtin_expect(__builtin_add_overflow(v19, v22, &t_129), 0)) tn_panic(217, 16475226172, 0, 0);
int64_t t_130 = (int64_t)t_129;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226172, t_130, l_66);
float t_131 = ((float *)d_66)[t_130];
v25 = (v25 + ((t_131 * (2.0f)) / (16.0f)));
int32_t t_132; if (__builtin_expect(__builtin_add_overflow(v19, v24, &t_132), 0)) tn_panic(217, 16475226173, 0, 0);
int64_t t_133 = (int64_t)t_132;
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226173, t_133, l_66);
float t_134 = ((float *)d_66)[t_133];
v25 = (v25 + ((t_134 * (1.0f)) / (16.0f)));
int32_t t_135; if (__builtin_expect(__builtin_add_overflow(v20, v23, &t_135), 0)) tn_panic(217, 16475226174, 0, 0);
int64_t t_136 = (int64_t)t_135;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226174, t_136, l_66);
float t_137 = ((float *)d_66)[t_136];
v25 = (v25 + ((t_137 * (2.0f)) / (16.0f)));
int32_t t_138; if (__builtin_expect(__builtin_add_overflow(v20, v22, &t_138), 0)) tn_panic(217, 16475226175, 0, 0);
int64_t t_139 = (int64_t)t_138;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226175, t_139, l_66);
float t_140 = ((float *)d_66)[t_139];
v25 = (v25 + ((t_140 * (4.0f)) / (16.0f)));
int32_t t_141; if (__builtin_expect(__builtin_add_overflow(v20, v24, &t_141), 0)) tn_panic(217, 16475226176, 0, 0);
int64_t t_142 = (int64_t)t_141;
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226176, t_142, l_66);
float t_143 = ((float *)d_66)[t_142];
v25 = (v25 + ((t_143 * (2.0f)) / (16.0f)));
int32_t t_144; if (__builtin_expect(__builtin_add_overflow(v21, v23, &t_144), 0)) tn_panic(217, 16475226177, 0, 0);
int64_t t_145 = (int64_t)t_144;
if (__builtin_expect((uint64_t)t_145 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226177, t_145, l_66);
float t_146 = ((float *)d_66)[t_145];
v25 = (v25 + ((t_146 * (1.0f)) / (16.0f)));
int32_t t_147; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t_147), 0)) tn_panic(217, 16475226178, 0, 0);
int64_t t_148 = (int64_t)t_147;
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226178, t_148, l_66);
float t_149 = ((float *)d_66)[t_148];
v25 = (v25 + ((t_149 * (2.0f)) / (16.0f)));
int32_t t_150; if (__builtin_expect(__builtin_add_overflow(v21, v24, &t_150), 0)) tn_panic(217, 16475226179, 0, 0);
int64_t t_151 = (int64_t)t_150;
if (__builtin_expect((uint64_t)t_151 >= (uint64_t)l_66, 0)) tn_panic(1, 16475226179, t_151, l_66);
float t_152 = ((float *)d_66)[t_151];
v25 = (v25 + ((t_152 * (1.0f)) / (16.0f)));
float t_153 = tn_max_f32(((0.5f) + (v25 / (64.0f))), (0.0f));
float t_154 = tn_min_f32(t_153, (1.0f));
int64_t t_155 = f_llroundf_paint_field((t_154 * (255.0f)));
if (__builtin_expect((int32_t)t_155 != t_155, 0)) tn_panic(17, 16475226180, t_155, 4);
v26 = ((int32_t)t_155);
int32_t t_156; if (__builtin_expect(__builtin_add_overflow(v20, v22, &t_156), 0)) tn_panic(217, 16475226181, 0, 0);
int32_t t_157; if (__builtin_expect(__builtin_mul_overflow(t_156, 4, &t_157), 0)) tn_panic(217, 16475226181, 0, 0);
v27 = t_157;
int64_t t_158 = (int64_t)v27;
if (__builtin_expect((uint8_t)v26 != v26, 0)) tn_panic(17, 16475226182, v26, 1);
if (__builtin_expect((uint64_t)t_158 >= (uint64_t)l_67, 0)) tn_panic(1, 16475226182, t_158, l_67);
((tn_u8 *)d_67)[t_158] = v26;
int32_t t_159; if (__builtin_expect(__builtin_add_overflow(v27, 1, &t_159), 0)) tn_panic(217, 16475226183, 0, 0);
int64_t t_160 = (int64_t)t_159;
if (__builtin_expect((uint8_t)v26 != v26, 0)) tn_panic(17, 16475226183, v26, 1);
if (__builtin_expect((uint64_t)t_160 >= (uint64_t)l_67, 0)) tn_panic(1, 16475226183, t_160, l_67);
((tn_u8 *)d_67)[t_160] = v26;
int32_t t_161; if (__builtin_expect(__builtin_add_overflow(v27, 2, &t_161), 0)) tn_panic(217, 16475226184, 0, 0);
int64_t t_162 = (int64_t)t_161;
if (__builtin_expect((uint8_t)v26 != v26, 0)) tn_panic(17, 16475226184, v26, 1);
if (__builtin_expect((uint64_t)t_162 >= (uint64_t)l_67, 0)) tn_panic(1, 16475226184, t_162, l_67);
((tn_u8 *)d_67)[t_162] = v26;
int32_t t_163; if (__builtin_expect(__builtin_add_overflow(v27, 3, &t_163), 0)) tn_panic(217, 16475226185, 0, 0);
int64_t t_164 = (int64_t)t_163;
if (__builtin_expect((uint64_t)t_164 >= (uint64_t)l_67, 0)) tn_panic(1, 16475226185, t_164, l_67);
((tn_u8 *)d_67)[t_164] = 255;
}

}

}

}

tn_release(mark); tn_del_out(dr_1);
}
static void f__nearer_paint_field(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
int32_t v6;
float v7;
int32_t v8;
int32_t v9;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v4, v1, &t_1), 0)) tn_panic(217, 16475226191, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, v3, &t_2), 0)) tn_panic(217, 16475226191, 0, 0);
v6 = t_2;
int64_t t_3 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226192, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
v7 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v3, v5, &t_5), 0)) tn_panic(217, 16475226193, 0, 0);
v8 = t_5;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(v4, v5, &t_6), 0)) tn_panic(217, 16475226194, 0, 0);
v9 = t_6;
uint8_t t_7 = (v8 >= 0);
if (t_7) {
t_7 = (v8 < v1);
}
if (t_7) {
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v4, v1, &t_8), 0)) tn_panic(217, 16475226195, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, v8, &t_9), 0)) tn_panic(217, 16475226195, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226195, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
float t_12 = tn_min_f32(v7, (t_11 + (1.0f)));
v7 = t_12;
}
uint8_t t_13 = (v9 >= 0);
if (t_13) {
t_13 = (v9 < v2);
}
if (t_13) {
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(v9, v1, &t_14), 0)) tn_panic(217, 16475226197, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, v3, &t_15), 0)) tn_panic(217, 16475226197, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226197, t_16, v0->len);
float t_17 = ((float *)v0->p)[t_16];
float t_18 = tn_min_f32(v7, (t_17 + (1.0f)));
v7 = t_18;
if ((v3 > 0)) {
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v9, v1, &t_19), 0)) tn_panic(217, 16475226198, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, v3, &t_20), 0)) tn_panic(217, 16475226198, 0, 0);
int64_t t_21 = ((int64_t)t_20 - (int64_t)1);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226198, t_21, v0->len);
float t_22 = ((float *)v0->p)[t_21];
float t_23 = tn_min_f32(v7, (t_22 + (1.414214f)));
v7 = t_23;
}
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_24), 0)) tn_panic(217, 16475226199, 0, 0);
if ((t_24 < v1)) {
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(v9, v1, &t_25), 0)) tn_panic(217, 16475226199, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, v3, &t_26), 0)) tn_panic(217, 16475226199, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, 1, &t_27), 0)) tn_panic(217, 16475226199, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226199, t_28, v0->len);
float t_29 = ((float *)v0->p)[t_28];
float t_30 = tn_min_f32(v7, (t_29 + (1.414214f)));
v7 = t_30;
}
}
int64_t t_31 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226201, t_31, v0->len);
((float *)v0->p)[t_31] = v7;
}
static inline uint8_t f_known_paint_field(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3) {
uint8_t v4;
int32_t v5;
int32_t v6;
v4 = 0;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4) && tn_fits(INT64_C(0), 0, t_2, l_5), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_2; v5++) {
uint8_t t_6 = (!v3);
if (t_6) {
int32_t t_7 = v2->len;
uint8_t t_8 = (v5 >= t_7);
if (!t_8) {
int32_t t_9 = ((tn_u8 *)d_3)[(int64_t)v5];
t_8 = (t_9 != 2);
}
t_6 = t_8;
}
if (t_6) {
continue;
}
int32_t t_10;
int32_t t_11 = v1->len;
uint8_t t_12 = (v5 < t_11);
switch (t_12) {
case INT64_C(1):
{
int32_t t_13 = ((tn_u8 *)d_4)[(int64_t)v5];
t_10 = t_13;
break;
}
default: {
t_10 = 0;
break;
}
}
v6 = t_10;
int32_t t_14 = ((tn_u8 *)d_5)[(int64_t)v5];
if ((v6 != t_14)) {
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint8_t)v6 != v6, 0)) tn_panic(17, 16475226211, v6, 1);
((tn_u8 *)d_5)[t_15] = v6;
v4 = 1;
}
}
} else {
for (v5 = 0; v5 < t_2; v5++) {
uint8_t t_16 = (!v3);
if (t_16) {
int32_t t_17 = v2->len;
uint8_t t_18 = (v5 >= t_17);
if (!t_18) {
int64_t t_19 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 16475226208, t_19, l_3);
int32_t t_20 = ((tn_u8 *)d_3)[t_19];
t_18 = (t_20 != 2);
}
t_16 = t_18;
}
if (t_16) {
continue;
}
int32_t t_21;
int32_t t_22 = v1->len;
uint8_t t_23 = (v5 < t_22);
switch (t_23) {
case INT64_C(1):
{
int64_t t_24 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_4, 0)) tn_panic(1, 16475226209, t_24, l_4);
int32_t t_25 = ((tn_u8 *)d_4)[t_24];
t_21 = t_25;
break;
}
default: {
t_21 = 0;
break;
}
}
v6 = t_21;
int64_t t_26 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_5, 0)) tn_panic(1, 16475226210, t_26, l_5);
int32_t t_27 = ((tn_u8 *)d_5)[t_26];
if ((v6 != t_27)) {
int64_t t_28 = (int64_t)v5;
if (__builtin_expect((uint8_t)v6 != v6, 0)) tn_panic(17, 16475226211, v6, 1);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_5, 0)) tn_panic(1, 16475226211, t_28, l_5);
((tn_u8 *)d_5)[t_28] = v6;
v4 = 1;
}
}

}

return v4;
}
static void f_land_paint_field(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
int32_t v5;
int32_t v6;
float v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t t_1 = v2;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v4->len; void *d_3 = (void *)v4->p;
{
for (v5 = 0; v5 < t_1; v5++) {
int32_t t_4 = v1;
{
for (v6 = 0; v6 < t_4; v6++) {
v7 = (0.0f);
int32_t t_5 = (-1);
{
for (v8 = t_5; v8 < 2; v8++) {
int32_t t_6 = (-1);
{
for (v9 = t_6; v9 < 2; v9++) {
v10 = (v6 + v9);
v11 = (v5 + v8);
uint8_t t_7 = (v10 >= 0);
if (t_7) {
t_7 = (v11 >= 0);
}
uint8_t t_8 = t_7;
if (t_8) {
t_8 = (v10 < v1);
}
uint8_t t_9 = t_8;
if (t_9) {
t_9 = (v11 < v2);
}
uint8_t t_10 = t_9;
if (t_10) {
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v11, v1, &t_11), 0)) tn_panic(217, 16475226227, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, v10, &t_12), 0)) tn_panic(217, 16475226227, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_2, 0)) tn_panic(1, 16475226227, t_13, l_2);
int32_t t_14 = ((tn_u8 *)d_2)[t_13];
t_10 = (t_14 == v3);
}
if (t_10) {
int32_t t_15;
uint8_t t_16 = (v9 == 0);
switch (t_16) {
case INT64_C(1):
{
t_15 = 2;
break;
}
default: {
t_15 = 1;
break;
}
}
int32_t t_17;
uint8_t t_18 = (v8 == 0);
switch (t_18) {
case INT64_C(1):
{
t_17 = 2;
break;
}
default: {
t_17 = 1;
break;
}
}
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(t_15, t_17, &t_19), 0)) tn_panic(217, 16475226227, 0, 0);
v7 = (v7 + (((float)t_19) / (16.0f)));
}
}

}

}

}

int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(v5, v1, &t_20), 0)) tn_panic(217, 16475226230, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, v6, &t_21), 0)) tn_panic(217, 16475226230, 0, 0);
int64_t t_22 = (int64_t)t_21;
float t_23;
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(v5, v1, &t_24), 0)) tn_panic(217, 16475226230, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_24, v6, &t_25), 0)) tn_panic(217, 16475226230, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_2, 0)) tn_panic(1, 16475226230, t_26, l_2);
int32_t t_27 = ((tn_u8 *)d_2)[t_26];
uint8_t t_28 = (t_27 == v3);
switch (t_28) {
case INT64_C(1):
{
t_23 = (1.0f);
break;
}
default: {
t_23 = (0.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_3, 0)) tn_panic(1, 16475226230, t_22, l_3);
((float *)d_3)[t_22] = (((0.5f) * v7) + ((0.5f) * t_23));
}

}

}

}

}
static inline S_ivec4 f_fade_paint_field(tn_arr * v0, tn_arr * v1, float v2, int32_t v3, int32_t v4, tn_arr * v5) {
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
float v13;
int32_t v14;
v6 = v3;
v7 = v4;
v8 = (-1);
v9 = (-1);
int32_t t_1 = v4;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t l_4 = v5->len; void *d_4 = (void *)v5->p;
{
for (v10 = 0; v10 < t_1; v10++) {
int32_t t_5 = v3;
{
for (v11 = 0; v11 < t_5; v11++) {
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v10, v3, &t_6), 0)) tn_panic(217, 16475226243, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v11, &t_7), 0)) tn_panic(217, 16475226243, 0, 0);
v12 = t_7;
int64_t t_8 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_2, 0)) tn_panic(1, 16475226244, t_8, l_2);
float t_9 = ((float *)d_2)[t_8];
int64_t t_10 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 16475226244, t_10, l_3);
float t_11 = ((float *)d_3)[t_10];
int64_t t_12 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_2, 0)) tn_panic(1, 16475226244, t_12, l_2);
float t_13 = ((float *)d_2)[t_12];
float t_14 = tn_max_f32((t_11 - t_13), (- v2));
float t_15 = tn_min_f32(t_14, v2);
v13 = (t_9 + t_15);
int64_t t_16 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_2, 0)) tn_panic(1, 16475226245, t_16, l_2);
((float *)d_2)[t_16] = v13;
float t_17 = tn_max_f32((v13 * (255.0f)), (0.0f));
float t_18 = tn_min_f32(t_17, (255.0f));
int32_t t_19 = tn_f2i32((t_18 + (0.5f)));
v14 = t_19;
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(v12, 4, &t_20), 0)) tn_panic(217, 16475226247, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 3, &t_21), 0)) tn_panic(217, 16475226247, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_4, 0)) tn_panic(1, 16475226247, t_22, l_4);
int32_t t_23 = ((tn_u8 *)d_4)[t_22];
if ((v14 == t_23)) {
continue;
}
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(v12, 4, &t_24), 0)) tn_panic(217, 16475226248, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_24, 3, &t_25), 0)) tn_panic(217, 16475226248, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint8_t)v14 != v14, 0)) tn_panic(17, 16475226248, v14, 1);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_4, 0)) tn_panic(1, 16475226248, t_26, l_4);
((tn_u8 *)d_4)[t_26] = v14;
int32_t t_27 = v11 < v6 ? v11 : v6;
v6 = t_27;
int32_t t_28 = v10 < v7 ? v10 : v7;
v7 = t_28;
int32_t t_29 = v11 > v8 ? v11 : v8;
v8 = t_29;
int32_t t_30 = v10 > v9 ? v10 : v9;
v9 = t_30;
}

}

}

}

S_ivec4 t_31 = f_shader_new_ivec4_int_int_int_int(v6, v7, v8, v9);
return t_31;
}
static inline uint64_t f_ground_mark_paint_field(tn_arr * v0, tn_arr * v1, uint8_t v2) {
uint64_t v3;
int32_t v4;
v3 = UINT64_C(14695981039346656037);
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_2; v4++) {
int32_t t_5 = ((tn_u8 *)d_3)[(int64_t)v4];
int64_t t_6;
uint8_t t_7 = v2;
if (!t_7) {
int32_t t_8 = v1->len;
uint8_t t_9 = (v4 < t_8);
if (t_9) {
int32_t t_10 = ((tn_u8 *)d_4)[(int64_t)v4];
t_9 = (t_10 > 0);
}
t_7 = t_9;
}
uint8_t t_11 = t_7;
switch (t_11) {
case INT64_C(1):
{
t_6 = INT64_C(256);
break;
}
default: {
t_6 = INT64_C(0);
break;
}
}
uint64_t t_12 = f__mark_paint_field(v3, (((int64_t)((int64_t)t_5)) | t_6));
v3 = t_12;
}
} else {
for (v4 = 0; v4 < t_2; v4++) {
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 16475226261, t_13, l_3);
int32_t t_14 = ((tn_u8 *)d_3)[t_13];
int64_t t_15;
uint8_t t_16 = v2;
if (!t_16) {
int32_t t_17 = v1->len;
uint8_t t_18 = (v4 < t_17);
if (t_18) {
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_4, 0)) tn_panic(1, 16475226261, t_19, l_4);
int32_t t_20 = ((tn_u8 *)d_4)[t_19];
t_18 = (t_20 > 0);
}
t_16 = t_18;
}
uint8_t t_21 = t_16;
switch (t_21) {
case INT64_C(1):
{
t_15 = INT64_C(256);
break;
}
default: {
t_15 = INT64_C(0);
break;
}
}
uint64_t t_22 = f__mark_paint_field(v3, (((int64_t)((int64_t)t_14)) | t_15));
v3 = t_22;
}

}

return v3;
}
static inline S_ivec4 f_shader_new_ivec4_int_int_int_int(int32_t v0, int32_t v1, int32_t v2, int32_t v3) {
return ((S_ivec4){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3 });
}
typedef struct ivec4 { int32_t x; int32_t y; int32_t z; int32_t w; } ivec4; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ivec4) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ivec4) == 4);
FL_STATIC_ASSERT(offsetof(ivec4, x) == 0);
FL_STATIC_ASSERT(offsetof(ivec4, y) == 4);
FL_STATIC_ASSERT(offsetof(ivec4, z) == 8);
FL_STATIC_ASSERT(offsetof(ivec4, w) == 12);
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
void nemi_fdg_paint_cells(fl_arr_u8 numbers, fl_arr_u8 palette, int32_t across, int32_t down, int32_t fine, fl_arr_u8 a5);
uint64_t nemi_fdg_paint_shore_mark(fl_arr_u8 picture, int32_t sea);
void nemi_fdg_paint_shore(fl_arr_u8 picture, int32_t sea, int32_t w, int32_t h, fl_arr_u8 a4);
bool nemi_fdg_paint_known(fl_arr_u8 memory, fl_arr_u8 owners, fl_arr_u8 sight, bool all);
void nemi_fdg_paint_land(fl_arr_u8 memory, int32_t w, int32_t h, int32_t owner, fl_arr_f32 target);
ivec4 nemi_fdg_paint_fade(fl_arr_f32 value, fl_arr_f32 target, float most, int32_t w, int32_t h, fl_arr_u8 picture);
uint64_t nemi_fdg_paint_ground_mark(fl_arr_u8 kinds, fl_arr_u8 sight, bool all);
static inline ivec4 fl_out_ivec4(S_ivec4 v) { ivec4 r; memcpy(&r, &v, sizeof r); return r; }
__attribute__((visibility("default"))) void nemi_fdg_paint_cells(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, fl_arr_u8 fl_a5) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a5.ptr, fl_a5.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s5 = { (tn_len)fl_a5.len, (tn_len)fl_a5.len, (void *)fl_a5.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_cells_view_paint(&s0, &s1, (int32_t)(fl_a2), (int32_t)(fl_a3), (int32_t)(fl_a4), &s5);
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return;
		}
		tn_guard = b.before;
		tn_lib_stopped();
		return;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		f_cells_view_paint(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) uint64_t nemi_fdg_paint_shore_mark(fl_arr_u8 fl_a0, int32_t fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint64_t x = f_shore_mark_view_paint(&s0, (int32_t)(fl_a1));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return (uint64_t)(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		uint64_t none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		uint64_t x = f_shore_mark_view_paint(q0, q1);
		tn_lib_ok();
		uint64_t r = (uint64_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	uint64_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_paint_shore(fl_arr_u8 fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3, fl_arr_u8 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		f_shore_view_paint(q0, q1, q2, q3, q4);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_paint_known(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1, fl_arr_u8 fl_a2, bool fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_known_view_paint(&s0, &s1, &s2, (uint8_t)((fl_a3) != 0));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return ((x) != 0);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		bool none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		uint8_t x = f_known_view_paint(q0, q1, q2, q3);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_paint_land(fl_arr_u8 fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3, fl_arr_f32 fl_a4) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a4.ptr, fl_a4.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s4 = { (tn_len)fl_a4.len, (tn_len)fl_a4.len, (void *)fl_a4.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_land_view_paint(&s0, (int32_t)(fl_a1), (int32_t)(fl_a2), (int32_t)(fl_a3), &s4);
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return;
		}
		tn_guard = b.before;
		tn_lib_stopped();
		return;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		f_land_view_paint(q0, q1, q2, q3, q4);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) ivec4 nemi_fdg_paint_fade(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, float fl_a2, int32_t fl_a3, int32_t fl_a4, fl_arr_u8 fl_a5) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a5.ptr, fl_a5.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s5 = { (tn_len)fl_a5.len, (tn_len)fl_a5.len, (void *)fl_a5.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			S_ivec4 x = f_fade_view_paint(&s0, &s1, (float)(fl_a2), (int32_t)(fl_a3), (int32_t)(fl_a4), &s5);
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return fl_out_ivec4(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		ivec4 none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q2 = (float)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		S_ivec4 x = f_fade_view_paint(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		ivec4 r = fl_out_ivec4(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	ivec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) uint64_t nemi_fdg_paint_ground_mark(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1, bool fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint64_t x = f_ground_mark_view_paint(&s0, &s1, (uint8_t)((fl_a2) != 0));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return (uint64_t)(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		uint64_t none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		uint64_t x = f_ground_mark_view_paint(q0, q1, q2);
		tn_lib_ok();
		uint64_t r = (uint64_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	uint64_t r;
	memset(&r, 0, sizeof r);
	return r;
}
