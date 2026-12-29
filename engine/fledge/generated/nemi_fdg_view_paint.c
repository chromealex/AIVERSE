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
extern int64_t x_lroundf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "lroundf");
static void f_cells_view_paint(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5);
static inline uint64_t f_shore_mark_view_paint(tn_arr * v0, int32_t v1);
static void f_shore_view_paint(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static inline uint8_t f_known_view_paint(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3);
static void f_land_view_paint(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static inline S_ivec4 f_fade_view_paint(tn_arr * v0, tn_arr * v1, float v2, int32_t v3, int32_t v4, tn_arr * v5);
static inline uint64_t f_ground_mark_view_paint(tn_arr * v0, tn_arr * v1, uint8_t v2);
static inline int64_t f_lroundf_paint_field(float v0);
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
static inline int64_t f_lroundf_paint_field(float v0) { return x_lroundf(v0); }
static inline uint64_t f__mark_paint_field(uint64_t v0, int64_t v1) {
return ((v0 ^ ((uint64_t)v1)) * ((uint64_t)UINT64_C(1099511628211)));
}
static void f_cells_paint_field(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5) {
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v2, v4, &t_1), 0)) tn_panic(217, 66974646287, 0, 0);
v6 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(v3, v4, &t_2), 0)) tn_panic(217, 66974646288, 0, 0);
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t l_5 = v5->len; void *d_5 = (void *)v5->p;
int64_t l_6 = v1->len; void *d_6 = (void *)v1->p;
{
for (v7 = 0; v7 < t_3; v7++) { 
int32_t t_7 = v6;
{
for (v8 = 0; v8 < t_7; v8++) { 
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 66974646290, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow((v7 / v4), v2, &t_8), 0)) tn_panic(217, 66974646290, 0, 0);
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 66974646290, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, (v8 / v4), &t_9), 0)) tn_panic(217, 66974646290, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_4, 0)) tn_panic(1, 66974646290, t_10, l_4);
int32_t t_11 = ((tn_u8 *)d_4)[t_10];
v9 = t_11;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v7, v6, &t_12), 0)) tn_panic(217, 66974646291, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, v8, &t_13), 0)) tn_panic(217, 66974646291, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(t_13, 4, &t_14), 0)) tn_panic(217, 66974646291, 0, 0);
v10 = t_14;
int64_t t_15 = (int64_t)v10;
int64_t t_16 = ((int64_t)v9 * (int64_t)4);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_6, 0)) tn_panic(1, 66974646292, t_16, l_6);
int32_t t_17 = ((tn_u8 *)d_6)[t_16];
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_5, 0)) tn_panic(1, 66974646292, t_15, l_5);
((tn_u8 *)d_5)[t_15] = t_17;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_18), 0)) tn_panic(217, 66974646293, 0, 0);
int64_t t_19 = (int64_t)t_18;
int64_t t_20 = (((int64_t)v9 * (int64_t)4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_6, 0)) tn_panic(1, 66974646293, t_20, l_6);
int32_t t_21 = ((tn_u8 *)d_6)[t_20];
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_5, 0)) tn_panic(1, 66974646293, t_19, l_5);
((tn_u8 *)d_5)[t_19] = t_21;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v10, 2, &t_22), 0)) tn_panic(217, 66974646294, 0, 0);
int64_t t_23 = (int64_t)t_22;
int64_t t_24 = (((int64_t)v9 * (int64_t)4) + (int64_t)2);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_6, 0)) tn_panic(1, 66974646294, t_24, l_6);
int32_t t_25 = ((tn_u8 *)d_6)[t_24];
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_5, 0)) tn_panic(1, 66974646294, t_23, l_5);
((tn_u8 *)d_5)[t_23] = t_25;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v10, 3, &t_26), 0)) tn_panic(217, 66974646295, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_5, 0)) tn_panic(1, 66974646295, t_27, l_5);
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
if (__builtin_expect_with_probability(tn_fits(t_6, (int64_t)(0) * 4, ((int64_t)(t_2) - 1) * 4 + 1, l_3), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_3, 0)) tn_panic(1, 66974646303, t_12, l_3);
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
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v2, v3, &t_1), 0)) tn_panic(217, 66974646309, 0, 0);
v5 = t_1;
tn_arr * t_2 = tn_arr_fill(v5, &(uint8_t){ 0 }, 1, 66974646310);
v6 = t_2;
int32_t t_3 = v5;
int64_t l_4 = v6->len; void *d_4 = (void *)v6->p;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
int64_t t_6 = INT64_C(0) * 4;
int64_t t_7 = 3;
int64_t t_8 = t_6 + t_7;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4) && tn_fits_int(t_6, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits_int(t_8, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits(t_8, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1, l_5), 1, 1.0)) {
for (v7 = 0; v7 < t_3; v7++) { 
int64_t t_9 = (int64_t)v7;
int32_t t_10 = ((tn_u8 *)d_5)[(((int64_t)v7 * (int64_t)4) + (int64_t)3)];
((tn_u8 *)d_4)[t_9] = (t_10 == v1);
}
} else {
for (v7 = 0; v7 < t_3; v7++) { 
int64_t t_11 = (int64_t)v7;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v7, 4, &t_12), 0)) tn_panic(217, 66974646311, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 3, &t_13), 0)) tn_panic(217, 66974646311, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_5, 0)) tn_panic(1, 66974646311, t_14, l_5);
int32_t t_15 = ((tn_u8 *)d_5)[t_14];
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 66974646311, t_11, l_4);
((tn_u8 *)d_4)[t_11] = (t_15 == v1);
}

}

