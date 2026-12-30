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
typedef struct S_chunk_loads_ChunkLoad S_chunk_loads_ChunkLoad;
typedef struct S_chunk_loads_LoadTotals S_chunk_loads_LoadTotals;
typedef struct S_fs_Info S_fs_Info;
typedef struct { int32_t tag; } tn_enum;
struct S_chunk_loads_ChunkLoad { uint8_t f0; int32_t f1; int64_t f2; int64_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_chunk_loads_ChunkLoad) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_chunk_loads_ChunkLoad, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_chunk_loads_ChunkLoad, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_chunk_loads_ChunkLoad, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_chunk_loads_ChunkLoad, f3) == 16, "layout");
_Static_assert(sizeof(struct S_chunk_loads_ChunkLoad) == 24, "layout");
#endif
struct S_chunk_loads_LoadTotals { int64_t f0; int64_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_chunk_loads_LoadTotals) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_chunk_loads_LoadTotals, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_chunk_loads_LoadTotals, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_chunk_loads_LoadTotals, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_chunk_loads_LoadTotals, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_chunk_loads_LoadTotals, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_chunk_loads_LoadTotals, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_chunk_loads_LoadTotals, f6) == 32, "layout");
_Static_assert(sizeof(struct S_chunk_loads_LoadTotals) == 40, "layout");
#endif
struct S_fs_Info { int64_t f0; double f1; int32_t f4; uint8_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fs_Info) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fs_Info, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fs_Info, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fs_Info, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fs_Info, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_fs_Info, f3) == 21, "layout");
_Static_assert(sizeof(struct S_fs_Info) == 24, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_2;
_Static_assert((sizeof(V_93a359bc_2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_2, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_21;
_Static_assert((sizeof(V_93a359bc_21) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_21, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_22;
_Static_assert((sizeof(V_93a359bc_22) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_22, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_14;
_Static_assert((sizeof(V_caa9cd69_14) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_14, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_23;
_Static_assert((sizeof(V_93a359bc_23) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_23, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_2;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_21;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_22;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_14;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_23;
#endif
typedef struct { int32_t tag; S_fs_Info f0; } V_1a52e676;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_1a52e676) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(V_1a52e676, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_293;
_Static_assert((sizeof(V_93a359bc_293) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_293, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_293;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define x_fdg_fs_list fdg_fs_list
#define x_fdg_fs_text fdg_fs_text
#define x_fdg_fs_error fdg_fs_error
#define x_fdg_fs_stat fdg_fs_stat
#define x_fdg_fs_kind fdg_fs_kind
#define x_fdg_fs_is_link fdg_fs_is_link
#define x_fdg_fs_read fdg_fs_read
#define x_fdg_fs_read_failed fdg_fs_read_failed
static tn_arr * f_hex_digests(tn_arr * v0, uint8_t v1);
static tn_str * f_state_name_pack(int32_t v0);
static tn_str * f_content_name_pack(int64_t v0);
static tn_str * f_address_pack(tn_str * v0, tn_str * v1, tn_str * v2);
static tn_str * f_scheme_pack(tn_str * v0);
static inline uint8_t f_wish_pack(tn_arr * v0, int32_t v1);
static void f_round_pack(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int64_t v4, void * v5, void * v6);
static inline S_chunk_loads_LoadTotals f_totals_pack(tn_arr * v0);
static inline int32_t f_newest_pack(tn_arr * v0);
static inline uint8_t f_is_order_pack(tn_arr * v0);
static inline int32_t f_shuffle_pack(tn_arr * v0, int32_t v1, tn_arr * v2);
static void f_lock_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static void f_unlock_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static void f_mix_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_grant_text_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_request_text_pack(tn_arr * v0, tn_str * v1);
static tn_str * f_read_grant_pack(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_from_hex_pack(tn_str * v0, tn_arr * v1);
static inline uint8_t f_is_server_pack(tn_str * v0);
static tn_str * f_refusal_pack(int32_t v0, uint8_t v1, tn_str * v2);
static tn_arr * f_patterns_pack(tn_str * v0);
static tn_arr * f_files_pack(tn_str * v0, tn_arr * v1, uint8_t v2);
static inline uint8_t f_matches_globs(tn_str * v0, tn_str * v1);
static tn_str * f_ignore_pattern(tn_str * v0);
static inline uint8_t f__is_space_pack_file(int32_t v0);
static inline uint8_t f_ignored(tn_arr * v0, tn_str * v1, uint8_t v2);
static tn_str * f_state_name_chunk_loads(int32_t v0);
static tn_str * f_content_name_chunk_loads(int64_t v0);
static tn_str * f_address_chunk_loads(tn_str * v0, tn_str * v1, tn_str * v2);
static tn_str * f_scheme_chunk_loads(tn_str * v0);
static inline uint8_t f_wish_chunk_loads(tn_arr * v0, int32_t v1);
static void f_round_chunk_loads(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int64_t v4, void * v5, void * v6);
static void f__start_chunk_loads(tn_arr * v0, int32_t v1, tn_str * v2, int32_t v3, void * v4, void * v5);
static void f__next_chunk_loads(tn_arr * v0, int32_t v1, int32_t v2);
static void f__spoiled(tn_arr * v0, int32_t v1, int32_t v2, void * v3);
static void f__check_chunk_loads(tn_arr * v0, int32_t v1, tn_str * v2, int32_t v3, int64_t v4, void * v5, void * v6);
static inline S_chunk_loads_LoadTotals f_totals_chunk_loads(tn_arr * v0);
static inline int32_t f_newest_chunk_loads(tn_arr * v0);
static tn_arr * f__version_chunk_loads(tn_str * v0);
static inline uint8_t f_is_order_key_lock(tn_arr * v0);
static inline int32_t f_shuffle_key_lock(tn_arr * v0, int32_t v1, tn_arr * v2);
static void f_lock_key_lock(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static void f_unlock_key_lock(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static void f_mix_key_lock(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f__hex_key_lock(tn_arr * v0);
static tn_str * f_grant_text_key_lock(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_request_text_key_lock(tn_arr * v0, tn_str * v1);
static inline uint8_t f__is_plain_key_lock(int32_t v0);
static tn_enum * f__field_key_lock(tn_str * v0, tn_str * v1);
static inline int32_t f__behind_space(tn_str * v0, int32_t v1);
static tn_str * f_read_grant_key_lock(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_from_hex_key_lock(tn_str * v0, tn_arr * v1);
static inline int32_t f__digit_key_lock(int32_t v0);
static inline uint8_t f_is_server_key_lock(tn_str * v0);
static tn_str * f_refusal_key_lock(int32_t v0, uint8_t v1, tn_str * v2);
static tn_arr * f_patterns_pack_folder(tn_str * v0);
static tn_arr * f_files_pack_folder(tn_str * v0, tn_arr * v1, uint8_t v2);
static void f__collect_pack_folder(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4);
static tn_enum * f_list_fs(tn_str * v0);
static tn_str * f_join_fs(tn_str * v0, tn_str * v1);
static tn_enum * f_info_fs(tn_str * v0);
static inline uint8_t f_is_dir(tn_str * v0);
static inline uint8_t f_is_link_fs(tn_str * v0);
static tn_enum * f_read_fs(tn_str * v0, int64_t v1, int64_t v2);
static inline int64_t f_list_core(tn_str * v0);
static tn_str * f_text_core_n(void);
static tn_str * f_error(void);
static inline int32_t f_stat_core(tn_str * v0, tn_arr * v1);
static inline int32_t f_kind_core(tn_str * v0);
static inline int32_t f_is_link_core(tn_str * v0);
static tn_str * f_read_core(int64_t v0, int64_t v1, tn_str * v2);
static inline int32_t f_read_failed(void);
static tn_str * f_whole_core_n(tn_str * v0);
static tn_str * f_why_core(tn_str * v0, tn_str * v1);
static inline S_fs_Info f_info_core(tn_arr * v0);
struct c_mesh_reduce_531 { tn_str * * p_250; tn_str * *o_250; };
static void w_mesh_reduce_495(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_531 *c = c_;
tn_str * * p_250 = c->p_250; tn_str * *o_250 = c->o_250;
tn_str * v2;
int64_t k_250 = base + *acc;
for (int64_t i_250 = lo; i_250 < hi; i_250++) {
v2 = p_250[i_250];
int64_t t_251 = (int64_t)0;
if (__builtin_expect((uint64_t)t_251 >= (uint64_t)v2->len, 0)) tn_panic(1, 5100273717, t_251, v2->len);
int32_t t_252 = (uint8_t)v2->d[t_251];
uint8_t t_253 = f__is_plain_key_lock(t_252);
o_250[k_250] = v2; k_250 += t_253;
}
*acc = k_250 - base;
}
struct c_mesh_reduce_532 { tn_str * * p_254; tn_str * *o_254; };
static void w_mesh_reduce_496(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_532 *c = c_;
tn_str * * p_254 = c->p_254; tn_str * *o_254 = c->o_254;
tn_str * v3;
for (int64_t i_254 = lo; i_254 < hi; i_254++) {
v3 = p_254[i_254];
tn_str * t_255 = f_ignore_pattern(v3);
o_254[i_254] = t_255;
}
}
struct c_mesh_reduce_533 { tn_str * * p_256; tn_str * *o_256; };
static void w_mesh_reduce_497(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_533 *c = c_;
tn_str * * p_256 = c->p_256; tn_str * *o_256 = c->o_256;
tn_str * v4;
int64_t k_256 = base + *acc;
for (int64_t i_256 = lo; i_256 < hi; i_256++) {
v4 = p_256[i_256];
static const struct { int32_t len; char d[1]; } s_257 = { 0, { 0 } };
o_256[k_256] = v4; k_256 += ((uint8_t)!tn_streq(v4, ((tn_str *)&s_257)));
}
*acc = k_256 - base;
}
static tn_arr * f_hex_digests(tn_arr * v0, uint8_t v1) {
tn_str * v2;
tn_arr * v3;
int32_t v4;
tn_str * t_1;
uint8_t t_2 = v1;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[17]; } s_3 = { 16, { 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
default: {
static const struct { int32_t len; char d[17]; } s_4 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
v2 = t_1;
int32_t t_5 = v0->len;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(t_5, 2, &t_6), 0)) tn_panic(217, 115024593193, 0, 0);
tn_arr * t_7 = tn_del_arr_fill(t_6, &(uint8_t){ 0 }, 1, 5148, 115024593193);
v3 = t_7;
int32_t t_8 = v0->len;
int32_t t_9 = t_8;
int64_t l_10 = v3->len; void *d_10 = (void *)v3->p;
int64_t l_11 = v0->len; void *d_11 = (void *)v0->p;
int64_t l_12 = v2->len; void *d_12 = (void *)v2->d;
int64_t t_13 = INT64_C(0) * 2;
int64_t t_14 = INT64_C(0) * 2;
int64_t t_15 = 1;
int64_t t_16 = t_14 + t_15;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_13, (int64_t)(0) * 2, ((int64_t)(t_9) - 1) * 2 + 1) && tn_fits(t_13, (int64_t)(0) * 2, ((int64_t)(t_9) - 1) * 2 + 1, l_10) && tn_fits(INT64_C(0), 0, t_9, l_11) && tn_fits_int(t_14, (int64_t)(0) * 2, ((int64_t)(t_9) - 1) * 2 + 1) && tn_fits_int(t_16, (int64_t)(0) * 2, ((int64_t)(t_9) - 1) * 2 + 1) && tn_fits(t_16, (int64_t)(0) * 2, ((int64_t)(t_9) - 1) * 2 + 1, l_10), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_9; v4++) {
int64_t t_17 = ((int64_t)v4 * (int64_t)2);
int32_t t_18 = ((tn_u8 *)d_11)[(int64_t)v4];
int64_t t_19 = (int64_t)(t_18 >> (4 & 31));
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_12, 0)) tn_panic(1, 115024593195, t_19, l_12);
int32_t t_20 = (uint8_t)((char *)d_12)[t_19];
((tn_u8 *)d_10)[t_17] = t_20;
int64_t t_21 = (((int64_t)v4 * (int64_t)2) + (int64_t)1);
int32_t t_22 = ((tn_u8 *)d_11)[(int64_t)v4];
int64_t t_23 = (int64_t)(t_22 & 15);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_12, 0)) tn_panic(1, 115024593196, t_23, l_12);
int32_t t_24 = (uint8_t)((char *)d_12)[t_23];
((tn_u8 *)d_10)[t_21] = t_24;
}
} else {
for (v4 = 0; v4 < t_9; v4++) {
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(v4, 2, &t_25), 0)) tn_panic(217, 115024593195, 0, 0);
int64_t t_26 = (int64_t)t_25;
int64_t t_27 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_11, 0)) tn_panic(1, 115024593195, t_27, l_11);
int32_t t_28 = ((tn_u8 *)d_11)[t_27];
int64_t t_29 = (int64_t)(t_28 >> (4 & 31));
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_12, 0)) tn_panic(1, 115024593195, t_29, l_12);
int32_t t_30 = (uint8_t)((char *)d_12)[t_29];
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_10, 0)) tn_panic(1, 115024593195, t_26, l_10);
((tn_u8 *)d_10)[t_26] = t_30;
int32_t t_31; if (__builtin_expect(__builtin_mul_overflow(v4, 2, &t_31), 0)) tn_panic(217, 115024593196, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(t_31, 1, &t_32), 0)) tn_panic(217, 115024593196, 0, 0);
int64_t t_33 = (int64_t)t_32;
int64_t t_34 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_11, 0)) tn_panic(1, 115024593196, t_34, l_11);
int32_t t_35 = ((tn_u8 *)d_11)[t_34];
int64_t t_36 = (int64_t)(t_35 & 15);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_12, 0)) tn_panic(1, 115024593196, t_36, l_12);
int32_t t_37 = (uint8_t)((char *)d_12)[t_36];
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_10, 0)) tn_panic(1, 115024593196, t_33, l_10);
((tn_u8 *)d_10)[t_33] = t_37;
}

}

