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
typedef struct S_pack_compression__Result S_pack_compression__Result;
typedef struct S_compress_Bits S_compress_Bits;
typedef struct S_compress_Coder S_compress_Coder;
typedef struct S_compress_Encoder S_compress_Encoder;
typedef struct S_compress__Match S_compress__Match;
typedef struct S_compress__Choice S_compress__Choice;
typedef struct S_fs_Info S_fs_Info;
typedef struct S_codes_Codes S_codes_Codes;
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
struct S_compress__Match { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_compress__Match) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_compress__Match, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_compress__Match, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_compress__Match, f2) == 8, "layout");
_Static_assert(sizeof(struct S_compress__Match) == 12, "layout");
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
struct S_pack_compression__Result { tn_str * f1; int32_t f0; };
_Static_assert((sizeof(struct S_pack_compression__Result) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_pack_compression__Result, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pack_compression__Result, f0) == 8, "layout");
struct S_compress_Bits { tn_arr * f0; uint64_t f2; tn_arr * f4; int32_t f1; int32_t f3; int32_t f5; };
_Static_assert((sizeof(struct S_compress_Bits) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Bits, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Bits, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Bits, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Bits, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Bits, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Bits, f5) == 32, "layout");
struct S_compress_Coder { tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; int32_t f0; };
_Static_assert((sizeof(struct S_compress_Coder) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Coder, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Coder, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Coder, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Coder, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Coder, f0) == 32, "layout");
struct S_compress_Encoder { tn_str * f0; tn_arr * f2; tn_arr * f3; S_compress_Bits * f11; tn_arr * f12; tn_arr * f14; tn_arr * f15; tn_arr * f16; S_codes_Codes * f18; S_codes_Codes * f19; S_codes_Codes * f20; tn_arr * f21; tn_arr * f22; tn_arr * f26; tn_arr * f27; tn_arr * f28; int32_t f1; int32_t f4; int32_t f5; int32_t f8; int32_t f9; int32_t f10; int32_t f13; int32_t f17; int32_t f23; int32_t f24; int32_t f25; int32_t f29; int32_t f30; uint8_t f6; uint8_t f7; };
_Static_assert((sizeof(struct S_compress_Encoder) + 7) / 8 == 23, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f11) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f12) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f14) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f15) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f16) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f18) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f19) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f20) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f21) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f22) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f26) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f27) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f28) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f1) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f4) == 132, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f5) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f8) == 140, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f9) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f10) == 148, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f13) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f17) == 156, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f23) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f24) == 164, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f25) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f29) == 172, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f30) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f6) == 180, "layout");
_Static_assert(__builtin_offsetof(struct S_compress_Encoder, f7) == 181, "layout");
struct S_compress__Choice { S_compress_Coder * f1; tn_arr * f2; int32_t f0; int32_t f3; };
_Static_assert((sizeof(struct S_compress__Choice) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_compress__Choice, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_compress__Choice, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_compress__Choice, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_compress__Choice, f3) == 20, "layout");
struct S_codes_Codes { tn_arr * f0; tn_arr * f1; tn_arr * f3; int32_t f2; int32_t f4; };
_Static_assert((sizeof(struct S_codes_Codes) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_codes_Codes, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_codes_Codes, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_codes_Codes, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_codes_Codes, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_codes_Codes, f4) == 28, "layout");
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
struct S_pack_compression__Result { int32_t f0; tn_str * f1; };
struct S_compress_Bits { uint64_t f2; tn_arr * f0; int32_t f1; int32_t f3; tn_arr * f4; int32_t f5; };
struct S_compress_Coder { int32_t f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; };
struct S_compress_Encoder { tn_str * f0; int32_t f1; tn_arr * f2; tn_arr * f3; int32_t f4; int32_t f5; int32_t f8; int32_t f9; int32_t f10; S_compress_Bits * f11; tn_arr * f12; int32_t f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; int32_t f17; S_codes_Codes * f18; S_codes_Codes * f19; S_codes_Codes * f20; tn_arr * f21; tn_arr * f22; int32_t f23; int32_t f24; int32_t f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; int32_t f29; int32_t f30; uint8_t f6; uint8_t f7; };
struct S_compress__Choice { int32_t f0; S_compress_Coder * f1; tn_arr * f2; int32_t f3; };
struct S_codes_Codes { tn_arr * f0; tn_arr * f1; int32_t f2; tn_arr * f3; int32_t f4; };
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
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_294;
_Static_assert((sizeof(V_93a359bc_294) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_294, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_294;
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
static tn_arr * f_compress_files_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, tn_arr * v6, tn_arr * v7);
static tn_arr * f_checksums_pack(tn_arr * v0, int32_t v1);
static tn_str * f_encode_zstd(tn_str * v0, int32_t v1);
static inline uint8_t f_matches_globs(tn_str * v0, tn_str * v1);
static inline int32_t f__first_match(tn_arr * v0, tn_str * v1);
static tn_arr * f__tight_names(void);
static inline uint8_t f_is_tight(tn_str * v0);
static tn_str * f_ignore_pattern(tn_str * v0);
static inline uint8_t f__is_space_pack_file(int32_t v0);
static inline uint8_t f_ignored(tn_arr * v0, tn_str * v1, uint8_t v2);
static tn_arr * f_levels_pack_file(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4);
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
static inline int32_t f__width_pack_compression(int32_t v0, int32_t v1);
static tn_arr * f_checksums_pack_compression(tn_arr * v0, int32_t v1);
static tn_arr * f__take_pack_compression(tn_arr * v0, tn_arr * v1, tn_arr * v2, void * v3);
static tn_str * f_smaller_pack_compression(tn_str * v0, int32_t v1, int32_t v2);
static tn_arr * f_compress_files_pack_compression(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, tn_arr * v6, tn_arr * v7);
static S_compress_Bits * f__bits_compress(int32_t v0);
static void f__put_compress(S_compress_Bits * v0, int64_t v1, int32_t v2);
static void f__flush_compress(S_compress_Bits * v0);
static void f__byte_compress(S_compress_Bits * v0, int32_t v1);
static void f__number_compress(S_compress_Bits * v0, int64_t v1, int32_t v2);
static tn_arr * f__shares_compress(tn_arr * v0, int32_t v1, int32_t v2);
static S_compress_Coder * f__coder(tn_arr * v0, int32_t v1);
static inline int32_t f__bits_of(int32_t v0, int32_t v1);
static S_compress_Coder * f__single_compress(int32_t v0);
static inline int32_t f__step_compress(S_compress_Bits * v0, S_compress_Coder * v1, int32_t v2, int32_t v3);
static void f__describe_compress(S_compress_Bits * v0, tn_arr * v1, int32_t v2);
static inline int32_t f__log2(int32_t v0);
static inline int64_t f__cost_compress(tn_arr * v0, tn_arr * v1, int32_t v2);
static inline int32_t f__table_log(int32_t v0, int32_t v1, int32_t v2);
static tn_arr * f__trim_compress(tn_arr * v0);
static tn_arr * f__huffman(tn_arr * v0);
static inline uint8_t f__weights_compress(S_compress_Bits * v0, tn_arr * v1);
static void f__head_compress(S_compress_Bits * v0, int32_t v1, int32_t v2);
static void f__stream_compress(S_compress_Bits * v0, tn_arr * v1, int32_t v2, int32_t v3, tn_arr * v4, tn_arr * v5);
static void f__literals_compress(S_compress_Bits * v0, tn_arr * v1, int32_t v2);
static S_compress_Encoder * f_encoder(tn_str * v0, int32_t v1);
static inline int32_t f__four_compress(tn_str * v0, int32_t v1);
static inline int32_t f__same_compress(tn_str * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int32_t f__hash_compress(S_compress_Encoder * v0, int32_t v1);
static inline int32_t f__insert_compress(S_compress_Encoder * v0, int32_t v1);
static inline int32_t f__rep(S_compress_Encoder * v0, int32_t v1);
static inline S_compress__Match f__find_compress(S_compress_Encoder * v0, int32_t v1, int32_t v2);
static void f__fill_compress(S_compress_Encoder * v0, int32_t v1);
static inline S_compress__Match f__find_row(S_compress_Encoder * v0, int32_t v1, int32_t v2);
static inline int32_t f__distance_compress(S_compress_Encoder * v0, int32_t v1, int32_t v2);
static void f__sequence(S_compress_Encoder * v0, int32_t v1, int32_t v2, S_compress__Match v3);
static void f__parse_compress(S_compress_Encoder * v0, int32_t v1, int32_t v2);
static S_compress__Choice * f__choose_compress(tn_arr * v0, int32_t v1, S_codes_Codes * v2);
static void f__sequences(S_compress_Encoder * v0);
static inline int32_t f_block_compress(S_compress_Encoder * v0, int32_t v1, int32_t v2);
static inline uint64_t f__load_xxhash(tn_arr * v0, int32_t v1);
static inline uint64_t f__turn_xxhash(uint64_t v0, int32_t v1);
static inline uint64_t f__round_xxhash(uint64_t v0, uint64_t v1);
static inline uint64_t f__merge_xxhash(uint64_t v0, uint64_t v1);
static inline uint64_t f_xxh64_xxhash(tn_arr * v0, int32_t v1, int32_t v2, uint64_t v3);
static tn_enum * f_list_fs(tn_str * v0);
static tn_str * f_join_fs(tn_str * v0, tn_str * v1);
static tn_enum * f_info_fs(tn_str * v0);
static inline uint8_t f_is_dir(tn_str * v0);
static inline uint8_t f_is_link_fs(tn_str * v0);
static tn_enum * f_read_fs(tn_str * v0, int64_t v1, int64_t v2);
static inline uint64_t f__byte64(uint64_t v0, uint64_t v1);
static inline uint64_t f_fnv64(tn_str * v0);
static inline uint64_t f_mix64(uint64_t v0, uint64_t v1);
static S_codes_Codes * f_lengths_codes(void);
static S_codes_Codes * f_matches_codes(void);
static S_codes_Codes * f_offsets_codes(void);
static inline int32_t f_high_codes(int32_t v0);
static tn_arr * f__firsts(int64_t v0, tn_arr * v1);
static tn_arr * f_spread_codes(tn_arr * v0, int32_t v1);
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
static void f_checksums_parallel_for(void * v0, int64_t v1, int64_t v2, tn_arr * v3);
static void f_compress_files_parallel_for(void * v0, int64_t v1, int64_t v2, tn_arr * v3);
struct c_mesh_reduce_407 { tn_str * * p_18; tn_u8 *o_18; tn_str * v1; };
static void w_mesh_reduce_383(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_407 *c = c_;
tn_str * * p_18 = c->p_18; tn_u8 *o_18 = c->o_18;
tn_str * v1 = c->v1;
tn_str * v2;
for (int64_t i_18 = lo; i_18 < hi; i_18++) {
v2 = p_18[i_18];
uint8_t t_19 = tn_ends(v1, v2);
if (t_19) { *acc = 1; return; }
}
}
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
struct c_mesh_reduce_534 { int32_t * p_258; tn_arr * *o_258; };
static void w_mesh_reduce_498(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_534 *c = c_;
int32_t * p_258 = c->p_258; tn_arr * *o_258 = c->o_258;
int32_t v18;
for (int64_t i_258 = lo; i_258 < hi; i_258++) {
v18 = p_258[i_258];
tn_arr * t_259 = tn_del_arr_new(0, 0, 8, 5167, 74474061862);
o_258[i_258] = t_259;
}
}
struct c_mesh_reduce_535 { int32_t * p_260; tn_arr * *o_260; };
static void w_mesh_reduce_499(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_535 *c = c_;
int32_t * p_260 = c->p_260; tn_arr * *o_260 = c->o_260;
int32_t v19;
for (int64_t i_260 = lo; i_260 < hi; i_260++) {
v19 = p_260[i_260];
#if __SIZEOF_POINTER__ == 8
tn_arr * t_261 = tn_arr_new(0, 8, 74474061910);
#else
tn_arr * t_261 = tn_arr_new(0, 4, 74474061910);
#endif
o_260[i_260] = t_261;
}
}
struct c_mesh_reduce_1125 { int32_t * p_254; int32_t *o_254; int32_t v3; int32_t v1; };
static void w_mesh_reduce_1005(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1125 *c = c_;
int32_t * p_254 = c->p_254; int32_t *o_254 = c->o_254;
int32_t v3 = c->v3;
int32_t v1 = c->v1;
int32_t v4;
for (int64_t i_254 = lo; i_254 < hi; i_254++) {
v4 = p_254[i_254];
int32_t t_255;
uint8_t t_256 = (v4 == 0);
switch (t_256) {
case INT64_C(1):
{
t_255 = 0;
break;
}
default: {
int32_t t_257;
uint8_t t_258 = ((((int64_t)((int64_t)v4)) * ((int64_t)v3)) <= ((int64_t)v1));
switch (t_258) {
case INT64_C(1):
{
t_257 = (-1);
break;
}
default: {
int64_t t_259 = (((int64_t)((int64_t)v4)) * ((int64_t)v3));
int64_t t_260 = ((int64_t)v1);
if (__builtin_expect(t_260 == 0, 0)) tn_panic(2, 19193135176, 0, 0);
int64_t t_261 = (t_259 / t_260);
if (__builtin_expect((int32_t)t_261 != t_261, 0)) tn_panic(17, 19193135176, t_261, 4);
t_257 = ((int32_t)t_261);
break;
}
}
t_255 = t_257;
break;
}
}
o_254[i_254] = t_255;
}
}
struct c_mesh_reduce_1126 { int64_t a_262; int32_t *o_262; tn_arr * v3; tn_arr * v0; };
static void w_mesh_reduce_1006(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1126 *c = c_;
int64_t a_262 = c->a_262; int32_t *o_262 = c->o_262;
tn_arr * v3 = c->v3;
tn_arr * v0 = c->v0;
int32_t v6;
for (int64_t i_262 = lo; i_262 < hi; i_262++) {
v6 = a_262 + i_262;
int64_t t_263 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_263 >= (uint64_t)v3->len, 0)) tn_panic(1, 19193135216, t_263, v3->len);
int32_t t_264 = ((int32_t *)v3->p)[t_263];
int64_t t_265 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_265 >= (uint64_t)v0->len, 0)) tn_panic(1, 19193135216, t_265, v0->len);
int32_t t_266 = ((int32_t *)v0->p)[t_265];
if (__builtin_expect(t_266 == INT32_MIN, 0)) tn_panic(217, 19193135216, 0, 0);
int32_t t_267 = t_266 < 0 ? -t_266 : t_266;
int32_t t_268; if (__builtin_expect(__builtin_sub_overflow(t_264, t_267, &t_268), 0)) tn_panic(217, 19193135216, 0, 0);
o_262[i_262] = t_268;
}
}
struct c_mesh_reduce_1127 { int32_t * p_269; int32_t *o_269; int32_t v1; };
static void w_mesh_reduce_1007(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1127 *c = c_;
int32_t * p_269 = c->p_269; int32_t *o_269 = c->o_269;
int32_t v1 = c->v1;
int32_t v13;
for (int64_t i_269 = lo; i_269 < hi; i_269++) {
v13 = p_269[i_269];
if (__builtin_expect(v13 == INT32_MIN, 0)) tn_panic(217, 19193135225, 0, 0);
int32_t t_270 = v13 < 0 ? -v13 : v13;
int32_t t_271 = 1 > t_270 ? 1 : t_270;
int32_t t_272 = f__bits_of(t_271, v1);
o_269[i_269] = t_272;
}
}
struct c_mesh_reduce_1128 { int32_t * p_273; int32_t *o_273; tn_arr * v9; int32_t v2; };
static void w_mesh_reduce_1008(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1128 *c = c_;
int32_t * p_273 = c->p_273; int32_t *o_273 = c->o_273;
tn_arr * v9 = c->v9;
int32_t v2 = c->v2;
int32_t v14;
for (int64_t i_273 = lo; i_273 < hi; i_273++) {
v14 = p_273[i_273];
int32_t t_274; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_274), 0)) tn_panic(217, 19193135225, 0, 0);
int32_t t_275 = t_274 < v14 ? t_274 : v14;
int64_t t_276 = (int64_t)t_275;
if (__builtin_expect((uint64_t)t_276 >= (uint64_t)v9->len, 0)) tn_panic(1, 19193135225, t_276, v9->len);
int32_t t_277 = ((int32_t *)v9->p)[t_276];
o_273[i_273] = t_277;
}
}
struct c_mesh_reduce_1129 { int64_t a_278; int32_t *o_278; tn_arr * v0; };
static void w_mesh_reduce_1009(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1129 *c = c_;
int64_t a_278 = c->a_278; int32_t *o_278 = c->o_278;
tn_arr * v0 = c->v0;
int32_t v1;
int64_t k_278 = base + *acc;
for (int64_t i_278 = lo; i_278 < hi; i_278++) {
v1 = a_278 + i_278;
int64_t t_279 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_279 >= (uint64_t)v0->len, 0)) tn_panic(1, 19193135312, t_279, v0->len);
int32_t t_280 = ((int32_t *)v0->p)[t_279];
o_278[k_278] = v1; k_278 += (t_280 > 0);
}
*acc = k_278 - base;
}
struct c_mesh_reduce_1130 { int32_t * p_281; int32_t *o_281; tn_arr * v0; };
static void w_mesh_reduce_1010(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1130 *c = c_;
int32_t * p_281 = c->p_281; int32_t *o_281 = c->o_281;
tn_arr * v0 = c->v0;
int32_t v3;
for (int64_t i_281 = lo; i_281 < hi; i_281++) {
v3 = p_281[i_281];
int64_t t_282 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_282 >= (uint64_t)v0->len, 0)) tn_panic(1, 19193135313, t_282, v0->len);
int32_t t_283 = ((int32_t *)v0->p)[t_282];
o_281[i_281] = t_283;
}
}
struct c_mesh_reduce_1131 { int32_t * p_284; int64_t *o_284; tn_arr * v0; };
static void w_mesh_reduce_1011(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1131 *c = c_;
int32_t * p_284 = c->p_284; int64_t *o_284 = c->o_284;
tn_arr * v0 = c->v0;
int32_t v5;
for (int64_t i_284 = lo; i_284 < hi; i_284++) {
v5 = p_284[i_284];
int64_t t_285 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_285 >= (uint64_t)v0->len, 0)) tn_panic(1, 19193135315, t_285, v0->len);
int32_t t_286 = ((int32_t *)v0->p)[t_285];
o_284[i_284] = ((int64_t)((int64_t)t_286));
}
}
struct c_mesh_reduce_1132 { int32_t * p_287; int32_t *o_287; int32_t v8; };
static void w_mesh_reduce_1012(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1132 *c = c_;
int32_t * p_287 = c->p_287; int32_t *o_287 = c->o_287;
int32_t v8 = c->v8;
int32_t v9;
for (int64_t i_287 = lo; i_287 < hi; i_287++) {
v9 = p_287[i_287];
int32_t t_288;
uint8_t t_289 = (v9 == 0);
switch (t_289) {
case INT64_C(1):
{
t_288 = 0;
break;
}
default: {
int32_t t_290; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_290), 0)) tn_panic(217, 19193135423, 0, 0);
int32_t t_291; if (__builtin_expect(__builtin_sub_overflow(t_290, v9, &t_291), 0)) tn_panic(217, 19193135423, 0, 0);
t_288 = t_291;
break;
}
}
o_287[i_287] = t_288;
}
}
struct c_mesh_reduce_1133 { int32_t * p_292; int32_t *o_292; S_compress_Encoder * v0; };
static void w_mesh_reduce_1013(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1133 *c = c_;
int32_t * p_292 = c->p_292; int32_t *o_292 = c->o_292;
S_compress_Encoder * v0 = c->v0;
int32_t v3;
for (int64_t i_292 = lo; i_292 < hi; i_292++) {
v3 = p_292[i_292];
int32_t t_293;
uint8_t t_294 = (v3 < 64);
switch (t_294) {
case INT64_C(1):
{
tn_arr * t_295 = v0->f21;
int64_t t_296 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_296 >= (uint64_t)t_295->len, 0)) tn_panic(1, 19193135818, t_296, t_295->len);
int32_t t_297 = ((int32_t *)t_295->p)[t_296];
t_293 = t_297;
break;
}
default: {
int32_t t_298 = f_high_codes(v3);
int32_t t_299; if (__builtin_expect(__builtin_add_overflow(t_298, 19, &t_299), 0)) tn_panic(217, 19193135818, 0, 0);
t_293 = t_299;
break;
}
}
o_292[i_292] = t_293;
}
}
struct c_mesh_reduce_1134 { int32_t * p_300; int32_t *o_300; S_compress_Encoder * v0; };
static void w_mesh_reduce_1014(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1134 *c = c_;
int32_t * p_300 = c->p_300; int32_t *o_300 = c->o_300;
S_compress_Encoder * v0 = c->v0;
int32_t v5;
for (int64_t i_300 = lo; i_300 < hi; i_300++) {
v5 = p_300[i_300];
int32_t t_301;
uint8_t t_302 = (v5 < 131);
switch (t_302) {
case INT64_C(1):
{
tn_arr * t_303 = v0->f22;
int64_t t_304 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_304 >= (uint64_t)t_303->len, 0)) tn_panic(1, 19193135819, t_304, t_303->len);
int32_t t_305 = ((int32_t *)t_303->p)[t_304];
t_301 = t_305;
break;
}
default: {
int32_t t_306; if (__builtin_expect(__builtin_sub_overflow(v5, 3, &t_306), 0)) tn_panic(217, 19193135819, 0, 0);
int32_t t_307 = f_high_codes(t_306);
int32_t t_308; if (__builtin_expect(__builtin_add_overflow(t_307, 36, &t_308), 0)) tn_panic(217, 19193135819, 0, 0);
t_301 = t_308;
break;
}
}
o_300[i_300] = t_301;
}
}
struct c_mesh_reduce_1135 { int32_t * p_309; int32_t *o_309; };
static void w_mesh_reduce_1015(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1135 *c = c_;
int32_t * p_309 = c->p_309; int32_t *o_309 = c->o_309;
int32_t v7;
for (int64_t i_309 = lo; i_309 < hi; i_309++) {
v7 = p_309[i_309];
int32_t t_310 = f_high_codes(v7);
o_309[i_309] = t_310;
}
}
struct c_mesh_reduce_1356 { int32_t * p_106; int64_t *o_106; };
static void w_mesh_reduce_1228(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1356 *c = c_;
int32_t * p_106 = c->p_106; int64_t *o_106 = c->o_106;
int32_t v1;
for (int64_t i_106 = lo; i_106 < hi; i_106++) {
v1 = p_106[i_106];
o_106[i_106] = ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v1 & 63)));
}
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
tn_arr * t_7 = tn_del_arr_fill(t_6, &(uint8_t){ 0 }, 1, 5158, 115024593193);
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
static tn_arr * f_compress_files_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, tn_arr * v6, tn_arr * v7) {
tn_arr * t_1 = f_compress_files_pack_compression(v0, v1, v2, v3, v4, v5, v6, v7);
return t_1;
}
static tn_arr * f_checksums_pack(tn_arr * v0, int32_t v1) {
tn_arr * t_1 = f_checksums_pack_compression(v0, v1);
return t_1;
}
static tn_str * f_encode_zstd(tn_str * v0, int32_t v1) {
int32_t v2;
tn_arr * v3;
int32_t v4;
uint8_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
S_compress_Encoder * v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
tn_arr * v20;
int32_t v21;
uint64_t v22;
int32_t v23;
uint8_t t_1 = (v1 >= 1);
if (t_1) {
t_1 = (v1 <= 9);
}
if (__builtin_expect(!t_1, 0)) tn_panic(8, 85328920721, 0, 0);
int32_t t_2 = v0->len;
v2 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, ((v2 / 131072) * 3), &t_3), 0)) tn_panic(217, 85328920723, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 20, &t_4), 0)) tn_panic(217, 85328920723, 0, 0);
tn_arr * t_5 = tn_del_arr_fill(t_4, &(uint8_t){ 0 }, 1, 5158, 85328920723);
v3 = t_5;
int64_t l_6 = v3->len; void *d_6 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_6), 1), 1, 1.0)) {
for (v4 = 0; v4 < 4; v4++) {
int64_t t_7 = (int64_t)v4;
((tn_u8 *)d_6)[t_7] = ((INT64_C(4247762216) >> ((8 * v4) & 63)) & INT64_C(255));
}
} else {
for (v4 = 0; v4 < 4; v4++) {
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 85328920724, t_8, l_6);
((tn_u8 *)d_6)[t_8] = ((INT64_C(4247762216) >> ((8 * v4) & 63)) & INT64_C(255));
}

}

v5 = (v2 <= 4194304);
int32_t t_9;
uint8_t t_10 = v5;
if (t_10) {
t_10 = (v2 < 256);
}
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = 0;
break;
}
default: {
int32_t t_12;
uint8_t t_13 = (v2 >= 256);
if (t_13) {
t_13 = (v2 < 65792);
}
uint8_t t_14 = t_13;
switch (t_14) {
case INT64_C(1):
{
t_12 = 1;
break;
}
default: {
t_12 = 2;
break;
}
}
t_9 = t_12;
break;
}
}
v6 = t_9;
int64_t t_15 = (int64_t)4;
int32_t t_16;
uint8_t t_17 = v5;
switch (t_17) {
case INT64_C(1):
{
t_16 = 32;
break;
}
default: {
t_16 = 0;
break;
}
}
int32_t t_18 = ((((int32_t)((uint32_t)v6 << (6 & 31))) | t_16) | 4);
if (__builtin_expect((uint8_t)t_18 != t_18, 0)) tn_panic(17, 85328920728, t_18, 1);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 85328920728, t_15, v3->len);
((tn_u8 *)v3->p)[t_15] = t_18;
v7 = 5;
if ((!v5)) {
int64_t t_19 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v3->len, 0)) tn_panic(1, 85328920731, t_19, v3->len);
((tn_u8 *)v3->p)[t_19] = ((int32_t)((uint32_t)(22 - 10) << (3 & 31)));
v7 = (v7 + 1);
}
tn_arr * t_20 = tn_del_arr_new(0, 3, 4, 5163, 85328920734);
((int32_t *)t_20->p)[0] = 1;
((int32_t *)t_20->p)[1] = 2;
((int32_t *)t_20->p)[2] = 4;
int64_t t_21 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 85328920734, t_21, t_20->len);
int32_t t_22 = ((int32_t *)t_20->p)[t_21];
v8 = t_22;
int32_t t_23;
uint8_t t_24 = (v6 == 1);
switch (t_24) {
case INT64_C(1):
{
t_23 = (v2 - 256);
break;
}
default: {
t_23 = v2;
break;
}
}
v9 = t_23;
int32_t t_25 = v8;
int64_t l_26 = v3->len; void *d_26 = (void *)v3->p;
int64_t t_27 = v7;
int64_t t_28 = INT64_C(0) + t_27;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_28, 0, t_25) && tn_fits(t_28, 0, t_25, l_26), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_25; v10++) {
int64_t t_29 = ((int64_t)v7 + (int64_t)v10);
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(8, v10, &t_30), 0)) tn_panic(217, 85328920736, 0, 0);
((tn_u8 *)d_26)[t_29] = ((v9 >> (t_30 & 31)) & 255);
}
} else {
for (v10 = 0; v10 < t_25; v10++) {
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v7, v10, &t_31), 0)) tn_panic(217, 85328920736, 0, 0);
int64_t t_32 = (int64_t)t_31;
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(8, v10, &t_33), 0)) tn_panic(217, 85328920736, 0, 0);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_26, 0)) tn_panic(1, 85328920736, t_32, l_26);
((tn_u8 *)d_26)[t_32] = ((v9 >> (t_33 & 31)) & 255);
}

}

int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v7, v8, &t_34), 0)) tn_panic(217, 85328920737, 0, 0);
v7 = t_34;
S_compress_Encoder * t_35 = f_encoder(v0, v1);
v11 = t_35;
v12 = 0;
int64_t l_36 = v3->len; void *d_36 = (void *)v3->p;
int64_t l_37 = v0->len; void *d_37 = (void *)v0->d;
char *m_38 = tn_mark();
int64_t dr_39 = tn_del_in();
for (;;) { tn_release(m_38); tn_del_round(dr_39);
uint8_t t_40 = (v12 < v2);
if (!t_40) {
t_40 = (v12 == 0);
}
if (!t_40) break;
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v12, 131072, &t_41), 0)) tn_panic(217, 85328920741, 0, 0);
int32_t t_42 = v2 < t_41 ? v2 : t_41;
v13 = t_42;
int32_t t_43;
int32_t t_44; if (__builtin_expect(__builtin_sub_overflow(v13, v12, &t_44), 0)) tn_panic(217, 85328920742, 0, 0);
uint8_t t_45 = (t_44 > 3);
switch (t_45) {
case INT64_C(1):
{
int32_t t_46 = f_block_compress(v11, v12, v13);
t_43 = t_46;
break;
}
default: {
t_43 = (-1);
break;
}
}
v14 = t_43;
int32_t t_47;
uint8_t t_48 = (v14 < 0);
switch (t_48) {
case INT64_C(1):
{
t_47 = 0;
break;
}
default: {
int32_t t_49;
uint8_t t_50 = (v14 == 0);
switch (t_50) {
case INT64_C(1):
{
t_49 = 1;
break;
}
default: {
t_49 = 2;
break;
}
}
t_47 = t_49;
break;
}
}
v15 = t_47;
int32_t t_51;
uint8_t t_52 = (v13 == v2);
switch (t_52) {
case INT64_C(1):
{
t_51 = 1;
break;
}
default: {
t_51 = 0;
break;
}
}
int32_t t_53;
uint8_t t_54 = (v15 == 2);
switch (t_54) {
case INT64_C(1):
{
t_53 = v14;
break;
}
default: {
int32_t t_55; if (__builtin_expect(__builtin_sub_overflow(v13, v12, &t_55), 0)) tn_panic(217, 85328920744, 0, 0);
t_53 = t_55;
break;
}
}
v16 = ((t_51 | ((int32_t)((uint32_t)v15 << (1 & 31)))) | ((int32_t)((uint32_t)t_53 << (3 & 31))));
int64_t t_56 = v7;
int64_t t_57 = INT64_C(0) + t_56;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_57, 0, 3) && tn_fits(t_57, 0, 3, l_36), 1), 1, 1.0)) {
for (v17 = 0; v17 < 3; v17++) {
int64_t t_58 = ((int64_t)v7 + (int64_t)v17);
((tn_u8 *)d_36)[t_58] = ((v16 >> ((8 * v17) & 31)) & 255);
}
} else {
for (v17 = 0; v17 < 3; v17++) {
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(v7, v17, &t_59), 0)) tn_panic(217, 85328920745, 0, 0);
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_36, 0)) tn_panic(1, 85328920745, t_60, l_36);
((tn_u8 *)d_36)[t_60] = ((v16 >> ((8 * v17) & 31)) & 255);
}

}