tn_arr * t_16 = tn_arr_fill(v5, &(float){ (32.0f) }, 4, 66974646312);
v8 = t_16;
int32_t t_17 = v3;
int64_t l_18 = v6->len; void *d_18 = (void *)v6->p;
int64_t l_19 = v8->len; void *d_19 = (void *)v8->p;
{
for (v9 = 0; v9 < t_17; v9++) { 
int32_t t_20 = v2;
{
for (v10 = 0; v10 < t_20; v10++) { 
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(v9, v2, &t_21), 0)) tn_panic(217, 66974646315, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, v10, &t_22), 0)) tn_panic(217, 66974646315, 0, 0);
v11 = t_22;
int64_t t_23 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_18, 0)) tn_panic(1, 66974646316, t_23, l_18);
uint8_t t_24 = ((tn_u8 *)d_18)[t_23];
v12 = t_24;
uint8_t t_25 = (v10 > 0);
if (t_25) {
int32_t t_26; if (__builtin_expect(__builtin_sub_overflow(v11, 1, &t_26), 0)) tn_panic(217, 66974646317, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_18, 0)) tn_panic(1, 66974646317, t_27, l_18);
uint8_t t_28 = ((tn_u8 *)d_18)[t_27];
t_25 = (t_28 != v12);
}
uint8_t t_29 = t_25;
if (!t_29) {
uint8_t t_30 = ((v10 + 1) < v2);
if (t_30) {
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_31), 0)) tn_panic(217, 66974646317, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_18, 0)) tn_panic(1, 66974646317, t_32, l_18);
uint8_t t_33 = ((tn_u8 *)d_18)[t_32];
t_30 = (t_33 != v12);
}
t_29 = t_30;
}
uint8_t t_34 = t_29;
if (!t_34) {
uint8_t t_35 = (v9 > 0);
if (t_35) {
int32_t t_36; if (__builtin_expect(__builtin_sub_overflow(v11, v2, &t_36), 0)) tn_panic(217, 66974646317, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_18, 0)) tn_panic(1, 66974646317, t_37, l_18);
uint8_t t_38 = ((tn_u8 *)d_18)[t_37];
t_35 = (t_38 != v12);
}
t_34 = t_35;
}
uint8_t t_39 = t_34;
if (!t_39) {
uint8_t t_40 = ((v9 + 1) < v3);
if (t_40) {
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v11, v2, &t_41), 0)) tn_panic(217, 66974646317, 0, 0);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_18, 0)) tn_panic(1, 66974646317, t_42, l_18);
uint8_t t_43 = ((tn_u8 *)d_18)[t_42];
t_40 = (t_43 != v12);
}
t_39 = t_40;
}
if (t_39) {
int64_t t_44 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_19, 0)) tn_panic(1, 66974646317, t_44, l_19);
((float *)d_19)[t_44] = (0.5f);
}
}

}

}

}