return v3;
}
static tn_str * f_state_name_pack(int32_t v0) {
tn_str * t_1 = f_state_name_chunk_loads(v0);
return t_1;
}
static tn_str * f_content_name_pack(int64_t v0) {
tn_str * t_1 = f_content_name_chunk_loads(v0);
return t_1;
}
static tn_str * f_address_pack(tn_str * v0, tn_str * v1, tn_str * v2) {
tn_str * t_1 = f_address_chunk_loads(v0, v1, v2);
return t_1;
}
static tn_str * f_scheme_pack(tn_str * v0) {
tn_str * t_1 = f_scheme_chunk_loads(v0);
return t_1;
}
static inline uint8_t f_wish_pack(tn_arr * v0, int32_t v1) {
uint8_t t_1 = f_wish_chunk_loads(v0, v1);
return t_1;
}
static void f_round_pack(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int64_t v4, void * v5, void * v6) {
f_round_chunk_loads(v0, v1, v2, v3, v4, v5, v6);
}
static inline S_chunk_loads_LoadTotals f_totals_pack(tn_arr * v0) {
S_chunk_loads_LoadTotals t_1 = f_totals_chunk_loads(v0);
return t_1;
}
static inline int32_t f_newest_pack(tn_arr * v0) {
int32_t t_1 = f_newest_chunk_loads(v0);
return t_1;
}
static inline uint8_t f_is_order_pack(tn_arr * v0) {
uint8_t t_1 = f_is_order_key_lock(v0);
return t_1;
}
static inline int32_t f_shuffle_pack(tn_arr * v0, int32_t v1, tn_arr * v2) {
int32_t t_1 = f_shuffle_key_lock(v0, v1, v2);
return t_1;
}
static void f_lock_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
f_lock_key_lock(v0, v1, v2, v3, v4);
}
static void f_unlock_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
f_unlock_key_lock(v0, v1, v2, v3, v4);
}
static void f_mix_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
f_mix_key_lock(v0, v1, v2);
}
static tn_str * f_grant_text_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_str * t_1 = f_grant_text_key_lock(v0, v1, v2);
return t_1;
}
static tn_str * f_request_text_pack(tn_arr * v0, tn_str * v1) {
tn_str * t_1 = f_request_text_key_lock(v0, v1);
return t_1;
}
static tn_str * f_read_grant_pack(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
tn_str * t_1 = f_read_grant_key_lock(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_from_hex_pack(tn_str * v0, tn_arr * v1) {
uint8_t t_1 = f_from_hex_key_lock(v0, v1);
return t_1;
}
static inline uint8_t f_is_server_pack(tn_str * v0) {
uint8_t t_1 = f_is_server_key_lock(v0);
return t_1;
}
static tn_str * f_refusal_pack(int32_t v0, uint8_t v1, tn_str * v2) {
tn_str * t_1 = f_refusal_key_lock(v0, v1, v2);
return t_1;
}
static tn_arr * f_patterns_pack(tn_str * v0) {
tn_arr * t_1 = f_patterns_pack_folder(v0);
return t_1;
}
static tn_arr * f_files_pack(tn_str * v0, tn_arr * v1, uint8_t v2) {
tn_arr * t_1 = f_files_pack_folder(v0, v1, v2);
return t_1;
}
static inline uint8_t f_matches_globs(tn_str * v0, tn_str * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
v2 = 0;
v3 = 0;
v4 = (-1);
v5 = 0;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->d;
int64_t l_2 = v1->len; void *d_2 = (void *)v1->d;
for (;;) {
int32_t t_3 = v1->len;
if (!(v3 < t_3)) break;
int32_t t_4;
int32_t t_5 = v0->len;
uint8_t t_6 = (v2 < t_5);
switch (t_6) {
case INT64_C(1):
{
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_1, 0)) tn_panic(1, 3388997642, t_7, l_1);
int32_t t_8 = (uint8_t)((char *)d_1)[t_7];
t_4 = t_8;
break;
}
default: {
t_4 = (-1);
break;
}
}
v6 = t_4;
uint8_t t_9 = (v6 == 63);
if (!t_9) {
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_2, 0)) tn_panic(1, 3388997643, t_10, l_2);
int32_t t_11 = (uint8_t)((char *)d_2)[t_10];
uint8_t t_12 = (v6 == t_11);
if (t_12) {
t_12 = (v6 != 42);
}
t_9 = t_12;
}
if (t_9) {
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_13), 0)) tn_panic(217, 3388997644, 0, 0);
v2 = t_13;
v3 = (v3 + 1);
} else {
if ((v6 == 42)) {
v4 = v2;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_14), 0)) tn_panic(217, 3388997648, 0, 0);
v2 = t_14;
v5 = v3;
} else {
if ((v4 >= 0)) {
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_15), 0)) tn_panic(217, 3388997651, 0, 0);
v2 = t_15;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_16), 0)) tn_panic(217, 3388997652, 0, 0);
v5 = t_16;
v3 = v5;
} else {
return 0;
}
}
}
}


for (;;) {
int32_t t_17 = v0->len;
uint8_t t_18 = (v2 < t_17);
if (t_18) {
int64_t t_19 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 3388997658, t_19, v0->len);
int32_t t_20 = (uint8_t)v0->d[t_19];
t_18 = (t_20 == 42);
}
if (!t_18) break;
v2 = (v2 + 1);
}


int32_t t_21 = v0->len;
return (v2 == t_21);
}
static tn_str * f_ignore_pattern(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
v1 = 0;
int32_t t_1 = v0->len;
v2 = t_1;
for (;;) {
uint8_t t_2 = (v2 > v1);
if (t_2) {
int64_t t_3 = ((int64_t)v2 - (int64_t)1);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 234881131, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
uint8_t t_5 = f__is_space_pack_file(t_4);
t_2 = t_5;
}
if (!t_2) break;
v2 = (v2 - 1);
}


for (;;) {
uint8_t t_6 = (v1 < v2);
if (t_6) {
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 234881132, t_7, v0->len);
int32_t t_8 = (uint8_t)v0->d[t_7];
uint8_t t_9 = f__is_space_pack_file(t_8);
t_6 = t_9;
}
if (!t_6) break;
v1 = (v1 + 1);
}


tn_str * t_10 = tn_slice(v0, v1, (int64_t)v2, 234881133);
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 92,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 47,0 } };
tn_str * t_13 = tn_replace(t_10, ((tn_str *)&s_11), ((tn_str *)&s_12), 234881133);
v3 = t_13;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
uint8_t t_15 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_14)));
if (!t_15) {
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 234881134, t_16, v3->len);
int32_t t_17 = (uint8_t)v3->d[t_16];
t_15 = (t_17 == 35);
}
if (t_15) {
static const struct { int32_t len; char d[1]; } s_18 = { 0, { 0 } };
return ((tn_str *)&s_18);
}
tn_str * t_19;
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v3->len, 0)) tn_panic(1, 234881135, t_20, v3->len);
int32_t t_21 = (uint8_t)v3->d[t_20];
uint8_t t_22 = (t_21 == 47);
switch (t_22) {
case INT64_C(1):
{
tn_str * t_23 = tn_slice(v3, 1, INT64_MAX, 234881135);
t_19 = t_23;
break;
}
default: {
t_19 = v3;
break;
}
}
return t_19;
}
static inline uint8_t f__is_space_pack_file(int32_t v0) {
uint8_t t_1 = (v0 == 32);
if (!t_1) {
uint8_t t_2 = (v0 >= 9);
if (t_2) {
t_2 = (v0 <= 13);
}
t_1 = t_2;
}
return t_1;
}
static inline uint8_t f_ignored(tn_arr * v0, tn_str * v1, uint8_t v2) {
int32_t v3;
tn_str * v4;
tn_str * v5;
uint8_t v6;
tn_str * v7;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v1->len;
v3 = t_2;
for (;;) {
uint8_t t_3 = (v3 > 0);
if (t_3) {
int64_t t_4 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 234881143, t_4, v1->len);
int32_t t_5 = (uint8_t)v1->d[t_4];
t_3 = (t_5 != 47);
}
if (!t_3) break;
v3 = (v3 - 1);
}


tn_str * t_6 = tn_slice(v1, v3, INT64_MAX, 234881144);
v4 = t_6;
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 46,0 } };
uint8_t t_8 = tn_starts(v4, ((tn_str *)&s_7));
if (t_8) {
uint8_t t_9 = 1;
tn_release(mark); tn_del_out(dr_1); return t_9;
}
tn_arr * t_10 = v0;
int32_t t_11 = t_10->len;
char *m_12 = tn_mark();
int64_t dr_13 = tn_del_in();
for (int64_t it_10 = 0; it_10 < t_11; it_10++) { tn_release(m_12); tn_del_round(dr_13);
v5 = ((tn_str * *)t_10->p)[it_10];
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 47,0 } };
uint8_t t_15 = tn_ends(v5, ((tn_str *)&s_14));
v6 = t_15;
uint8_t t_16 = v6;
if (t_16) {
t_16 = (!v2);
}
if (t_16) {
continue;
}
tn_str * t_17;
uint8_t t_18 = v6;
switch (t_18) {
case INT64_C(1):
{
int32_t t_19 = v5->len;
tn_str * t_20 = tn_slice(v5, 0, (int64_t)(t_19 - 1), 234881149);
t_17 = t_20;
break;
}
default: {
t_17 = v5;
break;
}
}
v7 = t_17;
tn_str * t_21;
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 47,0 } };
uint8_t t_23 = tn_find(v7, ((tn_str *)&s_22)) >= 0;
uint8_t t_24 = t_23;
switch (t_24) {
case INT64_C(1):
{
t_21 = v1;
break;
}
default: {
t_21 = v4;
break;
}
}
uint8_t t_25 = f_matches_globs(v7, t_21);
if (t_25) {
uint8_t t_26 = 1;
tn_release(mark); tn_del_out(dr_1); return t_26;
}
}
tn_release(m_12); tn_del_round(dr_13);
 tn_del_out(dr_13);
uint8_t t_27 = 0;
tn_release(mark); tn_del_out(dr_1); return t_27;
}
static inline tn_str * f_state_name_chunk_loads(int32_t v0) {
static const struct { int32_t len; char d[15]; } s_1 = { 14, { 110,111,116,32,100,111,119,110,108,111,97,100,101,100,0 } };
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 113,117,101,117,101,100,0 } };
static const struct { int32_t len; char d[12]; } s_3 = { 11, { 100,111,119,110,108,111,97,100,105,110,103,0 } };
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 118,101,114,105,102,121,105,110,103,0 } };
static const struct { int32_t len; char d[6]; } s_5 = { 5, { 114,101,97,100,121,0 } };
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 102,97,105,108,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_7 = tn_arr_new(6, 8, 60934848542);
#else
tn_arr * t_7 = tn_arr_new(6, 4, 60934848542);
#endif
((tn_str * *)t_7->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_7->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_7->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_7->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_7->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_7->p)[5] = ((tn_str *)&s_6);
int64_t t_8 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 60934848542, t_8, t_7->len);
tn_str * t_9 = ((tn_str * *)t_7->p)[t_8];
return t_9;
}
static tn_str * f_content_name_chunk_loads(int64_t v0) {
tn_arr * v1;
int32_t v2;
tn_arr * t_1 = tn_del_arr_fill(16, &(uint8_t){ 0 }, 1, 5148, 60934848547);
v1 = t_1;
int64_t l_2 = v1->len; void *d_2 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 16, l_2), 1), 1, 1.0)) {
for (v2 = 0; v2 < 16; v2++) {
int64_t t_3 = (int64_t)v2;
static const struct { int32_t len; char d[17]; } s_4 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
int64_t t_5 = (int64_t)((int32_t)((v0 >> ((60 - (4 * v2)) & 63)) & INT64_C(15)));
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)((tn_str *)&s_4)->len, 0)) tn_panic(1, 60934848548, t_5, ((tn_str *)&s_4)->len);
int32_t t_6 = (uint8_t)((tn_str *)&s_4)->d[t_5];
((tn_u8 *)d_2)[t_3] = t_6;
}
} else {
for (v2 = 0; v2 < 16; v2++) {
int64_t t_7 = (int64_t)v2;
static const struct { int32_t len; char d[17]; } s_8 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
int64_t t_9 = (int64_t)((int32_t)((v0 >> ((60 - (4 * v2)) & 63)) & INT64_C(15)));
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)((tn_str *)&s_8)->len, 0)) tn_panic(1, 60934848548, t_9, ((tn_str *)&s_8)->len);
int32_t t_10 = (uint8_t)((tn_str *)&s_8)->d[t_9];
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_2, 0)) tn_panic(1, 60934848548, t_7, l_2);
((tn_u8 *)d_2)[t_7] = t_10;
}

}