int32_t t_61; if (__builtin_expect(__builtin_add_overflow(v7, 3, &t_61), 0)) tn_panic(217, 85328920746, 0, 0);
v7 = t_61;
if ((v15 == 0)) {
int32_t t_62 = v13;
int64_t t_63 = v7;
int64_t t_64 = INT64_C(0) + t_63;
int64_t t_65 = v12;
int64_t t_66 = t_64 - t_65;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_64, v12, t_62) && tn_fits_int(t_66, v12, t_62) && tn_fits(t_66, v12, t_62, l_36), 1), 1, 1.0)) {
for (v18 = v12; v18 < t_62; v18++) {
int64_t t_67 = (((int64_t)v7 + (int64_t)v18) - (int64_t)v12);
int64_t t_68 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_37, 0)) tn_panic(1, 85328920747, t_68, l_37);
int32_t t_69 = (uint8_t)((char *)d_37)[t_68];
((tn_u8 *)d_36)[t_67] = t_69;
}
} else {
for (v18 = v12; v18 < t_62; v18++) {
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v7, v18, &t_70), 0)) tn_panic(217, 85328920747, 0, 0);
int32_t t_71; if (__builtin_expect(__builtin_sub_overflow(t_70, v12, &t_71), 0)) tn_panic(217, 85328920747, 0, 0);
int64_t t_72 = (int64_t)t_71;
int64_t t_73 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)l_37, 0)) tn_panic(1, 85328920747, t_73, l_37);
int32_t t_74 = (uint8_t)((char *)d_37)[t_73];
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_36, 0)) tn_panic(1, 85328920747, t_72, l_36);
((tn_u8 *)d_36)[t_72] = t_74;
}

}

}
if ((v15 == 1)) {
int64_t t_75 = (int64_t)v7;
int64_t t_76 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_37, 0)) tn_panic(1, 85328920748, t_76, l_37);
int32_t t_77 = (uint8_t)((char *)d_37)[t_76];
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_36, 0)) tn_panic(1, 85328920748, t_75, l_36);
((tn_u8 *)d_36)[t_75] = t_77;
}
if ((v15 == 2)) {
int32_t t_78 = v14;
int64_t t_79 = v7;
int64_t t_80 = INT64_C(0) + t_79;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_80, 0, t_78) && tn_fits(t_80, 0, t_78, l_36), 1), 1, 1.0)) {
for (v19 = 0; v19 < t_78; v19++) {
int64_t t_81 = ((int64_t)v7 + (int64_t)v19);
S_compress_Bits * t_82 = v11->f11;
tn_arr * t_83 = t_82->f0;
int64_t t_84 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)t_83->len, 0)) tn_panic(1, 85328920749, t_84, t_83->len);
int32_t t_85 = ((tn_u8 *)t_83->p)[t_84];
((tn_u8 *)d_36)[t_81] = t_85;
}
} else {
for (v19 = 0; v19 < t_78; v19++) {
int32_t t_86; if (__builtin_expect(__builtin_add_overflow(v7, v19, &t_86), 0)) tn_panic(217, 85328920749, 0, 0);
int64_t t_87 = (int64_t)t_86;
S_compress_Bits * t_88 = v11->f11;
tn_arr * t_89 = t_88->f0;
int64_t t_90 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)t_89->len, 0)) tn_panic(1, 85328920749, t_90, t_89->len);
int32_t t_91 = ((tn_u8 *)t_89->p)[t_90];
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_36, 0)) tn_panic(1, 85328920749, t_87, l_36);
((tn_u8 *)d_36)[t_87] = t_91;
}

}

}
int32_t t_92; if (__builtin_expect(__builtin_sub_overflow(v13, v12, &t_92), 0)) tn_panic(217, 85328920750, 0, 0);
tn_arr * t_93 = tn_del_arr_new(0, 3, 4, 5163, 85328920750);
((int32_t *)t_93->p)[0] = t_92;
((int32_t *)t_93->p)[1] = 1;
((int32_t *)t_93->p)[2] = v14;
int64_t t_94 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)t_93->len, 0)) tn_panic(1, 85328920750, t_94, t_93->len);
int32_t t_95 = ((int32_t *)t_93->p)[t_94];
int32_t t_96; if (__builtin_expect(__builtin_add_overflow(v7, t_95, &t_96), 0)) tn_panic(217, 85328920750, 0, 0);
v7 = t_96;
int32_t t_97 = 1 > v13 ? 1 : v13;
v12 = t_97;
}
tn_release(m_38); tn_del_round(dr_39);
 tn_del_out(dr_39);
tn_arr * t_98 = tn_del_arr_fill(v2, &(uint8_t){ 0 }, 1, 5158, 85328920753);
v20 = t_98;
int32_t t_99 = v2;
int64_t l_100 = v20->len; void *d_100 = (void *)v20->p;
int64_t l_101 = v0->len; void *d_101 = (void *)v0->d;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_99, l_100), 1), 1, 1.0)) {
for (v21 = 0; v21 < t_99; v21++) {
int64_t t_102 = (int64_t)v21;
int64_t t_103 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_101, 0)) tn_panic(1, 85328920754, t_103, l_101);
int32_t t_104 = (uint8_t)((char *)d_101)[t_103];
((tn_u8 *)d_100)[t_102] = t_104;
}
} else {
for (v21 = 0; v21 < t_99; v21++) {
int64_t t_105 = (int64_t)v21;
int64_t t_106 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)l_101, 0)) tn_panic(1, 85328920754, t_106, l_101);
int32_t t_107 = (uint8_t)((char *)d_101)[t_106];
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_100, 0)) tn_panic(1, 85328920754, t_105, l_100);
((tn_u8 *)d_100)[t_105] = t_107;
}

}

uint64_t t_108 = f_xxh64_xxhash(v20, 0, v2, UINT64_C(0));
v22 = t_108;
int64_t l_109 = v3->len; void *d_109 = (void *)v3->p;
int64_t t_110 = v7;
int64_t t_111 = INT64_C(0) + t_110;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_111, 0, 4) && tn_fits(t_111, 0, 4, l_109), 1), 1, 1.0)) {
for (v23 = 0; v23 < 4; v23++) {
int64_t t_112 = ((int64_t)v7 + (int64_t)v23);
uint64_t t_113 = ((v22 >> ((8 * v23) & 63)) & UINT64_C(255));
if (__builtin_expect(t_113 > INT32_MAX, 0)) tn_panic(117, 85328920756, t_113, 4);
int32_t t_114 = ((int32_t)t_113);
if (__builtin_expect((uint8_t)t_114 != t_114, 0)) tn_panic(17, 85328920756, t_114, 1);
((tn_u8 *)d_109)[t_112] = t_114;
}
} else {
for (v23 = 0; v23 < 4; v23++) {
int32_t t_115; if (__builtin_expect(__builtin_add_overflow(v7, v23, &t_115), 0)) tn_panic(217, 85328920756, 0, 0);
int64_t t_116 = (int64_t)t_115;
uint64_t t_117 = ((v22 >> ((8 * v23) & 63)) & UINT64_C(255));
if (__builtin_expect(t_117 > INT32_MAX, 0)) tn_panic(117, 85328920756, t_117, 4);
int32_t t_118 = ((int32_t)t_117);
if (__builtin_expect((uint8_t)t_118 != t_118, 0)) tn_panic(17, 85328920756, t_118, 1);
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)l_109, 0)) tn_panic(1, 85328920756, t_116, l_109);
((tn_u8 *)d_109)[t_116] = t_118;
}

}

int32_t t_119; if (__builtin_expect(__builtin_add_overflow(v7, 4, &t_119), 0)) tn_panic(217, 85328920757, 0, 0);
tn_arr * t_120 = tn_arr_slice(v3, 0, (int64_t)t_119, 1, 5158, 85328920757);
tn_str * t_121 = tn_str_bytes(t_120);
return t_121;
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
static inline int32_t f__first_match(tn_arr * v0, tn_str * v1) {
int32_t v2;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) {
tn_str * t_4 = ((tn_str * *)d_3)[(int64_t)v2];
uint8_t t_5 = f_matches_globs(t_4, v1);
if (t_5) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_2; v2++) {
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 234881109, t_6, l_3);
tn_str * t_7 = ((tn_str * *)d_3)[t_6];
uint8_t t_8 = f_matches_globs(t_7, v1);
if (t_8) {
return v2;
}
}

}

return (-1);
}
static tn_arr * f__tight_names(void) {
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 46,112,110,103,0 } };
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 46,106,112,103,0 } };
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 46,106,112,101,103,0 } };
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 46,119,101,98,112,0 } };
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 46,103,105,102,0 } };
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 46,111,103,103,0 } };
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 46,111,112,117,115,0 } };
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 46,109,112,51,0 } };
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 46,109,52,97,0 } };
static const struct { int32_t len; char d[5]; } s_10 = { 4, { 46,97,97,99,0 } };
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 46,102,108,97,99,0 } };
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 46,109,112,52,0 } };
static const struct { int32_t len; char d[6]; } s_13 = { 5, { 46,119,101,98,109,0 } };
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 46,109,107,118,0 } };
static const struct { int32_t len; char d[5]; } s_15 = { 4, { 46,122,105,112,0 } };
static const struct { int32_t len; char d[4]; } s_16 = { 3, { 46,103,122,0 } };
static const struct { int32_t len; char d[5]; } s_17 = { 4, { 46,122,115,116,0 } };
static const struct { int32_t len; char d[4]; } s_18 = { 3, { 46,55,122,0 } };
static const struct { int32_t len; char d[6]; } s_19 = { 5, { 46,114,112,97,107,0 } };
static const struct { int32_t len; char d[7]; } s_20 = { 6, { 46,119,111,102,102,50,0 } };
static const struct { int32_t len; char d[7]; } s_21 = { 6, { 46,98,97,115,105,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_22 = tn_arr_new(21, 8, 234881115);
#else
tn_arr * t_22 = tn_arr_new(21, 4, 234881115);
#endif
((tn_str * *)t_22->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_22->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_22->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_22->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_22->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_22->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_22->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_22->p)[7] = ((tn_str *)&s_8);
((tn_str * *)t_22->p)[8] = ((tn_str *)&s_9);
((tn_str * *)t_22->p)[9] = ((tn_str *)&s_10);
((tn_str * *)t_22->p)[10] = ((tn_str *)&s_11);
((tn_str * *)t_22->p)[11] = ((tn_str *)&s_12);
((tn_str * *)t_22->p)[12] = ((tn_str *)&s_13);
((tn_str * *)t_22->p)[13] = ((tn_str *)&s_14);
((tn_str * *)t_22->p)[14] = ((tn_str *)&s_15);
((tn_str * *)t_22->p)[15] = ((tn_str *)&s_16);
((tn_str * *)t_22->p)[16] = ((tn_str *)&s_17);
((tn_str * *)t_22->p)[17] = ((tn_str *)&s_18);
((tn_str * *)t_22->p)[18] = ((tn_str *)&s_19);
((tn_str * *)t_22->p)[19] = ((tn_str *)&s_20);
((tn_str * *)t_22->p)[20] = ((tn_str *)&s_21);
return t_22;
}
static inline uint8_t f_is_tight(tn_str * v0) {
tn_str * v1;
tn_str * v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_str * t_2 = tn_case(v0, 0);
v1 = t_2;
tn_arr * t_3 = f__tight_names();
tn_arr *x_4 = t_3;
int64_t n_4 = x_4->len;
tn_str * *p_4 = x_4->p;
uint8_t t_4 = 0;
struct c_mesh_reduce_407 c_mesh_reduce_407 = { p_4, 0, v1 };
if (tn_par(w_mesh_reduce_383, &c_mesh_reduce_407, sizeof c_mesh_reduce_407, n_4, 42, 1)) {
t_4 = tn_par_any();
} else {
for (int64_t i_4 = 0; i_4 < n_4; i_4++) {
v2 = p_4[i_4];
uint8_t t_5 = tn_ends(v1, v2);
if (t_5) { t_4 = 1; break; }
}
}
uint8_t t_6 = t_4;
tn_release(mark); tn_del_out(dr_1); return t_6;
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
static tn_arr * f_levels_pack_file(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_del_arr_fill(t_1, &(int32_t){ 0 }, 4, 5163, 234881304);
v5 = t_2;
int32_t t_3 = v0->len;
int32_t t_4 = t_3;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->p;
int64_t l_7 = v5->len; void *d_7 = (void *)v5->p;
int64_t l_8 = v4->len; void *d_8 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6) && tn_fits(INT64_C(0), 0, t_4, l_7), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_4; v6++) {
int64_t t_9 = ((int64_t *)d_5)[(int64_t)v6];
uint8_t t_10 = (t_9 < INT64_C(64));
if (!t_10) {
tn_str * t_11 = ((tn_str * *)d_6)[(int64_t)v6];
uint8_t t_12 = f_is_tight(t_11);
t_10 = t_12;
}
if (t_10) {
continue;
}
tn_str * t_13 = ((tn_str * *)d_6)[(int64_t)v6];
int32_t t_14 = f__first_match(v3, t_13);
v7 = t_14;
int64_t t_15 = (int64_t)v6;
int32_t t_16;
uint8_t t_17 = (v7 < 0);
switch (t_17) {
case INT64_C(1):
{
int32_t t_18 = 1 > v2 ? 1 : v2;
t_16 = t_18;
break;
}
default: {
int64_t t_19 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_8, 0)) tn_panic(1, 234881308, t_19, l_8);
int32_t t_20 = ((int32_t *)d_8)[t_19];
int32_t t_21 = 0 > t_20 ? 0 : t_20;
t_16 = t_21;
break;
}
}
((int32_t *)d_7)[t_15] = t_16;
}
} else {
for (v6 = 0; v6 < t_4; v6++) {
int64_t t_22 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_5, 0)) tn_panic(1, 234881306, t_22, l_5);
int64_t t_23 = ((int64_t *)d_5)[t_22];
uint8_t t_24 = (t_23 < INT64_C(64));
if (!t_24) {
int64_t t_25 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_6, 0)) tn_panic(1, 234881306, t_25, l_6);
tn_str * t_26 = ((tn_str * *)d_6)[t_25];
uint8_t t_27 = f_is_tight(t_26);
t_24 = t_27;
}
if (t_24) {
continue;
}
int64_t t_28 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_6, 0)) tn_panic(1, 234881307, t_28, l_6);
tn_str * t_29 = ((tn_str * *)d_6)[t_28];
int32_t t_30 = f__first_match(v3, t_29);
v7 = t_30;
int64_t t_31 = (int64_t)v6;
int32_t t_32;
uint8_t t_33 = (v7 < 0);
switch (t_33) {
case INT64_C(1):
{
int32_t t_34 = 1 > v2 ? 1 : v2;
t_32 = t_34;
break;
}
default: {
int64_t t_35 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_8, 0)) tn_panic(1, 234881308, t_35, l_8);
int32_t t_36 = ((int32_t *)d_8)[t_35];
int32_t t_37 = 0 > t_36 ? 0 : t_36;
t_32 = t_37;
break;
}
}
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_7, 0)) tn_panic(1, 234881308, t_31, l_7);
((int32_t *)d_7)[t_31] = t_32;
}

}

return v5;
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
tn_arr * t_1 = tn_del_arr_fill(16, &(uint8_t){ 0 }, 1, 5158, 60934848547);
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
tn_arr * t_2 = tn_del_arr_new(0, 3, 4, 5163, 60934848682);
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
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5163, 60934848699);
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
tn_arr * t_10 = tn_del_arr_new(&sv0, 0, 4, 5163, 60934848701);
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
tn_arr * t_18 = tn_del_arr_new(&sv0, 0, 4, 5163, 60934848704);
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
tn_arr * t_23 = tn_del_arr_new(&sv0, 0, 4, 5163, 60934848706);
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
tn_arr * t_17 = tn_del_arr_fill(t_16, &(uint8_t){ 0 }, 1, 5158, 5100273752);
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
static inline int32_t f__width_pack_compression(int32_t v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v1 == 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = 32;
break;
}
default: {
int32_t t_3 = 63 < v1 ? 63 : v1;
int32_t t_4 = t_3 > 1 ? t_3 : 1;
t_1 = t_4;
break;
}
}
int32_t t_5 = t_1 < v0 ? t_1 : v0;
return t_5;
}
static tn_arr * f_checksums_pack_compression(tn_arr * v0, int32_t v1) {
int32_t v2;
tn_arr * v3;
int32_t v4;
tn_str * v5;
tn_str * v6;
uint64_t v7;
uint64_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
tn_arr * v13;
int32_t v14;
tn_arr * v15;
int32_t v16;
int32_t v17;
int32_t v18;
int64_t v19;
int64_t v20;
tn_arr * v21;
int32_t t_1 = v0->len;
int32_t t_2 = f__width_pack_compression(t_1, v1);
v2 = t_2;
int32_t t_3 = v0->len;
tn_arr * t_4 = tn_del_arr_fill(t_3, &(int64_t){ ((int64_t)INT64_C(0)) }, 8, 5167, 74474061838);
v3 = t_4;
if ((v2 <= 1)) {
v4 = 0;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
int64_t l_6 = v3->len; void *d_6 = (void *)v3->p;
for (;;) {
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_7), 0)) tn_panic(217, 74474061843, 0, 0);
int32_t t_8 = v0->len;
if (!(t_7 < t_8)) break;
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_5, 0)) tn_panic(1, 74474061844, t_9, l_5);
tn_str * t_10 = ((tn_str * *)d_5)[t_9];
v5 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_11), 0)) tn_panic(217, 74474061845, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_5, 0)) tn_panic(1, 74474061845, t_12, l_5);
tn_str * t_13 = ((tn_str * *)d_5)[t_12];
v6 = t_13;
v7 = UINT64_C(14695981039346656037);
v8 = UINT64_C(14695981039346656037);
int32_t t_14 = v5->len;
int32_t t_15 = v6->len;
int32_t t_16 = t_15 < t_14 ? t_15 : t_14;
v9 = t_16;
int32_t t_17 = v9;
int64_t l_18 = v5->len; void *d_18 = (void *)v5->d;
int64_t l_19 = v6->len; void *d_19 = (void *)v6->d;
{
for (v10 = 0; v10 < t_17; v10++) {
int64_t t_20 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_18, 0)) tn_panic(1, 74474061850, t_20, l_18);
int32_t t_21 = (uint8_t)((char *)d_18)[t_20];
uint64_t t_22 = f_mix64(v7, ((uint64_t)((int64_t)t_21)));
v7 = t_22;
int64_t t_23 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_19, 0)) tn_panic(1, 74474061851, t_23, l_19);
int32_t t_24 = (uint8_t)((char *)d_19)[t_23];
uint64_t t_25 = f_mix64(v8, ((uint64_t)((int64_t)t_24)));
v8 = t_25;
}

}

int32_t t_26 = v5->len;
int32_t t_27 = t_26;
int64_t l_28 = v5->len; void *d_28 = (void *)v5->d;
{
for (v11 = v9; v11 < t_27; v11++) {
int64_t t_29 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_28, 0)) tn_panic(1, 74474061853, t_29, l_28);
int32_t t_30 = (uint8_t)((char *)d_28)[t_29];
uint64_t t_31 = f_mix64(v7, ((uint64_t)((int64_t)t_30)));
v7 = t_31;
}

}

int32_t t_32 = v6->len;
int32_t t_33 = t_32;
int64_t l_34 = v6->len; void *d_34 = (void *)v6->d;
{
for (v12 = v9; v12 < t_33; v12++) {
int64_t t_35 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_34, 0)) tn_panic(1, 74474061854, t_35, l_34);
int32_t t_36 = (uint8_t)((char *)d_34)[t_35];
uint64_t t_37 = f_mix64(v8, ((uint64_t)((int64_t)t_36)));
v8 = t_37;
}

}

int64_t t_38 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_6, 0)) tn_panic(1, 74474061855, t_38, l_6);
((int64_t *)d_6)[t_38] = ((int64_t)v7);
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_39), 0)) tn_panic(217, 74474061856, 0, 0);
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_6, 0)) tn_panic(1, 74474061856, t_40, l_6);
((int64_t *)d_6)[t_40] = ((int64_t)v8);
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_41), 0)) tn_panic(217, 74474061857, 0, 0);
v4 = t_41;
}


int32_t t_42 = v0->len;
if ((v4 < t_42)) {
int64_t t_43 = (int64_t)v4;
int64_t t_44 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v0->len, 0)) tn_panic(1, 74474061859, t_44, v0->len);
tn_str * t_45 = ((tn_str * *)v0->p)[t_44];
uint64_t t_46 = f_fnv64(t_45);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v3->len, 0)) tn_panic(1, 74474061859, t_43, v3->len);
((int64_t *)v3->p)[t_43] = ((int64_t)t_46);
}
return v3;
}
tn_arr * t_47 = tn_del_arr_fill(v2, &(int32_t){ 0 }, 4, 5163, 74474061862);
tn_arr *x_48 = t_47;
int64_t n_48 = x_48->len;
int32_t *p_48 = x_48->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_48 = tn_arr_new(n_48, 8, 74474061862);
#else
tn_arr *t_48 = tn_arr_new(n_48, 4, 74474061862);
#endif
tn_arr * *o_48 = t_48->p;
struct c_mesh_reduce_534 c_mesh_reduce_534 = { p_48, o_48 };
if (tn_par(w_mesh_reduce_498, &c_mesh_reduce_534, sizeof c_mesh_reduce_534, n_48, 24, 0)) {
} else {
for (int64_t i_48 = 0; i_48 < n_48; i_48++) {
v18 = p_48[i_48];
tn_arr * t_49 = tn_del_arr_new(0, 0, 8, 5167, 74474061862);
o_48[i_48] = t_49;
}
}
v13 = t_48;
#if __SIZEOF_POINTER__ == 8
void * t_50 = tn_alloc(28);
#else
void * t_50 = tn_alloc(20);
#endif
*(void **)t_50 = (void *)f_checksums_parallel_for;
*(tn_arr * *)((char *)t_50 + 8) = v0;
#if __SIZEOF_POINTER__ == 8
*(int32_t *)((char *)t_50 + 24) = v2;
#else
*(int32_t *)((char *)t_50 + 12) = v2;
#endif
*(tn_arr * *)((char *)t_50 + 16) = v13;
tn_conc((int64_t)(0), (int64_t)(((int64_t)0)), (int64_t)(((int64_t)v2)), (int64_t)(intptr_t)(t_50), (int64_t)(768));
int32_t t_51 = v0->len;
int32_t t_52 = t_51;
int64_t l_53 = v3->len; void *d_53 = (void *)v3->p;
int64_t l_54 = v13->len; void *d_54 = (void *)v13->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_52, l_53), 1), 1, 1.0)) {
for (v17 = 0; v17 < t_52; v17++) {
int64_t t_55 = (int64_t)v17;
int64_t t_56 = (int64_t)(v17 % v2);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_54, 0)) tn_panic(1, 74474061872, t_56, l_54);
tn_arr * t_57 = ((tn_arr * *)d_54)[t_56];
int64_t t_58 = (int64_t)(v17 / v2);
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 74474061872, t_58, t_57->len);
int64_t t_59 = ((int64_t *)t_57->p)[t_58];
((int64_t *)d_53)[t_55] = t_59;
}
} else {
for (v17 = 0; v17 < t_52; v17++) {
int64_t t_60 = (int64_t)v17;
int64_t t_61 = (int64_t)(v17 % v2);
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_54, 0)) tn_panic(1, 74474061872, t_61, l_54);
tn_arr * t_62 = ((tn_arr * *)d_54)[t_61];
int64_t t_63 = (int64_t)(v17 / v2);
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 74474061872, t_63, t_62->len);
int64_t t_64 = ((int64_t *)t_62->p)[t_63];
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_53, 0)) tn_panic(1, 74474061872, t_60, l_53);
((int64_t *)d_53)[t_60] = t_64;
}

}

return v3;
}
static tn_arr * f__take_pack_compression(tn_arr * v0, tn_arr * v1, tn_arr * v2, void * v3) {
tn_arr * v4;
int64_t v5;
int32_t v6;
tn_str * v7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 74474061879);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 74474061879);
#endif
v4 = t_1;
tn_side sv0; tn_side_enter(&sv0);
char *m_2 = tn_mark();
int64_t dr_3 = tn_del_in();
for (;;) { tn_release(m_2); tn_del_round(dr_3);
if (!1) break;
int64_t t_4 = tn_conc((int64_t)(12), (int64_t)(intptr_t)(v3), (int64_t)(INT64_C(1)), 0, 0);
v5 = (t_4 - INT64_C(1));
int32_t t_5 = v2->len;
if ((v5 >= ((int64_t)t_5))) {
break;
}
if (__builtin_expect((int32_t)v5 != v5, 0)) tn_panic(17, 74474061883, v5, 4);
int64_t t_6 = (int64_t)((int32_t)v5);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 74474061883, t_6, v2->len);
int32_t t_7 = ((int32_t *)v2->p)[t_6];
v6 = t_7;
int64_t t_8 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 74474061884, t_8, v0->len);
tn_str * t_9 = ((tn_str * *)v0->p)[t_8];
int64_t t_10 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 74474061884, t_10, v1->len);
int32_t t_11 = ((int32_t *)v1->p)[t_10];
int64_t t_12 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 74474061884, t_12, v0->len);
tn_str * t_13 = ((tn_str * *)v0->p)[t_12];
int32_t t_14 = t_13->len;
tn_str * t_15 = f_smaller_pack_compression(t_9, t_11, (t_14 / 32));
v7 = t_15;
static const struct { int32_t len; char d[1]; } s_16 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v7, ((tn_str *)&s_16)))) {
tn_str * t_17 = tn_keep_str(v7, &sv0);
S_pack_compression__Result * t_18 = tn_alloc_in(&sv0, sizeof(S_pack_compression__Result));
t_18->f0 = v6;
t_18->f1 = t_17;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, &sv0);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, &sv0);
#endif
((S_pack_compression__Result * *)v4->p)[v4->len++] = t_18;
}
}
tn_release(m_2); tn_del_round(dr_3);
tn_side_exit(&sv0); tn_del_out(dr_3);
return v4;
}
static tn_str * f_smaller_pack_compression(tn_str * v0, int32_t v1, int32_t v2) {
tn_str * v3;
int32_t t_1 = v0->len;
if ((t_1 > 2000000000)) {
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
return ((tn_str *)&s_2);
}
int32_t t_3 = v1 < 9 ? v1 : 9;
int32_t t_4 = t_3 > 1 ? t_3 : 1;
tn_str * t_5 = f_encode_zstd(v0, t_4);
v3 = t_5;
tn_str * t_6;
int32_t t_7 = v3->len;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, v2, &t_8), 0)) tn_panic(217, 74474061893, 0, 0);
int32_t t_9 = v0->len;
uint8_t t_10 = (t_8 < t_9);
switch (t_10) {
case INT64_C(1):
{
t_6 = v3;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
t_6 = ((tn_str *)&s_11);
break;
}
}
return t_6;
}
static tn_arr * f_compress_files_pack_compression(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, tn_arr * v6, tn_arr * v7) {
tn_arr * v8;
tn_arr * v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
int32_t v13;
void * v14;
tn_arr * v15;
int32_t v16;
tn_arr * v17;
S_pack_compression__Result * v18;
int32_t v19;
int64_t v20;
int64_t v21;
tn_arr * v22;
tn_arr * t_1 = f_levels_pack_file(v1, v2, v5, v6, v7);
v8 = t_1;
int32_t t_2 = v0->len;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_fill(t_2, &(tn_str *){ ((tn_str *)&s_3) }, 8, 74474061900);
#else
tn_arr * t_4 = tn_arr_fill(t_2, &(tn_str *){ ((tn_str *)&s_3) }, 4, 74474061900);
#endif
v9 = t_4;
tn_arr * t_5 = tn_del_arr_new(0, 0, 4, 5163, 74474061901);
v10 = t_5;
int32_t t_6 = v0->len;
int32_t t_7 = t_6;
{
for (v11 = 0; v11 < t_7; v11++) {
int64_t t_8 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 74474061902, t_8, v3->len);
int32_t t_9 = ((int32_t *)v3->p)[t_8];
uint8_t t_10 = (t_9 < 0);
if (t_10) {
int64_t t_11 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v8->len, 0)) tn_panic(1, 74474061902, t_11, v8->len);
int32_t t_12 = ((int32_t *)v8->p)[t_11];
t_10 = (t_12 != 0);
}
uint8_t t_13 = t_10;
if (t_13) {
int64_t t_14 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 74474061902, t_14, v0->len);
tn_str * t_15 = ((tn_str * *)v0->p)[t_14];
int32_t t_16 = t_15->len;
int64_t t_17 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 74474061902, t_17, v2->len);
int64_t t_18 = ((int64_t *)v2->p)[t_17];
t_13 = (((int64_t)t_16) == t_18);
}
if (t_13) {
tn_del_alive(v10, 0, 74474061902);
if (__builtin_expect(v10->len == v10->cap, 0)) tn_grow(v10, 4);
((int32_t *)v10->p)[v10->len++] = v11;
}
}

}

int32_t t_19 = v10->len;
if ((t_19 == 0)) {
return v9;
}
int32_t t_20 = v10->len;
int32_t t_21 = f__width_pack_compression(t_20, v4);
v12 = t_21;
if ((v12 == 1)) {
tn_arr * t_22 = v10;
int32_t t_23 = t_22->len;
int64_t l_24 = v9->len; void *d_24 = (void *)v9->p;
int64_t l_25 = v0->len; void *d_25 = (void *)v0->p;
int64_t l_26 = v8->len; void *d_26 = (void *)v8->p;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_27 = tn_mark();
int64_t dr_28 = tn_del_in();
for (int64_t it_22 = 0; it_22 < t_23; it_22++) { tn_release(m_27); tn_del_round(dr_28); tn_side_round(&sv0);
v13 = ((int32_t *)t_22->p)[it_22];
int64_t t_29 = (int64_t)v13;
int64_t t_30 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_25, 0)) tn_panic(1, 74474061906, t_30, l_25);
tn_str * t_31 = ((tn_str * *)d_25)[t_30];
int64_t t_32 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_26, 0)) tn_panic(1, 74474061906, t_32, l_26);
int32_t t_33 = ((int32_t *)d_26)[t_32];
int64_t t_34 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_25, 0)) tn_panic(1, 74474061906, t_34, l_25);
tn_str * t_35 = ((tn_str * *)d_25)[t_34];
int32_t t_36 = t_35->len;
tn_str * t_37 = f_smaller_pack_compression(t_31, t_33, (t_36 / 32));
tn_str * t_38 = tn_keep_new(t_37, &sv0);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_24, 0)) tn_panic(1, 74474061906, t_29, l_24);
{ static const int32_t D[] = { 0, 1 }; tn_drop_in(&sv0, (void *)(((tn_str * *)d_24)[t_29]), D); }
((tn_str * *)d_24)[t_29] = t_38;
}
tn_release(m_27); tn_del_round(dr_28); tn_side_round(&sv0);
tn_side_exit(&sv0); tn_del_out(dr_28);
return v9;
}
void * t_39 = ((void *)(intptr_t)tn_conc((int64_t)(11), (int64_t)(INT64_C(0)), 0, 0, 0));
v14 = t_39;
tn_arr * t_40 = tn_del_arr_fill(v12, &(int32_t){ 0 }, 4, 5163, 74474061910);
tn_arr *x_41 = t_40;
int64_t n_41 = x_41->len;
int32_t *p_41 = x_41->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_41 = tn_arr_new(n_41, 8, 74474061910);
#else
tn_arr *t_41 = tn_arr_new(n_41, 4, 74474061910);
#endif
tn_arr * *o_41 = t_41->p;
struct c_mesh_reduce_535 c_mesh_reduce_535 = { p_41, o_41 };
if (tn_par(w_mesh_reduce_499, &c_mesh_reduce_535, sizeof c_mesh_reduce_535, n_41, 24, 0)) {
} else {
for (int64_t i_41 = 0; i_41 < n_41; i_41++) {
v19 = p_41[i_41];
#if __SIZEOF_POINTER__ == 8
tn_arr * t_42 = tn_arr_new(0, 8, 74474061910);
#else
tn_arr * t_42 = tn_arr_new(0, 4, 74474061910);
#endif
o_41[i_41] = t_42;
}
}
v15 = t_41;
#if __SIZEOF_POINTER__ == 8
void * t_43 = tn_alloc(48);
#else
void * t_43 = tn_alloc(28);
#endif
*(void **)t_43 = (void *)f_compress_files_parallel_for;
*(tn_arr * *)((char *)t_43 + 8) = v15;
#if __SIZEOF_POINTER__ == 8
*(tn_arr * *)((char *)t_43 + 16) = v0;
*(tn_arr * *)((char *)t_43 + 24) = v8;
*(tn_arr * *)((char *)t_43 + 32) = v10;
*(void * *)((char *)t_43 + 40) = v14;
#else
*(tn_arr * *)((char *)t_43 + 12) = v0;
*(tn_arr * *)((char *)t_43 + 16) = v8;
*(tn_arr * *)((char *)t_43 + 20) = v10;
*(void * *)((char *)t_43 + 24) = v14;
#endif
tn_conc((int64_t)(0), (int64_t)(((int64_t)0)), (int64_t)(((int64_t)v12)), (int64_t)(intptr_t)(t_43), (int64_t)(768));
tn_arr * t_44 = v15;
int32_t t_45 = t_44->len;
int64_t l_46 = v9->len; void *d_46 = (void *)v9->p;
for (int64_t it_44 = 0; it_44 < t_45; it_44++) {
v17 = ((tn_arr * *)t_44->p)[it_44];
tn_arr * t_47 = v17;
int32_t t_48 = t_47->len;
for (int64_t it_47 = 0; it_47 < t_48; it_47++) {
v18 = ((S_pack_compression__Result * *)t_47->p)[it_47];
int32_t t_49 = v18->f0;
int64_t t_50 = (int64_t)t_49;
tn_str * t_51 = v18->f1;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_46, 0)) tn_panic(1, 74474061915, t_50, l_46);
((tn_str * *)d_46)[t_50] = t_51;
}


}