int32_t t_45 = v3;
{
for (v13 = 0; v13 < t_45; v13++) { 
int32_t t_46 = v2;
{
for (v14 = 0; v14 < t_46; v14++) { 
f__nearer_paint_field(v8, v2, v3, v14, v13, 1);
}

}

}

}

int32_t t_47 = v3;
{
for (v15 = 0; v15 < t_47; v15++) { 
int32_t t_48 = v2;
{
for (v16 = 0; v16 < t_48; v16++) { 
int32_t t_49; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_49), 0)) tn_panic(217, 66974646321, 0, 0);
int32_t t_50; if (__builtin_expect(__builtin_sub_overflow(t_49, v16, &t_50), 0)) tn_panic(217, 66974646321, 0, 0);
int32_t t_51; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_51), 0)) tn_panic(217, 66974646321, 0, 0);
int32_t t_52; if (__builtin_expect(__builtin_sub_overflow(t_51, v15, &t_52), 0)) tn_panic(217, 66974646321, 0, 0);
f__nearer_paint_field(v8, v2, v3, t_50, t_52, (-1));
}

}

}

}

int32_t t_53 = v5;
int64_t l_54 = v6->len; void *d_54 = (void *)v6->p;
int64_t l_55 = v8->len; void *d_55 = (void *)v8->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_53, l_54) && tn_fits(INT64_C(0), 0, t_53, l_55), 1, 1.0)) {
for (v17 = 0; v17 < t_53; v17++) { 
uint8_t t_56 = ((tn_u8 *)d_54)[(int64_t)v17];
if ((!t_56)) {
int64_t t_57 = (int64_t)v17;
float t_58 = ((float *)d_55)[(int64_t)v17];
((float *)d_55)[t_57] = (- t_58);
}
}
} else {
for (v17 = 0; v17 < t_53; v17++) { 
int64_t t_59 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_54, 0)) tn_panic(1, 66974646322, t_59, l_54);
uint8_t t_60 = ((tn_u8 *)d_54)[t_59];
if ((!t_60)) {
int64_t t_61 = (int64_t)v17;
int64_t t_62 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_55, 0)) tn_panic(1, 66974646322, t_62, l_55);
float t_63 = ((float *)d_55)[t_62];
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_55, 0)) tn_panic(1, 66974646322, t_61, l_55);
((float *)d_55)[t_61] = (- t_63);
}
}

}