tn_str * t_11 = tn_str_bytes(v1);
return t_11;
}
static inline tn_str * f_address_chunk_loads(tn_str * v0, tn_str * v1, tn_str * v2) {
tn_str * v3;
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 123,104,97,115,104,125,0 } };
tn_str * t_2 = tn_replace(v0, ((tn_str *)&s_1), v1, 60934848554);
v3 = t_2;
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 123,102,105,108,101,125,0 } };
uint8_t t_4 = tn_find(v3, ((tn_str *)&s_3)) >= 0;
if (t_4) {
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 123,102,105,108,101,125,0 } };
tn_str * t_6 = tn_replace(v3, ((tn_str *)&s_5), v2, 60934848555);
return t_6;
}
tn_str * t_7;
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
uint8_t t_9 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_8)));
if (!t_9) {
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 47,0 } };
uint8_t t_11 = tn_ends(v3, ((tn_str *)&s_10));
t_9 = t_11;
}
uint8_t t_12 = t_9;
if (!t_12) {
static const struct { int32_t len; char d[2]; } s_13 = { 1, { 92,0 } };
uint8_t t_14 = tn_ends(v3, ((tn_str *)&s_13));
t_12 = t_14;
}
uint8_t t_15 = t_12;
switch (t_15) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_16 = { 0, { 0 } };
t_7 = ((tn_str *)&s_16);
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_17 = { 1, { 47,0 } };
t_7 = ((tn_str *)&s_17);
break;
}
}
tn_str * t_18 = tn_concat_n((tn_str *[]){ v3, t_7, v2 }, 3);
return t_18;
}
static inline tn_str * f_scheme_chunk_loads(tn_str * v0) {
int32_t v1;
static const struct { int32_t len; char d[4]; } s_1 = { 3, { 58,47,47,0 } };
int32_t t_2 = tn_find(v0, ((tn_str *)&s_1));
v1 = t_2;
tn_str * t_3;
uint8_t t_4 = (v1 < 0);
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 102,105,108,101,0 } };
t_3 = ((tn_str *)&s_5);
break;
}
default: {
tn_str * t_6 = tn_slice(v0, 0, (int64_t)v1, 60934848562);
tn_str * t_7 = tn_case(t_6, 0);
t_3 = t_7;
break;
}
}
return t_3;
}
static inline uint8_t f_wish_chunk_loads(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848567, t_1, v0->len);
uint8_t t_2 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_1].f0;
uint8_t t_3 = (t_2 != 0);
if (t_3) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848567, t_4, v0->len);
uint8_t t_5 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_4].f0;
t_3 = (t_5 != 5);
}
if (t_3) {
return 0;
}
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848568, t_6, v0->len);
((S_chunk_loads_ChunkLoad *)v0->p)[t_6].f0 = 1;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848569, t_7, v0->len);
((S_chunk_loads_ChunkLoad *)v0->p)[t_7].f1 = 0;
return 1;
}
static void f_round_chunk_loads(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int64_t v4, void * v5, void * v6) {
int32_t v7;
S_chunk_loads_ChunkLoad v8;
int32_t v9;
int64_t v10;
v7 = 0;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
if (tn_counts(v7, INT64_C(1), t_2)) {
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v8 = ((S_chunk_loads_ChunkLoad *)t_1->p)[it_1];
uint8_t t_3 = v8.f0;
uint8_t t_4 = (t_3 == 2);
if (!t_4) {
uint8_t t_5 = v8.f0;
t_4 = (t_5 == 3);
}
if (t_4) {
v7 = (v7 + 1);
}
}

} else
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v8 = ((S_chunk_loads_ChunkLoad *)t_1->p)[it_1];
uint8_t t_6 = v8.f0;
uint8_t t_7 = (t_6 == 2);
if (!t_7) {
uint8_t t_8 = v8.f0;
t_7 = (t_8 == 3);
}
if (t_7) {
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_9), 0)) tn_panic(217, 60934848576, 0, 0);
v7 = t_9;
}
}


int32_t t_10 = v0->len;
int32_t t_11 = t_10;
{
for (v9 = 0; v9 < t_11; v9++) {
int64_t t_12 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848578, t_12, v0->len);
uint8_t t_13 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_12].f0;
if ((t_13 == 1)) {
if ((v7 >= v3)) {
continue;
}
int64_t t_14 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 60934848580, t_14, v1->len);
tn_str * t_15 = ((tn_str * *)v1->p)[t_14];
f__start_chunk_loads(v0, v9, t_15, v2, v5, v6);
int64_t t_16 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848581, t_16, v0->len);
uint8_t t_17 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_16].f0;
if ((t_17 == 2)) {
v7 = (v7 + 1);
}
continue;
}
int64_t t_18 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848584, t_18, v0->len);
uint8_t t_19 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_18].f0;
if ((t_19 == 2)) {
int64_t t_20 = ((int64_t (*)(void *, uint8_t, int32_t, int64_t))*(void **)v5)(v5, 1, v9, INT64_C(0));
v10 = t_20;
if ((v10 == INT64_C(0))) {
continue;
}
if ((v10 == INT64_C(2))) {
f__next_chunk_loads(v0, v9, v2);
int32_t t_21; if (__builtin_expect(__builtin_sub_overflow(v7, 1, &t_21), 0)) tn_panic(217, 60934848589, 0, 0);
v7 = t_21;
continue;
}
int64_t t_22 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848592, t_22, v0->len);
((S_chunk_loads_ChunkLoad *)v0->p)[t_22].f2 = INT64_C(0);
int64_t t_23 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848593, t_23, v0->len);
((S_chunk_loads_ChunkLoad *)v0->p)[t_23].f0 = 3;
int64_t t_24 = ((int64_t (*)(void *, uint8_t, int32_t, int64_t))*(void **)v5)(v5, 2, v9, INT64_C(0));
if ((t_24 == INT64_C(0))) {
int64_t t_25 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v1->len, 0)) tn_panic(1, 60934848595, t_25, v1->len);
tn_str * t_26 = ((tn_str * *)v1->p)[t_25];
static const struct { int32_t len; char d[27]; } s_27 = { 26, { 58,32,100,111,119,110,108,111,97,100,101,100,32,102,105,108,101,32,118,97,110,105,115,104,101,100,0 } };
tn_str * t_28 = tn_concat(t_26, ((tn_str *)&s_27));
((void (*)(void *, int32_t, tn_str *))*(void **)v6)(v6, v9, t_28);
f__spoiled(v0, v9, v2, v5);
continue;
}
}
int64_t t_29 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848600, t_29, v0->len);
uint8_t t_30 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_29].f0;
if ((t_30 == 3)) {
int64_t t_31 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v1->len, 0)) tn_panic(1, 60934848601, t_31, v1->len);
tn_str * t_32 = ((tn_str * *)v1->p)[t_31];
f__check_chunk_loads(v0, v9, t_32, v2, v4, v5, v6);
int64_t t_33 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848602, t_33, v0->len);
uint8_t t_34 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_33].f0;
if ((t_34 != 3)) {
int32_t t_35; if (__builtin_expect(__builtin_sub_overflow(v7, 1, &t_35), 0)) tn_panic(217, 60934848602, 0, 0);
v7 = t_35;
}
}
}

}

}
static void f__start_chunk_loads(tn_arr * v0, int32_t v1, tn_str * v2, int32_t v3, void * v4, void * v5) {
if ((v3 == 0)) {
static const struct { int32_t len; char d[32]; } s_1 = { 31, { 58,32,110,111,32,99,111,110,116,101,110,116,32,115,111,117,114,99,101,115,32,99,111,110,102,105,103,117,114,101,100,0 } };
tn_str * t_2 = tn_concat(v2, ((tn_str *)&s_1));
((void (*)(void *, int32_t, tn_str *))*(void **)v5)(v5, v1, t_2);
}
for (;;) {
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848609, t_3, v0->len);
int32_t t_4 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_3].f1;
if (!(t_4 < v3)) break;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848610, t_5, v0->len);
int32_t t_6 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_5].f1;
int64_t t_7 = ((int64_t (*)(void *, uint8_t, int32_t, int64_t))*(void **)v4)(v4, 0, v1, ((int64_t)t_6));
if ((t_7 != INT64_C(0))) {
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848611, t_8, v0->len);
((S_chunk_loads_ChunkLoad *)v0->p)[t_8].f0 = 2;
return;
}
int64_t t_9 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848614, t_9, v0->len);
int32_t t_10 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_9].f1;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 60934848614, 0, 0);
((S_chunk_loads_ChunkLoad *)v0->p)[t_9].f1 = t_11;
}


int64_t t_12 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848616, t_12, v0->len);
((S_chunk_loads_ChunkLoad *)v0->p)[t_12].f0 = 5;
}
static inline void f__next_chunk_loads(tn_arr * v0, int32_t v1, int32_t v2) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848620, t_1, v0->len);
int32_t t_2 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_1].f1;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 1, &t_3), 0)) tn_panic(217, 60934848620, 0, 0);
((S_chunk_loads_ChunkLoad *)v0->p)[t_1].f1 = t_3;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848621, t_4, v0->len);
uint8_t t_5;
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848621, t_6, v0->len);
int32_t t_7 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_6].f1;
uint8_t t_8 = (t_7 < v2);
switch (t_8) {
case INT64_C(1):
{
t_5 = 1;
break;
}
default: {
t_5 = 5;
break;
}
}
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848621, t_4, v0->len);
((S_chunk_loads_ChunkLoad *)v0->p)[t_4].f0 = t_5;
}
static void f__spoiled(tn_arr * v0, int32_t v1, int32_t v2, void * v3) {
int64_t t_1 = ((int64_t (*)(void *, uint8_t, int32_t, int64_t))*(void **)v3)(v3, 6, v1, INT64_C(0));
f__next_chunk_loads(v0, v1, v2);
}
static void f__check_chunk_loads(tn_arr * v0, int32_t v1, tn_str * v2, int32_t v3, int64_t v4, void * v5, void * v6) {
int64_t v7;
int64_t v8;
int64_t v9;
int64_t v10;
v7 = v4;
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848632, t_1, v0->len);
int64_t t_2 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_1].f3;
v8 = t_2;
for (;;) {
uint8_t t_3 = (v7 > INT64_C(0));
if (t_3) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848633, t_4, v0->len);
int64_t t_5 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_4].f2;
t_3 = (t_5 <= v8);
}
if (!t_3) break;
int64_t t_6 = INT64_C(65536);
int64_t t_7 = v7 < t_6 ? v7 : t_6;
int64_t t_8 = ((int64_t (*)(void *, uint8_t, int32_t, int64_t))*(void **)v5)(v5, 3, v1, t_7);
v9 = t_8;
if ((v9 == INT64_C(0))) {
break;
}
int64_t t_9 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848636, t_9, v0->len);
int64_t t_10 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_9].f2;
((S_chunk_loads_ChunkLoad *)v0->p)[t_9].f2 = (t_10 + v9);
v7 = (v7 - v9);
}


if ((v7 == INT64_C(0))) {
return;
}
int64_t t_11 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848640, t_11, v0->len);
int64_t t_12 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_11].f2;
if ((t_12 != v8)) {
static const struct { int32_t len; char d[8]; } s_13 = { 7, { 58,32,115,105,122,101,32,0 } };
int64_t t_14 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848641, t_14, v0->len);
int64_t t_15 = ((S_chunk_loads_ChunkLoad *)v0->p)[t_14].f2;
_Alignas(8) char b_16[72];
tn_str * t_17 = tn_str_int_at(b_16, t_15);
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 32,33,61,32,0 } };
_Alignas(8) char b_19[72];
tn_str * t_20 = tn_str_int_at(b_19, v8);
tn_str * t_21 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_13), t_17, ((tn_str *)&s_18), t_20 }, 5);
((void (*)(void *, int32_t, tn_str *))*(void **)v6)(v6, v1, t_21);
} else {
int64_t t_22 = ((int64_t (*)(void *, uint8_t, int32_t, int64_t))*(void **)v5)(v5, 4, v1, INT64_C(0));
if ((t_22 == INT64_C(0))) {
static const struct { int32_t len; char d[41]; } s_23 = { 40, { 58,32,83,72,65,45,50,53,54,32,109,105,115,109,97,116,99,104,32,40,99,111,114,114,117,112,116,32,111,114,32,116,97,109,112,101,114,101,100,41,0 } };
tn_str * t_24 = tn_concat(v2, ((tn_str *)&s_23));
((void (*)(void *, int32_t, tn_str *))*(void **)v6)(v6, v1, t_24);
} else {
int64_t t_25 = ((int64_t (*)(void *, uint8_t, int32_t, int64_t))*(void **)v5)(v5, 5, v1, INT64_C(0));
v10 = t_25;
if ((v10 < INT64_C(2))) {
int64_t t_26 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848647, t_26, v0->len);
uint8_t t_27;
uint8_t t_28 = (v10 == INT64_C(1));
switch (t_28) {
case INT64_C(1):
{
t_27 = 4;
break;
}
default: {
t_27 = 5;
break;
}
}
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 60934848647, t_26, v0->len);
((S_chunk_loads_ChunkLoad *)v0->p)[t_26].f0 = t_27;
return;
}
}
}
f__spoiled(v0, v1, v3, v5);
}
static inline S_chunk_loads_LoadTotals f_totals_chunk_loads(tn_arr * v0) {
int64_t v1;
int64_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
uint8_t v6;
S_chunk_loads_ChunkLoad v7;
v1 = INT64_C(0);
v2 = INT64_C(0);
v3 = 0;
v4 = 0;
v5 = 0;
v6 = 0;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
if (tn_counts(v3, INT64_C(1), t_2) && tn_counts(v4, INT64_C(1), t_2) && tn_counts(v5, INT64_C(1), t_2)) {
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v7 = ((S_chunk_loads_ChunkLoad *)t_1->p)[it_1];
uint8_t t_3 = v7.f0;
if ((t_3 == 5)) {
v5 = (v5 + 1);
}
uint8_t t_4 = v7.f0;
uint8_t t_5 = (t_4 == 0);
if (!t_5) {
uint8_t t_6 = v7.f0;
t_5 = (t_6 == 5);
}
if (t_5) {
continue;
}
int64_t t_7 = v7.f3;
v1 = (v1 + t_7);
uint8_t t_8 = v7.f0;
if ((t_8 == 4)) {
v3 = (v3 + 1);
int64_t t_9 = v7.f3;
v2 = (v2 + t_9);
continue;
}
v6 = 1;
uint8_t t_10 = v7.f0;
if ((t_10 == 1)) {
continue;
}
v4 = (v4 + 1);
int64_t t_11 = v7.f3;
int64_t t_12 = v7.f2;
int64_t t_13 = t_12 < t_11 ? t_12 : t_11;
int64_t t_14 = INT64_C(2);
int64_t t_15;
uint8_t t_16 = v7.f0;
uint8_t t_17 = (t_16 == 3);
switch (t_17) {
case INT64_C(1):
{
int64_t t_18 = v7.f3;
int64_t t_19 = INT64_C(2);
t_15 = (t_18 / t_19);
break;
}
default: {
t_15 = INT64_C(0);
break;
}
}
v2 = (v2 + ((t_13 / t_14) + t_15));
}

} else
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v7 = ((S_chunk_loads_ChunkLoad *)t_1->p)[it_1];
uint8_t t_20 = v7.f0;
if ((t_20 == 5)) {
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_21), 0)) tn_panic(217, 60934848663, 0, 0);
v5 = t_21;
}
uint8_t t_22 = v7.f0;
uint8_t t_23 = (t_22 == 0);
if (!t_23) {
uint8_t t_24 = v7.f0;
t_23 = (t_24 == 5);
}
if (t_23) {
continue;
}
int64_t t_25 = v7.f3;
v1 = (v1 + t_25);
uint8_t t_26 = v7.f0;
if ((t_26 == 4)) {
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_27), 0)) tn_panic(217, 60934848667, 0, 0);
v3 = t_27;
int64_t t_28 = v7.f3;
v2 = (v2 + t_28);
continue;
}
v6 = 1;
uint8_t t_29 = v7.f0;
if ((t_29 == 1)) {
continue;
}
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_30), 0)) tn_panic(217, 60934848673, 0, 0);
v4 = t_30;
int64_t t_31 = v7.f3;
int64_t t_32 = v7.f2;
int64_t t_33 = t_32 < t_31 ? t_32 : t_31;
int64_t t_34 = INT64_C(2);
int64_t t_35;
uint8_t t_36 = v7.f0;
uint8_t t_37 = (t_36 == 3);
switch (t_37) {
case INT64_C(1):
{
int64_t t_38 = v7.f3;
int64_t t_39 = INT64_C(2);
t_35 = (t_38 / t_39);
break;
}
default: {
t_35 = INT64_C(0);
break;
}
}
v2 = (v2 + ((t_33 / t_34) + t_35));
}