return v9;
}
static inline S_compress_Bits * f__bits_compress(int32_t v0) {
tn_arr * t_1 = tn_del_arr_fill(v0, &(uint8_t){ 0 }, 1, 5158, 19193135123);
tn_arr * t_2 = tn_arr_fill((v0 / 4), &(uint32_t){ INT64_C(0) }, 4, 19193135123);
S_compress_Bits * t_3 = tn_alloc(sizeof(S_compress_Bits));
t_3->f0 = t_1;
t_3->f1 = 0;
t_3->f2 = UINT64_C(0);
t_3->f3 = 0;
t_3->f4 = t_2;
t_3->f5 = 0;
return t_3;
}
static inline void f__put_compress(S_compress_Bits * v0, int64_t v1, int32_t v2) {
uint64_t v3;
int32_t v4;
uint64_t t_1 = v0->f2;
int32_t t_2 = v0->f3;
v3 = (t_1 | ((uint64_t)((uint64_t)((uint64_t)v1) << (t_2 & 63))));
int32_t t_3 = v0->f3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, v2, &t_4), 0)) tn_panic(217, 19193135128, 0, 0);
v4 = t_4;
if ((v4 >= 32)) {
tn_arr * t_5 = v0->f4;
int32_t t_6 = v0->f5;
int64_t t_7 = (int64_t)t_6;
int64_t t_8 = ((int64_t)(v3 & UINT64_C(4294967295)));
if (__builtin_expect((uint32_t)t_8 != t_8, 0)) tn_panic(17, 19193135130, t_8, 5);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 19193135130, t_7, t_5->len);
((uint32_t *)t_5->p)[t_7] = t_8;
int32_t t_9 = v0->f5;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 19193135131, 0, 0);
v0->f5 = t_10;
v0->f2 = (v3 >> (32 & 63));
v0->f3 = (v4 - 32);
} else {
v0->f2 = v3;
v0->f3 = v4;
}
}
static void f__flush_compress(S_compress_Bits * v0) {
tn_arr * v1;
tn_arr * v2;
int32_t v3;
int32_t v4;
int64_t v5;
tn_arr * t_1 = v0->f0;
v1 = t_1;
tn_arr * t_2 = v0->f4;
v2 = t_2;
int32_t t_3 = v0->f1;
v3 = t_3;
int32_t t_4 = v0->f5;
int32_t t_5 = t_4;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
int64_t l_7 = v1->len; void *d_7 = (void *)v1->p;
int64_t t_8 = INT64_C(0) * 4;
int64_t t_9 = v3;
int64_t t_10 = t_8 + t_9;
int64_t t_11 = INT64_C(0) * 4;
int64_t t_12 = v3;
int64_t t_13 = t_11 + t_12;
int64_t t_14 = 1;
int64_t t_15 = t_13 + t_14;
int64_t t_16 = INT64_C(0) * 4;
int64_t t_17 = v3;
int64_t t_18 = t_16 + t_17;
int64_t t_19 = 2;
int64_t t_20 = t_18 + t_19;
int64_t t_21 = INT64_C(0) * 4;
int64_t t_22 = v3;
int64_t t_23 = t_21 + t_22;
int64_t t_24 = 3;
int64_t t_25 = t_23 + t_24;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_6) && tn_fits_int(t_8, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1) && tn_fits_int(t_10, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1) && tn_fits(t_10, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1, l_7) && tn_fits_int(t_11, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1) && tn_fits_int(t_13, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1) && tn_fits_int(t_15, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1) && tn_fits(t_15, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1, l_7) && tn_fits_int(t_16, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1) && tn_fits_int(t_18, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1) && tn_fits_int(t_20, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1) && tn_fits(t_20, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1, l_7) && tn_fits_int(t_21, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1) && tn_fits_int(t_23, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1) && tn_fits_int(t_25, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1) && tn_fits(t_25, (int64_t)(0) * 4, ((int64_t)(t_5) - 1) * 4 + 1, l_7), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_5; v4++) {
int64_t t_26 = ((uint32_t *)d_6)[(int64_t)v4];
v5 = t_26;
int64_t t_27 = ((int64_t)v3 + ((int64_t)4 * (int64_t)v4));
((tn_u8 *)d_7)[t_27] = ((int32_t)(v5 & INT64_C(255)));
int64_t t_28 = (((int64_t)v3 + ((int64_t)4 * (int64_t)v4)) + (int64_t)1);
((tn_u8 *)d_7)[t_28] = ((int32_t)((v5 >> (8 & 63)) & INT64_C(255)));
int64_t t_29 = (((int64_t)v3 + ((int64_t)4 * (int64_t)v4)) + (int64_t)2);
((tn_u8 *)d_7)[t_29] = ((int32_t)((v5 >> (16 & 63)) & INT64_C(255)));
int64_t t_30 = (((int64_t)v3 + ((int64_t)4 * (int64_t)v4)) + (int64_t)3);
((tn_u8 *)d_7)[t_30] = ((int32_t)(v5 >> (24 & 63)));
}
} else {
for (v4 = 0; v4 < t_5; v4++) {
int64_t t_31 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_6, 0)) tn_panic(1, 19193135145, t_31, l_6);
int64_t t_32 = ((uint32_t *)d_6)[t_31];
v5 = t_32;
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(4, v4, &t_33), 0)) tn_panic(217, 19193135146, 0, 0);
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v3, t_33, &t_34), 0)) tn_panic(217, 19193135146, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_7, 0)) tn_panic(1, 19193135146, t_35, l_7);
((tn_u8 *)d_7)[t_35] = ((int32_t)(v5 & INT64_C(255)));
int32_t t_36; if (__builtin_expect(__builtin_mul_overflow(4, v4, &t_36), 0)) tn_panic(217, 19193135147, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v3, t_36, &t_37), 0)) tn_panic(217, 19193135147, 0, 0);
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(t_37, 1, &t_38), 0)) tn_panic(217, 19193135147, 0, 0);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_7, 0)) tn_panic(1, 19193135147, t_39, l_7);
((tn_u8 *)d_7)[t_39] = ((int32_t)((v5 >> (8 & 63)) & INT64_C(255)));
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(4, v4, &t_40), 0)) tn_panic(217, 19193135148, 0, 0);
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v3, t_40, &t_41), 0)) tn_panic(217, 19193135148, 0, 0);
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(t_41, 2, &t_42), 0)) tn_panic(217, 19193135148, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_7, 0)) tn_panic(1, 19193135148, t_43, l_7);
((tn_u8 *)d_7)[t_43] = ((int32_t)((v5 >> (16 & 63)) & INT64_C(255)));
int32_t t_44; if (__builtin_expect(__builtin_mul_overflow(4, v4, &t_44), 0)) tn_panic(217, 19193135149, 0, 0);
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v3, t_44, &t_45), 0)) tn_panic(217, 19193135149, 0, 0);
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(t_45, 3, &t_46), 0)) tn_panic(217, 19193135149, 0, 0);
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_7, 0)) tn_panic(1, 19193135149, t_47, l_7);
((tn_u8 *)d_7)[t_47] = ((int32_t)(v5 >> (24 & 63)));
}

}

int32_t t_48 = v0->f5;
int32_t t_49; if (__builtin_expect(__builtin_mul_overflow(4, t_48, &t_49), 0)) tn_panic(217, 19193135151, 0, 0);
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v3, t_49, &t_50), 0)) tn_panic(217, 19193135151, 0, 0);
v0->f1 = t_50;
v0->f5 = 0;
int64_t l_51 = v1->len; void *d_51 = (void *)v1->p;
for (;;) {
int32_t t_52 = v0->f3;
if (!(t_52 > 0)) break;
int32_t t_53 = v0->f1;
int64_t t_54 = (int64_t)t_53;
uint64_t t_55 = v0->f2;
uint64_t t_56 = (t_55 & UINT64_C(255));
if (__builtin_expect(t_56 > INT32_MAX, 0)) tn_panic(117, 19193135154, t_56, 4);
int32_t t_57 = ((int32_t)t_56);
if (__builtin_expect((uint8_t)t_57 != t_57, 0)) tn_panic(17, 19193135154, t_57, 1);
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_51, 0)) tn_panic(1, 19193135154, t_54, l_51);
((tn_u8 *)d_51)[t_54] = t_57;
int32_t t_58 = v0->f1;
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(t_58, 1, &t_59), 0)) tn_panic(217, 19193135155, 0, 0);
v0->f1 = t_59;
uint64_t t_60 = v0->f2;
v0->f2 = (t_60 >> (UINT64_C(8) & 63));
int32_t t_61 = v0->f3;
int32_t t_62; if (__builtin_expect(__builtin_sub_overflow(t_61, 8, &t_62), 0)) tn_panic(217, 19193135157, 0, 0);
v0->f3 = t_62;
}


v0->f2 = UINT64_C(0);
v0->f3 = 0;
}
static inline void f__byte_compress(S_compress_Bits * v0, int32_t v1) {
tn_arr * t_1 = v0->f0;
int32_t t_2 = v0->f1;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint8_t)v1 != v1, 0)) tn_panic(17, 19193135164, v1, 1);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 19193135164, t_3, t_1->len);
((tn_u8 *)t_1->p)[t_3] = v1;
int32_t t_4 = v0->f1;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 19193135165, 0, 0);
v0->f1 = t_5;
}
static void f__number_compress(S_compress_Bits * v0, int64_t v1, int32_t v2) {
int32_t v3;
int32_t t_1 = v2;
{
for (v3 = 0; v3 < t_1; v3++) {
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(8, v3, &t_2), 0)) tn_panic(217, 19193135170, 0, 0);
f__byte_compress(v0, ((int32_t)((v1 >> (t_2 & 63)) & INT64_C(255))));
}

}

}
static tn_arr * f__shares_compress(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
int64_t v9;
int32_t v10;
int32_t v11;
int64_t v12;
v3 = ((int32_t)((uint32_t)1 << (v2 & 31)));
tn_arr *x_1 = v0;
int64_t n_1 = x_1->len;
int32_t *p_1 = x_1->p;
tn_arr *t_1 = tn_arr_new(n_1, 4, 19193135176);
int32_t *o_1 = t_1->p;
struct c_mesh_reduce_1125 c_mesh_reduce_1125 = { p_1, o_1, v3, v1 };
if (tn_par(w_mesh_reduce_1005, &c_mesh_reduce_1125, sizeof c_mesh_reduce_1125, n_1, 31, 0)) {
} else {
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v4 = p_1[i_1];
int32_t t_2;
uint8_t t_3 = (v4 == 0);
switch (t_3) {
case INT64_C(1):
{
t_2 = 0;
break;
}
default: {
int32_t t_4;
uint8_t t_5 = ((((int64_t)((int64_t)v4)) * ((int64_t)v3)) <= ((int64_t)v1));
switch (t_5) {
case INT64_C(1):
{
t_4 = (-1);
break;
}
default: {
int64_t t_6 = (((int64_t)((int64_t)v4)) * ((int64_t)v3));
int64_t t_7 = ((int64_t)v1);
if (__builtin_expect(t_7 == 0, 0)) tn_panic(2, 19193135176, 0, 0);
int64_t t_8 = (t_6 / t_7);
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 19193135176, t_8, 4);
t_4 = ((int32_t)t_8);
break;
}
}
t_2 = t_4;
break;
}
}
o_1[i_1] = t_2;
}
}
v5 = t_1;
v6 = v3;
tn_arr * t_9 = v5;
int32_t t_10 = t_9->len;
for (int64_t it_9 = 0; it_9 < t_10; it_9++) {
v7 = ((int32_t *)t_9->p)[it_9];
if (__builtin_expect(v7 == INT32_MIN, 0)) tn_panic(217, 19193135178, 0, 0);
int32_t t_11 = v7 < 0 ? -v7 : v7;
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(v6, t_11, &t_12), 0)) tn_panic(217, 19193135178, 0, 0);
v6 = t_12;
}


int64_t l_13 = v5->len; void *d_13 = (void *)v5->p;
int64_t l_14 = v0->len; void *d_14 = (void *)v0->p;
for (;;) {
if (!(v6 != 0)) break;
v8 = (-1);
v9 = ((int64_t)INT64_C(0));
int32_t t_15 = v5->len;
int32_t t_16 = t_15;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_16, l_13) && tn_fits(INT64_C(0), 0, t_16, l_14), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_16; v10++) {
int32_t t_17 = ((int32_t *)d_13)[(int64_t)v10];
v11 = t_17;
uint8_t t_18 = (v11 == 0);
if (!t_18) {
uint8_t t_19 = (v6 < 0);
if (t_19) {
t_19 = (v11 < 2);
}
t_18 = t_19;
}
if (t_18) {
continue;
}
int64_t t_20;
uint8_t t_21 = (v6 > 0);
switch (t_21) {
case INT64_C(1):
{
int32_t t_22 = ((int32_t *)d_14)[(int64_t)v10];
int64_t t_23 = ((int64_t)v11);
int64_t t_24 = t_23 < 0 ? -t_23 : t_23;
int64_t t_25 = (((int64_t)((int64_t)t_22)) * INT64_C(1024));
if (__builtin_expect(t_24 == 0, 0)) tn_panic(2, 19193135186, 0, 0);
t_20 = (t_25 / t_24);
break;
}
default: {
int32_t t_26 = ((int32_t *)d_14)[(int64_t)v10];
int64_t t_27 = ((- ((int64_t)((int64_t)t_26))) * INT64_C(1024));
int64_t t_28 = (((int64_t)v11) - INT64_C(1));
if (__builtin_expect(t_28 == 0, 0)) tn_panic(2, 19193135186, 0, 0);
t_20 = (t_27 / t_28);
break;
}
}
v12 = t_20;
uint8_t t_29 = (v8 < 0);
if (!t_29) {
t_29 = (v12 > v9);
}
if (t_29) {
v8 = v10;
v9 = v12;
}
}
} else {
for (v10 = 0; v10 < t_16; v10++) {
int64_t t_30 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_13, 0)) tn_panic(1, 19193135183, t_30, l_13);
int32_t t_31 = ((int32_t *)d_13)[t_30];
v11 = t_31;
uint8_t t_32 = (v11 == 0);
if (!t_32) {
uint8_t t_33 = (v6 < 0);
if (t_33) {
t_33 = (v11 < 2);
}
t_32 = t_33;
}
if (t_32) {
continue;
}
int64_t t_34;
uint8_t t_35 = (v6 > 0);
switch (t_35) {
case INT64_C(1):
{
int64_t t_36 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_14, 0)) tn_panic(1, 19193135186, t_36, l_14);
int32_t t_37 = ((int32_t *)d_14)[t_36];
int64_t t_38 = ((int64_t)v11);
int64_t t_39 = t_38 < 0 ? -t_38 : t_38;
int64_t t_40 = (((int64_t)((int64_t)t_37)) * INT64_C(1024));
if (__builtin_expect(t_39 == 0, 0)) tn_panic(2, 19193135186, 0, 0);
t_34 = (t_40 / t_39);
break;
}
default: {
int64_t t_41 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_14, 0)) tn_panic(1, 19193135186, t_41, l_14);
int32_t t_42 = ((int32_t *)d_14)[t_41];
int64_t t_43 = ((- ((int64_t)((int64_t)t_42))) * INT64_C(1024));
int64_t t_44 = (((int64_t)v11) - INT64_C(1));
if (__builtin_expect(t_44 == 0, 0)) tn_panic(2, 19193135186, 0, 0);
t_34 = (t_43 / t_44);
break;
}
}
v12 = t_34;
uint8_t t_45 = (v8 < 0);
if (!t_45) {
t_45 = (v12 > v9);
}
if (t_45) {
v8 = v10;
v9 = v12;
}
}

}

if ((v6 > 0)) {
int64_t t_46 = (int64_t)v8;
int64_t t_47 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_13, 0)) tn_panic(1, 19193135192, t_47, l_13);
int32_t t_48 = ((int32_t *)d_13)[t_47];
if (__builtin_expect(t_48 == INT32_MIN, 0)) tn_panic(217, 19193135192, 0, 0);
int32_t t_49 = t_48 < 0 ? -t_48 : t_48;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_49, 1, &t_50), 0)) tn_panic(217, 19193135192, 0, 0);
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_13, 0)) tn_panic(1, 19193135192, t_46, l_13);
((int32_t *)d_13)[t_46] = t_50;
} else {
int64_t t_51 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_13, 0)) tn_panic(1, 19193135192, t_51, l_13);
int32_t t_52 = ((int32_t *)d_13)[t_51];
int32_t t_53; if (__builtin_expect(__builtin_sub_overflow(t_52, 1, &t_53), 0)) tn_panic(217, 19193135192, 0, 0);
((int32_t *)d_13)[t_51] = t_53;
}
int32_t t_54;
uint8_t t_55 = (v6 > 0);
switch (t_55) {
case INT64_C(1):
{
t_54 = (-1);
break;
}
default: {
t_54 = 1;
break;
}
}
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v6, t_54, &t_56), 0)) tn_panic(217, 19193135193, 0, 0);
v6 = t_56;
}


return v5;
}
static S_compress_Coder * f__coder(tn_arr * v0, int32_t v1) {
int32_t v2;
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_arr * v7;
tn_arr * v8;
tn_arr * v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
v2 = ((int32_t)((uint32_t)1 << (v1 & 31)));
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_del_arr_fill(t_1, &(int32_t){ 0 }, 4, 5163, 19193135210);
v3 = t_2;
v4 = 0;
int32_t t_3 = v0->len;
int32_t t_4 = t_3;
int64_t l_5 = v3->len; void *d_5 = (void *)v3->p;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_4; v5++) {
int64_t t_7 = (int64_t)v5;
((int32_t *)d_5)[t_7] = v4;
int32_t t_8 = ((int32_t *)d_6)[(int64_t)v5];
if (__builtin_expect(t_8 == INT32_MIN, 0)) tn_panic(217, 19193135214, 0, 0);
int32_t t_9 = t_8 < 0 ? -t_8 : t_8;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v4, t_9, &t_10), 0)) tn_panic(217, 19193135214, 0, 0);
v4 = t_10;
}
} else {
for (v5 = 0; v5 < t_4; v5++) {
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_5, 0)) tn_panic(1, 19193135213, t_11, l_5);
((int32_t *)d_5)[t_11] = v4;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_6, 0)) tn_panic(1, 19193135214, t_12, l_6);
int32_t t_13 = ((int32_t *)d_6)[t_12];
if (__builtin_expect(t_13 == INT32_MIN, 0)) tn_panic(217, 19193135214, 0, 0);
int32_t t_14 = t_13 < 0 ? -t_13 : t_13;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v4, t_14, &t_15), 0)) tn_panic(217, 19193135214, 0, 0);
v4 = t_15;
}

}

int32_t t_16 = v0->len;
int64_t a_17 = 0, n_17 = tn_range_len(a_17, t_16, 19193135216);
tn_arr *t_17 = tn_arr_new(n_17, 4, 19193135216);
int32_t *o_17 = t_17->p;
struct c_mesh_reduce_1126 c_mesh_reduce_1126 = { a_17, o_17, v3, v0 };
if (tn_par(w_mesh_reduce_1006, &c_mesh_reduce_1126, sizeof c_mesh_reduce_1126, n_17, 10, 0)) {
} else {
for (int64_t i_17 = 0; i_17 < n_17; i_17++) {
v6 = a_17 + i_17;
int64_t t_18 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v3->len, 0)) tn_panic(1, 19193135216, t_18, v3->len);
int32_t t_19 = ((int32_t *)v3->p)[t_18];
int64_t t_20 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 19193135216, t_20, v0->len);
int32_t t_21 = ((int32_t *)v0->p)[t_20];
if (__builtin_expect(t_21 == INT32_MIN, 0)) tn_panic(217, 19193135216, 0, 0);
int32_t t_22 = t_21 < 0 ? -t_21 : t_21;
int32_t t_23; if (__builtin_expect(__builtin_sub_overflow(t_19, t_22, &t_23), 0)) tn_panic(217, 19193135216, 0, 0);
o_17[i_17] = t_23;
}
}
v7 = t_17;
tn_arr * t_24 = tn_arr_copy(v3, 4, 19193135217);
v8 = t_24;
tn_arr * t_25 = tn_del_arr_fill(v2, &(int32_t){ 0 }, 4, 5163, 19193135218);
v9 = t_25;
tn_arr * t_26 = f_spread_codes(v0, v1);
v10 = t_26;
int32_t t_27 = v2;
int64_t l_28 = v10->len; void *d_28 = (void *)v10->p;
int64_t l_29 = v3->len; void *d_29 = (void *)v3->p;
int64_t l_30 = v9->len; void *d_30 = (void *)v9->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_27, l_28), 1), 1, 1.0)) {
for (v11 = 0; v11 < t_27; v11++) {
int32_t t_31 = ((int32_t *)d_28)[(int64_t)v11];
v12 = t_31;
int64_t t_32 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_29, 0)) tn_panic(1, 19193135222, t_32, l_29);
int32_t t_33 = ((int32_t *)d_29)[t_32];
int64_t t_34 = (int64_t)t_33;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v11, v2, &t_35), 0)) tn_panic(217, 19193135222, 0, 0);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_30, 0)) tn_panic(1, 19193135222, t_34, l_30);
((int32_t *)d_30)[t_34] = t_35;
int64_t t_36 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_29, 0)) tn_panic(1, 19193135223, t_36, l_29);
int32_t t_37 = ((int32_t *)d_29)[t_36];
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(t_37, 1, &t_38), 0)) tn_panic(217, 19193135223, 0, 0);
((int32_t *)d_29)[t_36] = t_38;
}
} else {
for (v11 = 0; v11 < t_27; v11++) {
int64_t t_39 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_28, 0)) tn_panic(1, 19193135221, t_39, l_28);
int32_t t_40 = ((int32_t *)d_28)[t_39];
v12 = t_40;
int64_t t_41 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_29, 0)) tn_panic(1, 19193135222, t_41, l_29);
int32_t t_42 = ((int32_t *)d_29)[t_41];
int64_t t_43 = (int64_t)t_42;
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v11, v2, &t_44), 0)) tn_panic(217, 19193135222, 0, 0);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_30, 0)) tn_panic(1, 19193135222, t_43, l_30);
((int32_t *)d_30)[t_43] = t_44;
int64_t t_45 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_29, 0)) tn_panic(1, 19193135223, t_45, l_29);
int32_t t_46 = ((int32_t *)d_29)[t_45];
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(t_46, 1, &t_47), 0)) tn_panic(217, 19193135223, 0, 0);
((int32_t *)d_29)[t_45] = t_47;
}

}

tn_arr *x_48 = v0;
int64_t n_48 = x_48->len;
int32_t *p_48 = x_48->p;
tn_arr *t_48 = tn_arr_new(n_48, 4, 19193135225);
int32_t *o_48 = t_48->p;
struct c_mesh_reduce_1127 c_mesh_reduce_1127 = { p_48, o_48, v1 };
if (tn_par(w_mesh_reduce_1007, &c_mesh_reduce_1127, sizeof c_mesh_reduce_1127, n_48, 37, 0)) {
} else {
for (int64_t i_48 = 0; i_48 < n_48; i_48++) {
v13 = p_48[i_48];
if (__builtin_expect(v13 == INT32_MIN, 0)) tn_panic(217, 19193135225, 0, 0);
int32_t t_49 = v13 < 0 ? -v13 : v13;
int32_t t_50 = 1 > t_49 ? 1 : t_49;
int32_t t_51 = f__bits_of(t_50, v1);
o_48[i_48] = t_51;
}
}
tn_arr *x_52 = v8;
int64_t n_52 = x_52->len;
int32_t *p_52 = x_52->p;
tn_arr *t_52 = tn_arr_new(n_52, 4, 19193135225);
int32_t *o_52 = t_52->p;
struct c_mesh_reduce_1128 c_mesh_reduce_1128 = { p_52, o_52, v9, v2 };
if (tn_par(w_mesh_reduce_1008, &c_mesh_reduce_1128, sizeof c_mesh_reduce_1128, n_52, 8, 0)) {
} else {
for (int64_t i_52 = 0; i_52 < n_52; i_52++) {
v14 = p_52[i_52];
int32_t t_53; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_53), 0)) tn_panic(217, 19193135225, 0, 0);
int32_t t_54 = t_53 < v14 ? t_53 : v14;
int64_t t_55 = (int64_t)t_54;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v9->len, 0)) tn_panic(1, 19193135225, t_55, v9->len);
int32_t t_56 = ((int32_t *)v9->p)[t_55];
o_52[i_52] = t_56;
}
}
S_compress_Coder * t_57 = tn_alloc(sizeof(S_compress_Coder));
t_57->f0 = v1;
t_57->f1 = v9;
t_57->f2 = t_48;
t_57->f3 = v7;
t_57->f4 = t_52;
return t_57;
}
static inline int32_t f__bits_of(int32_t v0, int32_t v1) {
int32_t v2;
int32_t t_1;
uint8_t t_2 = (v0 > 1);
switch (t_2) {
case INT64_C(1):
{
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(v0, 1, &t_3), 0)) tn_panic(217, 19193135230, 0, 0);
int32_t t_4 = f_high_codes(t_3);
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v1, t_4, &t_5), 0)) tn_panic(217, 19193135230, 0, 0);
t_1 = t_5;
break;
}
default: {
t_1 = v1;
break;
}
}
v2 = t_1;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(((int32_t)((uint32_t)v2 << (16 & 31))), ((int32_t)((uint32_t)v0 << (v2 & 31))), &t_6), 0)) tn_panic(217, 19193135231, 0, 0);
return t_6;
}
static inline S_compress_Coder * f__single_compress(int32_t v0) {
tn_arr * t_1 = tn_del_arr_new(0, 1, 4, 5163, 19193135236);
((int32_t *)t_1->p)[0] = 1;
tn_arr * t_2 = tn_del_arr_fill(v0, &(int32_t){ 0 }, 4, 5163, 19193135236);
tn_arr * t_3 = tn_del_arr_fill(v0, &(int32_t){ (-1) }, 4, 5163, 19193135236);
tn_arr * t_4 = tn_del_arr_fill(v0, &(int32_t){ 1 }, 4, 5163, 19193135236);
S_compress_Coder * t_5 = tn_alloc(sizeof(S_compress_Coder));
t_5->f0 = 0;
t_5->f1 = t_1;
t_5->f2 = t_2;
t_5->f3 = t_3;
t_5->f4 = t_4;
return t_5;
}
static inline int32_t f__step_compress(S_compress_Bits * v0, S_compress_Coder * v1, int32_t v2, int32_t v3) {
int32_t v4;
tn_arr * t_1 = v1->f2;
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 19193135241, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v2, t_3, &t_4), 0)) tn_panic(217, 19193135241, 0, 0);
v4 = (t_4 >> (16 & 31));
f__put_compress(v0, ((int64_t)(((int64_t)v2) & (((int64_t)((uint64_t)INT64_C(1) << (v4 & 63))) - INT64_C(1)))), v4);
tn_arr * t_5 = v1->f1;
tn_arr * t_6 = v1->f3;
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 19193135243, t_7, t_6->len);
int32_t t_8 = ((int32_t *)t_6->p)[t_7];
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, (v2 >> (v4 & 31)), &t_9), 0)) tn_panic(217, 19193135243, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_5->len, 0)) tn_panic(1, 19193135243, t_10, t_5->len);
int32_t t_11 = ((int32_t *)t_5->p)[t_10];
return t_11;
}
static void f__describe_compress(S_compress_Bits * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
f__put_compress(v0, ((int64_t)(((int64_t)v2) - INT64_C(5))), 4);
v3 = ((int32_t)((uint32_t)1 << (v2 & 31)));
v4 = 0;
int64_t l_1 = v1->len; void *d_1 = (void *)v1->p;
for (;;) {
if (!(v3 > 0)) break;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_2), 0)) tn_panic(217, 19193135252, 0, 0);
int32_t t_3 = f_high_codes(t_2);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 19193135252, 0, 0);
v5 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(((int32_t)((uint32_t)1 << (v5 & 31))), 2, &t_5), 0)) tn_panic(217, 19193135253, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_5, v3, &t_6), 0)) tn_panic(217, 19193135253, 0, 0);
v6 = t_6;
int64_t t_7 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_1, 0)) tn_panic(1, 19193135254, t_7, l_1);
int32_t t_8 = ((int32_t *)d_1)[t_7];
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 19193135254, 0, 0);
v7 = t_9;
if ((v7 < v6)) {
f__put_compress(v0, ((int64_t)((int64_t)v7)), (v5 - 1));
} else {
int64_t t_10;
uint8_t t_11 = (v7 >= ((int32_t)((uint32_t)1 << ((v5 - 1) & 31))));
switch (t_11) {
case INT64_C(1):
{
t_10 = (((int64_t)v7) + ((int64_t)v6));
break;
}
default: {
t_10 = ((int64_t)v7);
break;
}
}
f__put_compress(v0, ((int64_t)t_10), v5);
}
int64_t t_12 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_1, 0)) tn_panic(1, 19193135256, t_12, l_1);
int32_t t_13 = ((int32_t *)d_1)[t_12];
if (__builtin_expect(t_13 == INT32_MIN, 0)) tn_panic(217, 19193135256, 0, 0);
int32_t t_14 = t_13 < 0 ? -t_13 : t_13;
v3 = (v3 - t_14);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_15), 0)) tn_panic(217, 19193135257, 0, 0);
v4 = t_15;
if ((v7 == 1)) {
v8 = 0;
for (;;) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v4, v8, &t_16), 0)) tn_panic(217, 19193135260, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_1, 0)) tn_panic(1, 19193135260, t_17, l_1);
int32_t t_18 = ((int32_t *)d_1)[t_17];
if (!(t_18 == 0)) break;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_19), 0)) tn_panic(217, 19193135260, 0, 0);
v8 = t_19;
}


int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v4, v8, &t_20), 0)) tn_panic(217, 19193135261, 0, 0);
v4 = t_20;
for (;;) {
if (!(v8 >= 3)) break;
f__put_compress(v0, INT64_C(3), 2);
v8 = (v8 - 3);
}


f__put_compress(v0, ((int64_t)((int64_t)v8)), 2);
}
}


f__flush_compress(v0);
}
static inline int32_t f__log2(int32_t v0) {
int32_t v1;
int64_t v2;
int32_t v3;
int32_t v4;
int32_t t_1 = f_high_codes(v0);
v1 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(30, v1, &t_2), 0)) tn_panic(217, 19193135275, 0, 0);
v2 = ((int64_t)((uint64_t)((int64_t)((int64_t)v0)) << (t_2 & 63)));
v3 = 0;
{
for (v4 = 0; v4 < 8; v4++) {
v2 = ((v2 * v2) >> (30 & 63));
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t_3), 0)) tn_panic(217, 19193135279, 0, 0);
v3 = t_3;
if ((v2 >= ((int64_t)((uint64_t)INT64_C(1) << (31 & 63))))) {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_4), 0)) tn_panic(217, 19193135281, 0, 0);
v3 = t_4;
v2 = (v2 >> (INT64_C(1) & 63));
}
}

}

int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v1, 256, &t_5), 0)) tn_panic(217, 19193135285, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, v3, &t_6), 0)) tn_panic(217, 19193135285, 0, 0);
return t_6;
}
static inline int64_t f__cost_compress(tn_arr * v0, tn_arr * v1, int32_t v2) {
int64_t v3;
int32_t v4;
v3 = ((int64_t)INT64_C(0));
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_2; v4++) {
int32_t t_5 = ((int32_t *)d_3)[(int64_t)v4];
if ((t_5 == 0)) {
continue;
}
int32_t t_6 = v1->len;
uint8_t t_7 = (v4 >= t_6);
if (!t_7) {
int32_t t_8 = ((int32_t *)d_4)[(int64_t)v4];
t_7 = (t_8 == 0);
}
if (t_7) {
return INT64_C(-1);
}
int32_t t_9 = ((int32_t *)d_3)[(int64_t)v4];
int32_t t_10 = ((int32_t *)d_4)[(int64_t)v4];
if (__builtin_expect(t_10 == INT32_MIN, 0)) tn_panic(217, 19193135294, 0, 0);
int32_t t_11 = t_10 < 0 ? -t_10 : t_10;
int32_t t_12 = f__log2(t_11);
v3 = (v3 + (((int64_t)((int64_t)t_9)) * ((((int64_t)v2) * INT64_C(256)) - ((int64_t)t_12))));
}
} else {
for (v4 = 0; v4 < t_2; v4++) {
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 19193135292, t_13, l_3);
int32_t t_14 = ((int32_t *)d_3)[t_13];
if ((t_14 == 0)) {
continue;
}
int32_t t_15 = v1->len;
uint8_t t_16 = (v4 >= t_15);
if (!t_16) {
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_4, 0)) tn_panic(1, 19193135293, t_17, l_4);
int32_t t_18 = ((int32_t *)d_4)[t_17];
t_16 = (t_18 == 0);
}
if (t_16) {
return INT64_C(-1);
}
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 19193135294, t_19, l_3);
int32_t t_20 = ((int32_t *)d_3)[t_19];
int64_t t_21 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_4, 0)) tn_panic(1, 19193135294, t_21, l_4);
int32_t t_22 = ((int32_t *)d_4)[t_21];
if (__builtin_expect(t_22 == INT32_MIN, 0)) tn_panic(217, 19193135294, 0, 0);
int32_t t_23 = t_22 < 0 ? -t_22 : t_22;
int32_t t_24 = f__log2(t_23);
v3 = (v3 + (((int64_t)((int64_t)t_20)) * ((((int64_t)v2) * INT64_C(256)) - ((int64_t)t_24))));
}

}