int32_t t_64 = v3;
int64_t l_65 = v8->len; void *d_65 = (void *)v8->p;
int64_t l_66 = v4->len; void *d_66 = (void *)v4->p;
{
for (v18 = 0; v18 < t_64; v18++) { 
int32_t t_67 = (v18 - 1);
int32_t t_68 = 0 > t_67 ? 0 : t_67;
int32_t t_69; if (__builtin_expect(__builtin_mul_overflow(t_68, v2, &t_69), 0)) tn_panic(217, 66974646324, 0, 0);
v19 = t_69;
int32_t t_70; if (__builtin_expect(__builtin_mul_overflow(v18, v2, &t_70), 0)) tn_panic(217, 66974646325, 0, 0);
v20 = t_70;
int32_t t_71; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_71), 0)) tn_panic(217, 66974646326, 0, 0);
int32_t t_72 = (v18 + 1);
int32_t t_73 = t_71 < t_72 ? t_71 : t_72;
int32_t t_74; if (__builtin_expect(__builtin_mul_overflow(t_73, v2, &t_74), 0)) tn_panic(217, 66974646326, 0, 0);
v21 = t_74;
int32_t t_75 = v2;
int64_t t_76 = v19;
int64_t t_77 = INT64_C(0) + t_76;
int64_t t_78 = v20;
int64_t t_79 = INT64_C(0) + t_78;
int64_t t_80 = v21;
int64_t t_81 = INT64_C(0) + t_80;
if (__builtin_expect_with_probability(tn_fits_int(t_77, 0, t_75) && tn_fits(t_77, 0, t_75, l_65) && tn_fits_int(t_79, 0, t_75) && tn_fits(t_79, 0, t_75, l_65) && tn_fits_int(t_81, 0, t_75) && tn_fits(t_81, 0, t_75, l_65), 1, 1.0)) {
for (v22 = 0; v22 < t_75; v22++) { 
int32_t t_82 = (v22 - 1);
int32_t t_83 = 0 > t_82 ? 0 : t_82;
v23 = t_83;
int32_t t_84; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_84), 0)) tn_panic(217, 66974646329, 0, 0);
int32_t t_85 = (v22 + 1);
int32_t t_86 = t_84 < t_85 ? t_84 : t_85;
v24 = t_86;
int32_t t_87; if (__builtin_expect(__builtin_add_overflow(v19, v23, &t_87), 0)) tn_panic(217, 66974646331, 0, 0);
int64_t t_88 = (int64_t)t_87;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646331, t_88, l_65);
float t_89 = ((float *)d_65)[t_88];
v25 = ((t_89 * (1.0f)) / (16.0f));
float t_90 = ((float *)d_65)[((int64_t)v19 + (int64_t)v22)];
v25 = (v25 + ((t_90 * (2.0f)) / (16.0f)));
int32_t t_91; if (__builtin_expect(__builtin_add_overflow(v19, v24, &t_91), 0)) tn_panic(217, 66974646333, 0, 0);
int64_t t_92 = (int64_t)t_91;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646333, t_92, l_65);
float t_93 = ((float *)d_65)[t_92];
v25 = (v25 + ((t_93 * (1.0f)) / (16.0f)));
int32_t t_94; if (__builtin_expect(__builtin_add_overflow(v20, v23, &t_94), 0)) tn_panic(217, 66974646334, 0, 0);
int64_t t_95 = (int64_t)t_94;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646334, t_95, l_65);
float t_96 = ((float *)d_65)[t_95];
v25 = (v25 + ((t_96 * (2.0f)) / (16.0f)));
float t_97 = ((float *)d_65)[((int64_t)v20 + (int64_t)v22)];
v25 = (v25 + ((t_97 * (4.0f)) / (16.0f)));
int32_t t_98; if (__builtin_expect(__builtin_add_overflow(v20, v24, &t_98), 0)) tn_panic(217, 66974646336, 0, 0);
int64_t t_99 = (int64_t)t_98;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646336, t_99, l_65);
float t_100 = ((float *)d_65)[t_99];
v25 = (v25 + ((t_100 * (2.0f)) / (16.0f)));
int32_t t_101; if (__builtin_expect(__builtin_add_overflow(v21, v23, &t_101), 0)) tn_panic(217, 66974646337, 0, 0);
int64_t t_102 = (int64_t)t_101;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646337, t_102, l_65);
float t_103 = ((float *)d_65)[t_102];
v25 = (v25 + ((t_103 * (1.0f)) / (16.0f)));
float t_104 = ((float *)d_65)[((int64_t)v21 + (int64_t)v22)];
v25 = (v25 + ((t_104 * (2.0f)) / (16.0f)));
int32_t t_105; if (__builtin_expect(__builtin_add_overflow(v21, v24, &t_105), 0)) tn_panic(217, 66974646339, 0, 0);
int64_t t_106 = (int64_t)t_105;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646339, t_106, l_65);
float t_107 = ((float *)d_65)[t_106];
v25 = (v25 + ((t_107 * (1.0f)) / (16.0f)));
float t_108 = tn_max_f32(((0.5f) + (v25 / (64.0f))), (0.0f));
float t_109 = tn_min_f32(t_108, (1.0f));
int64_t t_110 = f_lroundf_paint_field((t_109 * (255.0f)));
if (__builtin_expect((int32_t)t_110 != t_110, 0)) tn_panic(17, 66974646340, t_110, 4);
v26 = ((int32_t)t_110);
int32_t t_111; if (__builtin_expect(__builtin_add_overflow(v20, v22, &t_111), 0)) tn_panic(217, 66974646341, 0, 0);
int32_t t_112; if (__builtin_expect(__builtin_mul_overflow(t_111, 4, &t_112), 0)) tn_panic(217, 66974646341, 0, 0);
v27 = t_112;
int64_t t_113 = (int64_t)v27;
if (__builtin_expect((uint8_t)v26 != v26, 0)) tn_panic(17, 66974646342, v26, 1);
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)l_66, 0)) tn_panic(1, 66974646342, t_113, l_66);
((tn_u8 *)d_66)[t_113] = v26;
int32_t t_114; if (__builtin_expect(__builtin_add_overflow(v27, 1, &t_114), 0)) tn_panic(217, 66974646343, 0, 0);
int64_t t_115 = (int64_t)t_114;
if (__builtin_expect((uint8_t)v26 != v26, 0)) tn_panic(17, 66974646343, v26, 1);
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)l_66, 0)) tn_panic(1, 66974646343, t_115, l_66);
((tn_u8 *)d_66)[t_115] = v26;
int32_t t_116; if (__builtin_expect(__builtin_add_overflow(v27, 2, &t_116), 0)) tn_panic(217, 66974646344, 0, 0);
int64_t t_117 = (int64_t)t_116;
if (__builtin_expect((uint8_t)v26 != v26, 0)) tn_panic(17, 66974646344, v26, 1);
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)l_66, 0)) tn_panic(1, 66974646344, t_117, l_66);
((tn_u8 *)d_66)[t_117] = v26;
int32_t t_118; if (__builtin_expect(__builtin_add_overflow(v27, 3, &t_118), 0)) tn_panic(217, 66974646345, 0, 0);
int64_t t_119 = (int64_t)t_118;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)l_66, 0)) tn_panic(1, 66974646345, t_119, l_66);
((tn_u8 *)d_66)[t_119] = 255;
}
} else {
for (v22 = 0; v22 < t_75; v22++) { 
int32_t t_120 = (v22 - 1);
int32_t t_121 = 0 > t_120 ? 0 : t_120;
v23 = t_121;
int32_t t_122; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_122), 0)) tn_panic(217, 66974646329, 0, 0);
int32_t t_123 = (v22 + 1);
int32_t t_124 = t_122 < t_123 ? t_122 : t_123;
v24 = t_124;
int32_t t_125; if (__builtin_expect(__builtin_add_overflow(v19, v23, &t_125), 0)) tn_panic(217, 66974646331, 0, 0);
int64_t t_126 = (int64_t)t_125;
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646331, t_126, l_65);
float t_127 = ((float *)d_65)[t_126];
v25 = ((t_127 * (1.0f)) / (16.0f));
int32_t t_128; if (__builtin_expect(__builtin_add_overflow(v19, v22, &t_128), 0)) tn_panic(217, 66974646332, 0, 0);
int64_t t_129 = (int64_t)t_128;
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646332, t_129, l_65);
float t_130 = ((float *)d_65)[t_129];
v25 = (v25 + ((t_130 * (2.0f)) / (16.0f)));
int32_t t_131; if (__builtin_expect(__builtin_add_overflow(v19, v24, &t_131), 0)) tn_panic(217, 66974646333, 0, 0);
int64_t t_132 = (int64_t)t_131;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646333, t_132, l_65);
float t_133 = ((float *)d_65)[t_132];
v25 = (v25 + ((t_133 * (1.0f)) / (16.0f)));
int32_t t_134; if (__builtin_expect(__builtin_add_overflow(v20, v23, &t_134), 0)) tn_panic(217, 66974646334, 0, 0);
int64_t t_135 = (int64_t)t_134;
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646334, t_135, l_65);
float t_136 = ((float *)d_65)[t_135];
v25 = (v25 + ((t_136 * (2.0f)) / (16.0f)));
int32_t t_137; if (__builtin_expect(__builtin_add_overflow(v20, v22, &t_137), 0)) tn_panic(217, 66974646335, 0, 0);
int64_t t_138 = (int64_t)t_137;
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646335, t_138, l_65);
float t_139 = ((float *)d_65)[t_138];
v25 = (v25 + ((t_139 * (4.0f)) / (16.0f)));
int32_t t_140; if (__builtin_expect(__builtin_add_overflow(v20, v24, &t_140), 0)) tn_panic(217, 66974646336, 0, 0);
int64_t t_141 = (int64_t)t_140;
if (__builtin_expect((uint64_t)t_141 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646336, t_141, l_65);
float t_142 = ((float *)d_65)[t_141];
v25 = (v25 + ((t_142 * (2.0f)) / (16.0f)));
int32_t t_143; if (__builtin_expect(__builtin_add_overflow(v21, v23, &t_143), 0)) tn_panic(217, 66974646337, 0, 0);
int64_t t_144 = (int64_t)t_143;
if (__builtin_expect((uint64_t)t_144 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646337, t_144, l_65);
float t_145 = ((float *)d_65)[t_144];
v25 = (v25 + ((t_145 * (1.0f)) / (16.0f)));
int32_t t_146; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t_146), 0)) tn_panic(217, 66974646338, 0, 0);
int64_t t_147 = (int64_t)t_146;
if (__builtin_expect((uint64_t)t_147 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646338, t_147, l_65);
float t_148 = ((float *)d_65)[t_147];
v25 = (v25 + ((t_148 * (2.0f)) / (16.0f)));
int32_t t_149; if (__builtin_expect(__builtin_add_overflow(v21, v24, &t_149), 0)) tn_panic(217, 66974646339, 0, 0);
int64_t t_150 = (int64_t)t_149;
if (__builtin_expect((uint64_t)t_150 >= (uint64_t)l_65, 0)) tn_panic(1, 66974646339, t_150, l_65);
float t_151 = ((float *)d_65)[t_150];
v25 = (v25 + ((t_151 * (1.0f)) / (16.0f)));
float t_152 = tn_max_f32(((0.5f) + (v25 / (64.0f))), (0.0f));
float t_153 = tn_min_f32(t_152, (1.0f));
int64_t t_154 = f_lroundf_paint_field((t_153 * (255.0f)));
if (__builtin_expect((int32_t)t_154 != t_154, 0)) tn_panic(17, 66974646340, t_154, 4);
v26 = ((int32_t)t_154);
int32_t t_155; if (__builtin_expect(__builtin_add_overflow(v20, v22, &t_155), 0)) tn_panic(217, 66974646341, 0, 0);
int32_t t_156; if (__builtin_expect(__builtin_mul_overflow(t_155, 4, &t_156), 0)) tn_panic(217, 66974646341, 0, 0);
v27 = t_156;
int64_t t_157 = (int64_t)v27;
if (__builtin_expect((uint8_t)v26 != v26, 0)) tn_panic(17, 66974646342, v26, 1);
if (__builtin_expect((uint64_t)t_157 >= (uint64_t)l_66, 0)) tn_panic(1, 66974646342, t_157, l_66);
((tn_u8 *)d_66)[t_157] = v26;
int32_t t_158; if (__builtin_expect(__builtin_add_overflow(v27, 1, &t_158), 0)) tn_panic(217, 66974646343, 0, 0);
int64_t t_159 = (int64_t)t_158;
if (__builtin_expect((uint8_t)v26 != v26, 0)) tn_panic(17, 66974646343, v26, 1);
if (__builtin_expect((uint64_t)t_159 >= (uint64_t)l_66, 0)) tn_panic(1, 66974646343, t_159, l_66);
((tn_u8 *)d_66)[t_159] = v26;
int32_t t_160; if (__builtin_expect(__builtin_add_overflow(v27, 2, &t_160), 0)) tn_panic(217, 66974646344, 0, 0);
int64_t t_161 = (int64_t)t_160;
if (__builtin_expect((uint8_t)v26 != v26, 0)) tn_panic(17, 66974646344, v26, 1);
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)l_66, 0)) tn_panic(1, 66974646344, t_161, l_66);
((tn_u8 *)d_66)[t_161] = v26;
int32_t t_162; if (__builtin_expect(__builtin_add_overflow(v27, 3, &t_162), 0)) tn_panic(217, 66974646345, 0, 0);
int64_t t_163 = (int64_t)t_162;
if (__builtin_expect((uint64_t)t_163 >= (uint64_t)l_66, 0)) tn_panic(1, 66974646345, t_163, l_66);
((tn_u8 *)d_66)[t_163] = 255;
}

}

}

}