int32_t t_40 = v0->len;
return ((S_chunk_loads_LoadTotals){ .f0 = v1, .f1 = v2, .f2 = t_40, .f3 = v3, .f4 = v4, .f5 = v5, .f6 = v6 });
}
static inline int32_t f_newest_chunk_loads(tn_arr * v0) {
int32_t v1;
tn_arr * v2;
int32_t v3;
tn_arr * v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v1 = (-1);
tn_arr * t_2 = tn_del_arr_new(0, 3, 4, 5153, 60934848682);
((int32_t *)t_2->p)[0] = (-1);
((int32_t *)t_2->p)[1] = (-1);
((int32_t *)t_2->p)[2] = (-1);
v2 = t_2;
int32_t t_3 = v0->len;
int32_t t_4 = t_3;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
{
for (v3 = 0; v3 < t_4; v3++) {
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_5, 0)) tn_panic(1, 60934848684, t_6, l_5);
tn_str * t_7 = ((tn_str * *)d_5)[t_6];
tn_arr * t_8 = f__version_chunk_loads(t_7);
v4 = t_8;
int32_t t_9 = v4->len;
if ((t_9 != 3)) {
continue;
}
int64_t l_10 = v4->len; void *d_10 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 3, l_10), 1), 1, 1.0)) {
for (v5 = 0; v5 < 3; v5++) {
int32_t t_11 = ((int32_t *)d_10)[(int64_t)v5];
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 60934848687, t_12, v2->len);
int32_t t_13 = ((int32_t *)v2->p)[t_12];
if ((t_11 == t_13)) {
continue;
}
int32_t t_14 = ((int32_t *)d_10)[(int64_t)v5];
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 60934848688, t_15, v2->len);
int32_t t_16 = ((int32_t *)v2->p)[t_15];
if ((t_14 > t_16)) {
v1 = v3;
v2 = v4;
}
break;
}
} else {
for (v5 = 0; v5 < 3; v5++) {
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_10, 0)) tn_panic(1, 60934848687, t_17, l_10);
int32_t t_18 = ((int32_t *)d_10)[t_17];
int64_t t_19 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 60934848687, t_19, v2->len);
int32_t t_20 = ((int32_t *)v2->p)[t_19];
if ((t_18 == t_20)) {
continue;
}
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_10, 0)) tn_panic(1, 60934848688, t_21, l_10);
int32_t t_22 = ((int32_t *)d_10)[t_21];
int64_t t_23 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 60934848688, t_23, v2->len);
int32_t t_24 = ((int32_t *)v2->p)[t_23];
if ((t_22 > t_24)) {
v1 = v3;
v2 = v4;
}
break;
}

}

}

}

int32_t t_25 = v1;
tn_release(mark); tn_del_out(dr_1); return t_25;
}
static tn_arr * f__version_chunk_loads(tn_str * v0) {
tn_arr * v1;
tn_str * v2;
int32_t v3;
int32_t v4;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5153, 60934848699);
v1 = t_1;
tn_str * t_2 = v0;
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 46,0 } };
tn_str * t_4 = ((tn_str *)&s_3);
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
int64_t att_2 = 0;
for (;;) { tn_release(m_5); tn_del_round(dr_6);
tn_str *pt_2 = tn_split_next(t_2, t_4, &att_2, 60934848700);
if (!pt_2) break;
v2 = pt_2;
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
uint8_t t_8 = ((uint8_t)tn_streq(v2, ((tn_str *)&s_7)));
if (!t_8) {
int32_t t_9 = v1->len;
t_8 = (t_9 == 3);
}
if (t_8) {
tn_arr * t_10 = tn_del_arr_new(&sv0, 0, 4, 5153, 60934848701);
tn_arr * t_11 = t_10;
tn_side_exit(&sv0);
tn_arr * t_12 = t_11;
tn_del_out(dr_6);
return t_12;
}
v3 = 0;
tn_str * t_13 = v2;
int32_t t_14 = t_13->len;
char *m_15 = tn_mark();
int64_t dr_16 = tn_del_in();
for (int64_t it_13 = 0; it_13 < t_14; it_13++) { tn_release(m_15); tn_del_round(dr_16);
v4 = (uint8_t)t_13->d[it_13];
uint8_t t_17 = (v4 < 48);
if (!t_17) {
t_17 = (v4 > 57);
}
if (t_17) {
tn_arr * t_18 = tn_del_arr_new(&sv0, 0, 4, 5153, 60934848704);
tn_arr * t_19 = t_18;
tn_side_exit(&sv0);
tn_arr * t_20 = t_19;
tn_del_out(dr_6);
return t_20;
}
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_21), 0)) tn_panic(217, 60934848705, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, v4, &t_22), 0)) tn_panic(217, 60934848705, 0, 0);
v3 = (t_22 - 48);
if ((v3 > 1000000)) {
tn_arr * t_23 = tn_del_arr_new(&sv0, 0, 4, 5153, 60934848706);
tn_arr * t_24 = t_23;
tn_side_exit(&sv0);
tn_arr * t_25 = t_24;
tn_del_out(dr_6);
return t_25;
}
}
tn_release(m_15); tn_del_round(dr_16);
 tn_del_out(dr_16);
tn_del_alive(v1, 0, 60934848708);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
((int32_t *)v1->p)[v1->len++] = v3;
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv0); tn_del_out(dr_6);
return v1;
}
static inline uint8_t f_is_order_key_lock(tn_arr * v0) {
int32_t v1;
int32_t v2;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
{
for (v1 = 0; v1 < t_2; v1++) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273673, t_4, l_3);
int32_t t_5 = ((tn_u8 *)d_3)[t_4];
int32_t t_6 = v0->len;
if ((t_5 >= t_6)) {
return 0;
}
int32_t t_7 = v1;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_7, l_3), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_7; v2++) {
int32_t t_8 = ((tn_u8 *)d_3)[(int64_t)v2];
int64_t t_9 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273674, t_9, l_3);
int32_t t_10 = ((tn_u8 *)d_3)[t_9];
if ((t_8 == t_10)) {
return 0;
}
}
} else {
for (v2 = 0; v2 < t_7; v2++) {
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273674, t_11, l_3);
int32_t t_12 = ((tn_u8 *)d_3)[t_11];
int64_t t_13 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273674, t_13, l_3);
int32_t t_14 = ((tn_u8 *)d_3)[t_13];
if ((t_12 == t_14)) {
return 0;
}
}

}

}

}

return 1;
}
static inline int32_t f_shuffle_key_lock(tn_arr * v0, int32_t v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
v3 = v1;
tn_arr * t_1 = v2;
int32_t t_2 = t_1->len;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (tn_counts(v3, INT64_C(-1), t_2)) {
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v4 = ((tn_u8 *)t_1->p)[it_1];
if ((v3 == 0)) {
break;
}
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_4), 0)) tn_panic(217, 5100273684, 0, 0);
if (__builtin_expect(t_4 == 0, 0)) tn_panic(2, 5100273684, 0, 0);
if ((v4 >= (256 - (256 % t_4)))) {
continue;
}
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_5), 0)) tn_panic(217, 5100273685, 0, 0);
if (__builtin_expect(t_5 == 0, 0)) tn_panic(2, 5100273685, 0, 0);
v5 = (v4 % t_5);
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273686, t_6, l_3);
int32_t t_7 = ((tn_u8 *)d_3)[t_6];
v6 = t_7;
int64_t t_8 = (int64_t)v3;
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273687, t_9, l_3);
int32_t t_10 = ((tn_u8 *)d_3)[t_9];
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273687, t_8, l_3);
((tn_u8 *)d_3)[t_8] = t_10;
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273688, t_11, l_3);
((tn_u8 *)d_3)[t_11] = v6;
v3 = (v3 - 1);
}

} else
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v4 = ((tn_u8 *)t_1->p)[it_1];
if ((v3 == 0)) {
break;
}
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_12), 0)) tn_panic(217, 5100273684, 0, 0);
if (__builtin_expect(t_12 == 0, 0)) tn_panic(2, 5100273684, 0, 0);
if ((v4 >= (256 - (256 % t_12)))) {
continue;
}
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_13), 0)) tn_panic(217, 5100273685, 0, 0);
if (__builtin_expect(t_13 == 0, 0)) tn_panic(2, 5100273685, 0, 0);
v5 = (v4 % t_13);
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273686, t_14, l_3);
int32_t t_15 = ((tn_u8 *)d_3)[t_14];
v6 = t_15;
int64_t t_16 = (int64_t)v3;
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273687, t_17, l_3);
int32_t t_18 = ((tn_u8 *)d_3)[t_17];
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273687, t_16, l_3);
((tn_u8 *)d_3)[t_16] = t_18;
int64_t t_19 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273688, t_19, l_3);
((tn_u8 *)d_3)[t_19] = v6;
int32_t t_20; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_20), 0)) tn_panic(217, 5100273689, 0, 0);
v3 = t_20;
}