int64_t t_25 = INT64_C(256);
return (v3 / t_25);
}
static inline int32_t f__table_log(int32_t v0, int32_t v1, int32_t v2) {
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v0, 1, &t_1), 0)) tn_panic(217, 19193135300, 0, 0);
int32_t t_2 = 1 > t_1 ? 1 : t_1;
int32_t t_3 = f_high_codes(t_2);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 19193135300, 0, 0);
int32_t t_5 = t_4 > 5 ? t_4 : 5;
int32_t t_6 = f_high_codes(v1);
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_6, 2, &t_7), 0)) tn_panic(217, 19193135300, 0, 0);
int32_t t_8 = t_7 < v2 ? t_7 : v2;
int32_t t_9 = t_8 > t_5 ? t_8 : t_5;
return t_9;
}
static tn_arr * f__trim_compress(tn_arr * v0) {
int32_t v1;
int32_t t_1 = v0->len;
v1 = t_1;
for (;;) {
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_2), 0)) tn_panic(217, 19193135306, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 19193135306, t_3, v0->len);
int32_t t_4 = ((int32_t *)v0->p)[t_3];
if (!(t_4 == 0)) break;
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_5), 0)) tn_panic(217, 19193135306, 0, 0);
v1 = t_5;
}


tn_arr * t_6 = tn_arr_slice(v0, 0, (int64_t)v1, 4, 5163, 19193135307);
return t_6;
}
static tn_arr * f__huffman(tn_arr * v0) {
int32_t v1;
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_arr * v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int64_t v11;
int32_t v12;
int32_t v13;
tn_arr * v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
tn_arr * v20;
int32_t v21;
int32_t t_1 = v0->len;
int64_t a_2 = 0, n_2 = tn_range_len(a_2, t_1, 19193135312);
tn_arr *t_2 = tn_arr_new(n_2, 4, 19193135312);
int32_t *o_2 = t_2->p;
struct c_mesh_reduce_1129 c_mesh_reduce_1129 = { a_2, o_2, v0 };
if (tn_par(w_mesh_reduce_1009, &c_mesh_reduce_1129, sizeof c_mesh_reduce_1129, n_2, 7, 0)) {
t_2->len = tn_par_pack(o_2, 4);
} else {
int64_t k_2 = 0;
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v1 = a_2 + i_2;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 19193135312, t_3, v0->len);
int32_t t_4 = ((int32_t *)v0->p)[t_3];
o_2[k_2] = v1; k_2 += (t_4 > 0);
}
t_2->len = k_2;
}
v2 = t_2;
tn_arr *x_5 = v2;
int64_t n_5 = x_5->len;
int32_t *p_5 = x_5->p;
tn_arr *t_5 = tn_arr_new(n_5, 4, 19193135313);
int32_t *o_5 = t_5->p;
struct c_mesh_reduce_1130 c_mesh_reduce_1130 = { p_5, o_5, v0 };
if (tn_par(w_mesh_reduce_1010, &c_mesh_reduce_1130, sizeof c_mesh_reduce_1130, n_5, 6, 0)) {
} else {
for (int64_t i_5 = 0; i_5 < n_5; i_5++) {
v3 = p_5[i_5];
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 19193135313, t_6, v0->len);
int32_t t_7 = ((int32_t *)v0->p)[t_6];
o_5[i_5] = t_7;
}
}
tn_sort_keys(x_5, 4, t_5, 4);
int32_t t_8 = v2->len;
v4 = t_8;
tn_arr *x_9 = v2;
int64_t n_9 = x_9->len;
int32_t *p_9 = x_9->p;
tn_arr *t_9 = tn_arr_new(n_9, 8, 19193135315);
int64_t *o_9 = t_9->p;
struct c_mesh_reduce_1131 c_mesh_reduce_1131 = { p_9, o_9, v0 };
if (tn_par(w_mesh_reduce_1011, &c_mesh_reduce_1131, sizeof c_mesh_reduce_1131, n_9, 8, 0)) {
} else {
for (int64_t i_9 = 0; i_9 < n_9; i_9++) {
v5 = p_9[i_9];
int64_t t_10 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 19193135315, t_10, v0->len);
int32_t t_11 = ((int32_t *)v0->p)[t_10];
o_9[i_9] = ((int64_t)((int64_t)t_11));
}
}
v6 = t_9;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_12), 0)) tn_panic(217, 19193135316, 0, 0);
tn_arr * t_13 = tn_del_arr_fill(t_12, &(int32_t){ 0 }, 4, 5163, 19193135316);
v7 = t_13;
v8 = 0;
v9 = v4;
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_14), 0)) tn_panic(217, 19193135319, 0, 0);
int32_t t_15 = (t_14 - 1);
{
for (v10 = v4; v10 < t_15; v10++) {
v11 = ((int64_t)INT64_C(0));
int64_t l_16 = v6->len; void *d_16 = (void *)v6->p;
int64_t l_17 = v7->len; void *d_17 = (void *)v7->p;
if (__builtin_expect(tn_counts_in(v8, INT64_C(1), 0, 2) && tn_counts_in(v9, INT64_C(1), 0, 2), 1)) {
for (v12 = 0; v12 < 2; v12++) {
v13 = v9;
int32_t t_18 = v6->len;
uint8_t t_19 = (v9 >= t_18);
if (!t_19) {
uint8_t t_20 = (v8 < v4);
if (t_20) {
int64_t t_21 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_16, 0)) tn_panic(1, 19193135323, t_21, l_16);
int64_t t_22 = ((int64_t *)d_16)[t_21];
int64_t t_23 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_16, 0)) tn_panic(1, 19193135323, t_23, l_16);
int64_t t_24 = ((int64_t *)d_16)[t_23];
t_20 = (t_22 <= t_24);
}
t_19 = t_20;
}
if (t_19) {
v13 = v8;
v8 = (v8 + 1);
} else {
v9 = (v9 + 1);
}
int64_t t_25 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_16, 0)) tn_panic(1, 19193135327, t_25, l_16);
int64_t t_26 = ((int64_t *)d_16)[t_25];
v11 = (v11 + t_26);
int64_t t_27 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_17, 0)) tn_panic(1, 19193135328, t_27, l_17);
((int32_t *)d_17)[t_27] = v10;
}
} else {
for (v12 = 0; v12 < 2; v12++) {
v13 = v9;
int32_t t_28 = v6->len;
uint8_t t_29 = (v9 >= t_28);
if (!t_29) {
uint8_t t_30 = (v8 < v4);
if (t_30) {
int64_t t_31 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_16, 0)) tn_panic(1, 19193135323, t_31, l_16);
int64_t t_32 = ((int64_t *)d_16)[t_31];
int64_t t_33 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_16, 0)) tn_panic(1, 19193135323, t_33, l_16);
int64_t t_34 = ((int64_t *)d_16)[t_33];
t_30 = (t_32 <= t_34);
}
t_29 = t_30;
}
if (t_29) {
v13 = v8;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_35), 0)) tn_panic(217, 19193135325, 0, 0);
v8 = t_35;
} else {
v9 = (v9 + 1);
}
int64_t t_36 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_16, 0)) tn_panic(1, 19193135327, t_36, l_16);
int64_t t_37 = ((int64_t *)d_16)[t_36];
v11 = (v11 + t_37);
int64_t t_38 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_17, 0)) tn_panic(1, 19193135328, t_38, l_17);
((int32_t *)d_17)[t_38] = v10;
}

}

tn_del_alive(v6, 0, 19193135330);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
((int64_t *)v6->p)[v6->len++] = v11;
}

}

int32_t t_39; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_39), 0)) tn_panic(217, 19193135332, 0, 0);
tn_arr * t_40 = tn_del_arr_fill(t_39, &(int32_t){ 0 }, 4, 5163, 19193135332);
v14 = t_40;
int32_t t_41; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_41), 0)) tn_panic(217, 19193135333, 0, 0);
int32_t t_42 = t_41;
int64_t l_43 = v14->len; void *d_43 = (void *)v14->p;
int64_t l_44 = v7->len; void *d_44 = (void *)v7->p;
int64_t t_45 = 2;
int64_t t_46 = v4;
int64_t t_47 = t_45 * t_46;
int64_t t_48 = 1;
int64_t t_49 = t_47 - t_48;
int64_t t_50 = t_49 - INT64_C(0);
int64_t t_51 = 2;
int64_t t_52 = v4;
int64_t t_53 = t_51 * t_52;
int64_t t_54 = 1;
int64_t t_55 = t_53 - t_54;
int64_t t_56 = t_55 - INT64_C(0);
if (__builtin_expect_with_probability(__builtin_expect(t_47 == (int32_t)t_47 && tn_fits(t_50, ((int64_t)(t_42) - 1) * -1, (int64_t)(2) * -1 + 1, l_43) && t_53 == (int32_t)t_53 && tn_fits(t_56, ((int64_t)(t_42) - 1) * -1, (int64_t)(2) * -1 + 1, l_44), 1), 1, 1.0)) {
for (v15 = 2; v15 < t_42; v15++) {
int64_t t_57 = ((((int64_t)2 * (int64_t)v4) - (int64_t)1) - (int64_t)v15);
int32_t t_58 = ((int32_t *)d_44)[((((int64_t)2 * (int64_t)v4) - (int64_t)1) - (int64_t)v15)];
int64_t t_59 = (int64_t)t_58;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_43, 0)) tn_panic(1, 19193135333, t_59, l_43);
int32_t t_60 = ((int32_t *)d_43)[t_59];
int32_t t_61; if (__builtin_expect(__builtin_add_overflow(t_60, 1, &t_61), 0)) tn_panic(217, 19193135333, 0, 0);
((int32_t *)d_43)[t_57] = t_61;
}
} else {
for (v15 = 2; v15 < t_42; v15++) {
int32_t t_62; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_62), 0)) tn_panic(217, 19193135333, 0, 0);
int64_t t_63 = (((int64_t)t_62 - (int64_t)1) - (int64_t)v15);
int32_t t_64; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_64), 0)) tn_panic(217, 19193135333, 0, 0);
int64_t t_65 = (((int64_t)t_64 - (int64_t)1) - (int64_t)v15);
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_44, 0)) tn_panic(1, 19193135333, t_65, l_44);
int32_t t_66 = ((int32_t *)d_44)[t_65];
int64_t t_67 = (int64_t)t_66;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_43, 0)) tn_panic(1, 19193135333, t_67, l_43);
int32_t t_68 = ((int32_t *)d_43)[t_67];
int32_t t_69; if (__builtin_expect(__builtin_add_overflow(t_68, 1, &t_69), 0)) tn_panic(217, 19193135333, 0, 0);
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_43, 0)) tn_panic(1, 19193135333, t_63, l_43);
((int32_t *)d_43)[t_63] = t_69;
}

}

v16 = ((int32_t)((uint32_t)1 << (11 & 31)));
int32_t t_70 = v4;
int64_t l_71 = v14->len; void *d_71 = (void *)v14->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_70, l_71), 1), 1, 1.0)) {
for (v17 = 0; v17 < t_70; v17++) {
int64_t t_72 = (int64_t)v17;
int32_t t_73 = ((int32_t *)d_71)[(int64_t)v17];
int32_t t_74 = 11 < t_73 ? 11 : t_73;
((int32_t *)d_71)[t_72] = t_74;
int32_t t_75 = ((int32_t *)d_71)[(int64_t)v17];
int32_t t_76; if (__builtin_expect(__builtin_sub_overflow(11, t_75, &t_76), 0)) tn_panic(217, 19193135338, 0, 0);
int32_t t_77; if (__builtin_expect(__builtin_sub_overflow(v16, ((int32_t)((uint32_t)1 << (t_76 & 31))), &t_77), 0)) tn_panic(217, 19193135338, 0, 0);
v16 = t_77;
}
} else {
for (v17 = 0; v17 < t_70; v17++) {
int64_t t_78 = (int64_t)v17;
int64_t t_79 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_71, 0)) tn_panic(1, 19193135337, t_79, l_71);
int32_t t_80 = ((int32_t *)d_71)[t_79];
int32_t t_81 = 11 < t_80 ? 11 : t_80;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_71, 0)) tn_panic(1, 19193135337, t_78, l_71);
((int32_t *)d_71)[t_78] = t_81;
int64_t t_82 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_71, 0)) tn_panic(1, 19193135338, t_82, l_71);
int32_t t_83 = ((int32_t *)d_71)[t_82];
int32_t t_84; if (__builtin_expect(__builtin_sub_overflow(11, t_83, &t_84), 0)) tn_panic(217, 19193135338, 0, 0);
int32_t t_85; if (__builtin_expect(__builtin_sub_overflow(v16, ((int32_t)((uint32_t)1 << (t_84 & 31))), &t_85), 0)) tn_panic(217, 19193135338, 0, 0);
v16 = t_85;
}

}

int64_t l_86 = v14->len; void *d_86 = (void *)v14->p;
for (;;) {
if (!(v16 < 0)) break;
v18 = 0;
for (;;) {
int64_t t_87 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_86, 0)) tn_panic(1, 19193135342, t_87, l_86);
int32_t t_88 = ((int32_t *)d_86)[t_87];
if (!(t_88 == 11)) break;
int32_t t_89; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_89), 0)) tn_panic(217, 19193135342, 0, 0);
v18 = t_89;
}


int64_t t_90 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)l_86, 0)) tn_panic(1, 19193135343, t_90, l_86);
int32_t t_91 = ((int32_t *)d_86)[t_90];
int32_t t_92; if (__builtin_expect(__builtin_sub_overflow(10, t_91, &t_92), 0)) tn_panic(217, 19193135343, 0, 0);
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(v16, ((int32_t)((uint32_t)1 << (t_92 & 31))), &t_93), 0)) tn_panic(217, 19193135343, 0, 0);
v16 = t_93;
int64_t t_94 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)l_86, 0)) tn_panic(1, 19193135344, t_94, l_86);
int32_t t_95 = ((int32_t *)d_86)[t_94];
int32_t t_96; if (__builtin_expect(__builtin_add_overflow(t_95, 1, &t_96), 0)) tn_panic(217, 19193135344, 0, 0);
((int32_t *)d_86)[t_94] = t_96;
}


v19 = (v4 - 1);
int64_t l_97 = v14->len; void *d_97 = (void *)v14->p;
for (;;) {
if (!(v16 > 0)) break;
int64_t t_98 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)l_97, 0)) tn_panic(1, 19193135348, t_98, l_97);
int32_t t_99 = ((int32_t *)d_97)[t_98];
int32_t t_100; if (__builtin_expect(__builtin_sub_overflow(11, t_99, &t_100), 0)) tn_panic(217, 19193135348, 0, 0);
if ((((int32_t)((uint32_t)1 << (t_100 & 31))) <= v16)) {
int64_t t_101 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)l_97, 0)) tn_panic(1, 19193135349, t_101, l_97);
int32_t t_102 = ((int32_t *)d_97)[t_101];
int32_t t_103; if (__builtin_expect(__builtin_sub_overflow(11, t_102, &t_103), 0)) tn_panic(217, 19193135349, 0, 0);
int32_t t_104; if (__builtin_expect(__builtin_sub_overflow(v16, ((int32_t)((uint32_t)1 << (t_103 & 31))), &t_104), 0)) tn_panic(217, 19193135349, 0, 0);
v16 = t_104;
int64_t t_105 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_97, 0)) tn_panic(1, 19193135350, t_105, l_97);
int32_t t_106 = ((int32_t *)d_97)[t_105];
int32_t t_107; if (__builtin_expect(__builtin_sub_overflow(t_106, 1, &t_107), 0)) tn_panic(217, 19193135350, 0, 0);
((int32_t *)d_97)[t_105] = t_107;
} else {
int32_t t_108;
uint8_t t_109 = (v19 == 0);
switch (t_109) {
case INT64_C(1):
{
t_108 = (v4 - 1);
break;
}
default: {
int32_t t_110; if (__builtin_expect(__builtin_sub_overflow(v19, 1, &t_110), 0)) tn_panic(217, 19193135351, 0, 0);
t_108 = t_110;
break;
}
}
v19 = t_108;
}
}


int32_t t_111 = v0->len;
tn_arr * t_112 = tn_del_arr_fill(t_111, &(int32_t){ 0 }, 4, 5163, 19193135353);
v20 = t_112;
int32_t t_113 = v4;
int64_t l_114 = v2->len; void *d_114 = (void *)v2->p;
int64_t l_115 = v20->len; void *d_115 = (void *)v20->p;
int64_t l_116 = v14->len; void *d_116 = (void *)v14->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_113, l_114) && tn_fits(INT64_C(0), 0, t_113, l_116), 1), 1, 1.0)) {
for (v21 = 0; v21 < t_113; v21++) {
int32_t t_117 = ((int32_t *)d_114)[(int64_t)v21];
int64_t t_118 = (int64_t)t_117;
int32_t t_119 = ((int32_t *)d_116)[(int64_t)v21];
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)l_115, 0)) tn_panic(1, 19193135354, t_118, l_115);
((int32_t *)d_115)[t_118] = t_119;
}
} else {
for (v21 = 0; v21 < t_113; v21++) {
int64_t t_120 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)l_114, 0)) tn_panic(1, 19193135354, t_120, l_114);
int32_t t_121 = ((int32_t *)d_114)[t_120];
int64_t t_122 = (int64_t)t_121;
int64_t t_123 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)l_116, 0)) tn_panic(1, 19193135354, t_123, l_116);
int32_t t_124 = ((int32_t *)d_116)[t_123];
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)l_115, 0)) tn_panic(1, 19193135354, t_122, l_115);
((int32_t *)d_115)[t_122] = t_124;
}

}

return v20;
}
static inline uint8_t f__weights_compress(S_compress_Bits * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
tn_arr * v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
tn_arr * v8;
S_compress_Coder * v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->f1;
v2 = t_2;
int32_t t_3 = v1->len;
v3 = t_3;
tn_arr * t_4 = tn_del_arr_fill(12, &(int32_t){ 0 }, 4, 5163, 19193135362);
v4 = t_4;
tn_arr * t_5 = v1;
int32_t t_6 = t_5->len;
int64_t l_7 = v4->len; void *d_7 = (void *)v4->p;
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v5 = ((int32_t *)t_5->p)[it_5];
int64_t t_8 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_7, 0)) tn_panic(1, 19193135363, t_8, l_7);
int32_t t_9 = ((int32_t *)d_7)[t_8];
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 19193135363, 0, 0);
((int32_t *)d_7)[t_8] = t_10;
}


uint8_t t_11 = (v3 > 2);
if (t_11) {
int32_t t_12 = tn_fold_i32(v4, 2, 19193135364);
t_11 = (t_12 < v3);
}
if (t_11) {
tn_arr * t_13 = f__trim_compress(v4);
v6 = t_13;
int32_t t_14 = v6->len;
int32_t t_15 = f__table_log(t_14, v3, 6);
int32_t t_16 = t_15 < 6 ? t_15 : 6;
v7 = t_16;
tn_arr * t_17 = f__shares_compress(v6, v3, v7);
v8 = t_17;
S_compress_Coder * t_18 = f__coder(v8, v7);
v9 = t_18;
f__byte_compress(v0, 0);
f__describe_compress(v0, v8, v7);
tn_arr * t_19 = tn_del_arr_new(0, 2, 4, 5163, 19193135372);
((int32_t *)t_19->p)[0] = (-1);
((int32_t *)t_19->p)[1] = (-1);
v10 = t_19;
int32_t t_20 = v3;
int64_t l_21 = v10->len; void *d_21 = (void *)v10->p;
int64_t l_22 = v1->len; void *d_22 = (void *)v1->p;
{
for (v11 = 0; v11 < t_20; v11++) {
v12 = ((v3 - 1) - v11);
int64_t t_23 = (int64_t)(v12 % 2);
int32_t t_24;
int64_t t_25 = (int64_t)(v12 % 2);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_21, 0)) tn_panic(1, 19193135375, t_25, l_21);
int32_t t_26 = ((int32_t *)d_21)[t_25];
uint8_t t_27 = (t_26 < 0);
switch (t_27) {
case INT64_C(1):
{
tn_arr * t_28 = v9->f4;
int64_t t_29 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_22, 0)) tn_panic(1, 19193135375, t_29, l_22);
int32_t t_30 = ((int32_t *)d_22)[t_29];
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_28->len, 0)) tn_panic(1, 19193135375, t_31, t_28->len);
int32_t t_32 = ((int32_t *)t_28->p)[t_31];
t_24 = t_32;
break;
}
default: {
int64_t t_33 = (int64_t)(v12 % 2);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_21, 0)) tn_panic(1, 19193135375, t_33, l_21);
int32_t t_34 = ((int32_t *)d_21)[t_33];
int64_t t_35 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_22, 0)) tn_panic(1, 19193135375, t_35, l_22);
int32_t t_36 = ((int32_t *)d_22)[t_35];
int32_t t_37 = f__step_compress(v0, v9, t_34, t_36);
t_24 = t_37;
break;
}
}
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_21, 0)) tn_panic(1, 19193135375, t_23, l_21);
((int32_t *)d_21)[t_23] = t_24;
}

}

int64_t t_38 = (int64_t)1;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v10->len, 0)) tn_panic(1, 19193135377, t_38, v10->len);
int32_t t_39 = ((int32_t *)v10->p)[t_38];
f__put_compress(v0, ((int64_t)(((int64_t)t_39) - ((int64_t)((uint64_t)INT64_C(1) << (v7 & 63))))), v7);
int64_t t_40 = (int64_t)0;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v10->len, 0)) tn_panic(1, 19193135378, t_40, v10->len);
int32_t t_41 = ((int32_t *)v10->p)[t_40];
f__put_compress(v0, ((int64_t)(((int64_t)t_41) - ((int64_t)((uint64_t)INT64_C(1) << (v7 & 63))))), v7);
f__put_compress(v0, INT64_C(1), 1);
f__flush_compress(v0);
int32_t t_42 = v0->f1;
int32_t t_43; if (__builtin_expect(__builtin_sub_overflow(t_42, v2, &t_43), 0)) tn_panic(217, 19193135381, 0, 0);
int32_t t_44; if (__builtin_expect(__builtin_sub_overflow(t_43, 1, &t_44), 0)) tn_panic(217, 19193135381, 0, 0);
v13 = t_44;
uint8_t t_45 = (v13 < 128);
if (t_45) {
uint8_t t_46 = (v3 > 128);
if (!t_46) {
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_47), 0)) tn_panic(217, 19193135382, 0, 0);
t_46 = (v13 < (t_47 / 2));
}
t_45 = t_46;
}
if (t_45) {
tn_arr * t_48 = v0->f0;
int64_t t_49 = (int64_t)v2;
if (__builtin_expect((uint8_t)v13 != v13, 0)) tn_panic(17, 19193135383, v13, 1);
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 19193135383, t_49, t_48->len);
((tn_u8 *)t_48->p)[t_49] = v13;
uint8_t t_50 = 1;
tn_release(mark); tn_del_out(dr_1); return t_50;
}
v0->f1 = v2;
}
if ((v3 > 128)) {
uint8_t t_51 = 0;
tn_release(mark); tn_del_out(dr_1); return t_51;
}
f__byte_compress(v0, (127 + v3));
int32_t t_52 = (v3 + 1);
int32_t t_53 = (t_52 / 2);
int64_t l_54 = v1->len; void *d_54 = (void *)v1->p;
int64_t t_55 = INT64_C(0) * 2;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_55, (int64_t)(0) * 2, ((int64_t)(t_53) - 1) * 2 + 1, l_54), 1), 1, 1.0)) {
for (v14 = 0; v14 < t_53; v14++) {
int32_t t_56 = ((int32_t *)d_54)[((int64_t)2 * (int64_t)v14)];
int32_t t_57;
uint8_t t_58 = (((2 * v14) + 1) < v3);
switch (t_58) {
case INT64_C(1):
{
int64_t t_59 = (((int64_t)2 * (int64_t)v14) + (int64_t)1);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_54, 0)) tn_panic(1, 19193135390, t_59, l_54);
int32_t t_60 = ((int32_t *)d_54)[t_59];
t_57 = t_60;
break;
}
default: {
t_57 = 0;
break;
}
}
f__byte_compress(v0, (((int32_t)((uint32_t)t_56 << (4 & 31))) | t_57));
}
} else {
for (v14 = 0; v14 < t_53; v14++) {
int64_t t_61 = ((int64_t)2 * (int64_t)v14);
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_54, 0)) tn_panic(1, 19193135390, t_61, l_54);
int32_t t_62 = ((int32_t *)d_54)[t_61];
int32_t t_63;
uint8_t t_64 = (((2 * v14) + 1) < v3);
switch (t_64) {
case INT64_C(1):
{
int64_t t_65 = (((int64_t)2 * (int64_t)v14) + (int64_t)1);
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_54, 0)) tn_panic(1, 19193135390, t_65, l_54);
int32_t t_66 = ((int32_t *)d_54)[t_65];
t_63 = t_66;
break;
}
default: {
t_63 = 0;
break;
}
}
f__byte_compress(v0, (((int32_t)((uint32_t)t_62 << (4 & 31))) | t_63));
}

}

uint8_t t_67 = 1;
tn_release(mark); tn_del_out(dr_1); return t_67;
}
static void f__head_compress(S_compress_Bits * v0, int32_t v1, int32_t v2) {
if ((v2 < 32)) {
f__byte_compress(v0, (v1 | ((int32_t)((uint32_t)v2 << (3 & 31)))));
} else {
if ((v2 < 4096)) {
f__number_compress(v0, ((int64_t)((((int64_t)v1) | ((int64_t)((uint64_t)INT64_C(1) << (2 & 63)))) | ((int64_t)((uint64_t)((int64_t)v2) << (4 & 63))))), 2);
} else {
f__number_compress(v0, ((int64_t)((((int64_t)v1) | ((int64_t)((uint64_t)INT64_C(3) << (2 & 63)))) | ((int64_t)((uint64_t)((int64_t)v2) << (4 & 63))))), 3);
}
}
}
static void f__stream_compress(S_compress_Bits * v0, tn_arr * v1, int32_t v2, int32_t v3, tn_arr * v4, tn_arr * v5) {
int32_t v6;
int32_t v7;
v6 = v3;
int64_t l_1 = v1->len; void *d_1 = (void *)v1->p;
int64_t l_2 = v4->len; void *d_2 = (void *)v4->p;
int64_t l_3 = v5->len; void *d_3 = (void *)v5->p;
for (;;) {
if (!(v6 > v2)) break;
v6 = (v6 - 1);
int64_t t_4 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_1, 0)) tn_panic(1, 19193135403, t_4, l_1);
int32_t t_5 = ((tn_u8 *)d_1)[t_4];
v7 = t_5;
int64_t t_6 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 19193135404, t_6, l_2);
int32_t t_7 = ((int32_t *)d_2)[t_6];
int64_t t_8 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 19193135404, t_8, l_3);
int32_t t_9 = ((int32_t *)d_3)[t_8];
f__put_compress(v0, ((int64_t)((int64_t)t_7)), t_9);
}


f__put_compress(v0, INT64_C(1), 1);
f__flush_compress(v0);
}
static void f__literals_compress(S_compress_Bits * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
tn_arr * v4;
int32_t v5;
tn_arr * v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
tn_arr * v10;
tn_arr * v11;
int32_t v12;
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
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->f1;
v3 = t_2;
tn_arr * t_3 = tn_del_arr_fill(256, &(int32_t){ 0 }, 4, 5163, 19193135412);
v4 = t_3;
int32_t t_4 = v2;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t l_6 = v4->len; void *d_6 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_4; v5++) {
int32_t t_7 = ((tn_u8 *)d_5)[(int64_t)v5];
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 19193135413, t_8, l_6);
int32_t t_9 = ((int32_t *)d_6)[t_8];
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 19193135413, 0, 0);
((int32_t *)d_6)[t_8] = t_10;
}
} else {
for (v5 = 0; v5 < t_4; v5++) {
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_5, 0)) tn_panic(1, 19193135413, t_11, l_5);
int32_t t_12 = ((tn_u8 *)d_5)[t_11];
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_6, 0)) tn_panic(1, 19193135413, t_13, l_6);
int32_t t_14 = ((int32_t *)d_6)[t_13];
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, 1, &t_15), 0)) tn_panic(217, 19193135413, 0, 0);
((int32_t *)d_6)[t_13] = t_15;
}

}

uint8_t t_16 = (v2 > 0);
if (t_16) {
int32_t t_17 = tn_fold_i32(v4, 2, 19193135414);
t_16 = (t_17 == v2);
}
uint8_t t_18 = t_16;
if (t_18) {
t_18 = (v2 > 3);
}
if (t_18) {
f__head_compress(v0, 1, v2);
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 19193135416, t_19, v1->len);
int32_t t_20 = ((tn_u8 *)v1->p)[t_19];
f__byte_compress(v0, t_20);
{ tn_release(mark); tn_del_out(dr_1); return; }
}
uint8_t t_21 = (v2 >= 32);
if (t_21) {
int32_t t_22 = tn_fold_i32(v4, 2, 19193135419);
t_21 = (t_22 < v2);
}
if (t_21) {
tn_arr * t_23 = f__trim_compress(v4);
v6 = t_23;
tn_arr * t_24 = f__huffman(v6);
v7 = t_24;
int32_t t_25 = tn_fold_i32(v7, 2, 19193135422);
v8 = t_25;
tn_arr *x_26 = v7;
int64_t n_26 = x_26->len;
int32_t *p_26 = x_26->p;
tn_arr *t_26 = tn_arr_new(n_26, 4, 19193135423);
int32_t *o_26 = t_26->p;
struct c_mesh_reduce_1132 c_mesh_reduce_1132 = { p_26, o_26, v8 };
if (tn_par(w_mesh_reduce_1012, &c_mesh_reduce_1132, sizeof c_mesh_reduce_1132, n_26, 9, 0)) {
} else {
for (int64_t i_26 = 0; i_26 < n_26; i_26++) {
v9 = p_26[i_26];
int32_t t_27;
uint8_t t_28 = (v9 == 0);
switch (t_28) {
case INT64_C(1):
{
t_27 = 0;
break;
}
default: {
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_29), 0)) tn_panic(217, 19193135423, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(t_29, v9, &t_30), 0)) tn_panic(217, 19193135423, 0, 0);
t_27 = t_30;
break;
}
}
o_26[i_26] = t_27;
}
}
v10 = t_26;
tn_arr * t_31 = tn_del_arr_fill(256, &(int32_t){ 0 }, 4, 5163, 19193135424);
v11 = t_31;
v12 = 0;
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_32), 0)) tn_panic(217, 19193135426, 0, 0);
int32_t t_33 = t_32;
int64_t l_34 = v10->len; void *d_34 = (void *)v10->p;
int64_t l_35 = v11->len; void *d_35 = (void *)v11->p;
{
for (v13 = 1; v13 < t_33; v13++) {
int32_t t_36 = v10->len;
int32_t t_37 = t_36;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_37, l_34) && tn_fits(INT64_C(0), 0, t_37, l_35), 1), 1, 1.0)) {
for (v14 = 0; v14 < t_37; v14++) {
int32_t t_38 = ((int32_t *)d_34)[(int64_t)v14];
if ((t_38 == v13)) {
int64_t t_39 = (int64_t)v14;
((int32_t *)d_35)[t_39] = (v12 >> ((v13 - 1) & 31));
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v12, ((int32_t)((uint32_t)1 << ((v13 - 1) & 31))), &t_40), 0)) tn_panic(217, 19193135430, 0, 0);
v12 = t_40;
}
}
} else {
for (v14 = 0; v14 < t_37; v14++) {
int64_t t_41 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_34, 0)) tn_panic(1, 19193135428, t_41, l_34);
int32_t t_42 = ((int32_t *)d_34)[t_41];
if ((t_42 == v13)) {
int64_t t_43 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_35, 0)) tn_panic(1, 19193135429, t_43, l_35);
((int32_t *)d_35)[t_43] = (v12 >> ((v13 - 1) & 31));
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v12, ((int32_t)((uint32_t)1 << ((v13 - 1) & 31))), &t_44), 0)) tn_panic(217, 19193135430, 0, 0);
v12 = t_44;
}
}

}

}

}