tn_release(mark);
}
static void f__nearer_paint_field(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
int32_t v6;
float v7;
int32_t v8;
int32_t v9;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v4, v1, &t_1), 0)) tn_panic(217, 66974646351, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, v3, &t_2), 0)) tn_panic(217, 66974646351, 0, 0);
v6 = t_2;
int64_t t_3 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 66974646352, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
v7 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v3, v5, &t_5), 0)) tn_panic(217, 66974646353, 0, 0);
v8 = t_5;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(v4, v5, &t_6), 0)) tn_panic(217, 66974646354, 0, 0);
v9 = t_6;
uint8_t t_7 = (v8 >= 0);
if (t_7) {
t_7 = (v8 < v1);
}
if (t_7) {
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v4, v1, &t_8), 0)) tn_panic(217, 66974646355, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, v8, &t_9), 0)) tn_panic(217, 66974646355, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 66974646355, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
float t_12 = tn_min_f32(v7, (t_11 + (1.0f)));
v7 = t_12;
}
uint8_t t_13 = (v9 >= 0);
if (t_13) {
t_13 = (v9 < v2);
}
if (t_13) {
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(v9, v1, &t_14), 0)) tn_panic(217, 66974646357, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, v3, &t_15), 0)) tn_panic(217, 66974646357, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 66974646357, t_16, v0->len);
float t_17 = ((float *)v0->p)[t_16];
float t_18 = tn_min_f32(v7, (t_17 + (1.0f)));
v7 = t_18;
if ((v3 > 0)) {
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v9, v1, &t_19), 0)) tn_panic(217, 66974646358, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, v3, &t_20), 0)) tn_panic(217, 66974646358, 0, 0);
int64_t t_21 = ((int64_t)t_20 - (int64_t)1);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 66974646358, t_21, v0->len);
float t_22 = ((float *)v0->p)[t_21];
float t_23 = tn_min_f32(v7, (t_22 + (1.414214f)));
v7 = t_23;
}
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_24), 0)) tn_panic(217, 66974646359, 0, 0);
if ((t_24 < v1)) {
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(v9, v1, &t_25), 0)) tn_panic(217, 66974646359, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, v3, &t_26), 0)) tn_panic(217, 66974646359, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, 1, &t_27), 0)) tn_panic(217, 66974646359, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v0->len, 0)) tn_panic(1, 66974646359, t_28, v0->len);
float t_29 = ((float *)v0->p)[t_28];
float t_30 = tn_min_f32(v7, (t_29 + (1.414214f)));
v7 = t_30;
}
}
int64_t t_31 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v0->len, 0)) tn_panic(1, 66974646361, t_31, v0->len);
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
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4) && tn_fits(INT64_C(0), 0, t_2, l_5), 1, 1.0)) {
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
if (__builtin_expect((uint8_t)v6 != v6, 0)) tn_panic(17, 66974646371, v6, 1);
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
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 66974646368, t_19, l_3);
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
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_4, 0)) tn_panic(1, 66974646369, t_24, l_4);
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
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_5, 0)) tn_panic(1, 66974646370, t_26, l_5);
int32_t t_27 = ((tn_u8 *)d_5)[t_26];
if ((v6 != t_27)) {
int64_t t_28 = (int64_t)v5;
if (__builtin_expect((uint8_t)v6 != v6, 0)) tn_panic(17, 66974646371, v6, 1);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_5, 0)) tn_panic(1, 66974646371, t_28, l_5);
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
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v11, v1, &t_11), 0)) tn_panic(217, 66974646387, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, v10, &t_12), 0)) tn_panic(217, 66974646387, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_2, 0)) tn_panic(1, 66974646387, t_13, l_2);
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
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(t_15, t_17, &t_19), 0)) tn_panic(217, 66974646387, 0, 0);
v7 = (v7 + (((float)t_19) / (16.0f)));
}
}

}

}

}

