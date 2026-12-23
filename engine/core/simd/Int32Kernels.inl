// 32-bit integer loops for every instruction set, written once. In a .cpp, inside its namespace:
//
//   #define AIVERSE_KERNELS "engine/world/heat/HeatKernels.inl"
//   #include "engine/core/simd/Int32Kernels.inl"
//
// gives the kernels of that file in the namespaces sse2, avx2 and wide (NEON or WebAssembly). The file writes `KERNEL void name(...)`
// with V, kLanes and LOAD STORE SET ADD SUB MUL SRA AND GREATER PICK MIN MAX. Pick one with simd::simdResolve.
#if defined(AIVERSE_SIMD_SSE2)
namespace sse2 {
constexpr int kLanes = 4;
using V = __m128i;
inline V mul(V a, V b) {            // low 32 bits: the same for signed and unsigned
    const V even = _mm_mul_epu32(a, b), odd = _mm_mul_epu32(_mm_srli_si128(a, 4), _mm_srli_si128(b, 4));
    return _mm_unpacklo_epi32(_mm_shuffle_epi32(even, 0x08), _mm_shuffle_epi32(odd, 0x08));
}
inline V pick(V mask, V a, V b) { return _mm_or_si128(_mm_and_si128(mask, a), _mm_andnot_si128(mask, b)); }
#define KERNEL static
#define LOAD(p) _mm_loadu_si128(reinterpret_cast<const __m128i*>(p))
#define STORE(p, v) _mm_storeu_si128(reinterpret_cast<__m128i*>(p), v)
#define SET(v) _mm_set1_epi32(v)
#define ADD _mm_add_epi32
#define SUB _mm_sub_epi32
#define MUL mul
#define SRA _mm_srai_epi32
#define AND _mm_and_si128
#define GREATER _mm_cmpgt_epi32
#define PICK pick
#define MIN(a, b) pick(_mm_cmpgt_epi32(a, b), b, a)
#define MAX(a, b) pick(_mm_cmpgt_epi32(a, b), a, b)
#include AIVERSE_KERNELS
#undef KERNEL
#undef LOAD
#undef STORE
#undef SET
#undef ADD
#undef SUB
#undef MUL
#undef SRA
#undef AND
#undef GREATER
#undef PICK
#undef MIN
#undef MAX
}
#endif
#if defined(AIVERSE_SIMD_AVX2)
namespace avx2 {
constexpr int kLanes = 8;
using V = __m256i;
#define KERNEL AIVERSE_SIMD_TARGET_AVX2 static
#define LOAD(p) _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p))
#define STORE(p, v) _mm256_storeu_si256(reinterpret_cast<__m256i*>(p), v)
#define SET(v) _mm256_set1_epi32(v)
#define ADD _mm256_add_epi32
#define SUB _mm256_sub_epi32
#define MUL _mm256_mullo_epi32
#define SRA _mm256_srai_epi32
#define AND _mm256_and_si256
#define GREATER _mm256_cmpgt_epi32
#define PICK(m, a, b) _mm256_blendv_epi8(b, a, m)
#define MIN _mm256_min_epi32
#define MAX _mm256_max_epi32
#include AIVERSE_KERNELS
#undef KERNEL
#undef LOAD
#undef STORE
#undef SET
#undef ADD
#undef SUB
#undef MUL
#undef SRA
#undef AND
#undef GREATER
#undef PICK
#undef MIN
#undef MAX
}
#endif
#if defined(AIVERSE_SIMD_NEON) || defined(AIVERSE_SIMD_WASM128)
namespace wide {
constexpr int kLanes = 4;
#define KERNEL static
#if defined(AIVERSE_SIMD_NEON)
using V = int32x4_t;
#define LOAD vld1q_s32
#define STORE vst1q_s32
#define SET vdupq_n_s32
#define ADD vaddq_s32
#define SUB vsubq_s32
#define MUL vmulq_s32
#define SRA vshrq_n_s32
#define AND vandq_s32
#define GREATER(a, b) vreinterpretq_s32_u32(vcgtq_s32(a, b))
#define PICK(m, a, b) vbslq_s32(vreinterpretq_u32_s32(m), a, b)
#define MIN vminq_s32
#define MAX vmaxq_s32
#else
using V = v128_t;
#define LOAD wasm_v128_load
#define STORE wasm_v128_store
#define SET wasm_i32x4_splat
#define ADD wasm_i32x4_add
#define SUB wasm_i32x4_sub
#define MUL wasm_i32x4_mul
#define SRA wasm_i32x4_shr
#define AND wasm_v128_and
#define GREATER wasm_i32x4_gt
#define PICK(m, a, b) wasm_v128_bitselect(a, b, m)
#define MIN wasm_i32x4_min
#define MAX wasm_i32x4_max
#endif
#include AIVERSE_KERNELS
#undef KERNEL
#undef LOAD
#undef STORE
#undef SET
#undef ADD
#undef SUB
#undef MUL
#undef SRA
#undef AND
#undef GREATER
#undef PICK
#undef MIN
#undef MAX
}
#endif
#undef AIVERSE_KERNELS