int32_t t_45;
uint8_t t_46 = (v2 < 256);
switch (t_46) {
case INT64_C(1):
{
t_45 = 0;
break;
}
default: {
int32_t t_47;
uint8_t t_48 = (v2 < 1024);
switch (t_48) {
case INT64_C(1):
{
t_47 = 1;
break;
}
default: {
int32_t t_49;
uint8_t t_50 = (v2 < 16384);
switch (t_50) {
case INT64_C(1):
{
t_49 = 2;
break;
}
default: {
t_49 = 3;
break;
}
}
t_47 = t_49;
break;
}
}
t_45 = t_47;
break;
}
}
v15 = t_45;
int32_t t_51 = 1 > v15 ? 1 : v15;
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(t_51, 2, &t_52), 0)) tn_panic(217, 19193135435, 0, 0);
v16 = t_52;
int32_t t_53 = v0->f1;
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(t_53, v16, &t_54), 0)) tn_panic(217, 19193135436, 0, 0);
v0->f1 = t_54;
int32_t t_55 = v10->len;
tn_arr * t_56 = tn_arr_slice(v10, 0, (int64_t)(t_55 - 1), 4, 5163, 19193135437);
uint8_t t_57 = f__weights_compress(v0, t_56);
if (t_57) {
if ((v15 == 0)) {
f__stream_compress(v0, v1, 0, v2, v11, v7);
} else {
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v2, 3, &t_58), 0)) tn_panic(217, 19193135439, 0, 0);
v17 = (t_58 / 4);
int32_t t_59 = v0->f1;
v18 = t_59;
int32_t t_60 = v0->f1;
int32_t t_61; if (__builtin_expect(__builtin_add_overflow(t_60, 6, &t_61), 0)) tn_panic(217, 19193135441, 0, 0);
v0->f1 = t_61;
int64_t t_62 = INT64_C(0) * 2;
int64_t t_63 = v18;
int64_t t_64 = t_62 + t_63;
{
for (v19 = 0; v19 < 4; v19++) {
int32_t t_65 = v0->f1;
v20 = t_65;
int32_t t_66 = ((v19 + 1) * v17);
int32_t t_67 = v2 < t_66 ? v2 : t_66;
f__stream_compress(v0, v1, (v19 * v17), t_67, v11, v7);
if ((v19 < 3)) {
tn_arr * t_68 = v0->f0;
int32_t t_69; if (__builtin_expect(__builtin_add_overflow(v18, (2 * v19), &t_69), 0)) tn_panic(217, 19193135446, 0, 0);
int64_t t_70 = (int64_t)t_69;
int32_t t_71 = v0->f1;
int32_t t_72; if (__builtin_expect(__builtin_sub_overflow(t_71, v20, &t_72), 0)) tn_panic(217, 19193135446, 0, 0);
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)t_68->len, 0)) tn_panic(1, 19193135446, t_70, t_68->len);
((tn_u8 *)t_68->p)[t_70] = (t_72 & 255);
tn_arr * t_73 = v0->f0;
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(v18, (2 * v19), &t_74), 0)) tn_panic(217, 19193135447, 0, 0);
int32_t t_75; if (__builtin_expect(__builtin_add_overflow(t_74, 1, &t_75), 0)) tn_panic(217, 19193135447, 0, 0);
int64_t t_76 = (int64_t)t_75;
int32_t t_77 = v0->f1;
int32_t t_78; if (__builtin_expect(__builtin_sub_overflow(t_77, v20, &t_78), 0)) tn_panic(217, 19193135447, 0, 0);
int32_t t_79 = (t_78 >> (8 & 31));
if (__builtin_expect((uint8_t)t_79 != t_79, 0)) tn_panic(17, 19193135447, t_79, 1);
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)t_73->len, 0)) tn_panic(1, 19193135447, t_76, t_73->len);
((tn_u8 *)t_73->p)[t_76] = t_79;
}
}

}

}
int32_t t_80 = v0->f1;
int32_t t_81; if (__builtin_expect(__builtin_sub_overflow(t_80, v3, &t_81), 0)) tn_panic(217, 19193135451, 0, 0);
int32_t t_82; if (__builtin_expect(__builtin_sub_overflow(t_81, v16, &t_82), 0)) tn_panic(217, 19193135451, 0, 0);
v21 = t_82;
int32_t t_83; if (__builtin_expect(__builtin_add_overflow(v21, v16, &t_83), 0)) tn_panic(217, 19193135452, 0, 0);
int32_t t_84;
uint8_t t_85 = (v2 < 32);
switch (t_85) {
case INT64_C(1):
{
t_84 = 1;
break;
}
default: {
int32_t t_86;
uint8_t t_87 = (v2 < 4096);
switch (t_87) {
case INT64_C(1):
{
t_86 = 2;
break;
}
default: {
t_86 = 3;
break;
}
}
t_84 = t_86;
break;
}
}
int32_t t_88; if (__builtin_expect(__builtin_add_overflow(v2, t_84, &t_88), 0)) tn_panic(217, 19193135452, 0, 0);
if ((t_83 < t_88)) {
tn_arr * t_89 = tn_del_arr_new(0, 4, 4, 5163, 19193135453);
((int32_t *)t_89->p)[0] = 10;
((int32_t *)t_89->p)[1] = 10;
((int32_t *)t_89->p)[2] = 14;
((int32_t *)t_89->p)[3] = 18;
int64_t t_90 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)t_89->len, 0)) tn_panic(1, 19193135453, t_90, t_89->len);
int32_t t_91 = ((int32_t *)t_89->p)[t_90];
v22 = t_91;
int32_t t_92 = v0->f1;
v23 = t_92;
v0->f1 = v3;
int64_t t_93 = ((int64_t)(INT64_C(2) | ((int64_t)((uint64_t)((int64_t)v15) << (2 & 63))))) | ((int64_t)((uint64_t)((int64_t)((int64_t)v2)) << (4 & 63)));
int32_t t_94; if (__builtin_expect(__builtin_add_overflow(4, v22, &t_94), 0)) tn_panic(217, 19193135456, 0, 0);
f__number_compress(v0, (t_93 | ((int64_t)((uint64_t)((int64_t)((int64_t)v21)) << (t_94 & 63)))), v16);
v0->f1 = v23;
{ tn_release(mark); tn_del_out(dr_1); return; }
}
}
v0->f1 = v3;
}
f__head_compress(v0, 0, v2);
int32_t t_95 = v2;
int64_t l_96 = v1->len; void *d_96 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_95, l_96), 1), 1, 1.0)) {
for (v24 = 0; v24 < t_95; v24++) {
tn_arr * t_97 = v0->f0;
int32_t t_98 = v0->f1;
int32_t t_99; if (__builtin_expect(__builtin_add_overflow(t_98, v24, &t_99), 0)) tn_panic(217, 19193135464, 0, 0);
int64_t t_100 = (int64_t)t_99;
int32_t t_101 = ((tn_u8 *)d_96)[(int64_t)v24];
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)t_97->len, 0)) tn_panic(1, 19193135464, t_100, t_97->len);
((tn_u8 *)t_97->p)[t_100] = t_101;
}
} else {
for (v24 = 0; v24 < t_95; v24++) {
tn_arr * t_102 = v0->f0;
int32_t t_103 = v0->f1;
int32_t t_104; if (__builtin_expect(__builtin_add_overflow(t_103, v24, &t_104), 0)) tn_panic(217, 19193135464, 0, 0);
int64_t t_105 = (int64_t)t_104;
int64_t t_106 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)l_96, 0)) tn_panic(1, 19193135464, t_106, l_96);
int32_t t_107 = ((tn_u8 *)d_96)[t_106];
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)t_102->len, 0)) tn_panic(1, 19193135464, t_105, t_102->len);
((tn_u8 *)t_102->p)[t_105] = t_107;
}

}

int32_t t_108 = v0->f1;
int32_t t_109; if (__builtin_expect(__builtin_add_overflow(t_108, v2, &t_109), 0)) tn_panic(217, 19193135465, 0, 0);
v0->f1 = t_109;
tn_release(mark); tn_del_out(dr_1);
}
static S_compress_Encoder * f_encoder(tn_str * v0, int32_t v1) {
int32_t v2;
int32_t v3;
S_codes_Codes * v4;
S_codes_Codes * v5;
tn_arr * v6;
tn_arr * v7;
int32_t v8;
int64_t v9;
int32_t v10;
int64_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t t_1 = v0->len;
v2 = t_1;
int32_t t_2 = 1 > v2 ? 1 : v2;
int32_t t_3 = f_high_codes(t_2);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 19193135498, 0, 0);
int32_t t_5 = t_4 > 6 ? t_4 : 6;
int32_t t_6 = t_5 < 22 ? t_5 : 22;
v3 = ((int32_t)((uint32_t)1 << (t_6 & 31)));
S_codes_Codes * t_7 = f_lengths_codes();
v4 = t_7;
S_codes_Codes * t_8 = f_matches_codes();
v5 = t_8;
tn_arr * t_9 = tn_del_arr_fill(64, &(int32_t){ 0 }, 4, 5163, 19193135501);
v6 = t_9;
tn_arr * t_10 = tn_del_arr_fill(131, &(int32_t){ 0 }, 4, 5163, 19193135502);
v7 = t_10;
tn_arr * t_11 = v4->f0;
int32_t t_12 = t_11->len;
int32_t t_13 = t_12;
int64_t l_14 = v6->len; void *d_14 = (void *)v6->p;
{
for (v8 = 0; v8 < t_13; v8++) {
tn_arr * t_15 = v4->f0;
int64_t t_16 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 19193135503, t_16, t_15->len);
int64_t t_17 = ((int64_t *)t_15->p)[t_16];
int64_t t_18 = INT64_C(64);
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_17, t_18, l_14), 1), 1, 1.0)) {
for (v9 = t_17; v9 < t_18; v9++) {
int64_t t_19 = (int64_t)v9;
((int32_t *)d_14)[t_19] = v8;
}
} else {
for (v9 = t_17; v9 < t_18; v9++) {
if (__builtin_expect((uint64_t)v9 >= (uint64_t)l_14, 0)) tn_panic(1, 19193135503, v9, l_14);
((int32_t *)d_14)[v9] = v8;
}

}

}

}

tn_arr * t_20 = v5->f0;
int32_t t_21 = t_20->len;
int32_t t_22 = t_21;
int64_t l_23 = v7->len; void *d_23 = (void *)v7->p;
{
for (v10 = 0; v10 < t_22; v10++) {
tn_arr * t_24 = v5->f0;
int64_t t_25 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 19193135504, t_25, t_24->len);
int64_t t_26 = ((int64_t *)t_24->p)[t_25];
int64_t t_27 = INT64_C(131);
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_26, t_27, l_23), 1), 1, 1.0)) {
for (v11 = t_26; v11 < t_27; v11++) {
int64_t t_28 = (int64_t)v11;
((int32_t *)d_23)[t_28] = v10;
}
} else {
for (v11 = t_26; v11 < t_27; v11++) {
if (__builtin_expect((uint64_t)v11 >= (uint64_t)l_23, 0)) tn_panic(1, 19193135504, v11, l_23);
((int32_t *)d_23)[v11] = v10;
}

}

}

}

int32_t t_29 = 1 > v2 ? 1 : v2;
int32_t t_30 = f_high_codes(t_29);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, 1, &t_31), 0)) tn_panic(217, 19193135505, 0, 0);
int32_t t_32 = t_31 > 8 ? t_31 : 8;
int32_t t_33 = t_32 < 17 ? t_32 : 17;
v12 = t_33;
int32_t t_34;
uint8_t t_35 = (v1 > 1);
if (t_35) {
t_35 = (v1 < 9);
}
uint8_t t_36 = t_35;
switch (t_36) {
case INT64_C(1):
{
int32_t t_37;
uint8_t t_38 = (v1 > 4);
switch (t_38) {
case INT64_C(1):
{
t_37 = 17;
break;
}
default: {
t_37 = 16;
break;
}
}
int32_t t_39 = 1 > v2 ? 1 : v2;
int32_t t_40 = f_high_codes(t_39);
int32_t t_41; if (__builtin_expect(__builtin_sub_overflow(t_40, 3, &t_41), 0)) tn_panic(217, 19193135506, 0, 0);
int32_t t_42 = t_41 > 4 ? t_41 : 4;
int32_t t_43 = t_42 < t_37 ? t_42 : t_37;
t_34 = t_43;
break;
}
default: {
t_34 = 0;
break;
}
}
v13 = t_34;
int32_t t_44;
uint8_t t_45 = (v1 < 5);
switch (t_45) {
case INT64_C(1):
{
t_44 = 1;
break;
}
default: {
int32_t t_46;
uint8_t t_47 = (v1 < 7);
switch (t_47) {
case INT64_C(1):
{
t_46 = 2;
break;
}
default: {
int32_t t_48;
uint8_t t_49 = (v1 == 7);
switch (t_49) {
case INT64_C(1):
{
t_48 = 4;
break;
}
default: {
t_48 = 8;
break;
}
}
t_46 = t_48;
break;
}
}
t_44 = t_46;
break;
}
}
v14 = t_44;
int32_t t_50;
uint8_t t_51 = (v13 > 0);
switch (t_51) {
case INT64_C(1):
{
t_50 = ((int32_t)((uint32_t)1 << (v13 & 31)));
break;
}
default: {
t_50 = 0;
break;
}
}
v15 = t_50;
tn_arr * t_52 = tn_del_arr_fill(((int32_t)((uint32_t)1 << (v12 & 31))), &(int32_t){ (-1) }, 4, 5163, 19193135509);
int32_t t_53;
uint8_t t_54 = (v1 > 1);
if (t_54) {
t_54 = (v15 == 0);
}
uint8_t t_55 = t_54;
switch (t_55) {
case INT64_C(1):
{
t_53 = v3;
break;
}
default: {
t_53 = 1;
break;
}
}
tn_arr * t_56 = tn_del_arr_fill(t_53, &(int32_t){ (-1) }, 4, 5163, 19193135509);
int32_t t_57;
uint8_t t_58 = (v1 > 1);
switch (t_58) {
case INT64_C(1):
{
int32_t t_59; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_59), 0)) tn_panic(217, 19193135510, 0, 0);
t_57 = t_59;
break;
}
default: {
t_57 = 0;
break;
}
}
int32_t t_60;
uint8_t t_61 = (v1 == 9);
switch (t_61) {
case INT64_C(1):
{
t_60 = 256;
break;
}
default: {
t_60 = 1;
break;
}
}
S_compress_Bits * t_62 = f__bits_compress(600000);
tn_arr * t_63 = tn_del_arr_fill(131072, &(uint8_t){ 0 }, 1, 5158, 19193135511);
tn_arr * t_64 = tn_del_arr_fill(((131072 / 4) + 1), &(int32_t){ 0 }, 4, 5163, 19193135511);
tn_arr * t_65 = tn_del_arr_fill(((131072 / 4) + 1), &(int32_t){ 0 }, 4, 5163, 19193135512);
tn_arr * t_66 = tn_del_arr_fill(((131072 / 4) + 1), &(int32_t){ 0 }, 4, 5163, 19193135512);
S_codes_Codes * t_67 = f_offsets_codes();
int32_t t_68; if (__builtin_expect(__builtin_mul_overflow(v15, v14, &t_68), 0)) tn_panic(217, 19193135514, 0, 0);
tn_arr * t_69 = tn_del_arr_fill(t_68, &(uint64_t){ UINT64_C(0) }, 8, 5164, 19193135514);
int32_t t_70; if (__builtin_expect(__builtin_mul_overflow(v15, v14, &t_70), 0)) tn_panic(217, 19193135514, 0, 0);
int32_t t_71; if (__builtin_expect(__builtin_mul_overflow(t_70, 8, &t_71), 0)) tn_panic(217, 19193135514, 0, 0);
tn_arr * t_72 = tn_del_arr_fill(t_71, &(int32_t){ (-1) }, 4, 5163, 19193135514);
tn_arr * t_73 = tn_del_arr_fill(v15, &(uint8_t){ 0 }, 1, 5158, 19193135514);
tn_arr * t_74 = tn_del_arr_new(0, 9, 4, 5163, 19193135514);
((int32_t *)t_74->p)[0] = 1;
((int32_t *)t_74->p)[1] = 8;
((int32_t *)t_74->p)[2] = 4;
((int32_t *)t_74->p)[3] = 8;
((int32_t *)t_74->p)[4] = 12;
((int32_t *)t_74->p)[5] = 16;
((int32_t *)t_74->p)[6] = 32;
((int32_t *)t_74->p)[7] = 64;
((int32_t *)t_74->p)[8] = 1;
int32_t t_75; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_75), 0)) tn_panic(217, 19193135514, 0, 0);
int64_t t_76 = (int64_t)t_75;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)t_74->len, 0)) tn_panic(1, 19193135514, t_76, t_74->len);
int32_t t_77 = ((int32_t *)t_74->p)[t_76];
S_compress_Encoder * t_78 = tn_alloc(sizeof(S_compress_Encoder));
t_78->f0 = v0;
t_78->f1 = v12;
t_78->f2 = t_52;
t_78->f3 = t_56;
t_78->f4 = t_57;
t_78->f5 = t_60;
t_78->f6 = (v1 > 2);
t_78->f7 = (v1 > 2);
t_78->f8 = 1;
t_78->f9 = 4;
t_78->f10 = 8;
t_78->f11 = t_62;
t_78->f12 = t_63;
t_78->f13 = 0;
t_78->f14 = t_64;
t_78->f15 = t_65;
t_78->f16 = t_66;
t_78->f17 = 0;
t_78->f18 = v4;
t_78->f19 = v5;
t_78->f20 = t_67;
t_78->f21 = v6;
t_78->f22 = v7;
t_78->f23 = 0;
t_78->f24 = v13;
t_78->f25 = v14;
t_78->f26 = t_69;
t_78->f27 = t_72;
t_78->f28 = t_73;
t_78->f29 = t_77;
t_78->f30 = 0;
return t_78;
}
static inline int32_t f__four_compress(tn_str * v0, int32_t v1) {
int64_t v2;
v2 = ((int64_t)((int64_t)v1));
uint8_t t_1 = (v2 < INT64_C(0));
if (!t_1) {
int32_t t_2 = v0->len;
t_1 = (v2 > (((int64_t)t_2) - INT64_C(4)));
}
if (t_1) {
return 0;
}
int64_t i_3 = v2;
if (__builtin_expect((uint64_t)i_3 >= (uint64_t)(v0->len > 3 ? v0->len - 3 : 0), 0)) { static const int64_t L[] = { 19193135520, 19193135520, 19193135520, 19193135520 }; int64_t k = i_3 < 0 || i_3 >= v0->len ? 0 : v0->len - i_3; tn_panic(1, L[k], i_3 + k, v0->len); }
const uint8_t *p_3 = (const uint8_t *)v0->d + i_3;
int32_t t_4 = (int32_t)((uint64_t)p_3[0] << 0 | (uint64_t)p_3[1] << 8 | (uint64_t)p_3[2] << 16 | (uint64_t)p_3[3] << 24);
return t_4;
}
static inline int32_t f__same_compress(tn_str * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t v5;
int32_t v6;
uint64_t v7;
v4 = 0;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->d;
for (;;) {
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v2, v4, &t_2), 0)) tn_panic(217, 19193135532, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 8, &t_3), 0)) tn_panic(217, 19193135532, 0, 0);
if (!(t_3 <= v3)) break;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, v4, &t_4), 0)) tn_panic(217, 19193135533, 0, 0);
v5 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v2, v4, &t_5), 0)) tn_panic(217, 19193135534, 0, 0);
v6 = t_5;
int64_t t_6 = (int64_t)v5;
int64_t i_7 = t_6;
if (__builtin_expect((uint64_t)i_7 >= (uint64_t)(l_1 > 7 ? l_1 - 7 : 0), 0)) { static const int64_t L[] = { 19193135535, 19193135535, 19193135535, 19193135535, 19193135535, 19193135535, 19193135535, 19193135535 }; int64_t k = i_7 < 0 || i_7 >= l_1 ? 0 : l_1 - i_7; tn_panic(1, L[k], i_7 + k, l_1); }
const uint8_t *p_7 = (const uint8_t *)d_1 + i_7;
uint64_t t_8 = (uint64_t)((uint64_t)p_7[0] << 0 | (uint64_t)p_7[1] << 8 | (uint64_t)p_7[2] << 16 | (uint64_t)p_7[3] << 24 | (uint64_t)p_7[4] << 32 | (uint64_t)p_7[5] << 40 | (uint64_t)p_7[6] << 48 | (uint64_t)p_7[7] << 56);
int64_t t_9 = (int64_t)v6;
int64_t i_10 = t_9;
if (__builtin_expect((uint64_t)i_10 >= (uint64_t)(l_1 > 7 ? l_1 - 7 : 0), 0)) { static const int64_t L[] = { 19193135536, 19193135536, 19193135536, 19193135536, 19193135536, 19193135536, 19193135536, 19193135536 }; int64_t k = i_10 < 0 || i_10 >= l_1 ? 0 : l_1 - i_10; tn_panic(1, L[k], i_10 + k, l_1); }
const uint8_t *p_10 = (const uint8_t *)d_1 + i_10;
uint64_t t_11 = (uint64_t)((uint64_t)p_10[0] << 0 | (uint64_t)p_10[1] << 8 | (uint64_t)p_10[2] << 16 | (uint64_t)p_10[3] << 24 | (uint64_t)p_10[4] << 32 | (uint64_t)p_10[5] << 40 | (uint64_t)p_10[6] << 48 | (uint64_t)p_10[7] << 56);
v7 = (t_8 ^ t_11);
if ((v7 != UINT64_C(0))) {
uint64_t t_12 = ((((((v7 - UINT64_C(1)) & (~v7)) >> (7 & 63)) & UINT64_C(72340172838076673)) * UINT64_C(72340172838076673)) >> (56 & 63));
if (__builtin_expect(t_12 > INT32_MAX, 0)) tn_panic(117, 19193135538, t_12, 4);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v4, ((int32_t)t_12), &t_13), 0)) tn_panic(217, 19193135538, 0, 0);
return t_13;
}
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v4, 8, &t_14), 0)) tn_panic(217, 19193135539, 0, 0);
v4 = t_14;
}


for (;;) {
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v2, v4, &t_15), 0)) tn_panic(217, 19193135541, 0, 0);
uint8_t t_16 = (t_15 < v3);
if (t_16) {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v1, v4, &t_17), 0)) tn_panic(217, 19193135541, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 19193135541, t_18, v0->len);
int32_t t_19 = (uint8_t)v0->d[t_18];
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v2, v4, &t_20), 0)) tn_panic(217, 19193135541, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 19193135541, t_21, v0->len);
int32_t t_22 = (uint8_t)v0->d[t_21];
t_16 = (t_19 == t_22);
}
if (!t_16) break;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_23), 0)) tn_panic(217, 19193135541, 0, 0);
v4 = t_23;
}


return v4;
}
static inline int32_t f__hash_compress(S_compress_Encoder * v0, int32_t v1) {
tn_str * t_1 = v0->f0;
int32_t t_2 = f__four_compress(t_1, v1);
int32_t t_3 = v0->f1;
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(32, t_3, &t_4), 0)) tn_panic(217, 19193135546, 0, 0);
int32_t t_5 = v0->f1;
uint64_t t_6 = (((((uint64_t)((int64_t)t_2)) & UINT64_C(4294967295)) * UINT64_C(2654435761)) >> (t_4 & 63)) & ((uint64_t)(((int64_t)((uint64_t)INT64_C(1) << (t_5 & 63))) - INT64_C(1)));
if (__builtin_expect(t_6 > INT32_MAX, 0)) tn_panic(117, 19193135546, t_6, 4);
return ((int32_t)t_6);
}
static inline int32_t f__insert_compress(S_compress_Encoder * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t t_1 = v0->f4;
if ((t_1 == 0)) {
int32_t t_2 = f__hash_compress(v0, v1);
v2 = t_2;
tn_arr * t_3 = v0->f2;
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 19193135553, t_4, t_3->len);
int32_t t_5 = ((int32_t *)t_3->p)[t_4];
v3 = t_5;
tn_arr * t_6 = v0->f2;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 19193135554, t_7, t_6->len);
((int32_t *)t_6->p)[t_7] = v1;
return v3;
}
for (;;) {
int32_t t_8 = v0->f23;
if (!(t_8 < v1)) break;
int32_t t_9 = v0->f23;
int32_t t_10 = f__hash_compress(v0, t_9);
v4 = t_10;
tn_arr * t_11 = v0->f3;
int32_t t_12 = v0->f23;
int32_t t_13 = v0->f4;
int64_t t_14 = (int64_t)(t_12 & t_13);
tn_arr * t_15 = v0->f2;
int64_t t_16 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 19193135559, t_16, t_15->len);
int32_t t_17 = ((int32_t *)t_15->p)[t_16];
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_11->len, 0)) tn_panic(1, 19193135559, t_14, t_11->len);
((int32_t *)t_11->p)[t_14] = t_17;
tn_arr * t_18 = v0->f2;
int64_t t_19 = (int64_t)v4;
int32_t t_20 = v0->f23;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 19193135560, t_19, t_18->len);
((int32_t *)t_18->p)[t_19] = t_20;
int32_t t_21 = v0->f23;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, 1, &t_22), 0)) tn_panic(217, 19193135561, 0, 0);
v0->f23 = t_22;
}


tn_arr * t_23 = v0->f2;
int32_t t_24 = f__hash_compress(v0, v1);
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_23->len, 0)) tn_panic(1, 19193135563, t_25, t_23->len);
int32_t t_26 = ((int32_t *)t_23->p)[t_25];
return t_26;
}
static inline int32_t f__rep(S_compress_Encoder * v0, int32_t v1) {
int32_t t_1;
int32_t t_2 = v0->f30;
uint8_t t_3 = (v1 == t_2);
switch (t_3) {
case INT64_C(1):
{
int32_t t_4 = v0->f9;
t_1 = t_4;
break;
}
default: {
int32_t t_5 = v0->f8;
t_1 = t_5;
break;
}
}
return t_1;
}
static inline S_compress__Match f__find_compress(S_compress_Encoder * v0, int32_t v1, int32_t v2) {
tn_str * v3;
int64_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int64_t v10;
int64_t v11;
tn_arr * v12;
int32_t v13;
int64_t v14;
int64_t v15;
int64_t v16;
int32_t v17;
int64_t v18;
int32_t v19;
int32_t v20;
int64_t v21;
int32_t t_1 = v0->f24;
if ((t_1 > 0)) {
S_compress__Match t_2 = f__find_row(v0, v1, v2);
return t_2;
}
tn_str * t_3 = v0->f0;
v3 = t_3;
v4 = ((int64_t)INT64_C(0));
v5 = 0;
v6 = 0;
int32_t t_4 = f__four_compress(v3, v1);
v7 = t_4;
int32_t t_5 = f__rep(v0, v1);
v8 = t_5;
uint8_t t_6 = (v8 <= v1);
if (t_6) {
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v1, v8, &t_7), 0)) tn_panic(217, 19193135585, 0, 0);
int32_t t_8 = f__four_compress(v3, t_7);
t_6 = (t_8 == v7);
}
if (t_6) {
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(v1, v8, &t_9), 0)) tn_panic(217, 19193135586, 0, 0);
int32_t t_10 = f__same_compress(v3, t_9, v1, v2);
v9 = t_10;
v4 = ((int64_t)((int64_t)v9));
v5 = v8;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(4, v9, &t_11), 0)) tn_panic(217, 19193135589, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(t_11, 4, &t_12), 0)) tn_panic(217, 19193135589, 0, 0);
v6 = t_12;
}
v10 = ((int64_t)((int64_t)v1));
v11 = ((int64_t)((int64_t)v2));
tn_arr * t_13 = v0->f3;
v12 = t_13;
int32_t t_14 = v0->f4;
v13 = t_14;
int64_t t_15 = (v4 - INT64_C(3));
int64_t t_16 = INT64_C(0);
int64_t t_17 = t_16 > t_15 ? t_16 : t_15;
v14 = t_17;
v15 = (v10 + v14);
int32_t t_18 = f__insert_compress(v0, v1);
v16 = ((int64_t)((int64_t)t_18));
int32_t t_19 = v0->f5;
int32_t t_20 = t_19;
int64_t l_21 = v12->len; void *d_21 = (void *)v12->p;
int64_t l_22 = v3->len; void *d_22 = (void *)v3->d;
{
for (v17 = 0; v17 < t_20; v17++) {
uint8_t t_23 = (v16 < INT64_C(0));
if (!t_23) {
t_23 = ((v10 - v16) > INT64_C(4194304));
}
uint8_t t_24 = t_23;
if (!t_24) {
t_24 = ((v10 + v4) >= v11);
}
if (t_24) {
break;
}
v18 = (v16 + v14);
int64_t i_25 = v18;
if (__builtin_expect((uint64_t)i_25 >= (uint64_t)(l_22 > 3 ? l_22 - 3 : 0), 0)) { static const int64_t L[] = { 19193135601, 19193135601, 19193135601, 19193135601 }; int64_t k = i_25 < 0 || i_25 >= l_22 ? 0 : l_22 - i_25; tn_panic(1, L[k], i_25 + k, l_22); }
const uint8_t *p_25 = (const uint8_t *)d_22 + i_25;
int32_t t_26 = (int32_t)((uint64_t)p_25[0] << 0 | (uint64_t)p_25[1] << 8 | (uint64_t)p_25[2] << 16 | (uint64_t)p_25[3] << 24);
int64_t i_27 = v15;
if (__builtin_expect((uint64_t)i_27 >= (uint64_t)(l_22 > 3 ? l_22 - 3 : 0), 0)) { static const int64_t L[] = { 19193135601, 19193135601, 19193135601, 19193135601 }; int64_t k = i_27 < 0 || i_27 >= l_22 ? 0 : l_22 - i_27; tn_panic(1, L[k], i_27 + k, l_22); }
const uint8_t *p_27 = (const uint8_t *)d_22 + i_27;
int32_t t_28 = (int32_t)((uint64_t)p_27[0] << 0 | (uint64_t)p_27[1] << 8 | (uint64_t)p_27[2] << 16 | (uint64_t)p_27[3] << 24);
if ((t_26 == t_28)) {
int32_t t_29 = f__same_compress(v3, ((int32_t)v16), v1, v2);
v19 = t_29;
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(4, v19, &t_30), 0)) tn_panic(217, 19193135603, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_sub_overflow(v1, ((int32_t)v16), &t_31), 0)) tn_panic(217, 19193135603, 0, 0);
int32_t t_32 = f_high_codes(t_31);
int32_t t_33; if (__builtin_expect(__builtin_sub_overflow(t_30, t_32, &t_33), 0)) tn_panic(217, 19193135603, 0, 0);
int32_t t_34; if (__builtin_expect(__builtin_sub_overflow(t_33, 6, &t_34), 0)) tn_panic(217, 19193135603, 0, 0);
v20 = t_34;
uint8_t t_35 = (v19 >= 4);
if (t_35) {
t_35 = (v20 > v6);
}
if (t_35) {
v4 = ((int64_t)((int64_t)v19));
int32_t t_36; if (__builtin_expect(__builtin_sub_overflow(v1, ((int32_t)v16), &t_36), 0)) tn_panic(217, 19193135606, 0, 0);
v5 = t_36;
v6 = v20;
int64_t t_37 = (v4 - INT64_C(3));
int64_t t_38 = INT64_C(0);
int64_t t_39 = t_38 > t_37 ? t_38 : t_37;
v14 = t_39;
v15 = (v10 + v14);
}
}
if ((v13 == 0)) {
break;
}
int64_t t_40 = (int64_t)(((int32_t)v16) & v13);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_21, 0)) tn_panic(1, 19193135613, t_40, l_21);
int32_t t_41 = ((int32_t *)d_21)[t_40];
v21 = ((int64_t)((int64_t)t_41));
if ((v21 >= v16)) {
break;
}
v16 = v21;
}

}

