// 32-bit float loops for every instruction set, written once. The float twin of Int32Kernels.inl, used the same way:
//
//   #define AIVERSE_KERNELS "engine/render/neural/NeuralSurfaceKernels.inl"
//   #include "engine/core/simd/Float32Kernels.inl"
//
// The file writes `KERNEL void name(...)` with V, kLanes and LOAD STORE SET ADD MUL. There is no fused multiply-add on purpose:
// the results are the same bits on every machine.
#if defined(AIVERSE_SIMD_SSE2)
namespace sse2 {
constexpr int kLanes = 4;
using V = __m128;
#define KERNEL static
#define LOAD _mm_loadu_ps
#define STORE _mm_storeu_ps
#define SET _mm_set1_ps
#define ADD _mm_add_ps
#define MUL _mm_mul_ps
#include AIVERSE_KERNELS
#undef KERNEL
#undef LOAD
#undef STORE
#undef SET
#undef ADD
#undef MUL
}
#endif
#if defined(AIVERSE_SIMD_AVX2)
namespace avx2 {
constexpr int kLanes = 8;
using V = __m256;
#define KERNEL AIVERSE_SIMD_TARGET_AVX2 static
#define LOAD _mm256_loadu_ps
#define STORE _mm256_storeu_ps
#define SET _mm256_set1_ps
#define ADD _mm256_add_ps
#define MUL _mm256_mul_ps
#include AIVERSE_KERNELS
#undef KERNEL
#undef LOAD
#undef STORE
#undef SET
#undef ADD
#undef MUL
}
#endif
#if defined(AIVERSE_SIMD_NEON) || defined(AIVERSE_SIMD_WASM128)
namespace wide {
constexpr int kLanes = 4;
#if defined(AIVERSE_SIMD_NEON)
using V = float32x4_t;
#define KERNEL AIVERSE_SIMD_NO_CONTRACT static
#define LOAD vld1q_f32
#define STORE vst1q_f32
#define SET vdupq_n_f32
#define ADD vaddq_f32
#define MUL vmulq_f32
#else
using V = v128_t;
#define KERNEL static
#define LOAD wasm_v128_load
#define STORE wasm_v128_store
#define SET wasm_f32x4_splat
#define ADD wasm_f32x4_add
#define MUL wasm_f32x4_mul
#endif
#include AIVERSE_KERNELS
#undef KERNEL
#undef LOAD
#undef STORE
#undef SET
#undef ADD
#undef MUL
}
#endif
#undef AIVERSE_KERNELS
