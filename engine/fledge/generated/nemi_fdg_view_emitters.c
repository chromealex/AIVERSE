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
typedef struct S_gpu_Gpu S_gpu_Gpu;
typedef struct S_vectors_Vec S_vectors_Vec;
typedef struct S_gpu_draw_TextureDesc S_gpu_draw_TextureDesc;
typedef struct S_gpu_particles_GpuBirths S_gpu_particles_GpuBirths;
typedef struct S_gpu_particles_GpuBirthRun S_gpu_particles_GpuBirthRun;
typedef struct S_gpu_particles_GpuBorn S_gpu_particles_GpuBorn;
typedef struct S_gpu_particles__Chance S_gpu_particles__Chance;
typedef struct S_gpu_particles__Due S_gpu_particles__Due;
typedef struct S_gpu_particles__Turn S_gpu_particles__Turn;
typedef struct S_particle_pool_Pool S_particle_pool_Pool;
typedef struct S_particle_pool_PoolWish S_particle_pool_PoolWish;
typedef struct S_fx_arena_Arena S_fx_arena_Arena;
typedef struct S_fx_arena_ArenaWish S_fx_arena_ArenaWish;
typedef struct S_fx_emitter_EmitterKernels S_fx_emitter_EmitterKernels;
typedef struct S_fx_emitter_Emitter S_fx_emitter_Emitter;
typedef struct S_fx_world_Sides S_fx_world_Sides;
typedef struct S_particle_move_Moved S_particle_move_Moved;
typedef struct S_vec3 S_vec3;
typedef struct S_vec4 S_vec4;
typedef struct S_mat4 S_mat4;
struct S_vec4 { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec4) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f3) == 12, "layout");
_Static_assert(sizeof(struct S_vec4) == 16, "layout");
#endif
struct S_mat4 { S_vec4 f0; S_vec4 f1; S_vec4 f2; S_vec4 f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mat4) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f3) == 48, "layout");
_Static_assert(sizeof(struct S_mat4) == 64, "layout");
#endif
struct S_vec3 { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vec3) == 12, "layout");
#endif
struct S_vectors_Vec { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vectors_Vec) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vectors_Vec) == 12, "layout");
#endif
struct S_gpu_particles_GpuBirths { float f0; float f1; uint32_t f2; float f3; float f4; float f5; uint32_t f6; uint32_t f7; int32_t f8; float f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_particles_GpuBirths) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirths, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirths, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirths, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirths, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirths, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirths, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirths, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirths, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirths, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirths, f9) == 36, "layout");
_Static_assert(sizeof(struct S_gpu_particles_GpuBirths) == 40, "layout");
#endif
struct S_gpu_particles_GpuBirthRun { double f0; double f1; double f2; float f3; float f4; float f5; int32_t f6; int32_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_particles_GpuBirthRun) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirthRun, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirthRun, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirthRun, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirthRun, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirthRun, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirthRun, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirthRun, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBirthRun, f7) == 40, "layout");
_Static_assert(sizeof(struct S_gpu_particles_GpuBirthRun) == 48, "layout");
#endif
struct S_gpu_particles_GpuBorn { float f0; float f1; float f2; float f3; float f4; float f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_particles_GpuBorn) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBorn, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBorn, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBorn, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBorn, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBorn, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles_GpuBorn, f5) == 20, "layout");
_Static_assert(sizeof(struct S_gpu_particles_GpuBorn) == 24, "layout");
#endif
struct S_gpu_particles__Chance { int32_t f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_particles__Chance) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles__Chance, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles__Chance, f1) == 4, "layout");
_Static_assert(sizeof(struct S_gpu_particles__Chance) == 8, "layout");
#endif
struct S_gpu_particles__Due { double f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_particles__Due) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles__Due, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles__Due, f1) == 8, "layout");
_Static_assert(sizeof(struct S_gpu_particles__Due) == 16, "layout");
#endif
struct S_gpu_particles__Turn { float f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_particles__Turn) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles__Turn, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles__Turn, f1) == 4, "layout");
_Static_assert(sizeof(struct S_gpu_particles__Turn) == 8, "layout");
#endif
struct S_fx_world_Sides { S_vectors_Vec f0; S_vectors_Vec f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_world_Sides) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_world_Sides, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_world_Sides, f1) == 12, "layout");
_Static_assert(sizeof(struct S_fx_world_Sides) == 24, "layout");
#endif
struct S_particle_move_Moved { S_vec4 f0; S_vec4 f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_particle_move_Moved) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_move_Moved, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_move_Moved, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_move_Moved, f2) == 32, "layout");
_Static_assert(sizeof(struct S_particle_move_Moved) == 36, "layout");
#endif
struct S_gpu_Gpu { void * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Gpu) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Gpu, f0) == 0, "layout");
struct S_gpu_draw_TextureDesc { tn_arr * f9; tn_str * f10; int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; };
_Static_assert((sizeof(struct S_gpu_draw_TextureDesc) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f9) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f10) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f1) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f8) == 48, "layout");
#else
struct S_gpu_draw_TextureDesc { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; tn_arr * f9; tn_str * f10; };
#endif
struct S_particle_pool_Pool { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f19; S_vectors_Vec f20; S_vectors_Vec f21; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_particle_pool_Pool) + 7) / 8 == 23, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f15) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f16) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f17) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f18) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f19) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f20) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f21) == 172, "layout");
struct S_particle_pool_PoolWish { void * f5; int64_t f7; int32_t f0; int32_t f6; uint8_t f1; uint8_t f2; uint8_t f3; uint8_t f4; };
_Static_assert((sizeof(struct S_particle_pool_PoolWish) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f5) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f7) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f6) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f2) == 25, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f3) == 26, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f4) == 27, "layout");
#else
struct S_particle_pool_PoolWish { int64_t f7; int32_t f0; void * f5; int32_t f6; uint8_t f1; uint8_t f2; uint8_t f3; uint8_t f4; };
#endif
struct S_fx_arena_Arena { tn_arr * f0; void * f1; S_particle_pool_Pool * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_arena_Arena) + 7) / 8 == 23, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f15) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f16) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f17) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f18) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f19) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f20) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f21) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_Arena, f22) == 176, "layout");
struct S_fx_arena_ArenaWish { void * f3; void * f4; int32_t f0; int32_t f5; int32_t f6; uint8_t f1; uint8_t f2; };
_Static_assert((sizeof(struct S_fx_arena_ArenaWish) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_ArenaWish, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_ArenaWish, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_ArenaWish, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_ArenaWish, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_ArenaWish, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_ArenaWish, f1) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_arena_ArenaWish, f2) == 29, "layout");
#else
struct S_fx_arena_ArenaWish { int32_t f0; void * f3; void * f4; int32_t f5; int32_t f6; uint8_t f1; uint8_t f2; };
#endif
struct S_fx_emitter_EmitterKernels { void * f0; void * f1; void * f2; int32_t f3; int32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_emitter_EmitterKernels) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_EmitterKernels, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_EmitterKernels, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_EmitterKernels, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_EmitterKernels, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_EmitterKernels, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_EmitterKernels, f5) == 32, "layout");
struct S_fx_emitter_Emitter { tn_arr * f0; void * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f20; tn_arr * f22; tn_arr * f23; int64_t f26; tn_arr * f27; tn_arr * f28; int32_t f24; int32_t f25; uint8_t f19; uint8_t f21; };
_Static_assert((sizeof(struct S_fx_emitter_Emitter) + 7) / 8 == 27, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f15) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f16) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f17) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f18) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f20) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f22) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f23) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f26) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f27) == 184, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f28) == 192, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f24) == 200, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f25) == 204, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f19) == 208, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_emitter_Emitter, f21) == 209, "layout");
#else
struct S_fx_emitter_Emitter { int64_t f26; tn_arr * f0; void * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f20; tn_arr * f22; tn_arr * f23; int32_t f24; int32_t f25; tn_arr * f27; tn_arr * f28; uint8_t f19; uint8_t f21; };
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern void * x_memcpy(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcpy");
#define x_fdg_c_offset fdg_c_offset
#define NEMI_FLEDGE_PART
#include "../gpu.c"
#define x_cbrtf cbrtf
#define x_fdg_math_sin2f fdg_math_sin2f
#define x_fdg_math_cos2f fdg_math_cos2f
static inline int32_t f_fx_backend_of(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline uint8_t f_fx_backend_is_gpu(int32_t v0);
static tn_str * f_fx_backend_text(int32_t v0);
static tn_str * f_fx_arena_error(int32_t v0);
static void * f_fx_arena_of(void * v0, void * v1, int32_t v2, uint8_t v3, uint8_t v4, void * v5, void * v6, int32_t v7, int32_t v8, tn_arr * v9, tn_arr * v10);
static tn_str * f_fx_emitter_status(int32_t v0);
static inline int64_t f_fx_emitter_needs(int64_t v0, uint8_t v1, uint8_t v2, uint8_t v3);
static void * f_fx_emitter_of(void * v0, void * v1, void * v2, void * v3, void * v4, int32_t v5, int32_t v6, int32_t v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_row_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4);
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_float_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f__make_words(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline float f_number_gpu(int64_t v0);
static inline int64_t f_address_gpu(void * v0);
static void * f_nothing_gpu(void);
static void * f_pointer_gpu(int64_t v0);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1);
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_buffer_at(S_gpu_Gpu * v0, int32_t v1, void * v2, int64_t v3, int32_t v4, tn_str * v5);
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1);
static void f_update_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4);
static inline uint8_t f_update_storage_at(S_gpu_Gpu * v0, int32_t v1, void * v2, int64_t v3, int64_t v4);
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3);
static void f_destroy_compute(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_begin_compute(S_gpu_Gpu * v0, int32_t v1);
static void f_compute_buffer(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline uint8_t f_compute_image(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_words(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f_dispatch_gpu(S_gpu_Gpu * v0, int64_t v1, int64_t v2);
static void f_end_compute(S_gpu_Gpu * v0);
static inline int64_t f_read_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_ready_gpu(S_gpu_Gpu * v0, int64_t v1);
static inline uint8_t f_take_into(S_gpu_Gpu * v0, int64_t v1, tn_arr * v2);
static void f_drop_gpu(S_gpu_Gpu * v0, int64_t v1);
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0);
static inline int64_t f_frame_gpu(S_gpu_Gpu * v0);
static inline int64_t f_fence_gpu(S_gpu_Gpu * v0);
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0);
static inline uint8_t f_can_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_can_with(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline S_mat4 f_same_model_draft(void);
static inline S_mat4 f_inverse_model_draft(S_mat4 v0);
static inline S_vectors_Vec f___vectors(S_vectors_Vec v0, S_vectors_Vec v1);
static inline S_vectors_Vec f___vectors_n(S_vectors_Vec v0, S_vectors_Vec v1);
static inline S_vectors_Vec f___vectors_n_2(S_vectors_Vec v0, float v1);
static inline S_vectors_Vec f_vec_vectors(float v0, float v1, float v2);
static inline S_vectors_Vec f_up_vectors(float v0);
static inline float f_dot_vectors(S_vectors_Vec v0, S_vectors_Vec v1);
static inline S_vectors_Vec f_cross_vectors(S_vectors_Vec v0, S_vectors_Vec v1);
static inline S_vectors_Vec f_unit_vectors(S_vectors_Vec v0);
static S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_texture(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2);
static inline int32_t f_create_texture_at(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, void * v2, int64_t v3);
static tn_arr * f__texture_cells(S_gpu_draw_TextureDesc * v0, int64_t v1);
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1);
static void f_update_rows(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, void * v4, int32_t v5);
static inline uint8_t f_update_rows_checked(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, void * v4, int32_t v5);
static inline uint8_t f_copy_to_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int64_t v6, uint8_t v7, int32_t v8);
static void f_set_pipeline(S_gpu_Gpu * v0, int32_t v1);
static void f_set_vertices(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static void f_set_indices(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static void f_set_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_set_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2);
static void f_draw_indexed(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_draw_gpu(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static inline uint8_t f__is_share_emitter_files(float v0);
static inline uint8_t f__within_emitter_files(float v0, float v1, float v2);
static inline uint8_t f_is_births_emitter_files(int32_t v0, float v1, float v2, float v3, float v4, float v5, float v6);
static inline uint8_t f__is_finite_emitter_files(float v0, float v1, float v2);
static inline uint8_t f_is_distance(float v0, float v1, float v2);
static inline float f_share_at_emitter_files(float v0, float v1, float v2, uint8_t v3, float v4);
static inline float f_cbrtf_gpu_particles(float v0);
static inline uint8_t f_is_births_gpu_particles(S_gpu_particles_GpuBirths v0);
static inline S_gpu_particles__Chance f__chance_gpu_particles(int32_t v0);
static inline uint8_t f__is_finite_gpu_particles(S_vectors_Vec v0);
static inline S_gpu_particles__Due f__due_gpu_particles(double v0);
static inline int32_t f_births(tn_arr * v0, tn_arr * v1, float v2, S_vectors_Vec v3, S_vectors_Vec v4, float v5, tn_arr * v6);
static inline int32_t f__born_gpu_particles(S_gpu_particles_GpuBirths v0, int32_t v1, int32_t v2, double v3, int32_t v4, S_vectors_Vec v5, S_vectors_Vec v6, S_vectors_Vec v7, tn_arr * v8);
static inline S_vec4 f__four_gpu_particles(tn_arr * v0, int32_t v1);
static void f__keep_gpu_particles(tn_arr * v0, int32_t v1, S_vec4 v2);
static inline int32_t f_step_gpu_particles(tn_arr * v0, tn_arr * v1, float v2, float v3, S_vec4 v4, S_vec4 v5, tn_arr * v6);
static inline int32_t f_drawn_gpu_particles(tn_arr * v0, tn_arr * v1, S_vectors_Vec v2, S_vectors_Vec v3, tn_arr * v4, tn_arr * v5);
static inline float f__left_gpu_particles(S_vec4 v0, S_vec4 v1);
static void f__put_gpu_particles(S_vec4 v0, float v1, int32_t v2, int32_t v3, tn_arr * v4, tn_arr * v5);
static inline int32_t f__far_first(tn_arr * v0, tn_arr * v1, S_vectors_Vec v2, S_vectors_Vec v3, tn_arr * v4, tn_arr * v5);
static inline int32_t f_make_order(S_gpu_Gpu * v0, tn_arr * v1, int64_t v2, uint8_t v3, void * v4, int32_t v5);
static inline int32_t f__make_frames(S_gpu_Gpu * v0, tn_arr * v1, uint8_t v2);
static void f_drop_order(S_gpu_Gpu * v0, tn_arr * v1);
static inline int64_t f_order_bytes(tn_arr * v0);
static inline int32_t f__frame_particle_draw(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f__fits_particle_draw(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_is_made(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f__finish_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, int32_t v3);
static inline int32_t f_pack_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f__is_finite_particle_draw(S_vectors_Vec v0);
static inline int32_t f_sort_far_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, S_vectors_Vec v3, S_vectors_Vec v4);
static inline int32_t f__sort_pass(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, int32_t v5, int64_t v6, int64_t v7, int64_t v8);
static inline uint8_t f__within_particle_draw(float v0, float v1, float v2);
static inline uint8_t f_is_look(tn_arr * v0);
static inline uint8_t f_needs_names(tn_arr * v0);
static tn_arr * f__spots_particle_draw(tn_arr * v0, tn_arr * v1, uint8_t v2);
static inline S_vec4 f__column_particle_draw(tn_arr * v0, int32_t v1);
static tn_arr * f__crystals(tn_arr * v0, tn_arr * v1, uint8_t v2);
static inline uint8_t f_show_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, int32_t v7);
static void f__copy_particle_pool(void * v0, void * v1, int64_t v2);
static void * f__word_particle_pool(tn_arr * v0, int64_t v1);
static void * f__number_particle_pool(tn_arr * v0, int64_t v1);
static inline int32_t f_rows_of_particle_pool(int64_t v0);
static inline int64_t f_bytes_particle_pool(tn_arr * v0);
static inline uint8_t f__is_finite_particle_pool(S_vec4 v0);
static inline uint8_t f__is_seed(S_vec4 v0, S_vec4 v1);
static inline uint8_t f__fail_particle_pool(S_particle_pool_Pool * v0, int32_t v1);
static inline int64_t f__born_particle_pool(S_particle_pool_Pool * v0);
static inline int32_t f_refusal_particle_pool(S_gpu_Gpu * v0, int64_t v1, uint8_t v2, uint8_t v3);
static S_particle_pool_Pool * f_pool_particle_pool(S_gpu_Gpu * v0, S_particle_pool_PoolWish * v1, void * v2, uint8_t v3);
static void f__put_particle_pool(S_particle_pool_Pool * v0, int32_t v1, S_vec4 v2, S_vec4 v3);
static inline uint8_t f__plant_particle_pool(S_particle_pool_Pool * v0, void * v1);
static inline uint8_t f__allocate_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1, S_particle_pool_PoolWish * v2);
static void f_close_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1);
static inline uint8_t f_write_particle_pool(S_particle_pool_Pool * v0, int32_t v1, S_vec4 v2, S_vec4 v3);
static void f__forget_particle_pool(S_particle_pool_Pool * v0, int32_t v1);
static inline uint8_t f_flush_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1);
static void f__sort_particle_pool(tn_arr * v0, int32_t v1);
static void f__sink_particle_pool(tn_arr * v0, int32_t v1, int32_t v2);
static inline uint8_t f__send_names(S_gpu_Gpu * v0, S_particle_pool_Pool * v1, tn_arr * v2, int32_t v3);
static inline uint8_t f__is_share_particle_pool(float v0);
static inline uint8_t f__finite_particle_pool(float v0);
static inline uint8_t f_step_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1);
static inline uint8_t f__step_twin(S_gpu_Gpu * v0, S_particle_pool_Pool * v1);
static inline uint8_t f_pack_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1);
static inline int64_t f_emit_particle_pool(S_particle_pool_Pool * v0, S_vec4 v1, S_vec4 v2);
static inline int64_t f__refuse_particle_pool(S_particle_pool_Pool * v0);
static inline uint8_t f__release_particle_pool(S_particle_pool_Pool * v0, int32_t v1);
static inline uint8_t f_kill_particle_pool(S_particle_pool_Pool * v0, int64_t v1, int64_t v2);
static inline uint8_t f_step_slots(S_gpu_Gpu * v0, S_particle_pool_Pool * v1);
static void f__bring_fx_arena(void * v0, void * v1, int64_t v2);
static void * f__float_at_fx_arena(tn_arr * v0, int64_t v1);
static void * f__long_at_fx_arena(tn_arr * v0, int64_t v1);
static void * f__word_at_fx_arena(tn_arr * v0, int64_t v1);
static tn_str * f_error_text_fx_arena(int32_t v0);
static inline int64_t f__ask_fx_arena(S_fx_arena_Arena * v0, int32_t v1, int64_t v2, int64_t v3);
static inline uint8_t f__is_sound_fx_arena(S_fx_arena_ArenaWish * v0, tn_arr * v1);
static S_fx_arena_Arena * f_arena(S_gpu_Gpu * v0, void * v1, S_fx_arena_ArenaWish * v2, tn_arr * v3, tn_arr * v4);
static S_particle_pool_Pool * f__no_pool(S_particle_pool_PoolWish * v0);
static inline int32_t f__find_fx_arena(S_fx_arena_Arena * v0, int64_t v1);
static inline uint8_t f_add_fx_arena(S_fx_arena_Arena * v0, tn_arr * v1);
static void f__room_fx_arena(S_fx_arena_Arena * v0, int32_t v1);
static inline uint8_t f_move_fx_arena(S_fx_arena_Arena * v0, int64_t v1, tn_arr * v2);
static inline uint8_t f__lives_fx_arena(S_fx_arena_Arena * v0, int32_t v1, int32_t v2);
static inline int32_t f__count_fx_arena(S_fx_arena_Arena * v0, int32_t v1);
static inline uint8_t f_take_out_fx_arena(S_gpu_Gpu * v0, S_fx_arena_Arena * v1, int64_t v2, uint8_t v3);
static inline uint8_t f__fail_fx_arena(S_fx_arena_Arena * v0, int32_t v1);
static inline uint8_t f_update_fx_arena(S_gpu_Gpu * v0, S_fx_arena_Arena * v1, tn_arr * v2, int32_t v3);
static inline uint8_t f__bear_fx_arena(S_fx_arena_Arena * v0, int32_t v1, float v2, float v3, int32_t v4, S_vectors_Vec v5);
static inline uint8_t f__no_tints(S_fx_arena_Arena * v0);
static inline uint8_t f_prepare_fx_arena(S_gpu_Gpu * v0, S_fx_arena_Arena * v1);
static void f__paint_fx_arena(S_fx_arena_Arena * v0);
static inline int64_t f__later_fx_arena(int64_t v0, int64_t v1);
static inline uint8_t f_show_fx_arena(S_gpu_Gpu * v0, S_fx_arena_Arena * v1, tn_arr * v2);
static inline uint8_t f__tell_look_fx_arena(S_fx_arena_Arena * v0, int32_t v1);
static inline uint8_t f__tell_flow_fx_arena(S_fx_arena_Arena * v0, int32_t v1);
static inline int32_t f__of_fx_arena(S_fx_arena_Arena * v0, int64_t v1, int32_t v2);
static inline uint8_t f__set_look_fx_arena(S_fx_arena_Arena * v0, int64_t v1, int64_t v2, tn_arr * v3);
static inline uint8_t f__set_flow_fx_arena(S_fx_arena_Arena * v0, int64_t v1, int64_t v2, tn_arr * v3);
static void f_close_fx_arena(S_gpu_Gpu * v0, S_fx_arena_Arena * v1);
static tn_arr * f__floats_fx_arena(void * v0, int32_t v1);
static inline int64_t f_operate_fx_arena(S_fx_arena_Arena * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5);
static void f__make_texels(S_fx_arena_Arena * v0);
static tn_arr * f__row_fx_arena(void * v0);
static void f__make_room_fx_arena(S_fx_arena_Arena * v0, void * v1);
static inline uint8_t f__add_at_fx_arena(S_fx_arena_Arena * v0, void * v1);
static inline int64_t f__work_fx_arena(S_fx_arena_Arena * v0, uint8_t v1, S_gpu_Gpu * v2, int64_t v3, int64_t v4, void * v5);
static inline int32_t f_choose_fx_backend(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int64_t v3);
static inline uint8_t f_is_gpu(int32_t v0);
static tn_str * f_text_fx_backend(int32_t v0);
static inline float f_quality_share(int32_t v0);
static inline uint8_t f_is_finite_fx_backend(S_vectors_Vec v0);
static inline float f_distance_fx_backend(S_vectors_Vec v0, S_vectors_Vec v1);
static inline uint8_t f_is_tint(tn_arr * v0);
static inline uint8_t f_is_plain_fx_backend(tn_arr * v0, int32_t v1);
static tn_arr * f_tinted(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_is_flow(tn_arr * v0);
static inline S_gpu_particles_GpuBirths f_with_flow(S_gpu_particles_GpuBirths v0, tn_arr * v1);
static inline S_gpu_particles_GpuBirths f_births_at(tn_arr * v0, int32_t v1);
static inline S_gpu_particles_GpuBirthRun f_first_run(S_gpu_particles_GpuBirths v0);
static void f__bring_fx_emitter(void * v0, void * v1, int64_t v2);
static void * f__float_at_fx_emitter(tn_arr * v0, int64_t v1);
static void * f__long_at_fx_emitter(tn_arr * v0, int64_t v1);
static void * f__word_at_fx_emitter(tn_arr * v0, int64_t v1);
static tn_str * f_status_text(int32_t v0);
static inline int64_t f__ask_fx_emitter(S_fx_emitter_Emitter * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_needs_of(int64_t v0, uint8_t v1, uint8_t v2, uint8_t v3);
static S_fx_emitter_Emitter * f_emitter_fx_emitter(S_gpu_Gpu * v0, void * v1, S_fx_emitter_EmitterKernels * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static inline int64_t f__play_fx_emitter(S_fx_emitter_Emitter * v0);
static inline uint8_t f__start_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, S_fx_emitter_EmitterKernels * v2, uint8_t v3);
static inline uint8_t f__holds_fx_emitter(S_fx_emitter_Emitter * v0);
static inline uint8_t f__has_slots(S_fx_emitter_Emitter * v0);
static inline uint8_t f__halt(S_fx_emitter_Emitter * v0, int32_t v1);
static inline uint8_t f__turn_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, int32_t v2);
static inline S_vectors_Vec f__vec_fx_emitter(tn_arr * v0, int32_t v1);
static inline int64_t f__emit_fx_emitter(S_fx_emitter_Emitter * v0, S_vec4 v1, S_vec4 v2);
static inline uint8_t f_update_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, float v2, int32_t v3);
static void f__look_from(S_particle_pool_Pool * v0, tn_arr * v1);
static inline uint8_t f__bear_fx_emitter(S_fx_emitter_Emitter * v0, float v1, float v2);
static inline uint8_t f_see_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, tn_arr * v2);
static void f_go_to(S_fx_emitter_Emitter * v0, S_vectors_Vec v1);
static inline uint8_t f_show_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, tn_arr * v2);
static void f__keep_hit(S_fx_emitter_Emitter * v0, int64_t v1, int64_t v2, float v3, float v4, float v5);
static void f__ask_hits(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1);
static void f_poll_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1);
static inline int32_t f_next_hit(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1);
static void f__forget_hits(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1);
static void f__tell_flow_fx_emitter(S_fx_emitter_Emitter * v0);
static inline uint8_t f__set_flow_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, int64_t v2, int64_t v3, tn_arr * v4);
static inline uint8_t f__set_look_fx_emitter(S_fx_emitter_Emitter * v0, int64_t v1, int64_t v2, tn_arr * v3);
static void f__free_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1);
static inline uint8_t f_collect_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1);
static void f__end_effect(S_fx_emitter_Emitter * v0, uint8_t v1);
static void f_close_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, uint8_t v2);
static tn_arr * f__floats_fx_emitter(void * v0, int32_t v1);
static inline int64_t f_operate_fx_emitter(S_fx_emitter_Emitter * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5);
static inline int64_t f__work_fx_emitter(S_fx_emitter_Emitter * v0, uint8_t v1, S_gpu_Gpu * v2, int64_t v3, int64_t v4, void * v5);
static inline float f_sin2f(float v0);
static inline float f_cos2f(float v0);
static void * f__of_gpu_list(void * v0);
static inline int64_t f__get_gpu_list(void * v0, int32_t v1);
static void f__set_gpu_list(void * v0, int32_t v1, int64_t v2);
static void f__fill_floats(int64_t v0, tn_arr * v1, int64_t v2);
static inline uint8_t f__open_gpu_list(void * v0, int64_t v1, int32_t v2);
static void f__write_gpu_list(void * v0, int64_t v1, int32_t v2, int64_t v3, int64_t v4, int64_t v5);
static inline uint8_t f_set_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_act_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_texture_gpu_list(void * v0, int32_t v1, int32_t v2);
static inline uint8_t f_floats_gpu_list(void * v0, int32_t v1, tn_arr * v2);
static inline int64_t f__uniforms_gpu_list(void * v0, int32_t v1, int64_t v2);
static inline int32_t f_following(int32_t v0);
static inline S_fx_world_Sides f_sides_fx_world(S_vectors_Vec v0);
static inline uint8_t f_is_live(S_vec4 v0, S_vec4 v1);
static inline S_particle_move_Moved f_moved_particle_move(S_vec4 v0, S_vec4 v1, float v2, float v3, S_vec4 v4, S_vec4 v5);
static inline float f_life_left(S_vec4 v0, S_vec4 v1);
static inline int64_t f_shader_x_bcu_float(float v0);
static inline S_vec3 f_shader_swz_vec4_xyz(S_vec4 v0);
static inline S_vec4 f_shader_sub_vec4_vec4(S_vec4 v0, S_vec4 v1);
static inline S_vec4 f_shader_new_vec4_vec3_float(S_vec3 v0, float v1);
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3);
static inline S_vec4 f_shader_new_vec4_float(float v0);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_mat4 f_shader_new_mat4_vec4_vec4_vec4_vec4(S_vec4 v0, S_vec4 v1, S_vec4 v2, S_vec4 v3);
static inline S_mat4 f_shader_new_mat4_float(float v0);
static inline S_vec4 f_shader_neg_vec4(S_vec4 v0);
static inline S_vec4 f_shader_mul_vec4_vec4(S_vec4 v0, S_vec4 v1);
static inline S_vec4 f_shader_mul_vec4_float(S_vec4 v0, float v1);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline S_vec4 f_shader_mul_mat4_vec4(S_mat4 v0, S_vec4 v1);
static inline S_mat4 f_shader_mul_mat4_mat4(S_mat4 v0, S_mat4 v1);
static inline float f_shader_fn_clamp_float_float_float(float v0, float v1, float v2);
static inline int64_t f_shader_cvt_u32_int(int32_t v0);
static inline int64_t f_shader_cvt_u32_i64(tn_i128 v0);
static inline float f_shader_at_vec4(S_vec4 v0, int32_t v1);
static inline S_vec4 f_shader_at_mat4(S_mat4 v0, int32_t v1);
static inline S_vec4 f_shader_add_vec4_vec4(S_vec4 v0, S_vec4 v1);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline int64_t f_fx_arena_of_lambda(void * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5);
static inline int64_t f_fx_emitter_of_lambda(void * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5);
struct c_mesh_reduce_893 { S_gpu_particles__Turn * p_67; float *o_67; };
static void w_mesh_reduce_799(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_893 *c = c_;
S_gpu_particles__Turn * p_67 = c->p_67; float *o_67 = c->o_67;
S_gpu_particles__Turn v9;
for (int64_t i_67 = lo; i_67 < hi; i_67++) {
v9 = p_67[i_67];
float t_68 = v9.f0;
o_67[i_67] = t_68;
}
}
static inline int32_t f_fx_backend_of(void * v0, int32_t v1, int64_t v2, int64_t v3) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int32_t t_2 = f_choose_fx_backend(t_1, v1, v2, v3);
return t_2;
}
static inline uint8_t f_fx_backend_is_gpu(int32_t v0) {
uint8_t t_1 = f_is_gpu(v0);
return t_1;
}
static tn_str * f_fx_backend_text(int32_t v0) {
tn_str * t_1 = f_text_fx_backend(v0);
return t_1;
}
static tn_str * f_fx_arena_error(int32_t v0) {
tn_str * t_1 = f_error_text_fx_arena(v0);
return t_1;
}
static void * f_fx_arena_of(void * v0, void * v1, int32_t v2, uint8_t v3, uint8_t v4, void * v5, void * v6, int32_t v7, int32_t v8, tn_arr * v9, tn_arr * v10) {
S_fx_arena_Arena * v11;
uint8_t v12;
void * v13;
int64_t v14;
int64_t v15;
void * v16;
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
S_fx_arena_ArenaWish * t_2 = tn_alloc(sizeof(S_fx_arena_ArenaWish));
t_2->f0 = v2;
t_2->f1 = v3;
t_2->f2 = v4;
t_2->f3 = v5;
t_2->f4 = v6;
t_2->f5 = v7;
t_2->f6 = v8;
S_fx_arena_Arena * t_3 = f_arena(t_1, v1, t_2, v9, v10);
v11 = t_3;
#if __SIZEOF_POINTER__ == 8
void * t_4 = tn_alloc(16);
#else
void * t_4 = tn_alloc(12);
#endif
*(void **)t_4 = (void *)f_fx_arena_of_lambda;
*(S_fx_arena_Arena * *)((char *)t_4 + 8) = v11;
return t_4;
}
static tn_str * f_fx_emitter_status(int32_t v0) {
tn_str * t_1 = f_status_text(v0);
return t_1;
}
static inline int64_t f_fx_emitter_needs(int64_t v0, uint8_t v1, uint8_t v2, uint8_t v3) {
int64_t t_1 = f_needs_of(v0, v1, v2, v3);
return t_1;
}
static void * f_fx_emitter_of(void * v0, void * v1, void * v2, void * v3, void * v4, int32_t v5, int32_t v6, int32_t v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11) {
S_fx_emitter_EmitterKernels * v12;
S_fx_emitter_Emitter * v13;
uint8_t v14;
void * v15;
int64_t v16;
int64_t v17;
void * v18;
S_fx_emitter_EmitterKernels * t_1 = tn_alloc(sizeof(S_fx_emitter_EmitterKernels));
t_1->f0 = v2;
t_1->f1 = v3;
t_1->f2 = v4;
t_1->f3 = v5;
t_1->f4 = v6;
t_1->f5 = v7;
v12 = t_1;
S_gpu_Gpu * t_2 = tn_alloc(sizeof(S_gpu_Gpu));
t_2->f0 = v0;
S_fx_emitter_Emitter * t_3 = f_emitter_fx_emitter(t_2, v1, v12, v8, v9, v10, v11);
v13 = t_3;
#if __SIZEOF_POINTER__ == 8
void * t_4 = tn_alloc(16);
#else
void * t_4 = tn_alloc(12);
#endif
*(void **)t_4 = (void *)f_fx_emitter_of_lambda;
*(S_fx_emitter_Emitter * *)((char *)t_4 + 8) = v13;
return t_4;
}
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_row_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4) { return x_nemi_gpu_row(v0, v1, v2, v3, v4->p); }
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_float_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f__make_words(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline float f_number_gpu(int64_t v0) { return x_nemi_gpu_float(v0); }
static inline int64_t f_address_gpu(void * v0) { return x_nemi_gpu_address(v0); }
static inline void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
static inline void * f_pointer_gpu(int64_t v0) { return x_nemi_gpu_pointer(v0); }
static inline int64_t f_yes_gpu(uint8_t v0) {
int64_t t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
t_1 = INT64_C(1);
break;
}
default: {
t_1 = INT64_C(0);
break;
}
}
return t_1;
}
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1) {
return ((v0 & INT64_C(4294967295)) | ((int64_t)((uint64_t)v1 << (32 & 63))));
}
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 5167, 92073361553);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_3->p)[2] = v2;
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 0, INT64_C(0), t_3, t_4, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361553, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline int32_t f_create_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4) {
int64_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v2->len;
v5 = (INT64_C(4) * ((int64_t)((int64_t)t_2)));
void * t_3 = v0->f0;
tn_arr * t_4 = tn_del_arr_new(0, 3, 8, 5167, 92073361563);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_4->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_4->p)[2] = v5;
int64_t t_5 = f__make_words(t_3, 0, INT64_C(0), t_4, v2, v5, v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361563, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline int32_t f_create_buffer_at(S_gpu_Gpu * v0, int32_t v1, void * v2, int64_t v3, int32_t v4, tn_str * v5) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 5167, 92073361572);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v4));
((int64_t *)t_3->p)[2] = v3;
int64_t t_4 = f_make_gpu(t_2, 0, INT64_C(0), t_3, v2, v3, v5);
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 92073361572, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
tn_release(mark); tn_del_out(dr_1); return t_5;
}
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 5, ((int64_t)v1), INT64_C(0));
}
static void f_update_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4) {
int32_t t_1 = v2->len;
int64_t t_2 = ((int64_t)((int64_t)t_1));
if (__builtin_expect(!(v3 <= t_2), 0)) tn_assert_cmp(92073361586, tn_str_int(v3), tn_str_int(t_2));
void * t_3 = v0->f0;
int64_t t_4 = f__words_gpu(t_3, 1, ((int64_t)v1), v4, v2, (INT64_C(4) * v3));
}
static inline uint8_t f_update_storage_at(S_gpu_Gpu * v0, int32_t v1, void * v2, int64_t v3, int64_t v4) {
void * t_1 = v0->f0;
int64_t t_2 = f_data_at(t_1, 3, ((int64_t)v1), v4, v2, v3);
return (t_2 != INT64_C(0));
}
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_address_gpu(v1);
tn_arr * t_4 = tn_del_arr_new(0, 1, 8, 5167, 92073361656);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v2));
void * t_5 = f_nothing_gpu();
int64_t t_6 = f_make_gpu(t_2, 9, t_3, t_4, t_5, INT64_C(0), v3);
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 92073361656, t_6, 4);
int32_t t_7 = ((int32_t)t_6);
tn_release(mark); tn_del_out(dr_1); return t_7;
}
static void f_destroy_compute(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 11, ((int64_t)v1), INT64_C(0));
}
static inline uint8_t f_begin_compute(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 12, ((int64_t)v1), INT64_C(0));
return (t_2 != INT64_C(0));
}
static void f_compute_buffer(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 13, ((int64_t)v1), ((int64_t)v2));
}
static void f_compute_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 15, ((int64_t)v1), ((int64_t)v2));
}
static inline uint8_t f_compute_image(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 16, ((int64_t)v1), ((int64_t)v2));
return (t_2 != INT64_C(0));
}
static void f_compute_words(S_gpu_Gpu * v0, tn_arr * v1) {
void * t_1 = v0->f0;
int32_t t_2 = v1->len;
int64_t t_3 = f_word_uniforms(t_1, 17, 0, v1, (INT64_C(4) * ((int64_t)((int64_t)t_2))));
}
static inline uint8_t f_dispatch_gpu(S_gpu_Gpu * v0, int64_t v1, int64_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 18, v1, v2);
return (t_2 != INT64_C(0));
}
static void f_end_compute(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 20, INT64_C(0), INT64_C(0));
}
static inline int64_t f_read_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int64_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v1), v3);
int64_t t_3 = f_ask_gpu(t_1, 24, t_2, v2);
return t_3;
}
static inline int64_t f_ready_gpu(S_gpu_Gpu * v0, int64_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 32, v1, INT64_C(0));
return t_2;
}
static inline uint8_t f_take_into(S_gpu_Gpu * v0, int64_t v1, tn_arr * v2) {
int64_t v3;
uint8_t v4;
int32_t t_1 = v2->len;
v3 = (INT64_C(4) * ((int64_t)((int64_t)t_1)));
int64_t t_2 = f_ready_gpu(v0, v1);
v4 = (t_2 >= v3);
void * t_3 = v0->f0;
int64_t t_4;
uint8_t t_5 = v4;
switch (t_5) {
case INT64_C(1):
{
t_4 = v3;
break;
}
default: {
t_4 = INT64_C(0);
break;
}
}
int64_t t_6 = f__words_gpu(t_3, 33, v1, INT64_C(0), v2, t_4);
return v4;
}
static void f_drop_gpu(S_gpu_Gpu * v0, int64_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 33, v1, INT64_C(0));
}
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(0), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline int64_t f_frame_gpu(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(1), INT64_C(0));
return t_2;
}
static inline int64_t f_fence_gpu(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(3), INT64_C(0));
return t_2;
}
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(6), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_can_gpu(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 38, ((int64_t)v1), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_can_with(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v2), ((int64_t)v3));
int64_t t_3 = f_ask_gpu(t_1, 38, ((int64_t)v1), t_2);
return (t_3 != INT64_C(0));
}
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 39, ((int64_t)v1), INT64_C(0));
return t_2;
}
static inline S_mat4 f_same_model_draft(void) {
S_mat4 t_1 = f_shader_new_mat4_float((1.0f));
return t_1;
}
static inline S_mat4 f_inverse_model_draft(S_mat4 v0) {
S_vec4 v1;
S_vec4 v2;
S_vec4 v3;
S_vec4 v4;
S_vec4 v5;
S_vec4 v6;
S_vec4 v7;
S_vec4 v8;
S_vec4 v9;
S_vec4 v10;
S_vec4 v11;
S_vec4 v12;
S_vec4 v13;
S_vec4 v14;
S_vec4 v15;
S_vec4 v16;
S_vec4 v17;
S_vec4 v18;
S_vec4 v19;
S_vec4 v20;
float v21;
float v22;
S_vec4 t_1 = v0.f0;
v1 = t_1;
S_vec4 t_2 = v0.f1;
v2 = t_2;
S_vec4 t_3 = v0.f2;
v3 = t_3;
S_vec4 t_4 = v0.f3;
v4 = t_4;
float t_5 = v2.f0;
float t_6 = v1.f0;
float t_7 = v1.f0;
float t_8 = v1.f0;
S_vec4 t_9 = f_shader_new_vec4_float_float_float_float(t_5, (- t_6), t_7, (- t_8));
v5 = t_9;
float t_10 = v2.f1;
float t_11 = v1.f1;
float t_12 = v1.f1;
float t_13 = v1.f1;
S_vec4 t_14 = f_shader_new_vec4_float_float_float_float(t_10, (- t_11), t_12, (- t_13));
v6 = t_14;
float t_15 = v2.f2;
float t_16 = v1.f2;
float t_17 = v1.f2;
float t_18 = v1.f2;
S_vec4 t_19 = f_shader_new_vec4_float_float_float_float(t_15, (- t_16), t_17, (- t_18));
v7 = t_19;
float t_20 = v2.f3;
float t_21 = v1.f3;
float t_22 = v1.f3;
float t_23 = v1.f3;
S_vec4 t_24 = f_shader_new_vec4_float_float_float_float(t_20, (- t_21), t_22, (- t_23));
v8 = t_24;
float t_25 = v3.f0;
float t_26 = v3.f0;
float t_27 = v2.f0;
float t_28 = v2.f0;
S_vec4 t_29 = f_shader_new_vec4_float_float_float_float(t_25, t_26, t_27, t_28);
v9 = t_29;
float t_30 = v3.f1;
float t_31 = v3.f1;
float t_32 = v2.f1;
float t_33 = v2.f1;
S_vec4 t_34 = f_shader_new_vec4_float_float_float_float(t_30, t_31, t_32, t_33);
v10 = t_34;
float t_35 = v3.f2;
float t_36 = v3.f2;
float t_37 = v2.f2;
float t_38 = v2.f2;
S_vec4 t_39 = f_shader_new_vec4_float_float_float_float(t_35, t_36, t_37, t_38);
v11 = t_39;
float t_40 = v3.f3;
float t_41 = v3.f3;
float t_42 = v2.f3;
float t_43 = v2.f3;
S_vec4 t_44 = f_shader_new_vec4_float_float_float_float(t_40, t_41, t_42, t_43);
v12 = t_44;
float t_45 = v4.f0;
float t_46 = v4.f0;
float t_47 = v4.f0;
float t_48 = v3.f0;
S_vec4 t_49 = f_shader_new_vec4_float_float_float_float(t_45, t_46, t_47, t_48);
v13 = t_49;
float t_50 = v4.f1;
float t_51 = v4.f1;
float t_52 = v4.f1;
float t_53 = v3.f1;
S_vec4 t_54 = f_shader_new_vec4_float_float_float_float(t_50, t_51, t_52, t_53);
v14 = t_54;
float t_55 = v4.f2;
float t_56 = v4.f2;
float t_57 = v4.f2;
float t_58 = v3.f2;
S_vec4 t_59 = f_shader_new_vec4_float_float_float_float(t_55, t_56, t_57, t_58);
v15 = t_59;
float t_60 = v4.f3;
float t_61 = v4.f3;
float t_62 = v4.f3;
float t_63 = v3.f3;
S_vec4 t_64 = f_shader_new_vec4_float_float_float_float(t_60, t_61, t_62, t_63);
v16 = t_64;
S_vec4 t_65 = f_shader_mul_vec4_vec4(v6, v11);
S_vec4 t_66 = f_shader_mul_vec4_vec4(t_65, v16);
S_vec4 t_67 = f_shader_mul_vec4_vec4(v6, v12);
S_vec4 t_68 = f_shader_mul_vec4_vec4(t_67, v15);
S_vec4 t_69 = f_shader_sub_vec4_vec4(t_66, t_68);
S_vec4 t_70 = f_shader_mul_vec4_vec4(v10, v7);
S_vec4 t_71 = f_shader_mul_vec4_vec4(t_70, v16);
S_vec4 t_72 = f_shader_sub_vec4_vec4(t_69, t_71);
S_vec4 t_73 = f_shader_mul_vec4_vec4(v10, v8);
S_vec4 t_74 = f_shader_mul_vec4_vec4(t_73, v15);
S_vec4 t_75 = f_shader_add_vec4_vec4(t_72, t_74);
S_vec4 t_76 = f_shader_mul_vec4_vec4(v14, v7);
S_vec4 t_77 = f_shader_mul_vec4_vec4(t_76, v12);
S_vec4 t_78 = f_shader_add_vec4_vec4(t_75, t_77);
S_vec4 t_79 = f_shader_mul_vec4_vec4(v14, v8);
S_vec4 t_80 = f_shader_mul_vec4_vec4(t_79, v11);
S_vec4 t_81 = f_shader_sub_vec4_vec4(t_78, t_80);
v17 = t_81;
S_vec4 t_82 = f_shader_neg_vec4(v5);
S_vec4 t_83 = f_shader_mul_vec4_vec4(t_82, v11);
S_vec4 t_84 = f_shader_mul_vec4_vec4(t_83, v16);
S_vec4 t_85 = f_shader_mul_vec4_vec4(v5, v12);
S_vec4 t_86 = f_shader_mul_vec4_vec4(t_85, v15);
S_vec4 t_87 = f_shader_add_vec4_vec4(t_84, t_86);
S_vec4 t_88 = f_shader_mul_vec4_vec4(v9, v7);
S_vec4 t_89 = f_shader_mul_vec4_vec4(t_88, v16);
S_vec4 t_90 = f_shader_add_vec4_vec4(t_87, t_89);
S_vec4 t_91 = f_shader_mul_vec4_vec4(v9, v8);
S_vec4 t_92 = f_shader_mul_vec4_vec4(t_91, v15);
S_vec4 t_93 = f_shader_sub_vec4_vec4(t_90, t_92);
S_vec4 t_94 = f_shader_mul_vec4_vec4(v13, v7);
S_vec4 t_95 = f_shader_mul_vec4_vec4(t_94, v12);
S_vec4 t_96 = f_shader_sub_vec4_vec4(t_93, t_95);
S_vec4 t_97 = f_shader_mul_vec4_vec4(v13, v8);
S_vec4 t_98 = f_shader_mul_vec4_vec4(t_97, v11);
S_vec4 t_99 = f_shader_add_vec4_vec4(t_96, t_98);
v18 = t_99;
S_vec4 t_100 = f_shader_mul_vec4_vec4(v5, v10);
S_vec4 t_101 = f_shader_mul_vec4_vec4(t_100, v16);
S_vec4 t_102 = f_shader_mul_vec4_vec4(v5, v12);
S_vec4 t_103 = f_shader_mul_vec4_vec4(t_102, v14);
S_vec4 t_104 = f_shader_sub_vec4_vec4(t_101, t_103);
S_vec4 t_105 = f_shader_mul_vec4_vec4(v9, v6);
S_vec4 t_106 = f_shader_mul_vec4_vec4(t_105, v16);
S_vec4 t_107 = f_shader_sub_vec4_vec4(t_104, t_106);
S_vec4 t_108 = f_shader_mul_vec4_vec4(v9, v8);
S_vec4 t_109 = f_shader_mul_vec4_vec4(t_108, v14);
S_vec4 t_110 = f_shader_add_vec4_vec4(t_107, t_109);
S_vec4 t_111 = f_shader_mul_vec4_vec4(v13, v6);
S_vec4 t_112 = f_shader_mul_vec4_vec4(t_111, v12);
S_vec4 t_113 = f_shader_add_vec4_vec4(t_110, t_112);
S_vec4 t_114 = f_shader_mul_vec4_vec4(v13, v8);
S_vec4 t_115 = f_shader_mul_vec4_vec4(t_114, v10);
S_vec4 t_116 = f_shader_sub_vec4_vec4(t_113, t_115);
v19 = t_116;
S_vec4 t_117 = f_shader_neg_vec4(v5);
S_vec4 t_118 = f_shader_mul_vec4_vec4(t_117, v10);
S_vec4 t_119 = f_shader_mul_vec4_vec4(t_118, v15);
S_vec4 t_120 = f_shader_mul_vec4_vec4(v5, v11);
S_vec4 t_121 = f_shader_mul_vec4_vec4(t_120, v14);
S_vec4 t_122 = f_shader_add_vec4_vec4(t_119, t_121);
S_vec4 t_123 = f_shader_mul_vec4_vec4(v9, v6);
S_vec4 t_124 = f_shader_mul_vec4_vec4(t_123, v15);
S_vec4 t_125 = f_shader_add_vec4_vec4(t_122, t_124);
S_vec4 t_126 = f_shader_mul_vec4_vec4(v9, v7);
S_vec4 t_127 = f_shader_mul_vec4_vec4(t_126, v14);
S_vec4 t_128 = f_shader_sub_vec4_vec4(t_125, t_127);
S_vec4 t_129 = f_shader_mul_vec4_vec4(v13, v6);
S_vec4 t_130 = f_shader_mul_vec4_vec4(t_129, v11);
S_vec4 t_131 = f_shader_sub_vec4_vec4(t_128, t_130);
S_vec4 t_132 = f_shader_mul_vec4_vec4(v13, v7);
S_vec4 t_133 = f_shader_mul_vec4_vec4(t_132, v10);
S_vec4 t_134 = f_shader_add_vec4_vec4(t_131, t_133);
v20 = t_134;
float t_135 = v1.f0;
float t_136 = v17.f0;
float t_137 = v1.f1;
float t_138 = v18.f0;
float t_139 = v1.f2;
float t_140 = v19.f0;
float t_141 = v1.f3;
float t_142 = v20.f0;
v21 = ((((t_135 * t_136) + (t_137 * t_138)) + (t_139 * t_140)) + (t_141 * t_142));
float t_143 = fabsf(v21);
if ((t_143 < (1e-12f))) {
S_mat4 t_144 = f_same_model_draft();
return t_144;
}
v22 = ((1.0f) / v21);
S_vec4 t_145 = f_shader_mul_vec4_float(v17, v22);
S_vec4 t_146 = f_shader_mul_vec4_float(v18, v22);
S_vec4 t_147 = f_shader_mul_vec4_float(v19, v22);
S_vec4 t_148 = f_shader_mul_vec4_float(v20, v22);
S_mat4 t_149 = f_shader_new_mat4_vec4_vec4_vec4_vec4(t_145, t_146, t_147, t_148);
return t_149;
}
static inline S_vectors_Vec f___vectors(S_vectors_Vec v0, S_vectors_Vec v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vectors_Vec){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6) });
}
static inline S_vectors_Vec f___vectors_n(S_vectors_Vec v0, S_vectors_Vec v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vectors_Vec){ .f0 = (t_1 - t_2), .f1 = (t_3 - t_4), .f2 = (t_5 - t_6) });
}
static inline S_vectors_Vec f___vectors_n_2(S_vectors_Vec v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vectors_Vec){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1) });
}
static inline S_vectors_Vec f_vec_vectors(float v0, float v1, float v2) {
return ((S_vectors_Vec){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_vectors_Vec f_up_vectors(float v0) {
S_vectors_Vec t_1 = f_vec_vectors((0.0f), v0, (0.0f));
return t_1;
}
static inline float f_dot_vectors(S_vectors_Vec v0, S_vectors_Vec v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return (((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6));
}
static inline S_vectors_Vec f_cross_vectors(S_vectors_Vec v0, S_vectors_Vec v1) {
float t_1 = v0.f1;
float t_2 = v1.f2;
float t_3 = v0.f2;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f0;
float t_7 = v0.f0;
float t_8 = v1.f2;
float t_9 = v0.f0;
float t_10 = v1.f1;
float t_11 = v0.f1;
float t_12 = v1.f0;
S_vectors_Vec t_13 = f_vec_vectors(((t_1 * t_2) - (t_3 * t_4)), ((t_5 * t_6) - (t_7 * t_8)), ((t_9 * t_10) - (t_11 * t_12)));
return t_13;
}
static inline S_vectors_Vec f_unit_vectors(S_vectors_Vec v0) {
float v1;
float t_1 = f_dot_vectors(v0, v0);
float t_2 = sqrtf(t_1);
v1 = t_2;
S_vectors_Vec t_3;
uint8_t t_4 = (v1 > (1e-8f));
switch (t_4) {
case INT64_C(1):
{
S_vectors_Vec t_5 = f___vectors_n_2(v0, ((1.0f) / v1));
t_3 = t_5;
break;
}
default: {
S_vectors_Vec t_6 = f_up_vectors((1.0f));
t_3 = t_6;
break;
}
}
return t_3;
}
static inline S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5163, 95126814836);
S_gpu_draw_TextureDesc * t_2 = tn_alloc(sizeof(S_gpu_draw_TextureDesc));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = v2;
t_2->f3 = v3;
t_2->f4 = 1;
t_2->f5 = 1;
t_2->f6 = 1;
t_2->f7 = 0;
t_2->f8 = 1;
t_2->f9 = t_1;
t_2->f10 = v4;
return t_2;
}
static inline int32_t f_create_texture(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int32_t t_3 = v2->len;
tn_arr * t_4 = f__texture_cells(v1, ((int64_t)t_3));
int32_t t_5 = v2->len;
tn_str * t_6 = v1->f10;
int64_t t_7 = f_make_of(t_2, 64, INT64_C(0), t_4, v2, ((int64_t)t_5), t_6);
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 95126814840, t_7, 4);
int32_t t_8 = ((int32_t)t_7);
tn_release(mark); tn_del_out(dr_1); return t_8;
}
static inline int32_t f_create_texture_at(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, void * v2, int64_t v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = f__texture_cells(v1, v3);
tn_str * t_4 = v1->f10;
int64_t t_5 = f_make_gpu(t_2, 64, INT64_C(0), t_3, v2, v3, t_4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 95126814845, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static tn_arr * f__texture_cells(S_gpu_draw_TextureDesc * v0, int64_t v1) {
tn_arr * v2;
int64_t v3;
int32_t v4;
int32_t t_1 = v0->f0;
int32_t t_2 = v0->f1;
int32_t t_3 = v0->f2;
int32_t t_4 = v0->f3;
int32_t t_5 = v0->f4;
int32_t t_6 = v0->f5;
int32_t t_7 = v0->f6;
int32_t t_8 = v0->f7;
int32_t t_9 = v0->f8;
tn_arr * t_10 = v0->f9;
int32_t t_11 = t_10->len;
tn_arr * t_12 = tn_del_arr_new(0, 10, 8, 5167, 95126814858);
((int64_t *)t_12->p)[0] = ((int64_t)t_1);
((int64_t *)t_12->p)[1] = ((int64_t)t_2);
((int64_t *)t_12->p)[2] = ((int64_t)t_3);
((int64_t *)t_12->p)[3] = ((int64_t)t_4);
((int64_t *)t_12->p)[4] = ((int64_t)t_5);
((int64_t *)t_12->p)[5] = ((int64_t)t_6);
((int64_t *)t_12->p)[6] = ((int64_t)t_7);
((int64_t *)t_12->p)[7] = ((int64_t)t_8);
((int64_t *)t_12->p)[8] = ((int64_t)t_9);
((int64_t *)t_12->p)[9] = ((int64_t)t_11);
v2 = t_12;
v3 = INT64_C(0);
tn_arr * t_13 = v0->f9;
tn_arr * t_14 = t_13;
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) {
v4 = ((int32_t *)t_14->p)[it_14];
tn_del_alive(v2, 0, 95126814861);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
((int64_t *)v2->p)[v2->len++] = ((int64_t)v4);
v3 = (v3 + ((int64_t)v4));
}


if (__builtin_expect(!(v3 <= v1), 0)) tn_assert_cmp(95126814864, tn_str_int(v3), tn_str_int(v1));
return v2;
}
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 66, ((int64_t)v1), INT64_C(0));
}
static void f_update_rows(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, void * v4, int32_t v5) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 6, 8, 5167, 95126814933);
((int64_t *)t_3->p)[0] = INT64_C(0);
((int64_t *)t_3->p)[1] = INT64_C(0);
((int64_t *)t_3->p)[2] = INT64_C(0);
((int64_t *)t_3->p)[3] = ((int64_t)v2);
((int64_t *)t_3->p)[4] = ((int64_t)v3);
((int64_t *)t_3->p)[5] = ((int64_t)v5);
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
int64_t t_5 = f_make_gpu(t_2, 65, ((int64_t)v1), t_3, v4, (((int64_t)((int64_t)v3)) * ((int64_t)v5)), ((tn_str *)&s_4));
tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f_update_rows_checked(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, void * v4, int32_t v5) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 12, 8, 5167, 95126814938);
((int64_t *)t_3->p)[0] = INT64_C(1);
((int64_t *)t_3->p)[1] = INT64_C(0);
((int64_t *)t_3->p)[2] = INT64_C(0);
((int64_t *)t_3->p)[3] = ((int64_t)v2);
((int64_t *)t_3->p)[4] = ((int64_t)v3);
((int64_t *)t_3->p)[5] = ((int64_t)v5);
((int64_t *)t_3->p)[6] = INT64_C(0);
((int64_t *)t_3->p)[7] = INT64_C(0);
((int64_t *)t_3->p)[8] = INT64_C(0);
((int64_t *)t_3->p)[9] = INT64_C(1);
((int64_t *)t_3->p)[10] = INT64_C(0);
((int64_t *)t_3->p)[11] = INT64_C(0);
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
int64_t t_5 = f_make_gpu(t_2, 65, ((int64_t)v1), t_3, v4, (((int64_t)((int64_t)v3)) * ((int64_t)v5)), ((tn_str *)&s_4));
uint8_t t_6 = (t_5 != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline uint8_t f_copy_to_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int64_t v6, uint8_t v7, int32_t v8) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_yes_gpu(v7);
tn_arr * t_4 = tn_del_arr_new(0, 6, 8, 5167, 95126814957);
((int64_t *)t_4->p)[0] = ((int64_t)v3);
((int64_t *)t_4->p)[1] = ((int64_t)v4);
((int64_t *)t_4->p)[2] = v5;
((int64_t *)t_4->p)[3] = v6;
((int64_t *)t_4->p)[4] = t_3;
((int64_t *)t_4->p)[5] = ((int64_t)v8);
int64_t t_5 = f_row_gpu(t_2, 68, ((int64_t)v1), ((int64_t)v2), t_4);
uint8_t t_6 = (t_5 != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static void f_set_pipeline(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
uint8_t t_2 = f_act_gpu_list(t_1, 0, ((int64_t)v1), INT64_C(0), INT64_C(0));
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 90, ((int64_t)v1), INT64_C(0));
}
}
static void f_set_vertices(S_gpu_Gpu * v0, int32_t v1, int64_t v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_set_gpu_list(t_1, 3, ((int64_t)v1), v2, INT64_C(0));
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 91, ((int64_t)v1), v2);
}
}
static void f_set_indices(S_gpu_Gpu * v0, int32_t v1, int64_t v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_set_gpu_list(t_1, 4, ((int64_t)v1), v2, INT64_C(0));
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 92, ((int64_t)v1), v2);
}
}
static void f_set_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_texture_gpu_list(t_1, v1, v2);
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 93, ((int64_t)v1), ((int64_t)v2));
}
}
static void f_set_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_floats_gpu_list(t_1, v1, v2);
if ((!t_2)) {
void * t_3 = v0->f0;
int32_t t_4 = v2->len;
int64_t t_5 = f_float_uniforms(t_3, 95, v1, v2, (INT64_C(4) * ((int64_t)((int64_t)t_4))));
}
}
static void f_draw_indexed(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(v2, v4);
uint8_t t_3 = f_act_gpu_list(t_1, 6, v1, t_2, v3);
if ((!t_3)) {
void * t_4 = v0->f0;
int64_t t_5 = f_pair_gpu(v1, v4);
int64_t t_6 = f_pair_gpu(v2, v3);
int64_t t_7 = f_ask_gpu(t_4, 97, t_5, t_6);
}
}
static inline uint8_t f_draw_gpu(S_gpu_Gpu * v0, int32_t v1, int64_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 100, ((int64_t)v1), v2);
return (t_2 != INT64_C(0));
}
static inline uint8_t f__is_share_emitter_files(float v0) {
uint8_t t_1 = (v0 >= (0.0f));
if (t_1) {
t_1 = (v0 <= (1.0f));
}
return t_1;
}
static inline uint8_t f__within_emitter_files(float v0, float v1, float v2) {
uint8_t t_1 = (v0 >= v1);
if (t_1) {
t_1 = (v0 <= v2);
}
return t_1;
}
static inline uint8_t f_is_births_emitter_files(int32_t v0, float v1, float v2, float v3, float v4, float v5, float v6) {
int32_t t_1 = v0;
switch (t_1) {
case INT64_C(0):
{
if ((v1 != (0.0f))) {
return 0;
}
break;
}
case INT64_C(3):
case INT64_C(2):
case INT64_C(1):
{
uint8_t t_2 = ((uint8_t)tn_lt_f32((0.0f), v1));
if (t_2) {
t_2 = ((v1 - v1) == (0.0f));
}
if ((!t_2)) {
return 0;
}
break;
}
default: {
return 0;
break;
}
}
uint8_t t_3 = f__within_emitter_files(v2, (0.0f), (100000.0f));
uint8_t t_4 = t_3;
if (t_4) {
uint8_t t_5 = f__within_emitter_files(v3, (0.0f), (100000.0f));
t_4 = t_5;
}
uint8_t t_6 = t_4;
if (t_6) {
t_6 = ((uint8_t)tn_lt_f32((0.0f), v4));
}
uint8_t t_7 = t_6;
if (t_7) {
t_7 = (v4 <= (3600.0f));
}
uint8_t t_8 = t_7;
if (t_8) {
uint8_t t_9 = f__within_emitter_files(v5, (0.0f), (10000.0f));
t_8 = t_9;
}
uint8_t t_10 = t_8;
if (t_10) {
uint8_t t_11 = f__is_share_emitter_files(v6);
t_10 = t_11;
}
return t_10;
}
static inline uint8_t f__is_finite_emitter_files(float v0, float v1, float v2) {
uint8_t t_1 = ((v0 - v0) == (0.0f));
if (t_1) {
t_1 = ((v1 - v1) == (0.0f));
}
uint8_t t_2 = t_1;
if (t_2) {
t_2 = ((v2 - v2) == (0.0f));
}
return t_2;
}
static inline uint8_t f_is_distance(float v0, float v1, float v2) {
uint8_t t_1 = f__is_finite_emitter_files(v0, v1, v2);
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v0 >= (0.0f));
}
uint8_t t_3 = t_2;
if (t_3) {
t_3 = (v1 >= (0.0f));
}
uint8_t t_4 = t_3;
if (t_4) {
uint8_t t_5 = (v1 == (0.0f));
if (!t_5) {
t_5 = ((uint8_t)tn_lt_f32(v0, v1));
}
t_4 = t_5;
}
uint8_t t_6 = t_4;
if (t_6) {
uint8_t t_7 = f__is_share_emitter_files(v2);
t_6 = t_7;
}
return t_6;
}
static inline float f_share_at_emitter_files(float v0, float v1, float v2, uint8_t v3, float v4) {
uint8_t t_1 = f_is_distance(v0, v1, v2);
uint8_t t_2 = (!t_1);
if (!t_2) {
t_2 = (v1 == (0.0f));
}
if (t_2) {
return (1.0f);
}
if (((v4 - v4) != (0.0f))) {
return (0.0f);
}
if ((v4 <= v0)) {
return (1.0f);
}
if ((v4 >= v1)) {
float t_3;
uint8_t t_4 = v3;
switch (t_4) {
case INT64_C(1):
{
t_3 = (0.0f);
break;
}
default: {
t_3 = v2;
break;
}
}
return t_3;
}
float t_5 = tn_max_f32(((v4 - v0) / (v1 - v0)), (0.0f));
float t_6 = tn_min_f32(t_5, (1.0f));
return ((1.0f) + ((v2 - (1.0f)) * t_6));
}
static inline float f_cbrtf_gpu_particles(float v0) { return x_cbrtf(v0); }
static inline uint8_t f_is_births_gpu_particles(S_gpu_particles_GpuBirths v0) {
int32_t t_1 = v0.f8;
float t_2 = v0.f9;
float t_3 = v0.f0;
float t_4 = v0.f1;
float t_5 = v0.f3;
float t_6 = v0.f4;
float t_7 = v0.f5;
uint8_t t_8 = f_is_births_emitter_files(t_1, t_2, t_3, t_4, t_5, t_6, t_7);
uint8_t t_9 = t_8;
if (t_9) {
int64_t t_10 = v0.f7;
t_9 = (t_10 > INT64_C(0));
}
uint8_t t_11 = t_9;
if (t_11) {
int64_t t_12 = v0.f7;
t_11 = (t_12 <= INT64_C(65536));
}
return t_11;
}
static inline S_gpu_particles__Chance f__chance_gpu_particles(int32_t v0) {
int32_t v1;
int32_t t_1 = f_following(v0);
v1 = t_1;
return ((S_gpu_particles__Chance){ .f0 = v1, .f1 = (((float)(v1 & 16777215)) * ((1.0f) / (16777216.0f))) });
}
static inline uint8_t f__is_finite_gpu_particles(S_vectors_Vec v0) {
float t_1 = v0.f0;
float t_2 = v0.f0;
uint8_t t_3 = ((t_1 - t_2) == (0.0f));
if (t_3) {
float t_4 = v0.f1;
float t_5 = v0.f1;
t_3 = ((t_4 - t_5) == (0.0f));
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
float t_8 = v0.f2;
t_6 = ((t_7 - t_8) == (0.0f));
}
return t_6;
}
static inline S_gpu_particles__Due f__due_gpu_particles(double v0) {
int32_t v1;
if ((v0 >= (65536.0))) {
double t_1 = floor(v0);
return ((S_gpu_particles__Due){ .f0 = (v0 - t_1), .f1 = 65536 });
}
int32_t t_2 = tn_f2i32(v0);
v1 = t_2;
return ((S_gpu_particles__Due){ .f0 = (v0 - ((double)v1)), .f1 = v1 });
}
static inline int32_t f_births(tn_arr * v0, tn_arr * v1, float v2, S_vectors_Vec v3, S_vectors_Vec v4, float v5, tn_arr * v6) {
S_gpu_particles_GpuBirths v7;
S_gpu_particles_GpuBirthRun v8;
uint8_t v9;
S_vectors_Vec v10;
S_vectors_Vec v11;
float v12;
S_gpu_particles__Due v13;
S_gpu_particles__Due v14;
double v15;
int32_t v16;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = (v2 >= (0.0f));
if (t_1) {
t_1 = (v2 <= (0.1f));
}
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f__is_finite_gpu_particles(v3);
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f__is_finite_gpu_particles(v4);
t_4 = (!t_5);
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = (v5 >= (0.0f));
if (t_7) {
t_7 = (v5 <= (1.0f));
}
t_6 = (!t_7);
}
if (t_6) {
return (-1);
}
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 15669919803, t_8, v0->len);
S_gpu_particles_GpuBirths t_9 = ((S_gpu_particles_GpuBirths *)v0->p)[t_8];
v7 = t_9;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 15669919804, t_10, v1->len);
S_gpu_particles_GpuBirthRun t_11 = ((S_gpu_particles_GpuBirthRun *)v1->p)[t_10];
v8 = t_11;
int32_t t_12 = v8.f7;
v9 = (t_12 == 0);
S_vectors_Vec t_13;
uint8_t t_14 = v9;
switch (t_14) {
case INT64_C(1):
{
t_13 = v3;
break;
}
default: {
float t_15 = v8.f3;
float t_16 = v8.f4;
float t_17 = v8.f5;
S_vectors_Vec t_18 = f_vec_vectors(t_15, t_16, t_17);
t_13 = t_18;
break;
}
}
v10 = t_13;
float t_19 = v3.f0;
v8.f3 = t_19;
float t_20 = v3.f1;
v8.f4 = t_20;
float t_21 = v3.f2;
v8.f5 = t_21;
v8.f7 = 1;
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 15669919811, t_22, v1->len);
((S_gpu_particles_GpuBirthRun *)v1->p)[t_22] = v8;
S_vectors_Vec t_23;
uint8_t t_24 = v9;
switch (t_24) {
case INT64_C(1):
{
S_vectors_Vec t_25 = f_up_vectors((0.0f));
t_23 = t_25;
break;
}
default: {
S_vectors_Vec t_26 = f___vectors_n(v3, v10);
t_23 = t_26;
break;
}
}
v11 = t_23;
float t_27 = f_dot_vectors(v11, v11);
float t_28 = sqrtf(t_27);
v12 = t_28;
if (((v12 - v12) != (0.0f))) {
return (-1);
}
double t_29 = v8.f0;
float t_30 = v7.f0;
S_gpu_particles__Due t_31 = f__due_gpu_particles((t_29 + ((((double)v2) * ((double)t_30)) * ((double)v5))));
v13 = t_31;
double t_32 = v8.f1;
float t_33 = v7.f1;
S_gpu_particles__Due t_34 = f__due_gpu_particles((t_32 + ((((double)v12) * ((double)t_33)) * ((double)v5))));
v14 = t_34;
double t_35 = v13.f0;
v8.f0 = t_35;
double t_36 = v14.f0;
v8.f1 = t_36;
double t_37;
uint8_t t_38 = v9;
switch (t_38) {
case INT64_C(1):
{
int64_t t_39 = v7.f2;
double t_40 = floor((((double)t_39) * ((double)v5)));
t_37 = t_40;
break;
}
default: {
t_37 = (0.0);
break;
}
}
v15 = t_37;
int32_t t_41 = v13.f1;
int32_t t_42 = v14.f1;
v8.f2 = ((v15 + ((double)t_41)) + ((double)t_42));
double t_43 = v8.f2;
int64_t t_44 = v7.f7;
double t_45 = tn_min_f64(t_43, ((double)t_44));
int32_t t_46 = tn_f2i32(t_45);
v16 = t_46;
if ((v16 > 0)) {
int32_t t_47 = v8.f6;
int32_t t_48 = v13.f1;
int32_t t_49 = v14.f1;
tn_ks = ks; tn_ksd = 0;
int32_t t_50 = f__born_gpu_particles(v7, t_47, v16, (v15 + ((double)t_48)), t_49, v10, v3, v4, v6);
v8.f6 = t_50;
}
int64_t t_51 = (int64_t)0;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v1->len, 0)) tn_panic(1, 15669919824, t_51, v1->len);
((S_gpu_particles_GpuBirthRun *)v1->p)[t_51] = v8;
return v16;
}
static inline int32_t f__born_gpu_particles(S_gpu_particles_GpuBirths v0, int32_t v1, int32_t v2, double v3, int32_t v4, S_vectors_Vec v5, S_vectors_Vec v6, S_vectors_Vec v7, tn_arr * v8) {
float v9;
S_vectors_Vec v10;
S_fx_world_Sides v11;
S_vectors_Vec v12;
int32_t v13;
S_gpu_particles__Chance v14;
int32_t v15;
S_vectors_Vec v16;
float v17;
float v18;
float v19;
float v20;
float v21;
float v22;
float v23;
S_gpu_particles__Chance v24;
S_gpu_particles__Chance v25;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = f_dot_vectors(v7, v7);
v9 = t_1;
S_vectors_Vec t_2;
uint8_t t_3 = (v9 > (1e-12f));
switch (t_3) {
case INT64_C(1):
{
float t_4 = sqrtf(v9);
S_vectors_Vec t_5 = f___vectors_n_2(v7, ((1.0f) / t_4));
t_2 = t_5;
break;
}
default: {
S_vectors_Vec t_6 = f_up_vectors((1.0f));
t_2 = t_6;
break;
}
}
v10 = t_2;
S_fx_world_Sides t_7;
int32_t t_8 = v0.f8;
uint8_t t_9 = (t_8 == 2);
if (!t_9) {
int32_t t_10 = v0.f8;
t_9 = (t_10 == 3);
}
uint8_t t_11 = t_9;
switch (t_11) {
case INT64_C(1):
{
S_fx_world_Sides t_12 = f_sides_fx_world(v10);
t_7 = t_12;
break;
}
default: {
t_7 = ((S_fx_world_Sides){ .f0 = v10, .f1 = v10 });
break;
}
}
v11 = t_7;
S_vectors_Vec t_13 = f___vectors_n(v6, v5);
v12 = t_13;
int32_t t_14;
uint8_t t_15 = (v3 >= ((double)v2));
switch (t_15) {
case INT64_C(1):
{
t_14 = v2;
break;
}
default: {
int32_t t_16 = tn_f2i32(v3);
t_14 = t_16;
break;
}
}
v13 = t_14;
v14 = ((S_gpu_particles__Chance){ .f0 = v1, .f1 = (0.0f) });
int32_t t_17 = v2;
int64_t l_18 = v8->len; void *d_18 = (void *)v8->p;
{
for (v15 = 0; v15 < t_17; v15++) {
v16 = v6;
if ((v15 >= v13)) {
int32_t t_19; if (__builtin_expect(__builtin_sub_overflow(v15, v13, &t_19), 0)) tn_panic(217, 15669919839, 0, 0);
v17 = ((((float)t_19) + (0.5f)) / ((float)v4));
S_vectors_Vec t_20 = f___vectors_n_2(v12, v17);
S_vectors_Vec t_21 = f___vectors(v5, t_20);
v16 = t_21;
}
int32_t t_22 = v0.f8;
if ((t_22 != 0)) {
int32_t t_23 = v14.f0;
S_gpu_particles__Chance t_24 = f__chance_gpu_particles(t_23);
v14 = t_24;
float t_25 = v14.f1;
v18 = ((6.2831855f) * t_25);
v19 = (f_cos2f(v18));
v20 = (f_sin2f(v18));
int32_t t_26 = v0.f8;
if ((t_26 == 1)) {
int32_t t_27 = v14.f0;
S_gpu_particles__Chance t_28 = f__chance_gpu_particles(t_27);
v14 = t_28;
float t_29 = v14.f1;
v21 = (((2.0f) * t_29) - (1.0f));
float t_30 = tn_max_f32((0.0f), ((1.0f) - (v21 * v21)));
float t_31 = sqrtf(t_30);
v22 = t_31;
int32_t t_32 = v14.f0;
S_gpu_particles__Chance t_33 = f__chance_gpu_particles(t_32);
v14 = t_33;
S_vectors_Vec t_34 = f_vec_vectors((v19 * v22), v21, (v20 * v22));
float t_35 = v0.f9;
float t_36 = v14.f1;
float t_37 = f_cbrtf_gpu_particles(t_36);
S_vectors_Vec t_38 = f___vectors_n_2(t_34, (t_35 * t_37));
S_vectors_Vec t_39 = f___vectors(v16, t_38);
v16 = t_39;
} else {
float t_40 = v0.f9;
v23 = t_40;
int32_t t_41 = v0.f8;
if ((t_41 == 2)) {
int32_t t_42 = v14.f0;
S_gpu_particles__Chance t_43 = f__chance_gpu_particles(t_42);
v14 = t_43;
float t_44 = v0.f9;
float t_45 = v14.f1;
float t_46 = sqrtf(t_45);
v23 = (t_44 * t_46);
}
S_vectors_Vec t_47 = v11.f0;
S_vectors_Vec t_48 = f___vectors_n_2(t_47, v19);
S_vectors_Vec t_49 = v11.f1;
S_vectors_Vec t_50 = f___vectors_n_2(t_49, v20);
S_vectors_Vec t_51 = f___vectors(t_48, t_50);
S_vectors_Vec t_52 = f___vectors_n_2(t_51, v23);
S_vectors_Vec t_53 = f___vectors(v16, t_52);
v16 = t_53;
}
}
int32_t t_54 = v14.f0;
S_gpu_particles__Chance t_55 = f__chance_gpu_particles(t_54);
v24 = t_55;
int32_t t_56 = v24.f0;
S_gpu_particles__Chance t_57 = f__chance_gpu_particles(t_56);
v25 = t_57;
int32_t t_58 = v25.f0;
S_gpu_particles__Chance t_59 = f__chance_gpu_particles(t_58);
v14 = t_59;
int64_t t_60 = (int64_t)v15;
float t_61 = v16.f0;
float t_62 = v16.f1;
float t_63 = v16.f2;
float t_64 = v0.f4;
float t_65 = v10.f0;
float t_66 = v0.f5;
float t_67 = v24.f1;
float t_68 = v0.f4;
float t_69 = v10.f1;
float t_70 = v0.f5;
float t_71 = v25.f1;
float t_72 = v0.f4;
float t_73 = v10.f2;
float t_74 = v0.f5;
float t_75 = v14.f1;
S_gpu_particles_GpuBorn t_76 = (S_gpu_particles_GpuBorn){ .f0 = t_61, .f1 = t_62, .f2 = t_63, .f3 = (t_64 * (t_65 + (t_66 * ((t_67 * (2.0f)) - (1.0f))))), .f4 = (t_68 * (t_69 + (t_70 * ((t_71 * (2.0f)) - (1.0f))))), .f5 = (t_72 * (t_73 + (t_74 * ((t_75 * (2.0f)) - (1.0f))))) };
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_18, 0)) tn_panic(1, 15669919865, t_60, l_18);
((S_gpu_particles_GpuBorn *)d_18)[t_60] = t_76;
}

}

int32_t t_77 = v14.f0;
return t_77;
}
static inline S_vec4 f__four_gpu_particles(tn_arr * v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_1), 0)) tn_panic(217, 15669919874, 0, 0);
int64_t t_2 = (int64_t)t_1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 15669919874, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_4), 0)) tn_panic(217, 15669919874, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 15669919874, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 15669919874, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_8), 0)) tn_panic(217, 15669919874, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 2, &t_9), 0)) tn_panic(217, 15669919874, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 15669919874, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_12), 0)) tn_panic(217, 15669919874, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 3, &t_13), 0)) tn_panic(217, 15669919874, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 15669919874, t_14, v0->len);
float t_15 = ((float *)v0->p)[t_14];
S_vec4 t_16 = f_shader_new_vec4_float_float_float_float(t_3, t_7, t_11, t_15);
return t_16;
}
static inline void f__keep_gpu_particles(tn_arr * v0, int32_t v1, S_vec4 v2) {
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_1), 0)) tn_panic(217, 15669919877, 0, 0);
int64_t t_2 = (int64_t)t_1;
float t_3 = v2.f0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 15669919877, t_2, v0->len);
((float *)v0->p)[t_2] = t_3;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_4), 0)) tn_panic(217, 15669919878, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 15669919878, 0, 0);
int64_t t_6 = (int64_t)t_5;
float t_7 = v2.f1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 15669919878, t_6, v0->len);
((float *)v0->p)[t_6] = t_7;
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_8), 0)) tn_panic(217, 15669919879, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 2, &t_9), 0)) tn_panic(217, 15669919879, 0, 0);
int64_t t_10 = (int64_t)t_9;
float t_11 = v2.f2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 15669919879, t_10, v0->len);
((float *)v0->p)[t_10] = t_11;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_12), 0)) tn_panic(217, 15669919880, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 3, &t_13), 0)) tn_panic(217, 15669919880, 0, 0);
int64_t t_14 = (int64_t)t_13;
float t_15 = v2.f3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 15669919880, t_14, v0->len);
((float *)v0->p)[t_14] = t_15;
}
static inline int32_t f_step_gpu_particles(tn_arr * v0, tn_arr * v1, float v2, float v3, S_vec4 v4, S_vec4 v5, tn_arr * v6) {
int32_t v7;
int32_t v8;
int32_t v9;
S_vec4 v10;
S_vec4 v11;
S_particle_move_Moved v12;
int32_t t_1 = v6->len;
v7 = t_1;
v8 = 0;
int32_t t_2 = v0->len;
int32_t t_3 = (t_2 / 4);
int64_t l_4 = v6->len; void *d_4 = (void *)v6->p;
if (__builtin_expect(tn_counts_in(v8, INT64_C(1), 0, t_3), 1)) {
for (v9 = 0; v9 < t_3; v9++) {
S_vec4 t_5 = f__four_gpu_particles(v0, v9);
v10 = t_5;
S_vec4 t_6 = f__four_gpu_particles(v1, v9);
v11 = t_6;
uint8_t t_7 = f_is_live(v10, v11);
if ((!t_7)) {
continue;
}
S_particle_move_Moved t_8 = f_moved_particle_move(v10, v11, v2, v3, v4, v5);
v12 = t_8;
S_vec4 t_9 = v12.f0;
f__keep_gpu_particles(v0, v9, t_9);
S_vec4 t_10 = v12.f1;
f__keep_gpu_particles(v1, v9, t_10);
float t_11 = v12.f2;
uint8_t t_12 = ((uint8_t)tn_lt_f32((0.0f), t_11));
if (t_12) {
t_12 = (v8 < v7);
}
if (t_12) {
int64_t t_13 = (int64_t)v8;
int64_t t_14 = f_shader_cvt_u32_int(v9);
if (__builtin_expect((uint32_t)t_14 != t_14, 0)) tn_panic(17, 15669919895, t_14, 5);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 15669919895, t_13, l_4);
((uint32_t *)d_4)[t_13] = t_14;
v8 = (v8 + 1);
}
}
} else {
for (v9 = 0; v9 < t_3; v9++) {
S_vec4 t_15 = f__four_gpu_particles(v0, v9);
v10 = t_15;
S_vec4 t_16 = f__four_gpu_particles(v1, v9);
v11 = t_16;
uint8_t t_17 = f_is_live(v10, v11);
if ((!t_17)) {
continue;
}
S_particle_move_Moved t_18 = f_moved_particle_move(v10, v11, v2, v3, v4, v5);
v12 = t_18;
S_vec4 t_19 = v12.f0;
f__keep_gpu_particles(v0, v9, t_19);
S_vec4 t_20 = v12.f1;
f__keep_gpu_particles(v1, v9, t_20);
float t_21 = v12.f2;
uint8_t t_22 = ((uint8_t)tn_lt_f32((0.0f), t_21));
if (t_22) {
t_22 = (v8 < v7);
}
if (t_22) {
int64_t t_23 = (int64_t)v8;
int64_t t_24 = f_shader_cvt_u32_int(v9);
if (__builtin_expect((uint32_t)t_24 != t_24, 0)) tn_panic(17, 15669919895, t_24, 5);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_4, 0)) tn_panic(1, 15669919895, t_23, l_4);
((uint32_t *)d_4)[t_23] = t_24;
v8 = (v8 + 1);
}
}

}

return v8;
}
static inline int32_t f_drawn_gpu_particles(tn_arr * v0, tn_arr * v1, S_vectors_Vec v2, S_vectors_Vec v3, tn_arr * v4, tn_arr * v5) {
float v6;
int32_t v7;
int32_t v8;
float v9;
float t_1 = f_dot_vectors(v3, v3);
float t_2 = sqrtf(t_1);
v6 = t_2;
if ((v6 > (1e-6f))) {
S_vectors_Vec t_3 = f___vectors_n_2(v3, ((1.0f) / v6));
int32_t t_4 = f__far_first(v0, v1, v2, t_3, v4, v5);
return t_4;
}
v7 = 0;
int32_t t_5 = v0->len;
int32_t t_6 = (t_5 / 4);
if (__builtin_expect(tn_counts_in(v7, INT64_C(1), 0, t_6), 1)) {
for (v8 = 0; v8 < t_6; v8++) {
S_vec4 t_7 = f__four_gpu_particles(v0, v8);
S_vec4 t_8 = f__four_gpu_particles(v1, v8);
float t_9 = f__left_gpu_particles(t_7, t_8);
v9 = t_9;
if (((uint8_t)tn_lt_f32((0.0f), v9))) {
S_vec4 t_10 = f__four_gpu_particles(v0, v8);
f__put_gpu_particles(t_10, v9, v8, v7, v4, v5);
v7 = (v7 + 1);
}
}
} else {
for (v8 = 0; v8 < t_6; v8++) {
S_vec4 t_11 = f__four_gpu_particles(v0, v8);
S_vec4 t_12 = f__four_gpu_particles(v1, v8);
float t_13 = f__left_gpu_particles(t_11, t_12);
v9 = t_13;
if (((uint8_t)tn_lt_f32((0.0f), v9))) {
S_vec4 t_14 = f__four_gpu_particles(v0, v8);
f__put_gpu_particles(t_14, v9, v8, v7, v4, v5);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_15), 0)) tn_panic(217, 15669919914, 0, 0);
v7 = t_15;
}
}

}

return v7;
}
static inline float f__left_gpu_particles(S_vec4 v0, S_vec4 v1) {
float t_1;
uint8_t t_2 = f_is_live(v0, v1);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
float t_4 = f_life_left(v0, v1);
t_1 = t_4;
break;
}
default: {
t_1 = (0.0f);
break;
}
}
return t_1;
}
static void f__put_gpu_particles(S_vec4 v0, float v1, int32_t v2, int32_t v3, tn_arr * v4, tn_arr * v5) {
int64_t t_1 = (int64_t)v3;
int64_t t_2 = f_shader_cvt_u32_int(v2);
if (__builtin_expect((uint32_t)t_2 != t_2, 0)) tn_panic(17, 15669919923, t_2, 5);
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v4->len, 0)) tn_panic(1, 15669919923, t_1, v4->len);
((uint32_t *)v4->p)[t_1] = t_2;
float t_3 = v0.f0;
float t_4 = v0.f1;
float t_5 = v0.f2;
S_vec4 t_6 = f_shader_new_vec4_float_float_float_float(t_3, t_4, t_5, v1);
f__keep_gpu_particles(v5, v3, t_6);
}
static inline int32_t f__far_first(tn_arr * v0, tn_arr * v1, S_vectors_Vec v2, S_vectors_Vec v3, tn_arr * v4, tn_arr * v5) {
tn_arr * v6;
int32_t v7;
S_vec4 v8;
S_gpu_particles__Turn v9;
int32_t v10;
int32_t v11;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_arr_new(0, sizeof(S_gpu_particles__Turn), 15669919928);
v6 = t_2;
int32_t t_3 = v0->len;
int32_t t_4 = (t_3 / 4);
{
for (v7 = 0; v7 < t_4; v7++) {
S_vec4 t_5 = f__four_gpu_particles(v0, v7);
v8 = t_5;
S_vec4 t_6 = f__four_gpu_particles(v1, v7);
float t_7 = f__left_gpu_particles(v8, t_6);
if (((uint8_t)tn_lt_f32((0.0f), t_7))) {
float t_8 = v8.f0;
float t_9 = v8.f1;
float t_10 = v8.f2;
S_vectors_Vec t_11 = f_vec_vectors(t_8, t_9, t_10);
S_vectors_Vec t_12 = f___vectors_n(t_11, v2);
float t_13 = f_dot_vectors(t_12, v3);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_gpu_particles__Turn));
((S_gpu_particles__Turn *)v6->p)[v6->len++] = ((S_gpu_particles__Turn){ .f0 = (- t_13), .f1 = v7 });
}
}

}

tn_arr *x_14 = v6;
int64_t n_14 = x_14->len;
S_gpu_particles__Turn *p_14 = x_14->p;
tn_arr *t_14 = tn_arr_new(n_14, 4, 15669919933);
float *o_14 = t_14->p;
struct c_mesh_reduce_893 c_mesh_reduce_893 = { p_14, o_14 };
if (tn_par(w_mesh_reduce_799, &c_mesh_reduce_893, sizeof c_mesh_reduce_893, n_14, 6, 0)) {
} else {
for (int64_t i_14 = 0; i_14 < n_14; i_14++) {
v9 = p_14[i_14];
float t_15 = v9.f0;
o_14[i_14] = t_15;
}
}
tn_sort_keys(x_14, sizeof(S_gpu_particles__Turn), t_14, 8);
int32_t t_16 = v6->len;
int32_t t_17 = t_16;
int64_t l_18 = v6->len; void *d_18 = (void *)v6->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_17, l_18), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_17; v10++) {
int64_t t_19 = (int64_t)v10;
int32_t t_20 = ((S_gpu_particles__Turn *)d_18)[t_19].f1;
v11 = t_20;
S_vec4 t_21 = f__four_gpu_particles(v0, v11);
S_vec4 t_22 = f__four_gpu_particles(v0, v11);
S_vec4 t_23 = f__four_gpu_particles(v1, v11);
float t_24 = f__left_gpu_particles(t_22, t_23);
f__put_gpu_particles(t_21, t_24, v11, v10, v4, v5);
}
} else {
for (v10 = 0; v10 < t_17; v10++) {
int64_t t_25 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_18, 0)) tn_panic(1, 15669919935, t_25, l_18);
int32_t t_26 = ((S_gpu_particles__Turn *)d_18)[t_25].f1;
v11 = t_26;
S_vec4 t_27 = f__four_gpu_particles(v0, v11);
S_vec4 t_28 = f__four_gpu_particles(v0, v11);
S_vec4 t_29 = f__four_gpu_particles(v1, v11);
float t_30 = f__left_gpu_particles(t_28, t_29);
f__put_gpu_particles(t_27, t_30, v11, v10, v4, v5);
}

}

int32_t t_31 = v6->len;
int32_t t_32 = t_31;
tn_release(mark); tn_del_out(dr_1); return t_32;
}
static inline int32_t f_make_order(S_gpu_Gpu * v0, tn_arr * v1, int64_t v2, uint8_t v3, void * v4, int32_t v5) {
int32_t v6;
int64_t t_1 = f_fact_gpu(v0, 0);
uint8_t t_2 = (t_1 != INT64_C(0));
if (!t_2) {
uint8_t t_3 = f_can_gpu(v0, 0);
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
int64_t t_5 = f_frame_gpu(v0);
t_4 = (t_5 == INT64_C(0));
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = f_can_with(v0, 10, 3, 0);
t_6 = (!t_7);
}
uint8_t t_8 = t_6;
if (!t_8) {
t_8 = (v2 < INT64_C(1));
}
uint8_t t_9 = t_8;
if (!t_9) {
int64_t t_10;
uint8_t t_11 = v3;
switch (t_11) {
case INT64_C(1):
{
t_10 = INT64_C(4096);
break;
}
default: {
t_10 = INT64_C(65536);
break;
}
}
t_9 = (v2 > t_10);
}
if (t_9) {
int32_t t_12;
uint8_t t_13 = v3;
switch (t_13) {
case INT64_C(1):
{
t_12 = 1;
break;
}
default: {
t_12 = 11;
break;
}
}
return t_12;
}
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003402, t_14, v1->len);
((int64_t *)v1->p)[t_14] = v2;
if (v3) {
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003404, t_15, v1->len);
((int64_t *)v1->p)[t_15] = INT64_C(1);
int64_t l_16 = v1->len; void *d_16 = (void *)v1->p;
for (;;) {
int64_t t_17 = (int64_t)1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_16, 0)) tn_panic(1, 16492003405, t_17, l_16);
int64_t t_18 = ((int64_t *)d_16)[t_17];
if (!(t_18 < v2)) break;
int64_t t_19 = (int64_t)1;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_16, 0)) tn_panic(1, 16492003405, t_19, l_16);
int64_t t_20 = ((int64_t *)d_16)[t_19];
((int64_t *)d_16)[t_19] = (t_20 * INT64_C(2));
}


}
int64_t t_21 = (int64_t)3;
int64_t t_22 = f_yes_gpu((v5 == 0));
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003407, t_21, v1->len);
((int64_t *)v1->p)[t_21] = t_22;
int64_t t_23 = (int64_t)2;
int64_t t_24;
uint8_t t_25 = (v5 != 0);
switch (t_25) {
case INT64_C(1):
{
t_24 = ((int64_t)v5);
break;
}
default: {
tn_str * t_26;
uint8_t t_27 = v3;
switch (t_27) {
case INT64_C(1):
{
static const struct { int32_t len; char d[38]; } s_28 = { 37, { 83,112,101,99,116,114,97,70,88,32,98,105,116,111,110,105,99,32,97,108,112,104,97,32,100,101,112,116,104,32,115,111,114,116,105,110,103,0 } };
t_26 = ((tn_str *)&s_28);
break;
}
default: {
static const struct { int32_t len; char d[32]; } s_29 = { 31, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,108,105,118,101,45,115,108,111,116,32,99,111,109,112,97,99,116,0 } };
t_26 = ((tn_str *)&s_29);
break;
}
}
int32_t t_30 = f_create_kernel(v0, v4, 0, t_26);
t_24 = ((int64_t)t_30);
break;
}
}
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003408, t_23, v1->len);
((int64_t *)v1->p)[t_23] = t_24;
int32_t t_31;
int64_t t_32 = (int64_t)2;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003409, t_32, v1->len);
int64_t t_33 = ((int64_t *)v1->p)[t_32];
uint8_t t_34 = (t_33 == INT64_C(0));
switch (t_34) {
case INT64_C(1):
{
t_31 = 2;
break;
}
default: {
int32_t t_35 = f__make_frames(v0, v1, v3);
t_31 = t_35;
break;
}
}
v6 = t_31;
if ((v6 != 0)) {
f_drop_order(v0, v1);
}
return v6;
}
static inline int32_t f__make_frames(S_gpu_Gpu * v0, tn_arr * v1, uint8_t v2) {
S_gpu_draw_TextureDesc * v3;
int32_t v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003415, t_2, v1->len);
int64_t t_3 = ((int64_t *)v1->p)[t_2];
int32_t t_4 = f_rows_of_particle_pool(t_3);
tn_str * t_5;
uint8_t t_6 = v2;
switch (t_6) {
case INT64_C(1):
{
static const struct { int32_t len; char d[35]; } s_7 = { 34, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,115,111,114,116,101,100,32,97,108,112,104,97,32,105,110,100,105,99,101,115,0 } };
t_5 = ((tn_str *)&s_7);
break;
}
default: {
static const struct { int32_t len; char d[34]; } s_8 = { 33, { 83,112,101,99,116,114,97,70,88,32,112,97,99,107,101,100,32,112,97,114,116,105,99,108,101,32,105,110,100,105,99,101,115,0 } };
t_5 = ((tn_str *)&s_8);
break;
}
}
S_gpu_draw_TextureDesc * t_9 = f_texture_desc(256, t_4, 3, 32, t_5);
v3 = t_9;
int64_t l_10 = v1->len; void *d_10 = (void *)v1->p;
char *m_11 = tn_mark();
int64_t dr_12 = tn_del_in();
{
for (v4 = 0; v4 < 3; v4++) { tn_release(m_11); tn_del_round(dr_12);
v5 = (4 + (v4 * 5));
if (v2) {
int64_t t_13 = ((int64_t)v5 + (int64_t)1);
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_10, 0)) tn_panic(1, 16492003420, t_14, l_10);
int64_t t_15 = ((int64_t *)d_10)[t_14];
static const struct { int32_t len; char d[39]; } s_16 = { 38, { 83,112,101,99,116,114,97,70,88,32,112,101,114,45,102,114,97,109,101,32,97,108,112,104,97,32,115,111,114,116,32,114,101,99,111,114,100,115,0 } };
int32_t t_17 = f_create_buffer(v0, 2, (t_15 * INT64_C(8)), 0, ((tn_str *)&s_16));
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_10, 0)) tn_panic(1, 16492003420, t_13, l_10);
((int64_t *)d_10)[t_13] = ((int64_t)t_17);
int64_t t_18 = ((int64_t)v5 + (int64_t)0);
tn_arr * t_19 = tn_del_arr_new(0, 0, 1, 5158, 16492003421);
int32_t t_20 = f_create_texture(v0, v3, t_19);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_10, 0)) tn_panic(1, 16492003421, t_18, l_10);
((int64_t *)d_10)[t_18] = ((int64_t)t_20);
} else {
int64_t t_21 = ((int64_t)v5 + (int64_t)0);
tn_arr * t_22 = tn_del_arr_new(0, 0, 1, 5158, 16492003423);
int32_t t_23 = f_create_texture(v0, v3, t_22);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_10, 0)) tn_panic(1, 16492003423, t_21, l_10);
((int64_t *)d_10)[t_21] = ((int64_t)t_23);
int64_t t_24 = ((int64_t)v5 + (int64_t)1);
tn_arr * t_25 = tn_arr_new(1, 4, 16492003424);
((uint32_t *)t_25->p)[0] = INT64_C(0);
static const struct { int32_t len; char d[30]; } s_26 = { 29, { 83,112,101,99,116,114,97,70,88,32,108,105,118,101,32,112,97,114,116,105,99,108,101,32,99,111,117,110,116,0 } };
int32_t t_27 = f_create_words(v0, 2, t_25, 1, ((tn_str *)&s_26));
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_10, 0)) tn_panic(1, 16492003424, t_24, l_10);
((int64_t *)d_10)[t_24] = ((int64_t)t_27);
int64_t t_28 = ((int64_t)v5 + (int64_t)2);
tn_arr * t_29 = tn_arr_new(5, 4, 16492003425);
((uint32_t *)t_29->p)[0] = INT64_C(6);
((uint32_t *)t_29->p)[1] = INT64_C(0);
((uint32_t *)t_29->p)[2] = INT64_C(0);
((uint32_t *)t_29->p)[3] = INT64_C(0);
((uint32_t *)t_29->p)[4] = INT64_C(0);
static const struct { int32_t len; char d[33]; } s_30 = { 32, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,105,110,100,105,114,101,99,116,32,97,114,103,117,109,101,110,116,115,0 } };
int32_t t_31 = f_create_words(v0, 2, t_29, 0, ((tn_str *)&s_30));
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_10, 0)) tn_panic(1, 16492003425, t_28, l_10);
((int64_t *)d_10)[t_28] = ((int64_t)t_31);
int64_t t_32 = ((int64_t)v5 + (int64_t)2);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_10, 0)) tn_panic(1, 16492003426, t_32, l_10);
int64_t t_33 = ((int64_t *)d_10)[t_32];
if ((t_33 == INT64_C(0))) {
int32_t t_34 = 13;
tn_release(mark); tn_del_out(dr_1); return t_34;
}
}
int64_t t_35 = ((int64_t)v5 + (int64_t)1);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_10, 0)) tn_panic(1, 16492003428, t_35, l_10);
int64_t t_36 = ((int64_t *)d_10)[t_35];
uint8_t t_37 = (t_36 == INT64_C(0));
if (!t_37) {
int64_t t_38 = ((int64_t)v5 + (int64_t)0);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_10, 0)) tn_panic(1, 16492003428, t_38, l_10);
int64_t t_39 = ((int64_t *)d_10)[t_38];
t_37 = (t_39 == INT64_C(0));
}
if (t_37) {
int32_t t_40;
uint8_t t_41 = v2;
switch (t_41) {
case INT64_C(1):
{
t_40 = 3;
break;
}
default: {
t_40 = 13;
break;
}
}
int32_t t_42 = t_40;
tn_release(mark); tn_del_out(dr_1); return t_42;
}
}
tn_release(m_11); tn_del_round(dr_12);
}
 tn_del_out(dr_12);
int32_t t_43 = 0;
tn_release(mark); tn_del_out(dr_1); return t_43;
}
static void f_drop_order(S_gpu_Gpu * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int64_t l_1 = v1->len; void *d_1 = (void *)v1->p;
{
for (v2 = 0; v2 < 3; v2++) {
v3 = (4 + (v2 * 5));
int64_t t_2 = ((int64_t)v3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)l_1, 0)) tn_panic(1, 16492003436, t_2, l_1);
int64_t t_3 = ((int64_t *)d_1)[t_2];
if ((t_3 != INT64_C(0))) {
int64_t t_4 = ((int64_t)v3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_1, 0)) tn_panic(1, 16492003436, t_4, l_1);
int64_t t_5 = ((int64_t *)d_1)[t_4];
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 16492003436, t_5, 4);
f_destroy_texture(v0, ((int32_t)t_5));
}
int64_t t_6 = ((int64_t)v3 + (int64_t)1);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_1, 0)) tn_panic(1, 16492003437, t_6, l_1);
int64_t t_7 = ((int64_t *)d_1)[t_6];
if ((t_7 != INT64_C(0))) {
int64_t t_8 = ((int64_t)v3 + (int64_t)1);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_1, 0)) tn_panic(1, 16492003437, t_8, l_1);
int64_t t_9 = ((int64_t *)d_1)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16492003437, t_9, 4);
f_destroy_buffer(v0, ((int32_t)t_9));
}
int64_t t_10 = ((int64_t)v3 + (int64_t)2);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_1, 0)) tn_panic(1, 16492003438, t_10, l_1);
int64_t t_11 = ((int64_t *)d_1)[t_10];
if ((t_11 != INT64_C(0))) {
int64_t t_12 = ((int64_t)v3 + (int64_t)2);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_1, 0)) tn_panic(1, 16492003438, t_12, l_1);
int64_t t_13 = ((int64_t *)d_1)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 16492003438, t_13, 4);
f_destroy_buffer(v0, ((int32_t)t_13));
}
}

}

int64_t t_14 = (int64_t)3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003440, t_14, v1->len);
int64_t t_15 = ((int64_t *)v1->p)[t_14];
uint8_t t_16 = (t_15 != INT64_C(0));
if (t_16) {
int64_t t_17 = (int64_t)2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003440, t_17, v1->len);
int64_t t_18 = ((int64_t *)v1->p)[t_17];
t_16 = (t_18 != INT64_C(0));
}
if (t_16) {
int64_t t_19 = (int64_t)2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003440, t_19, v1->len);
int64_t t_20 = ((int64_t *)v1->p)[t_19];
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 16492003440, t_20, 4);
f_destroy_compute(v0, ((int32_t)t_20));
}
int64_t l_21 = v1->len; void *d_21 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 19, l_21), 1), 1, 1.0)) {
for (v4 = 0; v4 < 19; v4++) {
int64_t t_22 = (int64_t)v4;
((int64_t *)d_21)[t_22] = INT64_C(0);
}
} else {
for (v4 = 0; v4 < 19; v4++) {
int64_t t_23 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_21, 0)) tn_panic(1, 16492003441, t_23, l_21);
((int64_t *)d_21)[t_23] = INT64_C(0);
}

}

}
static inline int64_t f_order_bytes(tn_arr * v0) {
int64_t v1;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003445, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if ((t_2 == INT64_C(0))) {
return INT64_C(0);
}
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003446, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
int32_t t_5 = f_rows_of_particle_pool(t_4);
v1 = ((((int64_t)INT64_C(256)) * ((int64_t)t_5)) * INT64_C(16));
int64_t t_6;
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003447, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
uint8_t t_9 = (t_8 != INT64_C(0));
switch (t_9) {
case INT64_C(1):
{
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003447, t_10, v0->len);
int64_t t_11 = ((int64_t *)v0->p)[t_10];
t_6 = (t_11 * INT64_C(8));
break;
}
default: {
t_6 = (INT64_C(4) + INT64_C(20));
break;
}
}
return (INT64_C(3) * (v1 + t_6));
}
static inline int32_t f__frame_particle_draw(S_gpu_Gpu * v0, tn_arr * v1) {
int64_t v2;
int64_t t_1 = f_frame_gpu(v0);
v2 = t_1;
int32_t t_2;
uint8_t t_3 = (v2 == INT64_C(0));
switch (t_3) {
case INT64_C(1):
{
t_2 = 0;
break;
}
default: {
int64_t t_4 = INT64_C(3);
t_2 = (4 + (((int32_t)(v2 % t_4)) * 5));
break;
}
}
return t_2;
}
static inline uint8_t f__fits_particle_draw(tn_arr * v0, tn_arr * v1) {
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003456, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
uint8_t t_3 = (t_2 != INT64_C(0));
if (t_3) {
int64_t t_4 = (int64_t)31;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003456, t_4, v1->len);
int64_t t_5 = ((int64_t *)v1->p)[t_4];
t_3 = (t_5 != INT64_C(0));
}
uint8_t t_6 = t_3;
if (t_6) {
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003456, t_7, v1->len);
int64_t t_8 = ((int64_t *)v1->p)[t_7];
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003456, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
t_6 = (t_8 == t_10);
}
return t_6;
}
static inline uint8_t f_is_made(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
uint8_t t_1 = f__fits_particle_draw(v1, v2);
if ((!t_1)) {
return 0;
}
int32_t t_2 = f__frame_particle_draw(v0, v1);
v3 = t_2;
uint8_t t_3 = (v3 != 0);
if (t_3) {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_4), 0)) tn_panic(217, 16492003462, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003462, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
int64_t t_7 = f_frame_gpu(v0);
t_3 = (t_6 == t_7);
}
uint8_t t_8 = t_3;
if (t_8) {
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_9), 0)) tn_panic(217, 16492003462, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003462, t_10, v1->len);
int64_t t_11 = ((int64_t *)v1->p)[t_10];
int64_t t_12 = (int64_t)2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003462, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
t_8 = (t_11 == t_13);
}
return t_8;
}
static inline int32_t f__finish_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_1), 0)) tn_panic(217, 16492003466, 0, 0);
int64_t t_2 = (int64_t)t_1;
int64_t t_3 = f_frame_gpu(v0);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003466, t_2, v1->len);
((int64_t *)v1->p)[t_2] = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_4), 0)) tn_panic(217, 16492003467, 0, 0);
int64_t t_5 = (int64_t)t_4;
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003467, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003467, t_5, v1->len);
((int64_t *)v1->p)[t_5] = t_7;
return 0;
}
static inline int32_t f_pack_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
tn_arr * v4;
int32_t v5;
uint8_t v6;
uint8_t t_1 = f__fits_particle_draw(v1, v2);
uint8_t t_2 = (!t_1);
if (!t_2) {
int64_t t_3 = f_frame_gpu(v0);
t_2 = (t_3 == INT64_C(0));
}
if (t_2) {
return (-1);
}
int32_t t_4 = f__frame_particle_draw(v0, v1);
v3 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_5), 0)) tn_panic(217, 16492003475, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003475, t_6, v1->len);
((int64_t *)v1->p)[t_6] = INT64_C(0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_7), 0)) tn_panic(217, 16492003476, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003476, t_8, v1->len);
((int64_t *)v1->p)[t_8] = INT64_C(0);
uint8_t t_9 = f_can_update_shared(v0);
if ((!t_9)) {
return 14;
}
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_10), 0)) tn_panic(217, 16492003478, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003478, t_11, v1->len);
int64_t t_12 = ((int64_t *)v1->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 16492003478, t_12, 4);
tn_arr * t_13 = tn_arr_new(1, 4, 16492003478);
((uint32_t *)t_13->p)[0] = INT64_C(0);
f_update_words(v0, ((int32_t)t_12), t_13, INT64_C(1), INT64_C(0));
tn_arr * t_14 = tn_arr_fill(4, &(uint32_t){ INT64_C(0) }, 4, 16492003479);
v4 = t_14;
int64_t t_15 = (int64_t)0;
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003480, t_16, v1->len);
int64_t t_17 = ((int64_t *)v1->p)[t_16];
if (__builtin_expect((uint32_t)t_17 != t_17, 0)) tn_panic(17, 16492003480, t_17, 5);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003480, t_15, v4->len);
((uint32_t *)v4->p)[t_15] = t_17;
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003481, t_18, v4->len);
((uint32_t *)v4->p)[t_18] = INT64_C(256);
int64_t l_19 = v4->len; void *d_19 = (void *)v4->p;
int64_t l_20 = v1->len; void *d_20 = (void *)v1->p;
int64_t l_21 = v2->len; void *d_21 = (void *)v2->p;
{
for (v5 = 0; v5 < 2; v5++) {
int64_t t_22 = (int64_t)2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_19, 0)) tn_panic(1, 16492003483, t_22, l_19);
((uint32_t *)d_19)[t_22] = ((int64_t)v5);
int64_t t_23 = (int64_t)2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_20, 0)) tn_panic(1, 16492003484, t_23, l_20);
int64_t t_24 = ((int64_t *)d_20)[t_23];
if (__builtin_expect((int32_t)t_24 != t_24, 0)) tn_panic(17, 16492003484, t_24, 4);
uint8_t t_25 = f_begin_compute(v0, ((int32_t)t_24));
if ((!t_25)) {
return 15;
}
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_26), 0)) tn_panic(217, 16492003485, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_20, 0)) tn_panic(1, 16492003485, t_27, l_20);
int64_t t_28 = ((int64_t *)d_20)[t_27];
if (__builtin_expect((int32_t)t_28 != t_28, 0)) tn_panic(17, 16492003485, t_28, 4);
f_compute_buffer(v0, 0, ((int32_t)t_28));
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_29), 0)) tn_panic(217, 16492003486, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_20, 0)) tn_panic(1, 16492003486, t_30, l_20);
int64_t t_31 = ((int64_t *)d_20)[t_30];
if (__builtin_expect((int32_t)t_31 != t_31, 0)) tn_panic(17, 16492003486, t_31, 4);
f_compute_buffer(v0, 1, ((int32_t)t_31));
int64_t t_32 = ((int64_t)v3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_20, 0)) tn_panic(1, 16492003487, t_32, l_20);
int64_t t_33 = ((int64_t *)d_20)[t_32];
if (__builtin_expect((int32_t)t_33 != t_33, 0)) tn_panic(17, 16492003487, t_33, 4);
uint8_t t_34 = f_compute_image(v0, 0, ((int32_t)t_33));
v6 = t_34;
int64_t t_35 = (int64_t)2;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_21, 0)) tn_panic(1, 16492003488, t_35, l_21);
int64_t t_36 = ((int64_t *)d_21)[t_35];
if (__builtin_expect((int32_t)t_36 != t_36, 0)) tn_panic(17, 16492003488, t_36, 4);
f_compute_texture(v0, 1, ((int32_t)t_36));
f_compute_words(v0, v4);
if (v6) {
int64_t t_37;
uint8_t t_38 = (v5 == 0);
switch (t_38) {
case INT64_C(1):
{
int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_20, 0)) tn_panic(1, 16492003490, t_39, l_20);
int64_t t_40 = ((int64_t *)d_20)[t_39];
t_37 = t_40;
break;
}
default: {
t_37 = INT64_C(1);
break;
}
}
uint8_t t_41 = f_dispatch_gpu(v0, t_37, INT64_C(1));
}
f_end_compute(v0);
if ((!v6)) {
return 16;
}
}

}

int32_t t_42 = f__finish_particle_draw(v0, v1, v2, v3);
return t_42;
}
static inline uint8_t f__is_finite_particle_draw(S_vectors_Vec v0) {
float t_1 = v0.f0;
float t_2 = v0.f0;
uint8_t t_3 = ((t_1 - t_2) == (0.0f));
if (t_3) {
float t_4 = v0.f1;
float t_5 = v0.f1;
t_3 = ((t_4 - t_5) == (0.0f));
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
float t_8 = v0.f2;
t_6 = ((t_7 - t_8) == (0.0f));
}
return t_6;
}
static inline int32_t f_sort_far_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, S_vectors_Vec v3, S_vectors_Vec v4) {
int32_t v5;
float v6;
S_vectors_Vec v7;
tn_arr * v8;
tn_arr * v9;
int32_t v10;
int32_t v11;
int64_t v12;
int64_t v13;
uint8_t t_1 = f__fits_particle_draw(v1, v2);
uint8_t t_2 = (!t_1);
if (!t_2) {
int64_t t_3 = f_frame_gpu(v0);
t_2 = (t_3 == INT64_C(0));
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f_can_update_shared(v0);
t_4 = (!t_5);
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = f__is_finite_particle_draw(v3);
t_6 = (!t_7);
}
uint8_t t_8 = t_6;
if (!t_8) {
uint8_t t_9 = f__is_finite_particle_draw(v4);
t_8 = (!t_9);
}
if (t_8) {
return (-1);
}
int32_t t_10 = f__frame_particle_draw(v0, v1);
v5 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v5, 3, &t_11), 0)) tn_panic(217, 16492003503, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003503, t_12, v1->len);
((int64_t *)v1->p)[t_12] = INT64_C(0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, 4, &t_13), 0)) tn_panic(217, 16492003504, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003504, t_14, v1->len);
((int64_t *)v1->p)[t_14] = INT64_C(0);
float t_15 = f_dot_vectors(v4, v4);
float t_16 = sqrtf(t_15);
v6 = t_16;
uint8_t t_17 = (!(v6 > (1e-6f)));
if (!t_17) {
t_17 = ((v6 - v6) != (0.0f));
}
if (t_17) {
return 4;
}
S_vectors_Vec t_18 = f___vectors_n_2(v4, ((1.0f) / v6));
v7 = t_18;
tn_arr * t_19 = tn_arr_fill(16, &(uint32_t){ INT64_C(0) }, 4, 16492003508);
v8 = t_19;
float t_20 = v3.f0;
float t_21 = v3.f1;
float t_22 = v3.f2;
float t_23 = v7.f0;
float t_24 = v7.f1;
float t_25 = v7.f2;
tn_arr * t_26 = tn_del_arr_new(0, 8, 4, 5166, 16492003509);
((float *)t_26->p)[0] = t_20;
((float *)t_26->p)[1] = t_21;
((float *)t_26->p)[2] = t_22;
((float *)t_26->p)[3] = (0.0f);
((float *)t_26->p)[4] = t_23;
((float *)t_26->p)[5] = t_24;
((float *)t_26->p)[6] = t_25;
((float *)t_26->p)[7] = (0.0f);
v9 = t_26;
int64_t l_27 = v8->len; void *d_27 = (void *)v8->p;
int64_t l_28 = v9->len; void *d_28 = (void *)v9->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 8, l_27) && tn_fits(INT64_C(0), 0, 8, l_28), 1), 1, 1.0)) {
for (v10 = 0; v10 < 8; v10++) {
int64_t t_29 = (int64_t)v10;
float t_30 = ((float *)d_28)[(int64_t)v10];
int64_t t_31 = f_shader_x_bcu_float(t_30);
if (__builtin_expect((uint32_t)t_31 != t_31, 0)) tn_panic(17, 16492003510, t_31, 5);
((uint32_t *)d_27)[t_29] = t_31;
}
} else {
for (v10 = 0; v10 < 8; v10++) {
int64_t t_32 = (int64_t)v10;
int64_t t_33 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_28, 0)) tn_panic(1, 16492003510, t_33, l_28);
float t_34 = ((float *)d_28)[t_33];
int64_t t_35 = f_shader_x_bcu_float(t_34);
if (__builtin_expect((uint32_t)t_35 != t_35, 0)) tn_panic(17, 16492003510, t_35, 5);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_27, 0)) tn_panic(1, 16492003510, t_32, l_27);
((uint32_t *)d_27)[t_32] = t_35;
}

}

int64_t t_36 = (int64_t)8;
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003511, t_37, v1->len);
int64_t t_38 = ((int64_t *)v1->p)[t_37];
if (__builtin_expect((uint32_t)t_38 != t_38, 0)) tn_panic(17, 16492003511, t_38, 5);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v8->len, 0)) tn_panic(1, 16492003511, t_36, v8->len);
((uint32_t *)v8->p)[t_36] = t_38;
int64_t t_39 = (int64_t)9;
int64_t t_40 = (int64_t)1;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003512, t_40, v1->len);
int64_t t_41 = ((int64_t *)v1->p)[t_40];
if (__builtin_expect((uint32_t)t_41 != t_41, 0)) tn_panic(17, 16492003512, t_41, 5);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v8->len, 0)) tn_panic(1, 16492003512, t_39, v8->len);
((uint32_t *)v8->p)[t_39] = t_41;
int64_t t_42 = (int64_t)10;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v8->len, 0)) tn_panic(1, 16492003513, t_42, v8->len);
((uint32_t *)v8->p)[t_42] = INT64_C(256);
int64_t t_43 = (int64_t)1;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003514, t_43, v1->len);
int64_t t_44 = ((int64_t *)v1->p)[t_43];
int32_t t_45 = f__sort_pass(v0, v1, v2, v5, v8, 0, INT64_C(0), INT64_C(0), t_44);
v11 = t_45;
v12 = INT64_C(2);
int64_t l_46 = v1->len; void *d_46 = (void *)v1->p;
for (;;) {
uint8_t t_47 = (v11 == 0);
if (t_47) {
int64_t t_48 = (int64_t)1;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_46, 0)) tn_panic(1, 16492003516, t_48, l_46);
int64_t t_49 = ((int64_t *)d_46)[t_48];
t_47 = (v12 <= t_49);
}
if (!t_47) break;
int64_t t_50 = INT64_C(2);
v13 = (v12 / t_50);
for (;;) {
uint8_t t_51 = (v11 == 0);
if (t_51) {
t_51 = (v13 > INT64_C(0));
}
if (!t_51) break;
int64_t t_52 = (int64_t)1;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_46, 0)) tn_panic(1, 16492003519, t_52, l_46);
int64_t t_53 = ((int64_t *)d_46)[t_52];
int64_t t_54 = INT64_C(2);
int32_t t_55 = f__sort_pass(v0, v1, v2, v5, v8, 1, v12, v13, (t_53 / t_54));
v11 = t_55;
int64_t t_56 = INT64_C(2);
v13 = (v13 / t_56);
}


v12 = (v12 * INT64_C(2));
}


if ((v11 == 0)) {
int64_t t_57 = (int64_t)0;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003524, t_57, v1->len);
int64_t t_58 = ((int64_t *)v1->p)[t_57];
int32_t t_59 = f__sort_pass(v0, v1, v2, v5, v8, 2, INT64_C(0), INT64_C(0), t_58);
v11 = t_59;
}
int32_t t_60;
uint8_t t_61 = (v11 != 0);
switch (t_61) {
case INT64_C(1):
{
t_60 = v11;
break;
}
default: {
int32_t t_62 = f__finish_particle_draw(v0, v1, v2, v5);
t_60 = t_62;
break;
}
}
return t_60;
}
static inline int32_t f__sort_pass(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, int32_t v5, int64_t v6, int64_t v7, int64_t v8) {
uint8_t v9;
int64_t t_1 = (int64_t)11;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16492003529, v6, 5);
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003529, t_1, v4->len);
((uint32_t *)v4->p)[t_1] = v6;
int64_t t_2 = (int64_t)12;
if (__builtin_expect((uint32_t)v7 != v7, 0)) tn_panic(17, 16492003530, v7, 5);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003530, t_2, v4->len);
((uint32_t *)v4->p)[t_2] = v7;
int64_t t_3 = (int64_t)13;
int64_t t_4 = ((int64_t)v5);
if (__builtin_expect((uint32_t)t_4 != t_4, 0)) tn_panic(17, 16492003531, t_4, 5);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003531, t_3, v4->len);
((uint32_t *)v4->p)[t_3] = t_4;
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003532, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16492003532, t_6, 4);
uint8_t t_7 = f_begin_compute(v0, ((int32_t)t_6));
if ((!t_7)) {
return 5;
}
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_8), 0)) tn_panic(217, 16492003533, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003533, t_9, v1->len);
int64_t t_10 = ((int64_t *)v1->p)[t_9];
if (__builtin_expect((int32_t)t_10 != t_10, 0)) tn_panic(17, 16492003533, t_10, 4);
f_compute_buffer(v0, 0, ((int32_t)t_10));
int64_t t_11 = ((int64_t)v3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003534, t_11, v1->len);
int64_t t_12 = ((int64_t *)v1->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 16492003534, t_12, 4);
uint8_t t_13 = f_compute_image(v0, 0, ((int32_t)t_12));
v9 = t_13;
int64_t t_14 = (int64_t)2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003535, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 16492003535, t_15, 4);
f_compute_texture(v0, 1, ((int32_t)t_15));
f_compute_words(v0, v4);
if (v9) {
uint8_t t_16 = f_dispatch_gpu(v0, v8, INT64_C(1));
}
f_end_compute(v0);
int32_t t_17;
uint8_t t_18 = v9;
switch (t_18) {
case INT64_C(1):
{
t_17 = 0;
break;
}
default: {
t_17 = 6;
break;
}
}
return t_17;
}
static inline uint8_t f__within_particle_draw(float v0, float v1, float v2) {
uint8_t t_1 = (v0 >= v1);
if (t_1) {
t_1 = (v0 <= v2);
}
return t_1;
}
static inline uint8_t f_is_look(tn_arr * v0) {
int32_t v1;
S_vectors_Vec v2;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 14, l_1), 1), 1, 1.0)) {
for (v1 = 0; v1 < 14; v1++) {
float t_2 = ((float *)d_1)[(int64_t)v1];
float t_3 = ((float *)d_1)[(int64_t)v1];
if (((t_2 - t_3) != (0.0f))) {
return 0;
}
}
} else {
for (v1 = 0; v1 < 14; v1++) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_1, 0)) tn_panic(1, 16492003566, t_4, l_1);
float t_5 = ((float *)d_1)[t_4];
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_1, 0)) tn_panic(1, 16492003566, t_6, l_1);
float t_7 = ((float *)d_1)[t_6];
if (((t_5 - t_7) != (0.0f))) {
return 0;
}
}

}

int64_t t_8 = (int64_t)7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003568, t_8, v0->len);
float t_9 = ((float *)v0->p)[t_8];
int64_t t_10 = ((int64_t)7 + (int64_t)1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003568, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
int64_t t_12 = ((int64_t)7 + (int64_t)2);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003568, t_12, v0->len);
float t_13 = ((float *)v0->p)[t_12];
S_vectors_Vec t_14 = f_vec_vectors(t_9, t_11, t_13);
v2 = t_14;
int64_t t_15 = (int64_t)3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003569, t_15, v0->len);
float t_16 = ((float *)v0->p)[t_15];
uint8_t t_17 = ((uint8_t)tn_lt_f32((0.0f), t_16));
if (t_17) {
int64_t t_18 = (int64_t)3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003569, t_18, v0->len);
float t_19 = ((float *)v0->p)[t_18];
t_17 = (t_19 <= (1000.0f));
}
uint8_t t_20 = t_17;
if (t_20) {
int64_t t_21 = (int64_t)5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003569, t_21, v0->len);
float t_22 = ((float *)v0->p)[t_21];
uint8_t t_23 = (t_22 == (0.0f));
if (!t_23) {
int64_t t_24 = (int64_t)5;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003569, t_24, v0->len);
float t_25 = ((float *)v0->p)[t_24];
t_23 = (t_25 == (8.0f));
}
uint8_t t_26 = t_23;
if (!t_26) {
int64_t t_27 = (int64_t)5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003569, t_27, v0->len);
float t_28 = ((float *)v0->p)[t_27];
t_26 = (t_28 == (9.0f));
}
t_20 = t_26;
}
uint8_t t_29 = t_20;
if (t_29) {
int64_t t_30 = (int64_t)6;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003569, t_30, v0->len);
float t_31 = ((float *)v0->p)[t_30];
uint8_t t_32 = f__within_particle_draw(t_31, (0.01f), (1.0f));
t_29 = t_32;
}
uint8_t t_33 = t_29;
if (t_33) {
int64_t t_34 = (int64_t)10;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003570, t_34, v0->len);
float t_35 = ((float *)v0->p)[t_34];
uint8_t t_36 = f__within_particle_draw(t_35, (0.0f), (1.0f));
t_33 = t_36;
}
uint8_t t_37 = t_33;
if (t_37) {
int64_t t_38 = (int64_t)11;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003570, t_38, v0->len);
float t_39 = ((float *)v0->p)[t_38];
uint8_t t_40 = f__within_particle_draw(t_39, (0.0f), (8.0f));
t_37 = t_40;
}
uint8_t t_41 = t_37;
if (t_41) {
int64_t t_42 = (int64_t)13;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003570, t_42, v0->len);
float t_43 = ((float *)v0->p)[t_42];
t_41 = (t_43 <= (16777215.0f));
}
uint8_t t_44 = t_41;
if (t_44) {
float t_45 = f_dot_vectors(v2, v2);
uint8_t t_46 = f__within_particle_draw(t_45, (1e-8f), (100000000.0f));
t_44 = t_46;
}
return t_44;
}
static inline uint8_t f_needs_names(tn_arr * v0) {
int64_t t_1 = (int64_t)5;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003574, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
uint8_t t_3 = (t_2 != (0.0f));
if (t_3) {
int64_t t_4 = (int64_t)10;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003574, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
uint8_t t_6 = ((uint8_t)tn_lt_f32((0.0f), t_5));
if (!t_6) {
int64_t t_7 = (int64_t)11;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003574, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
t_6 = ((uint8_t)tn_lt_f32((0.0f), t_8));
}
t_3 = t_6;
}
return t_3;
}
static tn_arr * f__spots_particle_draw(tn_arr * v0, tn_arr * v1, uint8_t v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_arr * t_1 = tn_del_arr_fill(32, &(float){ (0.0f) }, 4, 5166, 16492003648);
v3 = t_1;
int64_t l_2 = v3->len; void *d_2 = (void *)v3->p;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 16, l_2) && tn_fits(INT64_C(0), 0, 16, l_3), 1), 1, 1.0)) {
for (v4 = 0; v4 < 16; v4++) {
int64_t t_4 = (int64_t)v4;
float t_5 = ((float *)d_3)[(int64_t)v4];
((float *)d_2)[t_4] = t_5;
}
} else {
for (v4 = 0; v4 < 16; v4++) {
int64_t t_6 = (int64_t)v4;
int64_t t_7 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 16492003649, t_7, l_3);
float t_8 = ((float *)d_3)[t_7];
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 16492003649, t_6, l_2);
((float *)d_2)[t_6] = t_8;
}

}

int64_t l_9 = v3->len; void *d_9 = (void *)v3->p;
int64_t l_10 = v0->len; void *d_10 = (void *)v0->p;
int64_t t_11 = 16;
int64_t t_12 = INT64_C(0) + t_11;
int64_t t_13 = 16;
int64_t t_14 = INT64_C(0) + t_13;
int64_t t_15 = 20;
int64_t t_16 = INT64_C(0) + t_15;
int64_t t_17 = 19;
int64_t t_18 = INT64_C(0) + t_17;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_12, 0, 3, l_9) && tn_fits(t_14, 0, 3, l_10) && tn_fits(t_16, 0, 3, l_9) && tn_fits(t_18, 0, 3, l_10), 1), 1, 1.0)) {
for (v5 = 0; v5 < 3; v5++) {
int64_t t_19 = ((int64_t)16 + (int64_t)v5);
float t_20 = ((float *)d_10)[((int64_t)16 + (int64_t)v5)];
((float *)d_9)[t_19] = t_20;
int64_t t_21 = ((int64_t)20 + (int64_t)v5);
float t_22 = ((float *)d_10)[((int64_t)19 + (int64_t)v5)];
((float *)d_9)[t_21] = t_22;
}
} else {
for (v5 = 0; v5 < 3; v5++) {
int64_t t_23 = ((int64_t)16 + (int64_t)v5);
int64_t t_24 = ((int64_t)16 + (int64_t)v5);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_10, 0)) tn_panic(1, 16492003651, t_24, l_10);
float t_25 = ((float *)d_10)[t_24];
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_9, 0)) tn_panic(1, 16492003651, t_23, l_9);
((float *)d_9)[t_23] = t_25;
int64_t t_26 = ((int64_t)20 + (int64_t)v5);
int64_t t_27 = ((int64_t)19 + (int64_t)v5);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_10, 0)) tn_panic(1, 16492003652, t_27, l_10);
float t_28 = ((float *)d_10)[t_27];
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_9, 0)) tn_panic(1, 16492003652, t_26, l_9);
((float *)d_9)[t_26] = t_28;
}

}

int64_t l_29 = v3->len; void *d_29 = (void *)v3->p;
int64_t l_30 = v1->len; void *d_30 = (void *)v1->p;
int64_t t_31 = 24;
int64_t t_32 = INT64_C(0) + t_31;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_32, 0, 4, l_29) && tn_fits(INT64_C(0), 0, 4, l_30), 1), 1, 1.0)) {
for (v6 = 0; v6 < 4; v6++) {
int64_t t_33 = ((int64_t)24 + (int64_t)v6);
float t_34 = ((float *)d_30)[(int64_t)v6];
((float *)d_29)[t_33] = t_34;
}
} else {
for (v6 = 0; v6 < 4; v6++) {
int64_t t_35 = ((int64_t)24 + (int64_t)v6);
int64_t t_36 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_30, 0)) tn_panic(1, 16492003654, t_36, l_30);
float t_37 = ((float *)d_30)[t_36];
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_29, 0)) tn_panic(1, 16492003654, t_35, l_29);
((float *)d_29)[t_35] = t_37;
}

}

int64_t t_38 = (int64_t)28;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003655, t_38, v3->len);
((float *)v3->p)[t_38] = ((float)256);
int64_t t_39 = (int64_t)30;
int64_t t_40 = (int64_t)22;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003656, t_40, v0->len);
float t_41 = ((float *)v0->p)[t_40];
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003656, t_39, v3->len);
((float *)v3->p)[t_39] = t_41;
int64_t t_42 = (int64_t)31;
float t_43;
uint8_t t_44 = v2;
switch (t_44) {
case INT64_C(1):
{
t_43 = (1.0f);
break;
}
default: {
t_43 = (0.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003657, t_42, v3->len);
((float *)v3->p)[t_42] = t_43;
return v3;
}
static inline S_vec4 f__column_particle_draw(tn_arr * v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_1), 0)) tn_panic(217, 16492003661, 0, 0);
int64_t t_2 = (int64_t)t_1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003661, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_4), 0)) tn_panic(217, 16492003661, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 16492003661, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003661, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_8), 0)) tn_panic(217, 16492003661, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 2, &t_9), 0)) tn_panic(217, 16492003661, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003661, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_12), 0)) tn_panic(217, 16492003661, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 3, &t_13), 0)) tn_panic(217, 16492003661, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003661, t_14, v0->len);
float t_15 = ((float *)v0->p)[t_14];
S_vec4 t_16 = f_shader_new_vec4_float_float_float_float(t_3, t_7, t_11, t_15);
return t_16;
}
static tn_arr * f__crystals(tn_arr * v0, tn_arr * v1, uint8_t v2) {
tn_arr * v3;
S_mat4 v4;
S_mat4 v5;
S_mat4 v6;
int32_t v7;
int32_t v8;
float v9;
int32_t v10;
S_vectors_Vec v11;
S_vectors_Vec v12;
S_vectors_Vec v13;
tn_arr * v14;
int32_t v15;
tn_arr * t_1 = tn_del_arr_fill(56, &(float){ (0.0f) }, 4, 5166, 16492003664);
v3 = t_1;
S_vec4 t_2 = f__column_particle_draw(v0, 0);
S_vec4 t_3 = f__column_particle_draw(v0, 1);
S_vec4 t_4 = f__column_particle_draw(v0, 2);
S_vec4 t_5 = f__column_particle_draw(v0, 3);
S_mat4 t_6 = f_shader_new_mat4_vec4_vec4_vec4_vec4(t_2, t_3, t_4, t_5);
v4 = t_6;
S_mat4 t_7 = f_inverse_model_draft(v4);
v5 = t_7;
S_mat4 t_8 = f_shader_mul_mat4_mat4(v4, v5);
v6 = t_8;
int64_t l_9 = v3->len; void *d_9 = (void *)v3->p;
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
{
for (v7 = 0; v7 < 4; v7++) { tn_release(m_10); tn_del_round(dr_11);
char *m_12 = tn_mark();
int64_t dr_13 = tn_del_in();
int64_t t_14 = v7;
int64_t t_15 = 4;
int64_t t_16 = t_14 * t_15;
int64_t t_17 = INT64_C(0) + t_16;
int64_t t_18 = 16;
int64_t t_19 = v7;
int64_t t_20 = 4;
int64_t t_21 = t_19 * t_20;
int64_t t_22 = t_18 + t_21;
int64_t t_23 = INT64_C(0) + t_22;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_17, 0, 4, l_9) && tn_fits(t_23, 0, 4, l_9), 1), 1, 1.0)) {
for (v8 = 0; v8 < 4; v8++) { tn_release(m_12); tn_del_round(dr_13);
float t_24;
uint8_t t_25 = (v7 == v8);
switch (t_25) {
case INT64_C(1):
{
t_24 = (1.0f);
break;
}
default: {
t_24 = (0.0f);
break;
}
}
v9 = t_24;
static const struct { int32_t len; char d[5]; } s_26 = { 4, { 0,1,2,3,0 } };
int64_t t_27 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)((tn_str *)&s_26)->len, 0)) tn_panic(1, 16492003671, t_27, ((tn_str *)&s_26)->len);
int32_t t_28 = (uint8_t)((tn_str *)&s_26)->d[t_27];
S_vec4 t_29 = f_shader_at_mat4(v6, t_28);
static const struct { int32_t len; char d[5]; } s_30 = { 4, { 0,1,2,3,0 } };
int64_t t_31 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)((tn_str *)&s_30)->len, 0)) tn_panic(1, 16492003671, t_31, ((tn_str *)&s_30)->len);
int32_t t_32 = (uint8_t)((tn_str *)&s_30)->d[t_31];
float t_33 = f_shader_at_vec4(t_29, t_32);
float t_34 = (t_33 - v9);
float t_35 = fabsf(t_34);
uint8_t t_36 = (!(t_35 <= (0.02f)));
if (!t_36) {
static const struct { int32_t len; char d[5]; } s_37 = { 4, { 0,1,2,3,0 } };
int64_t t_38 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)((tn_str *)&s_37)->len, 0)) tn_panic(1, 16492003671, t_38, ((tn_str *)&s_37)->len);
int32_t t_39 = (uint8_t)((tn_str *)&s_37)->d[t_38];
S_vec4 t_40 = f_shader_at_mat4(v5, t_39);
static const struct { int32_t len; char d[5]; } s_41 = { 4, { 0,1,2,3,0 } };
int64_t t_42 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)((tn_str *)&s_41)->len, 0)) tn_panic(1, 16492003671, t_42, ((tn_str *)&s_41)->len);
int32_t t_43 = (uint8_t)((tn_str *)&s_41)->d[t_42];
float t_44 = f_shader_at_vec4(t_40, t_43);
static const struct { int32_t len; char d[5]; } s_45 = { 4, { 0,1,2,3,0 } };
int64_t t_46 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)((tn_str *)&s_45)->len, 0)) tn_panic(1, 16492003671, t_46, ((tn_str *)&s_45)->len);
int32_t t_47 = (uint8_t)((tn_str *)&s_45)->d[t_46];
S_vec4 t_48 = f_shader_at_mat4(v5, t_47);
static const struct { int32_t len; char d[5]; } s_49 = { 4, { 0,1,2,3,0 } };
int64_t t_50 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)((tn_str *)&s_49)->len, 0)) tn_panic(1, 16492003671, t_50, ((tn_str *)&s_49)->len);
int32_t t_51 = (uint8_t)((tn_str *)&s_49)->d[t_50];
float t_52 = f_shader_at_vec4(t_48, t_51);
t_36 = ((t_44 - t_52) != (0.0f));
}
uint8_t t_53 = t_36;
if (!t_53) {
static const struct { int32_t len; char d[5]; } s_54 = { 4, { 0,1,2,3,0 } };
int64_t t_55 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)((tn_str *)&s_54)->len, 0)) tn_panic(1, 16492003671, t_55, ((tn_str *)&s_54)->len);
int32_t t_56 = (uint8_t)((tn_str *)&s_54)->d[t_55];
S_vec4 t_57 = f_shader_at_mat4(v4, t_56);
static const struct { int32_t len; char d[5]; } s_58 = { 4, { 0,1,2,3,0 } };
int64_t t_59 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)((tn_str *)&s_58)->len, 0)) tn_panic(1, 16492003671, t_59, ((tn_str *)&s_58)->len);
int32_t t_60 = (uint8_t)((tn_str *)&s_58)->d[t_59];
float t_61 = f_shader_at_vec4(t_57, t_60);
static const struct { int32_t len; char d[5]; } s_62 = { 4, { 0,1,2,3,0 } };
int64_t t_63 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)((tn_str *)&s_62)->len, 0)) tn_panic(1, 16492003671, t_63, ((tn_str *)&s_62)->len);
int32_t t_64 = (uint8_t)((tn_str *)&s_62)->d[t_63];
S_vec4 t_65 = f_shader_at_mat4(v4, t_64);
static const struct { int32_t len; char d[5]; } s_66 = { 4, { 0,1,2,3,0 } };
int64_t t_67 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)((tn_str *)&s_66)->len, 0)) tn_panic(1, 16492003671, t_67, ((tn_str *)&s_66)->len);
int32_t t_68 = (uint8_t)((tn_str *)&s_66)->d[t_67];
float t_69 = f_shader_at_vec4(t_65, t_68);
t_53 = ((t_61 - t_69) != (0.0f));
}
if (t_53) {
tn_arr * t_70 = tn_del_arr_new(0, 0, 4, 5166, 16492003671);
tn_arr * t_71 = t_70;
tn_del_out(dr_11);
return t_71;
}
int64_t t_72 = (((int64_t)v7 * (int64_t)4) + (int64_t)v8);
static const struct { int32_t len; char d[5]; } s_73 = { 4, { 0,1,2,3,0 } };
int64_t t_74 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)((tn_str *)&s_73)->len, 0)) tn_panic(1, 16492003672, t_74, ((tn_str *)&s_73)->len);
int32_t t_75 = (uint8_t)((tn_str *)&s_73)->d[t_74];
S_vec4 t_76 = f_shader_at_mat4(v4, t_75);
static const struct { int32_t len; char d[5]; } s_77 = { 4, { 0,1,2,3,0 } };
int64_t t_78 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)((tn_str *)&s_77)->len, 0)) tn_panic(1, 16492003672, t_78, ((tn_str *)&s_77)->len);
int32_t t_79 = (uint8_t)((tn_str *)&s_77)->d[t_78];
float t_80 = f_shader_at_vec4(t_76, t_79);
((float *)d_9)[t_72] = t_80;
int64_t t_81 = (((int64_t)16 + ((int64_t)v7 * (int64_t)4)) + (int64_t)v8);
static const struct { int32_t len; char d[5]; } s_82 = { 4, { 0,1,2,3,0 } };
int64_t t_83 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)((tn_str *)&s_82)->len, 0)) tn_panic(1, 16492003673, t_83, ((tn_str *)&s_82)->len);
int32_t t_84 = (uint8_t)((tn_str *)&s_82)->d[t_83];
S_vec4 t_85 = f_shader_at_mat4(v5, t_84);
static const struct { int32_t len; char d[5]; } s_86 = { 4, { 0,1,2,3,0 } };
int64_t t_87 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)((tn_str *)&s_86)->len, 0)) tn_panic(1, 16492003673, t_87, ((tn_str *)&s_86)->len);
int32_t t_88 = (uint8_t)((tn_str *)&s_86)->d[t_87];
float t_89 = f_shader_at_vec4(t_85, t_88);
((float *)d_9)[t_81] = t_89;
}
} else {
for (v8 = 0; v8 < 4; v8++) { tn_release(m_12); tn_del_round(dr_13);
float t_90;
uint8_t t_91 = (v7 == v8);
switch (t_91) {
case INT64_C(1):
{
t_90 = (1.0f);
break;
}
default: {
t_90 = (0.0f);
break;
}
}
v9 = t_90;
static const struct { int32_t len; char d[5]; } s_92 = { 4, { 0,1,2,3,0 } };
int64_t t_93 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)((tn_str *)&s_92)->len, 0)) tn_panic(1, 16492003671, t_93, ((tn_str *)&s_92)->len);
int32_t t_94 = (uint8_t)((tn_str *)&s_92)->d[t_93];
S_vec4 t_95 = f_shader_at_mat4(v6, t_94);
static const struct { int32_t len; char d[5]; } s_96 = { 4, { 0,1,2,3,0 } };
int64_t t_97 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)((tn_str *)&s_96)->len, 0)) tn_panic(1, 16492003671, t_97, ((tn_str *)&s_96)->len);
int32_t t_98 = (uint8_t)((tn_str *)&s_96)->d[t_97];
float t_99 = f_shader_at_vec4(t_95, t_98);
float t_100 = (t_99 - v9);
float t_101 = fabsf(t_100);
uint8_t t_102 = (!(t_101 <= (0.02f)));
if (!t_102) {
static const struct { int32_t len; char d[5]; } s_103 = { 4, { 0,1,2,3,0 } };
int64_t t_104 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)((tn_str *)&s_103)->len, 0)) tn_panic(1, 16492003671, t_104, ((tn_str *)&s_103)->len);
int32_t t_105 = (uint8_t)((tn_str *)&s_103)->d[t_104];
S_vec4 t_106 = f_shader_at_mat4(v5, t_105);
static const struct { int32_t len; char d[5]; } s_107 = { 4, { 0,1,2,3,0 } };
int64_t t_108 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)((tn_str *)&s_107)->len, 0)) tn_panic(1, 16492003671, t_108, ((tn_str *)&s_107)->len);
int32_t t_109 = (uint8_t)((tn_str *)&s_107)->d[t_108];
float t_110 = f_shader_at_vec4(t_106, t_109);
static const struct { int32_t len; char d[5]; } s_111 = { 4, { 0,1,2,3,0 } };
int64_t t_112 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)((tn_str *)&s_111)->len, 0)) tn_panic(1, 16492003671, t_112, ((tn_str *)&s_111)->len);
int32_t t_113 = (uint8_t)((tn_str *)&s_111)->d[t_112];
S_vec4 t_114 = f_shader_at_mat4(v5, t_113);
static const struct { int32_t len; char d[5]; } s_115 = { 4, { 0,1,2,3,0 } };
int64_t t_116 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)((tn_str *)&s_115)->len, 0)) tn_panic(1, 16492003671, t_116, ((tn_str *)&s_115)->len);
int32_t t_117 = (uint8_t)((tn_str *)&s_115)->d[t_116];
float t_118 = f_shader_at_vec4(t_114, t_117);
t_102 = ((t_110 - t_118) != (0.0f));
}
uint8_t t_119 = t_102;
if (!t_119) {
static const struct { int32_t len; char d[5]; } s_120 = { 4, { 0,1,2,3,0 } };
int64_t t_121 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)((tn_str *)&s_120)->len, 0)) tn_panic(1, 16492003671, t_121, ((tn_str *)&s_120)->len);
int32_t t_122 = (uint8_t)((tn_str *)&s_120)->d[t_121];
S_vec4 t_123 = f_shader_at_mat4(v4, t_122);
static const struct { int32_t len; char d[5]; } s_124 = { 4, { 0,1,2,3,0 } };
int64_t t_125 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)((tn_str *)&s_124)->len, 0)) tn_panic(1, 16492003671, t_125, ((tn_str *)&s_124)->len);
int32_t t_126 = (uint8_t)((tn_str *)&s_124)->d[t_125];
float t_127 = f_shader_at_vec4(t_123, t_126);
static const struct { int32_t len; char d[5]; } s_128 = { 4, { 0,1,2,3,0 } };
int64_t t_129 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)((tn_str *)&s_128)->len, 0)) tn_panic(1, 16492003671, t_129, ((tn_str *)&s_128)->len);
int32_t t_130 = (uint8_t)((tn_str *)&s_128)->d[t_129];
S_vec4 t_131 = f_shader_at_mat4(v4, t_130);
static const struct { int32_t len; char d[5]; } s_132 = { 4, { 0,1,2,3,0 } };
int64_t t_133 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)((tn_str *)&s_132)->len, 0)) tn_panic(1, 16492003671, t_133, ((tn_str *)&s_132)->len);
int32_t t_134 = (uint8_t)((tn_str *)&s_132)->d[t_133];
float t_135 = f_shader_at_vec4(t_131, t_134);
t_119 = ((t_127 - t_135) != (0.0f));
}
if (t_119) {
tn_arr * t_136 = tn_del_arr_new(0, 0, 4, 5166, 16492003671);
tn_arr * t_137 = t_136;
tn_del_out(dr_11);
return t_137;
}
int64_t t_138 = (((int64_t)v7 * (int64_t)4) + (int64_t)v8);
static const struct { int32_t len; char d[5]; } s_139 = { 4, { 0,1,2,3,0 } };
int64_t t_140 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_140 >= (uint64_t)((tn_str *)&s_139)->len, 0)) tn_panic(1, 16492003672, t_140, ((tn_str *)&s_139)->len);
int32_t t_141 = (uint8_t)((tn_str *)&s_139)->d[t_140];
S_vec4 t_142 = f_shader_at_mat4(v4, t_141);
static const struct { int32_t len; char d[5]; } s_143 = { 4, { 0,1,2,3,0 } };
int64_t t_144 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_144 >= (uint64_t)((tn_str *)&s_143)->len, 0)) tn_panic(1, 16492003672, t_144, ((tn_str *)&s_143)->len);
int32_t t_145 = (uint8_t)((tn_str *)&s_143)->d[t_144];
float t_146 = f_shader_at_vec4(t_142, t_145);
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)l_9, 0)) tn_panic(1, 16492003672, t_138, l_9);
((float *)d_9)[t_138] = t_146;
int64_t t_147 = (((int64_t)16 + ((int64_t)v7 * (int64_t)4)) + (int64_t)v8);
static const struct { int32_t len; char d[5]; } s_148 = { 4, { 0,1,2,3,0 } };
int64_t t_149 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)((tn_str *)&s_148)->len, 0)) tn_panic(1, 16492003673, t_149, ((tn_str *)&s_148)->len);
int32_t t_150 = (uint8_t)((tn_str *)&s_148)->d[t_149];
S_vec4 t_151 = f_shader_at_mat4(v5, t_150);
static const struct { int32_t len; char d[5]; } s_152 = { 4, { 0,1,2,3,0 } };
int64_t t_153 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_153 >= (uint64_t)((tn_str *)&s_152)->len, 0)) tn_panic(1, 16492003673, t_153, ((tn_str *)&s_152)->len);
int32_t t_154 = (uint8_t)((tn_str *)&s_152)->d[t_153];
float t_155 = f_shader_at_vec4(t_151, t_154);
if (__builtin_expect((uint64_t)t_147 >= (uint64_t)l_9, 0)) tn_panic(1, 16492003673, t_147, l_9);
((float *)d_9)[t_147] = t_155;
}
tn_release(m_12); tn_del_round(dr_13);
}
 tn_del_out(dr_13);
}
tn_release(m_10); tn_del_round(dr_11);
}
 tn_del_out(dr_11);
int64_t l_156 = v3->len; void *d_156 = (void *)v3->p;
int64_t l_157 = v1->len; void *d_157 = (void *)v1->p;
int64_t t_158 = 32;
int64_t t_159 = INT64_C(0) + t_158;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_159, 0, 4, l_156) && tn_fits(INT64_C(0), 0, 4, l_157), 1), 1, 1.0)) {
for (v10 = 0; v10 < 4; v10++) {
int64_t t_160 = ((int64_t)32 + (int64_t)v10);
float t_161 = ((float *)d_157)[(int64_t)v10];
((float *)d_156)[t_160] = t_161;
}
} else {
for (v10 = 0; v10 < 4; v10++) {
int64_t t_162 = ((int64_t)32 + (int64_t)v10);
int64_t t_163 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_163 >= (uint64_t)l_157, 0)) tn_panic(1, 16492003676, t_163, l_157);
float t_164 = ((float *)d_157)[t_163];
if (__builtin_expect((uint64_t)t_162 >= (uint64_t)l_156, 0)) tn_panic(1, 16492003676, t_162, l_156);
((float *)d_156)[t_162] = t_164;
}

}

int64_t t_165 = (int64_t)36;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003677, t_165, v3->len);
((float *)v3->p)[t_165] = ((float)256);
int64_t t_166 = (int64_t)38;
int64_t t_167 = (int64_t)5;
if (__builtin_expect((uint64_t)t_167 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003678, t_167, v1->len);
float t_168 = ((float *)v1->p)[t_167];
if (__builtin_expect((uint64_t)t_166 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003678, t_166, v3->len);
((float *)v3->p)[t_166] = t_168;
int64_t t_169 = (int64_t)39;
float t_170;
uint8_t t_171 = v2;
switch (t_171) {
case INT64_C(1):
{
t_170 = (1.0f);
break;
}
default: {
t_170 = (0.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_169 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003679, t_169, v3->len);
((float *)v3->p)[t_169] = t_170;
int64_t t_172 = (int64_t)7;
if (__builtin_expect((uint64_t)t_172 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003680, t_172, v1->len);
float t_173 = ((float *)v1->p)[t_172];
int64_t t_174 = ((int64_t)7 + (int64_t)1);
if (__builtin_expect((uint64_t)t_174 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003680, t_174, v1->len);
float t_175 = ((float *)v1->p)[t_174];
int64_t t_176 = ((int64_t)7 + (int64_t)2);
if (__builtin_expect((uint64_t)t_176 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003680, t_176, v1->len);
float t_177 = ((float *)v1->p)[t_176];
S_vectors_Vec t_178 = f_vec_vectors(t_173, t_175, t_177);
S_vectors_Vec t_179 = f_unit_vectors(t_178);
v11 = t_179;
S_vectors_Vec t_180;
float t_181 = v11.f1;
float t_182 = fabsf(t_181);
uint8_t t_183 = (t_182 < (0.99f));
switch (t_183) {
case INT64_C(1):
{
S_vectors_Vec t_184 = f_up_vectors((1.0f));
t_180 = t_184;
break;
}
default: {
S_vectors_Vec t_185 = f_vec_vectors((0.0f), (0.0f), (1.0f));
t_180 = t_185;
break;
}
}
S_vectors_Vec t_186 = f_cross_vectors(t_180, v11);
S_vectors_Vec t_187 = f_unit_vectors(t_186);
v12 = t_187;
S_vectors_Vec t_188 = f_cross_vectors(v11, v12);
v13 = t_188;
float t_189 = v12.f0;
float t_190 = v12.f1;
float t_191 = v12.f2;
float t_192 = v13.f0;
float t_193 = v13.f1;
float t_194 = v13.f2;
float t_195 = v11.f0;
float t_196 = v11.f1;
float t_197 = v11.f2;
int64_t t_198 = (int64_t)6;
if (__builtin_expect((uint64_t)t_198 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003684, t_198, v1->len);
float t_199 = ((float *)v1->p)[t_198];
int64_t t_200 = (int64_t)10;
if (__builtin_expect((uint64_t)t_200 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003684, t_200, v1->len);
float t_201 = ((float *)v1->p)[t_200];
int64_t t_202 = (int64_t)11;
if (__builtin_expect((uint64_t)t_202 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003684, t_202, v1->len);
float t_203 = ((float *)v1->p)[t_202];
int64_t t_204 = (int64_t)12;
if (__builtin_expect((uint64_t)t_204 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003684, t_204, v1->len);
float t_205 = ((float *)v1->p)[t_204];
int64_t t_206 = (int64_t)13;
if (__builtin_expect((uint64_t)t_206 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003684, t_206, v1->len);
float t_207 = ((float *)v1->p)[t_206];
tn_arr * t_208 = tn_del_arr_new(0, 16, 4, 5166, 16492003684);
((float *)t_208->p)[0] = t_189;
((float *)t_208->p)[1] = t_190;
((float *)t_208->p)[2] = t_191;
((float *)t_208->p)[3] = (0.87f);
((float *)t_208->p)[4] = t_192;
((float *)t_208->p)[5] = t_193;
((float *)t_208->p)[6] = t_194;
((float *)t_208->p)[7] = (0.3f);
((float *)t_208->p)[8] = t_195;
((float *)t_208->p)[9] = t_196;
((float *)t_208->p)[10] = t_197;
((float *)t_208->p)[11] = t_199;
((float *)t_208->p)[12] = t_201;
((float *)t_208->p)[13] = t_203;
((float *)t_208->p)[14] = t_205;
((float *)t_208->p)[15] = t_207;
v14 = t_208;
int64_t l_209 = v3->len; void *d_209 = (void *)v3->p;
int64_t l_210 = v14->len; void *d_210 = (void *)v14->p;
int64_t t_211 = 40;
int64_t t_212 = INT64_C(0) + t_211;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_212, 0, 16, l_209) && tn_fits(INT64_C(0), 0, 16, l_210), 1), 1, 1.0)) {
for (v15 = 0; v15 < 16; v15++) {
int64_t t_213 = ((int64_t)40 + (int64_t)v15);
float t_214 = ((float *)d_210)[(int64_t)v15];
((float *)d_209)[t_213] = t_214;
}
} else {
for (v15 = 0; v15 < 16; v15++) {
int64_t t_215 = ((int64_t)40 + (int64_t)v15);
int64_t t_216 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_216 >= (uint64_t)l_210, 0)) tn_panic(1, 16492003685, t_216, l_210);
float t_217 = ((float *)d_210)[t_216];
if (__builtin_expect((uint64_t)t_215 >= (uint64_t)l_209, 0)) tn_panic(1, 16492003685, t_215, l_209);
((float *)d_209)[t_215] = t_217;
}

}

return v3;
}
static inline uint8_t f_show_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, int32_t v7) {
uint8_t v8;
int32_t v9;
uint8_t v10;
uint8_t v11;
uint8_t v12;
uint8_t v13;
tn_arr * v14;
int32_t v15;
int32_t v16;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = (int64_t)2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003692, t_2, v1->len);
int64_t t_3 = ((uint32_t *)v1->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
int64_t t_5 = (int64_t)31;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003692, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
t_4 = (t_6 == INT64_C(0));
}
uint8_t t_7 = t_4;
if (!t_7) {
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003692, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
t_7 = (t_9 == INT64_C(0));
}
uint8_t t_10 = t_7;
if (!t_10) {
int64_t t_11 = (int64_t)2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003692, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
t_10 = (t_12 == INT64_C(0));
}
if (t_10) {
uint8_t t_13 = 0;
tn_release(mark); tn_del_out(dr_1); return t_13;
}
int64_t t_14 = (int64_t)9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003693, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
v8 = (t_15 != INT64_C(0));
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003694, t_16, v2->len);
int64_t t_17 = ((int64_t *)v2->p)[t_16];
if ((t_17 == INT64_C(0))) {
uint8_t t_18 = 1;
tn_release(mark); tn_del_out(dr_1); return t_18;
}
int64_t l_19 = v5->len; void *d_19 = (void *)v5->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 16, 23, l_19), 1), 1, 1.0)) {
for (v9 = 16; v9 < 23; v9++) {
float t_20 = ((float *)d_19)[(int64_t)v9];
float t_21 = ((float *)d_19)[(int64_t)v9];
if (((t_20 - t_21) != (0.0f))) {
uint8_t t_22 = 0;
tn_release(mark); tn_del_out(dr_1); return t_22;
}
}
} else {
for (v9 = 16; v9 < 23; v9++) {
int64_t t_23 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_19, 0)) tn_panic(1, 16492003696, t_23, l_19);
float t_24 = ((float *)d_19)[t_23];
int64_t t_25 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_19, 0)) tn_panic(1, 16492003696, t_25, l_19);
float t_26 = ((float *)d_19)[t_25];
if (((t_24 - t_26) != (0.0f))) {
uint8_t t_27 = 0;
tn_release(mark); tn_del_out(dr_1); return t_27;
}
}

}

uint8_t t_28 = f_is_look(v6);
uint8_t t_29 = (!t_28);
if (!t_29) {
int64_t t_30 = (int64_t)22;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v5->len, 0)) tn_panic(1, 16492003698, t_30, v5->len);
float t_31 = ((float *)v5->p)[t_30];
uint8_t t_32 = f__within_particle_draw(t_31, (0.0f), (1.0f));
t_29 = (!t_32);
}
if (t_29) {
uint8_t t_33 = 0;
tn_release(mark); tn_del_out(dr_1); return t_33;
}
int64_t t_34 = (int64_t)5;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003699, t_34, v6->len);
float t_35 = ((float *)v6->p)[t_34];
v10 = (t_35 != (0.0f));
uint8_t t_36 = v10;
if (t_36) {
int64_t t_37 = (int64_t)22;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v5->len, 0)) tn_panic(1, 16492003700, t_37, v5->len);
float t_38 = ((float *)v5->p)[t_37];
uint8_t t_39 = (t_38 != (1.0f));
if (!t_39) {
t_39 = (v7 != 0);
}
uint8_t t_40 = t_39;
if (!t_40) {
int64_t t_41 = (int64_t)5;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003700, t_41, v1->len);
int64_t t_42 = ((uint32_t *)v1->p)[t_41];
t_40 = (t_42 == INT64_C(0));
}
t_36 = t_40;
}
uint8_t t_43 = t_36;
if (!t_43) {
uint8_t t_44 = (v7 != 0);
if (t_44) {
t_44 = v8;
}
t_43 = t_44;
}
if (t_43) {
uint8_t t_45 = 0;
tn_release(mark); tn_del_out(dr_1); return t_45;
}
uint8_t t_46 = f_needs_names(v6);
v11 = t_46;
uint8_t t_47 = v11;
if (t_47) {
int64_t t_48 = (int64_t)11;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003702, t_48, v2->len);
int64_t t_49 = ((int64_t *)v2->p)[t_48];
uint8_t t_50 = (t_49 == INT64_C(0));
if (!t_50) {
int64_t t_51 = (int64_t)12;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003702, t_51, v2->len);
int64_t t_52 = ((int64_t *)v2->p)[t_51];
t_50 = (t_52 == INT64_C(0));
}
t_47 = t_50;
}
if (t_47) {
uint8_t t_53 = 0;
tn_release(mark); tn_del_out(dr_1); return t_53;
}
uint8_t t_54 = (!v8);
if (t_54) {
int32_t t_55 = v3->len;
t_54 = (t_55 > 0);
}
uint8_t t_56 = t_54;
if (t_56) {
uint8_t t_57 = f_is_made(v0, v3, v2);
t_56 = t_57;
}
v12 = t_56;
uint8_t t_58 = (!v8);
if (t_58) {
t_58 = (!v12);
}
uint8_t t_59 = t_58;
if (t_59) {
int32_t t_60 = v4->len;
t_59 = (t_60 > 0);
}
uint8_t t_61 = t_59;
if (t_61) {
uint8_t t_62 = f_is_made(v0, v4, v2);
t_61 = t_62;
}
v13 = t_61;
tn_arr * t_63;
uint8_t t_64 = v10;
switch (t_64) {
case INT64_C(1):
{
int64_t t_65 = f_fact_gpu(v0, 1);
tn_arr * t_66 = f__crystals(v5, v6, (t_65 != INT64_C(0)));
t_63 = t_66;
break;
}
default: {
tn_arr * t_67 = f__spots_particle_draw(v5, v6, (v7 != 0));
t_63 = t_67;
break;
}
}
v14 = t_63;
int32_t t_68 = v14->len;
if ((t_68 == 0)) {
uint8_t t_69 = 0;
tn_release(mark); tn_del_out(dr_1); return t_69;
}
int32_t t_70;
uint8_t t_71 = v10;
switch (t_71) {
case INT64_C(1):
{
t_70 = 37;
break;
}
default: {
t_70 = 29;
break;
}
}
v15 = t_70;
uint8_t t_72 = v12;
if (!t_72) {
t_72 = v13;
}
if (t_72) {
int64_t t_73 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v14->len, 0)) tn_panic(1, 16492003709, t_73, v14->len);
((float *)v14->p)[t_73] = (1.0f);
}
int64_t t_74 = (int64_t)2;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003710, t_74, v2->len);
int64_t t_75 = ((int64_t *)v2->p)[t_74];
if (__builtin_expect((int32_t)t_75 != t_75, 0)) tn_panic(17, 16492003710, t_75, 4);
v16 = ((int32_t)t_75);
int32_t t_76;
uint8_t t_77 = v10;
switch (t_77) {
case INT64_C(1):
{
t_76 = 6;
break;
}
default: {
t_76 = 3;
break;
}
}
int32_t t_78;
int64_t t_79 = (int64_t)4;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003711, t_79, v6->len);
float t_80 = ((float *)v6->p)[t_79];
uint8_t t_81 = (t_80 != (0.0f));
switch (t_81) {
case INT64_C(1):
{
t_78 = 1;
break;
}
default: {
t_78 = 0;
break;
}
}
int32_t t_82; if (__builtin_expect(__builtin_add_overflow(t_76, t_78, &t_82), 0)) tn_panic(217, 16492003711, 0, 0);
int64_t t_83 = (int64_t)t_82;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003711, t_83, v1->len);
int64_t t_84 = ((uint32_t *)v1->p)[t_83];
if (__builtin_expect((int32_t)t_84 != t_84, 0)) tn_panic(17, 16492003711, t_84, 4);
f_set_pipeline(v0, ((int32_t)t_84));
int64_t t_85 = (int64_t)0;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003712, t_85, v1->len);
int64_t t_86 = ((uint32_t *)v1->p)[t_85];
if (__builtin_expect((int32_t)t_86 != t_86, 0)) tn_panic(17, 16492003712, t_86, 4);
f_set_vertices(v0, ((int32_t)t_86), INT64_C(0));
int64_t t_87 = (int64_t)1;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v1->len, 0)) tn_panic(1, 16492003713, t_87, v1->len);
int64_t t_88 = ((uint32_t *)v1->p)[t_87];
if (__builtin_expect((int32_t)t_88 != t_88, 0)) tn_panic(17, 16492003713, t_88, 4);
f_set_indices(v0, ((int32_t)t_88), INT64_C(0));
f_set_texture(v0, 0, v16);
int32_t t_89;
uint8_t t_90 = v12;
switch (t_90) {
case INT64_C(1):
{
int32_t t_91 = f__frame_particle_draw(v0, v3);
int64_t t_92 = ((int64_t)t_91 + (int64_t)0);
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003716, t_92, v3->len);
int64_t t_93 = ((int64_t *)v3->p)[t_92];
if (__builtin_expect((int32_t)t_93 != t_93, 0)) tn_panic(17, 16492003716, t_93, 4);
t_89 = ((int32_t)t_93);
break;
}
default: {
int32_t t_94;
uint8_t t_95 = v13;
switch (t_95) {
case INT64_C(1):
{
int32_t t_96 = f__frame_particle_draw(v0, v4);
int64_t t_97 = ((int64_t)t_96 + (int64_t)0);
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003716, t_97, v4->len);
int64_t t_98 = ((int64_t *)v4->p)[t_97];
if (__builtin_expect((int32_t)t_98 != t_98, 0)) tn_panic(17, 16492003716, t_98, 4);
t_94 = ((int32_t)t_98);
break;
}
default: {
t_94 = v16;
break;
}
}
t_89 = t_94;
break;
}
}
f_set_texture(v0, 1, t_89);
int32_t t_99;
uint8_t t_100 = v11;
switch (t_100) {
case INT64_C(1):
{
int64_t t_101 = (int64_t)11;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003717, t_101, v2->len);
int64_t t_102 = ((int64_t *)v2->p)[t_101];
if (__builtin_expect((int32_t)t_102 != t_102, 0)) tn_panic(17, 16492003717, t_102, 4);
t_99 = ((int32_t)t_102);
break;
}
default: {
int32_t t_103;
uint8_t t_104 = (v7 != 0);
switch (t_104) {
case INT64_C(1):
{
t_103 = v7;
break;
}
default: {
t_103 = v16;
break;
}
}
t_99 = t_103;
break;
}
}
f_set_texture(v0, 2, t_99);
f_set_floats(v0, 0, v14);
if (v13) {
int32_t t_105 = f__frame_particle_draw(v0, v4);
int32_t t_106; if (__builtin_expect(__builtin_add_overflow(t_105, 2, &t_106), 0)) tn_panic(217, 16492003720, 0, 0);
int64_t t_107 = (int64_t)t_106;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003720, t_107, v4->len);
int64_t t_108 = ((int64_t *)v4->p)[t_107];
if (__builtin_expect((int32_t)t_108 != t_108, 0)) tn_panic(17, 16492003720, t_108, 4);
uint8_t t_109 = f_draw_gpu(v0, ((int32_t)t_108), INT64_C(0));
if (t_109) {
uint8_t t_110 = 1;
tn_release(mark); tn_del_out(dr_1); return t_110;
}
int64_t t_111 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)v14->len, 0)) tn_panic(1, 16492003721, t_111, v14->len);
((float *)v14->p)[t_111] = (0.0f);
f_set_texture(v0, 1, v16);
f_set_floats(v0, 0, v14);
}
int64_t t_112 = (int64_t)1;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003725, t_112, v2->len);
int64_t t_113 = ((int64_t *)v2->p)[t_112];
f_draw_indexed(v0, INT64_C(6), INT64_C(0), INT64_C(0), t_113);
uint8_t t_114 = 1;
tn_release(mark); tn_del_out(dr_1); return t_114;
}
static inline void f__copy_particle_pool(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f__word_particle_pool(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__number_particle_pool(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline int32_t f_rows_of_particle_pool(int64_t v0) {
int64_t t_1 = ((v0 + INT64_C(256)) - INT64_C(1));
int64_t t_2 = INT64_C(256);
int64_t t_3 = (t_1 / t_2);
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 16508780663, t_3, 4);
return ((int32_t)t_3);
}
static inline int64_t f_bytes_particle_pool(tn_arr * v0) {
int64_t v1;
int64_t v2;
int64_t t_1 = (int64_t)31;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780667, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if ((t_2 == INT64_C(0))) {
return INT64_C(0);
}
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780668, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
int32_t t_5 = f_rows_of_particle_pool(t_4);
v1 = (((int64_t)INT64_C(256)) * ((int64_t)t_5));
int64_t t_6;
int64_t t_7 = (int64_t)11;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780669, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
uint8_t t_9 = (t_8 != INT64_C(0));
switch (t_9) {
case INT64_C(1):
{
t_6 = (v1 * INT64_C(4));
break;
}
default: {
t_6 = INT64_C(0);
break;
}
}
v2 = t_6;
int64_t t_10 = (int64_t)9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780670, t_10, v0->len);
int64_t t_11 = ((int64_t *)v0->p)[t_10];
if ((t_11 != INT64_C(0))) {
return (((INT64_C(3) * v1) * INT64_C(16)) + v2);
}
int64_t t_12;
int64_t t_13 = (int64_t)6;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780671, t_13, v0->len);
int64_t t_14 = ((int64_t *)v0->p)[t_13];
uint8_t t_15 = (t_14 != INT64_C(0));
switch (t_15) {
case INT64_C(1):
{
t_12 = (v1 * INT64_C(16));
break;
}
default: {
t_12 = INT64_C(0);
break;
}
}
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780671, t_16, v0->len);
int64_t t_17 = ((int64_t *)v0->p)[t_16];
int64_t t_18;
int64_t t_19 = (int64_t)10;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780671, t_19, v0->len);
int64_t t_20 = ((int64_t *)v0->p)[t_19];
uint8_t t_21 = (t_20 != INT64_C(0));
switch (t_21) {
case INT64_C(1):
{
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780671, t_22, v0->len);
int64_t t_23 = ((int64_t *)v0->p)[t_22];
t_18 = t_23;
break;
}
default: {
t_18 = INT64_C(1);
break;
}
}
return ((v2 + t_12) + ((((INT64_C(2) * t_17) + t_18) + v1) * INT64_C(16)));
}
static inline uint8_t f__is_finite_particle_pool(S_vec4 v0) {
float t_1 = v0.f0;
float t_2 = v0.f0;
uint8_t t_3 = ((t_1 - t_2) == (0.0f));
if (t_3) {
float t_4 = v0.f1;
float t_5 = v0.f1;
t_3 = ((t_4 - t_5) == (0.0f));
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
float t_8 = v0.f2;
t_6 = ((t_7 - t_8) == (0.0f));
}
uint8_t t_9 = t_6;
if (t_9) {
float t_10 = v0.f3;
float t_11 = v0.f3;
t_9 = ((t_10 - t_11) == (0.0f));
}
return t_9;
}
static inline uint8_t f__is_seed(S_vec4 v0, S_vec4 v1) {
uint8_t t_1 = f__is_finite_particle_pool(v0);
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = f__is_finite_particle_pool(v1);
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (t_4) {
float t_5 = v0.f3;
t_4 = (t_5 >= (0.0f));
}
uint8_t t_6 = t_4;
if (t_6) {
float t_7 = v1.f3;
t_6 = (t_7 >= (0.0f));
}
uint8_t t_8 = t_6;
if (t_8) {
float t_9 = v0.f3;
float t_10 = v1.f3;
t_8 = (t_9 <= t_10);
}
return t_8;
}
static inline uint8_t f__fail_particle_pool(S_particle_pool_Pool * v0, int32_t v1) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)19;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508780680, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = ((int64_t)v1);
return 0;
}
static inline int64_t f__born_particle_pool(S_particle_pool_Pool * v0) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)14;
int64_t t_3;
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)14;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16508780685, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
uint8_t t_7 = ((t_6 & INT64_C(4294967295)) == INT64_C(4294967295));
switch (t_7) {
case INT64_C(1):
{
t_3 = INT64_C(1);
break;
}
default: {
tn_arr * t_8 = v0->f0;
int64_t t_9 = (int64_t)14;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16508780685, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
t_3 = (t_10 + INT64_C(1));
break;
}
}
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508780685, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = t_3;
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)14;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16508780686, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
int64_t t_14 = f_shader_cvt_u32_i64(((tn_i128)t_13));
return t_14;
}
static inline int32_t f_refusal_particle_pool(S_gpu_Gpu * v0, int64_t v1, uint8_t v2, uint8_t v3) {
uint8_t t_1 = (!v3);
if (t_1) {
uint8_t t_2 = f_can_gpu(v0, 0);
t_1 = (!t_2);
}
if (t_1) {
return 2;
}
uint8_t t_3 = (!v3);
if (t_3) {
int64_t t_4 = f_fact_gpu(v0, 0);
t_3 = (t_4 == INT64_C(3));
}
uint8_t t_5 = t_3;
if (t_5) {
uint8_t t_6 = v2;
if (!t_6) {
uint8_t t_7 = f_can_with(v0, 12, 3, 1);
t_6 = (!t_7);
}
t_5 = t_6;
}
if (t_5) {
return 3;
}
uint8_t t_8 = (v1 < INT64_C(1));
if (!t_8) {
t_8 = (v1 > INT64_C(65536));
}
if (t_8) {
return 4;
}
int32_t t_9;
uint8_t t_10 = f_can_with(v0, 10, 3, 0);
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = 0;
break;
}
default: {
t_9 = 5;
break;
}
}
return t_9;
}
static S_particle_pool_Pool * f_pool_particle_pool(S_gpu_Gpu * v0, S_particle_pool_PoolWish * v1, void * v2, uint8_t v3) {
int32_t v4;
int32_t v5;
S_particle_pool_Pool * v6;
tn_arr * v7;
int32_t v8;
int32_t t_1 = v1->f0;
v4 = t_1;
int32_t t_2 = f_rows_of_particle_pool(((int64_t)v4));
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(256, t_2, &t_3), 0)) tn_panic(217, 16508780702, 0, 0);
v5 = t_3;
tn_arr * t_4 = tn_del_arr_fill(32, &(int64_t){ INT64_C(0) }, 8, 5167, 16508780704);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_5), 0)) tn_panic(217, 16508780704, 0, 0);
tn_arr * t_6 = tn_del_arr_fill(t_5, &(float){ (0.0f) }, 4, 5166, 16508780704);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_7), 0)) tn_panic(217, 16508780704, 0, 0);
tn_arr * t_8 = tn_del_arr_fill(t_7, &(float){ (0.0f) }, 4, 5166, 16508780704);
int32_t t_9;
uint8_t t_10 = v1->f4;
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = v4;
break;
}
default: {
t_9 = 0;
break;
}
}
tn_arr * t_12 = tn_arr_fill(t_9, &(uint32_t){ INT64_C(0) }, 4, 16508780705);
int32_t t_13;
uint8_t t_14 = v1->f4;
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
t_13 = v4;
break;
}
default: {
t_13 = 0;
break;
}
}
tn_arr * t_16 = tn_del_arr_fill(t_13, &(float){ (0.0f) }, 4, 5166, 16508780705);
int32_t t_17;
uint8_t t_18 = v1->f4;
uint8_t t_19 = t_18;
switch (t_19) {
case INT64_C(1):
{
t_17 = v4;
break;
}
default: {
t_17 = 0;
break;
}
}
tn_arr * t_20 = tn_del_arr_fill(t_17, &(float){ (0.0f) }, 4, 5166, 16508780705);
int32_t t_21;
uint8_t t_22 = v1->f4;
uint8_t t_23 = t_22;
switch (t_23) {
case INT64_C(1):
{
t_21 = v4;
break;
}
default: {
t_21 = 0;
break;
}
}
tn_arr * t_24 = tn_del_arr_fill(t_21, &(int32_t){ 0 }, 4, 5163, 16508780705);
int32_t t_25;
uint8_t t_26 = v1->f2;
uint8_t t_27 = t_26;
switch (t_27) {
case INT64_C(1):
{
t_25 = 0;
break;
}
default: {
t_25 = v4;
break;
}
}
tn_arr * t_28 = tn_del_arr_fill(t_25, &(int32_t){ 0 }, 4, 5163, 16508780706);
int32_t t_29;
uint8_t t_30 = v1->f2;
uint8_t t_31 = t_30;
switch (t_31) {
case INT64_C(1):
{
t_29 = 0;
break;
}
default: {
t_29 = v4;
break;
}
}
tn_arr * t_32 = tn_del_arr_fill(t_29, &(uint8_t){ 0 }, 1, 5158, 16508780706);
int32_t t_33;
uint8_t t_34 = v1->f3;
uint8_t t_35 = t_34;
switch (t_35) {
case INT64_C(1):
{
t_33 = v5;
break;
}
default: {
t_33 = 0;
break;
}
}
tn_arr * t_36 = tn_arr_fill(t_33, &(uint32_t){ INT64_C(0) }, 4, 16508780706);
int32_t t_37;
uint8_t t_38 = v1->f3;
uint8_t t_39 = t_38;
if (t_39) {
uint8_t t_40 = v1->f2;
t_39 = t_40;
}
uint8_t t_41 = t_39;
switch (t_41) {
case INT64_C(1):
{
t_37 = v5;
break;
}
default: {
t_37 = 0;
break;
}
}
tn_arr * t_42 = tn_arr_fill(t_37, &(uint32_t){ INT64_C(0) }, 4, 16508780706);
int32_t t_43;
uint8_t t_44 = v1->f2;
uint8_t t_45 = t_44;
switch (t_45) {
case INT64_C(1):
{
t_43 = v4;
break;
}
default: {
t_43 = 0;
break;
}
}
tn_arr * t_46 = tn_arr_fill(t_43, &(uint32_t){ INT64_C(0) }, 4, 16508780707);
int32_t t_47;
uint8_t t_48 = v1->f2;
uint8_t t_49 = t_48;
if (t_49) {
uint8_t t_50 = v1->f1;
t_49 = t_50;
}
uint8_t t_51 = t_49;
switch (t_51) {
case INT64_C(1):
{
t_47 = 512;
break;
}
default: {
t_47 = 0;
break;
}
}
tn_arr * t_52 = tn_arr_fill(t_47, &(uint32_t){ INT64_C(0) }, 4, 16508780707);
int32_t t_53;
uint8_t t_54 = v1->f2;
uint8_t t_55 = t_54;
if (t_55) {
uint8_t t_56 = v1->f1;
t_55 = t_56;
}
uint8_t t_57 = t_55;
switch (t_57) {
case INT64_C(1):
{
t_53 = (512 * 4);
break;
}
default: {
t_53 = 0;
break;
}
}
tn_arr * t_58 = tn_arr_fill(t_53, &(uint32_t){ INT64_C(0) }, 4, 16508780707);
int32_t t_59;
uint8_t t_60 = v1->f2;
uint8_t t_61 = t_60;
switch (t_61) {
case INT64_C(1):
{
int32_t t_62; if (__builtin_expect(__builtin_mul_overflow(v5, 4, &t_62), 0)) tn_panic(217, 16508780708, 0, 0);
t_59 = t_62;
break;
}
default: {
t_59 = 0;
break;
}
}
tn_arr * t_63 = tn_del_arr_fill(t_59, &(float){ (0.0f) }, 4, 5166, 16508780708);
int32_t t_64;
uint8_t t_65 = v1->f3;
uint8_t t_66 = t_65;
if (t_66) {
uint8_t t_67 = v1->f2;
t_66 = t_67;
}
uint8_t t_68 = t_66;
switch (t_68) {
case INT64_C(1):
{
int32_t t_69; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_69), 0)) tn_panic(217, 16508780708, 0, 0);
t_64 = t_69;
break;
}
default: {
t_64 = 0;
break;
}
}
tn_arr * t_70 = tn_del_arr_fill(t_64, &(float){ (0.0f) }, 4, 5166, 16508780708);
int32_t t_71;
uint8_t t_72 = v1->f3;
uint8_t t_73 = t_72;
if (t_73) {
uint8_t t_74 = v1->f2;
t_73 = t_74;
}
uint8_t t_75 = t_73;
switch (t_75) {
case INT64_C(1):
{
int32_t t_76; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_76), 0)) tn_panic(217, 16508780708, 0, 0);
t_71 = t_76;
break;
}
default: {
t_71 = 0;
break;
}
}
tn_arr * t_77 = tn_del_arr_fill(t_71, &(float){ (0.0f) }, 4, 5166, 16508780708);
tn_arr * t_78 = tn_del_arr_fill(3, &(int32_t){ 0 }, 4, 5163, 16508780709);
tn_arr * t_79 = tn_del_arr_fill(10, &(float){ (0.0f) }, 4, 5166, 16508780709);
tn_arr * t_80 = tn_arr_fill(12, &(uint32_t){ INT64_C(0) }, 4, 16508780709);
S_vectors_Vec t_81 = f_up_vectors((0.0f));
S_vectors_Vec t_82 = f_up_vectors((0.0f));
S_particle_pool_Pool * t_83 = tn_alloc(sizeof(S_particle_pool_Pool));
t_83->f0 = t_4;
t_83->f1 = t_6;
t_83->f2 = t_8;
t_83->f3 = t_12;
t_83->f4 = t_16;
t_83->f5 = t_20;
t_83->f6 = t_24;
t_83->f7 = t_28;
t_83->f8 = t_32;
t_83->f9 = t_36;
t_83->f10 = t_42;
t_83->f11 = t_46;
t_83->f12 = t_52;
t_83->f13 = t_58;
t_83->f14 = t_63;
t_83->f15 = t_70;
t_83->f16 = t_77;
t_83->f17 = t_78;
t_83->f18 = t_79;
t_83->f19 = t_80;
t_83->f20 = t_81;
t_83->f21 = t_82;
v6 = t_83;
tn_arr * t_84 = v6->f0;
v7 = t_84;
int64_t t_85 = (int64_t)27;
tn_arr * t_86 = v6->f3;
void * t_87 = f__word_particle_pool(t_86, INT64_C(0));
int64_t t_88 = f_address_gpu(t_87);
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508780712, t_85, v7->len);
((int64_t *)v7->p)[t_85] = t_88;
int64_t t_89 = (int64_t)28;
tn_arr * t_90 = v6->f1;
void * t_91 = f__number_particle_pool(t_90, INT64_C(0));
int64_t t_92 = f_address_gpu(t_91);
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508780713, t_89, v7->len);
((int64_t *)v7->p)[t_89] = t_92;
int64_t t_93 = (int64_t)29;
tn_arr * t_94 = v6->f2;
void * t_95 = f__number_particle_pool(t_94, INT64_C(0));
int64_t t_96 = f_address_gpu(t_95);
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508780714, t_93, v7->len);
((int64_t *)v7->p)[t_93] = t_96;
int64_t t_97 = (int64_t)30;
tn_arr * t_98 = v6->f13;
void * t_99 = f__word_particle_pool(t_98, INT64_C(0));
int64_t t_100 = f_address_gpu(t_99);
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508780715, t_97, v7->len);
((int64_t *)v7->p)[t_97] = t_100;
int64_t t_101 = (int64_t)22;
int64_t t_102 = v1->f7;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508780716, t_101, v7->len);
((int64_t *)v7->p)[t_101] = t_102;
tn_arr * t_103 = v6->f6;
int32_t t_104 = t_103->len;
int32_t t_105 = t_104;
tn_arr *r_106 = v6->f6; int64_t l_106 = r_106 ? r_106->len : 0; void *d_106 = r_106 ? r_106->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_105, l_106), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_105; v8++) {
int64_t t_107 = (int64_t)v8;
int32_t t_108; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_108), 0)) tn_panic(217, 16508780717, 0, 0);
int32_t t_109; if (__builtin_expect(__builtin_sub_overflow(t_108, v8, &t_109), 0)) tn_panic(217, 16508780717, 0, 0);
((int32_t *)d_106)[t_107] = t_109;
}
} else {
for (v8 = 0; v8 < t_105; v8++) {
tn_arr * t_110 = v6->f6;
int64_t t_111 = (int64_t)v8;
int32_t t_112; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_112), 0)) tn_panic(217, 16508780717, 0, 0);
int32_t t_113; if (__builtin_expect(__builtin_sub_overflow(t_112, v8, &t_113), 0)) tn_panic(217, 16508780717, 0, 0);
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)t_110->len, 0)) tn_panic(1, 16508780717, t_111, t_110->len);
((int32_t *)t_110->p)[t_111] = t_113;
}

}

int64_t t_114 = (int64_t)21;
tn_arr * t_115 = v6->f6;
int32_t t_116 = t_115->len;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508780718, t_114, v7->len);
((int64_t *)v7->p)[t_114] = ((int64_t)t_116);
uint8_t t_117 = v3;
if (t_117) {
uint8_t t_118 = f__plant_particle_pool(v6, v2);
t_117 = (!t_118);
}
if (t_117) {
return v6;
}
int64_t t_119 = (int64_t)0;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508780720, t_119, v7->len);
((int64_t *)v7->p)[t_119] = ((int64_t)v4);
int64_t t_120 = (int64_t)10;
uint8_t t_121 = v1->f1;
int64_t t_122 = f_yes_gpu(t_121);
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508780721, t_120, v7->len);
((int64_t *)v7->p)[t_120] = t_122;
int64_t t_123 = (int64_t)9;
uint8_t t_124 = v1->f2;
int64_t t_125 = f_yes_gpu(t_124);
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508780722, t_123, v7->len);
((int64_t *)v7->p)[t_123] = t_125;
uint8_t t_126 = f__allocate_particle_pool(v0, v6, v1);
if (t_126) {
int64_t t_127 = (int64_t)31;
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508780723, t_127, v7->len);
((int64_t *)v7->p)[t_127] = INT64_C(1);
} else {
f_close_particle_pool(v0, v6);
}
return v6;
}
static void f__put_particle_pool(S_particle_pool_Pool * v0, int32_t v1, S_vec4 v2, S_vec4 v3) {
int32_t v4;
int64_t t_1 = v1;
int64_t t_2 = 4;
int64_t t_3 = t_1 * t_2;
int64_t t_4 = INT64_C(0) + t_3;
tn_arr *r_5 = v0->f1; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
int64_t t_6 = v1;
int64_t t_7 = 4;
int64_t t_8 = t_6 * t_7;
int64_t t_9 = INT64_C(0) + t_8;
tn_arr *r_10 = v0->f2; int64_t l_10 = r_10 ? r_10->len : 0; void *d_10 = r_10 ? r_10->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_3 == (int32_t)t_3 && tn_fits_int(t_4, 0, 3) && tn_fits(t_4, 0, 3, l_5) && t_8 == (int32_t)t_8 && tn_fits_int(t_9, 0, 3) && tn_fits(t_9, 0, 3, l_10), 1), 1, 1.0)) {
for (v4 = 0; v4 < 3; v4++) {
int64_t t_11 = (((int64_t)v1 * (int64_t)4) + (int64_t)v4);
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 0,1,2,3,0 } };
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)((tn_str *)&s_12)->len, 0)) tn_panic(1, 16508780729, t_13, ((tn_str *)&s_12)->len);
int32_t t_14 = (uint8_t)((tn_str *)&s_12)->d[t_13];
float t_15 = f_shader_at_vec4(v2, t_14);
((float *)d_5)[t_11] = t_15;
int64_t t_16 = (((int64_t)v1 * (int64_t)4) + (int64_t)v4);
static const struct { int32_t len; char d[5]; } s_17 = { 4, { 0,1,2,3,0 } };
int64_t t_18 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)((tn_str *)&s_17)->len, 0)) tn_panic(1, 16508780730, t_18, ((tn_str *)&s_17)->len);
int32_t t_19 = (uint8_t)((tn_str *)&s_17)->d[t_18];
float t_20 = f_shader_at_vec4(v3, t_19);
((float *)d_10)[t_16] = t_20;
}
} else {
for (v4 = 0; v4 < 3; v4++) {
tn_arr * t_21 = v0->f1;
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_22), 0)) tn_panic(217, 16508780729, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v4, &t_23), 0)) tn_panic(217, 16508780729, 0, 0);
int64_t t_24 = (int64_t)t_23;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 0,1,2,3,0 } };
int64_t t_26 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)((tn_str *)&s_25)->len, 0)) tn_panic(1, 16508780729, t_26, ((tn_str *)&s_25)->len);
int32_t t_27 = (uint8_t)((tn_str *)&s_25)->d[t_26];
float t_28 = f_shader_at_vec4(v2, t_27);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16508780729, t_24, t_21->len);
((float *)t_21->p)[t_24] = t_28;
tn_arr * t_29 = v0->f2;
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_30), 0)) tn_panic(217, 16508780730, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, v4, &t_31), 0)) tn_panic(217, 16508780730, 0, 0);
int64_t t_32 = (int64_t)t_31;
static const struct { int32_t len; char d[5]; } s_33 = { 4, { 0,1,2,3,0 } };
int64_t t_34 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)((tn_str *)&s_33)->len, 0)) tn_panic(1, 16508780730, t_34, ((tn_str *)&s_33)->len);
int32_t t_35 = (uint8_t)((tn_str *)&s_33)->d[t_34];
float t_36 = f_shader_at_vec4(v3, t_35);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16508780730, t_32, t_29->len);
((float *)t_29->p)[t_32] = t_36;
}

}

tn_arr * t_37 = v0->f1;
int32_t t_38; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_38), 0)) tn_panic(217, 16508780732, 0, 0);
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 3, &t_39), 0)) tn_panic(217, 16508780732, 0, 0);
int64_t t_40 = (int64_t)t_39;
float t_41 = v2.f3;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16508780732, t_40, t_37->len);
((float *)t_37->p)[t_40] = t_41;
tn_arr * t_42 = v0->f2;
int32_t t_43; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_43), 0)) tn_panic(217, 16508780733, 0, 0);
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(t_43, 3, &t_44), 0)) tn_panic(217, 16508780733, 0, 0);
int64_t t_45 = (int64_t)t_44;
float t_46 = v3.f3;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16508780733, t_45, t_42->len);
((float *)t_42->p)[t_45] = t_46;
}
static inline uint8_t f__plant_particle_pool(S_particle_pool_Pool * v0, void * v1) {
int32_t v2;
tn_arr * v3;
int32_t v4;
int32_t v5;
S_vec4 v6;
S_vec4 v7;
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
v2 = (t_2 / 4);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v2, 8, &t_3), 0)) tn_panic(217, 16508780738, 0, 0);
tn_arr * t_4 = tn_del_arr_fill(t_3, &(float){ (0.0f) }, 4, 5166, 16508780738);
v3 = t_4;
void * t_5 = f__number_particle_pool(v3, INT64_C(0));
int32_t t_6 = v3->len;
f__copy_particle_pool(t_5, v1, (INT64_C(4) * ((int64_t)((int64_t)t_6))));
int32_t t_7 = v2;
int64_t l_8 = v3->len; void *d_8 = (void *)v3->p;
{
for (v4 = 0; v4 < t_7; v4++) {
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v4, 8, &t_9), 0)) tn_panic(217, 16508780741, 0, 0);
v5 = t_9;
int64_t t_10 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_8, 0)) tn_panic(1, 16508780742, t_10, l_8);
float t_11 = ((float *)d_8)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_12), 0)) tn_panic(217, 16508780742, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_8, 0)) tn_panic(1, 16508780742, t_13, l_8);
float t_14 = ((float *)d_8)[t_13];
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_15), 0)) tn_panic(217, 16508780742, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_8, 0)) tn_panic(1, 16508780742, t_16, l_8);
float t_17 = ((float *)d_8)[t_16];
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v5, 6, &t_18), 0)) tn_panic(217, 16508780742, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_8, 0)) tn_panic(1, 16508780742, t_19, l_8);
float t_20 = ((float *)d_8)[t_19];
S_vec4 t_21 = f_shader_new_vec4_float_float_float_float(t_11, t_14, t_17, t_20);
v6 = t_21;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v5, 3, &t_22), 0)) tn_panic(217, 16508780743, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_8, 0)) tn_panic(1, 16508780743, t_23, l_8);
float t_24 = ((float *)d_8)[t_23];
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v5, 4, &t_25), 0)) tn_panic(217, 16508780743, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_8, 0)) tn_panic(1, 16508780743, t_26, l_8);
float t_27 = ((float *)d_8)[t_26];
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v5, 5, &t_28), 0)) tn_panic(217, 16508780743, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_8, 0)) tn_panic(1, 16508780743, t_29, l_8);
float t_30 = ((float *)d_8)[t_29];
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v5, 7, &t_31), 0)) tn_panic(217, 16508780743, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_8, 0)) tn_panic(1, 16508780743, t_32, l_8);
float t_33 = ((float *)d_8)[t_32];
S_vec4 t_34 = f_shader_new_vec4_float_float_float_float(t_24, t_27, t_30, t_33);
v7 = t_34;
uint8_t t_35 = f__is_seed(v6, v7);
if ((!t_35)) {
uint8_t t_36 = f__fail_particle_pool(v0, 6);
return t_36;
}
f__put_particle_pool(v0, v4, v6, v7);
}

}

return 1;
}
static inline uint8_t f__allocate_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1, S_particle_pool_PoolWish * v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
int64_t v6;
int32_t v7;
int32_t v8;
int64_t v9;
uint8_t v10;
int32_t v11;
tn_arr * t_1 = v1->f0;
v3 = t_1;
int32_t t_2 = v2->f0;
v4 = t_2;
int32_t t_3 = f_rows_of_particle_pool(((int64_t)v4));
v5 = t_3;
v6 = (((int64_t)INT64_C(256)) * ((int64_t)v5));
uint8_t t_4 = v2->f3;
if (t_4) {
int32_t t_5 = v4;
int64_t t_6 = INT64_C(0) * 4;
int64_t t_7 = 3;
int64_t t_8 = t_6 + t_7;
int64_t t_9 = INT64_C(0) * 4;
int64_t t_10 = 3;
int64_t t_11 = t_9 + t_10;
{
for (v7 = 0; v7 < t_5; v7++) {
tn_arr * t_12 = v1->f2;
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v7, 4, &t_13), 0)) tn_panic(217, 16508780757, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, 3, &t_14), 0)) tn_panic(217, 16508780757, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16508780757, t_15, t_12->len);
float t_16 = ((float *)t_12->p)[t_15];
tn_arr * t_17 = v1->f1;
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(v7, 4, &t_18), 0)) tn_panic(217, 16508780757, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 3, &t_19), 0)) tn_panic(217, 16508780757, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16508780757, t_20, t_17->len);
float t_21 = ((float *)t_17->p)[t_20];
if (((uint8_t)tn_lt_f32(t_21, t_16))) {
tn_arr * t_22 = v1->f9;
int64_t t_23 = (int64_t)v7;
int64_t t_24 = f__born_particle_pool(v1);
if (__builtin_expect((uint32_t)t_24 != t_24, 0)) tn_panic(17, 16508780757, t_24, 5);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16508780757, t_23, t_22->len);
((uint32_t *)t_22->p)[t_23] = t_24;
}
}

}

int64_t t_25 = (int64_t)11;
static const struct { int32_t len; char d[33]; } s_26 = { 32, { 83,112,101,99,116,114,97,70,88,32,99,114,121,115,116,97,108,32,98,105,114,116,104,32,105,100,101,110,116,105,116,121,0 } };
S_gpu_draw_TextureDesc * t_27 = f_texture_desc(256, v5, 0, 0, ((tn_str *)&s_26));
tn_arr * t_28 = v1->f9;
void * t_29 = f__word_particle_pool(t_28, INT64_C(0));
int32_t t_30 = f_create_texture_at(v0, t_27, t_29, (v6 * INT64_C(4)));
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780759, t_25, v3->len);
((int64_t *)v3->p)[t_25] = ((int64_t)t_30);
int64_t t_31 = (int64_t)11;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780760, t_31, v3->len);
int64_t t_32 = ((int64_t *)v3->p)[t_31];
if ((t_32 == INT64_C(0))) {
uint8_t t_33 = f__fail_particle_pool(v1, 21);
return t_33;
}
int64_t t_34 = (int64_t)13;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780761, t_34, v3->len);
((int64_t *)v3->p)[t_34] = INT64_C(1);
}
uint8_t t_35 = v2->f2;
if (t_35) {
char *m_36 = tn_mark();
int64_t dr_37 = tn_del_in();
{
for (v8 = 0; v8 < 3; v8++) { tn_release(m_36); tn_del_round(dr_37);
tn_arr * t_38 = v1->f17;
int64_t t_39 = (int64_t)v8;
static const struct { int32_t len; char d[36]; } s_40 = { 35, { 83,112,101,99,116,114,97,70,88,32,67,80,85,32,116,119,105,110,32,112,111,115,105,116,105,111,110,32,116,101,120,116,117,114,101,0 } };
S_gpu_draw_TextureDesc * t_41 = f_texture_desc(256, v5, 3, 0, ((tn_str *)&s_40));
tn_arr * t_42 = v1->f14;
void * t_43 = f__number_particle_pool(t_42, INT64_C(0));
int32_t t_44 = f_create_texture_at(v0, t_41, t_43, (v6 * INT64_C(16)));
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16508780765, t_39, t_38->len);
((int32_t *)t_38->p)[t_39] = t_44;
tn_arr * t_45 = v1->f17;
int64_t t_46 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 16508780766, t_46, t_45->len);
int32_t t_47 = ((int32_t *)t_45->p)[t_46];
if ((t_47 == 0)) {
uint8_t t_48 = f__fail_particle_pool(v1, 22);
uint8_t t_49 = t_48;
tn_del_out(dr_37);
return t_49;
}
}
tn_release(m_36); tn_del_round(dr_37);
}
 tn_del_out(dr_37);
int64_t t_50 = (int64_t)2;
tn_arr * t_51 = v1->f17;
int64_t t_52 = (int64_t)0;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16508780768, t_52, t_51->len);
int32_t t_53 = ((int32_t *)t_51->p)[t_52];
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780768, t_50, v3->len);
((int64_t *)v3->p)[t_50] = ((int64_t)t_53);
return 1;
}
int64_t t_54 = f_fact_gpu(v0, 0);
v9 = t_54;
v10 = (v9 == INT64_C(1));
int64_t t_55 = (int64_t)8;
uint8_t t_56 = v10;
if (!t_56) {
int32_t t_57 = v2->f6;
t_56 = (t_57 == 0);
}
int64_t t_58 = f_yes_gpu(t_56);
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780773, t_55, v3->len);
((int64_t *)v3->p)[t_55] = t_58;
int64_t t_59 = (int64_t)7;
int64_t t_60;
int64_t t_61 = (int64_t)8;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780774, t_61, v3->len);
int64_t t_62 = ((int64_t *)v3->p)[t_61];
uint8_t t_63 = (t_62 == INT64_C(0));
switch (t_63) {
case INT64_C(1):
{
int32_t t_64 = v2->f6;
t_60 = ((int64_t)t_64);
break;
}
default: {
void * t_65 = v2->f5;
tn_str * t_66;
uint8_t t_67 = v10;
switch (t_67) {
case INT64_C(1):
{
static const struct { int32_t len; char d[31]; } s_68 = { 30, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,101,118,111,108,117,116,105,111,110,32,40,71,76,69,83,41,0 } };
t_66 = ((tn_str *)&s_68);
break;
}
default: {
static const struct { int32_t len; char d[24]; } s_69 = { 23, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,101,118,111,108,117,116,105,111,110,0 } };
t_66 = ((tn_str *)&s_69);
break;
}
}
int32_t t_70 = f_create_kernel(v0, t_65, 0, t_66);
t_60 = ((int64_t)t_70);
break;
}
}
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780774, t_59, v3->len);
((int64_t *)v3->p)[t_59] = t_60;
int64_t t_71 = (int64_t)7;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780775, t_71, v3->len);
int64_t t_72 = ((int64_t *)v3->p)[t_71];
if ((t_72 == INT64_C(0))) {
uint8_t t_73 = f__fail_particle_pool(v1, 20);
return t_73;
}
int32_t t_74;
uint8_t t_75 = (v9 == INT64_C(3));
switch (t_75) {
case INT64_C(1):
{
t_74 = 0;
break;
}
default: {
t_74 = 1;
break;
}
}
v11 = t_74;
int64_t t_76 = (int64_t)3;
tn_arr * t_77 = v1->f1;
void * t_78 = f__number_particle_pool(t_77, INT64_C(0));
static const struct { int32_t len; char d[20]; } s_79 = { 19, { 83,112,101,99,116,114,97,70,88,32,112,111,115,105,116,105,111,110,115,0 } };
int32_t t_80 = f_create_buffer_at(v0, 2, t_78, (((int64_t)((int64_t)v4)) * INT64_C(16)), v11, ((tn_str *)&s_79));
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780777, t_76, v3->len);
((int64_t *)v3->p)[t_76] = ((int64_t)t_80);
int64_t t_81 = (int64_t)4;
tn_arr * t_82 = v1->f2;
void * t_83 = f__number_particle_pool(t_82, INT64_C(0));
static const struct { int32_t len; char d[21]; } s_84 = { 20, { 83,112,101,99,116,114,97,70,88,32,118,101,108,111,99,105,116,105,101,115,0 } };
int32_t t_85 = f_create_buffer_at(v0, 2, t_83, (((int64_t)((int64_t)v4)) * INT64_C(16)), v11, ((tn_str *)&s_84));
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780778, t_81, v3->len);
((int64_t *)v3->p)[t_81] = ((int64_t)t_85);
int64_t t_86 = (int64_t)5;
int64_t t_87;
uint8_t t_88 = v2->f1;
uint8_t t_89 = t_88;
switch (t_89) {
case INT64_C(1):
{
t_87 = ((int64_t)v4);
break;
}
default: {
t_87 = INT64_C(1);
break;
}
}
static const struct { int32_t len; char d[24]; } s_90 = { 23, { 83,112,101,99,116,114,97,70,88,32,105,109,112,97,99,116,32,101,118,101,110,116,115,0 } };
int32_t t_91 = f_create_buffer(v0, 2, (((int64_t)t_87) * INT64_C(16)), 0, ((tn_str *)&s_90));
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780780, t_86, v3->len);
((int64_t *)v3->p)[t_86] = ((int64_t)t_91);
int64_t t_92 = (int64_t)2;
int32_t t_93;
uint8_t t_94 = v10;
switch (t_94) {
case INT64_C(1):
{
t_93 = 0;
break;
}
default: {
t_93 = 32;
break;
}
}
static const struct { int32_t len; char d[31]; } s_95 = { 30, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,112,111,115,105,116,105,111,110,32,116,101,120,116,117,114,101,0 } };
S_gpu_draw_TextureDesc * t_96 = f_texture_desc(256, v5, 3, t_93, ((tn_str *)&s_95));
tn_arr * t_97 = tn_del_arr_new(0, 0, 1, 5158, 16508780781);
int32_t t_98 = f_create_texture(v0, t_96, t_97);
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780781, t_92, v3->len);
((int64_t *)v3->p)[t_92] = ((int64_t)t_98);
if (v10) {
int64_t t_99 = (int64_t)6;
static const struct { int32_t len; char d[32]; } s_100 = { 31, { 83,112,101,99,116,114,97,70,88,32,71,76,69,83,32,114,101,110,100,101,114,32,112,111,115,105,116,105,111,110,115,0 } };
int32_t t_101 = f_create_buffer(v0, 2, (v6 * INT64_C(16)), 0, ((tn_str *)&s_100));
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780783, t_99, v3->len);
((int64_t *)v3->p)[t_99] = ((int64_t)t_101);
int64_t t_102 = (int64_t)6;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780784, t_102, v3->len);
int64_t t_103 = ((int64_t *)v3->p)[t_102];
if ((t_103 == INT64_C(0))) {
uint8_t t_104 = f__fail_particle_pool(v1, 23);
return t_104;
}
}
int64_t t_105 = (int64_t)3;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780786, t_105, v3->len);
int64_t t_106 = ((int64_t *)v3->p)[t_105];
uint8_t t_107 = (t_106 == INT64_C(0));
if (!t_107) {
int64_t t_108 = (int64_t)4;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780786, t_108, v3->len);
int64_t t_109 = ((int64_t *)v3->p)[t_108];
t_107 = (t_109 == INT64_C(0));
}
uint8_t t_110 = t_107;
if (!t_110) {
int64_t t_111 = (int64_t)5;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780786, t_111, v3->len);
int64_t t_112 = ((int64_t *)v3->p)[t_111];
t_110 = (t_112 == INT64_C(0));
}
uint8_t t_113 = t_110;
if (!t_113) {
int64_t t_114 = (int64_t)2;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780786, t_114, v3->len);
int64_t t_115 = ((int64_t *)v3->p)[t_114];
t_113 = (t_115 == INT64_C(0));
}
if (t_113) {
uint8_t t_116 = f__fail_particle_pool(v1, 24);
return t_116;
}
int64_t t_117 = (int64_t)1;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780787, t_117, v3->len);
((int64_t *)v3->p)[t_117] = ((int64_t)v4);
return 1;
}
static void f_close_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
tn_arr * t_1 = v1->f0;
v2 = t_1;
int64_t t_2 = (int64_t)11;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780793, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
if ((t_3 != INT64_C(0))) {
int64_t t_4 = (int64_t)11;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780793, t_4, v2->len);
int64_t t_5 = ((int64_t *)v2->p)[t_4];
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 16508780793, t_5, 4);
f_destroy_texture(v0, ((int32_t)t_5));
}
int64_t t_6 = (int64_t)5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780794, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if ((t_7 != INT64_C(0))) {
int64_t t_8 = (int64_t)5;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780794, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16508780794, t_9, 4);
f_destroy_buffer(v0, ((int32_t)t_9));
}
int64_t t_10 = (int64_t)6;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780795, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
if ((t_11 != INT64_C(0))) {
int64_t t_12 = (int64_t)6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780795, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 16508780795, t_13, 4);
f_destroy_buffer(v0, ((int32_t)t_13));
}
int64_t t_14 = (int64_t)9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780796, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
if ((t_15 != INT64_C(0))) {
tn_arr * t_16 = v1->f17;
tn_arr * t_17 = t_16;
int32_t t_18 = t_17->len;
for (int64_t it_17 = 0; it_17 < t_18; it_17++) {
v3 = ((int32_t *)t_17->p)[it_17];
if ((v3 != 0)) {
f_destroy_texture(v0, v3);
}
}


} else {
int64_t t_19 = (int64_t)2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780800, t_19, v2->len);
int64_t t_20 = ((int64_t *)v2->p)[t_19];
if ((t_20 != INT64_C(0))) {
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780800, t_21, v2->len);
int64_t t_22 = ((int64_t *)v2->p)[t_21];
if (__builtin_expect((int32_t)t_22 != t_22, 0)) tn_panic(17, 16508780800, t_22, 4);
f_destroy_texture(v0, ((int32_t)t_22));
}
}
int64_t t_23 = (int64_t)3;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780801, t_23, v2->len);
int64_t t_24 = ((int64_t *)v2->p)[t_23];
if ((t_24 != INT64_C(0))) {
int64_t t_25 = (int64_t)3;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780801, t_25, v2->len);
int64_t t_26 = ((int64_t *)v2->p)[t_25];
if (__builtin_expect((int32_t)t_26 != t_26, 0)) tn_panic(17, 16508780801, t_26, 4);
f_destroy_buffer(v0, ((int32_t)t_26));
}
int64_t t_27 = (int64_t)4;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780802, t_27, v2->len);
int64_t t_28 = ((int64_t *)v2->p)[t_27];
if ((t_28 != INT64_C(0))) {
int64_t t_29 = (int64_t)4;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780802, t_29, v2->len);
int64_t t_30 = ((int64_t *)v2->p)[t_29];
if (__builtin_expect((int32_t)t_30 != t_30, 0)) tn_panic(17, 16508780802, t_30, 4);
f_destroy_buffer(v0, ((int32_t)t_30));
}
int64_t t_31 = (int64_t)8;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780803, t_31, v2->len);
int64_t t_32 = ((int64_t *)v2->p)[t_31];
uint8_t t_33 = (t_32 != INT64_C(0));
if (t_33) {
int64_t t_34 = (int64_t)7;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780803, t_34, v2->len);
int64_t t_35 = ((int64_t *)v2->p)[t_34];
t_33 = (t_35 != INT64_C(0));
}
if (t_33) {
int64_t t_36 = (int64_t)7;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780803, t_36, v2->len);
int64_t t_37 = ((int64_t *)v2->p)[t_36];
if (__builtin_expect((int32_t)t_37 != t_37, 0)) tn_panic(17, 16508780803, t_37, 4);
f_destroy_compute(v0, ((int32_t)t_37));
}
int64_t l_38 = v2->len; void *d_38 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 18, l_38), 1), 1, 1.0)) {
for (v4 = 0; v4 < 18; v4++) {
int64_t t_39 = (int64_t)v4;
((int64_t *)d_38)[t_39] = INT64_C(0);
}
} else {
for (v4 = 0; v4 < 18; v4++) {
int64_t t_40 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_38, 0)) tn_panic(1, 16508780804, t_40, l_38);
((int64_t *)d_38)[t_40] = INT64_C(0);
}

}

int64_t t_41 = (int64_t)20;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780805, t_41, v2->len);
((int64_t *)v2->p)[t_41] = INT64_C(0);
int64_t t_42 = (int64_t)31;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780806, t_42, v2->len);
((int64_t *)v2->p)[t_42] = INT64_C(0);
}
static inline uint8_t f_write_particle_pool(S_particle_pool_Pool * v0, int32_t v1, S_vec4 v2, S_vec4 v3) {
tn_arr * v4;
tn_arr * t_1 = v0->f0;
v4 = t_1;
int64_t t_2 = (int64_t)31;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508780814, t_2, v4->len);
int64_t t_3 = ((int64_t *)v4->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
t_4 = (v1 < 0);
}
uint8_t t_5 = t_4;
if (!t_5) {
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508780814, t_6, v4->len);
int64_t t_7 = ((int64_t *)v4->p)[t_6];
t_5 = (((int64_t)v1) >= t_7);
}
uint8_t t_8 = t_5;
if (!t_8) {
uint8_t t_9 = f__is_seed(v2, v3);
t_8 = (!t_9);
}
if (t_8) {
return 0;
}
int64_t t_10 = (int64_t)11;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508780815, t_10, v4->len);
int64_t t_11 = ((int64_t *)v4->p)[t_10];
if ((t_11 != INT64_C(0))) {
tn_arr * t_12 = v0->f9;
int64_t t_13 = (int64_t)v1;
int64_t t_14;
float t_15 = v3.f3;
float t_16 = v2.f3;
uint8_t t_17 = ((uint8_t)tn_lt_f32(t_16, t_15));
switch (t_17) {
case INT64_C(1):
{
int64_t t_18 = f__born_particle_pool(v0);
t_14 = t_18;
break;
}
default: {
t_14 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint32_t)t_14 != t_14, 0)) tn_panic(17, 16508780816, t_14, 5);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16508780816, t_13, t_12->len);
((uint32_t *)t_12->p)[t_13] = t_14;
int64_t t_19 = (int64_t)13;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508780817, t_19, v4->len);
((int64_t *)v4->p)[t_19] = INT64_C(1);
}
f__put_particle_pool(v0, v1, v2, v3);
int64_t t_20 = (int64_t)9;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508780820, t_20, v4->len);
int64_t t_21 = ((int64_t *)v4->p)[t_20];
uint8_t t_22 = (t_21 != INT64_C(0));
if (!t_22) {
tn_arr * t_23 = v0->f8;
int64_t t_24 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16508780820, t_24, t_23->len);
int32_t t_25 = ((tn_u8 *)t_23->p)[t_24];
t_22 = (t_25 != 0);
}
if (t_22) {
return 1;
}
tn_arr * t_26 = v0->f8;
int64_t t_27 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16508780821, t_27, t_26->len);
((tn_u8 *)t_26->p)[t_27] = 1;
tn_arr * t_28 = v0->f7;
int64_t t_29 = (int64_t)15;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508780822, t_29, v4->len);
int64_t t_30 = ((int64_t *)v4->p)[t_29];
if (__builtin_expect((int32_t)t_30 != t_30, 0)) tn_panic(17, 16508780822, t_30, 4);
int64_t t_31 = (int64_t)((int32_t)t_30);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16508780822, t_31, t_28->len);
((int32_t *)t_28->p)[t_31] = v1;
int64_t t_32 = (int64_t)15;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508780823, t_32, v4->len);
int64_t t_33 = ((int64_t *)v4->p)[t_32];
((int64_t *)v4->p)[t_32] = (t_33 + INT64_C(1));
return 1;
}
static void f__forget_particle_pool(S_particle_pool_Pool * v0, int32_t v1) {
int32_t v2;
int32_t t_1 = v1;
tn_arr *r_2 = v0->f7; int64_t l_2 = r_2 ? r_2->len : 0; void *d_2 = r_2 ? r_2->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_1, l_2), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_1; v2++) {
tn_arr * t_3 = v0->f8;
int32_t t_4 = ((int32_t *)d_2)[(int64_t)v2];
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16508780828, t_5, t_3->len);
((tn_u8 *)t_3->p)[t_5] = 0;
}
} else {
for (v2 = 0; v2 < t_1; v2++) {
tn_arr * t_6 = v0->f8;
tn_arr * t_7 = v0->f7;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16508780828, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16508780828, t_10, t_6->len);
((tn_u8 *)t_6->p)[t_10] = 0;
}

}

tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)15;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16508780829, t_12, t_11->len);
((int64_t *)t_11->p)[t_12] = INT64_C(0);
}
static inline uint8_t f_flush_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1) {
tn_arr * v2;
int32_t v3;
uint8_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int64_t v9;
int64_t v10;
tn_arr * t_1 = v1->f0;
v2 = t_1;
int64_t t_2 = (int64_t)15;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780835, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 16508780835, t_3, 4);
v3 = ((int32_t)t_3);
if ((v3 == 0)) {
return 1;
}
int64_t t_4 = (int64_t)31;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780837, t_4, v2->len);
int64_t t_5 = ((int64_t *)v2->p)[t_4];
uint8_t t_6 = (t_5 == INT64_C(0));
if (!t_6) {
uint8_t t_7 = f_can_update_shared(v0);
t_6 = (!t_7);
}
if (t_6) {
return 0;
}
int64_t t_8 = (int64_t)11;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780839, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
uint8_t t_10 = (t_9 != INT64_C(0));
if (!t_10) {
int64_t t_11 = f_fact_gpu(v0, 0);
t_10 = (t_11 == INT64_C(3));
}
v4 = t_10;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v3, 8, &t_12), 0)) tn_panic(217, 16508780840, 0, 0);
tn_arr * t_13 = v1->f8;
int32_t t_14 = t_13->len;
if ((t_12 < t_14)) {
tn_arr * t_15 = v1->f7;
f__sort_particle_pool(t_15, v3);
} else {
v5 = 0;
tn_arr * t_16 = v1->f8;
int32_t t_17 = t_16->len;
int32_t t_18 = t_17;
tn_arr *r_19 = v1->f8; int64_t l_19 = r_19 ? r_19->len : 0; void *d_19 = r_19 ? r_19->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_18, l_19) && tn_counts_in(v5, INT64_C(1), 0, t_18), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_18; v6++) {
int32_t t_20 = ((tn_u8 *)d_19)[(int64_t)v6];
if ((t_20 != 0)) {
tn_arr * t_21 = v1->f7;
int64_t t_22 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16508780844, t_22, t_21->len);
((int32_t *)t_21->p)[t_22] = v6;
v5 = (v5 + 1);
}
}
} else {
for (v6 = 0; v6 < t_18; v6++) {
tn_arr * t_23 = v1->f8;
int64_t t_24 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16508780843, t_24, t_23->len);
int32_t t_25 = ((tn_u8 *)t_23->p)[t_24];
if ((t_25 != 0)) {
tn_arr * t_26 = v1->f7;
int64_t t_27 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16508780844, t_27, t_26->len);
((int32_t *)t_26->p)[t_27] = v6;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_28), 0)) tn_panic(217, 16508780845, 0, 0);
v5 = t_28;
}
}

}

}
v7 = 0;
int64_t l_29 = v2->len; void *d_29 = (void *)v2->p;
for (;;) {
if (!(v7 < v3)) break;
v8 = (v7 + 1);
for (;;) {
uint8_t t_30 = (v8 < v3);
if (t_30) {
tn_arr * t_31 = v1->f7;
int64_t t_32 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16508780852, t_32, t_31->len);
int32_t t_33 = ((int32_t *)t_31->p)[t_32];
tn_arr * t_34 = v1->f7;
int32_t t_35; if (__builtin_expect(__builtin_sub_overflow(v8, 1, &t_35), 0)) tn_panic(217, 16508780852, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16508780852, t_36, t_34->len);
int32_t t_37 = ((int32_t *)t_34->p)[t_36];
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(t_37, 1, &t_38), 0)) tn_panic(217, 16508780852, 0, 0);
t_30 = (t_33 == t_38);
}
if (!t_30) break;
v8 = (v8 + 1);
}


tn_arr * t_39 = v1->f7;
int64_t t_40 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16508780853, t_40, t_39->len);
int32_t t_41 = ((int32_t *)t_39->p)[t_40];
v9 = ((int64_t)((int64_t)t_41));
v10 = (((int64_t)(((int64_t)v8) - ((int64_t)v7))) * INT64_C(16));
if (v4) {
int64_t t_42 = (int64_t)3;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_29, 0)) tn_panic(1, 16508780856, t_42, l_29);
int64_t t_43 = ((int64_t *)d_29)[t_42];
if (__builtin_expect((int32_t)t_43 != t_43, 0)) tn_panic(17, 16508780856, t_43, 4);
tn_arr * t_44 = v1->f1;
void * t_45 = f__number_particle_pool(t_44, (v9 * INT64_C(16)));
uint8_t t_46 = f_update_storage_at(v0, ((int32_t)t_43), t_45, v10, (v9 * INT64_C(16)));
if ((!t_46)) {
return 0;
}
int64_t t_47 = (int64_t)4;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_29, 0)) tn_panic(1, 16508780857, t_47, l_29);
int64_t t_48 = ((int64_t *)d_29)[t_47];
if (__builtin_expect((int32_t)t_48 != t_48, 0)) tn_panic(17, 16508780857, t_48, 4);
tn_arr * t_49 = v1->f2;
void * t_50 = f__number_particle_pool(t_49, (v9 * INT64_C(16)));
uint8_t t_51 = f_update_storage_at(v0, ((int32_t)t_48), t_50, v10, (v9 * INT64_C(16)));
if ((!t_51)) {
return 0;
}
} else {
void * t_52 = v0->f0;
int64_t t_53 = (int64_t)3;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_29, 0)) tn_panic(1, 16508780859, t_53, l_29);
int64_t t_54 = ((int64_t *)d_29)[t_53];
tn_arr * t_55 = v1->f1;
void * t_56 = f__number_particle_pool(t_55, (v9 * INT64_C(16)));
int64_t t_57 = f_data_at(t_52, 1, t_54, (v9 * INT64_C(16)), t_56, v10);
void * t_58 = v0->f0;
int64_t t_59 = (int64_t)4;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_29, 0)) tn_panic(1, 16508780860, t_59, l_29);
int64_t t_60 = ((int64_t *)d_29)[t_59];
tn_arr * t_61 = v1->f2;
void * t_62 = f__number_particle_pool(t_61, (v9 * INT64_C(16)));
int64_t t_63 = f_data_at(t_58, 1, t_60, (v9 * INT64_C(16)), t_62, v10);
}
int64_t t_64 = (int64_t)16;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_29, 0)) tn_panic(1, 16508780862, t_64, l_29);
int64_t t_65 = ((int64_t *)d_29)[t_64];
((int64_t *)d_29)[t_64] = (t_65 + INT64_C(1));
v7 = v8;
}


f__forget_particle_pool(v1, v3);
return 1;
}
static void f__sort_particle_pool(tn_arr * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t t_1 = (v1 / 2);
{
for (v2 = 0; v2 < t_1; v2++) {
f__sink_particle_pool(v0, (((v1 / 2) - 1) - v2), v1);
}

}

int32_t t_2 = v1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
{
for (v3 = 1; v3 < t_2; v3++) {
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v1, v3, &t_4), 0)) tn_panic(217, 16508780873, 0, 0);
v4 = t_4;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 16508780874, t_5, l_3);
int32_t t_6 = ((int32_t *)d_3)[t_5];
v5 = t_6;
int64_t t_7 = (int64_t)0;
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 16508780875, t_8, l_3);
int32_t t_9 = ((int32_t *)d_3)[t_8];
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 16508780875, t_7, l_3);
((int32_t *)d_3)[t_7] = t_9;
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 16508780876, t_10, l_3);
((int32_t *)d_3)[t_10] = v5;
f__sink_particle_pool(v0, 0, v4);
}

}

}
static void f__sink_particle_pool(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
v3 = v1;
int64_t t_1 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780883, t_1, v0->len);
int32_t t_2 = ((int32_t *)v0->p)[t_1];
v4 = t_2;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
for (;;) {
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(2, v3, &t_4), 0)) tn_panic(217, 16508780884, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 16508780884, 0, 0);
if (!(t_5 < v2)) break;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(2, v3, &t_6), 0)) tn_panic(217, 16508780885, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 16508780885, 0, 0);
v5 = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_8), 0)) tn_panic(217, 16508780886, 0, 0);
uint8_t t_9 = (t_8 < v2);
if (t_9) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_10), 0)) tn_panic(217, 16508780886, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 16508780886, t_11, l_3);
int32_t t_12 = ((int32_t *)d_3)[t_11];
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 16508780886, t_13, l_3);
int32_t t_14 = ((int32_t *)d_3)[t_13];
t_9 = (t_12 > t_14);
}
if (t_9) {
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_15), 0)) tn_panic(217, 16508780886, 0, 0);
v5 = t_15;
}
int64_t t_16 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_3, 0)) tn_panic(1, 16508780887, t_16, l_3);
int32_t t_17 = ((int32_t *)d_3)[t_16];
if ((t_17 <= v4)) {
break;
}
int64_t t_18 = (int64_t)v3;
int64_t t_19 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 16508780888, t_19, l_3);
int32_t t_20 = ((int32_t *)d_3)[t_19];
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_3, 0)) tn_panic(1, 16508780888, t_18, l_3);
((int32_t *)d_3)[t_18] = t_20;
v3 = v5;
}


int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780891, t_21, v0->len);
((int32_t *)v0->p)[t_21] = v4;
}
static inline uint8_t f__send_names(S_gpu_Gpu * v0, S_particle_pool_Pool * v1, tn_arr * v2, int32_t v3) {
uint8_t t_1 = (v3 > 0);
if (t_1) {
uint8_t t_2 = f_can_update_shared(v0);
t_1 = t_2;
}
uint8_t t_3 = t_1;
if (t_3) {
tn_arr * t_4 = v1->f0;
int64_t t_5 = (int64_t)11;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16508780895, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16508780895, t_6, 4);
void * t_7 = f__word_particle_pool(v2, INT64_C(0));
uint8_t t_8 = f_update_rows_checked(v0, ((int32_t)t_6), 256, v3, t_7, (256 * 4));
t_3 = t_8;
}
return t_3;
}
static inline uint8_t f__is_share_particle_pool(float v0) {
uint8_t t_1 = (v0 >= (0.0f));
if (t_1) {
t_1 = (v0 <= (1.0f));
}
return t_1;
}
static inline uint8_t f__finite_particle_pool(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f_step_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1) {
tn_arr * v2;
tn_arr * v3;
int32_t v4;
uint8_t v5;
uint8_t v6;
int32_t v7;
int32_t v8;
uint8_t v9;
tn_arr * t_1 = v1->f0;
v2 = t_1;
tn_arr * t_2 = v1->f18;
v3 = t_2;
int64_t t_3 = (int64_t)31;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780906, t_3, v2->len);
int64_t t_4 = ((int64_t *)v2->p)[t_3];
if ((t_4 == INT64_C(0))) {
uint8_t t_5 = f__fail_particle_pool(v1, 8);
return t_5;
}
int64_t t_6 = (int64_t)9;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780907, t_6, v3->len);
float t_7 = ((float *)v3->p)[t_6];
uint8_t t_8 = (t_7 != (0.0f));
if (t_8) {
int64_t t_9 = (int64_t)10;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780907, t_9, v2->len);
int64_t t_10 = ((int64_t *)v2->p)[t_9];
t_8 = (t_10 == INT64_C(0));
}
if (t_8) {
uint8_t t_11 = f__fail_particle_pool(v1, 9);
return t_11;
}
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780908, t_12, v3->len);
float t_13 = ((float *)v3->p)[t_12];
uint8_t t_14 = (t_13 >= (0.0f));
if (t_14) {
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780908, t_15, v3->len);
float t_16 = ((float *)v3->p)[t_15];
t_14 = (t_16 <= (0.1f));
}
uint8_t t_17 = (!t_14);
if (!t_17) {
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780908, t_18, v3->len);
float t_19 = ((float *)v3->p)[t_18];
uint8_t t_20 = f__finite_particle_pool(t_19);
t_17 = (!t_20);
}
uint8_t t_21 = t_17;
if (!t_21) {
int64_t t_22 = (int64_t)2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780908, t_22, v3->len);
float t_23 = ((float *)v3->p)[t_22];
uint8_t t_24 = f__finite_particle_pool(t_23);
t_21 = (!t_24);
}
uint8_t t_25 = t_21;
if (!t_25) {
int64_t t_26 = (int64_t)3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780908, t_26, v3->len);
float t_27 = ((float *)v3->p)[t_26];
uint8_t t_28 = f__finite_particle_pool(t_27);
t_25 = (!t_28);
}
uint8_t t_29 = t_25;
if (!t_29) {
int64_t t_30 = (int64_t)4;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780908, t_30, v3->len);
float t_31 = ((float *)v3->p)[t_30];
uint8_t t_32 = f__is_share_particle_pool(t_31);
t_29 = (!t_32);
}
uint8_t t_33 = t_29;
if (!t_33) {
int64_t t_34 = (int64_t)5;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780908, t_34, v3->len);
float t_35 = ((float *)v3->p)[t_34];
uint8_t t_36 = f__finite_particle_pool(t_35);
t_33 = (!t_36);
}
uint8_t t_37 = t_33;
if (!t_37) {
int64_t t_38 = (int64_t)6;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780908, t_38, v3->len);
float t_39 = ((float *)v3->p)[t_38];
uint8_t t_40 = f__is_share_particle_pool(t_39);
t_37 = (!t_40);
}
uint8_t t_41 = t_37;
if (!t_41) {
int64_t t_42 = (int64_t)7;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780908, t_42, v3->len);
float t_43 = ((float *)v3->p)[t_42];
uint8_t t_44 = f__is_share_particle_pool(t_43);
t_41 = (!t_44);
}
if (t_41) {
uint8_t t_45 = f__fail_particle_pool(v1, 10);
return t_45;
}
int64_t t_46 = (int64_t)9;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780911, t_46, v2->len);
int64_t t_47 = ((int64_t *)v2->p)[t_46];
if ((t_47 != INT64_C(0))) {
uint8_t t_48 = f__step_twin(v0, v1);
return t_48;
}
int64_t t_49 = (int64_t)11;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780912, t_49, v2->len);
int64_t t_50 = ((int64_t *)v2->p)[t_49];
if ((t_50 != INT64_C(0))) {
int64_t t_51 = (int64_t)12;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780913, t_51, v2->len);
((int64_t *)v2->p)[t_51] = INT64_C(0);
uint8_t t_52 = f_can_update_shared(v0);
if ((!t_52)) {
uint8_t t_53 = f__fail_particle_pool(v1, 11);
return t_53;
}
}
uint8_t t_54 = f_flush_particle_pool(v0, v1);
if ((!t_54)) {
uint8_t t_55 = f__fail_particle_pool(v1, 12);
return t_55;
}
int64_t t_56 = (int64_t)0;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780917, t_56, v2->len);
int64_t t_57 = ((int64_t *)v2->p)[t_56];
int32_t t_58 = f_rows_of_particle_pool(t_57);
v4 = t_58;
int64_t t_59 = (int64_t)11;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780918, t_59, v2->len);
int64_t t_60 = ((int64_t *)v2->p)[t_59];
uint8_t t_61 = (t_60 != INT64_C(0));
if (t_61) {
int64_t t_62 = (int64_t)13;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780918, t_62, v2->len);
int64_t t_63 = ((int64_t *)v2->p)[t_62];
t_61 = (t_63 != INT64_C(0));
}
if (t_61) {
tn_arr * t_64 = v1->f9;
uint8_t t_65 = f__send_names(v0, v1, t_64, v4);
if ((!t_65)) {
uint8_t t_66 = f__fail_particle_pool(v1, 25);
return t_66;
}
int64_t t_67 = (int64_t)13;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780920, t_67, v2->len);
((int64_t *)v2->p)[t_67] = INT64_C(0);
}
int64_t t_68 = (int64_t)7;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780922, t_68, v2->len);
int64_t t_69 = ((int64_t *)v2->p)[t_68];
if (__builtin_expect((int32_t)t_69 != t_69, 0)) tn_panic(17, 16508780922, t_69, 4);
uint8_t t_70 = f_begin_compute(v0, ((int32_t)t_69));
if ((!t_70)) {
uint8_t t_71 = f__fail_particle_pool(v1, 13);
return t_71;
}
int64_t t_72 = (int64_t)3;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780923, t_72, v2->len);
int64_t t_73 = ((int64_t *)v2->p)[t_72];
if (__builtin_expect((int32_t)t_73 != t_73, 0)) tn_panic(17, 16508780923, t_73, 4);
f_compute_buffer(v0, 0, ((int32_t)t_73));
int64_t t_74 = (int64_t)4;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780924, t_74, v2->len);
int64_t t_75 = ((int64_t *)v2->p)[t_74];
if (__builtin_expect((int32_t)t_75 != t_75, 0)) tn_panic(17, 16508780924, t_75, 4);
f_compute_buffer(v0, 1, ((int32_t)t_75));
int64_t t_76 = (int64_t)5;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780925, t_76, v2->len);
int64_t t_77 = ((int64_t *)v2->p)[t_76];
if (__builtin_expect((int32_t)t_77 != t_77, 0)) tn_panic(17, 16508780925, t_77, 4);
f_compute_buffer(v0, 2, ((int32_t)t_77));
int64_t t_78 = (int64_t)6;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780926, t_78, v2->len);
int64_t t_79 = ((int64_t *)v2->p)[t_78];
v5 = (t_79 != INT64_C(0));
v6 = 1;
if (v5) {
int64_t t_80 = (int64_t)6;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780928, t_80, v2->len);
int64_t t_81 = ((int64_t *)v2->p)[t_80];
if (__builtin_expect((int32_t)t_81 != t_81, 0)) tn_panic(17, 16508780928, t_81, 4);
f_compute_buffer(v0, 3, ((int32_t)t_81));
} else {
int64_t t_82 = (int64_t)2;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780928, t_82, v2->len);
int64_t t_83 = ((int64_t *)v2->p)[t_82];
if (__builtin_expect((int32_t)t_83 != t_83, 0)) tn_panic(17, 16508780928, t_83, 4);
uint8_t t_84 = f_compute_image(v0, 0, ((int32_t)t_83));
v6 = t_84;
}
tn_arr * t_85 = v1->f19;
int64_t t_86 = (int64_t)0;
int64_t t_87 = (int64_t)0;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780929, t_87, v2->len);
int64_t t_88 = ((int64_t *)v2->p)[t_87];
int64_t t_89 = f_shader_cvt_u32_i64(((tn_i128)t_88));
if (__builtin_expect((uint32_t)t_89 != t_89, 0)) tn_panic(17, 16508780929, t_89, 5);
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 16508780929, t_86, t_85->len);
((uint32_t *)t_85->p)[t_86] = t_89;
tn_arr * t_90 = v1->f19;
int64_t t_91 = (int64_t)1;
int64_t t_92 = (int64_t)0;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780930, t_92, v3->len);
float t_93 = ((float *)v3->p)[t_92];
int64_t t_94 = f_shader_x_bcu_float(t_93);
if (__builtin_expect((uint32_t)t_94 != t_94, 0)) tn_panic(17, 16508780930, t_94, 5);
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)t_90->len, 0)) tn_panic(1, 16508780930, t_91, t_90->len);
((uint32_t *)t_90->p)[t_91] = t_94;
tn_arr * t_95 = v1->f19;
int64_t t_96 = (int64_t)2;
int64_t t_97 = (int64_t)4;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780931, t_97, v3->len);
float t_98 = ((float *)v3->p)[t_97];
int64_t t_99 = f_shader_x_bcu_float(t_98);
if (__builtin_expect((uint32_t)t_99 != t_99, 0)) tn_panic(17, 16508780931, t_99, 5);
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)t_95->len, 0)) tn_panic(1, 16508780931, t_96, t_95->len);
((uint32_t *)t_95->p)[t_96] = t_99;
tn_arr * t_100 = v1->f19;
int64_t t_101 = (int64_t)3;
int64_t t_102 = (int64_t)9;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780932, t_102, v3->len);
float t_103 = ((float *)v3->p)[t_102];
int64_t t_104 = f_shader_x_bcu_float(t_103);
if (__builtin_expect((uint32_t)t_104 != t_104, 0)) tn_panic(17, 16508780932, t_104, 5);
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_100->len, 0)) tn_panic(1, 16508780932, t_101, t_100->len);
((uint32_t *)t_100->p)[t_101] = t_104;
int64_t l_105 = v3->len; void *d_105 = (void *)v3->p;
int64_t t_106 = 4;
int64_t t_107 = INT64_C(0) + t_106;
tn_arr *r_108 = v1->f19; int64_t l_108 = r_108 ? r_108->len : 0; void *d_108 = r_108 ? r_108->p : 0;
int64_t t_109 = 1;
int64_t t_110 = INT64_C(0) + t_109;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_107, 0, 3, l_108) && tn_fits(t_110, 0, 3, l_105), 1), 1, 1.0)) {
for (v7 = 0; v7 < 3; v7++) {
int64_t t_111 = ((int64_t)4 + (int64_t)v7);
float t_112 = ((float *)d_105)[((int64_t)1 + (int64_t)v7)];
int64_t t_113 = f_shader_x_bcu_float(t_112);
if (__builtin_expect((uint32_t)t_113 != t_113, 0)) tn_panic(17, 16508780933, t_113, 5);
((uint32_t *)d_108)[t_111] = t_113;
}
} else {
for (v7 = 0; v7 < 3; v7++) {
tn_arr * t_114 = v1->f19;
int64_t t_115 = ((int64_t)4 + (int64_t)v7);
int64_t t_116 = ((int64_t)1 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)l_105, 0)) tn_panic(1, 16508780933, t_116, l_105);
float t_117 = ((float *)d_105)[t_116];
int64_t t_118 = f_shader_x_bcu_float(t_117);
if (__builtin_expect((uint32_t)t_118 != t_118, 0)) tn_panic(17, 16508780933, t_118, 5);
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)t_114->len, 0)) tn_panic(1, 16508780933, t_115, t_114->len);
((uint32_t *)t_114->p)[t_115] = t_118;
}

}

int64_t l_119 = v3->len; void *d_119 = (void *)v3->p;
int64_t t_120 = 8;
int64_t t_121 = INT64_C(0) + t_120;
tn_arr *r_122 = v1->f19; int64_t l_122 = r_122 ? r_122->len : 0; void *d_122 = r_122 ? r_122->p : 0;
int64_t t_123 = 5;
int64_t t_124 = INT64_C(0) + t_123;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_121, 0, 4, l_122) && tn_fits(t_124, 0, 4, l_119), 1), 1, 1.0)) {
for (v8 = 0; v8 < 4; v8++) {
int64_t t_125 = ((int64_t)8 + (int64_t)v8);
float t_126 = ((float *)d_119)[((int64_t)5 + (int64_t)v8)];
int64_t t_127 = f_shader_x_bcu_float(t_126);
if (__builtin_expect((uint32_t)t_127 != t_127, 0)) tn_panic(17, 16508780934, t_127, 5);
((uint32_t *)d_122)[t_125] = t_127;
}
} else {
for (v8 = 0; v8 < 4; v8++) {
tn_arr * t_128 = v1->f19;
int64_t t_129 = ((int64_t)8 + (int64_t)v8);
int64_t t_130 = ((int64_t)5 + (int64_t)v8);
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)l_119, 0)) tn_panic(1, 16508780934, t_130, l_119);
float t_131 = ((float *)d_119)[t_130];
int64_t t_132 = f_shader_x_bcu_float(t_131);
if (__builtin_expect((uint32_t)t_132 != t_132, 0)) tn_panic(17, 16508780934, t_132, 5);
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)t_128->len, 0)) tn_panic(1, 16508780934, t_129, t_128->len);
((uint32_t *)t_128->p)[t_129] = t_132;
}

}

tn_arr * t_133 = v1->f19;
f_compute_words(v0, t_133);
uint8_t t_134 = v6;
if (t_134) {
int64_t t_135 = (int64_t)0;
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780936, t_135, v2->len);
int64_t t_136 = ((int64_t *)v2->p)[t_135];
uint8_t t_137 = f_dispatch_gpu(v0, t_136, INT64_C(1));
t_134 = t_137;
}
v9 = t_134;
f_end_compute(v0);
if ((!v9)) {
uint8_t t_138 = f__fail_particle_pool(v1, 26);
return t_138;
}
uint8_t t_139 = v5;
if (t_139) {
int64_t t_140 = (int64_t)6;
if (__builtin_expect((uint64_t)t_140 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780939, t_140, v2->len);
int64_t t_141 = ((int64_t *)v2->p)[t_140];
if (__builtin_expect((int32_t)t_141 != t_141, 0)) tn_panic(17, 16508780939, t_141, 4);
int64_t t_142 = (int64_t)2;
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780939, t_142, v2->len);
int64_t t_143 = ((int64_t *)v2->p)[t_142];
if (__builtin_expect((int32_t)t_143 != t_143, 0)) tn_panic(17, 16508780939, t_143, 4);
uint8_t t_144 = f_copy_to_texture(v0, ((int32_t)t_141), ((int32_t)t_143), 256, v4, INT64_C(0), (INT64_C(256) * INT64_C(16)), 0, 16);
t_139 = (!t_144);
}
if (t_139) {
uint8_t t_145 = f__fail_particle_pool(v1, 27);
return t_145;
}
int64_t t_146 = (int64_t)11;
if (__builtin_expect((uint64_t)t_146 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780940, t_146, v2->len);
int64_t t_147 = ((int64_t *)v2->p)[t_146];
if ((t_147 != INT64_C(0))) {
int64_t t_148 = (int64_t)12;
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780940, t_148, v2->len);
((int64_t *)v2->p)[t_148] = INT64_C(1);
}
return 1;
}
static inline uint8_t f__step_twin(S_gpu_Gpu * v0, S_particle_pool_Pool * v1) {
tn_arr * v2;
tn_arr * v3;
int64_t v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v1->f0;
v2 = t_2;
tn_arr * t_3 = v1->f18;
v3 = t_3;
tn_arr * t_4 = v1->f1;
int32_t t_5 = t_4->len;
v4 = (((int64_t)((int64_t)t_5)) * INT64_C(4));
int64_t t_6 = (int64_t)11;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780950, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if ((t_7 != INT64_C(0))) {
uint8_t t_8 = f_can_update_shared(v0);
if ((!t_8)) {
uint8_t t_9 = 0;
tn_release(mark); tn_del_out(dr_1); return t_9;
}
tn_arr * t_10 = v1->f15;
void * t_11 = f__number_particle_pool(t_10, INT64_C(0));
tn_arr * t_12 = v1->f1;
void * t_13 = f__number_particle_pool(t_12, INT64_C(0));
f__copy_particle_pool(t_11, t_13, v4);
tn_arr * t_14 = v1->f16;
void * t_15 = f__number_particle_pool(t_14, INT64_C(0));
tn_arr * t_16 = v1->f2;
void * t_17 = f__number_particle_pool(t_16, INT64_C(0));
f__copy_particle_pool(t_15, t_17, v4);
}
tn_arr * t_18 = tn_arr_new(0, 4, 16508780955);
v5 = t_18;
tn_arr * t_19 = v1->f1;
tn_arr * t_20 = v1->f2;
int64_t t_21 = (int64_t)0;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780956, t_21, v3->len);
float t_22 = ((float *)v3->p)[t_21];
int64_t t_23 = (int64_t)4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780956, t_23, v3->len);
float t_24 = ((float *)v3->p)[t_23];
int64_t t_25 = (int64_t)1;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780956, t_25, v3->len);
float t_26 = ((float *)v3->p)[t_25];
int64_t t_27 = (int64_t)2;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780956, t_27, v3->len);
float t_28 = ((float *)v3->p)[t_27];
int64_t t_29 = (int64_t)3;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780956, t_29, v3->len);
float t_30 = ((float *)v3->p)[t_29];
S_vec4 t_31 = f_shader_new_vec4_float_float_float_float(t_26, t_28, t_30, (0.0f));
int64_t t_32 = (int64_t)5;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780956, t_32, v3->len);
float t_33 = ((float *)v3->p)[t_32];
int64_t t_34 = (int64_t)6;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780956, t_34, v3->len);
float t_35 = ((float *)v3->p)[t_34];
int64_t t_36 = (int64_t)7;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780956, t_36, v3->len);
float t_37 = ((float *)v3->p)[t_36];
int64_t t_38 = (int64_t)8;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780956, t_38, v3->len);
float t_39 = ((float *)v3->p)[t_38];
S_vec4 t_40 = f_shader_new_vec4_float_float_float_float(t_33, t_35, t_37, t_39);
tn_arr * t_41;
int64_t t_42 = (int64_t)9;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508780956, t_42, v3->len);
float t_43 = ((float *)v3->p)[t_42];
uint8_t t_44 = (t_43 != (0.0f));
switch (t_44) {
case INT64_C(1):
{
tn_arr * t_45 = v1->f12;
t_41 = t_45;
break;
}
default: {
t_41 = v5;
break;
}
}
int32_t t_46 = f_step_gpu_particles(t_19, t_20, t_22, t_24, t_31, t_40, t_41);
v6 = t_46;
int32_t t_47 = v6;
{
for (v7 = 0; v7 < t_47; v7++) {
tn_arr * t_48 = v1->f13;
int32_t t_49; if (__builtin_expect(__builtin_mul_overflow(v7, 4, &t_49), 0)) tn_panic(217, 16508780958, 0, 0);
int64_t t_50 = (int64_t)t_49;
tn_arr * t_51 = v1->f12;
int64_t t_52 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16508780958, t_52, t_51->len);
int64_t t_53 = ((uint32_t *)t_51->p)[t_52];
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)t_48->len, 0)) tn_panic(1, 16508780958, t_50, t_48->len);
((uint32_t *)t_48->p)[t_50] = t_53;
int64_t t_54 = v7;
int64_t t_55 = 4;
int64_t t_56 = t_54 * t_55;
int64_t t_57 = 1;
int64_t t_58 = t_56 + t_57;
int64_t t_59 = INT64_C(0) + t_58;
tn_arr *r_60 = v1->f13; int64_t l_60 = r_60 ? r_60->len : 0; void *d_60 = r_60 ? r_60->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_56 == (int32_t)t_56 && t_58 == (int32_t)t_58 && tn_fits_int(t_59, 0, 3) && tn_fits(t_59, 0, 3, l_60), 1), 1, 1.0)) {
for (v8 = 0; v8 < 3; v8++) {
int64_t t_61 = ((((int64_t)v7 * (int64_t)4) + (int64_t)1) + (int64_t)v8);
tn_arr * t_62 = v1->f1;
tn_arr * t_63 = v1->f12;
int64_t t_64 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_63->len, 0)) tn_panic(1, 16508780959, t_64, t_63->len);
int64_t t_65 = ((uint32_t *)t_63->p)[t_64];
if (__builtin_expect((int32_t)t_65 != t_65, 0)) tn_panic(17, 16508780959, t_65, 4);
int32_t t_66; if (__builtin_expect(__builtin_mul_overflow(((int32_t)t_65), 4, &t_66), 0)) tn_panic(217, 16508780959, 0, 0);
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(t_66, v8, &t_67), 0)) tn_panic(217, 16508780959, 0, 0);
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16508780959, t_68, t_62->len);
float t_69 = ((float *)t_62->p)[t_68];
int64_t t_70 = f_shader_x_bcu_float(t_69);
if (__builtin_expect((uint32_t)t_70 != t_70, 0)) tn_panic(17, 16508780959, t_70, 5);
((uint32_t *)d_60)[t_61] = t_70;
}
} else {
for (v8 = 0; v8 < 3; v8++) {
tn_arr * t_71 = v1->f13;
int32_t t_72; if (__builtin_expect(__builtin_mul_overflow(v7, 4, &t_72), 0)) tn_panic(217, 16508780959, 0, 0);
int32_t t_73; if (__builtin_expect(__builtin_add_overflow(t_72, 1, &t_73), 0)) tn_panic(217, 16508780959, 0, 0);
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(t_73, v8, &t_74), 0)) tn_panic(217, 16508780959, 0, 0);
int64_t t_75 = (int64_t)t_74;
tn_arr * t_76 = v1->f1;
tn_arr * t_77 = v1->f12;
int64_t t_78 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 16508780959, t_78, t_77->len);
int64_t t_79 = ((uint32_t *)t_77->p)[t_78];
if (__builtin_expect((int32_t)t_79 != t_79, 0)) tn_panic(17, 16508780959, t_79, 4);
int32_t t_80; if (__builtin_expect(__builtin_mul_overflow(((int32_t)t_79), 4, &t_80), 0)) tn_panic(217, 16508780959, 0, 0);
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(t_80, v8, &t_81), 0)) tn_panic(217, 16508780959, 0, 0);
int64_t t_82 = (int64_t)t_81;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)t_76->len, 0)) tn_panic(1, 16508780959, t_82, t_76->len);
float t_83 = ((float *)t_76->p)[t_82];
int64_t t_84 = f_shader_x_bcu_float(t_83);
if (__builtin_expect((uint32_t)t_84 != t_84, 0)) tn_panic(17, 16508780959, t_84, 5);
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_71->len, 0)) tn_panic(1, 16508780959, t_75, t_71->len);
((uint32_t *)t_71->p)[t_75] = t_84;
}

}

}

}

int64_t t_85 = (int64_t)17;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780961, t_85, v2->len);
((int64_t *)v2->p)[t_85] = ((int64_t)v6);
uint8_t t_86 = f_pack_particle_pool(v0, v1);
if (t_86) {
uint8_t t_87 = 1;
tn_release(mark); tn_del_out(dr_1); return t_87;
}
int64_t t_88 = (int64_t)11;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780963, t_88, v2->len);
int64_t t_89 = ((int64_t *)v2->p)[t_88];
if ((t_89 != INT64_C(0))) {
tn_arr * t_90 = v1->f1;
void * t_91 = f__number_particle_pool(t_90, INT64_C(0));
tn_arr * t_92 = v1->f15;
void * t_93 = f__number_particle_pool(t_92, INT64_C(0));
f__copy_particle_pool(t_91, t_93, v4);
tn_arr * t_94 = v1->f2;
void * t_95 = f__number_particle_pool(t_94, INT64_C(0));
tn_arr * t_96 = v1->f16;
void * t_97 = f__number_particle_pool(t_96, INT64_C(0));
f__copy_particle_pool(t_95, t_97, v4);
int64_t t_98 = (int64_t)17;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780967, t_98, v2->len);
((int64_t *)v2->p)[t_98] = INT64_C(0);
}
uint8_t t_99 = 0;
tn_release(mark); tn_del_out(dr_1); return t_99;
}
static inline uint8_t f_pack_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_arr * t_1 = v1->f0;
v2 = t_1;
int64_t t_2 = (int64_t)9;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780975, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
int64_t t_5 = (int64_t)31;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780975, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
t_4 = (t_6 == INT64_C(0));
}
if (t_4) {
return 0;
}
int64_t t_7 = (int64_t)11;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780976, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
if ((t_8 != INT64_C(0))) {
int64_t t_9 = (int64_t)12;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780977, t_9, v2->len);
((int64_t *)v2->p)[t_9] = INT64_C(0);
uint8_t t_10 = f_can_update_shared(v0);
if ((!t_10)) {
return 0;
}
}
tn_arr * t_11 = v1->f1;
tn_arr * t_12 = v1->f2;
S_vectors_Vec t_13 = v1->f20;
S_vectors_Vec t_14 = v1->f21;
tn_arr * t_15 = v1->f11;
tn_arr * t_16 = v1->f14;
int32_t t_17 = f_drawn_gpu_particles(t_11, t_12, t_13, t_14, t_15, t_16);
v3 = t_17;
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780981, t_18, v2->len);
((int64_t *)v2->p)[t_18] = ((int64_t)v3);
if ((v3 > 0)) {
int64_t t_19 = (int64_t)18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780983, t_19, v2->len);
int64_t t_20 = ((int64_t *)v2->p)[t_19];
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 16508780983, t_20, 4);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(((int32_t)t_20), 1, &t_21), 0)) tn_panic(217, 16508780983, 0, 0);
v4 = (t_21 % 3);
int32_t t_22 = f_rows_of_particle_pool(((int64_t)v3));
v5 = t_22;
int64_t t_23 = (int64_t)11;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780985, t_23, v2->len);
int64_t t_24 = ((int64_t *)v2->p)[t_23];
if ((t_24 != INT64_C(0))) {
int32_t t_25 = v3;
tn_arr *r_26 = v1->f10; int64_t l_26 = r_26 ? r_26->len : 0; void *d_26 = r_26 ? r_26->p : 0;
tn_arr *r_27 = v1->f11; int64_t l_27 = r_27 ? r_27->len : 0; void *d_27 = r_27 ? r_27->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_25, l_26) && tn_fits(INT64_C(0), 0, t_25, l_27), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_25; v6++) {
int64_t t_28 = (int64_t)v6;
tn_arr * t_29 = v1->f9;
int64_t t_30 = ((uint32_t *)d_27)[(int64_t)v6];
if (__builtin_expect((int32_t)t_30 != t_30, 0)) tn_panic(17, 16508780986, t_30, 4);
int64_t t_31 = (int64_t)((int32_t)t_30);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16508780986, t_31, t_29->len);
int64_t t_32 = ((uint32_t *)t_29->p)[t_31];
((uint32_t *)d_26)[t_28] = t_32;
}
} else {
for (v6 = 0; v6 < t_25; v6++) {
tn_arr * t_33 = v1->f10;
int64_t t_34 = (int64_t)v6;
tn_arr * t_35 = v1->f9;
tn_arr * t_36 = v1->f11;
int64_t t_37 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16508780986, t_37, t_36->len);
int64_t t_38 = ((uint32_t *)t_36->p)[t_37];
if (__builtin_expect((int32_t)t_38 != t_38, 0)) tn_panic(17, 16508780986, t_38, 4);
int64_t t_39 = (int64_t)((int32_t)t_38);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16508780986, t_39, t_35->len);
int64_t t_40 = ((uint32_t *)t_35->p)[t_39];
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 16508780986, t_34, t_33->len);
((uint32_t *)t_33->p)[t_34] = t_40;
}

}

tn_arr * t_41 = v1->f17;
int64_t t_42 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16508780988, t_42, t_41->len);
int32_t t_43 = ((int32_t *)t_41->p)[t_42];
tn_arr * t_44 = v1->f14;
void * t_45 = f__number_particle_pool(t_44, INT64_C(0));
uint8_t t_46 = f_update_rows_checked(v0, t_43, 256, v5, t_45, (256 * 16));
uint8_t t_47 = (!t_46);
if (!t_47) {
tn_arr * t_48 = v1->f10;
uint8_t t_49 = f__send_names(v0, v1, t_48, v5);
t_47 = (!t_49);
}
if (t_47) {
uint8_t t_50 = f__fail_particle_pool(v1, 28);
return t_50;
}
} else {
tn_arr * t_51 = v1->f17;
int64_t t_52 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16508780989, t_52, t_51->len);
int32_t t_53 = ((int32_t *)t_51->p)[t_52];
tn_arr * t_54 = v1->f14;
void * t_55 = f__number_particle_pool(t_54, INT64_C(0));
f_update_rows(v0, t_53, 256, v5, t_55, (256 * 16));
}
int64_t t_56 = (int64_t)18;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780990, t_56, v2->len);
((int64_t *)v2->p)[t_56] = ((int64_t)v4);
int64_t t_57 = (int64_t)2;
tn_arr * t_58 = v1->f17;
int64_t t_59 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 16508780991, t_59, t_58->len);
int32_t t_60 = ((int32_t *)t_58->p)[t_59];
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780991, t_57, v2->len);
((int64_t *)v2->p)[t_57] = ((int64_t)t_60);
}
int64_t t_61 = (int64_t)11;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780993, t_61, v2->len);
int64_t t_62 = ((int64_t *)v2->p)[t_61];
if ((t_62 != INT64_C(0))) {
int64_t t_63 = (int64_t)12;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780993, t_63, v2->len);
((int64_t *)v2->p)[t_63] = INT64_C(1);
}
return 1;
}
static inline int64_t f_emit_particle_pool(S_particle_pool_Pool * v0, S_vec4 v1, S_vec4 v2) {
tn_arr * v3;
int32_t v4;
tn_arr * t_1 = v0->f0;
v3 = t_1;
int64_t t_2 = (int64_t)21;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781002, t_2, v3->len);
int64_t t_3 = ((int64_t *)v3->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
float t_5 = v1.f3;
uint8_t t_6 = (t_5 >= (0.0f));
if (t_6) {
float t_7 = v2.f3;
t_6 = ((uint8_t)tn_lt_f32((0.0f), t_7));
}
uint8_t t_8 = t_6;
if (t_8) {
float t_9 = v1.f3;
float t_10 = v2.f3;
t_8 = ((uint8_t)tn_lt_f32(t_9, t_10));
}
uint8_t t_11 = t_8;
if (t_11) {
float t_12 = v2.f3;
float t_13 = v2.f3;
t_11 = ((t_12 - t_13) == (0.0f));
}
t_4 = (!t_11);
}
if (t_4) {
int64_t t_14 = f__refuse_particle_pool(v0);
return t_14;
}
tn_arr * t_15 = v0->f6;
int64_t t_16 = (int64_t)21;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781003, t_16, v3->len);
int64_t t_17 = ((int64_t *)v3->p)[t_16];
int64_t t_18 = (t_17 - INT64_C(1));
if (__builtin_expect((int32_t)t_18 != t_18, 0)) tn_panic(17, 16508781003, t_18, 4);
int64_t t_19 = (int64_t)((int32_t)t_18);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16508781003, t_19, t_15->len);
int32_t t_20 = ((int32_t *)t_15->p)[t_19];
v4 = t_20;
uint8_t t_21 = f_write_particle_pool(v0, v4, v1, v2);
if ((!t_21)) {
int64_t t_22 = f__refuse_particle_pool(v0);
return t_22;
}
int64_t t_23 = (int64_t)21;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781005, t_23, v3->len);
int64_t t_24 = ((int64_t *)v3->p)[t_23];
((int64_t *)v3->p)[t_23] = (t_24 - INT64_C(1));
int64_t t_25 = (int64_t)22;
int64_t t_26;
int64_t t_27 = (int64_t)22;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781007, t_27, v3->len);
int64_t t_28 = ((int64_t *)v3->p)[t_27];
uint8_t t_29 = (t_28 == INT64_C(4294967295));
switch (t_29) {
case INT64_C(1):
{
t_26 = INT64_C(1);
break;
}
default: {
int64_t t_30 = (int64_t)22;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781007, t_30, v3->len);
int64_t t_31 = ((int64_t *)v3->p)[t_30];
t_26 = (t_31 + INT64_C(1));
break;
}
}
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781007, t_25, v3->len);
((int64_t *)v3->p)[t_25] = t_26;
tn_arr * t_32 = v0->f3;
int64_t t_33 = (int64_t)v4;
int64_t t_34 = (int64_t)22;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781008, t_34, v3->len);
int64_t t_35 = ((int64_t *)v3->p)[t_34];
int64_t t_36 = f_shader_cvt_u32_i64(((tn_i128)t_35));
if (__builtin_expect((uint32_t)t_36 != t_36, 0)) tn_panic(17, 16508781008, t_36, 5);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16508781008, t_33, t_32->len);
((uint32_t *)t_32->p)[t_33] = t_36;
tn_arr * t_37 = v0->f4;
int64_t t_38 = (int64_t)v4;
float t_39 = v1.f3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16508781009, t_38, t_37->len);
((float *)t_37->p)[t_38] = t_39;
tn_arr * t_40 = v0->f5;
int64_t t_41 = (int64_t)v4;
float t_42 = v2.f3;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16508781010, t_41, t_40->len);
((float *)t_40->p)[t_41] = t_42;
int64_t t_43 = (int64_t)20;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781011, t_43, v3->len);
int64_t t_44 = ((int64_t *)v3->p)[t_43];
((int64_t *)v3->p)[t_43] = (t_44 + INT64_C(1));
int64_t t_45 = (int64_t)23;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781012, t_45, v3->len);
int64_t t_46 = ((int64_t *)v3->p)[t_45];
((int64_t *)v3->p)[t_45] = (t_46 + INT64_C(1));
int64_t t_47 = (int64_t)22;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781013, t_47, v3->len);
int64_t t_48 = ((int64_t *)v3->p)[t_47];
return (((int64_t)((uint64_t)((int64_t)((int64_t)v4)) << (32 & 63))) | t_48);
}
static inline int64_t f__refuse_particle_pool(S_particle_pool_Pool * v0) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)26;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508781017, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
return INT64_C(0);
}
static inline uint8_t f__release_particle_pool(S_particle_pool_Pool * v0, int32_t v1) {
S_vec4 t_1 = f_shader_new_vec4_float((0.0f));
S_vec4 t_2 = f_shader_new_vec4_float((0.0f));
uint8_t t_3 = f_write_particle_pool(v0, v1, t_1, t_2);
if ((!t_3)) {
return 0;
}
tn_arr * t_4 = v0->f3;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16508781023, t_5, t_4->len);
((uint32_t *)t_4->p)[t_5] = INT64_C(0);
tn_arr * t_6 = v0->f6;
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)21;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16508781024, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16508781024, t_9, 4);
int64_t t_10 = (int64_t)((int32_t)t_9);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16508781024, t_10, t_6->len);
((int32_t *)t_6->p)[t_10] = v1;
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)21;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16508781025, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
((int64_t *)t_11->p)[t_12] = (t_13 + INT64_C(1));
tn_arr * t_14 = v0->f0;
int64_t t_15 = (int64_t)20;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16508781026, t_15, t_14->len);
int64_t t_16 = ((int64_t *)t_14->p)[t_15];
((int64_t *)t_14->p)[t_15] = (t_16 - INT64_C(1));
return 1;
}
static inline uint8_t f_kill_particle_pool(S_particle_pool_Pool * v0, int64_t v1, int64_t v2) {
uint8_t t_1 = (v2 == INT64_C(0));
if (!t_1) {
t_1 = (v1 < INT64_C(0));
}
uint8_t t_2 = t_1;
if (!t_2) {
tn_arr * t_3 = v0->f3;
int32_t t_4 = t_3->len;
t_2 = (v1 >= ((int64_t)t_4));
}
uint8_t t_5 = t_2;
if (!t_5) {
tn_arr * t_6 = v0->f3;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16508781031, v1, 4);
int64_t t_7 = (int64_t)((int32_t)v1);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16508781031, t_7, t_6->len);
int64_t t_8 = ((uint32_t *)t_6->p)[t_7];
t_5 = (((int64_t)t_8) != v2);
}
uint8_t t_9 = t_5;
if (!t_9) {
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16508781031, v1, 4);
uint8_t t_10 = f__release_particle_pool(v0, ((int32_t)v1));
t_9 = (!t_10);
}
if (t_9) {
return 0;
}
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)24;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16508781032, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
((int64_t *)t_11->p)[t_12] = (t_13 + INT64_C(1));
return 1;
}
static inline uint8_t f_step_slots(S_gpu_Gpu * v0, S_particle_pool_Pool * v1) {
float v2;
int32_t v3;
tn_arr * t_1 = v1->f18;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508781038, t_2, t_1->len);
float t_3 = ((float *)t_1->p)[t_2];
v2 = t_3;
tn_arr * t_4 = v1->f0;
int64_t t_5 = (int64_t)31;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16508781039, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
uint8_t t_7 = (t_6 == INT64_C(0));
if (!t_7) {
uint8_t t_8 = (v2 >= (0.0f));
if (t_8) {
t_8 = (v2 <= (0.1f));
}
t_7 = (!t_8);
}
uint8_t t_9 = t_7;
if (!t_9) {
uint8_t t_10 = f_step_particle_pool(v0, v1);
t_9 = (!t_10);
}
if (t_9) {
return 0;
}
tn_arr * t_11 = v1->f0;
int64_t t_12 = (int64_t)20;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16508781040, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
if ((t_13 == INT64_C(0))) {
return 1;
}
tn_arr * t_14 = v1->f3;
int32_t t_15 = t_14->len;
int32_t t_16 = t_15;
{
for (v3 = 0; v3 < t_16; v3++) {
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16508781042, t_18, t_17->len);
int64_t t_19 = ((uint32_t *)t_17->p)[t_18];
if ((t_19 == INT64_C(0))) {
continue;
}
tn_arr * t_20 = v1->f4;
int64_t t_21 = (int64_t)v3;
tn_arr * t_22 = v1->f5;
int64_t t_23 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16508781043, t_23, t_22->len);
float t_24 = ((float *)t_22->p)[t_23];
tn_arr * t_25 = v1->f4;
int64_t t_26 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16508781043, t_26, t_25->len);
float t_27 = ((float *)t_25->p)[t_26];
float t_28 = tn_min_f32(t_24, (t_27 + v2));
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16508781043, t_21, t_20->len);
((float *)t_20->p)[t_21] = t_28;
tn_arr * t_29 = v1->f4;
int64_t t_30 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16508781044, t_30, t_29->len);
float t_31 = ((float *)t_29->p)[t_30];
tn_arr * t_32 = v1->f5;
int64_t t_33 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16508781044, t_33, t_32->len);
float t_34 = ((float *)t_32->p)[t_33];
uint8_t t_35 = (t_31 >= t_34);
if (t_35) {
uint8_t t_36 = f__release_particle_pool(v1, v3);
t_35 = t_36;
}
if (t_35) {
tn_arr * t_37 = v1->f0;
int64_t t_38 = (int64_t)25;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16508781044, t_38, t_37->len);
int64_t t_39 = ((int64_t *)t_37->p)[t_38];
((int64_t *)t_37->p)[t_38] = (t_39 + INT64_C(1));
}
}

}

return 1;
}
static inline void f__bring_fx_arena(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f__float_at_fx_arena(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__long_at_fx_arena(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__word_at_fx_arena(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static tn_str * f_error_text_fx_arena(int32_t v0) {
tn_str * t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[51]; } s_3 = { 50, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,97,114,101,110,97,32,99,97,112,97,99,105,116,121,47,97,112,112,101,97,114,97,110,99,101,32,105,110,118,97,108,105,100,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
case INT64_C(2):
{
static const struct { int32_t len; char d[57]; } s_4 = { 56, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,97,114,101,110,97,32,71,80,85,32,115,116,111,114,97,103,101,32,105,110,105,116,105,97,108,105,122,97,116,105,111,110,32,102,97,105,108,101,100,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[45]; } s_5 = { 44, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,101,109,105,116,116,101,114,32,115,112,97,119,110,32,102,114,97,109,101,32,105,110,118,97,108,105,100,0 } };
t_1 = ((tn_str *)&s_5);
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[44]; } s_6 = { 43, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,97,114,101,110,97,32,71,80,85,32,101,118,111,108,117,116,105,111,110,32,102,97,105,108,101,100,0 } };
t_1 = ((tn_str *)&s_6);
break;
}
case INT64_C(6):
{
static const struct { int32_t len; char d[56]; } s_7 = { 55, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,112,101,114,45,115,108,111,116,32,97,112,112,101,97,114,97,110,99,101,32,112,117,98,108,105,99,97,116,105,111,110,32,102,97,105,108,101,100,0 } };
t_1 = ((tn_str *)&s_7);
break;
}
case INT64_C(7):
{
static const struct { int32_t len; char d[40]; } s_8 = { 39, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,97,112,112,101,97,114,97,110,99,101,32,100,114,97,119,32,102,97,105,108,101,100,0 } };
t_1 = ((tn_str *)&s_8);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
t_1 = ((tn_str *)&s_9);
break;
}
}
return t_1;
}
static inline int64_t f__ask_fx_arena(S_fx_arena_Arena * v0, int32_t v1, int64_t v2, int64_t v3) {
void * t_1 = v0->f1;
int64_t t_2 = f_ask_gpu(t_1, v1, v2, v3);
return t_2;
}
static inline uint8_t f__is_sound_fx_arena(S_fx_arena_ArenaWish * v0, tn_arr * v1) {
int32_t v2;
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 < 1);
if (!t_2) {
int32_t t_3 = v0->f0;
t_2 = (t_3 > 65536);
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f_is_look(v1);
t_4 = (!t_5);
}
if (t_4) {
return 0;
}
int64_t l_6 = v1->len; void *d_6 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 3, l_6), 1), 1, 1.0)) {
for (v2 = 0; v2 < 3; v2++) {
float t_7 = ((float *)d_6)[(int64_t)v2];
uint8_t t_8 = (t_7 >= (0.0f));
if (t_8) {
float t_9 = ((float *)d_6)[(int64_t)v2];
t_8 = (t_9 <= (8.0f));
}
if ((!t_8)) {
return 0;
}
}
} else {
for (v2 = 0; v2 < 3; v2++) {
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 16559112307, t_10, l_6);
float t_11 = ((float *)d_6)[t_10];
uint8_t t_12 = (t_11 >= (0.0f));
if (t_12) {
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_6, 0)) tn_panic(1, 16559112307, t_13, l_6);
float t_14 = ((float *)d_6)[t_13];
t_12 = (t_14 <= (8.0f));
}
if ((!t_12)) {
return 0;
}
}

}

return 1;
}
static S_fx_arena_Arena * f_arena(S_gpu_Gpu * v0, void * v1, S_fx_arena_ArenaWish * v2, tn_arr * v3, tn_arr * v4) {
tn_arr * v5;
uint8_t v6;
int32_t v7;
S_particle_pool_PoolWish * v8;
uint8_t v9;
S_gpu_particles_GpuBirths v10;
S_fx_arena_Arena * v11;
int32_t v12;
int64_t v13;
tn_arr * t_1 = tn_del_arr_fill(22, &(int64_t){ INT64_C(0) }, 8, 5167, 16559112314);
v5 = t_1;
uint8_t t_2 = f__is_sound_fx_arena(v2, v3);
v6 = t_2;
int32_t t_3;
uint8_t t_4 = v6;
switch (t_4) {
case INT64_C(1):
{
int32_t t_5 = v2->f0;
t_3 = t_5;
break;
}
default: {
t_3 = 1;
break;
}
}
v7 = t_3;
uint8_t t_6 = v2->f1;
uint8_t t_7 = f_needs_names(v3);
void * t_8 = v2->f3;
int32_t t_9 = v2->f5;
S_particle_pool_PoolWish * t_10 = tn_alloc(sizeof(S_particle_pool_PoolWish));
t_10->f0 = v7;
t_10->f1 = t_6;
t_10->f2 = 0;
t_10->f3 = t_7;
t_10->f4 = 1;
t_10->f5 = t_8;
t_10->f6 = t_9;
t_10->f7 = INT64_C(0);
v8 = t_10;
uint8_t t_11 = (!v6);
if (!t_11) {
uint8_t t_12 = v2->f1;
int32_t t_13 = f_refusal_particle_pool(v0, ((int64_t)v7), t_12, 0);
t_11 = (t_13 != 0);
}
v9 = t_11;
S_gpu_particles_GpuBirths t_14 = (S_gpu_particles_GpuBirths){ .f0 = (0.0f), .f1 = (0.0f), .f2 = INT64_C(0), .f3 = (1.0f), .f4 = (0.0f), .f5 = (0.0f), .f6 = INT64_C(1), .f7 = INT64_C(1), .f8 = 0, .f9 = (0.0f) };
v10 = t_14;
S_particle_pool_Pool * t_15;
uint8_t t_16 = v9;
switch (t_16) {
case INT64_C(1):
{
S_particle_pool_Pool * t_17 = f__no_pool(v8);
t_15 = t_17;
break;
}
default: {
void * t_18 = f_nothing_gpu();
S_particle_pool_Pool * t_19 = f_pool_particle_pool(v0, v8, t_18, 0);
t_15 = t_19;
break;
}
}
tn_arr * t_20 = tn_arr_fill(8, &(uint32_t){ INT64_C(0) }, 4, 16559112323);
tn_arr * t_21 = tn_del_arr_fill(19, &(int64_t){ INT64_C(0) }, 8, 5167, 16559112323);
tn_arr * t_22 = tn_arr_copy(v3, 4, 16559112323);
tn_arr * t_23 = tn_del_arr_fill(10, &(float){ (0.0f) }, 4, 5166, 16559112324);
tn_arr * t_24 = tn_del_arr_fill(64, &(int64_t){ INT64_C(0) }, 8, 5167, 16559112324);
tn_arr * t_25 = tn_del_arr_fill(64, &(int32_t){ 0 }, 4, 5163, 16559112324);
tn_arr * t_26 = tn_arr_fill(64, (S_gpu_particles_GpuBirths[]){ v10 }, sizeof(S_gpu_particles_GpuBirths), 16559112324);
S_gpu_particles_GpuBirthRun t_27 = f_first_run(v10);
tn_arr * t_28 = tn_arr_fill(64, (S_gpu_particles_GpuBirthRun[]){ t_27 }, sizeof(S_gpu_particles_GpuBirthRun), 16559112324);
tn_arr * t_29 = tn_arr_new(1, sizeof(S_gpu_particles_GpuBirths), 16559112324);
((S_gpu_particles_GpuBirths *)t_29->p)[0] = v10;
S_gpu_particles_GpuBirthRun t_30 = f_first_run(v10);
tn_arr * t_31 = tn_arr_new(1, sizeof(S_gpu_particles_GpuBirthRun), 16559112325);
((S_gpu_particles_GpuBirthRun *)t_31->p)[0] = t_30;
tn_arr * t_32 = tn_arr_new(0, sizeof(S_gpu_particles_GpuBorn), 16559112325);
tn_arr * t_33 = tn_del_arr_fill(64, &(int32_t){ 0 }, 4, 5163, 16559112325);
tn_arr * t_34 = tn_del_arr_fill((64 * 4), &(float){ (0.0f) }, 4, 5166, 16559112325);
S_vectors_Vec t_35 = f_up_vectors((0.0f));
tn_arr * t_36 = tn_arr_fill(64, (S_vectors_Vec[]){ t_35 }, sizeof(S_vectors_Vec), 16559112325);
S_vectors_Vec t_37 = f_up_vectors((0.0f));
tn_arr * t_38 = tn_arr_fill(64, (S_vectors_Vec[]){ t_37 }, sizeof(S_vectors_Vec), 16559112325);
tn_arr * t_39 = tn_del_arr_fill((64 * 5), &(float){ (1.0f) }, 4, 5166, 16559112326);
tn_arr * t_40 = tn_del_arr_fill((64 * 4), &(int64_t){ INT64_C(0) }, 8, 5167, 16559112326);
tn_arr * t_41 = tn_del_arr_fill(v7, &(int32_t){ (-1) }, 4, 5163, 16559112326);
tn_arr * t_42 = tn_del_arr_new(0, 0, 4, 5166, 16559112326);
tn_arr * t_43 = tn_del_arr_fill(5, &(float){ (0.0f) }, 4, 5166, 16559112326);
S_fx_arena_Arena * t_44 = tn_alloc(sizeof(S_fx_arena_Arena));
t_44->f0 = v5;
t_44->f1 = v1;
t_44->f2 = t_15;
t_44->f3 = t_20;
t_44->f4 = t_21;
t_44->f5 = t_22;
t_44->f6 = t_23;
t_44->f7 = t_24;
t_44->f8 = t_25;
t_44->f9 = t_26;
t_44->f10 = t_28;
t_44->f11 = t_29;
t_44->f12 = t_31;
t_44->f13 = t_32;
t_44->f14 = t_33;
t_44->f15 = t_34;
t_44->f16 = t_36;
t_44->f17 = t_38;
t_44->f18 = t_39;
t_44->f19 = t_40;
t_44->f20 = t_41;
t_44->f21 = t_42;
t_44->f22 = t_43;
v11 = t_44;
int64_t l_45 = v4->len; void *d_45 = (void *)v4->p;
tn_arr *r_46 = v11->f6; int64_t l_46 = r_46 ? r_46->len : 0; void *d_46 = r_46 ? r_46->p : 0;
int64_t t_47 = 1;
int64_t t_48 = INT64_C(0) - t_47;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 1, 10, l_46) && tn_fits(t_48, 1, 10, l_45), 1), 1, 1.0)) {
for (v12 = 1; v12 < 10; v12++) {
int64_t t_49 = (int64_t)v12;
float t_50 = ((float *)d_45)[((int64_t)v12 - (int64_t)1)];
((float *)d_46)[t_49] = t_50;
}
} else {
for (v12 = 1; v12 < 10; v12++) {
tn_arr * t_51 = v11->f6;
int64_t t_52 = (int64_t)v12;
int64_t t_53 = ((int64_t)v12 - (int64_t)1);
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_45, 0)) tn_panic(1, 16559112328, t_53, l_45);
float t_54 = ((float *)d_45)[t_53];
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16559112328, t_52, t_51->len);
((float *)t_51->p)[t_52] = t_54;
}

}

int64_t t_55 = (int64_t)2;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112329, t_55, v5->len);
((int64_t *)v5->p)[t_55] = INT64_C(1);
int64_t t_56 = (int64_t)4;
S_particle_pool_Pool * t_57 = v11->f2;
tn_arr * t_58 = t_57->f0;
void * t_59 = f__long_at_fx_arena(t_58, INT64_C(0));
int64_t t_60 = f_address_gpu(t_59);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112330, t_56, v5->len);
((int64_t *)v5->p)[t_56] = t_60;
int64_t t_61 = (int64_t)5;
tn_arr * t_62 = v11->f22;
void * t_63 = f__float_at_fx_arena(t_62, INT64_C(0));
int64_t t_64 = f_address_gpu(t_63);
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112331, t_61, v5->len);
((int64_t *)v5->p)[t_61] = t_64;
if ((!v6)) {
int64_t t_65 = (int64_t)3;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112333, t_65, v5->len);
((int64_t *)v5->p)[t_65] = INT64_C(1);
return v11;
}
S_particle_pool_Pool * t_66 = v11->f2;
tn_arr * t_67 = t_66->f0;
int64_t t_68 = (int64_t)31;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_67->len, 0)) tn_panic(1, 16559112336, t_68, t_67->len);
int64_t t_69 = ((int64_t *)t_67->p)[t_68];
if ((t_69 == INT64_C(0))) {
int64_t t_70 = (int64_t)3;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112337, t_70, v5->len);
((int64_t *)v5->p)[t_70] = INT64_C(2);
return v11;
}
int64_t t_71 = f__ask_fx_arena(v11, 0, INT64_C(0), INT64_C(0));
v13 = t_71;
if ((v13 == INT64_C(0))) {
int64_t t_72 = (int64_t)3;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112342, t_72, v5->len);
((int64_t *)v5->p)[t_72] = INT64_C(3);
S_particle_pool_Pool * t_73 = v11->f2;
f_close_particle_pool(v0, t_73);
return v11;
}
tn_arr * t_74 = v11->f3;
void * t_75 = f__word_at_fx_arena(t_74, INT64_C(0));
void * t_76 = f_pointer_gpu(v13);
f__bring_fx_arena(t_75, t_76, (INT64_C(4) * INT64_C(8)));
uint8_t t_77 = v2->f2;
uint8_t t_78 = t_77;
if (t_78) {
tn_arr * t_79 = v11->f4;
void * t_80 = v2->f4;
int32_t t_81 = v2->f6;
int32_t t_82 = f_make_order(v0, t_79, ((int64_t)v7), 0, t_80, t_81);
t_78 = (t_82 != 0);
}
if (t_78) {
int64_t t_83 = (int64_t)15;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112347, t_83, v5->len);
int64_t t_84 = ((int64_t *)v5->p)[t_83];
((int64_t *)v5->p)[t_83] = (t_84 + INT64_C(1));
}
int64_t t_85 = (int64_t)0;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112348, t_85, v5->len);
((int64_t *)v5->p)[t_85] = INT64_C(1);
return v11;
}
static S_particle_pool_Pool * f__no_pool(S_particle_pool_PoolWish * v0) {
tn_arr * t_1 = tn_del_arr_fill(32, &(int64_t){ INT64_C(0) }, 8, 5167, 16559112355);
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 5166, 16559112355);
tn_arr * t_3 = tn_del_arr_new(0, 0, 4, 5166, 16559112355);
tn_arr * t_4 = tn_arr_new(0, 4, 16559112355);
tn_arr * t_5 = tn_del_arr_new(0, 0, 4, 5166, 16559112355);
tn_arr * t_6 = tn_del_arr_new(0, 0, 4, 5166, 16559112355);
tn_arr * t_7 = tn_del_arr_new(0, 0, 4, 5163, 16559112355);
tn_arr * t_8 = tn_del_arr_new(0, 0, 4, 5163, 16559112355);
tn_arr * t_9 = tn_del_arr_new(0, 0, 1, 5158, 16559112355);
tn_arr * t_10 = tn_arr_new(0, 4, 16559112355);
tn_arr * t_11 = tn_arr_new(0, 4, 16559112355);
tn_arr * t_12 = tn_arr_new(0, 4, 16559112355);
tn_arr * t_13 = tn_arr_new(0, 4, 16559112355);
tn_arr * t_14 = tn_arr_new(0, 4, 16559112355);
tn_arr * t_15 = tn_del_arr_new(0, 0, 4, 5166, 16559112356);
tn_arr * t_16 = tn_del_arr_new(0, 0, 4, 5166, 16559112356);
tn_arr * t_17 = tn_del_arr_new(0, 0, 4, 5166, 16559112356);
tn_arr * t_18 = tn_del_arr_new(0, 0, 4, 5163, 16559112356);
tn_arr * t_19 = tn_del_arr_fill(10, &(float){ (0.0f) }, 4, 5166, 16559112356);
tn_arr * t_20 = tn_arr_new(0, 4, 16559112356);
S_vectors_Vec t_21 = f_up_vectors((0.0f));
S_vectors_Vec t_22 = f_up_vectors((0.0f));
S_particle_pool_Pool * t_23 = tn_alloc(sizeof(S_particle_pool_Pool));
t_23->f0 = t_1;
t_23->f1 = t_2;
t_23->f2 = t_3;
t_23->f3 = t_4;
t_23->f4 = t_5;
t_23->f5 = t_6;
t_23->f6 = t_7;
t_23->f7 = t_8;
t_23->f8 = t_9;
t_23->f9 = t_10;
t_23->f10 = t_11;
t_23->f11 = t_12;
t_23->f12 = t_13;
t_23->f13 = t_14;
t_23->f14 = t_15;
t_23->f15 = t_16;
t_23->f16 = t_17;
t_23->f17 = t_18;
t_23->f18 = t_19;
t_23->f19 = t_20;
t_23->f20 = t_21;
t_23->f21 = t_22;
return t_23;
}
static inline int32_t f__find_fx_arena(S_fx_arena_Arena * v0, int64_t v1) {
int32_t v2;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16559112361, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 16559112361, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
tn_arr *r_5 = v0->f8; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_4; v2++) {
tn_arr * t_6 = v0->f7;
int32_t t_7 = ((int32_t *)d_5)[(int64_t)v2];
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16559112362, t_8, t_6->len);
int64_t t_9 = ((int64_t *)t_6->p)[t_8];
if ((t_9 == v1)) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_4; v2++) {
tn_arr * t_10 = v0->f7;
tn_arr * t_11 = v0->f8;
int64_t t_12 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16559112362, t_12, t_11->len);
int32_t t_13 = ((int32_t *)t_11->p)[t_12];
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16559112362, t_14, t_10->len);
int64_t t_15 = ((int64_t *)t_10->p)[t_14];
if ((t_15 == v1)) {
return v2;
}
}

}

return (-1);
}
static inline uint8_t f_add_fx_arena(S_fx_arena_Arena * v0, tn_arr * v1) {
tn_arr * v2;
int64_t v3;
tn_arr * v4;
int32_t v5;
S_vectors_Vec v6;
S_vectors_Vec v7;
S_gpu_particles_GpuBirths v8;
int64_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int64_t v13;
int32_t v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v2 = t_1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112376, t_2, v1->len);
int64_t t_3 = ((int64_t *)v1->p)[t_2];
v3 = t_3;
tn_arr * t_4 = tn_del_arr_fill((22 - 12), &(float){ (0.0f) }, 4, 5166, 16559112377);
v4 = t_4;
int32_t t_5 = v4->len;
int32_t t_6 = t_5;
int64_t l_7 = v4->len; void *d_7 = (void *)v4->p;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->p;
int64_t t_9 = 12;
int64_t t_10 = INT64_C(0) + t_9;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_7) && tn_fits_int(t_10, 0, t_6) && tn_fits(t_10, 0, t_6, l_8), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_6; v5++) {
int64_t t_11 = (int64_t)v5;
int64_t t_12 = ((int64_t *)d_8)[((int64_t)12 + (int64_t)v5)];
float t_13 = f_number_gpu(t_12);
((float *)d_7)[t_11] = t_13;
}
} else {
for (v5 = 0; v5 < t_6; v5++) {
int64_t t_14 = (int64_t)v5;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(12, v5, &t_15), 0)) tn_panic(217, 16559112378, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_8, 0)) tn_panic(1, 16559112378, t_16, l_8);
int64_t t_17 = ((int64_t *)d_8)[t_16];
float t_18 = f_number_gpu(t_17);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_7, 0)) tn_panic(1, 16559112378, t_14, l_7);
((float *)d_7)[t_14] = t_18;
}

}

int64_t t_19 = (int64_t)4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112379, t_19, v4->len);
float t_20 = ((float *)v4->p)[t_19];
int64_t t_21 = (int64_t)5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112379, t_21, v4->len);
float t_22 = ((float *)v4->p)[t_21];
int64_t t_23 = (int64_t)6;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112379, t_23, v4->len);
float t_24 = ((float *)v4->p)[t_23];
S_vectors_Vec t_25 = f_vec_vectors(t_20, t_22, t_24);
v6 = t_25;
int64_t t_26 = (int64_t)7;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112380, t_26, v4->len);
float t_27 = ((float *)v4->p)[t_26];
int64_t t_28 = (int64_t)8;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112380, t_28, v4->len);
float t_29 = ((float *)v4->p)[t_28];
int64_t t_30 = (int64_t)9;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112380, t_30, v4->len);
float t_31 = ((float *)v4->p)[t_30];
S_vectors_Vec t_32 = f_vec_vectors(t_27, t_29, t_31);
v7 = t_32;
int64_t t_33 = (int64_t)0;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112381, t_33, v2->len);
int64_t t_34 = ((int64_t *)v2->p)[t_33];
uint8_t t_35 = (t_34 == INT64_C(0));
if (!t_35) {
t_35 = (v3 == INT64_C(0));
}
uint8_t t_36 = t_35;
if (!t_36) {
int64_t t_37 = (int64_t)1;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112381, t_37, v2->len);
int64_t t_38 = ((int64_t *)v2->p)[t_37];
t_36 = (t_38 >= INT64_C(64));
}
uint8_t t_39 = t_36;
if (!t_39) {
int32_t t_40 = f__find_fx_arena(v0, v3);
t_39 = (t_40 >= 0);
}
uint8_t t_41 = t_39;
if (!t_41) {
int64_t t_42 = (int64_t)0;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112381, t_42, v4->len);
float t_43 = ((float *)v4->p)[t_42];
int64_t t_44 = (int64_t)1;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112381, t_44, v4->len);
float t_45 = ((float *)v4->p)[t_44];
int64_t t_46 = (int64_t)2;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112381, t_46, v4->len);
float t_47 = ((float *)v4->p)[t_46];
uint8_t t_48 = f_is_distance(t_43, t_45, t_47);
t_41 = (!t_48);
}
uint8_t t_49 = t_41;
if (!t_49) {
uint8_t t_50 = f_is_finite_fx_backend(v6);
t_49 = (!t_50);
}
uint8_t t_51 = t_49;
if (!t_51) {
uint8_t t_52 = f_is_finite_fx_backend(v7);
t_51 = (!t_52);
}
if (t_51) {
return 0;
}
S_gpu_particles_GpuBirths t_53 = f_births_at(v1, 2);
v8 = t_53;
uint8_t t_54 = f_is_births_gpu_particles(v8);
if ((!t_54)) {
return 0;
}
int64_t t_55 = f__ask_fx_arena(v0, 2, INT64_C(0), INT64_C(0));
v9 = t_55;
v10 = 0;
for (;;) {
tn_arr * t_56 = v0->f7;
int64_t t_57 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)t_56->len, 0)) tn_panic(1, 16559112386, t_57, t_56->len);
int64_t t_58 = ((int64_t *)t_56->p)[t_57];
if (!(t_58 != INT64_C(0))) break;
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_59), 0)) tn_panic(217, 16559112386, 0, 0);
v10 = t_59;
}


tn_arr * t_60 = v0->f7;
int64_t t_61 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 16559112387, t_61, t_60->len);
((int64_t *)t_60->p)[t_61] = v3;
tn_arr * t_62 = v0->f9;
int64_t t_63 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16559112388, t_63, t_62->len);
((S_gpu_particles_GpuBirths *)t_62->p)[t_63] = v8;
tn_arr * t_64 = v0->f10;
int64_t t_65 = (int64_t)v10;
S_gpu_particles_GpuBirthRun t_66 = f_first_run(v8);
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 16559112389, t_65, t_64->len);
((S_gpu_particles_GpuBirthRun *)t_64->p)[t_65] = t_66;
tn_arr * t_67 = v0->f14;
int64_t t_68 = (int64_t)v10;
int64_t t_69 = (int64_t)1;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112390, t_69, v1->len);
int64_t t_70 = ((int64_t *)v1->p)[t_69];
if (__builtin_expect((int32_t)t_70 != t_70, 0)) tn_panic(17, 16559112390, t_70, 4);
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_67->len, 0)) tn_panic(1, 16559112390, t_68, t_67->len);
((int32_t *)t_67->p)[t_68] = ((int32_t)t_70);
int64_t l_71 = v4->len; void *d_71 = (void *)v4->p;
int64_t t_72 = v10;
int64_t t_73 = 4;
int64_t t_74 = t_72 * t_73;
int64_t t_75 = INT64_C(0) + t_74;
tn_arr *r_76 = v0->f15; int64_t l_76 = r_76 ? r_76->len : 0; void *d_76 = r_76 ? r_76->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_74 == (int32_t)t_74 && tn_fits_int(t_75, 0, 4) && tn_fits(t_75, 0, 4, l_76) && tn_fits(INT64_C(0), 0, 4, l_71), 1), 1, 1.0)) {
for (v11 = 0; v11 < 4; v11++) {
int64_t t_77 = (((int64_t)v10 * (int64_t)4) + (int64_t)v11);
float t_78 = ((float *)d_71)[(int64_t)v11];
((float *)d_76)[t_77] = t_78;
}
} else {
for (v11 = 0; v11 < 4; v11++) {
tn_arr * t_79 = v0->f15;
int32_t t_80; if (__builtin_expect(__builtin_mul_overflow(v10, 4, &t_80), 0)) tn_panic(217, 16559112391, 0, 0);
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(t_80, v11, &t_81), 0)) tn_panic(217, 16559112391, 0, 0);
int64_t t_82 = (int64_t)t_81;
int64_t t_83 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_71, 0)) tn_panic(1, 16559112391, t_83, l_71);
float t_84 = ((float *)d_71)[t_83];
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)t_79->len, 0)) tn_panic(1, 16559112391, t_82, t_79->len);
((float *)t_79->p)[t_82] = t_84;
}

}

tn_arr * t_85 = v0->f16;
int64_t t_86 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 16559112392, t_86, t_85->len);
((S_vectors_Vec *)t_85->p)[t_86] = v6;
tn_arr * t_87 = v0->f17;
int64_t t_88 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)t_87->len, 0)) tn_panic(1, 16559112393, t_88, t_87->len);
((S_vectors_Vec *)t_87->p)[t_88] = v7;
int64_t t_89 = v10;
int64_t t_90 = 5;
int64_t t_91 = t_89 * t_90;
int64_t t_92 = INT64_C(0) + t_91;
tn_arr *r_93 = v0->f18; int64_t l_93 = r_93 ? r_93->len : 0; void *d_93 = r_93 ? r_93->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_91 == (int32_t)t_91 && tn_fits_int(t_92, 0, 5) && tn_fits(t_92, 0, 5, l_93), 1), 1, 1.0)) {
for (v12 = 0; v12 < 5; v12++) {
int64_t t_94 = (((int64_t)v10 * (int64_t)5) + (int64_t)v12);
((float *)d_93)[t_94] = (1.0f);
}
} else {
for (v12 = 0; v12 < 5; v12++) {
tn_arr * t_95 = v0->f18;
int32_t t_96; if (__builtin_expect(__builtin_mul_overflow(v10, 5, &t_96), 0)) tn_panic(217, 16559112394, 0, 0);
int32_t t_97; if (__builtin_expect(__builtin_add_overflow(t_96, v12, &t_97), 0)) tn_panic(217, 16559112394, 0, 0);
int64_t t_98 = (int64_t)t_97;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)t_95->len, 0)) tn_panic(1, 16559112394, t_98, t_95->len);
((float *)t_95->p)[t_98] = (1.0f);
}

}

tn_arr * t_99 = v0->f19;
int32_t t_100; if (__builtin_expect(__builtin_mul_overflow(v10, 4, &t_100), 0)) tn_panic(217, 16559112395, 0, 0);
int64_t t_101 = (int64_t)t_100;
int64_t t_102;
tn_arr * t_103 = v0->f5;
int64_t t_104 = (int64_t)5;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)t_103->len, 0)) tn_panic(1, 16559112395, t_104, t_103->len);
float t_105 = ((float *)t_103->p)[t_104];
uint8_t t_106 = (t_105 == (0.0f));
switch (t_106) {
case INT64_C(1):
{
int64_t t_107 = f__ask_fx_arena(v0, 2, INT64_C(1), INT64_C(0));
t_102 = t_107;
break;
}
default: {
t_102 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_99->len, 0)) tn_panic(1, 16559112395, t_101, t_99->len);
((int64_t *)t_99->p)[t_101] = t_102;
tn_arr * t_108 = v0->f19;
int32_t t_109; if (__builtin_expect(__builtin_mul_overflow(v10, 4, &t_109), 0)) tn_panic(217, 16559112396, 0, 0);
int32_t t_110; if (__builtin_expect(__builtin_add_overflow(t_109, 1, &t_110), 0)) tn_panic(217, 16559112396, 0, 0);
int64_t t_111 = (int64_t)t_110;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)t_108->len, 0)) tn_panic(1, 16559112396, t_111, t_108->len);
((int64_t *)t_108->p)[t_111] = INT64_C(1);
tn_arr * t_112 = v0->f19;
int32_t t_113; if (__builtin_expect(__builtin_mul_overflow(v10, 4, &t_113), 0)) tn_panic(217, 16559112397, 0, 0);
int32_t t_114; if (__builtin_expect(__builtin_add_overflow(t_113, 2, &t_114), 0)) tn_panic(217, 16559112397, 0, 0);
int64_t t_115 = (int64_t)t_114;
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)t_112->len, 0)) tn_panic(1, 16559112397, t_115, t_112->len);
((int64_t *)t_112->p)[t_115] = v9;
tn_arr * t_116 = v0->f19;
int32_t t_117; if (__builtin_expect(__builtin_mul_overflow(v10, 4, &t_117), 0)) tn_panic(217, 16559112398, 0, 0);
int32_t t_118; if (__builtin_expect(__builtin_add_overflow(t_117, 3, &t_118), 0)) tn_panic(217, 16559112398, 0, 0);
int64_t t_119 = (int64_t)t_118;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)t_116->len, 0)) tn_panic(1, 16559112398, t_119, t_116->len);
((int64_t *)t_116->p)[t_119] = INT64_C(1);
v13 = (INT64_C(-9223372036854775807) - INT64_C(1));
int64_t t_120 = (int64_t)1;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112401, t_120, v2->len);
int64_t t_121 = ((int64_t *)v2->p)[t_120];
if (__builtin_expect((int32_t)t_121 != t_121, 0)) tn_panic(17, 16559112401, t_121, 4);
v14 = ((int32_t)t_121);
for (;;) {
uint8_t t_122 = (v14 > 0);
if (t_122) {
tn_arr * t_123 = v0->f7;
tn_arr * t_124 = v0->f8;
int32_t t_125; if (__builtin_expect(__builtin_sub_overflow(v14, 1, &t_125), 0)) tn_panic(217, 16559112402, 0, 0);
int64_t t_126 = (int64_t)t_125;
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)t_124->len, 0)) tn_panic(1, 16559112402, t_126, t_124->len);
int32_t t_127 = ((int32_t *)t_124->p)[t_126];
int64_t t_128 = (int64_t)t_127;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)t_123->len, 0)) tn_panic(1, 16559112402, t_128, t_123->len);
int64_t t_129 = ((int64_t *)t_123->p)[t_128];
t_122 = ((t_129 ^ v13) > (v3 ^ v13));
}
if (!t_122) break;
tn_arr * t_130 = v0->f8;
int64_t t_131 = (int64_t)v14;
tn_arr * t_132 = v0->f8;
int64_t t_133 = ((int64_t)v14 - (int64_t)1);
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)t_132->len, 0)) tn_panic(1, 16559112403, t_133, t_132->len);
int32_t t_134 = ((int32_t *)t_132->p)[t_133];
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)t_130->len, 0)) tn_panic(1, 16559112403, t_131, t_130->len);
((int32_t *)t_130->p)[t_131] = t_134;
v14 = (v14 - 1);
}


tn_arr * t_135 = v0->f8;
int64_t t_136 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)t_135->len, 0)) tn_panic(1, 16559112406, t_136, t_135->len);
((int32_t *)t_135->p)[t_136] = v10;
int64_t t_137 = (int64_t)1;
if (__builtin_expect((uint64_t)t_137 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112407, t_137, v2->len);
int64_t t_138 = ((int64_t *)v2->p)[t_137];
((int64_t *)v2->p)[t_137] = (t_138 + INT64_C(1));
int64_t t_139 = (int64_t)9;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112408, t_139, v2->len);
int64_t t_140 = ((int64_t *)v2->p)[t_139];
((int64_t *)v2->p)[t_139] = (t_140 + INT64_C(1));
return 1;
}
static void f__room_fx_arena(S_fx_arena_Arena * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
for (;;) {
tn_arr * t_1 = v0->f13;
int32_t t_2 = t_1->len;
if (!(t_2 < v1)) break;
tn_arr * t_3 = v0->f13;
if (__builtin_expect(t_3->len == t_3->cap, 0)) tn_grow_in(t_3, sizeof(S_gpu_particles_GpuBorn), ks);
((S_gpu_particles_GpuBorn *)t_3->p)[t_3->len++] = ((S_gpu_particles_GpuBorn){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f), .f3 = (0.0f), .f4 = (0.0f), .f5 = (0.0f) });
}


}
static inline uint8_t f_move_fx_arena(S_fx_arena_Arena * v0, int64_t v1, tn_arr * v2) {
int32_t v3;
S_vectors_Vec v4;
S_vectors_Vec v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f__find_fx_arena(v0, v1);
v3 = t_1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112419, t_2, v2->len);
float t_3 = ((float *)v2->p)[t_2];
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112419, t_4, v2->len);
float t_5 = ((float *)v2->p)[t_4];
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112419, t_6, v2->len);
float t_7 = ((float *)v2->p)[t_6];
S_vectors_Vec t_8 = f_vec_vectors(t_3, t_5, t_7);
v4 = t_8;
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112420, t_9, v2->len);
float t_10 = ((float *)v2->p)[t_9];
int64_t t_11 = (int64_t)4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112420, t_11, v2->len);
float t_12 = ((float *)v2->p)[t_11];
int64_t t_13 = (int64_t)5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112420, t_13, v2->len);
float t_14 = ((float *)v2->p)[t_13];
S_vectors_Vec t_15 = f_vec_vectors(t_10, t_12, t_14);
v5 = t_15;
uint8_t t_16 = (v3 < 0);
if (!t_16) {
uint8_t t_17 = f_is_finite_fx_backend(v4);
t_16 = (!t_17);
}
uint8_t t_18 = t_16;
if (!t_18) {
uint8_t t_19 = f_is_finite_fx_backend(v5);
t_18 = (!t_19);
}
if (t_18) {
return 0;
}
tn_arr * t_20 = v0->f16;
tn_arr * t_21 = v0->f8;
int64_t t_22 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16559112422, t_22, t_21->len);
int32_t t_23 = ((int32_t *)t_21->p)[t_22];
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16559112422, t_24, t_20->len);
((S_vectors_Vec *)t_20->p)[t_24] = v4;
tn_arr * t_25 = v0->f17;
tn_arr * t_26 = v0->f8;
int64_t t_27 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16559112423, t_27, t_26->len);
int32_t t_28 = ((int32_t *)t_26->p)[t_27];
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16559112423, t_29, t_25->len);
((S_vectors_Vec *)t_25->p)[t_29] = v5;
return 1;
}
static inline uint8_t f__lives_fx_arena(S_fx_arena_Arena * v0, int32_t v1, int32_t v2) {
tn_arr * t_1 = v0->f20;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16559112427, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 == v2);
if (t_4) {
S_particle_pool_Pool * t_5 = v0->f2;
tn_arr * t_6 = t_5->f3;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16559112427, t_7, t_6->len);
int64_t t_8 = ((uint32_t *)t_6->p)[t_7];
t_4 = (t_8 != INT64_C(0));
}
return t_4;
}
static inline int32_t f__count_fx_arena(S_fx_arena_Arena * v0, int32_t v1) {
int32_t v2;
int32_t v3;
v2 = 0;
tn_arr * t_1 = v0->f20;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
if (__builtin_expect(tn_counts_in(v2, INT64_C(1), 0, t_3), 1)) {
for (v3 = 0; v3 < t_3; v3++) {
uint8_t t_4 = f__lives_fx_arena(v0, v3, v1);
if (t_4) {
v2 = (v2 + 1);
}
}
} else {
for (v3 = 0; v3 < t_3; v3++) {
uint8_t t_5 = f__lives_fx_arena(v0, v3, v1);
if (t_5) {
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_6), 0)) tn_panic(217, 16559112432, 0, 0);
v2 = t_6;
}
}

}

return v2;
}
static inline uint8_t f_take_out_fx_arena(S_gpu_Gpu * v0, S_fx_arena_Arena * v1, int64_t v2, uint8_t v3) {
int32_t v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
int64_t v8;
int32_t v9;
int32_t v10;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = f__find_fx_arena(v1, v2);
v4 = t_2;
if ((v4 < 0)) {
uint8_t t_3 = 0;
tn_release(mark); tn_del_out(dr_1); return t_3;
}
tn_arr * t_4 = v1->f8;
int64_t t_5 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16559112441, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
v5 = t_6;
if (v3) {
uint8_t t_7 = f_can_update_shared(v0);
if ((!t_7)) {
uint8_t t_8 = 0;
tn_release(mark); tn_del_out(dr_1); return t_8;
}
tn_arr * t_9 = tn_del_arr_new(0, 0, 8, 5167, 16559112445);
v6 = t_9;
tn_arr * t_10 = v1->f20;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
{
for (v7 = 0; v7 < t_12; v7++) {
uint8_t t_13 = f__lives_fx_arena(v1, v7, v5);
if (t_13) {
S_particle_pool_Pool * t_14 = v1->f2;
tn_arr * t_15 = t_14->f3;
int64_t t_16 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16559112447, t_16, t_15->len);
int64_t t_17 = ((uint32_t *)t_15->p)[t_16];
tn_del_alive(v6, 0, 16559112447);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
((int64_t *)v6->p)[v6->len++] = (((int64_t)((uint64_t)((int64_t)t_17) << (32 & 63))) | ((int64_t)v7));
}
}

}

tn_sort(v6, 6);
tn_arr * t_18 = v6;
int32_t t_19 = t_18->len;
for (int64_t it_18 = 0; it_18 < t_19; it_18++) {
v8 = ((int64_t *)t_18->p)[it_18];
S_particle_pool_Pool * t_20 = v1->f2;
uint8_t t_21 = f_kill_particle_pool(t_20, (v8 & INT64_C(4294967295)), (v8 >> (32 & 63)));
if ((!t_21)) {
uint8_t t_22 = 0;
tn_release(mark); tn_del_out(dr_1); return t_22;
}
}


}
tn_arr * t_23 = v1->f18;
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(v5, 5, &t_24), 0)) tn_panic(217, 16559112454, 0, 0);
uint8_t t_25 = f_is_plain_fx_backend(t_23, t_24);
if ((!t_25)) {
tn_arr * t_26 = v1->f0;
int64_t t_27 = (int64_t)2;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16559112454, t_27, t_26->len);
((int64_t *)t_26->p)[t_27] = INT64_C(0);
}
tn_arr * t_28 = v1->f20;
int32_t t_29 = t_28->len;
int32_t t_30 = t_29;
tn_arr *r_31 = v1->f20; int64_t l_31 = r_31 ? r_31->len : 0; void *d_31 = r_31 ? r_31->p : 0;
tn_arr *r_32 = v1->f20; int64_t l_32 = r_32 ? r_32->len : 0; void *d_32 = r_32 ? r_32->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_30, l_31) && tn_fits(INT64_C(0), 0, t_30, l_32), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_30; v9++) {
int32_t t_33 = ((int32_t *)d_31)[(int64_t)v9];
if ((t_33 == v5)) {
int64_t t_34 = (int64_t)v9;
((int32_t *)d_32)[t_34] = (-1);
}
}
} else {
for (v9 = 0; v9 < t_30; v9++) {
tn_arr * t_35 = v1->f20;
int64_t t_36 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16559112456, t_36, t_35->len);
int32_t t_37 = ((int32_t *)t_35->p)[t_36];
if ((t_37 == v5)) {
tn_arr * t_38 = v1->f20;
int64_t t_39 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16559112456, t_39, t_38->len);
((int32_t *)t_38->p)[t_39] = (-1);
}
}

}

tn_arr * t_40 = v1->f7;
int64_t t_41 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16559112458, t_41, t_40->len);
((int64_t *)t_40->p)[t_41] = INT64_C(0);
tn_arr * t_42 = v1->f0;
int64_t t_43 = (int64_t)1;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16559112459, t_43, t_42->len);
int64_t t_44 = ((int64_t *)t_42->p)[t_43];
if (__builtin_expect((int32_t)t_44 != t_44, 0)) tn_panic(17, 16559112459, t_44, 4);
int32_t t_45; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t_44), 1, &t_45), 0)) tn_panic(217, 16559112459, 0, 0);
int32_t t_46 = t_45;
tn_arr *r_47 = v1->f8; int64_t l_47 = r_47 ? r_47->len : 0; void *d_47 = r_47 ? r_47->p : 0;
int64_t t_48 = 1;
int64_t t_49 = INT64_C(0) + t_48;
tn_arr *r_50 = v1->f8; int64_t l_50 = r_50 ? r_50->len : 0; void *d_50 = r_50 ? r_50->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v4, t_46, l_47) && tn_fits(t_49, v4, t_46, l_50), 1), 1, 1.0)) {
for (v10 = v4; v10 < t_46; v10++) {
int64_t t_51 = (int64_t)v10;
int32_t t_52 = ((int32_t *)d_50)[((int64_t)v10 + (int64_t)1)];
((int32_t *)d_47)[t_51] = t_52;
}
} else {
for (v10 = v4; v10 < t_46; v10++) {
tn_arr * t_53 = v1->f8;
int64_t t_54 = (int64_t)v10;
tn_arr * t_55 = v1->f8;
int64_t t_56 = ((int64_t)v10 + (int64_t)1);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 16559112459, t_56, t_55->len);
int32_t t_57 = ((int32_t *)t_55->p)[t_56];
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16559112459, t_54, t_53->len);
((int32_t *)t_53->p)[t_54] = t_57;
}

}

tn_arr * t_58 = v1->f0;
int64_t t_59 = (int64_t)1;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 16559112460, t_59, t_58->len);
int64_t t_60 = ((int64_t *)t_58->p)[t_59];
((int64_t *)t_58->p)[t_59] = (t_60 - INT64_C(1));
tn_arr * t_61 = v1->f0;
int64_t t_62 = (int64_t)10;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 16559112461, t_62, t_61->len);
int64_t t_63 = ((int64_t *)t_61->p)[t_62];
((int64_t *)t_61->p)[t_62] = (t_63 + INT64_C(1));
uint8_t t_64 = 1;
tn_release(mark); tn_del_out(dr_1); return t_64;
}
static inline uint8_t f__fail_fx_arena(S_fx_arena_Arena * v0, int32_t v1) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16559112466, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = ((int64_t)v1);
return 0;
}
static inline uint8_t f_update_fx_arena(S_gpu_Gpu * v0, S_fx_arena_Arena * v1, tn_arr * v2, int32_t v3) {
tn_arr * v4;
float v5;
S_vectors_Vec v6;
int32_t v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v1->f0;
v4 = t_1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112473, t_2, v2->len);
float t_3 = ((float *)v2->p)[t_2];
v5 = t_3;
int64_t t_4 = (int64_t)2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112474, t_4, v2->len);
float t_5 = ((float *)v2->p)[t_4];
int64_t t_6 = (int64_t)3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112474, t_6, v2->len);
float t_7 = ((float *)v2->p)[t_6];
int64_t t_8 = (int64_t)4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112474, t_8, v2->len);
float t_9 = ((float *)v2->p)[t_8];
S_vectors_Vec t_10 = f_vec_vectors(t_5, t_7, t_9);
v6 = t_10;
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112475, t_11, v4->len);
int64_t t_12 = ((int64_t *)v4->p)[t_11];
uint8_t t_13 = (t_12 == INT64_C(0));
if (!t_13) {
uint8_t t_14 = f_is_finite_fx_backend(v6);
t_13 = (!t_14);
}
uint8_t t_15 = t_13;
if (!t_15) {
uint8_t t_16 = (v5 >= (0.0f));
if (t_16) {
t_16 = (v5 <= (0.1f));
}
t_15 = (!t_16);
}
uint8_t t_17 = t_15;
if (!t_17) {
uint8_t t_18 = f_can_update_shared(v0);
t_17 = (!t_18);
}
if (t_17) {
return 0;
}
if (((uint8_t)tn_lt_f32((0.0f), v5))) {
int64_t t_19 = (int64_t)1;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112477, t_19, v4->len);
int64_t t_20 = ((int64_t *)v4->p)[t_19];
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 16559112477, t_20, 4);
int32_t t_21 = ((int32_t)t_20);
int64_t l_22 = v2->len; void *d_22 = (void *)v2->p;
{
for (v7 = 0; v7 < t_21; v7++) {
tn_arr * t_23 = v1->f8;
int64_t t_24 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16559112478, t_24, t_23->len);
int32_t t_25 = ((int32_t *)t_23->p)[t_24];
int64_t t_26 = (int64_t)1;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_22, 0)) tn_panic(1, 16559112478, t_26, l_22);
float t_27 = ((float *)d_22)[t_26];
tn_ks = ks; tn_ksd = 0;
uint8_t t_28 = f__bear_fx_arena(v1, t_25, v5, t_27, v3, v6);
if ((!t_28)) {
uint8_t t_29 = f__fail_fx_arena(v1, 4);
return t_29;
}
}

}

}
tn_arr *r_30 = v1->f6; int64_t l_30 = r_30 ? r_30->len : 0; void *d_30 = r_30 ? r_30->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 10, l_30), 1), 1, 1.0)) {
for (v8 = 0; v8 < 10; v8++) {
S_particle_pool_Pool * t_31 = v1->f2;
tn_arr * t_32 = t_31->f18;
int64_t t_33 = (int64_t)v8;
float t_34 = ((float *)d_30)[(int64_t)v8];
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16559112481, t_33, t_32->len);
((float *)t_32->p)[t_33] = t_34;
}
} else {
for (v8 = 0; v8 < 10; v8++) {
S_particle_pool_Pool * t_35 = v1->f2;
tn_arr * t_36 = t_35->f18;
int64_t t_37 = (int64_t)v8;
tn_arr * t_38 = v1->f6;
int64_t t_39 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16559112481, t_39, t_38->len);
float t_40 = ((float *)t_38->p)[t_39];
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16559112481, t_37, t_36->len);
((float *)t_36->p)[t_37] = t_40;
}

}

S_particle_pool_Pool * t_41 = v1->f2;
tn_arr * t_42 = t_41->f18;
int64_t t_43 = (int64_t)0;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16559112482, t_43, t_42->len);
((float *)t_42->p)[t_43] = v5;
S_particle_pool_Pool * t_44 = v1->f2;
uint8_t t_45 = f_step_slots(v0, t_44);
if ((!t_45)) {
uint8_t t_46 = f__fail_fx_arena(v1, 5);
return t_46;
}
int64_t t_47 = (int64_t)13;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112484, t_47, v4->len);
int64_t t_48 = ((int64_t *)v4->p)[t_47];
((int64_t *)v4->p)[t_47] = (t_48 + INT64_C(1));
tn_arr * t_49 = v1->f4;
int64_t t_50 = (int64_t)2;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)t_49->len, 0)) tn_panic(1, 16559112485, t_50, t_49->len);
int64_t t_51 = ((int64_t *)t_49->p)[t_50];
if ((t_51 != INT64_C(0))) {
tn_arr * t_52 = v1->f4;
S_particle_pool_Pool * t_53 = v1->f2;
tn_arr * t_54 = t_53->f0;
int32_t t_55 = f_pack_particle_draw(v0, t_52, t_54);
if ((t_55 == 0)) {
int64_t t_56 = (int64_t)14;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112486, t_56, v4->len);
int64_t t_57 = ((int64_t *)v4->p)[t_56];
((int64_t *)v4->p)[t_56] = (t_57 + INT64_C(1));
} else {
int64_t t_58 = (int64_t)15;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112486, t_58, v4->len);
int64_t t_59 = ((int64_t *)v4->p)[t_58];
((int64_t *)v4->p)[t_58] = (t_59 + INT64_C(1));
}
}
uint8_t t_60 = f_prepare_fx_arena(v0, v1);
return 1;
}
static inline uint8_t f__bear_fx_arena(S_fx_arena_Arena * v0, int32_t v1, float v2, float v3, int32_t v4, S_vectors_Vec v5) {
int32_t v6;
float v7;
int32_t v8;
int32_t v9;
S_gpu_particles_GpuBorn v10;
int64_t v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_1), 0)) tn_panic(217, 16559112494, 0, 0);
v6 = t_1;
tn_arr * t_2 = v0->f15;
int64_t t_3 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16559112495, t_3, t_2->len);
float t_4 = ((float *)t_2->p)[t_3];
tn_arr * t_5 = v0->f15;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_6), 0)) tn_panic(217, 16559112495, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16559112495, t_7, t_5->len);
float t_8 = ((float *)t_5->p)[t_7];
tn_arr * t_9 = v0->f15;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_10), 0)) tn_panic(217, 16559112495, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16559112495, t_11, t_9->len);
float t_12 = ((float *)t_9->p)[t_11];
tn_arr * t_13 = v0->f15;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v6, 3, &t_14), 0)) tn_panic(217, 16559112495, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16559112495, t_15, t_13->len);
float t_16 = ((float *)t_13->p)[t_15];
tn_arr * t_17 = v0->f16;
int64_t t_18 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16559112495, t_18, t_17->len);
S_vectors_Vec t_19 = ((S_vectors_Vec *)t_17->p)[t_18];
float t_20 = f_distance_fx_backend(v5, t_19);
float t_21 = f_share_at_emitter_files(t_4, t_8, t_12, (t_16 != (0.0f)), t_20);
v7 = t_21;
tn_arr * t_22 = v0->f11;
int64_t t_23 = (int64_t)0;
tn_arr * t_24 = v0->f9;
int64_t t_25 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16559112496, t_25, t_24->len);
S_gpu_particles_GpuBirths t_26 = ((S_gpu_particles_GpuBirths *)t_24->p)[t_25];
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16559112496, t_23, t_22->len);
((S_gpu_particles_GpuBirths *)t_22->p)[t_23] = t_26;
tn_arr * t_27 = v0->f12;
int64_t t_28 = (int64_t)0;
tn_arr * t_29 = v0->f10;
int64_t t_30 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16559112497, t_30, t_29->len);
S_gpu_particles_GpuBirthRun t_31 = ((S_gpu_particles_GpuBirthRun *)t_29->p)[t_30];
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16559112497, t_28, t_27->len);
((S_gpu_particles_GpuBirthRun *)t_27->p)[t_28] = t_31;
tn_arr * t_32 = v0->f11;
tn_arr * t_33 = v0->f12;
tn_arr * t_34 = v0->f16;
int64_t t_35 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16559112498, t_35, t_34->len);
S_vectors_Vec t_36 = ((S_vectors_Vec *)t_34->p)[t_35];
tn_arr * t_37 = v0->f17;
int64_t t_38 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16559112498, t_38, t_37->len);
S_vectors_Vec t_39 = ((S_vectors_Vec *)t_37->p)[t_38];
tn_arr * t_40 = v0->f14;
int64_t t_41 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16559112498, t_41, t_40->len);
int32_t t_42 = ((int32_t *)t_40->p)[t_41];
int32_t t_43 = v4 < t_42 ? v4 : t_42;
float t_44 = f_quality_share(t_43);
tn_arr * t_45 = v0->f13;
tn_ks = ks; tn_ksd = 0;
int32_t t_46 = f_births(t_32, t_33, v2, t_36, t_39, ((t_44 * v7) * v3), t_45);
v8 = t_46;
tn_arr * t_47 = v0->f10;
int64_t t_48 = (int64_t)v1;
tn_arr * t_49 = v0->f12;
int64_t t_50 = (int64_t)0;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)t_49->len, 0)) tn_panic(1, 16559112499, t_50, t_49->len);
S_gpu_particles_GpuBirthRun t_51 = ((S_gpu_particles_GpuBirthRun *)t_49->p)[t_50];
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 16559112499, t_48, t_47->len);
((S_gpu_particles_GpuBirthRun *)t_47->p)[t_48] = t_51;
int32_t t_52 = 0 > v8 ? 0 : v8;
int32_t t_53 = t_52;
{
for (v9 = 0; v9 < t_53; v9++) {
tn_arr * t_54 = v0->f13;
int64_t t_55 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_54->len, 0)) tn_panic(1, 16559112501, t_55, t_54->len);
S_gpu_particles_GpuBorn t_56 = ((S_gpu_particles_GpuBorn *)t_54->p)[t_55];
v10 = t_56;
S_particle_pool_Pool * t_57 = v0->f2;
float t_58 = v10.f0;
float t_59 = v10.f1;
float t_60 = v10.f2;
S_vec4 t_61 = f_shader_new_vec4_float_float_float_float(t_58, t_59, t_60, (0.0f));
float t_62 = v10.f3;
float t_63 = v10.f4;
float t_64 = v10.f5;
tn_arr * t_65 = v0->f9;
int64_t t_66 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_65->len, 0)) tn_panic(1, 16559112502, t_66, t_65->len);
float t_67 = ((S_gpu_particles_GpuBirths *)t_65->p)[t_66].f3;
S_vec4 t_68 = f_shader_new_vec4_float_float_float_float(t_62, t_63, t_64, t_67);
int64_t t_69 = f_emit_particle_pool(t_57, t_61, t_68);
v11 = t_69;
if ((v11 == INT64_C(0))) {
tn_arr * t_70 = v0->f0;
int64_t t_71 = (int64_t)12;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)t_70->len, 0)) tn_panic(1, 16559112504, t_71, t_70->len);
int64_t t_72 = ((int64_t *)t_70->p)[t_71];
((int64_t *)t_70->p)[t_71] = (t_72 + INT64_C(1));
continue;
}
tn_arr * t_73 = v0->f20;
int64_t t_74 = (v11 >> (32 & 63));
if (__builtin_expect((int32_t)t_74 != t_74, 0)) tn_panic(17, 16559112507, t_74, 4);
int64_t t_75 = (int64_t)((int32_t)t_74);
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_73->len, 0)) tn_panic(1, 16559112507, t_75, t_73->len);
((int32_t *)t_73->p)[t_75] = v1;
tn_arr * t_76 = v0->f0;
int64_t t_77 = (int64_t)11;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)t_76->len, 0)) tn_panic(1, 16559112508, t_77, t_76->len);
int64_t t_78 = ((int64_t *)t_76->p)[t_77];
((int64_t *)t_76->p)[t_77] = (t_78 + INT64_C(1));
}

}

return (v8 >= 0);
}
static inline uint8_t f__no_tints(S_fx_arena_Arena * v0) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)17;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16559112516, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16559112517, t_5, t_4->len);
((int64_t *)t_4->p)[t_5] = INT64_C(0);
uint8_t t_6 = f__fail_fx_arena(v0, 6);
return t_6;
}
static inline uint8_t f_prepare_fx_arena(S_gpu_Gpu * v0, S_fx_arena_Arena * v1) {
tn_arr * v2;
uint8_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int64_t v8;
tn_arr * t_1 = v1->f0;
v2 = t_1;
int64_t t_2 = (int64_t)21;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112524, t_2, v2->len);
((int64_t *)v2->p)[t_2] = INT64_C(0);
v3 = 0;
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112526, t_3, v2->len);
int64_t t_4 = ((int64_t *)v2->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 16559112526, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
tn_arr *r_6 = v1->f8; int64_t l_6 = r_6 ? r_6->len : 0; void *d_6 = r_6 ? r_6->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_6), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_5; v4++) {
int32_t t_7 = ((int32_t *)d_6)[(int64_t)v4];
v5 = t_7;
uint8_t t_8 = (!v3);
if (t_8) {
tn_arr * t_9 = v1->f18;
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v5, 5, &t_10), 0)) tn_panic(217, 16559112528, 0, 0);
uint8_t t_11 = f_is_plain_fx_backend(t_9, t_10);
t_8 = (!t_11);
}
uint8_t t_12 = t_8;
if (t_12) {
int32_t t_13 = f__count_fx_arena(v1, v5);
t_12 = (t_13 > 0);
}
if (t_12) {
v3 = 1;
}
}
} else {
for (v4 = 0; v4 < t_5; v4++) {
tn_arr * t_14 = v1->f8;
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16559112527, t_15, t_14->len);
int32_t t_16 = ((int32_t *)t_14->p)[t_15];
v5 = t_16;
uint8_t t_17 = (!v3);
if (t_17) {
tn_arr * t_18 = v1->f18;
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v5, 5, &t_19), 0)) tn_panic(217, 16559112528, 0, 0);
uint8_t t_20 = f_is_plain_fx_backend(t_18, t_19);
t_17 = (!t_20);
}
uint8_t t_21 = t_17;
if (t_21) {
int32_t t_22 = f__count_fx_arena(v1, v5);
t_21 = (t_22 > 0);
}
if (t_21) {
v3 = 1;
}
}

}

if ((!v3)) {
int64_t t_23 = (int64_t)2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112531, t_23, v2->len);
((int64_t *)v2->p)[t_23] = INT64_C(1);
return 1;
}
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112534, t_24, v2->len);
int64_t t_25 = ((int64_t *)v2->p)[t_24];
uint8_t t_26 = (t_25 == INT64_C(0));
if (!t_26) {
uint8_t t_27 = f_healthy_gpu(v0);
t_26 = (!t_27);
}
uint8_t t_28 = t_26;
if (!t_28) {
uint8_t t_29 = f_can_update_shared(v0);
t_28 = (!t_29);
}
uint8_t t_30 = t_28;
if (!t_30) {
int64_t t_31 = f_fence_gpu(v0);
t_30 = (t_31 == INT64_C(0));
}
if (t_30) {
uint8_t t_32 = f__no_tints(v1);
return t_32;
}
v6 = (256 * 2);
tn_arr * t_33 = v1->f20;
int32_t t_34 = t_33->len;
int32_t t_35 = f_rows_of_particle_pool(((int64_t)t_34));
v7 = t_35;
v8 = ((((int64_t)((int64_t)v6)) * ((int64_t)v7)) * INT64_C(16));
int64_t t_36 = (int64_t)18;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112538, t_36, v2->len);
int64_t t_37 = ((int64_t *)v2->p)[t_36];
if ((t_37 == INT64_C(0))) {
int64_t t_38 = f__ask_fx_arena(v1, 3, v8, INT64_C(0));
if ((t_38 == INT64_C(0))) {
uint8_t t_39 = f__no_tints(v1);
return t_39;
}
int64_t t_40 = (int64_t)18;
static const struct { int32_t len; char d[33]; } s_41 = { 32, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,115,108,111,116,32,97,112,112,101,97,114,97,110,99,101,0 } };
S_gpu_draw_TextureDesc * t_42 = f_texture_desc(v6, v7, 3, 0, ((tn_str *)&s_41));
tn_arr * t_43 = tn_del_arr_new(0, 0, 1, 5158, 16559112540);
int32_t t_44 = f_create_texture(v0, t_42, t_43);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112540, t_40, v2->len);
((int64_t *)v2->p)[t_40] = ((int64_t)t_44);
int64_t t_45 = (int64_t)18;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112541, t_45, v2->len);
int64_t t_46 = ((int64_t *)v2->p)[t_45];
if ((t_46 == INT64_C(0))) {
int64_t t_47 = f__ask_fx_arena(v1, 4, v8, INT64_C(0));
uint8_t t_48 = f__no_tints(v1);
return t_48;
}
int64_t t_49 = (int64_t)19;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112545, t_49, v2->len);
((int64_t *)v2->p)[t_49] = v8;
}
f__paint_fx_arena(v1);
int64_t t_50 = (int64_t)20;
int64_t t_51 = (int64_t)20;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112548, t_51, v2->len);
int64_t t_52 = ((int64_t *)v2->p)[t_51];
int64_t t_53 = f_fence_gpu(v0);
int64_t t_54 = f__later_fx_arena(t_52, t_53);
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112548, t_50, v2->len);
((int64_t *)v2->p)[t_50] = t_54;
int64_t t_55 = (int64_t)18;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112549, t_55, v2->len);
int64_t t_56 = ((int64_t *)v2->p)[t_55];
if (__builtin_expect((int32_t)t_56 != t_56, 0)) tn_panic(17, 16559112549, t_56, 4);
tn_arr * t_57 = v1->f21;
void * t_58 = f__float_at_fx_arena(t_57, INT64_C(0));
uint8_t t_59 = f_update_rows_checked(v0, ((int32_t)t_56), v6, v7, t_58, (v6 * 16));
if ((!t_59)) {
uint8_t t_60 = f__no_tints(v1);
return t_60;
}
int64_t t_61 = (int64_t)16;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112550, t_61, v2->len);
int64_t t_62 = ((int64_t *)v2->p)[t_61];
((int64_t *)v2->p)[t_61] = (t_62 + INT64_C(1));
int64_t t_63 = (int64_t)21;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112551, t_63, v2->len);
((int64_t *)v2->p)[t_63] = INT64_C(1);
int64_t t_64 = (int64_t)2;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112552, t_64, v2->len);
((int64_t *)v2->p)[t_64] = INT64_C(1);
return 1;
}
static void f__paint_fx_arena(S_fx_arena_Arena * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
tn_arr * t_1 = v0->f21;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f21; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v1 = 0; v1 < t_3; v1++) {
int64_t t_5 = (int64_t)v1;
((float *)d_4)[t_5] = (1.0f);
}
} else {
for (v1 = 0; v1 < t_3; v1++) {
tn_arr * t_6 = v0->f21;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16559112557, t_7, t_6->len);
((float *)t_6->p)[t_7] = (1.0f);
}

}

tn_arr * t_8 = v0->f20;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
{
for (v2 = 0; v2 < t_10; v2++) {
tn_arr * t_11 = v0->f20;
int64_t t_12 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16559112559, t_12, t_11->len);
int32_t t_13 = ((int32_t *)t_11->p)[t_12];
v3 = t_13;
uint8_t t_14 = (v3 < 0);
if (!t_14) {
S_particle_pool_Pool * t_15 = v0->f2;
tn_arr * t_16 = t_15->f3;
int64_t t_17 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16559112560, t_17, t_16->len);
int64_t t_18 = ((uint32_t *)t_16->p)[t_17];
t_14 = (t_18 == INT64_C(0));
}
uint8_t t_19 = t_14;
if (!t_19) {
tn_arr * t_20 = v0->f18;
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(v3, 5, &t_21), 0)) tn_panic(217, 16559112560, 0, 0);
uint8_t t_22 = f_is_plain_fx_backend(t_20, t_21);
t_19 = t_22;
}
if (t_19) {
continue;
}
int64_t t_23 = v2;
int64_t t_24 = 8;
int64_t t_25 = t_23 * t_24;
int64_t t_26 = INT64_C(0) + t_25;
tn_arr *r_27 = v0->f21; int64_t l_27 = r_27 ? r_27->len : 0; void *d_27 = r_27 ? r_27->p : 0;
int64_t t_28 = v3;
int64_t t_29 = 5;
int64_t t_30 = t_28 * t_29;
int64_t t_31 = INT64_C(0) + t_30;
tn_arr *r_32 = v0->f18; int64_t l_32 = r_32 ? r_32->len : 0; void *d_32 = r_32 ? r_32->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_25 == (int32_t)t_25 && tn_fits_int(t_26, 0, 5) && tn_fits(t_26, 0, 5, l_27) && t_30 == (int32_t)t_30 && tn_fits_int(t_31, 0, 5) && tn_fits(t_31, 0, 5, l_32), 1), 1, 1.0)) {
for (v4 = 0; v4 < 5; v4++) {
int64_t t_33 = (((int64_t)v2 * (int64_t)8) + (int64_t)v4);
float t_34 = ((float *)d_32)[(((int64_t)v3 * (int64_t)5) + (int64_t)v4)];
((float *)d_27)[t_33] = t_34;
}
} else {
for (v4 = 0; v4 < 5; v4++) {
tn_arr * t_35 = v0->f21;
int32_t t_36; if (__builtin_expect(__builtin_mul_overflow(v2, 8, &t_36), 0)) tn_panic(217, 16559112561, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(t_36, v4, &t_37), 0)) tn_panic(217, 16559112561, 0, 0);
int64_t t_38 = (int64_t)t_37;
tn_arr * t_39 = v0->f18;
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(v3, 5, &t_40), 0)) tn_panic(217, 16559112561, 0, 0);
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(t_40, v4, &t_41), 0)) tn_panic(217, 16559112561, 0, 0);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16559112561, t_42, t_39->len);
float t_43 = ((float *)t_39->p)[t_42];
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16559112561, t_38, t_35->len);
((float *)t_35->p)[t_38] = t_43;
}

}

}

}

}
static inline int64_t f__later_fx_arena(int64_t v0, int64_t v1) {
int64_t t_1;
uint8_t t_2 = (((uint64_t)v0) > ((uint64_t)v1));
switch (t_2) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
t_1 = v1;
break;
}
}
return t_1;
}
static inline uint8_t f_show_fx_arena(S_gpu_Gpu * v0, S_fx_arena_Arena * v1, tn_arr * v2) {
tn_arr * v3;
tn_arr * v4;
uint8_t v5;
tn_arr * t_1 = v1->f0;
v3 = t_1;
int64_t t_2 = (int64_t)2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v3->len, 0)) tn_panic(1, 16559112570, t_2, v3->len);
int64_t t_3 = ((int64_t *)v3->p)[t_2];
if ((t_3 == INT64_C(0))) {
return 0;
}
tn_arr * t_4 = tn_del_arr_new(0, 0, 8, 5167, 16559112571);
v4 = t_4;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 16559112572, t_5, v3->len);
int64_t t_6 = ((int64_t *)v3->p)[t_5];
uint8_t t_7 = (t_6 != INT64_C(0));
if (t_7) {
tn_arr * t_8 = v1->f3;
S_particle_pool_Pool * t_9 = v1->f2;
tn_arr * t_10 = t_9->f0;
tn_arr * t_11;
tn_arr * t_12 = v1->f4;
int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16559112572, t_13, t_12->len);
int64_t t_14 = ((int64_t *)t_12->p)[t_13];
uint8_t t_15 = (t_14 != INT64_C(0));
switch (t_15) {
case INT64_C(1):
{
tn_arr * t_16 = v1->f4;
t_11 = t_16;
break;
}
default: {
t_11 = v4;
break;
}
}
tn_arr * t_17 = v1->f5;
int32_t t_18;
int64_t t_19 = (int64_t)21;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v3->len, 0)) tn_panic(1, 16559112572, t_19, v3->len);
int64_t t_20 = ((int64_t *)v3->p)[t_19];
uint8_t t_21 = (t_20 != INT64_C(0));
switch (t_21) {
case INT64_C(1):
{
int64_t t_22 = (int64_t)18;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 16559112572, t_22, v3->len);
int64_t t_23 = ((int64_t *)v3->p)[t_22];
if (__builtin_expect((int32_t)t_23 != t_23, 0)) tn_panic(17, 16559112572, t_23, 4);
t_18 = ((int32_t)t_23);
break;
}
default: {
t_18 = 0;
break;
}
}
uint8_t t_24 = f_show_particle_draw(v0, t_8, t_10, v4, t_11, v2, t_17, t_18);
t_7 = t_24;
}
v5 = t_7;
int64_t t_25 = (int64_t)21;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 16559112573, t_25, v3->len);
int64_t t_26 = ((int64_t *)v3->p)[t_25];
if ((t_26 != INT64_C(0))) {
int64_t t_27 = (int64_t)20;
int64_t t_28 = (int64_t)20;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v3->len, 0)) tn_panic(1, 16559112574, t_28, v3->len);
int64_t t_29 = ((int64_t *)v3->p)[t_28];
int64_t t_30 = f_fence_gpu(v0);
int64_t t_31 = f__later_fx_arena(t_29, t_30);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 16559112574, t_27, v3->len);
((int64_t *)v3->p)[t_27] = t_31;
if ((!v5)) {
int64_t t_32 = (int64_t)2;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v3->len, 0)) tn_panic(1, 16559112576, t_32, v3->len);
((int64_t *)v3->p)[t_32] = INT64_C(0);
uint8_t t_33 = f__fail_fx_arena(v1, 7);
return t_33;
}
}
return v5;
}
static inline uint8_t f__tell_look_fx_arena(S_fx_arena_Arena * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = f__count_fx_arena(v0, v1);
v2 = t_1;
tn_arr * t_2 = v0->f19;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_3), 0)) tn_panic(217, 16559112587, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16559112587, t_4, t_2->len);
int64_t t_5 = ((int64_t *)t_2->p)[t_4];
uint8_t t_6 = (t_5 == INT64_C(0));
if (!t_6) {
t_6 = (v2 == 0);
}
if (t_6) {
return 0;
}
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)6;
tn_arr * t_9 = v0->f19;
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_10), 0)) tn_panic(217, 16559112588, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16559112588, t_11, t_9->len);
int64_t t_12 = ((int64_t *)t_9->p)[t_11];
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16559112588, t_8, t_7->len);
((int64_t *)t_7->p)[t_8] = t_12;
tn_arr * t_13 = v0->f0;
int64_t t_14 = (int64_t)7;
tn_arr * t_15 = v0->f19;
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_16), 0)) tn_panic(217, 16559112589, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, 1, &t_17), 0)) tn_panic(217, 16559112589, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16559112589, t_18, t_15->len);
int64_t t_19 = ((int64_t *)t_15->p)[t_18];
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16559112589, t_14, t_13->len);
((int64_t *)t_13->p)[t_14] = t_19;
tn_arr * t_20 = v0->f0;
int64_t t_21 = (int64_t)8;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16559112590, t_21, t_20->len);
((int64_t *)t_20->p)[t_21] = ((int64_t)v2);
tn_arr *r_22 = v0->f22; int64_t l_22 = r_22 ? r_22->len : 0; void *d_22 = r_22 ? r_22->p : 0;
int64_t t_23 = v1;
int64_t t_24 = 5;
int64_t t_25 = t_23 * t_24;
int64_t t_26 = INT64_C(0) + t_25;
tn_arr *r_27 = v0->f18; int64_t l_27 = r_27 ? r_27->len : 0; void *d_27 = r_27 ? r_27->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 5, l_22) && t_25 == (int32_t)t_25 && tn_fits_int(t_26, 0, 5) && tn_fits(t_26, 0, 5, l_27), 1), 1, 1.0)) {
for (v3 = 0; v3 < 5; v3++) {
int64_t t_28 = (int64_t)v3;
float t_29 = ((float *)d_27)[(((int64_t)v1 * (int64_t)5) + (int64_t)v3)];
((float *)d_22)[t_28] = t_29;
}
} else {
for (v3 = 0; v3 < 5; v3++) {
tn_arr * t_30 = v0->f22;
int64_t t_31 = (int64_t)v3;
tn_arr * t_32 = v0->f18;
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(v1, 5, &t_33), 0)) tn_panic(217, 16559112591, 0, 0);
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(t_33, v3, &t_34), 0)) tn_panic(217, 16559112591, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16559112591, t_35, t_32->len);
float t_36 = ((float *)t_32->p)[t_35];
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16559112591, t_31, t_30->len);
((float *)t_30->p)[t_31] = t_36;
}

}

return 1;
}
static inline uint8_t f__tell_flow_fx_arena(S_fx_arena_Arena * v0, int32_t v1) {
S_gpu_particles_GpuBirths v2;
tn_arr * t_1 = v0->f9;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16559112596, t_2, t_1->len);
S_gpu_particles_GpuBirths t_3 = ((S_gpu_particles_GpuBirths *)t_1->p)[t_2];
v2 = t_3;
tn_arr * t_4 = v0->f22;
int64_t t_5 = (int64_t)0;
float t_6 = v2.f0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16559112597, t_5, t_4->len);
((float *)t_4->p)[t_5] = t_6;
tn_arr * t_7 = v0->f22;
int64_t t_8 = (int64_t)1;
float t_9 = v2.f1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16559112598, t_8, t_7->len);
((float *)t_7->p)[t_8] = t_9;
tn_arr * t_10 = v0->f22;
int64_t t_11 = (int64_t)2;
float t_12 = v2.f3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16559112599, t_11, t_10->len);
((float *)t_10->p)[t_11] = t_12;
tn_arr * t_13 = v0->f22;
int64_t t_14 = (int64_t)3;
float t_15 = v2.f4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16559112600, t_14, t_13->len);
((float *)t_13->p)[t_14] = t_15;
tn_arr * t_16 = v0->f22;
int64_t t_17 = (int64_t)4;
float t_18 = v2.f5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16559112601, t_17, t_16->len);
((float *)t_16->p)[t_17] = t_18;
tn_arr * t_19 = v0->f0;
int64_t t_20 = (int64_t)6;
tn_arr * t_21 = v0->f19;
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_22), 0)) tn_panic(217, 16559112602, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, 2, &t_23), 0)) tn_panic(217, 16559112602, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16559112602, t_24, t_21->len);
int64_t t_25 = ((int64_t *)t_21->p)[t_24];
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16559112602, t_20, t_19->len);
((int64_t *)t_19->p)[t_20] = t_25;
tn_arr * t_26 = v0->f0;
int64_t t_27 = (int64_t)7;
tn_arr * t_28 = v0->f19;
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_29), 0)) tn_panic(217, 16559112603, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, 3, &t_30), 0)) tn_panic(217, 16559112603, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16559112603, t_31, t_28->len);
int64_t t_32 = ((int64_t *)t_28->p)[t_31];
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16559112603, t_27, t_26->len);
((int64_t *)t_26->p)[t_27] = t_32;
tn_arr * t_33 = v0->f0;
int64_t t_34 = (int64_t)6;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 16559112604, t_34, t_33->len);
int64_t t_35 = ((int64_t *)t_33->p)[t_34];
uint8_t t_36 = (t_35 != INT64_C(0));
if (t_36) {
tn_arr * t_37 = v0->f22;
uint8_t t_38 = f_is_flow(t_37);
t_36 = t_38;
}
return t_36;
}
static inline int32_t f__of_fx_arena(S_fx_arena_Arena * v0, int64_t v1, int32_t v2) {
int32_t v3;
uint8_t t_1 = (v1 == INT64_C(0));
if (!t_1) {
tn_arr * t_2 = v0->f0;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16559112609, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
t_1 = (t_4 == INT64_C(0));
}
if (t_1) {
return (-1);
}
tn_arr * t_5 = v0->f0;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16559112610, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 16559112610, t_7, 4);
int32_t t_8 = ((int32_t)t_7);
tn_arr *r_9 = v0->f8; int64_t l_9 = r_9 ? r_9->len : 0; void *d_9 = r_9 ? r_9->p : 0;
tn_arr *r_10 = v0->f8; int64_t l_10 = r_10 ? r_10->len : 0; void *d_10 = r_10 ? r_10->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_8, l_9) && tn_fits(INT64_C(0), 0, t_8, l_10), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_8; v3++) {
tn_arr * t_11 = v0->f19;
int32_t t_12 = ((int32_t *)d_9)[(int64_t)v3];
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(t_12, 4, &t_13), 0)) tn_panic(217, 16559112611, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, v2, &t_14), 0)) tn_panic(217, 16559112611, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16559112611, t_15, t_11->len);
int64_t t_16 = ((int64_t *)t_11->p)[t_15];
if ((t_16 == v1)) {
int32_t t_17 = ((int32_t *)d_10)[(int64_t)v3];
return t_17;
}
}
} else {
for (v3 = 0; v3 < t_8; v3++) {
tn_arr * t_18 = v0->f19;
tn_arr * t_19 = v0->f8;
int64_t t_20 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16559112611, t_20, t_19->len);
int32_t t_21 = ((int32_t *)t_19->p)[t_20];
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(t_21, 4, &t_22), 0)) tn_panic(217, 16559112611, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v2, &t_23), 0)) tn_panic(217, 16559112611, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16559112611, t_24, t_18->len);
int64_t t_25 = ((int64_t *)t_18->p)[t_24];
if ((t_25 == v1)) {
tn_arr * t_26 = v0->f8;
int64_t t_27 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16559112611, t_27, t_26->len);
int32_t t_28 = ((int32_t *)t_26->p)[t_27];
return t_28;
}
}

}

return (-1);
}
static inline uint8_t f__set_look_fx_arena(S_fx_arena_Arena * v0, int64_t v1, int64_t v2, tn_arr * v3) {
int32_t v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = f__of_fx_arena(v0, v1, 0);
v4 = t_2;
uint8_t t_3 = (v4 < 0);
if (!t_3) {
tn_arr * t_4 = v0->f5;
tn_arr * t_5 = f_tinted(t_4, v3);
int32_t t_6 = t_5->len;
t_3 = (t_6 == 0);
}
uint8_t t_7 = t_3;
if (!t_7) {
int32_t t_8 = f__count_fx_arena(v0, v4);
t_7 = (t_8 == 0);
}
uint8_t t_9 = t_7;
if (!t_9) {
tn_arr * t_10 = v0->f19;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_11), 0)) tn_panic(217, 16559112618, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 16559112618, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16559112618, t_13, t_10->len);
int64_t t_14 = ((int64_t *)t_10->p)[t_13];
t_9 = (t_14 != v2);
}
uint8_t t_15 = t_9;
if (!t_15) {
t_15 = (v2 == INT64_C(-1));
}
if (t_15) {
uint8_t t_16 = 0;
tn_release(mark); tn_del_out(dr_1); return t_16;
}
int64_t l_17 = v3->len; void *d_17 = (void *)v3->p;
int64_t t_18 = v4;
int64_t t_19 = 5;
int64_t t_20 = t_18 * t_19;
int64_t t_21 = INT64_C(0) + t_20;
tn_arr *r_22 = v0->f18; int64_t l_22 = r_22 ? r_22->len : 0; void *d_22 = r_22 ? r_22->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_20 == (int32_t)t_20 && tn_fits_int(t_21, 0, 5) && tn_fits(t_21, 0, 5, l_22) && tn_fits(INT64_C(0), 0, 5, l_17), 1), 1, 1.0)) {
for (v5 = 0; v5 < 5; v5++) {
int64_t t_23 = (((int64_t)v4 * (int64_t)5) + (int64_t)v5);
float t_24 = ((float *)d_17)[(int64_t)v5];
((float *)d_22)[t_23] = t_24;
}
} else {
for (v5 = 0; v5 < 5; v5++) {
tn_arr * t_25 = v0->f18;
int32_t t_26; if (__builtin_expect(__builtin_mul_overflow(v4, 5, &t_26), 0)) tn_panic(217, 16559112619, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, v5, &t_27), 0)) tn_panic(217, 16559112619, 0, 0);
int64_t t_28 = (int64_t)t_27;
int64_t t_29 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_17, 0)) tn_panic(1, 16559112619, t_29, l_17);
float t_30 = ((float *)d_17)[t_29];
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16559112619, t_28, t_25->len);
((float *)t_25->p)[t_28] = t_30;
}

}

tn_arr * t_31 = v0->f19;
int32_t t_32; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_32), 0)) tn_panic(217, 16559112620, 0, 0);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 16559112620, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16559112620, t_34, t_31->len);
((int64_t *)t_31->p)[t_34] = (v2 + INT64_C(1));
tn_arr * t_35 = v0->f0;
int64_t t_36 = (int64_t)2;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16559112621, t_36, t_35->len);
((int64_t *)t_35->p)[t_36] = INT64_C(0);
uint8_t t_37 = 1;
tn_release(mark); tn_del_out(dr_1); return t_37;
}
static inline uint8_t f__set_flow_fx_arena(S_fx_arena_Arena * v0, int64_t v1, int64_t v2, tn_arr * v3) {
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f__of_fx_arena(v0, v1, 2);
v4 = t_1;
uint8_t t_2 = (v4 < 0);
if (!t_2) {
uint8_t t_3 = f_is_flow(v3);
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
tn_arr * t_5 = v0->f19;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_6), 0)) tn_panic(217, 16559112627, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 3, &t_7), 0)) tn_panic(217, 16559112627, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16559112627, t_8, t_5->len);
int64_t t_9 = ((int64_t *)t_5->p)[t_8];
t_4 = (t_9 != v2);
}
uint8_t t_10 = t_4;
if (!t_10) {
t_10 = (v2 == INT64_C(-1));
}
if (t_10) {
return 0;
}
tn_arr * t_11 = v0->f19;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_12), 0)) tn_panic(217, 16559112628, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 3, &t_13), 0)) tn_panic(217, 16559112628, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16559112628, t_14, t_11->len);
((int64_t *)t_11->p)[t_14] = (v2 + INT64_C(1));
tn_arr * t_15 = v0->f9;
int64_t t_16 = (int64_t)v4;
tn_arr * t_17 = v0->f9;
int64_t t_18 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16559112629, t_18, t_17->len);
S_gpu_particles_GpuBirths t_19 = ((S_gpu_particles_GpuBirths *)t_17->p)[t_18];
S_gpu_particles_GpuBirths t_20 = f_with_flow(t_19, v3);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16559112629, t_16, t_15->len);
((S_gpu_particles_GpuBirths *)t_15->p)[t_16] = t_20;
return 1;
}
static void f_close_fx_arena(S_gpu_Gpu * v0, S_fx_arena_Arena * v1) {
tn_arr * v2;
tn_arr * t_1 = v1->f0;
v2 = t_1;
int64_t t_2 = (int64_t)18;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112635, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
if ((t_3 != INT64_C(0))) {
int64_t t_4 = (int64_t)18;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112635, t_4, v2->len);
int64_t t_5 = ((int64_t *)v2->p)[t_4];
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 16559112635, t_5, 4);
f_destroy_texture(v0, ((int32_t)t_5));
}
int64_t t_6 = (int64_t)19;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112636, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if ((t_7 != INT64_C(0))) {
int64_t t_8 = (int64_t)19;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112636, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
int64_t t_10 = (int64_t)20;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112636, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
int64_t t_12 = f__ask_fx_arena(v1, 4, t_9, t_11);
}
tn_arr * t_13 = v1->f4;
f_drop_order(v0, t_13);
int64_t t_14 = f__ask_fx_arena(v1, 1, INT64_C(0), INT64_C(0));
S_particle_pool_Pool * t_15 = v1->f2;
f_close_particle_pool(v0, t_15);
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112640, t_16, v2->len);
((int64_t *)v2->p)[t_16] = INT64_C(0);
int64_t t_17 = (int64_t)1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112641, t_17, v2->len);
((int64_t *)v2->p)[t_17] = INT64_C(0);
}
static tn_arr * f__floats_fx_arena(void * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_del_arr_fill(v1, &(float){ (0.0f) }, 4, 5166, 16559112645);
v2 = t_1;
void * t_2 = f__float_at_fx_arena(v2, INT64_C(0));
f__bring_fx_arena(t_2, v0, (INT64_C(4) * ((int64_t)((int64_t)v1))));
return v2;
}
static inline int64_t f_operate_fx_arena(S_fx_arena_Arena * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5) {
int64_t v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v1 == 0)) {
tn_arr * t_1 = v0->f0;
void * t_2 = f__long_at_fx_arena(t_1, INT64_C(0));
int64_t t_3 = f_address_gpu(t_2);
return t_3;
}
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16559112655, t_5, t_4->len);
((int64_t *)t_4->p)[t_5] = INT64_C(0);
if ((v1 == 1)) {
tn_ks = ks; tn_ksd = 0;
f__make_room_fx_arena(v0, v5);
tn_arr * t_6 = v0->f0;
int64_t t_7 = (int64_t)6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16559112658, t_7, t_6->len);
int64_t t_8 = ((int64_t *)t_6->p)[t_7];
uint8_t t_9 = (t_8 != INT64_C(0));
if (t_9) {
tn_ks = ks; tn_ksd = 0;
uint8_t t_10 = f__add_at_fx_arena(v0, v5);
t_9 = t_10;
}
int64_t t_11 = f_yes_gpu(t_9);
return t_11;
}
uint8_t t_12 = (v1 == 9);
if (t_12) {
tn_arr * t_13 = v0->f21;
int32_t t_14 = t_13->len;
t_12 = (t_14 == 0);
}
if (t_12) {
tn_ks = ks; tn_ksd = 0;
f__make_texels(v0);
}
v6 = INT64_C(0);
tn_side sv0; tn_side_enter(&sv0);
char *m_15 = tn_mark();
int64_t dr_16 = tn_del_in();
{
for (v7 = 0; v7 < 1; v7++) { tn_release(m_15); tn_del_round(dr_16);
S_gpu_Gpu * t_17 = tn_alloc(sizeof(S_gpu_Gpu));
t_17->f0 = v2;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
int64_t t_18 = f__work_fx_arena(v0, v1, t_17, v3, v4, v5);
v6 = t_18;
}
tn_release(m_15); tn_del_round(dr_16);
}
tn_side_exit(&sv0); tn_del_out(dr_16);
return v6;
}
static void f__make_texels(S_fx_arena_Arena * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f20;
int32_t t_2 = t_1->len;
int32_t t_3 = f_rows_of_particle_pool(((int64_t)t_2));
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow((256 * 2), t_3, &t_4), 0)) tn_panic(217, 16559112667, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(t_4, 4, &t_5), 0)) tn_panic(217, 16559112667, 0, 0);
tn_arr * t_6 = tn_del_arr_fill(t_5, &(float){ (1.0f) }, 4, 5166, 16559112667);
static const int32_t D_7[] = { 0, 2, 4, 0, 5166 };
tn_arr * t_8 = tn_keep_made(t_6, ks, D_7);
v0->f21 = t_8;
}
static tn_arr * f__row_fx_arena(void * v0) {
tn_arr * v1;
tn_arr * t_1 = tn_del_arr_fill(22, &(int64_t){ INT64_C(0) }, 8, 5167, 16559112671);
v1 = t_1;
void * t_2 = f__long_at_fx_arena(v1, INT64_C(0));
f__bring_fx_arena(t_2, v0, (INT64_C(8) * INT64_C(22)));
return v1;
}
static void f__make_room_fx_arena(S_fx_arena_Arena * v0, void * v1) {
int32_t v2;
int32_t v3;
tn_arr * v4;
uint8_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)6;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16559112678, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = INT64_C(0);
v2 = 0;
char *m_3 = tn_mark();
int64_t dr_4 = tn_del_in();
{
for (v3 = 0; v3 < 1; v3++) { tn_release(m_3); tn_del_round(dr_4);
tn_arr * t_5 = f__row_fx_arena(v1);
v4 = t_5;
int64_t t_6 = ((int64_t)2 + (int64_t)2);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112682, t_6, v4->len);
int64_t t_7 = ((int64_t *)v4->p)[t_6];
uint8_t t_8 = (t_7 >= INT64_C(0));
if (t_8) {
int64_t t_9 = ((int64_t)2 + (int64_t)7);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112682, t_9, v4->len);
int64_t t_10 = ((int64_t *)v4->p)[t_9];
t_8 = (t_10 > INT64_C(0));
}
uint8_t t_11 = t_8;
if (t_11) {
int64_t t_12 = ((int64_t)2 + (int64_t)7);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112682, t_12, v4->len);
int64_t t_13 = ((int64_t *)v4->p)[t_12];
t_11 = (t_13 <= INT64_C(65536));
}
v5 = t_11;
tn_arr * t_14 = v0->f0;
int64_t t_15 = (int64_t)6;
int64_t t_16 = f_yes_gpu(v5);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16559112683, t_15, t_14->len);
((int64_t *)t_14->p)[t_15] = t_16;
if (v5) {
int64_t t_17 = ((int64_t)2 + (int64_t)7);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112684, t_17, v4->len);
int64_t t_18 = ((int64_t *)v4->p)[t_17];
if (__builtin_expect((int32_t)t_18 != t_18, 0)) tn_panic(17, 16559112684, t_18, 4);
v2 = ((int32_t)t_18);
}
}
tn_release(m_3); tn_del_round(dr_4);
}
 tn_del_out(dr_4);
tn_ks = ks; tn_ksd = 0;
f__room_fx_arena(v0, v2);
}
static inline uint8_t f__add_at_fx_arena(S_fx_arena_Arena * v0, void * v1) {
uint8_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v2 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m_1 = tn_mark();
int64_t dr_2 = tn_del_in();
{
for (v3 = 0; v3 < 1; v3++) { tn_release(m_1); tn_del_round(dr_2);
tn_arr * t_3 = f__row_fx_arena(v1);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_4 = f_add_fx_arena(v0, t_3);
v2 = t_4;
}
tn_release(m_1); tn_del_round(dr_2);
}
tn_side_exit(&sv0); tn_del_out(dr_2);
return v2;
}
static inline int64_t f__work_fx_arena(S_fx_arena_Arena * v0, uint8_t v1, S_gpu_Gpu * v2, int64_t v3, int64_t v4, void * v5) {
int32_t v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(0):
case INT64_C(1):
{
break;
}
case INT64_C(2):
{
tn_arr * t_2 = f__floats_fx_arena(v5, 6);
tn_ks = ks; tn_ksd = 0;
uint8_t t_3 = f_move_fx_arena(v0, v3, t_2);
int64_t t_4 = f_yes_gpu(t_3);
return t_4;
break;
}
case INT64_C(3):
{
uint8_t t_5 = f_take_out_fx_arena(v2, v0, v3, (v4 != INT64_C(0)));
int64_t t_6 = f_yes_gpu(t_5);
return t_6;
break;
}
case INT64_C(4):
{
tn_arr * t_7 = f__floats_fx_arena(v5, 5);
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16559112700, v3, 4);
tn_ks = ks; tn_ksd = 0;
uint8_t t_8 = f_update_fx_arena(v2, v0, t_7, ((int32_t)v3));
int64_t t_9 = f_yes_gpu(t_8);
return t_9;
break;
}
case INT64_C(5):
{
uint8_t t_10 = f_prepare_fx_arena(v2, v0);
int64_t t_11 = f_yes_gpu(t_10);
return t_11;
break;
}
case INT64_C(6):
{
tn_arr * t_12 = f__floats_fx_arena(v5, 23);
uint8_t t_13 = f_show_fx_arena(v2, v0, t_12);
int64_t t_14 = f_yes_gpu(t_13);
return t_14;
break;
}
case INT64_C(7):
{
tn_arr * t_15 = v0->f0;
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16559112703, t_16, t_15->len);
int64_t t_17 = ((int64_t *)t_15->p)[t_16];
uint8_t t_18 = (t_17 != INT64_C(0));
if (t_18) {
tn_arr * t_19 = v0->f8;
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16559112703, v3, 4);
int64_t t_20 = (int64_t)((int32_t)v3);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16559112703, t_20, t_19->len);
int32_t t_21 = ((int32_t *)t_19->p)[t_20];
uint8_t t_22 = f__tell_look_fx_arena(v0, t_21);
t_18 = t_22;
}
int64_t t_23 = f_yes_gpu(t_18);
return t_23;
break;
}
case INT64_C(8):
{
int32_t t_24 = f__of_fx_arena(v0, v3, 0);
v6 = t_24;
uint8_t t_25 = (v6 >= 0);
if (t_25) {
uint8_t t_26 = f__tell_look_fx_arena(v0, v6);
t_25 = t_26;
}
int64_t t_27 = f_yes_gpu(t_25);
return t_27;
break;
}
case INT64_C(9):
{
tn_arr * t_28 = f__floats_fx_arena(v5, 5);
uint8_t t_29 = f__set_look_fx_arena(v0, v3, v4, t_28);
int64_t t_30 = f_yes_gpu(t_29);
return t_30;
break;
}
case INT64_C(10):
{
tn_arr * t_31 = v0->f0;
int64_t t_32 = (int64_t)0;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16559112709, t_32, t_31->len);
int64_t t_33 = ((int64_t *)t_31->p)[t_32];
uint8_t t_34 = (t_33 != INT64_C(0));
if (t_34) {
uint8_t t_35 = f_healthy_gpu(v2);
t_34 = t_35;
}
uint8_t t_36 = t_34;
if (t_36) {
tn_arr * t_37 = v0->f8;
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16559112709, v3, 4);
int64_t t_38 = (int64_t)((int32_t)v3);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16559112709, t_38, t_37->len);
int32_t t_39 = ((int32_t *)t_37->p)[t_38];
uint8_t t_40 = f__tell_flow_fx_arena(v0, t_39);
t_36 = t_40;
}
int64_t t_41 = f_yes_gpu(t_36);
return t_41;
break;
}
case INT64_C(11):
{
int32_t t_42;
uint8_t t_43 = f_healthy_gpu(v2);
uint8_t t_44 = t_43;
switch (t_44) {
case INT64_C(1):
{
int32_t t_45 = f__of_fx_arena(v0, v3, 2);
t_42 = t_45;
break;
}
default: {
t_42 = (-1);
break;
}
}
v7 = t_42;
uint8_t t_46 = (v7 >= 0);
if (t_46) {
uint8_t t_47 = f__tell_flow_fx_arena(v0, v7);
t_46 = t_47;
}
int64_t t_48 = f_yes_gpu(t_46);
return t_48;
break;
}
case INT64_C(12):
{
uint8_t t_49 = f_healthy_gpu(v2);
uint8_t t_50 = t_49;
if (t_50) {
tn_arr * t_51 = f__floats_fx_arena(v5, 5);
tn_ks = ks; tn_ksd = 0;
uint8_t t_52 = f__set_flow_fx_arena(v0, v3, v4, t_51);
t_50 = t_52;
}
int64_t t_53 = f_yes_gpu(t_50);
return t_53;
break;
}
case INT64_C(13):
{
int64_t t_54;
tn_arr * t_55 = v0->f0;
int64_t t_56 = (int64_t)0;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 16559112715, t_56, t_55->len);
int64_t t_57 = ((int64_t *)t_55->p)[t_56];
uint8_t t_58 = (t_57 == INT64_C(0));
switch (t_58) {
case INT64_C(1):
{
t_54 = INT64_C(0);
break;
}
default: {
S_particle_pool_Pool * t_59 = v0->f2;
tn_arr * t_60 = t_59->f0;
int64_t t_61 = f_bytes_particle_pool(t_60);
tn_arr * t_62 = v0->f4;
int64_t t_63 = f_order_bytes(t_62);
tn_arr * t_64 = v0->f0;
int64_t t_65 = (int64_t)19;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 16559112715, t_65, t_64->len);
int64_t t_66 = ((int64_t *)t_64->p)[t_65];
t_54 = ((t_61 + t_63) + t_66);
break;
}
}
return t_54;
break;
}
case INT64_C(14):
{
f_close_fx_arena(v2, v0);
break;
}
default: __builtin_unreachable();
}
return INT64_C(1);
}
static inline int32_t f_choose_fx_backend(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int64_t v3) {
int64_t v4;
uint8_t v5;
uint8_t v6;
if ((v1 == 0)) {
return 1;
}
uint8_t t_1 = (v3 == INT64_C(0));
if (!t_1) {
t_1 = (v3 > INT64_C(65536));
}
if (t_1) {
return 2;
}
uint8_t t_2 = ((v2 & (~INT64_C(57607))) != INT64_C(0));
if (!t_2) {
t_2 = ((v2 & INT64_C(1)) == INT64_C(0));
}
if (t_2) {
return 3;
}
uint8_t t_3 = f_healthy_gpu(v0);
if ((!t_3)) {
return 4;
}
int64_t t_4 = f_fact_gpu(v0, 0);
v4 = t_4;
if ((v4 == INT64_C(3))) {
if ((v1 != 2)) {
return 5;
}
uint8_t t_5 = f_can_with(v0, 12, 3, 1);
if ((!t_5)) {
return 6;
}
}
uint8_t t_6 = (v4 == INT64_C(1));
if (t_6) {
t_6 = (v1 != 2);
}
if (t_6) {
return 7;
}
uint8_t t_7 = f_can_gpu(v0, 0);
uint8_t t_8 = (!t_7);
if (!t_8) {
uint8_t t_9 = f_can_with(v0, 10, 3, 0);
t_8 = (!t_9);
}
if (t_8) {
return 8;
}
v5 = ((v2 & INT64_C(32768)) != INT64_C(0));
v6 = ((v2 & INT64_C(256)) != INT64_C(0));
uint8_t t_10 = v5;
if (t_10) {
uint8_t t_11 = (!v6);
if (!t_11) {
t_11 = ((v2 & INT64_C(4)) == INT64_C(0));
}
t_10 = t_11;
}
if (t_10) {
return 9;
}
uint8_t t_12 = v6;
if (t_12) {
t_12 = (!v5);
}
if (t_12) {
return 10;
}
uint8_t t_13 = v5;
if (t_13) {
uint8_t t_14 = (v4 != INT64_C(0));
if (!t_14) {
t_14 = (v3 > INT64_C(4096));
}
uint8_t t_15 = t_14;
if (!t_15) {
int64_t t_16 = f_frame_gpu(v0);
t_15 = (t_16 == INT64_C(0));
}
t_13 = t_15;
}
if (t_13) {
return 11;
}
uint8_t t_17 = ((v2 & INT64_C(16384)) != INT64_C(0));
if (t_17) {
uint8_t t_18 = (v4 != INT64_C(0));
if (!t_18) {
t_18 = (v3 > INT64_C(4096));
}
t_17 = t_18;
}
if (t_17) {
return 12;
}
uint8_t t_19 = (v4 != INT64_C(0));
if (t_19) {
t_19 = (v4 != INT64_C(3));
}
uint8_t t_20 = t_19;
if (t_20) {
t_20 = (v4 != INT64_C(1));
}
if (t_20) {
return 15;
}
int32_t t_21;
uint8_t t_22 = v5;
switch (t_22) {
case INT64_C(1):
{
t_21 = 14;
break;
}
default: {
t_21 = 13;
break;
}
}
return t_21;
}
static inline uint8_t f_is_gpu(int32_t v0) {
uint8_t t_1 = (v0 == 13);
if (!t_1) {
t_1 = (v0 == 14);
}
return t_1;
}
static tn_str * f_text_fx_backend(int32_t v0) {
tn_str * t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(0):
{
static const struct { int32_t len; char d[14]; } s_3 = { 13, { 110,111,116,32,101,118,97,108,117,97,116,101,100,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[24]; } s_4 = { 23, { 67,80,85,32,115,101,108,101,99,116,101,100,32,101,120,112,108,105,99,105,116,108,121,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
case INT64_C(2):
{
static const struct { int32_t len; char d[39]; } s_5 = { 38, { 71,80,85,32,112,97,114,116,105,99,108,101,32,99,97,112,97,99,105,116,121,32,109,117,115,116,32,98,101,32,49,46,46,54,53,53,51,54,0 } };
t_1 = ((tn_str *)&s_5);
break;
}
case INT64_C(3):
{
static const struct { int32_t len; char d[48]; } s_6 = { 47, { 114,101,113,117,101,115,116,101,100,32,112,97,114,116,105,99,108,101,32,109,111,100,117,108,101,115,32,114,101,113,117,105,114,101,32,67,80,85,32,102,97,108,108,98,97,99,107,0 } };
t_1 = ((tn_str *)&s_6);
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[52]; } s_7 = { 51, { 82,72,73,32,71,80,85,32,114,101,112,111,114,116,101,100,32,117,110,104,101,97,108,116,104,121,59,32,117,115,101,32,97,117,116,104,111,114,101,100,32,67,80,85,32,101,102,102,101,99,116,0 } };
t_1 = ((tn_str *)&s_7);
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[58]; } s_8 = { 57, { 86,117,108,107,97,110,32,112,97,114,116,105,99,108,101,32,101,118,111,108,117,116,105,111,110,32,114,101,113,117,105,114,101,115,32,101,120,112,108,105,99,105,116,32,71,80,85,32,115,101,108,101,99,116,105,111,110,0 } };
t_1 = ((tn_str *)&s_8);
break;
}
case INT64_C(6):
{
static const struct { int32_t len; char d[51]; } s_9 = { 50, { 86,117,108,107,97,110,32,114,101,113,117,105,114,101,115,32,119,114,105,116,97,98,108,101,32,82,71,66,65,51,50,70,32,112,111,115,105,116,105,111,110,32,116,101,120,116,117,114,101,115,0 } };
t_1 = ((tn_str *)&s_9);
break;
}
case INT64_C(7):
{
static const struct { int32_t len; char d[56]; } s_10 = { 55, { 71,76,69,83,32,112,97,114,116,105,99,108,101,32,101,118,111,108,117,116,105,111,110,32,114,101,113,117,105,114,101,115,32,101,120,112,108,105,99,105,116,32,71,80,85,32,115,101,108,101,99,116,105,111,110,0 } };
t_1 = ((tn_str *)&s_10);
break;
}
case INT64_C(8):
{
static const struct { int32_t len; char d[43]; } s_11 = { 42, { 82,72,73,32,99,111,109,112,117,116,101,32,111,114,32,82,71,66,65,51,50,70,32,115,116,111,114,97,103,101,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_1 = ((tn_str *)&s_11);
break;
}
case INT64_C(9):
{
static const struct { int32_t len; char d[53]; } s_12 = { 52, { 71,80,85,32,100,101,112,116,104,32,115,111,114,116,32,111,110,108,121,32,115,117,112,112,111,114,116,115,32,97,108,112,104,97,32,98,105,108,108,98,111,97,114,100,32,101,102,102,101,99,116,115,0 } };
t_1 = ((tn_str *)&s_12);
break;
}
case INT64_C(10):
{
static const struct { int32_t len; char d[56]; } s_13 = { 55, { 71,80,85,32,97,108,112,104,97,32,114,101,113,117,105,114,101,115,32,101,120,112,108,105,99,105,116,32,98,97,99,107,45,116,111,45,102,114,111,110,116,32,100,101,112,116,104,32,115,111,114,116,105,110,103,0 } };
t_1 = ((tn_str *)&s_13);
break;
}
case INT64_C(11):
{
static const struct { int32_t len; char d[56]; } s_14 = { 55, { 71,80,85,32,97,108,112,104,97,32,100,101,112,116,104,32,115,111,114,116,105,110,103,32,114,101,113,117,105,114,101,115,32,77,101,116,97,108,32,97,110,100,32,60,61,52,48,57,54,32,115,108,111,116,115,0 } };
t_1 = ((tn_str *)&s_14);
break;
}
case INT64_C(12):
{
static const struct { int32_t len; char d[56]; } s_15 = { 55, { 71,80,85,32,105,109,112,97,99,116,32,102,101,101,100,98,97,99,107,32,114,101,113,117,105,114,101,115,32,77,101,116,97,108,32,97,110,100,32,60,61,52,48,57,54,32,112,97,114,116,105,99,108,101,115,0 } };
t_1 = ((tn_str *)&s_15);
break;
}
case INT64_C(13):
{
static const struct { int32_t len; char d[31]; } s_16 = { 30, { 71,80,85,32,98,105,108,108,98,111,97,114,100,32,98,97,99,107,101,110,100,32,101,108,105,103,105,98,108,101,0 } };
t_1 = ((tn_str *)&s_16);
break;
}
case INT64_C(14):
{
static const struct { int32_t len; char d[32]; } s_17 = { 31, { 77,101,116,97,108,32,71,80,85,45,115,111,114,116,101,100,32,97,108,112,104,97,32,101,108,105,103,105,98,108,101,0 } };
t_1 = ((tn_str *)&s_17);
break;
}
default: {
static const struct { int32_t len; char d[59]; } s_18 = { 58, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,101,118,111,108,117,116,105,111,110,32,114,101,113,117,105,114,101,115,32,77,101,116,97,108,44,32,86,117,108,107,97,110,32,111,114,32,71,76,69,83,32,51,46,49,0 } };
t_1 = ((tn_str *)&s_18);
break;
}
}
return t_1;
}
static inline float f_quality_share(int32_t v0) {
float t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
t_1 = (0.4f);
break;
}
case INT64_C(2):
{
t_1 = (0.7f);
break;
}
case INT64_C(3):
{
t_1 = (1.0f);
break;
}
default: {
t_1 = (0.0f);
break;
}
}
return t_1;
}
static inline uint8_t f_is_finite_fx_backend(S_vectors_Vec v0) {
float t_1 = v0.f0;
float t_2 = v0.f0;
uint8_t t_3 = ((t_1 - t_2) == (0.0f));
if (t_3) {
float t_4 = v0.f1;
float t_5 = v0.f1;
t_3 = ((t_4 - t_5) == (0.0f));
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
float t_8 = v0.f2;
t_6 = ((t_7 - t_8) == (0.0f));
}
return t_6;
}
static inline float f_distance_fx_backend(S_vectors_Vec v0, S_vectors_Vec v1) {
double v2;
double v3;
double v4;
double v5;
float t_1 = v0.f0;
float t_2 = v1.f0;
v2 = ((double)(t_1 - t_2));
float t_3 = v0.f1;
float t_4 = v1.f1;
v3 = ((double)(t_3 - t_4));
float t_5 = v0.f2;
float t_6 = v1.f2;
v4 = ((double)(t_5 - t_6));
v5 = (((v2 * v2) + (v3 * v3)) + (v4 * v4));
float t_7;
uint8_t t_8 = ((v5 - v5) == (0.0));
switch (t_8) {
case INT64_C(1):
{
double t_9 = sqrt(v5);
t_7 = ((float)t_9);
break;
}
default: {
t_7 = (1e30f);
break;
}
}
return t_7;
}
static inline uint8_t f_is_tint(tn_arr * v0) {
int32_t v1;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_1), 1), 1, 1.0)) {
for (v1 = 0; v1 < 4; v1++) {
float t_2 = ((float *)d_1)[(int64_t)v1];
uint8_t t_3 = (t_2 >= (0.0f));
if (t_3) {
float t_4 = ((float *)d_1)[(int64_t)v1];
t_3 = (t_4 <= (1.0f));
}
if ((!t_3)) {
return 0;
}
}
} else {
for (v1 = 0; v1 < 4; v1++) {
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_1, 0)) tn_panic(1, 16575889511, t_5, l_1);
float t_6 = ((float *)d_1)[t_5];
uint8_t t_7 = (t_6 >= (0.0f));
if (t_7) {
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_1, 0)) tn_panic(1, 16575889511, t_8, l_1);
float t_9 = ((float *)d_1)[t_8];
t_7 = (t_9 <= (1.0f));
}
if ((!t_7)) {
return 0;
}
}

}

int64_t t_10 = (int64_t)4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889513, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
uint8_t t_12 = (t_11 >= (0.25f));
if (t_12) {
int64_t t_13 = (int64_t)4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889513, t_13, v0->len);
float t_14 = ((float *)v0->p)[t_13];
t_12 = (t_14 <= (4.0f));
}
return t_12;
}
static inline uint8_t f_is_plain_fx_backend(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889516, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
uint8_t t_3 = (t_2 == (1.0f));
if (t_3) {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_4), 0)) tn_panic(217, 16575889516, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889516, t_5, v0->len);
float t_6 = ((float *)v0->p)[t_5];
t_3 = (t_6 == (1.0f));
}
uint8_t t_7 = t_3;
if (t_7) {
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_8), 0)) tn_panic(217, 16575889516, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889516, t_9, v0->len);
float t_10 = ((float *)v0->p)[t_9];
t_7 = (t_10 == (1.0f));
}
uint8_t t_11 = t_7;
if (t_11) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_12), 0)) tn_panic(217, 16575889516, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889516, t_13, v0->len);
float t_14 = ((float *)v0->p)[t_13];
t_11 = (t_14 == (1.0f));
}
uint8_t t_15 = t_11;
if (t_15) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_16), 0)) tn_panic(217, 16575889516, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889516, t_17, v0->len);
float t_18 = ((float *)v0->p)[t_17];
t_15 = (t_18 == (1.0f));
}
return t_15;
}
static tn_arr * f_tinted(tn_arr * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
int64_t t_1 = (int64_t)5;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889520, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
uint8_t t_3 = (t_2 != (0.0f));
if (!t_3) {
uint8_t t_4 = f_is_tint(v1);
t_3 = (!t_4);
}
uint8_t t_5 = t_3;
if (!t_5) {
uint8_t t_6 = f_is_look(v0);
t_5 = (!t_6);
}
if (t_5) {
tn_arr * t_7 = tn_del_arr_new(0, 0, 4, 5166, 16575889520);
return t_7;
}
tn_arr * t_8 = tn_arr_copy(v0, 4, 16575889521);
v2 = t_8;
int64_t l_9 = v2->len; void *d_9 = (void *)v2->p;
int64_t l_10 = v1->len; void *d_10 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 3, l_9) && tn_fits(INT64_C(0), 0, 3, l_10), 1), 1, 1.0)) {
for (v3 = 0; v3 < 3; v3++) {
int64_t t_11 = (int64_t)v3;
float t_12 = ((float *)d_9)[t_11];
float t_13 = ((float *)d_10)[(int64_t)v3];
((float *)d_9)[t_11] = (t_12 * t_13);
}
} else {
for (v3 = 0; v3 < 3; v3++) {
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_9, 0)) tn_panic(1, 16575889522, t_14, l_9);
float t_15 = ((float *)d_9)[t_14];
int64_t t_16 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_10, 0)) tn_panic(1, 16575889522, t_16, l_10);
float t_17 = ((float *)d_10)[t_16];
((float *)d_9)[t_14] = (t_15 * t_17);
}

}

int64_t t_18 = (int64_t)3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 16575889523, t_18, v2->len);
float t_19 = ((float *)v2->p)[t_18];
int64_t t_20 = (int64_t)4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 16575889523, t_20, v1->len);
float t_21 = ((float *)v1->p)[t_20];
((float *)v2->p)[t_18] = (t_19 * t_21);
tn_arr * t_22;
uint8_t t_23 = f_is_look(v2);
uint8_t t_24 = t_23;
switch (t_24) {
case INT64_C(1):
{
t_22 = v2;
break;
}
default: {
tn_arr * t_25 = tn_del_arr_new(0, 0, 4, 5166, 16575889524);
t_22 = t_25;
break;
}
}
return t_22;
}
static inline uint8_t f_is_flow(tn_arr * v0) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889531, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
uint8_t t_3 = (t_2 >= (0.0f));
if (t_3) {
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889531, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
t_3 = (t_5 <= (100000.0f));
}
uint8_t t_6 = t_3;
if (t_6) {
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889531, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
t_6 = (t_8 >= (0.0f));
}
uint8_t t_9 = t_6;
if (t_9) {
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889531, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
t_9 = (t_11 <= (100000.0f));
}
uint8_t t_12 = t_9;
if (t_12) {
int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889531, t_13, v0->len);
float t_14 = ((float *)v0->p)[t_13];
t_12 = ((uint8_t)tn_lt_f32((0.0f), t_14));
}
uint8_t t_15 = t_12;
if (t_15) {
int64_t t_16 = (int64_t)2;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889531, t_16, v0->len);
float t_17 = ((float *)v0->p)[t_16];
t_15 = (t_17 <= (3600.0f));
}
uint8_t t_18 = t_15;
if (t_18) {
int64_t t_19 = (int64_t)3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889531, t_19, v0->len);
float t_20 = ((float *)v0->p)[t_19];
t_18 = (t_20 >= (0.0f));
}
uint8_t t_21 = t_18;
if (t_21) {
int64_t t_22 = (int64_t)3;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889531, t_22, v0->len);
float t_23 = ((float *)v0->p)[t_22];
t_21 = (t_23 <= (10000.0f));
}
uint8_t t_24 = t_21;
if (t_24) {
int64_t t_25 = (int64_t)4;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889531, t_25, v0->len);
float t_26 = ((float *)v0->p)[t_25];
t_24 = (t_26 >= (0.0f));
}
uint8_t t_27 = t_24;
if (t_27) {
int64_t t_28 = (int64_t)4;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889531, t_28, v0->len);
float t_29 = ((float *)v0->p)[t_28];
t_27 = (t_29 <= (1.0f));
}
return t_27;
}
static inline S_gpu_particles_GpuBirths f_with_flow(S_gpu_particles_GpuBirths v0, tn_arr * v1) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16575889535, t_1, v1->len);
float t_2 = ((float *)v1->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16575889535, t_3, v1->len);
float t_4 = ((float *)v1->p)[t_3];
int64_t t_5 = v0.f2;
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 16575889535, t_6, v1->len);
float t_7 = ((float *)v1->p)[t_6];
int64_t t_8 = (int64_t)3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 16575889535, t_8, v1->len);
float t_9 = ((float *)v1->p)[t_8];
int64_t t_10 = (int64_t)4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16575889535, t_10, v1->len);
float t_11 = ((float *)v1->p)[t_10];
int64_t t_12 = v0.f6;
int64_t t_13 = v0.f7;
int32_t t_14 = v0.f8;
float t_15 = v0.f9;
S_gpu_particles_GpuBirths t_16 = (S_gpu_particles_GpuBirths){ .f0 = t_2, .f1 = t_4, .f2 = t_5, .f3 = t_7, .f4 = t_9, .f5 = t_11, .f6 = t_12, .f7 = t_13, .f8 = t_14, .f9 = t_15 };
return t_16;
}
static inline S_gpu_particles_GpuBirths f_births_at(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889543, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
float t_3 = f_number_gpu(t_2);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_4), 0)) tn_panic(217, 16575889543, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889543, t_5, v0->len);
int64_t t_6 = ((int64_t *)v0->p)[t_5];
float t_7 = f_number_gpu(t_6);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_8), 0)) tn_panic(217, 16575889543, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889543, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
int64_t t_11 = f_shader_cvt_u32_i64(((tn_i128)t_10));
if (__builtin_expect((uint32_t)t_11 != t_11, 0)) tn_panic(17, 16575889543, t_11, 5);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_12), 0)) tn_panic(217, 16575889543, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889543, t_13, v0->len);
int64_t t_14 = ((int64_t *)v0->p)[t_13];
float t_15 = f_number_gpu(t_14);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_16), 0)) tn_panic(217, 16575889543, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889543, t_17, v0->len);
int64_t t_18 = ((int64_t *)v0->p)[t_17];
float t_19 = f_number_gpu(t_18);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v1, 5, &t_20), 0)) tn_panic(217, 16575889544, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889544, t_21, v0->len);
int64_t t_22 = ((int64_t *)v0->p)[t_21];
float t_23 = f_number_gpu(t_22);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v1, 6, &t_24), 0)) tn_panic(217, 16575889544, 0, 0);
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889544, t_25, v0->len);
int64_t t_26 = ((int64_t *)v0->p)[t_25];
int64_t t_27 = f_shader_cvt_u32_i64(((tn_i128)t_26));
if (__builtin_expect((uint32_t)t_27 != t_27, 0)) tn_panic(17, 16575889544, t_27, 5);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_28), 0)) tn_panic(217, 16575889544, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889544, t_29, v0->len);
int64_t t_30 = ((int64_t *)v0->p)[t_29];
int64_t t_31 = f_shader_cvt_u32_i64(((tn_i128)t_30));
if (__builtin_expect((uint32_t)t_31 != t_31, 0)) tn_panic(17, 16575889544, t_31, 5);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v1, 8, &t_32), 0)) tn_panic(217, 16575889544, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889544, t_33, v0->len);
int64_t t_34 = ((int64_t *)v0->p)[t_33];
if (__builtin_expect((int32_t)t_34 != t_34, 0)) tn_panic(17, 16575889544, t_34, 4);
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v1, 9, &t_35), 0)) tn_panic(217, 16575889544, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 16575889544, t_36, v0->len);
int64_t t_37 = ((int64_t *)v0->p)[t_36];
float t_38 = f_number_gpu(t_37);
S_gpu_particles_GpuBirths t_39 = (S_gpu_particles_GpuBirths){ .f0 = t_3, .f1 = t_7, .f2 = t_11, .f3 = t_15, .f4 = t_19, .f5 = t_23, .f6 = t_27, .f7 = t_31, .f8 = ((int32_t)t_34), .f9 = t_38 };
return t_39;
}
static inline S_gpu_particles_GpuBirthRun f_first_run(S_gpu_particles_GpuBirths v0) {
int64_t t_1;
int64_t t_2 = v0.f6;
uint8_t t_3 = (t_2 == INT64_C(0));
switch (t_3) {
case INT64_C(1):
{
t_1 = INT64_C(1);
break;
}
default: {
int64_t t_4 = v0.f6;
t_1 = t_4;
break;
}
}
S_gpu_particles_GpuBirthRun t_5 = (S_gpu_particles_GpuBirthRun){ .f0 = (0.0), .f1 = (0.0), .f2 = (0.0), .f3 = (0.0f), .f4 = (0.0f), .f5 = (0.0f), .f6 = ((int32_t)(t_1)), .f7 = 0 };
return t_5;
}
static inline void f__bring_fx_emitter(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f__float_at_fx_emitter(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__long_at_fx_emitter(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__word_at_fx_emitter(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static tn_str * f_status_text(int32_t v0) {
tn_str * t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[37]; } s_3 = { 36, { 73,110,118,97,108,105,100,32,83,112,101,99,116,114,97,70,88,32,71,80,85,32,115,112,97,119,110,32,115,101,116,116,105,110,103,115,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
case INT64_C(2):
{
static const struct { int32_t len; char d[56]; } s_4 = { 55, { 114,101,113,117,101,115,116,101,100,32,98,97,99,107,101,110,100,32,117,110,97,118,97,105,108,97,98,108,101,32,97,110,100,32,67,80,85,32,102,97,108,108,98,97,99,107,32,100,105,115,97,98,108,101,100,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
case INT64_C(3):
{
static const struct { int32_t len; char d[51]; } s_5 = { 50, { 71,80,85,32,97,108,108,111,99,97,116,105,111,110,47,115,104,97,100,101,114,32,102,97,105,108,101,100,32,97,110,100,32,102,97,108,108,98,97,99,107,32,100,105,115,97,98,108,101,100,0 } };
t_1 = ((tn_str *)&s_5);
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[50]; } s_6 = { 49, { 67,80,85,32,116,119,105,110,32,117,110,97,118,97,105,108,97,98,108,101,32,40,82,71,66,65,51,50,70,32,116,101,120,116,117,114,101,47,112,105,112,101,108,105,110,101,41,58,32,0 } };
t_1 = ((tn_str *)&s_6);
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[35]; } s_7 = { 34, { 67,80,85,32,80,97,114,116,105,99,108,101,83,121,115,116,101,109,32,114,101,106,101,99,116,101,100,32,101,102,102,101,99,116,0 } };
t_1 = ((tn_str *)&s_7);
break;
}
case INT64_C(10):
{
static const struct { int32_t len; char d[61]; } s_8 = { 60, { 71,80,85,32,101,109,105,116,116,101,114,32,105,110,105,116,105,97,108,105,122,101,100,59,32,97,119,97,105,116,105,110,103,32,115,112,97,119,110,32,97,116,32,98,117,102,102,101,114,45,115,97,102,101,32,112,111,105,110,116,0 } };
t_1 = ((tn_str *)&s_8);
break;
}
case INT64_C(11):
{
static const struct { int32_t len; char d[20]; } s_9 = { 19, { 67,80,85,32,116,119,105,110,32,115,101,108,101,99,116,101,100,58,32,0 } };
t_1 = ((tn_str *)&s_9);
break;
}
case INT64_C(12):
{
static const struct { int32_t len; char d[28]; } s_10 = { 27, { 67,80,85,32,80,97,114,116,105,99,108,101,83,121,115,116,101,109,32,115,101,108,101,99,116,101,100,0 } };
t_1 = ((tn_str *)&s_10);
break;
}
case INT64_C(20):
{
static const struct { int32_t len; char d[35]; } s_11 = { 34, { 82,72,73,32,71,80,85,32,117,110,104,101,97,108,116,104,121,59,32,110,111,32,67,80,85,32,102,97,108,108,98,97,99,107,0 } };
t_1 = ((tn_str *)&s_11);
break;
}
case INT64_C(21):
{
static const struct { int32_t len; char d[27]; } s_12 = { 26, { 73,110,118,97,108,105,100,32,71,80,85,32,101,109,105,115,115,105,111,110,32,102,114,97,109,101,0 } };
t_1 = ((tn_str *)&s_12);
break;
}
case INT64_C(22):
{
static const struct { int32_t len; char d[21]; } s_13 = { 20, { 67,80,85,32,116,119,105,110,32,115,116,101,112,32,102,97,105,108,101,100,0 } };
t_1 = ((tn_str *)&s_13);
break;
}
case INT64_C(23):
{
static const struct { int32_t len; char d[47]; } s_14 = { 46, { 71,80,85,32,97,108,112,104,97,32,115,111,114,116,105,110,103,32,102,97,105,108,101,100,59,32,102,97,108,108,98,97,99,107,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_1 = ((tn_str *)&s_14);
break;
}
case INT64_C(24):
{
static const struct { int32_t len; char d[41]; } s_15 = { 40, { 71,80,85,32,99,111,109,112,117,116,101,32,115,116,101,112,32,102,97,105,108,101,100,59,32,110,111,32,67,80,85,32,102,97,108,108,98,97,99,107,0 } };
t_1 = ((tn_str *)&s_15);
break;
}
case INT64_C(25):
{
static const struct { int32_t len; char d[54]; } s_16 = { 53, { 71,80,85,32,99,97,109,101,114,97,32,97,108,112,104,97,32,115,111,114,116,105,110,103,32,102,97,105,108,101,100,59,32,102,97,108,108,98,97,99,107,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_1 = ((tn_str *)&s_16);
break;
}
case INT64_C(30):
{
static const struct { int32_t len; char d[51]; } s_17 = { 50, { 82,72,73,32,71,80,85,32,117,110,104,101,97,108,116,104,121,58,32,115,119,105,116,99,104,101,100,32,116,111,32,97,117,116,104,111,114,101,100,32,67,80,85,32,101,102,102,101,99,116,0 } };
t_1 = ((tn_str *)&s_17);
break;
}
case INT64_C(31):
{
static const struct { int32_t len; char d[55]; } s_18 = { 54, { 71,80,85,32,97,108,112,104,97,32,115,111,114,116,32,102,97,105,108,101,100,58,32,115,119,105,116,99,104,101,100,32,116,111,32,97,117,116,104,111,114,101,100,32,67,80,85,32,101,102,102,101,99,116,0 } };
t_1 = ((tn_str *)&s_18);
break;
}
case INT64_C(32):
{
static const struct { int32_t len; char d[57]; } s_19 = { 56, { 71,80,85,32,99,111,109,112,117,116,101,32,115,116,101,112,32,102,97,105,108,101,100,58,32,115,119,105,116,99,104,101,100,32,116,111,32,97,117,116,104,111,114,101,100,32,67,80,85,32,101,102,102,101,99,116,0 } };
t_1 = ((tn_str *)&s_19);
break;
}
case INT64_C(33):
{
static const struct { int32_t len; char d[62]; } s_20 = { 61, { 71,80,85,32,99,97,109,101,114,97,32,97,108,112,104,97,32,115,111,114,116,32,102,97,105,108,101,100,58,32,115,119,105,116,99,104,101,100,32,116,111,32,97,117,116,104,111,114,101,100,32,67,80,85,32,101,102,102,101,99,116,0 } };
t_1 = ((tn_str *)&s_20);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_21 = { 0, { 0 } };
t_1 = ((tn_str *)&s_21);
break;
}
}
return t_1;
}
static inline int64_t f__ask_fx_emitter(S_fx_emitter_Emitter * v0, int32_t v1, int64_t v2, int64_t v3) {
void * t_1 = v0->f1;
int64_t t_2 = f_ask_gpu(t_1, v1, v2, v3);
return t_2;
}
static inline int64_t f_needs_of(int64_t v0, uint8_t v1, uint8_t v2, uint8_t v3) {
int64_t t_1;
uint8_t t_2 = v1;
switch (t_2) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
int64_t t_3;
uint8_t t_4 = v2;
switch (t_4) {
case INT64_C(1):
{
t_3 = (INT64_C(256) | INT64_C(32768));
break;
}
default: {
int64_t t_5;
uint8_t t_6 = v3;
switch (t_6) {
case INT64_C(1):
{
t_5 = INT64_C(0);
break;
}
default: {
t_5 = INT64_C(256);
break;
}
}
t_3 = t_5;
break;
}
}
t_1 = (v0 | t_3);
break;
}
}
return t_1;
}
static S_fx_emitter_Emitter * f_emitter_fx_emitter(S_gpu_Gpu * v0, void * v1, S_fx_emitter_EmitterKernels * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
S_gpu_particles_GpuBirths v7;
uint8_t v8;
S_fx_emitter_Emitter * v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
uint8_t v15;
int32_t v16;
S_gpu_particles_GpuBirths t_1 = f_births_at(v3, 11);
v7 = t_1;
uint8_t t_2 = f_is_births_gpu_particles(v7);
v8 = t_2;
tn_arr * t_3 = tn_del_arr_fill(35, &(int64_t){ INT64_C(0) }, 8, 5167, 16592666786);
tn_arr * t_4 = tn_arr_copy(v3, 8, 16592666786);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(0, 8, 16592666786);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 16592666786);
#endif
tn_arr * t_6 = tn_arr_fill(8, &(uint32_t){ INT64_C(0) }, 4, 16592666786);
tn_arr * t_7 = tn_del_arr_fill(19, &(int64_t){ INT64_C(0) }, 8, 5167, 16592666786);
tn_arr * t_8 = tn_del_arr_fill(19, &(int64_t){ INT64_C(0) }, 8, 5167, 16592666786);
tn_arr * t_9 = tn_arr_copy(v4, 4, 16592666787);
tn_arr * t_10 = tn_del_arr_fill(5, &(float){ (1.0f) }, 4, 5166, 16592666787);
tn_arr * t_11 = tn_del_arr_fill(5, &(float){ (0.0f) }, 4, 5166, 16592666787);
tn_arr * t_12 = tn_del_arr_fill(10, &(float){ (0.0f) }, 4, 5166, 16592666787);
tn_arr * t_13 = tn_del_arr_fill(4, &(float){ (0.0f) }, 4, 5166, 16592666787);
tn_arr * t_14 = tn_arr_new(1, sizeof(S_gpu_particles_GpuBirths), 16592666787);
((S_gpu_particles_GpuBirths *)t_14->p)[0] = v7;
S_gpu_particles_GpuBirthRun t_15 = f_first_run(v7);
tn_arr * t_16 = tn_arr_new(1, sizeof(S_gpu_particles_GpuBirthRun), 16592666787);
((S_gpu_particles_GpuBirthRun *)t_16->p)[0] = t_15;
tn_arr * t_17 = tn_arr_new(0, sizeof(S_gpu_particles_GpuBorn), 16592666788);
tn_arr * t_18 = tn_del_arr_fill(3, &(float){ (0.0f) }, 4, 5166, 16592666788);
tn_arr * t_19 = tn_del_arr_fill(3, &(float){ (0.0f) }, 4, 5166, 16592666788);
tn_arr * t_20 = tn_del_arr_fill(3, &(float){ (0.0f) }, 4, 5166, 16592666788);
tn_arr * t_21 = tn_del_arr_new(0, 2, 4, 5166, 16592666788);
((float *)t_21->p)[0] = (1.0f);
((float *)t_21->p)[1] = (1.0f);
tn_arr * t_22 = tn_del_arr_fill(6, &(float){ (0.0f) }, 4, 5166, 16592666788);
tn_arr * t_23 = tn_del_arr_new(0, 0, 4, 5166, 16592666788);
tn_arr * t_24 = tn_del_arr_new(0, 0, 8, 5167, 16592666788);
tn_arr * t_25 = tn_arr_new(0, 4, 16592666789);
tn_arr * t_26 = tn_arr_new(0, 4, 16592666789);
S_fx_emitter_Emitter * t_27 = tn_alloc(sizeof(S_fx_emitter_Emitter));
t_27->f0 = t_3;
t_27->f1 = v1;
t_27->f2 = t_4;
t_27->f3 = t_5;
t_27->f4 = t_6;
t_27->f5 = t_7;
t_27->f6 = t_8;
t_27->f7 = t_9;
t_27->f8 = t_10;
t_27->f9 = t_11;
t_27->f10 = t_12;
t_27->f11 = t_13;
t_27->f12 = t_14;
t_27->f13 = t_16;
t_27->f14 = t_17;
t_27->f15 = t_18;
t_27->f16 = t_19;
t_27->f17 = t_20;
t_27->f18 = t_21;
t_27->f19 = 1;
t_27->f20 = t_22;
t_27->f21 = 0;
t_27->f22 = t_23;
t_27->f23 = t_24;
t_27->f24 = 0;
t_27->f25 = 0;
t_27->f26 = INT64_C(0);
t_27->f27 = t_25;
t_27->f28 = t_26;
v9 = t_27;
tn_arr * t_28 = v9->f0;
v10 = t_28;
int64_t l_29 = v10->len; void *d_29 = (void *)v10->p;
int64_t l_30 = v6->len; void *d_30 = (void *)v6->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 25, 35, l_29) && tn_fits(INT64_C(0), 25, 35, l_30), 1), 1, 1.0)) {
for (v11 = 25; v11 < 35; v11++) {
int64_t t_31 = (int64_t)v11;
int64_t t_32 = ((int64_t *)d_30)[(int64_t)v11];
((int64_t *)d_29)[t_31] = t_32;
}
} else {
for (v11 = 25; v11 < 35; v11++) {
int64_t t_33 = (int64_t)v11;
int64_t t_34 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_30, 0)) tn_panic(1, 16592666792, t_34, l_30);
int64_t t_35 = ((int64_t *)d_30)[t_34];
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_29, 0)) tn_panic(1, 16592666792, t_33, l_29);
((int64_t *)d_29)[t_33] = t_35;
}

}

int64_t t_36 = (int64_t)11;
tn_arr * t_37 = v9->f8;
void * t_38 = f__float_at_fx_emitter(t_37, INT64_C(0));
int64_t t_39 = f_address_gpu(t_38);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666793, t_36, v10->len);
((int64_t *)v10->p)[t_36] = t_39;
int64_t t_40 = (int64_t)12;
tn_arr * t_41 = v9->f9;
void * t_42 = f__float_at_fx_emitter(t_41, INT64_C(0));
int64_t t_43 = f_address_gpu(t_42);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666794, t_40, v10->len);
((int64_t *)v10->p)[t_40] = t_43;
int64_t l_44 = v5->len; void *d_44 = (void *)v5->p;
tn_arr *r_45 = v9->f10; int64_t l_45 = r_45 ? r_45->len : 0; void *d_45 = r_45 ? r_45->p : 0;
int64_t t_46 = 1;
int64_t t_47 = INT64_C(0) - t_46;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 1, 10, l_45) && tn_fits(t_47, 1, 10, l_44), 1), 1, 1.0)) {
for (v12 = 1; v12 < 10; v12++) {
int64_t t_48 = (int64_t)v12;
float t_49 = ((float *)d_44)[((int64_t)v12 - (int64_t)1)];
((float *)d_45)[t_48] = t_49;
}
} else {
for (v12 = 1; v12 < 10; v12++) {
tn_arr * t_50 = v9->f10;
int64_t t_51 = (int64_t)v12;
int64_t t_52 = ((int64_t)v12 - (int64_t)1);
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_44, 0)) tn_panic(1, 16592666795, t_52, l_44);
float t_53 = ((float *)d_44)[t_52];
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 16592666795, t_51, t_50->len);
((float *)t_50->p)[t_51] = t_53;
}

}

int64_t l_54 = v3->len; void *d_54 = (void *)v3->p;
int64_t t_55 = 21;
int64_t t_56 = INT64_C(0) + t_55;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_56, 0, 4, l_54), 1), 1, 1.0)) {
for (v13 = 0; v13 < 4; v13++) {
tn_arr * t_57 = v9->f11;
int64_t t_58 = (int64_t)v13;
int64_t t_59 = ((int64_t *)d_54)[((int64_t)21 + (int64_t)v13)];
float t_60 = f_number_gpu(t_59);
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 16592666796, t_58, t_57->len);
((float *)t_57->p)[t_58] = t_60;
}
} else {
for (v13 = 0; v13 < 4; v13++) {
tn_arr * t_61 = v9->f11;
int64_t t_62 = (int64_t)v13;
int64_t t_63 = ((int64_t)21 + (int64_t)v13);
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_54, 0)) tn_panic(1, 16592666796, t_63, l_54);
int64_t t_64 = ((int64_t *)d_54)[t_63];
float t_65 = f_number_gpu(t_64);
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 16592666796, t_62, t_61->len);
((float *)t_61->p)[t_62] = t_65;
}

}

int64_t l_66 = v3->len; void *d_66 = (void *)v3->p;
int64_t t_67 = 25;
int64_t t_68 = INT64_C(0) + t_67;
int64_t t_69 = 28;
int64_t t_70 = INT64_C(0) + t_69;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_68, 0, 3, l_66) && tn_fits(t_70, 0, 3, l_66), 1), 1, 1.0)) {
for (v14 = 0; v14 < 3; v14++) {
tn_arr * t_71 = v9->f15;
int64_t t_72 = (int64_t)v14;
int64_t t_73 = ((int64_t *)d_66)[((int64_t)25 + (int64_t)v14)];
float t_74 = f_number_gpu(t_73);
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 16592666798, t_72, t_71->len);
((float *)t_71->p)[t_72] = t_74;
tn_arr * t_75 = v9->f16;
int64_t t_76 = (int64_t)v14;
int64_t t_77 = ((int64_t *)d_66)[((int64_t)28 + (int64_t)v14)];
float t_78 = f_number_gpu(t_77);
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)t_75->len, 0)) tn_panic(1, 16592666799, t_76, t_75->len);
((float *)t_75->p)[t_76] = t_78;
}
} else {
for (v14 = 0; v14 < 3; v14++) {
tn_arr * t_79 = v9->f15;
int64_t t_80 = (int64_t)v14;
int64_t t_81 = ((int64_t)25 + (int64_t)v14);
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_66, 0)) tn_panic(1, 16592666798, t_81, l_66);
int64_t t_82 = ((int64_t *)d_66)[t_81];
float t_83 = f_number_gpu(t_82);
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)t_79->len, 0)) tn_panic(1, 16592666798, t_80, t_79->len);
((float *)t_79->p)[t_80] = t_83;
tn_arr * t_84 = v9->f16;
int64_t t_85 = (int64_t)v14;
int64_t t_86 = ((int64_t)28 + (int64_t)v14);
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)l_66, 0)) tn_panic(1, 16592666799, t_86, l_66);
int64_t t_87 = ((int64_t *)d_66)[t_86];
float t_88 = f_number_gpu(t_87);
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)t_84->len, 0)) tn_panic(1, 16592666799, t_85, t_84->len);
((float *)t_84->p)[t_85] = t_88;
}

}

if (v8) {
int64_t t_89 = (int64_t)15;
int64_t t_90 = f__ask_fx_emitter(v9, 2, INT64_C(0), INT64_C(0));
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666802, t_89, v10->len);
((int64_t *)v10->p)[t_89] = t_90;
int64_t t_91 = (int64_t)16;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666803, t_91, v10->len);
((int64_t *)v10->p)[t_91] = INT64_C(1);
f__tell_flow_fx_emitter(v9);
}
int64_t t_92 = (int64_t)14;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666806, t_92, v10->len);
((int64_t *)v10->p)[t_92] = INT64_C(1);
int64_t t_93 = (int64_t)4;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666807, t_93, v4->len);
float t_94 = ((float *)v4->p)[t_93];
v15 = (t_94 != (0.0f));
uint8_t t_95 = (!v8);
if (!t_95) {
tn_arr * t_96 = v9->f11;
int64_t t_97 = (int64_t)0;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)t_96->len, 0)) tn_panic(1, 16592666808, t_97, t_96->len);
float t_98 = ((float *)t_96->p)[t_97];
tn_arr * t_99 = v9->f11;
int64_t t_100 = (int64_t)1;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)t_99->len, 0)) tn_panic(1, 16592666808, t_100, t_99->len);
float t_101 = ((float *)t_99->p)[t_100];
tn_arr * t_102 = v9->f11;
int64_t t_103 = (int64_t)2;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)t_102->len, 0)) tn_panic(1, 16592666808, t_103, t_102->len);
float t_104 = ((float *)t_102->p)[t_103];
uint8_t t_105 = f_is_distance(t_98, t_101, t_104);
t_95 = (!t_105);
}
uint8_t t_106 = t_95;
if (!t_106) {
uint8_t t_107 = f_is_look(v4);
t_106 = (!t_107);
}
uint8_t t_108 = t_106;
if (!t_108) {
int64_t t_109 = (int64_t)6;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666808, t_109, v3->len);
int64_t t_110 = ((int64_t *)v3->p)[t_109];
uint8_t t_111 = (t_110 != INT64_C(0));
if (t_111) {
uint8_t t_112 = v15;
if (!t_112) {
int64_t t_113 = (int64_t)7;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666808, t_113, v3->len);
int64_t t_114 = ((int64_t *)v3->p)[t_113];
t_112 = (t_114 != INT64_C(0));
}
t_111 = t_112;
}
t_108 = t_111;
}
if (t_108) {
int64_t t_115 = (int64_t)7;
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666809, t_115, v10->len);
((int64_t *)v10->p)[t_115] = INT64_C(1);
return v9;
}
int64_t t_116 = (int64_t)0;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666812, t_116, v3->len);
int64_t t_117 = ((int64_t *)v3->p)[t_116];
if (__builtin_expect((int32_t)t_117 != t_117, 0)) tn_panic(17, 16592666812, t_117, 4);
int64_t t_118 = (int64_t)1;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666812, t_118, v3->len);
int64_t t_119 = ((int64_t *)v3->p)[t_118];
int64_t t_120 = (int64_t)6;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666812, t_120, v3->len);
int64_t t_121 = ((int64_t *)v3->p)[t_120];
int64_t t_122 = (int64_t)8;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666812, t_122, v3->len);
int64_t t_123 = ((int64_t *)v3->p)[t_122];
int64_t t_124 = f_needs_of(t_119, v15, (t_121 != INT64_C(0)), (t_123 != INT64_C(0)));
int64_t t_125 = (int64_t)2;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666812, t_125, v3->len);
int64_t t_126 = ((int64_t *)v3->p)[t_125];
int32_t t_127 = f_choose_fx_backend(v0, ((int32_t)t_117), t_124, t_126);
v16 = t_127;
int64_t t_128 = (int64_t)9;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666813, t_128, v10->len);
((int64_t *)v10->p)[t_128] = ((int64_t)v16);
uint8_t t_129 = f_is_gpu(v16);
uint8_t t_130 = (!t_129);
if (t_130) {
int64_t t_131 = (int64_t)0;
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666814, t_131, v3->len);
int64_t t_132 = ((int64_t *)v3->p)[t_131];
t_130 = (t_132 != INT64_C(0));
}
uint8_t t_133 = t_130;
if (t_133) {
int64_t t_134 = (int64_t)3;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666814, t_134, v3->len);
int64_t t_135 = ((int64_t *)v3->p)[t_134];
t_133 = (t_135 == INT64_C(0));
}
if (t_133) {
int64_t t_136 = (int64_t)7;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666815, t_136, v10->len);
((int64_t *)v10->p)[t_136] = INT64_C(2);
return v9;
}
uint8_t t_137 = f_is_gpu(v16);
if (t_137) {
uint8_t t_138 = f__start_fx_emitter(v0, v9, v2, 0);
if (t_138) {
int64_t t_139 = (int64_t)1;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666820, t_139, v10->len);
((int64_t *)v10->p)[t_139] = INT64_C(1);
int64_t t_140 = (int64_t)7;
if (__builtin_expect((uint64_t)t_140 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666821, t_140, v10->len);
((int64_t *)v10->p)[t_140] = INT64_C(10);
return v9;
}
int64_t t_141 = (int64_t)3;
if (__builtin_expect((uint64_t)t_141 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666824, t_141, v3->len);
int64_t t_142 = ((int64_t *)v3->p)[t_141];
if ((t_142 == INT64_C(0))) {
int64_t t_143 = (int64_t)7;
if (__builtin_expect((uint64_t)t_143 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666825, t_143, v10->len);
((int64_t *)v10->p)[t_143] = INT64_C(3);
return v9;
}
}
int64_t t_144 = (int64_t)5;
if (__builtin_expect((uint64_t)t_144 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666829, t_144, v3->len);
int64_t t_145 = ((int64_t *)v3->p)[t_144];
uint8_t t_146 = (t_145 == INT64_C(0));
if (!t_146) {
int64_t t_147 = (int64_t)4;
if (__builtin_expect((uint64_t)t_147 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666829, t_147, v3->len);
int64_t t_148 = ((int64_t *)v3->p)[t_147];
t_146 = (t_148 == INT64_C(0));
}
if (t_146) {
uint8_t t_149 = f__start_fx_emitter(v0, v9, v2, 1);
if (t_149) {
int64_t t_150 = (int64_t)2;
if (__builtin_expect((uint64_t)t_150 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666831, t_150, v10->len);
((int64_t *)v10->p)[t_150] = INT64_C(1);
int64_t t_151 = (int64_t)7;
if (__builtin_expect((uint64_t)t_151 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666832, t_151, v10->len);
((int64_t *)v10->p)[t_151] = INT64_C(11);
} else {
int64_t t_152 = (int64_t)7;
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666833, t_152, v10->len);
((int64_t *)v10->p)[t_152] = INT64_C(4);
}
return v9;
}
int64_t t_153 = (int64_t)3;
int64_t t_154 = f__play_fx_emitter(v9);
if (__builtin_expect((uint64_t)t_153 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666836, t_153, v10->len);
((int64_t *)v10->p)[t_153] = t_154;
int64_t t_155 = (int64_t)0;
int64_t t_156 = (int64_t)3;
if (__builtin_expect((uint64_t)t_156 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666837, t_156, v10->len);
int64_t t_157 = ((int64_t *)v10->p)[t_156];
int64_t t_158 = f_yes_gpu((t_157 != INT64_C(0)));
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666837, t_155, v10->len);
((int64_t *)v10->p)[t_155] = t_158;
int64_t t_159 = (int64_t)7;
int64_t t_160;
int64_t t_161 = (int64_t)3;
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666838, t_161, v10->len);
int64_t t_162 = ((int64_t *)v10->p)[t_161];
uint8_t t_163 = (t_162 != INT64_C(0));
switch (t_163) {
case INT64_C(1):
{
t_160 = INT64_C(12);
break;
}
default: {
t_160 = INT64_C(5);
break;
}
}
if (__builtin_expect((uint64_t)t_159 >= (uint64_t)v10->len, 0)) tn_panic(1, 16592666838, t_159, v10->len);
((int64_t *)v10->p)[t_159] = t_160;
return v9;
}
static inline int64_t f__play_fx_emitter(S_fx_emitter_Emitter * v0) {
tn_arr * v1;
tn_arr * t_1 = v0->f15;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666843, t_2, t_1->len);
float t_3 = ((float *)t_1->p)[t_2];
tn_arr * t_4 = v0->f15;
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592666843, t_5, t_4->len);
float t_6 = ((float *)t_4->p)[t_5];
tn_arr * t_7 = v0->f15;
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592666843, t_8, t_7->len);
float t_9 = ((float *)t_7->p)[t_8];
tn_arr * t_10 = v0->f16;
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16592666843, t_11, t_10->len);
float t_12 = ((float *)t_10->p)[t_11];
tn_arr * t_13 = v0->f16;
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592666843, t_14, t_13->len);
float t_15 = ((float *)t_13->p)[t_14];
tn_arr * t_16 = v0->f16;
int64_t t_17 = (int64_t)2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16592666843, t_17, t_16->len);
float t_18 = ((float *)t_16->p)[t_17];
tn_arr * t_19 = tn_del_arr_new(0, 6, 4, 5166, 16592666843);
((float *)t_19->p)[0] = t_3;
((float *)t_19->p)[1] = t_6;
((float *)t_19->p)[2] = t_9;
((float *)t_19->p)[3] = t_12;
((float *)t_19->p)[4] = t_15;
((float *)t_19->p)[5] = t_18;
v1 = t_19;
void * t_20 = v0->f1;
void * t_21 = f__float_at_fx_emitter(v1, INT64_C(0));
int64_t t_22 = f_data_at(t_20, 3, INT64_C(0), INT64_C(0), t_21, INT64_C(24));
return t_22;
}
static inline uint8_t f__start_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, S_fx_emitter_EmitterKernels * v2, uint8_t v3) {
tn_arr * v4;
uint8_t v5;
int64_t v6;
S_particle_pool_Pool * v7;
int64_t v8;
tn_arr * t_1 = v1->f0;
v4 = t_1;
tn_arr * t_2 = v1->f10;
int64_t t_3 = (int64_t)9;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16592666850, t_3, t_2->len);
float t_4 = ((float *)t_2->p)[t_3];
v5 = (t_4 != (0.0f));
tn_arr * t_5 = v1->f2;
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16592666851, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
v6 = t_7;
int64_t t_8 = (int64_t)8;
int64_t t_9;
uint8_t t_10 = (v6 < INT64_C(1));
if (!t_10) {
t_10 = (v6 > INT64_C(65536));
}
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = INT64_C(1);
break;
}
default: {
int32_t t_12 = f_refusal_particle_pool(v0, v6, v5, v3);
t_9 = ((int64_t)t_12);
break;
}
}
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666852, t_8, v4->len);
((int64_t *)v4->p)[t_8] = t_9;
int64_t t_13 = (int64_t)8;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666853, t_13, v4->len);
int64_t t_14 = ((int64_t *)v4->p)[t_13];
if ((t_14 != INT64_C(0))) {
return 0;
}
if (__builtin_expect((int32_t)v6 != v6, 0)) tn_panic(17, 16592666855, v6, 4);
tn_arr * t_15 = v1->f7;
uint8_t t_16 = f_needs_names(t_15);
void * t_17 = v2->f0;
int32_t t_18;
uint8_t t_19 = v3;
switch (t_19) {
case INT64_C(1):
{
t_18 = 0;
break;
}
default: {
int32_t t_20 = v2->f3;
t_18 = t_20;
break;
}
}
int64_t t_21 = (int64_t)34;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666856, t_21, v4->len);
int64_t t_22 = ((int64_t *)v4->p)[t_21];
S_particle_pool_PoolWish * t_23 = tn_alloc(sizeof(S_particle_pool_PoolWish));
t_23->f0 = ((int32_t)v6);
t_23->f1 = v5;
t_23->f2 = v3;
t_23->f3 = t_16;
t_23->f4 = 1;
t_23->f5 = t_17;
t_23->f6 = t_18;
t_23->f7 = t_22;
void * t_24 = f_nothing_gpu();
S_particle_pool_Pool * t_25 = f_pool_particle_pool(v0, t_23, t_24, 0);
v7 = t_25;
tn_arr * t_26 = v7->f0;
int64_t t_27 = (int64_t)31;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16592666858, t_27, t_26->len);
int64_t t_28 = ((int64_t *)t_26->p)[t_27];
if ((t_28 == INT64_C(0))) {
int64_t t_29 = (int64_t)8;
tn_arr * t_30 = v7->f0;
int64_t t_31 = (int64_t)19;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16592666859, t_31, t_30->len);
int64_t t_32 = ((int64_t *)t_30->p)[t_31];
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666859, t_29, v4->len);
((int64_t *)v4->p)[t_29] = t_32;
return 0;
}
int64_t t_33 = f__ask_fx_emitter(v1, 0, INT64_C(0), INT64_C(0));
v8 = t_33;
if ((v8 == INT64_C(0))) {
f_close_particle_pool(v0, v7);
return 0;
}
tn_arr * t_34 = v1->f4;
void * t_35 = f__word_at_fx_emitter(t_34, INT64_C(0));
void * t_36 = f_pointer_gpu(v8);
f__bring_fx_emitter(t_35, t_36, (INT64_C(4) * INT64_C(8)));
uint8_t t_37 = (!v3);
if (t_37) {
tn_arr * t_38 = v1->f2;
int64_t t_39 = (int64_t)6;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16592666868, t_39, t_38->len);
int64_t t_40 = ((int64_t *)t_38->p)[t_39];
t_37 = (t_40 != INT64_C(0));
}
uint8_t t_41 = t_37;
if (t_41) {
tn_arr * t_42 = v1->f6;
void * t_43 = v2->f1;
int32_t t_44 = v2->f4;
int32_t t_45 = f_make_order(v0, t_42, v6, 1, t_43, t_44);
t_41 = (t_45 != 0);
}
if (t_41) {
f_close_particle_pool(v0, v7);
int64_t t_46 = f__ask_fx_emitter(v1, 1, INT64_C(0), INT64_C(0));
return 0;
}
uint8_t t_47 = (!v3);
if (t_47) {
tn_arr * t_48 = v1->f2;
int64_t t_49 = (int64_t)7;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 16592666874, t_49, t_48->len);
int64_t t_50 = ((int64_t *)t_48->p)[t_49];
t_47 = (t_50 != INT64_C(0));
}
uint8_t t_51 = t_47;
if (t_51) {
tn_arr * t_52 = v1->f5;
void * t_53 = v2->f2;
int32_t t_54 = v2->f5;
int32_t t_55 = f_make_order(v0, t_52, v6, 0, t_53, t_54);
t_51 = (t_55 != 0);
}
if (t_51) {
int64_t t_56 = (int64_t)27;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666874, t_56, v4->len);
int64_t t_57 = ((int64_t *)v4->p)[t_56];
((int64_t *)v4->p)[t_56] = (t_57 + INT64_C(1));
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_58 = tn_arr_new(1, 8, 16592666875);
#else
tn_arr * t_58 = tn_arr_new(1, 4, 16592666875);
#endif
((S_particle_pool_Pool * *)t_58->p)[0] = v7;
v1->f3 = t_58;
tn_arr * t_59 = v1->f12;
int64_t t_60 = (int64_t)0;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_59->len, 0)) tn_panic(1, 16592666876, t_60, t_59->len);
int64_t t_61 = ((S_gpu_particles_GpuBirths *)t_59->p)[t_60].f7;
if (__builtin_expect((int32_t)t_61 != t_61, 0)) tn_panic(17, 16592666876, t_61, 4);
tn_arr * t_62 = tn_arr_fill(((int32_t)t_61), (S_gpu_particles_GpuBorn[]){ ((S_gpu_particles_GpuBorn){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f), .f3 = (0.0f), .f4 = (0.0f), .f5 = (0.0f) }) }, sizeof(S_gpu_particles_GpuBorn), 16592666876);
v1->f14 = t_62;
if (v5) {
tn_arr * t_63 = tn_del_arr_fill((512 * 3), &(float){ (0.0f) }, 4, 5166, 16592666878);
v1->f22 = t_63;
tn_arr * t_64 = tn_del_arr_fill(512, &(int64_t){ INT64_C(0) }, 8, 5167, 16592666879);
v1->f23 = t_64;
uint8_t t_65 = (!v3);
if (t_65) {
t_65 = (v6 <= INT64_C(4096));
}
if (t_65) {
if (__builtin_expect((int32_t)v6 != v6, 0)) tn_panic(17, 16592666881, v6, 4);
tn_arr * t_66 = tn_arr_fill(((int32_t)v6), &(uint32_t){ INT64_C(0) }, 4, 16592666881);
v1->f27 = t_66;
if (__builtin_expect((int32_t)v6 != v6, 0)) tn_panic(17, 16592666882, v6, 4);
int32_t t_67; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v6), 4, &t_67), 0)) tn_panic(217, 16592666882, 0, 0);
tn_arr * t_68 = tn_arr_fill(t_67, &(uint32_t){ INT64_C(0) }, 4, 16592666882);
v1->f28 = t_68;
}
}
int64_t t_69 = (int64_t)10;
tn_arr * t_70 = v7->f0;
void * t_71 = f__long_at_fx_emitter(t_70, INT64_C(0));
int64_t t_72 = f_address_gpu(t_71);
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666885, t_69, v4->len);
((int64_t *)v4->p)[t_69] = t_72;
int64_t t_73 = (int64_t)0;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666886, t_73, v4->len);
((int64_t *)v4->p)[t_73] = INT64_C(1);
int64_t t_74 = (int64_t)17;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666887, t_74, v4->len);
((int64_t *)v4->p)[t_74] = INT64_C(1);
int64_t t_75 = (int64_t)18;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666888, t_75, v4->len);
((int64_t *)v4->p)[t_75] = INT64_C(1);
tn_arr * t_76 = v1->f7;
int64_t t_77 = (int64_t)5;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)t_76->len, 0)) tn_panic(1, 16592666889, t_77, t_76->len);
float t_78 = ((float *)t_76->p)[t_77];
if ((t_78 == (0.0f))) {
int64_t t_79 = (int64_t)13;
int64_t t_80 = f__ask_fx_emitter(v1, 2, INT64_C(1), INT64_C(0));
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666889, t_79, v4->len);
((int64_t *)v4->p)[t_79] = t_80;
}
return 1;
}
static inline uint8_t f__holds_fx_emitter(S_fx_emitter_Emitter * v0) {
tn_arr * t_1 = v0->f3;
int32_t t_2 = t_1->len;
uint8_t t_3 = (t_2 > 0);
if (t_3) {
tn_arr * t_4 = v0->f3;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592666893, t_5, t_4->len);
S_particle_pool_Pool * t_6 = ((S_particle_pool_Pool * *)t_4->p)[t_5];
tn_arr * t_7 = t_6->f0;
int64_t t_8 = (int64_t)31;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592666893, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
t_3 = (t_9 != INT64_C(0));
}
return t_3;
}
static inline uint8_t f__has_slots(S_fx_emitter_Emitter * v0) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666896, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (t_4) {
tn_arr * t_5 = v0->f0;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16592666896, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
uint8_t t_8 = (t_7 != INT64_C(0));
if (!t_8) {
tn_arr * t_9 = v0->f0;
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16592666896, t_10, t_9->len);
int64_t t_11 = ((int64_t *)t_9->p)[t_10];
t_8 = (t_11 != INT64_C(0));
}
t_4 = t_8;
}
uint8_t t_12 = t_4;
if (t_12) {
uint8_t t_13 = f__holds_fx_emitter(v0);
t_12 = t_13;
}
return t_12;
}
static inline uint8_t f__halt(S_fx_emitter_Emitter * v0, int32_t v1) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)7;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666899, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = ((int64_t)v1);
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16592666900, t_4, t_3->len);
((int64_t *)t_3->p)[t_4] = INT64_C(1);
return 0;
}
static inline uint8_t f__turn_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, int32_t v2) {
tn_arr * v3;
int64_t v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v1->f0;
v3 = t_2;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666908, t_3, v3->len);
int64_t t_4 = ((int64_t *)v3->p)[t_3];
uint8_t t_5 = (t_4 == INT64_C(0));
if (!t_5) {
tn_arr * t_6 = v1->f2;
int64_t t_7 = (int64_t)3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16592666908, t_7, t_6->len);
int64_t t_8 = ((int64_t *)t_6->p)[t_7];
t_5 = (t_8 == INT64_C(0));
}
uint8_t t_9 = t_5;
if (!t_9) {
tn_arr * t_10 = v1->f2;
int64_t t_11 = (int64_t)4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16592666908, t_11, t_10->len);
int64_t t_12 = ((int64_t *)t_10->p)[t_11];
t_9 = (t_12 == INT64_C(0));
}
if (t_9) {
uint8_t t_13 = 0;
tn_release(mark); tn_del_out(dr_1); return t_13;
}
int64_t t_14 = f__play_fx_emitter(v1);
v4 = t_14;
if ((v4 == INT64_C(0))) {
uint8_t t_15 = 0;
tn_release(mark); tn_del_out(dr_1); return t_15;
}
f__forget_hits(v0, v1);
int64_t t_16 = (int64_t)5;
uint8_t t_17 = f__holds_fx_emitter(v1);
int64_t t_18 = f_yes_gpu(t_17);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666912, t_16, v3->len);
((int64_t *)v3->p)[t_16] = t_18;
int64_t t_19 = (int64_t)6;
int64_t t_20;
int64_t t_21 = (int64_t)18;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666913, t_21, v3->len);
int64_t t_22 = ((int64_t *)v3->p)[t_21];
uint8_t t_23 = (t_22 != INT64_C(0));
switch (t_23) {
case INT64_C(1):
{
int64_t t_24 = f_frame_gpu(v0);
t_20 = t_24;
break;
}
default: {
t_20 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666913, t_19, v3->len);
((int64_t *)v3->p)[t_19] = t_20;
int64_t t_25 = (int64_t)1;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666914, t_25, v3->len);
((int64_t *)v3->p)[t_25] = INT64_C(0);
int64_t t_26 = (int64_t)13;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666915, t_26, v3->len);
((int64_t *)v3->p)[t_26] = INT64_C(0);
int64_t t_27 = (int64_t)14;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666916, t_27, v3->len);
((int64_t *)v3->p)[t_27] = INT64_C(1);
tn_arr *r_28 = v1->f8; int64_t l_28 = r_28 ? r_28->len : 0; void *d_28 = r_28 ? r_28->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 5, l_28), 1), 1, 1.0)) {
for (v5 = 0; v5 < 5; v5++) {
int64_t t_29 = (int64_t)v5;
((float *)d_28)[t_29] = (1.0f);
}
} else {
for (v5 = 0; v5 < 5; v5++) {
tn_arr * t_30 = v1->f8;
int64_t t_31 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16592666917, t_31, t_30->len);
((float *)t_30->p)[t_31] = (1.0f);
}

}

int64_t t_32 = (int64_t)15;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666918, t_32, v3->len);
((int64_t *)v3->p)[t_32] = INT64_C(0);
int64_t t_33 = (int64_t)16;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666919, t_33, v3->len);
((int64_t *)v3->p)[t_33] = INT64_C(1);
int64_t t_34 = (int64_t)3;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666920, t_34, v3->len);
((int64_t *)v3->p)[t_34] = v4;
int64_t t_35 = (int64_t)4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666921, t_35, v3->len);
((int64_t *)v3->p)[t_35] = INT64_C(0);
int64_t t_36 = (int64_t)28;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666922, t_36, v3->len);
int64_t t_37 = ((int64_t *)v3->p)[t_36];
((int64_t *)v3->p)[t_36] = (t_37 + INT64_C(1));
int64_t t_38 = (int64_t)7;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666923, t_38, v3->len);
((int64_t *)v3->p)[t_38] = ((int64_t)v2);
uint8_t t_39 = 1;
tn_release(mark); tn_del_out(dr_1); return t_39;
}
static inline S_vectors_Vec f__vec_fx_emitter(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16592666927, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 16592666927, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16592666927, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 16592666927, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16592666927, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
S_vectors_Vec t_9 = f_vec_vectors(t_2, t_5, t_8);
return t_9;
}
static inline int64_t f__emit_fx_emitter(S_fx_emitter_Emitter * v0, S_vec4 v1, S_vec4 v2) {
int64_t v3;
tn_arr * t_1 = v0->f3;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666930, t_2, t_1->len);
S_particle_pool_Pool * t_3 = ((S_particle_pool_Pool * *)t_1->p)[t_2];
int64_t t_4 = f_emit_particle_pool(t_3, v1, v2);
v3 = t_4;
tn_arr * t_5 = v0->f0;
int64_t t_6 = (int64_t)34;
tn_arr * t_7 = v0->f3;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592666931, t_8, t_7->len);
S_particle_pool_Pool * t_9 = ((S_particle_pool_Pool * *)t_7->p)[t_8];
tn_arr * t_10 = t_9->f0;
int64_t t_11 = (int64_t)22;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16592666931, t_11, t_10->len);
int64_t t_12 = ((int64_t *)t_10->p)[t_11];
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16592666931, t_6, t_5->len);
((int64_t *)t_5->p)[t_6] = t_12;
return v3;
}
static inline uint8_t f_update_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, float v2, int32_t v3) {
tn_arr * v4;
uint8_t v5;
S_particle_pool_Pool * v6;
int32_t v7;
int32_t v8;
uint8_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v1->f0;
v4 = t_1;
uint8_t t_2 = f__has_slots(v1);
uint8_t t_3 = (!t_2);
if (!t_3) {
int64_t t_4 = (int64_t)4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666938, t_4, v4->len);
int64_t t_5 = ((int64_t *)v4->p)[t_4];
t_3 = (t_5 != INT64_C(0));
}
if (t_3) {
return 0;
}
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666939, t_6, v4->len);
int64_t t_7 = ((int64_t *)v4->p)[t_6];
v5 = (t_7 != INT64_C(0));
uint8_t t_8 = (!v5);
if (t_8) {
uint8_t t_9 = f_healthy_gpu(v0);
t_8 = (!t_9);
}
if (t_8) {
uint8_t t_10 = f__turn_fx_emitter(v0, v1, 30);
uint8_t t_11 = t_10;
if (!t_11) {
uint8_t t_12 = f__halt(v1, 20);
t_11 = t_12;
}
return t_11;
}
tn_arr * t_13 = v1->f2;
int64_t t_14 = (int64_t)9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592666941, t_14, t_13->len);
int64_t t_15 = ((int64_t *)t_13->p)[t_14];
uint8_t t_16 = (t_15 != INT64_C(0));
if (t_16) {
t_16 = ((uint8_t)tn_lt_f32((0.0f), v2));
}
uint8_t t_17 = t_16;
if (t_17) {
tn_arr * t_18 = v1->f2;
int64_t t_19 = (int64_t)10;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16592666941, t_19, t_18->len);
int64_t t_20 = ((int64_t *)t_18->p)[t_19];
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 16592666941, t_20, 4);
int32_t t_21 = ((int32_t)t_20);
int32_t t_22 = v3 < t_21 ? v3 : t_21;
float t_23 = f_quality_share(t_22);
tn_arr * t_24 = v1->f18;
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16592666941, t_25, t_24->len);
float t_26 = ((float *)t_24->p)[t_25];
tn_arr * t_27 = v1->f18;
int64_t t_28 = (int64_t)1;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16592666941, t_28, t_27->len);
float t_29 = ((float *)t_27->p)[t_28];
tn_ks = ks; tn_ksd = 0;
uint8_t t_30 = f__bear_fx_emitter(v1, v2, ((t_23 * t_26) * t_29));
t_17 = (!t_30);
}
if (t_17) {
int64_t t_31 = (int64_t)7;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666942, t_31, v4->len);
((int64_t *)v4->p)[t_31] = INT64_C(21);
return 0;
}
tn_arr * t_32 = v1->f3;
int64_t t_33 = (int64_t)0;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16592666945, t_33, t_32->len);
S_particle_pool_Pool * t_34 = ((S_particle_pool_Pool * *)t_32->p)[t_33];
v6 = t_34;
tn_arr *r_35 = v6->f18; int64_t l_35 = r_35 ? r_35->len : 0; void *d_35 = r_35 ? r_35->p : 0;
tn_arr *r_36 = v1->f10; int64_t l_36 = r_36 ? r_36->len : 0; void *d_36 = r_36 ? r_36->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 10, l_35) && tn_fits(INT64_C(0), 0, 10, l_36), 1), 1, 1.0)) {
for (v7 = 0; v7 < 10; v7++) {
int64_t t_37 = (int64_t)v7;
float t_38 = ((float *)d_36)[(int64_t)v7];
((float *)d_35)[t_37] = t_38;
}
} else {
for (v7 = 0; v7 < 10; v7++) {
tn_arr * t_39 = v6->f18;
int64_t t_40 = (int64_t)v7;
tn_arr * t_41 = v1->f10;
int64_t t_42 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16592666946, t_42, t_41->len);
float t_43 = ((float *)t_41->p)[t_42];
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16592666946, t_40, t_39->len);
((float *)t_39->p)[t_40] = t_43;
}

}

tn_arr * t_44 = v6->f18;
int64_t t_45 = (int64_t)0;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_44->len, 0)) tn_panic(1, 16592666947, t_45, t_44->len);
((float *)t_44->p)[t_45] = v2;
int64_t t_46 = 1;
int64_t t_47 = INT64_C(0) + t_46;
tn_arr *r_48 = v6->f18; int64_t l_48 = r_48 ? r_48->len : 0; void *d_48 = r_48 ? r_48->p : 0;
tn_arr *r_49 = v1->f17; int64_t l_49 = r_49 ? r_49->len : 0; void *d_49 = r_49 ? r_49->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_47, 0, 3, l_48) && tn_fits(INT64_C(0), 0, 3, l_49), 1), 1, 1.0)) {
for (v8 = 0; v8 < 3; v8++) {
int64_t t_50 = ((int64_t)1 + (int64_t)v8);
float t_51 = ((float *)d_48)[t_50];
float t_52 = ((float *)d_49)[(int64_t)v8];
((float *)d_48)[t_50] = (t_51 + t_52);
}
} else {
for (v8 = 0; v8 < 3; v8++) {
tn_arr * t_53 = v6->f18;
int64_t t_54 = ((int64_t)1 + (int64_t)v8);
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16592666948, t_54, t_53->len);
float t_55 = ((float *)t_53->p)[t_54];
tn_arr * t_56 = v1->f17;
int64_t t_57 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)t_56->len, 0)) tn_panic(1, 16592666948, t_57, t_56->len);
float t_58 = ((float *)t_56->p)[t_57];
((float *)t_53->p)[t_54] = (t_55 + t_58);
}

}

tn_arr * t_59 = v1->f7;
int64_t t_60 = (int64_t)4;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_59->len, 0)) tn_panic(1, 16592666949, t_60, t_59->len);
float t_61 = ((float *)t_59->p)[t_60];
v9 = (t_61 != (0.0f));
if (v5) {
uint8_t t_62 = (!v9);
if (t_62) {
uint8_t t_63 = v1->f21;
t_62 = t_63;
}
if (t_62) {
tn_arr * t_64 = v1->f20;
tn_ks = ks; tn_ksd = 0;
f__look_from(v6, t_64);
}
uint8_t t_65 = f_step_slots(v0, v6);
if ((!t_65)) {
uint8_t t_66 = f__halt(v1, 22);
return t_66;
}
tn_arr * t_67 = v1->f10;
int64_t t_68 = (int64_t)9;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_67->len, 0)) tn_panic(1, 16592666953, t_68, t_67->len);
float t_69 = ((float *)t_67->p)[t_68];
if ((t_69 != (0.0f))) {
f__ask_hits(v0, v1);
}
return 1;
}
uint8_t t_70 = f_step_slots(v0, v6);
if ((!t_70)) {
uint8_t t_71 = f__turn_fx_emitter(v0, v1, 32);
uint8_t t_72 = t_71;
if (!t_72) {
uint8_t t_73 = f__halt(v1, 24);
t_72 = t_73;
}
return t_72;
}
tn_arr * t_74 = v1->f2;
int64_t t_75 = (int64_t)6;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_74->len, 0)) tn_panic(1, 16592666958, t_75, t_74->len);
int64_t t_76 = ((int64_t *)t_74->p)[t_75];
uint8_t t_77 = (t_76 != INT64_C(0));
if (t_77) {
uint8_t t_78 = v1->f19;
t_77 = t_78;
}
uint8_t t_79 = t_77;
if (t_79) {
tn_arr * t_80 = v6->f0;
int64_t t_81 = (int64_t)20;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_80->len, 0)) tn_panic(1, 16592666958, t_81, t_80->len);
int64_t t_82 = ((int64_t *)t_80->p)[t_81];
t_79 = (t_82 > INT64_C(1));
}
if (t_79) {
uint8_t t_83 = v1->f21;
uint8_t t_84 = (!t_83);
if (!t_84) {
tn_arr * t_85 = v1->f6;
int64_t t_86 = (int64_t)2;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 16592666959, t_86, t_85->len);
int64_t t_87 = ((int64_t *)t_85->p)[t_86];
t_84 = (t_87 == INT64_C(0));
}
uint8_t t_88 = t_84;
if (!t_88) {
tn_arr * t_89 = v1->f6;
tn_arr * t_90 = v6->f0;
tn_arr * t_91 = v1->f20;
S_vectors_Vec t_92 = f__vec_fx_emitter(t_91, 0);
tn_arr * t_93 = v1->f20;
S_vectors_Vec t_94 = f__vec_fx_emitter(t_93, 3);
int32_t t_95 = f_sort_far_particle_draw(v0, t_89, t_90, t_92, t_94);
t_88 = (t_95 != 0);
}
if (t_88) {
uint8_t t_96 = f__turn_fx_emitter(v0, v1, 31);
uint8_t t_97 = t_96;
if (!t_97) {
uint8_t t_98 = f__halt(v1, 23);
t_97 = t_98;
}
return t_97;
}
int64_t t_99 = (int64_t)25;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666962, t_99, v4->len);
int64_t t_100 = ((int64_t *)v4->p)[t_99];
((int64_t *)v4->p)[t_99] = (t_100 + INT64_C(1));
}
tn_arr * t_101 = v1->f5;
int64_t t_102 = (int64_t)2;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)t_101->len, 0)) tn_panic(1, 16592666964, t_102, t_101->len);
int64_t t_103 = ((int64_t *)t_101->p)[t_102];
uint8_t t_104 = (t_103 != INT64_C(0));
if (t_104) {
uint8_t t_105 = v1->f19;
t_104 = t_105;
}
uint8_t t_106 = t_104;
if (t_106) {
tn_arr * t_107 = v6->f0;
int64_t t_108 = (int64_t)20;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)t_107->len, 0)) tn_panic(1, 16592666964, t_108, t_107->len);
int64_t t_109 = ((int64_t *)t_107->p)[t_108];
t_106 = (t_109 > INT64_C(0));
}
if (t_106) {
tn_arr * t_110 = v1->f5;
tn_arr * t_111 = v6->f0;
int32_t t_112 = f_pack_particle_draw(v0, t_110, t_111);
if ((t_112 == 0)) {
int64_t t_113 = (int64_t)26;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666965, t_113, v4->len);
int64_t t_114 = ((int64_t *)v4->p)[t_113];
((int64_t *)v4->p)[t_113] = (t_114 + INT64_C(1));
} else {
int64_t t_115 = (int64_t)27;
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592666965, t_115, v4->len);
int64_t t_116 = ((int64_t *)v4->p)[t_115];
((int64_t *)v4->p)[t_115] = (t_116 + INT64_C(1));
}
}
tn_arr * t_117 = v1->f10;
int64_t t_118 = (int64_t)9;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)t_117->len, 0)) tn_panic(1, 16592666967, t_118, t_117->len);
float t_119 = ((float *)t_117->p)[t_118];
if ((t_119 != (0.0f))) {
f__ask_hits(v0, v1);
}
return 1;
}
static void f__look_from(S_particle_pool_Pool * v0, tn_arr * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vectors_Vec t_1 = f__vec_fx_emitter(v1, 0);
v0->f20 = t_1;
S_vectors_Vec t_2 = f__vec_fx_emitter(v1, 3);
v0->f21 = t_2;
}
static inline uint8_t f__bear_fx_emitter(S_fx_emitter_Emitter * v0, float v1, float v2) {
tn_arr * v3;
int32_t v4;
int64_t v5;
float v6;
int32_t v7;
S_gpu_particles_GpuBorn v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v3 = t_1;
tn_arr * t_2 = v0->f12;
tn_arr * t_3 = v0->f13;
tn_arr * t_4 = v0->f15;
S_vectors_Vec t_5 = f__vec_fx_emitter(t_4, 0);
tn_arr * t_6 = v0->f16;
S_vectors_Vec t_7 = f__vec_fx_emitter(t_6, 0);
tn_arr * t_8 = v0->f14;
tn_ks = ks; tn_ksd = 0;
int32_t t_9 = f_births(t_2, t_3, v1, t_5, t_7, v2, t_8);
v4 = t_9;
if ((v4 < 0)) {
return 0;
}
tn_arr * t_10 = v0->f13;
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16592666980, t_11, t_10->len);
double t_12 = ((S_gpu_particles_GpuBirthRun *)t_10->p)[t_11].f2;
int64_t t_13 = tn_f2i(t_12);
v5 = t_13;
int64_t t_14 = (int64_t)22;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666981, t_14, v3->len);
int64_t t_15 = ((int64_t *)v3->p)[t_14];
((int64_t *)v3->p)[t_14] = (t_15 + v5);
int64_t t_16 = (int64_t)24;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 16592666982, t_16, v3->len);
int64_t t_17 = ((int64_t *)v3->p)[t_16];
((int64_t *)v3->p)[t_16] = (t_17 + (v5 - ((int64_t)v4)));
tn_arr * t_18 = v0->f12;
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16592666983, t_19, t_18->len);
float t_20 = ((S_gpu_particles_GpuBirths *)t_18->p)[t_19].f3;
v6 = t_20;
int32_t t_21 = v4;
int64_t l_22 = v3->len; void *d_22 = (void *)v3->p;
{
for (v7 = 0; v7 < t_21; v7++) {
tn_arr * t_23 = v0->f14;
int64_t t_24 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16592666985, t_24, t_23->len);
S_gpu_particles_GpuBorn t_25 = ((S_gpu_particles_GpuBorn *)t_23->p)[t_24];
v8 = t_25;
float t_26 = v8.f0;
float t_27 = v8.f1;
float t_28 = v8.f2;
S_vec4 t_29 = f_shader_new_vec4_float_float_float_float(t_26, t_27, t_28, (0.0f));
float t_30 = v8.f3;
float t_31 = v8.f4;
float t_32 = v8.f5;
S_vec4 t_33 = f_shader_new_vec4_float_float_float_float(t_30, t_31, t_32, v6);
int64_t t_34 = f__emit_fx_emitter(v0, t_29, t_33);
if ((t_34 != INT64_C(0))) {
int64_t t_35 = (int64_t)23;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_22, 0)) tn_panic(1, 16592666986, t_35, l_22);
int64_t t_36 = ((int64_t *)d_22)[t_35];
((int64_t *)d_22)[t_35] = (t_36 + INT64_C(1));
} else {
int64_t t_37 = (int64_t)24;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_22, 0)) tn_panic(1, 16592666986, t_37, l_22);
int64_t t_38 = ((int64_t *)d_22)[t_37];
((int64_t *)d_22)[t_37] = (t_38 + INT64_C(1));
}
}

}

return 1;
}
static inline uint8_t f_see_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, tn_arr * v2) {
S_vectors_Vec v3;
uint8_t v4;
S_particle_pool_Pool * v5;
uint8_t v6;
float v7;
S_vectors_Vec v8;
int32_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f__has_slots(v1);
uint8_t t_2 = (!t_1);
if (!t_2) {
tn_arr * t_3 = v1->f0;
int64_t t_4 = (int64_t)4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16592666993, t_4, t_3->len);
int64_t t_5 = ((int64_t *)t_3->p)[t_4];
t_2 = (t_5 != INT64_C(0));
}
if (t_2) {
return 1;
}
S_vectors_Vec t_6 = f__vec_fx_emitter(v2, 3);
v3 = t_6;
S_vectors_Vec t_7 = f__vec_fx_emitter(v2, 0);
uint8_t t_8 = f_is_finite_fx_backend(t_7);
uint8_t t_9 = (!t_8);
if (!t_9) {
uint8_t t_10 = f_is_finite_fx_backend(v3);
t_9 = (!t_10);
}
uint8_t t_11 = t_9;
if (!t_11) {
uint8_t t_12 = f_can_update_shared(v0);
t_11 = (!t_12);
}
if (t_11) {
return 0;
}
S_vectors_Vec t_13 = f__vec_fx_emitter(v2, 0);
f_go_to(v1, t_13);
tn_arr * t_14 = v1->f0;
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16592666997, t_15, t_14->len);
int64_t t_16 = ((int64_t *)t_14->p)[t_15];
v4 = (t_16 != INT64_C(0));
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16592666998, t_18, t_17->len);
S_particle_pool_Pool * t_19 = ((S_particle_pool_Pool * *)t_17->p)[t_18];
v5 = t_19;
tn_arr * t_20 = v1->f7;
int64_t t_21 = (int64_t)4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16592666999, t_21, t_20->len);
float t_22 = ((float *)t_20->p)[t_21];
v6 = (t_22 != (0.0f));
uint8_t t_23 = v1->f19;
uint8_t t_24 = (!t_23);
if (!t_24) {
uint8_t t_25;
uint8_t t_26 = v4;
switch (t_26) {
case INT64_C(1):
{
t_25 = v6;
break;
}
default: {
tn_arr * t_27 = v1->f2;
int64_t t_28 = (int64_t)6;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16592667000, t_28, t_27->len);
int64_t t_29 = ((int64_t *)t_27->p)[t_28];
uint8_t t_30 = (t_29 == INT64_C(0));
if (!t_30) {
tn_arr * t_31 = v5->f0;
int64_t t_32 = (int64_t)20;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16592667000, t_32, t_31->len);
int64_t t_33 = ((int64_t *)t_31->p)[t_32];
t_30 = (t_33 <= INT64_C(1));
}
t_25 = t_30;
break;
}
}
t_24 = t_25;
}
if (t_24) {
return 1;
}
float t_34 = f_dot_vectors(v3, v3);
float t_35 = sqrtf(t_34);
v7 = t_35;
uint8_t t_36 = (v7 > (1e-6f));
if (t_36) {
t_36 = ((v7 - v7) == (0.0f));
}
if ((!t_36)) {
return 0;
}
S_vectors_Vec t_37 = f___vectors_n_2(v3, ((1.0f) / v7));
v8 = t_37;
int64_t l_38 = v2->len; void *d_38 = (void *)v2->p;
tn_arr *r_39 = v1->f20; int64_t l_39 = r_39 ? r_39->len : 0; void *d_39 = r_39 ? r_39->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 3, l_39) && tn_fits(INT64_C(0), 0, 3, l_38), 1), 1, 1.0)) {
for (v9 = 0; v9 < 3; v9++) {
int64_t t_40 = (int64_t)v9;
float t_41 = ((float *)d_38)[(int64_t)v9];
((float *)d_39)[t_40] = t_41;
}
} else {
for (v9 = 0; v9 < 3; v9++) {
tn_arr * t_42 = v1->f20;
int64_t t_43 = (int64_t)v9;
int64_t t_44 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_38, 0)) tn_panic(1, 16592667004, t_44, l_38);
float t_45 = ((float *)d_38)[t_44];
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16592667004, t_43, t_42->len);
((float *)t_42->p)[t_43] = t_45;
}

}

tn_arr * t_46 = v1->f20;
int64_t t_47 = (int64_t)3;
float t_48 = v8.f0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 16592667005, t_47, t_46->len);
((float *)t_46->p)[t_47] = t_48;
tn_arr * t_49 = v1->f20;
int64_t t_50 = (int64_t)4;
float t_51 = v8.f1;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)t_49->len, 0)) tn_panic(1, 16592667006, t_50, t_49->len);
((float *)t_49->p)[t_50] = t_51;
tn_arr * t_52 = v1->f20;
int64_t t_53 = (int64_t)5;
float t_54 = v8.f2;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 16592667007, t_53, t_52->len);
((float *)t_52->p)[t_53] = t_54;
v1->f21 = 1;
if (v4) {
tn_arr * t_55 = v1->f20;
tn_ks = ks; tn_ksd = 0;
f__look_from(v5, t_55);
uint8_t t_56 = f_pack_particle_pool(v0, v5);
return t_56;
}
tn_arr * t_57 = v1->f6;
int64_t t_58 = (int64_t)2;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 16592667013, t_58, t_57->len);
int64_t t_59 = ((int64_t *)t_57->p)[t_58];
uint8_t t_60 = (t_59 == INT64_C(0));
if (!t_60) {
tn_arr * t_61 = v1->f6;
tn_arr * t_62 = v5->f0;
tn_arr * t_63 = v1->f20;
S_vectors_Vec t_64 = f__vec_fx_emitter(t_63, 0);
int32_t t_65 = f_sort_far_particle_draw(v0, t_61, t_62, t_64, v8);
t_60 = (t_65 != 0);
}
if (t_60) {
uint8_t t_66 = f__turn_fx_emitter(v0, v1, 33);
uint8_t t_67 = t_66;
if (!t_67) {
uint8_t t_68 = f__halt(v1, 25);
t_67 = t_68;
}
return t_67;
}
tn_arr * t_69 = v1->f0;
int64_t t_70 = (int64_t)25;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)t_69->len, 0)) tn_panic(1, 16592667014, t_70, t_69->len);
int64_t t_71 = ((int64_t *)t_69->p)[t_70];
((int64_t *)t_69->p)[t_70] = (t_71 + INT64_C(1));
return 1;
}
static void f_go_to(S_fx_emitter_Emitter * v0, S_vectors_Vec v1) {
float v2;
uint8_t v3;
tn_arr * t_1 = v0->f15;
S_vectors_Vec t_2 = f__vec_fx_emitter(t_1, 0);
float t_3 = f_distance_fx_backend(v1, t_2);
v2 = t_3;
tn_arr * t_4 = v0->f11;
int64_t t_5 = (int64_t)3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592667021, t_5, t_4->len);
float t_6 = ((float *)t_4->p)[t_5];
v3 = (t_6 != (0.0f));
tn_arr * t_7 = v0->f18;
int64_t t_8 = (int64_t)0;
tn_arr * t_9 = v0->f11;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16592667022, t_10, t_9->len);
float t_11 = ((float *)t_9->p)[t_10];
tn_arr * t_12 = v0->f11;
int64_t t_13 = (int64_t)1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16592667022, t_13, t_12->len);
float t_14 = ((float *)t_12->p)[t_13];
tn_arr * t_15 = v0->f11;
int64_t t_16 = (int64_t)2;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16592667022, t_16, t_15->len);
float t_17 = ((float *)t_15->p)[t_16];
float t_18 = f_share_at_emitter_files(t_11, t_14, t_17, v3, v2);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667022, t_8, t_7->len);
((float *)t_7->p)[t_8] = t_18;
tn_arr * t_19 = v0->f11;
int64_t t_20 = (int64_t)1;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16592667023, t_20, t_19->len);
float t_21 = ((float *)t_19->p)[t_20];
uint8_t t_22 = (t_21 == (0.0f));
if (!t_22) {
t_22 = (!v3);
}
uint8_t t_23 = t_22;
if (!t_23) {
tn_arr * t_24 = v0->f11;
int64_t t_25 = (int64_t)1;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16592667023, t_25, t_24->len);
float t_26 = ((float *)t_24->p)[t_25];
t_23 = (v2 <= t_26);
}
v0->f19 = t_23;
}
static inline uint8_t f_show_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, tn_arr * v2) {
S_particle_pool_Pool * v3;
uint8_t v4;
tn_arr * v5;
tn_arr * v6;
uint8_t t_1 = f__has_slots(v1);
uint8_t t_2 = (!t_1);
if (!t_2) {
tn_arr * t_3 = v1->f0;
int64_t t_4 = (int64_t)4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16592667028, t_4, t_3->len);
int64_t t_5 = ((int64_t *)t_3->p)[t_4];
t_2 = (t_5 != INT64_C(0));
}
if (t_2) {
return 0;
}
tn_arr * t_6 = v1->f3;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16592667029, t_7, t_6->len);
S_particle_pool_Pool * t_8 = ((S_particle_pool_Pool * *)t_6->p)[t_7];
v3 = t_8;
uint8_t t_9 = v1->f19;
uint8_t t_10 = (!t_9);
if (!t_10) {
tn_arr * t_11 = v3->f0;
int64_t t_12 = (int64_t)20;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16592667030, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
t_10 = (t_13 == INT64_C(0));
}
if (t_10) {
return 1;
}
tn_arr * t_14 = v1->f0;
int64_t t_15 = (int64_t)13;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16592667031, t_15, t_14->len);
int64_t t_16 = ((int64_t *)t_14->p)[t_15];
v4 = (t_16 != INT64_C(0));
tn_arr * t_17;
uint8_t t_18 = v4;
switch (t_18) {
case INT64_C(1):
{
tn_arr * t_19 = v1->f7;
tn_arr * t_20 = v1->f8;
tn_arr * t_21 = f_tinted(t_19, t_20);
t_17 = t_21;
break;
}
default: {
tn_arr * t_22 = v1->f7;
t_17 = t_22;
break;
}
}
v5 = t_17;
int32_t t_23 = v5->len;
uint8_t t_24 = (t_23 == 0);
if (!t_24) {
tn_arr * t_25 = v1->f0;
int64_t t_26 = (int64_t)17;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16592667033, t_26, t_25->len);
int64_t t_27 = ((int64_t *)t_25->p)[t_26];
t_24 = (t_27 == INT64_C(0));
}
if (t_24) {
return 0;
}
tn_arr * t_28 = tn_del_arr_new(0, 0, 8, 5167, 16592667034);
v6 = t_28;
int64_t t_29 = (int64_t)22;
tn_arr * t_30 = v1->f8;
int64_t t_31 = (int64_t)3;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16592667035, t_31, t_30->len);
float t_32 = ((float *)t_30->p)[t_31];
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667035, t_29, v2->len);
((float *)v2->p)[t_29] = t_32;
tn_arr * t_33 = v1->f4;
tn_arr * t_34 = v3->f0;
tn_arr * t_35;
tn_arr * t_36 = v1->f6;
int64_t t_37 = (int64_t)2;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16592667036, t_37, t_36->len);
int64_t t_38 = ((int64_t *)t_36->p)[t_37];
uint8_t t_39 = (t_38 != INT64_C(0));
switch (t_39) {
case INT64_C(1):
{
tn_arr * t_40 = v1->f6;
t_35 = t_40;
break;
}
default: {
t_35 = v6;
break;
}
}
tn_arr * t_41;
tn_arr * t_42 = v1->f5;
int64_t t_43 = (int64_t)2;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16592667036, t_43, t_42->len);
int64_t t_44 = ((int64_t *)t_42->p)[t_43];
uint8_t t_45 = (t_44 != INT64_C(0));
switch (t_45) {
case INT64_C(1):
{
tn_arr * t_46 = v1->f5;
t_41 = t_46;
break;
}
default: {
t_41 = v6;
break;
}
}
uint8_t t_47 = f_show_particle_draw(v0, t_33, t_34, t_35, t_41, v2, v5, 0);
return t_47;
}
static void f__keep_hit(S_fx_emitter_Emitter * v0, int64_t v1, int64_t v2, float v3, float v4, float v5) {
int32_t v6;
int32_t t_1 = v0->f25;
uint8_t t_2 = (t_1 >= 512);
if (!t_2) {
S_vectors_Vec t_3 = f_vec_vectors(v3, v4, v5);
uint8_t t_4 = f_is_finite_fx_backend(t_3);
t_2 = (!t_4);
}
if (t_2) {
tn_arr * t_5 = v0->f0;
int64_t t_6 = (int64_t)32;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16592667043, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
((int64_t *)t_5->p)[t_6] = (t_7 + INT64_C(1));
return;
}
int32_t t_8 = v0->f24;
int32_t t_9 = v0->f25;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_8, t_9, &t_10), 0)) tn_panic(217, 16592667046, 0, 0);
v6 = (t_10 % 512);
tn_arr * t_11 = v0->f23;
int64_t t_12 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16592667047, t_12, t_11->len);
((int64_t *)t_11->p)[t_12] = (((int64_t)((uint64_t)v1 << (32 & 63))) | v2);
tn_arr * t_13 = v0->f22;
int64_t t_14 = ((int64_t)v6 * (int64_t)3);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592667048, t_14, t_13->len);
((float *)t_13->p)[t_14] = v3;
tn_arr * t_15 = v0->f22;
int64_t t_16 = (((int64_t)v6 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16592667049, t_16, t_15->len);
((float *)t_15->p)[t_16] = v4;
tn_arr * t_17 = v0->f22;
int64_t t_18 = (((int64_t)v6 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16592667050, t_18, t_17->len);
((float *)t_17->p)[t_18] = v5;
int32_t t_19 = v0->f25;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, 1, &t_20), 0)) tn_panic(217, 16592667051, 0, 0);
v0->f25 = t_20;
}
static void f__ask_hits(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1) {
tn_arr * v2;
S_particle_pool_Pool * v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_arr * t_1 = v1->f0;
v2 = t_1;
tn_arr * t_2 = v1->f3;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16592667056, t_3, t_2->len);
S_particle_pool_Pool * t_4 = ((S_particle_pool_Pool * *)t_2->p)[t_3];
v3 = t_4;
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667057, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
if ((t_6 != INT64_C(0))) {
tn_arr * t_7 = v3->f0;
int64_t t_8 = (int64_t)17;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667059, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16592667059, t_9, 4);
int32_t t_10 = ((int32_t)t_9);
int64_t l_11 = v2->len; void *d_11 = (void *)v2->p;
int64_t t_12 = INT64_C(0) * 4;
{
for (v4 = 0; v4 < t_10; v4++) {
tn_arr * t_13 = v3->f13;
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_14), 0)) tn_panic(217, 16592667060, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592667060, t_15, t_13->len);
int64_t t_16 = ((uint32_t *)t_13->p)[t_15];
if (__builtin_expect((int32_t)t_16 != t_16, 0)) tn_panic(17, 16592667060, t_16, 4);
v5 = ((int32_t)t_16);
int32_t t_17 = v1->f25;
if ((t_17 >= 512)) {
int64_t t_18 = (int64_t)32;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_11, 0)) tn_panic(1, 16592667061, t_18, l_11);
int64_t t_19 = ((int64_t *)d_11)[t_18];
((int64_t *)d_11)[t_18] = (t_19 + INT64_C(1));
} else {
tn_arr * t_20 = v3->f3;
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16592667061, t_21, t_20->len);
int64_t t_22 = ((uint32_t *)t_20->p)[t_21];
if ((t_22 != INT64_C(0))) {
tn_arr * t_23 = v3->f3;
int64_t t_24 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16592667062, t_24, t_23->len);
int64_t t_25 = ((uint32_t *)t_23->p)[t_24];
tn_arr * t_26 = v3->f13;
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_27), 0)) tn_panic(217, 16592667062, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, 1, &t_28), 0)) tn_panic(217, 16592667062, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16592667062, t_29, t_26->len);
int64_t t_30 = ((uint32_t *)t_26->p)[t_29];
float t_31 = f_number_gpu(t_30);
tn_arr * t_32 = v3->f13;
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_33), 0)) tn_panic(217, 16592667062, 0, 0);
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(t_33, 2, &t_34), 0)) tn_panic(217, 16592667062, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16592667062, t_35, t_32->len);
int64_t t_36 = ((uint32_t *)t_32->p)[t_35];
float t_37 = f_number_gpu(t_36);
tn_arr * t_38 = v3->f13;
int32_t t_39; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_39), 0)) tn_panic(217, 16592667062, 0, 0);
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(t_39, 3, &t_40), 0)) tn_panic(217, 16592667062, 0, 0);
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16592667062, t_41, t_38->len);
int64_t t_42 = ((uint32_t *)t_38->p)[t_41];
float t_43 = f_number_gpu(t_42);
f__keep_hit(v1, ((int64_t)v5), t_25, t_31, t_37, t_43);
}
}
}

}

int64_t t_44 = (int64_t)30;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667065, t_44, v2->len);
int64_t t_45 = ((int64_t *)v2->p)[t_44];
((int64_t *)v2->p)[t_44] = (t_45 + INT64_C(1));
return;
}
tn_arr * t_46 = v1->f27;
int32_t t_47 = t_46->len;
if ((t_47 == 0)) {
int64_t t_48 = (int64_t)33;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667069, t_48, v2->len);
int64_t t_49 = ((int64_t *)v2->p)[t_48];
((int64_t *)v2->p)[t_48] = (t_49 + INT64_C(1));
return;
}
f_poll_fx_emitter(v0, v1);
int64_t t_50 = v1->f26;
if ((t_50 != INT64_C(0))) {
return;
}
tn_arr * t_51 = v1->f27;
int32_t t_52 = t_51->len;
int32_t t_53 = t_52;
tn_arr *r_54 = v1->f27; int64_t l_54 = r_54 ? r_54->len : 0; void *d_54 = r_54 ? r_54->p : 0;
tn_arr *r_55 = v3->f3; int64_t l_55 = r_55 ? r_55->len : 0; void *d_55 = r_55 ? r_55->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_53, l_54) && tn_fits(INT64_C(0), 0, t_53, l_55), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_53; v6++) {
int64_t t_56 = (int64_t)v6;
int64_t t_57 = ((uint32_t *)d_55)[(int64_t)v6];
((uint32_t *)d_54)[t_56] = t_57;
}
} else {
for (v6 = 0; v6 < t_53; v6++) {
tn_arr * t_58 = v1->f27;
int64_t t_59 = (int64_t)v6;
tn_arr * t_60 = v3->f3;
int64_t t_61 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 16592667074, t_61, t_60->len);
int64_t t_62 = ((uint32_t *)t_60->p)[t_61];
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 16592667074, t_59, t_58->len);
((uint32_t *)t_58->p)[t_59] = t_62;
}

}

tn_arr * t_63 = v3->f0;
int64_t t_64 = (int64_t)5;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_63->len, 0)) tn_panic(1, 16592667075, t_64, t_63->len);
int64_t t_65 = ((int64_t *)t_63->p)[t_64];
if (__builtin_expect((int32_t)t_65 != t_65, 0)) tn_panic(17, 16592667075, t_65, 4);
tn_arr * t_66 = v1->f27;
int32_t t_67 = t_66->len;
int64_t t_68 = f_read_buffer(v0, ((int32_t)t_65), INT64_C(0), (INT64_C(16) * ((int64_t)((int64_t)t_67))));
v1->f26 = t_68;
int64_t t_69 = v1->f26;
if ((t_69 != INT64_C(0))) {
int64_t t_70 = (int64_t)30;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667076, t_70, v2->len);
int64_t t_71 = ((int64_t *)v2->p)[t_70];
((int64_t *)v2->p)[t_70] = (t_71 + INT64_C(1));
} else {
int64_t t_72 = (int64_t)33;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667076, t_72, v2->len);
int64_t t_73 = ((int64_t *)v2->p)[t_72];
((int64_t *)v2->p)[t_72] = (t_73 + INT64_C(1));
}
}
static void f_poll_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1) {
int64_t v2;
int64_t v3;
int32_t v4;
int64_t t_1 = v1->f26;
if ((t_1 == INT64_C(0))) {
return;
}
int64_t t_2 = v1->f26;
int64_t t_3 = f_ready_gpu(v0, t_2);
v2 = t_3;
if ((v2 < INT64_C(0))) {
return;
}
int64_t t_4 = v1->f26;
v3 = t_4;
v1->f26 = INT64_C(0);
tn_arr * t_5 = v1->f28;
int32_t t_6 = t_5->len;
if ((v2 != (INT64_C(4) * ((int64_t)((int64_t)t_6))))) {
f_drop_gpu(v0, v3);
tn_arr * t_7 = v1->f0;
int64_t t_8 = (int64_t)32;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667088, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
((int64_t *)t_7->p)[t_8] = (t_9 + INT64_C(1));
return;
}
tn_arr * t_10 = v1->f28;
uint8_t t_11 = f_take_into(v0, v3, t_10);
tn_arr * t_12 = v1->f27;
int32_t t_13 = t_12->len;
int32_t t_14 = t_13;
int64_t t_15 = INT64_C(0) * 4;
{
for (v4 = 0; v4 < t_14; v4++) {
tn_arr * t_16 = v1->f27;
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16592667093, t_17, t_16->len);
int64_t t_18 = ((uint32_t *)t_16->p)[t_17];
uint8_t t_19 = (t_18 != INT64_C(0));
if (t_19) {
tn_arr * t_20 = v1->f28;
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_21), 0)) tn_panic(217, 16592667093, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, 3, &t_22), 0)) tn_panic(217, 16592667093, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16592667093, t_23, t_20->len);
int64_t t_24 = ((uint32_t *)t_20->p)[t_23];
float t_25 = f_number_gpu(t_24);
t_19 = (!(t_25 < (0.5f)));
}
if (t_19) {
tn_arr * t_26 = v1->f27;
int64_t t_27 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16592667093, t_27, t_26->len);
int64_t t_28 = ((uint32_t *)t_26->p)[t_27];
tn_arr * t_29 = v1->f28;
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_30), 0)) tn_panic(217, 16592667093, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16592667093, t_31, t_29->len);
int64_t t_32 = ((uint32_t *)t_29->p)[t_31];
float t_33 = f_number_gpu(t_32);
tn_arr * t_34 = v1->f28;
int32_t t_35; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_35), 0)) tn_panic(217, 16592667093, 0, 0);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(t_35, 1, &t_36), 0)) tn_panic(217, 16592667093, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16592667093, t_37, t_34->len);
int64_t t_38 = ((uint32_t *)t_34->p)[t_37];
float t_39 = f_number_gpu(t_38);
tn_arr * t_40 = v1->f28;
int32_t t_41; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_41), 0)) tn_panic(217, 16592667093, 0, 0);
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(t_41, 2, &t_42), 0)) tn_panic(217, 16592667093, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16592667093, t_43, t_40->len);
int64_t t_44 = ((uint32_t *)t_40->p)[t_43];
float t_45 = f_number_gpu(t_44);
f__keep_hit(v1, ((int64_t)v4), t_28, t_33, t_39, t_45);
}
}

}

}
static inline int32_t f_next_hit(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1) {
tn_arr * v2;
int32_t v3;
int64_t v4;
int64_t v5;
uint8_t t_1 = f__has_slots(v1);
if ((!t_1)) {
return 0;
}
f_poll_fx_emitter(v0, v1);
int32_t t_2 = v1->f25;
if ((t_2 == 0)) {
return 0;
}
tn_arr * t_3 = v1->f0;
v2 = t_3;
int32_t t_4 = v1->f24;
v3 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_5), 0)) tn_panic(217, 16592667104, 0, 0);
v1->f24 = (t_5 % 512);
int32_t t_6 = v1->f25;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 16592667105, 0, 0);
v1->f25 = t_7;
tn_arr * t_8 = v1->f23;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16592667106, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
v4 = (t_10 >> (32 & 63));
tn_arr * t_11 = v1->f23;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16592667107, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
v5 = (t_13 & INT64_C(4294967295));
tn_arr * t_14 = v1->f3;
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16592667108, t_15, t_14->len);
S_particle_pool_Pool * t_16 = ((S_particle_pool_Pool * *)t_14->p)[t_15];
tn_arr * t_17 = t_16->f3;
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16592667108, v4, 4);
int64_t t_18 = (int64_t)((int32_t)v4);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16592667108, t_18, t_17->len);
int64_t t_19 = ((uint32_t *)t_17->p)[t_18];
int64_t t_20 = f_shader_cvt_u32_i64(((tn_i128)v5));
if ((t_19 != t_20)) {
int64_t t_21 = (int64_t)32;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667109, t_21, v2->len);
int64_t t_22 = ((int64_t *)v2->p)[t_21];
((int64_t *)v2->p)[t_21] = (t_22 + INT64_C(1));
return 1;
}
int64_t t_23 = (int64_t)31;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667112, t_23, v2->len);
int64_t t_24 = ((int64_t *)v2->p)[t_23];
((int64_t *)v2->p)[t_23] = (t_24 + INT64_C(1));
int64_t t_25 = (int64_t)19;
tn_arr * t_26 = v1->f22;
void * t_27 = f__float_at_fx_emitter(t_26, (((int64_t)((int64_t)v3)) * INT64_C(12)));
int64_t t_28 = f_address_gpu(t_27);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667113, t_25, v2->len);
((int64_t *)v2->p)[t_25] = t_28;
int64_t t_29 = (int64_t)20;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667114, t_29, v2->len);
((int64_t *)v2->p)[t_29] = v4;
int64_t t_30 = (int64_t)21;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667115, t_30, v2->len);
((int64_t *)v2->p)[t_30] = v5;
return 2;
}
static void f__forget_hits(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1) {
f_poll_fx_emitter(v0, v1);
int64_t t_1 = v1->f26;
if ((t_1 != INT64_C(0))) {
int64_t t_2 = v1->f26;
f_drop_gpu(v0, t_2);
}
v1->f26 = INT64_C(0);
v1->f25 = 0;
}
static inline void f__tell_flow_fx_emitter(S_fx_emitter_Emitter * v0) {
S_gpu_particles_GpuBirths v1;
tn_arr * t_1 = v0->f12;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592667129, t_2, t_1->len);
S_gpu_particles_GpuBirths t_3 = ((S_gpu_particles_GpuBirths *)t_1->p)[t_2];
v1 = t_3;
tn_arr * t_4 = v0->f9;
int64_t t_5 = (int64_t)0;
float t_6 = v1.f0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592667130, t_5, t_4->len);
((float *)t_4->p)[t_5] = t_6;
tn_arr * t_7 = v0->f9;
int64_t t_8 = (int64_t)1;
float t_9 = v1.f1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667131, t_8, t_7->len);
((float *)t_7->p)[t_8] = t_9;
tn_arr * t_10 = v0->f9;
int64_t t_11 = (int64_t)2;
float t_12 = v1.f3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16592667132, t_11, t_10->len);
((float *)t_10->p)[t_11] = t_12;
tn_arr * t_13 = v0->f9;
int64_t t_14 = (int64_t)3;
float t_15 = v1.f4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592667133, t_14, t_13->len);
((float *)t_13->p)[t_14] = t_15;
tn_arr * t_16 = v0->f9;
int64_t t_17 = (int64_t)4;
float t_18 = v1.f5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16592667134, t_17, t_16->len);
((float *)t_16->p)[t_17] = t_18;
}
static inline uint8_t f__set_flow_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, int64_t v2, int64_t v3, tn_arr * v4) {
tn_arr * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v1->f0;
v5 = t_1;
tn_arr * t_2 = v1->f2;
int64_t t_3 = (int64_t)9;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16592667139, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
uint8_t t_5 = (t_4 == INT64_C(0));
if (!t_5) {
uint8_t t_6 = f__has_slots(v1);
t_5 = (!t_6);
}
uint8_t t_7 = t_5;
if (!t_7) {
int64_t t_8 = (int64_t)4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667139, t_8, v5->len);
int64_t t_9 = ((int64_t *)v5->p)[t_8];
t_7 = (t_9 != INT64_C(0));
}
uint8_t t_10 = t_7;
if (!t_10) {
uint8_t t_11 = f_healthy_gpu(v0);
t_10 = (!t_11);
}
uint8_t t_12 = t_10;
if (!t_12) {
uint8_t t_13 = f_is_flow(v4);
t_12 = (!t_13);
}
uint8_t t_14 = t_12;
if (!t_14) {
int64_t t_15 = (int64_t)15;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667139, t_15, v5->len);
int64_t t_16 = ((int64_t *)v5->p)[t_15];
t_14 = (t_16 == INT64_C(0));
}
uint8_t t_17 = t_14;
if (!t_17) {
int64_t t_18 = (int64_t)15;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667139, t_18, v5->len);
int64_t t_19 = ((int64_t *)v5->p)[t_18];
t_17 = (v2 != t_19);
}
uint8_t t_20 = t_17;
if (!t_20) {
int64_t t_21 = (int64_t)16;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667139, t_21, v5->len);
int64_t t_22 = ((int64_t *)v5->p)[t_21];
t_20 = (v3 != t_22);
}
uint8_t t_23 = t_20;
if (!t_23) {
t_23 = (v3 == INT64_C(-1));
}
if (t_23) {
return 0;
}
int64_t t_24 = (int64_t)16;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667141, t_24, v5->len);
int64_t t_25 = ((int64_t *)v5->p)[t_24];
((int64_t *)v5->p)[t_24] = (t_25 + INT64_C(1));
tn_arr * t_26 = v1->f12;
int64_t t_27 = (int64_t)0;
tn_arr * t_28 = v1->f12;
int64_t t_29 = (int64_t)0;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16592667142, t_29, t_28->len);
S_gpu_particles_GpuBirths t_30 = ((S_gpu_particles_GpuBirths *)t_28->p)[t_29];
S_gpu_particles_GpuBirths t_31 = f_with_flow(t_30, v4);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16592667142, t_27, t_26->len);
((S_gpu_particles_GpuBirths *)t_26->p)[t_27] = t_31;
f__tell_flow_fx_emitter(v1);
return 1;
}
static inline uint8_t f__set_look_fx_emitter(S_fx_emitter_Emitter * v0, int64_t v1, int64_t v2, tn_arr * v3) {
tn_arr * v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f0;
v4 = t_2;
uint8_t t_3 = f__has_slots(v0);
uint8_t t_4 = (!t_3);
if (!t_4) {
int64_t t_5 = (int64_t)4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592667149, t_5, v4->len);
int64_t t_6 = ((int64_t *)v4->p)[t_5];
t_4 = (t_6 != INT64_C(0));
}
uint8_t t_7 = t_4;
if (!t_7) {
int64_t t_8 = (int64_t)17;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592667149, t_8, v4->len);
int64_t t_9 = ((int64_t *)v4->p)[t_8];
t_7 = (t_9 == INT64_C(0));
}
uint8_t t_10 = t_7;
if (!t_10) {
tn_arr * t_11 = v0->f3;
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16592667149, t_12, t_11->len);
S_particle_pool_Pool * t_13 = ((S_particle_pool_Pool * *)t_11->p)[t_12];
tn_arr * t_14 = t_13->f0;
int64_t t_15 = (int64_t)20;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16592667149, t_15, t_14->len);
int64_t t_16 = ((int64_t *)t_14->p)[t_15];
t_10 = (t_16 == INT64_C(0));
}
uint8_t t_17 = t_10;
if (!t_17) {
tn_arr * t_18 = v0->f7;
tn_arr * t_19 = f_tinted(t_18, v3);
int32_t t_20 = t_19->len;
t_17 = (t_20 == 0);
}
uint8_t t_21 = t_17;
if (!t_21) {
int64_t t_22 = (int64_t)13;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592667149, t_22, v4->len);
int64_t t_23 = ((int64_t *)v4->p)[t_22];
t_21 = (t_23 == INT64_C(0));
}
uint8_t t_24 = t_21;
if (!t_24) {
int64_t t_25 = (int64_t)13;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592667149, t_25, v4->len);
int64_t t_26 = ((int64_t *)v4->p)[t_25];
t_24 = (v1 != t_26);
}
uint8_t t_27 = t_24;
if (!t_27) {
int64_t t_28 = (int64_t)14;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592667150, t_28, v4->len);
int64_t t_29 = ((int64_t *)v4->p)[t_28];
t_27 = (v2 != t_29);
}
uint8_t t_30 = t_27;
if (!t_30) {
t_30 = (v2 == INT64_C(-1));
}
if (t_30) {
uint8_t t_31 = 0;
tn_release(mark); tn_del_out(dr_1); return t_31;
}
int64_t t_32 = (int64_t)14;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v4->len, 0)) tn_panic(1, 16592667151, t_32, v4->len);
int64_t t_33 = ((int64_t *)v4->p)[t_32];
((int64_t *)v4->p)[t_32] = (t_33 + INT64_C(1));
int64_t l_34 = v3->len; void *d_34 = (void *)v3->p;
tn_arr *r_35 = v0->f8; int64_t l_35 = r_35 ? r_35->len : 0; void *d_35 = r_35 ? r_35->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 5, l_35) && tn_fits(INT64_C(0), 0, 5, l_34), 1), 1, 1.0)) {
for (v5 = 0; v5 < 5; v5++) {
int64_t t_36 = (int64_t)v5;
float t_37 = ((float *)d_34)[(int64_t)v5];
((float *)d_35)[t_36] = t_37;
}
} else {
for (v5 = 0; v5 < 5; v5++) {
tn_arr * t_38 = v0->f8;
int64_t t_39 = (int64_t)v5;
int64_t t_40 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_34, 0)) tn_panic(1, 16592667152, t_40, l_34);
float t_41 = ((float *)d_34)[t_40];
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16592667152, t_39, t_38->len);
((float *)t_38->p)[t_39] = t_41;
}

}

uint8_t t_42 = 1;
tn_release(mark); tn_del_out(dr_1); return t_42;
}
static void f__free_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1) {
tn_arr * t_1 = v1->f5;
f_drop_order(v0, t_1);
tn_arr * t_2 = v1->f6;
f_drop_order(v0, t_2);
int64_t t_3 = f__ask_fx_emitter(v1, 1, INT64_C(0), INT64_C(0));
tn_arr * t_4 = v1->f0;
int64_t t_5 = (int64_t)17;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592667162, t_5, t_4->len);
((int64_t *)t_4->p)[t_5] = INT64_C(0);
tn_arr * t_6 = v1->f0;
int64_t t_7 = (int64_t)18;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16592667163, t_7, t_6->len);
((int64_t *)t_6->p)[t_7] = INT64_C(0);
uint8_t t_8 = f__holds_fx_emitter(v1);
if (t_8) {
tn_arr * t_9 = v1->f3;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16592667164, t_10, t_9->len);
S_particle_pool_Pool * t_11 = ((S_particle_pool_Pool * *)t_9->p)[t_10];
f_close_particle_pool(v0, t_11);
}
tn_arr * t_12 = v1->f0;
int64_t t_13 = (int64_t)5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16592667165, t_13, t_12->len);
((int64_t *)t_12->p)[t_13] = INT64_C(0);
tn_arr * t_14 = v1->f0;
int64_t t_15 = (int64_t)6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16592667166, t_15, t_14->len);
((int64_t *)t_14->p)[t_15] = INT64_C(0);
}
static inline uint8_t f_collect_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1) {
tn_arr * v2;
int64_t v3;
tn_arr * t_1 = v1->f0;
v2 = t_1;
int64_t t_2 = (int64_t)5;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667172, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
int64_t t_5 = (int64_t)18;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667172, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
t_4 = (t_6 == INT64_C(0));
}
uint8_t t_7 = t_4;
if (!t_7) {
uint8_t t_8 = f_can_update_shared(v0);
t_7 = (!t_8);
}
if (t_7) {
return 0;
}
int64_t t_9 = f_frame_gpu(v0);
v3 = t_9;
uint8_t t_10 = (v3 == INT64_C(0));
if (!t_10) {
int64_t t_11 = (int64_t)6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667174, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
t_10 = (t_12 == INT64_C(0));
}
uint8_t t_13 = t_10;
if (!t_13) {
int64_t t_14 = (int64_t)6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667174, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
t_13 = (v3 < t_15);
}
uint8_t t_16 = t_13;
if (!t_16) {
int64_t t_17 = (int64_t)6;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667174, t_17, v2->len);
int64_t t_18 = ((int64_t *)v2->p)[t_17];
t_16 = ((v3 - t_18) < INT64_C(3));
}
if (t_16) {
return 0;
}
f__free_fx_emitter(v0, v1);
int64_t t_19 = (int64_t)29;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667176, t_19, v2->len);
int64_t t_20 = ((int64_t *)v2->p)[t_19];
((int64_t *)v2->p)[t_19] = (t_20 + INT64_C(1));
return 1;
}
static void f__end_effect(S_fx_emitter_Emitter * v0, uint8_t v1) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592667181, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (t_4) {
tn_arr * t_5 = v0->f0;
int64_t t_6 = (int64_t)3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16592667181, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
t_4 = (t_7 != INT64_C(0));
}
if (t_4) {
tn_arr * t_8 = v0->f0;
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16592667181, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
int64_t t_11 = f_yes_gpu(v1);
int64_t t_12 = f__ask_fx_emitter(v0, 5, t_10, t_11);
}
tn_arr * t_13 = v0->f0;
int64_t t_14 = (int64_t)3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592667182, t_14, t_13->len);
((int64_t *)t_13->p)[t_14] = INT64_C(0);
}
static void f_close_fx_emitter(S_gpu_Gpu * v0, S_fx_emitter_Emitter * v1, uint8_t v2) {
f__end_effect(v1, v2);
f__forget_hits(v0, v1);
f__free_fx_emitter(v0, v1);
tn_arr * t_1 = v1->f0;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592667189, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = INT64_C(0);
}
static tn_arr * f__floats_fx_emitter(void * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_del_arr_fill(v1, &(float){ (0.0f) }, 4, 5166, 16592667193);
v2 = t_1;
void * t_2 = f__float_at_fx_emitter(v2, INT64_C(0));
f__bring_fx_emitter(t_2, v0, (INT64_C(4) * ((int64_t)((int64_t)v1))));
return v2;
}
static inline int64_t f_operate_fx_emitter(S_fx_emitter_Emitter * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5) {
int64_t v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v1 == 0)) {
tn_arr * t_1 = v0->f0;
void * t_2 = f__long_at_fx_emitter(t_1, INT64_C(0));
int64_t t_3 = f_address_gpu(t_2);
return t_3;
}
v6 = INT64_C(0);
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v7 = 0; v7 < 1; v7++) { tn_release(m_4); tn_del_round(dr_5);
S_gpu_Gpu * t_6 = tn_alloc(sizeof(S_gpu_Gpu));
t_6->f0 = v2;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
int64_t t_7 = f__work_fx_emitter(v0, v1, t_6, v3, v4, v5);
v6 = t_7;
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v6;
}
static inline int64_t f__work_fx_emitter(S_fx_emitter_Emitter * v0, uint8_t v1, S_gpu_Gpu * v2, int64_t v3, int64_t v4, void * v5) {
tn_arr * v6;
tn_arr * v7;
tn_arr * v8;
int32_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v6 = t_1;
uint8_t t_2 = v1;
switch (t_2) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
uint8_t t_3 = f__has_slots(v0);
uint8_t t_4 = (!t_3);
if (!t_4) {
int64_t t_5 = (int64_t)4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v6->len, 0)) tn_panic(1, 16592667212, t_5, v6->len);
int64_t t_6 = ((int64_t *)v6->p)[t_5];
t_4 = (t_6 != INT64_C(0));
}
if (t_4) {
return INT64_C(0);
}
tn_arr * t_7 = f__floats_fx_emitter(v5, 8);
v7 = t_7;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v7->len, 0)) tn_panic(1, 16592667214, t_8, v7->len);
float t_9 = ((float *)v7->p)[t_8];
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v7->len, 0)) tn_panic(1, 16592667214, t_10, v7->len);
float t_11 = ((float *)v7->p)[t_10];
int64_t t_12 = (int64_t)2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v7->len, 0)) tn_panic(1, 16592667214, t_12, v7->len);
float t_13 = ((float *)v7->p)[t_12];
int64_t t_14 = (int64_t)6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v7->len, 0)) tn_panic(1, 16592667214, t_14, v7->len);
float t_15 = ((float *)v7->p)[t_14];
S_vec4 t_16 = f_shader_new_vec4_float_float_float_float(t_9, t_11, t_13, t_15);
int64_t t_17 = (int64_t)3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v7->len, 0)) tn_panic(1, 16592667214, t_17, v7->len);
float t_18 = ((float *)v7->p)[t_17];
int64_t t_19 = (int64_t)4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v7->len, 0)) tn_panic(1, 16592667214, t_19, v7->len);
float t_20 = ((float *)v7->p)[t_19];
int64_t t_21 = (int64_t)5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v7->len, 0)) tn_panic(1, 16592667214, t_21, v7->len);
float t_22 = ((float *)v7->p)[t_21];
int64_t t_23 = (int64_t)7;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v7->len, 0)) tn_panic(1, 16592667214, t_23, v7->len);
float t_24 = ((float *)v7->p)[t_23];
S_vec4 t_25 = f_shader_new_vec4_float_float_float_float(t_18, t_20, t_22, t_24);
int64_t t_26 = f__emit_fx_emitter(v0, t_16, t_25);
return t_26;
break;
}
case INT64_C(2):
{
uint8_t t_27 = f__has_slots(v0);
uint8_t t_28 = t_27;
if (t_28) {
tn_arr * t_29 = v0->f3;
int64_t t_30 = (int64_t)0;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16592667216, t_30, t_29->len);
S_particle_pool_Pool * t_31 = ((S_particle_pool_Pool * *)t_29->p)[t_30];
uint8_t t_32 = f_kill_particle_pool(t_31, v3, v4);
t_28 = t_32;
}
int64_t t_33 = f_yes_gpu(t_28);
return t_33;
break;
}
case INT64_C(3):
{
tn_arr * t_34 = f__floats_fx_emitter(v5, 1);
int64_t t_35 = (int64_t)0;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16592667217, t_35, t_34->len);
float t_36 = ((float *)t_34->p)[t_35];
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16592667217, v3, 4);
tn_ks = ks; tn_ksd = 0;
uint8_t t_37 = f_update_fx_emitter(v2, v0, t_36, ((int32_t)v3));
int64_t t_38 = f_yes_gpu(t_37);
return t_38;
break;
}
case INT64_C(4):
{
tn_arr * t_39 = v0->f20;
void * t_40 = f__float_at_fx_emitter(t_39, INT64_C(0));
f__bring_fx_emitter(t_40, v5, INT64_C(24));
v0->f21 = 1;
break;
}
case INT64_C(5):
{
tn_arr * t_41 = f__floats_fx_emitter(v5, 6);
tn_ks = ks; tn_ksd = 0;
uint8_t t_42 = f_see_fx_emitter(v2, v0, t_41);
int64_t t_43 = f_yes_gpu(t_42);
return t_43;
break;
}
case INT64_C(6):
{
tn_arr * t_44 = v0->f18;
void * t_45 = f__float_at_fx_emitter(t_44, INT64_C(4));
f__bring_fx_emitter(t_45, v5, INT64_C(4));
break;
}
case INT64_C(7):
{
tn_arr * t_46 = v0->f17;
void * t_47 = f__float_at_fx_emitter(t_46, INT64_C(0));
f__bring_fx_emitter(t_47, v5, INT64_C(12));
break;
}
case INT64_C(8):
{
tn_arr * t_48 = f__floats_fx_emitter(v5, 3);
S_vectors_Vec t_49 = f__vec_fx_emitter(t_48, 0);
f_go_to(v0, t_49);
break;
}
case INT64_C(9):
{
tn_arr * t_50 = f__floats_fx_emitter(v5, 6);
v8 = t_50;
int64_t l_51 = v8->len; void *d_51 = (void *)v8->p;
tn_arr *r_52 = v0->f15; int64_t l_52 = r_52 ? r_52->len : 0; void *d_52 = r_52 ? r_52->p : 0;
tn_arr *r_53 = v0->f16; int64_t l_53 = r_53 ? r_53->len : 0; void *d_53 = r_53 ? r_53->p : 0;
int64_t t_54 = 3;
int64_t t_55 = INT64_C(0) + t_54;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 3, l_52) && tn_fits(INT64_C(0), 0, 3, l_51) && tn_fits(INT64_C(0), 0, 3, l_53) && tn_fits(t_55, 0, 3, l_51), 1), 1, 1.0)) {
for (v9 = 0; v9 < 3; v9++) {
int64_t t_56 = (int64_t)v9;
float t_57 = ((float *)d_51)[(int64_t)v9];
((float *)d_52)[t_56] = t_57;
int64_t t_58 = (int64_t)v9;
float t_59 = ((float *)d_51)[((int64_t)3 + (int64_t)v9)];
((float *)d_53)[t_58] = t_59;
}
} else {
for (v9 = 0; v9 < 3; v9++) {
tn_arr * t_60 = v0->f15;
int64_t t_61 = (int64_t)v9;
int64_t t_62 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_51, 0)) tn_panic(1, 16592667229, t_62, l_51);
float t_63 = ((float *)d_51)[t_62];
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 16592667229, t_61, t_60->len);
((float *)t_60->p)[t_61] = t_63;
tn_arr * t_64 = v0->f16;
int64_t t_65 = (int64_t)v9;
int64_t t_66 = ((int64_t)3 + (int64_t)v9);
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_51, 0)) tn_panic(1, 16592667230, t_66, l_51);
float t_67 = ((float *)d_51)[t_66];
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 16592667230, t_65, t_64->len);
((float *)t_64->p)[t_65] = t_67;
}

}

int64_t t_68 = (int64_t)0;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v6->len, 0)) tn_panic(1, 16592667232, t_68, v6->len);
int64_t t_69 = ((int64_t *)v6->p)[t_68];
uint8_t t_70 = (t_69 != INT64_C(0));
if (t_70) {
int64_t t_71 = (int64_t)1;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v6->len, 0)) tn_panic(1, 16592667232, t_71, v6->len);
int64_t t_72 = ((int64_t *)v6->p)[t_71];
t_70 = (t_72 == INT64_C(0));
}
uint8_t t_73 = t_70;
if (t_73) {
int64_t t_74 = (int64_t)3;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v6->len, 0)) tn_panic(1, 16592667232, t_74, v6->len);
int64_t t_75 = ((int64_t *)v6->p)[t_74];
t_73 = (t_75 != INT64_C(0));
}
if (t_73) {
void * t_76 = v0->f1;
int64_t t_77 = (int64_t)3;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)v6->len, 0)) tn_panic(1, 16592667232, t_77, v6->len);
int64_t t_78 = ((int64_t *)v6->p)[t_77];
int64_t t_79 = f_data_at(t_76, 4, t_78, INT64_C(0), v5, INT64_C(24));
}
break;
}
case INT64_C(10):
{
f_poll_fx_emitter(v2, v0);
break;
}
case INT64_C(11):
{
int32_t t_80 = f_next_hit(v2, v0);
return ((int64_t)t_80);
break;
}
case INT64_C(12):
{
f__forget_hits(v2, v0);
break;
}
case INT64_C(13):
{
tn_arr * t_81 = f__floats_fx_emitter(v5, 23);
uint8_t t_82 = f_show_fx_emitter(v2, v0, t_81);
int64_t t_83 = f_yes_gpu(t_82);
return t_83;
break;
}
case INT64_C(14):
{
tn_arr * t_84 = f__floats_fx_emitter(v5, 5);
uint8_t t_85 = f__set_look_fx_emitter(v0, v3, v4, t_84);
int64_t t_86 = f_yes_gpu(t_85);
return t_86;
break;
}
case INT64_C(15):
{
tn_arr * t_87 = f__floats_fx_emitter(v5, 5);
tn_ks = ks; tn_ksd = 0;
uint8_t t_88 = f__set_flow_fx_emitter(v2, v0, v3, v4, t_87);
int64_t t_89 = f_yes_gpu(t_88);
return t_89;
break;
}
case INT64_C(16):
{
uint8_t t_90 = f_collect_fx_emitter(v2, v0);
int64_t t_91 = f_yes_gpu(t_90);
return t_91;
break;
}
case INT64_C(17):
{
f__end_effect(v0, (v3 != INT64_C(0)));
break;
}
case INT64_C(18):
{
int64_t t_92;
uint8_t t_93 = f__holds_fx_emitter(v0);
uint8_t t_94 = t_93;
switch (t_94) {
case INT64_C(1):
{
tn_arr * t_95 = v0->f3;
int64_t t_96 = (int64_t)0;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)t_95->len, 0)) tn_panic(1, 16592667242, t_96, t_95->len);
S_particle_pool_Pool * t_97 = ((S_particle_pool_Pool * *)t_95->p)[t_96];
tn_arr * t_98 = t_97->f0;
int64_t t_99 = f_bytes_particle_pool(t_98);
tn_arr * t_100 = v0->f5;
int64_t t_101 = f_order_bytes(t_100);
tn_arr * t_102 = v0->f6;
int64_t t_103 = f_order_bytes(t_102);
t_92 = ((t_99 + t_101) + t_103);
break;
}
default: {
t_92 = INT64_C(0);
break;
}
}
return t_92;
break;
}
case INT64_C(19):
{
f_close_fx_emitter(v2, v0, (v3 != INT64_C(0)));
break;
}
default: __builtin_unreachable();
}
return INT64_C(1);
}
static inline float f_sin2f(float v0) { return x_fdg_math_sin2f(v0); }
static inline float f_cos2f(float v0) { return x_fdg_math_cos2f(v0); }
static inline void * f__of_gpu_list(void * v0) { return x_nemi_gpu_list(v0); }
static inline int64_t f__get_gpu_list(void * v0, int32_t v1) { return x_nemi_gpu_get(v0, v1); }
static inline void f__set_gpu_list(void * v0, int32_t v1, int64_t v2) { x_nemi_gpu_set(v0, v1, v2); }
static inline void f__fill_floats(int64_t v0, tn_arr * v1, int64_t v2) { x_nemi_gpu_fill(v0, v1->p, v2); }
static inline uint8_t f__open_gpu_list(void * v0, int64_t v1, int32_t v2) {
uint8_t t_1 = (v1 < INT64_C(256));
if (t_1) {
int64_t t_2 = f__get_gpu_list(v0, 7);
t_1 = (((t_2 >> (v2 & 63)) & INT64_C(1)) != INT64_C(0));
}
return t_1;
}
static void f__write_gpu_list(void * v0, int64_t v1, int32_t v2, int64_t v3, int64_t v4, int64_t v5) {
int32_t v6;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 20484980772, v1, 4);
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)v1), &t_1), 0)) tn_panic(217, 20484980772, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(8, t_1, &t_2), 0)) tn_panic(217, 20484980772, 0, 0);
v6 = t_2;
f__set_gpu_list(v0, v6, (((int64_t)((int64_t)v2)) | ((int64_t)((uint64_t)v3 << (32 & 63)))));
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_3), 0)) tn_panic(217, 20484980774, 0, 0);
f__set_gpu_list(v0, t_3, v4);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_4), 0)) tn_panic(217, 20484980775, 0, 0);
f__set_gpu_list(v0, t_4, v5);
f__set_gpu_list(v0, 0, (v1 + INT64_C(1)));
}
static inline uint8_t f_set_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4) {
void * v5;
int64_t v6;
void * t_1 = f__of_gpu_list(v0);
v5 = t_1;
int64_t t_2 = f__get_gpu_list(v5, 0);
v6 = t_2;
uint8_t t_3 = f__open_gpu_list(v5, v6, v1);
if ((!t_3)) {
return 0;
}
f__write_gpu_list(v5, v6, v1, v2, v3, v4);
return 1;
}
static inline uint8_t f_act_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4) {
void * v5;
int64_t v6;
void * t_1 = f__of_gpu_list(v0);
v5 = t_1;
int64_t t_2 = f__get_gpu_list(v5, 0);
v6 = t_2;
uint8_t t_3 = f__open_gpu_list(v5, v6, v1);
if ((!t_3)) {
return 0;
}
f__write_gpu_list(v5, v6, v1, v2, v3, v4);
int64_t t_4 = f__get_gpu_list(v5, 2);
f__set_gpu_list(v5, 3, ((t_4 + v6) + INT64_C(1)));
return 1;
}
static inline uint8_t f_texture_gpu_list(void * v0, int32_t v1, int32_t v2) {
void * v3;
int64_t v4;
int64_t v5;
uint8_t t_1 = (v1 < 0);
if (!t_1) {
t_1 = (v1 >= 64);
}
if (t_1) {
return 0;
}
void * t_2 = f__of_gpu_list(v0);
v3 = t_2;
int64_t t_3 = f__get_gpu_list(v3, (776 + v1));
v4 = t_3;
int64_t t_4 = f__get_gpu_list(v3, 3);
if ((v4 > t_4)) {
int64_t t_5 = f__get_gpu_list(v3, 2);
int64_t t_6 = ((v4 - INT64_C(1)) - t_5);
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 20484980803, t_6, 4);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)t_6), &t_7), 0)) tn_panic(217, 20484980803, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(8, t_7, &t_8), 0)) tn_panic(217, 20484980803, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 20484980803, 0, 0);
f__set_gpu_list(v3, t_9, (((int64_t)((int64_t)v2)) & INT64_C(4294967295)));
return 1;
}
int64_t t_10 = f__get_gpu_list(v3, 0);
v5 = t_10;
uint8_t t_11 = f__open_gpu_list(v3, v5, 1);
if ((!t_11)) {
return 0;
}
f__write_gpu_list(v3, v5, 1, ((int64_t)v1), (((int64_t)((int64_t)v2)) & INT64_C(4294967295)), INT64_C(0));
int64_t t_12 = f__get_gpu_list(v3, 2);
f__set_gpu_list(v3, (776 + v1), ((t_12 + v5) + INT64_C(1)));
return 1;
}
static inline uint8_t f_floats_gpu_list(void * v0, int32_t v1, tn_arr * v2) {
int64_t v3;
int64_t v4;
int32_t t_1 = v2->len;
v3 = (INT64_C(4) * ((int64_t)((int64_t)t_1)));
void * t_2 = f__of_gpu_list(v0);
int64_t t_3 = f__uniforms_gpu_list(t_2, v1, v3);
v4 = t_3;
if ((v4 == INT64_C(0))) {
return 0;
}
f__fill_floats(v4, v2, v3);
return 1;
}
static inline int64_t f__uniforms_gpu_list(void * v0, int32_t v1, int64_t v2) {
int64_t v3;
int64_t v4;
int32_t v5;
int64_t v6;
int64_t v7;
int64_t v8;
uint8_t t_1 = (v2 == INT64_C(0));
if (!t_1) {
t_1 = (v2 > INT64_C(4096));
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v1 < 0);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v1 >= 64);
}
if (t_3) {
return INT64_C(0);
}
v3 = ((v2 + INT64_C(7)) & INT64_C(-8));
int64_t t_4 = f__get_gpu_list(v0, ((776 + 64) + v1));
v4 = t_4;
int64_t t_5 = f__get_gpu_list(v0, 3);
if ((v4 > t_5)) {
int64_t t_6 = f__get_gpu_list(v0, 2);
int64_t t_7 = ((v4 - INT64_C(1)) - t_6);
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 20484980835, t_7, 4);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)t_7), &t_8), 0)) tn_panic(217, 20484980835, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(8, t_8, &t_9), 0)) tn_panic(217, 20484980835, 0, 0);
v5 = t_9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_10), 0)) tn_panic(217, 20484980836, 0, 0);
int64_t t_11 = f__get_gpu_list(v0, t_10);
if ((((t_11 + INT64_C(7)) & INT64_C(-8)) == v3)) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_12), 0)) tn_panic(217, 20484980837, 0, 0);
f__set_gpu_list(v0, t_12, v2);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_13), 0)) tn_panic(217, 20484980838, 0, 0);
int64_t t_14 = f__get_gpu_list(v0, t_13);
return t_14;
}
}
int64_t t_15 = f__get_gpu_list(v0, 0);
v6 = t_15;
int64_t t_16 = f__get_gpu_list(v0, 1);
v7 = t_16;
uint8_t t_17 = f__open_gpu_list(v0, v6, 2);
uint8_t t_18 = (!t_17);
if (!t_18) {
int64_t t_19 = f__get_gpu_list(v0, 6);
t_18 = ((v7 + v3) > t_19);
}
if (t_18) {
return INT64_C(0);
}
int64_t t_20 = f__get_gpu_list(v0, 5);
v8 = (t_20 + v7);
f__write_gpu_list(v0, v6, 2, ((int64_t)v1), v8, v2);
f__set_gpu_list(v0, 1, (v7 + v3));
int64_t t_21 = f__get_gpu_list(v0, 2);
f__set_gpu_list(v0, ((776 + 64) + v1), ((t_21 + v6) + INT64_C(1)));
return v8;
}
static inline int32_t f_following(int32_t v0) {
int32_t v1;
int32_t v2;
v1 = (v0 ^ ((int32_t)((uint32_t)v0 << (13 & 31))));
v2 = (v1 ^ ((v1 >> (17 & 31)) & 32767));
return (v2 ^ ((int32_t)((uint32_t)v2 << (5 & 31))));
}
static inline S_fx_world_Sides f_sides_fx_world(S_vectors_Vec v0) {
S_vectors_Vec v1;
S_vectors_Vec t_1;
float t_2 = v0.f1;
float t_3 = fabsf(t_2);
uint8_t t_4 = (t_3 < (0.99f));
switch (t_4) {
case INT64_C(1):
{
S_vectors_Vec t_5 = f_vec_vectors((0.0f), (1.0f), (0.0f));
t_1 = t_5;
break;
}
default: {
S_vectors_Vec t_6 = f_vec_vectors((1.0f), (0.0f), (0.0f));
t_1 = t_6;
break;
}
}
S_vectors_Vec t_7 = f_cross_vectors(t_1, v0);
S_vectors_Vec t_8 = f_unit_vectors(t_7);
v1 = t_8;
S_vectors_Vec t_9 = f_cross_vectors(v0, v1);
return ((S_fx_world_Sides){ .f0 = v1, .f1 = t_9 });
}
static inline uint8_t f_is_live(S_vec4 v0, S_vec4 v1) {
float t_1 = v1.f3;
uint8_t t_2 = ((uint8_t)tn_lt_f32((0.0f), t_1));
if (t_2) {
float t_3 = v0.f3;
float t_4 = v1.f3;
t_2 = ((uint8_t)tn_lt_f32(t_3, t_4));
}
return t_2;
}
static inline S_particle_move_Moved f_moved_particle_move(S_vec4 v0, S_vec4 v1, float v2, float v3, S_vec4 v4, S_vec4 v5) {
S_vec3 v6;
S_vec4 v7;
float v8;
S_vec3 t_1 = f_shader_swz_vec4_xyz(v1);
S_vec3 t_2 = f_shader_swz_vec4_xyz(v4);
S_vec3 t_3 = f_shader_mul_vec3_float(t_2, v2);
S_vec3 t_4 = f_shader_add_vec3_vec3(t_1, t_3);
S_vec3 t_5 = f_shader_mul_vec3_float(t_4, v3);
v6 = t_5;
S_vec3 t_6 = f_shader_swz_vec4_xyz(v0);
S_vec3 t_7 = f_shader_mul_vec3_float(v6, v2);
S_vec3 t_8 = f_shader_add_vec3_vec3(t_6, t_7);
float t_9 = v0.f3;
float t_10 = v1.f3;
float t_11 = tn_min_f32((t_9 + v2), t_10);
S_vec4 t_12 = f_shader_new_vec4_vec3_float(t_8, t_11);
v7 = t_12;
v8 = (0.0f);
float t_13 = v5.f3;
uint8_t t_14 = (t_13 > (0.5f));
if (t_14) {
float t_15 = v7.f1;
float t_16 = v5.f0;
t_14 = ((uint8_t)tn_lt_f32(t_15, t_16));
}
if (t_14) {
float t_17 = v5.f0;
v7.f1 = t_17;
float t_18 = v6.f1;
if (((uint8_t)tn_lt_f32(t_18, (0.0f)))) {
v8 = (1.0f);
float t_19 = v6.f0;
float t_20 = v5.f2;
float t_21 = v6.f1;
float t_22 = v5.f1;
float t_23 = v6.f2;
float t_24 = v5.f2;
S_vec3 t_25 = f_shader_new_vec3_float_float_float((t_19 * t_20), ((- t_21) * t_22), (t_23 * t_24));
v6 = t_25;
}
}
float t_26 = v1.f3;
S_vec4 t_27 = f_shader_new_vec4_vec3_float(v6, t_26);
return ((S_particle_move_Moved){ .f0 = v7, .f1 = t_27, .f2 = v8 });
}
static inline float f_life_left(S_vec4 v0, S_vec4 v1) {
float t_1 = v1.f3;
if ((t_1 <= (0.0f))) {
return (0.0f);
}
float t_2 = v1.f3;
float t_3 = v0.f3;
float t_4 = v1.f3;
float t_5 = f_shader_fn_clamp_float_float_float(((t_2 - t_3) / t_4), (0.0f), (1.0f));
return t_5;
}
static inline int64_t f_shader_x_bcu_float(float v0) {
double v1;
int64_t v2;
double v3;
int64_t v4;
v1 = ((double)v0);
v2 = INT64_C(0);
uint8_t t_1 = ((uint8_t)tn_lt_f64(v1, (0.0)));
if (!t_1) {
uint8_t t_2 = (v1 == (0.0));
if (t_2) {
t_2 = ((uint8_t)tn_lt_f64(((1.0) / v1), (0.0)));
}
t_1 = t_2;
}
if (t_1) {
v2 = INT64_C(2147483648);
v1 = (- v1);
}
if ((v1 == (0.0))) {
return v2;
}
if ((v1 != v1)) {
return INT64_C(2143289344);
}
if ((v1 > (3.4028235677973366e38))) {
return (v2 | INT64_C(2139095040));
}
v3 = (1.1754943508222875e-38);
if (((uint8_t)tn_lt_f64(v1, v3))) {
int64_t t_3 = tn_f2i(((v1 / (1.401298464324817e-45)) + (0.5)));
return (v2 | t_3);
}
v4 = INT64_C(1);
for (;;) {
if (!((v3 * (2.0)) <= v1)) break;
v3 = (v3 * (2.0));
v4 = (v4 + INT64_C(1));
}


int64_t t_4 = tn_f2i(((((v1 / v3) - (1.0)) * (8388608.0)) + (0.5)));
return ((v2 | ((int64_t)((uint64_t)v4 << (23 & 63)))) | t_4);
}
static inline S_vec3 f_shader_swz_vec4_xyz(S_vec4 v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = t_1, .f1 = t_2, .f2 = t_3 });
}
static inline S_vec4 f_shader_sub_vec4_vec4(S_vec4 v0, S_vec4 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
float t_7 = v0.f3;
float t_8 = v1.f3;
return ((S_vec4){ .f0 = (t_1 - t_2), .f1 = (t_3 - t_4), .f2 = (t_5 - t_6), .f3 = (t_7 - t_8) });
}
static inline S_vec4 f_shader_new_vec4_vec3_float(S_vec3 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec4){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = v1 });
}
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3) {
return ((S_vec4){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3 });
}
static inline S_vec4 f_shader_new_vec4_float(float v0) {
return ((S_vec4){ .f0 = v0, .f1 = v0, .f2 = v0, .f3 = v0 });
}
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_mat4 f_shader_new_mat4_vec4_vec4_vec4_vec4(S_vec4 v0, S_vec4 v1, S_vec4 v2, S_vec4 v3) {
return ((S_mat4){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3 });
}
static inline S_mat4 f_shader_new_mat4_float(float v0) {
S_mat4 t_1 = (S_mat4){ .f0 = ((S_vec4){ .f0 = v0, .f1 = (0.0f), .f2 = (0.0f), .f3 = (0.0f) }), .f1 = ((S_vec4){ .f0 = (0.0f), .f1 = v0, .f2 = (0.0f), .f3 = (0.0f) }), .f2 = ((S_vec4){ .f0 = (0.0f), .f1 = (0.0f), .f2 = v0, .f3 = (0.0f) }), .f3 = ((S_vec4){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f), .f3 = v0 }) };
return t_1;
}
static inline S_vec4 f_shader_neg_vec4(S_vec4 v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
float t_4 = v0.f3;
return ((S_vec4){ .f0 = (- t_1), .f1 = (- t_2), .f2 = (- t_3), .f3 = (- t_4) });
}
static inline S_vec4 f_shader_mul_vec4_vec4(S_vec4 v0, S_vec4 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
float t_7 = v0.f3;
float t_8 = v1.f3;
return ((S_vec4){ .f0 = (t_1 * t_2), .f1 = (t_3 * t_4), .f2 = (t_5 * t_6), .f3 = (t_7 * t_8) });
}
static inline S_vec4 f_shader_mul_vec4_float(S_vec4 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
float t_4 = v0.f3;
return ((S_vec4){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1), .f3 = (t_4 * v1) });
}
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1) });
}
static inline S_vec4 f_shader_mul_mat4_vec4(S_mat4 v0, S_vec4 v1) {
float t_1 = v0.f0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1.f0;
float t_4 = v1.f1;
float t_5 = v0.f2.f0;
float t_6 = v1.f2;
float t_7 = v0.f3.f0;
float t_8 = v1.f3;
float t_9 = v0.f0.f1;
float t_10 = v1.f0;
float t_11 = v0.f1.f1;
float t_12 = v1.f1;
float t_13 = v0.f2.f1;
float t_14 = v1.f2;
float t_15 = v0.f3.f1;
float t_16 = v1.f3;
float t_17 = v0.f0.f2;
float t_18 = v1.f0;
float t_19 = v0.f1.f2;
float t_20 = v1.f1;
float t_21 = v0.f2.f2;
float t_22 = v1.f2;
float t_23 = v0.f3.f2;
float t_24 = v1.f3;
float t_25 = v0.f0.f3;
float t_26 = v1.f0;
float t_27 = v0.f1.f3;
float t_28 = v1.f1;
float t_29 = v0.f2.f3;
float t_30 = v1.f2;
float t_31 = v0.f3.f3;
float t_32 = v1.f3;
S_vec4 t_33 = (S_vec4){ .f0 = ((((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6)) + (t_7 * t_8)), .f1 = ((((t_9 * t_10) + (t_11 * t_12)) + (t_13 * t_14)) + (t_15 * t_16)), .f2 = ((((t_17 * t_18) + (t_19 * t_20)) + (t_21 * t_22)) + (t_23 * t_24)), .f3 = ((((t_25 * t_26) + (t_27 * t_28)) + (t_29 * t_30)) + (t_31 * t_32)) };
return t_33;
}
static inline S_mat4 f_shader_mul_mat4_mat4(S_mat4 v0, S_mat4 v1) {
S_vec4 t_1 = v1.f0;
S_vec4 t_2 = f_shader_mul_mat4_vec4(v0, t_1);
S_vec4 t_3 = v1.f1;
S_vec4 t_4 = f_shader_mul_mat4_vec4(v0, t_3);
S_vec4 t_5 = v1.f2;
S_vec4 t_6 = f_shader_mul_mat4_vec4(v0, t_5);
S_vec4 t_7 = v1.f3;
S_vec4 t_8 = f_shader_mul_mat4_vec4(v0, t_7);
return ((S_mat4){ .f0 = t_2, .f1 = t_4, .f2 = t_6, .f3 = t_8 });
}
static inline float f_shader_fn_clamp_float_float_float(float v0, float v1, float v2) {
float t_1 = tn_max_f32(v0, v1);
float t_2 = tn_min_f32(t_1, v2);
return t_2;
}
static inline int64_t f_shader_cvt_u32_int(int32_t v0) {
return (((int64_t)((int64_t)v0)) & INT64_C(4294967295));
}
static inline int64_t f_shader_cvt_u32_i64(tn_i128 v0) {
tn_i128 t_1 = (((tn_i128)v0) & ((tn_i128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(4294967295))));
if (__builtin_expect((tn_u128)(int64_t)t_1 != (tn_u128)t_1, 0)) tn_no_fit(t_1, t_1 < 0, 6, 16777217);
return ((int64_t)t_1);
}
static inline float f_shader_at_vec4(S_vec4 v0, int32_t v1) {
if ((v1 == 0)) {
float t_1 = v0.f0;
return t_1;
}
if ((v1 == 1)) {
float t_2 = v0.f1;
return t_2;
}
if ((v1 == 2)) {
float t_3 = v0.f2;
return t_3;
}
float t_4 = v0.f3;
return t_4;
}
static inline S_vec4 f_shader_at_mat4(S_mat4 v0, int32_t v1) {
if ((v1 == 0)) {
S_vec4 t_1 = v0.f0;
return t_1;
}
if ((v1 == 1)) {
S_vec4 t_2 = v0.f1;
return t_2;
}
if ((v1 == 2)) {
S_vec4 t_3 = v0.f2;
return t_3;
}
S_vec4 t_4 = v0.f3;
return t_4;
}
static inline S_vec4 f_shader_add_vec4_vec4(S_vec4 v0, S_vec4 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
float t_7 = v0.f3;
float t_8 = v1.f3;
return ((S_vec4){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6), .f3 = (t_7 + t_8) });
}
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vec3){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6) });
}
static inline int64_t f_fx_arena_of_lambda(void * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_fx_arena_Arena * t_1 = *(S_fx_arena_Arena * *)((char *)v0 + 8);
tn_ks = ks; tn_ksd = 0;
int64_t t_2 = f_operate_fx_arena(t_1, v1, v2, v3, v4, v5);
return t_2;
}
static inline int64_t f_fx_emitter_of_lambda(void * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_fx_emitter_Emitter * t_1 = *(S_fx_emitter_Emitter * *)((char *)v0 + 8);
tn_ks = ks; tn_ksd = 0;
int64_t t_2 = f_operate_fx_emitter(t_1, v1, v2, v3, v4, v5);
return t_2;
}
typedef uint8_t ArenaDo;
enum { ArenaDo_FACTS = 0, ArenaDo_ADD = 1, ArenaDo_MOVE = 2, ArenaDo_REMOVE = 3, ArenaDo_UPDATE = 4, ArenaDo_PREPARE = 5, ArenaDo_SHOW = 6, ArenaDo_LOOK_AT = 7, ArenaDo_LOOK_OF = 8, ArenaDo_SET_LOOK = 9, ArenaDo_FLOW_AT = 10, ArenaDo_FLOW_OF = 11, ArenaDo_SET_FLOW = 12, ArenaDo_BYTES = 13, ArenaDo_CLOSE = 14 };
typedef uint8_t EmitterDo;
enum { EmitterDo_FACTS = 0, EmitterDo_EMIT = 1, EmitterDo_KILL = 2, EmitterDo_UPDATE = 3, EmitterDo_SORT_VIEW = 4, EmitterDo_SEE = 5, EmitterDo_SCALE = 6, EmitterDo_PULL = 7, EmitterDo_GO_TO = 8, EmitterDo_MOVE = 9, EmitterDo_POLL = 10, EmitterDo_HIT = 11, EmitterDo_FORGET_HITS = 12, EmitterDo_SHOW = 13, EmitterDo_SET_LOOK = 14, EmitterDo_SET_FLOW = 15, EmitterDo_COLLECT = 16, EmitterDo_STOP_EFFECT = 17, EmitterDo_BYTES = 18, EmitterDo_CLOSE = 19 };
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_ArenaDo_ptr_long_long_ptr__long
#define FL_TYPE_fl_fn_ArenaDo_ptr_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, ArenaDo, void *, int64_t, int64_t, void *); void *ctx; } fl_fn_ArenaDo_ptr_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ArenaDo_ptr_long_long_ptr__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_EmitterDo_ptr_long_long_ptr__long
#define FL_TYPE_fl_fn_EmitterDo_ptr_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, EmitterDo, void *, int64_t, int64_t, void *); void *ctx; } fl_fn_EmitterDo_ptr_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_EmitterDo_ptr_long_long_ptr__long) == FL_ALIGNOF(void *));
#endif
int32_t nemi_fdg_fx_backend(void *door, int32_t prefers, int64_t needs, int64_t count);
bool nemi_fdg_fx_backend_is_gpu(int32_t chosen);
fl_str nemi_fdg_fx_backend_text(int32_t chosen);
fl_str nemi_fdg_fx_arena_error(int32_t code);
fl_fn_ArenaDo_ptr_long_long_ptr__long nemi_fdg_fx_arena(void *door, void *host, int32_t count, bool feedback, bool packs, void *move_kernel, void *pack_kernel, int32_t shared_move, int32_t shared_pack, fl_arr_f32 look, fl_arr_f32 env);
fl_str nemi_fdg_fx_emitter_status(int32_t code);
int64_t nemi_fdg_fx_emitter_needs(int64_t features, bool adds, bool sorts, bool unsorted);
fl_fn_EmitterDo_ptr_long_long_ptr__long nemi_fdg_fx_emitter(void *door, void *host, void *move_kernel, void *sort_kernel, void *pack_kernel, int32_t shared_move, int32_t shared_sort, int32_t shared_pack, fl_arr_long wish, fl_arr_f32 look, fl_arr_f32 env, fl_arr_long before);
static int64_t fl_shim_b748e60d(void *ctx, ArenaDo a0, void * a1, int64_t a2, int64_t a3, void * a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t x = ((int64_t (*)(void *, uint8_t, void *, int64_t, int64_t, void *))*(void **)ctx)(ctx, (uint8_t)(a0), (void *)(a1), (int64_t)(a2), (int64_t)(a3), (void *)(a4));
		tn_lib_ok();
		int64_t r = (int64_t)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int64_t r;
	memset(&r, 0, sizeof r);
	return r;
}
static int64_t fl_shim_3b3d517d(void *ctx, EmitterDo a0, void * a1, int64_t a2, int64_t a3, void * a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t x = ((int64_t (*)(void *, uint8_t, void *, int64_t, int64_t, void *))*(void **)ctx)(ctx, (uint8_t)(a0), (void *)(a1), (int64_t)(a2), (int64_t)(a3), (void *)(a4));
		tn_lib_ok();
		int64_t r = (int64_t)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int64_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_fx_backend(void *fl_a0, int32_t fl_a1, int64_t fl_a2, int64_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int32_t x = f_fx_backend_of(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_fx_backend_is_gpu(int32_t fl_a0) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_fx_backend_is_gpu((int32_t)(fl_a0));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) fl_str nemi_fdg_fx_backend_text(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_fx_backend_text(q0);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_fx_arena_error(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_fx_arena_error(q0);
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
__attribute__((visibility("default"))) fl_fn_ArenaDo_ptr_long_long_ptr__long nemi_fdg_fx_arena(void *fl_a0, void *fl_a1, int32_t fl_a2, bool fl_a3, bool fl_a4, void *fl_a5, void *fl_a6, int32_t fl_a7, int32_t fl_a8, fl_arr_f32 fl_a9, fl_arr_f32 fl_a10) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q1 = (void *)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		void * q5 = (void *)(fl_a5);
		void * q6 = (void *)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int32_t q8 = (int32_t)(fl_a8);
		int room = tn_lib_room(2);
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(float));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(float));
		void * x = f_fx_arena_of(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10);
		tn_lib_ok();
		fl_fn_ArenaDo_ptr_long_long_ptr__long r = (fl_fn_ArenaDo_ptr_long_long_ptr__long){ fl_shim_b748e60d, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_ArenaDo_ptr_long_long_ptr__long r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_fx_emitter_status(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_fx_emitter_status(q0);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_fx_emitter_needs(int64_t fl_a0, bool fl_a1, bool fl_a2, bool fl_a3) {
	{
		tn_lib_ok(); // a short call
		int64_t x = f_fx_emitter_needs((int64_t)(fl_a0), (uint8_t)((fl_a1) != 0), (uint8_t)((fl_a2) != 0), (uint8_t)((fl_a3) != 0));
		return (int64_t)(x);
	}
}
__attribute__((visibility("default"))) fl_fn_EmitterDo_ptr_long_long_ptr__long nemi_fdg_fx_emitter(void *fl_a0, void *fl_a1, void *fl_a2, void *fl_a3, void *fl_a4, int32_t fl_a5, int32_t fl_a6, int32_t fl_a7, fl_arr_long fl_a8, fl_arr_f32 fl_a9, fl_arr_f32 fl_a10, fl_arr_long fl_a11) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q1 = (void *)(fl_a1);
		void * q2 = (void *)(fl_a2);
		void * q3 = (void *)(fl_a3);
		void * q4 = (void *)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int room = tn_lib_room(4);
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(int64_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(float));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(float));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(int64_t));
		void * x = f_fx_emitter_of(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11);
		tn_lib_ok();
		fl_fn_EmitterDo_ptr_long_long_ptr__long r = (fl_fn_EmitterDo_ptr_long_long_ptr__long){ fl_shim_3b3d517d, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_EmitterDo_ptr_long_long_ptr__long r;
	memset(&r, 0, sizeof r);
	return r;
}