int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(v5, v1, &t_20), 0)) tn_panic(217, 66974646390, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, v6, &t_21), 0)) tn_panic(217, 66974646390, 0, 0);
int64_t t_22 = (int64_t)t_21;
float t_23;
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(v5, v1, &t_24), 0)) tn_panic(217, 66974646390, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_24, v6, &t_25), 0)) tn_panic(217, 66974646390, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_2, 0)) tn_panic(1, 66974646390, t_26, l_2);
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
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_3, 0)) tn_panic(1, 66974646390, t_22, l_3);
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
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v10, v3, &t_6), 0)) tn_panic(217, 66974646403, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v11, &t_7), 0)) tn_panic(217, 66974646403, 0, 0);
v12 = t_7;
int64_t t_8 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_2, 0)) tn_panic(1, 66974646404, t_8, l_2);
float t_9 = ((float *)d_2)[t_8];
int64_t t_10 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 66974646404, t_10, l_3);
float t_11 = ((float *)d_3)[t_10];
int64_t t_12 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_2, 0)) tn_panic(1, 66974646404, t_12, l_2);
float t_13 = ((float *)d_2)[t_12];
float t_14 = tn_max_f32((t_11 - t_13), (- v2));
float t_15 = tn_min_f32(t_14, v2);
v13 = (t_9 + t_15);
int64_t t_16 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_2, 0)) tn_panic(1, 66974646405, t_16, l_2);
((float *)d_2)[t_16] = v13;
float t_17 = tn_max_f32((v13 * (255.0f)), (0.0f));
float t_18 = tn_min_f32(t_17, (255.0f));
int32_t t_19 = tn_f2i32((t_18 + (0.5f)));
v14 = t_19;
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(v12, 4, &t_20), 0)) tn_panic(217, 66974646407, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 3, &t_21), 0)) tn_panic(217, 66974646407, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_4, 0)) tn_panic(1, 66974646407, t_22, l_4);
int32_t t_23 = ((tn_u8 *)d_4)[t_22];
if ((v14 == t_23)) {
continue;
}
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(v12, 4, &t_24), 0)) tn_panic(217, 66974646408, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_24, 3, &t_25), 0)) tn_panic(217, 66974646408, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint8_t)v14 != v14, 0)) tn_panic(17, 66974646408, v14, 1);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_4, 0)) tn_panic(1, 66974646408, t_26, l_4);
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
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 66974646421, t_13, l_3);
int32_t t_14 = ((tn_u8 *)d_3)[t_13];
int64_t t_15;
uint8_t t_16 = v2;
if (!t_16) {
int32_t t_17 = v1->len;
uint8_t t_18 = (v4 < t_17);
if (t_18) {
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_4, 0)) tn_panic(1, 66974646421, t_19, l_4);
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