return v3;
}
static void f_lock_key_lock(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
int32_t v5;
int32_t t_1 = v1->len;
int32_t t_2 = t_1;
int64_t l_3 = v3->len; void *d_3 = (void *)v3->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
int64_t l_7 = v4->len; void *d_7 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_5) && tn_fits(INT64_C(0), 0, t_2, l_6) && tn_fits(INT64_C(0), 0, t_2, l_7), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_2; v5++) {
int32_t t_8 = ((tn_u8 *)d_3)[(int64_t)v5];
int64_t t_9 = (int64_t)t_8;
int32_t t_10 = ((tn_u8 *)d_5)[(int64_t)v5];
int32_t t_11 = ((tn_u8 *)d_6)[(int64_t)v5];
int32_t t_12 = ((tn_u8 *)d_7)[(int64_t)v5];
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_4, 0)) tn_panic(1, 5100273696, t_9, l_4);
((tn_u8 *)d_4)[t_9] = ((t_10 ^ t_11) ^ t_12);
}
} else {
for (v5 = 0; v5 < t_2; v5++) {
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273696, t_13, l_3);
int32_t t_14 = ((tn_u8 *)d_3)[t_13];
int64_t t_15 = (int64_t)t_14;
int64_t t_16 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_5, 0)) tn_panic(1, 5100273696, t_16, l_5);
int32_t t_17 = ((tn_u8 *)d_5)[t_16];
int64_t t_18 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_6, 0)) tn_panic(1, 5100273696, t_18, l_6);
int32_t t_19 = ((tn_u8 *)d_6)[t_18];
int64_t t_20 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_7, 0)) tn_panic(1, 5100273696, t_20, l_7);
int32_t t_21 = ((tn_u8 *)d_7)[t_20];
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_4, 0)) tn_panic(1, 5100273696, t_15, l_4);
((tn_u8 *)d_4)[t_15] = ((t_17 ^ t_19) ^ t_21);
}

}

}
static void f_unlock_key_lock(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
int32_t v5;
int32_t t_1 = v1->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v3->len; void *d_4 = (void *)v3->p;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
int64_t l_7 = v4->len; void *d_7 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4) && tn_fits(INT64_C(0), 0, t_2, l_6) && tn_fits(INT64_C(0), 0, t_2, l_7), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_2; v5++) {
int64_t t_8 = (int64_t)v5;
int32_t t_9 = ((tn_u8 *)d_4)[(int64_t)v5];
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_5, 0)) tn_panic(1, 5100273700, t_10, l_5);
int32_t t_11 = ((tn_u8 *)d_5)[t_10];
int32_t t_12 = ((tn_u8 *)d_6)[(int64_t)v5];
int32_t t_13 = ((tn_u8 *)d_7)[(int64_t)v5];
((tn_u8 *)d_3)[t_8] = ((t_11 ^ t_12) ^ t_13);
}
} else {
for (v5 = 0; v5 < t_2; v5++) {
int64_t t_14 = (int64_t)v5;
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_4, 0)) tn_panic(1, 5100273700, t_15, l_4);
int32_t t_16 = ((tn_u8 *)d_4)[t_15];
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_5, 0)) tn_panic(1, 5100273700, t_17, l_5);
int32_t t_18 = ((tn_u8 *)d_5)[t_17];
int64_t t_19 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_6, 0)) tn_panic(1, 5100273700, t_19, l_6);
int32_t t_20 = ((tn_u8 *)d_6)[t_19];
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_7, 0)) tn_panic(1, 5100273700, t_21, l_7);
int32_t t_22 = ((tn_u8 *)d_7)[t_21];
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273700, t_14, l_3);
((tn_u8 *)d_3)[t_14] = ((t_18 ^ t_20) ^ t_22);
}

}

}
static void f_mix_key_lock(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
int64_t l_5 = v2->len; void *d_5 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4) && tn_fits(INT64_C(0), 0, t_2, l_5), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_2; v3++) {
int64_t t_6 = (int64_t)v3;
int32_t t_7 = ((tn_u8 *)d_4)[(int64_t)v3];
int32_t t_8 = ((tn_u8 *)d_5)[(int64_t)v3];
((tn_u8 *)d_3)[t_6] = (t_7 ^ t_8);
}
} else {
for (v3 = 0; v3 < t_2; v3++) {
int64_t t_9 = (int64_t)v3;
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_4, 0)) tn_panic(1, 5100273704, t_10, l_4);
int32_t t_11 = ((tn_u8 *)d_4)[t_10];
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_5, 0)) tn_panic(1, 5100273704, t_12, l_5);
int32_t t_13 = ((tn_u8 *)d_5)[t_12];
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_3, 0)) tn_panic(1, 5100273704, t_9, l_3);
((tn_u8 *)d_3)[t_9] = (t_11 ^ t_13);
}

}

}
static tn_str * f__hex_key_lock(tn_arr * v0) {
tn_arr * t_1 = f_hex_digests(v0, 0);
tn_str * t_2 = tn_str_bytes(t_1);
return t_2;
}
static tn_str * f_grant_text_key_lock(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
static const struct { int32_t len; char d[22]; } s_1 = { 21, { 123,34,115,99,104,101,109,97,34,58,49,44,34,98,117,105,108,100,34,58,34,0 } };
tn_str * t_2 = f__hex_key_lock(v0);
static const struct { int32_t len; char d[12]; } s_3 = { 11, { 34,44,34,110,111,110,99,101,34,58,34,0 } };
tn_str * t_4 = f__hex_key_lock(v1);
static const struct { int32_t len; char d[14]; } s_5 = { 13, { 34,44,34,119,114,97,112,112,101,100,34,58,34,0 } };
tn_str * t_6 = f__hex_key_lock(v2);
static const struct { int32_t len; char d[3]; } s_7 = { 2, { 34,125,0 } };
tn_str * t_8 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_2, ((tn_str *)&s_3), t_4, ((tn_str *)&s_5), t_6, ((tn_str *)&s_7) }, 7);
return t_8;
}
static tn_str * f_request_text_key_lock(tn_arr * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
tn_arr * t_2 = tn_split(v1, ((tn_str *)&s_1), 5100273717);
tn_arr *x_3 = t_2;
int64_t n_3 = x_3->len;
tn_str * *p_3 = x_3->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_3 = tn_arr_new(n_3, 8, 5100273717);
#else
tn_arr *t_3 = tn_arr_new(n_3, 4, 5100273717);
#endif
tn_str * *o_3 = t_3->p;
struct c_mesh_reduce_531 c_mesh_reduce_531 = { p_3, o_3 };
if (tn_par(w_mesh_reduce_495, &c_mesh_reduce_531, sizeof c_mesh_reduce_531, n_3, 31, 0)) {
#if __SIZEOF_POINTER__ == 8
t_3->len = tn_par_pack(o_3, 8);
#else
t_3->len = tn_par_pack(o_3, 4);
#endif
} else {
int64_t k_3 = 0;
for (int64_t i_3 = 0; i_3 < n_3; i_3++) {
v2 = p_3[i_3];
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 5100273717, t_4, v2->len);
int32_t t_5 = (uint8_t)v2->d[t_4];
uint8_t t_6 = f__is_plain_key_lock(t_5);
o_3[k_3] = v2; k_3 += t_6;
}
t_3->len = k_3;
}
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
tn_str * t_8 = tn_join(t_3, ((tn_str *)&s_7));
v3 = t_8;
static const struct { int32_t len; char d[22]; } s_9 = { 21, { 123,34,115,99,104,101,109,97,34,58,49,44,34,98,117,105,108,100,34,58,34,0 } };
tn_str * t_10 = f__hex_key_lock(v0);
static const struct { int32_t len; char d[11]; } s_11 = { 10, { 34,44,34,103,97,109,101,34,58,34,0 } };
static const struct { int32_t len; char d[3]; } s_12 = { 2, { 34,125,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_9), t_10, ((tn_str *)&s_11), v3, ((tn_str *)&s_12) }, 5);
return t_13;
}
static inline uint8_t f__is_plain_key_lock(int32_t v0) {
uint8_t t_1 = (v0 >= 97);
if (t_1) {
t_1 = (v0 <= 122);
}
uint8_t t_2 = t_1;
if (!t_2) {
uint8_t t_3 = (v0 >= 65);
if (t_3) {
t_3 = (v0 <= 90);
}
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = (v0 >= 48);
if (t_5) {
t_5 = (v0 <= 57);
}
t_4 = t_5;
}
uint8_t t_6 = t_4;
if (!t_6) {
t_6 = (v0 == 46);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v0 == 95);
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = (v0 == 45);
}
return t_8;
}
static tn_enum * f__field_key_lock(tn_str * v0, tn_str * v1) {
tn_str * v2;
int32_t v3;
int32_t v4;
tn_str * v5;
int32_t v6;
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 34,0 } };
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 34,0 } };
tn_str * t_3 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), v1, ((tn_str *)&s_2) }, 3);
v2 = t_3;
int32_t t_4 = tn_find(v0, v2);
v3 = t_4;
if ((v3 < 0)) {
return ((tn_enum *)&tags[1]);
}
int32_t t_5 = v2->len;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v3, t_5, &t_6), 0)) tn_panic(217, 5100273728, 0, 0);
int32_t t_7 = f__behind_space(v0, t_6);
v4 = t_7;
int32_t t_8 = v0->len;
uint8_t t_9 = (v4 == t_8);
if (!t_9) {
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 5100273729, t_10, v0->len);
int32_t t_11 = (uint8_t)v0->d[t_10];
t_9 = (t_11 != 58);
}
if (t_9) {
return ((tn_enum *)&tags[1]);
}
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_12), 0)) tn_panic(217, 5100273730, 0, 0);
int32_t t_13 = f__behind_space(v0, t_12);
v4 = t_13;
int32_t t_14 = v0->len;
uint8_t t_15 = (v4 == t_14);
if (!t_15) {
int64_t t_16 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 5100273731, t_16, v0->len);
int32_t t_17 = (uint8_t)v0->d[t_16];
t_15 = (t_17 != 34);
}
if (t_15) {
return ((tn_enum *)&tags[1]);
}
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_18), 0)) tn_panic(217, 5100273732, 0, 0);
tn_str * t_19 = tn_slice(v0, t_18, INT64_MAX, 5100273732);
v5 = t_19;
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 34,0 } };
int32_t t_21 = tn_find(v5, ((tn_str *)&s_20));
v6 = t_21;
if ((v6 < 0)) {
return ((tn_enum *)&tags[1]);
}
tn_str * t_22 = tn_slice(v5, 0, (int64_t)v6, 5100273735);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_23 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_23 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_23->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_23)->f0 = t_22;
#else
((V_ea9277c9_2 *)t_23)->f0 = t_22;
#endif
return t_23;
}
static inline int32_t f__behind_space(tn_str * v0, int32_t v1) {
int32_t v2;
v2 = v1;
for (;;) {
int32_t t_1 = v0->len;
uint8_t t_2 = (v2 < t_1);
if (t_2) {
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 5100273740, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
uint8_t t_5 = (t_4 == 32);
if (!t_5) {
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 5100273740, t_6, v0->len);
int32_t t_7 = (uint8_t)v0->d[t_6];
t_5 = (t_7 == 9);
}
uint8_t t_8 = t_5;
if (!t_8) {
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 5100273740, t_9, v0->len);
int32_t t_10 = (uint8_t)v0->d[t_9];
t_8 = (t_10 == 13);
}
uint8_t t_11 = t_8;
if (!t_11) {
int64_t t_12 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 5100273740, t_12, v0->len);
int32_t t_13 = (uint8_t)v0->d[t_12];
t_11 = (t_13 == 10);
}
t_2 = t_11;
}
if (!t_2) break;
v2 = (v2 + 1);
}


return v2;
}
static tn_str * f_read_grant_key_lock(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
tn_enum * v4;
tn_enum * v5;
tn_str * v6;
tn_arr * v7;
tn_str * v8;
tn_str * v9;
int32_t v10;
static const struct { int32_t len; char d[6]; } s_1 = { 5, { 110,111,110,99,101,0 } };
tn_enum * t_2 = f__field_key_lock(v0, ((tn_str *)&s_1));
v4 = t_2;
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 119,114,97,112,112,101,100,0 } };
tn_enum * t_4 = f__field_key_lock(v0, ((tn_str *)&s_3));
v5 = t_4;
uint8_t t_5;
tn_enum * t_6 = v4;
switch (t_6->tag) {
case INT64_C(0):
{
t_5 = 0;
break;
}
case INT64_C(1):
{
t_5 = 1;
break;
}
default: __builtin_unreachable();
}
uint8_t t_7 = t_5;
if (!t_7) {
uint8_t t_8;
tn_enum * t_9 = v5;
switch (t_9->tag) {
case INT64_C(0):
{
t_8 = 0;
break;
}
case INT64_C(1):
{
t_8 = 1;
break;
}
default: __builtin_unreachable();
}
t_7 = t_8;
}
if (t_7) {
static const struct { int32_t len; char d[38]; } s_10 = { 37, { 107,101,121,32,115,101,114,118,101,114,32,114,101,112,108,121,32,104,97,115,32,110,111,32,110,111,110,99,101,47,119,114,97,112,112,101,100,0 } };
return ((tn_str *)&s_10);
}
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 98,117,105,108,100,0 } };
tn_enum * t_12 = f__field_key_lock(v0, ((tn_str *)&s_11));
tn_enum * t_13 = t_12;
switch (t_13->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_2 *)t_13)->f0;
#else
v6 = ((V_ea9277c9_2 *)t_13)->f0;
#endif
tn_str * t_14 = f__hex_key_lock(v1);
if (((uint8_t)!tn_streq(v6, t_14))) {
static const struct { int32_t len; char d[38]; } s_15 = { 37, { 107,101,121,32,115,101,114,118,101,114,32,97,110,115,119,101,114,101,100,32,102,111,114,32,97,110,111,116,104,101,114,32,98,117,105,108,100,0 } };
return ((tn_str *)&s_15);
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
int32_t t_16 = v2->len;
tn_arr * t_17 = tn_del_arr_fill(t_16, &(uint8_t){ 0 }, 1, 5148, 5100273752);
v7 = t_17;
tn_str * t_18;
tn_enum * t_19 = v4;
switch (t_19->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_2 *)t_19)->f0;
#else
v8 = ((V_ea9277c9_2 *)t_19)->f0;
#endif
t_18 = v8;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_18 = ((tn_str *)&s_20);
break;
}
default: __builtin_unreachable();
}
uint8_t t_21 = f_from_hex_key_lock(t_18, v7);
uint8_t t_22 = (!t_21);
if (!t_22) {
tn_str * t_23;
tn_enum * t_24 = v5;
switch (t_24->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_2 *)t_24)->f0;
#else
v9 = ((V_ea9277c9_2 *)t_24)->f0;
#endif
t_23 = v9;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_25 = { 0, { 0 } };
t_23 = ((tn_str *)&s_25);
break;
}
default: __builtin_unreachable();
}
uint8_t t_26 = f_from_hex_key_lock(t_23, v3);
t_22 = (!t_26);
}
if (t_22) {
static const struct { int32_t len; char d[30]; } s_27 = { 29, { 107,101,121,32,115,101,114,118,101,114,32,114,101,112,108,121,32,105,115,32,109,97,108,102,111,114,109,101,100,0 } };
return ((tn_str *)&s_27);
}
int32_t t_28 = v7->len;
int32_t t_29 = t_28;
int64_t l_30 = v2->len; void *d_30 = (void *)v2->p;
int64_t l_31 = v7->len; void *d_31 = (void *)v7->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_29, l_30) && tn_fits(INT64_C(0), 0, t_29, l_31), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_29; v10++) {
int64_t t_32 = (int64_t)v10;
int32_t t_33 = ((tn_u8 *)d_31)[(int64_t)v10];
((tn_u8 *)d_30)[t_32] = t_33;
}
} else {
for (v10 = 0; v10 < t_29; v10++) {
int64_t t_34 = (int64_t)v10;
int64_t t_35 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 5100273754, t_35, l_31);
int32_t t_36 = ((tn_u8 *)d_31)[t_35];
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_30, 0)) tn_panic(1, 5100273754, t_34, l_30);
((tn_u8 *)d_30)[t_34] = t_36;
}

}

static const struct { int32_t len; char d[1]; } s_37 = { 0, { 0 } };
return ((tn_str *)&s_37);
}
static inline uint8_t f_from_hex_key_lock(tn_str * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = v0->len;
int32_t t_2 = v1->len;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(t_2, 2, &t_3), 0)) tn_panic(217, 5100273760, 0, 0);
if ((t_1 != t_3)) {
return 0;
}
tn_str * t_4 = v0;
int32_t t_5 = t_4->len;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) {
v2 = (uint8_t)t_4->d[it_4];
uint8_t t_6 = (v2 >= 48);
if (t_6) {
t_6 = (v2 <= 57);
}
uint8_t t_7 = t_6;
if (!t_7) {
uint8_t t_8 = (v2 >= 97);
if (t_8) {
t_8 = (v2 <= 102);
}
t_7 = t_8;
}
uint8_t t_9 = t_7;
if (!t_9) {
uint8_t t_10 = (v2 >= 65);
if (t_10) {
t_10 = (v2 <= 70);
}
t_9 = t_10;
}
if ((!t_9)) {
return 0;
}
}


int32_t t_11 = v1->len;
int32_t t_12 = t_11;
int64_t l_13 = v1->len; void *d_13 = (void *)v1->p;
int64_t l_14 = v0->len; void *d_14 = (void *)v0->d;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_12, l_13), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_12; v3++) {
int64_t t_15 = (int64_t)v3;
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t_16), 0)) tn_panic(217, 5100273762, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_14, 0)) tn_panic(1, 5100273762, t_17, l_14);
int32_t t_18 = (uint8_t)((char *)d_14)[t_17];
int32_t t_19 = f__digit_key_lock(t_18);
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t_20), 0)) tn_panic(217, 5100273762, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 1, &t_21), 0)) tn_panic(217, 5100273762, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_14, 0)) tn_panic(1, 5100273762, t_22, l_14);
int32_t t_23 = (uint8_t)((char *)d_14)[t_22];
int32_t t_24 = f__digit_key_lock(t_23);
int32_t t_25 = (((int32_t)((uint32_t)t_19 << (4 & 31))) | t_24);
if (__builtin_expect((uint8_t)t_25 != t_25, 0)) tn_panic(17, 5100273762, t_25, 1);
((tn_u8 *)d_13)[t_15] = t_25;
}
} else {
for (v3 = 0; v3 < t_12; v3++) {
int64_t t_26 = (int64_t)v3;
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t_27), 0)) tn_panic(217, 5100273762, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_14, 0)) tn_panic(1, 5100273762, t_28, l_14);
int32_t t_29 = (uint8_t)((char *)d_14)[t_28];
int32_t t_30 = f__digit_key_lock(t_29);
int32_t t_31; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t_31), 0)) tn_panic(217, 5100273762, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(t_31, 1, &t_32), 0)) tn_panic(217, 5100273762, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_14, 0)) tn_panic(1, 5100273762, t_33, l_14);
int32_t t_34 = (uint8_t)((char *)d_14)[t_33];
int32_t t_35 = f__digit_key_lock(t_34);
int32_t t_36 = (((int32_t)((uint32_t)t_30 << (4 & 31))) | t_35);
if (__builtin_expect((uint8_t)t_36 != t_36, 0)) tn_panic(17, 5100273762, t_36, 1);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_13, 0)) tn_panic(1, 5100273762, t_26, l_13);
((tn_u8 *)d_13)[t_26] = t_36;
}

}