return ((S_compress__Match){ .f0 = ((int32_t)v4), .f1 = v5, .f2 = v6 });
}
static void f__fill_compress(S_compress_Encoder * v0, int32_t v1) {
tn_str * v2;
tn_arr * v3;
tn_arr * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
int64_t v8;
int32_t v9;
int64_t v10;
uint64_t v11;
uint64_t v12;
int64_t v13;
int32_t v14;
uint64_t v15;
int64_t v16;
uint64_t v17;
tn_str * t_1 = v0->f0;
v2 = t_1;
tn_arr * t_2 = v0->f26;
v3 = t_2;
tn_arr * t_3 = v0->f27;
v4 = t_3;
tn_arr * t_4 = v0->f28;
v5 = t_4;
int32_t t_5 = v0->f24;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(56, t_5, &t_6), 0)) tn_panic(217, 19193135626, 0, 0);
v6 = t_6;
int32_t t_7 = v2->len;
int32_t t_8 = (t_7 - 8);
int32_t t_9 = t_8 < v1 ? t_8 : v1;
v7 = t_9;
int32_t t_10 = v0->f25;
v8 = ((int64_t)((int64_t)t_10));
int32_t t_11 = v0->f23;
int32_t t_12 = v7;
int64_t l_13 = v5->len; void *d_13 = (void *)v5->p;
int64_t l_14 = v3->len; void *d_14 = (void *)v3->p;
int64_t l_15 = v4->len; void *d_15 = (void *)v4->p;
int64_t l_16 = v2->len; void *d_16 = (void *)v2->d;
{
for (v9 = t_11; v9 < t_12; v9++) {
v10 = ((int64_t)((int64_t)v9));
int64_t i_17 = v10;
if (__builtin_expect((uint64_t)i_17 >= (uint64_t)(l_16 > 7 ? l_16 - 7 : 0), 0)) { static const int64_t L[] = { 19193135631, 19193135631, 19193135631, 19193135631, 19193135631, 19193135631, 19193135631, 19193135631 }; int64_t k = i_17 < 0 || i_17 >= l_16 ? 0 : l_16 - i_17; tn_panic(1, L[k], i_17 + k, l_16); }
const uint8_t *p_17 = (const uint8_t *)d_16 + i_17;
uint64_t t_18 = (uint64_t)((uint64_t)p_17[0] << 0 | (uint64_t)p_17[1] << 8 | (uint64_t)p_17[2] << 16 | (uint64_t)p_17[3] << 24 | (uint64_t)p_17[4] << 32 | (uint64_t)p_17[5] << 40 | (uint64_t)p_17[6] << 48 | (uint64_t)p_17[7] << 56);
v11 = t_18;
v12 = ((((uint64_t)((uint64_t)v11 << (32 & 63))) * UINT64_C(11400714785074694791)) >> (v6 & 63));
v13 = ((int64_t)(v12 >> (8 & 63)));
if (__builtin_expect((uint64_t)v13 >= (uint64_t)l_13, 0)) tn_panic(1, 19193135634, v13, l_13);
int32_t t_19 = ((tn_u8 *)d_13)[v13];
v14 = t_19;
if ((v8 > INT64_C(1))) {
int64_t t_20 = (v13 * v8);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_14, 0)) tn_panic(1, 19193135636, t_20, l_14);
uint64_t t_21 = ((uint64_t *)d_14)[t_20];
v15 = t_21;
int64_t t_22 = (v13 * v8);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_14, 0)) tn_panic(1, 19193135637, t_22, l_14);
((uint64_t *)d_14)[t_22] = (((uint64_t)((uint64_t)v15 << (8 & 63))) | (v12 & UINT64_C(255)));
int64_t t_23 = v8;
int64_t t_24 = ((int64_t)INT64_C(1));
int64_t t_25 = v13;
int64_t t_26 = v8;
int64_t t_27 = t_25 * t_26;
int64_t t_28 = INT64_C(0) + t_27;
int64_t t_29 = v13;
int64_t t_30 = v8;
int64_t t_31 = t_29 * t_30;
int64_t t_32 = INT64_C(0) + t_31;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_28, t_24, t_23, l_14) && tn_fits(t_32, t_24, t_23, l_14), 1), 1, 1.0)) {
for (v16 = t_24; v16 < t_23; v16++) {
uint64_t t_33 = ((uint64_t *)d_14)[(((int64_t)v13 * (int64_t)v8) + (int64_t)v16)];
v17 = t_33;
int64_t t_34 = (((int64_t)v13 * (int64_t)v8) + (int64_t)v16);
((uint64_t *)d_14)[t_34] = (((uint64_t)((uint64_t)v17 << (8 & 63))) | (v15 >> (56 & 63)));
v15 = v17;
}
} else {
for (v16 = t_24; v16 < t_23; v16++) {
int64_t t_35 = ((v13 * v8) + v16);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_14, 0)) tn_panic(1, 19193135639, t_35, l_14);
uint64_t t_36 = ((uint64_t *)d_14)[t_35];
v17 = t_36;
int64_t t_37 = ((v13 * v8) + v16);
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_14, 0)) tn_panic(1, 19193135640, t_37, l_14);
((uint64_t *)d_14)[t_37] = (((uint64_t)((uint64_t)v17 << (8 & 63))) | (v15 >> (56 & 63)));
v15 = v17;
}

}

int64_t t_38 = (((v13 * v8) * INT64_C(8)) + ((int64_t)v14));
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_15, 0)) tn_panic(1, 19193135643, t_38, l_15);
((int32_t *)d_15)[t_38] = v9;
int32_t t_39 = v0->f25;
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(8, t_39, &t_40), 0)) tn_panic(217, 19193135644, 0, 0);
int32_t t_41; if (__builtin_expect(__builtin_sub_overflow(t_40, 1, &t_41), 0)) tn_panic(217, 19193135644, 0, 0);
int32_t t_42 = ((v14 + 1) & t_41);
if (__builtin_expect((uint8_t)t_42 != t_42, 0)) tn_panic(17, 19193135644, t_42, 1);
if (__builtin_expect((uint64_t)v13 >= (uint64_t)l_13, 0)) tn_panic(1, 19193135644, v13, l_13);
((tn_u8 *)d_13)[v13] = t_42;
} else {
if (__builtin_expect((uint64_t)v13 >= (uint64_t)l_14, 0)) tn_panic(1, 19193135646, v13, l_14);
uint64_t t_43 = ((uint64_t *)d_14)[v13];
if (__builtin_expect((uint64_t)v13 >= (uint64_t)l_14, 0)) tn_panic(1, 19193135646, v13, l_14);
((uint64_t *)d_14)[v13] = (((uint64_t)((uint64_t)t_43 << (8 & 63))) | (v12 & UINT64_C(255)));
int64_t t_44 = ((v13 * INT64_C(8)) + ((int64_t)v14));
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_15, 0)) tn_panic(1, 19193135647, t_44, l_15);
((int32_t *)d_15)[t_44] = v9;
if (__builtin_expect((uint64_t)v13 >= (uint64_t)l_13, 0)) tn_panic(1, 19193135648, v13, l_13);
((tn_u8 *)d_13)[v13] = ((v14 + 1) & 7);
}
}

}

int32_t t_45 = v0->f23;
int32_t t_46 = v7 > t_45 ? v7 : t_45;
v0->f23 = t_46;
}
static inline S_compress__Match f__find_row(S_compress_Encoder * v0, int32_t v1, int32_t v2) {
tn_str * v3;
int64_t v4;
int64_t v5;
int64_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
uint64_t v12;
uint64_t v13;
int64_t v14;
int64_t v15;
tn_arr * v16;
int64_t v17;
int32_t v18;
int64_t v19;
int64_t v20;
int64_t v21;
uint64_t v22;
uint64_t v23;
int64_t v24;
int64_t v25;
int64_t v26;
int32_t v27;
int32_t v28;
tn_str * t_1 = v0->f0;
v3 = t_1;
v4 = ((int64_t)((int64_t)v1));
v5 = ((int64_t)((int64_t)v2));
v6 = ((int64_t)INT64_C(0));
v7 = 0;
v8 = 0;
int32_t t_2 = f__rep(v0, v1);
v9 = t_2;
if ((v9 <= v1)) {
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(v1, v9, &t_3), 0)) tn_panic(217, 19193135665, 0, 0);
v10 = t_3;
int64_t t_4 = (int64_t)v10;
int64_t i_5 = t_4;
if (__builtin_expect((uint64_t)i_5 >= (uint64_t)(v3->len > 3 ? v3->len - 3 : 0), 0)) { static const int64_t L[] = { 19193135666, 19193135666, 19193135666, 19193135666 }; int64_t k = i_5 < 0 || i_5 >= v3->len ? 0 : v3->len - i_5; tn_panic(1, L[k], i_5 + k, v3->len); }
const uint8_t *p_5 = (const uint8_t *)v3->d + i_5;
int32_t t_6 = (int32_t)((uint64_t)p_5[0] << 0 | (uint64_t)p_5[1] << 8 | (uint64_t)p_5[2] << 16 | (uint64_t)p_5[3] << 24);
int64_t t_7 = (int64_t)v1;
int64_t i_8 = t_7;
if (__builtin_expect((uint64_t)i_8 >= (uint64_t)(v3->len > 3 ? v3->len - 3 : 0), 0)) { static const int64_t L[] = { 19193135666, 19193135666, 19193135666, 19193135666 }; int64_t k = i_8 < 0 || i_8 >= v3->len ? 0 : v3->len - i_8; tn_panic(1, L[k], i_8 + k, v3->len); }
const uint8_t *p_8 = (const uint8_t *)v3->d + i_8;
int32_t t_9 = (int32_t)((uint64_t)p_8[0] << 0 | (uint64_t)p_8[1] << 8 | (uint64_t)p_8[2] << 16 | (uint64_t)p_8[3] << 24);
if ((t_6 == t_9)) {
int32_t t_10 = f__same_compress(v3, v10, v1, v2);
v11 = t_10;
v6 = ((int64_t)((int64_t)v11));
v7 = v9;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(4, v11, &t_11), 0)) tn_panic(217, 19193135670, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(t_11, 4, &t_12), 0)) tn_panic(217, 19193135670, 0, 0);
v8 = t_12;
}
}
f__fill_compress(v0, v1);
int64_t i_13 = v4;
if (__builtin_expect((uint64_t)i_13 >= (uint64_t)(v3->len > 7 ? v3->len - 7 : 0), 0)) { static const int64_t L[] = { 19193135674, 19193135674, 19193135674, 19193135674, 19193135674, 19193135674, 19193135674, 19193135674 }; int64_t k = i_13 < 0 || i_13 >= v3->len ? 0 : v3->len - i_13; tn_panic(1, L[k], i_13 + k, v3->len); }
const uint8_t *p_13 = (const uint8_t *)v3->d + i_13;
uint64_t t_14 = (uint64_t)((uint64_t)p_13[0] << 0 | (uint64_t)p_13[1] << 8 | (uint64_t)p_13[2] << 16 | (uint64_t)p_13[3] << 24 | (uint64_t)p_13[4] << 32 | (uint64_t)p_13[5] << 40 | (uint64_t)p_13[6] << 48 | (uint64_t)p_13[7] << 56);
v12 = t_14;
int32_t t_15 = v0->f24;
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(56, t_15, &t_16), 0)) tn_panic(217, 19193135675, 0, 0);
v13 = ((((uint64_t)((uint64_t)v12 << (32 & 63))) * UINT64_C(11400714785074694791)) >> (t_16 & 63));
v14 = ((int64_t)(v13 >> (8 & 63)));
tn_arr * t_17 = v0->f28;
if (__builtin_expect((uint64_t)v14 >= (uint64_t)t_17->len, 0)) tn_panic(1, 19193135677, v14, t_17->len);
int32_t t_18 = ((tn_u8 *)t_17->p)[v14];
v15 = ((int64_t)((int64_t)t_18));
tn_arr * t_19 = v0->f27;
v16 = t_19;
int32_t t_20 = v0->f25;
v17 = (((int64_t)((int64_t)t_20)) * INT64_C(8));
int32_t t_21 = v0->f29;
v18 = t_21;
int64_t t_22 = (v6 - INT64_C(3));
int64_t t_23 = INT64_C(0);
int64_t t_24 = t_23 > t_22 ? t_23 : t_22;
v19 = t_24;
v20 = (v4 + v19);
int32_t t_25 = v0->f25;
int64_t t_26 = ((int64_t)((int64_t)t_25));
int64_t l_27 = v16->len; void *d_27 = (void *)v16->p;
int64_t l_28 = v3->len; void *d_28 = (void *)v3->d;
int64_t t_29 = ((int64_t)INT64_C(0));
{
for (v21 = t_29; v21 < t_26; v21++) {
tn_arr * t_30 = v0->f26;
int32_t t_31 = v0->f25;
int64_t t_32 = ((v14 * ((int64_t)t_31)) + v21);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_30->len, 0)) tn_panic(1, 19193135685, t_32, t_30->len);
uint64_t t_33 = ((uint64_t *)t_30->p)[t_32];
v22 = (t_33 ^ ((v13 & UINT64_C(255)) * UINT64_C(72340172838076673)));
v23 = (((v22 - UINT64_C(72340172838076673)) & (~v22)) & ((uint64_t)((uint64_t)UINT64_C(72340172838076673) << (7 & 63))));
for (;;) {
uint8_t t_34 = (v23 != UINT64_C(0));
if (t_34) {
t_34 = (v18 > 0);
}
if (!t_34) break;
int64_t t_35 = (v21 * INT64_C(8)) + ((int64_t)((((v23 & (~(v23 - UINT64_C(1)))) >> (7 & 63)) * UINT64_C(283686952306183)) >> (56 & 63)));
v24 = t_35;
v23 = (v23 & (v23 - UINT64_C(1)));
v18 = (v18 - 1);
int64_t t_36 = ((v14 * v17) + (((v15 - INT64_C(1)) - v24) & (v17 - INT64_C(1))));
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_27, 0)) tn_panic(1, 19193135692, t_36, l_27);
int32_t t_37 = ((int32_t *)d_27)[t_36];
v25 = ((int64_t)((int64_t)t_37));
uint8_t t_38 = (v25 < INT64_C(0));
if (!t_38) {
t_38 = ((v4 - v25) > INT64_C(4194304));
}
uint8_t t_39 = t_38;
if (!t_39) {
t_39 = ((v4 + v6) >= v5);
}
if (t_39) {
break;
}
v26 = (v25 + v19);
int64_t i_40 = v26;
if (__builtin_expect((uint64_t)i_40 >= (uint64_t)(l_28 > 3 ? l_28 - 3 : 0), 0)) { static const int64_t L[] = { 19193135695, 19193135695, 19193135695, 19193135695 }; int64_t k = i_40 < 0 || i_40 >= l_28 ? 0 : l_28 - i_40; tn_panic(1, L[k], i_40 + k, l_28); }
const uint8_t *p_40 = (const uint8_t *)d_28 + i_40;
int32_t t_41 = (int32_t)((uint64_t)p_40[0] << 0 | (uint64_t)p_40[1] << 8 | (uint64_t)p_40[2] << 16 | (uint64_t)p_40[3] << 24);
int64_t i_42 = v20;
if (__builtin_expect((uint64_t)i_42 >= (uint64_t)(l_28 > 3 ? l_28 - 3 : 0), 0)) { static const int64_t L[] = { 19193135695, 19193135695, 19193135695, 19193135695 }; int64_t k = i_42 < 0 || i_42 >= l_28 ? 0 : l_28 - i_42; tn_panic(1, L[k], i_42 + k, l_28); }
const uint8_t *p_42 = (const uint8_t *)d_28 + i_42;
int32_t t_43 = (int32_t)((uint64_t)p_42[0] << 0 | (uint64_t)p_42[1] << 8 | (uint64_t)p_42[2] << 16 | (uint64_t)p_42[3] << 24);
if ((t_41 != t_43)) {
continue;
}
int32_t t_44 = f__same_compress(v3, ((int32_t)v25), v1, v2);
v27 = t_44;
int32_t t_45; if (__builtin_expect(__builtin_mul_overflow(4, v27, &t_45), 0)) tn_panic(217, 19193135697, 0, 0);
int32_t t_46; if (__builtin_expect(__builtin_sub_overflow(v1, ((int32_t)v25), &t_46), 0)) tn_panic(217, 19193135697, 0, 0);
int32_t t_47 = f_high_codes(t_46);
int32_t t_48; if (__builtin_expect(__builtin_sub_overflow(t_45, t_47, &t_48), 0)) tn_panic(217, 19193135697, 0, 0);
int32_t t_49; if (__builtin_expect(__builtin_sub_overflow(t_48, 6, &t_49), 0)) tn_panic(217, 19193135697, 0, 0);
v28 = t_49;
uint8_t t_50 = (v27 >= 4);
if (t_50) {
t_50 = (v28 > v8);
}
if (t_50) {
v6 = ((int64_t)((int64_t)v27));
int32_t t_51; if (__builtin_expect(__builtin_sub_overflow(v1, ((int32_t)v25), &t_51), 0)) tn_panic(217, 19193135700, 0, 0);
v7 = t_51;
v8 = v28;
int64_t t_52 = (v6 - INT64_C(3));
int64_t t_53 = INT64_C(0);
int64_t t_54 = t_53 > t_52 ? t_53 : t_52;
v19 = t_54;
v20 = (v4 + v19);
}
}


}

}

return ((S_compress__Match){ .f0 = ((int32_t)v6), .f1 = v7, .f2 = v8 });
}
static inline int32_t f__distance_compress(S_compress_Encoder * v0, int32_t v1, int32_t v2) {
int32_t v3;
uint8_t v4;
int32_t v5;
int32_t t_1;
int32_t t_2 = v0->f8;
uint8_t t_3 = (v1 == t_2);
switch (t_3) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
int32_t t_4;
int32_t t_5 = v0->f9;
uint8_t t_6 = (v1 == t_5);
switch (t_6) {
case INT64_C(1):
{
t_4 = 1;
break;
}
default: {
int32_t t_7;
int32_t t_8 = v0->f10;
uint8_t t_9 = (v1 == t_8);
switch (t_9) {
case INT64_C(1):
{
t_7 = 2;
break;
}
default: {
t_7 = (-1);
break;
}
}
t_4 = t_7;
break;
}
}
t_1 = t_4;
break;
}
}
v3 = t_1;
int32_t t_10 = v0->f8;
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 19193135713, 0, 0);
v4 = (v1 == t_11);
int32_t t_12;
uint8_t t_13 = (v2 > 0);
switch (t_13) {
case INT64_C(1):
{
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_14), 0)) tn_panic(217, 19193135714, 0, 0);
t_12 = t_14;
break;
}
default: {
int32_t t_15;
uint8_t t_16 = (v3 > 0);
switch (t_16) {
case INT64_C(1):
{
t_15 = v3;
break;
}
default: {
int32_t t_17;
uint8_t t_18 = v4;
switch (t_18) {
case INT64_C(1):
{
t_17 = 3;
break;
}
default: {
t_17 = 0;
break;
}
}
t_15 = t_17;
break;
}
}
t_12 = t_15;
break;
}
}
v5 = t_12;
uint8_t t_19 = (v5 == 0);
if (!t_19) {
t_19 = (v3 == 2);
}
uint8_t t_20 = t_19;
if (!t_20) {
t_20 = (v3 < 0);
}
if (t_20) {
int32_t t_21 = v0->f9;
v0->f10 = t_21;
int32_t t_22 = v0->f8;
v0->f9 = t_22;
} else {
if ((v3 == 1)) {
int32_t t_23 = v0->f8;
v0->f9 = t_23;
}
}
v0->f8 = v1;
int32_t t_24;
uint8_t t_25 = (v5 == 0);
switch (t_25) {
case INT64_C(1):
{
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_26), 0)) tn_panic(217, 19193135720, 0, 0);
t_24 = t_26;
break;
}
default: {
t_24 = v5;
break;
}
}
return t_24;
}
static void f__sequence(S_compress_Encoder * v0, int32_t v1, int32_t v2, S_compress__Match v3) {
tn_str * v4;
int32_t v5;
int32_t v6;
tn_str * t_1 = v0->f0;
v4 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_2), 0)) tn_panic(217, 19193135725, 0, 0);
v5 = t_2;
int32_t t_3 = v5;
int64_t l_4 = v4->len; void *d_4 = (void *)v4->d;
{
for (v6 = 0; v6 < t_3; v6++) {
tn_arr * t_5 = v0->f12;
int32_t t_6 = v0->f13;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v6, &t_7), 0)) tn_panic(217, 19193135726, 0, 0);
int64_t t_8 = (int64_t)t_7;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v1, v6, &t_9), 0)) tn_panic(217, 19193135726, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_4, 0)) tn_panic(1, 19193135726, t_10, l_4);
int32_t t_11 = (uint8_t)((char *)d_4)[t_10];
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_5->len, 0)) tn_panic(1, 19193135726, t_8, t_5->len);
((tn_u8 *)t_5->p)[t_8] = t_11;
}

}

int32_t t_12 = v0->f13;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, v5, &t_13), 0)) tn_panic(217, 19193135727, 0, 0);
v0->f13 = t_13;
tn_arr * t_14 = v0->f14;
int32_t t_15 = v0->f17;
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_14->len, 0)) tn_panic(1, 19193135728, t_16, t_14->len);
((int32_t *)t_14->p)[t_16] = v5;
tn_arr * t_17 = v0->f15;
int32_t t_18 = v0->f17;
int64_t t_19 = (int64_t)t_18;
int32_t t_20 = v3.f0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_17->len, 0)) tn_panic(1, 19193135729, t_19, t_17->len);
((int32_t *)t_17->p)[t_19] = t_20;
tn_arr * t_21 = v0->f16;
int32_t t_22 = v0->f17;
int64_t t_23 = (int64_t)t_22;
int32_t t_24 = v3.f1;
int32_t t_25 = f__distance_compress(v0, t_24, v5);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_21->len, 0)) tn_panic(1, 19193135730, t_23, t_21->len);
((int32_t *)t_21->p)[t_23] = t_25;
int32_t t_26 = v0->f17;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, 1, &t_27), 0)) tn_panic(217, 19193135731, 0, 0);
v0->f17 = t_27;
}
static void f__parse_compress(S_compress_Encoder * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
tn_str * v5;
int32_t v6;
int32_t v7;
S_compress__Match v8;
S_compress__Match v9;
S_compress__Match v10;
int32_t v11;
v0->f13 = 0;
v0->f17 = 0;
v3 = v1;
v4 = v1;
v0->f30 = v1;
tn_str * t_1 = v0->f0;
v5 = t_1;
int64_t l_2 = v5->len; void *d_2 = (void *)v5->d;
for (;;) {
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v4, 8, &t_3), 0)) tn_panic(217, 19193135741, 0, 0);
if (!(t_3 <= v2)) break;
uint8_t t_4 = v0->f6;
uint8_t t_5 = (!t_4);
if (t_5) {
int32_t t_6 = v0->f24;
t_5 = (t_6 > 0);
}
uint8_t t_7 = t_5;
if (t_7) {
int32_t t_8 = v0->f8;
t_7 = (t_8 <= v4);
}
uint8_t t_9 = t_7;
if (t_9) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v4, 9, &t_10), 0)) tn_panic(217, 19193135742, 0, 0);
t_9 = (t_10 <= v2);
}
if (t_9) {
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_11), 0)) tn_panic(217, 19193135744, 0, 0);
int32_t t_12 = v0->f8;
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(t_11, t_12, &t_13), 0)) tn_panic(217, 19193135744, 0, 0);
v6 = t_13;
int64_t t_14 = (int64_t)v6;
int64_t i_15 = t_14;
if (__builtin_expect((uint64_t)i_15 >= (uint64_t)(l_2 > 3 ? l_2 - 3 : 0), 0)) { static const int64_t L[] = { 19193135745, 19193135745, 19193135745, 19193135745 }; int64_t k = i_15 < 0 || i_15 >= l_2 ? 0 : l_2 - i_15; tn_panic(1, L[k], i_15 + k, l_2); }
const uint8_t *p_15 = (const uint8_t *)d_2 + i_15;
int32_t t_16 = (int32_t)((uint64_t)p_15[0] << 0 | (uint64_t)p_15[1] << 8 | (uint64_t)p_15[2] << 16 | (uint64_t)p_15[3] << 24);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_17), 0)) tn_panic(217, 19193135745, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_2, 0)) tn_panic(1, 19193135745, t_18, l_2);
int32_t t_19 = (uint8_t)((char *)d_2)[t_18];
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_20), 0)) tn_panic(217, 19193135745, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_2, 0)) tn_panic(1, 19193135745, t_21, l_2);
int32_t t_22 = (uint8_t)((char *)d_2)[t_21];
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v4, 3, &t_23), 0)) tn_panic(217, 19193135745, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_2, 0)) tn_panic(1, 19193135745, t_24, l_2);
int32_t t_25 = (uint8_t)((char *)d_2)[t_24];
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_26), 0)) tn_panic(217, 19193135745, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_2, 0)) tn_panic(1, 19193135745, t_27, l_2);
int32_t t_28 = (uint8_t)((char *)d_2)[t_27];
int32_t t_29 = ((t_19 | ((int32_t)((uint32_t)t_22 << (8 & 31)))) | ((int32_t)((uint32_t)t_25 << (16 & 31)))) | ((int32_t)((uint32_t)t_28 << (24 & 31)));
if ((t_16 == t_29)) {
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_30), 0)) tn_panic(217, 19193135746, 0, 0);
v4 = t_30;
int32_t t_31 = f__same_compress(v5, v6, v4, v2);
v7 = t_31;
int32_t t_32 = v0->f8;
f__sequence(v0, v3, v4, ((S_compress__Match){ .f0 = v7, .f1 = t_32, .f2 = 0 }));
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v4, v7, &t_33), 0)) tn_panic(217, 19193135749, 0, 0);
v4 = t_33;
v3 = v4;
v0->f30 = v4;
continue;
}
}
S_compress__Match t_34 = f__find_compress(v0, v4, v2);
v8 = t_34;
int32_t t_35 = v8.f0;
uint8_t t_36 = (t_35 < 4);
if (!t_36) {
int32_t t_37 = v8.f2;
t_36 = (t_37 <= 0);
}
if (t_36) {
int32_t t_38; if (__builtin_expect(__builtin_sub_overflow(v4, v3, &t_38), 0)) tn_panic(217, 19193135757, 0, 0);
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v4, (1 + (t_38 >> (8 & 31))), &t_39), 0)) tn_panic(217, 19193135757, 0, 0);
v4 = t_39;
continue;
}
uint8_t t_40 = v0->f6;
if (t_40) {
for (;;) {
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v4, 9, &t_41), 0)) tn_panic(217, 19193135761, 0, 0);
if (!(t_41 <= v2)) break;
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_42), 0)) tn_panic(217, 19193135762, 0, 0);
S_compress__Match t_43 = f__find_compress(v0, t_42, v2);
v9 = t_43;
int32_t t_44 = v9.f2;
int32_t t_45 = v8.f2;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(t_45, 1, &t_46), 0)) tn_panic(217, 19193135763, 0, 0);
if ((t_44 > t_46)) {
v8 = v9;
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_47), 0)) tn_panic(217, 19193135765, 0, 0);
v4 = t_47;
continue;
}
uint8_t t_48 = v0->f7;
uint8_t t_49 = (!t_48);
if (!t_49) {
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v4, 10, &t_50), 0)) tn_panic(217, 19193135768, 0, 0);
t_49 = (t_50 > v2);
}
if (t_49) {
break;
}
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_51), 0)) tn_panic(217, 19193135769, 0, 0);
S_compress__Match t_52 = f__find_compress(v0, t_51, v2);
v10 = t_52;
int32_t t_53 = v10.f2;
int32_t t_54 = v8.f2;
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(t_54, 4, &t_55), 0)) tn_panic(217, 19193135770, 0, 0);
if ((t_53 <= t_55)) {
break;
}
v8 = v10;
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_56), 0)) tn_panic(217, 19193135772, 0, 0);
v4 = t_56;
}


}
for (;;) {
uint8_t t_57 = (v4 > v3);
if (t_57) {
int32_t t_58 = v8.f1;
t_57 = (v4 > t_58);
}
uint8_t t_59 = t_57;
if (t_59) {
tn_str * t_60 = v0->f0;
int32_t t_61; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_61), 0)) tn_panic(217, 19193135775, 0, 0);
int64_t t_62 = (int64_t)t_61;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_60->len, 0)) tn_panic(1, 19193135775, t_62, t_60->len);
int32_t t_63 = (uint8_t)t_60->d[t_62];
tn_str * t_64 = v0->f0;
int32_t t_65; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_65), 0)) tn_panic(217, 19193135775, 0, 0);
int32_t t_66 = v8.f1;
int32_t t_67; if (__builtin_expect(__builtin_sub_overflow(t_65, t_66, &t_67), 0)) tn_panic(217, 19193135775, 0, 0);
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_64->len, 0)) tn_panic(1, 19193135775, t_68, t_64->len);
int32_t t_69 = (uint8_t)t_64->d[t_68];
t_59 = (t_63 == t_69);
}
if (!t_59) break;
v4 = (v4 - 1);
int32_t t_70 = v8.f0;
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(t_70, 1, &t_71), 0)) tn_panic(217, 19193135777, 0, 0);
int32_t t_72 = v8.f1;
v8 = ((S_compress__Match){ .f0 = t_71, .f1 = t_72, .f2 = 0 });
}


f__sequence(v0, v3, v4, v8);
int32_t t_73 = v8.f0;
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(v4, t_73, &t_74), 0)) tn_panic(217, 19193135780, 0, 0);
v4 = t_74;
v3 = v4;
v0->f30 = v4;
int32_t t_75 = v0->f4;
if ((t_75 == 0)) {
tn_arr * t_76 = v0->f2;
int32_t t_77; if (__builtin_expect(__builtin_sub_overflow(v4, 2, &t_77), 0)) tn_panic(217, 19193135783, 0, 0);
int32_t t_78 = f__hash_compress(v0, t_77);
int64_t t_79 = (int64_t)t_78;
int32_t t_80; if (__builtin_expect(__builtin_sub_overflow(v4, 2, &t_80), 0)) tn_panic(217, 19193135783, 0, 0);
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)t_76->len, 0)) tn_panic(1, 19193135783, t_79, t_76->len);
((int32_t *)t_76->p)[t_79] = t_80;
}
}


int32_t t_81 = v2;
{
for (v11 = v3; v11 < t_81; v11++) {
tn_arr * t_82 = v0->f12;
int32_t t_83 = v0->f13;
int32_t t_84; if (__builtin_expect(__builtin_add_overflow(t_83, v11, &t_84), 0)) tn_panic(217, 19193135785, 0, 0);
int32_t t_85; if (__builtin_expect(__builtin_sub_overflow(t_84, v3, &t_85), 0)) tn_panic(217, 19193135785, 0, 0);
int64_t t_86 = (int64_t)t_85;
tn_str * t_87 = v0->f0;
int64_t t_88 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)t_87->len, 0)) tn_panic(1, 19193135785, t_88, t_87->len);
int32_t t_89 = (uint8_t)t_87->d[t_88];
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_82->len, 0)) tn_panic(1, 19193135785, t_86, t_82->len);
((tn_u8 *)t_82->p)[t_86] = t_89;
}

}

