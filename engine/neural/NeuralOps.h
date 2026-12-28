// SYNAPSE (engine/neural): the steps of a planned network and what runs them on the CPU.
//
// The kernels are engine/fledge/neural.fdg, their GPU twin is GpuNeural.h. A step reads and writes two flat memories: W (constants: weights,
// folded tensors) and A (activations and scratch). StepParams::slot[k] is the element offset of operand k; bit kSlotConst set means the
// operand lives in W. What the numbers `i` and `f` of a kernel mean stands at its function in neural.fdg. The planner folds constant
// subgraphs (shape arithmetic) with the same kernels in double.
//
// GPU-TWIN catalog ids: neural.gemm (MatMul), neural.conv (Conv, ConvTranspose), neural.pointwise (Pointwise, Random),
// neural.reduce (Pool, RowStats, RowApply, Reduce, CumSum), neural.layout (Copy, Gather, Pad, Resize, GatherElements,
// GatherND, ScatterND, NonZero), neural.recurrent (LstmStep, GruStep). The check is Tolerance (docs/neural.md).
// The kernels of whole numbers (neural.int_gemm, neural.quantize) are for the deterministic numeric mode: 8-bit values stand in the arena
// as floats, sums are int32 and out = zp + round_half_up(sum * M / 2^n), so every machine gives the same bits (BitExact).
#pragma once
#include "engine/fledge/Neural.h"
#include <array>
#include <cstdint>
#include <cstring>
#include <span>

namespace nemi::neural {

inline constexpr int kMaxRank = 8;
inline constexpr uint32_t kSlotConst = 0x80000000u;

enum class Kernel : uint32_t {
    None = 0,
    Pointwise,      // up to 3 broadcast inputs -> out
    MatMul,         // batched (A x B) * alpha + beta * C, optional post activation
    Conv,           // 2D (1D as H = 1) grouped / dilated convolution, optional post activation
    ConvTranspose,  // 2D (1D as H = 1) transposed convolution
    Pool,           // max / average pooling
    RowStats,       // per row: softmax (max, sum) or normalization (mean, inverse std) into scratch
    RowApply,       // per element: apply row statistics (softmax, log softmax, layer / instance norm)
    Reduce,         // reduce over a set of axes (sum, mean, max, min, prod, sum of squares, L1, L2, argmax, argmin)
    Copy,           // strided region copy (transpose, slice, concat part, expand, depth to space)
    Gather,         // gather along an axis with an index tensor
    Pad,            // constant / reflect / edge padding
    Resize,         // nearest / linear resize of the last two axes
    LstmStep,       // one time step of one LSTM direction
    GruStep,        // one time step of one GRU direction
    Quantize,       // QuantizeLinear / DequantizeLinear (bit-exact)
    QMatMul,        // QLinearMatMul: int8 / uint8 x int8 / uint8 -> int32, integer requantization (bit-exact)
    QConv,          // QLinearConv (bit-exact)
    GatherElements, // gather with a per-element index along one axis
    GatherND,       // gather index tuples (batch dims, inner block)
    ScatterND,      // data with index-tuple updates (none / add / mul / max / min), per output element
    CumSum,         // inclusive / exclusive, forward / reverse prefix sum along one axis
    NonZero,        // coordinates of the non-zero elements, [rank, count]
    Random,         // counter-based normal / uniform numbers (seed, element index)
    Count
};

enum class PwOp : int32_t {
    Identity = 0, Add, Sub, Mul, Div, DivInt, Pow, Max, Min, PRelu, Equal, Less, Greater, LessOrEqual, GreaterOrEqual,
    And, Or, Mod, Where, MulAdd,
    // unary
    Relu, LeakyRelu, Sigmoid, Tanh, Gelu, GeluTanh, Elu, Selu, HardSigmoid, HardSwish, Clip, Sqrt, Exp, Log, Neg, Abs,
    Reciprocal, Erf, Softplus, Not, Floor, Ceil, Round, Trunc, Sin, Cos, Sign, Mish, Softsign, Atan,
    Count
};

inline constexpr bool pwUnary(PwOp op) { return op >= PwOp::Relu || op == PwOp::Identity; }

// Fixed-size parameter block shared with the GPU twin (uploaded as one uniform / push block per dispatch).
struct alignas(16) StepParams {
    uint32_t count = 0;                // output elements (threads)
    uint32_t kernel = 0;               // Kernel
    uint32_t pad0 = 0, pad1 = 0;
    std::array<uint32_t, 8> slot{};    // operand offsets (| kSlotConst for W)
    std::array<int32_t, 64> i{};       // kernel-specific integers
    std::array<float, 8> f{};          // kernel-specific floats
};
static_assert(sizeof(StepParams) == 16 + 32 + 256 + 32);

template <class T> struct StepMemory {
    std::span<const T> w;
    std::span<T> a;
};

template <class T> inline fledge::neural::Step<T> kernelStep(const StepParams& p, const StepMemory<T>& m) {
    return {m.w, m.a, p.slot, p.i, p.f, p.kernel, p.count};
}
// One whole step on this thread.
template <class T> inline void runStep(const StepParams& p, const StepMemory<T>& m) { fledge::neural::run(kernelStep(p, m)); }

// A real multiplier as m / 2^n for the kernels of whole numbers, and int32 values that stand in W bit for bit.
inline fledge::neural::Factor quantizeMultiplier(double r) { return fledge::neural::factor(r); }
inline float fromBitsI(int32_t v) { float f; std::memcpy(&f, &v, 4); return f; }

// Catalog id of the GPU twin that runs a kernel (engine/compute/ComputeTwinCatalog.h).
inline constexpr const char* kernelTwinId(Kernel k) {
    switch (k) {
    case Kernel::MatMul: return "neural.gemm";
    case Kernel::Conv: case Kernel::ConvTranspose: return "neural.conv";
    case Kernel::Pointwise: case Kernel::Random: return "neural.pointwise";
    case Kernel::Pool: case Kernel::RowStats: case Kernel::RowApply: case Kernel::Reduce: case Kernel::CumSum: return "neural.reduce";
    case Kernel::Copy: case Kernel::Gather: case Kernel::Pad: case Kernel::Resize: case Kernel::GatherElements:
    case Kernel::GatherND: case Kernel::ScatterND: case Kernel::NonZero: return "neural.layout";
    case Kernel::LstmStep: case Kernel::GruStep: return "neural.recurrent";
    case Kernel::Quantize: return "neural.quantize";
    case Kernel::QMatMul: case Kernel::QConv: return "neural.int_gemm";
    default: return "";
    }
}

}  // namespace nemi::neural