return 1;
}
static inline int32_t f__digit_key_lock(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 <= 57);
switch (t_2) {
case INT64_C(1):
{
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(v0, 48, &t_3), 0)) tn_panic(217, 5100273766, 0, 0);
t_1 = t_3;
break;
}
default: {
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow((v0 | 32), 97, &t_4), 0)) tn_panic(217, 5100273766, 0, 0);
t_1 = (t_4 + 10);
break;
}
}
return t_1;
}
static inline uint8_t f_is_server_key_lock(tn_str * v0) {
int32_t v1;
tn_str * v2;
int32_t v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
if ((t_2 > 2048)) {
uint8_t t_3 = 0;
tn_release(mark); tn_del_out(dr_1); return t_3;
}
tn_str * t_4 = v0;
int32_t t_5 = t_4->len;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) {
v1 = (uint8_t)t_4->d[it_4];
uint8_t t_6 = (v1 <= 32);
if (!t_6) {
t_6 = (v1 >= 127);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v1 == 34);
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = (v1 == 39);
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = (v1 == 92);
}
uint8_t t_10 = t_9;
if (!t_10) {
t_10 = (v1 == 60);
}
uint8_t t_11 = t_10;
if (!t_11) {
t_11 = (v1 == 62);
}
if (t_11) {
uint8_t t_12 = 0;
tn_release(mark); tn_del_out(dr_1); return t_12;
}
}


static const struct { int32_t len; char d[9]; } s_13 = { 8, { 104,116,116,112,115,58,47,47,0 } };
uint8_t t_14 = tn_starts(v0, ((tn_str *)&s_13));
if (t_14) {
int32_t t_15 = v0->len;
uint8_t t_16 = (t_15 > 8);
if (t_16) {
int64_t t_17 = (int64_t)8;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 5100273772, t_17, v0->len);
int32_t t_18 = (uint8_t)v0->d[t_17];
t_16 = (t_18 != 47);
}
uint8_t t_19 = t_16;
tn_release(mark); tn_del_out(dr_1); return t_19;
}
static const struct { int32_t len; char d[17]; } s_20 = { 16, { 104,116,116,112,58,47,47,108,111,99,97,108,104,111,115,116,0 } };
static const struct { int32_t len; char d[17]; } s_21 = { 16, { 104,116,116,112,58,47,47,49,50,55,46,48,46,48,46,49,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_22 = tn_arr_new(2, 8, 5100273773);
#else
tn_arr * t_22 = tn_arr_new(2, 4, 5100273773);
#endif
((tn_str * *)t_22->p)[0] = ((tn_str *)&s_20);
((tn_str * *)t_22->p)[1] = ((tn_str *)&s_21);
tn_arr * t_23 = t_22;
int32_t t_24 = t_23->len;
int64_t l_25 = v0->len; void *d_25 = (void *)v0->d;
for (int64_t it_23 = 0; it_23 < t_24; it_23++) {
v2 = ((tn_str * *)t_23->p)[it_23];
int32_t t_26 = v2->len;
v3 = t_26;
uint8_t t_27 = tn_starts(v0, v2);
uint8_t t_28 = t_27;
if (t_28) {
int32_t t_29 = v0->len;
uint8_t t_30 = (t_29 == v3);
if (!t_30) {
int64_t t_31 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_25, 0)) tn_panic(1, 5100273775, t_31, l_25);
int32_t t_32 = (uint8_t)((char *)d_25)[t_31];
t_30 = (t_32 == 58);
}
uint8_t t_33 = t_30;
if (!t_33) {
int64_t t_34 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_25, 0)) tn_panic(1, 5100273775, t_34, l_25);
int32_t t_35 = (uint8_t)((char *)d_25)[t_34];
t_33 = (t_35 == 47);
}
t_28 = t_33;
}
if (t_28) {
uint8_t t_36 = 1;
tn_release(mark); tn_del_out(dr_1); return t_36;
}
}