int32_t t_90 = v0->f13;
int32_t t_91; if (__builtin_expect(__builtin_sub_overflow(v2, v3, &t_91), 0)) tn_panic(217, 19193135786, 0, 0);
int32_t t_92; if (__builtin_expect(__builtin_add_overflow(t_90, t_91, &t_92), 0)) tn_panic(217, 19193135786, 0, 0);
v0->f13 = t_92;
}
static S_compress__Choice * f__choose_compress(tn_arr * v0, int32_t v1, S_codes_Codes * v2) {
tn_arr * v3;
int32_t v4;
tn_arr * v5;
int64_t v6;
int64_t v7;
tn_arr * t_1 = f__trim_compress(v0);
v3 = t_1;
int32_t t_2 = tn_fold_i32(v3, 2, 19193135798);
if ((t_2 == v1)) {
int32_t t_3 = v3->len;
S_compress_Coder * t_4 = f__single_compress(t_3);
tn_arr * t_5 = tn_del_arr_new(0, 0, 4, 5163, 19193135798);
int32_t t_6 = v3->len;
S_compress__Choice * t_7 = tn_alloc(sizeof(S_compress__Choice));
t_7->f0 = 1;
t_7->f1 = t_4;
t_7->f2 = t_5;
t_7->f3 = (t_6 - 1);
return t_7;
}
int32_t t_8 = v3->len;
int32_t t_9 = v2->f2;
int32_t t_10 = f__table_log(t_8, v1, t_9);
v4 = t_10;
tn_arr * t_11 = f__shares_compress(v3, v1, v4);
v5 = t_11;
tn_arr * t_12 = v2->f3;
int32_t t_13 = v2->f4;
int64_t t_14 = f__cost_compress(v3, t_12, t_13);
v6 = t_14;
int64_t t_15 = f__cost_compress(v3, v5, v4);
int32_t t_16 = v3->len;
v7 = ((t_15 + INT64_C(8)) + (INT64_C(5) * ((int64_t)t_16)));
uint8_t t_17 = (v6 >= INT64_C(0));
if (t_17) {
t_17 = (v6 <= v7);
}
if (t_17) {
tn_arr * t_18 = v2->f3;
int32_t t_19 = v2->f4;
S_compress_Coder * t_20 = f__coder(t_18, t_19);
tn_arr * t_21 = tn_del_arr_new(0, 0, 4, 5163, 19193135803);
S_compress__Choice * t_22 = tn_alloc(sizeof(S_compress__Choice));
t_22->f0 = 0;
t_22->f1 = t_20;
t_22->f2 = t_21;
t_22->f3 = 0;
return t_22;
}
S_compress_Coder * t_23 = f__coder(v5, v4);
S_compress__Choice * t_24 = tn_alloc(sizeof(S_compress__Choice));
t_24->f0 = 2;
t_24->f1 = t_23;
t_24->f2 = v5;
t_24->f3 = 0;
return t_24;
}
static void f__sequences(S_compress_Encoder * v0) {
S_compress_Bits * v1;
int32_t v2;
int32_t v3;
tn_arr * v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
tn_arr * v8;
tn_arr * v9;
int32_t v10;
tn_arr * v11;
S_compress__Choice * v12;
S_compress_Coder * v13;
S_compress_Coder * v14;
S_compress_Coder * v15;
tn_arr * v16;
tn_arr * v17;
tn_arr * v18;
tn_arr * v19;
tn_arr * v20;
tn_arr * v21;
tn_arr * v22;
tn_arr * v23;
tn_arr * v24;
tn_arr * v25;
tn_arr * v26;
tn_arr * v27;
tn_arr * v28;
tn_arr * v29;
int32_t v30;
uint64_t v31;
int32_t v32;
int32_t v33;
int32_t v34;
int32_t v35;
int32_t v36;
int32_t v37;
int32_t v38;
int32_t v39;
int32_t v40;
int32_t v41;
int32_t v42;
int32_t v43;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_compress_Bits * t_2 = v0->f11;
v1 = t_2;
int32_t t_3 = v0->f17;
v2 = t_3;
if ((v2 < 128)) {
f__byte_compress(v1, v2);
} else {
if ((v2 < 32512)) {
f__byte_compress(v1, (128 + (v2 >> (8 & 31))));
f__byte_compress(v1, (v2 & 255));
} else {
f__byte_compress(v1, 255);
f__number_compress(v1, ((int64_t)(((int64_t)v2) - INT64_C(32512))), 2);
}
}
if ((v2 == 0)) {
{ tn_release(mark); tn_del_out(dr_1); return; }
}
tn_arr * t_4 = v0->f14;
tn_arr * t_5 = tn_arr_slice(t_4, 0, (int64_t)v2, 4, 5163, 19193135818);
tn_arr *x_6 = t_5;
int64_t n_6 = x_6->len;
int32_t *p_6 = x_6->p;
tn_arr *t_6 = tn_arr_new(n_6, 4, 19193135818);
int32_t *o_6 = t_6->p;
struct c_mesh_reduce_1133 c_mesh_reduce_1133 = { p_6, o_6, v0 };
if (tn_par(w_mesh_reduce_1013, &c_mesh_reduce_1133, sizeof c_mesh_reduce_1133, n_6, 27, 0)) {
} else {
for (int64_t i_6 = 0; i_6 < n_6; i_6++) {
v3 = p_6[i_6];
int32_t t_7;
uint8_t t_8 = (v3 < 64);
switch (t_8) {
case INT64_C(1):
{
tn_arr * t_9 = v0->f21;
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 19193135818, t_10, t_9->len);
int32_t t_11 = ((int32_t *)t_9->p)[t_10];
t_7 = t_11;
break;
}
default: {
int32_t t_12 = f_high_codes(v3);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 19, &t_13), 0)) tn_panic(217, 19193135818, 0, 0);
t_7 = t_13;
break;
}
}
o_6[i_6] = t_7;
}
}
v4 = t_6;
tn_arr * t_14 = v0->f15;
tn_arr * t_15 = tn_arr_slice(t_14, 0, (int64_t)v2, 4, 5163, 19193135819);
tn_arr *x_16 = t_15;
int64_t n_16 = x_16->len;
int32_t *p_16 = x_16->p;
tn_arr *t_16 = tn_arr_new(n_16, 4, 19193135819);
int32_t *o_16 = t_16->p;
struct c_mesh_reduce_1134 c_mesh_reduce_1134 = { p_16, o_16, v0 };
if (tn_par(w_mesh_reduce_1014, &c_mesh_reduce_1134, sizeof c_mesh_reduce_1134, n_16, 28, 0)) {
} else {
for (int64_t i_16 = 0; i_16 < n_16; i_16++) {
v5 = p_16[i_16];
int32_t t_17;
uint8_t t_18 = (v5 < 131);
switch (t_18) {
case INT64_C(1):
{
tn_arr * t_19 = v0->f22;
int64_t t_20 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 19193135819, t_20, t_19->len);
int32_t t_21 = ((int32_t *)t_19->p)[t_20];
t_17 = t_21;
break;
}
default: {
int32_t t_22; if (__builtin_expect(__builtin_sub_overflow(v5, 3, &t_22), 0)) tn_panic(217, 19193135819, 0, 0);
int32_t t_23 = f_high_codes(t_22);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 36, &t_24), 0)) tn_panic(217, 19193135819, 0, 0);
t_17 = t_24;
break;
}
}
o_16[i_16] = t_17;
}
}
v6 = t_16;
tn_arr * t_25 = v0->f16;
tn_arr * t_26 = tn_arr_slice(t_25, 0, (int64_t)v2, 4, 5163, 19193135820);
tn_arr *x_27 = t_26;
int64_t n_27 = x_27->len;
int32_t *p_27 = x_27->p;
tn_arr *t_27 = tn_arr_new(n_27, 4, 19193135820);
int32_t *o_27 = t_27->p;
struct c_mesh_reduce_1135 c_mesh_reduce_1135 = { p_27, o_27 };
if (tn_par(w_mesh_reduce_1015, &c_mesh_reduce_1135, sizeof c_mesh_reduce_1135, n_27, 19, 0)) {
} else {
for (int64_t i_27 = 0; i_27 < n_27; i_27++) {
v7 = p_27[i_27];
int32_t t_28 = f_high_codes(v7);
o_27[i_27] = t_28;
}
}
v8 = t_27;
tn_arr * t_29 = tn_del_arr_fill(36, &(int32_t){ 0 }, 4, 5163, 19193135821);
tn_arr * t_30 = tn_del_arr_fill(32, &(int32_t){ 0 }, 4, 5163, 19193135821);
tn_arr * t_31 = tn_del_arr_fill(53, &(int32_t){ 0 }, 4, 5163, 19193135821);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_32 = tn_arr_new(3, 8, 19193135821);
#else
tn_arr * t_32 = tn_arr_new(3, 4, 19193135821);
#endif
((tn_arr * *)t_32->p)[0] = t_29;
((tn_arr * *)t_32->p)[1] = t_30;
((tn_arr * *)t_32->p)[2] = t_31;
v9 = t_32;
int32_t t_33 = v2;
int64_t l_34 = v9->len; void *d_34 = (void *)v9->p;
int64_t l_35 = v4->len; void *d_35 = (void *)v4->p;
int64_t l_36 = v8->len; void *d_36 = (void *)v8->p;
int64_t l_37 = v6->len; void *d_37 = (void *)v6->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_33, l_35) && tn_fits(INT64_C(0), 0, t_33, l_36) && tn_fits(INT64_C(0), 0, t_33, l_37), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_33; v10++) {
int64_t t_38 = (int64_t)0;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_34, 0)) tn_panic(1, 19193135823, t_38, l_34);
tn_arr * t_39 = ((tn_arr * *)d_34)[t_38];
int32_t t_40 = ((int32_t *)d_35)[(int64_t)v10];
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_39->len, 0)) tn_panic(1, 19193135823, t_41, t_39->len);
int32_t t_42 = ((int32_t *)t_39->p)[t_41];
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(t_42, 1, &t_43), 0)) tn_panic(217, 19193135823, 0, 0);
((int32_t *)t_39->p)[t_41] = t_43;
int64_t t_44 = (int64_t)1;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_34, 0)) tn_panic(1, 19193135824, t_44, l_34);
tn_arr * t_45 = ((tn_arr * *)d_34)[t_44];
int32_t t_46 = ((int32_t *)d_36)[(int64_t)v10];
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_45->len, 0)) tn_panic(1, 19193135824, t_47, t_45->len);
int32_t t_48 = ((int32_t *)t_45->p)[t_47];
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(t_48, 1, &t_49), 0)) tn_panic(217, 19193135824, 0, 0);
((int32_t *)t_45->p)[t_47] = t_49;
int64_t t_50 = (int64_t)2;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_34, 0)) tn_panic(1, 19193135825, t_50, l_34);
tn_arr * t_51 = ((tn_arr * *)d_34)[t_50];
int32_t t_52 = ((int32_t *)d_37)[(int64_t)v10];
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_51->len, 0)) tn_panic(1, 19193135825, t_53, t_51->len);
int32_t t_54 = ((int32_t *)t_51->p)[t_53];
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(t_54, 1, &t_55), 0)) tn_panic(217, 19193135825, 0, 0);
((int32_t *)t_51->p)[t_53] = t_55;
}
} else {
for (v10 = 0; v10 < t_33; v10++) {
int64_t t_56 = (int64_t)0;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_34, 0)) tn_panic(1, 19193135823, t_56, l_34);
tn_arr * t_57 = ((tn_arr * *)d_34)[t_56];
int64_t t_58 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_35, 0)) tn_panic(1, 19193135823, t_58, l_35);
int32_t t_59 = ((int32_t *)d_35)[t_58];
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_57->len, 0)) tn_panic(1, 19193135823, t_60, t_57->len);
int32_t t_61 = ((int32_t *)t_57->p)[t_60];
int32_t t_62; if (__builtin_expect(__builtin_add_overflow(t_61, 1, &t_62), 0)) tn_panic(217, 19193135823, 0, 0);
((int32_t *)t_57->p)[t_60] = t_62;
int64_t t_63 = (int64_t)1;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_34, 0)) tn_panic(1, 19193135824, t_63, l_34);
tn_arr * t_64 = ((tn_arr * *)d_34)[t_63];
int64_t t_65 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_36, 0)) tn_panic(1, 19193135824, t_65, l_36);
int32_t t_66 = ((int32_t *)d_36)[t_65];
int64_t t_67 = (int64_t)t_66;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)t_64->len, 0)) tn_panic(1, 19193135824, t_67, t_64->len);
int32_t t_68 = ((int32_t *)t_64->p)[t_67];
int32_t t_69; if (__builtin_expect(__builtin_add_overflow(t_68, 1, &t_69), 0)) tn_panic(217, 19193135824, 0, 0);
((int32_t *)t_64->p)[t_67] = t_69;
int64_t t_70 = (int64_t)2;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)l_34, 0)) tn_panic(1, 19193135825, t_70, l_34);
tn_arr * t_71 = ((tn_arr * *)d_34)[t_70];
int64_t t_72 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_37, 0)) tn_panic(1, 19193135825, t_72, l_37);
int32_t t_73 = ((int32_t *)d_37)[t_72];
int64_t t_74 = (int64_t)t_73;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)t_71->len, 0)) tn_panic(1, 19193135825, t_74, t_71->len);
int32_t t_75 = ((int32_t *)t_71->p)[t_74];
int32_t t_76; if (__builtin_expect(__builtin_add_overflow(t_75, 1, &t_76), 0)) tn_panic(217, 19193135825, 0, 0);
((int32_t *)t_71->p)[t_74] = t_76;
}

}

int64_t t_77 = (int64_t)0;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)v9->len, 0)) tn_panic(1, 19193135827, t_77, v9->len);
tn_arr * t_78 = ((tn_arr * *)v9->p)[t_77];
S_codes_Codes * t_79 = v0->f18;
S_compress__Choice * t_80 = f__choose_compress(t_78, v2, t_79);
int64_t t_81 = (int64_t)1;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v9->len, 0)) tn_panic(1, 19193135827, t_81, v9->len);
tn_arr * t_82 = ((tn_arr * *)v9->p)[t_81];
S_codes_Codes * t_83 = v0->f20;
S_compress__Choice * t_84 = f__choose_compress(t_82, v2, t_83);
int64_t t_85 = (int64_t)2;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v9->len, 0)) tn_panic(1, 19193135827, t_85, v9->len);
tn_arr * t_86 = ((tn_arr * *)v9->p)[t_85];
S_codes_Codes * t_87 = v0->f19;
S_compress__Choice * t_88 = f__choose_compress(t_86, v2, t_87);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_89 = tn_arr_new(3, 8, 19193135827);
#else
tn_arr * t_89 = tn_arr_new(3, 4, 19193135827);
#endif
((S_compress__Choice * *)t_89->p)[0] = t_80;
((S_compress__Choice * *)t_89->p)[1] = t_84;
((S_compress__Choice * *)t_89->p)[2] = t_88;
v11 = t_89;
int64_t t_90 = (int64_t)0;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)v11->len, 0)) tn_panic(1, 19193135828, t_90, v11->len);
S_compress__Choice * t_91 = ((S_compress__Choice * *)v11->p)[t_90];
int32_t t_92 = t_91->f0;
int64_t t_93 = (int64_t)1;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v11->len, 0)) tn_panic(1, 19193135828, t_93, v11->len);
S_compress__Choice * t_94 = ((S_compress__Choice * *)v11->p)[t_93];
int32_t t_95 = t_94->f0;
int64_t t_96 = (int64_t)2;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v11->len, 0)) tn_panic(1, 19193135828, t_96, v11->len);
S_compress__Choice * t_97 = ((S_compress__Choice * *)v11->p)[t_96];
int32_t t_98 = t_97->f0;
int32_t t_99 = (((int32_t)((uint32_t)t_92 << (6 & 31))) | ((int32_t)((uint32_t)t_95 << (4 & 31)))) | ((int32_t)((uint32_t)t_98 << (2 & 31)));
f__byte_compress(v1, t_99);
tn_arr * t_100 = v11;
int32_t t_101 = t_100->len;
for (int64_t it_100 = 0; it_100 < t_101; it_100++) {
v12 = ((S_compress__Choice * *)t_100->p)[it_100];
int32_t t_102 = v12->f0;
if ((t_102 == 1)) {
int32_t t_103 = v12->f3;
f__byte_compress(v1, t_103);
}
int32_t t_104 = v12->f0;
if ((t_104 == 2)) {
tn_arr * t_105 = v12->f2;
S_compress_Coder * t_106 = v12->f1;
int32_t t_107 = t_106->f0;
f__describe_compress(v1, t_105, t_107);
}
}


int64_t t_108 = (int64_t)0;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)v11->len, 0)) tn_panic(1, 19193135833, t_108, v11->len);
S_compress__Choice * t_109 = ((S_compress__Choice * *)v11->p)[t_108];
S_compress_Coder * t_110 = t_109->f1;
v13 = t_110;
int64_t t_111 = (int64_t)1;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)v11->len, 0)) tn_panic(1, 19193135834, t_111, v11->len);
S_compress__Choice * t_112 = ((S_compress__Choice * *)v11->p)[t_111];
S_compress_Coder * t_113 = t_112->f1;
v14 = t_113;
int64_t t_114 = (int64_t)2;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)v11->len, 0)) tn_panic(1, 19193135835, t_114, v11->len);
S_compress__Choice * t_115 = ((S_compress__Choice * *)v11->p)[t_114];
S_compress_Coder * t_116 = t_115->f1;
v15 = t_116;
tn_arr * t_117 = v13->f1;
v16 = t_117;
tn_arr * t_118 = v13->f2;
v17 = t_118;
tn_arr * t_119 = v13->f3;
v18 = t_119;
tn_arr * t_120 = v14->f1;
v19 = t_120;
tn_arr * t_121 = v14->f2;
v20 = t_121;
tn_arr * t_122 = v14->f3;
v21 = t_122;
tn_arr * t_123 = v15->f1;
v22 = t_123;
tn_arr * t_124 = v15->f2;
v23 = t_124;
tn_arr * t_125 = v15->f3;
v24 = t_125;
S_codes_Codes * t_126 = v0->f18;
tn_arr * t_127 = t_126->f0;
v25 = t_127;
S_codes_Codes * t_128 = v0->f18;
tn_arr * t_129 = t_128->f1;
v26 = t_129;
S_codes_Codes * t_130 = v0->f19;
tn_arr * t_131 = t_130->f0;
v27 = t_131;
S_codes_Codes * t_132 = v0->f19;
tn_arr * t_133 = t_132->f1;
v28 = t_133;
tn_arr * t_134 = v1->f4;
v29 = t_134;
int32_t t_135 = v1->f5;
v30 = t_135;
uint64_t t_136 = v1->f2;
v31 = t_136;
int32_t t_137 = v1->f3;
v32 = t_137;
int32_t t_138 = v13->f0;
v33 = ((int32_t)((uint32_t)1 << (t_138 & 31)));
int32_t t_139 = v14->f0;
v34 = ((int32_t)((uint32_t)1 << (t_139 & 31)));
int32_t t_140 = v15->f0;
v35 = ((int32_t)((uint32_t)1 << (t_140 & 31)));
int32_t t_141 = v2;
int64_t l_142 = v4->len; void *d_142 = (void *)v4->p;
int64_t l_143 = v8->len; void *d_143 = (void *)v8->p;
int64_t l_144 = v6->len; void *d_144 = (void *)v6->p;
int64_t l_145 = v20->len; void *d_145 = (void *)v20->p;
int64_t l_146 = v21->len; void *d_146 = (void *)v21->p;
int64_t l_147 = v19->len; void *d_147 = (void *)v19->p;
int64_t l_148 = v23->len; void *d_148 = (void *)v23->p;
int64_t l_149 = v24->len; void *d_149 = (void *)v24->p;
int64_t l_150 = v22->len; void *d_150 = (void *)v22->p;
int64_t l_151 = v17->len; void *d_151 = (void *)v17->p;
int64_t l_152 = v18->len; void *d_152 = (void *)v18->p;
int64_t l_153 = v16->len; void *d_153 = (void *)v16->p;
int64_t l_154 = v29->len; void *d_154 = (void *)v29->p;
int64_t l_155 = v25->len; void *d_155 = (void *)v25->p;
int64_t l_156 = v26->len; void *d_156 = (void *)v26->p;
int64_t l_157 = v27->len; void *d_157 = (void *)v27->p;
int64_t l_158 = v28->len; void *d_158 = (void *)v28->p;
{
for (v36 = 0; v36 < t_141; v36++) {
int32_t t_159; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_159), 0)) tn_panic(217, 19193135857, 0, 0);
int32_t t_160; if (__builtin_expect(__builtin_sub_overflow(t_159, v36, &t_160), 0)) tn_panic(217, 19193135857, 0, 0);
v37 = t_160;
int64_t t_161 = (int64_t)v37;
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)l_142, 0)) tn_panic(1, 19193135858, t_161, l_142);
int32_t t_162 = ((int32_t *)d_142)[t_161];
v38 = t_162;
int64_t t_163 = (int64_t)v37;
if (__builtin_expect((uint64_t)t_163 >= (uint64_t)l_143, 0)) tn_panic(1, 19193135859, t_163, l_143);
int32_t t_164 = ((int32_t *)d_143)[t_163];
v39 = t_164;
int64_t t_165 = (int64_t)v37;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)l_144, 0)) tn_panic(1, 19193135860, t_165, l_144);
int32_t t_166 = ((int32_t *)d_144)[t_165];
v40 = t_166;
if ((v36 == 0)) {
tn_arr * t_167 = v13->f4;
int64_t t_168 = (int64_t)v38;
if (__builtin_expect((uint64_t)t_168 >= (uint64_t)t_167->len, 0)) tn_panic(1, 19193135862, t_168, t_167->len);
int32_t t_169 = ((int32_t *)t_167->p)[t_168];
v33 = t_169;
tn_arr * t_170 = v14->f4;
int64_t t_171 = (int64_t)v39;
if (__builtin_expect((uint64_t)t_171 >= (uint64_t)t_170->len, 0)) tn_panic(1, 19193135863, t_171, t_170->len);
int32_t t_172 = ((int32_t *)t_170->p)[t_171];
v34 = t_172;
tn_arr * t_173 = v15->f4;
int64_t t_174 = (int64_t)v40;
if (__builtin_expect((uint64_t)t_174 >= (uint64_t)t_173->len, 0)) tn_panic(1, 19193135864, t_174, t_173->len);
int32_t t_175 = ((int32_t *)t_173->p)[t_174];
v35 = t_175;
} else {
int64_t t_176 = (int64_t)v39;
if (__builtin_expect((uint64_t)t_176 >= (uint64_t)l_145, 0)) tn_panic(1, 19193135866, t_176, l_145);
int32_t t_177 = ((int32_t *)d_145)[t_176];
int32_t t_178; if (__builtin_expect(__builtin_add_overflow(v34, t_177, &t_178), 0)) tn_panic(217, 19193135866, 0, 0);
v41 = (t_178 >> (16 & 31));
uint64_t t_179 = (uint64_t)((uint64_t)((uint64_t)(((int64_t)v34) & (((int64_t)((uint64_t)INT64_C(1) << (v41 & 63))) - INT64_C(1)))) << (v32 & 63));
v31 = (v31 | t_179);
int32_t t_180; if (__builtin_expect(__builtin_add_overflow(v32, v41, &t_180), 0)) tn_panic(217, 19193135868, 0, 0);
v32 = t_180;
int64_t t_181 = (int64_t)v39;
if (__builtin_expect((uint64_t)t_181 >= (uint64_t)l_146, 0)) tn_panic(1, 19193135869, t_181, l_146);
int32_t t_182 = ((int32_t *)d_146)[t_181];
int32_t t_183; if (__builtin_expect(__builtin_add_overflow(t_182, (v34 >> (v41 & 31)), &t_183), 0)) tn_panic(217, 19193135869, 0, 0);
int64_t t_184 = (int64_t)t_183;
if (__builtin_expect((uint64_t)t_184 >= (uint64_t)l_147, 0)) tn_panic(1, 19193135869, t_184, l_147);
int32_t t_185 = ((int32_t *)d_147)[t_184];
v34 = t_185;
int64_t t_186 = (int64_t)v40;
if (__builtin_expect((uint64_t)t_186 >= (uint64_t)l_148, 0)) tn_panic(1, 19193135870, t_186, l_148);
int32_t t_187 = ((int32_t *)d_148)[t_186];
int32_t t_188; if (__builtin_expect(__builtin_add_overflow(v35, t_187, &t_188), 0)) tn_panic(217, 19193135870, 0, 0);
v42 = (t_188 >> (16 & 31));
uint64_t t_189 = (uint64_t)((uint64_t)((uint64_t)(((int64_t)v35) & (((int64_t)((uint64_t)INT64_C(1) << (v42 & 63))) - INT64_C(1)))) << (v32 & 63));
v31 = (v31 | t_189);
int32_t t_190; if (__builtin_expect(__builtin_add_overflow(v32, v42, &t_190), 0)) tn_panic(217, 19193135872, 0, 0);
v32 = t_190;
int64_t t_191 = (int64_t)v40;
if (__builtin_expect((uint64_t)t_191 >= (uint64_t)l_149, 0)) tn_panic(1, 19193135873, t_191, l_149);
int32_t t_192 = ((int32_t *)d_149)[t_191];
int32_t t_193; if (__builtin_expect(__builtin_add_overflow(t_192, (v35 >> (v42 & 31)), &t_193), 0)) tn_panic(217, 19193135873, 0, 0);
int64_t t_194 = (int64_t)t_193;
if (__builtin_expect((uint64_t)t_194 >= (uint64_t)l_150, 0)) tn_panic(1, 19193135873, t_194, l_150);
int32_t t_195 = ((int32_t *)d_150)[t_194];
v35 = t_195;
int64_t t_196 = (int64_t)v38;
if (__builtin_expect((uint64_t)t_196 >= (uint64_t)l_151, 0)) tn_panic(1, 19193135874, t_196, l_151);
int32_t t_197 = ((int32_t *)d_151)[t_196];
int32_t t_198; if (__builtin_expect(__builtin_add_overflow(v33, t_197, &t_198), 0)) tn_panic(217, 19193135874, 0, 0);
v43 = (t_198 >> (16 & 31));
uint64_t t_199 = (uint64_t)((uint64_t)((uint64_t)(((int64_t)v33) & (((int64_t)((uint64_t)INT64_C(1) << (v43 & 63))) - INT64_C(1)))) << (v32 & 63));
v31 = (v31 | t_199);
int32_t t_200; if (__builtin_expect(__builtin_add_overflow(v32, v43, &t_200), 0)) tn_panic(217, 19193135876, 0, 0);
v32 = t_200;
int64_t t_201 = (int64_t)v38;
if (__builtin_expect((uint64_t)t_201 >= (uint64_t)l_152, 0)) tn_panic(1, 19193135877, t_201, l_152);
int32_t t_202 = ((int32_t *)d_152)[t_201];
int32_t t_203; if (__builtin_expect(__builtin_add_overflow(t_202, (v33 >> (v43 & 31)), &t_203), 0)) tn_panic(217, 19193135877, 0, 0);
int64_t t_204 = (int64_t)t_203;
if (__builtin_expect((uint64_t)t_204 >= (uint64_t)l_153, 0)) tn_panic(1, 19193135877, t_204, l_153);
int32_t t_205 = ((int32_t *)d_153)[t_204];
v33 = t_205;
int64_t t_206 = (int64_t)v30;
int64_t t_207 = ((int64_t)(v31 & UINT64_C(4294967295)));
if (__builtin_expect((uint32_t)t_207 != t_207, 0)) tn_panic(17, 19193135879, t_207, 5);
if (__builtin_expect((uint64_t)t_206 >= (uint64_t)l_154, 0)) tn_panic(1, 19193135879, t_206, l_154);
((uint32_t *)d_154)[t_206] = t_207;
int32_t t_208; if (__builtin_expect(__builtin_add_overflow(v30, (v32 >> (5 & 31)), &t_208), 0)) tn_panic(217, 19193135880, 0, 0);
v30 = t_208;
v31 = (v31 >> ((v32 & 32) & 63));
v32 = (v32 & 31);
}
tn_arr * t_209 = v0->f14;
int64_t t_210 = (int64_t)v37;
if (__builtin_expect((uint64_t)t_210 >= (uint64_t)t_209->len, 0)) tn_panic(1, 19193135884, t_210, t_209->len);
int32_t t_211 = ((int32_t *)t_209->p)[t_210];
int64_t t_212 = (int64_t)v38;
if (__builtin_expect((uint64_t)t_212 >= (uint64_t)l_155, 0)) tn_panic(1, 19193135884, t_212, l_155);
int64_t t_213 = ((int64_t *)d_155)[t_212];
v31 = (v31 | ((uint64_t)((uint64_t)((uint64_t)(((int64_t)t_211) - t_213)) << (v32 & 63))));
int64_t t_214 = (int64_t)v38;
if (__builtin_expect((uint64_t)t_214 >= (uint64_t)l_156, 0)) tn_panic(1, 19193135885, t_214, l_156);
int32_t t_215 = ((int32_t *)d_156)[t_214];
int32_t t_216; if (__builtin_expect(__builtin_add_overflow(v32, t_215, &t_216), 0)) tn_panic(217, 19193135885, 0, 0);
v32 = t_216;
tn_arr * t_217 = v0->f15;
int64_t t_218 = (int64_t)v37;
if (__builtin_expect((uint64_t)t_218 >= (uint64_t)t_217->len, 0)) tn_panic(1, 19193135886, t_218, t_217->len);
int32_t t_219 = ((int32_t *)t_217->p)[t_218];
int64_t t_220 = (int64_t)v40;
if (__builtin_expect((uint64_t)t_220 >= (uint64_t)l_157, 0)) tn_panic(1, 19193135886, t_220, l_157);
int64_t t_221 = ((int64_t *)d_157)[t_220];
v31 = (v31 | ((uint64_t)((uint64_t)((uint64_t)(((int64_t)t_219) - t_221)) << (v32 & 63))));
int64_t t_222 = (int64_t)v40;
if (__builtin_expect((uint64_t)t_222 >= (uint64_t)l_158, 0)) tn_panic(1, 19193135887, t_222, l_158);
int32_t t_223 = ((int32_t *)d_158)[t_222];
int32_t t_224; if (__builtin_expect(__builtin_add_overflow(v32, t_223, &t_224), 0)) tn_panic(217, 19193135887, 0, 0);
v32 = t_224;
int64_t t_225 = (int64_t)v30;
int64_t t_226 = ((int64_t)(v31 & UINT64_C(4294967295)));
if (__builtin_expect((uint32_t)t_226 != t_226, 0)) tn_panic(17, 19193135888, t_226, 5);
if (__builtin_expect((uint64_t)t_225 >= (uint64_t)l_154, 0)) tn_panic(1, 19193135888, t_225, l_154);
((uint32_t *)d_154)[t_225] = t_226;
int32_t t_227; if (__builtin_expect(__builtin_add_overflow(v30, (v32 >> (5 & 31)), &t_227), 0)) tn_panic(217, 19193135889, 0, 0);
v30 = t_227;
v31 = (v31 >> ((v32 & 32) & 63));
v32 = (v32 & 31);
tn_arr * t_228 = v0->f16;
int64_t t_229 = (int64_t)v37;
if (__builtin_expect((uint64_t)t_229 >= (uint64_t)t_228->len, 0)) tn_panic(1, 19193135892, t_229, t_228->len);
int32_t t_230 = ((int32_t *)t_228->p)[t_229];
uint64_t t_231 = (uint64_t)((uint64_t)((uint64_t)(((int64_t)t_230) - ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v39 & 63))))) << (v32 & 63));
v31 = (v31 | t_231);
int32_t t_232; if (__builtin_expect(__builtin_add_overflow(v32, v39, &t_232), 0)) tn_panic(217, 19193135893, 0, 0);
v32 = t_232;
int64_t t_233 = (int64_t)v30;
int64_t t_234 = ((int64_t)(v31 & UINT64_C(4294967295)));
if (__builtin_expect((uint32_t)t_234 != t_234, 0)) tn_panic(17, 19193135894, t_234, 5);
if (__builtin_expect((uint64_t)t_233 >= (uint64_t)l_154, 0)) tn_panic(1, 19193135894, t_233, l_154);
((uint32_t *)d_154)[t_233] = t_234;
int32_t t_235; if (__builtin_expect(__builtin_add_overflow(v30, (v32 >> (5 & 31)), &t_235), 0)) tn_panic(217, 19193135895, 0, 0);
v30 = t_235;
v31 = (v31 >> ((v32 & 32) & 63));
v32 = (v32 & 31);
}

}

v1->f5 = v30;
v1->f2 = v31;
v1->f3 = v32;
int32_t t_236 = v15->f0;
int32_t t_237 = v15->f0;
f__put_compress(v1, ((int64_t)(((int64_t)v35) - ((int64_t)((uint64_t)INT64_C(1) << (t_236 & 63))))), t_237);
int32_t t_238 = v14->f0;
int32_t t_239 = v14->f0;
f__put_compress(v1, ((int64_t)(((int64_t)v34) - ((int64_t)((uint64_t)INT64_C(1) << (t_238 & 63))))), t_239);
int32_t t_240 = v13->f0;
int32_t t_241 = v13->f0;
f__put_compress(v1, ((int64_t)(((int64_t)v33) - ((int64_t)((uint64_t)INT64_C(1) << (t_240 & 63))))), t_241);
f__put_compress(v1, INT64_C(1), 1);
f__flush_compress(v1);
tn_release(mark); tn_del_out(dr_1);
}
static inline int32_t f_block_compress(S_compress_Encoder * v0, int32_t v1, int32_t v2) {
tn_arr * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_str * t_2 = v0->f0;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 19193135912, 0, 0);
int32_t t_4 = f__same_compress(t_2, v1, t_3, v2);
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_5), 0)) tn_panic(217, 19193135912, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 19193135912, 0, 0);
if ((t_4 == t_6)) {
int32_t t_7 = 0;
tn_release(mark); tn_del_out(dr_1); return t_7;
}
int32_t t_8 = v0->f8;
int32_t t_9 = v0->f9;
int32_t t_10 = v0->f10;
tn_arr * t_11 = tn_del_arr_new(0, 3, 4, 5163, 19193135913);
((int32_t *)t_11->p)[0] = t_8;
((int32_t *)t_11->p)[1] = t_9;
((int32_t *)t_11->p)[2] = t_10;
v3 = t_11;
S_compress_Bits * t_12 = v0->f11;
t_12->f1 = 0;
f__parse_compress(v0, v1, v2);
S_compress_Bits * t_13 = v0->f11;
tn_arr * t_14 = v0->f12;
int32_t t_15 = v0->f13;
f__literals_compress(t_13, t_14, t_15);
f__sequences(v0);
S_compress_Bits * t_16 = v0->f11;
int32_t t_17 = t_16->f1;
int32_t t_18; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_18), 0)) tn_panic(217, 19193135918, 0, 0);
if ((t_17 < t_18)) {
S_compress_Bits * t_19 = v0->f11;
int32_t t_20 = t_19->f1;
int32_t t_21 = t_20;
tn_release(mark); tn_del_out(dr_1); return t_21;
}
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 19193135919, t_22, v3->len);
int32_t t_23 = ((int32_t *)v3->p)[t_22];
v0->f8 = t_23;
int64_t t_24 = (int64_t)1;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v3->len, 0)) tn_panic(1, 19193135920, t_24, v3->len);
int32_t t_25 = ((int32_t *)v3->p)[t_24];
v0->f9 = t_25;
int64_t t_26 = (int64_t)2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v3->len, 0)) tn_panic(1, 19193135921, t_26, v3->len);
int32_t t_27 = ((int32_t *)v3->p)[t_26];
v0->f10 = t_27;
int32_t t_28 = (-1);
tn_release(mark); tn_del_out(dr_1); return t_28;
}
static inline uint64_t f__load_xxhash(tn_arr * v0, int32_t v1) {
int64_t v2;
v2 = ((int64_t)((int64_t)v1));
uint8_t t_1 = (v2 < INT64_C(0));
if (!t_1) {
int32_t t_2 = v0->len;
t_1 = (v2 > (((int64_t)t_2) - INT64_C(8)));
}
if (t_1) {
return UINT64_C(0);
}
int64_t i_3 = v2;
if (__builtin_expect((uint64_t)i_3 >= (uint64_t)(v0->len > 7 ? v0->len - 7 : 0), 0)) { static const int64_t L[] = { 19209912332, 19209912332, 19209912332, 19209912332, 19209912332, 19209912332, 19209912332, 19209912332 }; int64_t k = i_3 < 0 || i_3 >= v0->len ? 0 : v0->len - i_3; tn_panic(1, L[k], i_3 + k, v0->len); }
const uint8_t *p_3 = (const uint8_t *)v0->p + i_3;
uint64_t t_4 = (uint64_t)((uint64_t)p_3[0] << 0 | (uint64_t)p_3[1] << 8 | (uint64_t)p_3[2] << 16 | (uint64_t)p_3[3] << 24 | (uint64_t)p_3[4] << 32 | (uint64_t)p_3[5] << 40 | (uint64_t)p_3[6] << 48 | (uint64_t)p_3[7] << 56);
return t_4;
}
static inline uint64_t f__turn_xxhash(uint64_t v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(64, v1, &t_1), 0)) tn_panic(217, 19209912336, 0, 0);
return (((uint64_t)((uint64_t)v0 << (v1 & 63))) | (v0 >> (t_1 & 63)));
}
static inline uint64_t f__round_xxhash(uint64_t v0, uint64_t v1) {
uint64_t t_1 = f__turn_xxhash((v0 + (v1 * UINT64_C(14029467366897019727))), 31);
return (t_1 * UINT64_C(11400714785074694791));
}
static inline uint64_t f__merge_xxhash(uint64_t v0, uint64_t v1) {
uint64_t t_1 = f__round_xxhash(UINT64_C(0), v1);
return (((v0 ^ t_1) * UINT64_C(11400714785074694791)) + UINT64_C(9650029242287828579));
}
static inline uint64_t f_xxh64_xxhash(tn_arr * v0, int32_t v1, int32_t v2, uint64_t v3) {
int32_t v4;
uint64_t v5;
uint64_t v6;
uint64_t v7;
uint64_t v8;
uint64_t v9;
uint64_t v10;
v4 = v1;
v5 = (v3 + UINT64_C(2870177450012600261));
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_1), 0)) tn_panic(217, 19209912351, 0, 0);
if ((t_1 >= 32)) {
v6 = ((v3 + UINT64_C(11400714785074694791)) + UINT64_C(14029467366897019727));
v7 = (v3 + UINT64_C(14029467366897019727));
v8 = v3;
v9 = (v3 - UINT64_C(11400714785074694791));
for (;;) {
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v4, 32, &t_2), 0)) tn_panic(217, 19209912356, 0, 0);
if (!(t_2 <= v2)) break;
uint64_t t_3 = f__load_xxhash(v0, v4);
uint64_t t_4 = f__round_xxhash(v6, t_3);
v6 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v4, 8, &t_5), 0)) tn_panic(217, 19209912358, 0, 0);
uint64_t t_6 = f__load_xxhash(v0, t_5);
uint64_t t_7 = f__round_xxhash(v7, t_6);
v7 = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v4, 16, &t_8), 0)) tn_panic(217, 19209912359, 0, 0);
uint64_t t_9 = f__load_xxhash(v0, t_8);
uint64_t t_10 = f__round_xxhash(v8, t_9);
v8 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 24, &t_11), 0)) tn_panic(217, 19209912360, 0, 0);
uint64_t t_12 = f__load_xxhash(v0, t_11);
uint64_t t_13 = f__round_xxhash(v9, t_12);
v9 = t_13;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v4, 32, &t_14), 0)) tn_panic(217, 19209912361, 0, 0);
v4 = t_14;
}


uint64_t t_15 = f__turn_xxhash(v6, 1);
uint64_t t_16 = f__turn_xxhash(v7, 7);
uint64_t t_17 = f__turn_xxhash(v8, 12);
uint64_t t_18 = f__turn_xxhash(v9, 18);
v5 = (((t_15 + t_16) + t_17) + t_18);
uint64_t t_19 = f__merge_xxhash(v5, v6);
uint64_t t_20 = f__merge_xxhash(t_19, v7);
uint64_t t_21 = f__merge_xxhash(t_20, v8);
uint64_t t_22 = f__merge_xxhash(t_21, v9);
v5 = t_22;
}
v5 = (v5 + ((uint64_t)(((int64_t)v2) - ((int64_t)v1))));
for (;;) {
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v4, 8, &t_23), 0)) tn_panic(217, 19209912367, 0, 0);
if (!(t_23 <= v2)) break;
uint64_t t_24 = f__load_xxhash(v0, v4);
uint64_t t_25 = f__round_xxhash(UINT64_C(0), t_24);
uint64_t t_26 = f__turn_xxhash((v5 ^ t_25), 27);
v5 = ((t_26 * UINT64_C(11400714785074694791)) + UINT64_C(9650029242287828579));
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v4, 8, &t_27), 0)) tn_panic(217, 19209912369, 0, 0);
v4 = t_27;
}


int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_28), 0)) tn_panic(217, 19209912371, 0, 0);
if ((t_28 <= v2)) {
int64_t t_29 = (int64_t)v4;
int64_t i_30 = t_29;
if (__builtin_expect((uint64_t)i_30 >= (uint64_t)(v0->len > 3 ? v0->len - 3 : 0), 0)) { static const int64_t L[] = { 19209912372, 19209912372, 19209912372, 19209912372 }; int64_t k = i_30 < 0 || i_30 >= v0->len ? 0 : v0->len - i_30; tn_panic(1, L[k], i_30 + k, v0->len); }
const uint8_t *p_30 = (const uint8_t *)v0->p + i_30;
uint64_t t_31 = (uint64_t)((uint64_t)p_30[0] << 0 | (uint64_t)p_30[1] << 8 | (uint64_t)p_30[2] << 16 | (uint64_t)p_30[3] << 24);
v10 = t_31;
uint64_t t_32 = f__turn_xxhash((v5 ^ (v10 * UINT64_C(11400714785074694791))), 23);
v5 = ((t_32 * UINT64_C(14029467366897019727)) + UINT64_C(1609587929392839161));
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_33), 0)) tn_panic(217, 19209912374, 0, 0);
v4 = t_33;
}
int64_t l_34 = v0->len; void *d_34 = (void *)v0->p;
for (;;) {
if (!(v4 < v2)) break;
int64_t t_35 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_34, 0)) tn_panic(1, 19209912377, t_35, l_34);
int32_t t_36 = ((tn_u8 *)d_34)[t_35];
uint64_t t_37 = f__turn_xxhash((v5 ^ (((uint64_t)((int64_t)t_36)) * UINT64_C(2870177450012600261))), 11);
v5 = (t_37 * UINT64_C(11400714785074694791));
v4 = (v4 + 1);
}


v5 = ((v5 ^ (v5 >> (33 & 63))) * UINT64_C(14029467366897019727));
v5 = ((v5 ^ (v5 >> (29 & 63))) * UINT64_C(1609587929392839161));
return (v5 ^ (v5 >> (32 & 63)));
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
tn_arr * t_6 = tn_arr_new(0, 8, 19763560470);
#else
tn_arr * t_6 = tn_arr_new(0, 4, 19763560470);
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
tn_arr * t_10 = tn_split(t_8, ((tn_str *)&s_9), 19763560473);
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
tn_arr * t_1 = tn_del_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 5167, 19763560599);
v1 = t_1;
tn_str * t_2 = f_whole_core_n(v0);
int32_t t_3 = f_stat_core(t_2, v1);
if ((t_3 != 0)) {
static const struct { int32_t len; char d[20]; } s_4 = { 19, { 114,101,97,100,32,116,104,101,32,100,101,116,97,105,108,115,32,111,102,0 } };
tn_str * t_5 = f_why_core(((tn_str *)&s_4), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_294));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_294));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_294 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_294 *)t_6)->f0 = t_5;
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
static inline uint64_t f__byte64(uint64_t v0, uint64_t v1) {
return ((v0 ^ v1) * UINT64_C(1099511628211));
}
static inline uint64_t f_fnv64(tn_str * v0) {
uint64_t v1;
int32_t v2;
v1 = UINT64_C(14695981039346656037);
tn_str * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v2 = (uint8_t)t_1->d[it_1];
uint64_t t_3 = f__byte64(v1, ((uint64_t)((int64_t)v2)));
v1 = t_3;
}


return v1;
}
static inline uint64_t f_mix64(uint64_t v0, uint64_t v1) {
return ((v0 ^ v1) * UINT64_C(1099511628211));
}
static S_codes_Codes * f_lengths_codes(void) {
tn_arr * v0;
tn_arr * t_1 = tn_del_arr_new(0, 36, 4, 5163, 21894266893);
((int32_t *)t_1->p)[0] = 0;
((int32_t *)t_1->p)[1] = 0;
((int32_t *)t_1->p)[2] = 0;
((int32_t *)t_1->p)[3] = 0;
((int32_t *)t_1->p)[4] = 0;
((int32_t *)t_1->p)[5] = 0;
((int32_t *)t_1->p)[6] = 0;
((int32_t *)t_1->p)[7] = 0;
((int32_t *)t_1->p)[8] = 0;
((int32_t *)t_1->p)[9] = 0;
((int32_t *)t_1->p)[10] = 0;
((int32_t *)t_1->p)[11] = 0;
((int32_t *)t_1->p)[12] = 0;
((int32_t *)t_1->p)[13] = 0;
((int32_t *)t_1->p)[14] = 0;
((int32_t *)t_1->p)[15] = 0;
((int32_t *)t_1->p)[16] = 1;
((int32_t *)t_1->p)[17] = 1;
((int32_t *)t_1->p)[18] = 1;
((int32_t *)t_1->p)[19] = 1;
((int32_t *)t_1->p)[20] = 2;
((int32_t *)t_1->p)[21] = 2;
((int32_t *)t_1->p)[22] = 3;
((int32_t *)t_1->p)[23] = 3;
((int32_t *)t_1->p)[24] = 4;
((int32_t *)t_1->p)[25] = 6;
((int32_t *)t_1->p)[26] = 7;
((int32_t *)t_1->p)[27] = 8;
((int32_t *)t_1->p)[28] = 9;
((int32_t *)t_1->p)[29] = 10;
((int32_t *)t_1->p)[30] = 11;
((int32_t *)t_1->p)[31] = 12;
((int32_t *)t_1->p)[32] = 13;
((int32_t *)t_1->p)[33] = 14;
((int32_t *)t_1->p)[34] = 15;
((int32_t *)t_1->p)[35] = 16;
v0 = t_1;
tn_arr * t_2 = f__firsts(INT64_C(0), v0);
tn_arr * t_3 = tn_del_arr_new(0, 36, 4, 5163, 21894266894);
((int32_t *)t_3->p)[0] = 4;
((int32_t *)t_3->p)[1] = 3;
((int32_t *)t_3->p)[2] = 2;
((int32_t *)t_3->p)[3] = 2;
((int32_t *)t_3->p)[4] = 2;
((int32_t *)t_3->p)[5] = 2;
((int32_t *)t_3->p)[6] = 2;
((int32_t *)t_3->p)[7] = 2;
((int32_t *)t_3->p)[8] = 2;
((int32_t *)t_3->p)[9] = 2;
((int32_t *)t_3->p)[10] = 2;
((int32_t *)t_3->p)[11] = 2;
((int32_t *)t_3->p)[12] = 2;
((int32_t *)t_3->p)[13] = 1;
((int32_t *)t_3->p)[14] = 1;
((int32_t *)t_3->p)[15] = 1;
((int32_t *)t_3->p)[16] = 2;
((int32_t *)t_3->p)[17] = 2;
((int32_t *)t_3->p)[18] = 2;
((int32_t *)t_3->p)[19] = 2;
((int32_t *)t_3->p)[20] = 2;
((int32_t *)t_3->p)[21] = 2;
((int32_t *)t_3->p)[22] = 2;
((int32_t *)t_3->p)[23] = 2;
((int32_t *)t_3->p)[24] = 2;
((int32_t *)t_3->p)[25] = 3;
((int32_t *)t_3->p)[26] = 2;
((int32_t *)t_3->p)[27] = 1;
((int32_t *)t_3->p)[28] = 1;
((int32_t *)t_3->p)[29] = 1;
((int32_t *)t_3->p)[30] = 1;
((int32_t *)t_3->p)[31] = 1;
((int32_t *)t_3->p)[32] = (-1);
((int32_t *)t_3->p)[33] = (-1);
((int32_t *)t_3->p)[34] = (-1);
((int32_t *)t_3->p)[35] = (-1);
S_codes_Codes * t_4 = tn_alloc(sizeof(S_codes_Codes));
t_4->f0 = t_2;
t_4->f1 = v0;
t_4->f2 = 9;
t_4->f3 = t_3;
t_4->f4 = 6;
return t_4;
}
static S_codes_Codes * f_matches_codes(void) {
tn_arr * v0;
tn_arr * t_1 = tn_del_arr_new(0, 53, 4, 5163, 21894266899);
((int32_t *)t_1->p)[0] = 0;
((int32_t *)t_1->p)[1] = 0;
((int32_t *)t_1->p)[2] = 0;
((int32_t *)t_1->p)[3] = 0;
((int32_t *)t_1->p)[4] = 0;
((int32_t *)t_1->p)[5] = 0;
((int32_t *)t_1->p)[6] = 0;
((int32_t *)t_1->p)[7] = 0;
((int32_t *)t_1->p)[8] = 0;
((int32_t *)t_1->p)[9] = 0;
((int32_t *)t_1->p)[10] = 0;
((int32_t *)t_1->p)[11] = 0;
((int32_t *)t_1->p)[12] = 0;
((int32_t *)t_1->p)[13] = 0;
((int32_t *)t_1->p)[14] = 0;
((int32_t *)t_1->p)[15] = 0;
((int32_t *)t_1->p)[16] = 0;
((int32_t *)t_1->p)[17] = 0;
((int32_t *)t_1->p)[18] = 0;
((int32_t *)t_1->p)[19] = 0;
((int32_t *)t_1->p)[20] = 0;
((int32_t *)t_1->p)[21] = 0;
((int32_t *)t_1->p)[22] = 0;
((int32_t *)t_1->p)[23] = 0;
((int32_t *)t_1->p)[24] = 0;
((int32_t *)t_1->p)[25] = 0;
((int32_t *)t_1->p)[26] = 0;
((int32_t *)t_1->p)[27] = 0;
((int32_t *)t_1->p)[28] = 0;
((int32_t *)t_1->p)[29] = 0;
((int32_t *)t_1->p)[30] = 0;
((int32_t *)t_1->p)[31] = 0;
((int32_t *)t_1->p)[32] = 1;
((int32_t *)t_1->p)[33] = 1;
((int32_t *)t_1->p)[34] = 1;
((int32_t *)t_1->p)[35] = 1;
((int32_t *)t_1->p)[36] = 2;
((int32_t *)t_1->p)[37] = 2;
((int32_t *)t_1->p)[38] = 3;
((int32_t *)t_1->p)[39] = 3;
((int32_t *)t_1->p)[40] = 4;
((int32_t *)t_1->p)[41] = 4;
((int32_t *)t_1->p)[42] = 5;
((int32_t *)t_1->p)[43] = 7;
((int32_t *)t_1->p)[44] = 8;
((int32_t *)t_1->p)[45] = 9;
((int32_t *)t_1->p)[46] = 10;
((int32_t *)t_1->p)[47] = 11;
((int32_t *)t_1->p)[48] = 12;
((int32_t *)t_1->p)[49] = 13;
((int32_t *)t_1->p)[50] = 14;
((int32_t *)t_1->p)[51] = 15;
((int32_t *)t_1->p)[52] = 16;
v0 = t_1;
tn_arr * t_2 = f__firsts(INT64_C(3), v0);
tn_arr * t_3 = tn_del_arr_new(0, 53, 4, 5163, 21894266901);
((int32_t *)t_3->p)[0] = 1;
((int32_t *)t_3->p)[1] = 4;
((int32_t *)t_3->p)[2] = 3;
((int32_t *)t_3->p)[3] = 2;
((int32_t *)t_3->p)[4] = 2;
((int32_t *)t_3->p)[5] = 2;
((int32_t *)t_3->p)[6] = 2;
((int32_t *)t_3->p)[7] = 2;
((int32_t *)t_3->p)[8] = 2;
((int32_t *)t_3->p)[9] = 1;
((int32_t *)t_3->p)[10] = 1;
((int32_t *)t_3->p)[11] = 1;
((int32_t *)t_3->p)[12] = 1;
((int32_t *)t_3->p)[13] = 1;
((int32_t *)t_3->p)[14] = 1;
((int32_t *)t_3->p)[15] = 1;
((int32_t *)t_3->p)[16] = 1;
((int32_t *)t_3->p)[17] = 1;
((int32_t *)t_3->p)[18] = 1;
((int32_t *)t_3->p)[19] = 1;
((int32_t *)t_3->p)[20] = 1;
((int32_t *)t_3->p)[21] = 1;
((int32_t *)t_3->p)[22] = 1;
((int32_t *)t_3->p)[23] = 1;
((int32_t *)t_3->p)[24] = 1;
((int32_t *)t_3->p)[25] = 1;
((int32_t *)t_3->p)[26] = 1;
((int32_t *)t_3->p)[27] = 1;
((int32_t *)t_3->p)[28] = 1;
((int32_t *)t_3->p)[29] = 1;
((int32_t *)t_3->p)[30] = 1;
((int32_t *)t_3->p)[31] = 1;
((int32_t *)t_3->p)[32] = 1;
((int32_t *)t_3->p)[33] = 1;
((int32_t *)t_3->p)[34] = 1;
((int32_t *)t_3->p)[35] = 1;
((int32_t *)t_3->p)[36] = 1;
((int32_t *)t_3->p)[37] = 1;
((int32_t *)t_3->p)[38] = 1;
((int32_t *)t_3->p)[39] = 1;
((int32_t *)t_3->p)[40] = 1;
((int32_t *)t_3->p)[41] = 1;
((int32_t *)t_3->p)[42] = 1;
((int32_t *)t_3->p)[43] = 1;
((int32_t *)t_3->p)[44] = 1;
((int32_t *)t_3->p)[45] = 1;
((int32_t *)t_3->p)[46] = (-1);
((int32_t *)t_3->p)[47] = (-1);
((int32_t *)t_3->p)[48] = (-1);
((int32_t *)t_3->p)[49] = (-1);
((int32_t *)t_3->p)[50] = (-1);
((int32_t *)t_3->p)[51] = (-1);
((int32_t *)t_3->p)[52] = (-1);
S_codes_Codes * t_4 = tn_alloc(sizeof(S_codes_Codes));
t_4->f0 = t_2;
t_4->f1 = v0;
t_4->f2 = 9;
t_4->f3 = t_3;
t_4->f4 = 6;
return t_4;
}
static S_codes_Codes * f_offsets_codes(void) {
tn_arr * v0;
int32_t v1;
tn_arr * t_1 = tn_range(0, 32, 21894266907);
v0 = t_1;
tn_arr *x_2 = v0;
int64_t n_2 = x_2->len;
int32_t *p_2 = x_2->p;
tn_arr *t_2 = tn_arr_new(n_2, 8, 21894266908);
int64_t *o_2 = t_2->p;
struct c_mesh_reduce_1356 c_mesh_reduce_1356 = { p_2, o_2 };
if (tn_par(w_mesh_reduce_1228, &c_mesh_reduce_1356, sizeof c_mesh_reduce_1356, n_2, 7, 0)) {
} else {
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v1 = p_2[i_2];
o_2[i_2] = ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v1 & 63)));
}
}
tn_arr * t_3 = tn_del_arr_new(0, 29, 4, 5163, 21894266908);
((int32_t *)t_3->p)[0] = 1;
((int32_t *)t_3->p)[1] = 1;
((int32_t *)t_3->p)[2] = 1;
((int32_t *)t_3->p)[3] = 1;
((int32_t *)t_3->p)[4] = 1;
((int32_t *)t_3->p)[5] = 1;
((int32_t *)t_3->p)[6] = 2;
((int32_t *)t_3->p)[7] = 2;
((int32_t *)t_3->p)[8] = 2;
((int32_t *)t_3->p)[9] = 1;
((int32_t *)t_3->p)[10] = 1;
((int32_t *)t_3->p)[11] = 1;
((int32_t *)t_3->p)[12] = 1;
((int32_t *)t_3->p)[13] = 1;
((int32_t *)t_3->p)[14] = 1;
((int32_t *)t_3->p)[15] = 1;
((int32_t *)t_3->p)[16] = 1;
((int32_t *)t_3->p)[17] = 1;
((int32_t *)t_3->p)[18] = 1;
((int32_t *)t_3->p)[19] = 1;
((int32_t *)t_3->p)[20] = 1;
((int32_t *)t_3->p)[21] = 1;
((int32_t *)t_3->p)[22] = 1;
((int32_t *)t_3->p)[23] = 1;
((int32_t *)t_3->p)[24] = (-1);
((int32_t *)t_3->p)[25] = (-1);
((int32_t *)t_3->p)[26] = (-1);
((int32_t *)t_3->p)[27] = (-1);
((int32_t *)t_3->p)[28] = (-1);
S_codes_Codes * t_4 = tn_alloc(sizeof(S_codes_Codes));
t_4->f0 = t_2;
t_4->f1 = v0;
t_4->f2 = 8;
t_4->f3 = t_3;
t_4->f4 = 5;
return t_4;
}
static inline int32_t f_high_codes(int32_t v0) {
int32_t v1;
int32_t v2;
if ((v0 <= 0)) {
return (-1);
}
v1 = 0;
v2 = v0;
if ((v2 >= 65536)) {
v1 = 16;
v2 = (v2 >> (16 & 31));
}
if ((v2 >= 256)) {
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 8, &t_1), 0)) tn_panic(217, 21894266921, 0, 0);
v1 = t_1;
v2 = (v2 >> (8 & 31));
}
if ((v2 >= 16)) {
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_2), 0)) tn_panic(217, 21894266925, 0, 0);
v1 = t_2;
v2 = (v2 >> (4 & 31));
}
if ((v2 >= 4)) {
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_3), 0)) tn_panic(217, 21894266929, 0, 0);
v1 = t_3;
v2 = (v2 >> (2 & 31));
}
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, (v2 >> (1 & 31)), &t_4), 0)) tn_panic(217, 21894266932, 0, 0);
return t_4;
}
static tn_arr * f__firsts(int64_t v0, tn_arr * v1) {
int64_t v2;
tn_arr * v3;
int32_t v4;
v2 = v0;
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 5167, 21894266937);
v3 = t_1;
tn_arr * t_2 = v1;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) {
v4 = ((int32_t *)t_2->p)[it_2];
tn_del_alive(v3, 0, 21894266939);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = v2;
v2 = (v2 + ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v4 & 63))));
}


return v3;
}
static tn_arr * f_spread_codes(tn_arr * v0, int32_t v1) {
int32_t v2;
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
v2 = ((int32_t)((uint32_t)1 << (v1 & 31)));
tn_arr * t_1 = tn_del_arr_fill(v2, &(int32_t){ 0 }, 4, 5163, 21894266948);
v3 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_2), 0)) tn_panic(217, 21894266949, 0, 0);
v4 = t_2;
int32_t t_3 = v0->len;
int32_t t_4 = t_3;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
int64_t l_6 = v3->len; void *d_6 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_counts_in(v4, INT64_C(-1), 0, t_4), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_4; v5++) {
int32_t t_7 = ((int32_t *)d_5)[(int64_t)v5];
if ((t_7 == (-1))) {
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 21894266952, t_8, l_6);
((int32_t *)d_6)[t_8] = v5;
v4 = (v4 - 1);
}
}
} else {
for (v5 = 0; v5 < t_4; v5++) {
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_5, 0)) tn_panic(1, 21894266951, t_9, l_5);
int32_t t_10 = ((int32_t *)d_5)[t_9];
if ((t_10 == (-1))) {
int64_t t_11 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_6, 0)) tn_panic(1, 21894266952, t_11, l_6);
((int32_t *)d_6)[t_11] = v5;
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_12), 0)) tn_panic(217, 21894266953, 0, 0);
v4 = t_12;
}
}

}

v6 = 0;
int32_t t_13 = v0->len;
int32_t t_14 = t_13;
int64_t l_15 = v0->len; void *d_15 = (void *)v0->p;
int64_t l_16 = v3->len; void *d_16 = (void *)v3->p;
{
for (v7 = 0; v7 < t_14; v7++) {
int64_t t_17 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_15, 0)) tn_panic(1, 21894266958, t_17, l_15);
int32_t t_18 = ((int32_t *)d_15)[t_17];
int32_t t_19 = t_18;
{
for (v8 = 0; v8 < t_19; v8++) {
int64_t t_20 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_16, 0)) tn_panic(1, 21894266959, t_20, l_16);
((int32_t *)d_16)[t_20] = v7;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v6, (v2 >> (1 & 31)), &t_21), 0)) tn_panic(217, 21894266960, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, (v2 >> (3 & 31)), &t_22), 0)) tn_panic(217, 21894266960, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, 3, &t_23), 0)) tn_panic(217, 21894266960, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_24), 0)) tn_panic(217, 21894266960, 0, 0);
v6 = (t_23 & t_24);
for (;;) {
if (!(v6 > v4)) break;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v6, (v2 >> (1 & 31)), &t_25), 0)) tn_panic(217, 21894266961, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, (v2 >> (3 & 31)), &t_26), 0)) tn_panic(217, 21894266961, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, 3, &t_27), 0)) tn_panic(217, 21894266961, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_28), 0)) tn_panic(217, 21894266961, 0, 0);
v6 = (t_27 & t_28);
}


}

}

}

}

return v3;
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
tn_str * t_2 = tn_chr(0, 21994930220);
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
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 21994930227, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 21994930227, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 21994930227, t_5, v0->len);
int64_t t_6 = ((int64_t *)v0->p)[t_5];
int64_t t_7 = (int64_t)3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 21994930227, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 21994930227, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
int64_t t_11 = (int64_t)4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 21994930227, t_11, v0->len);
int64_t t_12 = ((int64_t *)v0->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 21994930227, t_12, 4);
S_fs_Info t_13 = (S_fs_Info){ .f0 = t_2, .f1 = (((double)t_4) + (((double)t_6) / (1000000000.0))), .f2 = (t_8 == INT64_C(2)), .f3 = (t_10 == INT64_C(1)), .f4 = ((int32_t)t_12) };
return t_13;
}
static void f_checksums_parallel_for(void * v0, int64_t v1, int64_t v2, tn_arr * v3) {
int32_t v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
#if __SIZEOF_POINTER__ == 8
int32_t t_1 = *(int32_t *)((char *)v0 + 24);
#else
int32_t t_1 = *(int32_t *)((char *)v0 + 12);
#endif
v7 = t_1;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 74474061863, v1, 4);
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 74474061863, v2, 4);
int32_t t_2 = ((int32_t)v2);
int32_t t_3 = ((int32_t)v1);
{
for (v4 = t_3; v4 < t_2; v4++) {
tn_arr * t_4 = tn_del_arr_new(0, 0, 8, 5167, 74474061864);
v5 = t_4;
v6 = v4;
for (;;) {
tn_arr * t_5 = *(tn_arr * *)((char *)v0 + 8);
int32_t t_6 = t_5->len;
if (!(v6 < t_6)) break;
tn_arr * t_7 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_8 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 74474061867, t_8, t_7->len);
tn_str * t_9 = ((tn_str * *)t_7->p)[t_8];
uint64_t t_10 = f_fnv64(t_9);
tn_del_alive(v5, 0, 74474061867);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
((int64_t *)v5->p)[v5->len++] = ((int64_t)t_10);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v6, v7, &t_11), 0)) tn_panic(217, 74474061868, 0, 0);
v6 = t_11;
}


tn_arr * t_12 = *(tn_arr * *)((char *)v0 + 16);
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 74474061870, t_13, t_12->len);
((tn_arr * *)t_12->p)[t_13] = v5;
}

}

}
static void f_compress_files_parallel_for(void * v0, int64_t v1, int64_t v2, tn_arr * v3) {
int32_t v4;
tn_arr * v5;
tn_arr * v6;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 24);
#else
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 16);
#endif
v5 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = *(tn_arr * *)((char *)v0 + 32);
#else
tn_arr * t_2 = *(tn_arr * *)((char *)v0 + 20);
#endif
v6 = t_2;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 74474061911, v1, 4);
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 74474061911, v2, 4);
int32_t t_3 = ((int32_t)v2);
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
int32_t t_6 = ((int32_t)v1);
{
for (v4 = t_6; v4 < t_3; v4++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_arr * t_7 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_8 = (int64_t)v4;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = *(tn_arr * *)((char *)v0 + 16);
void * t_10 = *(void * *)((char *)v0 + 40);
#else
tn_arr * t_9 = *(tn_arr * *)((char *)v0 + 12);
void * t_10 = *(void * *)((char *)v0 + 24);
#endif
tn_arr * t_11 = f__take_pack_compression(t_9, v5, v6, t_10);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_12[] = { 0, 2, 8, 5, -1, 3, 12, 1, 0, 11, -1, 1 };
#else
static const int32_t D_12[] = { 0, 2, 4, 5, -1, 3, 8, 1, 4, 11, -1, 1 };
#endif
tn_arr * t_13 = tn_keep_made(t_11, &sv0, D_12);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 74474061912, t_8, t_7->len);
#if __SIZEOF_POINTER__ == 8
{ static const int32_t D[] = { 0, 2, 8, 5, -1, 3, 12, 1, 0, 11, -1, 1 }; tn_drop_in(&sv0, (void *)(((tn_arr * *)t_7->p)[t_8]), D); }
#else
{ static const int32_t D[] = { 0, 2, 4, 5, -1, 3, 8, 1, 4, 11, -1, 1 }; tn_drop_in(&sv0, (void *)(((tn_arr * *)t_7->p)[t_8]), D); }
#endif
((tn_arr * *)t_7->p)[t_8] = t_13;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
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
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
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
fl_arr_str nemi_fdg_pack_compress_files(fl_arr_str raw, fl_arr_str names, fl_arr_long sizes, fl_arr_int same, int32_t threads, int32_t level, fl_arr_str patterns, fl_arr_int efforts);
fl_arr_long nemi_fdg_pack_checksums(fl_arr_str raw, int32_t threads);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_pack_compress_files(fl_arr_str fl_a0, fl_arr_str fl_a1, fl_arr_long fl_a2, fl_arr_int fl_a3, int32_t fl_a4, int32_t fl_a5, fl_arr_str fl_a6, fl_arr_int fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		tn_arr * q6 = tn_lib_strs((fl_a6).ptr, (fl_a6).len);
		int room = tn_lib_room(3);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(int32_t));
		tn_arr * x = f_compress_files_pack(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) fl_arr_long nemi_fdg_pack_checksums(fl_arr_str fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * x = f_checksums_pack(q0, q1);
		tn_lib_ok();
		fl_arr_long r = (fl_arr_long){ (int64_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_long r;
	memset(&r, 0, sizeof r);
	return r;
}