uint8_t t_37 = 0;
tn_release(mark); tn_del_out(dr_1); return t_37;
}
static inline tn_str * f_refusal_key_lock(int32_t v0, uint8_t v1, tn_str * v2) {
if ((v0 == 0)) {
tn_str * t_1;
uint8_t t_2 = v1;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[34]; } s_3 = { 33, { 107,101,121,32,115,101,114,118,101,114,32,100,105,100,32,110,111,116,32,97,110,115,119,101,114,32,105,110,32,116,105,109,101,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
default: {
static const struct { int32_t len; char d[32]; } s_4 = { 31, { 110,111,32,99,111,110,110,101,99,116,105,111,110,32,116,111,32,116,104,101,32,107,101,121,32,115,101,114,118,101,114,0 } };
tn_str * t_5;
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
uint8_t t_7 = ((uint8_t)tn_streq(v2, ((tn_str *)&s_6)));
switch (t_7) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
t_5 = ((tn_str *)&s_8);
break;
}
default: {
static const struct { int32_t len; char d[3]; } s_9 = { 2, { 58,32,0 } };
tn_str * t_10 = tn_concat(((tn_str *)&s_9), v2);
t_5 = t_10;
break;
}
}
tn_str * t_11 = tn_concat(((tn_str *)&s_4), t_5);
t_1 = t_11;
break;
}
}
return t_1;
}
tn_str * t_12;
uint8_t t_13 = (v0 == 200);
switch (t_13) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
t_12 = ((tn_str *)&s_14);
break;
}
default: {
static const struct { int32_t len; char d[37]; } s_15 = { 36, { 107,101,121,32,115,101,114,118,101,114,32,114,101,102,117,115,101,100,32,97,99,116,105,118,97,116,105,111,110,32,40,72,84,84,80,32,0 } };
_Alignas(8) char b_16[72];
tn_str * t_17 = tn_str_int_at(b_16, v0);
static const struct { int32_t len; char d[2]; } s_18 = { 1, { 41,0 } };
tn_str * t_19 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_15), t_17, ((tn_str *)&s_18) }, 3);
t_12 = t_19;
break;
}
}
return t_12;
}
static tn_arr * f_patterns_pack_folder(tn_str * v0) {
tn_str * v1;
tn_str * v2;
tn_str * v3;
tn_str * v4;
tn_str * t_1;
tn_enum * t_2 = f_read_fs(v0, INT64_C(0), ((int64_t)((uint64_t)INT64_C(1) << (24 & 63))));
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_93a359bc_21 *)t_3)->f0;
#else
v1 = ((V_ea9277c9_21 *)t_3)->f0;
#endif
t_1 = v1;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
t_1 = ((tn_str *)&s_4);
break;
}
default: __builtin_unreachable();
}
v2 = t_1;
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 10,0 } };
tn_arr * t_6 = tn_split(v2, ((tn_str *)&s_5), 42463133705);
tn_arr *x_7 = t_6;
int64_t n_7 = x_7->len;
tn_str * *p_7 = x_7->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_7 = tn_arr_new(n_7, 8, 42463133705);
#else
tn_arr *t_7 = tn_arr_new(n_7, 4, 42463133705);
#endif
tn_str * *o_7 = t_7->p;
struct c_mesh_reduce_532 c_mesh_reduce_532 = { p_7, o_7 };
if (tn_par(w_mesh_reduce_496, &c_mesh_reduce_532, sizeof c_mesh_reduce_532, n_7, 0, 2)) {
} else {
for (int64_t i_7 = 0; i_7 < n_7; i_7++) {
v3 = p_7[i_7];
tn_str * t_8 = f_ignore_pattern(v3);
o_7[i_7] = t_8;
}
}
tn_arr *x_9 = t_7;
int64_t n_9 = x_9->len;
tn_str * *p_9 = x_9->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_9 = tn_arr_new(n_9, 8, 42463133705);
#else
tn_arr *t_9 = tn_arr_new(n_9, 4, 42463133705);
#endif
tn_str * *o_9 = t_9->p;
struct c_mesh_reduce_533 c_mesh_reduce_533 = { p_9, o_9 };
if (tn_par(w_mesh_reduce_497, &c_mesh_reduce_533, sizeof c_mesh_reduce_533, n_9, 24, 0)) {
#if __SIZEOF_POINTER__ == 8
t_9->len = tn_par_pack(o_9, 8);
#else
t_9->len = tn_par_pack(o_9, 4);
#endif
} else {
int64_t k_9 = 0;
for (int64_t i_9 = 0; i_9 < n_9; i_9++) {
v4 = p_9[i_9];
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
o_9[k_9] = v4; k_9 += ((uint8_t)!tn_streq(v4, ((tn_str *)&s_10)));
}
t_9->len = k_9;
}
return t_9;
}
static tn_arr * f_files_pack_folder(tn_str * v0, tn_arr * v1, uint8_t v2) {
tn_arr * v3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 42463133710);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 42463133710);
#endif
v3 = t_1;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
f__collect_pack_folder(v0, ((tn_str *)&s_2), v1, v2, v3);
tn_sort(v3, 10);
return v3;
}
static __attribute__((always_inline)) inline void f__collect_pack_folder__6(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4) {
tn_arr * v5;
tn_arr * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
uint8_t v10;
uint8_t v11;
S_fs_Info v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1;
tn_str * t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
uint8_t t_4 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_3)));
switch (t_4) {
case INT64_C(1):
{
t_2 = v0;
break;
}
default: {
tn_str * t_5 = f_join_fs(v0, v1);
t_2 = t_5;
break;
}
}
tn_enum * t_6 = f_list_fs(t_2);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_caa9cd69_14 *)t_7)->f0;
#else
v5 = ((V_9cbc26ad_14 *)t_7)->f0;
#endif
t_1 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(0, 8, 42463133717);
#else
tn_arr * t_8 = tn_arr_new(0, 4, 42463133717);
#endif
t_1 = t_8;
break;
}
default: __builtin_unreachable();
}
v6 = t_1;
tn_arr * t_9 = v6;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
for (int64_t it_9 = 0; it_9 < t_9->len; it_9++) { tn_release(m_10); tn_del_round(dr_11);
v7 = ((tn_str * *)t_9->p)[it_9];
tn_str * t_12;
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
uint8_t t_14 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_13)));
switch (t_14) {
case INT64_C(1):
{
t_12 = v7;
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 47,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_15), v7 }, 3);
t_12 = t_16;
break;
}
}
v8 = t_12;
tn_str * t_17 = f_join_fs(v0, v8);
v9 = t_17;
uint8_t t_18 = f_is_link_fs(v9);
v10 = t_18;
uint8_t t_19 = v10;
if (t_19) {
t_19 = (!v3);
}
if (t_19) {
continue;
}
uint8_t t_20 = f_is_dir(v9);
v11 = t_20;
uint8_t t_21 = f_ignored(v2, v8, v11);
if (t_21) {
continue;
}
if (v11) {
if ((!v10)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_pack_folder(v0, v8, v2, v3, v4);
}
continue;
}
tn_enum * t_22 = f_info_fs(v9);
tn_enum * t_23 = t_22;
switch (t_23->tag) {
case INT64_C(0):
{
v12 = ((V_1a52e676 *)t_23)->f0;
uint8_t t_24 = v12.f3;
if (t_24) {
tn_str * t_25 = tn_keep_ks(v8, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v4->p)[v4->len++] = t_25;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_10); tn_del_round(dr_11);
tn_side_exit(&sv0); tn_del_out(dr_11);
}
static __attribute__((always_inline)) inline void f__collect_pack_folder__5(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4) {
tn_arr * v5;
tn_arr * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
uint8_t v10;
uint8_t v11;
S_fs_Info v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1;
tn_str * t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
uint8_t t_4 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_3)));
switch (t_4) {
case INT64_C(1):
{
t_2 = v0;
break;
}
default: {
tn_str * t_5 = f_join_fs(v0, v1);
t_2 = t_5;
break;
}
}
tn_enum * t_6 = f_list_fs(t_2);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_caa9cd69_14 *)t_7)->f0;
#else
v5 = ((V_9cbc26ad_14 *)t_7)->f0;
#endif
t_1 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(0, 8, 42463133717);
#else
tn_arr * t_8 = tn_arr_new(0, 4, 42463133717);
#endif
t_1 = t_8;
break;
}
default: __builtin_unreachable();
}
v6 = t_1;
tn_arr * t_9 = v6;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
for (int64_t it_9 = 0; it_9 < t_9->len; it_9++) { tn_release(m_10); tn_del_round(dr_11);
v7 = ((tn_str * *)t_9->p)[it_9];
tn_str * t_12;
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
uint8_t t_14 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_13)));
switch (t_14) {
case INT64_C(1):
{
t_12 = v7;
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 47,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_15), v7 }, 3);
t_12 = t_16;
break;
}
}
v8 = t_12;
tn_str * t_17 = f_join_fs(v0, v8);
v9 = t_17;
uint8_t t_18 = f_is_link_fs(v9);
v10 = t_18;
uint8_t t_19 = v10;
if (t_19) {
t_19 = (!v3);
}
if (t_19) {
continue;
}
uint8_t t_20 = f_is_dir(v9);
v11 = t_20;
uint8_t t_21 = f_ignored(v2, v8, v11);
if (t_21) {
continue;
}
if (v11) {
if ((!v10)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_pack_folder__6(v0, v8, v2, v3, v4);
}
continue;
}
tn_enum * t_22 = f_info_fs(v9);
tn_enum * t_23 = t_22;
switch (t_23->tag) {
case INT64_C(0):
{
v12 = ((V_1a52e676 *)t_23)->f0;
uint8_t t_24 = v12.f3;
if (t_24) {
tn_str * t_25 = tn_keep_ks(v8, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v4->p)[v4->len++] = t_25;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_10); tn_del_round(dr_11);
tn_side_exit(&sv0); tn_del_out(dr_11);
}
static __attribute__((always_inline)) inline void f__collect_pack_folder__4(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4) {
tn_arr * v5;
tn_arr * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
uint8_t v10;
uint8_t v11;
S_fs_Info v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1;
tn_str * t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
uint8_t t_4 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_3)));
switch (t_4) {
case INT64_C(1):
{
t_2 = v0;
break;
}
default: {
tn_str * t_5 = f_join_fs(v0, v1);
t_2 = t_5;
break;
}
}
tn_enum * t_6 = f_list_fs(t_2);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_caa9cd69_14 *)t_7)->f0;
#else
v5 = ((V_9cbc26ad_14 *)t_7)->f0;
#endif
t_1 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(0, 8, 42463133717);
#else
tn_arr * t_8 = tn_arr_new(0, 4, 42463133717);
#endif
t_1 = t_8;
break;
}
default: __builtin_unreachable();
}
v6 = t_1;
tn_arr * t_9 = v6;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
for (int64_t it_9 = 0; it_9 < t_9->len; it_9++) { tn_release(m_10); tn_del_round(dr_11);
v7 = ((tn_str * *)t_9->p)[it_9];
tn_str * t_12;
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
uint8_t t_14 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_13)));
switch (t_14) {
case INT64_C(1):
{
t_12 = v7;
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 47,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_15), v7 }, 3);
t_12 = t_16;
break;
}
}
v8 = t_12;
tn_str * t_17 = f_join_fs(v0, v8);
v9 = t_17;
uint8_t t_18 = f_is_link_fs(v9);
v10 = t_18;
uint8_t t_19 = v10;
if (t_19) {
t_19 = (!v3);
}
if (t_19) {
continue;
}
uint8_t t_20 = f_is_dir(v9);
v11 = t_20;
uint8_t t_21 = f_ignored(v2, v8, v11);
if (t_21) {
continue;
}
if (v11) {
if ((!v10)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_pack_folder__5(v0, v8, v2, v3, v4);
}
continue;
}
tn_enum * t_22 = f_info_fs(v9);
tn_enum * t_23 = t_22;
switch (t_23->tag) {
case INT64_C(0):
{
v12 = ((V_1a52e676 *)t_23)->f0;
uint8_t t_24 = v12.f3;
if (t_24) {
tn_str * t_25 = tn_keep_ks(v8, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v4->p)[v4->len++] = t_25;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_10); tn_del_round(dr_11);
tn_side_exit(&sv0); tn_del_out(dr_11);
}
static __attribute__((always_inline)) inline void f__collect_pack_folder__3(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4) {
tn_arr * v5;
tn_arr * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
uint8_t v10;
uint8_t v11;
S_fs_Info v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1;
tn_str * t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
uint8_t t_4 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_3)));
switch (t_4) {
case INT64_C(1):
{
t_2 = v0;
break;
}
default: {
tn_str * t_5 = f_join_fs(v0, v1);
t_2 = t_5;
break;
}
}
tn_enum * t_6 = f_list_fs(t_2);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_caa9cd69_14 *)t_7)->f0;
#else
v5 = ((V_9cbc26ad_14 *)t_7)->f0;
#endif
t_1 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(0, 8, 42463133717);
#else
tn_arr * t_8 = tn_arr_new(0, 4, 42463133717);
#endif
t_1 = t_8;
break;
}
default: __builtin_unreachable();
}
v6 = t_1;
tn_arr * t_9 = v6;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
for (int64_t it_9 = 0; it_9 < t_9->len; it_9++) { tn_release(m_10); tn_del_round(dr_11);
v7 = ((tn_str * *)t_9->p)[it_9];
tn_str * t_12;
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
uint8_t t_14 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_13)));
switch (t_14) {
case INT64_C(1):
{
t_12 = v7;
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 47,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_15), v7 }, 3);
t_12 = t_16;
break;
}
}
v8 = t_12;
tn_str * t_17 = f_join_fs(v0, v8);
v9 = t_17;
uint8_t t_18 = f_is_link_fs(v9);
v10 = t_18;
uint8_t t_19 = v10;
if (t_19) {
t_19 = (!v3);
}
if (t_19) {
continue;
}
uint8_t t_20 = f_is_dir(v9);
v11 = t_20;
uint8_t t_21 = f_ignored(v2, v8, v11);
if (t_21) {
continue;
}
if (v11) {
if ((!v10)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_pack_folder__4(v0, v8, v2, v3, v4);
}
continue;
}
tn_enum * t_22 = f_info_fs(v9);
tn_enum * t_23 = t_22;
switch (t_23->tag) {
case INT64_C(0):
{
v12 = ((V_1a52e676 *)t_23)->f0;
uint8_t t_24 = v12.f3;
if (t_24) {
tn_str * t_25 = tn_keep_ks(v8, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v4->p)[v4->len++] = t_25;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_10); tn_del_round(dr_11);
tn_side_exit(&sv0); tn_del_out(dr_11);
}
static __attribute__((always_inline)) inline void f__collect_pack_folder__2(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4) {
tn_arr * v5;
tn_arr * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
uint8_t v10;
uint8_t v11;
S_fs_Info v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1;
tn_str * t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
uint8_t t_4 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_3)));
switch (t_4) {
case INT64_C(1):
{
t_2 = v0;
break;
}
default: {
tn_str * t_5 = f_join_fs(v0, v1);
t_2 = t_5;
break;
}
}
tn_enum * t_6 = f_list_fs(t_2);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_caa9cd69_14 *)t_7)->f0;
#else
v5 = ((V_9cbc26ad_14 *)t_7)->f0;
#endif
t_1 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(0, 8, 42463133717);
#else
tn_arr * t_8 = tn_arr_new(0, 4, 42463133717);
#endif
t_1 = t_8;
break;
}
default: __builtin_unreachable();
}
v6 = t_1;
tn_arr * t_9 = v6;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
for (int64_t it_9 = 0; it_9 < t_9->len; it_9++) { tn_release(m_10); tn_del_round(dr_11);
v7 = ((tn_str * *)t_9->p)[it_9];
tn_str * t_12;
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
uint8_t t_14 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_13)));
switch (t_14) {
case INT64_C(1):
{
t_12 = v7;
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 47,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_15), v7 }, 3);
t_12 = t_16;
break;
}
}
v8 = t_12;
tn_str * t_17 = f_join_fs(v0, v8);
v9 = t_17;
uint8_t t_18 = f_is_link_fs(v9);
v10 = t_18;
uint8_t t_19 = v10;
if (t_19) {
t_19 = (!v3);
}
if (t_19) {
continue;
}
uint8_t t_20 = f_is_dir(v9);
v11 = t_20;
uint8_t t_21 = f_ignored(v2, v8, v11);
if (t_21) {
continue;
}
if (v11) {
if ((!v10)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_pack_folder__3(v0, v8, v2, v3, v4);
}
continue;
}
tn_enum * t_22 = f_info_fs(v9);
tn_enum * t_23 = t_22;
switch (t_23->tag) {
case INT64_C(0):
{
v12 = ((V_1a52e676 *)t_23)->f0;
uint8_t t_24 = v12.f3;
if (t_24) {
tn_str * t_25 = tn_keep_ks(v8, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v4->p)[v4->len++] = t_25;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_10); tn_del_round(dr_11);
tn_side_exit(&sv0); tn_del_out(dr_11);
}
static __attribute__((always_inline)) inline void f__collect_pack_folder__1(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4) {
tn_arr * v5;
tn_arr * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
uint8_t v10;
uint8_t v11;
S_fs_Info v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1;
tn_str * t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
uint8_t t_4 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_3)));
switch (t_4) {
case INT64_C(1):
{
t_2 = v0;
break;
}
default: {
tn_str * t_5 = f_join_fs(v0, v1);
t_2 = t_5;
break;
}
}
tn_enum * t_6 = f_list_fs(t_2);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_caa9cd69_14 *)t_7)->f0;
#else
v5 = ((V_9cbc26ad_14 *)t_7)->f0;
#endif
t_1 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(0, 8, 42463133717);
#else
tn_arr * t_8 = tn_arr_new(0, 4, 42463133717);
#endif
t_1 = t_8;
break;
}
default: __builtin_unreachable();
}
v6 = t_1;
tn_arr * t_9 = v6;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
for (int64_t it_9 = 0; it_9 < t_9->len; it_9++) { tn_release(m_10); tn_del_round(dr_11);
v7 = ((tn_str * *)t_9->p)[it_9];
tn_str * t_12;
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
uint8_t t_14 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_13)));
switch (t_14) {
case INT64_C(1):
{
t_12 = v7;
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 47,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_15), v7 }, 3);
t_12 = t_16;
break;
}
}
v8 = t_12;
tn_str * t_17 = f_join_fs(v0, v8);
v9 = t_17;
uint8_t t_18 = f_is_link_fs(v9);
v10 = t_18;
uint8_t t_19 = v10;
if (t_19) {
t_19 = (!v3);
}
if (t_19) {
continue;
}
uint8_t t_20 = f_is_dir(v9);
v11 = t_20;
uint8_t t_21 = f_ignored(v2, v8, v11);
if (t_21) {
continue;
}
if (v11) {
if ((!v10)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_pack_folder__2(v0, v8, v2, v3, v4);
}
continue;
}
tn_enum * t_22 = f_info_fs(v9);
tn_enum * t_23 = t_22;
switch (t_23->tag) {
case INT64_C(0):
{
v12 = ((V_1a52e676 *)t_23)->f0;
uint8_t t_24 = v12.f3;
if (t_24) {
tn_str * t_25 = tn_keep_ks(v8, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v4->p)[v4->len++] = t_25;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_10); tn_del_round(dr_11);
tn_side_exit(&sv0); tn_del_out(dr_11);
}
static void f__collect_pack_folder(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4) {
tn_arr * v5;
tn_arr * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
uint8_t v10;
uint8_t v11;
S_fs_Info v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1;
tn_str * t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
uint8_t t_4 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_3)));
switch (t_4) {
case INT64_C(1):
{
t_2 = v0;
break;
}
default: {
tn_str * t_5 = f_join_fs(v0, v1);
t_2 = t_5;
break;
}
}
tn_enum * t_6 = f_list_fs(t_2);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_caa9cd69_14 *)t_7)->f0;
#else
v5 = ((V_9cbc26ad_14 *)t_7)->f0;
#endif
t_1 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(0, 8, 42463133717);
#else
tn_arr * t_8 = tn_arr_new(0, 4, 42463133717);
#endif
t_1 = t_8;
break;
}
default: __builtin_unreachable();
}
v6 = t_1;
tn_arr * t_9 = v6;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
for (int64_t it_9 = 0; it_9 < t_9->len; it_9++) { tn_release(m_10); tn_del_round(dr_11);
v7 = ((tn_str * *)t_9->p)[it_9];
tn_str * t_12;
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
uint8_t t_14 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_13)));
switch (t_14) {
case INT64_C(1):
{
t_12 = v7;
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 47,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_15), v7 }, 3);
t_12 = t_16;
break;
}
}
v8 = t_12;
tn_str * t_17 = f_join_fs(v0, v8);
v9 = t_17;
uint8_t t_18 = f_is_link_fs(v9);
v10 = t_18;
uint8_t t_19 = v10;
if (t_19) {
t_19 = (!v3);
}
if (t_19) {
continue;
}
uint8_t t_20 = f_is_dir(v9);
v11 = t_20;
uint8_t t_21 = f_ignored(v2, v8, v11);
if (t_21) {
continue;
}
if (v11) {
if ((!v10)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_pack_folder__1(v0, v8, v2, v3, v4);
}
continue;
}
tn_enum * t_22 = f_info_fs(v9);
tn_enum * t_23 = t_22;
switch (t_23->tag) {
case INT64_C(0):
{
v12 = ((V_1a52e676 *)t_23)->f0;
uint8_t t_24 = v12.f3;
if (t_24) {
tn_str * t_25 = tn_keep_ks(v8, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v4->p)[v4->len++] = t_25;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_10); tn_del_round(dr_11);
tn_side_exit(&sv0); tn_del_out(dr_11);
}
static tn_enum * f_list_fs(tn_str * v0) {
int64_t v1;
tn_arr * v2;
tn_str * t_1 = f_whole_core_n(v0);
int64_t t_2 = f_list_core(t_1);
v1 = t_2;
if ((v1 < INT64_C(0))) {
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 108,105,115,116,0 } };
tn_str * t_4 = f_why_core(((tn_str *)&s_3), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_23));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_23));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_5)->f0 = t_4;
#else
((V_ea9277c9_23 *)t_5)->f0 = t_4;
#endif
return t_5;
}
if ((v1 == INT64_C(0))) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(0, 8, 19713228822);
#else
tn_arr * t_6 = tn_arr_new(0, 4, 19713228822);
#endif
v2 = t_6;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_caa9cd69_14));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_9cbc26ad_14));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_14 *)t_7)->f0 = v2;
#else
((V_9cbc26ad_14 *)t_7)->f0 = v2;
#endif
return t_7;
}
tn_str * t_8 = f_text_core_n();
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 47,0 } };
tn_arr * t_10 = tn_split(t_8, ((tn_str *)&s_9), 19713228825);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_caa9cd69_14));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_9cbc26ad_14));
#endif
t_11->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_14 *)t_11)->f0 = t_10;
#else
((V_9cbc26ad_14 *)t_11)->f0 = t_10;
#endif
return t_11;
}
static inline tn_str * f_join_fs(tn_str * v0, tn_str * v1) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
if (!t_2) {
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 47,0 } };
uint8_t t_4 = tn_starts(v1, ((tn_str *)&s_3));
t_2 = t_4;
}
if (t_2) {
return v1;
}
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s_5)))) {
return v0;
}
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 47,0 } };
uint8_t t_7 = tn_ends(v0, ((tn_str *)&s_6));
if (t_7) {
tn_str * t_8 = tn_concat(v0, v1);
return t_8;
}
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 47,0 } };
tn_str * t_10 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_9), v1 }, 3);
return t_10;
}
static tn_enum * f_info_fs(tn_str * v0) {
tn_arr * v1;
tn_arr * t_1 = tn_del_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 5157, 19713228951);
v1 = t_1;
tn_str * t_2 = f_whole_core_n(v0);
int32_t t_3 = f_stat_core(t_2, v1);
if ((t_3 != 0)) {
static const struct { int32_t len; char d[20]; } s_4 = { 19, { 114,101,97,100,32,116,104,101,32,100,101,116,97,105,108,115,32,111,102,0 } };
tn_str * t_5 = f_why_core(((tn_str *)&s_4), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_293));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_293));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_293 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_293 *)t_6)->f0 = t_5;
#endif
return t_6;
}
S_fs_Info t_7 = f_info_core(v1);
tn_enum * t_8 = tn_alloc(sizeof(V_1a52e676));
t_8->tag = 0;
((V_1a52e676 *)t_8)->f0 = t_7;
return t_8;
}
static inline uint8_t f_is_dir(tn_str * v0) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_str * t_2 = f_whole_core_n(v0);
int32_t t_3 = f_kind_core(t_2);
uint8_t t_4 = (t_3 == 2);
tn_release(mark); tn_del_out(dr_1); return t_4;
}
static inline uint8_t f_is_link_fs(tn_str * v0) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_str * t_2 = f_whole_core_n(v0);
int32_t t_3 = f_is_link_core(t_2);
uint8_t t_4 = (t_3 > 0);
tn_release(mark); tn_del_out(dr_1); return t_4;
}
static tn_enum * f_read_fs(tn_str * v0, int64_t v1, int64_t v2) {
tn_str * v3;
tn_str * t_1 = f_whole_core_n(v0);
tn_str * t_2 = f_read_core(v1, v2, t_1);
v3 = t_2;
int32_t t_3 = f_read_failed();
if ((t_3 != 0)) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 114,101,97,100,0 } };
tn_str * t_5 = f_why_core(((tn_str *)&s_4), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_22 *)t_6)->f0 = t_5;
#endif
return t_6;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_7)->f0 = v3;
#else
((V_ea9277c9_21 *)t_7)->f0 = v3;
#endif
return t_7;
}
static inline int64_t f_list_core(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_list(s0); }
static inline tn_str * f_text_core_n(void) { return tn_from_cstr(x_fdg_fs_text()); }
static inline tn_str * f_error(void) { return tn_from_cstr(x_fdg_fs_error()); }
static inline int32_t f_stat_core(tn_str * v0, tn_arr * v1) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_stat(s0, v1->p); }
static inline int32_t f_kind_core(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_kind(s0); }
static inline int32_t f_is_link_core(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_is_link(s0); }
static inline tn_str * f_read_core(int64_t v0, int64_t v1, tn_str * v2) { char b2[64]; char *s2 = tn_cstr_at(v2, b2, 2); return tn_from_cstr(x_fdg_fs_read(v0, v1, s2)); }
static inline int32_t f_read_failed(void) { return x_fdg_fs_read_failed(); }
static inline tn_str * f_whole_core_n(tn_str * v0) {
tn_str * t_1;
tn_str * t_2 = tn_chr(0, 21927821356);
uint8_t t_3 = tn_find(v0, t_2) >= 0;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
t_1 = ((tn_str *)&s_5);
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static tn_str * f_why_core(tn_str * v0, tn_str * v1) {
static const struct { int32_t len; char d[12]; } s_1 = { 11, { 102,115,58,32,99,97,110,110,111,116,32,0 } };
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 32,0 } };
static const struct { int32_t len; char d[3]; } s_3 = { 2, { 58,32,0 } };
tn_str * t_4 = f_error();
tn_str * t_5 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), v0, ((tn_str *)&s_2), v1, ((tn_str *)&s_3), t_4 }, 6);
return t_5;
}
static inline S_fs_Info f_info_core(tn_arr * v0) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 21927821363, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 21927821363, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 21927821363, t_5, v0->len);
int64_t t_6 = ((int64_t *)v0->p)[t_5];
int64_t t_7 = (int64_t)3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 21927821363, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 21927821363, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
int64_t t_11 = (int64_t)4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 21927821363, t_11, v0->len);
int64_t t_12 = ((int64_t *)v0->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 21927821363, t_12, 4);
S_fs_Info t_13 = (S_fs_Info){ .f0 = t_2, .f1 = (((double)t_4) + (((double)t_6) / (1000000000.0))), .f2 = (t_8 == INT64_C(2)), .f3 = (t_10 == INT64_C(1)), .f4 = ((int32_t)t_12) };
return t_13;
}
typedef uint8_t LoadState;
enum { LoadState_ABSENT = 0, LoadState_QUEUED = 1, LoadState_LOADING = 2, LoadState_CHECKING = 3, LoadState_READY = 4, LoadState_FAILED = 5 };
typedef uint8_t LoadAsk;
enum { LoadAsk_START = 0, LoadAsk_LOADED = 1, LoadAsk_OPEN = 2, LoadAsk_READ = 3, LoadAsk_MATCHES = 4, LoadAsk_STORE = 5, LoadAsk_DROP = 6 };
typedef struct ChunkLoad { LoadState state; int32_t source; int64_t got; int64_t size; } ChunkLoad; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(ChunkLoad) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ChunkLoad) == 8);
FL_STATIC_ASSERT(offsetof(ChunkLoad, state) == 0);
FL_STATIC_ASSERT(offsetof(ChunkLoad, source) == 4);
FL_STATIC_ASSERT(offsetof(ChunkLoad, got) == 8);
FL_STATIC_ASSERT(offsetof(ChunkLoad, size) == 16);
typedef struct LoadTotals { int64_t total; int64_t here; int32_t chunks; int32_t ready; int32_t active; int32_t failed; bool busy; } LoadTotals; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(LoadTotals) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(LoadTotals) == 8);
FL_STATIC_ASSERT(offsetof(LoadTotals, total) == 0);
FL_STATIC_ASSERT(offsetof(LoadTotals, here) == 8);
FL_STATIC_ASSERT(offsetof(LoadTotals, chunks) == 16);
FL_STATIC_ASSERT(offsetof(LoadTotals, ready) == 20);
FL_STATIC_ASSERT(offsetof(LoadTotals, active) == 24);
FL_STATIC_ASSERT(offsetof(LoadTotals, failed) == 28);
FL_STATIC_ASSERT(offsetof(LoadTotals, busy) == 32);
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ChunkLoad
#define FL_TYPE_fl_arr_ChunkLoad
typedef struct { ChunkLoad *ptr; int64_t len; } fl_arr_ChunkLoad;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ChunkLoad) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_LoadAsk_int_long__long
#define FL_TYPE_fl_fn_LoadAsk_int_long__long
typedef struct { int64_t (*fn)(void *ctx, LoadAsk, int32_t, int64_t); void *ctx; } fl_fn_LoadAsk_int_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_LoadAsk_int_long__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_str__void
#define FL_TYPE_fl_fn_int_str__void
typedef struct { void (*fn)(void *ctx, int32_t, fl_str); void *ctx; } fl_fn_int_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str__void) == FL_ALIGNOF(void *));
#endif
fl_str nemi_fdg_chunk_state_name(int32_t state);
fl_str nemi_fdg_chunk_content_name(int64_t content);
fl_str nemi_fdg_chunk_address(fl_str source, fl_str content, fl_str name);
fl_str nemi_fdg_chunk_scheme(fl_str from);
bool nemi_fdg_chunk_wish(fl_arr_ChunkLoad loads, int32_t i);
void nemi_fdg_chunk_round(fl_arr_ChunkLoad loads, fl_arr_str names, int32_t sources, int32_t most, int64_t step, fl_fn_LoadAsk_int_long__long ask, fl_fn_int_str__void why);
LoadTotals nemi_fdg_chunk_totals(fl_arr_ChunkLoad loads);
int32_t nemi_fdg_package_newest(fl_arr_str names);
bool nemi_fdg_key_is_order(fl_arr_u8 order);
int32_t nemi_fdg_key_shuffle(fl_arr_u8 order, int32_t left, fl_arr_u8 random);
void nemi_fdg_key_lock(fl_arr_u8 a0, fl_arr_u8 key, fl_arr_u8 share, fl_arr_u8 order, fl_arr_u8 pad);
void nemi_fdg_key_unlock(fl_arr_u8 a0, fl_arr_u8 stored, fl_arr_u8 share, fl_arr_u8 order, fl_arr_u8 pad);
void nemi_fdg_key_mix(fl_arr_u8 a0, fl_arr_u8 a, fl_arr_u8 b);
fl_str nemi_fdg_key_grant_text(fl_arr_u8 build, fl_arr_u8 once, fl_arr_u8 wrapped);
fl_str nemi_fdg_key_request_text(fl_arr_u8 build, fl_str game);
fl_str nemi_fdg_key_read_grant(fl_str body, fl_arr_u8 build, fl_arr_u8 once, fl_arr_u8 wrapped);
bool nemi_fdg_key_from_hex(fl_str text, fl_arr_u8 a1);
bool nemi_fdg_key_is_server(fl_str url);
fl_str nemi_fdg_key_refusal(int32_t status, bool late, fl_str error);
fl_arr_str nemi_fdg_pack_patterns(fl_str path);
fl_arr_str nemi_fdg_pack_files(fl_str dir, fl_arr_str ignore, bool links);
static inline LoadTotals fl_out_LoadTotals(S_chunk_loads_LoadTotals v) { LoadTotals r; memcpy(&r, &v, sizeof r); return r; }
static int64_t fl_tramp_a5cf4ffe(void *self, uint8_t b0, int32_t b1, int64_t b2) {
	int64_t r = ((int64_t (*)(void *, LoadAsk, int32_t, int64_t))((void **)self)[1])(((void **)self)[2], (LoadAsk)(b0), (int32_t)(b1), (int64_t)(b2));
	return (int64_t)(r);
}
static void fl_tramp_cc37c39f(void *self, int32_t b0, tn_str * b1) {
	((void (*)(void *, int32_t, fl_str))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (fl_str){ tn_lib_cstr(b1), (b1)->len });
}
__attribute__((visibility("default"))) fl_str nemi_fdg_chunk_state_name(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_state_name_pack(q0);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_chunk_content_name(int64_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		tn_str * x = f_content_name_pack(q0);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_chunk_address(fl_str fl_a0, fl_str fl_a1, fl_str fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		tn_str * x = f_address_pack(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_chunk_scheme(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * x = f_scheme_pack(q0);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_chunk_wish(fl_arr_ChunkLoad fl_a0, int32_t fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_wish_pack(&s0, (int32_t)(fl_a1));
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
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_chunk_loads_ChunkLoad));
		uint8_t x = f_wish_pack(q0, q1);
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
__attribute__((visibility("default"))) void nemi_fdg_chunk_round(fl_arr_ChunkLoad fl_a0, fl_arr_str fl_a1, int32_t fl_a2, int32_t fl_a3, int64_t fl_a4, fl_fn_LoadAsk_int_long__long fl_a5, fl_fn_int_str__void fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		void * q5 = tn_lib_closure((void *)fl_tramp_a5cf4ffe, (void *)(fl_a5).fn, (fl_a5).ctx);
		void * q6 = tn_lib_closure((void *)fl_tramp_cc37c39f, (void *)(fl_a6).fn, (fl_a6).ctx);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_chunk_loads_ChunkLoad));
		f_round_pack(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) LoadTotals nemi_fdg_chunk_totals(fl_arr_ChunkLoad fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_chunk_loads_ChunkLoad));
		S_chunk_loads_LoadTotals x = f_totals_pack(q0);
		tn_lib_ok();
		LoadTotals r = fl_out_LoadTotals(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	LoadTotals r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_package_newest(fl_arr_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		int32_t x = f_newest_pack(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_key_is_order(fl_arr_u8 fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_is_order_pack(&s0);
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
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		uint8_t x = f_is_order_pack(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_key_shuffle(fl_arr_u8 fl_a0, int32_t fl_a1, fl_arr_u8 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		int32_t x = f_shuffle_pack(q0, q1, q2);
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
__attribute__((visibility("default"))) void nemi_fdg_key_lock(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1, fl_arr_u8 fl_a2, fl_arr_u8 fl_a3, fl_arr_u8 fl_a4) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len) && tn_lib_whole(fl_a3.ptr, fl_a3.len) && tn_lib_whole(fl_a4.ptr, fl_a4.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_arr s3 = { (tn_len)fl_a3.len, (tn_len)fl_a3.len, (void *)fl_a3.ptr };
		tn_arr s4 = { (tn_len)fl_a4.len, (tn_len)fl_a4.len, (void *)fl_a4.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_lock_pack(&s0, &s1, &s2, &s3, &s4);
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
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		f_lock_pack(q0, q1, q2, q3, q4);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_key_unlock(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1, fl_arr_u8 fl_a2, fl_arr_u8 fl_a3, fl_arr_u8 fl_a4) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len) && tn_lib_whole(fl_a3.ptr, fl_a3.len) && tn_lib_whole(fl_a4.ptr, fl_a4.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_arr s3 = { (tn_len)fl_a3.len, (tn_len)fl_a3.len, (void *)fl_a3.ptr };
		tn_arr s4 = { (tn_len)fl_a4.len, (tn_len)fl_a4.len, (void *)fl_a4.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_unlock_pack(&s0, &s1, &s2, &s3, &s4);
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
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		f_unlock_pack(q0, q1, q2, q3, q4);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_key_mix(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1, fl_arr_u8 fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_mix_pack(&s0, &s1, &s2);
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
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		f_mix_pack(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_key_grant_text(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1, fl_arr_u8 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		tn_str * x = f_grant_text_pack(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_key_request_text(fl_arr_u8 fl_a0, fl_str fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_str * x = f_request_text_pack(q0, q1);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_key_read_grant(fl_str fl_a0, fl_arr_u8 fl_a1, fl_arr_u8 fl_a2, fl_arr_u8 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int room = tn_lib_room(3);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_str * x = f_read_grant_pack(q0, q1, q2, q3);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_key_from_hex(fl_str fl_a0, fl_arr_u8 fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_brief(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_lib_text s0;
		tn_lib_fill(&s0, fl_a0.ptr, fl_a0.len);
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_from_hex_pack((tn_str *)&s0, &s1);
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
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		uint8_t x = f_from_hex_pack(q0, q1);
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
__attribute__((visibility("default"))) bool nemi_fdg_key_is_server(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t x = f_is_server_pack(q0);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_key_refusal(int32_t fl_a0, bool fl_a1, fl_str fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		tn_str * x = f_refusal_pack(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_pack_patterns(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_arr * x = f_patterns_pack(q0);
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_pack_files(fl_str fl_a0, fl_arr_str fl_a1, bool fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_arr * x = f_files_pack(q0, q1, q2);
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
