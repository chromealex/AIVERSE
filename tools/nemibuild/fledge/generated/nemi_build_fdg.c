// Made by tools/fledge/generate.py from tools/nemibuild/fledge. Do not edit.
#if __SIZEOF_POINTER__ != 8
#error "only for computers with 64 bits"
#endif
#define TN_ONE
#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#pragma GCC optimize("fp-contract=off") // gcc ignores the standard one
#if defined(_WIN32) && !defined(__OPTIMIZE__)
#define TN_NO_AVX2 // 32-byte values on a stack aligned to 16 crash (gcc bug 54412); our builds have UNALIGNED
#endif
#endif
#ifdef __clang__
#define TN_LANEWISE(v, s) (v)
#else
#define TN_LANEWISE(v, s) s
#endif
#ifdef __clang__
#define TN_UNROLL _Pragma("clang loop unroll(full)")
#else
#define TN_UNROLL
#endif
// Fledge runtime. Linked into the compiler (fledge run/test), into `fledge build`
// binaries, and pasted into the C file that `fledge build --release` compiles.
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#if defined(__APPLE__) && !defined(_XOPEN_SOURCE)
#define _XOPEN_SOURCE 700 // for ucontext_t
#define _DARWIN_C_SOURCE  // and still everything else (MAP_ANONYMOUS, memmem, sigaltstack)
#endif
#if defined(_WIN32) && !defined(__USE_MINGW_ANSI_STDIO)
#define __USE_MINGW_ANSI_STDIO 1 // printf as C99 says, not as msvcrt does
#endif
#if defined(_WIN32) && defined(__aarch64__) && !defined(__USE_MINGW_SETJMP_NON_SEH)
// Ask MinGW for its matched ARM64 pair. The UCRT has no x64-style _setjmp
// on ARM64, and SEH cannot unwind through JIT frames.
#define __USE_MINGW_SETJMP_NON_SEH 1
#endif
#include <stddef.h>
#include <setjmp.h>
#ifndef __wasi__
#include <signal.h>
#endif
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifdef __linux__
#include <stdio_ext.h>
#endif
#include <unistd.h>
#include <float.h>
#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#ifdef _WIN32
// Windows (MinGW-w64 gcc): the Win32 API instead of signals, mmap and pthreads; see the shims below.
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#define NOGDI
#define NOUSER
#define NOMINMAX
#define NOSERVICE
#define NOMCX
#define NOIME
#include <windows.h>
#include <io.h>
#include <direct.h>
#include <wchar.h>
#include <shellapi.h>
#undef far // macros of old Windows that clash with names in C code
#undef near
#elif defined(__wasi__)
// WebAssembly with WASI (`fledge build --target wasm32-wasi`, experimental, see spec/wasm.md): no signals, mmap,
// rlimits or ucontext, and one thread. setjmp/longjmp come from wasm exceptions (-mllvm -wasm-enable-sjlj).
#include <pthread.h>
#include <sched.h>
typedef struct { void *ss_sp; int ss_flags; size_t ss_size; } stack_t;
#define SS_DISABLE 4
static inline int sigaltstack(const stack_t *a, stack_t *b) { (void)a; (void)b; return 0; }
struct rlimit { unsigned long long rlim_cur, rlim_max; };
#define RLIMIT_STACK 3
#define RLIM_INFINITY (~0ULL)
static inline int getrlimit(int r, struct rlimit *l) { (void)r; (void)l; return -1; }
#define sigjmp_buf jmp_buf
#ifndef _REENTRANT // one thread: the libc of Rust (tools/play) has no locks for files
#define flockfile(f) ((void)(f))
#define funlockfile(f) ((void)(f))
#endif
#define sigsetjmp(b, mask) setjmp(b)
#define siglongjmp longjmp
#else
#include <pthread.h>
#include <sched.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <poll.h>
#include <ucontext.h>
#endif
#ifdef __APPLE__
#include <sys/sysctl.h>
#include <crt_externs.h>
#endif
#ifdef __linux__
#include <sys/syscall.h>
#endif
#ifdef __APPLE__
// without the signal mask: setjmp and longjmp of macOS save and set it with calls of the system, and for all threads
#undef setjmp
#undef longjmp
#define setjmp _setjmp
#define longjmp _longjmp
#endif
// x < y of floats, where y or x may be a constant zero. Clang for arm64 makes fminnm and fmaxnm of selects like
// `x < 0.0 ? x : 0.0` (seen in Apple clang 17 and LLVM 22; not of <= and >=), and those give -0.0 for the x -0.0 where
// the select gives 0.0. The comparison with the smallest number next to 0 is the same one, and stays a select.
#if defined(__aarch64__) && defined(__clang__)
#define TN_ZERO(x) (__builtin_constant_p(x) && (x) == 0)
#else
#define TN_ZERO(x) 0
#endif
static inline __attribute__((always_inline, unused)) int tn_lt_f64(double x, double y) { return TN_ZERO(y) ? x <= -0x1p-1074 : TN_ZERO(x) ? y >= 0x1p-1074 : x < y; }
static inline __attribute__((always_inline, unused)) double tn_min_f64(double x, double y) { return tn_lt_f64(y, x) ? y : x; }
static inline __attribute__((always_inline, unused)) double tn_max_f64(double x, double y) { return tn_lt_f64(x, y) ? y : x; }
static inline __attribute__((always_inline, unused)) int tn_lt_f32(float x, float y) { return TN_ZERO(y) ? x <= -0x1p-149f : TN_ZERO(x) ? y >= 0x1p-149f : x < y; }
static inline __attribute__((always_inline, unused)) float tn_min_f32(float x, float y) { return tn_lt_f32(y, x) ? y : x; }
static inline __attribute__((always_inline, unused)) float tn_max_f32(float x, float y) { return tn_lt_f32(x, y) ? y : x; }
#ifdef _WIN32
// setjmp that does not unwind: longjmp then works across JIT code, which has no unwind tables, and from the
// exception handler.
#if defined(__x86_64__)
#undef setjmp
// Own code, since longjmp of the C library ends a process that has Control Flow Guard (.NET has) when the target is in
// a library without its tables, as ours are: STATUS_STACK_BUFFER_OVERRUN. The same record as _JUMP_BUFFER; its first
// field, unused without unwinding, holds the shadow stack pointer (0: the thread has none), and longjmp drops what is above it.
#undef longjmp
#ifdef __clang__
#define TN_JMP_FN static __attribute__((naked, noinline, unused))
#else
#define TN_JMP_FN static __attribute__((naked, noinline, noipa, unused))
#endif
TN_JMP_FN __attribute__((returns_twice)) int tn_setjmp(jmp_buf b) {
    __asm__("xorl %edx, %edx\n\t"
            ".byte 0xf3, 0x48, 0x0f, 0x1e, 0xca\n\t" // rdsspq %rdx; does nothing on a processor without shadow stacks
            "movq %rdx, (%rcx)\n\t"
            "movq %rbx, 8(%rcx)\n\t"
            "leaq 8(%rsp), %rdx\n\t" // rsp after the return
            "movq %rdx, 16(%rcx)\n\t"
            "movq %rbp, 24(%rcx)\n\t"
            "movq %rsi, 32(%rcx)\n\t"
            "movq %rdi, 40(%rcx)\n\t"
            "movq %r12, 48(%rcx)\n\t"
            "movq %r13, 56(%rcx)\n\t"
            "movq %r14, 64(%rcx)\n\t"
            "movq %r15, 72(%rcx)\n\t"
            "movq (%rsp), %rdx\n\t"
            "movq %rdx, 80(%rcx)\n\t"
            "stmxcsr 88(%rcx)\n\t"
            "fnstcw 92(%rcx)\n\t"
            "movups %xmm6, 96(%rcx)\n\t"
            "movups %xmm7, 112(%rcx)\n\t"
            "movups %xmm8, 128(%rcx)\n\t"
            "movups %xmm9, 144(%rcx)\n\t"
            "movups %xmm10, 160(%rcx)\n\t"
            "movups %xmm11, 176(%rcx)\n\t"
            "movups %xmm12, 192(%rcx)\n\t"
            "movups %xmm13, 208(%rcx)\n\t"
            "movups %xmm14, 224(%rcx)\n\t"
            "movups %xmm15, 240(%rcx)\n\t"
            "xorl %eax, %eax\n\t"
            "ret");
}
TN_JMP_FN __attribute__((noreturn)) void tn_longjmp(jmp_buf b, int v) {
    __asm__("movl %edx, %eax\n\t"
            "movq (%rcx), %r8\n\t"
            "testq %r8, %r8\n\t"
            "jz 2f\n\t"
            "xorl %edx, %edx\n\t"
            ".byte 0xf3, 0x48, 0x0f, 0x1e, 0xca\n\t" // rdsspq %rdx
            "testq %rdx, %rdx\n\t"
            "jz 2f\n\t"
            "addq $8, %r8\n\t" // and the return address of tn_setjmp
            "subq %rdx, %r8\n\t"
            "jbe 2f\n\t"
            "shrq $3, %r8\n"
            "1:\n\t"
            "movl $255, %edx\n\t" // incsspq takes at most 255 entries
            "cmpq %rdx, %r8\n\t"
            "cmovbq %r8, %rdx\n\t"
            ".byte 0xf3, 0x48, 0x0f, 0xae, 0xea\n\t" // incsspq %rdx
            "subq %rdx, %r8\n\t"
            "jnz 1b\n"
            "2:\n\t"
            "movq 8(%rcx), %rbx\n\t"
            "movq 24(%rcx), %rbp\n\t"
            "movq 32(%rcx), %rsi\n\t"
            "movq 40(%rcx), %rdi\n\t"
            "movq 48(%rcx), %r12\n\t"
            "movq 56(%rcx), %r13\n\t"
            "movq 64(%rcx), %r14\n\t"
            "movq 72(%rcx), %r15\n\t"
            "ldmxcsr 88(%rcx)\n\t"
            "fnclex\n\t"
            "fldcw 92(%rcx)\n\t"
            "movups 96(%rcx), %xmm6\n\t"
            "movups 112(%rcx), %xmm7\n\t"
            "movups 128(%rcx), %xmm8\n\t"
            "movups 144(%rcx), %xmm9\n\t"
            "movups 160(%rcx), %xmm10\n\t"
            "movups 176(%rcx), %xmm11\n\t"
            "movups 192(%rcx), %xmm12\n\t"
            "movups 208(%rcx), %xmm13\n\t"
            "movups 224(%rcx), %xmm14\n\t"
            "movups 240(%rcx), %xmm15\n\t"
            "movq 80(%rcx), %rdx\n\t"
            "movq 16(%rcx), %rsp\n\t"
            "jmpq *%rdx");
}
_Static_assert(sizeof(jmp_buf) >= 256, "tn_setjmp writes 256 bytes");
#define setjmp(b) tn_setjmp(b)
#define longjmp(b, v) tn_longjmp((b), (v))
#endif
#define sigjmp_buf jmp_buf
#define sigsetjmp(b, mask) setjmp(b)
#define siglongjmp longjmp
// the few pthread functions the runtime uses, as slim reader/writer locks and condition variables
#define pthread_mutex_t SRWLOCK
#define pthread_cond_t CONDITION_VARIABLE
#define PTHREAD_MUTEX_INITIALIZER SRWLOCK_INIT
#define PTHREAD_COND_INITIALIZER CONDITION_VARIABLE_INIT
#define pthread_mutex_lock AcquireSRWLockExclusive
#define pthread_mutex_unlock ReleaseSRWLockExclusive
#define pthread_cond_wait(c, m) SleepConditionVariableSRW((c), (m), INFINITE, 0)
#define pthread_cond_signal WakeConditionVariable
#define pthread_cond_broadcast WakeAllConditionVariable
// and those of threads (spec/concurrency.md): see also tn_thread and tn_own_thread
#define pthread_cond_init(c, a) InitializeConditionVariable(c)
#define pthread_cond_destroy(c) ((void)(c))
#define pthread_mutex_destroy(m) ((void)(m))
#define sched_yield() SwitchToThread()
#define flockfile _lock_file
#define funlockfile _unlock_file
#define pthread_once_t INIT_ONCE
#define PTHREAD_ONCE_INIT INIT_ONCE_STATIC_INIT
static BOOL CALLBACK tn_once_run(PINIT_ONCE o, PVOID f, PVOID *c) { (void)o; (void)c; ((void (*)(void))(uintptr_t)f)(); return TRUE; }
#define pthread_once(o, f) InitOnceExecuteOnce((o), tn_once_run, (PVOID)(uintptr_t)(f), NULL)
#ifndef O_CLOEXEC
#define O_CLOEXEC 0
#endif
#define putc_unlocked _putc_nolock
static void *tn_memmem(const void *h, size_t hn, const void *n, size_t nn) {
    const char *a = h, *end = a + hn, *b = n;
    if (!nn) return (void *)a;
    while ((size_t)(end - a) >= nn) {
        a = memchr(a, b[0], (size_t)(end - a) - nn + 1);
        if (!a) return 0;
        if (memcmp(a, b, nn) == 0) return (void *)a;
        a++;
    }
    return 0;
}
#define memmem tn_memmem
#endif

// How the runtime is compiled. TN marks functions that generated code and the compiler call, TN_VAR state
// that all of them share, TN_INIT the start value of such state.
// - as a library (fledge run/test, fledge build): plain functions, private state;
// - TN_UNIT_RT: as the runtime unit of a release build, which compiles generated C in several units;
// - TN_UNIT: pasted in front of such a unit of generated C. The unit gets its own copies of the functions
//   it uses, so clang can inline and specialise them; all state is in the runtime unit;
// - TN_ONE: the whole program in one file of C;
// - TN_EXT: a unit of a program that calls the runtime library (`build --release --shared-runtime`): the
//   functions are only declared (cgen::runtime_decls), the library is this file with TN_UNIT_RT and TN_SHARED.
#if defined(TN_UNIT_RT)
#ifdef TN_SHARED // the runtime library of --shared-runtime: programs call its functions
#define TN __attribute__((visibility("default")))
#else
#define TN __attribute__((visibility("hidden")))
#endif
#define TN_INLINE TN
#define TN_VAR
#define TN_INIT(...) = __VA_ARGS__
#elif defined(TN_ONE) // everything in one file (--emit-c)
#define TN static __attribute__((unused))
#define TN_INLINE TN __attribute__((always_inline)) inline
#define TN_VAR static
#define TN_INIT(...) = __VA_ARGS__
#elif defined(TN_EXT)
#define TN extern
#define TN_INLINE static __attribute__((unused, always_inline)) inline
#define TN_VAR extern
#define TN_INIT(...)
#ifndef TN_UNIT
#define TN_UNIT // otherwise as a unit
#endif
#elif defined(TN_UNIT)
#define TN static __attribute__((unused))
#define TN_INLINE TN __attribute__((always_inline)) inline
#define TN_VAR extern
#define TN_INIT(...)
#else
#define TN
#define TN_INLINE
#define TN_VAR static
#define TN_INIT(...) = __VA_ARGS__
#define TN_LIB 1 // the runtime library of the compiler and of libfledge: also what embed.rs needs
#endif

#define TN_LIKELY(x) __builtin_expect(!!(x), 1)
#define TN_COLD __attribute__((noinline, cold))
// Rare code (errors, slow paths, cleanup): a unit calls the one of the runtime unit instead of compiling a copy of
// its own, which made most of the code of each unit and of the time to compile it (bench/big). Only declared in a
// unit (gnu_inline: the body is not compiled there), whole in the runtime unit and in one file.
#if defined(TN_UNIT)
#define TN_FAR extern inline __attribute__((gnu_inline, noinline))
#elif defined(TN_ONE)
#define TN_FAR static __attribute__((unused, noinline))
#else
#define TN_FAR TN __attribute__((noinline))
#endif
// Thread-local state. On macOS each `__thread` variable needs a descriptor that dyld writes at the start, so a
// program that has any gets a page of writable data of its own: 16 KB more on disk. So the runtime (of programs,
// of libraries and of `fledge run`) keeps all of it in one block for each thread instead, made at the first use and found through one pthread key: the same work as the lookup of a `__thread` variable. Each
// variable keeps its name (a macro); a new one needs its field in `struct tn_tlb` at the end of this file.
#if defined(__APPLE__)
#define TN_TLB 1
#define TN_TLS(T, n, d) static inline __attribute__((always_inline)) T (*tn_tl_##n(void)) d;
#define TN_TLS_STATIC TN_TLS
#define TN_INIT_SYNC(...) // a lock with a start value would be writable data too: set in tn_tlb_start
#define TN_TL(n) (*tn_tl_##n())
#else
#define TN_TLS(T, n, d) TN_VAR __thread T n d;
#define TN_TLS_STATIC(T, n, d) static __thread T n d;
#define TN_INIT_SYNC TN_INIT
#define TN_TL(n) n
#endif
// Lengths have a type of their own, so that clang knows that storing an int in an array does not change them.
// (not in debug builds, whose debuggers show a plain int better; the same in memory and in calls)
#if defined(__clang__) && __clang_major__ >= 14 && !defined(TN_DEBUG)
typedef _BitInt(32) tn_len;
#else
typedef int32_t tn_len;
#endif
// No text or array is longer than INT32_MAX, so that its length is an int in Fledge.
typedef struct { tn_len len; char d[]; } tn_str;
typedef struct { tn_len len, cap; void *p; } tn_arr;

// How the items of an array are stored; `kind` below is a number from this list, as given by Ty::kind().
// The functions that end in _NAME work on items of that kind. Generated C calls them directly.
#define TN_INTS(X) X(i8, int8_t, 0) X(u8, uint8_t, 1) X(i16, int16_t, 2) X(u16, uint16_t, 3) \
    X(i32, int32_t, 4) X(u32, uint32_t, 5) X(i64, int64_t, 6) X(u64, uint64_t, 7)
#define TN_FLOATS(X) X(f32, float, 8) X(f64, double, 9)
#define TN_STR 10
typedef __int128 tn_i128 __attribute__((aligned(8)));
typedef unsigned __int128 tn_u128 __attribute__((aligned(8)));
// Clang's Windows ARM64 record layout ignores reduced alignment on the typedef.
// A field attribute keeps wide values at the same offsets as the VM and JIT.
#if defined(_WIN32) && defined(__aarch64__)
#define TN_WIDE_MEMBER __attribute__((packed, aligned(8)))
#else
#define TN_WIDE_MEMBER
#endif
#define TN_WIDE(X) X(i128, tn_i128, 11) X(u128, tn_u128, 12)
#define TN_I128_MIN ((tn_i128)((tn_u128)1 << 127))

#ifdef TN_UNIT
// A unit of generated C calls the vector code in the runtime unit: reading <arm_neon.h> took 30 ms of each unit.
int tn_simd_get(void);
const char *tn_memmem_simd(const char *h, size_t hn, const char *n, size_t nn);
#define tn_memmem_fast tn_memmem_simd
#else
// ---- simd begin (tests/asm.sh compiles this block on its own)
// Hand-written vector code for a few hot loops: ARM64 NEON, x86-64 SSE2 (always there) and AVX2 (if the processor
// has it), each next to the portable C it stands in for. tn_simd() decides once per process: 0 C only (no vector
// unit, or FLEDGE_NO_ASM=1 in the environment, used to measure the gain), 1 NEON or SSE2, 2 also AVX2.
// A vector routine does the bulk of the work and returns how far it got; plain C does the rest and reports errors.
// std/encoding.c has its own (base64, hex); tests/asm.sh compares each with its C version on random input.
#define TN_SIMD_H 1
#if defined(__aarch64__) || defined(_M_ARM64)
#include <arm_neon.h>
#define TN_NEON 1
#elif defined(__x86_64__) || defined(_M_X64)
#include <immintrin.h>
#include <cpuid.h>
#define TN_X86 1
#define TN_AVX2 __attribute__((target("avx2")))
#endif
TN_VAR int tn_simd_level TN_INIT(-1);
#ifdef TN_X86
/* AVX2 in the processor and its registers saved by the system (XGETBV). */
static int tn_has_avx2(void) {
    unsigned a, b, c, d, lo, hi;
    if (!__get_cpuid(1, &a, &b, &c, &d) || !(c & 1u << 27) || !(c & 1u << 28)) return 0;
    __asm__ volatile("xgetbv" : "=a"(lo), "=d"(hi) : "c"(0));
    if ((lo & 6) != 6 || __get_cpuid_max(0, 0) < 7) return 0;
    __cpuid_count(7, 0, a, b, c, d);
    return (b >> 5) & 1;
}
#endif
TN __attribute__((noinline)) int tn_simd_init(void) {
    const char *e = getenv("FLEDGE_NO_ASM");
    int l = 0;
    if (!(e && *e && *e != '0')) {
#if defined(TN_NEON)
        l = 1;
#elif defined(TN_X86)
#ifndef TN_NO_AVX2 // set at the top of the C that --emit-c writes
        l = tn_has_avx2() ? 2 : 1;
#else
        l = 1;
#endif
#endif
    }
    __atomic_store_n(&tn_simd_level, l, __ATOMIC_RELAXED); // several threads may get here at once, all with the same l
    return l;
}
static inline int tn_simd(void) { int l = __atomic_load_n(&tn_simd_level, __ATOMIC_RELAXED); return l >= 0 ? l : tn_simd_init(); }
/* For module C compiled apart from the runtime (the library of `fledge run` and `fledge build`). */
TN int tn_simd_get(void) { return tn_simd(); }

/* memmem: the first place of needle n (nn >= 2 bytes) in h. The vector loop compares the first and the last byte
   of the needle at 32 places at once and checks the rest only where both agree (W. Mula's "SIMD-friendly
   substring search"); it returns the first match or the place from which C goes on. */
#if defined(TN_NEON)
static size_t tn_memmem_v(const char *h, size_t hn, const char *n, size_t nn, const char **found) {
    const uint8x16_t f = vdupq_n_u8((uint8_t)n[0]), l = vdupq_n_u8((uint8_t)n[nn - 1]);
    size_t i = 0;
    for (; i + 32 + nn - 1 <= hn; i += 32) {
        const uint8_t *p = (const uint8_t *)h + i;
        uint8x16_t m0 = vandq_u8(vceqq_u8(vld1q_u8(p), f), vceqq_u8(vld1q_u8(p + nn - 1), l));
        uint8x16_t m1 = vandq_u8(vceqq_u8(vld1q_u8(p + 16), f), vceqq_u8(vld1q_u8(p + 16 + nn - 1), l));
        if (!vmaxvq_u8(vorrq_u8(m0, m1))) continue;
        for (int k = 0; k < 2; k++) {
            // a nibble per byte, the high bit of each kept
            uint64_t bits = vget_lane_u64(vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(k ? m1 : m0), 4)), 0) & 0x8888888888888888ull;
            for (; bits; bits &= bits - 1) {
                const char *c = h + i + 16 * k + (__builtin_ctzll(bits) >> 2);
                if (!memcmp(c + 1, n + 1, nn - 2)) { *found = c; return 0; }
            }
        }
    }
    return i;
}
#elif defined(TN_X86)
static size_t tn_memmem_v(const char *h, size_t hn, const char *n, size_t nn, const char **found) {
    const __m128i f = _mm_set1_epi8(n[0]), l = _mm_set1_epi8(n[nn - 1]);
    size_t i = 0;
    for (; i + 32 + nn - 1 <= hn; i += 32) {
        const char *p = h + i;
        __m128i m0 = _mm_and_si128(_mm_cmpeq_epi8(_mm_loadu_si128((const __m128i *)p), f), _mm_cmpeq_epi8(_mm_loadu_si128((const __m128i *)(p + nn - 1)), l));
        __m128i m1 = _mm_and_si128(_mm_cmpeq_epi8(_mm_loadu_si128((const __m128i *)(p + 16)), f), _mm_cmpeq_epi8(_mm_loadu_si128((const __m128i *)(p + 16 + nn - 1)), l));
        uint32_t bits = (uint32_t)_mm_movemask_epi8(m0) | (uint32_t)_mm_movemask_epi8(m1) << 16;
        for (; bits; bits &= bits - 1) {
            const char *c = p + __builtin_ctz(bits);
            if (!memcmp(c + 1, n + 1, nn - 2)) { *found = c; return 0; }
        }
    }
    return i;
}
#endif
/* The C version: the C library's memmem (Windows: the one above). */
static const char *tn_memmem_c(const char *h, size_t hn, const char *n, size_t nn) { return memmem(h, hn, n, nn); }
static const char *tn_memmem_fast(const char *h, size_t hn, const char *n, size_t nn) {
#if defined(TN_NEON) || defined(TN_X86)
    if (nn >= 2 && hn >= nn && tn_simd()) {
        const char *found = 0;
        size_t i = tn_memmem_v(h, hn, n, nn, &found);
        if (found) return found;
        for (; i + nn <= hn; i++)
            if (h[i] == n[0] && h[i + nn - 1] == n[nn - 1] && !memcmp(h + i + 1, n + 1, nn - 2)) return h + i;
        return 0;
    }
#endif
    return tn_memmem_c(h, hn, n, nn);
}
/* Where a match can start, from the bytes that can be at its first three places (Hyperscan's "shufti", three times):
   each set is two tables of 16 bytes, lo[l] with the bits of the buckets that hold a byte of low nibble l and hi[h]
   with the bucket of high nibble h; a byte is in the set when both agree. tn_sets3_tables makes them (a set with
   more than 8 high nibbles takes every byte there). tn_sets3_v returns the first place i where p[i], p[i + 1],
   p[i + 2] are in their sets, or how far it got (a multiple of 16; places from there on are left to C). */
static void tn_sets3_tables(const uint8_t sets[3][256], uint8_t tab[6][16]) {
    for (int k = 0; k < 3; k++) {
        uint8_t *lo = tab[2 * k], *hi = tab[2 * k + 1];
        int buckets = 0;
        memset(lo, 0, 16); memset(hi, 0, 16);
        for (int h = 0; h < 16; h++) {
            int any = 0;
            for (int l = 0; l < 16; l++) any |= sets[k][h << 4 | l];
            if (!any) continue;
            if (buckets == 8) { memset(lo, 0xff, 16); memset(hi, 0xff, 16); break; }
            hi[h] = (uint8_t)(1 << buckets++);
            for (int l = 0; l < 16; l++) if (sets[k][h << 4 | l]) lo[l] |= hi[h];
        }
    }
}
#if defined(TN_NEON)
static inline uint8x16_t tn_shufti(uint8x16_t v, uint8x16_t lo, uint8x16_t hi) {
    return vtstq_u8(vqtbl1q_u8(lo, vandq_u8(v, vdupq_n_u8(15))), vqtbl1q_u8(hi, vshrq_n_u8(v, 4)));
}
static size_t tn_sets3_v(const uint8_t *p, size_t n, const uint8_t sets[3][256], const uint8_t tab[6][16]) {
    const uint8x16_t l0 = vld1q_u8(tab[0]), h0 = vld1q_u8(tab[1]), l1 = vld1q_u8(tab[2]), h1 = vld1q_u8(tab[3]), l2 = vld1q_u8(tab[4]), h2 = vld1q_u8(tab[5]);
    size_t i = 0;
    for (; i + 18 <= n; i += 16) {
        uint8x16_t m = vandq_u8(tn_shufti(vld1q_u8(p + i), l0, h0), vandq_u8(tn_shufti(vld1q_u8(p + i + 1), l1, h1), tn_shufti(vld1q_u8(p + i + 2), l2, h2)));
        uint64_t bits = vget_lane_u64(vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(m), 4)), 0) & 0x8888888888888888ull;
        for (; bits; bits &= bits - 1) {
            size_t j = i + (size_t)(__builtin_ctzll(bits) >> 2);
            if (sets[0][p[j]] && sets[1][p[j + 1]] && sets[2][p[j + 2]]) return j; // a set may be wider in tab
        }
    }
    return i;
}
#elif defined(TN_X86)
static inline TN_AVX2 __m128i tn_shufti(__m128i v, __m128i lo, __m128i hi) {
    const __m128i m15 = _mm_set1_epi8(15);
    return _mm_and_si128(_mm_shuffle_epi8(lo, _mm_and_si128(v, m15)), _mm_shuffle_epi8(hi, _mm_and_si128(_mm_srli_epi16(v, 4), m15)));
}
TN_AVX2 static size_t tn_sets3_avx2(const uint8_t *p, size_t n, const uint8_t sets[3][256], const uint8_t tab[6][16]) {
    __m128i t[6];
    for (int k = 0; k < 6; k++) t[k] = _mm_loadu_si128((const __m128i *)tab[k]);
    size_t i = 0;
    for (; i + 18 <= n; i += 16) {
        // a bucket bit that survives all three: each shufti gives the buckets of its byte, and a byte is in a set
        // when its value there is not 0
        __m128i z = _mm_setzero_si128();
        __m128i a = _mm_cmpeq_epi8(tn_shufti(_mm_loadu_si128((const __m128i *)(p + i)), t[0], t[1]), z);
        __m128i b = _mm_cmpeq_epi8(tn_shufti(_mm_loadu_si128((const __m128i *)(p + i + 1)), t[2], t[3]), z);
        __m128i c = _mm_cmpeq_epi8(tn_shufti(_mm_loadu_si128((const __m128i *)(p + i + 2)), t[4], t[5]), z);
        uint32_t bits = (uint32_t)_mm_movemask_epi8(_mm_or_si128(a, _mm_or_si128(b, c))) ^ 0xffffu;
        for (; bits; bits &= bits - 1) {
            size_t j = i + (size_t)__builtin_ctz(bits);
            if (sets[0][p[j]] && sets[1][p[j + 1]] && sets[2][p[j + 2]]) return j; // a set may be wider in tab
        }
    }
    return i;
}
static size_t tn_sets3_v(const uint8_t *p, size_t n, const uint8_t sets[3][256], const uint8_t tab[6][16]) { return tn_simd() >= 2 ? tn_sets3_avx2(p, n, sets, tab) : 0; }
#endif
/* Whether tn_sets3_fast has vector code here (x86-64: AVX2 for its shuffles). */
static int tn_sets3_vector(void) {
#if defined(TN_NEON)
    return tn_simd() >= 1;
#elif defined(TN_X86)
    return tn_simd() >= 2;
#else
    return 0;
#endif
}
/* The first place i in p[0..n) with p[i], p[i + 1], p[i + 2] in sets[0], sets[1], sets[2]; n - 2 (or 0) if none. */
static size_t tn_sets3_fast(const uint8_t *p, size_t n, const uint8_t sets[3][256], const uint8_t tab[6][16]) {
    size_t i = 0;
#if defined(TN_NEON) || defined(TN_X86)
    if (tn_simd()) i = tn_sets3_v(p, n, sets, tab);
#else
    (void)tab;
#endif
    for (; i + 2 < n; i++) if (sets[0][p[i]] && sets[1][p[i + 1]] && sets[2][p[i + 2]]) return i;
    return n < 2 ? 0 : n - 2;
}
/* For module C compiled apart from the runtime. */
TN const char *tn_memmem_simd(const char *h, size_t hn, const char *n, size_t nn) { return tn_memmem_fast(h, hn, n, nn); }
TN int tn_sets3_vector_simd(void) { return tn_sets3_vector(); }
TN void tn_sets3_tables_simd(const uint8_t sets[3][256], uint8_t tab[6][16]) { tn_sets3_tables(sets, tab); }
TN size_t tn_sets3_simd(const uint8_t *p, size_t n, const uint8_t sets[3][256], const uint8_t tab[6][16]) { return tn_sets3_fast(p, n, sets, tab); }
// ---- simd end
#endif // TN_UNIT

TN_VAR sigjmp_buf tn_jmp; // without the signal mask: saving it is a system call (most of a short embedded call)
TN_VAR char tn_buf[1 << 16]; // buffer of stdout
#define TN_R009 "{\"code\":\"FDG1009\",\"message\":\"stack overflow: recursion is too deep\"}"
TN_VAR int tn_catching;
TN_TLS(char, tn_err, [4096]) // per thread: module threads (http.serve, jobs) may fail at the same time
#define tn_err TN_TL(tn_err)
// Set while this thread works on a part of a parallel loop. An error there only ends the part:
// the loop then runs again from the start on the main thread, which reports the first error.
TN_TLS(jmp_buf *, tn_part, )
#define tn_part TN_TL(tn_part)
TN_TLS(int, tn_in_part, )     // inside so many parts of `parallel`
#define tn_in_part TN_TL(tn_in_part)
#define TN_IN_PART() do { if (tn_part) longjmp(*tn_part, 1); } while (0)
// Set while a thread of a module runs a Fledge function, see tn_guarded: a runtime error ends only that call.
TN_TLS(sigjmp_buf *, tn_guard, ) // without the signal mask: macOS restores it for all threads
#define tn_guard TN_TL(tn_guard)
// One piece of work: a call of a handler, a timer, a task, a part of `parallel`, a job; else main (or what a thread of
// foreign code runs). The modules sqlite and postgres keep here which connection it has, so that its transactions are its
// own; `end` gets that when the work is over, also after a runtime error.
// `own`: what the work opened and did not close or keep (a database, a stream), closed when it is over.
typedef struct tn_owned { struct tn_owned *next; void (*close)(void *, int64_t); void *p; int64_t gen; } tn_owned;
typedef struct { void *v[2]; void (*end[2])(void *); tn_owned *own; } tn_doing;
TN_TLS(tn_doing *, tn_doing_now, )
#define tn_doing_now TN_TL(tn_doing_now)
TN_TLS(tn_doing, tn_main_doing, )
#define tn_main_doing TN_TL(tn_main_doing)
TN void **tn_work_slot(int32_t which, void (*end)(void *)) {
    tn_doing *w = tn_doing_now ? tn_doing_now : &tn_main_doing;
    w->end[which] = end;
    return &w->v[which];
}
// After a jump back, use it only through a volatile pointer set before sigsetjmp: a compiler that saw the record become
// known to others only later takes it for still empty there, and the work would keep its connection.
// The running work opened p (with gen, which a module counts up when it closes p and uses it again): close(p, gen)
// closes it when the work is over, unless the module looks and finds it closed or kept by then. Main and foreign
// threads are not work that ends, so nothing is noted for them. 0: not noted (main, or no memory).
TN int32_t tn_work_own(void (*close)(void *, int64_t), void *p, int64_t gen) {
    tn_doing *w = tn_doing_now;
    tn_owned *o;
    if (!w || !(o = malloc(sizeof *o))) return 0;
    *o = (tn_owned){w->own, close, p, gen};
    w->own = o;
    return 1;
}
// the running work, to tell it from other work on the same thread; null: main
TN void *tn_work_now(void) { return tn_doing_now; }
// p (with gen) was closed: the running work forgets it, so that work that opens and closes many does not keep a list.
TN void tn_work_closed(void *p, int64_t gen) {
    tn_doing *w = tn_doing_now;
    if (!w) return;
    for (tn_owned **at = &w->own, *o; (o = *at); at = &o->next)
        if (o->p == p && o->gen == gen) { *at = o->next; free(o); return; }
}
static void tn_work_end(tn_doing *w) {
    if (w->own) { // with w as the running work, as closing may take the connection for it
        tn_doing *now = tn_doing_now;
        tn_owned *o = w->own, *next;
        w->own = 0; // so that tn_work_closed, which closing calls, finds nothing
        tn_doing_now = w;
        for (; o; o = next) { next = o->next; o->close(o->p, o->gen); free(o); }
        tn_doing_now = now;
    }
    for (int i = 0; i < 2; i++) if (w->v[i]) w->end[i](w->v[i]);
}
TN_VAR FILE *tn_out;
static FILE *tn_o(void) { return tn_out ? tn_out : stdout; }

/* Length of the valid UTF-8 character at s, or 0. */
static int tn_utf8(const unsigned char *s, int64_t n) {
    int k = s[0] >= 0xc2 && s[0] <= 0xdf ? 2 : (s[0] & 0xf0) == 0xe0 ? 3 : s[0] >= 0xf0 && s[0] <= 0xf4 ? 4 : 0;
    if (k > n) return 0;
    for (int i = 1; i < k; i++) if ((s[i] & 0xc0) != 0x80) return 0;
    if ((s[0] == 0xe0 && s[1] < 0xa0) || (s[0] == 0xed && s[1] > 0x9f) || (s[0] == 0xf0 && s[1] < 0x90) || (s[0] == 0xf4 && s[1] > 0x8f)) return 0;
    return k;
}
static void tn_json_str(char *out, size_t cap, const char *s, int64_t n) {
    size_t k = 0;
    for (int64_t i = 0; i < n && k + 8 < cap; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == '"' || c == '\\') { out[k++] = '\\'; out[k++] = (char)c; }
        else if (c == '\n') { out[k++] = '\\'; out[k++] = 'n'; }
        else if (c == '\t') { out[k++] = '\\'; out[k++] = 't'; }
        else if (c < 32) k += (size_t)sprintf(out + k, "\\u%04x", c);
        else if (c < 128) out[k++] = (char)c;
        else {
            int u = tn_utf8((const unsigned char *)s + i, n - i); // JSON must stay valid UTF-8
            if (!u) { memcpy(out + k, "\xEF\xBF\xBD", 3); k += 3; }
            else { memcpy(out + k, s + i, (size_t)u); k += (size_t)u; i += u - 1; }
        }
    }
    out[k] = 0;
}

// In a program of several files, lines count through all of them. This table has a line of text for each file:
// the number of lines before it and its name in quotes. Generated code and the functions below know only the
// line, and its file is looked up here when there is an error.
TN_VAR const char *tn_files;
TN void tn_set_files(const char *t) { tn_files = t; }
// for embed.rs, which has many programs in one process: the table of the one that runs; gives the one before
TN const char *tn_swap_files(const char *t) { const char *old = tn_files; tn_files = t; return old; }
// The line in its file of a line of the program; *name: the file in quotes up to the end of its line, or null
// for the main file (the first one).
static long long tn_where(long long line, const char **name) {
    *name = 0;
    if (!tn_files) return line;
    long long first = 0;
    // release builds give file k as (k + 1) << 24 plus the line in that file, see `ln` in cgen.rs
    long long file = line >> 24, i = 0, at_file = -1;
    const char *nm = 0;
    for (const char *p = tn_files; *p; i++) {
        char *q;
        long long n = strtoll(p, &q, 10);
        if (file ? i == file : n >= line) break;
        first = n; nm = q + 1; at_file = i;
        p = strchr(q, '\n') + 1;
    }
    if (!nm) return line;
    if (file) line = (line & 0xFFFFFF) + first;
    if (at_file > 0) *name = nm;
    return line - first;
}
// `key` ("line" or "clause_line") becomes the line in its file, after `fkey` with the name of a file but the main
// one; with `at_form`, as "at":"LINE"
TN_FAR void tn_place_key(const char *key, const char *fkey, int at_form) {
    char pat[24];
    snprintf(pat, sizeof pat, "\"%s\":", key);
    char *at = strstr(tn_err, pat), *end; // quotes inside of texts have a backslash
    if (!at || (!tn_files && !at_form)) return;
    long long line = strtoll(at + strlen(pat), &end, 10);
    const char *name;
    line = tn_where(line, &name);
    char rest[sizeof tn_err], new[sizeof tn_err];
    strcpy(rest, end);
    // the place is "at":"LINE" as in compile errors (spec/codes.md); the main file (the first one) is not named
    int k = !at_form ? (!name ? snprintf(new, sizeof new, "%s%lld%s", pat, line, rest)
                              : snprintf(new, sizeof new, "\"%s\":%.*s,%s%lld%s", fkey, (int)(strchr(name, '\n') - name), name, pat, line, rest))
          : !name ? snprintf(new, sizeof new, "\"at\":\"%lld\"%s", line, rest)
                  : snprintf(new, sizeof new, "\"%s\":%.*s,\"at\":\"%lld\"%s", fkey, (int)(strchr(name, '\n') - name), name, line, rest);
    if (k < (int)(sizeof tn_err - (size_t)(at - tn_err))) memcpy(at, new, (size_t)k + 1);
}
static void tn_place(void) {
    tn_place_key("clause_line", "clause_file", 0);
    tn_place_key("line", "file", 1);
}

// ---- stack traces (spec/debugging.md) ----
// With --trace, and in debug builds, compiled code keeps the calls that run in tn_tr: the number of the
// function and the line of the call it makes now. A runtime error then lists them, innermost first.
#define TN_TRACE_MAX 1024
TN_VAR const char *tn_trace_names; // names of the functions by number, each line one
TN_TLS(int32_t, tn_tr_n, )
#define tn_tr_n TN_TL(tn_tr_n)
// made at the first call that is kept: every thread has its own, and most programs keep none (16 KB a thread)
typedef int64_t tn_tr_row[2];
TN_TLS(tn_tr_row *, tn_tr, )
#define tn_tr TN_TL(tn_tr)
static void tn_add_trace(void);
// tn_raise reaches tn_add_trace only through this, so that a program that keeps no calls does not have its code
// (volatile: else clang sees the one value it is given and calls tn_add_trace directly)
TN_VAR void (*volatile tn_trace_add)(void);
TN void tn_set_trace(const char *names) { tn_trace_names = names; tn_trace_add = tn_add_trace; }
// at the start of a function: gives the depth to go back to when it returns
TN int64_t tn_tr_enter(int64_t f) {
    int32_t n = tn_tr_n;
    if (!tn_tr) tn_tr = calloc(TN_TRACE_MAX, sizeof *tn_tr);
    if (n < TN_TRACE_MAX && tn_tr) { tn_tr[n][0] = f; tn_tr[n][1] = 0; }
    tn_tr_n = n + 1;
    return n;
}
TN void tn_tr_set(int64_t n) { tn_tr_n = (int32_t)n; }
TN void tn_tr_leave(int64_t *n) { tn_tr_n = (int32_t)*n; } // for __attribute__((cleanup)) in C
// before a call: its line, in the function that runs now
TN void tn_tr_line(int64_t line) {
    int32_t n = tn_tr_n - 1;
    if (n >= 0 && n < TN_TRACE_MAX && tn_tr) tn_tr[n][1] = line;
}
// Adds "trace" to the error in tn_err, if calls are kept. Before tn_place, which reads the first "line".
static void tn_add_trace(void) {
    if (!tn_trace_names || tn_tr_n <= 0 || !tn_tr) return;
    char *at = strstr(tn_err, "\"line\":"), *end = strrchr(tn_err, '}');
    if (!end) return;
    long long top = at ? strtoll(at + 7, 0, 10) : 0;
    char t[sizeof tn_err];
    size_t k = 0, room = sizeof tn_err - (size_t)(end - tn_err) - 8;
    k += (size_t)snprintf(t, sizeof t, ",\"trace\":[");
    int n = tn_tr_n < TN_TRACE_MAX ? tn_tr_n : TN_TRACE_MAX, shown = 0;
    for (int i = n - 1; i >= 0; i--) {
        const char *nm = tn_trace_names;
        for (int64_t f = tn_tr[i][0]; f > 0 && nm; f--) { nm = strchr(nm, '\n'); if (nm) nm++; }
        if (!nm) continue;
        const char *file;
        long long line = tn_where(i == n - 1 ? top : tn_tr[i][1], &file);
        char one[400];
        int w = snprintf(one, sizeof one, "%s{\"function\":\"%.*s\"", shown ? "," : "", (int)(strchr(nm, '\n') - nm), nm);
        if (file) w += snprintf(one + w, sizeof one - (size_t)w, ",\"file\":%.*s", (int)(strchr(file, '\n') - file), file);
        w += snprintf(one + w, sizeof one - (size_t)w, ",\"line\":%lld}", line);
        if (k + (size_t)w + 2 >= room) break;
        memcpy(t + k, one, (size_t)w);
        k += (size_t)w;
        shown++;
    }
    t[k++] = ']';
    t[k] = 0;
    strcpy(end, t);
    strcat(end, "}");
}

// the error in tn_err, whose place is final (it may come from another thread, see tn_conc)
static void tn_cb_unwind(void);
// The copies for other threads that run now, newest first (tn_copy). An error in one leaves the arena it fills.
struct tn_copy;
TN_TLS(struct tn_copy *, tn_copies, )
#define tn_copies TN_TL(tn_copies)
static void tn_copies_end(int frees);
__attribute__((noreturn, cold)) TN_FAR void tn_raise_placed(void) {
    if (tn_copies) tn_copies_end(1);
    tn_cb_unwind();
    if (tn_guard) siglongjmp(*tn_guard, 1);
    if (tn_catching) siglongjmp(tn_jmp, 1);
    fflush(tn_o());
    fprintf(stderr, "{\"ok\":false,\"runtime_error\":%s}\n", tn_err);
    exit(101);
}
__attribute__((noreturn, noinline, cold)) static void tn_raise(void) {
    void (*add)(void) = tn_trace_add;
    if (add) add();
    tn_place();
    tn_raise_placed();
}

__attribute__((noreturn, cold)) TN_FAR void tn_panic(int64_t code, int64_t line, int64_t a, int64_t b) {
    TN_IN_PART();
    char m[256];
    switch (code) {
    case 1: snprintf(m, sizeof m, "index %lld is out of range for length %lld", (long long)a, (long long)b); break;
    case 2: snprintf(m, sizeof m, "division by zero"); break;
    case 3: snprintf(m, sizeof m, "division overflow: smallest int divided by -1"); break;
    case 4: snprintf(m, sizeof m, "pop from an empty array"); break;
    case 5: snprintf(m, sizeof m, "array size %lld is negative or too large", (long long)a); break;
    case 6: snprintf(m, sizeof m, "slice end %lld is out of range for length %lld", (long long)a, (long long)b); break;
    case 106: snprintf(m, sizeof m, "slice start %lld is out of range for end %lld", (long long)a, (long long)b); code = 6; break;
    case 7: snprintf(m, sizeof m, "chr needs a byte from 0 to 255, got %lld", (long long)a); break;
    case 10: snprintf(m, sizeof m, "out of memory"); break;
    case 17: case 117: {
        static const char *const names[] = { "i8", "u8", "i16", "u16", "int", "u32", "long", "u64" };
        snprintf(m, sizeof m, code == 17 ? "%lld does not fit in %s" : "%llu does not fit in %s", (long long)a, names[b]); code = 17; break;
    }
    case 217: // a: the kind of the type in `checked` code
        if (a == 0) snprintf(m, sizeof m, "int overflow: the result does not fit in 32 bits; use long");
        else snprintf(m, sizeof m, "%s overflow: the result %s", a == 6 ? "long" : a == 7 ? "u64" : a == 11 ? "i128" : "u128",
            a == 6 ? "does not fit in 64 bits" : a == 7 ? "is below 0 or does not fit in 64 bits" : a == 11 ? "does not fit in 128 bits" : "is below 0 or does not fit in 128 bits");
        code = 17; break;
    case 13: snprintf(m, sizeof m, "min or max of an empty array"); break;
    // limits of embedded programs (embed.rs)
    case 23: snprintf(m, sizeof m, "memory limit: the call may hold %lld bytes", (long long)a); break;
    case 24: snprintf(m, sizeof m, "step limit: the call may take %lld steps", (long long)a); break;
    case 25: snprintf(m, sizeof m, "time limit: the call may run %lld microseconds", (long long)a); break;
    case 26: snprintf(m, sizeof m, "stopped by the host"); break;
    case 35: // spec/delete.md
        snprintf(m, sizeof m, a == 0 ? "this object was deleted" : a == 1 ? "delete: this object was deleted before"
            : "delete: this object belongs to another thread or task, or is frozen; only the code that made it can delete it");
        break;
    case 27: // what an embedded program may not do (caps.rs, embed_denies); other refusals: tn_cap_deny
        if (a) snprintf(m, sizeof m, "`spawn` and `parallel` do not run in an embedded program");
        else snprintf(m, sizeof m, "capability `process` is not granted: the host allows it with fledge_allow");
        break;
    case 9: memcpy(tn_err, TN_R009, sizeof TN_R009); tn_raise(); // from the interpreter, which counts its calls
    case 112: snprintf(m, sizeof m, "replace needs a text to look for that is not empty"); code = 12; break;
    case 12: snprintf(m, sizeof m, "split needs a separator that is not empty"); break;
    default: snprintf(m, sizeof m, "assertion failed"); break;
    }
    snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1%03d\",\"message\":\"%s\",\"line\":%lld}", (int)code, m, (long long)line);
    tn_raise();
}

__attribute__((noreturn, noinline, cold)) TN void tn_assert_cmp(int64_t line, tn_str *l, tn_str *r) {
    TN_IN_PART();
    char a[1200], b[1200];
    tn_json_str(a, sizeof a, l->d, l->len);
    tn_json_str(b, sizeof b, r->d, r->len);
    snprintf(tn_err, sizeof tn_err,
             "{\"code\":\"FDG1008\",\"message\":\"assertion failed\",\"line\":%lld,\"left\":\"%s\",\"right\":\"%s\"}",
             (long long)line, a, b);
    tn_raise();
}

// Frozen values (freeze, spec/concurrency.md) lie in one range of addresses reserved once, read-only after they
// are made; a write there stops with FDG1029 (see tn_segv_info), and copies for other threads give the address.
TN_VAR char *tn_fz_lo, *tn_fz_hi;
static inline int tn_frozen(const void *p) { return (const char *)p >= tn_fz_lo && (const char *)p < tn_fz_hi; }
__attribute__((noreturn, noinline, cold)) static void tn_frozen_fault(void) {
    TN_IN_PART();
    snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1029\",\"message\":\"a frozen value was changed: a value made by freeze() can only be read; change a copy: copy(x)\",\"line\":0}");
    tn_raise();
}
// After a jump out of a stack overflow. Windows took the guard page of the stack away; without a new one the next
// overflow of the thread would end the process without any error.
#ifdef _WIN32
TN_VAR __thread int tn_over; // one for all C units of a release build
// it fails when this frame is itself too close to the end of the stack: then the next place further out tries again
static void tn_stack_again(void) { if (tn_over && _resetstkoflw()) tn_over = 0; }
#else
#define tn_stack_again() ((void)0)
#endif
static void tn_left_free(void);
// first in every place that a runtime error jumps to: frees what a copy left that a stack overflow ended, too
static void tn_caught(void) { tn_stack_again(); tn_left_free(); }
#ifdef __wasi__ // wasm has no signals: a stack overflow there is a trap of the engine
#define tn_stack_note() ((void)0)
#else
// ---- faults: a stack overflow (FDG1009) or any other bad memory access (FDG1033) ----
// The handlers of both run the code below: no stdio, no malloc, no locks.
#if !defined(__APPLE__) && !defined(_WIN32)
// the stack of this thread, for the handler: pthread_getattr_np may not be called there. 0: not known
TN_VAR __thread uintptr_t tn_stack_lo, tn_stack_hi;
static void tn_stack_note(void) {
    uintptr_t here = (uintptr_t)__builtin_frame_address(0);
    if (syscall(SYS_gettid) == getpid()) { // asking for the stack of the main thread would read /proc/self/maps
        struct rlimit r;
        if (getrlimit(RLIMIT_STACK, &r) != 0 || r.rlim_cur == RLIM_INFINITY || r.rlim_cur >= here) return;
        tn_stack_lo = here - (uintptr_t)r.rlim_cur;
        tn_stack_hi = here + ((uintptr_t)1 << 20);
        return;
    }
    pthread_attr_t at;
    void *lo;
    size_t n;
    if (pthread_getattr_np(pthread_self(), &at) != 0) return;
    if (pthread_attr_getstack(&at, &lo, &n) == 0) { tn_stack_lo = (uintptr_t)lo; tn_stack_hi = (uintptr_t)lo + n; }
    pthread_attr_destroy(&at);
}
#else
#define tn_stack_note() ((void)0)
#endif
// Whether a fault at address `at` is the end of the stack of this thread, whose stack pointer was sp (0: not known).
// The guard lies below the stack; a large frame may step over its start. Above it, an access that faults is at
// stack that was never given. On a stack that is not the one of the thread, the address must be near sp.
// Limits: a frame of more than 1 MB that steps over all of this counts as a bad access, and a bad access less than
// 1 MB below the stack as an overflow. A SIGSEGV sent by another program, and SIGBUS for a mapped file that became
// shorter, count as bad accesses too.
static int tn_is_overflow(uintptr_t at, uintptr_t sp) {
    const uintptr_t gap = (uintptr_t)1 << 20;
    uintptr_t lo, hi;
#ifdef __APPLE__
    hi = (uintptr_t)pthread_get_stackaddr_np(pthread_self());
    lo = hi - pthread_get_stacksize_np(pthread_self());
#elif defined(_WIN32) && defined(__aarch64__)
    // Windows on ARM64 has no x86 GS segment. The API reports the reserved
    // stack range, including the guard page, for the current thread or fiber.
    ULONG_PTR low, high;
    GetCurrentThreadStackLimits(&low, &high);
    lo = (uintptr_t)low; hi = (uintptr_t)high;
#elif defined(_WIN32)
    hi = (uintptr_t)__readgsqword(0x08);   // NT_TIB.StackBase
    lo = (uintptr_t)__readgsqword(0x1478); // TEB.DeallocationStack
#else
    lo = tn_stack_lo; hi = tn_stack_hi;
    if (!hi && !sp) return 1;
#endif
    if (hi && (!sp || (sp + gap >= lo && sp <= hi))) return at + gap >= lo && at < (hi - lo < gap ? hi : lo + gap);
    return at + gap >= sp && at < sp + gap;
}
static size_t tn_cat(char *o, size_t k, size_t cap, const char *s, char end) {
    while (*s && *s != end && k + 1 < cap) o[k++] = *s++;
    o[k] = 0;
    return k;
}
// `fledge test`: the report when a bad access ends the tests, see tn_bad. before: up to the list of tests; list: the
// tests so far; test: the one that runs, up to its error; after: the end. Set before each test.
static const char *tn_rep[4];
static size_t tn_rep_n[4];
TN void tn_test_report(const char *const *text, const int64_t *n) {
    for (int i = 0; i < 4; i++) { tn_rep[i] = text ? text[i] : 0; tn_rep_n[i] = text ? (size_t)n[i] : 0; }
}
static void tn_write(int to, const char *s, size_t n) {
    for (size_t k = 0; k < n;) {
        ssize_t w = write(to, s + k, (unsigned)(n - k < 1 << 20 ? n - k : 1 << 20));
        if (w <= 0) return;
        k += (size_t)w;
    }
}
#ifndef _WIN32
// what the program has printed and stdio not yet written; only for a moment before the end of the process
static void tn_write_printed(void) {
#ifdef __APPLE__
    size_t n = stdout->_bf._base == (unsigned char *)tn_buf ? (size_t)(stdout->_p - stdout->_bf._base) : 0;
#else
    size_t n = __fpending(stdout);
#endif
    if (n <= sizeof tn_buf) tn_write(1, tn_buf, n);
}
#endif
__attribute__((noreturn)) static void tn_leave(int code) {
#ifdef _WIN32
    TerminateProcess(GetCurrentProcess(), (UINT)code); // not even the DLLs get a last call
#endif
    _exit(code);
}
#define TN_BAD_HEAD "{\"code\":\"FDG1033\",\"message\":\"bad memory access: a bug in Fledge or in C code the program calls\""
// A bad access ends the process, also in tests, http handlers, jobs and tasks, where other errors end only the call:
// no memory can be trusted any more. So nothing is freed, flushed or run here; only texts that were ready are written.
// A pipe that is full and that nobody reads holds it up, as any program that writes to it.
#ifdef TN_TLB
static int *tn_bad_again(void);
#endif
__attribute__((noreturn)) static void tn_bad(uintptr_t at, int known) {
    static int taken;
#ifdef TN_TLB
    int none = 0, *again_at = tn_bad_again(); // no block is made here: this runs in a signal handler
    if (!again_at) again_at = &none;
#define again (*again_at)
#else
    static __thread int again;
#endif
    static const char few[] = "{\"ok\":false,\"runtime_error\":" TN_BAD_HEAD "}}\n";
    if (again) { tn_write(2, few, sizeof few - 1); tn_leave(101); } // a second one while the code below ran
    again = 1;
    while (__atomic_exchange_n(&taken, 1, __ATOMIC_ACQ_REL)) { // another thread is at it, and ends this one too
#ifdef _WIN32
        Sleep(1000);
#else
        sleep(1);
#endif
    }
    char o[900], *p;
    const size_t cap = sizeof o - 8;
    size_t k = tn_cat(o, 0, cap, TN_BAD_HEAD, 0);
    char h[24];
    if (known) {
        p = h + sizeof h - 1;
        *p = 0;
        do { *--p = "0123456789abcdef"[at & 15]; at >>= 4; } while (at);
        k = tn_cat(o, k, cap, ",\"address\":\"0x", 0);
        k = tn_cat(o, k, cap, p, 0);
        k = tn_cat(o, k, cap, "\"", 0);
    }
    // where calls are kept (debug builds, --trace): the function. Not its line: calls of C functions do not note theirs
    if (tn_trace_names && tn_tr_n > 0 && tn_tr_n <= TN_TRACE_MAX && tn_tr) {
        const char *nm = tn_trace_names;
        for (int64_t f = tn_tr[tn_tr_n - 1][0]; f > 0 && *nm; nm++) f -= *nm == '\n';
        if (*nm) {
            k = tn_cat(o, k, cap, ",\"function\":\"", 0);
            k = tn_cat(o, k, cap / 2, nm, '\n');
            k = tn_cat(o, k, cap, "\"", 0);
        }
    }
    k = tn_cat(o, k, cap, "}", 0);
    if (tn_rep[0]) {
        for (int i = 0; i < 3; i++) tn_write(1, tn_rep[i], tn_rep_n[i]);
        tn_write(1, o, k);
        tn_write(1, tn_rep[3], tn_rep_n[3]);
        tn_leave(1);
    }
    k = tn_cat(o, k, sizeof o, "}\n", 0);
    tn_write(2, "{\"ok\":false,\"runtime_error\":", 28);
    tn_write(2, o, k);
#ifndef _WIN32 // there the buffer of stdout is out of reach, and fflush could wait for a lock without end
    tn_write_printed();
#endif
    tn_leave(101);
}
#ifdef TN_TLB
#undef again
#endif
static void tn_overflow(void) {
#ifdef _WIN32
    tn_over = 1;
#endif
    TN_IN_PART();
    if (tn_copies) tn_copies_end(0);
    if (tn_guard) { memcpy(tn_err, TN_R009, sizeof TN_R009); tn_cb_unwind(); siglongjmp(*tn_guard, 1); }
    if (tn_catching) { memcpy(tn_err, TN_R009, sizeof TN_R009); siglongjmp(tn_jmp, 1); }
    // stdio is not safe here, so write what the program has printed so far by hand
#ifdef _WIN32
    fflush(stdout); // stdout cannot be read from outside on Windows; a deadlock is possible but unlikely
#else
    tn_write_printed();
#endif
    static const char m[] = "{\"ok\":false,\"runtime_error\":" TN_R009 "}\n";
    tn_write(2, m, sizeof m - 1);
    _exit(101);
}
#endif
#ifdef __APPLE__
// macOS notes that a thread is on its alternate signal stack until the handler returns. After a jump out of the
// handler the next overflow of the thread finds that stack in use, so it gets no handler, and the kernel kills the
// program with SIGILL (seen in `parallel { }` and http handlers that recurse without end). So the handlers here always
// return: to f(a, b), called with the stack that ends at sp.
// The registers in the context u of a handler. The kernel aligns u to 8 bytes, its type asks for 16: no plain access.
typedef __typeof__(((ucontext_t *)0)->uc_mcontext->__ss) tn_regs;
static tn_regs *tn_regs_of(void *u) {
    char *m;
    memcpy(&m, (char *)u + offsetof(ucontext_t, uc_mcontext), sizeof m);
    return (tn_regs *)(m + offsetof(__typeof__(*((ucontext_t *)0)->uc_mcontext), __ss));
}
static uintptr_t tn_sp_of(void *u) {
#if defined(__aarch64__)
    return __darwin_arm_thread_state64_get_sp(*tn_regs_of(u));
#else
    return tn_regs_of(u)->__rsp;
#endif
}
static void tn_return_to(void *u, void (*f)(void), int64_t a, int64_t b, uintptr_t sp) {
    tn_regs *r = tn_regs_of(u);
    sp &= ~(uintptr_t)15;
#if defined(__aarch64__)
    r->__x[0] = (uint64_t)a; r->__x[1] = (uint64_t)b;
    __darwin_arm_thread_state64_set_sp(*r, sp);
    __darwin_arm_thread_state64_set_lr_fptr(*r, f); // f does not return
    __darwin_arm_thread_state64_set_pc_fptr(*r, f);
#else
    r->__rdi = (uint64_t)a; r->__rsi = (uint64_t)b;
    r->__rsp = sp - 8; // as after a call; what is there is not used
    r->__rip = (uint64_t)f;
#endif
}
static void tn_segv_return(int s, siginfo_t *i, void *u) {
    if (tn_frozen(i->si_addr)) { // a write into a frozen value; below sp as in tn_trap_in
        tn_return_to(u, (void (*)(void))tn_frozen_fault, 0, 0, tn_sp_of(u) - 128);
        return;
    }
    (void)s;
    if (!tn_is_overflow((uintptr_t)i->si_addr, tn_sp_of(u))) tn_bad((uintptr_t)i->si_addr, 1);
    jmp_buf *to = tn_part ? tn_part : tn_guard ? (jmp_buf *)tn_guard : tn_catching ? (jmp_buf *)&tn_jmp : 0;
    if (!to) tn_overflow();
    if (tn_copies) tn_copies_end(0);
    if (!tn_part) memcpy(tn_err, TN_R009, sizeof TN_R009);
    // _longjmp needs no stack; the one of the thread is full
    uintptr_t sp = (uintptr_t)to;
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
    // there it is a function of ASan, which does need some: the end of the stack, whose frames are dead
    uintptr_t low = tn_sp_of(u) + 65536;
    if (low + 65536 < sp) sp = low;
#endif
#endif
    tn_return_to(u, (void (*)(void))_longjmp, (int64_t)to, 1, sp);
}
static void tn_trap_panic(int64_t code, int64_t line) { tn_panic(code, line, 0, 0); }
#endif
static void tn_bytes_init(void);
// Generated machine code stops with an illegal instruction when an int overflows and for other errors whose
// message needs no values. The compiler gives a table of these places, see trap_table in clif.rs.
typedef struct { char *start; uint32_t n, first; } tn_fn;
TN_VAR const char *tn_traps;
TN void tn_set_traps(const char *t) { tn_traps = t; }
// `fledge run --hot` (src/hot.rs, room()): the tables of the code that each reload made
#define TN_MORE_TRAPS 256
static const char *tn_more_traps[TN_MORE_TRAPS];
static int tn_n_more_traps;
// Adds a table; gives 0 when there is no room for it.
TN int64_t tn_add_traps(const char *t) {
    int n = __atomic_load_n(&tn_n_more_traps, __ATOMIC_RELAXED);
    if (n == TN_MORE_TRAPS) return 0;
    tn_more_traps[n] = t;
    __atomic_store_n(&tn_n_more_traps, n + 1, __ATOMIC_RELEASE);
    return 1;
}
// Panics if pc is one of the places in table `tab` (on macOS once the handler returned, then it gives 1); gives 0 if not.
static int tn_trap_in(const char *tab, char *pc, void *u) {
    int64_t n = 0;
    if (tab) memcpy(&n, tab, 8);
    const tn_fn *f = (const tn_fn *)(tab + 8);
    const uint32_t *t = (const uint32_t *)(f + n);
    for (; n--; f++)
        for (uint32_t k = 0; pc >= f->start && k < f->n; k++) {
            const uint32_t *x = t + 2 * (f->first + k);
            if (pc != f->start + x[0]) continue;
#ifdef __APPLE__
            // 128 bytes below sp may hold locals; no one needs them any more, but traces read the frames above
            tn_return_to(u, (void (*)(void))tn_trap_panic, x[1] >> 24, x[1] & 0xFFFFFF, tn_sp_of(u) - 128);
            return 1;
#else
            (void)u;
            tn_panic(x[1] >> 24, x[1] & 0xFFFFFF, 0, 0);
#endif
        }
    return 0;
}
static int tn_trap_at(char *pc, void *u) {
    if (tn_trap_in(tn_traps, pc, u)) return 1;
    for (int i = __atomic_load_n(&tn_n_more_traps, __ATOMIC_ACQUIRE); i--;) if (tn_trap_in(tn_more_traps[i], pc, u)) return 1;
    return 0;
}
#ifdef _WIN32
#if defined(__aarch64__) || defined(_M_ARM64)
#define TN_WIN_PC(e) ((e)->ContextRecord->Pc)
#define TN_WIN_SP(e) ((e)->ContextRecord->Sp)
#else
#define TN_WIN_PC(e) ((e)->ContextRecord->Rip)
#define TN_WIN_SP(e) ((e)->ContextRecord->Rsp)
#endif
// The first handler of every exception: illegal instructions of the trap table, stack overflows, bad accesses.
static LONG CALLBACK tn_exception(EXCEPTION_POINTERS *e) {
    DWORD c = e->ExceptionRecord->ExceptionCode;
    if (c == EXCEPTION_ILLEGAL_INSTRUCTION) tn_trap_at((char *)TN_WIN_PC(e), 0);
    else if (c == EXCEPTION_STACK_OVERFLOW) tn_overflow();
    else if (c == EXCEPTION_ACCESS_VIOLATION) {
        // -1: the processor does not say the address (one that no pointer can have)
        uintptr_t at = e->ExceptionRecord->NumberParameters >= 2 ? (uintptr_t)e->ExceptionRecord->ExceptionInformation[1] : (uintptr_t)-1;
        if (tn_frozen((void *)at)) tn_frozen_fault();
        if (at != (uintptr_t)-1 && tn_is_overflow(at, (uintptr_t)TN_WIN_SP(e))) tn_overflow(); // the guard page was used up before
        tn_bad(at, at != (uintptr_t)-1);
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
TN void tn_init(void) {
    tn_bytes_init();
    // bytes as they are: no \r before \n, and UTF-8 in the console
    _setmode(0, _O_BINARY);
    _setmode(1, _O_BINARY);
    _setmode(2, _O_BINARY);
    SetConsoleOutputCP(CP_UTF8);
    setvbuf(stdout, tn_buf, _IOFBF, sizeof tn_buf);
    ULONG g = 65536; // stack that is left for the handler after an overflow
    SetThreadStackGuarantee(&g);
    static int added;
    if (!added) added = AddVectoredExceptionHandler(1, tn_exception) != 0;
}
#elif defined(__wasi__)
TN void tn_init(void) {
    tn_bytes_init();
    setvbuf(stdout, tn_buf, _IOFBF, sizeof tn_buf);
}
#else
static void tn_ill(int s, siginfo_t *i, void *u) {
#if defined(__APPLE__) && defined(__aarch64__)
    char *pc = (char *)tn_regs_of(u)->__pc;
#elif defined(__APPLE__) && defined(__x86_64__)
    char *pc = (char *)tn_regs_of(u)->__rip;
#elif defined(__x86_64__)
    char *pc = (char *)((ucontext_t *)u)->uc_mcontext.gregs[REG_RIP];
#elif defined(__aarch64__)
    char *pc = (char *)((ucontext_t *)u)->uc_mcontext.pc;
#else
    char *pc = i->si_addr;
#endif
    (void)i;
    if (tn_trap_at(pc, u)) return;
    signal(s, SIG_DFL); // not ours: happens again and kills the program
}
#ifndef __APPLE__ // there tn_segv_return
// a write into a frozen value, a stack overflow, or a bad access
static void tn_segv_info(int s, siginfo_t *i, void *u) {
    (void)s;
    if (tn_frozen(i->si_addr)) tn_frozen_fault();
#if defined(__linux__) && defined(__x86_64__)
    uintptr_t sp = (uintptr_t)((ucontext_t *)u)->uc_mcontext.gregs[REG_RSP];
#elif defined(__linux__) && defined(__aarch64__)
    uintptr_t sp = (uintptr_t)((ucontext_t *)u)->uc_mcontext.sp;
#else
    uintptr_t sp = 0;
    (void)u;
#endif
    int known = i->si_code > 0 && i->si_code != 0x80; // SI_KERNEL: an address that no pointer can have, not told
    if (known && tn_is_overflow((uintptr_t)i->si_addr, sp)) tn_overflow();
    tn_bad((uintptr_t)i->si_addr, known);
}
#endif
TN void tn_init(void) {
    tn_bytes_init();
    setvbuf(stdout, tn_buf, isatty(1) ? _IOLBF : _IOFBF, sizeof tn_buf);
    static char alt[65536];
    stack_t ss; memset(&ss, 0, sizeof ss);
    ss.ss_sp = alt; ss.ss_size = sizeof alt;
    sigaltstack(&ss, 0);
    tn_stack_note();
    struct sigaction sa; memset(&sa, 0, sizeof sa);
    sa.sa_flags = SA_ONSTACK | SA_NODEFER | SA_SIGINFO; // NODEFER: a test may overflow after another did
#ifdef __APPLE__
    sa.sa_sigaction = tn_segv_return;
#else
    sa.sa_sigaction = tn_segv_info;
#endif
    sigaction(SIGSEGV, &sa, 0);
    sigaction(SIGBUS, &sa, 0);
    sa.sa_sigaction = tn_ill;
    sigaction(SIGILL, &sa, 0);
}
#endif

static void tn_unlock_to(int n);
static int tn_held_now(void);
static void *tn_sides_now(void);
static void tn_sides_back(void *s);
// Set while `fledge test` runs the many cases of a property test (src/prop.rs): their output goes nowhere.
TN_VAR int tn_quiet_on;
TN_VAR FILE *tn_null;
TN void tn_quiet(int on) { tn_quiet_on = on; }
TN const char *tn_try(void (*f)(void)) {
    tn_out = stderr; // keep stdout clean for the JSON report
    if (tn_quiet_on) {
#ifdef _WIN32
        if (!tn_null) tn_null = fopen("NUL", "w");
#else
        if (!tn_null) tn_null = fopen("/dev/null", "w");
#endif
        if (tn_null) tn_out = tn_null;
    }
    tn_catching = 1;
    const char *volatile r = 0;
    tn_tr_n = 0;
    if (sigsetjmp(tn_jmp, 1) == 0) f(); else { r = tn_err; tn_unlock_to(0); tn_sides_back(0); } // the mask too: a stack overflow jumps out of the SIGSEGV handler
    tn_catching = 0;
    tn_tr_n = 0;
    tn_caught();
    fflush(stderr);
    return r;
}
TN void tn_flush(void) { fflush(tn_o()); }
// The end of a program: writes what is left of its output. If some could not be written (a full disk), now or before
// (stdio remembers it), says so and gives 1, else 0. Not for a pipe: whoever read from it wanted no more.
TN int32_t tn_finish(void) {
    errno = 0;
    int bad = fflush(stdout) != 0, e = errno;
    if (!bad && !ferror(stdout)) return 0;
#ifdef _WIN32
    if (GetFileType((HANDLE)_get_osfhandle(1)) == FILE_TYPE_PIPE) return 0;
#else
    struct stat st;
    if (fstat(1, &st) == 0 && (S_ISFIFO(st.st_mode) || S_ISSOCK(st.st_mode))) return 0;
#endif
    fprintf(stderr, "the output could not be written%s%s\n", e ? ": " : "", e ? strerror(e) : "");
    return 1;
}

// For a program embedded in another one (see embed.rs): no signal handlers and no change to stdout. Errors
// come back from tn_catch like from tn_try, but output stays on stdout.
TN_VAR int tn_embedded;
// What a module of std finds out on its first use and keeps for the process (several threads may be first at once):
//   static int state; if (tn_once(&state)) { ...; tn_once_end(&state, 1); }
// tn_once gives 1 to the one thread that does the work; the others wait for it. After that it is one atomic read.
// tn_once_end with 0: it did not work, so the next call tries again.
TN __attribute__((noinline)) int tn_once_first(int *state) {
    for (;;) {
        int was = 0;
        if (__atomic_compare_exchange_n(state, &was, 1, 0, __ATOMIC_ACQUIRE, __ATOMIC_ACQUIRE)) return 1;
        if (was == 2) return 0;
#ifndef __wasi__ // no threads there
        sched_yield();
#endif
    }
}
TN int tn_once(int *state) { return __atomic_load_n(state, __ATOMIC_ACQUIRE) != 2 && tn_once_first(state); }
TN void tn_once_end(int *state, int ok) { __atomic_store_n(state, ok ? 2 : 0, __ATOMIC_RELEASE); }
TN void tn_init_embedded(void) { static int done = 0; if (!done) { tn_bytes_init(); done = 1; } tn_embedded = 1; }
// The end of tn_catch. A function of its own: when a coroutine waited, f ended on another thread, and the compiler may
// keep the address of a thread's variable for a whole function.
__attribute__((noinline)) static const char *tn_catch_end(int failed, int was, int32_t calls, void *sides) {
    const char *r = 0;
    if (failed) { tn_caught(); r = tn_err; if (!was) tn_unlock_to(0); tn_sides_back(sides); }
    tn_catching = was;
    tn_tr_n = calls;
    return r;
}
// A host function may call into Fledge again: the inner call catches its own errors, then the outer one is back.
TN const char *tn_catch(void (*f)(void)) {
    sigjmp_buf outer;
    int was = tn_catching;
    int32_t calls = tn_tr_n; // an error leaves the calls of f in the list of --trace
    void *sides = tn_sides_now();
    if (was) memcpy(outer, tn_jmp, sizeof outer);
    tn_catching = 1;
    volatile int failed = 1;
    if (sigsetjmp(tn_jmp, 0) == 0) { f(); failed = 0; }
    const char *r = tn_catch_end(failed, was, calls, sides);
    if (was) memcpy(tn_jmp, outer, sizeof outer);
    else fflush(tn_o());
    return r;
}

// Bump allocator, one per thread. Nothing is freed by itself, but the compiler finds loops and functions after
// which nothing made in them can be reached any more, and then goes back to a mark set before.
#define TN_BIG ((size_t)1 << 21) // blocks from this size on come from mmap, in huge pages where the OS allows them
#define TN_SMALL 4096            // array data up to this size comes from the bump allocator
// Buffers outside the chunks from this size on come from mmap (tn_big), the smaller ones from malloc. On macOS
// free() keeps large blocks mapped, so a loop that makes and frees blocks of a few MB in slightly different sizes
// grows; there mmap starts at 1 MB. glibc and Windows give large blocks back by themselves.
#ifdef __APPLE__
#define TN_MAP ((size_t)1 << 20)
#else
#define TN_MAP TN_BIG
#endif
static size_t tn_round(size_t n) { return (n + TN_BIG - 1) & ~(TN_BIG - 1); }
// With -fsanitize=address, memory that a release gave back is poisoned, so a later use of it is reported
// (tests/memory.sh). Without it these do nothing.
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define TN_ASAN 1
#endif
#endif
#if defined(__SANITIZE_ADDRESS__) && !defined(TN_ASAN)
#define TN_ASAN 1
#endif
#ifdef TN_ASAN
void __asan_poison_memory_region(void const volatile *addr, size_t size);
void __asan_unpoison_memory_region(void const volatile *addr, size_t size);
#define TN_POISON(p, n) __asan_poison_memory_region((p), (size_t)(n))
#define TN_UNPOISON(p, n) __asan_unpoison_memory_region((p), (size_t)(n))
// LeakSanitizer does not look into mmap'ed memory by itself: the blocks of the bump allocator hold the only
// pointers to array data from malloc, so they are roots for it while they are mapped
void __lsan_register_root_region(const void *p, size_t size);
void __lsan_unregister_root_region(const void *p, size_t size);
#define TN_ROOT(p, n) __lsan_register_root_region((p), (n))
#define TN_UNROOT(p, n) __lsan_unregister_root_region((p), (n))
#else
#define TN_ROOT(p, n) ((void)0)
#define TN_UNROOT(p, n) ((void)0)
#define TN_POISON(p, n) ((void)0)
#define TN_UNPOISON(p, n) ((void)0)
#endif
// zeroed memory, or null
#ifdef _WIN32
// VirtualAlloc gives zeroed pages; a block is always freed whole, so tn_unmap does not need its size
__attribute__((malloc)) static void *tn_big(size_t n) { return VirtualAlloc(0, tn_round(n), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE); }
static void tn_unmap(void *p, size_t n) { (void)n; VirtualFree(p, 0, MEM_RELEASE); }
#elif defined(__wasi__)
// no mmap: aligned blocks from malloc, which wasm grows in pages that start zeroed but are reused after a free
__attribute__((malloc)) static void *tn_big(size_t n) {
    n = tn_round(n);
    void *p = aligned_alloc(TN_BIG, n);
    if (p) memset(p, 0, n);
    return p;
}
static void tn_unmap(void *p, size_t n) { (void)n; free(p); }
#else
// A few freed blocks of one TN_BIG each stay mapped for the next tn_big of that size: a loop that makes and drops
// a text of 1 to 2 MB in each round (a piece of a file, its encryption) then touches no new pages. Any thread takes
// them; at most TN_BIG_KEPT, so they hold 8 MB at most.
#define TN_BIG_KEPT 4
TN_VAR void *tn_big_kept[TN_BIG_KEPT];
static void tn_unmap_now(void *p, size_t n) { TN_UNROOT(p, n); munmap(p, n); }
static void tn_unmap(void *p, size_t n) {
#ifndef TN_ASAN
    if (n == TN_BIG)
        for (int i = 0; i < TN_BIG_KEPT; i++) {
            void *none = 0;
            if (__atomic_compare_exchange_n(&tn_big_kept[i], &none, p, 0, __ATOMIC_RELEASE, __ATOMIC_RELAXED)) return;
        }
#endif
    TN_UNROOT(p, n);
    munmap(p, n);
}
__attribute__((malloc)) static void *tn_big(size_t n) {
#ifndef TN_ASAN
    if (tn_round(n) == TN_BIG)
        for (int i = 0; i < TN_BIG_KEPT; i++) {
            void *k = __atomic_exchange_n(&tn_big_kept[i], 0, __ATOMIC_ACQUIRE);
            if (k) return memset(k, 0, n); // zeroed as from mmap, as far as asked
        }
#endif
    n = tn_round(n);
    char *p = mmap(0, n + TN_BIG, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED) return 0;
    size_t skip = tn_round((size_t)p) - (size_t)p;
    if (skip) munmap(p, skip);
    if (skip < TN_BIG) munmap(p + skip + n, TN_BIG - skip);
#ifdef MADV_HUGEPAGE
    madvise(p + skip, n, MADV_HUGEPAGE);
#endif
    TN_ROOT(p + skip, n);
    return p + skip;
}
#endif
typedef struct tn_chunk { struct tn_chunk *before; char *end; } tn_chunk;
// Debug libraries (`fledge build --lib` without --release, spec/export.md) set this: their chunks are small and
// aligned to pages, so that the memory of results that have expired can be protected (tn_lib_bury).
TN_VAR int tn_lib_check;
#define TN_LIB_CHUNK ((size_t)256 << 10)
static tn_chunk *tn_lib_chunk(void) {
    void *c = 0;
#ifdef _WIN32
    c = malloc(TN_LIB_CHUNK);
#else
    if (posix_memalign(&c, (size_t)1 << 16, TN_LIB_CHUNK)) c = 0; // 64 KB: a multiple of every page size
#endif
    if (!c) tn_panic(10, 0, 0, 0);
    ((tn_chunk *)c)->end = (char *)c + TN_LIB_CHUNK;
    return c;
}
// Arrays and maps whose items lie outside the chunks (more than TN_SMALL bytes) are listed in a record in the
// chunks, newest first; when a release frees the record, it frees the items too. size: of an array item, 0 for a map,
// -n for a block of n bytes of its own at `owner` (a long text, or the buffer of a growing text).
typedef struct tn_bigrec { struct tn_bigrec *next; void *owner; int64_t size; } tn_bigrec;
// Codes that stand as the size in records of other things. The enum numbers them: give none a value of its own. tn_drop
// has a case for each, so two equal ones do not compile.
enum {
    TN_CODE_LOAN, // a whole arena, see tn_conc
    TN_CODE_OBJC, // an Objective-C object (see tn_objc_take)
    TN_CODE_POOL, // an autorelease pool
    TN_CODE_GONE, // a block that was freed before its region (tn_drop_text)
    TN_CODE_HANDLE, // a task, channel, mutex, ring or atomics (see tn_handle)
    TN_CODES
};
#define TN_LOAN (INT64_MIN + TN_CODE_LOAN)
#define TN_OBJC (INT64_MIN + TN_CODE_OBJC)
#define TN_POOL (INT64_MIN + TN_CODE_POOL)
#define TN_GONE (INT64_MIN + TN_CODE_GONE)
#define TN_HANDLE (INT64_MIN + TN_CODE_HANDLE)
// is it the record of a block of its own, with its size?
#define TN_OWN_BLOCK(r) ((r)->size < 0 && (r)->size >= INT64_MIN + TN_CODES)
// The arena of this thread. One thread-local struct, not a variable each: on macOS finding a thread-local variable
// is a call, made once per variable in a function, so tn_alloc and tn_release made two to four of them.
// loaning: running a part of `parallel` in a loan arena: its chunks stay at 1 MB, which malloc keeps for reuse;
// one of 32 MB would be mapped and zeroed by the system for every part that makes a lot.
// cur and end are not next to each other: clang would load both with one ldp, which on Apple cores waits for the
// store of cur by the allocation before (trees 8% slower).
// text_lo, text_span: see tn_text_put.
typedef struct { char *cur; tn_chunk *now_chunk; char *end; tn_chunk *spare; tn_bigrec *bigs; int loaning; struct tn_lent *loans; uintptr_t text_lo, text_span; struct tn_dels *dels; } tn_arena_state;
TN_TLS(tn_arena_state, tn_ar, )
#define tn_ar TN_TL(tn_ar)
#define tn_cur (tn_ar.cur)
#define tn_end (tn_ar.end)
#define tn_now_chunk (tn_ar.now_chunk)
#define tn_spare (tn_ar.spare)
#define tn_bigs (tn_ar.bigs)
#define tn_loaning (tn_ar.loaning)
#define tn_loans (tn_ar.loans)
// Chunks that arenas of other threads gave back (see tn_arena_free), for the first chunk of a new arena and for
// loans: [0] of 1 MB, [1] of 256 KB, [2] of 64 KB (the sizes a loan grows by, see tn_alloc_slow).
TN_VAR pthread_mutex_t tn_gspare_mu TN_INIT_SYNC(PTHREAD_MUTEX_INITIALIZER);
TN_VAR tn_chunk *tn_gspare[3];
TN_VAR int tn_gspare_n[3];
TN_VAR int tn_all_threads; // see tn_cores
#define TN_LOAN_FIRST ((size_t)64 << 10)
static tn_chunk *tn_gspare_take(int k) {
    if (!__atomic_load_n(&tn_gspare_n[k], __ATOMIC_RELAXED)) return 0;
    pthread_mutex_lock(&tn_gspare_mu);
    tn_chunk *c = tn_gspare[k];
    if (c) { tn_gspare[k] = c->before; __atomic_sub_fetch(&tn_gspare_n[k], 1, __ATOMIC_RELAXED); } // read without the lock
    pthread_mutex_unlock(&tn_gspare_mu);
    return c;
}
// A memory limit for one call of an embedded program (see embed.rs, tn_limit_memory): bytes it may hold, in the
// chunks and outside them. Counted only where the fast paths give way: tn_end stops short of the end of the chunk
// where the limit would be passed, so tn_alloc goes to tn_alloc_slow there. Without a limit tn_lim_max is 0 and
// nothing else changes. tn_lim_used counts all bytes the call holds, except the tn_cur - tn_lim_base last made in
// the current chunk; a chunk that was left counts up to its end.
TN_TLS(int64_t, tn_lim_max, )
#define tn_lim_max TN_TL(tn_lim_max)
TN_TLS(int64_t, tn_lim_used, )
#define tn_lim_used TN_TL(tn_lim_used)
TN_TLS(char *, tn_lim_base, )
#define tn_lim_base TN_TL(tn_lim_base)
TN_TLS(int, tn_lim_soft, ) // see tn_own_big
#define tn_lim_soft TN_TL(tn_lim_soft)
// tn_end at the end of the chunk, or earlier where the limit is
__attribute__((unused)) static void tn_lim_cap(void) {
    if (!tn_now_chunk) return;
    char *e = tn_now_chunk->end;
    int64_t room = tn_lim_max - tn_lim_used - (tn_cur - tn_lim_base);
    if (room < 0) room = 0;
    if (room < e - tn_cur) e = tn_cur + room;
    tn_end = e;
}
__attribute__((unused)) static void tn_lim_settle(void) { tn_lim_used += tn_cur - tn_lim_base; tn_lim_base = tn_cur; }
// n bytes outside the chunks; stops the call with FDG1023 before they are taken when the limit would be passed
__attribute__((unused)) static void tn_lim_take(int64_t n) {
    if (TN_LIKELY(!tn_lim_max)) return;
    tn_lim_settle();
    if (n > 0 && tn_lim_used + n > tn_lim_max) tn_panic(23, 0, tn_lim_max, 0);
    tn_lim_used += n;
    tn_lim_cap();
}
__attribute__((unused)) static void tn_lim_give(int64_t n) { if (tn_lim_max) tn_lim_used -= n; }
// Limit what this thread allocates from now on to max bytes; 0: no limit.
TN void tn_limit_memory(int64_t max) {
    tn_lim_max = max; tn_lim_used = 0; tn_lim_base = tn_cur;
    if (max) tn_lim_cap();
    else tn_end = tn_now_chunk ? tn_now_chunk->end : 0;
}
// bytes held since tn_limit_memory
TN int64_t tn_memory_used(void) { return tn_lim_used + (tn_cur - tn_lim_base); }

static void tn_drop(tn_bigrec *r);
static tn_bigrec *tn_own_big(void *owner, int64_t size);
static void tn_text_made(tn_bigrec *r);
// the table of large data that no region lists, see tn_loose_add: its entries, and their highest address or 0
TN_VAR int64_t tn_loose_n;
TN_VAR uintptr_t tn_loose_hi;
static void tn_loose_forget(const void *owner);
static void tn_loose_since(const char *m);
TN_FAR void tn_loose_range(const char *from, const char *to);
#define TN_LOOSE(m) do { if (__builtin_expect(__atomic_load_n(&tn_loose_hi, __ATOMIC_RELAXED) >= (uintptr_t)(m), 0)) tn_loose_since(m); } while (0)
#ifdef TN_ASAN
static void tn_record_check(const tn_bigrec *r);
static int tn_since(const void *p, const tn_chunk *c);
static void tn_region_fault(const char *when);
#define TN_RECORD(r) tn_record_check(r)
// a loop of a called function has s (tn_side_enter_ks): its owner must not use it before that loop gave it back
#define TN_LENT(s, when) do { if ((s)->by) { fprintf(stderr, "fledge: %s, a side arena is still lent to the loop of a called function\n", when); abort(); } } while (0)
// r ends with the release of m: so does its array or map
#define TN_LEAVES(r, m) do { if ((r)->owner && (r)->size >= 0 && tn_since((r)->owner, 0) && !tn_after((r)->owner, (m))) tn_region_fault("at a release"); } while (0)
#else
#define TN_RECORD(r) ((void)(r))
#define TN_LENT(s, when) ((void)0)
#define TN_LEAVES(r, m) ((void)0)
#endif
TN_COLD TN_FAR void *tn_alloc_slow(int64_t n) {
    if (tn_lim_max) {
        tn_lim_settle();
        int64_t left = tn_now_chunk ? tn_now_chunk->end - tn_cur : 0; // what stays unused in this chunk if it is left
        int fits = n <= 1 << 16 && n <= left;
        if (tn_lim_used + n + (n > 1 << 16 || fits ? 0 : left) > tn_lim_max && !tn_lim_soft) tn_panic(23, 0, tn_lim_max, 0);
        if (fits) { // stopped by the limit, not by the end of the chunk
            void *p = tn_cur; tn_cur += n; tn_lim_cap(); TN_UNPOISON(p, n); return p;
        }
        if (n > 1 << 16) tn_lim_used += n; // freed by tn_drop, through tn_tmp_free
        else tn_lim_used += left;
    }
    if (n > 1 << 16) {
        tn_bigrec *record = tn_own_big(0, -n);
        void *p = (size_t)n < TN_MAP ? malloc((size_t)n) : tn_big((size_t)n);
        if (!p) tn_panic(10, 0, 0, 0);
        record->owner = p;
        tn_text_made(record);
        return p;
    }
    // the second chunk is large; after a small first one (of a message, see tn_arena_small) 1 MB. A loan grows
    // by 256 KB, and from 16 MB on by 1 MB: most loans keep a few hundred KB, and what is left of their last
    // chunk is lost while they live (binary trees built in parallel took twice their size)
    size_t now = tn_now_chunk ? (size_t)(tn_now_chunk->end - (char *)tn_now_chunk) : 0;
    int large = !tn_loaning && now >= (1 << 20), few = tn_loaning && now < (1 << 20);
    if (few) {
        int chunks = 0;
        for (tn_chunk *b = tn_now_chunk; b && chunks < 64; b = b->before) chunks++;
        few = chunks < 64;
    }
    size_t size = large ? (size_t)32 << 20 : few ? TN_LOAN_FIRST * 4 : (size_t)1 << 20;
    // In a loan only a spare chunk with room for n that is no larger than the one it would get anew: what a loop in the
    // same part gave back. The other spare chunks of this thread are larger, and a loan that keeps little would hold them.
    tn_chunk **at = &tn_spare;
    if (tn_loaning)
        while (*at && ((size_t)((*at)->end - (char *)*at) > size || (*at)->end - (char *)(*at + 1) < n)) at = &(*at)->before;
    tn_chunk *c = *at;
    if (c) *at = c->before;
    else if (tn_lib_check && !tn_loaning) c = tn_lib_chunk();
    else {
        int k = size == (size_t)1 << 20 ? 0 : size == TN_LOAN_FIRST * 4 ? 1 : -1;
        if ((!tn_now_chunk || tn_loaning) && k >= 0 && (c = tn_gspare_take(k))) goto got;
        c = large ? tn_big(size) : malloc(size);
        if (!c) c = malloc(size = (size_t)1 << 17);
        if (!c) tn_panic(10, 0, 0, 0);
        c->end = (char *)c + size;
    }
got:
    c->before = tn_now_chunk;
    tn_now_chunk = c;
    char *p = (char *)(c + 1);
    TN_POISON(p, c->end - p);
    TN_UNPOISON(p, n);
    tn_cur = p + n;
    tn_end = c->end;
    if (tn_lim_max) { tn_lim_base = p; tn_lim_cap(); }
    return p;
}
// tn_release(m) frees everything this thread allocated since m = tn_mark(), except large texts.
TN char *tn_mark(void) { return tn_cur; }
// whether p was allocated after mark m of the current arena
static int tn_after(const void *p, const char *m) {
    for (tn_chunk *c = tn_now_chunk; c; c = c->before) {
        int has_m = m > (char *)c && m <= c->end;
        if ((const char *)p > (const char *)c && (const char *)p < c->end) return !has_m || (const char *)p >= m;
        if (has_m) return 0;
    }
    return 0;
}
TN_COLD TN_FAR void tn_drop_after(const char *m) {
    while (tn_bigs && tn_after(tn_bigs, m)) { tn_bigrec *r = tn_bigs; TN_LEAVES(r, m); tn_bigs = r->next; tn_drop(r); }
}
TN_COLD TN_FAR void tn_release_slow(char *m) {
    if (__atomic_load_n(&tn_loose_n, __ATOMIC_RELAXED)) tn_loose_since(m);
    if (tn_lim_max) tn_lim_settle();
    tn_drop_after(m);
    char *top = tn_cur; // how far the current chunk is used; a chunk that was left counts to its end
    while (tn_now_chunk && !(m > (char *)tn_now_chunk && m <= tn_now_chunk->end)) {
        tn_chunk *c = tn_now_chunk;
        if (tn_lim_max) tn_lim_used -= top - (char *)(c + 1);
        top = c->before ? c->before->end : 0;
        TN_POISON(c + 1, c->end - (char *)(c + 1));
        tn_now_chunk = c->before;
        c->before = tn_spare;
        tn_spare = c;
    }
    if (tn_now_chunk) TN_POISON(m, tn_now_chunk->end - m);
    if (tn_lim_max && tn_now_chunk) tn_lim_used -= top - m;
    tn_cur = tn_now_chunk ? m : 0;
    tn_end = tn_now_chunk ? tn_now_chunk->end : 0;
    if (tn_lim_max) { tn_lim_base = tn_cur; tn_lim_cap(); }
}
TN void tn_release(char *m) {
    if (TN_LIKELY(m > (char *)tn_now_chunk && m <= tn_end && tn_now_chunk)) {
        TN_LOOSE(m);
        if (__builtin_expect((char *)tn_bigs >= m && (char *)tn_bigs < tn_cur, 0)) tn_drop_after(m);
        TN_POISON(m, tn_cur - m);
        tn_cur = m;
    } else tn_release_slow(m);
}
__attribute__((malloc)) TN void *tn_alloc(int64_t n) {
    n = (n + 7) & ~(int64_t)7;
    if (TN_LIKELY(n <= tn_end - tn_cur)) { void *p = tn_cur; tn_cur += n; TN_UNPOISON(p, n); return p; }
    return tn_alloc_slow(n);
}
// Loops that keep (see spec/memory.md): each round allocates in a side arena of its own, a chain of chunks on top
// of the arena that was current when the loop began. A value that the round stores in older data is made in, or
// copied to, that older arena; at the start of the next round the side arena is emptied, and after the loop its
// chunks go back to the spare list. The chain stays linked, so a `return` or a runtime error in the loop leaves a
// normal stack of chunks behind. The compiler (src/own.rs) decides which loops and which stores do this.
// A keep loop that frees replaced values (spec/memory.md, "Replaced values") also keeps where the arena below
// stood when the loop began (cur0, chunk0): what lies above was made by this run of the loop. `f` is 0 when the
// loop frees nothing, TN_FREES_ON before the first free, else the lists of freed blocks.
typedef struct { void **v; int32_t n, cap; } tn_fstack;
#define TN_CLASSES (TN_SMALL / 8 + 1) // freed blocks by size, in steps of 8 bytes
typedef struct tn_frees { tn_fstack free[TN_CLASSES]; void **pend; int64_t np, pcap; int16_t used[TN_CLASSES]; uint8_t listed[TN_CLASSES]; int32_t nused; struct tn_frees *next; } tn_frees;
TN_TLS(tn_frees *, tn_fspare, ) // lists of loops that ended, emptied, for the next loop: no calloc per loop
#define tn_fspare TN_TL(tn_fspare)
#define TN_FREES_ON ((tn_frees *)1)
typedef struct tn_side { char *cur, *end; tn_chunk *chunk, *bottom; tn_bigrec *bigs; char *cur0; tn_chunk *chunk0; tn_frees *f; int64_t np; struct tn_side *up, *over, *by; char *cur1; tn_chunk *chunk1; tn_frees *f1; int64_t np1; } tn_side;
_Static_assert(sizeof(tn_side) <= 128, "tn_side must fit the slots in clif.rs and interp.rs");
_Static_assert(_Alignof(tn_side) <= _Alignof(uint64_t), "tn_side must be aligned in the interpreter slot");
// A loop in a function that got the arena ks of its caller (tn_ks) frees what it replaces there too: while it runs, ks has
// the marks and lists of this loop (tn_side_enter_ks), and its own ones wait in cur1, chunk1, f1, np1. `by` is the side
// arena of that loop, whose `over` is ks. Nothing else stores into ks meanwhile: such a loop calls no function that takes it.
// the side arenas of this thread, innermost first (see tn_home)
TN_TLS(tn_side *, tn_sides, )
#define tn_sides TN_TL(tn_sides)
// The arena that a keep loop gives to a function that stores into its parameters' data (Facts::pkeep in fast.rs):
// set right before the call, taken (and cleared) by the function first. A null tn_side * in the functions below
// means the current arena: such a function called from elsewhere stores as usual.
TN_TLS(tn_side *, tn_ks, )
#define tn_ks TN_TL(tn_ks)
// Set with tn_ks when the keep loop lets the function free what its stores replace in that arena (own::Keep::dcalls):
// nothing in the loop can hold such a value any more. Taken with tn_ks.
TN_TLS(int64_t, tn_ksd, )
#define tn_ksd TN_TL(tn_ksd)
// Texts in blocks of their own (records with a size below 0) that this thread made since its outermost keep loop began:
// a hash table from block to record, for tn_young_big. It answers in the same time however many blocks a round makes.
// A block that is missing would be taken for older data, so every place that makes or moves one calls tn_text_made;
// loops go on on another thread only with their coroutine, which has a table of its own. An entry that is left over (the
// block was freed by another thread) only costs a copy; its record may be gone, so only its address is looked at.
// All blocks lie in text_lo .. text_lo + text_span (both 0: there are none), so most questions end at that test.
typedef struct { const void *block; const tn_bigrec *rec; } tn_text_at;
typedef struct { tn_text_at *at; int64_t cap, n; } tn_text_table; // cap: a power of 2, or 0
TN_TLS(tn_text_table, tn_texts, )
#define tn_texts TN_TL(tn_texts)
static int64_t tn_text_home(const void *block) { return (int64_t)((uint64_t)(uintptr_t)block * 0x9E3779B97F4A7C15u >> 24) & (tn_texts.cap - 1); }
static int64_t tn_text_slot(const void *block) {
    int64_t i = tn_text_home(block);
    while (tn_texts.at[i].block && tn_texts.at[i].block != block) i = (i + 1) & (tn_texts.cap - 1);
    return i;
}
static void tn_text_none(void) {
    if (tn_texts.cap > 1024) { free(tn_texts.at); tn_texts = (tn_text_table){ 0, 0, 0 }; }
    else if (tn_texts.n) memset(tn_texts.at, 0, (size_t)tn_texts.cap * sizeof *tn_texts.at);
    tn_texts.n = 0;
    tn_ar.text_lo = tn_ar.text_span = 0;
}
static void tn_text_put(const void *block, const tn_bigrec *r) {
    if (tn_texts.n * 2 >= tn_texts.cap) {
        tn_text_table old = tn_texts;
        int64_t cap = old.cap ? 2 * old.cap : 64;
        tn_text_at *at = calloc((size_t)cap, sizeof *at);
        if (!at) { tn_ar.text_lo = 1; tn_ar.text_span = UINTPTR_MAX; return; } // see tn_young_big
        tn_texts = (tn_text_table){ at, cap, old.n };
        for (int64_t i = 0; i < old.cap; i++) if (old.at[i].block) tn_texts.at[tn_text_slot(old.at[i].block)] = old.at[i];
        free(old.at);
    }
    tn_text_at *t = &tn_texts.at[tn_text_slot(block)];
    tn_texts.n += !t->block;
    t->block = block; t->rec = r;
    uintptr_t lo = tn_ar.text_lo, hi = lo + tn_ar.text_span, a = (uintptr_t)block;
    if (tn_ar.text_span == UINTPTR_MAX) return;
    if (!lo || a < lo) lo = a;
    if (a + 16 > hi) hi = a + 16; // a text starts at its block, or 16 bytes later (tn_append_slow)
    tn_ar.text_lo = lo; tn_ar.text_span = hi - lo;
}
static void tn_text_made(tn_bigrec *r) { if (tn_sides) tn_text_put(r->owner, r); }
static void tn_text_gone(const void *block, const tn_bigrec *r) {
    if (!tn_texts.n) return;
    int64_t i = tn_text_slot(block), m = tn_texts.cap - 1;
    if (!tn_texts.at[i].block || tn_texts.at[i].rec != r) return;
    tn_texts.n--;
    for (int64_t k = (i + 1) & m; tn_texts.at[k].block; k = (k + 1) & m) // entries after the gap that may stand in it
        if (((k - tn_text_home(tn_texts.at[k].block)) & m) >= ((k - i) & m)) { tn_texts.at[i] = tn_texts.at[k]; i = k; }
    tn_texts.at[i].block = 0;
}
static void *tn_sides_now(void) { return tn_sides; }
// After an error that left keep loops: s was the innermost side arena before. The chunks of the others stay in the
// list of the current arena, so the next release of an older mark frees them.
static void tn_over_end(tn_side *ks);
static void tn_dels_back(const char *frame);
static void tn_sides_back(void *s) {
    if (tn_ar.dels) tn_dels_back(__builtin_frame_address(0));
    tn_sides = s; tn_ks = 0; tn_ksd = 0;
    for (tn_side *d = s; d; d = d->up) { // a loop that goes on (the error was in a part it ran) keeps what it borrowed
        tn_side *l = s;
        while (l && l != d->by) l = l->up;
        if (!l) tn_over_end(d);
    }
}
TN tn_side *tn_ks_take(void) { tn_side *s = tn_ks; tn_ks = 0; return s; }
TN int64_t tn_ksd_take(void) { int64_t d = tn_ksd; tn_ksd = 0; return d; }
TN void tn_ks_set(tn_side *s) { if (s) TN_LENT(s, "at a call"); tn_ks = s; tn_ksd = 0; }
TN void tn_ks_set_d(tn_side *s) { tn_ks_set(s); tn_ksd = s != 0; }
TN void tn_side_enter(tn_side *s) {
    if (!tn_sides && tn_ar.text_lo) tn_text_none();
    s->up = tn_sides; tn_sides = s;
    s->cur = tn_cur; s->end = tn_end; s->chunk = tn_now_chunk; s->bigs = tn_bigs;
    s->cur0 = tn_cur; s->chunk0 = tn_now_chunk; s->f = 0; s->np = 0; s->over = s->by = 0;
    tn_chunk *c = tn_spare;
    if (c) tn_spare = c->before;
    else {
        size_t size = (size_t)1 << 20;
        if (!(c = tn_gspare_take(0))) {
            if (!(c = malloc(size))) tn_panic(10, 0, 0, 0);
            c->end = (char *)c + size;
        }
        TN_POISON(c + 1, c->end - (char *)(c + 1)); // a spare chunk is poisoned already
    }
    c->before = tn_now_chunk;
    tn_now_chunk = s->bottom = c;
    tn_cur = (char *)(c + 1);
    tn_end = c->end;
}
static void tn_frees_back(tn_side *s) {
    if (s->f > TN_FREES_ON) {
        tn_frees *f = s->f;
        for (int32_t i = 0; i < f->nused; i++) { f->free[f->used[i]].n = 0; f->listed[f->used[i]] = 0; }
        f->nused = 0; f->np = 0;
        f->next = tn_fspare;
        tn_fspare = f;
    }
}
// The loop that had ks ended: ks has its own marks and lists again.
static void tn_over_end(tn_side *ks) {
    if (!ks || !ks->by) return;
    tn_frees_back(ks);
    ks->cur0 = ks->cur1; ks->chunk0 = ks->chunk1; ks->f = ks->f1; ks->np = ks->np1; ks->by = 0;
}
// whether p is in chunk c or in a later one of this thread
static int tn_since(const void *p, const tn_chunk *c) {
    for (tn_chunk *k = tn_now_chunk; k; k = k->before) {
        if ((const char *)p > (const char *)k && (const char *)p < k->end) return 1;
        if (k == c) return 0;
    }
    return 0;
}
TN void tn_side_exit(tn_side *s) {
    TN_LENT(s, "at the end of a loop");
    if (__builtin_expect(__atomic_load_n(&tn_loose_n, __ATOMIC_RELAXED) != 0, 0)) tn_loose_since((char *)(s->bottom + 1));
    if (tn_bigs) tn_drop_after((char *)(s->bottom + 1));
    // the last chunk is poisoned from tn_cur on: with 1 MB each time a call that has a region took 50 us (AddressSanitizer)
    for (char *top = tn_cur;; top = tn_now_chunk->end) {
        tn_chunk *c = tn_now_chunk;
        TN_POISON(c + 1, top - (char *)(c + 1));
        tn_now_chunk = c->before;
        c->before = tn_spare;
        tn_spare = c;
        if (c == s->bottom) break;
    }
    tn_cur = s->cur; tn_end = s->end; tn_now_chunk = s->chunk; tn_bigs = s->bigs;
    tn_sides = s->up;
    tn_frees_back(s);
    tn_over_end(s->over);
}
// A `return` from inside keep loops, of which s belongs to the outermost: what they made becomes part of the arena
// below, also the records of large buffers there.
TN void tn_side_drop(tn_side *s) {
    for (tn_side *d = tn_sides; d; d = d->up) {
        tn_bigrec **q = &tn_bigs;
        while (*q && tn_since(*q, d->bottom)) q = &(*q)->next;
        *q = d->bigs; // the same list as when the loop began, with what was added below since
        tn_frees_back(d);
        tn_over_end(d->over);
        tn_sides = d->up;
        if (d == s) return;
    }
    tn_sides = s->up;
}
// tn_use(s) makes the arena below the side arena of s current, tn_unuse(s) goes back.
// Null stands for the current arena.
TN_INLINE void tn_use(tn_side *s) {
    if (!s) return;
    char *c = tn_cur, *e = tn_end;
    tn_chunk *k = tn_now_chunk;
    tn_bigrec *b = tn_bigs;
    tn_cur = s->cur; tn_end = s->end; tn_now_chunk = s->chunk; tn_bigs = s->bigs;
    s->cur = c; s->end = e; s->chunk = k; s->bigs = b;
}
TN_INLINE void tn_unuse(tn_side *s) {
    if (!s) return;
    tn_use(s);
    s->bottom->before = s->chunk; // the arena below may have a new chunk now
}
// whether p was made in the side arena of s or in a later one
TN_INLINE int tn_young(const void *p, tn_side *s) {
    for (tn_chunk *c = tn_now_chunk;; c = c->before) {
        if ((const char *)p > (const char *)c && (const char *)p < c->end) return 1;
        if (c == s->bottom) return 0;
    }
}
TN_COLD TN_FAR void *tn_alloc_in_slow(tn_side *s, int64_t n) {
    tn_use(s);
    void *p = tn_alloc(n);
    tn_unuse(s);
    return p;
}
// tn_alloc in the arena below the side arena of s
static void *tn_reuse(tn_side *s, int64_t n);
__attribute__((malloc)) TN_INLINE void *tn_alloc_in(tn_side *s, int64_t n) {
    if (!s) return tn_alloc(n);
    n = (n + 7) & ~(int64_t)7;
    if (__builtin_expect(s->f > TN_FREES_ON, 0)) { void *p = tn_reuse(s, n); if (p) return p; }
    if (TN_LIKELY(n <= s->end - s->cur)) { void *p = s->cur; s->cur += n; TN_UNPOISON(p, n); return p; }
    return tn_alloc_in_slow(s, n);
}
// The functions with an `rs` take small blocks from the freed ones of keep loop rs (when it is not 0), which grows
// data in the arena below it (spec/memory.md, "Replaced values").
static tn_bigrec *tn_own_big_rs(void *owner, int64_t size, tn_side *rs) {
    if (__builtin_expect(__atomic_load_n(&tn_loose_n, __ATOMIC_RELAXED) != 0, 0) && owner && size >= 0) tn_loose_forget(owner);
    tn_bigrec *r = rs ? tn_reuse(rs, (sizeof *r + 7) & ~(size_t)7) : 0;
    if (!r) {
        tn_lim_soft = 1; // the block exists already: the record may pass the memory limit, else a stop here would lose the block
        r = tn_alloc(sizeof *r);
        tn_lim_soft = 0;
    }
    r->next = tn_bigs; r->owner = owner; r->size = size;
    if (owner && TN_OWN_BLOCK(r)) tn_text_made(r);
    return tn_bigs = r;
}
static tn_bigrec *tn_own_big(void *owner, int64_t size) { return tn_own_big_rs(owner, size, 0); }
// What parts of `parallel` made on other threads lies in arenas on loan (see tn_conc), in no chunk of this thread's
// own: tn_loans, the newest first. Such a loan is as old as its record.
typedef struct { char *cur, *end; tn_chunk *chunk; tn_bigrec *bigs; struct tn_lent *loans; struct tn_dels *dels; } tn_arena;
typedef struct tn_lent { tn_arena a; tn_bigrec *rec; struct tn_lent *up; } tn_lent;
TN_FAR void tn_arena_free(tn_arena *a);
static void tn_dels_free(struct tn_dels *d);
TN int64_t tn_del_open(void);
TN void tn_del_close(int64_t i);
// whether p is in this arena, in a block of its own that the arena lists, or in a loan to it
static int tn_arena_has(const tn_arena *a, const void *p) {
    for (tn_chunk *c = a->chunk; c; c = c->before) if ((const char *)p > (const char *)c && (const char *)p < c->end) return 1;
    for (tn_bigrec *r = a->bigs; r; r = r->next)
        if (r->owner && TN_OWN_BLOCK(r) && (const char *)p >= (const char *)r->owner && (const char *)p - (const char *)r->owner < -r->size) return 1;
    for (tn_lent *l = a->loans; l; l = l->up) if (tn_arena_has(&l->a, p)) return 1;
    return 0;
}
// whether p is in a loan that is younger than the side arena s
TN_COLD TN_FAR int tn_young_lent(const void *p, tn_side *s) {
    for (tn_lent *l = tn_loans; l && tn_young(l->rec, s); l = l->up) if (tn_arena_has(&l->a, p)) return 1;
    return 0;
}
// The last block of more than TN_SMALL bytes (from malloc) that this thread freed, kept for the next one of the same
// size: a loop that makes a large temporary in each round then uses one block, as C that allocates once does.
// macOS's malloc takes such blocks from regions of the processor that asks: when the thread has moved to another
// one, the next block comes from another region while the freed one stays in memory, and such a loop held 2 to
// 4 MB more than its C (bench/modules/audio, tones). Freed with the other buffers of the thread.
#ifdef __APPLE__
size_t malloc_size(const void *p);
TN_TLS(void *, tn_kept, )
#define tn_kept TN_TL(tn_kept)
TN_TLS(size_t, tn_kept_n, )
#define tn_kept_n TN_TL(tn_kept_n)
static inline void *tn_mem(size_t n) {
    if (tn_kept_n == n) { void *p = tn_kept; tn_kept = 0; tn_kept_n = 0; return p; }
    return malloc(n);
}
static inline void *tn_mem0(size_t n) { // zeroed
    if (tn_kept_n == n) { void *p = tn_kept; tn_kept = 0; tn_kept_n = 0; return memset(p, 0, n); }
    return calloc(1, n);
}
// (not under AddressSanitizer, which must see the block freed: a use after it is then a report, tests/objc/ends.c)
static void tn_mem_free(void *p, size_t n) {
#ifdef TN_ASAN
    const int asan = 1;
#else
    const int asan = 0;
#endif
    if (asan || n <= TN_SMALL || !p || malloc_size(p) < n) { free(p); return; }
    void *old = tn_kept;
    tn_kept = p;
    tn_kept_n = n;
    free(old);
}
static void tn_kept_free(void) { free(tn_kept); tn_kept = 0; tn_kept_n = 0; }
#else
#define tn_mem malloc
#define tn_mem0(n) calloc(1, n)
#define tn_mem_free(p, n) free(p)
#define tn_kept_free() ((void)0)
#endif
// Data of arrays and of strings that still grow. `n` and `old` are sizes in bytes; panics when there is no memory.
static inline __attribute__((always_inline)) void *tn_data_rs(size_t n, int64_t line, tn_side *rs) {
    if (n <= TN_SMALL) {
        if (rs) { void *p = tn_reuse(rs, ((int64_t)n + 7) & ~(int64_t)7); if (p) return p; }
        return tn_alloc((int64_t)n);
    }
    tn_lim_take((int64_t)n);
    void *p = n < TN_MAP ? tn_mem(n) : tn_big(n);
    if (!p) tn_panic(10, line, 0, 0);
    return p;
}
static void *tn_data(size_t n, int64_t line) { return tn_data_rs(n, line, 0); }
#if defined(__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__) && !defined(MREMAP_MAYMOVE)
// <mach/mach_vm.h> without the header, which costs every release build time: macOS's mremap. The pages of an
// array that grows past a few MB move to its new place instead of being copied (VM_FLAGS_FIXED | VM_FLAGS_OVERWRITE;
// copy 0: the target takes the source's memory; VM_INHERIT_COPY).
extern unsigned int mach_task_self_;
extern int mach_vm_remap(unsigned int, uint64_t *, uint64_t, uint64_t, int, unsigned int, uint64_t, int, int *, int *, unsigned int);
#define TN_VM_FIXED_OVERWRITE 0x4000
#endif
static void *tn_resize_rs(void *p, size_t old, size_t n, tn_side *rs) {
    void *q;
    if (tn_frozen(p)) tn_frozen_fault();
    if (old >= TN_MAP && n >= TN_MAP) {
        tn_lim_take((int64_t)n - (int64_t)old);
        if (tn_round(old) == tn_round(n)) return p;
        q = tn_big(n); // a place for the old pages, so that they stay aligned
#ifdef MREMAP_MAYMOVE
        if (q) { TN_UNROOT(q, tn_round(n)); TN_UNROOT(p, tn_round(old)); }
        if (q) q = mremap(p, tn_round(old), tn_round(n), MREMAP_MAYMOVE | MREMAP_FIXED, q);
        if (q && q != MAP_FAILED) TN_ROOT(q, tn_round(n));
        if (!q || q == MAP_FAILED) tn_panic(10, 0, 0, 0);
#elif defined(__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__) // macOS: move the pages to the new place, copy nothing
        if (!q) tn_panic(10, 0, 0, 0);
        uint64_t to = (uint64_t)(uintptr_t)q;
        int cur, max;
        if (mach_vm_remap(mach_task_self_, &to, tn_round(old < n ? old : n), 0, TN_VM_FIXED_OVERWRITE, mach_task_self_, (uint64_t)(uintptr_t)p, 0, &cur, &max, 1) != 0)
            memcpy(q, p, old < n ? old : n);
        tn_unmap_now(p, tn_round(old)); // its pages may now be q's: never kept for another block
#else // no mremap: copy the pages
        if (!q) tn_panic(10, 0, 0, 0);
        memcpy(q, p, old < n ? old : n);
        tn_unmap(p, tn_round(old));
#endif
        return q;
    }
    if (old > TN_SMALL && old < TN_MAP && n > TN_SMALL && n < TN_MAP) {
        tn_lim_take((int64_t)n - (int64_t)old);
        q = realloc(p, n);
        if (!q) tn_panic(10, 0, 0, 0);
        return q;
    }
    q = tn_data_rs(n, 0, rs);
    memcpy(q, p, old < n ? old : n);
    if (old > TN_SMALL) { if (old < TN_MAP) free(p); else tn_unmap(p, tn_round(old)); tn_lim_give((int64_t)old); }
    return q;
}
static void *tn_resize(void *p, size_t old, size_t n) { return tn_resize_rs(p, old, n, 0); }
// memory for a while
static void *tn_tmp(size_t n) {
    tn_lim_take((int64_t)n);
    void *p = n < TN_MAP ? tn_mem(n) : tn_big(n);
    if (!p) tn_panic(10, 0, 0, 0);
    return p;
}
static void tn_tmp_free(void *p, size_t n) {
    if (tn_frozen(p)) tn_frozen_fault();
    if (n < TN_MAP) tn_mem_free(p, n); else tn_unmap(p, tn_round(n));
    tn_lim_give((int64_t)n);
}

// memcpy and equality that are quick for a few bytes
static inline void tn_cp(char *to, const char *s, int64_t n) {
    if (n > 16) { memcpy(to, s, (size_t)n); return; }
    if (n >= 8) { uint64_t a, b; memcpy(&a, s, 8); memcpy(&b, s + n - 8, 8); memcpy(to, &a, 8); memcpy(to + n - 8, &b, 8); return; }
    if (n >= 4) { uint32_t a, b; memcpy(&a, s, 4); memcpy(&b, s + n - 4, 4); memcpy(to, &a, 4); memcpy(to + n - 4, &b, 4); return; }
    if (n > 0) { char a = s[0], b = s[n >> 1], c = s[n - 1]; to[0] = a; to[n >> 1] = b; to[n - 1] = c; }
}
static inline uint64_t tn_u64(const char *s) { uint64_t x; memcpy(&x, s, 8); return x; }
// up to 8 bytes at s as a number; different texts of one length give different numbers
static inline uint64_t tn_few(const char *s, int64_t n) {
    if (n >= 4) { uint32_t a, b; memcpy(&a, s, 4); memcpy(&b, s + n - 4, 4); return (uint64_t)a << 32 | b; }
    return n ? (uint64_t)(uint8_t)s[0] << 16 | (uint64_t)(uint8_t)s[n >> 1] << 8 | (uint8_t)s[n - 1] : 0;
}
static inline int tn_same(const char *a, const char *b, int64_t n) {
    if (n <= 8) return tn_few(a, n) == tn_few(b, n);
    if (n > 32) return memcmp(a, b, (size_t)n) == 0;
    for (int64_t i = 0; i < n - 8; i += 8) if (tn_u64(a + i) != tn_u64(b + i)) return 0;
    return tn_u64(a + n - 8) == tn_u64(b + n - 8);
}

static inline tn_str *tn_text(int64_t n) {
    if (__builtin_expect(n > INT32_MAX, 0)) tn_panic(10, 0, 0, 0);
    tn_str *r = tn_alloc(4 + n); r->len = (int32_t)n; return r;
}
TN_VAR struct { tn_len len; char d[4]; } tn_bytes[257]; // every text of one byte, and the empty one; set by tn_init
static void tn_bytes_init(void) { for (int i = 0; i < 256; i++) { tn_bytes[i].len = 1; tn_bytes[i].d[0] = (char)i; } }
static tn_str *tn_mk(const char *s, int64_t n) {
    if (n <= 1) return (tn_str *)&tn_bytes[n ? (uint8_t)*s : 256];
    tn_str *r = tn_text(n); tn_cp(r->d, s, n); return r;
}
TN_FAR tn_str *tn_keep_str_slow(tn_str *x, tn_side *s) {
    int64_t n = x->len;
    if (n <= 1) return (tn_str *)&tn_bytes[n ? (uint8_t)x->d[0] : 256];
    tn_str *r = tn_alloc_in(s, 4 + n);
    r->len = (tn_len)n;
    tn_cp(r->d, x->d, n);
    return r;
}
// x itself, or a copy in the arena below the side arena of s when x is younger
// A text outside the chunks is young when a record younger than s leads to it. Its length says nothing: a buffer that
// `+=` filled half, or room for a whole answer whose body is empty, is a block of its own too.
static int tn_text_young(const void *block, tn_side *s) {
    const tn_text_at *t = &tn_texts.at[tn_text_slot(block)];
    return t->block && tn_young(t->rec, s);
}
TN_COLD TN_FAR int tn_young_big(const tn_str *x, tn_side *s) {
    if (tn_ar.text_span == UINTPTR_MAX) return 1; // there was no memory for the table: a copy is never wrong
    return tn_text_young(x, s) || tn_text_young((const char *)x - 16, s);
}
#define TN_YOUNG_BIG(x, s) ((uintptr_t)(x) - tn_ar.text_lo <= tn_ar.text_span && tn_young_big(x, s))
#ifdef TN_ASAN
// A text that a keep loop takes for older than its round has to be in memory that is known to be older. Builds with
// -fsanitize=address stop when it is in none. Parts of `parallel` also keep texts of the thread that started them.
extern const void *__sanitizer_get_allocated_begin(const void *p) __attribute__((weak)); // not in old compilers
static int tn_elsewhere(const void *x);
static tn_str *tn_old_check(tn_str *x) {
    if (tn_loaning || tn_in_part || tn_part) return x;
    tn_arena a = { tn_cur, tn_end, tn_now_chunk, tn_bigs, tn_loans };
    if (tn_arena_has(&a, x)) return x;
    for (tn_side *d = tn_sides; d; d = d->up) {
        a = (tn_arena){ d->cur, d->end, d->chunk, d->bigs, 0 };
        if (tn_arena_has(&a, x)) return x;
    }
    if (!__sanitizer_get_allocated_begin || !__sanitizer_get_allocated_begin(x)) return x; // not from malloc: a literal
    if (tn_elsewhere(x)) return x;
    fprintf(stderr, "fledge: a loop keeps a text that is in no region of this thread\n");
    abort();
}
#define TN_OLD(x) tn_old_check(x)
#else
#define TN_OLD(x) (x)
#endif
TN_INLINE tn_str *tn_keep_str(tn_str *x, tn_side *s) {
    if (!s) return x;
    // most young texts are in the first chunk of the side arena
    if ((char *)x > (char *)s->bottom && (char *)x < s->bottom->end) return tn_keep_str_slow(x, s);
    return tn_young(x, s) || TN_YOUNG_BIG(x, s) || (tn_loans && tn_young_lent(x, s)) ? tn_keep_str_slow(x, s) : TN_OLD(x);
}
TN tn_str *tn_concat(tn_str *a, tn_str *b) {
    tn_str *r = tn_text((int64_t)a->len + b->len);
    tn_cp(r->d, a->d, a->len); tn_cp(r->d + a->len, b->d, b->len); return r;
}
// a + b + ... in one step
TN tn_str *tn_concat_n(tn_str **v, int64_t n) {
    int64_t len = 0;
    for (int64_t i = 0; i < n; i++) len += v[i]->len;
    tn_str *r = tn_text(len);
    char *o = r->d;
    for (int64_t i = 0; i < n; i++) { tn_cp(o, v[i]->d, v[i]->len); o += v[i]->len; }
    return r;
}
// s += x for a variable. With `own` nothing else refers to the text of s: it came from this function, and the
// variable was not used as a value since. Such a text has free space behind it, and its capacity stands before it.
TN_COLD TN_FAR tn_str *tn_append_slow(tn_str *s, int64_t own, tn_str *x, tn_side *rs) {
    int64_t n = s->len, k = x->len, need = n + k;
    if (need > INT32_MAX) tn_panic(10, 0, 0, 0);
    int64_t cap = need < 16 ? 20 : own ? 2 * need : need + need / 8;
    if (cap > INT32_MAX) cap = INT32_MAX;
    // 8 bytes for the record of a large buffer (see tn_bigrec) or 0, 8 for the capacity, 4 for the length, then the text
    int64_t *b;
    tn_bigrec *rec = 0;
    if (own) {
        int64_t *p = (int64_t *)s - 2;
        int self = x == s;
        rec = (tn_bigrec *)p[0];
        b = tn_resize_rs(p, (size_t)p[1] + 20, (size_t)cap + 20, rs);
        if (rec) tn_text_gone(p, rec); // after it: an error there leaves the block as it was
        if (self) x = (tn_str *)(b + 2);
    } else {
        b = tn_data_rs((size_t)cap + 20, 0, rs);
        tn_cp((char *)b + 20, s->d, n);
    }
    if (cap + 20 > TN_SMALL) {
        if (rec) { rec->owner = b; rec->size = -(cap + 20); tn_text_made(rec); }
        else rec = tn_own_big_rs(b, -(cap + 20), rs);
    }
    b[0] = (int64_t)rec;
    b[1] = cap;
    tn_str *r = (tn_str *)(b + 2);
    tn_cp(r->d + n, x->d, k);
    r->len = (int32_t)need;
    return r;
}
TN tn_str *tn_append(tn_str *s, int64_t own, tn_str *x) {
    int64_t n = s->len, k = x->len;
    if (!own || n + k > ((int64_t *)s)[-1]) return tn_append_slow(s, own, x, 0);
    tn_cp(s->d + n, x->d, k);
    s->len = (int32_t)(n + k);
    return s;
}
static int tn_young_in(const void *p, tn_side *s);
static void tn_pend(tn_side *s, void *p, int64_t n);
// In a loop that frees (a->f), the buffer that a str variable leaves behind is freed when this run made it: such a
// variable gets its values only from tn_set_in and tn_append_in there, and stores copy texts (own.rs).
static void tn_untext(tn_str *s, tn_str *r, tn_side *a) {
    if (s == r || !a->f || !tn_young_in(s, a)) return;
    int64_t *b = (int64_t *)s - 2;
    if (!b[0] && b[1] + 20 <= TN_SMALL) tn_pend(a, b, b[1] + 20);
}
// s += x for a variable older than the loop round
TN tn_str *tn_append_in(tn_str *s, int64_t own, tn_str *x, tn_side *a) {
    int64_t n = s->len, k = x->len;
    if (own && n + k <= ((int64_t *)s)[-1]) { tn_cp(s->d + n, x->d, k); s->len = (int32_t)(n + k); return s; }
    tn_use(a);
    tn_str *r = tn_append_slow(s, own, x, a->f > TN_FREES_ON ? a : 0);
    tn_unuse(a);
    tn_untext(s, r, a);
    return r;
}
// s = x for a str variable older than the loop round: x goes into the buffer of s while nothing else has seen it
TN tn_str *tn_set_in(tn_str *s, int64_t own, tn_str *x, tn_side *a) {
    int64_t k = x->len;
    if (own && k <= ((int64_t *)s)[-1]) { memmove(s->d, x->d, (size_t)k); s->len = (int32_t)k; return s; }
    tn_use(a);
    tn_str *r = tn_append_slow((tn_str *)&tn_bytes[256], 0, x, a->f > TN_FREES_ON ? a : 0);
    tn_unuse(a);
    tn_untext(s, r, a);
    return r;
}
TN int64_t tn_streq(tn_str *a, tn_str *b) { return a->len == b->len && tn_same(a->d, b->d, a->len); }
// s[a..b]; b is INT64_MAX for s[a..]
TN tn_str *tn_slice(tn_str *s, int64_t a, int64_t b, int64_t line) {
    if (b == INT64_MAX) b = s->len;
    if (b < 0 || b > s->len) tn_panic(6, line, b, s->len);
    if (a < 0 || a > b) tn_panic(106, line, a, b);
    return tn_mk(s->d + a, b - a);
}
TN tn_str *tn_chr(int64_t c, int64_t line) { if (c < 0 || c > 255) tn_panic(7, line, c, 0); return (tn_str *)&tn_bytes[c]; }
// For `extern fn`: a copy of a str that ends in a zero byte, as C texts do, and a str from such a C text.
// The copy of a str for C, valid during the call. Large texts go to buffers that the next call reuses instead of
// the arena, so that a loop that passes megabytes to C does not keep a copy of each. tn_cstr_reset starts a call.
#define TN_CSTR_BIG 65536
#define TN_CSTR_SLOTS 16
// One for all C units of a split build: tn_thread_memory frees them when a thread of a module ends.
typedef struct { char *p; size_t cap; } tn_cstr_slot;
TN_TLS(tn_cstr_slot, tn_cstr_ring, [TN_CSTR_SLOTS])
#define tn_cstr_ring TN_TL(tn_cstr_ring)
TN_TLS(unsigned, tn_cstr_next, )
#define tn_cstr_next TN_TL(tn_cstr_next)
TN_TLS(int, tn_lib_depth, )
#define tn_lib_depth TN_TL(tn_lib_depth)
// A nested call from C must not overwrite the outer call's arguments.
// Allocate a private set of slots only if the nested call passes a large text.
TN_TLS(tn_cstr_slot *, tn_cstr_nested, )
#define tn_cstr_nested TN_TL(tn_cstr_nested)
static void tn_cstr_clear(tn_cstr_slot *slots) {
    for (int i = 0; i < TN_CSTR_SLOTS; i++) free(slots[i].p);
    memset(slots, 0, TN_CSTR_SLOTS * sizeof *slots);
}
static char *tn_cstr_buffer(unsigned k, size_t cap) {
    tn_cstr_slot *slots = tn_cstr_ring;
    if (tn_lib_depth > 1) {
        if (!tn_cstr_nested) {
            tn_cstr_nested = calloc(TN_CSTR_SLOTS, sizeof *slots);
            if (!tn_cstr_nested) tn_panic(10, 0, 0, 0);
        }
        slots = tn_cstr_nested;
    }
    if (slots[k].cap < cap) {
        char *next = malloc(cap);
        if (!next) tn_panic(10, 0, 0, 0);
        free(slots[k].p);
        slots[k] = (tn_cstr_slot){ next, cap };
    }
    return slots[k].p;
}
TN void tn_cstr_reset(void) { tn_cstr_next = 0; }
TN char *tn_cstr(tn_str *s) {
    char *p;
    if (s->len >= TN_CSTR_BIG && tn_cstr_next < TN_CSTR_SLOTS) {
        p = tn_cstr_buffer(tn_cstr_next++, (size_t)s->len + 1);
    } else {
        p = tn_alloc((int64_t)s->len + 1);
    }
    if (s->len == 1) p[0] = s->d[0];
    else if (s->len != 0) memcpy(p, s->d, (size_t)s->len);
    p[s->len] = 0;
    return p;
}
// The same into b, which has room for 64 bytes, when the text fits: no memory to free.
TN char *tn_cstr_in(tn_str *s, char *b) {
    if (s->len >= 64) return tn_cstr(s);
    tn_cp(b, s->d, s->len); b[s->len] = 0; return b;
}
// The copy for parameter k of a call into b (64 bytes) when it fits, else as tn_cstr, but a large text goes to
// buffer k, which needs no tn_cstr_reset: the next call reuses it.
TN_COLD TN_FAR char *tn_cstr_big(tn_str *s, int64_t k) {
    if (s->len < TN_CSTR_BIG || k >= TN_CSTR_SLOTS) {
        char *p = tn_alloc((int64_t)s->len + 1);
        memcpy(p, s->d, (size_t)s->len);
        p[s->len] = 0;
        return p;
    }
    char *p = tn_cstr_buffer((unsigned)k, (size_t)s->len + 1);
    memcpy(p, s->d, (size_t)s->len);
    p[s->len] = 0;
    return p;
}
TN char *tn_cstr_at(tn_str *s, char *b, int64_t k) {
    if (TN_LIKELY(s->len < 64)) { tn_cp(b, s->d, s->len); b[s->len] = 0; return b; }
    return tn_cstr_big(s, k);
}
// A text that C of a standard module writes for Fledge in place: tn_module_room(n) gives room for n bytes and a
// zero byte in the current arena, tn_module_room_end(p, k) sets the length to k <= n. When the extern fn returns p,
// Fledge gets that text itself instead of a copy (tn_from_cstr), also with zero bytes in it.
TN_TLS(tn_str *, tn_ctext, ) // shared by the units of a release build
#define tn_ctext TN_TL(tn_ctext)
TN char *tn_module_room(int64_t n) {
    tn_str *r = tn_text(n + 1);
    r->len = (tn_len)n;
    r->d[n] = 0;
    tn_ctext = r;
    return r->d;
}
// The same without handing the text to tn_from_cstr: for C that builds a text it gives back inside a struct.
TN char *tn_module_room_quiet(int64_t n) {
    tn_str *r = tn_text(n + 1);
    r->len = (tn_len)n;
    r->d[n] = 0;
    return r->d;
}
TN void tn_module_room_end(char *p, int64_t k) {
    tn_str *r = (tn_str *)(p - offsetof(tn_str, d));
    r->len = (tn_len)k;
    p[k] = 0;
}
TN tn_str *tn_from_cstr(const char *p) {
    tn_str *c = tn_ctext;
    tn_ctext = 0;
    if (c && p == c->d && c->len > 1) return c;
    if (c && p == c->d) return tn_mk(p, c->len);
    if (!p || !p[0]) return (tn_str *)&tn_bytes[256];
    if (!p[1]) return (tn_str *)&tn_bytes[(uint8_t)p[0]];
    return tn_mk(p, (int64_t)strlen(p));
}
// str(b) of a [u8]: a text of those bytes
TN tn_str *tn_str_bytes(tn_arr *a) { return tn_mk(a->p ? (const char *)a->p : "", a->len); }

// word number i of names with spaces in between: the name of a variant
TN tn_str *tn_name(tn_str *names, int64_t i) {
    const char *s = names->d, *end = s + names->len;
    while (i--) s = (const char *)memchr(s, ' ', (size_t)(end - s)) + 1;
    const char *z = memchr(s, ' ', (size_t)(end - s));
    return tn_mk(s, (z ? z : end) - s);
}

// Digits of x at b, without a closing NUL; returns how many.
static int tn_digits_of(char *b, uint64_t x) {
    static const char two[] = "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899";
    char t[20];
    int k = 20;
    while (x >= 100) { k -= 2; memcpy(t + k, two + 2 * (x % 100), 2); x /= 100; }
    if (x >= 10) { k -= 2; memcpy(t + k, two + 2 * x, 2); } else t[--k] = (char)('0' + x);
    memcpy(b, t + k, (size_t)(20 - k));
    return 20 - k;
}
static int tn_fmt_int(char *b, int64_t x) {
    if (x >= 0) return tn_digits_of(b, (uint64_t)x);
    *b = '-';
    return 1 + tn_digits_of(b + 1, 0 - (uint64_t)x);
}
static const double tn_p10[] = { 1e0, 1e1, 1e2, 1e3, 1e4, 1e5, 1e6, 1e7, 1e8, 1e9, 1e10, 1e11, 1e12, 1e13, 1e14, 1e15, 1e16, 1e17, 1e18, 1e19, 1e20, 1e21, 1e22 };
// The fewest digits of x > 0 that read back as x, as an int, and the decimal exponent of that int.
// `printf` with 1 to 17 digits gives the same; it is used where the quick way is not certain.
static uint64_t tn_shortest(double x, int *ex) {
    int e2;
    double f = frexp(x, &e2);
    (void)f; // only the long double way below needs it
    if (e2 > -20 && e2 < 70) {
        int e = (int)((e2 - 1) * 0.30103 + 64) - 64; // x is about 10^e
        // any text of 15 digits comes back from a double unchanged, so if one reads back as x, it has all the digits
        int k = 14 - e;
        double g = k < 0 ? x / tn_p10[-k] : k > 22 ? 0 : x * tn_p10[k];
        if (g >= 1e15 && k > 0) { k--; g = x * tn_p10[k]; }
        uint64_t n = (uint64_t)(g + 0.5);
        if (n && n < 1000000000000000u && k <= 22 && (k < 0 ? (double)n * tn_p10[-k] : (double)n / tn_p10[k]) == x) {
            while (n % 10 == 0) { n /= 10; k--; }
            *ex = -k;
            return n;
        }
// Windows: threads start with the x87 unit at 53 bits of precision, so long double is no wider than double there
#if LDBL_MANT_DIG >= 64 && !defined(_WIN32)
#define TN_LONG_DIGITS 1
#endif
#ifdef TN_LONG_DIGITS
        // 16 digits if they are closer to x than half the gap to the next double, else 17
        for (int d = 16; f != 0.5 && d <= 17; d++) {
            k = d - 1 - e;
            for (;; k--) {
                if (k > 27 || k < -22) goto slow;
                long double p = k < 0 ? 1.0L / tn_p10[-k] : k > 22 ? (long double)tn_p10[22] * tn_p10[k - 22] : tn_p10[k];
                long double v = k < 0 ? x / (long double)tn_p10[-k] : x * p, top = d == 16 ? 1e16L : 1e17L;
                if (v >= top) continue;
                if (v < top / 10) goto slow;
                n = (uint64_t)v;
                long double r = v - n, half = ldexpl(p, e2 - 54), sure = 0.02L;
                if (r > 0.5L - sure && r < 0.5L + sure) goto slow;
                if (r > 0.5L) { n++; r = 1 - r; }
                if (d == 16 && r > half - sure && r < half + sure) goto slow;
                if (d == 16 && r > half) break; // 17 digits
                if (n % 10 == 0 || n >= top) goto slow;
                *ex = -k;
                return n;
            }
        }
#endif
    }
#ifdef TN_LONG_DIGITS
slow:
#endif
    for (int p = x < DBL_MIN ? 0 : 14;; p++) {
        char b[40];
        sprintf(b, "%.*e", p, x);
        if (p < 16 && strtod(b, 0) != x) continue;
        uint64_t n = (uint64_t)(b[0] - '0');
        for (int i = 2; i < p + 2; i++) n = n * 10 + (uint64_t)(b[i] - '0');
        *ex = atoi(strchr(b, 'e') + 1) - p;
        while (n % 10 == 0) { n /= 10; ++*ex; }
        return n;
    }
}
// the fewest decimal digits that strtof reads back as x, which is finite and above 0: n * 10^ex
static uint64_t tn_shortest_f32(float x, int *ex) {
    for (int p = 0;; p++) {
        char b[40];
        sprintf(b, "%.*e", p, (double)x);
        if (p < 8 && strtof(b, 0) != x) continue;
        uint64_t n = (uint64_t)(b[0] - '0');
        for (int i = 2; i < p + 2; i++) n = n * 10 + (uint64_t)(b[i] - '0');
        *ex = atoi(strchr(b, 'e') + 1) - p;
        while (n % 10 == 0 && n) { n /= 10; ++*ex; }
        return n;
    }
}
// Format subnormal binary64 values without depending on libc rounding or flush-to-zero mode.
// m * 2^-1074 in units of 10^-324 is m * 5^324 / 2^750. Only its
// integral part is needed. The 12 words hold 5^324, least significant first.
static uint64_t tn_scaled_subnormal(uint64_t m) {
    static const uint64_t power[] = {
        0xf1c4aa25ce566d71ULL, 0xa72283d04e93ca53ULL, 0x3d0538e2551a73eaULL,
        0x6a58de608da4303fULL, 0x49cf61a60e660221ULL, 0xb9d1a14c8d058fc1ULL,
        0xc85c69324bab157dULL, 0x9b92b8d0518c8b9eULL, 0xbd855df90d8a0e21ULL,
        0x8da29289b3ea59a1ULL, 0x3752d80f4584d506ULL, 0x00013c33b72569c6ULL,
    };
    tn_u128 product = 0;
    for (int i = 0; i < 12; i++) product = (tn_u128)m * power[i] + (product >> 64);
    return (uint64_t)(product >> (750 - 11 * 64));
}
static uint64_t tn_shortest_subnormal(uint64_t m, int *ex) {
    // Decimal integers inside the two rounding midpoints read back as m.
    // Neither midpoint is integral: its numerator is odd, its denominator 2^751.
    uint64_t lo = tn_scaled_subnormal(2*m - 1) / 2, hi = tn_scaled_subnormal(2*m + 1) / 2;
    uint64_t twice = tn_scaled_subnormal(2*m);
    *ex = -308;
    for (uint64_t unit = 10000000000000000ULL;; unit /= 10, --*ex) {
        uint64_t digits = (twice + unit) / (unit * 2);
        if (digits * unit > lo && digits * unit <= hi) return digits;
    }
}
static int tn_fmt_as(char *b, double x, int f32) {
    if (x != x) return sprintf(b, "nan");
    if (x - x != 0) return sprintf(b, x > 0 ? "inf" : "-inf");
    char *o = b, d[24];
    uint64_t bits;
    memcpy(&bits, &x, sizeof bits);
    if (bits >> 63) { *o++ = '-'; bits &= UINT64_MAX >> 1; x = -x; }
    if (!bits) { memcpy(o, "0.0", 4); return (int)(o + 3 - b); }
    int ex;
    uint64_t digits = f32 ? tn_shortest_f32((float)x, &ex)
        : bits < (1ULL << 52) ? tn_shortest_subnormal(bits, &ex) : tn_shortest(x, &ex);
    int p = tn_digits_of(d, digits), e = ex + p - 1; // x is d[0].d[1]... * 10^e
    if (e < -4 || (e >= p && e >= 15)) { // like %g, but whole numbers below 1e15 get all their digits
        *o++ = d[0];
        if (p > 1) { *o++ = '.'; memcpy(o, d + 1, (size_t)p - 1); o += p - 1; }
        o += sprintf(o, "e%c%02d", e < 0 ? '-' : '+', abs(e));
    } else if (e < 0) {
        memcpy(o, "0.0000", 6); o += 1 - e; memcpy(o, d, (size_t)p); o += p;
    } else if (e < p - 1) {
        memcpy(o, d, (size_t)e + 1); o += e + 1; *o++ = '.';
        memcpy(o, d + e + 1, (size_t)(p - e - 1)); o += p - e - 1;
    } else {
        memcpy(o, d, (size_t)p); o += p;
        for (int i = p; i <= e; i++) *o++ = '0';
        *o++ = '.'; *o++ = '0';
    }
    *o = 0;
    return (int)(o - b);
}
static int tn_fmt(char *b, double x) { return tn_fmt_as(b, x, 0); }
TN tn_str *tn_str_f32(float x) { char b[64]; return tn_mk(b, tn_fmt_as(b, x, 1)); }
TN tn_str *tn_str_int(int64_t x) { char b[32]; return tn_mk(b, tn_fmt_int(b, x)); }
TN tn_str *tn_str_u64(uint64_t x) { char b[32]; return tn_mk(b, tn_digits_of(b, x)); }
// the same in memory of the caller, for a text that is copied at once
TN tn_str *tn_str_int_at(char *b, int64_t x) { tn_str *r = (tn_str *)b; r->len = tn_fmt_int(r->d, x); return r; }
TN tn_str *tn_str_float(double x) { char b[64]; return tn_mk(b, tn_fmt(b, x)); }
TN tn_str *tn_str_float_at(char *b, double x) { tn_str *r = (tn_str *)b; r->len = tn_fmt(r->d, x); return r; }
static const struct { tn_len len; char d[8]; } tn_bools[] = { { 5, "false" }, { 4, "true" } };
TN tn_str *tn_str_bool(int64_t x) { return (tn_str *)&tn_bools[x != 0]; }
#ifndef __GLIBC__
#define fwrite_unlocked fwrite
#endif
// Set once the program has threads of its own (spec/concurrency.md): then each print writes its line at once.
TN_VAR int tn_mt;
// std/random.c keeps one sequence for the program while it has one thread. It gives f here: f runs when the program
// gets threads, on the thread that starts the first one and before it starts (tn_mt_now), which keeps that sequence.
// 1: it has them already, and f will not run for that.
TN_VAR void (*tn_mt_hook)(void);
TN_TLS(uint64_t, tn_rnd, [5])
static void tn_mt_now(void) {
    if (__atomic_load_n(&tn_mt, __ATOMIC_RELAXED) || __atomic_exchange_n(&tn_mt, 1, __ATOMIC_SEQ_CST)) return;
    TN_TL(tn_rnd)[4] = 2; // this thread (that of main) goes on with the sequence of the program
    void (*f)(void) = __atomic_load_n(&tn_mt_hook, __ATOMIC_SEQ_CST);
    if (f) f();
}
TN int32_t tn_on_threads(void (*f)(void)) {
    __atomic_store_n(&tn_mt_hook, f, __ATOMIC_SEQ_CST);
    return __atomic_load_n(&tn_mt, __ATOMIC_SEQ_CST) != 0;
}
// and the sequence of this thread, once the program has threads: [4] tells what it is (std/random.c)
TN uint64_t *tn_random_mine(void) { return TN_TL(tn_rnd); }
TN void tn_print(tn_str *s) {
    FILE *o = tn_o();
    int mt = __atomic_load_n(&tn_mt, __ATOMIC_RELAXED);
    if (mt) flockfile(o);
    fwrite_unlocked(s->d, 1, (size_t)s->len, o); putc_unlocked('\n', o);
    if (mt) funlockfile(o);
}
static void tn_put(char *b, int n) {
    b[n] = '\n';
    if (__atomic_load_n(&tn_mt, __ATOMIC_RELAXED)) fwrite(b, 1, (size_t)n + 1, tn_o());
    else fwrite_unlocked(b, 1, (size_t)n + 1, tn_o());
}
TN void tn_print_int(int64_t x) { char b[32]; tn_put(b, tn_fmt_int(b, x)); }
TN void tn_print_u64(uint64_t x) { char b[32]; tn_put(b, tn_digits_of(b, x)); }
TN void tn_print_float(double x) { char b[64]; tn_put(b, tn_fmt(b, x)); }
TN void tn_print_f32(float x) { char b[64]; tn_put(b, tn_fmt_as(b, x, 1)); }
TN void tn_print_bool(int64_t x) { fputs(x ? "true\n" : "false\n", tn_o()); }

static int tn_fmt_128(char *b, tn_u128 x, int neg) {
    char t[40];
    int n = 0, k = 0;
    if (neg) { b[k++] = '-'; x = 0 - x; }
    do t[n++] = (char)('0' + (int)(x % 10)); while (x /= 10);
    while (n) b[k++] = t[--n];
    b[k] = 0;
    return k;
}
TN tn_str *tn_str_i128(tn_i128 x) { char b[48]; return tn_mk(b, tn_fmt_128(b, (tn_u128)x, x < 0)); }
TN tn_str *tn_str_u128(tn_u128 x) { char b[48]; return tn_mk(b, tn_fmt_128(b, x, 0)); }
// int(x) and long(x) of an i128 or u128 that does not fit, and in `checked` code u64(x), i128(x) and u128(x)
__attribute__((noreturn, noinline, cold)) TN void tn_no_fit(tn_u128 x, int64_t neg, int64_t kind, int64_t line) {
    TN_IN_PART();
    char b[48];
    tn_fmt_128(b, x, (int)neg);
    snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1017\",\"message\":\"%s does not fit in %s\",\"line\":%lld}", b, kind == 4 ? "int" : kind == 6 ? "long" : kind == 7 ? "u64" : kind == 11 ? "i128" : "u128", (long long)line);
    tn_raise();
}
// a map entry has 8 bytes for the value, so it points to one of these
TN tn_i128 *tn_box(tn_i128 x) { tn_i128 *p = tn_alloc(16); *p = x; return p; }
TN double tn_i128_f(tn_i128 x) { return (double)x; }
TN double tn_u128_f(tn_u128 x) { return (double)x; }
TN float tn_i128_f32(tn_i128 x) { return (float)x; }
TN float tn_u128_f32(tn_u128 x) { return (float)x; }
// op: 0 division, 1 remainder
// + - * (op 0, 1, 2) of `checked` code. Not with the built-ins of C compilers, whose 128-bit multiplication calls a
// function that not every platform has.
TN tn_i128 tn_over_i128(tn_i128 a, tn_i128 b, int64_t op, int64_t line) {
    tn_u128 x = (tn_u128)a, y = (tn_u128)b, r;
    int bad;
    if (op == 0) { r = x + y; bad = (tn_i128)((x ^ r) & (y ^ r)) < 0; }
    else if (op == 1) { r = x - y; bad = (tn_i128)((x ^ y) & (x ^ r)) < 0; }
    else {
        int neg = (a < 0) != (b < 0);
        tn_u128 p = a < 0 ? 0 - x : x, q = b < 0 ? 0 - y : y, most = ((tn_u128)1 << 127) - !neg;
        bad = q && p > most / q;
        r = neg ? 0 - p * q : p * q;
    }
    if (__builtin_expect(bad, 0)) tn_panic(217, line, 11, 0);
    return (tn_i128)r;
}
TN tn_u128 tn_over_u128(tn_u128 a, tn_u128 b, int64_t op, int64_t line) {
    tn_u128 r = op == 0 ? a + b : op == 1 ? a - b : a * b;
    if (__builtin_expect(op == 0 ? r < a : op == 1 ? a < b : b && a > ~(tn_u128)0 / b, 0)) tn_panic(217, line, 12, 0);
    return r;
}
TN tn_i128 tn_div_i128(tn_i128 a, tn_i128 b, int64_t op, int64_t line) {
    if (b == 0) tn_panic(2, line, 0, 0);
    if (b == -1 && a == TN_I128_MIN) tn_panic(3, line, 0, 0);
    return op ? a % b : a / b;
}
TN tn_u128 tn_div_u128(tn_u128 a, tn_u128 b, int64_t op, int64_t line) {
    if (b == 0) tn_panic(2, line, 0, 0);
    return op ? a % b : a / b;
}

TN tn_arr *tn_arr_new(int64_t n, int64_t size, int64_t line) {
    if (n < 0 || n > INT32_MAX) tn_panic(5, line, n, 0);
    int64_t b = n * size, in = b <= TN_SMALL ? b : 0; // a small array is one block
    tn_arr *a = tn_alloc((int64_t)sizeof(tn_arr) + in);
    a->len = a->cap = (int32_t)n;
    a->p = in ? a + 1 : 0;
    if (b <= TN_SMALL) return a;
    tn_own_big(a, size); // first: when there is no memory for the items, nothing is lost
    a->p = tn_data((size_t)b, line);
    return a;
}
TN tn_arr *tn_arr_new_in(tn_side *s, int64_t n, int64_t size, int64_t line) {
    // Header and items are two blocks, maybe freed ones: a push leaves the items behind and keeps the header, and freed
    // blocks are not joined again. As one block, `let x = [i]`, `push(x, i)`, `w.xs = x` would need a new one each round.
    if (s && s->f && n >= 0 && n * size <= TN_SMALL) {
        tn_arr *a = tn_alloc_in(s, (int64_t)sizeof(tn_arr));
        a->len = a->cap = (int32_t)n;
        a->p = n ? tn_alloc_in(s, n * size) : 0;
        return a;
    }
    tn_use(s); tn_arr *a = tn_arr_new(n, size, line); tn_unuse(s); return a;
}
TN_FAR tn_arr *tn_arr_fill_with(int64_t n, const void *x, int64_t size, int64_t line) {
    tn_arr *a = tn_arr_new(n, size, line);
    if (n) memcpy(a->p, x, (size_t)size);
    // copies what is there, up to 4 KB at a time
    for (int64_t k = size, end = n * size; k < end;) {
        int64_t m = k < 4096 ? k : 4096 / size * size;
        if (m > end - k) m = end - k;
        memcpy((char *)a->p + k, a->p, (size_t)m); k += m;
    }
    return a;
}
// array(n, value); x is the address of one item. Inlined, so that clang knows the length and can leave out checks.
TN_INLINE tn_arr *tn_arr_fill(int64_t n, const void *x, int64_t size, int64_t line) {
    // A small array of words fits in one allocation. Copy each item straight
    // from x so a constant length can turn into a few stores.
    if (size == 8 && (uint64_t)n <= TN_SMALL / 8) {
        tn_arr *a = tn_alloc((int64_t)sizeof(tn_arr) + n * 8);
        a->len = a->cap = (int32_t)n;
        a->p = n ? a + 1 : 0;
        for (int64_t i = 0; i < n; i++) memcpy((char *)a->p + i * 8, x, 8);
        return a;
    }
    uint64_t b[2] = { 0, 0 };
    if (size > 16) return tn_arr_fill_with(n, x, size, line); // a value struct (spec/values.md)
    memcpy(b, x, (size_t)size);
    if (n * size <= TN_SMALL || n > INT32_MAX || (b[0] | b[1])) return tn_arr_fill_with(n, x, size, line);
    tn_arr *a = tn_alloc(sizeof(tn_arr)); a->len = a->cap = (int32_t)n;
    size_t all = (size_t)(n * size);
    tn_lim_take((int64_t)all);
    a->p = 0;
    tn_own_big(a, size);
    a->p = all < TN_MAP ? tn_mem0(all) : tn_big(all); // the same source as in tn_data
    if (!a->p) tn_panic(10, line, 0, 0);
    return a;
}
// whether c + i is an index for all i from a to b-1
__attribute__((unused)) static inline int tn_fits(int64_t c, int64_t a, int64_t b, int64_t len) {
    int64_t x, y;
    return !__builtin_add_overflow(c, a, &x) && !__builtin_add_overflow(c, b, &y) && x >= 0 && y <= len;
}
// whether c + i is an int for all i from a to b-1
__attribute__((unused)) static inline int tn_fits_int(int64_t c, int64_t a, int64_t b) { return c + a >= INT32_MIN && c + b - 1 <= INT32_MAX; }
// whether an int v that changes by at most d a round (d of one sign, |d| < 2^30) stays an int for n rounds
__attribute__((unused)) static inline int tn_counts(int64_t v, int64_t d, int64_t n) {
    if (n <= 0) return 1;
    if (n > (INT64_C(1) << 32)) return 0;
    int64_t r = v + d * n;
    return r >= INT32_MIN && r <= INT32_MAX;
}
// the same for the rounds of a loop from a to b-1
__attribute__((unused)) static inline int tn_counts_in(int64_t v, int64_t d, int64_t a, int64_t b) {
    int64_t n;
    return !__builtin_sub_overflow(b, a, &n) && tn_counts(v, d, n);
}
static int tn_lib_is_foreign(const void *p);
#ifdef TN_LIB
static int tn_foreign(const void *p);
TN_TLS(int, tn_nviews, ) // items of the host that a call sees in place (embed.rs, tn_view_add)
#define tn_nviews TN_TL(tn_nviews)
#define TN_FOREIGN(p) ((tn_lib_nforeign && tn_lib_is_foreign(p)) || (tn_nviews && tn_foreign(p)))
#else
#define TN_FOREIGN(p) (tn_lib_nforeign && tn_lib_is_foreign(p))
#endif
TN_TLS(int, tn_lib_nforeign, )
#define tn_lib_nforeign TN_TL(tn_lib_nforeign)
static int tn_outside(const void *p);
TN_FAR void tn_loose_add(void *owner, int64_t size);
static inline __attribute__((always_inline)) void tn_grow_rs(tn_arr *a, int64_t size, tn_side *rs) {
    int32_t old = a->cap, cap = old > INT32_MAX / 2 ? INT32_MAX : old ? old * 2 : 4;
    if (old == INT32_MAX) tn_panic(10, 0, 0, 0);
    // cap and size are less than 2^31: the product fits in 64 bits, not always in the 32 bits of wasm32
    if (sizeof(size_t) < 8 && (uint64_t)cap * (uint64_t)size > SIZE_MAX) tn_panic(10, 0, 0, 0);
    if (old && TN_FOREIGN(a->p)) { // items in C memory (spec/export.md, or of the host of embed.rs): copy them
        void *q = tn_data_rs((size_t)cap * (size_t)size, 0, rs);
        memcpy(q, a->p, (size_t)old * (size_t)size);
        a->p = q; a->cap = cap;
        if ((int64_t)cap * size > TN_SMALL) {
            if (tn_outside(a)) tn_loose_add(a, size);
            else TN_RECORD(tn_own_big_rs(a, size, rs));
        }
        return;
    }
    tn_bigrec *record = 0;
    int outside = 0;
    if ((int64_t)old * size <= TN_SMALL && (int64_t)cap * size > TN_SMALL) {
        if (tn_outside(a)) outside = 1;
        else record = tn_own_big_rs(0, size, rs);
    }
    a->p = old ? tn_resize_rs(a->p, (size_t)old * (size_t)size, (size_t)cap * (size_t)size, rs) : tn_data_rs((size_t)cap * (size_t)size, 0, rs);
    a->cap = cap;
    if (record) {
        record->owner = a;
        if (__atomic_load_n(&tn_loose_n, __ATOMIC_RELAXED)) tn_loose_forget(a);
        TN_RECORD(record);
    } else if (outside) tn_loose_add(a, size);
}
// Set by the first `delete` of an array or map (tn_del_arr): from then on growth gives small data back and uses it again.
// Addresses, so that a program without such a `delete` has none of that code.
typedef struct { int (*arr)(tn_arr *a, int64_t size); int (*map)(void *m, int64_t kind); } tn_del_growth;
TN_VAR tn_del_growth tn_del_grows;
#define TN_DEL_GROW(f, ...) (__builtin_expect(__atomic_load_n(&tn_del_grows.f, __ATOMIC_RELAXED) != 0, 0) && tn_del_grows.f(__VA_ARGS__))
#define TN_DEAD ((void *)(uintptr_t)64) // the data of a deleted array or map
#define TN_NO_ROOM ((void *)(uintptr_t)192)
#define TN_RECORDED ((void *)(uintptr_t)128) // of an empty map: it has a record already
__attribute__((noinline)) TN void tn_grow(tn_arr *a, int64_t size) {
    if (TN_DEL_GROW(arr, a, size)) return;
    tn_grow_rs(a, size, 0);
}

// push to an array older than the loop round
static int tn_young_in(const void *p, tn_side *s);
static void tn_pend(tn_side *s, void *p, int64_t n);
// In a loop that frees (s->f), new room comes from freed blocks, and the room left behind is freed.
static tn_side *tn_home(const void *p, tn_side *or);
TN void tn_grow_in(tn_arr *a, int64_t size, tn_side *s) {
    if (TN_DEL_GROW(arr, a, size)) return;
    void *p = a->p;
    int64_t b = (int64_t)a->cap * size;
    s = tn_home(a, s); // a may be younger than the arena below s: its items go where it is
    if (!s || !s->f) { tn_use(s); tn_grow(a, size); tn_unuse(s); return; }
    int one = p == (void *)(a + 1);
    tn_use(s);
    tn_grow_rs(a, size, s->f > TN_FREES_ON ? s : 0);
    tn_unuse(s);
    if (!p || b > TN_SMALL || !tn_young_in(one ? (void *)a : p, s)) return;
    // a small array was one block with its header: the header keeps its first bytes, up to a multiple of 8 (in wasm32 the
    // header has 12 bytes, and the items begin right after it)
    int64_t head = one ? ((int64_t)sizeof(tn_arr) + 7) & ~(int64_t)7 : 0;
    if (one) tn_pend(s, (char *)a + head, (((int64_t)sizeof(tn_arr) + b + 7) & ~(int64_t)7) - head);
    else tn_pend(s, p, b);
}

// ---- program arguments, files, standard input, text to number, exit ----

// Error whose message is: before `text` after. Long text is shortened.
__attribute__((noreturn, noinline, cold)) static void tn_fail(int code, int64_t line, const char *before, tn_str *t, const char *after) {
    TN_IN_PART();
    char js[3200];
    int64_t n = t->len;
    if (n > 500) for (n = 500; n > 496 && (t->d[n] & 0xc0) == 0x80;) n--; // do not cut a character in half
    tn_json_str(js, sizeof js - 4, t->d, n);
    if (n < t->len) strcat(js, "...");
    snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1%03d\",\"message\":\"%s`%s`%s\",\"line\":%lld}", code, before, js, after, (long long)line);
    tn_raise();
}

// An error that `main` or a test did not handle, with its message.
__attribute__((noreturn, noinline, cold)) TN void tn_unhandled(tn_str *m, int64_t line) {
    tn_fail(18, line, "unhandled error: ", m, "");
}

// The line of the last call of a function with `requires` (spec/contracts.md): the caller sets it right before
// the call, the function takes it at its start, so a stale line is never reported. Code of clif.rs stores and
// loads it directly. Not per thread: two threads at once may report each other's line, nothing worse.
#if defined(TN_UNIT) || defined(TN_ONE) || defined(TN_UNIT_RT)
TN_VAR int64_t tn_call_line;
#else
int64_t tn_call_line;
#endif
TN void tn_call_at(int64_t line) { tn_call_line = line; }
TN int64_t tn_call_take(void) { int64_t l = tn_call_line; tn_call_line = 0; return l; }

// A `requires`, `ensures` or `invariant` clause is false (spec/contracts.md); `m` names it and the values.
// `at`: for `requires`, the line of the call (0 if not known); then `line` is that of the clause.
__attribute__((noreturn, noinline, cold)) TN void tn_contract(tn_str *m, int64_t line, int64_t at) {
    TN_IN_PART();
    char js[3200];
    int64_t n = m->len;
    if (n > 700) for (n = 700; n > 696 && (m->d[n] & 0xc0) == 0x80;) n--;
    tn_json_str(js, sizeof js - 4, m->d, n);
    if (n < m->len) strcat(js, "...");
    if (at > 0)
        snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1028\",\"message\":\"%s\",\"line\":%lld,\"clause_line\":%lld}", js, (long long)at, (long long)line);
    else
        snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1028\",\"message\":\"%s\",\"line\":%lld}", js, (long long)line);
    tn_raise();
}

TN_VAR int tn_argc;
TN_VAR char **tn_argv;
TN void tn_set_args(int argc, char **argv) {
#ifdef _WIN32
    // a built program: the arguments of main are in the code page of the system, so take them again as UTF-8
    int same = argv == __argv || argc == __argc;
    for (int i = 0; same && argv != __argv && i < argc; i++) same = !strcmp(argv[i], __argv[i]); // MinGW copies them
    if (same) {
        wchar_t **w = CommandLineToArgvW(GetCommandLineW(), &argc);
        char **u = w ? malloc(sizeof *u * ((size_t)argc + 1)) : 0;
        for (int i = 0; u && i < argc; i++) {
            int n = WideCharToMultiByte(CP_UTF8, 0, w[i], -1, 0, 0, 0, 0);
            if (!(u[i] = malloc(n > 0 ? (size_t)n : 1))) { u = 0; break; }
            if (n <= 0) u[i][0] = 0; else WideCharToMultiByte(CP_UTF8, 0, w[i], -1, u[i], n, 0, 0);
        }
        if (u) { u[argc] = 0; argv = u; }
    }
#endif
#if defined(__APPLE__) && !defined(TN_LIB)
    // the arguments of the process: tn_args takes them from the system when asked, so that a program that never
    // asks writes no page of its own for them (16 KB of memory)
    if (argv == *_NSGetArgv()) return;
#endif
    if (argc > 0) { tn_argc = argc - 1; tn_argv = argv + 1; }
}
// The module-level variables of the program (spec/globals.md): one block of `size` bytes, zero at first, that
// lives as long as the program. Only the main thread uses it.
TN_VAR void *tn_gl TN_INIT(0);
TN void *tn_globals_new(int64_t size) {
    if (!tn_gl) {
        tn_gl = calloc(1, (size_t)(size > 0 ? size : 8));
        if (!tn_gl) tn_panic(10, 0, 0, 0);
    }
    return tn_gl;
}
TN_INLINE void *tn_globals(int64_t size) {
    return TN_LIKELY(tn_gl != 0) ? tn_gl : tn_globals_new(size);
}
TN tn_arr *tn_args(void) {
#if defined(__APPLE__) && !defined(TN_LIB)
    if (!tn_argv && *_NSGetArgc() > 0) { tn_argc = *_NSGetArgc() - 1; tn_argv = *_NSGetArgv() + 1; }
#endif
    tn_arr *a = tn_arr_new(tn_argc, sizeof(tn_str *), 0);
    for (int i = 0; i < tn_argc; i++) ((tn_str **)a->p)[i] = tn_mk(tn_argv[i], (int64_t)strlen(tn_argv[i]));
    return a;
}

// Everything left in fd, or 0 with errno set. Closes fd unless it is standard input.
// The whole of a file or of standard input. A file of TN_MAP bytes or more is read into pages of its own, which
// go back to the system when its region ends or the compiler frees it earlier (tn_drop_text); free() of malloc
// keeps large blocks on macOS. *size: the bytes of the block, negative for one from tn_big.
static tn_str *tn_slurp_sized(int fd, int64_t line, int64_t *size) {
    struct stat st;
    size_t n = 0, cap = 4096;
    if (fstat(fd, &st) == 0 && S_ISREG(st.st_mode) && st.st_size > 0) {
        if (st.st_size > INT32_MAX) { if (fd != 0) close(fd); tn_panic(10, line, 0, 0); } // longer than any text
        cap = (size_t)st.st_size + 1; // +1 to see the end without growing
    }
    int big = 8 + cap >= TN_MAP;
    tn_str *r = big ? tn_big(8 + cap) : malloc(8 + cap);
    ssize_t k = 0;
    // at most 1 GiB a call: macOS refuses reads of more than INT_MAX bytes
    while (r && (k = read(fd, r->d + n, cap - n < (1 << 30) ? cap - n : (1 << 30))) > 0) {
        n += (size_t)k;
        if (n == cap) {
            tn_str *q;
            if (big) q = tn_resize(r, 8 + cap, 8 + cap * 2); // panics when there is no memory
            else if (!(q = realloc(r, 8 + cap * 2))) free(r);
            cap *= 2;
            r = q;
        }
    }
    int e = errno;
    if (fd != 0) close(fd);
    if (!r) tn_panic(10, line, 0, 0);
    if (k < 0) { if (big) tn_unmap(r, tn_round(8 + cap)); else free(r); errno = e; return 0; }
    if (n > INT32_MAX) tn_panic(10, line, 0, 0);
    if (!big) {
        tn_str *q = realloc(r, 8 + n);
        if (q) r = q;
    }
    r->len = (tn_len)n;
    *size = big ? -(int64_t)(8 + cap) : -1;
    return r;
}
static tn_str *tn_slurp(int fd, int64_t line) { int64_t size; return tn_slurp_sized(fd, line, &size); }
TN_VAR tn_str *tn_input; // kept, so that a second call gives the same text
TN tn_str *tn_read_input(int64_t line) {
    tn_str *all = tn_input;
    if (!all) all = tn_slurp(0, line);
    if (!all && errno == EBADF) all = tn_mk("", 0); // started without standard input
    if (!all) {
        snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1014\",\"message\":\"cannot read standard input: %s\",\"line\":%lld}", strerror(errno), (long long)line);
        tn_raise();
    }
    return tn_input = all;
}

// path as a C string; the caller frees it
TN void tn_cap_path(const char *path, int32_t write); // see capabilities, below
static char *tn_path(tn_str *p, const char *what, int64_t line) {
    if (memchr(p->d, 0, (size_t)p->len)) tn_fail(14, line, what, p, ": the path contains a NUL byte");
    char *s = malloc((size_t)p->len + 1);
    if (!s) tn_panic(10, line, 0, 0);
    memcpy(s, p->d, (size_t)p->len); s[p->len] = 0;
    return s;
}
#ifdef _WIN32
// Paths are UTF-8 in Fledge; Windows takes them as UTF-16, and one of 248 characters or more only in full and after \\?\
// Returns 0 with errno set when the path is not UTF-8. The caller frees it. Also for the C files of std.
TN wchar_t *tn_wide(const char *s) {
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s, -1, 0, 0);
    wchar_t *w = n > 0 ? malloc((size_t)n * sizeof *w) : 0;
    if (!w) { errno = n > 0 ? ENOMEM : EINVAL; return 0; }
    MultiByteToWideChar(CP_UTF8, 0, s, -1, w, n);
    DWORD k = GetFullPathNameW(w, 0, 0, 0);
    if (k < 240 || !wcsncmp(w, L"\\\\?\\", 4)) return w; // room for a short name in the folder too
    wchar_t *f = malloc(((size_t)k + 8) * sizeof *f), *p = f + 8;
    DWORD got = f ? GetFullPathNameW(w, k, p, 0) : 0;
    if (got == 0 || got >= k || !wcsncmp(p, L"\\\\.\\", 4) || !wcsncmp(p, L"\\\\?\\", 4)) { free(f); return w; }
    free(w);
    if (p[0] == '\\' && p[1] == '\\') { p -= 6; wmemcpy(p, L"\\\\?\\UNC", 7); } // \\server\share
    else { p -= 4; wmemcpy(p, L"\\\\?\\", 4); }
    wmemmove(f, p, wcslen(p) + 1);
    return f;
}
// The errors of Linux: a directory is EISDIR, not EACCES; no file has a name that is not UTF-8.
// /dev/null is NUL, so that programs that use it work on every system.
static int tn_open(const char *s, int flags, int mode) {
    wchar_t *w = tn_wide(strcmp(s, "/dev/null") ? s : "NUL");
    int fd = w ? _wopen(w, flags | _O_BINARY, mode) : -1;
    if (!w || (errno == EINVAL && !(flags & (O_WRONLY | O_RDWR)))) errno = ENOENT; // no file has such a name
    if (fd < 0 && errno == EACCES) {
        DWORD a = GetFileAttributesW(w);
        if (a != INVALID_FILE_ATTRIBUTES && a & FILE_ATTRIBUTE_DIRECTORY) errno = EISDIR;
    }
    free(w);
    return fd;
}
static int tn_is_file(const char *s) {
    if (!strcmp(s, "/dev/null")) return 1;
    wchar_t *w = tn_wide(s);
    DWORD a = w ? GetFileAttributesW(w) : INVALID_FILE_ATTRIBUTES;
    if (a != INVALID_FILE_ATTRIBUTES && a & FILE_ATTRIBUTE_REPARSE_POINT) { // a link: what it leads to
        HANDLE h = CreateFileW(w, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, 0);
        BY_HANDLE_FILE_INFORMATION i;
        a = h != INVALID_HANDLE_VALUE && GetFileInformationByHandle(h, &i) ? i.dwFileAttributes : INVALID_FILE_ATTRIBUTES;
        if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    }
    free(w);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}
#else
#define tn_open open
static int tn_is_file(const char *s) { struct stat st; return stat(s, &st) == 0 && !S_ISDIR(st.st_mode); }
#endif
__attribute__((noreturn, noinline, cold)) static void tn_io_fail(const char *what, tn_str *p, int64_t line) {
    char why[128];
    snprintf(why, sizeof why, ": %s", strerror(errno));
    tn_fail(14, line, what, p, why);
}
TN tn_str *tn_read_file(tn_str *p, int64_t line) {
    char *s = tn_path(p, "cannot read ", line);
    tn_cap_path(s, 0);
    int fd = tn_open(s, O_RDONLY | O_CLOEXEC, 0);
    free(s);
    int64_t size = -1;
    tn_str *r = fd < 0 ? 0 : tn_slurp_sized(fd, line, &size);
    if (!r) tn_io_fail("cannot read ", p, line);
    if (r->len > 4000) { tn_own_big(r, size); return r; } // freed with its region: free() for -1, else unmapped (tn_tmp_free)
    tn_str *q = tn_mk(r->d, r->len); // tn_keep_str looks for texts with a record only above this length
    tn_tmp_free(r, (size_t)-size);
    return q;
}
TN void tn_write_file(tn_str *p, tn_str *t, int64_t line) {
    char *s = tn_path(p, "cannot write ", line);
    tn_cap_path(s, 1);
    int fd = tn_open(s, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0666);
    free(s);
    if (fd < 0) tn_io_fail("cannot write ", p, line);
    for (int64_t n = 0; n < t->len;) {
        ssize_t k = write(fd, t->d + n, (size_t)(t->len - n));
        if (k < 0 && errno == EINTR) continue;
        if (k < 0) { int e = errno; close(fd); errno = e; tn_io_fail("cannot write ", p, line); }
        n += k;
    }
    if (close(fd) != 0) tn_io_fail("cannot write ", p, line);
}
TN int64_t tn_file_exists(tn_str *p, int64_t line) {
    char *s = tn_path(p, "cannot check ", line);
    tn_cap_path(s, 0);
    int r = tn_is_file(s);
    free(s);
    return r;
}

// ---- snapshots: `snap(name, x)`, see spec/tools.md
// A file __snapshots__/NAME.snap next to the source holds them: a line `--- name`, the text, an empty line.
// A line of a text that starts with `---` or `\` gets a `\` in front. Each call reads the file and, when it
// changes, writes it again, so no state is kept but the counts for `fledge test`.
TN_VAR int64_t tn_snap_n[2]; // written new, rewritten by --update
TN void tn_snap_stats(int64_t *out) { out[0] = tn_snap_n[0]; out[1] = tn_snap_n[1]; }
// `fledge test --update` (1) and `--ci` (2) set the mode here: on Windows a variable the compiler sets with
// SetEnvironmentVariable is not seen by getenv of the C runtime, so FLEDGE_SNAP alone would not reach tn_snap
TN_VAR int64_t tn_snap_forced;
TN void tn_snap_set_mode(int64_t m) { tn_snap_forced = m; }
typedef struct { char *d; size_t n, cap; } tn_sb;
static char *tn_strndup(const char *s, size_t n) {
    char *r = malloc(n + 1);
    if (!r) tn_panic(10, 0, 0, 0);
    memcpy(r, s, n);
    r[n] = 0;
    return r;
}
static void tn_sb_add(tn_sb *b, const char *s, size_t n) {
    if (b->n + n + 1 > b->cap) {
        size_t c = b->cap ? b->cap : 256;
        while (c < b->n + n + 1) c *= 2;
        char *d = realloc(b->d, c);
        if (!d) tn_panic(10, 0, 0, 0);
        b->d = d; b->cap = c;
    }
    memcpy(b->d + b->n, s, n);
    b->n += n;
    b->d[b->n] = 0;
}
static void tn_sb_s(tn_sb *b, const char *s) { tn_sb_add(b, s, strlen(s)); }
// past the str in quotes that starts at s[i]
static size_t tn_lay_str(const char *s, size_t i, size_t n) {
    for (i++; i < n && s[i] != '"'; i++) if (s[i] == '\\') i++;
    return i < n ? i + 1 : n;
}
// A value in Fledge's form on one line, in lines: an array, map, struct or variant that does not fit in 80 columns
// gets one item per line, a tab deeper.
static void tn_lay(tn_sb *b, const char *s, size_t n, int ind) {
    size_t o = 0, c = 0;
    int depth = 0;
    if ((size_t)ind * 4 + n <= 80) { tn_sb_add(b, s, n); return; }
    while (o < n && !strchr("[{(", s[o])) o = s[o] == '"' ? tn_lay_str(s, o, n) : o + 1;
    if (o >= n) { tn_sb_add(b, s, n); return; }
    for (c = o; c < n; c++) {
        if (s[c] == '"') { c = tn_lay_str(s, c, n) - 1; continue; }
        if (strchr("[{(", s[c])) depth++;
        else if (strchr("]})", s[c]) && --depth == 0) break;
    }
    size_t a = o + 1, z = c < n ? c : n;
    while (a < z && s[a] == ' ') a++;
    while (z > a && s[z - 1] == ' ') z--;
    if (a == z) { tn_sb_add(b, s, n); return; }
    tn_sb_add(b, s, o + 1); // with what comes before the bracket, such as `Item ` or `"key": `
    tn_sb_s(b, "\n");
    for (size_t i = a; i < z;) {
        size_t j = i;
        depth = 0;
        while (j < z && !(depth == 0 && s[j] == ',')) {
            if (s[j] == '"') { j = tn_lay_str(s, j, z); continue; }
            if (strchr("[{(", s[j])) depth++;
            else if (strchr("]})", s[j])) depth--;
            j++;
        }
        size_t e = j;
        while (e > i && s[e - 1] == ' ') e--;
        for (int k = 0; k <= ind; k++) tn_sb_s(b, "\t");
        tn_lay(b, s + i, e - i, ind + 1);
        tn_sb_s(b, j < z ? ",\n" : "\n");
        i = j + 1;
        while (i < z && s[i] == ' ') i++;
    }
    for (int k = 0; k < ind; k++) tn_sb_s(b, "\t");
    if (c < n) tn_sb_add(b, s + c, n - c);
}
typedef struct { char *name, *text; } tn_snap_e;
// the snapshots of a file: their names and texts, in order
static int tn_snap_read(const char *path, tn_snap_e **es) {
    int fd = tn_open(path, O_RDONLY | O_CLOEXEC, 0), n = 0;
    *es = 0;
    if (fd < 0) return 0;
    tn_str *f = tn_slurp(fd, 0);
    if (!f) return 0;
    const char *s = f->d, *end = f->d + f->len, *at = s;
    // the start of each header line
    const char *h = 0;
    for (const char *l = s; l < end;) {
        const char *nl = memchr(l, '\n', (size_t)(end - l));
        const char *le = nl ? nl + 1 : end;
        if (le - l >= 4 && !memcmp(l, "--- ", 4)) {
            if (h) n++;
            h = l;
        }
        l = le;
    }
    if (h) n++;
    *es = calloc((size_t)(n ? n : 1), sizeof **es);
    int k = 0;
    for (const char *l = at; l < end && k < n;) {
        const char *nl = memchr(l, '\n', (size_t)(end - l));
        const char *le = nl ? nl + 1 : end;
        if (!(le - l >= 4 && !memcmp(l, "--- ", 4))) { l = le; continue; }
        const char *ne = nl ? nl : end;
        if (ne > l + 4 && ne[-1] == '\r') ne--;
        (*es)[k].name = tn_strndup(l + 4, (size_t)(ne - l - 4));
        // the text: up to the next header
        const char *b = le, *q = le;
        while (q < end && !(end - q >= 4 && !memcmp(q, "--- ", 4))) {
            const char *qn = memchr(q, '\n', (size_t)(end - q));
            q = qn ? qn + 1 : end;
        }
        const char *e = q;
        if (q < end && e - b >= 2 && e[-1] == '\n' && e[-2] == '\n') e -= 2;
        else if (e > b && e[-1] == '\n') e--;
        tn_sb t = { 0 };
        tn_sb_add(&t, "", 0);
        for (const char *x = b; x < e;) {
            const char *xn = memchr(x, '\n', (size_t)(e - x));
            const char *xe = xn ? xn + 1 : e;
            if (*x == '\\') x++;
            tn_sb_add(&t, x, (size_t)(xe - x));
            x = xe;
        }
        (*es)[k++].text = t.d;
        l = q;
    }
    free(f);
    return k;
}
static int tn_snap_write(const char *path, tn_snap_e *es, int n, const char *src) {
    tn_sb b = { 0 };
    tn_sb_s(&b, "# snapshots of snap(...) in ");
    tn_sb_s(&b, src);
    tn_sb_s(&b, "; `fledge test --update` rewrites them\n");
    for (int i = 0; i < n; i++) {
        tn_sb_s(&b, "\n--- ");
        tn_sb_s(&b, es[i].name);
        tn_sb_s(&b, "\n");
        for (const char *x = es[i].text; *x || x == es[i].text;) {
            const char *xn = strchr(x, '\n');
            if (*x == '\\' || !strncmp(x, "---", 3)) tn_sb_s(&b, "\\");
            tn_sb_add(&b, x, xn ? (size_t)(xn - x + 1) : strlen(x));
            if (!xn) break;
            x = xn + 1;
            if (!*x) break;
        }
        tn_sb_s(&b, "\n");
    }
    // the folder first
    char *dir = tn_strndup(path, strlen(path)), *sl = strrchr(dir, '/');
    if (sl) {
        *sl = 0;
#ifdef _WIN32
        wchar_t *w = tn_wide(dir);
        if (w) _wmkdir(w);
        free(w);
#else
        mkdir(dir, 0777);
#endif
    }
    free(dir);
    int fd = tn_open(path, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0666), ok = fd >= 0;
    for (size_t k = 0; ok && k < b.n;) {
        ssize_t w = write(fd, b.d + k, b.n - k);
        if (w <= 0) ok = 0; else k += (size_t)w;
    }
    if (fd >= 0 && close(fd) != 0) ok = 0;
    free(b.d);
    return ok;
}
// one line of a diff as a JSON str, cut at 160 bytes
static void tn_diff_line(tn_sb *d, char sign, const char *l, size_t n) {
    char js[1000];
    size_t m = n > 160 ? 160 : n;
    while (m < n && m > 156 && ((unsigned char)l[m] & 0xc0) == 0x80) m--;
    tn_json_str(js, sizeof js, l, (int64_t)m);
    char head[3] = { ',', '"', 0 };
    tn_sb_s(d, d->n > 1 ? head : head + 1);
    tn_sb_add(d, &sign, 1);
    tn_sb_s(d, js);
    if (m < n) tn_sb_s(d, "...");
    tn_sb_s(d, "\"");
}
static int tn_lines(const char *s, const char ***ls, size_t **lens) {
    int n = 1;
    for (const char *p = s; *p; p++) n += *p == '\n';
    *ls = malloc(sizeof **ls * (size_t)n);
    *lens = malloc(sizeof **lens * (size_t)n);
    int k = 0;
    for (const char *p = s;; k++) {
        const char *e = strchr(p, '\n');
        (*ls)[k] = p;
        (*lens)[k] = e ? (size_t)(e - p) : strlen(p);
        if (!e) break;
        p = e + 1;
    }
    return k + 1;
}
// The lines that differ, as a JSON array: "@@ N" before each part that differs (N: its first line in the
// snapshot), then "-old" and "+new" lines. At most about 2000 bytes.
static void tn_diff(tn_sb *d, const char *old, const char *now) {
    const char **a, **b;
    size_t *la, *lb;
    int na = old ? tn_lines(old, &a, &la) : 0, nb = tn_lines(now, &b, &lb);
#define TN_SAME(i, j) (la[i] == lb[j] && !memcmp(a[i], b[j], la[i]))
    int s = 0, ea = na, eb = nb;
    while (s < na && s < nb && TN_SAME(s, s)) s++;
    while (ea > s && eb > s && TN_SAME(ea - 1, eb - 1)) ea--, eb--;
    int n = ea - s, m = eb - s;
    // the longest common lines of the rest, when that is small enough to compute
    int *L = (long long)(n + 1) * (m + 1) <= 1 << 20 ? calloc((size_t)(n + 1) * (size_t)(m + 1), sizeof(int)) : 0;
#define TN_L(i, j) L[(size_t)(i) * (size_t)(m + 1) + (size_t)(j)]
    if (L)
        for (int i = n - 1; i >= 0; i--)
            for (int j = m - 1; j >= 0; j--)
                TN_L(i, j) = TN_SAME(s + i, s + j) ? TN_L(i + 1, j + 1) + 1 : TN_L(i + 1, j) > TN_L(i, j + 1) ? TN_L(i + 1, j) : TN_L(i, j + 1);
    tn_sb_s(d, "[");
    int i = 0, j = 0, gap = 1, cut = 0;
    while ((i < n || j < m) && !cut) {
        if (L && i < n && j < m && TN_SAME(s + i, s + j)) { i++, j++, gap = 1; continue; }
        if (gap && old) {
            char h[40];
            snprintf(h, sizeof h, "@@ %d", s + i + 1);
            tn_diff_line(d, '@', h + 1, strlen(h + 1));
            gap = 0;
        }
        if (i < n && (!L || j >= m || TN_L(i + 1, j) >= TN_L(i, j + 1))) tn_diff_line(d, '-', a[s + i], la[s + i]), i++;
        else tn_diff_line(d, '+', b[s + j], lb[s + j]), j++;
        if (d->n > 2000) { tn_sb_s(d, ",\"...\""); cut = 1; }
    }
    tn_sb_s(d, "]");
#undef TN_L
#undef TN_SAME
    free(L);
    if (old) free(a), free(la);
    free(b), free(lb);
}
// `snap(name, x)`: `at` is `=` or `~` (a text in Fledge's form, laid out here) and the path of the file.
TN void tn_snap(tn_str *name, tn_str *text, tn_str *at, int64_t line) {
    char *path = tn_strndup(at->d + 1, (size_t)at->len - 1);
    tn_sb now = { 0 };
    tn_sb_add(&now, "", 0);
    if (at->d[0] == '~') tn_lay(&now, text->d, (size_t)text->len, 0);
    else tn_sb_add(&now, text->d, (size_t)text->len);
    char *nm = tn_strndup(name->d, (size_t)name->len);
    for (char *p = nm; *p; p++) if (*p == '\n' || *p == '\r') *p = ' ';
    const char *m = getenv("FLEDGE_SNAP"), *ci = getenv("CI");
    int mode = tn_snap_forced ? (int)tn_snap_forced : m && !strcmp(m, "update") ? 1 : (m && !strcmp(m, "ci")) || (!m && ci && *ci && strcmp(ci, "0") && strcmp(ci, "false")) ? 2 : 0;
    tn_snap_e *es;
    int n = tn_snap_read(path, &es), k = 0;
    while (k < n && strcmp(es[k].name, nm)) k++;
    // the file as messages show it: __snapshots__/NAME.snap
    const char *shown = strrchr(path, '/') ? strrchr(path, '/') : path, *src = shown + (*shown == '/');
    while (shown > path && shown[-1] != '/') shown--;
    char srcname[256];
    snprintf(srcname, sizeof srcname, "%.*s.fdg", (int)(strlen(src) > 5 ? strlen(src) - 5 : 0), src);
    const char *err = 0;
    int fresh = k == n;
    if (!fresh && !strcmp(es[k].text, now.d)) {
    } else if (!fresh && mode != 1) {
        err = "differs from |; if the new value is right: fledge test --update";
    } else if (fresh && mode == 2) {
        err = "is missing in |, and CI mode writes none: run fledge test --update and commit the file";
    } else {
        if (fresh) {
            es = realloc(es, sizeof *es * (size_t)(n + 1));
            es[n].name = tn_strndup(nm, strlen(nm));
            es[n++].text = 0;
        } else free(es[k].text);
        es[k].text = tn_strndup(now.d, now.n);
        if (!tn_snap_write(path, es, n, srcname)) {
            char js[1200];
            tn_json_str(js, sizeof js, path, (int64_t)strlen(path));
            snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1014\",\"message\":\"cannot write %s: %s\",\"line\":%lld}", js, strerror(errno), (long long)line);
            tn_raise();
        }
        tn_snap_n[fresh ? 0 : 1]++;
    }
    if (err) {
        tn_sb d = { 0 };
        tn_diff(&d, k < n ? es[k].text : 0, now.d);
        char js[300], why[400];
        tn_json_str(js, sizeof js, nm, (int64_t)strlen(nm));
        snprintf(why, sizeof why, "%.*s%s%s", (int)(strchr(err, '|') - err), err, shown, strchr(err, '|') + 1);
        snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1022\",\"message\":\"snapshot `%s` %s\",\"line\":%lld,\"diff\":%s}", js, why, (long long)line, d.d);
        free(d.d);
    }
    for (int i = 0; i < n; i++) free(es[i].name), free(es[i].text);
    free(es), free(nm), free(path), free(now.d);
    if (err) tn_raise();
}

static inline double tn_f(int64_t bits) { double x; memcpy(&x, &bits, 8); return x; }
static inline int64_t tn_bits(double x) { int64_t b; memcpy(&b, &x, 8); return b; }
static int tn_space(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }
static void tn_trim(tn_str *s, const char **a, const char **z) {
    *a = s->d; *z = s->d + s->len;
    while (*a < *z && tn_space(**a)) ++*a;
    while (*a < *z && tn_space((*z)[-1])) --*z;
}
static const char *tn_digits(const char *a, const char *z) { while (a < z && *a >= '0' && *a <= '9') a++; return a; }
// both return 0 when fine, 1 when the text is not a number, 2 when out of range
// type: 0 int, 1 long, 2 u64
static int tn_scan_int(tn_str *s, int64_t type, int64_t *out) {
    const char *a, *z;
    tn_trim(s, &a, &z);
    int neg = a < z && *a == '-', big = 0;
    if (a < z && (*a == '-' || *a == '+')) a++;
    if (a == z || tn_digits(a, z) != z) return 1;
    uint64_t v = 0;
    if (z - a <= 18) for (; a < z; a++) v = v * 10 + (uint64_t)(*a - '0'); // cannot be out of range for 64 bits
    for (; a < z; a++) big |= (int)__builtin_mul_overflow(v, 10, &v) | (int)__builtin_add_overflow(v, (uint64_t)(*a - '0'), &v);
    uint64_t most = type == 0 ? INT32_MAX : type == 1 ? INT64_MAX : UINT64_MAX;
    if (big || v > (neg ? type == 2 ? 0 : most + 1 : most)) return 2;
    *out = (int64_t)(neg ? 0 - v : v);
    return 0;
}
static int tn_scan_float(tn_str *s, double *out, int64_t line) {
    const char *a, *z;
    tn_trim(s, &a, &z);
    const char *p = a;
    if (p < z && (*p == '-' || *p == '+')) p++;
    const char *q = tn_digits(p, z);
    int64_t n = q - p;
    if (q < z && *q == '.') { p = q + 1; q = tn_digits(p, z); n += q - p; }
    if (n == 0) return 1;
    int e = q < z && (*q == 'e' || *q == 'E');
    if (e) {
        p = q + 1;
        if (p < z && (*p == '-' || *p == '+')) p++;
        q = tn_digits(p, z);
        if (q == p) return 1;
    }
    if (q != z) return 1;
    if (!e && n <= 15) { // no exponent: an exact int divided by an exact power of ten rounds only once
        double v = 0;
        int dot = 0, k = 0;
        for (p = a; p < z; p++) {
            if (*p == '.') dot = 1;
            else if (*p >= '0') { v = v * 10 + (*p - '0'); k += dot; }
        }
        v /= tn_p10[k];
        *out = *a == '-' ? -v : v;
        return 0;
    }
    char small[64], *b = small; // strtod needs a closing NUL
    size_t len = (size_t)(z - a);
    if (len >= sizeof small && !(b = malloc(len + 1))) tn_panic(10, line, 0, 0);
    memcpy(b, a, len); b[len] = 0;
    *out = strtod(b, 0);
    if (b != small) free(b);
    return *out - *out != 0 ? 2 : 0;
}
TN int64_t tn_parse_int(tn_str *s, int64_t type, int64_t line) {
    int64_t v = 0;
    int r = tn_scan_int(s, type, &v);
    if (r) {
        char why[32];
        sprintf(why, " is %s %s", r == 1 ? "not a valid" : "out of range for", type == 0 ? "int" : type == 1 ? "long" : "u64");
        tn_fail(15, line, "", s, why);
    }
    return v;
}
TN double tn_parse_float(tn_str *s, int64_t line) {
    double v = 0;
    int r = tn_scan_float(s, &v, line);
    if (r) tn_fail(15, line, "", s, r == 1 ? " is not a valid f64" : " is out of range for f64");
    return v;
}
// f32(s): the same numbers as f64(s), rounded once
TN float tn_parse_f32(tn_str *s, int64_t line) {
    double v = 0;
    int r = tn_scan_float(s, &v, line);
    float f = (float)v;
    if (!r) {
        const char *a, *z;
        tn_trim(s, &a, &z);
        char small[64], *b = small;
        size_t len = (size_t)(z - a);
        if (len >= sizeof small && !(b = malloc(len + 1))) tn_panic(10, line, 0, 0);
        memcpy(b, a, len); b[len] = 0;
        f = strtof(b, 0);
        if (b != small) free(b);
        if (f - f != 0) r = 2;
    }
    if (r) tn_fail(15, line, "", s, r == 1 ? " is not a valid f32" : " is out of range for f32");
    return f;
}
TN int64_t tn_is_int(tn_str *s, int64_t type) { int64_t v; return tn_scan_int(s, type, &v) == 0; }
TN int64_t tn_is_float(tn_str *s, int64_t line) { double v; return tn_scan_float(s, &v, line) == 0; }

__attribute__((noreturn)) TN void tn_exit(int64_t code, int64_t line) {
    if (tn_catching || tn_lib_depth) {
        snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1016\",\"message\":\"exit(%lld) was called inside a %s\",\"line\":%lld}", (long long)code,
                 tn_lib_depth ? "library called from C" : tn_embedded ? "program embedded in another one" : "test", (long long)line);
        tn_raise();
    }
    if (tn_finish() && code == 0) code = 1;
    exit(code < 0 || code > 255 ? 255 : (int)code); // the system keeps only the low byte, and 256 must not look like success
}
TN int64_t tn_strcmp(tn_str *a, tn_str *b) {
    int c = memcmp(a->d, b->d, (size_t)(a->len < b->len ? a->len : b->len));
    return c ? c : (a->len > b->len) - (a->len < b->len);
}
static int64_t tn_find_from(tn_str *s, int64_t i, tn_str *x) {
    if (x->len == 0) return i;
    const char *p = x->len == 1 ? memchr(s->d + i, x->d[0], (size_t)(s->len - i)) : tn_memmem_fast(s->d + i, (size_t)(s->len - i), x->d, (size_t)x->len);
    return p ? p - s->d : -1;
}
TN int64_t tn_find(tn_str *s, tn_str *x) { return tn_find_from(s, 0, x); }
TN tn_arr *tn_split(tn_str *s, tn_str *sep, int64_t line) {
    if (sep->len == 0) tn_panic(12, line, 0, 0);
    tn_arr *a = tn_arr_new(0, sizeof(tn_str *), line);
    for (int64_t i = 0;;) {
        int64_t k = tn_find_from(s, i, sep), e = k < 0 ? s->len : k;
        if (a->len == a->cap) tn_grow(a, sizeof(tn_str *));
        ((tn_str **)a->p)[a->len++] = tn_mk(s->d + i, e - i);
        if (k < 0) return a;
        i = k + sep->len;
    }
}
// `len(split(s, sep))` without the pieces: the number of separators plus one
TN int64_t tn_split_count(tn_str *s, tn_str *sep, int64_t line) {
    if (sep->len == 0) tn_panic(12, line, 0, 0);
    int64_t n = 1;
    for (int64_t i = 0, k; (k = tn_find_from(s, i, sep)) >= 0; i = k + sep->len) n++;
    return n;
}
// `for x in split(s, sep)` without the array: the piece that starts at *at, or null after the last one
// (then *at is -1). Each piece is made in the round that uses it, so a loop that frees per round keeps one.
TN tn_str *tn_split_next(tn_str *s, tn_str *sep, int64_t *at, int64_t line) {
    int64_t i = *at;
    if (i < 0) return 0;
    if (sep->len == 0) tn_panic(12, line, 0, 0);
    int64_t k = tn_find_from(s, i, sep), e = k < 0 ? s->len : k;
    *at = k < 0 ? -1 : k + sep->len;
    return tn_mk(s->d + i, e - i);
}
TN tn_str *tn_join(tn_arr *a, tn_str *sep) {
    tn_str **v = a->p;
    int64_t n = 0;
    for (int64_t i = 0; i < a->len; i++) n += (int64_t)v[i]->len + (i ? sep->len : 0);
    tn_str *r = tn_text(n);
    char *o = r->d;
    for (int64_t i = 0; i < a->len; i++) {
        if (i) { tn_cp(o, sep->d, sep->len); o += sep->len; }
        tn_cp(o, v[i]->d, v[i]->len); o += v[i]->len;
    }
    return r;
}

// Stable merge sort: insertion sort on short runs, then merging between v and t.
#define TN_SORT(NAME, T, BEFORE) \
static void NAME(T *v, int64_t n, uint8_t (*f)(int64_t, int64_t)) { \
    (void)f; int64_t i = 1; \
    while (i < n && !BEFORE(v[i], v[i - 1])) i++; \
    if (i >= n) return; \
    for (int64_t s = 0; s < n; s += 8) \
        for (i = s + 1; i < n && i < s + 8; i++) { \
            T x = v[i]; int64_t j = i; \
            for (; j > s && BEFORE(x, v[j - 1]); j--) v[j] = v[j - 1]; \
            v[j] = x; \
        } \
    T *t = malloc((size_t)n * sizeof(T)); T *a = v; T *b = t; \
    if (!t) tn_panic(10, 0, 0, 0); \
    for (int64_t w = 8; w < n; w *= 2) { \
        for (int64_t s = 0; s < n; s += 2 * w) { \
            int64_t l = s, m = s + w < n ? s + w : n, r = m, e = m + w < n ? m + w : n, k = s; \
            if (r < e && BEFORE(a[m], a[m - 1])) \
                while (l < m && r < e) { int c = BEFORE(a[r], a[l]); b[k++] = c ? a[r] : a[l]; r += c; l += !c; } \
            memcpy(b + k, a + l, (size_t)(m - l) * sizeof(T)); k += m - l; \
            memcpy(b + k, a + r, (size_t)(e - r) * sizeof(T)); \
        } \
        T *x = a; a = b; b = x; \
    } \
    if (a != v) memcpy(v, a, (size_t)n * sizeof(T)); \
    free(t); \
}
#define TN_LT(a, b) ((a) < (b))
#define TN_LTF(a, b) ((a) < (b) || ((b) != (b) && (a) == (a)))
#define TN_LTS(a, b) (tn_strcmp(a, b) < 0)
#define TN_LTU(a, b) (f(a, b) != 0)
#define TN_X(N, T, K) TN_SORT(tn_sort_##N, T, TN_LTF)
TN_FLOATS(TN_X)
#undef TN_X
#define TN_X(N, T, K) TN_SORT(tn_sort_##N, T, TN_LT)
TN_WIDE(TN_X)
#undef TN_X
TN_SORT(tn_sort_by4, int32_t, TN_LTU)
TN_SORT(tn_sort_by8, int64_t, TN_LTU)

// ---- parallel loops ----
// A loop is cut into parts, which the main thread and a few helpers take one after the other. Only loops without
// effects run this way, so a part that fails can be forgotten: tn_par returns 0 and the caller runs the loop again
// in order. The helpers start with the first long loop. FLEDGE_THREADS sets the number of threads; 1 is no helpers.

// Runs items lo to hi-1 and adds what it finds to *acc. `base` is the first item of the part.
typedef void tn_work(void *ctx, int64_t lo, int64_t hi, int64_t *acc, int64_t base);
#define TN_PARTS 64
// FIRST: later parts are not needed once *acc is not 0. AWAY: an item may take forever and another may fail. Then the
// main thread only waits, so that it can report the failure.
enum { TN_PAR_ALL, TN_PAR_FIRST, TN_PAR_AWAY };
TN_VAR struct {
    pthread_mutex_t lock;
    pthread_cond_t go, ended;
    int threads, helpers, busy; // threads: 0 is not known yet; busy: helpers that work now
    uint64_t job;
    // the job
    tn_work *f;
    _Alignas(16) char ctx[1024];
    int64_t lo[TN_PARTS + 1], acc[TN_PARTS], grain;
    int parts, mode, failed;
    int next, stop;             // atomic. Parts from `stop` on are not needed.
    unsigned char ready[TN_PARTS];
    int64_t *done, one;         // results: acc, or the address of `one` when the main thread did everything at once
} tn_pool TN_INIT_SYNC({ .lock = PTHREAD_MUTEX_INITIALIZER, .go = PTHREAD_COND_INITIALIZER, .ended = PTHREAD_COND_INITIALIZER });

static int tn_threads(void) {
    int known = __atomic_load_n(&tn_pool.threads, __ATOMIC_ACQUIRE);
    if (!known) { // several threads may get here at once, all with the same numbers
        const char *e = getenv("FLEDGE_THREADS");
        int every = 0; // threads of `parallel for` when they are more than n
#ifdef __linux__
        cpu_set_t set;
        int n = e ? atoi(e) : sched_getaffinity(0, sizeof set, &set) == 0 ? CPU_COUNT(&set) : 1;
#elif defined(__APPLE__)
        // A loop that the compiler splits into equal parts waits for its slowest one: performance cores only. `parallel
        // for` and `parallel { }` take their parts one after the other, so every core helps them: all cores (`every`)
        int p = 0, all = (int)sysconf(_SC_NPROCESSORS_ONLN); size_t sz = sizeof p;
        if (sysctlbyname("hw.perflevel0.logicalcpu", &p, &sz, 0, 0) != 0 || p < 1) p = all;
        int n = e ? atoi(e) : p > 0 ? p : 1;
        if (!e && all > n) every = all;
#elif defined(__wasi__) && !defined(_REENTRANT)
        int n = 1; // one thread (wasm32-wasip1 has no threads)
        (void)e;
#elif defined(_WIN32)
        SYSTEM_INFO si;
        GetSystemInfo(&si);
        int n = e ? atoi(e) : (int)si.dwNumberOfProcessors;
#else
        long c = sysconf(_SC_NPROCESSORS_ONLN);
        int n = e ? atoi(e) : c > 0 ? (int)c : 1;
#endif
        if (every < n) every = n;
        __atomic_store_n(&tn_all_threads, every < 1 ? 1 : every > 256 ? 256 : every, __ATOMIC_RELAXED);
        known = n < 1 ? 1 : n > 16 ? 16 : n;
        __atomic_store_n(&tn_pool.threads, known, __ATOMIC_RELEASE); // last: who sees it uses tn_all_threads too
    }
    return known;
}
// threads for `parallel`, which has no limit of 16 parts
static int tn_cores(void) {
    tn_threads();
    return __atomic_load_n(&tn_all_threads, __ATOMIC_RELAXED);
}
static void tn_part_run(int p) {
    __typeof__(tn_pool) *q = &tn_pool;
    jmp_buf j;
    volatile int cut = 0, bad = 0;
    void *volatile sides = tn_sides_now();
    tn_part = &j;
    if (setjmp(j) == 0) {
        for (int64_t i = q->lo[p], e = q->lo[p + 1]; i < e && p < __atomic_load_n(&q->stop, __ATOMIC_RELAXED); i += q->grain) {
            q->f(q->ctx, i, e - i < q->grain ? e : i + q->grain, &q->acc[p], q->lo[p]);
            if (q->mode & TN_PAR_FIRST && q->acc[p]) { cut = 1; break; }
        }
    } else { tn_caught(); cut = 1; bad = 1; tn_sides_back(sides); }
    tn_part = 0;
    pthread_mutex_lock(&q->lock);
    q->ready[p] = 1;
    if (cut && p < q->stop) { __atomic_store_n(&q->stop, p + 1, __ATOMIC_RELAXED); q->failed = bad; }
    pthread_cond_signal(&q->ended);
    pthread_mutex_unlock(&q->lock);
}
static void tn_part_loop(void) {
    for (int p; (p = __atomic_fetch_add(&tn_pool.next, 1, __ATOMIC_RELAXED)) < tn_pool.parts;) tn_part_run(p);
}
static void *tn_helper(void *alt) {
    int spare = *(int *)alt; // runs only instead of the main thread
#ifdef _WIN32
    ULONG g = 65536;
    SetThreadStackGuarantee(&g);
#else
    stack_t ss; memset(&ss, 0, sizeof ss);
    ss.ss_sp = alt; ss.ss_size = 65536;
    sigaltstack(&ss, 0);
    tn_stack_note();
#endif
    uint64_t seen = 0;
    pthread_mutex_lock(&tn_pool.lock);
    for (;;) {
        while (tn_pool.job == seen) pthread_cond_wait(&tn_pool.go, &tn_pool.lock);
        seen = tn_pool.job;
        if (spare && !(tn_pool.mode & TN_PAR_AWAY)) continue;
        tn_pool.busy++;
        pthread_mutex_unlock(&tn_pool.lock);
        tn_part_loop();
        pthread_mutex_lock(&tn_pool.lock);
        tn_pool.busy--;
        pthread_cond_signal(&tn_pool.ended);
    }
    return 0;
}
#ifdef _WIN32
static DWORD WINAPI tn_helper_win(void *alt) { tn_helper(alt); return 0; }
#endif
// Prepares a job for at most `want` helpers besides this thread. Returns 0 when it cannot run in parallel. Then
// lo[] and parts are set, and tn_par_go runs it. Helpers start when a job first wants them: a short loop starts a few
// (each costs a thread and its stack), a long one all of them.
static int tn_par_open(tn_work *f, void *ctx, size_t size, int mode, int64_t want) {
    if (tn_part || tn_guard || tn_threads() < 2 || size > sizeof tn_pool.ctx) return 0;
    // the first helper is a spare: it runs only instead of this thread (TN_PAR_AWAY)
    int64_t need = want < tn_pool.threads ? want + 1 : tn_pool.threads;
#ifdef _WIN32
    while (tn_pool.helpers < need) {
        int *alt = malloc(sizeof(int));
        if (alt) *alt = tn_pool.helpers == 0;
        HANDLE t = alt ? CreateThread(0, (size_t)8 << 20, tn_helper_win, alt, STACK_SIZE_PARAM_IS_A_RESERVATION, 0) : 0;
        if (!t) { free(alt); break; }
        CloseHandle(t);
        tn_pool.helpers++;
    }
#else
    if (tn_pool.helpers < need) {
        pthread_attr_t at;
        struct rlimit r;
        size_t stack = getrlimit(RLIMIT_STACK, &r) == 0 && r.rlim_cur != RLIM_INFINITY && r.rlim_cur > 1 << 20 ? (size_t)r.rlim_cur : (size_t)8 << 20;
        pthread_attr_init(&at);
        pthread_attr_setdetachstate(&at, PTHREAD_CREATE_DETACHED);
        pthread_attr_setstacksize(&at, (stack + 65535) & ~(size_t)65535);
        while (tn_pool.helpers < need) {
            pthread_t t;
            int *alt = malloc(65536);
            if (alt) *alt = tn_pool.helpers == 0;
            if (!alt || pthread_create(&t, &at, tn_helper, alt) != 0) { free(alt); break; }
            tn_pool.helpers++;
        }
        pthread_attr_destroy(&at);
    }
#endif
    if (!tn_pool.helpers) { tn_pool.threads = 1; return 0; }
    pthread_mutex_lock(&tn_pool.lock);
    while (tn_pool.busy) {
        // After an error (caught by a test) helpers may still be in an endless loop.
        if (tn_pool.failed) { pthread_mutex_unlock(&tn_pool.lock); return 0; }
        pthread_cond_wait(&tn_pool.ended, &tn_pool.lock);
    }
    tn_pool.f = f;
    memcpy(tn_pool.ctx, ctx, size);
    memset(tn_pool.acc, 0, sizeof tn_pool.acc);
    memset(tn_pool.ready, 0, sizeof tn_pool.ready);
    tn_pool.mode = mode;
    tn_pool.failed = tn_pool.next = 0;
    tn_pool.grain = INT64_MAX / 2; // more than any loop has, and safe to add
    tn_pool.parts = 0;
    tn_pool.stop = TN_PARTS;
    return 1;
}
static int64_t tn_par_go(void) {
    tn_pool.job++;
    pthread_cond_broadcast(&tn_pool.go);
    pthread_mutex_unlock(&tn_pool.lock);
    if (!(tn_pool.mode & TN_PAR_AWAY)) tn_part_loop();
    pthread_mutex_lock(&tn_pool.lock);
    for (int p = 0; p < tn_pool.parts && p < tn_pool.stop;) // stop may become smaller meanwhile
        if (tn_pool.ready[p]) p++; else pthread_cond_wait(&tn_pool.ended, &tn_pool.lock);
    while (!tn_pool.failed && tn_pool.busy) pthread_cond_wait(&tn_pool.ended, &tn_pool.lock); // parts after `stop`
    int ok = !tn_pool.failed;
    pthread_mutex_unlock(&tn_pool.lock);
    return ok;
}
// The monotonic clock in nanoseconds, the only one of the runtime and of the standard modules. It never goes back;
// spec/modules/time.md says what it does while the system sleeps. Only for differences: a condition variable waits
// on the realtime clock, so a wait takes the time that is left and adds it to that clock.
TN int64_t tn_monotonic(void) {
#ifdef _WIN32
    static LARGE_INTEGER f;
    LARGE_INTEGER c;
    if (!f.QuadPart) QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (int64_t)(c.QuadPart / f.QuadPart * 1000000000 + c.QuadPart % f.QuadPart * 1000000000 / f.QuadPart);
#elif defined __APPLE__
    // CLOCK_MONOTONIC goes back there when the system corrects the wall clock (seen: 89 ms). This one does not follow
    // corrections, and stands still during sleep, as CLOCK_MONOTONIC does on Linux.
    return (int64_t)clock_gettime_nsec_np(CLOCK_UPTIME_RAW);
#else
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (int64_t)t.tv_sec * 1000000000 + t.tv_nsec;
#endif
}
// Runs n items in parallel if that pays. `cost` is about the time of one item in quarters of a nanosecond, or 0
// when it is not known; then the first items are timed. After 1, tn_pool.acc[] holds the results of the parts.
__attribute__((unused)) static int64_t tn_par(tn_work *f, void *ctx, int64_t size, int64_t n, int64_t cost, int64_t mode) {
    const int64_t worth = 400000; // ns: a loop that takes less runs on one thread
    if (cost ? n < worth * 4 / cost : n < 2) return 0;
    if (tn_part || tn_guard || tn_threads() < 2) return 0;
    int64_t at = 0, acc = 0, rest = worth; // rest: time that is left
    if (!cost || mode & TN_PAR_FIRST) { // the first items, on this thread
        int64_t step = cost ? 200000 / cost + 1 : 1, start = tn_monotonic(), t;
        jmp_buf j;
        void *volatile sides = tn_sides_now();
        if (setjmp(j)) { tn_caught(); tn_part = 0; tn_sides_back(sides); return 0; }
        tn_part = &j;
        do {
            int64_t to = n - at < step ? n : at + step;
            f(ctx, at, to, &acc, 0);
            at = to;
            step *= 2;
            t = tn_monotonic() - start;
        } while (!cost && at < n && t < 50000);
        tn_part = 0;
        if (!cost) cost = t * 4 / at + 1;
        rest = cost / 4 * (n - at);
    }
    if (at == n || (mode & TN_PAR_FIRST && acc)) { tn_pool.one = acc; tn_pool.done = &tn_pool.one; return 1; }
    if (rest < worth) return 0; // no more than 50 us are lost
    // Before the first parallel loop there are no helpers: making them takes memory (their stacks and buffers, 0.1 to
    // 0.2 MB) and about 30 us each, which a loop of under 2 ms does not win back
    if (!tn_pool.helpers && rest < worth * 5) return 0;
    // helpers enough that each has about 200 us of the loop
    if (!tn_par_open(f, ctx, (size_t)size, (int)mode, rest / 200000)) return 0;
    int parts = 4 * tn_pool.threads, p = at > 0;
    if (parts > TN_PARTS - 1) parts = TN_PARTS - 1;
    if (parts > n - at) parts = (int)(n - at);
    for (int i = 0; i <= parts; i++) tn_pool.lo[p + i] = i == parts ? n : at + (int64_t)((double)(n - at) * i / parts);
    tn_pool.lo[0] = 0;
    tn_pool.parts = p + parts;
    tn_pool.grain = 200000 / cost + 1;
    if (p) { tn_pool.acc[0] = acc; tn_pool.ready[0] = 1; tn_pool.next = 1; }
    tn_pool.done = tn_pool.acc;
    return tn_par_go();
}
static int64_t tn_par_sum(void) {
    if (tn_pool.done == &tn_pool.one) return tn_pool.one;
    uint64_t r = 0;
    for (int p = 0; p < tn_pool.parts; p++) r += (uint64_t)tn_pool.acc[p];
    return (int64_t)r;
}
__attribute__((unused)) static int64_t tn_par_any(void) { return tn_par_sum() != 0; }
// The parts of a filter wrote acc[p] items from lo[p] on. Closes the gaps and returns how many there are.
__attribute__((unused)) static int64_t tn_par_pack(void *data, int64_t size) {
    if (tn_pool.done == &tn_pool.one) return tn_pool.one;
    int64_t n = 0;
    for (int p = 0; p < tn_pool.parts; p++) {
        if (n != tn_pool.lo[p]) memmove((char *)data + n * size, (char *)data + tn_pool.lo[p] * size, (size_t)(tn_pool.acc[p] * size));
        n += tn_pool.acc[p];
    }
    return n;
}

// integer or string i of p as a map key
static inline int64_t tn_get(const void *p, int64_t i, int64_t kind) {
    switch (kind) {
#define TN_X(N, T, K) case K: return (int64_t)((const T *)p)[i];
    TN_INTS(TN_X)
#undef TN_X
    default: return (int64_t)((tn_str *const *)p)[i];
    }
}
// a text is a pointer: 8 bytes, 4 in wasm32 (where Ty::size and Ty::kind give 4 and i32 for every pointer)
static inline int64_t tn_size(int64_t kind) { return kind < 2 ? 1 : kind < 4 ? 2 : kind < 6 || kind == 8 ? 4 : kind == TN_STR ? (int64_t)sizeof(void *) : 8; }
// copies one item
static inline void tn_move(void *to, const void *from, int64_t size) {
    switch (size) {
    case 1: memcpy(to, from, 1); break;
    case 2: memcpy(to, from, 2); break;
    case 4: memcpy(to, from, 4); break;
    case 8: memcpy(to, from, 8); break;
    case 16: memcpy(to, from, 16); break;
    default: memcpy(to, from, (size_t)size); // a value struct (spec/values.md)
    }
}
// ---- sort ----
// Ints, floats and the first bytes of strings become unsigned keys. Many keys are sorted by digits (radix sort),
// few by merging; both are stable. Long arrays are sorted in pieces on several threads, then merged.

typedef struct { uint64_t k; int64_t v; } tn_pair; // v: the value, or what the string comparison needs to find the text
#define TN_LTP(a, b) ((a).k < (b).k)
#define TN_KEY(x) (x)
#define TN_KEYP(x) ((x).k)
TN_SORT(tn_merge_k, uint64_t, TN_LT)
TN_SORT(tn_merge_k32, uint32_t, TN_LT)
TN_SORT(tn_merge_p, tn_pair, TN_LTP)
// sorts v; t is as long as v
#define TN_RADIX(NAME, T, KEY, MERGE) \
static void NAME(T *v, T *t, int64_t n) { \
    uint64_t lo = UINT64_MAX, hi = 0, last = 0; \
    int64_t down = 0; \
    for (int64_t i = 0; i < n; i++) { uint64_t k = KEY(v[i]); lo = k < lo ? k : lo; hi = k > hi ? k : hi; down += k < last; last = k; } \
    if (!down) return; \
    int bits = 64 - __builtin_clzll(hi - lo), passes = (bits + 10) / 11, w = (bits + passes - 1) / passes; \
    if (n < 200 || n < 150 * passes) { MERGE(v, n, 0); return; } \
    uint32_t c[2048]; \
    T *a = v, *b = t; \
    for (int p = 0; p < passes; p++) { \
        uint64_t mask = ((uint64_t)1 << w) - 1; \
        int sh = p * w; \
        memset(c, 0, ((size_t)1 << w) * sizeof *c); \
        for (int64_t i = 0; i < n; i++) c[(KEY(a[i]) - lo) >> sh & mask]++; \
        uint32_t sum = 0; \
        for (uint64_t d = 0; d <= mask; d++) { uint32_t x = c[d]; c[d] = sum; sum += x; } \
        for (int64_t i = 0; i < n; i++) b[c[(KEY(a[i]) - lo) >> sh & mask]++] = a[i]; \
        T *x = a; a = b; b = x; \
    } \
    if (a != v) memcpy(v, a, (size_t)n * sizeof(T)); \
}
TN_RADIX(tn_radix_k, uint64_t, TN_KEY, tn_merge_k)
TN_RADIX(tn_radix_k32, uint32_t, TN_KEY, tn_merge_k32)
TN_RADIX(tn_radix_p, tn_pair, TN_KEYP, tn_merge_p)

// string behind a pair: keys[v], or v itself when there are no keys
#define TN_TEXT(x) (keys ? keys[(x).v] : (tn_str *)(x).v)
// 8 bytes of a text from `at` on as a number that sorts like them; zeros after its end
static inline uint64_t tn_prefix(tn_str *s, int64_t at) {
    int64_t n = s->len - at;
    uint64_t x = 0;
    if (n >= 8) memcpy(&x, s->d + at, 8);
    else for (int64_t i = 0; i < n; i++) x |= (uint64_t)(uint8_t)s->d[at + i] << (8 * i);
    return __builtin_bswap64(x);
}
// v is sorted by k, which holds the prefix at `at`; everything before is equal. Sorts the texts with equal k.
static void tn_sort_text(tn_pair *v, tn_pair *t, int64_t n, tn_str **keys, int64_t at) {
    for (int64_t i = 0, e; i < n; i = e) {
        for (e = i + 1; e < n && v[e].k == v[i].k;) e++;
        if (e - i < 2) continue;
        int64_t shortest = INT64_MAX, longest = 0;
        for (int64_t j = i; j < e; j++) {
            int64_t l = TN_TEXT(v[j])->len;
            shortest = l < shortest ? l : shortest; longest = l > longest ? l : longest;
        }
        if (shortest == longest && longest <= at + 8) continue; // all equal
        uint64_t k = v[i].k;
        if (shortest > at + 8 && at < 64) {
            for (int64_t j = i; j < e; j++) v[j].k = tn_prefix(TN_TEXT(v[j]), at + 8);
            tn_radix_p(v + i, t + i, e - i);
            tn_sort_text(v + i, t + i, e - i, keys, at + 8);
            for (int64_t j = i; j < e; j++) v[j].k = k;
        } else { // merge sort: t is free here
            tn_pair *a = v + i, *b = t + i;
            int64_t m = e - i;
            for (int64_t w = 1; w < m; w *= 2) {
                for (int64_t s = 0; s < m; s += 2 * w) {
                    int64_t l = s, z = s + w < m ? s + w : m, r = z, q = z + w < m ? z + w : m, o = s;
                    while (l < z && r < q) b[o++] = tn_strcmp(TN_TEXT(a[r]), TN_TEXT(a[l])) < 0 ? a[r++] : a[l++];
                    while (l < z) b[o++] = a[l++];
                    while (r < q) b[o++] = a[r++];
                }
                tn_pair *x = a; a = b; b = x;
            }
            if (a != v + i) memcpy(v + i, a, (size_t)m * sizeof *a);
        }
    }
}

enum { TN_PAIRS, TN_TEXTS, TN_KEYS, TN_KEYS32 };
typedef struct {
    int64_t mode, n, width;
    void *v, *t;
    const void *from;       // unsorted: keys of `kind`
    int64_t kind;
    const char *vals;       // what belongs to them, `size` bytes each; null when that does not fit in a pair
    int64_t size;
    tn_str **keys;
    int64_t at;             // all texts are equal before this byte
    int64_t *cut;           // where the parts of step 3 start
    int tasks;
} tn_sort_job;
// Number i of p as an unsigned number with the same order: 0.0 equals -0.0, and NaN comes last.
static inline uint64_t tn_order(const void *p, int64_t i, int64_t kind) {
    const uint64_t top = (uint64_t)1 << 63;
    switch (kind) {
#define TN_X(N, T, K) case K: return (uint64_t)(int64_t)((const T *)p)[i] ^ (K == 7 ? 0 : top);
    TN_INTS(TN_X)
#undef TN_X
    }
    double x = kind == 8 ? (double)((const float *)p)[i] : ((const double *)p)[i];
    uint64_t b;
    if (x != x) return UINT64_MAX;
    x += 0.0;
    memcpy(&b, &x, 8);
    return b & top ? ~b : b | top;
}
// the same with 32 bits, for items of up to 4 bytes
static inline uint32_t tn_order32(const void *p, int64_t i, int64_t kind) {
    const uint32_t top = (uint32_t)1 << 31;
    if (kind == 5) return ((const uint32_t *)p)[i];
    if (kind != 8) return (uint32_t)tn_get(p, i, kind) ^ top;
    uint32_t b;
    memcpy(&b, (const float *)p + i, 4);
    return b & top ? ~b : b | top;
}
// step 1: turn a piece into pairs or keys and sort it
#define TN_EACH_KIND(X) X(0) X(1) X(2) X(3) X(4) X(5) X(6) X(7) X(8) X(9)
static void tn_sort_piece(void *ctx, int64_t p, int64_t e, int64_t *acc, int64_t base) {
    (void)acc; (void)base; (void)e;
    tn_sort_job *q = ctx;
    int64_t lo = q->n * p / q->tasks, hi = q->n * (p + 1) / q->tasks;
    const void *from = q->from;
    if (q->mode == TN_KEYS32) {
        uint32_t *v = q->v;
        switch (q->kind) { // a loop per kind is much faster
#define TN_X(K) case K: for (int64_t i = lo; i < hi; i++) v[i] = tn_order32(from, i, K); break;
        TN_EACH_KIND(TN_X)
#undef TN_X
        }
        tn_radix_k32(v + lo, (uint32_t *)q->t + lo, hi - lo);
        return;
    }
    if (q->mode == TN_KEYS) {
        uint64_t *v = q->v;
        for (int64_t i = lo; i < hi; i++) v[i] = tn_order(from, i, q->kind);
        tn_radix_k(v + lo, (uint64_t *)q->t + lo, hi - lo);
        return;
    }
    tn_pair *v = q->v;
    if (q->mode == TN_TEXTS) {
        tn_str *const *s = from;
        for (int64_t i = lo; i < hi; i++) { v[i].k = tn_prefix(s[i], q->at); v[i].v = q->keys ? i : (int64_t)s[i]; }
    } else {
        for (int64_t i = lo; i < hi; i++) {
            v[i].k = tn_order(from, i, q->kind);
            v[i].v = i;
            if (q->vals) tn_move(&v[i].v, q->vals + i * q->size, q->size);
        }
    }
    tn_radix_p(v + lo, (tn_pair *)q->t + lo, hi - lo);
}
// Step 2: part p of merging pieces of `width` from v to t. Where a part starts in both pieces is found by bisection.
#define TN_MERGE(NAME, T, BEFORE) \
static int64_t NAME##_split(T *l, int64_t nl, T *r, int64_t nr, int64_t k) { \
    int64_t a = k > nr ? k - nr : 0, b = k < nl ? k : nl; \
    while (a < b) { int64_t m = a + (b - a) / 2; if (BEFORE(r[k - m - 1], l[m])) b = m; else a = m + 1; } \
    return a; \
} \
static void NAME(tn_sort_job *q, int64_t lo, int64_t mid, int64_t hi, int64_t from, int64_t to) { \
    T *v = q->v, *o = (T *)q->t + lo, *l = v + lo, *r = v + mid; \
    int64_t nl = mid - lo, nr = hi - mid; \
    int64_t i = NAME##_split(l, nl, r, nr, from), ie = NAME##_split(l, nl, r, nr, to), j = from - i, je = to - ie; \
    int64_t k = from; \
    while (i < ie && j < je) { int c = BEFORE(r[j], l[i]); o[k++] = c ? r[j] : l[i]; j += c; i += !c; } \
    while (i < ie) o[k++] = l[i++]; \
    while (j < je) o[k++] = r[j++]; \
}
TN_MERGE(tn_join_k, uint64_t, TN_LT)
TN_MERGE(tn_join_k32, uint32_t, TN_LT)
TN_MERGE(tn_join_p, tn_pair, TN_LTP)
static void tn_sort_merge(void *ctx, int64_t p, int64_t e, int64_t *acc, int64_t base) {
    (void)acc; (void)base; (void)e;
    tn_sort_job *q = ctx;
    int64_t w = q->width, g = p / (2 * w) * 2 * w; // this group of 2w pieces has 2w tasks
    int64_t lo = q->n * g / q->tasks, mid = q->n * (g + w) / q->tasks, hi = q->n * (g + 2 * w) / q->tasks;
    int64_t from = (hi - lo) * (p - g) / (2 * w), to = (hi - lo) * (p - g + 1) / (2 * w);
    if (q->mode == TN_KEYS32) tn_join_k32(q, lo, mid, hi, from, to);
    else if (q->mode == TN_KEYS) tn_join_k(q, lo, mid, hi, from, to);
    else tn_join_p(q, lo, mid, hi, from, to);
}
// step 3, for strings: order the texts whose k is equal
static void tn_sort_rest(void *ctx, int64_t p, int64_t e, int64_t *acc, int64_t base) {
    (void)acc; (void)base; (void)e;
    tn_sort_job *q = ctx;
    int64_t lo = q->cut[p], n = q->cut[p + 1] - lo;
    tn_sort_text((tn_pair *)q->v + lo, (tn_pair *)q->t + lo, n, q->keys, q->at);
}
static void tn_sort_step(tn_sort_job *q, tn_work *f) {
    if (q->tasks > 1 && tn_par_open(f, q, sizeof *q, TN_PAR_ALL, INT64_MAX)) {
        tn_pool.parts = q->tasks;
        for (int i = 0; i <= q->tasks; i++) tn_pool.lo[i] = i;
        if (tn_par_go()) return;
    }
    for (int i = 0; i < q->tasks; i++) f(q, i, i + 1, 0, 0);
}
static void tn_sort_all(tn_sort_job *q) {
    q->tasks = 1;
    if (q->mode == TN_TEXTS) {
        tn_str *const *s = q->from, *a = s[0];
        int64_t at = a->len;
        for (int64_t i = 1; i < q->n && at; i++) {
            int64_t l = at < s[i]->len ? at : s[i]->len, k = 0;
            while (k + 8 <= l && tn_u64(a->d + k) == tn_u64(s[i]->d + k)) k += 8;
            while (k < l && a->d[k] == s[i]->d[k]) k++;
            at = k;
        }
        q->at = at;
    }
    if (q->n >= (q->mode >= TN_KEYS ? 200000 : q->mode == TN_TEXTS ? 20000 : 100000))
        while (q->tasks * 2 <= tn_threads()) q->tasks *= 2;
    tn_sort_step(q, tn_sort_piece);
    for (q->width = 1; q->width < q->tasks; q->width *= 2) {
        tn_sort_step(q, tn_sort_merge);
        void *x = q->v; q->v = q->t; q->t = x;
    }
    if (q->mode == TN_TEXTS) {
        if (q->tasks > 1) q->tasks = q->tasks * 4 > TN_PARTS ? TN_PARTS : q->tasks * 4;
        int64_t cut[TN_PARTS + 1];
        tn_pair *v = q->v;
        for (int p = 0; p <= q->tasks; p++) { // equal k stay together
            int64_t i = q->n * p / q->tasks;
            while (i > 0 && i < q->n && v[i].k == v[i - 1].k) i++;
            cut[p] = i;
        }
        q->cut = cut;
        tn_sort_step(q, tn_sort_rest);
    }
}
// Large arrays of numbers are sorted in place, so that they need no second array: a pass over the highest 8 bits that
// differ puts the keys into 256 buckets, then each bucket is sorted on its own. In the pass each part takes a stripe of
// every bucket and swaps keys among its own stripes; what finds no place there is gathered at the end of its bucket,
// and the pass repeats for these (PARADIS, Cho et al., VLDB 2015).
#define TN_LEAF 32768 // a bucket of up to this many keys is sorted through a buffer of the part
typedef struct {
    void *v;
    int64_t n, big, *count, *from, *to, *head, *tail; // count, head, tail: 256 for each part; from, to: what is left of a bucket
    uint64_t *lo, *hi, low;                            // the smallest and largest key of each part; the smallest of all
    int64_t *cut, *next;                               // where the buckets start; the next bucket to take
    char *leaf;
    int tasks, shift, *down;                           // down: whether a part is not sorted
} tn_place_job;
#define TN_PLACE(NAME, T, SMALL) \
static void NAME##_look(void *ctx, int64_t p, int64_t e, int64_t *acc, int64_t base) { \
    (void)acc; (void)base; (void)e; \
    tn_place_job *q = ctx; \
    const T *v = q->v; \
    int64_t i = q->n * p / q->tasks, end = q->n * (p + 1) / q->tasks; \
    T lo = v[i], hi = lo, last = i ? v[i - 1] : 0; \
    int down = 0; \
    for (; i < end; i++) { T k = v[i]; lo = k < lo ? k : lo; hi = k > hi ? k : hi; down |= k < last; last = k; } \
    q->lo[p] = lo; q->hi[p] = hi; q->down[p] = down; \
} \
static void NAME##_count(void *ctx, int64_t p, int64_t e, int64_t *acc, int64_t base) { \
    (void)acc; (void)base; (void)e; \
    tn_place_job *q = ctx; \
    const T *v = q->v; \
    T low = (T)q->low; \
    int sh = q->shift; \
    int64_t *c = q->count + 256 * p; \
    memset(c, 0, 256 * sizeof *c); \
    for (int64_t i = q->n * p / q->tasks, end = q->n * (p + 1) / q->tasks; i < end; i++) c[(T)(v[i] - low) >> sh]++; \
} \
static void NAME##_swap(void *ctx, int64_t p, int64_t e, int64_t *acc, int64_t base) { \
    (void)acc; (void)base; (void)e; \
    tn_place_job *q = ctx; \
    T *v = q->v, low = (T)q->low; \
    int sh = q->shift; \
    int64_t *h = q->head + 256 * p, *t = q->tail + 256 * p; \
    for (int k = 0; k < 256; k++) { \
        int64_t left = q->to[k] - q->from[k]; \
        h[k] = q->from[k] + left * p / q->tasks; \
        t[k] = q->from[k] + left * (p + 1) / q->tasks; \
    } \
    for (int k = 0; k < 256; k++) \
        for (int64_t i = h[k]; i < t[k]; i++) { \
            T x = v[i]; \
            int d = (int)((T)(x - low) >> sh); \
            while (d != k && h[d] < t[d]) { T y = v[h[d]]; v[h[d]++] = x; x = y; d = (int)((T)(x - low) >> sh); } \
            if (d == k) { v[i] = v[h[k]]; v[h[k]++] = x; } else v[i] = x; \
        } \
} \
static void NAME##_mend(void *ctx, int64_t p, int64_t e, int64_t *acc, int64_t base) { \
    (void)p; (void)acc; (void)base; (void)e; \
    tn_place_job *q = ctx; \
    T *v = q->v, low = (T)q->low; \
    int sh = q->shift; \
    for (int64_t k; (k = __atomic_fetch_add(q->next, 1, __ATOMIC_RELAXED)) < 256;) { \
        int64_t t = q->to[k]; /* from t on nothing belongs into bucket k */ \
        for (int j = 0; j < q->tasks; j++) \
            for (int64_t i = q->head[256 * j + k], end = q->tail[256 * j + k]; i < end && i < t; i++) { \
                T x = v[i]; \
                if ((int64_t)((T)(x - low) >> sh) == k) continue; \
                while (--t > i && (int64_t)((T)(v[t] - low) >> sh) != k) {} \
                if (t > i) { v[i] = v[t]; v[t] = x; } \
            } \
        q->from[k] = t; \
    } \
} \
/* one thread: the keys of v are the same above the low `bits` bits, counted from low */ \
static void NAME##_one(T *v, int64_t n, T low, int bits, T *leaf) { \
    if (n < 2 || !bits) return; \
    if (n <= TN_LEAF) { SMALL(v, leaf, n); return; } \
    int sh = bits > 8 ? bits - 8 : 0; \
    const T mask = 255; \
    int64_t at[256], cut[257], sum = 0; \
    memset(at, 0, sizeof at); \
    for (int64_t i = 0; i < n; i++) at[(T)(v[i] - low) >> sh & mask]++; \
    for (int k = 0; k < 256; k++) { cut[k] = sum; sum += at[k]; at[k] = cut[k]; } \
    cut[256] = n; \
    for (int k = 0; k < 256; k++) \
        while (at[k] < cut[k + 1]) { \
            T x = v[at[k]]; \
            for (int d; (d = (int)((T)(x - low) >> sh & mask)) != k;) { T y = v[at[d]]; v[at[d]++] = x; x = y; } \
            v[at[k]++] = x; \
        } \
    for (int k = 0; k < 256; k++) NAME##_one(v + cut[k], cut[k + 1] - cut[k], low, sh, leaf); \
} \
static void NAME##_rest(void *ctx, int64_t p, int64_t e, int64_t *acc, int64_t base) { \
    (void)acc; (void)base; (void)e; \
    tn_place_job *q = ctx; \
    for (int64_t k; (k = __atomic_fetch_add(q->next, 1, __ATOMIC_RELAXED)) < 256;) { \
        int64_t n = q->cut[k + 1] - q->cut[k]; \
        if (n <= q->big) NAME##_one((T *)q->v + q->cut[k], n, (T)q->low, q->shift, (T *)(q->leaf + (size_t)p * TN_LEAF * sizeof(T))); \
    } \
} \
static void NAME(tn_place_job *q) { \
    T *v = q->v; \
    int64_t cut[257], sum = 0, left = q->n; \
    int all = q->tasks, down = 0; \
    tn_place_step(q, NAME##_look); \
    uint64_t lo = q->lo[0], hi = q->hi[0]; \
    for (int p = 0; p < all; p++) { lo = q->lo[p] < lo ? q->lo[p] : lo; hi = q->hi[p] > hi ? q->hi[p] : hi; down |= q->down[p]; } \
    if (!down) return; \
    int bits = 64 - __builtin_clzll(hi - lo); \
    q->low = lo; \
    q->shift = bits > 8 ? bits - 8 : 0; \
    tn_place_step(q, NAME##_count); \
    for (int k = 0; k < 256; k++) { \
        cut[k] = q->from[k] = sum; \
        for (int p = 0; p < all; p++) sum += q->count[256 * p + k]; \
        q->to[k] = sum; \
    } \
    cut[256] = sum; \
    for (int round = 0; left; round++) { \
        if (left < 100000 || round > 8) q->tasks = 1; /* one part alone leaves nothing */ \
        tn_place_step(q, NAME##_swap); \
        *q->next = 0; \
        tn_place_step(q, NAME##_mend); \
        left = 0; \
        for (int k = 0; k < 256; k++) left += q->to[k] - q->from[k]; \
    } \
    q->tasks = all; \
    if (!q->shift) return; \
    q->cut = cut; \
    *q->next = 0; \
    tn_place_step(q, NAME##_rest); \
    /* buckets that would keep one thread busy while the others have nothing left: all threads take them together */ \
    for (int k = 0; k < 256; k++) \
        if (cut[k + 1] - cut[k] > q->big) { q->v = v + cut[k]; q->n = cut[k + 1] - cut[k]; NAME(q); } \
}
static void tn_place_step(tn_place_job *q, tn_work *f) {
    if (q->tasks > 1 && tn_par_open(f, q, sizeof *q, TN_PAR_ALL, INT64_MAX)) {
        tn_pool.parts = q->tasks;
        for (int i = 0; i <= q->tasks; i++) tn_pool.lo[i] = i;
        if (tn_par_go()) return;
    }
    for (int i = 0; i < q->tasks; i++) f(q, i, i + 1, 0, 0);
}
TN_PLACE(tn_place_k, uint64_t, tn_radix_k)
TN_PLACE(tn_place_k32, uint32_t, tn_radix_k32)
// sorts n keys of `width` bytes
static void tn_sort_place(void *v, int64_t n, int64_t width, int tasks) {
    size_t t = (size_t)tasks, leaf = t * TN_LEAF * (size_t)width, words = (3 * t + 2) * 256 + 3 * t + 1;
    char *m = tn_tmp(leaf + words * 8);
    int64_t *w = (int64_t *)(m + leaf);
    tn_place_job q = { .v = v, .n = n, .big = tasks > 1 ? n / tasks : n, .leaf = m, .tasks = tasks,
                       .count = w, .head = w + 256 * t, .tail = w + 512 * t, .from = w + 768 * t, .to = w + 768 * t + 256 };
    w += 768 * t + 512;
    q.lo = (uint64_t *)w; q.hi = (uint64_t *)w + t; q.down = (int *)(w + 2 * t); q.next = w + 3 * t;
    if (width == 8) tn_place_k(&q); else tn_place_k32(&q);
    tn_tmp_free(m, leaf + words * 8);
}
// step 0 of a sort in place: the numbers of a piece become keys
static void tn_sort_turn(void *ctx, int64_t p, int64_t e, int64_t *acc, int64_t base) {
    (void)acc; (void)base; (void)e;
    tn_sort_job *q = ctx;
    int64_t lo = q->n * p / q->tasks, hi = q->n * (p + 1) / q->tasks;
    if (q->mode == TN_KEYS32) {
        uint32_t *v = q->v;
        switch (q->kind) {
#define TN_X(K) case K: for (int64_t i = lo; i < hi; i++) v[i] = tn_order32(v, i, K); break;
        TN_EACH_KIND(TN_X)
#undef TN_X
        }
    } else {
        uint64_t *v = q->v;
        for (int64_t i = lo; i < hi; i++) v[i] = tn_order(v, i, q->kind);
    }
}
TN void tn_sort(tn_arr *a, int64_t kind) {
    int64_t n = a->len;
    if (n < 2) return;
    switch (kind) {
#define TN_X(N, T, K) case K: tn_sort_##N(a->p, n, 0); return;
    TN_WIDE(TN_X)
#undef TN_X
#define TN_X(N, T, K) case K: { /* keys do not tell -0.0 from 0.0, nor one NaN from another */ \
        T *p = a->p; \
        int odd = n < 200; \
        for (int64_t i = 0; i < n; i++) odd |= p[i] != p[i] || (p[i] == 0 && signbit(p[i])); \
        if (odd) { tn_sort_##N(p, n, 0); return; } \
        break; \
    }
    TN_FLOATS(TN_X)
#undef TN_X
    }
    int64_t width = kind == TN_STR ? (int64_t)sizeof(tn_pair) : tn_size(kind) == 8 ? 8 : 4;
    // numbers of 4 or 8 bytes become their keys in the array itself, so that only one more array is needed
    int same = kind != TN_STR && tn_size(kind) == width;
    int tasks = (int)tn_threads();
    if (tasks > TN_PARTS) tasks = TN_PARTS;
    if (tn_part || tn_guard) tasks = 1; // in parallel code already
    // From 4 threads on sorting in place takes about as long as with a second array; with fewer up to twice the time,
    // so there only arrays of 1 GB and more are sorted that way.
    int place = same && n * width >= (tasks < 4 ? 1 << 30 : 4 << 20);
    size_t size = place ? 0 : (size_t)(n * (same ? 1 : 2) * width);
    char *m = place ? 0 : tn_tmp(size);
    tn_sort_job q = { .mode = kind == TN_STR ? TN_TEXTS : width == 8 ? TN_KEYS : TN_KEYS32, .n = n, .v = same ? a->p : m, .t = same ? m : m + size / 2, .from = a->p, .kind = kind };
    if (place) {
        q.tasks = tasks;
        tn_sort_step(&q, tn_sort_turn);
        tn_sort_place(q.v, n, width, tasks);
    } else tn_sort_all(&q);
    uint64_t *v = q.v;
    uint32_t *w = q.v;
    const uint32_t top = (uint32_t)1 << 31;
    const uint64_t top8 = (uint64_t)1 << 63;
    switch (kind) {
#define TN_X(N, T, K) case K: for (int64_t i = 0; i < n; i++) ((T *)a->p)[i] = (T)(K == 7 ? v[i] : K == 6 ? v[i] ^ top8 : K == 5 ? w[i] : w[i] ^ top); break;
    TN_INTS(TN_X)
#undef TN_X
    case 8: for (int64_t i = 0; i < n; i++) { uint32_t k = w[i] & top ? w[i] ^ top : ~w[i]; memcpy((float *)a->p + i, &k, 4); } break;
    case 9: for (int64_t i = 0; i < n; i++) { uint64_t k = v[i] & top8 ? v[i] ^ top8 : ~v[i]; memcpy((double *)a->p + i, &k, 8); } break;
    default: for (int64_t i = 0; i < n; i++) ((tn_str **)a->p)[i] = (tn_str *)((tn_pair *)q.v)[i].v;
    }
    if (m) tn_tmp_free(m, size);
}
// Sorts a copy, because f is Fledge code that may change the array. Items have 4 or 8 bytes.
TN void tn_sort_by(tn_arr *a, uint8_t (*f)(int64_t, int64_t), int64_t size) {
    int64_t n = a->len;
    if (n < 2) return;
    void *v = malloc((size_t)(n * size));
    if (!v) tn_panic(10, 0, 0, 0);
    memcpy(v, a->p, (size_t)(n * size));
    if (size == 4) tn_sort_by4(v, n, f); else tn_sort_by8(v, n, f);
    if (a->len < n) n = a->len;
    memcpy(a->p, v, (size_t)(n * size));
    free(v);
}

// Maps: an open-addressing table with linear probing whose slots hold the key and the value, so that a lookup
// reads the slot and, for a str key, its text, and nothing else; plus the slots in insertion order.
// Values are read and written only by generated code, with their own type.
typedef struct { int64_t key, val; } tn_ent;
typedef struct {
    tn_len len;    // live entries; first, like in arrays
    uint32_t zs;   // 1 + the slot of the int key 0, or 0 (other free slots have the key 0)
    int64_t n;     // used places of the order, including removed ones
    int64_t cap;   // 0 or a power of two: places of the order; the table has 2 * cap slots
    tn_ent *e;     // the slots, then the order (cap u32), in one block of tn_map_bytes(cap)
    uint32_t *ord; // the slot of each entry in the order they were added; TN_ORD_GONE once removed
    uint32_t *pos; // the place in ord of each slot; null until a key is removed
} tn_map;
#define TN_ORD_GONE UINT32_MAX
#define TN_MAP_FIRST 4
static inline size_t tn_map_bytes(int64_t cap) { return (size_t)cap * (2 * sizeof(tn_ent) + 4); }
// entry t in the order added, or null when it was removed
static inline tn_ent *tn_map_nth(const tn_map *m, int64_t t) {
    uint32_t j = m->ord[t];
    return j == TN_ORD_GONE ? 0 : &m->e[j];
}

__attribute__((noreturn, cold)) TN_FAR void tn_no_key(int64_t k, int64_t s, int64_t line) {
    TN_IN_PART();
    char b[1200];
    if (s == 1) {
        tn_str *x = (tn_str *)k;
        int64_t n = x->len;
        if (n > 180) for (n = 180; n > 0 && (x->d[n] & 0xC0) == 0x80;) n--;
        tn_json_str(b, sizeof b, x->d, n);
        if (n < x->len) strcat(b, "...");
    } else sprintf(b, s == 2 ? "%llu" : "%lld", (long long)k);
    const char *q = s == 1 ? "\\\"" : "";
    snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1011\",\"message\":\"key %s%s%s is not in the map\",\"line\":%lld}", q, b, q, (long long)line);
    tn_raise();
}
static inline uint64_t tn_mix(uint64_t a, uint64_t b) { unsigned __int128 r = (unsigned __int128)a * b; return (uint64_t)r ^ (uint64_t)(r >> 64); }
static inline uint32_t tn_hash(int64_t k, int64_t s) {
    const uint64_t c = 0x9E3779B97F4A7C15u;
    if (s != 1) { uint64_t x = (uint64_t)k; return (uint32_t)(((x ^ x >> 32) * c) >> 32); }
    tn_str *x = (tn_str *)k;
    const char *p = x->d;
    int64_t n = x->len;
    uint64_t h = tn_mix((uint64_t)n ^ 0xD6E8FEB86659FD93u, c), w;
    for (; n > 8; n -= 8, p += 8) { memcpy(&w, p, 8); h = tn_mix(h ^ w, c); }
    h = tn_mix(h ^ tn_few(p, n), c);
    return (uint32_t)(h ^ h >> 32);
}
// hash(x): 64 bits that are the same in every mode and run; of the bytes of a str (s == 1), else of the integer
TN int64_t tn_hash64(int64_t k, int64_t s) {
    const uint64_t c = 0x9E3779B97F4A7C15u;
    if (s != 1) return (int64_t)tn_mix((uint64_t)k ^ 0xD6E8FEB86659FD93u, c);
    tn_str *x = (tn_str *)k;
    const char *p = x->d;
    int64_t n = x->len;
    uint64_t h = tn_mix((uint64_t)n ^ 0xD6E8FEB86659FD93u, c), w;
    for (; n > 8; n -= 8, p += 8) { memcpy(&w, p, 8); h = tn_mix(h ^ w, c); }
    return (int64_t)tn_mix(h ^ tn_few(p, n), c);
}
static inline int tn_map_free_at(const tn_map *m, uint64_t i) { return !m->e[i].key && i + 1 != m->zs; }
// slot of a key, or ~slot of the free place for it
static inline int64_t tn_probe(tn_map *m, int64_t k, int64_t s, uint32_t h) {
    uint64_t mask = (uint64_t)m->cap * 2 - 1, i = h & mask;
    int64_t q;
    if (s == 1) {
        for (; (q = m->e[i].key); i = (i + 1) & mask)
            if (q == k || tn_streq((tn_str *)q, (tn_str *)k)) return (int64_t)i;
        return ~(int64_t)i;
    }
    for (uint64_t z = m->zs;; i = (i + 1) & mask) {
        q = m->e[i].key;
        if (q == k) return q || i + 1 == z ? (int64_t)i : ~(int64_t)i;
        if (!q && i + 1 != z) return ~(int64_t)i;
    }
}
// the free slot for a key that the table does not have
static inline uint64_t tn_map_place(tn_map *m, uint32_t h) {
    uint64_t mask = (uint64_t)m->cap * 2 - 1, i = h & mask;
    while (!tn_map_free_at(m, i)) i = (i + 1) & mask;
    return i;
}
// The table grows to 2 * cap slots: a new block, with the live entries in their order (s: the kind of key).
// With many removed entries the order closes its gaps instead.
// room: null, or a block for the new table or TN_NO_ROOM (tn_del_map_grow).
TN_FAR void tn_map_grow_rs(tn_map *m, int64_t cap, tn_side *rs, int64_t s, void *room) {
    if (!room && TN_DEL_GROW(map, m, s)) return;
    if (m->cap && tn_frozen(m->e)) tn_frozen_fault();
    if (m->n - m->len > m->n / 4) {
        int64_t j = 0;
        for (int64_t t = 0; t < m->n; t++)
            if (m->ord[t] != TN_ORD_GONE) { m->ord[j] = m->ord[t]; if (m->pos) m->pos[m->ord[j]] = (uint32_t)j; j++; }
        m->n = j;
        return;
    }
    if (cap > (int64_t)1 << 30) tn_panic(10, 0, 0, 0);
    tn_map o = *m;
    size_t bytes = tn_map_bytes(cap), old = o.cap ? tn_map_bytes(o.cap) : 0;
    m->e = room && room != TN_NO_ROOM ? room : tn_data_rs(bytes, 0, rs);
    memset(m->e, 0, (size_t)cap * 2 * sizeof(tn_ent));
    m->ord = (uint32_t *)(m->e + cap * 2);
    m->cap = cap;
    m->zs = 0;
    if (m->pos) {
        m->pos = realloc(m->pos, (size_t)cap * 2 * 4);
        if (!m->pos) tn_panic(10, 0, 0, 0);
    }
    int64_t j = 0;
    for (int64_t t = 0; t < o.n; t++) {
        tn_ent *x = tn_map_nth(&o, t);
        if (!x) continue;
        uint64_t i = tn_map_place(m, tn_hash(x->key, s));
        m->e[i] = *x;
        if (!x->key) m->zs = (uint32_t)i + 1;
        m->ord[j] = (uint32_t)i;
        if (m->pos) m->pos[i] = (uint32_t)j;
        j++;
    }
    m->n = j;
    if (old > TN_SMALL) tn_tmp_free(o.e, old);
    else if (!old && o.e != TN_RECORDED) {
        if (tn_outside(m)) tn_loose_add(m, 0);
        else TN_RECORD(tn_own_big_rs(m, 0, rs));
    }
}
static void tn_map_free(tn_map *m) {
    if (!m->cap) return;
    size_t size = tn_map_bytes(m->cap);
    if (size > TN_SMALL) tn_tmp_free(m->e, size);
    free(m->pos);
    m->cap = m->len = 0;
    m->n = 0;
    m->zs = 0;
    m->pos = 0;
}
// The arena that holds p, as the side arena above it (0: the current arena); `or` when no arena of this thread has p.
// The record of the large data of an array or map goes into the arena of the array or map itself, not into the older
// one that a keep loop stores into: there the record would outlive the array that it leads to.
TN_COLD TN_FAR tn_side *tn_home(const void *p, tn_side *or) {
    tn_side *home = 0, *sd = tn_sides;
    for (tn_chunk *c = tn_now_chunk; c; c = c->before) {
        if ((const char *)p > (const char *)c && (const char *)p < c->end) return home;
        if (sd && c == sd->bottom) { home = sd; sd = sd->up; }
    }
    for (tn_lent *l = tn_loans; l; l = l->up) if (tn_arena_has(&l->a, p)) return tn_home(l->rec, or);
    return or;
}
// Large data that no region lists. A callback of C (tn_cb_enter) may grow an array or map of the code that it
// interrupted, or of another thread. A record in the arena of the callback would outlive the array or map. One in the
// interrupted arena would lie above the marks of the loops and functions that run there, so the end of their round
// would free the data of an older array. So the owner goes into this table, with the size of an item or 0 for a map.
// The data is freed when a loop replaces the owner (tn_drop_v), or when the memory of the owner is given back.
// Programs without such callbacks only read tn_cb_ran and tn_loose_n, where a record is made or missing, and
// tn_loose_hi at each release.
TN_VAR int tn_cb_ran;
typedef struct tn_loose { struct tn_loose *next; void *owner; int64_t size; } tn_loose;
TN_VAR pthread_mutex_t tn_loose_mu TN_INIT_SYNC(PTHREAD_MUTEX_INITIALIZER);
TN_VAR tn_loose **tn_loose_tab; // lists by the 4 KB page of the owner, so that a release finds those in its range
TN_VAR int64_t tn_loose_cap;
TN_VAR uintptr_t tn_loose_lo; // no owner is below; none is above tn_loose_hi
// whether the array or map p lies in no arena that this code may note it in
static int tn_outside(const void *p) {
    tn_side none;
    return __builtin_expect(__atomic_load_n(&tn_cb_ran, __ATOMIC_RELAXED), 0) && tn_home(p, &none) == &none;
}
static tn_loose **tn_loose_list(uintptr_t page) { return &tn_loose_tab[(((uint64_t)page * 0x9E3779B97F4A7C15ull) >> 32) & (uint64_t)(tn_loose_cap - 1)]; }
TN_COLD TN_FAR void tn_loose_add(void *owner, int64_t size) {
    tn_loose_forget(owner);
    tn_loose *e = malloc(sizeof *e);
    if (!e) return; // the data stays
    *e = (tn_loose){ 0, owner, size };
    pthread_mutex_lock(&tn_loose_mu);
    if (tn_loose_n >= tn_loose_cap) {
        int64_t n = tn_loose_cap;
        tn_loose **old = tn_loose_tab, **t = calloc((size_t)(n ? n * 2 : 64), sizeof *t);
        if (t) {
            tn_loose_tab = t; tn_loose_cap = n ? n * 2 : 64;
            for (int64_t i = 0; i < n; i++)
                for (tn_loose *x = old[i], *y; x; x = y) { y = x->next; tn_loose **l = tn_loose_list((uintptr_t)x->owner >> 12); x->next = *l; *l = x; }
            free(old);
        } else if (!n) { pthread_mutex_unlock(&tn_loose_mu); free(e); return; }
    }
    uintptr_t a = (uintptr_t)owner;
    tn_loose **l = tn_loose_list(a >> 12);
    e->next = *l; *l = e;
    if (!tn_loose_n || a < tn_loose_lo) tn_loose_lo = a;
    if (a > tn_loose_hi) __atomic_store_n(&tn_loose_hi, a, __ATOMIC_RELAXED);
    __atomic_add_fetch(&tn_loose_n, 1, __ATOMIC_RELAXED);
    pthread_mutex_unlock(&tn_loose_mu);
}
// takes the entry *q out of its list; with the lock
static tn_loose *tn_loose_out(tn_loose **q) {
    tn_loose *e = *q;
    *q = e->next;
    if (!__atomic_sub_fetch(&tn_loose_n, 1, __ATOMIC_RELAXED)) __atomic_store_n(&tn_loose_hi, 0, __ATOMIC_RELAXED);
    return e;
}
// removes the entry of owner; whether there was one of this kind
static int tn_loose_take(const void *owner, int64_t size) {
    if (!__atomic_load_n(&tn_loose_n, __ATOMIC_RELAXED)) return 0;
    tn_loose *e = 0;
    pthread_mutex_lock(&tn_loose_mu);
    if (tn_loose_n)
        for (tn_loose **q = tn_loose_list((uintptr_t)owner >> 12); *q; q = &(*q)->next)
            if ((*q)->owner == owner) { e = tn_loose_out(q); break; }
    pthread_mutex_unlock(&tn_loose_mu);
    int is = e && e->size == size;
    free(e);
    return is;
}
TN_COLD TN_FAR void tn_loose_forget(const void *owner) { tn_loose_take(owner, 0); }
// frees the data of owner, an array with items of this size or a map (0)
static int tn_loose_free(void *owner, int64_t size) {
    if (!size) { tn_map_free(owner); return 1; }
    tn_arr *a = owner;
    size_t n = (size_t)a->cap * (size_t)size;
    if (n <= TN_SMALL || TN_FOREIGN(a->p)) return 0;
    tn_tmp_free(a->p, n);
    return 1;
}
static int tn_loose_drop(void *owner, int64_t size) { return tn_loose_take(owner, size) && tn_loose_free(owner, size); }
// The memory from lo up to hi is about to be given back: so is the data of the owners in it. They are still what they
// were when they were noted, as every way to give memory back comes through here or removes the entry.
TN_FAR void tn_loose_range(const char *from, const char *to) {
    uintptr_t lo = (uintptr_t)from, hi = (uintptr_t)to;
    tn_loose *got = 0;
    pthread_mutex_lock(&tn_loose_mu);
    if (tn_loose_n && lo < hi && lo <= tn_loose_hi && hi > tn_loose_lo) {
        uintptr_t page = lo >> 12, last = (hi - 1) >> 12;
        int all = last - page >= (uintptr_t)tn_loose_cap;
        for (int64_t i = 0; i < (all ? tn_loose_cap : (int64_t)(last - page) + 1); i++)
            for (tn_loose **q = all ? &tn_loose_tab[i] : tn_loose_list(page + (uintptr_t)i); *q;) {
                uintptr_t a = (uintptr_t)(*q)->owner;
                if (a >= lo && a < hi) { tn_loose *e = tn_loose_out(q); e->next = got; got = e; } else q = &(*q)->next;
            }
    }
    pthread_mutex_unlock(&tn_loose_mu);
    while (got) { tn_loose *e = got; got = e->next; tn_loose_free(e->owner, e->size); free(e); }
}
// before the current arena gives back what was made since m
TN_COLD TN_FAR void tn_loose_since(const char *m) {
    const char *to = tn_cur;
    for (tn_chunk *c = tn_now_chunk; c; c = c->before, to = c ? c->end : 0) {
        int has_m = m > (char *)c && m <= c->end;
        tn_loose_range(has_m ? m : (char *)(c + 1), to);
        if (has_m) return;
    }
}
#ifdef TN_ASAN
// The record of a large buffer must be in the region of the array or map that it leads to: else one of them is gone
// before the other. Builds with -fsanitize=address stop where this is not so (spec/memory.md).
static void tn_region_fault(const char *when) {
    fprintf(stderr, "fledge: %s, the record of a large buffer is not in the region of its array or map\n", when);
    abort();
}
static int tn_cb_holds(const char *p);
// r was just noted; with tn_use the chunks of later arenas are in s->chunk of a side arena
static void tn_record_check(const tn_bigrec *r) {
    if (!r->owner || r->size < 0) return;
    const char *p = r->owner;
    if (tn_since(p, 0)) {
        tn_side none;
        if (tn_home(p, &none) != tn_home(r, &none)) tn_region_fault("after growth");
        return;
    }
    for (tn_side *sd = tn_sides; sd; sd = sd->up)
        for (tn_chunk *c = sd->chunk; c; c = c->before)
            if (p > (char *)c && p < c->end) tn_region_fault("after growth");
    if (tn_cb_holds(p)) tn_region_fault("after growth in a callback");
}
#endif
// Objective-C objects in Fledge values (objc.id, spec/modules/objc.md): a region owns an object through a record in its
// arena, and freeing the record (the region ends, or a keep loop frees the value it replaces) releases the object.
// An autorelease pool of a region has a record too: freeing it pops the pool. The objc runtime is found by name;
// only programs that use the module `objc` make such records.
static void tn_objc_drop(tn_bigrec *r);
static void tn_handle_drop(void *h);
static void tn_drop(tn_bigrec *r) {
    if (!r->owner) return; // reserved record, allocation did not complete
    switch (r->size) {
    case TN_GONE: return;
    case TN_LOAN: {
        tn_lent *t = r->owner;
        for (tn_lent **q = &tn_loans; *q; q = &(*q)->up) if (*q == t) { *q = t->up; break; }
        tn_arena_free(&t->a);
        free(t);
        return;
    }
    case TN_OBJC: case TN_POOL: tn_objc_drop(r); return;
    case TN_HANDLE: tn_handle_drop(r->owner); return;
    }
    if (!r->size) { tn_map_free(r->owner); return; }
    if (r->size < 0) { tn_text_gone(r->owner, r); tn_tmp_free(r->owner, (size_t)-r->size); return; }
    tn_arr *a = r->owner;
    size_t n = (size_t)a->cap * (size_t)r->size;
    if (a->p && n > TN_SMALL) tn_tmp_free(a->p, n);
}
// Frees a long text that nothing can reach any more (a temporary that the compiler saw die, see fresh_text in
// cgen.rs) before its region ends. Short texts stay in their chunk.
TN void tn_drop_text(tn_str *x) {
    if (x->len < 4096) return; // small ones do not matter
    int k = 0;
    for (tn_bigrec *r = tn_bigs; r && k < 64; r = r->next, k++)
        if (r->owner == (void *)x && TN_OWN_BLOCK(r)) {
            tn_text_gone(x, r);
            tn_tmp_free(x, (size_t)-r->size);
            r->size = TN_GONE;
            r->owner = 0;
            return;
        }
}
TN void tn_drop_unless(tn_str *x, void *r) { if ((void *)x != r) tn_drop_text(x); }
// Pages of a text's block from tn_big go back to the system while the block is still in use (tn_split_drop): the
// first n bytes, then the rest from `from` on. A text holds no pointers, so its block stops being a root for
// LeakSanitizer first.
static void tn_give_head(char *p, size_t n) {
#ifdef _WIN32
    VirtualFree(p, n, MEM_DECOMMIT);
#elif defined(__wasi__)
    (void)p, (void)n;
#else
    munmap(p, n);
#endif
}
static void tn_give_rest(char *p, size_t from, size_t n) {
#if defined(_WIN32) || defined(__wasi__)
    (void)from;
    tn_unmap(p, n);
#else
    if (from < n) munmap(p + from, n - from);
#endif
}
// split(s, sep) of a long text that only this call sees, such as `split(read_file(p), "\n")` (cgen.rs): the same as
// tn_split then tn_drop_text, but the pages of s that the pieces have passed go back to the system on the way, so that
// the text and all its pieces are never in memory at once. s is only read through d and len: its first page goes too.
TN tn_arr *tn_split_drop(tn_str *s, tn_str *sep, int64_t line) {
    tn_bigrec *r = 0;
    if (s->len >= (int64_t)(4 * TN_BIG) && !tn_frozen(s)) {
        int k = 0;
        for (tn_bigrec *q = tn_bigs; q && k < 64; q = q->next, k++)
            if (q->owner == (void *)s && TN_OWN_BLOCK(q)) { r = q; break; }
    }
    if (!r) {
        tn_arr *a = tn_split(s, sep, line);
        tn_drop_text(s);
        return a;
    }
    if (sep->len == 0) tn_panic(12, line, 0, 0);
    char *base = (char *)s;
    const char *d = s->d;
    int64_t len = s->len, size = -r->size;
#if !defined(_WIN32) && !defined(__wasi__)
    TN_UNROOT(base, tn_round((size_t)size));
#endif
    size_t gone = 0, step = 4 * TN_BIG;
    tn_arr *a = tn_arr_new(0, sizeof(tn_str *), line);
    for (int64_t i = 0;;) {
        const char *p = sep->len == 1 ? memchr(d + i, sep->d[0], (size_t)(len - i)) : tn_memmem_fast(d + i, (size_t)(len - i), sep->d, (size_t)sep->len);
        int64_t k = p ? p - d : -1, e = k < 0 ? len : k;
        if (a->len == a->cap) tn_grow(a, sizeof(tn_str *));
        ((tn_str **)a->p)[a->len++] = tn_mk(d + i, e - i);
        if (k < 0) break;
        i = k + sep->len;
        size_t done = (size_t)(d + i - base) / step * step;
        if (done > gone) { tn_give_head(base + gone, done - gone); gone = done; }
    }
    tn_text_gone(s, r);
    tn_give_rest(base, gone, tn_round((size_t)size));
    tn_lim_give(size);
    r->size = TN_GONE;
    r->owner = 0;
    return a;
}
// s in these functions: 1 when keys are strings, 2 when they are u64
TN tn_map *tn_map_new(int64_t n) {
    tn_map *m = tn_alloc(sizeof(tn_map));
    memset(m, 0, sizeof *m);
    int64_t cap = TN_MAP_FIRST;
    while (cap < n) cap *= 2;
    if (n) tn_map_grow_rs(m, cap, 0, 0, 0);
    return m;
}
// address of the value, or null
TN void *tn_map_find(tn_map *m, int64_t k, int64_t s) {
    if (!m->len) return 0;
    int64_t i = tn_probe(m, k, s, tn_hash(k, s));
    return i < 0 ? 0 : &m->e[i].val;
}
TN void *tn_map_at(tn_map *m, int64_t k, int64_t s, int64_t line) {
    void *p = tn_map_find(m, k, s);
    if (__builtin_expect(!p, 0)) tn_no_key(k, s, line);
    return p;
}
// like find, but adds a missing key; the caller stores the value at once
static inline __attribute__((always_inline)) void *tn_map_put_rs(tn_map *m, int64_t k, int64_t s, tn_side *rs) {
    uint32_t h = tn_hash(k, s);
    int64_t i = -1;
    if (m->cap) {
        i = tn_probe(m, k, s, h);
        if (i >= 0) return &m->e[i].val;
    }
    if (m->n == m->cap) {
        tn_map_grow_rs(m, m->cap ? m->cap * 2 : TN_MAP_FIRST, rs, s, 0);
        i = tn_probe(m, k, s, h);
    }
    uint64_t j = (uint64_t)~i;
    if (m->pos) m->pos[j] = (uint32_t)m->n;
    m->ord[m->n++] = (uint32_t)j;
    m->len++;
    if (!k) m->zs = (uint32_t)j + 1; // s == 1 has no null key
    m->e[j].key = k;
    return &m->e[j].val;
}
TN void *tn_map_put(tn_map *m, int64_t k, int64_t s) { return tn_map_put_rs(m, k, s, 0); }
// the same for a map older than the loop round
// A new str key is kept too, see tn_keep_str.
TN tn_str *tn_keep_ks(tn_str *x, tn_side *s);
TN void *tn_map_put_in(tn_map *m, int64_t k, int64_t s, tn_side *a) {
    if (s == 1) {
        void *p = tn_map_find(m, k, s);
        if (p) return p;
        k = (int64_t)tn_keep_ks((tn_str *)k, a);
    }
    if (m->n != m->cap) return tn_map_put(m, k, s);
    a = tn_home(m, a); // m may be younger than the arena below a: its entries go where it is
    tn_use(a);
    void *p = tn_map_put(m, k, s);
    tn_unuse(a);
    return p;
}
// {} made for a map older than the round
TN tn_map *tn_map_new_in(tn_side *s) {
    tn_map *m = tn_alloc_in(s, sizeof(tn_map));
    memset(m, 0, sizeof *m);
    return m;
}
// ---- freeing replaced values in keep loops (spec/memory.md, "Replaced values"; src/own.rs) ----
// A store into older data that replaces a value calls tn_drop_in with the shape of the old value (own::shape). It
// only notes the value: this round may still read it, and store into it. At the start of the next round, when nothing
// refers to it any more, what this run of the loop made in the arena below its side arena (tn_young_in) is freed with
// the parts that the value has then: its blocks are reused by allocations in that arena of the same size (tn_alloc_in,
// tn_data), large array and map data is freed and its record taken out of the list. When the loop ends before that,
// the value stays in its region.
// whether p was made in the arena below s since the loop began; s is the current side arena
static int tn_young_in(const void *p, tn_side *s) {
    for (tn_chunk *c = s->chunk; c; c = c->before) {
        int in = (const char *)p > (const char *)c && (const char *)p < c->end;
        if (c == s->chunk0) return in && (const char *)p >= s->cur0;
        if (in) return 1;
    }
    return 0;
}
// the same since the loop began that has s, also while s is lent to a loop of a function it called (tn_side_enter_ks)
static int tn_young_own(const void *p, tn_side *s) {
    if (!s->by) return tn_young_in(p, s);
    tn_side own = { .chunk = s->chunk, .cur0 = s->cur1, .chunk0 = s->chunk1 };
    return tn_young_in(p, &own);
}
// Notes p for the start of the next round: a block of 4 * what bytes, or with bit 0 of `what` set a value whose shape
// is at what - 1 (shapes are static int32_t data, so bit 0 of their address is free)
#define TN_NOTE_VALUE 1
static void tn_note(tn_side *s, void *p, intptr_t what) {
    if (!s->f) return;
    if (s->f == TN_FREES_ON) {
        tn_frees *f = tn_fspare;
        if (f) tn_fspare = f->next;
        else if (!(f = calloc(1, sizeof(tn_frees)))) return;
        s->f = f;
    }
    tn_frees *f = s->f;
    if (f->np + 2 > f->pcap) {
        int64_t cap = f->pcap ? f->pcap * 2 : 64;
        void **v = realloc(f->pend, (size_t)cap * sizeof(void *));
        if (!v) return; // the block stays unused
        f->pend = v; f->pcap = cap;
    }
    f->pend[f->np++] = p;
    f->pend[f->np++] = (void *)what;
    s->np = 1;
    if (s->by) s->by->np = 1; // the loop that has s looks only at its own
}
// a block of n bytes that is free from the next round on
static void tn_pend(tn_side *s, void *p, int64_t n) {
    n = (n + 7) & ~(int64_t)7;
    if (n >= 8 && n <= TN_SMALL) tn_note(s, p, (intptr_t)(n >> 3) << 1);
}
static void tn_drop_v(tn_side *s, void *p, const int32_t *d, int32_t i, int depth);
static void *tn_reuse(tn_side *s, int64_t n) {
    if (s->f <= TN_FREES_ON || n > TN_SMALL) return 0;
    tn_fstack *l = &s->f->free[n >> 3];
    if (!l->n) return 0;
    void *p = l->v[--l->n];
    TN_UNPOISON(p, n);
    return p;
}
TN_COLD TN_FAR void tn_side_round_slow(tn_side *s);
TN_INLINE void tn_side_round(tn_side *s) { if (__builtin_expect(s->np != 0, 0)) tn_side_round_slow(s); }
// tn_side_enter for a loop whose stores free what they replace
TN void tn_side_enter_f(tn_side *s) { tn_side_enter(s); s->f = TN_FREES_ON; }
// the same in a function that got ks (or 0) from its caller, for a loop that stores into ks too
// (a loop of the caller that calls such a function frees nothing itself yet; as soon as one does, what waits in f1 and the
// marks cur1, chunk1 are its own, and putting them back matters)
TN void tn_side_enter_ks(tn_side *s, tn_side *ks) {
    tn_side_enter_f(s);
    if (!ks) return;
    TN_LENT(ks, "at the start of a loop");
    ks->cur1 = ks->cur0; ks->chunk1 = ks->chunk0; ks->f1 = ks->f; ks->np1 = ks->np;
    ks->cur0 = ks->cur; ks->chunk0 = ks->chunk; ks->f = TN_FREES_ON; ks->np = 0; ks->by = s;
    s->over = ks;
}
// a block of 8 * k bytes is free now
static inline __attribute__((always_inline)) void tn_freed(tn_frees *f, void *p, int64_t k) {
    tn_fstack *l = &f->free[k];
    if (l->n == l->cap) {
        int32_t cap = l->cap ? l->cap * 2 : 16;
        void **v = realloc(l->v, (size_t)cap * sizeof(void *));
        if (!v) return;
        l->v = v; l->cap = cap;
    }
    if (!f->listed[k]) { f->listed[k] = 1; f->used[f->nused++] = (int16_t)k; }
    l->v[l->n++] = p;
    TN_POISON(p, k << 3); // values of this round may read it until now
}
// at the start of each round: what earlier rounds freed can be used again
TN_COLD TN_FAR void tn_side_round_slow(tn_side *s) {
    tn_frees *f = s->f;
    if (s->over && s->over->np) tn_side_round_slow(s->over);
    s->np = 0;
    if (f <= TN_FREES_ON || !f->np) return;
    for (int64_t i = 0; i < f->np; i += 2) { // a value appends its blocks
        intptr_t what = (intptr_t)f->pend[i + 1];
        if (what & TN_NOTE_VALUE) tn_drop_v(s, f->pend[i], (const int32_t *)(what - TN_NOTE_VALUE), 1, 0);
        else tn_freed(f, f->pend[i], what >> 1);
    }
    f->np = 0; s->np = 0;
}
// takes the record of the large data of an array or map made by this run out of the list and frees the data
static int tn_unbig(tn_side *s, void *owner) {
    for (tn_bigrec **q = &s->bigs; *q && tn_young_in(*q, s); q = &(*q)->next) {
        tn_bigrec *r = *q;
        if (r->owner != owner || r->size < 0 || r->size == TN_LOAN) continue;
        *q = r->next;
        tn_drop(r);
        tn_pend(s, r, sizeof *r);
        return 1;
    }
    return 0;
}
// frees p, a value of shape d[i] (own::shape), with its parts, when this run of the loop made it
static void tn_objc_unrec(tn_side *s, void *o);
static void tn_handle_unrec(tn_side *s, void *h);
static void tn_drop_v(tn_side *s, void *p, const int32_t *d, int32_t i, int depth) {
    if (i && p && d[i] == 7) { tn_objc_unrec(s, p); return; } // an objc.id: its record, not the object, is young
    if (i && p && d[i] == 8) { tn_handle_unrec(s, p); return; } // the same for a task, channel, mutex...
    if (!i || !p || depth > 10000 || !tn_young_in(p, s)) return;
    switch (d[i]) {
    case 1: tn_pend(s, p, 4 + ((tn_str *)p)->len); return;
    case 2: {
        tn_arr *a = p;
        int64_t size = d[i + 1], b = (int64_t)a->cap * size;
        if (d[i + 2]) for (int32_t j = 0; j < a->len; j++) tn_drop_v(s, ((void **)a->p)[j], d, d[i + 2], depth + 1);
        if (b <= TN_SMALL && __builtin_expect(__atomic_load_n(&tn_loose_n, __ATOMIC_RELAXED) != 0, 0)) tn_loose_forget(a);
        // one block, or two that lie side by side (tn_arr_new_in): freed as two. In wasm32 the header has 12 bytes, so that
        // only the items of one block begin right after it, and not at a multiple of 8
        if (sizeof(tn_arr) % 8 && a->p == (void *)(a + 1)) { tn_pend(s, a, (int64_t)sizeof(tn_arr) + b); return; }
        if (b > TN_SMALL && !tn_unbig(s, a) && !tn_loose_drop(a, size)) return;
        if (a->p && b > 0 && b <= TN_SMALL && (a->p == (void *)(a + 1) || tn_young_in(a->p, s))) tn_freed(s->f, a->p, (b + 7) >> 3);
        tn_freed(s->f, a, (int64_t)(sizeof(tn_arr) + 7) >> 3);
        return;
    }
    case 3: {
        for (int32_t j = 0; j < d[i + 2]; j++) {
            const int32_t *f = d + i + 3 + 2 * j;
            tn_drop_v(s, *(void **)((char *)p + f[0]), d, f[1], depth + 1);
        }
        tn_pend(s, p, d[i + 1]);
        return;
    }
    case 4: {
        tn_map *m = p;
        int64_t box = d[i + 3];
        for (int64_t j = 0; j < m->n; j++) {
            tn_ent *x = tn_map_nth(m, j);
            if (!x) continue;
            if (d[i + 1]) tn_drop_v(s, (void *)x->key, (const int32_t[]){ 0, 1 }, 1, depth + 1);
            void *v = (void *)x->val;
            if (box) { if (tn_young_in(v, s)) tn_pend(s, v, box); }
            else tn_drop_v(s, v, d, d[i + 2], depth + 1);
        }
        if (m->cap) {
            tn_ent *e = m->e;
            int64_t b = (int64_t)tn_map_bytes(m->cap);
            if (!tn_unbig(s, m) && !tn_loose_drop(m, 0)) return;
            if (b <= TN_SMALL && tn_young_in(e, s)) tn_pend(s, e, b);
        } else if (__atomic_load_n(&tn_loose_n, __ATOMIC_RELAXED)) tn_loose_forget(m);
        tn_pend(s, m, sizeof(tn_map));
        return;
    }
    case 5: {
        int32_t tag = *(int32_t *)p;
        if (tag < 0 || tag >= d[i + 1]) return;
        const int32_t *v = d + d[i + 2 + tag];
        for (int32_t j = 0; j < v[1]; j++) tn_drop_v(s, *(void **)((char *)p + v[2 + 2 * j]), d, v[3 + 2 * j], depth + 1);
        tn_pend(s, p, v[0]);
        return;
    }
    case 6: tn_pend(s, p, d[i + 1]); return;
    }
}
// ---- delete x (spec/delete.md, src/delete.rs) ----
// Only programs with a `delete` call these. A struct of a type that the program deletes has a tn_hd behind its fields
// (`off` bytes from its start). Its tag and self are the box of a `T?` that holds the struct. The place of a deleted
// struct is used again only for a struct of the same type (`kind`), so whoever still has the old address finds a
// deleted struct or another one of its type, and never anything else.
// The places are listed by region, as they end with it: `v[0]` is the whole arena, the others are the loops and
// functions that free what they made (tn_del_in after their tn_mark, tn_del_round after each tn_release, tn_del_out at
// the end). A struct made in a region takes only places of that region: one from outside would be lost when the round
// ends, and with it the memory that delete gave back.
// mark: TN_DELETED when it was deleted; else the lists it belongs to (tn_dels.id) and the number of the region it was made in,
// so that tn_del need not look for its chunk. Only a hint: what it says is right while `self` is its address, or the
// place is lost until a round ends.
// Its tag and self stand where the box of any `T?` has them, 16 bytes in all.
#if UINTPTR_MAX > UINT32_MAX
typedef struct { int32_t tag; uint32_t mark; void *self; } tn_hd;
#else // wasm32
typedef struct { _Alignas(8) int32_t tag; void *self; uint32_t mark; } tn_hd;
#endif
_Static_assert(sizeof(tn_hd) == 16, "delete::MARK");
#define TN_DELETED 0x80000000u
#define TN_DEL_REGIONS 4095u // the last number stands for it and all above
typedef struct { void **v; int64_t first, n, cap; void *top; } tn_dlist; // v[first..n]; top: see tn_del_all
// kind: deleted structs, and the headers of deleted arrays and maps, by type; block: the small data of deleted arrays and maps, by size
typedef struct { char *mark; tn_chunk *chunk; tn_side *side; const char *frame; tn_dlist *kind, *block; int32_t nkinds, nblocks, used; } tn_dregion;
typedef struct tn_dels { tn_dregion *v; int64_t n, cap; uint32_t id; } tn_dels; // id: in the bits of tn_hd.mark between the two
TN_VAR uint32_t tn_dels_id;
#define TN_HD(p, off) ((tn_hd *)((char *)(p) + (off)))
// how many deleted structs of a type wait before the oldest is used again: `run` and `test` set it, so that a use after
// delete meets a deleted struct and not a new one; 0 in release builds, which take the newest
TN_VAR int64_t tn_del_wait;
TN void tn_del_delay(int64_t n) { tn_del_wait = n; }
static void tn_dregion_clear(tn_dregion *r) {
    if (!r->used) return;
    for (int32_t k = 0; k < r->nkinds; k++) { r->kind[k].first = r->kind[k].n = 0; r->kind[k].top = 0; }
    for (int32_t k = 0; k < r->nblocks; k++) r->block[k].n = 0;
    r->used = 0;
}
static void tn_dels_free(tn_dels *d) {
    for (int64_t i = 0; i < d->cap; i++) {
        for (int32_t k = 0; k < d->v[i].nkinds; k++) free(d->v[i].kind[k].v);
        for (int32_t k = 0; k < d->v[i].nblocks; k++) free(d->v[i].block[k].v);
        free(d->v[i].kind);
        free(d->v[i].block);
    }
    free(d->v);
    free(d);
}
static tn_dels *tn_dels_now(void) {
    tn_dels *d = tn_ar.dels;
    if (TN_LIKELY(d != 0)) return d;
    if (!(d = calloc(1, sizeof *d)) || !(d->v = calloc(8, sizeof *d->v))) tn_panic(10, 0, 0, 0);
    d->cap = 8; d->n = 1;
    // no number is given twice: 0, for those after the last one, means that tn_del always looks for the chunk
    uint32_t id = __atomic_load_n(&tn_dels_id, __ATOMIC_RELAXED);
    while (id < TN_DELETED - (TN_DEL_REGIONS + 1) && !__atomic_compare_exchange_n(&tn_dels_id, &id, id + TN_DEL_REGIONS + 1, 1, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) {}
    d->id = id < TN_DELETED - (TN_DEL_REGIONS + 1) ? id + TN_DEL_REGIONS + 1 : 0;
    return tn_ar.dels = d;
}
// after tn_mark: a region begins; gives its number for the functions below
TN int64_t tn_del_in(void) {
    tn_dels *d = tn_dels_now();
    if (d->n == d->cap) {
        tn_dregion *v = realloc(d->v, (size_t)d->cap * 2 * sizeof *v);
        if (!v) tn_panic(10, 0, 0, 0);
        memset(v + d->cap, 0, (size_t)d->cap * sizeof *v);
        d->v = v; d->cap *= 2;
    }
    tn_dregion *r = &d->v[d->n];
    r->mark = tn_cur; r->chunk = tn_now_chunk; r->side = tn_sides; r->frame = __builtin_frame_address(0);
    return d->n++;
}
// region i and those in it end: their places are gone
TN void tn_del_out(int64_t i) {
    tn_dels *d = tn_ar.dels;
    while (d->n > i) tn_dregion_clear(&d->v[--d->n]);
}
// how many regions there are, for tn_del_out
TN int64_t tn_del_depth(void) { return tn_dels_now()->n; }
TN void tn_del_round(int64_t i) { tn_del_out(i); tn_ar.dels->n = i + 1; }
// The same for memory that the runtime itself frees, for programs with and without `delete`: gives -1 without, and
// then all lists end that came since.
TN int64_t tn_del_open(void) { return tn_ar.dels ? tn_del_in() : -1; }
TN void tn_del_close(int64_t i) {
    if (!tn_ar.dels) return;
    tn_del_out(i < 0 ? 0 : i);
    if (i < 0) tn_ar.dels->n = 1;
}
// after an error that was caught: the regions of the functions it left (their frames lie below)
static void tn_dels_back(const char *frame) {
    tn_dels *d = tn_ar.dels;
    while (d->n > 1 && d->v[d->n - 1].frame < frame) tn_dregion_clear(&d->v[--d->n]);
}
// the region that p is in, or null: not in this arena
static tn_dregion *tn_del_region(const void *p) {
    tn_dels *d = tn_dels_now();
    int64_t i = d->n - 1;
    for (tn_chunk *c = tn_now_chunk; c; c = c->before) {
        int in = (const char *)p > (const char *)c && (const char *)p < c->end;
        for (; i > 0 && d->v[i].chunk == c; i--) if (in && (const char *)p >= d->v[i].mark) return &d->v[i];
        if (in) return &d->v[i];
    }
    return 0;
}
TN_COLD TN_FAR __attribute__((noreturn)) void tn_deleted(int64_t line) { tn_panic(35, line, 0, 0); }
// each use of a struct of such a type
TN_INLINE void *tn_live(void *p, int64_t off, int64_t line) {
    if (__builtin_expect((int32_t)TN_HD(p, off)->mark < 0, 0)) tn_deleted(line);
    return p;
}
TN void *tn_live_f(void *p, int64_t off, int64_t line) { return tn_live(p, off, line); }
// `some(p)`: the box behind the fields. A copy of a struct (for another thread, or moved by a loop) has the box of
// the original there, so it gets one of its own.
TN void *tn_some(tn_side *s, void *p, int64_t off) {
    tn_hd *h = TN_HD(p, off);
    if (TN_LIKELY(h->self == p)) return h;
    struct { int32_t tag; void *f0; } *b = tn_alloc_in(s, sizeof *b);
    b->tag = 0; b->f0 = p;
    return b;
}
// the number of the region that is current in the arena of s (null: the current one), or -1
static int64_t tn_del_at(const tn_dels *d, const tn_side *s) {
    int64_t i = d->n - 1;
    if (s) { // the region around the loop of s
        while (i >= 0 && d->v[i].side != s) i--;
        while (i >= 0 && d->v[i].side == s) i--;
    }
    return i;
}
// a place of this kind in region i, or null
static void *tn_del_place(tn_dels *d, int64_t i, int64_t kind) {
    if (i < 0 || kind >= d->v[i].nkinds) return 0;
    tn_dlist *l = &d->v[i].kind[kind];
    if (l->n - l->first <= tn_del_wait) return 0;
    return tn_del_wait ? l->v[l->first++] : l->v[--l->n];
}
// a new struct of `off` bytes and its tn_hd, in the arena of s (null: the current one)
TN void *tn_del_new(tn_side *s, int64_t off, int64_t kind) {
    tn_dels *d = tn_dels_now();
    int64_t i = tn_del_at(d, s);
    void *p = i >= 0 && kind < d->v[i].nkinds ? d->v[i].kind[kind].top : 0;
    if (p) d->v[i].kind[kind].top = TN_HD(p, off)->self;
    else p = tn_del_place(d, i, kind);
    if (p) TN_UNPOISON(p, off);
    else p = s ? tn_alloc_in(s, off + (int64_t)sizeof(tn_hd)) : tn_alloc(off + (int64_t)sizeof(tn_hd));
    tn_hd *h = TN_HD(p, off);
    h->tag = 0; h->self = p;
    h->mark = d->id | (i >= 0 && i < TN_DEL_REGIONS ? (uint32_t)i : TN_DEL_REGIONS);
    return p;
}
// adds p to list k of the n lists at *v
static void tn_dlist_add(tn_dlist **v, int32_t *n, int64_t k, void *p) {
    if (k >= *n) {
        tn_dlist *q = realloc(*v, (size_t)(k + 1) * sizeof *q);
        if (!q) return; // the place stays unused
        memset(q + *n, 0, (size_t)(k + 1 - *n) * sizeof *q);
        *v = q; *n = (int32_t)k + 1;
    }
    tn_dlist *l = &(*v)[k];
    if (l->n == l->cap && l->first > l->n / 2) {
        memmove(l->v, l->v + l->first, (size_t)(l->n - l->first) * sizeof(void *));
        l->n -= l->first; l->first = 0;
    } else if (l->n == l->cap) {
        int64_t cap = l->cap ? l->cap * 2 : 16;
        void **q = realloc(l->v, (size_t)cap * sizeof(void *));
        if (!q) return;
        l->v = q; l->cap = cap;
    }
    l->v[l->n++] = p;
}
static void tn_del_list(tn_dregion *r, void *p, int64_t kind) {
    tn_dlist_add(&r->kind, &r->nkinds, kind, p);
    r->used = 1;
}
// delete p, a struct with its tn_hd at `off`
TN void tn_del(void *p, int64_t off, int64_t kind, int64_t line) {
    tn_hd *h = TN_HD(p, off);
    if (h->mark & TN_DELETED) tn_panic(35, line, 1, 0);
    tn_dels *d = tn_dels_now();
    int64_t i = h->mark & TN_DEL_REGIONS;
    tn_dregion *r = d->id && h->self == p && (h->mark & ~TN_DEL_REGIONS) == d->id && i < TN_DEL_REGIONS && i < d->n ? &d->v[i] : tn_del_region(p);
    if (!r) {
        int lent = 0; // made by a part of `parallel` that ended: it stays with its loan, and only gets the mark
        for (tn_lent *l = tn_loans; l && !lent; l = l->up) lent = tn_arena_has(&l->a, p);
        if (!lent) tn_panic(35, line, 2, 0);
    }
    h->mark = TN_DELETED;
    if (!r) return;
    tn_del_list(r, p, kind);
    TN_POISON(p, off); // the tn_hd stays readable
}
// the same for a `T?`: nothing for none
TN void tn_del_opt(void *b, int64_t off, int64_t kind, int64_t line) {
    if (*(int32_t *)b) return; // the box of `none` is aligned as an int32_t
    struct { int32_t tag; void *f0; } *o = b;
    tn_del(o->f0, off, kind, line);
}
// `delete xs` of an array or a map gives its data back and leaves it empty, with TN_DEAD for its data: an old reference
// finds nothing in it, and to add something stops with FDG1035. The header is used again for an array or map of the same
// type only (`kind`), like the place of a struct. Nobody reaches small data (in the chunks) but through the header, so
// it serves any later array or map in its region that needs as many bytes (tn_del_grow, tn_del_map_grow).
// The side arena s of a tn_use(s) that is not over yet, or null. While the arena below a keep loop is current, the
// regions cannot be told from the chunks.
static tn_side *tn_used(void) {
    if (!tn_sides || tn_since(tn_sides->bottom + 1, 0)) return 0;
    for (tn_side *s = tn_sides; s; s = s->up)
        for (tn_chunk *c = s->chunk; c; c = c->before) if (c == tn_sides->bottom) return s;
    return 0;
}
// n bytes that were given back in region r, or null
static void *tn_del_block(tn_dregion *r, int64_t n) {
    int64_t k = (n + 7) / 8;
    if (!r || k >= r->nblocks || !r->block[k].n) return 0;
    void *p = r->block[k].v[--r->block[k].n];
    TN_UNPOISON(p, k * 8);
    return p;
}
static void tn_del_back(void *p, int64_t n) {
    int64_t k = (n + 7) / 8;
    if (!k || ((uintptr_t)p & 7)) return; // (in wasm32 the items of a small array begin 12 bytes after its start)
    tn_dregion *r = tn_del_region(p);
    if (!r) return;
    tn_dlist_add(&r->block, &r->nblocks, k, p);
    r->used = 1;
    TN_POISON(p, k * 8);
}
static int tn_del_grow(tn_arr *a, int64_t size) {
    if (a->p == TN_DEAD) tn_panic(35, 0, 0, 0);
    int64_t old = a->cap * size, n = old ? old * 2 : 4 * size;
    void *p = a->p;
    if (old > TN_SMALL || (old && (TN_FOREIGN(p) || tn_frozen(p))) || tn_outside(a)) return 0;
    tn_side *used = tn_used(), *s;
    if (used) tn_unuse(used);
    s = tn_home(a, 0);
    if (n > TN_SMALL) { tn_use(s); tn_grow_rs(a, size, s && s->f > TN_FREES_ON ? s : 0); tn_unuse(s); }
    else {
        void *q = tn_del_block(tn_del_region(a), n);
        if (!q) q = tn_alloc_in(s, n);
        if (old) memcpy(q, p, (size_t)old);
        a->p = q; a->cap = (int32_t)(n / size);
    }
    if (old) tn_del_back(p, old);
    if (used) tn_use(used);
    return 1;
}
static int tn_del_map_grow(void *p, int64_t kind) {
    tn_map *m = p;
    if (m->e == TN_DEAD) tn_panic(35, 0, 0, 0);
    int64_t cap = m->cap ? m->cap * 2 : TN_MAP_FIRST, old = m->cap ? (int64_t)tn_map_bytes(m->cap) : 0;
    void *e = m->e, *q = 0;
    if (old > TN_SMALL || (old && tn_frozen(e)) || m->n - m->len > m->n / 4 || tn_outside(m)) return 0;
    tn_side *used = tn_used(), *s;
    if (used) tn_unuse(used);
    s = tn_home(m, 0);
    if ((int64_t)tn_map_bytes(cap) <= TN_SMALL) q = tn_del_block(tn_del_region(m), (int64_t)tn_map_bytes(cap));
    tn_use(s);
    tn_map_grow_rs(m, cap, s && s->f > TN_FREES_ON ? s : 0, kind, q ? q : TN_NO_ROOM);
    tn_unuse(s);
    if (old) tn_del_back(e, old);
    if (used) tn_use(used);
    return 1;
}
static void tn_del_grow_on(void) {
    if (__atomic_load_n(&tn_del_grows.map, __ATOMIC_RELAXED)) return;
    __atomic_store_n(&tn_del_grows.arr, tn_del_grow, __ATOMIC_RELEASE);
    __atomic_store_n(&tn_del_grows.map, tn_del_map_grow, __ATOMIC_RELEASE);
}
// the region of the array or map p that is deleted; null: made by a part of `parallel` that ended
static tn_dregion *tn_del_check(void *p, int dead, int64_t line) {
    if (dead) tn_panic(35, line, 1, 0);
    tn_dregion *r = tn_del_region(p);
    if (r) return r;
    for (tn_lent *l = tn_loans; l; l = l->up) if (tn_arena_has(&l->a, p)) return 0;
    tn_panic(35, line, 2, 0);
}
// before something is added to an array or map of a type that the program deletes: growth stops too, but knows no line
TN void tn_del_alive(void *x, int64_t map, int64_t line) {
    if ((map ? (void *)((tn_map *)x)->e : ((tn_arr *)x)->p) == TN_DEAD) tn_deleted(line);
}
TN_FAR void tn_del_arr(tn_arr *a, int64_t size, int64_t kind, int64_t line) {
    tn_dregion *r = tn_del_check(a, a->p == TN_DEAD, line);
    int64_t n = a->cap * size;
    void *p = a->p;
    if (n && tn_frozen(p)) tn_frozen_fault();
    tn_del_grow_on();
    a->len = a->cap = 0; a->p = TN_DEAD;
    if (n && TN_FOREIGN(p)) return;
    if (n > TN_SMALL) { tn_tmp_free(p, (size_t)n); return; } // its record still leads here, so the header is not used again
    if (n && r) tn_del_back(p, n);
    if (r) tn_del_list(r, a, kind);
}
// A map has a record from its first entry on, for its whole region (see tn_map_grow_rs): zs keeps that for the next map
// in this place. box: the size of the values, when each is in a box of its own (a value struct), else 0.
TN_FAR void tn_del_map(tn_map *m, int64_t box, int64_t kind, int64_t line) {
    tn_dregion *r = tn_del_check(m, m->e == TN_DEAD, line);
    int64_t n = m->cap ? (int64_t)tn_map_bytes(m->cap) : 0;
    void *e = m->e;
    if (n && tn_frozen(e)) tn_frozen_fault();
    tn_del_grow_on();
    if (box && r) for (int64_t j = 0; j < m->n; j++) {
        tn_ent *x = tn_map_nth(m, j);
        if (!x) continue;
        tn_dlist_add(&r->block, &r->nblocks, (box + 7) / 8, (void *)(intptr_t)x->val); // as old as the map or older
        r->used = 1;
        TN_POISON((void *)(intptr_t)x->val, box);
    }
    tn_map_free(m);
    m->zs = n || e == TN_RECORDED;
    m->e = TN_DEAD;
    if (!r) return;
    if (n && n <= TN_SMALL) tn_del_back(e, n);
    tn_del_list(r, m, kind);
}
// a box for a value of such a map, in the arena of s (null: the current one)
TN void *tn_del_box(tn_side *s, int64_t n) {
    tn_dels *d = tn_dels_now();
    int64_t i = tn_del_at(d, s);
    void *p = tn_del_block(i < 0 ? 0 : &d->v[i], n);
    return p ? p : tn_alloc_in(s, n);
}
// a copy of such a map gets boxes of its own
TN tn_map *tn_del_boxes(tn_map *m, int64_t box) {
    for (int64_t j = 0; j < m->n; j++) {
        tn_ent *x = tn_map_nth(m, j);
        if (x) x->val = (int64_t)(intptr_t)memcpy(tn_del_box(0, box), (void *)(intptr_t)x->val, (size_t)box);
    }
    return m;
}
// a new array or map of a type that the program deletes, in the arena of s (null: the current one)
TN_FAR tn_arr *tn_del_arr_new(tn_side *s, int64_t n, int64_t size, int64_t kind, int64_t line) {
    int64_t b = n * size;
    if (n < 0 || n > INT32_MAX || b > TN_SMALL) return tn_arr_new_in(s, n, size, line);
    tn_dels *d = tn_dels_now();
    int64_t i = tn_del_at(d, s);
    tn_arr *a = tn_del_place(d, i, kind);
    if (!a) a = tn_alloc_in(s, sizeof *a);
    a->len = a->cap = (int32_t)n;
    a->p = 0;
    if (b && !(a->p = tn_del_block(i < 0 ? 0 : &d->v[i], b))) a->p = tn_alloc_in(s, b);
    return a;
}
TN_FAR tn_map *tn_del_map_new(tn_side *s, int64_t n, int64_t kind) {
    tn_dels *d = tn_dels_now();
    tn_map *m = tn_del_place(d, tn_del_at(d, s), kind);
    int recorded = m && m->zs;
    if (!m) m = tn_alloc_in(s, sizeof *m);
    memset(m, 0, sizeof *m);
    if (recorded) m->e = TN_RECORDED;
    if (n) {
        int64_t cap = TN_MAP_FIRST;
        while (cap < n) cap *= 2;
        tn_use(s); tn_map_grow_rs(m, cap, 0, 0, TN_NO_ROOM); tn_unuse(s);
    }
    return m;
}
// The drops that src/linear.rs puts in: frees x (`opt`: it is a T?) and all that its fields lead to, but not what the
// fields in the bit mask `cut` do. D has a table per struct, see `shape` there. No recursion: the structs that wait are a
// list through their tn_hd, where the mark has the region meanwhile (TN_DEL_REGIONS: to be looked for). A struct that is
// not in this arena only gets the mark. In release builds the free places are a list through their tn_hd too (`top`):
// nobody has their address any more, that is what the analysis proves.
static uint32_t tn_del_gone(tn_dels *d, tn_hd *h, void *p, int64_t line) {
    uint32_t m = h->mark;
    if (__builtin_expect((m & TN_DELETED) != 0, 0)) tn_panic(35, line, 1, 0);
    int64_t i = m & TN_DEL_REGIONS;
    return TN_DELETED | (d->id && h->self == p && (m & ~TN_DEL_REGIONS) == d->id && i < d->n ? (uint32_t)i : TN_DEL_REGIONS);
}
TN void tn_del_all(void *x, int64_t opt, int64_t cut, const int32_t *D, int64_t line) {
    typedef struct { int32_t tag; void *f0; } box;
    if (opt) { // the tag alone first: the box of `none` is aligned as an int32_t
        if (*(int32_t *)x) return;
        x = ((box *)x)->f0;
    }
    tn_dels *g = tn_dels_now();
    tn_hd *h = TN_HD(x, D[1]);
    h->mark = tn_del_gone(g, h, x, line); h->tag = 0; h->self = 0;
    void *first = x; // the list, and the table of its first struct; those of the others are in the tn_hd before them
    int32_t t = 0;
    while (first) {
        char *p = first;
        const int32_t *d = D + t;
        h = TN_HD(p, d[1]);
        first = h->self; t = h->tag;
        for (int32_t j = 0; j < d[2]; j++) {
            const int32_t *f = d + 3 + 4 * j;
            if (p == (char *)x && (cut >> f[1] & 1)) continue;
            void *c = *(void **)(p + f[0]);
            if (f[2]) {
                if (*(int32_t *)c) continue;
                c = ((box *)c)->f0;
            }
            tn_hd *k = TN_HD(c, D[f[3] + 1]);
            k->mark = tn_del_gone(g, k, c, line); k->self = first; k->tag = t;
            first = c; t = f[3];
        }
        int64_t i = h->mark & TN_DEL_REGIONS;
        tn_dregion *r = i < TN_DEL_REGIONS ? &g->v[i] : tn_del_region(p);
        h->mark = TN_DELETED; h->tag = 0; h->self = p;
        if (!r) continue;
        if (!tn_del_wait && d[0] < r->nkinds) {
            h->self = r->kind[d[0]].top; r->kind[d[0]].top = p; r->used = 1;
        } else {
            tn_del_list(r, p, d[0]); // also makes room for this kind
        }
        TN_POISON(p, d[1]);
    }
}
// The same in release builds for one struct (not a T?) of which nothing else goes: `cut` has all its fields that D has
TN_INLINE void tn_own_del(void *p, int64_t off, int64_t kind, int64_t cut, const int32_t *D, int64_t line) {
    tn_arena_state *a = &tn_ar;
    tn_dels *d = a->dels;
    tn_hd *h = TN_HD(p, off);
    int64_t i = h->mark & TN_DEL_REGIONS;
    if (TN_LIKELY(d != 0 && d->id && (h->mark & ~TN_DEL_REGIONS) == d->id && h->self == p && i < TN_DEL_REGIONS && i < d->n && kind < d->v[i].nkinds)) {
        tn_dregion *r = &d->v[i];
        h->mark = TN_DELETED;
        h->self = r->kind[kind].top; r->kind[kind].top = p; r->used = 1;
        TN_POISON(p, off);
    } else {
        tn_del_all(p, 0, cut, D, line);
    }
}
// tn_del_new for such a struct in release builds
TN_INLINE void *tn_own_new(tn_side *s, int64_t off, int64_t kind) {
    tn_dels *d = tn_ar.dels;
    if (TN_LIKELY(d != 0) && !s) {
        int64_t i = d->n - 1;
        tn_dregion *r = &d->v[i];
        void *p = kind < r->nkinds ? r->kind[kind].top : 0;
        if (TN_LIKELY(p != 0)) {
            tn_hd *h = TN_HD(p, off);
            r->kind[kind].top = h->self;
            h->tag = 0; h->self = p; h->mark = d->id | (i < TN_DEL_REGIONS ? (uint32_t)i : TN_DEL_REGIONS);
            TN_UNPOISON(p, off);
            return p;
        }
    }
    return tn_del_new(s, off, kind);
}
// ---- objc.id (see TN_OBJC) ----
#if defined(__APPLE__)
#include <dlfcn.h>
typedef struct { void *(*retain)(void *); void (*release)(void *); void *(*autorelease)(void *); void *(*push)(void); void (*pop)(void *); } tn_objc_rt;
TN_VAR tn_objc_rt tn_objc;
static void tn_objc_find(void) {
    if (__atomic_load_n(&tn_objc.pop, __ATOMIC_ACQUIRE)) return;
    tn_objc.retain = (void *(*)(void *))dlsym(RTLD_DEFAULT, "objc_retain");
    tn_objc.release = (void (*)(void *))dlsym(RTLD_DEFAULT, "objc_release");
    tn_objc.autorelease = (void *(*)(void *))dlsym(RTLD_DEFAULT, "objc_autorelease");
    tn_objc.push = (void *(*)(void))dlsym(RTLD_DEFAULT, "objc_autoreleasePoolPush");
    void (*pop)(void *) = (void (*)(void *))dlsym(RTLD_DEFAULT, "objc_autoreleasePoolPop");
    if (!tn_objc.retain || !tn_objc.release || !tn_objc.autorelease || !tn_objc.push || !pop) { fprintf(stderr, "fledge: the Objective-C runtime (libobjc) is not loaded\n"); abort(); }
    __atomic_store_n(&tn_objc.pop, pop, __ATOMIC_RELEASE);
}
// The autorelease pools that this thread pushed through Fledge, oldest first: popping one pops those above it too,
// so their records must not pop them again (a pool pushed by others, such as the run loop, is not listed).
TN_TLS(void **, tn_pools, )
#define tn_pools TN_TL(tn_pools)
TN_TLS(int64_t, tn_npools, )
#define tn_npools TN_TL(tn_npools)
TN_TLS(int64_t, tn_cpools, )
#define tn_cpools TN_TL(tn_cpools)
static void tn_objc_listed(void *t) {
    if (tn_npools == tn_cpools) {
        int64_t cap = tn_cpools ? tn_cpools * 2 : 16;
        void **v = realloc(tn_pools, (size_t)cap * sizeof(void *));
        if (!v) tn_panic(10, 0, 0, 0);
        tn_pools = v; tn_cpools = cap;
    }
    tn_pools[tn_npools++] = t;
}
// a new pool, listed
TN void *tn_objc_push(void) {
    tn_objc_find();
    void *t = tn_objc.push();
    tn_objc_listed(t);
    return t;
}
// pops pool t and every pool above it; a pool that a pop below it took already is not popped again
TN void tn_objc_pop(void *t) {
    for (int64_t i = tn_npools - 1; i >= 0; i--) {
        if (tn_pools[i] != t) continue;
        tn_npools = i;
        tn_objc.pop(t);
        return;
    }
}
// o, owned by the current region: own is 1 when the caller gives its reference (+1, alloc/new/copy), else the
// region takes one of its own
TN void *tn_objc_take(void *o, int64_t own) {
    if (!o) return o;
    tn_objc_find();
    if (!own) o = tn_objc.retain(o);
    tn_own_big(o, TN_OBJC);
    return o;
}
// the result of a callback while its region ends, see tn_cb_leave
static void *tn_objc_hold(void *o) { tn_objc_find(); return o ? tn_objc.retain(o) : o; }
static void tn_objc_unhold(void *o) { if (o) tn_objc.autorelease(o); }
static void tn_objc_drop_one(void *o) { tn_objc.release(o); }
// an autorelease pool that the current region pops when it ends (a function or a loop round that uses objc)
TN void tn_objc_pool(void) { tn_own_big(tn_objc_push(), TN_POOL); }
// the autorelease pool of a loop that takes objects (spec/modules/objc.md): pushed before the loop, in the region around
// it, which pops it when it ends; tn_objc_round drains it every 64 rounds, a new pool in the same record
TN void *tn_objc_loop(void) { return tn_own_big(tn_objc_push(), TN_POOL); }
TN void tn_objc_round(void *rec, int64_t *n) {
    if (++*n & 63) return;
    tn_bigrec *r = rec;
    tn_objc_pop(r->owner);
    r->owner = tn_objc_push();
}
static void tn_objc_drop(tn_bigrec *r) {
    if (r->size == TN_OBJC) tn_objc.release(r->owner);
    else tn_objc_pop(r->owner);
}
// an objc.id stored into data of the arena below keep loop s: a reference of that arena
TN void *tn_keep_obj(void *o, tn_side *s) {
    if (!o) return o;
    tn_objc_find();
    o = tn_objc.retain(o);
    tn_use(s);
    tn_own_big_rs(o, TN_OBJC, s);
    tn_unuse(s);
    return o;
}
// a store replaces o, an objc.id: the reference that this run of the loop kept is given back
static void tn_objc_unrec(tn_side *s, void *o) {
    for (tn_bigrec **q = &s->bigs; *q && tn_young_in(*q, s); q = &(*q)->next) {
        tn_bigrec *r = *q;
        if (r->owner != o || r->size != TN_OBJC) continue;
        *q = r->next;
        tn_objc.release(o);
        tn_pend(s, r, sizeof *r);
        return;
    }
}
#else
static void *tn_objc_hold(void *o) { return o; }
static void tn_objc_unhold(void *o) { (void)o; }
static void tn_objc_drop_one(void *o) { (void)o; }
TN void *tn_objc_push(void) { return 0; }
TN void tn_objc_pop(void *t) { (void)t; }
TN void *tn_objc_take(void *o, int64_t own) { (void)own; return o; }
TN void tn_objc_pool(void) {}
TN void *tn_objc_loop(void) { return 0; }
TN void tn_objc_round(void *rec, int64_t *n) { (void)rec, (void)n; }
static void tn_objc_drop(tn_bigrec *r) { (void)r; }
TN void *tn_keep_obj(void *o, tn_side *s) { (void)s; return o; }
static void tn_objc_unrec(tn_side *s, void *o) { (void)s, (void)o; }
#endif
// a store into older data replaces p, a value of shape d (own::shape)
TN void tn_drop_in(tn_side *s, void *p, const int32_t *d) {
    if (!p || (d[1] < 7 && !tn_young_in(p, s))) return;
    if (d[1] == 1) tn_pend(s, p, 4 + ((tn_str *)p)->len); // a text never changes: no walk for its one block
    else tn_note(s, p, (intptr_t)d + TN_NOTE_VALUE);
}
// a store in a function that took the arena ks of its caller replaces p there: freed when the caller let it (tn_ksd)
TN void tn_drop_ks(tn_side *ks, int64_t ksd, void *p, const int32_t *d) { if (ksd && ks) tn_drop_in(ks, p, d); }
// ---- handles: tasks, channels, mutexes, atomics, rings (spec/concurrency.md, "Memory") ----
// A handle is shared by all threads that have it, and counts its references. They are held by regions, as those of an
// objc.id: the region that made it, and each region that a copy went to (tn_cp_val: arguments of a task, a message, the
// value in a mutex), have a record in their arena, and freeing the record gives the reference back. Data of a region
// points to a handle without counting: the region is there as long as its data. A task that runs holds itself.
// A handle that reaches itself (a channel sent into itself) is never freed.
enum { TN_H_ATOMIC, TN_H_CHAN, TN_H_MUTEX, TN_H_RING, TN_H_TASK };
typedef struct tn_head { union { int64_t refs; struct tn_head *next; }; int64_t kind; } tn_head; // before the handle
#define TN_HEAD(h) ((tn_head *)(h) - 1)
static void tn_handle_end(void *h, int64_t kind);
// a new one with one reference, which no region has yet
static void *tn_handle_new(size_t n, int kind) {
    tn_head *h = calloc(1, sizeof *h + n);
    if (!h) tn_panic(10, 0, 0, 0);
    h->refs = 1;
    h->kind = kind;
    return h + 1;
}
// a new one of the current region
static void *tn_handle(size_t n, int kind) {
    void *h = tn_handle_new(n, kind);
    tn_own_big(h, TN_HANDLE);
    return h;
}
static void tn_handle_more(void *h) { __atomic_add_fetch(&TN_HEAD(h)->refs, 1, __ATOMIC_RELAXED); }
// Freeing a channel frees the messages in it, which may hold the last reference of the next channel: those wait in a
// list until the first is done, so that a long chain needs no stack.
TN_TLS(tn_head *, tn_dying, )
#define tn_dying TN_TL(tn_dying)
TN_TLS(int, tn_ending, )
#define tn_ending TN_TL(tn_ending)
static int tn_task_less(void *t);
static void tn_handle_drop(void *h) {
    if (TN_HEAD(h)->kind == TN_H_TASK) { if (tn_task_less(h)) return; }
    else if (__atomic_sub_fetch(&TN_HEAD(h)->refs, 1, __ATOMIC_ACQ_REL)) return;
    TN_HEAD(h)->next = tn_dying;
    tn_dying = TN_HEAD(h);
    if (tn_ending) return;
    tn_ending = 1;
    for (tn_head *x; (x = tn_dying);) {
        tn_dying = x->next;
        tn_handle_end(x + 1, x->kind);
        free(x);
    }
    tn_ending = 0;
}
// a reference that is never given back: of a frozen value
typedef struct tn_forever { struct tn_forever *next; void *h; } tn_forever;
TN_VAR tn_forever *tn_forevers; // so that a leak checker sees them
static void tn_handle_forever(void *h) {
    tn_forever *f = malloc(sizeof *f);
    if (!f) tn_panic(10, 0, 0, 0);
    f->h = h;
    f->next = __atomic_load_n(&tn_forevers, __ATOMIC_RELAXED);
    while (!__atomic_compare_exchange_n(&tn_forevers, &f->next, f, 1, __ATOMIC_RELEASE, __ATOMIC_RELAXED)) {}
    tn_handle_more(h);
}
// one more reference, of the current region
static void *tn_handle_take(void *h) {
    if (!h) return h;
    tn_own_big(h, TN_HANDLE); // first: without memory for the record nothing is counted
    tn_handle_more(h);
    return h;
}
// a handle stored into data of the arena below keep loop s: a reference of that arena
TN void *tn_keep_handle(void *h, tn_side *s) {
    if (!h) return h;
    tn_use(s);
    tn_own_big_rs(h, TN_HANDLE, s);
    tn_unuse(s);
    tn_handle_more(h);
    return h;
}
// A store replaces h: the reference that this run of the loop kept is given back. Only the newest records are looked at,
// so that a loop over many handles stays linear; the reference of an older one goes with its region.
static void tn_handle_unrec(tn_side *s, void *h) {
    int k = 0;
    for (tn_bigrec **q = &s->bigs; *q && k < 256 && tn_young_in(*q, s); q = &(*q)->next, k++) {
        tn_bigrec *r = *q;
        if (r->owner != h || r->size != TN_HANDLE) continue;
        *q = r->next;
        tn_pend(s, r, sizeof *r);
        tn_handle_drop(h);
        return;
    }
}
// a str kept by a loop that frees: always a copy of its own (but literals, which are never freed)
// (a text made before the loop began is never freed by it, so it needs no copy; one that the loop stored into the arena of
// the caller is, see tn_side_enter_ks)
TN tn_str *tn_keep_new(tn_str *x, tn_side *s) {
    if (!s) return x; // a function that takes the arena of its caller, called from elsewhere
    if (x->len <= 1 || tn_young(x, s) || tn_young_own(x, s) || TN_YOUNG_BIG(x, s) || (tn_loans && tn_young_lent(x, s)) || (s->over && tn_young_own(x, s->over))) return tn_keep_str_slow(x, s);
    return TN_OLD(x);
}
// a str that a function keeps in the arena s of its caller (or, called from elsewhere, below its own loop). When that loop
// frees what is replaced, another function that it calls may free the text x, so the copy is needed here too.
TN tn_str *tn_keep_ks(tn_str *x, tn_side *s) { return s && s->f ? tn_keep_new(x, s) : tn_keep_str(x, s); }
// m[k] = ... for a map older than the round, in a loop that frees: the old value is freed (d its shape, or 0), a
// new str key is a copy of its own, and data that the map outgrows is freed
TN void *tn_map_put_drop(tn_map *m, int64_t k, int64_t s, tn_side *a, const int32_t *d) {
    void *p = tn_map_find(m, k, s);
    if (p) {
        if (d) tn_drop_in(a, *(void **)p, d);
        return p;
    }
    if (s == 1) k = (int64_t)tn_keep_new((tn_str *)k, a);
    tn_ent *e = m->e;
    int64_t b = m->cap ? (int64_t)tn_map_bytes(m->cap) : 0;
    if (m->n == m->cap) a = tn_home(m, a); // m may be younger than the arena below a: its entries go where it is
    tn_use(a);
    p = tn_map_put_rs(m, k, s, a && a->f > TN_FREES_ON ? a : 0);
    tn_unuse(a);
    if (a && e && e != m->e && b <= TN_SMALL && tn_young_in(e, a)) tn_pend(a, e, b);
    return p;
}
TN void tn_map_del(tn_map *m, int64_t k, int64_t s);
TN void tn_map_del_drop(tn_map *m, int64_t k, int64_t s, tn_side *a, const int32_t *d);
// The same in a function that took the arena ks of its caller: the value it replaces is freed only when the caller
// lets it (tn_ksd, as tn_drop_ks); ks is 0 when the function was called from elsewhere
TN void *tn_map_put_ks(tn_map *m, int64_t k, int64_t s, tn_side *ks, int64_t ksd, const int32_t *d) {
    if (ksd && ks && d) {
        void *p = tn_map_find(m, k, s);
        if (p) tn_drop_in(ks, *(void **)p, d);
    }
    return ks ? tn_map_put_in(m, k, s, ks) : tn_map_put(m, k, s);
}
// remove(m, k) there: what it takes out is freed only when the caller lets it
TN void tn_map_del_ks(tn_map *m, int64_t k, int64_t s, tn_side *ks, int64_t ksd, const int32_t *d) {
    if (ksd && ks) tn_map_del_drop(m, k, s, ks, d);
    else tn_map_del(m, k, s);
}
// A value of shape d (own::shape) that a call made in this round, with nothing else that refers to it or a part of it:
// it moves to the arena below the side arena s. Small blocks are copied, the data of a large array changes hands.
// Its texts are copied without asking where they are: a copy is always safe, and with many loans of `parallel for`
// (tn_young_lent) asking cost more than copying.
static void *tn_made_v(tn_side *s, void *p, const int32_t *d, int32_t i) {
    if (!i || !p || tn_frozen(p)) return p; // a frozen value, or a frozen part of a new one, is shared as it is
    switch (d[i]) {
    case 1: return tn_keep_str_slow(p, s);
    case 2: {
        tn_arr *a = p, *r = 0;
        int64_t size = d[i + 1];
        if (a->cap * size > TN_SMALL) {
            for (tn_bigrec *b = tn_bigs; b && tn_young(b, s); b = b->next) {
                if (b->owner != a || b->size <= 0) continue;
                r = tn_alloc_in(s, sizeof(tn_arr));
                *r = *a;
                b->owner = 0;
                tn_use(s);
                TN_RECORD(tn_own_big_rs(r, size, s->f > TN_FREES_ON ? s : 0));
                tn_unuse(s);
                break;
            }
        }
        if (!r) {
            r = tn_arr_new_in(s, a->len, size, 0);
            if (a->len) memcpy(r->p, a->p, (size_t)(a->len * size));
        }
        if (d[i + 2]) for (int32_t j = 0; j < r->len; j++) ((void **)r->p)[j] = tn_made_v(s, ((void **)r->p)[j], d, d[i + 2]);
        return r;
    }
    case 3: {
        char *r = tn_alloc_in(s, d[i + 1]);
        memcpy(r, p, (size_t)d[i + 1]);
        for (int32_t j = 0; j < d[i + 2]; j++) {
            const int32_t *f = d + i + 3 + 2 * j;
            *(void **)(r + f[0]) = tn_made_v(s, *(void **)(r + f[0]), d, f[1]);
        }
        return r;
    }
    case 4: {
        tn_map *m = p, *r = tn_map_new_in(s);
        for (int64_t j = 0; j < m->n; j++) {
            tn_ent *x = tn_map_nth(m, j);
            if (!x) continue;
            int64_t k = x->key;
            if (d[i + 1] == 1) k = (int64_t)tn_keep_str_slow((tn_str *)k, s);
            tn_use(s);
            void *q = tn_map_put_rs(r, k, d[i + 1], s->f > TN_FREES_ON ? s : 0);
            tn_unuse(s);
            *(void **)q = tn_made_v(s, (void *)x->val, d, d[i + 2]);
        }
        return r;
    }
    case 5: {
        int32_t tag = *(int32_t *)p;
        if (tag < 0 || tag >= d[i + 1]) return p;
        const int32_t *v = d + d[i + 2 + tag];
        char *r = tn_alloc_in(s, v[0]);
        memcpy(r, p, (size_t)v[0]);
        for (int32_t j = 0; j < v[1]; j++) {
            void **q = (void **)(r + v[2 + 2 * j]);
            *q = tn_made_v(s, *q, d, v[3 + 2 * j]);
        }
        return r;
    }
    }
    return p;
}
// s is 0 in a function that takes the arena of its caller (tn_ks) when it was called from elsewhere: the value stays
TN void *tn_keep_made(void *p, tn_side *s, const int32_t *d) { return s ? tn_made_v(s, p, d, 1) : p; }

TN void tn_map_del(tn_map *m, int64_t k, int64_t s) {
    if (!m->len) return;
    int64_t at = tn_probe(m, k, s, tn_hash(k, s));
    if (at < 0) return;
    if (!m->pos) { // the first removal: where each slot is in the order
        m->pos = malloc((size_t)m->cap * 2 * 4);
        if (!m->pos) tn_panic(10, 0, 0, 0);
        for (int64_t t = 0; t < m->n; t++) if (m->ord[t] != TN_ORD_GONE) m->pos[m->ord[t]] = (uint32_t)t;
    }
    uint64_t mask = (uint64_t)m->cap * 2 - 1, i = (uint64_t)at;
    int64_t t = m->pos[i];
    m->ord[t] = TN_ORD_GONE;
    if (!m->e[i].key) m->zs = 0;
    // move later slots of the probe chain back, so that no marker is needed
    for (uint64_t j = (i + 1) & mask; !tn_map_free_at(m, j); j = (j + 1) & mask) {
        uint64_t home = tn_hash(m->e[j].key, s) & mask;
        if (((j - home) & mask) < ((j - i) & mask)) continue;
        m->e[i] = m->e[j];
        m->pos[i] = m->pos[j];
        m->ord[m->pos[i]] = (uint32_t)i;
        if (j + 1 == m->zs) m->zs = (uint32_t)i + 1;
        i = j;
    }
    m->e[i].key = m->e[i].val = 0;
    m->len--;
    if (t == m->n - 1) while (m->n && m->ord[m->n - 1] == TN_ORD_GONE) m->n--;
}
// remove(m, k) for a map older than the round, in a loop that frees: the value (of shape d, or 0) and the str key of the
// entry are freed
TN void tn_map_del_drop(tn_map *m, int64_t k, int64_t s, tn_side *a, const int32_t *d) {
    int64_t at = m->len ? tn_probe(m, k, s, tn_hash(k, s)) : -1;
    if (at < 0) return;
    tn_ent e = m->e[at];
    tn_map_del(m, k, s);
    if (d) tn_drop_in(a, (void *)e.val, d);
    if (s == 1 && tn_young_in((void *)e.key, a)) tn_pend(a, (void *)e.key, 4 + ((tn_str *)e.key)->len);
}
TN tn_arr *tn_map_keys(tn_map *m, int64_t kind, int64_t line) {
    int64_t j = 0;
    tn_arr *a = tn_arr_new(m->len, tn_size(kind), line);
    for (int64_t i = 0; i < m->n; i++) {
        tn_ent *x = tn_map_nth(m, i);
        if (!x) continue;
        int64_t k = x->key;
        switch (kind) {
#define TN_X(N, T, K) case K: ((T *)a->p)[j++] = (T)k; break;
        TN_INTS(TN_X)
#undef TN_X
        default: ((tn_str **)a->p)[j++] = (tn_str *)k;
        }
    }
    return a;
}

// ---- more array and string functions ----

// op: 0 sum, 1 min, 2 max. The result is raw bits: a long, a u64 or a double.
// The sum of a long array of ints is added up in parts on the threads of `parallel for`: it wraps, so the order
// does not matter (unlike a float sum). A part gets a closure of its own kind, as src/conc.rs makes them.
static tn_arr *tn_par_for(int64_t lo, int64_t hi, void *cl, int64_t nred, int keeps);
// set by the interpreter, which runs parallel code on machines of its own
TN_VAR void (*tn_conc_hook)(void *cl, int64_t n, int64_t a, int64_t b, int64_t c);
#define TN_PAR_SUM ((int64_t)1 << 21)
#define TN_X(N, T, K) \
static void tn_sum_part_##N(void *cl, int64_t lo, int64_t hi, tn_arr *acc) { \
    const T *p = ((void **)cl)[1]; uint64_t s = 0; \
    for (int64_t i = lo; i < hi; i++) s += (uint64_t)p[i]; \
    *(uint64_t *)acc->p += s; \
}
TN_INTS(TN_X)
#undef TN_X
#define TN_X(N, T, SUM, OUT, BITS) \
TN OUT tn_fold_##N(tn_arr *a, int64_t op, int64_t line) { \
    int64_t n = a->len; T *p = a->p; \
    if (op == 0 && TN_PAR_INT(N) && n >= TN_PAR_SUM && !tn_conc_hook) { \
        void *cl[2] = { (void *)TN_SUM_PART(N), p }; \
        return BITS(((SUM *)tn_par_for(0, n, cl, 1, 0)->p)[0]); \
    } \
    if (op == 0) { SUM s = 0; for (int64_t i = 0; i < n; i++) s += (SUM)p[i]; return BITS(s); } \
    if (n == 0) tn_panic(13, line, 0, 0); \
    T r = p[0]; \
    if (op == 1) { for (int64_t i = 1; i < n; i++) r = p[i] < r ? p[i] : r; } \
    else for (int64_t i = 1; i < n; i++) r = p[i] > r ? p[i] : r; \
    return BITS(r); \
}
#define TN_PAR_INT(N) 1
#define TN_SUM_PART(N) tn_sum_part_##N
#define TN_Y(N, T, K) TN_X(N, T, uint64_t, int64_t, (int64_t))
TN_INTS(TN_Y)
#undef TN_Y
#undef TN_PAR_INT
#undef TN_SUM_PART
#define TN_PAR_INT(N) 0
#define TN_SUM_PART(N) 0
#define TN_Y(N, T, K) TN_X(N, T, tn_u128, T, (T))
TN_WIDE(TN_Y)
#undef TN_Y
// an f32 sum is added up in f32, as `sum(a, x => x)` does; its result is a double of the same value
#define TN_Y(N, T, K) TN_X(N, T, T, int64_t, tn_bits)
TN_FLOATS(TN_Y)
#undef TN_Y
#undef TN_PAR_INT
#undef TN_SUM_PART
#undef TN_X
TN int64_t tn_fold(tn_arr *a, int64_t op, int64_t kind, int64_t line) {
    switch (kind) {
#define TN_X(N, T, K) case K: return tn_fold_##N(a, op, line);
    TN_INTS(TN_X) TN_FLOATS(TN_X)
#undef TN_X
    default: __builtin_unreachable();
    }
}
// how many ints range(a, b) has
TN int64_t tn_range_len(int64_t a, int64_t b, int64_t line) {
    int64_t n = b > a ? b - a : 0;
    if (n > INT32_MAX) tn_panic(5, line, n, 0);
    return n;
}
TN tn_arr *tn_range(int64_t a, int64_t b, int64_t line) {
    int64_t n = tn_range_len(a, b, line);
    tn_arr *r = tn_arr_new(n, 4, line);
    for (int32_t i = 0, *p = r->p; i < n; i++) p[i] = (int32_t)(a + i);
    return r;
}
TN void tn_reverse(tn_arr *a, int64_t size) {
    char *p = a->p, *q = p + (int64_t)a->len * size, x[256]; // items have at most 256 bytes (src/values.rs)
    if (a->len > 1) while ((q -= size) > p) { tn_move(x, p, size); tn_move(p, q, size); tn_move(q, x, size); p += size; }
}
TN tn_arr *tn_unique(tn_arr *a, int64_t kind, int64_t line) {
    tn_map *m = tn_map_new(0);
    for (int64_t i = 0; i < a->len; i++) tn_map_put(m, tn_get(a->p, i, kind), kind == TN_STR);
    tn_arr *r = tn_map_keys(m, kind, line);
    tn_map_free(m);
    return r;
}
// Position of x in the array, or -1. x is raw bits: a long, a u64, a double or a string.
#define TN_X(N, T, K) \
TN int64_t tn_index_##N(tn_arr *a, int64_t x) { \
    T y = (T)x, *p = a->p; \
    if ((int64_t)y != x) return -1; \
    if (sizeof(T) == 1) { const void *q = a->len ? memchr(p, (int)x, (size_t)a->len) : 0; return q ? (const T *)q - p : -1; } \
    for (int64_t i = 0; i < a->len; i++) if (p[i] == y) return i; \
    return -1; \
}
TN_INTS(TN_X)
#undef TN_X
#define TN_X(N, T, K) \
TN int64_t tn_index_##N(tn_arr *a, int64_t x) { \
    double y = tn_f(x); T *p = a->p; \
    for (int64_t i = 0; i < a->len; i++) if (p[i] == y) return i; \
    return -1; \
}
TN_FLOATS(TN_X)
#undef TN_X
TN int64_t tn_index_i128(tn_arr *a, tn_i128 x) {
    tn_i128 *p = a->p;
    for (int64_t i = 0; i < a->len; i++) if (p[i] == x) return i;
    return -1;
}
TN int64_t tn_index_str(tn_arr *a, int64_t x) {
    tn_str **p = a->p;
    for (int64_t i = 0; i < a->len; i++) if (tn_streq(p[i], (tn_str *)x)) return i;
    return -1;
}
TN int64_t tn_index(tn_arr *a, int64_t x, int64_t kind) {
    switch (kind) {
#define TN_X(N, T, K) case K: return tn_index_##N(a, x);
    TN_INTS(TN_X) TN_FLOATS(TN_X)
#undef TN_X
    default: return tn_index_str(a, x);
    }
}
TN tn_str *tn_replace(tn_str *s, tn_str *from, tn_str *to, int64_t line) {
    if (from->len == 0) tn_panic(112, line, 0, 0);
    int64_t n = 0, i = 0, k;
    for (; (k = tn_find_from(s, i, from)) >= 0; i = k + from->len) n++;
    if (!n) return s;
    tn_str *r = tn_text(s->len + n * ((int64_t)to->len - from->len));
    char *o = r->d;
    for (i = 0; (k = tn_find_from(s, i, from)) >= 0; i = k + from->len) {
        memcpy(o, s->d + i, (size_t)(k - i)); o += k - i;
        memcpy(o, to->d, (size_t)to->len); o += to->len;
    }
    memcpy(o, s->d + i, (size_t)(s->len - i));
    return r;
}
TN tn_str *tn_strip(tn_str *s) { const char *a, *z; tn_trim(s, &a, &z); return z - a == s->len ? s : tn_mk(a, z - a); }
// trim and upper/lower of a long text that nothing else can reach (fresh_text in fast.rs): in its own buffer.
// Short texts may be shared (one-byte texts are), so they get the usual copy.
TN tn_str *tn_strip_own(tn_str *s) {
    if (s->len < 4096) return tn_strip(s);
    const char *a, *z;
    tn_trim(s, &a, &z);
    memmove(s->d, a, (size_t)(z - a));
    s->len = (tn_len)(z - a);
    return s;
}
TN tn_str *tn_case(tn_str *s, int64_t up) {
    tn_str *r = tn_text(s->len);
    tn_cp(r->d, s->d, s->len);
    char a = up ? 'a' : 'A';
    for (int64_t i = 0; i < r->len; i++) if ((unsigned char)(r->d[i] - a) < 26) r->d[i] ^= 32;
    return r;
}
TN tn_str *tn_case_own(tn_str *s, int64_t up) {
    if (s->len < 4096) return tn_case(s, up);
    char a = up ? 'a' : 'A';
    for (int64_t i = 0; i < s->len; i++) if ((unsigned char)(s->d[i] - a) < 26) s->d[i] ^= 32;
    return s;
}
TN int64_t tn_starts(tn_str *s, tn_str *p) { return p->len <= s->len && memcmp(s->d, p->d, (size_t)p->len) == 0; }
TN int64_t tn_ends(tn_str *s, tn_str *p) { return p->len <= s->len && memcmp(s->d + s->len - p->len, p->d, (size_t)p->len) == 0; }
// a[i..j] as a new array; j is INT64_MAX for a[i..]
TN tn_arr *tn_arr_slice(tn_arr *a, int64_t i, int64_t j, int64_t size, int64_t line) {
    if (j == INT64_MAX) j = a->len;
    if (j < 0 || j > a->len) tn_panic(6, line, j, a->len);
    if (i < 0 || i > j) tn_panic(106, line, i, j);
    tn_arr *r = tn_arr_new(j - i, size, line);
    if (j > i) memcpy(r->p, (char *)a->p + i * size, (size_t)((j - i) * size));
    return r;
}
// insert(a, i, x): makes room for an item at i, which may be the length, and returns its address
TN void *tn_insert(tn_arr *a, int64_t i, int64_t size, int64_t line) {
    if ((uint64_t)i > (uint64_t)a->len) tn_panic(1, line, i, a->len);
    if (a->len == a->cap) tn_grow(a, size);
    char *p = (char *)a->p + i * size;
    memmove(p + size, p, (size_t)((a->len - i) * size));
    a->len++;
    return p;
}
// remove(a, i) after the caller has checked i and read the item
TN void tn_remove_at(tn_arr *a, int64_t i, int64_t size) {
    char *p = (char *)a->p + i * size;
    memmove(p, p + size, (size_t)((a->len - i - 1) * size));
    a->len--;
}
TN tn_arr *tn_arr_copy(tn_arr *a, int64_t size, int64_t line) {
    tn_arr *r = tn_arr_new(a->len, size, line);
    if (a->len) memcpy(r->p, a->p, (size_t)(a->len * size));
    return r;
}
TN tn_map *tn_map_copy(tn_map *m, int64_t s) {
    tn_map *r = tn_map_new(m->len);
    for (int64_t i = 0; i < m->n; i++) {
        tn_ent *x = tn_map_nth(m, i);
        if (x) { void *p = tn_map_put(r, x->key, s); memcpy(p, &x->val, 8); }
    }
    return r;
}

// The keys of sort_by are an array that only the compiler made for it: once sorted, its items go back now, not
// with its region (the next sort_by of the same data would hold both).
static void tn_drop_keys(tn_arr *keys) {
    if (!keys->p || keys->p == (void *)(keys + 1)) return; // small: in its chunk
    int k = 0;
    for (tn_bigrec *r = tn_bigs; r && k < 64; r = r->next, k++)
        if (r->owner == (void *)keys && r->size > 0) {
            tn_drop(r);
            r->size = TN_GONE;
            r->owner = 0;
            keys->p = 0;
            keys->len = keys->cap = 0;
            return;
        }
}
// sort_by with keys[i] as the key of a[i]: int, long, u64, float or str, stored as `kind`. An item has `size` bytes.
TN void tn_sort_keys(tn_arr *a, int64_t size, tn_arr *keys, int64_t kind) {
    int64_t n = a->len < keys->len ? a->len : keys->len; // the key function may have changed the array
    if (n < 2) return;
    int far = kind == TN_STR || size > 8; // pairs hold positions, not items
    size_t space = (size_t)n * 2 * sizeof(tn_pair);
    char *m = tn_tmp(space), *p = a->p;
    tn_sort_job q = { .mode = kind == TN_STR ? TN_TEXTS : TN_PAIRS, .n = n, .v = m, .t = m + space / 2, .from = keys->p, .kind = kind,
                      .vals = far ? 0 : p, .size = size, .keys = kind == TN_STR ? keys->p : 0 };
    tn_sort_all(&q);
    tn_drop_keys(keys);
    tn_pair *v = q.v;
    if (far) {
        // a place for the items in their old order; value structs (spec/values.md) may need more
        int large = size > (int64_t)sizeof(tn_pair);
        char *old = large ? tn_tmp((size_t)(n * size)) : q.t;
        memcpy(old, p, (size_t)(n * size));
        for (int64_t i = 0; i < n; i++) tn_move(p + i * size, old + v[i].v * size, size);
        if (large) tn_tmp_free(old, (size_t)(n * size));
    } else for (int64_t i = 0; i < n; i++) tn_move(p + i * size, &v[i].v, size);
    tn_tmp_free(m, space);
}

// sort_by with a pure (a, b) => bool in generated C. LESS(c, x, y) compares the same pairs in the same order as
// tn_sorter below, so errors and contradictory functions give the same result. With `par`, which is for functions
// that cannot fail, pieces are sorted by helpers; the pieces are the ones the order has anyway.
#define TN_SORT_BY(NAME, T, C, LESS) \
typedef T NAME##_t; \
typedef struct { C c; NAME##_t *v, *t; int64_t n, w, z; } NAME##_job; \
static void NAME##_run(NAME##_job *q, int64_t lo, int64_t hi, int64_t w, int64_t z) { \
    for (; w < z; w *= 2) { \
        NAME##_t *v = q->v, *t = q->t; \
        for (int64_t s = lo; s < hi; s += 2 * w) { \
            int64_t l = s, m = s + w < hi ? s + w : hi, r = m, e = m + w < hi ? m + w : hi, k = s; \
            while (l < m && r < e) { NAME##_t a = v[r], b = v[l]; int y = LESS(&q->c, a, b) != 0; t[k++] = y ? a : b; r += y; l += !y; } \
            while (l < m) t[k++] = v[l++]; \
            while (r < e) t[k++] = v[r++]; \
        } \
        q->v = t; q->t = v; \
    } \
} \
static void NAME##_part(void *c, int64_t i, int64_t e, int64_t *acc, int64_t base) { \
    (void)acc; (void)base; (void)e; \
    NAME##_job q = *(NAME##_job *)c; \
    int64_t hi = (i + 1) * q.z; \
    NAME##_run(&q, i * q.z, hi < q.n ? hi : q.n, q.w, q.z); \
} \
static void NAME(C *c, tn_arr *a, int par) { \
    int64_t n = a->len; \
    if (n < 2) return; \
    size_t size = (size_t)n * 2 * sizeof(NAME##_t); \
    NAME##_t *m = tn_tmp(size); \
    NAME##_job q = { .c = *c, .v = m, .t = m + n, .n = n, .w = 1, .z = 1 }; \
    memcpy(m, a->p, (size_t)n * sizeof *m); \
    if (par && n >= 20000 && tn_threads() > 1) { \
        int64_t steps = 0; \
        while (q.z * 16 < n || steps % 2) { q.z *= 2; steps++; } /* an even number of steps leaves the result in v */ \
        while (q.z < n && tn_par_open(NAME##_part, &q, sizeof q, TN_PAR_ALL, INT64_MAX)) { \
            tn_pool.parts = (int)((n + q.z - 1) / q.z); \
            for (int i = 0; i <= tn_pool.parts; i++) tn_pool.lo[i] = i; \
            tn_par_go(); \
            q.w = q.z; \
            q.z *= 4; \
        } \
        q.z = q.w; \
    } \
    NAME##_run(&q, 0, n, q.z, n); \
    memcpy(a->p, q.v, (size_t)n * sizeof *m); \
    tn_tmp_free(m, size); \
}

// sort_by with an inline (a, b) => bool. Generated code asks for the next pair and answers whether x comes
// before y, so the function needs no closure. It sorts a copy, because the function may change the array.
typedef struct { char *x, *y, *v, *t; tn_arr *a; int64_t size, n, w, l, m, r, e, k; } tn_sorter;
TN tn_sorter *tn_sorter_new(tn_arr *a, int64_t size) {
    tn_sorter *q = tn_alloc(sizeof *q);
    memset(q, 0, sizeof *q);
    q->a = a; q->n = a->len; q->w = 1; q->size = size;
    if (q->n < 2) return q;
    q->v = malloc((size_t)(q->n * size) * 2);
    if (!q->v) tn_panic(10, 0, 0, 0);
    q->t = q->v + q->n * size;
    memcpy(q->v, a->p, (size_t)(q->n * size));
    return q;
}
// merges v[l..m] and v[m..e] into t from k on; returns 0 when everything is sorted. x and y point to items.
TN int64_t tn_sorter_next(tn_sorter *q, int64_t yes) {
    int64_t z = q->size;
    if (q->n < 2) return 0;
    if (q->l < q->m) { // an answer is due; no branch on it, because it is hard to predict
        yes = yes != 0;
        tn_move(q->t + z * q->k++, q->v + z * (q->l + (q->r - q->l) * yes), z);
        q->r += yes; q->l += !yes;
    }
    for (;;) {
        if (q->l < q->m && q->r < q->e) { q->x = q->v + z * q->r; q->y = q->v + z * q->l; return 1; }
        while (q->l < q->m) tn_move(q->t + z * q->k++, q->v + z * q->l++, z);
        while (q->r < q->e) tn_move(q->t + z * q->k++, q->v + z * q->r++, z);
        if (q->e == q->n) {
            char *x = q->v; q->v = q->t; q->t = x;
            q->w *= 2; q->e = 0;
            if (q->w >= q->n) break;
        }
        q->l = q->k = q->e;
        q->m = q->r = q->l + q->w < q->n ? q->l + q->w : q->n;
        q->e = q->m + q->w < q->n ? q->m + q->w : q->n;
    }
    if (q->a->len < q->n) q->n = q->a->len;
    if (q->n) memcpy(q->a->p, q->v, (size_t)(q->n * z));
    free(q->v < q->t ? q->v : q->t);
    q->n = 0;
    return 0;
}

// ---- for the C code of standard modules (std/*.c) ----
// These are compiled on their own for `fledge run`, so they reach the runtime only through the functions below.
// A module runs Fledge functions on threads of its own (http.serve, jobs): see spec/concurrency.md.

// A module calls tn_thread_new before it starts a thread that runs Fledge code, tn_thread_init first on that thread
// and tn_thread_end last (also instead of both, when the thread could not start: tn_thread_lost).
TN_VAR int64_t tn_awake;
// A thread of a module counts as one that can always go on, see tn_awake; counted before it runs, so that `main` may
// wait for what it will send.
TN void tn_thread_new(void) {
    __atomic_add_fetch(&tn_awake, 1, __ATOMIC_SEQ_CST);
    tn_mt_now();
}
static void tn_awake_less(void);
TN void tn_thread_lost(void) { tn_awake_less(); }
// the stack of the signal handler of this thread, held here, where LeakSanitizer sees it
TN_TLS_STATIC(void *, tn_alt_stack, )
#define tn_alt_stack TN_TL(tn_alt_stack)
#ifndef _WIN32
TN_TLS_STATIC(stack_t, tn_alt_before, ) // the one it had before (AddressSanitizer's), which it gets back at its end
#define tn_alt_before TN_TL(tn_alt_before)
#endif
// Prepares the thread: a stack for the signal handler, so that endless recursion there is FDG1009 and not a crash.
TN void tn_thread_init(void) {
#ifdef _WIN32
    ULONG g = 65536;
    SetThreadStackGuarantee(&g);
#else
    stack_t ss; memset(&ss, 0, sizeof ss);
    ss.ss_size = 65536;
    ss.ss_sp = malloc(ss.ss_size);
    if (ss.ss_sp) sigaltstack(&ss, &tn_alt_before);
    tn_alt_stack = ss.ss_sp;
    tn_stack_note();
#endif
}
// Runs f(arg), which calls Fledge code. A runtime error there ends only this call, and the result is the error as
// JSON (valid until the next error on this thread); else the result is null. Parallel loops in it run on this
// thread. The memory the call makes stays until the caller gives it back with tn_release.
TN const char *tn_guarded(void (*f)(void *), void *arg) {
    sigjmp_buf j, *volatile before = tn_guard;
    void *volatile sides = tn_sides_now();
    tn_doing w = {{0}, {0}}, *volatile outer = tn_doing_now, *volatile mine = &w;
    volatile int held = tn_held_now();
    volatile int64_t dels = tn_del_open(); // the caller frees what the call makes: no `delete` after it finds places there
    if (sigsetjmp(j, 0)) { tn_guard = before; tn_caught(); tn_unlock_to(held); tn_sides_back(sides); tn_doing_now = outer; tn_work_end(mine); tn_del_close(dels); return tn_err; }
    tn_guard = &j;
    tn_doing_now = &w;
    f(arg);
    tn_del_close(dels);
    tn_guard = before;
    tn_doing_now = outer;
    tn_work_end(&w);
    return 0;
}
// A str with the n bytes at s, a zeroed struct of n bytes, a {str: str} map and its entries.
TN void *tn_module_text(const char *s, int64_t n) { return n ? tn_mk(s, n) : tn_mk("", 0); }
TN void *tn_module_struct(int64_t n) { void *p = tn_alloc(n); memset(p, 0, (size_t)n); return p; }
TN void *tn_module_map(void) { return tn_map_new(0); }
// Frees what a map holds outside the bump allocator when the map is
// no longer used: for modules that release the memory of a call (http handlers). The map itself stays readable empty.
TN void tn_module_map_free(void *mp) {
    tn_map *m = mp;
    if (!m->cap) return;
    tn_map_free(m);
    memset(m, 0, sizeof *m);
}
TN void tn_module_map_set(void *m, void *k, void *v) { *(void **)tn_map_put(m, (int64_t)k, 1) = v; }
// entry i of the map (in the order added) at *k and *v; 0 when there is no entry i
TN int64_t tn_module_map_entry(void *mp, int64_t i, void **k, void **v) {
    tn_map *m = mp;
    for (int64_t at = 0; at < m->n; at++) {
        tn_ent *x = tn_map_nth(m, at);
        if (x && i-- == 0) { *k = (void *)x->key; *v = (void *)x->val; return 1; }
    }
    return 0;
}

// ---- capabilities (spec/permissions.md, EXPERIMENTAL): what the program may do outside itself ----
// tn_caps_set gets the list of src/caps.rs, "net:api.x.com,read:./data,process"; without a call (or with null)
// everything is allowed and the checks below cost one test of tn_caps_on. Kinds: r read, w write, n net, p process,
// e env, f ffi, l llm, d device. Paths are made absolute with realpath when the list is set, so a later `cd`
// changes nothing; paths to check are resolved the same way, which follows links and `..`.
#ifndef _WIN32
#include <strings.h>
#endif
typedef struct { char kind; char *arg; } tn_capent;
TN_VAR int tn_caps_on TN_INIT(0);
TN_VAR int tn_ncaps TN_INIT(0);
TN_VAR tn_capent *tn_capv TN_INIT(0);
TN_VAR char *tn_caps_given TN_INIT(0);
// the llm module's next connection: allowed by `llm` without `net` (see fdg_llm_net in std/llm.c)
TN_TLS(int, tn_cap_llm_next, )
#define tn_cap_llm_next TN_TL(tn_cap_llm_next)
#define TN_CAP_PATH 4096
#ifdef _WIN32
#define strncasecmp _strnicmp
#endif

// Absolute form of path in out: realpath of the longest part that exists, then the rest, which must not hold `..`.
// 0 when that cannot be known (a link that leads nowhere, a `..` below a missing folder): the check fails then.
#ifdef _WIN32
// The same on Windows: the system gives the final path of the longest part that exists, without links and junctions, with
// long names and the case on the disk. `..` goes first, by the text, as Windows does when it opens a path.
typedef struct { wchar_t in[TN_CAP_PATH + 8], abs[TN_CAP_PATH + 8], rest[TN_CAP_PATH + 8], tmp[2 * TN_CAP_PATH + 16]; } tn_capbuf;
// cap-win-text: start (tests/cap_text.sh compiles these lines by themselves, on every system)
// The text of a Windows path, checked without the system. dir: the path with `\`, without `\\?\`; with `name` it is split
// for acts on the name itself, and last is that name, or "" when the path has none (`a\`, `..`, `C:\`). Returns 0 for what
// is refused: streams (`a:b`), `C:x`, names that end in a dot or a blank or have characters no file name has, devices
// (NUL, COM1.txt), `\\.\` and `\\?\` names that are no files, and shares without a name. dir and last have room for cap bytes.
static int tn_cap_win_name(const char *p, size_t n) {
    static const char dev[][8] = {"NUL", "CON", "PRN", "AUX", "CONIN$", "CONOUT$", "CLOCK$"};
    if (n == 0 || p[n - 1] == '.' || p[n - 1] == ' ') return 0;
    for (size_t i = 0; i < n; i++) if ((unsigned char)p[i] < 32 || strchr("<>:\"|?*", p[i])) return 0;
    size_t b = 0;
    while (b < n && p[b] != '.') b++;
    while (b && p[b - 1] == ' ') b--;
    char u[8] = "";
    if (b >= sizeof u) return 1;
    for (size_t i = 0; i < b; i++) u[i] = (char)(p[i] >= 'a' && p[i] <= 'z' ? p[i] - 32 : p[i]);
    for (size_t i = 0; i < sizeof dev / sizeof *dev; i++) if (!strcmp(u, dev[i])) return 0;
    if (strncmp(u, "COM", 3) && strncmp(u, "LPT", 3)) return 1;
    if (b == 4 && u[3] >= '0' && u[3] <= '9') return 0;
    return !(b == 5 && u[3] == '\xc2' && (u[4] == '\xb9' || u[4] == '\xb2' || u[4] == '\xb3')); // COM with a raised 1, 2 or 3
}
static int tn_cap_win_text(const char *path, int name, char *dir, char *last, size_t cap) {
    size_t n = strlen(path), root = 0, i;
    *last = 0;
    if (n + 2 > cap) return 0;
    if (!n) { strcpy(dir, "."); return 1; }
    for (i = 0; i <= n; i++) dir[i] = (char)(path[i] == '/' ? '\\' : path[i]);
    int exact = dir[0] == '\\' && (dir[1] == '\\' || dir[1] == '?') && (dir[2] == '?' || dir[2] == '.') && dir[3] == '\\';
    if (exact) {
        int unc = (dir[4] | 32) == 'u' && (dir[5] | 32) == 'n' && (dir[6] | 32) == 'c' && dir[7] == '\\';
        size_t from = unc ? 6 : 4;
        if (unc) dir[6] = '\\';
        memmove(dir, dir + from, n + 1 - from);
        if (!unc && (!dir[0] || dir[1] != ':')) return 0;
    }
    if (dir[0] && dir[1] == ':') {
        if (!((dir[0] | 32) >= 'a' && (dir[0] | 32) <= 'z') || dir[2] != '\\') return 0;
        root = 3;
    } else if (dir[0] == '\\' && dir[1] == '\\') {
        int parts = 0;
        for (root = 2; parts < 2; parts++) { // host and share
            for (i = root; dir[i] && dir[i] != '\\'; i++) {}
            if (!tn_cap_win_name(dir + root, i - root)) return 0;
            root = i + (dir[i] == '\\');
            if (!dir[i] && !parts) return 0;
        }
    } else if (dir[0] == '\\') root = 1;
    size_t at = root, end = root; // of the last part
    for (i = root; dir[i];) {
        if (dir[i] == '\\') { i++; at = end = i; continue; }
        for (at = i; dir[i] && dir[i] != '\\'; i++) {}
        end = i;
        int dots = end - at == 1 && dir[at] == '.' || end - at == 2 && dir[at] == '.' && dir[at + 1] == '.';
        if (dots ? exact : !tn_cap_win_name(dir + at, end - at)) return 0;
        if (dots && !dir[i]) end = at; // no name
    }
    if (!name || end == at) return 1;
    strcpy(last, dir + at);
    if (at) dir[at] = 0; else strcpy(dir, ".");
    return 1;
}
// cap-win-text: end
static int tn_cap_text(const wchar_t *w, char *out) {
    if (WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, w, -1, out, TN_CAP_PATH, 0, 0) <= 0) return 0;
    for (char *p = out; *p; p++) if (*p == '\\') *p = '/';
    return 1;
}
static int tn_cap_canon_in(tn_capbuf *b, const char *path, char *out) {
    wchar_t *abs = b->abs;
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, b->in, TN_CAP_PATH) <= 0) return 0;
    DWORD n = GetFullPathNameW(b->in, TN_CAP_PATH, abs, 0);
    if (!n || n >= TN_CAP_PATH) return 0;
    int unc = abs[0] == '\\' && abs[1] == '\\';
    if (unc && (abs[2] == '.' || abs[2] == '?')) return 0; // a device
    b->rest[0] = 0;
    for (;;) {
        size_t k = wcslen(abs), root = 3;
        if (unc) { // \\host\share
            const wchar_t *q = wcschr(abs + 2, '\\');
            if (!q || !q[1]) return 0;
            for (q++; *q && *q != '\\'; q++) {}
            root = (size_t)(q - abs);
        }
        while (k > root && abs[k - 1] == '\\') abs[--k] = 0;
        // with the prefix the length of a path has no limit: a part that is there is not taken for a missing one
        swprintf(b->tmp, TN_CAP_PATH + 16, unc ? L"\\\\?\\UNC%ls" : L"\\\\?\\%ls", unc ? abs + 1 : abs);
        HANDLE h = CreateFileW(b->tmp, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, 0);
        if (h != INVALID_HANDLE_VALUE) {
            n = GetFinalPathNameByHandleW(h, b->tmp, TN_CAP_PATH, 0);
            CloseHandle(h);
            if (!n || n >= TN_CAP_PATH) return 0;
            // \\?\C:\x or \\?\UNC\host\share\x; other volumes have no such name
            int share = !wcsncmp(b->tmp, L"\\\\?\\UNC\\", 8);
            if (wcsncmp(b->tmp, L"\\\\?\\", 4) || (!share && b->tmp[5] != ':')) return 0;
            wchar_t *from = b->tmp + (share ? 6 : 4);
            if (share) *from = '\\';
            memmove(b->tmp, from, (wcslen(from) + 1) * sizeof *from);
            break;
        }
        DWORD e = GetLastError();
        if (e != ERROR_FILE_NOT_FOUND && e != ERROR_PATH_NOT_FOUND && e != ERROR_INVALID_NAME) return 0;
        if (GetFileAttributesW(b->tmp) != INVALID_FILE_ATTRIBUTES) return 0; // a link that leads nowhere
        if (k <= root) { // no such drive
            if (unc) return 0;
            wcscpy(b->tmp, abs);
            break;
        }
        size_t i = k;
        while (i > root && abs[i - 1] != '\\') i--;
        size_t r = wcslen(b->rest), m = k - i;
        if (m + 1 + r >= TN_CAP_PATH) return 0;
        memmove(b->rest + m + (r != 0), b->rest, (r + 1) * sizeof *abs);
        memcpy(b->rest, abs + i, m * sizeof *abs);
        if (r) b->rest[m] = '\\';
        abs[i] = 0;
    }
    size_t k = wcslen(b->tmp);
    while (k && b->tmp[k - 1] == '\\' && (b->rest[0] || k > 3)) b->tmp[--k] = 0;
    if (b->rest[0]) { b->tmp[k++] = '\\'; wcscpy(b->tmp + k, b->rest); }
    return tn_cap_text(b->tmp, out);
}
#endif
static int tn_cap_canon(const char *path, char *out) {
#ifdef _WIN32
    tn_capbuf *b = malloc(sizeof *b);
    char dir[TN_CAP_PATH], last[TN_CAP_PATH];
    int ok = b && tn_cap_win_text(path, 0, dir, last, sizeof dir) && tn_cap_canon_in(b, dir, out);
    free(b);
    return ok;
#else
    char abs[TN_CAP_PATH], rest[TN_CAP_PATH] = "", tmp[TN_CAP_PATH];
    if (path[0] == '/') snprintf(abs, sizeof abs, "%s", path);
    else {
        if (!getcwd(tmp, sizeof tmp)) return 0;
        if (snprintf(abs, sizeof abs, "%s/%s", tmp, path) >= (int)sizeof abs) return 0;
    }
    for (;;) {
        size_t n = strlen(abs);
        while (n > 1 && abs[n - 1] == '/') abs[--n] = 0;
        if (realpath(abs, tmp)) {
            if (*rest && snprintf(out, TN_CAP_PATH, "%s%s%s", tmp, strcmp(tmp, "/") ? "/" : "", rest) >= TN_CAP_PATH) return 0;
            if (!*rest) snprintf(out, TN_CAP_PATH, "%s", tmp);
            return 1;
        }
        struct stat st;
        if (errno != ENOENT || !lstat(abs, &st)) return 0; // there, but cannot be resolved: a link to nowhere, no access
        char *slash = strrchr(abs, '/');
        if (!slash || slash == abs && !abs[1]) return 0;
        const char *last = slash + 1;
        if (!strcmp(last, "..")) return 0;
        if (strcmp(last, ".") && *last) {
            char r[TN_CAP_PATH];
            if (snprintf(r, sizeof r, "%s%s%s", last, *rest ? "/" : "", rest) >= (int)sizeof r) return 0;
            memcpy(rest, r, strlen(r) + 1);
        }
        if (slash == abs) { abs[1] = 0; } else *slash = 0;
    }
#endif
}

TN void tn_caps_set(const char *spec) {
    for (int i = 0; i < tn_ncaps; i++) free(tn_capv[i].arg);
    free(tn_capv); free(tn_caps_given);
    tn_capv = 0; tn_ncaps = 0; tn_caps_given = 0;
    tn_caps_on = spec != 0;
    if (!spec) return;
    tn_caps_given = strdup(spec);
    size_t n = strlen(spec);
    tn_capv = calloc(2 * n + 2, sizeof *tn_capv); // at most two entries (fs) per byte
    if (!tn_caps_given || !tn_capv) { fprintf(stderr, "out of memory\n"); exit(101); }
    for (const char *p = spec; *p;) {
        const char *e = p;
        int quoted = 0;
        while (*e && (quoted || *e != ',')) { if (*e == '"') quoted = !quoted; e++; }
        const char *colon = memchr(p, ':', (size_t)(e - p));
        size_t nl = (size_t)((colon ? colon : e) - p);
        char arg[TN_CAP_PATH] = "";
        if (colon) {
            const char *a = colon + 1, *z = e;
            if (*a == '"' && z > a + 1 && z[-1] == '"') { a++; z--; }
            snprintf(arg, sizeof arg, "%.*s", (int)(z - a), a);
        }
        char kinds[3] = {0};
        if (nl == 2 && !strncmp(p, "fs", 2)) { kinds[0] = 'r'; kinds[1] = 'w'; }
        else if (nl == 4 && !strncmp(p, "read", 4)) kinds[0] = 'r';
        else if (nl == 5 && !strncmp(p, "write", 5)) kinds[0] = 'w';
        else if (nl == 3 && !strncmp(p, "net", 3)) kinds[0] = 'n';
        else if (nl == 7 && !strncmp(p, "process", 7)) kinds[0] = 'p';
        else if (nl == 3 && !strncmp(p, "env", 3)) kinds[0] = 'e';
        else if (nl == 3 && !strncmp(p, "ffi", 3)) kinds[0] = 'f';
        else if (nl == 3 && !strncmp(p, "llm", 3)) kinds[0] = 'l';
        else if (nl == 6 && !strncmp(p, "device", 6)) kinds[0] = 'd';
        for (int k = 0; kinds[k]; k++) {
            char full[TN_CAP_PATH];
            const char *v = arg;
            if ((kinds[k] == 'r' || kinds[k] == 'w') && *arg) {
                // a folder that does not exist yet still limits: it is made absolute as far as it can be
                if (!tn_cap_canon(arg, full)) snprintf(full, sizeof full, "\x01"); // matches nothing
                v = full;
            }
            tn_capv[tn_ncaps].kind = kinds[k];
            tn_capv[tn_ncaps++].arg = strdup(v);
        }
        p = *e ? e + 1 : e;
    }
}

// FDG1027: what was not allowed, and what the program has.
__attribute__((noreturn, noinline, cold)) static void tn_cap_deny(const char *what, const char *thing) {
    TN_IN_PART();
    char a[1200], b[1200];
    tn_json_str(a, sizeof a, thing, (int64_t)strlen(thing));
    const char *g = tn_caps_given && *tn_caps_given ? tn_caps_given : "nothing";
    tn_json_str(b, sizeof b, g, (int64_t)strlen(g));
    snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1027\",\"message\":\"not allowed: %s %s; this program may: %s. Add what it needs to its `allow` line, or grant it with fledge run --allow\"}", what, a, b);
    tn_raise();
}
static int tn_cap_under(const char *p, const char *dir) {
    size_t n = strlen(dir);
    if (!*dir) return 1;
#ifdef _WIN32
    if (_strnicmp(p, dir, n)) return 0;
#else
    if (strncmp(p, dir, n)) return 0;
#endif
    return !p[n] || p[n] == '/' || (n && dir[n - 1] == '/');
}
// Stops the program unless it may read (how 0) or write (1) path. With 2 added the last part of the path is not
// followed if it is a link: for acts on the name itself (remove, rename), not on what it leads to.
TN void tn_cap_path(const char *path, int32_t how) {
    if (TN_LIKELY(!tn_caps_on)) return;
    char c[TN_CAP_PATH];
    int write = how & 1, known;
    char dir[TN_CAP_PATH];
#ifdef _WIN32
    char last[TN_CAP_PATH];
    if (!tn_cap_win_text(path, how & 2, dir, last, sizeof dir)) tn_cap_deny(write ? "write" : "read", path);
    int split = *last != 0;
#else
    const char *slash = how & 2 ? strrchr(path, '/') : 0;
    const char *last = how & 2 ? (slash ? slash + 1 : path) : 0;
    int split = last && *last && strcmp(last, ".") && strcmp(last, "..");
    if (split) snprintf(dir, sizeof dir, "%.*s", slash ? (int)(slash - path) + (slash == path) : 1, slash ? path : ".");
#endif
    if (split) {
        known = tn_cap_canon(dir, c) && strlen(c) + strlen(last) + 2 < sizeof c;
        if (known) { if (!*c || c[strlen(c) - 1] != '/') strcat(c, "/"); strcat(c, last); }
    } else known = tn_cap_canon(path, c);
    for (int i = 0; known && i < tn_ncaps; i++)
        if (tn_capv[i].kind == (write ? 'w' : 'r') && tn_cap_under(c, tn_capv[i].arg)) return;
    tn_cap_deny(write ? "write" : "read", known ? c : path);
}
// Whether the program may connect to host:port, or (listen) serve on port. Port 0: any.
TN int32_t tn_cap_net_ok(const char *host, int32_t port, int32_t listen) {
    if (TN_LIKELY(!tn_caps_on)) return 1;
    size_t hn = strlen(host);
    for (int i = 0; i < tn_ncaps; i++) {
        if (tn_capv[i].kind != 'n') continue;
        const char *a = tn_capv[i].arg;
        if (!*a) return 1;
        // HOST, HOST:PORT, *.DOMAIN, *, *:PORT, [v6]:PORT
        const char *colon = a[0] == '[' ? strchr(a, ']') : a;
        colon = colon ? strrchr(colon, ':') : 0;
        size_t an = colon ? (size_t)(colon - a) : strlen(a);
        if (colon && atoi(colon + 1) != port) continue;
        if (an == 1 && a[0] == '*') return 1;
        if (listen) continue;
        const char *h = host;
        size_t n = hn;
        if (n > 2 && h[0] == '[' && h[n - 1] == ']') { h++; n -= 2; }
        const char *pa = a;
        size_t pn = an;
        if (pn > 2 && pa[0] == '[' && pa[pn - 1] == ']') { pa++; pn -= 2; }
        if (pn > 2 && pa[0] == '*' && pa[1] == '.') {
            if (n > pn - 1 && !strncasecmp(h + n - (pn - 1), pa + 1, pn - 1)) return 1;
        } else if (pn == n && !strncasecmp(h, pa, n)) return 1;
    }
    return 0;
}
// Stops the program unless tn_cap_net_ok.
TN void tn_cap_net(const char *host, int32_t port, int32_t listen) {
    if (tn_cap_net_ok(host, port, listen)) return;
    char t[600];
    if (listen) snprintf(t, sizeof t, "port %d", (int)port);
    else if (port) snprintf(t, sizeof t, "%s:%d", host, (int)port);
    else snprintf(t, sizeof t, "%s", host);
    tn_cap_deny(listen ? "serve on" : "connect to", t);
}
// The host and port of a URL, scheme://user@host:port/path; port is the default when it names none.
static void tn_cap_split_url(const char *url, char *host, size_t hcap, int32_t *port) {
    const char *s = strstr(url, "://");
    s = s ? s + 3 : (url[0] == '/' && url[1] == '/') ? url + 2 : url;
    const char *end = s + strcspn(s, "/?#");
    const char *at = 0;
    for (const char *q = s; q < end; q++) if (*q == '@') at = q;
    if (at) s = at + 1;
    const char *hend = end, *after = s;
    if (*s == '[') { const char *b = memchr(s, ']', (size_t)(end - s)); if (b) { hend = b + 1; after = hend; } }
    const char *colon = memchr(after, ':', (size_t)(end - after));
    if (colon) { if (*s != '[') hend = colon; *port = atoi(colon + 1); }
    snprintf(host, hcap, "%.*s", (int)(hend - s), s);
}
TN int32_t tn_cap_url_ok(const char *url, int32_t port) {
    if (TN_LIKELY(!tn_caps_on)) return 1;
    char host[512];
    tn_cap_split_url(url, host, sizeof host, &port);
    return tn_cap_net_ok(host, port, 0);
}
// Stops the program unless it may connect to the host of url.
TN void tn_cap_url(const char *url, int32_t port) {
    if (TN_LIKELY(!tn_caps_on)) return;
    char host[512];
    tn_cap_split_url(url, host, sizeof host, &port);
    tn_cap_net(host, port, 0);
}
// Stops the program unless it may read or change the environment variable name.
TN void tn_cap_env(const char *name) {
    if (TN_LIKELY(!tn_caps_on)) return;
    for (int i = 0; i < tn_ncaps; i++) {
        if (tn_capv[i].kind != 'e') continue;
        const char *a = tn_capv[i].arg;
        size_t n = strlen(a);
        if (!n || !strcmp(a, name) || (a[n - 1] == '*' && !strncmp(a, name, n - 1))) return;
    }
    tn_cap_deny("the environment variable", name);
}
// Stops the program unless it has capability kind ('p' process, 'd' device, 'f' ffi, 'l' llm); what names the act.
TN void tn_cap_need(int32_t kind, const char *what) {
    if (TN_LIKELY(!tn_caps_on)) return;
    for (int i = 0; i < tn_ncaps; i++) if (tn_capv[i].kind == kind) return;
    tn_cap_deny(what, kind == 'p' ? "(needs process)" : kind == 'd' ? "(needs device)" : kind == 'l' ? "(needs llm)" : "(needs ffi)");
}
// Whether the program has no limits; modules ask before work that only matters then.
TN int32_t tn_caps_limited(void) { return tn_caps_on; }
// The llm module calls this right before its request (fdg_llm_net); http then asks tn_cap_take_llm whether the
// request is llm's: with `llm` the module may reach its provider without `net` (spec/permissions.md).
TN void tn_cap_llm(void) { tn_cap_llm_next = 1; }
TN int32_t tn_cap_take_llm(void) {
    int was = tn_cap_llm_next;
    tn_cap_llm_next = 0;
    if (!was || !tn_caps_on) return 0;
    for (int i = 0; i < tn_ncaps; i++) if (tn_capv[i].kind == 'l') return 1;
    return 0;
}

// ---- threads of the program: parallel, spawn, channels, mutex, atomic (spec/concurrency.md) ----
// Generated code calls tn_conc(op, a, b, c, d); src/conc.rs turns the statements into these calls and into
// closures, which this code calls on other threads. Values go from one thread to another as deep copies:
// tn_cp_val copies into the arena of this thread, and an arena can be put aside (tn_arena) and taken up again,
// so a value is copied into an arena of its own on one thread and out of it on another. A descriptor of the
// type (a str made by src/conc.rs) says what to copy:
//   entries split by '|', the first is the type itself; others are named by their number. Each is a letter and
//   numbers: `n S` S plain bytes, `h` a C pointer or a job graph (shared), `s` str, `b` a box of 16 bytes (i128 in a map),
//   `a S T` array of items of S bytes, `m K T` map (K as in tn_map_put), `r Z N (o t)*` struct of Z bytes with
//   N fields to copy, `e V (Z N (o t)*)*` enum with V variants (Z 0: a variant without values, which is static),
//   `q` an objc.id: the same object, owned by the region that the copy is in,
//   `k` a task, channel, mutex, atomic, atomics or ring: the same one, with a reference of the region of the copy,
//   `f` a function value: its own descriptor lies behind the address of its code (`describe` in src/conc.rs),
//   `o Z O T` (only first) `T?` of Z bytes with the value at O.
// Parts of `parallel` that keep what they make allocate in a loan arena of their worker, which the owner lists
// in its own arena (tn_own_big with size TN_LOAN), so that a release there frees it like a big block.
static void tn_arena_get(tn_arena *a) { a->cur = tn_cur; a->end = tn_end; a->chunk = tn_now_chunk; a->bigs = tn_bigs; a->loans = tn_loans; a->dels = tn_ar.dels; }
// a = the current arena, which another thread may free from now on: a loop of this thread has no use for the entries of
// its blocks (down to the record `until`), and they would stay for as long as the loop runs
static void tn_arena_give(tn_arena *a, const tn_bigrec *until) {
    tn_arena_get(a);
    for (tn_bigrec *r = a->bigs; tn_texts.n && r && r != until; r = r->next)
        if (r->owner && TN_OWN_BLOCK(r)) tn_text_gone(r->owner, r);
}
static void tn_arena_set(const tn_arena *a) { tn_cur = a->cur; tn_end = a->end; tn_now_chunk = a->chunk; tn_bigs = a->bigs; tn_loans = a->loans; tn_ar.dels = a->dels; }
static void tn_chunk_free(tn_chunk *c) {
    size_t n = (size_t)(c->end - (char *)c);
    TN_UNPOISON(c, n);
    int k = n == (size_t)1 << 20 ? 0 : n == TN_LOAN_FIRST * 4 ? 1 : n == TN_LOAN_FIRST ? 2 : -1;
    if (k >= 0) {
        pthread_mutex_lock(&tn_gspare_mu);
        // for the loans of the next parallel code: as many bytes of each size, since macOS keeps what free() gets of
        // these sizes in memory and the next loans would come on top of it
        int most = (64 + 16 * __atomic_load_n(&tn_all_threads, __ATOMIC_RELAXED)) * (int)(((size_t)1 << 20) / n);
        int keep = __atomic_load_n(&tn_gspare_n[k], __ATOMIC_RELAXED) < most;
        if (keep) { c->before = tn_gspare[k]; tn_gspare[k] = c; __atomic_add_fetch(&tn_gspare_n[k], 1, __ATOMIC_RELAXED); }
        pthread_mutex_unlock(&tn_gspare_mu);
        if (keep) return;
    }
    if (n >= TN_BIG) tn_unmap(c, tn_round(n)); else free(c);
}
TN_FAR void tn_arena_free(tn_arena *a) {
#ifdef TN_ASAN
    for (tn_bigrec *r = a->bigs; r; r = r->next) {
        if (r->owner && r->size >= 0 && !tn_arena_has(a, r->owner)) tn_region_fault("at the end of a task, part or message");
    }
#endif
    if (__atomic_load_n(&tn_loose_n, __ATOMIC_RELAXED)) for (tn_chunk *c = a->chunk; c; c = c->before) tn_loose_range((char *)(c + 1), c->end);
    for (tn_bigrec *r = a->bigs, *n; r; r = n) { // the records lie in the chunks
        n = r->next;
        if (r->size == TN_LOAN) { tn_arena_free(&((tn_lent *)r->owner)->a); free(r->owner); } else tn_drop(r);
    }
    for (tn_chunk *c = a->chunk, *b; c; c = b) { b = c->before; tn_chunk_free(c); }
    if (a->dels) tn_dels_free(a->dels);
    memset(a, 0, sizeof *a);
}
// What copies left that a stack overflow ended: their memory, and blocks of malloc, each with the address of the next.
// The place that catches the error frees it (tn_caught): the handler of the overflow cannot, as free may hang there.
TN_TLS(tn_arena, tn_left, )
#define tn_left TN_TL(tn_left)
TN_TLS(void *, tn_left_blocks, )
#define tn_left_blocks TN_TL(tn_left_blocks)
static void tn_left_free(void) {
    tn_arena_free(&tn_left);
    for (void *p = tn_left_blocks, *n; p; p = n) { n = *(void **)p; free(p); }
    tn_left_blocks = 0;
}
// Release reusable buffers after the last live arena on a thread is gone.
// A host ending its library calls does not own the other thread resources.
static void tn_thread_buffers(void) {
    for (tn_chunk *c = tn_spare, *b; c; c = b) { b = c->before; tn_chunk_free(c); }
    tn_spare = 0;
    for (tn_frees *f = tn_fspare, *n; f; f = n) {
        n = f->next;
        for (int i = 0; i < TN_CLASSES; i++) free(f->free[i].v);
        free(f->pend);
        free(f);
    }
    tn_fspare = 0;
    tn_kept_free();
    free(tn_texts.at); tn_texts = (tn_text_table){ 0, 0, 0 }; tn_ar.text_lo = tn_ar.text_span = 0;
    tn_cstr_clear(tn_cstr_ring);
    tn_cstr_next = 0;
}
// Frees what a thread that ends still holds for later: its arena, the chunks and lists kept for the next loop, and the
// copies of large texts for C.
static __attribute__((unused)) void tn_thread_memory(void) {
    tn_arena a;
    tn_arena_get(&a);
    tn_arena_free(&a);
    tn_arena_set(&a);
    tn_left_free();
    tn_thread_buffers();
    free(tn_tr); tn_tr = 0; tn_tr_n = 0;
}
// an empty arena for a message: its first chunk is small
static void tn_arena_sized(tn_arena *a, size_t size) {
    tn_chunk *c = malloc(size);
    if (!c) tn_panic(10, 0, 0, 0);
    c->before = 0; c->end = (char *)c + size;
    a->chunk = c; a->cur = (char *)(c + 1); a->end = c->end; a->bigs = 0; a->loans = 0; a->dels = 0;
}
static void tn_arena_small(tn_arena *a) { tn_arena_sized(a, 1024); }

// Callbacks that C makes into Fledge through std/objc.c: each runs in an arena of its own that is never freed, so
// what it keeps outlives the region of the code below it. Tidy functions and loops free in it as anywhere. An arena
// is used again by later callbacks, of any thread; nested ones take another. The keep loops of the code below (sides)
// are not those of the callback. Large data that it makes for older arrays and maps: see tn_loose_add.
typedef struct tn_cb { struct tn_cb *next; tn_arena own, before; tn_side *sides; void *fn, *ret, *mark; sigjmp_buf *guard; int frees, nheld, held_cap; void **held; int64_t dels; } tn_cb;
TN_VAR pthread_mutex_t tn_cb_mu TN_INIT_SYNC(PTHREAD_MUTEX_INITIALIZER);
TN_VAR tn_cb *tn_cb_spare;
TN_TLS(tn_cb *, tn_cb_top, )
#define tn_cb_top TN_TL(tn_cb_top)
TN void tn_cb_enter(void *fn, void *ret) {
    pthread_mutex_lock(&tn_cb_mu);
    tn_cb *c = tn_cb_spare;
    if (c) tn_cb_spare = c->next;
    pthread_mutex_unlock(&tn_cb_mu);
    if (!c && !(c = calloc(1, sizeof *c))) tn_panic(10, 0, 0, 0);
    c->fn = fn; c->ret = ret; c->guard = tn_guard; c->frees = 0;
    c->next = tn_cb_top;
    tn_cb_top = c;
    if (tn_lim_max) tn_lim_settle();
    tn_arena_get(&c->before);
    tn_arena_set(&c->own);
    if (tn_lim_max) { tn_lim_base = tn_cur; tn_lim_cap(); }
    c->sides = tn_sides; tn_sides = 0;
    __atomic_store_n(&tn_cb_ran, 1, __ATOMIC_RELAXED);
    c->mark = tn_mark();
    c->dels = tn_del_open();
}
#ifdef TN_ASAN
// whether p lies in an arena of the code that the callbacks of this thread interrupted
static int tn_cb_holds(const char *p) {
    for (tn_cb *c = tn_cb_top; c; c = c->next) {
        if (tn_arena_has(&c->before, p)) return 1;
        for (tn_side *s = c->sides; s; s = s->up)
            for (tn_chunk *k = s->chunk; k; k = k->before) if (p > (char *)k && p < k->end) return 1;
    }
    return 0;
}
#endif
// The callback is inline function fn, which gives an object and keeps nothing: what it made is freed when it
// returns to C, and the object is autoreleased (as ARC does). Not when Fledge code calls fn.
TN void tn_cb_frees(void *fn) {
    tn_cb *c = tn_cb_top;
    if (c && c->fn == fn) { c->frees = 1; c->fn = 0; }
}
// The callback is inline function fn, which keeps nothing: a reference to object o, which C gave it, until it returns, as
// ARC has, since the callback may make the owner of o let it go. Not when Fledge code calls fn, whose caller has the
// object: tn_cb_began ends the start of the call that C made.
TN void tn_cb_hold(void *fn, void *o) {
    tn_cb *c = tn_cb_top;
    if (!o || !c || c->fn != fn) return;
    if (c->nheld == c->held_cap) {
        void **h = realloc(c->held, (size_t)(c->held_cap * 2 + 4) * sizeof *h);
        if (!h) tn_panic(10, 0, 0, 0);
        c->held = h; c->held_cap = c->held_cap * 2 + 4;
    }
    c->held[c->nheld++] = tn_objc_hold(o);
}
TN void tn_cb_began(void *fn) {
    tn_cb *c = tn_cb_top;
    if (c && c->fn == fn) c->fn = 0;
}
TN void *tn_cb_leave(void *result) {
    tn_cb *c = tn_cb_top;
    if (c->frees) {
        result = tn_objc_hold(result);
        tn_release(c->mark);
        tn_del_close(c->dels);
        tn_objc_unhold(result);
    }
    while (c->nheld) tn_objc_drop_one(c->held[--c->nheld]); // a dealloc may call back, with a tn_cb of its own
    if (tn_lim_max) { tn_lim_settle(); tn_end = tn_now_chunk ? tn_now_chunk->end : 0; } // the next callback may have no limit
    tn_arena_get(&c->own);
    tn_arena_set(&c->before);
    if (tn_lim_max) { tn_lim_base = tn_cur; tn_lim_cap(); }
    tn_sides = c->sides;
    tn_cb_top = c->next;
    void *ret = c->ret;
    pthread_mutex_lock(&tn_cb_mu);
    c->next = tn_cb_spare;
    tn_cb_spare = c;
    pthread_mutex_unlock(&tn_cb_mu);
    return ret;
}
// an error leaves the callbacks since the guard that catches it
static void tn_cb_unwind(void) {
    while (tn_cb_top && tn_cb_top->guard == tn_guard) { tn_cb_top->frees = 0; tn_cb_leave(0); }
}

// What the copy of a function value has copied so far, old to new address: data that it reaches in two ways is
// copied once, and data that holds the function itself comes to an end. An open hash table; `first` is a small one
// on the stack of the copy, not freed: most copies are of a few values (a timer, a handler).
typedef struct { int64_t (*e)[2], n, cap; int64_t (*first)[2]; } tn_memo;
static int64_t *tn_memo_at(const tn_memo *m, int64_t v) {
    for (uint64_t i = ((uint64_t)v * 0x9E3779B97F4A7C15ull) >> 20;; i++) {
        int64_t *x = m->e[i & (uint64_t)(m->cap - 1)];
        if (!x[0] || x[0] == v) return x;
    }
}
static int64_t tn_memo_get(const tn_memo *m, int64_t v) { return m->cap ? tn_memo_at(m, v)[1] : 0; }
static void tn_memo_put(tn_memo *m, int64_t v, int64_t to) {
    if (2 * m->n >= m->cap) {
        tn_memo b = { 0, m->n, m->cap ? 2 * m->cap : 64, m->first };
        b.e = calloc((size_t)b.cap, sizeof *b.e);
        if (!b.e) tn_panic(10, 0, 0, 0);
        for (int64_t i = 0; i < m->cap; i++) if (m->e[i][0]) memcpy(tn_memo_at(&b, m->e[i][0]), m->e[i], sizeof *b.e);
        void *old = m->e;
        *m = b; // first: a stack overflow in free must not find the old one here
        if (old != (void *)m->first) free(old);
    }
    int64_t *x = tn_memo_at(m, v);
    m->n += !x[0];
    x[0] = v; x[1] = to;
}
typedef struct { tn_memo *memo; int n; int **ent; int *buf; int *ent0[8]; int buf0[48]; } tn_desc; // ent0, buf0: short ones need no malloc
// The number at *p, before e, after spaces; *p moves past it. Not strtol: texts of the program have no zero byte at
// their end, and what follows one in memory may be a digit.
static int64_t tn_next_num(const char **p, const char *e) {
    const char *q = *p;
    while (q < e && *q == ' ') q++;
    int neg = q < e && *q == '-';
    int64_t v = 0;
    for (q += neg; q < e && *q >= '0' && *q <= '9'; q++) v = v * 10 + (*q - '0');
    *p = q;
    return neg ? -v : v;
}
static void tn_desc_of(tn_desc *d, const tn_str *s) {
    int cnt = 1;
    d->memo = 0;
    for (int i = 0; i < s->len; i++) cnt += s->d[i] == '|';
    d->ent = cnt <= 8 ? d->ent0 : malloc(sizeof(int *) * (size_t)cnt);
    d->buf = s->len + 2 <= 48 ? d->buf0 : malloc(sizeof(int) * (size_t)(s->len + 2));
    if (!d->ent || !d->buf) tn_panic(10, 0, 0, 0);
    int k = 0, j = 0;
    const char *p = s->d, *e = s->d + s->len;
    // "compiled#interpreter" (src/conc.rs): the interpreter keeps value structs on the heap
    const char *h = memchr(p, '#', (size_t)s->len);
    if (h) { if (tn_conc_hook) p = h + 1; else e = h; }
    d->ent[k++] = d->buf;
    while (p < e) {
        if (*p == '|') { d->ent[k++] = d->buf + j; p++; }
        else if (*p == ' ') p++;
        else if (*p >= 'a' && *p <= 'z') d->buf[j++] = *p++;
        else { const char *q = p; d->buf[j++] = (int)tn_next_num(&q, e); p = q > p ? q : p + 1; }
    }
    d->n = k;
}
static void tn_desc_done(tn_desc *d) {
    if (d->ent != d->ent0) free(d->ent);
    if (d->buf != d->buf0) free(d->buf);
}
// What a copy holds, for an error in it (the value is too deep, no memory): the arena of the thread while the copy fills
// another one, an arena to free, the descriptor, its memo, a block of malloc. All but `up` may be null.
typedef struct tn_copy { const tn_arena *own; tn_arena *from; tn_desc *d; tn_memo *memo; void *block; struct tn_copy *up; } tn_copy;
#define TN_COPY(...) tn_copy copy_ = { __VA_ARGS__, .up = tn_copies }; tn_copies = &copy_
#define TN_COPIED() (tn_copies = copy_.up)
static void tn_leave_arena(tn_arena *a) {
    tn_chunk **c = &a->chunk;
    while (*c) c = &(*c)->before;
    *c = tn_left.chunk;
    tn_bigrec **r = &a->bigs;
    while (*r) r = &(*r)->next;
    *r = tn_left.bigs;
    tn_left.chunk = a->chunk; tn_left.bigs = a->bigs;
}
static void tn_leave_block(void *p) { if (p) { *(void **)p = tn_left_blocks; tn_left_blocks = p; } }
// Before the jump to what catches the error, while the frames of the copies are there. Not `frees`: in the handler of a
// stack overflow, where free may hang.
static void tn_copies_end(int frees) {
    for (tn_copy *c = tn_copies; c; c = c->up) {
        if (c->own) {
            tn_arena a;
            tn_arena_get(&a);
            tn_arena_set(c->own);
            if (frees) tn_arena_free(&a); else tn_leave_arena(&a);
        }
        if (!frees) {
            if (c->from) { tn_leave_arena(c->from); tn_leave_block(c->from); }
            if (c->d && c->d->ent != c->d->ent0) tn_leave_block(c->d->ent);
            if (c->d && c->d->buf != c->d->buf0) tn_leave_block(c->d->buf);
            if (c->memo && c->memo->e != c->memo->first) tn_leave_block(c->memo->e);
            tn_leave_block(c->block);
            continue;
        }
        if (c->from) { tn_arena_free(c->from); free(c->from); }
        if (c->d) tn_desc_done(c->d);
        if (c->memo && c->memo->e != c->memo->first) free(c->memo->e);
        free(c->block);
    }
    tn_copies = 0;
}
static void *tn_handle_take(void *h);
static int tn_plain(const tn_desc *d, int t) { return d->ent[t][0] == 'n' || d->ent[t][0] == 'h'; }
// The interpreter and compiled code both store pointers in fields and arrays at their native width.
// The runtime carries them in int64_t slots. Copy only the pointer bytes, even on wasm32.
static int64_t tn_ptr_get(const void *from) {
    void *p;
    memcpy(&p, from, sizeof p);
    return (int64_t)(uintptr_t)p;
}
static void tn_ptr_put(void *to, int64_t v) {
    void *p = (void *)(uintptr_t)v;
    memcpy(to, &p, sizeof p);
}
static int tn_desc_size(const tn_desc *d, int t) { return d->ent[t][0] == 'n' ? d->ent[t][1] : (int)sizeof(void *); }
static int64_t tn_cp_val(const tn_desc *d, int t, int64_t v);
// copies the item of type t at `from` to `to`, deeply, into the memory of this thread
static void tn_cp_item(const tn_desc *d, int t, char *to, const char *from) {
    if (tn_plain(d, t)) { memcpy(to, from, (size_t)tn_desc_size(d, t)); return; }
    tn_ptr_put(to, tn_cp_val(d, t, tn_ptr_get(from)));
}
static int64_t tn_cp_fields_at(const tn_desc *d, const int *y, int64_t v, char *p) {
    int z = y[0], n = y[1];
    memcpy(p, (char *)v, (size_t)z);
    for (int k = 0; k < n; k++) tn_cp_item(d, y[3 + 2 * k], p + y[2 + 2 * k], (char *)v + y[2 + 2 * k]);
    return (int64_t)p;
}
static int64_t tn_cp_fields(const tn_desc *d, const int *y, int64_t v) {
    char *p = tn_alloc(y[0]);
    if (d->memo) tn_memo_put(d->memo, v, (int64_t)p);
    return tn_cp_fields_at(d, y, v, p);
}
// A copy of the function value f and of what it captured, with `before` bytes in front of it.
static char *tn_cp_fn(int64_t f, int before, tn_memo *m) {
    int64_t first[16][2] = { { 0 } };
    tn_memo own = { first, 0, 16, first };
    tn_desc d;
    tn_desc_of(&d, *(tn_str **)((char *)f + 8));
    d.memo = m ? m : &own;
    TN_COPY(.d = &d, .memo = m ? 0 : &own);
    char *p = (char *)tn_alloc(before + d.ent[0][1]) + before;
    tn_memo_put(d.memo, f, (int64_t)p);
    tn_cp_fields_at(&d, d.ent[0] + 1, f, p);
    TN_COPIED();
    tn_desc_done(&d);
    if (own.e != first) free(own.e);
    return p;
}
static int64_t tn_cp_val(const tn_desc *d, int t, int64_t v) {
    const int *x = d->ent[t];
    if (tn_frozen((void *)v)) return v; // read only: shared as it is
    if (d->memo) { int64_t was = tn_memo_get(d->memo, v); if (was) return was; }
    switch (x[0]) {
    case 's': { tn_str *s = (tn_str *)v; return (int64_t)tn_mk(s->d, s->len); }
    case 'b': { void *p = tn_alloc(16); memcpy(p, (void *)v, 16); return (int64_t)p; }
    case 'f': return (int64_t)tn_cp_fn(v, 0, d->memo);
    case 'a': {
        tn_arr *a = (tn_arr *)v;
        int s = x[1], it = x[2];
        tn_arr *r = tn_arr_new(a->len, s, 0);
        if (d->memo) tn_memo_put(d->memo, v, (int64_t)r);
        if (tn_plain(d, it)) { if (a->len) memcpy(r->p, a->p, (size_t)a->len * (size_t)s); }
        else for (int64_t i = 0; i < a->len; i++) tn_cp_item(d, it, (char *)r->p + i * s, (char *)a->p + i * s);
        return (int64_t)r;
    }
    case 'm': {
        tn_map *m = (tn_map *)v;
        int k = x[1], it = x[2];
        tn_map *r = tn_map_new(m->len);
        if (d->memo) tn_memo_put(d->memo, v, (int64_t)r);
        for (int64_t i = 0; i < m->n; i++) {
            tn_ent *e = tn_map_nth(m, i);
            if (!e) continue;
            int64_t key = e->key, val = tn_plain(d, it) ? e->val : tn_cp_val(d, it, e->val);
            if (k == 1) key = (int64_t)tn_mk(((tn_str *)key)->d, ((tn_str *)key)->len);
            *(int64_t *)tn_map_put(r, key, k) = val;
        }
        return (int64_t)r;
    }
    case 'q': return (int64_t)tn_objc_take((void *)v, 0);
    case 'k': return (int64_t)tn_handle_take((void *)v);
    case 'r': return tn_cp_fields(d, x + 1, v);
    case 'e': {
        const int *y = x + 2;
        for (int32_t tag = *(int32_t *)v; tag > 0; tag--) y += 2 + 2 * y[1];
        return y[0] ? tn_cp_fields(d, y, v) : v;
    }
    default: return v;
    }
}

// Function values for C code that calls them on threads of its own (http, jobs, websocket): a copy in memory of
// its own, which is freed when its last user has dropped it.
typedef struct { tn_arena a; int64_t users, pad; } tn_given;
static void *tn_hand_in(void *f, tn_arena *mem, tn_arena *own) {
    tn_arena_set(mem);
    TN_COPY(.own = own);
    char *p = tn_cp_fn((int64_t)f, (int)sizeof(tn_given), 0);
    TN_COPIED();
    tn_given *g = (tn_given *)p - 1;
    tn_arena_give(&g->a, 0);
    g->users = 1;
    tn_arena_set(own);
    return p;
}
static void *tn_hand(void *f) {
    tn_arena own, mem;
    tn_arena_get(&own);
    tn_arena_small(&mem);
    char *p = tn_hand_in(f, &mem, &own);
    tn_arena *a = &((tn_given *)p - 1)->a;
    // a copy that fills a part of its one chunk is made again in a chunk of its size: C code may keep many of them
    // (a job for each of a million timers)
    size_t used = (size_t)(a->cur - (char *)(a->chunk + 1));
    if (a->chunk->before || a->bigs || used > 512) return p;
    tn_arena_sized(&mem, sizeof(tn_chunk) + used);
    char *q = tn_hand_in(f, &mem, &own);
    tn_arena *b = &((tn_given *)q - 1)->a;
    int fits = !b->chunk->before && !b->bigs;
    tn_arena gone = *(fits ? a : b); // the tn_given lies in it
    tn_arena_free(&gone);
    return fits ? q : p;
}
TN void tn_fn_keep(void *f) { __atomic_add_fetch(&((tn_given *)f - 1)->users, 1, __ATOMIC_RELAXED); }
TN void tn_fn_drop(void *f) {
    tn_given *g = (tn_given *)f - 1;
    if (__atomic_sub_fetch(&g->users, 1, __ATOMIC_ACQ_REL)) return;
    tn_arena a = g->a; // g lies in it
    tn_arena_free(&a);
}

// Errors of other threads: the JSON as it was raised there, with a note at the end of its message.
static void tn_reraise(char *json, const char *note) {
    snprintf(tn_err, sizeof tn_err, "%s", json);
    free(json);
    char *m = strstr(tn_err, "\"message\":\"");
    if (m && note) {
        char *q = m + 11;
        while (*q && *q != '"') q += *q == '\\' && q[1] ? 2 : 1;
        size_t k = strlen(note), rest = strlen(q);
        if (*q && (size_t)(q - tn_err) + k + rest + 1 < sizeof tn_err) { memmove(q + k, q, rest + 1); memcpy(q, note, k); }
    }
    tn_raise_placed();
}
__attribute__((noreturn, noinline, cold)) static void tn_conc_fail(const char *code, const char *m, int64_t line) {
    TN_IN_PART();
    snprintf(tn_err, sizeof tn_err, "{\"code\":\"%s\",\"message\":\"%s\",\"line\":%lld}", code, m, (long long)line);
    tn_raise();
}
// A line for a message: its number in its file, and that file unless it is the main one: `9 of data/shapes.fdg`. The
// names are those of "file" in errors, but of a full path (a package in ~/.fledge, say) only what follows the last `/`.
typedef struct { char d[160]; } tn_line_text;
static tn_line_text tn_line_of(int64_t line) {
    tn_line_text t;
    const char *name;
    long long n = tn_where(line, &name);
    if (n >> 24) n &= 0xFFFFFF; // no table of files: see `ln` in cgen.rs
    const char *from = "", *end = "";
    if (name) { // in quotes, and escaped as in JSON, which the message is too
        from = name + 1; end = strchr(name, '\n') - 1;
        if (*from == '/' || from[1] == ':') for (const char *p = from; p < end; p++) if (*p == '/') from = p + 1;
    }
    int k = (int)(end - from);
    snprintf(t.d, sizeof t.d, k > 0 && k < 120 ? "%lld of %.*s" : "%lld", n, k, from);
    return t;
}

// For the interpreter, which calls closures in its own way; tn_conc_stack: stack size of new threads.
TN_VAR size_t tn_conc_stack;
TN void tn_set_conc_hook(void (*f)(void *, int64_t, int64_t, int64_t, int64_t), int64_t stack) { tn_conc_hook = f; tn_conc_stack = (size_t)stack; }
// a closure made by src/conc.rs, with n values after itself
static void tn_call_cl(void *cl, int n, int64_t a, int64_t b, int64_t c) {
    if (tn_conc_hook) { tn_conc_hook(cl, n, a, b, c); return; }
    void *f = *(void **)cl;
    // the types of the functions that src/conc.rs makes (checked by -fsanitize=function): a line of
    // `parallel { }`, a task (the array for its result), a part of `parallel for` (from, to, its sums)
    if (n == 0) ((void (*)(void *))f)(cl);
    else if (n == 1) ((void (*)(void *, tn_arr *))f)(cl, (tn_arr *)a);
    else ((void (*)(void *, int64_t, int64_t, tn_arr *))f)(cl, a, b, (tn_arr *)c);
}

// What threads wait for, and finding deadlocks. tn_awake counts the threads that can go on: main, tasks that
// do not wait, and threads of modules. A thread that sleeps takes one away, a thread that wakes another adds
// one for it first. Who takes it to 0 found a deadlock: the main thread gets the error.
typedef struct tn_waiter {
    struct tn_waiter *next, *all;
    pthread_cond_t cv;
    pthread_mutex_t *mu;
    int woken, dead, role;
    void *slot;     // for a channel: owned by the waiter under mu until signalled
    const char *op;
    int64_t line, task;
} tn_waiter;
TN_VAR int64_t tn_awake TN_INIT(1);
TN_VAR pthread_mutex_t tn_dl_mu TN_INIT_SYNC(PTHREAD_MUTEX_INITIALIZER);
TN_VAR tn_waiter *tn_sleepers;
// A single snapshot for tn_tasks_over: a task can wake and park on another
// object while we walk the list. Transitions hold that object's mutex.
TN_VAR int tn_tasks_parked;
static void tn_waiter_signal(tn_waiter *w) {
    if (w->role == 1) __atomic_sub_fetch(&tn_tasks_parked, 1, __ATOMIC_SEQ_CST);
    __atomic_store_n(&w->woken, 1, __ATOMIC_RELAXED);
    __atomic_add_fetch(&tn_awake, 1, __ATOMIC_SEQ_CST);
    pthread_cond_signal(&w->cv);
}
TN_VAR char tn_dl_msg[2048];
TN_TLS(int, tn_role, )       // 0: main or a thread of a module, 1: a task, 2: a worker of `parallel`
#define tn_role TN_TL(tn_role)
TN_TLS(int64_t, tn_my_task, ) // line of the spawn of the task on this thread
#define tn_my_task TN_TL(tn_my_task)
static void tn_dl_found(tn_waiter *self) {
    pthread_mutex_lock(&tn_dl_mu);
    size_t k = (size_t)snprintf(tn_dl_msg, sizeof tn_dl_msg, "deadlock: every thread waits and none can go on:");
    tn_waiter *victim = 0;
    for (tn_waiter *w = tn_sleepers; w; w = w->all) {
        if (__atomic_load_n(&w->woken, __ATOMIC_RELAXED)) continue;
        if (!victim && w->role == 0) victim = w;
        if (k < sizeof tn_dl_msg - 400) {
            if (w->role == 1) k += (size_t)snprintf(tn_dl_msg + k, sizeof tn_dl_msg - k, " the task of spawn at line %s waits in %s at line %s;", tn_line_of(w->task).d, w->op, tn_line_of(w->line).d);
            else k += (size_t)snprintf(tn_dl_msg + k, sizeof tn_dl_msg - k, " %s waits in %s at line %s;", w->role ? "a worker" : "main", w->op, tn_line_of(w->line).d);
        }
    }
    if (k && tn_dl_msg[k - 1] == ';') tn_dl_msg[k - 1] = 0;
    if (!victim) victim = self;
    pthread_mutex_unlock(&tn_dl_mu);
    if (!victim) return; // a task ended and nobody can be told
    int other = !self || victim->mu != self->mu;
    if (other) pthread_mutex_lock(victim->mu);
    victim->dead = 1;
    tn_waiter_signal(victim);
    if (other) pthread_mutex_unlock(victim->mu);
}
// A task can park on a different channel for every value. Register it on its first
// wait and keep the entry until it ends, with woken set while it runs. The deadlock
// detector reads op, mu and line only after every thread has parked (tn_awake).
TN_TLS(tn_waiter, tn_task_waiter, )
#define tn_task_waiter TN_TL(tn_task_waiter)
static void tn_waiter_drop(tn_waiter *w) {
    pthread_mutex_lock(&tn_dl_mu);
    for (tn_waiter **q = &tn_sleepers; *q; q = &(*q)->all) if (*q == w) { *q = w->all; break; }
    pthread_mutex_unlock(&tn_dl_mu);
    pthread_cond_destroy(&w->cv);
    w->mu = 0;
}
// Sleeps in the list *l until woken; the caller holds mu. Returns 1 for a deadlock: then the caller unlocks mu
// and calls tn_dl_raise.
// Returns 2 if the waker completed the channel transfer under mu.
static int tn_sleep_slot(tn_waiter **l, pthread_mutex_t *mu, const char *op, int64_t line, void *slot) {
    tn_waiter local = {0};
    tn_waiter *w = tn_role == 1 ? &tn_task_waiter : &local;
    if (!w->mu) {
        pthread_cond_init(&w->cv, 0);
        w->role = tn_role; w->task = tn_my_task;
        pthread_mutex_lock(&tn_dl_mu);
        w->all = tn_sleepers;
        tn_sleepers = w;
        pthread_mutex_unlock(&tn_dl_mu);
    }
    w->mu = mu; w->op = op; w->line = line;
    w->next = 0; w->dead = 0; w->slot = slot;
    __atomic_store_n(&w->woken, 0, __ATOMIC_RELAXED);
    tn_waiter **p = l;
    while (*p) p = &(*p)->next;
    *p = w;
    if (w->role == 1) __atomic_add_fetch(&tn_tasks_parked, 1, __ATOMIC_SEQ_CST);
    if (__atomic_sub_fetch(&tn_awake, 1, __ATOMIC_SEQ_CST) == 0) tn_dl_found(w);
    while (!__atomic_load_n(&w->woken, __ATOMIC_RELAXED)) pthread_cond_wait(&w->cv, mu);
    if (w->dead) for (tn_waiter **q = l; *q; q = &(*q)->next) if (*q == w) { *q = w->next; break; }
    if (w == &local) tn_waiter_drop(w);
    return slot && !w->slot ? 2 : w->dead;
}
static int tn_sleep(tn_waiter **l, pthread_mutex_t *mu, const char *op, int64_t line) {
    return tn_sleep_slot(l, mu, op, line, 0);
}
__attribute__((noreturn)) static void tn_dl_raise(int64_t line) { tn_conc_fail("FDG1020", tn_dl_msg, line); }
// wakes the first waiter of *l, or all; the caller holds the mutex of the list
static void tn_wake(tn_waiter **l, int all) {
    while (*l) {
        tn_waiter *w = *l;
        *l = w->next;
        tn_waiter_signal(w);
        if (!all) break;
    }
}
// a thread that counted stops: a task at its end
static void tn_awake_less(void) {
    if (__atomic_sub_fetch(&tn_awake, 1, __ATOMIC_SEQ_CST) == 0) tn_dl_found(0);
}
static size_t tn_stack_size(void) {
#ifdef _WIN32
    size_t s = tn_conc_stack ? tn_conc_stack : (size_t)8 << 20;
#else
    struct rlimit r;
    size_t s = tn_conc_stack ? tn_conc_stack : getrlimit(RLIMIT_STACK, &r) == 0 && r.rlim_cur != RLIM_INFINITY && r.rlim_cur > 1 << 20 ? (size_t)r.rlim_cur : (size_t)8 << 20;
#endif
    return (s + 65535) & ~(size_t)65535;
}
#ifdef _WIN32
typedef struct { void *(*f)(void *); void *arg; } tn_start;
static DWORD WINAPI tn_thread_start(LPVOID x) {
    tn_start s = *(tn_start *)x;
    free(x);
    s.f(s.arg);
    return 0;
}
static int tn_thread(void *(*f)(void *), void *arg) {
    tn_start *s = malloc(sizeof *s);
    if (!s) return 0;
    s->f = f; s->arg = arg;
    tn_mt_now();
    HANDLE h = CreateThread(0, tn_stack_size(), tn_thread_start, s, STACK_SIZE_PARAM_IS_A_RESERVATION, 0);
    if (!h) { free(s); return 0; }
    CloseHandle(h);
    return 1;
}
// room on the stack for the exception handler after a stack overflow, as tn_thread_init
static void *tn_own_thread(void) {
    ULONG g = 65536;
    SetThreadStackGuarantee(&g);
    return 0;
}
static void tn_own_thread_end(void *alt) { (void)alt; tn_thread_memory(); }
#else
static int tn_thread(void *(*f)(void *), void *arg) {
    pthread_attr_t at;
    pthread_t t;
    pthread_attr_init(&at);
    pthread_attr_setdetachstate(&at, PTHREAD_CREATE_DETACHED);
    pthread_attr_setstacksize(&at, tn_stack_size());
    tn_mt_now();
    int r = pthread_create(&t, &at, f, arg);
    pthread_attr_destroy(&at);
    return r == 0;
}
static void *tn_own_thread(void) {
    tn_thread_init();
    return tn_alt_stack;
}
static void tn_own_thread_end(void *alt) {
    stack_t ss; memset(&ss, 0, sizeof ss);
    ss.ss_flags = SS_DISABLE;
    ss.ss_size = 65536; // macOS refuses 0 here too
    sigaltstack(tn_alt_before.ss_sp && !(tn_alt_before.ss_flags & SS_DISABLE) ? &tn_alt_before : &ss, 0);
    tn_alt_stack = 0;
    free(alt);
    tn_thread_memory();
}
#endif
TN void tn_thread_end(void) {
    tn_own_thread_end(tn_alt_stack);
    tn_awake_less();
}

// Mutexes that this thread holds, so that an error gives them free.
typedef struct tn_mx { pthread_mutex_t mu; int held; void *owner; tn_waiter *w; int64_t v[2]; tn_arena *a; } tn_mx;
TN_TLS(tn_mx *, tn_held, [64])
#define tn_held TN_TL(tn_held)
TN_TLS(int, tn_held_n, )
#define tn_held_n TN_TL(tn_held_n)
static void tn_mx_free(tn_mx *m) {
    pthread_mutex_lock(&m->mu);
    m->held = 0; m->owner = 0;
    tn_wake(&m->w, 0);
    pthread_mutex_unlock(&m->mu);
}
static int tn_held_now(void) { return tn_held_n; }
static void tn_unlock_to(int n) {
    while (tn_held_n > n) { tn_held_n--; if (tn_held_n < 64) tn_mx_free(tn_held[tn_held_n]); }
}
// Runs closure cl with n values; gives 0, or the error (malloc'd JSON) when it stopped with one.
static char *tn_run_guarded(void *cl, int n, int64_t a, int64_t b, int64_t c) {
    sigjmp_buf j, *volatile before = tn_guard;
    tn_doing w = {{0}, {0}}, *volatile outer = tn_doing_now, *volatile mine = &w;
    volatile int held = tn_held_n;
    void *volatile sides = tn_sides_now();
    // tn_guard is set only once j is filled in: the stack may end inside sigsetjmp, and the handler of the overflow
    // then has to use the guard before this one, not a jump buffer with what an earlier call left there
    if (sigsetjmp(j, 0)) {
        tn_guard = before;
        tn_caught();
        tn_unlock_to(held);
        tn_sides_back(sides);
        char *e = strdup(tn_err);
        tn_doing_now = outer;
        tn_work_end(mine);
        if (!e) tn_panic(10, 0, 0, 0);
        return e;
    }
    tn_guard = &j;
    tn_doing_now = &w;
    tn_call_cl(cl, n, a, b, c);
    tn_guard = before;
    tn_doing_now = outer;
    tn_work_end(&w);
    return 0;
}

// a hint to the core that this thread waits for another
// threads of job graphs that wait for a ready job and take parts of other groups meanwhile (tn_job_part)
TN_VAR int tn_graph_wait;
static inline void tn_pause(void) {
#if defined(__aarch64__)
    __asm__ volatile("yield");
#elif defined(__x86_64__) || defined(__i386__)
    __asm__ volatile("pause");
#endif
}
// A mutex that goes to the first thread that asks: the default of macOS is fair, which costs a call of the
// system on each contended lock.
static void tn_mutex_init(pthread_mutex_t *mu) {
#ifdef _WIN32
    InitializeSRWLock(mu);
#else
    pthread_mutexattr_t at;
    pthread_mutexattr_init(&at);
#if defined(__APPLE__) && defined(PTHREAD_MUTEX_POLICY_FIRSTFIT_NP)
    pthread_mutexattr_setpolicy_np(&at, PTHREAD_MUTEX_POLICY_FIRSTFIT_NP);
#endif
    pthread_mutex_init(mu, &at);
    pthread_mutexattr_destroy(&at);
#endif
}
// The pool of `parallel`: one worker per core but one, which take parts of the groups in a queue. The thread
// that starts a group works on it too, and helps with other groups while it waits for the last parts.
// The queue and the users of groups are under a spin lock, held for a few instructions; the mutex tn_q.mu is
// only for sleeping: workers without work (tn_q.work) and owners that wait for the last parts (tn_q.done).
// Both spin a while first, since waking a thread costs more than most parts of deep recursion.
// The cancellation request belongs to a spawn, including parts run by helpers.
// Save and restore it when a waiting thread helps an unrelated group.
TN_TLS(int *, tn_stop_request, )
#define tn_stop_request TN_TL(tn_stop_request)
TN_TLS(int, tn_fnest, ) // parallel for loops around this code that became groups
#define tn_fnest TN_TL(tn_fnest)
typedef struct tn_group {
    int *stop_request;
    struct tn_group *next;
    void *cl, *owner;
    int lines, keeps;
    int64_t lo, hi, parts, nred;
    tn_arr *accs;    // the sums of each part, as an array of nred items
    void **each;     // closures of the lines
    int64_t take, done, stop; // atomic: next part, parts done, first part that failed (or parts)
    int users;       // atomic: threads that may still take parts
    int nest;        // of `parallel { }` blocks around the lines, or of parallel for loops around the loop
    int64_t spread;  // parts of a loop are taken spread over the range: the first `spread` ones lie that far apart
    struct tn_stretch { int64_t next; char pad[56]; } *stretches; // with spread: the next part of each stretch, atomic
    int arrived;     // atomic: threads that took a part, which gives each its own stretch
    char *err;       // the error of part `stop`, under the spin lock
    tn_arena *loans; int nloans; // under the spin lock
    void *graph;     // a job graph: each part runs a job that is ready (tn_job_part)
} tn_group;
TN_VAR struct {
    pthread_mutex_t mu;
    pthread_cond_t work, done;
    tn_group *q;          // under the spin lock
    int spin;             // the spin lock
    int started, idle;    // idle: workers without a group (spinning or asleep), read as a hint
    int asleep, spinning, waiting; // atomic; waiting: owners asleep in tn_q.done
    int64_t posted;       // atomic: groups put in the queue so far
} tn_q TN_INIT_SYNC({ .mu = PTHREAD_MUTEX_INITIALIZER, .work = PTHREAD_COND_INITIALIZER, .done = PTHREAD_COND_INITIALIZER });
static void tn_q_lock(void) {
    while (__atomic_exchange_n(&tn_q.spin, 1, __ATOMIC_ACQUIRE))
        for (int k = 0; __atomic_load_n(&tn_q.spin, __ATOMIC_RELAXED); k++) {
            tn_pause();
            if (k > 256) { sched_yield(); k = 0; }
        }
}
static void tn_q_unlock(void) { __atomic_store_n(&tn_q.spin, 0, __ATOMIC_RELEASE); }
// tells the owners that wait that some group may be done; the caller changed the group with a SEQ_CST atomic
static void tn_q_wake_owners(void) {
    if (!__atomic_load_n(&tn_q.waiting, __ATOMIC_SEQ_CST)) return;
    pthread_mutex_lock(&tn_q.mu);
    pthread_cond_broadcast(&tn_q.done);
    pthread_mutex_unlock(&tn_q.mu);
}
// `parallel { }` blocks around the running code; deeper ones run their lines one after the other, so that deep
// recursion splits into pieces of some size, not at every call
TN_TLS(int, tn_nest, )
#define tn_nest TN_TL(tn_nest)
// from this depth on, the lines run as plain code (src/conc.rs asks with op 19): the same on every machine, so
// that errors read the same; 2^16 pieces are enough for 256 cores
#define TN_DEEP 16
static void tn_job_part(tn_group *g);
// 0 <= p <= parts. Both factors fit in uint64_t, even for the full range of a long.
// Unsigned multiplication also avoids a dependency on __muloti4 in Linux UBSan builds.
static inline int64_t tn_part_bound(const tn_group *g, int64_t p) {
    unsigned __int128 n = (uint64_t)g->hi - (uint64_t)g->lo;
    return (int64_t)(g->lo + (__int128)(n * (uint64_t)p / (uint64_t)g->parts));
}
static char *tn_part_guarded(tn_group *g, int64_t p) {
    if (g->graph) { tn_job_part(g); return 0; }
    if (g->lines) {
        int before = tn_nest;
        tn_nest = g->nest + 1;
        char *e = tn_run_guarded(g->each[p], 0, 0, 0, 0);
        tn_nest = before;
        return e;
    }
    int64_t a = tn_part_bound(g, p), b = tn_part_bound(g, p + 1);
    int before = tn_fnest;
    tn_fnest = g->nest + 1;
    char *e = tn_run_guarded(g->cl, 3, a, b, g->nred ? (int64_t)&g->accs[p] : 0);
    tn_fnest = before;
    return e;
}
// Takes parts of g until none is left. The owner keeps what its parts make in its own memory, another thread
// in a loan arena; parts that keep nothing give their memory back at once. A thread other than the owner is a
// user of g meanwhile, so g stays.
static void tn_work_on(tn_group *g) {
    int own = g->owner == (void *)&tn_held_n;
    tn_arena loan, mine;
    memset(&loan, 0, sizeof loan);
    int loaned = 0;
    // a worker that runs parts can go on (see tn_awake); the owner counts already, also while it waits for the
    // parts of others, so that a part that sleeps (in lock, receive) is no deadlock while others work
    if (!own) __atomic_add_fetch(&tn_awake, 1, __ATOMIC_SEQ_CST);
    int *previous_request = tn_stop_request;
    tn_stop_request = g->stop_request;
    tn_in_part++;
    int at = -1; // the stretch this thread takes from
    for (;;) {
        int64_t p = -1;
        if (g->stretches) {
            // the parts of its own stretch in order, then those of the others: a thread stays in its own pages
            int64_t per = g->parts / g->spread;
            if (at < 0) at = __atomic_fetch_add(&g->arrived, 1, __ATOMIC_RELAXED) % (int)g->spread;
            for (int64_t k = 0; k < g->spread && p < 0; k++) {
                int64_t q = __atomic_load_n(&g->stretches[at].next, __ATOMIC_RELAXED) < per ? __atomic_fetch_add(&g->stretches[at].next, 1, __ATOMIC_RELAXED) : per;
                if (q < per) p = at * per + q;
                else at = (int)((at + 1) % g->spread);
            }
            if (p < 0) break;
            __atomic_add_fetch(&g->take, 1, __ATOMIC_RELAXED); // for tn_take
        } else {
            p = __atomic_fetch_add(&g->take, 1, __ATOMIC_RELAXED);
            if (p >= g->parts) break;
        }
        char *err = 0;
        if (p < __atomic_load_n(&g->stop, __ATOMIC_RELAXED)) {
            if (g->keeps && !own) {
                // small at first: many parts of deep recursion keep little, and malloc keeps small blocks for reuse
                if (!loan.chunk) {
                    tn_chunk *c = tn_gspare_take(2);
                    if (c) { c->before = 0; loan.chunk = c; loan.cur = (char *)(c + 1); loan.end = c->end; loan.bigs = 0; loan.loans = 0; loan.dels = 0; }
                    else tn_arena_sized(&loan, TN_LOAN_FIRST);
                }
                tn_arena_get(&mine);
                tn_bigrec *before = loan.bigs;
                tn_arena_set(&loan);
                tn_loaning++;
                err = tn_part_guarded(g, p);
                tn_loaning--;
                tn_arena_give(&loan, before);
                tn_arena_set(&mine);
                loaned = 1;
            } else if (!g->keeps) {
                char *m = tn_mark();
                int64_t dels = tn_del_open();
                err = tn_part_guarded(g, p);
                tn_release(m);
                tn_del_close(dels);
            } else err = tn_part_guarded(g, p);
        }
        if (err) {
            tn_q_lock();
            if (p < g->stop) { free(g->err); g->err = err; __atomic_store_n(&g->stop, p, __ATOMIC_RELAXED); }
            else free(err);
            tn_q_unlock();
        }
        if (__atomic_add_fetch(&g->done, 1, __ATOMIC_SEQ_CST) == g->parts && !own) tn_q_wake_owners();
    }
    tn_in_part--;
    tn_stop_request = previous_request;
    if (!own) tn_awake_less();
    if (loaned && loan.chunk) {
        tn_q_lock();
        tn_arena *l = realloc(g->loans, sizeof(tn_arena) * (size_t)(g->nloans + 1));
        if (l) { g->loans = l; l[g->nloans++] = loan; }
        tn_q_unlock();
        if (!l) tn_arena_free(&loan);
    }
}
// a group with parts left, other than `not`, as a user; the caller holds the spin lock
static tn_group *tn_take(tn_group *not) {
    for (tn_group **p = &tn_q.q; *p;) {
        tn_group *g = *p;
        if (__atomic_load_n(&g->take, __ATOMIC_RELAXED) >= g->parts) { *p = g->next; continue; }
        // a thread inside a part (a job, a part of a loop) takes no job of a graph: that job could wait for the
        // part's own job to end, which needs this thread
        if (g != not && !(g->graph && tn_in_part)) { __atomic_add_fetch(&g->users, 1, __ATOMIC_ACQ_REL); return g; }
        p = &g->next;
    }
    return 0;
}
// the end of a user of g; g may be gone right after it, so the last user wakes the owners in any case
static void tn_unuse_group(tn_group *g) {
    if (__atomic_sub_fetch(&g->users, 1, __ATOMIC_SEQ_CST) == 0) tn_q_wake_owners();
}
static void *tn_worker(void *x) {
    (void)x;
    tn_own_thread();
    tn_role = 2;
    for (;;) {
        tn_q_lock();
        tn_group *g = tn_take(0);
        tn_q_unlock();
        if (g) {
            tn_work_on(g);
            tn_unuse_group(g);
            continue;
        }
        __atomic_add_fetch(&tn_q.idle, 1, __ATOMIC_RELAXED);
        int64_t seen = __atomic_load_n(&tn_q.posted, __ATOMIC_SEQ_CST);
        __atomic_add_fetch(&tn_q.spinning, 1, __ATOMIC_SEQ_CST);
        for (int k = 0; k < 4000 && __atomic_load_n(&tn_q.posted, __ATOMIC_ACQUIRE) == seen; k++) tn_pause();
        __atomic_sub_fetch(&tn_q.spinning, 1, __ATOMIC_SEQ_CST);
        if (__atomic_load_n(&tn_q.posted, __ATOMIC_SEQ_CST) == seen) {
            pthread_mutex_lock(&tn_q.mu);
            __atomic_add_fetch(&tn_q.asleep, 1, __ATOMIC_SEQ_CST);
            // a group posted after this test signals under tn_q.mu, so after this thread waits
            if (__atomic_load_n(&tn_q.posted, __ATOMIC_SEQ_CST) == seen) pthread_cond_wait(&tn_q.work, &tn_q.mu);
            __atomic_sub_fetch(&tn_q.asleep, 1, __ATOMIC_SEQ_CST);
            pthread_mutex_unlock(&tn_q.mu);
        }
        __atomic_sub_fetch(&tn_q.idle, 1, __ATOMIC_RELAXED);
    }
    return 0;
}
// Runs all parts of g with the pool. Raises the error of the first part that failed, after keeping what the
// others made.
TN_VAR pthread_once_t tn_q_once TN_INIT_SYNC(PTHREAD_ONCE_INIT);
static void tn_q_init(void) {
    tn_mutex_init(&tn_q.mu);
    __atomic_store_n(&tn_q.started, 1, __ATOMIC_RELAXED);
    for (int i = 1; i < tn_cores(); i++) tn_thread(tn_worker, 0);
}
static int tn_group_ended(tn_group *g) {
    return __atomic_load_n(&g->done, __ATOMIC_SEQ_CST) == g->parts && __atomic_load_n(&g->users, __ATOMIC_SEQ_CST) == 0;
}
static void tn_group_run(tn_group *g) {
    pthread_once(&tn_q_once, tn_q_init);
    g->owner = &tn_held_n;
    g->stop_request = tn_stop_request;
    g->stop = g->parts;
    tn_q_lock();
    tn_group **p = &tn_q.q;
    while (*p) p = &(*p)->next;
    *p = g;
    tn_q_unlock();
    __atomic_add_fetch(&tn_q.posted, 1, __ATOMIC_SEQ_CST);
    // wake sleeping workers for the parts that spinning ones do not take, not all
    int64_t want = g->parts - 1 - __atomic_load_n(&tn_q.spinning, __ATOMIC_SEQ_CST);
    if (want > 0 && __atomic_load_n(&tn_q.asleep, __ATOMIC_SEQ_CST) > 0) {
        pthread_mutex_lock(&tn_q.mu);
        for (int64_t i = 0; i < want && i < __atomic_load_n(&tn_q.asleep, __ATOMIC_RELAXED); i++) pthread_cond_signal(&tn_q.work);
        pthread_mutex_unlock(&tn_q.mu);
    }
    tn_work_on(g);
    // the last parts are often nearly done: a while before sleeping
    for (int k = 0; k < 4000 && !tn_group_ended(g); k++) tn_pause();
    tn_q_lock();
    for (tn_group **q = &tn_q.q; *q; q = &(*q)->next) if (*q == g) { *q = g->next; break; }
    tn_q_unlock();
    while (!tn_group_ended(g)) {
        tn_q_lock();
        tn_group *h = tn_take(g);
        tn_q_unlock();
        if (h) {
            tn_work_on(h);
            tn_unuse_group(h);
            continue;
        }
        pthread_mutex_lock(&tn_q.mu);
        // the last user and the last part change g, then see `waiting` and wake owners under tn_q.mu
        __atomic_add_fetch(&tn_q.waiting, 1, __ATOMIC_SEQ_CST);
        if (!tn_group_ended(g)) pthread_cond_wait(&tn_q.done, &tn_q.mu);
        __atomic_sub_fetch(&tn_q.waiting, 1, __ATOMIC_SEQ_CST);
        pthread_mutex_unlock(&tn_q.mu);
    }
    for (int i = 0; i < g->nloans; i++) {
        tn_lent *l = malloc(sizeof *l);
        if (!l) tn_panic(10, 0, 0, 0);
        l->a = g->loans[i];
        l->rec = tn_own_big(l, TN_LOAN);
        l->up = tn_loans;
        tn_loans = l;
    }
    free(g->loans);
    if (!g->err) return;
    if (g->accs) { free(g->accs[0].p); free(g->accs); } // the sums of tn_par_for: what catches the error goes on
    tn_reraise(g->err, 0);
}
// items lo to hi-1 of a parallel for on this thread; their sums go to acc, or are added to it when `add`
static void tn_par_more(void *cl, int64_t lo, int64_t hi, tn_arr *acc, tn_arr *more, int add) {
    if (!add || !acc) { tn_call_cl(cl, 3, lo, hi, (int64_t)acc); return; }
    memset(more->p, 0, (size_t)more->len * 8);
    tn_call_cl(cl, 3, lo, hi, (int64_t)more);
    for (int64_t k = 0; k < acc->len; k++) ((int64_t *)acc->p)[k] = (int64_t)((uint64_t)((int64_t *)acc->p)[k] + (uint64_t)((int64_t *)more->p)[k]);
}
// parallel for: items lo to hi-1, nred sums; gives the sums as an array, or null
static tn_arr *tn_par_for(int64_t lo, int64_t hi, void *cl, int64_t nred, int keeps) {
    __int128 n = (__int128)hi - lo;
    int64_t threads = tn_cores();
    // bit 0: a part keeps memory that it made; bit 1: it does in the interpreter, which has value structs on the heap;
    // bits above: a slot array is also read under another name (src/conc.rs), so one thread runs it
    int serial = keeps >> 2;
    keeps = (tn_conc_hook ? keeps >> 1 : keeps) & 1;
    // the sums start at 0: tn_arr_new does not clear, and an empty range must give 0, not what the memory held
    // In a part while no thread is idle, a loop runs here whole, unless it is one of the first log2(threads) + 6
    // levels of nested loops: those become groups all the same, which threads take as they end their parts (an
    // irregular tree of nested loops, bench/parallel utree, was 13% slower on 4 threads when they ran here whole;
    // with 3 levels more than parallel { } has, as good as C++ with oneTBB)
    int split = 6;
    for (int64_t t = threads - 1; t > 0; t >>= 1) split++;
    int one = n <= 0 || serial || threads < 2 || n < 2 || (tn_in_part && tn_fnest >= split && !__atomic_load_n(&tn_q.idle, __ATOMIC_RELAXED) && !__atomic_load_n(&tn_graph_wait, __ATOMIC_RELAXED));
    tn_arr *acc = 0;
    int64_t probe_t = 0, probe_done = 0;
    if (one || n >= 64) {
        acc = nred ? tn_arr_new(nred, 8, 0) : 0;
        if (acc) memset(acc->p, 0, (size_t)nred * 8);
        if (n <= 0) return acc;
        if (one) { tn_call_cl(cl, 3, lo, hi, (int64_t)acc); return acc; }
        // The first items, on this thread and timed (8, 16, ... until 10 us went by): the rest of a loop that takes
        // less than 50 us is not worth waking other threads for (bench/jobs ecs, a frame of 64 systems of 100k cheap
        // items each, was 3 times slower split)
        // A call stores its sums in acc, so each call after the first gets `more` and adds them.
        tn_arr *more = nred ? tn_arr_new(nred, 8, 0) : 0;
        int64_t start = tn_monotonic(), t = 0, done = 0;
        for (int64_t step = 8; done < n && t < 10000; step *= 2) {
            int64_t to = n - done < step ? (int64_t)n : done + step;
            tn_par_more(cl, lo + done, lo + to, acc, more, done > 0);
            done = to;
            t = tn_monotonic() - start;
        }
        lo += done; n -= done; probe_t = t; probe_done = done;
        if (n > 0 && (unsigned __int128)t * (unsigned __int128)n < (unsigned __int128)50000 * (unsigned __int128)done) { tn_par_more(cl, lo, hi, acc, more, 1); n = 0; }
        if (n == 0) return acc;
    }
    tn_group g;
    memset(&g, 0, sizeof g);
    g.cl = cl; g.lo = lo; g.hi = hi; g.nred = nred; g.keeps = keeps; g.nest = tn_fnest;
    // 8 parts a thread, 32 for a long loop: its items may differ much in cost, and the parts that are left at the end
    // are shorter then. A part of a short loop needs a thousand items or so to be worth taking (bench/jobs ecs: 64 loops
    // of 100k cheap items each at a time, 3 times slower with 32 parts a thread)
    g.parts = n < threads * 8 ? n : n >= threads * 32 * 1024 ? threads * 32 : threads * 8;
    // Items that cost much each (mandelbrot: 150 us a row) get parts of about 100 us, so that the end of the loop
    // waits for one short part rather than for one 8th of a thread's share (16000 rows on 4 threads: 0.63 -> 0.59 s)
    if (probe_done && probe_t / probe_done >= 1000) {
        int64_t want = (int64_t)((unsigned __int128)probe_t * (unsigned __int128)n / (unsigned __int128)probe_done / 100000);
        if (want > n) want = n;
        if (want > threads * 256) want = threads * 256;
        want -= want % threads;
        if (want > g.parts) g.parts = want;
    }
    // Threads that start side by side in fresh memory wait for each other in the kernel, which gives them its
    // pages (macOS: 4 times slower with 28 threads). So each thread takes the parts of a stretch of its own in order,
    // then helps with those of others (bench/parallel pmap, 100M items in fresh memory: 0.047 -> 0.031 s on 28 threads)
    struct tn_stretch stretches[TN_PARTS];
    if (g.parts % threads == 0 && g.parts > threads && threads <= TN_PARTS) {
        g.spread = threads;
        g.stretches = stretches;
        for (int64_t k = 0; k < threads; k++) stretches[k].next = 0;
    }
    int64_t *sums = 0;
    if (nred) {
        sums = calloc((size_t)(g.parts * nred), 8);
        g.accs = malloc(sizeof(tn_arr) * (size_t)g.parts);
        if (!sums || !g.accs) tn_panic(10, 0, 0, 0);
        for (int64_t p = 0; p < g.parts; p++) { g.accs[p].len = g.accs[p].cap = (int32_t)nred; g.accs[p].p = sums + p * nred; }
    }
    tn_group_run(&g); // frees the sums when it raises
    tn_arr *r = 0;
    if (nred) {
        r = tn_arr_new(nred, 8, 0);
        for (int64_t k = 0; k < nred; k++) {
            uint64_t s = acc ? (uint64_t)((int64_t *)acc->p)[k] : 0;
            for (int64_t p = 0; p < g.parts; p++) s += (uint64_t)sums[p * nred + k];
            ((int64_t *)r->p)[k] = (int64_t)s;
        }
        free(sums);
        free(g.accs);
    }
    return r;
}
// parallel { }: the lines run at the same time when workers are idle, else one after the other
static void tn_par_lines(tn_arr *lines, int keeps, const tn_str *at) {
    char *err = 0;
    int64_t bad = -1, n = lines->len;
    void **each = lines->p;
    int threads = tn_cores(), split = 3;
    for (int t = threads - 1; t > 0; t >>= 1) split++; // log2(threads) + 3 levels give work to idle threads
    if (threads < 2 || n < 2 || tn_nest >= split || (__atomic_load_n(&tn_q.started, __ATOMIC_RELAXED) && !__atomic_load_n(&tn_q.idle, __ATOMIC_RELAXED) && !__atomic_load_n(&tn_graph_wait, __ATOMIC_RELAXED))) {
        tn_nest++;
        for (int64_t p = 0; p < n && !err; p++) if ((err = tn_run_guarded(each[p], 0, 0, 0, 0))) bad = p;
        tn_nest--;
    } else {
        tn_group g;
        memset(&g, 0, sizeof g);
        g.lines = 1; g.keeps = (tn_conc_hook ? keeps >> 1 : keeps) & 1; g.each = each; g.parts = n; g.nest = tn_nest;
        sigjmp_buf j, *volatile before = tn_guard;
        void *volatile sides = tn_sides_now();
        if (sigsetjmp(j, 0) == 0) { tn_guard = &j; tn_group_run(&g); }
        else { tn_caught(); err = strdup(tn_err); bad = *(volatile int64_t *)&g.stop; tn_sides_back(sides); } // g changed after sigsetjmp
        tn_guard = before;
    }
    if (!err) return;
    // the line of the source of line `bad` of the block
    const char *s = at->d, *e = at->d + at->len;
    long long ln = 0;
    for (int64_t k = 0; k <= bad && s < e; k++) ln = tn_next_num(&s, e);
    char note[256];
    snprintf(note, sizeof note, " (in line %s, the first line of `parallel` that failed)", tn_line_of(ln).d);
    tn_reraise(err, note);
}

// Tasks: a thread each, from threads that ended a task less than a second ago when there are some.
typedef struct tn_task {
    struct tn_task *all, *next;
    void *cl;
    tn_arena a, ra;   // of the call, of the result
    tn_str *res_desc;
    int64_t line;
    int state;        // 0 runs, 1 done, 2 failed
    int waited, told, held; // held: failed, and the error is still to be told at the end
    int64_t seq;
    struct tn_task **at; // what points to it in the list of all
    int stop_request; // atomic, only the task decides how to finish
    tn_arr *res;
    char *err;
    tn_waiter *waiters;
} tn_task;
TN_VAR pthread_mutex_t tn_tk_mu TN_INIT_SYNC(PTHREAD_MUTEX_INITIALIZER); // of all tasks
TN_VAR pthread_cond_t tn_tk_cv TN_INIT_SYNC(PTHREAD_COND_INITIALIZER);
TN_VAR tn_task *tn_tasks, *tn_pending;
TN_VAR tn_task *tn_lone; // the oldest that failed and that nothing refers to any more: only its error can be the first
TN_VAR int64_t tn_task_seq;
TN_VAR int tn_tk_idle;
// Keeps the result of t, in `out`, in an arena of its own. Gives 0 or the error, as tn_run_guarded; the current arena is
// then the one before.
static char *tn_task_keeps(tn_task *t, tn_desc *d, const tn_arr *out) {
    sigjmp_buf j, *volatile before = tn_guard;
    tn_arena task, r;
    tn_arena_get(&task);
    if (sigsetjmp(j, 0)) {
        tn_guard = before;
        tn_caught();
        char *e = strdup(tn_err);
        if (!e) tn_panic(10, 0, 0, 0);
        return e;
    }
    tn_guard = &j;
    tn_arena_small(&r);
    tn_arena_set(&r);
    TN_COPY(.own = &task);
    tn_arr *x = tn_arr_new(1, tn_desc_size(d, 0), 0);
    tn_cp_item(d, 0, x->p, out->p);
    TN_COPIED();
    tn_guard = before;
    t->res = x;
    tn_arena_get(&t->ra);
    tn_arena_set(&task);
    return 0;
}
// The failed task t is held only for its error. Of all such tasks the oldest is told at the end; gives the one that is not
// needed, whose reference the caller gives back. Under tn_tk_mu.
static tn_task *tn_task_alone(tn_task *t) {
    tn_task *gone = tn_lone && tn_lone->seq < t->seq ? t : tn_lone;
    if (gone != t) tn_lone = t;
    if (gone) gone->held = 0;
    return gone;
}
// Gives back a reference of task x; 0 when it was the last one. Under the lock, as the task may end at the same time.
static int tn_task_less(void *x) {
    tn_task *t = x, *gone = 0;
    pthread_mutex_lock(&tn_tk_mu);
    int64_t left = __atomic_sub_fetch(&TN_HEAD(t)->refs, 1, __ATOMIC_ACQ_REL);
    if (left == 1 && t->held) gone = tn_task_alone(t);
    pthread_mutex_unlock(&tn_tk_mu);
    if (gone) tn_handle_drop(gone);
    return left != 0;
}
static void tn_task_body(tn_task *t) {
    tn_arena own, task;
    tn_arena_get(&own);
    tn_arena_set(&t->a);
    tn_role = 1;
    tn_my_task = t->line;
    tn_stop_request = &t->stop_request;
    tn_desc d;
    int has = t->res_desc->len > 0;
    if (has) tn_desc_of(&d, t->res_desc);
    tn_arr *out = has ? tn_arr_new(0, tn_desc_size(&d, 0), 0) : 0;
    char *err = tn_run_guarded(t->cl, 1, (int64_t)out, 0, 0);
    if (!err && has && out->len) err = tn_task_keeps(t, &d, out);
    tn_arena_get(&task);
    if (has) tn_desc_done(&d);
    tn_arena_set(&own);
    tn_arena_free(&task);
    pthread_mutex_lock(&tn_tk_mu);
    tn_stop_request = 0;
    if (tn_task_waiter.mu) tn_waiter_drop(&tn_task_waiter);
    t->err = err;
    t->state = err ? 2 : 1;
    tn_wake(&t->waiters, 1);
    tn_task *gone = t;
    if (err && !t->told) {
        // the error of a task that nobody waits for is told at the end, and only the first one: a program that runs for
        // long does not collect the others
        t->held = 1;
        gone = __atomic_load_n(&TN_HEAD(t)->refs, __ATOMIC_RELAXED) == 1 ? tn_task_alone(t) : 0;
    }
    pthread_mutex_unlock(&tn_tk_mu);
    tn_awake_less();
    if (gone) tn_handle_drop(gone); // a running task holds itself
}
static void *tn_task_thread(void *x) {
    void *alt = tn_own_thread();
    tn_task *t = x;
    for (;;) {
        tn_task_body(t);
        pthread_mutex_lock(&tn_tk_mu);
        tn_tk_idle++;
        // idle for a second at most
#ifdef _WIN32
        for (ULONGLONG until = GetTickCount64() + 1000, now; !tn_pending && (now = GetTickCount64()) < until;)
            if (!SleepConditionVariableSRW(&tn_tk_cv, &tn_tk_mu, (DWORD)(until - now), 0)) break;
#else
        struct timespec until;
        clock_gettime(CLOCK_REALTIME, &until);
        until.tv_sec += 1;
        while (!tn_pending && pthread_cond_timedwait(&tn_tk_cv, &tn_tk_mu, &until) == 0) {}
#endif
        t = tn_pending; // the spawn that put it there counted this thread as busy already
        if (t) tn_pending = t->next;
        else tn_tk_idle--;
        pthread_mutex_unlock(&tn_tk_mu);
        if (!t) { tn_own_thread_end(alt); return 0; }
    }
}
// in and out of the list of all tasks, under tn_tk_mu
static void tn_task_link(tn_task *t) {
    t->all = tn_tasks;
    t->at = &tn_tasks;
    if (t->all) t->all->at = &t->all;
    tn_tasks = t;
}
static void tn_task_end(tn_task *t) {
    pthread_mutex_lock(&tn_tk_mu);
    if (t->at) {
        *t->at = t->all;
        if (t->all) t->all->at = t->at;
    }
    pthread_mutex_unlock(&tn_tk_mu);
    tn_arena_free(&t->ra);
    free(t->err);
}
// Gives back the references of failed tasks whose error is told or was seen; `but` stays, its error is still read.
static void tn_tasks_told(const tn_task *but) {
    tn_task *gone = 0;
    pthread_mutex_lock(&tn_tk_mu);
    if (tn_lone && tn_lone->told) tn_lone = 0;
    for (tn_task *t = tn_tasks; t; t = t->all) {
        if (!t->held || !t->told || t == but) continue;
        t->held = 0;
        t->next = gone;
        gone = t;
    }
    pthread_mutex_unlock(&tn_tk_mu);
    for (tn_task *t = gone, *n; t; t = n) { n = t->next; tn_handle_drop(t); }
}
static tn_task *tn_spawn(void *cl, const tn_str *env, tn_str *res, int64_t line) {
    tn_task *t = tn_handle(sizeof *t, TN_H_TASK);
    t->line = line; t->res_desc = res;
    // the closure and the arguments in it, copied into the memory of the task
    tn_desc d;
    tn_desc_of(&d, env);
    tn_arena own;
    tn_arena_get(&own);
    memset(&t->a, 0, sizeof t->a);
    tn_arena_set(&t->a);
    TN_COPY(.own = &own, .d = &d);
    t->cl = (void *)tn_cp_val(&d, 0, (int64_t)cl);
    TN_COPIED();
    tn_arena_give(&t->a, 0);
    tn_arena_set(&own);
    tn_desc_done(&d);
    __atomic_add_fetch(&tn_awake, 1, __ATOMIC_SEQ_CST);
    tn_handle_more(t); // the task's own, while it runs
    pthread_mutex_lock(&tn_tk_mu);
    t->seq = ++tn_task_seq;
    tn_task_link(t);
    int ok = 1;
    if (tn_tk_idle > 0) {
        tn_tk_idle--;
        tn_task **p = &tn_pending;
        while (*p) p = &(*p)->next;
        *p = t;
        pthread_cond_signal(&tn_tk_cv);
    } else ok = tn_thread(tn_task_thread, t);
    pthread_mutex_unlock(&tn_tk_mu);
    if (!ok) {
        __atomic_sub_fetch(&tn_awake, 1, __ATOMIC_SEQ_CST);
        tn_arena_free(&t->a);
        tn_handle_drop(t);
        tn_conc_fail("FDG1021", "the system gives no more threads for spawn", line);
    }
    return t;
}
// Order requests with publication of the result. A request never changes
// the result or releases the task's arena on behalf of the running task.
static int tn_task_cancel(tn_task *t) {
    pthread_mutex_lock(&tn_tk_mu);
    int first = !t->state && !__atomic_exchange_n(&t->stop_request, 1, __ATOMIC_RELEASE);
    pthread_mutex_unlock(&tn_tk_mu);
    return first;
}
static void tn_task_error(tn_task *t) {
    char note[256];
    snprintf(note, sizeof note, " (in the task of `spawn` at line %s)", tn_line_of(t->line).d);
    char *e = strdup(t->err);
    if (!e) tn_panic(10, 0, 0, 0);
    tn_reraise(e, note);
}
// the result of t, as an array of one item in the memory of this thread (null for a task without one)
static tn_arr *tn_wait(tn_task *t, const tn_str *desc, int64_t line) {
    pthread_mutex_lock(&tn_tk_mu);
    while (!t->state) {
        if (tn_sleep(&t->waiters, &tn_tk_mu, "wait", line)) { pthread_mutex_unlock(&tn_tk_mu); tn_dl_raise(line); }
    }
    t->waited = 1;
    int held = t->held;
    t->held = 0;
    if (tn_lone == t) tn_lone = 0;
    pthread_mutex_unlock(&tn_tk_mu);
    if (held) tn_handle_drop(t); // the caller has a reference too
    if (t->state == 2) tn_task_error(t);
    if (!desc->len || !t->res) return 0;
    tn_desc d;
    tn_desc_of(&d, desc);
    TN_COPY(.d = &d);
    tn_arr *r = (tn_arr *)tn_cp_val(&d, 0, (int64_t)t->res);
    TN_COPIED();
    tn_desc_done(&d);
    return r;
}
// at the end of main and of each test: waits for all tasks, and reports an error that no `wait` saw
static void tn_join_all(int64_t line) {
    pthread_mutex_lock(&tn_tk_mu);
    tn_task *slept = 0; // held until the walk is over: a task leaves the list when its last reference goes
    int dead = 0;
    for (tn_task *t = tn_tasks; t && !dead; t = t->all) {
        if (t->state || t->told) continue;
        tn_handle_more(t);
        while (!t->state && !t->told && !dead) dead = tn_sleep(&t->waiters, &tn_tk_mu, "the wait for all tasks at the end", line);
        t->next = slept;
        slept = t;
    }
    if (dead) for (tn_task *u = tn_tasks; u; u = u->all) u->told = 1; // these never end
    pthread_mutex_unlock(&tn_tk_mu);
    for (tn_task *t = slept, *n; t; t = n) { n = t->next; tn_handle_drop(t); }
    if (dead) tn_dl_raise(line);
    pthread_mutex_lock(&tn_tk_mu);
    tn_task *bad = 0;
    for (tn_task *t = tn_tasks; t; t = t->all) {
        if (t->state == 2 && !t->waited && !t->told) bad = t; // the list is newest first
        t->told = 1;
    }
    pthread_mutex_unlock(&tn_tk_mu);
    tn_tasks_told(bad);
    if (bad) tn_task_error(bad);
}

// After an error that ended a test or the initial values of a library: waits until its tasks are over, so that what
// they read can be set again or freed. Nothing is reported; the error comes first. A task that sleeps is over when all
// that are left sleep: nobody can wake them. 0 when a task still runs after 10 seconds.
TN int tn_tasks_over(void) {
    for (int64_t until = tn_monotonic() + 10000000000LL;; sched_yield()) {
        int runs = 0;
        pthread_mutex_lock(&tn_tk_mu);
        for (tn_task *t = tn_tasks; t; t = t->all) runs += !t->state;
        int over = runs == __atomic_load_n(&tn_tasks_parked, __ATOMIC_SEQ_CST);
        if (over) for (tn_task *t = tn_tasks; t; t = t->all) t->told = 1;
        pthread_mutex_unlock(&tn_tk_mu);
        if (over) tn_tasks_told(0);
        if (over || tn_monotonic() > until) return over;
    }
}

// Bounded multi-producer, multi-consumer queue based on D. Vyukov's algorithm. A producer
// reserves a position at tail, a consumer at head. A cell starts free at sequence 0. Filling it
// adds 1 and emptying it advances to the next multiple of 2 * cap. Release and acquire on the
// sequence protect the slot, including ownership of the copied value's arena.
// The low bit of tail closes the channel against new reservations. Receivers drain earlier
// reservations even when the sender is still writing. Only sleeping, waking and closing need mu.
typedef struct { int64_t v[2]; tn_arena *a; } tn_slot;
typedef struct { uint64_t seq; tn_slot s; } tn_cell;
typedef struct { tn_waiter *list; int asleep, awake; } tn_chan_side; // asleep: how many are in list, or about to be
typedef struct {
    pthread_mutex_t mu;
    uint64_t cap, mask; // mask: cap - 1 when cap is a power of two, else 0
    int spin;           // nonzero on multiple cores, their count on Apple silicon
    tn_cell *ring;
    char pad0[128];     // what senders and receivers change lies on lines of its own
    uint64_t tail;      // 2 * values sent, + 1 when closed
    char pad1[128];
    uint64_t head;      // values received
#if defined(__APPLE__) && defined(__aarch64__)
    // Reuse the gap before the waiters without growing a channel.
    char pad2[128 - 4 * sizeof(uint64_t)];
    uint64_t last_pos[2], last_ns[2];
#else
    char pad2[128];
#endif
    tn_chan_side side[2];    // who waits to receive, and to send
} tn_chan;
// Store each sequence relative to its cell's first turn. A new channel can use zeroed pages
// without writing every cell of a large, mostly empty ring.
static tn_cell *tn_chan_cell(tn_chan *c, uint64_t *turn) {
    uint64_t pos = *turn >> 1;
    uint64_t index = c->mask || c->cap == 1 ? pos & c->mask : pos % c->cap;
    *turn -= 2 * index;
    return &c->ring[index];
}
static tn_chan *tn_chan_new(int64_t n, int64_t line) {
    if (n < 1 || n > INT32_MAX) {
        char m[120];
        snprintf(m, sizeof m, "a channel holds 1 or more values, got %lld", (long long)n);
        tn_conc_fail("FDG1005", m, line);
    }
    tn_chan *c = tn_handle(sizeof *c, TN_H_CHAN);
    c->ring = calloc((size_t)n, sizeof(tn_cell));
    if (!c->ring) tn_panic(10, line, 0, 0);
    tn_mutex_init(&c->mu);
    c->cap = (uint64_t)n;
    c->mask = n & (n - 1) ? 0 : (uint64_t)n - 1;
#if defined(__APPLE__) && defined(__aarch64__)
    // Spawned tasks may run on different cores even when FLEDGE_THREADS
    // disables the helpers of the parallel pool.
    long cores = sysconf(_SC_NPROCESSORS_ONLN);
    c->spin = cores > 1 && cores <= INT32_MAX ? (int)cores : 0;
#else
    c->spin = tn_cores() > 1;
#endif
    return c;
}
#define TN_SEARCH 4
// On Apple silicon a short yield loop lets many peers retry before the owner
// publishes the slot. Back off only after failed reservations.
#if defined(__APPLE__) && defined(__aarch64__)
enum { TN_CHAN_FIRST = 128, TN_CHAN_LIMIT = 32768 };
#else
enum { TN_CHAN_FIRST = 1, TN_CHAN_LIMIT = 64 };
#endif
// Join the shared search after three lost reservations on a busy side.
// Large rings can also let a burst run before retrying. The final try
// under mu never gives up on contention before sleeping.
#if defined(__APPLE__) && defined(__aarch64__)
enum { TN_CHAN_BURST = 16, TN_CHAN_BUFFER = 4 * TN_CHAN_BURST };
// Consecutive operations by this thread, not reservations. Sending a
// reply breaks a run of receives and conversely. Wrap only resets a hint.
typedef struct {
    uint64_t run[2], last_ns;
    uintptr_t last_channel;
    unsigned history; // one bit per operation, newest first from the low end (put = 1)
    int contended;
} tn_chan_flow;
TN_TLS(tn_chan_flow, tn_chan_local, )
#define tn_chan_local TN_TL(tn_chan_local)
static inline void tn_chan_op(int put) {
    tn_chan_flow *t = &tn_chan_local;
    t->run[!put] = 0;
    t->run[put]++;
    t->history = (t->history << 1) | put;
    t->contended = 0;
}
#else
static inline void tn_chan_op(int put) { (void)put; }
#endif
static int tn_chan_busy(tn_chan *c, int put, int k) {
    if (k < 512) return 0;
#if defined(__APPLE__) && defined(__aarch64__)
    if (c->cap >= TN_CHAN_BUFFER) {
        tn_chan_local.contended = 1;
        return 1;
    }
#endif
    tn_chan_side *w = &c->side[put];
    return __atomic_load_n(&w->awake, __ATOMIC_RELAXED) + __atomic_load_n(&w->asleep, __ATOMIC_RELAXED) >= TN_SEARCH;
}
// 1: s is in the channel; 0: full or busy; -1: it is closed
static int tn_chan_put(tn_chan *c, const tn_slot *s, int optimistic) {
    uint64_t t = __atomic_load_n(&c->tail, __ATOMIC_RELAXED);
    for (int k = TN_CHAN_FIRST;; ) {
        if (t & 1) return -1;
        uint64_t turn = t;
        tn_cell *x = tn_chan_cell(c, &turn);
        int64_t d = (int64_t)(__atomic_load_n(&x->seq, __ATOMIC_ACQUIRE) - turn);
        if (!d) {
            if (__atomic_compare_exchange_n(&c->tail, &t, t + 2, 1, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) {
                x->s = *s;
                __atomic_store_n(&x->seq, turn + 1, __ATOMIC_RELEASE);
                return 1;
            }
            if (optimistic && tn_chan_busy(c, 1, k)) return 0;
            for (int i = 0; i < k; i++) tn_pause();
            if (k < TN_CHAN_LIMIT) k *= 2;
            t = __atomic_load_n(&c->tail, __ATOMIC_RELAXED);
        } else {
            uint64_t u = __atomic_load_n(&c->tail, __ATOMIC_RELAXED);
            if (d < 0 && u == t) return 0;
            t = u;
        }
    }
}
// 1: *s is the next value; 0: empty or busy; -1: there is none and the channel is closed
static int tn_chan_take(tn_chan *c, tn_slot *s, int optimistic) {
    uint64_t h = __atomic_load_n(&c->head, __ATOMIC_RELAXED);
    for (int k = TN_CHAN_FIRST;; ) {
        uint64_t turn = 2 * h + 1;
        tn_cell *x = tn_chan_cell(c, &turn);
        int64_t d = (int64_t)(__atomic_load_n(&x->seq, __ATOMIC_ACQUIRE) - turn);
        if (!d) {
            if (__atomic_compare_exchange_n(&c->head, &h, h + 1, 1, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) {
                *s = x->s;
                __atomic_store_n(&x->seq, turn - 1 + 2 * c->cap, __ATOMIC_RELEASE);
                return 1;
            }
            if (optimistic && tn_chan_busy(c, 0, k)) return 0;
            for (int i = 0; i < k; i++) tn_pause();
            if (k < TN_CHAN_LIMIT) k *= 2;
            h = __atomic_load_n(&c->head, __ATOMIC_RELAXED);
        } else {
            uint64_t u = __atomic_load_n(&c->head, __ATOMIC_RELAXED);
            if (d < 0 && u == h) return __atomic_load_n(&c->tail, __ATOMIC_ACQUIRE) == 2 * h + 1 ? -1 : 0;
            h = u;
        }
    }
}
// After something happened that a thread of side `put` may wait for (a value came, a place got free).
// Why no wake-up is lost. Let E be such an event; a thread S of that side sleeps or is about to.
//  - A thread goes to sleep with: asleep + 1, awake - 1, fence, try again, and only then it sleeps. Here: E, fence,
//    then asleep and awake are read. Of two fences one comes first. If it is the one of S, we see its asleep; if it
//    is ours, the second try of S sees E. mu is held from the count to the sleep, so S is in `list` when we look.
//  - We wake nobody when asleep > 0 but awake > 0: some thread A is looking for work and has not yet done its
//    awake - 1 as we see it. If A then goes to sleep, its fence comes after ours, and its second try sees E.
//    If A finds something, perhaps not what E brought, it calls this function itself after its awake - 1, and what
//    E brought is then still there for the next one, or somebody took it.
//  - A thread that is woken counts as awake from the moment it is woken, so the second case holds for it too.
//  - If the cell at the head is claimed but not written yet, the thread that writes it calls this function after it.
static void tn_chan_tell(tn_chan *c, int put) {
    tn_chan_side *w = &c->side[put];
    __atomic_thread_fence(__ATOMIC_SEQ_CST);
    if (TN_LIKELY(!__atomic_load_n(&w->asleep, __ATOMIC_RELAXED)) || __atomic_load_n(&w->awake, __ATOMIC_RELAXED)) return;
    pthread_mutex_lock(&c->mu);
    uint64_t t = put ? __atomic_load_n(&c->tail, __ATOMIC_RELAXED) & ~(uint64_t)1 : 2 * __atomic_load_n(&c->head, __ATOMIC_RELAXED) + 1;
    tn_cell *cell = tn_chan_cell(c, &t);
    if (w->list && !__atomic_load_n(&w->awake, __ATOMIC_RELAXED) && (int64_t)(__atomic_load_n(&cell->seq, __ATOMIC_ACQUIRE) - t) >= 0) {
        // While the waiter sleeps we own its slot. Complete its operation in the
        // normal queue order, so its peer can make progress before it runs again.
        if (c->cap == 1 && !w->list->next) {
            tn_slot *s = w->list->slot;
            if ((put ? tn_chan_put(c, s, 0) : tn_chan_take(c, s, 0)) > 0) w->list->slot = 0;
        }
        __atomic_add_fetch(&w->awake, 1, __ATOMIC_RELAXED); // for the thread that wakes
        __atomic_sub_fetch(&w->asleep, 1, __ATOMIC_RELAXED);
        tn_wake(&w->list, 0);
    }
    pthread_mutex_unlock(&c->mu);
}
// How long a thread looks again before it sleeps: some 20 us. `pause` takes ten times as long as `yield` or more. Only
// a few threads of a side do so at a time, and none on a single core, where the other side cannot run meanwhile.
#define TN_ROUNDS 200
#if defined(__x86_64__) || defined(__i386__)
#define TN_PAUSES 3
#else
#define TN_PAUSES 32
#endif
#if defined(__APPLE__) && defined(__aarch64__)
// A fast stream can keep both ends polling after almost every message.
// If this side has made a burst of progress since its last wait, let the
// other threads run for at most half a buffer at the observed rate.
// These samples can race or belong to different waits. They only affect
// one bounded delay, never a reservation, notification or decision to park.
static int tn_chan_rest(tn_chan *c, int put) {
    tn_chan_side *w = &c->side[put];
    if (!c->spin || c->cap < TN_CHAN_BUFFER || __atomic_load_n(&w->awake, __ATOMIC_RELAXED)
            || __atomic_load_n(&w->asleep, __ATOMIC_RELAXED)) return 0;
    // A burst followed by a reply is latency sensitive. Require several
    // buffers of one-way traffic unless this operation repeatedly lost
    // its reservation to peers that can continue making progress.
    if (!tn_chan_local.contended && tn_chan_local.run[put] < 4 * c->cap) return 0;
    uint64_t tail = __atomic_load_n(&c->tail, __ATOMIC_RELAXED);
    if (tail & 1) return 0;
    uint64_t pos = put ? tail >> 1 : __atomic_load_n(&c->head, __ATOMIC_RELAXED);
    uint64_t now = (uint64_t)tn_monotonic();
    uint64_t count = pos - __atomic_load_n(&c->last_pos[put], __ATOMIC_RELAXED);
    uint64_t last = __atomic_load_n(&c->last_ns[put], __ATOMIC_RELAXED);
    __atomic_store_n(&c->last_pos[put], pos, __ATOMIC_RELAXED);
    __atomic_store_n(&c->last_ns[put], now, __ATOMIC_RELAXED);
    // Ignore stale samples. With elapsed below 1 ms and cap <= INT32_MAX
    // the product fits even for the largest channel.
    uint64_t elapsed = now - last;
    if (!last || !elapsed || elapsed >= 1000000 || count < TN_CHAN_BURST || count > INT32_MAX) return 0;
    uint64_t delay = elapsed * c->cap / count / 2;
    if (!delay) return 0;
    struct timespec ts = { 0, (long)(delay < 50000 ? delay : 50000) };
    nanosleep(&ts, 0);
    return 1;
}

// Receivers that send a reply between reads can keep putting one another
// to sleep. Give a sole receiver a little longer on a busy channel when
// the threads can run together. The hints only affect polling.
// Keep one normal retry under mu before parking, as for any other wait.
static int tn_chan_retry_receive(tn_chan *c, tn_slot *s, tn_chan_side *w) {
    // Require two consecutive send/receive turns. A stream, even one
    // ending with a single reply, goes straight to the normal wait.
    tn_chan_flow *t = &tn_chan_local;
    if ((t->history & 0xfu) != 0xau || t->contended
            || __atomic_load_n(&w->awake, __ATOMIC_RELAXED) != 1
            || __atomic_load_n(&w->asleep, __ATOMIC_RELAXED)) return 0;
    // Include sleeping tasks so a long chain of senders can yield cores.
    int64_t active = __atomic_load_n(&tn_awake, __ATOMIC_RELAXED);
    if (active > c->spin || __atomic_load_n(&tn_tasks_parked, __ATOMIC_RELAXED) > c->spin - active) return 0;
    enum { budget_ns = 8000 };
    uint64_t start = (uint64_t)tn_monotonic();
    // Never dereference a remembered address. Reuse can at most
    // give a new channel the same bounded retry.
    uint64_t last = t->last_channel == (uintptr_t)c ? t->last_ns : 0;
    t->last_channel = (uintptr_t)c;
    t->last_ns = start;
    // Give the peer roughly a wake-up interval when recent waits have
    // followed one another closely. Cap the retries even if the clock stalls.
    if (!last || start - last >= 32 * budget_ns) return 0;
    for (int k = 0; k < 16 * TN_ROUNDS; k++) {
        for (int i = 0; i < TN_PAUSES; i++) tn_pause();
        int r = tn_chan_take(c, s, 1);
        if (r || t->contended) return r;
        if ((k & 31) == 31 && ((uint64_t)tn_monotonic() - start >= budget_ns
                || __atomic_load_n(&w->awake, __ATOMIC_RELAXED) > 1)) break;
    }
    return 0;
}
#endif
// Puts (put) or takes *s, and waits until that is possible. -1: the channel is closed; -2: a deadlock.
static int tn_chan_wait(tn_chan *c, tn_slot *s, int put, int64_t line) {
    tn_chan_side *w = &c->side[put];
#if defined(__APPLE__) && defined(__aarch64__)
    // Not registered yet: no thread relies on us to wake another waiter.
    if (tn_chan_rest(c, put)) {
        int got = put ? tn_chan_put(c, s, 1) : tn_chan_take(c, s, 1);
        if (got) return got;
    }
#endif
    int r = 0, spin = __atomic_add_fetch(&w->awake, 1, __ATOMIC_RELAXED) <= TN_SEARCH && c->spin;
    for (;;) {
        // a channel that is full or empty often is not for long, and sleeping costs two calls of the system
        for (int k = 0; k < TN_ROUNDS && !r && spin; k++) {
            for (int i = 0; i < TN_PAUSES; i++) tn_pause();
            r = put ? tn_chan_put(c, s, 1) : tn_chan_take(c, s, 1);
        }
#if defined(__APPLE__) && defined(__aarch64__)
        if (spin && !r && !put) r = tn_chan_retry_receive(c, s, w);
#endif
        int late = 0, dead = 0;
        if (r) __atomic_sub_fetch(&w->awake, 1, __ATOMIC_RELAXED);
        else {
            pthread_mutex_lock(&c->mu);
            __atomic_add_fetch(&w->asleep, 1, __ATOMIC_RELAXED);
            __atomic_sub_fetch(&w->awake, 1, __ATOMIC_RELAXED);
            __atomic_thread_fence(__ATOMIC_SEQ_CST);
            r = put ? tn_chan_put(c, s, 0) : tn_chan_take(c, s, 0);
            // a closed channel gets no more values, but one may still be on its way into its cell
            late = !r && __atomic_load_n(&c->tail, __ATOMIC_RELAXED) & 1;
            int parked = !r && !late ? tn_sleep_slot(&w->list, &c->mu, put ? "send" : "receive", line, s) : 0;
            dead = parked == 1;
            if (r || late || dead) __atomic_sub_fetch(&w->asleep, 1, __ATOMIC_RELAXED); // else who woke this thread did it
            if (parked == 2) {
                __atomic_sub_fetch(&w->awake, 1, __ATOMIC_RELAXED);
                r = 1;
            }
            if (late) __atomic_add_fetch(&w->awake, 1, __ATOMIC_RELAXED);
            pthread_mutex_unlock(&c->mu);
        }
        if (dead) return -2;
        if (r) { tn_chan_tell(c, put); return r; } // there may be work for one more
        if (late) sched_yield(); // the sender that is not done may need this core
        spin = c->spin;
    }
}
// a copy of the item at p, of type 0 of d, for another thread
// A value struct or enum of more than 16 bytes (`n Z`, see src/conc.rs) is kept in a box of its own in a slot.
static int tn_boxed(const tn_desc *d, int t) { return d->ent[t][0] == 'n' && d->ent[t][1] > 16; }
// An array of plain items whose data is a block of its own (more than TN_SMALL bytes, listed by the record of a
// release) can give that block to another array: its own record then frees nothing.
static int tn_movable(const tn_desc *d, int t, const tn_arr *a) {
    const int *x = d->ent[t];
    return x[0] == 'a' && tn_plain(d, x[2]) && a && !tn_frozen(a) && (int64_t)a->cap * x[1] > TN_SMALL;
}
static tn_arr *tn_take_data(tn_arr *a, int size) {
    tn_arr *h = tn_alloc(sizeof(tn_arr));
    *h = *a;
    tn_own_big(h, size);
    a->len = a->cap = 0;
    a->p = 0;
    return h;
}
// a copy of the item at p; with `move`, an array of plain items that the sender does not use any more gives its data
static tn_slot tn_slot_of(tn_desc *d, const void *p, int move) {
    tn_slot s;
    memset(&s, 0, sizeof s);
    if (tn_plain(d, 0) && !tn_boxed(d, 0)) { memcpy(s.v, p, (size_t)tn_desc_size(d, 0)); return s; }
    if (!tn_boxed(d, 0) && tn_frozen(*(void *const *)p)) { s.v[0] = tn_ptr_get(p); return s; } // shared as it is
    tn_arena own, a;
    s.a = malloc(sizeof(tn_arena)); // first: without memory there is no arena that is lost
    if (!s.a) tn_panic(10, 0, 0, 0);
    tn_arena_get(&own);
    TN_COPY(.d = d, .block = s.a);
    tn_arena_small(&a);
    tn_arena_set(&a);
    copy_.own = &own;
    if (tn_boxed(d, 0)) {
        char *b = tn_alloc(tn_desc_size(d, 0));
        memcpy(b, p, (size_t)tn_desc_size(d, 0));
        s.v[0] = (int64_t)b;
    } else if (move && tn_movable(d, 0, *(tn_arr *const *)p)) s.v[0] = (int64_t)tn_take_data(*(tn_arr *const *)p, d->ent[0][1]);
    else tn_cp_item(d, 0, (char *)s.v, p);
    TN_COPIED();
    tn_arena_give(s.a, 0);
    tn_arena_set(&own);
    return s;
}
static void tn_slot_drop(tn_slot *s) { if (s->a) { tn_arena_free(s->a); free(s->a); s->a = 0; } }
static void tn_send_slot(tn_chan *c, tn_slot *s, int64_t line) {
    tn_chan_op(1);
    int r = tn_chan_put(c, s, 1);
    if (!r) r = tn_chan_wait(c, s, 1, line);
    if (r > 0) { tn_chan_tell(c, 0); return; }
    tn_slot_drop(s);
    if (r == -2) tn_dl_raise(line);
    tn_conc_fail("FDG1019", "send on a closed channel", line);
}
static void tn_send(tn_chan *c, tn_arr *x, const tn_str *desc, int64_t line, int move) {
    tn_slot s;
    if (desc->len == 3 && desc->d[0] == 'n' && desc->d[1] == ' ' && desc->d[2] >= '1' && desc->d[2] <= '8') { // `n 1` to `n 8`: most values
        memset(&s, 0, sizeof s);
        memcpy(s.v, x->p, (size_t)(desc->d[2] - '0'));
    } else {
        tn_desc d;
        tn_desc_of(&d, desc);
        s = tn_slot_of(&d, x->p, move);
        tn_desc_done(&d);
    }
    tn_send_slot(c, &s, line);
}
// the next value; 0 when c is closed and empty
static int tn_chan_next(tn_chan *c, tn_slot *s, int64_t line) {
    tn_chan_op(0);
    int r = tn_chan_take(c, s, 1);
    if (!r) r = tn_chan_wait(c, s, 0, line);
    if (r == -2) tn_dl_raise(line);
    if (r < 0) return 0;
    tn_chan_tell(c, 1);
    return 1;
}
// the next value, copied to `to` as type t of d; 0 when c is closed and empty
static int tn_receive(tn_chan *c, tn_desc *d, int t, char *to, int64_t line) {
    tn_slot s;
    if (!tn_chan_next(c, &s, line)) return 0;
    if (tn_boxed(d, t)) memcpy(to, (char *)s.v[0], (size_t)tn_desc_size(d, t));
    else if (s.a && tn_movable(d, t, (tn_arr *)s.v[0])) { tn_ptr_put(to, (int64_t)tn_take_data((tn_arr *)s.v[0], d->ent[t][1])); } // no second copy
    else if (s.a) { TN_COPY(.from = s.a, .d = d); tn_cp_item(d, t, to, (char *)s.v); TN_COPIED(); }
    else memcpy(to, s.v, (size_t)tn_desc_size(d, t));
    tn_slot_drop(&s);
    return 1;
}
static void tn_close(tn_chan *c, int64_t line) {
    pthread_mutex_lock(&c->mu);
    if (__atomic_fetch_or(&c->tail, 1, __ATOMIC_SEQ_CST) & 1) { pthread_mutex_unlock(&c->mu); tn_conc_fail("FDG1019", "close of a channel that is closed already", line); }
    for (int k = 0; k < 2; k++) {
        for (tn_waiter *x = c->side[k].list; x; x = x->next) {
            __atomic_add_fetch(&c->side[k].awake, 1, __ATOMIC_RELAXED);
            __atomic_sub_fetch(&c->side[k].asleep, 1, __ATOMIC_RELAXED);
        }
        tn_wake(&c->side[k].list, 1);
    }
    pthread_mutex_unlock(&c->mu);
}

// Mutexes hold a copy of their value; `lock` gives a copy to the block, the end of the block puts a copy back.
static tn_mx *tn_mutex(tn_arr *x, const tn_str *desc) {
    tn_mx *m = tn_handle(sizeof *m, TN_H_MUTEX);
    tn_mutex_init(&m->mu);
    tn_desc d;
    tn_desc_of(&d, desc);
    tn_slot s = tn_slot_of(&d, x->p, 0);
    tn_desc_done(&d);
    memcpy(m->v, s.v, sizeof m->v);
    m->a = s.a;
    return m;
}
static tn_arr *tn_lock(tn_mx *m, const tn_str *desc, int64_t line) {
    pthread_mutex_lock(&m->mu);
    while (m->held) {
        if (m->owner == (void *)&tn_held_n) {
            pthread_mutex_unlock(&m->mu);
            snprintf(tn_dl_msg, sizeof tn_dl_msg, "deadlock: lock of a mutex that this thread holds already; it waits for itself");
            tn_dl_raise(line);
        }
        if (tn_sleep(&m->w, &m->mu, "lock", line)) { pthread_mutex_unlock(&m->mu); tn_dl_raise(line); }
    }
    m->held = 1;
    m->owner = &tn_held_n;
    pthread_mutex_unlock(&m->mu);
    if (tn_held_n < 64) tn_held[tn_held_n] = m;
    tn_held_n++;
    tn_desc d;
    tn_desc_of(&d, desc);
    tn_arr *r = tn_arr_new(1, tn_desc_size(&d, 0), 0);
    if (tn_boxed(&d, 0)) memcpy(r->p, (char *)m->v[0], (size_t)tn_desc_size(&d, 0));
    else if (m->a) { TN_COPY(.d = &d); tn_cp_item(&d, 0, r->p, (char *)m->v); TN_COPIED(); }
    else memcpy(r->p, m->v, (size_t)tn_desc_size(&d, 0));
    tn_desc_done(&d);
    return r;
}
static void tn_unlock(tn_mx *m, tn_arr *x, const tn_str *desc) {
    tn_desc d;
    tn_desc_of(&d, desc);
    tn_slot s = tn_slot_of(&d, x->p, 0);
    tn_desc_done(&d);
    if (m->a) { tn_arena_free(m->a); free(m->a); }
    memcpy(m->v, s.v, sizeof m->v);
    m->a = s.a;
    for (int k = tn_held_n - 1; k >= 0; k--)
        if (k < 64 && tn_held[k] == m) { memmove(&tn_held[k], &tn_held[k + 1], sizeof(tn_mx *) * (size_t)(tn_held_n - 1 - k)); break; }
    tn_held_n--;
    tn_mx_free(m);
}

// ---- freeze: values that threads share without copies (spec/concurrency.md) ----
// tn_fz_lo..tn_fz_hi is reserved once. Each frozen value is a deep copy on pages of its own after tn_fz_top,
// which are made read-only when it is done; copies of it for other threads give the address itself (tn_cp_val).
// Frozen values live until the program ends.
TN_VAR pthread_mutex_t tn_fz_mu TN_INIT_SYNC(PTHREAD_MUTEX_INITIALIZER);
TN_VAR char *tn_fz_top, *tn_fz_cur, *tn_fz_end; // under tn_fz_mu: next free page; the value being made; writable until
TN_VAR pthread_once_t tn_fz_once TN_INIT_SYNC(PTHREAD_ONCE_INIT);
static size_t tn_page_size(void) {
#ifdef _WIN32
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    return si.dwPageSize;
#else
    long n = sysconf(_SC_PAGESIZE);
    return n > 0 ? (size_t)n : 4096;
#endif
}
static void tn_fz_reserve(void) {
#ifndef __wasi__
    for (size_t n = (size_t)1 << 38; n >= (size_t)1 << 28; n >>= 1) {
#ifdef _WIN32
        char *p = VirtualAlloc(0, n, MEM_RESERVE, PAGE_NOACCESS);
        if (!p) continue;
#else
        char *p = mmap(0, n, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
        if (p == MAP_FAILED) continue;
#endif
        tn_fz_top = tn_fz_end = p;
        __atomic_store_n(&tn_fz_hi, p + n, __ATOMIC_RELEASE);
        __atomic_store_n(&tn_fz_lo, p, __ATOMIC_RELEASE);
        return;
    }
#endif
}
static size_t tn_up(size_t n, size_t to) { return (n + to - 1) / to * to; }
// n bytes of the value being frozen; pages become writable 64 KB at a time
static void *tn_fz_alloc(int64_t n) {
    n = (n + 7) & ~(int64_t)7;
#ifdef __wasi__
    // no mmap and one thread: a frozen value is a copy that lives until the end, without protection
    void *q = malloc((size_t)n);
    if (!q) tn_panic(10, 0, 0, 0);
    return q;
#else
    if (n > tn_fz_end - tn_fz_cur) {
        char *want = (char *)tn_up((size_t)(tn_fz_cur + n), 65536);
        if (want > tn_fz_hi || want < tn_fz_cur) tn_panic(10, 0, 0, 0);
#ifdef _WIN32
        if (!VirtualAlloc(tn_fz_end, (size_t)(want - tn_fz_end), MEM_COMMIT, PAGE_READWRITE)) tn_panic(10, 0, 0, 0);
#else
        if (mprotect(tn_fz_end, (size_t)(want - tn_fz_end), PROT_READ | PROT_WRITE)) tn_panic(10, 0, 0, 0);
#endif
        tn_fz_end = want;
    }
    void *p = tn_fz_cur;
    tn_fz_cur += n;
    return p;
#endif
}
static int64_t tn_fz_val(const tn_desc *d, int t, int64_t v);
static tn_str *tn_fz_str(tn_str *s) {
    if (tn_frozen(s) || ((char *)s >= (char *)tn_bytes && (char *)s < (char *)(tn_bytes + 257))) return s;
    tn_str *r = tn_fz_alloc(4 + (int64_t)s->len);
    r->len = s->len;
    memcpy(r->d, s->d, (size_t)s->len);
    return r;
}
static void tn_fz_item(const tn_desc *d, int t, char *to, const char *from) {
    if (tn_plain(d, t)) { memcpy(to, from, (size_t)tn_desc_size(d, t)); return; }
    tn_ptr_put(to, tn_fz_val(d, t, tn_ptr_get(from)));
}
static int64_t tn_fz_fields(const tn_desc *d, const int *y, int64_t v) {
    int z = y[0], n = y[1];
    char *p = tn_fz_alloc(z);
    memcpy(p, (char *)v, (size_t)z);
    for (int k = 0; k < n; k++) tn_fz_item(d, y[3 + 2 * k], p + y[2 + 2 * k], (char *)v + y[2 + 2 * k]);
    return (int64_t)p;
}
static int64_t tn_fz_val(const tn_desc *d, int t, int64_t v) {
    if (!v || tn_frozen((void *)v)) return v;
    const int *x = d->ent[t];
    switch (x[0]) {
    case 's': {
        return (int64_t)tn_fz_str((tn_str *)v);
    }
    case 'b': { void *p = tn_fz_alloc(16); memcpy(p, (void *)v, 16); return (int64_t)p; }
    case 'a': {
        tn_arr *a = (tn_arr *)v;
        int s = x[1], it = x[2];
        tn_arr *r = tn_fz_alloc((int64_t)sizeof(tn_arr) + (int64_t)a->len * s);
        r->len = r->cap = a->len;
        r->p = a->len ? r + 1 : 0;
        if (tn_plain(d, it)) { if (a->len) memcpy(r->p, a->p, (size_t)a->len * (size_t)s); }
        else for (int64_t i = 0; i < a->len; i++) tn_fz_item(d, it, (char *)r->p + i * s, (char *)a->p + i * s);
        return (int64_t)r;
    }
    case 'm': {
        // the same slots and order: keys hash the same. Nothing removes from it, so it needs no pos.
        tn_map *m = (tn_map *)v;
        int k = x[1], it = x[2];
        tn_map *r = tn_fz_alloc(sizeof(tn_map));
        *r = *m;
        r->pos = 0;
        if (m->cap) {
            r->e = tn_fz_alloc((int64_t)tn_map_bytes(m->cap));
            memcpy(r->e, m->e, tn_map_bytes(m->cap));
            r->ord = (uint32_t *)(r->e + m->cap * 2);
            for (int64_t i = 0; i < m->n; i++) {
                if (m->ord[i] == TN_ORD_GONE) continue;
                tn_ent *e = &r->e[m->ord[i]];
                if (k == 1) e->key = (int64_t)tn_fz_str((tn_str *)e->key);
                if (!tn_plain(d, it)) e->val = tn_fz_val(d, it, e->val);
            }
        }
        return (int64_t)r;
    }
    case 'r': return tn_fz_fields(d, x + 1, v);
    case 'e': {
        const int *y = x + 2;
        for (int32_t tag = *(int32_t *)v; tag > 0; tag--) y += 2 + 2 * y[1];
        return y[0] ? tn_fz_fields(d, y, v) : v;
    }
    case 'k': tn_handle_forever((void *)v); return v;
    default: return v;
    }
}
// freeze(x): x is an array of one item of type 0 of desc; gives such an array with the frozen copy
static tn_arr *tn_freeze(tn_arr *x, const tn_str *desc) {
    tn_desc d;
    tn_desc_of(&d, desc);
    tn_arr *r = tn_arr_new(1, tn_desc_size(&d, 0), 0);
    if (tn_plain(&d, 0)) memcpy(r->p, x->p, (size_t)tn_desc_size(&d, 0));
    else {
#ifndef __wasi__
        pthread_once(&tn_fz_once, tn_fz_reserve);
        if (!tn_fz_lo) tn_panic(10, 0, 0, 0);
#endif
        // an error (the value is too deep, no memory) must give the lock free, and then goes on to who catches it
        sigjmp_buf j, *before = tn_guard;
        jmp_buf *part = tn_part;
        void *sides = tn_sides_now();
        pthread_mutex_lock(&tn_fz_mu);
        if (sigsetjmp(j, 0)) {
            tn_guard = before; tn_part = part;
            tn_caught();
            tn_sides_back(sides);
            pthread_mutex_unlock(&tn_fz_mu);
            tn_desc_done(&d);
            TN_IN_PART();
            tn_raise_placed();
        }
        tn_guard = &j; tn_part = 0;
        char *start = tn_fz_cur = tn_fz_top;
        tn_fz_item(&d, 0, r->p, x->p);
        char *top = (char *)tn_up((size_t)tn_fz_cur, tn_page_size());
        if (top > start) {
#ifdef _WIN32
            DWORD old;
            VirtualProtect(start, (size_t)(top - start), PAGE_READONLY, &old);
#elif !defined(__wasi__)
            mprotect(start, (size_t)(top - start), PROT_READ);
#endif
        }
        tn_fz_top = top;
        if (tn_fz_end < top) tn_fz_end = top;
        tn_guard = before; tn_part = part;
        pthread_mutex_unlock(&tn_fz_mu);
    }
    tn_desc_done(&d);
    return r;
}

// ---- atomics: arrays of atomic longs (spec/concurrency.md) ----
typedef struct { int64_t n; int64_t v[]; } tn_atomics;
static tn_atomics *tn_atomics_new(int64_t n, int64_t line) {
    if (n < 0 || n > INT32_MAX) tn_panic(5, line, n, 0);
    tn_atomics *a = tn_handle(8 + 8 * (size_t)n, TN_H_ATOMIC); // zeroed
    a->n = n;
    return a;
}
// the item at i, where b is i in the low 32 bits and the line above them
static int64_t *tn_atomics_at(tn_atomics *a, int64_t b) {
    int64_t i = (int32_t)(uint32_t)b, line = b >> 32;
    if (i < 0 || i >= a->n) tn_panic(1, line, i, a->n);
    return &a->v[i];
}

// ---- rings: fixed queues of plain values that never allocate or lock (spec/concurrency.md) ----
// A bounded queue for any number of threads (D. Vyukov's): each cell has a sequence number that says whether it
// is free for the push of round `pos` (2 * pos) or full for its pop (2 * pos + 1; two per round, so that a ring of
// one cell can tell full from free for the next round). Items are `size` bytes in place (`n Z` descriptors);
// the interpreter keeps structs on the heap (`r Z 0`), whose bytes are copied in and out of their boxes.
typedef struct {
    int64_t cap, size, boxed;
    char pad0[40];
    int64_t tail; // next push
    char pad1[56];
    int64_t head; // next pop
    char pad2[56];
    int64_t *seq;
    char *data;
} tn_ring;
static tn_ring *tn_ring_new(int64_t n, const tn_str *desc, int64_t line) {
    if (n < 1 || n > INT32_MAX) {
        char m[120];
        snprintf(m, sizeof m, "a ring holds 1 or more values, got %lld", (long long)n);
        tn_conc_fail("FDG1005", m, line);
    }
    tn_desc d;
    tn_desc_of(&d, desc);
    tn_ring *r = tn_handle(sizeof *r, TN_H_RING);
    r->boxed = d.ent[0][0] == 'r';
    r->size = r->boxed ? d.ent[0][1] : tn_desc_size(&d, 0);
    tn_desc_done(&d);
    r->cap = n;
    r->seq = malloc(sizeof(int64_t) * (size_t)n);
    r->data = calloc((size_t)n, (size_t)r->size);
    if (!r->seq || !r->data) tn_panic(10, line, 0, 0);
    for (int64_t i = 0; i < n; i++) r->seq[i] = 2 * i;
    return r;
}
// the last reference of a handle is gone: frees what it holds; tn_handle_drop frees the block itself
static void tn_handle_end(void *h, int64_t kind) {
    switch (kind) {
    case TN_H_CHAN: {
        tn_chan *c = h;
        tn_slot s;
        if (c->ring && c->cap) while (tn_chan_take(c, &s, 0) > 0) tn_slot_drop(&s); // nobody else has it: these are the messages left
        free(c->ring);
        pthread_mutex_destroy(&c->mu);
        return;
    }
    case TN_H_MUTEX: {
        tn_mx *m = h;
        if (m->a) { tn_arena_free(m->a); free(m->a); }
        pthread_mutex_destroy(&m->mu);
        return;
    }
    case TN_H_RING: free(((tn_ring *)h)->seq); free(((tn_ring *)h)->data); return;
    case TN_H_TASK: tn_task_end(h); return;
    }
}
// puts the item at p in; 0 when the ring is full
static int tn_ring_put(tn_ring *r, const void *p) {
    int64_t pos = __atomic_load_n(&r->tail, __ATOMIC_RELAXED);
    for (;;) {
        int64_t c = pos % r->cap, s = __atomic_load_n(&r->seq[c], __ATOMIC_ACQUIRE), dif = s - 2 * pos;
        if (dif == 0) {
            if (__atomic_compare_exchange_n(&r->tail, &pos, pos + 1, 1, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) {
                memcpy(r->data + c * r->size, r->boxed ? *(void *const *)p : p, (size_t)r->size);
                __atomic_store_n(&r->seq[c], 2 * pos + 1, __ATOMIC_RELEASE);
                return 1;
            }
        } else if (dif < 0) return 0;
        else pos = __atomic_load_n(&r->tail, __ATOMIC_RELAXED);
    }
}
// takes the next item to p; 0 when the ring is empty
static int tn_ring_get(tn_ring *r, void *p) {
    int64_t pos = __atomic_load_n(&r->head, __ATOMIC_RELAXED);
    for (;;) {
        int64_t c = pos % r->cap, s = __atomic_load_n(&r->seq[c], __ATOMIC_ACQUIRE), dif = s - (2 * pos + 1);
        if (dif == 0) {
            if (__atomic_compare_exchange_n(&r->head, &pos, pos + 1, 1, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) {
                if (r->boxed) {
                    void *b = tn_alloc(r->size);
                    memcpy(b, r->data + c * r->size, (size_t)r->size);
                    tn_ptr_put(p, (int64_t)b);
                } else memcpy(p, r->data + c * r->size, (size_t)r->size);
                __atomic_store_n(&r->seq[c], 2 * (pos + r->cap), __ATOMIC_RELEASE);
                return 1;
            }
        } else if (dif < 0) return 0;
        else pos = __atomic_load_n(&r->head, __ATOMIC_RELAXED);
    }
}
static int64_t tn_ring_len(tn_ring *r) {
    int64_t n = __atomic_load_n(&r->tail, __ATOMIC_ACQUIRE) - __atomic_load_n(&r->head, __ATOMIC_ACQUIRE);
    return n < 0 ? 0 : n > r->cap ? r->cap : n;
}
// Up to n plain items between the ring and p, in order (put: from p into the ring); gives how many. A run of
// cells that are all ready is taken with one step of tail or head, and its items are copied at once: the cells
// stay this thread's until their sequence numbers say they are done, which happens in order.
static int64_t tn_ring_many(tn_ring *r, char *p, int64_t n, int put) {
    int64_t *end = put ? &r->tail : &r->head, size = r->size, cap = r->cap, done = 0;
    int64_t pos = __atomic_load_n(end, __ATOMIC_RELAXED);
    while (done < n) {
        int64_t c = pos % cap, k = 0, want = n - done < cap ? n - done : cap;
        for (int64_t i = c; k < want; k++, i = i + 1 == cap ? 0 : i + 1)
            if (__atomic_load_n(&r->seq[i], __ATOMIC_ACQUIRE) != 2 * (pos + k) + !put) break;
        if (!k) {
            int64_t dif = __atomic_load_n(&r->seq[c], __ATOMIC_ACQUIRE) - (2 * pos + !put);
            if (dif < 0) {
                // full, or empty; unless the other side has taken the cell already and is still copying: then the
                // place counts for len(r) and is about to be ready
                if (put ? __atomic_load_n(&r->head, __ATOMIC_ACQUIRE) <= pos - cap : __atomic_load_n(&r->tail, __ATOMIC_ACQUIRE) <= pos) break;
                tn_pause();
                continue;
            }
            pos = __atomic_load_n(end, __ATOMIC_RELAXED);
            continue;
        }
        if (!__atomic_compare_exchange_n(end, &pos, pos + k, 1, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) continue;
        int64_t first = cap - c < k ? cap - c : k; // the cells up to the end of the ring, then those from its start
        char *at = r->data + c * size, *q = p + done * size;
        if (put) { memcpy(at, q, (size_t)(first * size)); memcpy(r->data, q + first * size, (size_t)((k - first) * size)); }
        else { memcpy(q, at, (size_t)(first * size)); memcpy(q + first * size, r->data, (size_t)((k - first) * size)); }
        for (int64_t j = 0, i = c; j < k; j++, i = i + 1 == cap ? 0 : i + 1)
            __atomic_store_n(&r->seq[i], put ? 2 * (pos + j) + 1 : 2 * (pos + j + cap), __ATOMIC_RELEASE);
        done += k;
        pos += k;
    }
    return done;
}
// ring_write(r, xs): as many items of xs as fit, in order; ring_read(r, out): fills out from the start
static int64_t tn_ring_write(tn_ring *r, tn_arr *xs) {
    int64_t k = 0, s = r->boxed ? (int)sizeof(void *) : r->size;
    if (!r->boxed) return tn_ring_many(r, xs->p, xs->len, 1);
    while (k < xs->len && tn_ring_put(r, (char *)xs->p + k * s)) k++;
    return k;
}
static int64_t tn_ring_read(tn_ring *r, tn_arr *out) {
    int64_t k = 0, s = r->boxed ? (int)sizeof(void *) : r->size;
    if (!r->boxed) return tn_ring_many(r, out->p, out->len, 0);
    while (k < out->len && tn_ring_get(r, (char *)out->p + k * s)) k++;
    return k;
}
// For C code of modules (an audio callback): up to n items of a ring of plain values to `to`; gives how many.
// Never allocates, locks or waits.
TN int64_t tn_ring_take(void *ring, void *to, int64_t n) {
    tn_ring *r = ring;
    return r->boxed ? 0 : tn_ring_many(r, to, n, 0);
}
TN int64_t tn_ring_give(void *ring, const void *from, int64_t n) {
    tn_ring *r = ring;
    return r->boxed ? 0 : tn_ring_many(r, (char *)from, n, 1);
}

// ---- job graphs: functions that run each time the graph runs, after the jobs they depend on (spec/concurrency.md) ----
// A job is a closure made by src/conc.rs with a text "line keeps w1 w2 ...;desc": the line of `job`, whether it
// stores memory into older data (then it runs in a loan arena, as parts of `parallel` that keep), the offsets in
// the closure of the values it may change (-1: all), and the descriptor of the closure. Before each run, the data
// that each job can reach from its closure is listed (frozen values, texts and plain items aside); two jobs that
// reach the same array, map or struct, one of them changing it, run in the order they were added. So `run` gives
// the results of running the jobs one after the other in that order, as `parallel` does.
typedef struct {
    void *cl;
    int64_t line;
    int keeps, all, nw;
    int *w;            // offsets of the values it may change
    tn_str *desc;      // of the closure
    int *after; int nafter;
    // of one run
    int64_t preds;     // atomic: jobs it still waits for
    int skip;          // a job it waits for failed or was skipped
    int *succ; int nsucc;
} tn_job;
typedef struct { void *p; int32_t job, w; } tn_touch;
typedef struct {
    tn_job *jobs; int n, cap;
    tn_touch *last; int64_t nlast;  // what the jobs reached before the last run, sorted
    int64_t *edges; int64_t nedges; // a before b as a << 32 | b, found for the last run
    // of one run, under spin
    int spin;
    int *ready; int64_t rhead, rtail;
    int64_t left;      // atomic: jobs not ended
    int bad;           // first job that failed, or -1
    char *err;
    int running;
} tn_graph;
static void tn_g_lock(tn_graph *g) {
    while (__atomic_exchange_n(&g->spin, 1, __ATOMIC_ACQUIRE))
        while (__atomic_load_n(&g->spin, __ATOMIC_RELAXED)) tn_pause();
}
static void tn_g_unlock(tn_graph *g) { __atomic_store_n(&g->spin, 0, __ATOMIC_RELEASE); }
static tn_graph *tn_graph_new(void) { // lives until the program ends
    tn_graph *g = tn_handle_new(sizeof *g, TN_H_ATOMIC);
    tn_handle_forever(g);
    return g;
}
static int64_t tn_job_add(tn_graph *g, void *cl, const tn_str *info, tn_arr *after) {
    const char *s = info->d, *e = info->d + info->len, *semi = memchr(s, ';', (size_t)info->len);
    char *q;
    int64_t line = strtoll(s, &q, 10);
    if (g->running) tn_conc_fail("FDG1030", "job added to a graph while it runs", line);
    if (g->n == g->cap) {
        int c = g->cap ? g->cap * 2 : 16;
        tn_job *j = realloc(g->jobs, sizeof(tn_job) * (size_t)c);
        if (!j) tn_panic(10, line, 0, 0);
        g->jobs = j; g->cap = c;
    }
    tn_job *j = &g->jobs[g->n];
    memset(j, 0, sizeof *j);
    j->line = line;
    s = q;
    int keeps = (int)strtol(s, &q, 10); // compiled code in bit 0, the interpreter in bit 1
    j->keeps = (tn_conc_hook ? keeps >> 1 : keeps) & 1;
    s = q;
    j->w = malloc(sizeof(int) * (size_t)(semi - s + 1));
    j->desc = malloc(sizeof(tn_str) + (size_t)(e - semi));
    if (!j->w || !j->desc) tn_panic(10, line, 0, 0);
    while (s < semi) {
        long o = strtol(s, &q, 10);
        if (q == s) break;
        s = q;
        if (o < 0) j->all = 1; else j->w[j->nw++] = (int)o;
    }
    j->desc->len = (int32_t)(e - semi - 1);
    memcpy(j->desc->d, semi + 1, (size_t)j->desc->len);
    j->desc->d[j->desc->len] = 0; // tn_desc_of reads numbers with strtol
    j->cl = cl;
    if (after && after->len) {
        j->after = malloc(sizeof(int) * (size_t)after->len);
        if (!j->after) tn_panic(10, line, 0, 0);
        for (int64_t k = 0; k < after->len; k++) {
            int64_t a = ((int32_t *)after->p)[k];
            if (a < 0 || a >= g->n) {
                char m[200];
                snprintf(m, sizeof m, "job %d cannot wait for job %lld: a job waits only for jobs added to its graph before it (0 to %d)", g->n, (long long)a, g->n - 1);
                tn_conc_fail("FDG1030", m, line);
            }
            j->after[j->nafter++] = (int)a;
        }
    }
    return g->n++;
}

// What jobs reach: a growing list, and a set of the addresses one job has seen (it may reach one by many ways).
typedef struct { tn_touch *t; int64_t n, cap; void **seen; int64_t nseen, cseen; } tn_reach;
static int tn_reach_new(tn_reach *r, void *p) {
    if (r->nseen * 2 >= r->cseen) {
        int64_t c = r->cseen ? r->cseen * 2 : 256;
        void **s = calloc((size_t)c, sizeof(void *));
        if (!s) tn_panic(10, 0, 0, 0);
        for (int64_t i = 0; i < r->cseen; i++)
            if (r->seen[i]) {
                uint64_t h = ((uint64_t)r->seen[i] * 0x9E3779B97F4A7C15u) >> 20;
                while (s[h & (uint64_t)(c - 1)]) h++;
                s[h & (uint64_t)(c - 1)] = r->seen[i];
            }
        free(r->seen);
        r->seen = s; r->cseen = c;
    }
    uint64_t h = ((uint64_t)p * 0x9E3779B97F4A7C15u) >> 20, m = (uint64_t)(r->cseen - 1);
    for (; r->seen[h & m]; h++) if (r->seen[h & m] == p) return 0;
    r->seen[h & m] = p;
    r->nseen++;
    return 1;
}
static void tn_reach_add(tn_reach *r, void *p, int job, int w) {
    if (r->n == r->cap) {
        int64_t c = r->cap ? r->cap * 2 : 256;
        tn_touch *t = realloc(r->t, sizeof(tn_touch) * (size_t)c);
        if (!t) tn_panic(10, 0, 0, 0);
        r->t = t; r->cap = c;
    }
    r->t[r->n++] = (tn_touch){ p, job, w };
}
static void tn_reach_val(tn_reach *r, const tn_desc *d, int t, int64_t v, int job, int w);
static void tn_reach_item(tn_reach *r, const tn_desc *d, int t, const char *at, int job, int w) {
    if (tn_plain(d, t)) return;
    tn_reach_val(r, d, t, tn_ptr_get(at), job, w);
}
static void tn_reach_fields(tn_reach *r, const tn_desc *d, const int *y, int64_t v, int job, int w) {
    for (int k = 0; k < y[1]; k++) tn_reach_item(r, d, y[3 + 2 * k], (char *)v + y[2 + 2 * k], job, w);
}
static void tn_reach_val(tn_reach *r, const tn_desc *d, int t, int64_t v, int job, int w) {
    if (!v || tn_frozen((void *)v)) return;
    const int *x = d->ent[t];
    switch (x[0]) {
    case 'a': {
        if (!tn_reach_new(r, (void *)v)) return;
        tn_reach_add(r, (void *)v, job, w);
        tn_arr *a = (tn_arr *)v;
        if (!tn_plain(d, x[2])) for (int64_t i = 0; i < a->len; i++) tn_reach_item(r, d, x[2], (char *)a->p + i * x[1], job, w);
        return;
    }
    case 'm': {
        if (!tn_reach_new(r, (void *)v)) return;
        tn_reach_add(r, (void *)v, job, w);
        tn_map *m = (tn_map *)v;
        if (!tn_plain(d, x[2]))
            for (int64_t i = 0; i < m->n; i++) { tn_ent *e = tn_map_nth(m, i); if (e) tn_reach_val(r, d, x[2], e->val, job, w); }
        return;
    }
    case 'r':
        if (!tn_reach_new(r, (void *)v)) return;
        tn_reach_add(r, (void *)v, job, w);
        tn_reach_fields(r, d, x + 1, v, job, w);
        return;
    case 'e': { // the values of a variant do not change, but may be arrays that do
        const int *y = x + 2;
        for (int32_t tag = *(int32_t *)v; tag > 0; tag--) y += 2 + 2 * y[1];
        if (y[0] && tn_reach_new(r, (void *)v)) tn_reach_fields(r, d, y, v, job, w);
        return;
    }
    default: return; // texts, boxes and plain values do not change; handles are for threads
    }
}
static int tn_touch_cmp(const void *a, const void *b) {
    const tn_touch *x = a, *y = b;
    if (x->p != y->p) return (char *)x->p < (char *)y->p ? -1 : 1;
    return x->job - y->job;
}
static int tn_i64_cmp(const void *a, const void *b) {
    int64_t x = *(const int64_t *)a, y = *(const int64_t *)b;
    return x < y ? -1 : x > y;
}
// The order of the jobs of g for this run: g->edges
static void tn_graph_order(tn_graph *g) {
    tn_reach r;
    memset(&r, 0, sizeof r);
    for (int k = 0; k < g->n; k++) {
        tn_job *j = &g->jobs[k];
        tn_desc d;
        tn_desc_of(&d, j->desc);
        r.nseen = 0;
        if (r.seen) memset(r.seen, 0, sizeof(void *) * (size_t)r.cseen);
        // the values of the closure: `r Z N (o t)*`
        const int *y = d.ent[0] + 1;
        for (int f = 0; f < y[1]; f++) {
            int o = y[2 + 2 * f], w = j->all;
            for (int i = 0; i < j->nw && !w; i++) w = j->w[i] == o;
            tn_reach_item(&r, &d, y[3 + 2 * f], (char *)j->cl + o, k, w);
        }
        tn_desc_done(&d);
    }
    free(r.seen);
    if (r.n) qsort(r.t, (size_t)r.n, sizeof(tn_touch), tn_touch_cmp);
    if (g->edges && r.n == g->nlast && (!r.n || memcmp(r.t, g->last, sizeof(tn_touch) * (size_t)r.n) == 0)) {
        free(r.t); // as before
        return;
    }
    free(g->last);
    g->last = r.t; g->nlast = r.n;
    int64_t ne = 0, ce = 64;
    int64_t *e = malloc(sizeof(int64_t) * (size_t)ce);
    if (!e) tn_panic(10, 0, 0, 0);
#define TN_EDGE(a, b) do { \
        if (ne == ce) { ce *= 2; int64_t *e2 = realloc(e, sizeof(int64_t) * (size_t)ce); if (!e2) tn_panic(10, 0, 0, 0); e = e2; } \
        e[ne++] = (int64_t)(a) << 32 | (int64_t)(b); } while (0)
    for (int k = 0; k < g->n; k++)
        for (int i = 0; i < g->jobs[k].nafter; i++) TN_EDGE(g->jobs[k].after[i], k);
    for (int64_t i = 0; i < r.n;) {
        int64_t end = i, writes = 0;
        while (end < r.n && r.t[end].p == r.t[i].p) writes += r.t[end++].w;
        if (writes)
            for (int64_t a = i; a < end; a++)
                for (int64_t b = a + 1; b < end; b++)
                    if ((r.t[a].w || r.t[b].w) && r.t[a].job != r.t[b].job) TN_EDGE(r.t[a].job, r.t[b].job);
        i = end;
    }
#undef TN_EDGE
    if (ne) qsort(e, (size_t)ne, sizeof(int64_t), tn_i64_cmp);
    int64_t u = 0;
    for (int64_t i = 0; i < ne; i++) if (!u || e[i] != e[u - 1]) e[u++] = e[i];
    free(g->edges);
    g->edges = e; g->nedges = u;
}
static void tn_ready_push(tn_graph *g, int k) {
    tn_g_lock(g);
    g->ready[g->rtail] = k;
    __atomic_store_n(&g->rtail, g->rtail + 1, __ATOMIC_RELEASE); // tn_ready_pop looks at both ends without the lock first
    tn_g_unlock(g);
}
static int tn_ready_pop(tn_graph *g) {
    if (__atomic_load_n(&g->rtail, __ATOMIC_ACQUIRE) == __atomic_load_n(&g->rhead, __ATOMIC_ACQUIRE)) return -1;
    tn_g_lock(g);
    int k = -1;
    if (g->rhead < g->rtail) { k = g->ready[g->rhead]; __atomic_store_n(&g->rhead, g->rhead + 1, __ATOMIC_RELEASE); }
    tn_g_unlock(g);
    return k;
}
// A part of the group of a graph: one job, when one is ready. Waits for one meanwhile, working on other groups.
static tn_group *tn_take(tn_group *not);
static void tn_unuse_group(tn_group *g);
static void tn_work_on(tn_group *g);
static void tn_job_part(tn_group *grp) {
    tn_graph *g = grp->graph;
    int k = tn_ready_pop(g);
    if (k < 0) {
        // no job is ready: help the parallel loops of running jobs (they split while threads wait here), else
        // wait, more and more slowly
        __atomic_add_fetch(&tn_graph_wait, 1, __ATOMIC_SEQ_CST);
        // the queue is looked at when a group was posted since the last look (it holds this graph's group too)
        int64_t seen = -1;
        for (int spins = 0; (k = tn_ready_pop(g)) < 0; spins++) {
            int64_t posted = __atomic_load_n(&tn_q.posted, __ATOMIC_ACQUIRE);
            if (posted != seen || (spins & 1023) == 1023) {
                seen = posted;
                tn_q_lock();
                tn_group *h = tn_take(grp);
                tn_q_unlock();
                if (h) {
                    __atomic_sub_fetch(&tn_graph_wait, 1, __ATOMIC_SEQ_CST);
                    tn_work_on(h);
                    tn_unuse_group(h);
                    __atomic_add_fetch(&tn_graph_wait, 1, __ATOMIC_SEQ_CST);
                    spins = 0;
                    seen = -1;
                    continue;
                }
            }
            if (spins < 1000) tn_pause();
#ifdef _WIN32
            else Sleep(0);
#else
            else { struct timespec ts = { 0, spins < 5000 ? 2000 : 50000 }; nanosleep(&ts, 0); }
#endif
        }
        __atomic_sub_fetch(&tn_graph_wait, 1, __ATOMIC_SEQ_CST);
    }
    tn_job *j = &g->jobs[k];
    char *err = 0;
    if (!__atomic_load_n(&j->skip, __ATOMIC_ACQUIRE)) {
        if (j->keeps) err = tn_run_guarded(j->cl, 0, 0, 0, 0);
        else {
            char *m = tn_mark();
            int64_t dels = tn_del_open();
            err = tn_run_guarded(j->cl, 0, 0, 0, 0);
            tn_release(m);
            tn_del_close(dels);
        }
    }
    if (err) {
        tn_g_lock(g);
        if (g->bad < 0 || k < g->bad) { free(g->err); g->err = err; g->bad = k; }
        else free(err);
        tn_g_unlock(g);
    }
    int stop = err || j->skip;
    for (int i = 0; i < j->nsucc; i++) {
        tn_job *s = &g->jobs[j->succ[i]];
        if (stop) __atomic_store_n(&s->skip, 1, __ATOMIC_RELEASE);
        if (__atomic_sub_fetch(&s->preds, 1, __ATOMIC_ACQ_REL) == 0) tn_ready_push(g, j->succ[i]);
    }
}
static void tn_group_run(tn_group *g);
static void tn_graph_run(tn_graph *g, int64_t line) {
    if (g->running) tn_conc_fail("FDG1030", "run of a graph that runs already: a job runs its own graph", line);
    if (!g->n) return;
    tn_graph_order(g);
    // successors and waits
    int *cnt = calloc((size_t)g->n, sizeof(int));
    int *all = malloc(sizeof(int) * (size_t)(g->nedges + 1));
    g->ready = malloc(sizeof(int) * (size_t)g->n);
    if (!cnt || !all || !g->ready) tn_panic(10, line, 0, 0);
    for (int64_t i = 0; i < g->nedges; i++) cnt[g->edges[i] >> 32]++;
    int64_t at = 0;
    for (int k = 0; k < g->n; k++) {
        tn_job *j = &g->jobs[k];
        j->succ = all + at; j->nsucc = 0; at += cnt[k];
        j->preds = 0; j->skip = 0;
    }
    for (int64_t i = 0; i < g->nedges; i++) {
        tn_job *a = &g->jobs[g->edges[i] >> 32];
        int b = (int)(g->edges[i] & 0xFFFFFFFF);
        a->succ[a->nsucc++] = b;
        g->jobs[b].preds++;
    }
    g->rhead = g->rtail = 0;
    g->bad = -1; g->err = 0;
    int keeps = 0;
    for (int k = 0; k < g->n; k++) {
        if (!g->jobs[k].preds) g->ready[g->rtail++] = k;
        keeps |= g->jobs[k].keeps;
    }
    g->running = 1;
    tn_group grp;
    memset(&grp, 0, sizeof grp);
    grp.graph = g; grp.parts = g->n; grp.keeps = keeps; grp.lines = 1;
    if (tn_cores() < 2 || g->n < 2) for (int k = 0; k < g->n; k++) tn_job_part(&grp);
    else tn_group_run(&grp);
    g->running = 0;
    free(cnt);
    free(all);
    free(g->ready);
    g->ready = 0;
    if (g->err) {
        char note[256];
        snprintf(note, sizeof note, " (in the job of line %s, the first job that failed)", tn_line_of(g->jobs[g->bad].line).d);
        char *e = g->err;
        g->err = 0;
        tn_reraise(e, note);
    }
}

// The position of an item of p that stands there before too, or -1. Items mostly lie in the order they were made in.
static int64_t tn_twice_far(void *const *p, int64_t n) {
    uint64_t cap = 16;
    while (cap < (uint64_t)n * 2) cap *= 2;
    void **t = calloc((size_t)cap, sizeof *t);
    if (!t) return -2;
    int64_t r = -1;
    for (int64_t i = 0; i < n && r < 0; i++) {
        uint64_t j = ((uint64_t)(uintptr_t)p[i] >> 3) * 0x9E3779B97F4A7C15ull >> 20 & (cap - 1);
        while (t[j] && t[j] != p[i]) j = (j + 1) & (cap - 1);
        if (t[j]) r = i;
        t[j] = p[i];
    }
    free(t);
    return r;
}
static int64_t tn_twice(void *const *p, int64_t n) {
    int64_t k = 1;
    while (k < n && (uintptr_t)p[k] > (uintptr_t)p[k - 1]) k++;
    if (k >= n) return -1;
    uintptr_t lo = (uintptr_t)p[0], hi = lo;
    for (int64_t i = 1; i < n; i++) {
        uintptr_t x = (uintptr_t)p[i];
        if (x < lo) lo = x;
        if (x > hi) hi = x;
    }
    uint64_t bits = (uint64_t)((hi - lo) >> 3) + 1;
    if (bits > (uint64_t)n * 128 + 4096) return tn_twice_far(p, n);
    uint64_t *seen = calloc((size_t)(bits / 64 + 1), 8);
    if (!seen) return -2;
    int64_t r = -1;
    for (int64_t i = 0; i < n && r < 0; i++) {
        uint64_t x = (uint64_t)(((uintptr_t)p[i] - lo) >> 3), m = 1ull << (x & 63);
        if (seen[x >> 6] & m) r = i;
        seen[x >> 6] |= m;
    }
    free(seen);
    return r;
}
// `parallel for` changes items from to to-1 of a in place: no struct or row may stand there twice. what: "LINE NAME".
static void tn_distinct(tn_arr *a, int64_t from, int64_t to, const tn_str *what, int rows) {
    if (!a) return;
    // a part with an index outside of the array reports it, or has an `if` around its change
    if (from < 0) from = 0;
    if (to > a->len) to = a->len;
    if (to <= from || to - from < 2) return;
    void *const *p = (void *const *)a->p + from;
    int64_t k = tn_twice(p, to - from), line = atoll(what->d), i = 0;
    if (k == -1) return;
    if (k < 0) tn_panic(10, line, 0, 0);
    while (p[i] != p[k]) i++;
    char m[400];
    // a text of the program has no zero byte at its end
    const char *name = (const char *)memchr(what->d, ' ', (size_t)what->len) + 1;
    int n = (int)(what->d + what->len - name);
    if (rows) {
        snprintf(m, sizeof m, "items %lld and %lld of %.*s are the same row; give each part a separate array or use `for`",
                 (long long)(from + i), (long long)(from + k), n > 80 ? 80 : n, name);
        tn_conc_fail("FDG1034", m, line);
    }
    snprintf(m, sizeof m, "items %lld and %lld of %.*s are the same struct, and the parts of this `parallel for` change their items in place, so two parts would change it at the same time; give each item a struct of its own (a new one with the same values), or use `for`",
             (long long)(from + i), (long long)(from + k), n > 80 ? 80 : n, name);
    tn_conc_fail("FDG1034", m, line);
}

// The operations; the numbers are those of `op` in src/ast.rs.
TN int64_t tn_conc(int64_t op, int64_t a, int64_t b, int64_t c, int64_t d) {
    switch (op) {
    case 0: return (int64_t)tn_par_for(a, b, (void *)c, d & 255, (int)(d >> 8));
    case 38: case 41: tn_distinct((tn_arr *)a, b, c, (tn_str *)d, op == 41); return 0;
    case 37: return (int64_t)tn_hand((void *)a); // a function value for C code that calls it on other threads
    case 36: { // the same array data under two names?
        tn_arr *x = (tn_arr *)a, *y = (tn_arr *)b;
        return x == y || (x && y && x->p && x->p == y->p);
    }
    case 1: tn_par_lines((tn_arr *)a, (int)b, (tn_str *)c); return 0;
    case 2: { tn_arr *r = tn_arr_new(1, a, 0); memset(r->p, 0, (size_t)a); return (int64_t)r; }
    case 3: return (int64_t)tn_spawn((void *)a, (tn_str *)b, (tn_str *)c, d);
    case 4: return (int64_t)tn_wait((tn_task *)a, (tn_str *)b, c);
    case 5: tn_join_all(a); return 0;
    case 39: return tn_task_cancel((tn_task *)a);
    case 40: return tn_stop_request && __atomic_load_n(tn_stop_request, __ATOMIC_ACQUIRE);
    case 6: return (int64_t)tn_chan_new(a, b);
    case 7: case 35: tn_send((tn_chan *)a, (tn_arr *)b, (tn_str *)c, d, op == 35); return 0;
    // Scalar channel operations share the queue and preserve the original
    // arena charge and error order for programs with a memory limit.
    case 42: { // a: channel, b: bits, c: width, d: line
        if (tn_lim_max) (void)tn_arr_new(1, c, d);
        tn_slot s = {0};
        if (c == 4) {
            uint32_t v = (uint32_t)b;
            memcpy(s.v, &v, sizeof v);
        } else s.v[0] = b;
        tn_send_slot((tn_chan *)a, &s, d);
        return 0;
    }
    case 43: { // a: channel of int, b: line
        if (tn_lim_max) (void)tn_arr_new(1, sizeof(int32_t), 0);
        tn_slot s;
        if (!tn_chan_next((tn_chan *)a, &s, b)) return INT64_MAX;
        int32_t v;
        memcpy(&v, s.v, sizeof v);
        tn_slot_drop(&s);
        return v;
    }
    case 8: case 9: {
#ifdef TN_LIB
        if (op == 8 && d) { // Cranelift: b is the size of Some, d its integer payload offset
            static const int32_t none[2] = { 1, 0 };
            // As for the descriptor below, charge even a closed receive before it waits.
            char *blk = tn_alloc(b);
            memset(blk, 0, (size_t)b);
            tn_slot s;
            if (!tn_chan_next((tn_chan *)a, &s, c)) return (int64_t)none;
            memcpy(blk + d, s.v, (size_t)(b - d));
            tn_slot_drop(&s);
            return (int64_t)blk;
        }
#endif
        tn_desc ds;
        tn_desc_of(&ds, (tn_str *)b);
        int64_t r;
        if (op == 8) { // `o Z O T`: a T? of Z bytes, the value at O
            static const int32_t none[2] = { 1, 0 };
            const int *x = ds.ent[0];
            char *blk = tn_alloc(x[1]);
            memset(blk, 0, (size_t)x[1]);
            r = tn_receive((tn_chan *)a, &ds, x[3], blk + x[2], c) ? (int64_t)blk : (int64_t)none;
        } else {
            tn_arr *arr = tn_arr_new(1, tn_desc_size(&ds, 0), 0);
            if (!tn_receive((tn_chan *)a, &ds, 0, arr->p, c)) arr->len = 0;
            r = (int64_t)arr;
        }
        tn_desc_done(&ds);
        return r;
    }
    case 10: tn_close((tn_chan *)a, b); return 0;
    case 11: { int64_t *p = tn_handle(8, TN_H_ATOMIC); __atomic_store_n(p, a, __ATOMIC_SEQ_CST); return (int64_t)p; }
    case 12: return (int64_t)((uint64_t)__atomic_add_fetch((int64_t *)a, b, __ATOMIC_SEQ_CST));
    case 13: return __atomic_load_n((int64_t *)a, __ATOMIC_SEQ_CST);
    case 14: __atomic_store_n((int64_t *)a, b, __ATOMIC_SEQ_CST); return 0;
    case 15: return __atomic_compare_exchange_n((int64_t *)a, &b, c, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    case 16: return (int64_t)tn_mutex((tn_arr *)a, (tn_str *)b);
    case 17: return (int64_t)tn_lock((tn_mx *)a, (tn_str *)b, c);
    case 18: tn_unlock((tn_mx *)a, (tn_arr *)b, (tn_str *)c); return 0;
    case 19: return tn_nest >= TN_DEEP;
    case 20: return (int64_t)tn_freeze((tn_arr *)a, (tn_str *)b);
    case 21: return (int64_t)tn_atomics_new(a, b);
    case 22: return __atomic_add_fetch(tn_atomics_at((tn_atomics *)a, b), c, __ATOMIC_SEQ_CST);
    case 23: return __atomic_load_n(tn_atomics_at((tn_atomics *)a, b), __ATOMIC_SEQ_CST);
    case 24: __atomic_store_n(tn_atomics_at((tn_atomics *)a, b), c, __ATOMIC_SEQ_CST); return 0;
    case 25: return __atomic_compare_exchange_n(tn_atomics_at((tn_atomics *)a, b), &c, d, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    case 26: return b == 4 ? ((tn_atomics *)a)->n : tn_ring_len((tn_ring *)a); // len of atomics or of a ring
    case 27: return (int64_t)tn_ring_new(a, (tn_str *)b, c);
    case 28: return tn_ring_put((tn_ring *)a, ((tn_arr *)b)->p);
    case 29: { // ring_pop: a T? as for receive
        static const int32_t none[2] = { 1, 0 };
        tn_desc ds;
        tn_desc_of(&ds, (tn_str *)b);
        const int *x = ds.ent[0];
        char *blk = tn_alloc(x[1]);
        memset(blk, 0, (size_t)x[1]);
        int64_t r = tn_ring_get((tn_ring *)a, blk + x[2]) ? (int64_t)blk : (int64_t)none;
        tn_desc_done(&ds);
        return r;
    }
    case 30: return tn_ring_read((tn_ring *)a, (tn_arr *)b);
    case 31: return tn_ring_write((tn_ring *)a, (tn_arr *)b);
    case 32: return (int64_t)tn_graph_new();
    case 33: return tn_job_add((tn_graph *)a, (void *)b, (tn_str *)c, (tn_arr *)d);
    case 34: tn_graph_run((tn_graph *)a, b); return 0;
    default: return 0;
    }
}
// ---- libraries for C and C++ hosts: `@export fn`, `fledge build --release --lib` (spec/export.md) ----
// The generated wrapper of each exported function calls tn_lib_enter, sigsetjmp(f->j) and then the Fledge function;
// a runtime error jumps back there and tn_lib_failed records it. Memory: each host thread has two arenas, and the
// calls from the host (depth 0) take turns: a call frees what the call before the last one made, back to the base
// of its arena, so that what the last call gave can still be passed to this one. tn_lib_keep moves both bases up.
// Arrays of C memory (tn_lib_view) are noted in tn_lib_foreign, so that a push copies them into Fledge memory
// instead of resizing them (tn_grow).
typedef struct {
    sigjmp_buf j;
    sigjmp_buf *before;
    int held, nforeign, depth;
    void *sides;
    tn_cstr_slot *outer_slots;
    unsigned outer_next;
} tn_lib_frame;
TN_VAR int tn_lib_state;                // 0 not ready, 1 getting ready, 2 ready
TN_TLS(int, tn_lib_ready, )       // this thread has made a call
#define tn_lib_ready TN_TL(tn_lib_ready)
// tn_lib_depth (calls of exported functions on this thread that have not returned) is defined with the string buffers
TN_TLS(char *, tn_lib_base, )
#define tn_lib_base TN_TL(tn_lib_base)
// debug libraries: which call from the host made each arena, for the message of FDG1031
TN_TLS(uint64_t, tn_lib_gen, )   // calls from the host on this thread so far
#define tn_lib_gen TN_TL(tn_lib_gen)
TN_TLS(uint64_t, tn_lib_by_gen, )
#define tn_lib_by_gen TN_TL(tn_lib_by_gen)
TN_TLS(const char *, tn_lib_by, ) // the exported function whose call made the current arena
#define tn_lib_by TN_TL(tn_lib_by)
TN_TLS(const char *, tn_lib_fn, ) // the exported function being entered (set by its wrapper)
#define tn_lib_fn TN_TL(tn_lib_fn)
TN_VAR const char *tn_lib_prefix;      // of the functions of the library, as "geo_"
typedef struct { char *cur, *end; tn_chunk *chunk; tn_bigrec *bigs; char *base; uint64_t gen; const char *by; struct tn_lent *loans; struct tn_dels *dels; } tn_lib_arena;
TN_TLS(tn_lib_arena, tn_lib_other, ) // the arena of the call before
#define tn_lib_other TN_TL(tn_lib_other)
static void tn_lib_swap(void) {
    tn_lib_arena a = tn_lib_other;
    tn_lib_other = (tn_lib_arena){ tn_cur, tn_end, tn_now_chunk, tn_bigs, tn_lib_base, tn_lib_by_gen, tn_lib_by, tn_loans, tn_ar.dels };
    tn_cur = a.cur; tn_end = a.end; tn_now_chunk = a.chunk; tn_bigs = a.bigs; tn_lib_base = a.base;
    tn_lib_by_gen = a.gen; tn_lib_by = a.by; tn_loans = a.loans; tn_ar.dels = a.dels;
}
#ifdef TN_ASAN
// for tn_old_check: is x in an arena of this thread that is set aside, or in one of a callback (those are never freed)?
static int tn_elsewhere(const void *x) {
    tn_arena a = { tn_lib_other.cur, tn_lib_other.end, tn_lib_other.chunk, tn_lib_other.bigs, tn_lib_other.loans };
    int in = tn_arena_has(&a, x);
    for (tn_cb *c = tn_cb_top; c && !in; c = c->next) {
        in = tn_arena_has(&c->before, x);
        for (tn_side *d = c->sides; d && !in; d = d->up) in = tn_arena_has(&(tn_arena){ d->cur, d->end, d->chunk, d->bigs, 0 }, x);
    }
    pthread_mutex_lock(&tn_cb_mu);
    for (tn_cb *c = tn_cb_spare; c && !in; c = c->next) in = tn_arena_has(&c->own, x);
    pthread_mutex_unlock(&tn_cb_mu);
    return in;
}
#endif
// Debug libraries (tn_lib_check): the memory of an arena that expires is not reused at once. Its chunks, the
// unused end of the chunk its base is in, and its large blocks go to a queue of graves: the bytes used are
// poisoned (0xDB), from TN_LIB_PROTECT bytes on their whole pages are made unreadable with mprotect instead (a
// system call for every small call would cost 2 us; with AddressSanitizer, ASan poisons them), and the memory is
// given back only after TN_LIB_GRAVES more graves or TN_LIB_GRAVE_BYTES. Each call from the host starts in a
// chunk of its own, so no address is used again before then. A pointer from the host is looked up there
// (tn_lib_chk): one into a grave is a result that has expired, FDG1031.
typedef struct { char *p; size_t n, used; uint64_t gen; const char *by; int kind; } tn_lib_grave; // kind: 0 chunk, 1 end of a chunk, 2 block
#define TN_LIB_GRAVES 64
#define TN_LIB_GRAVE_BYTES ((size_t)256 << 20)
#define TN_LIB_PROTECT ((size_t)64 << 10)
TN_TLS(tn_lib_grave *, tn_lib_graves, )
#define tn_lib_graves TN_TL(tn_lib_graves)
TN_TLS(int, tn_lib_ngraves, )
#define tn_lib_ngraves TN_TL(tn_lib_ngraves)
TN_TLS(int, tn_lib_grave0, )
#define tn_lib_grave0 TN_TL(tn_lib_grave0)
TN_TLS(size_t, tn_lib_grave_bytes, )
#define tn_lib_grave_bytes TN_TL(tn_lib_grave_bytes)
static void tn_lib_protect(char *p, size_t n, int on) {
#ifdef TN_ASAN
    if (on) TN_POISON(p, n); else TN_UNPOISON(p, n);
#else
    char *lo = p + n, *hi = p + n;
    if (n < TN_LIB_PROTECT) {
        if (on) memset(p, 0xDB, n);
        return;
    }
#if !defined(_WIN32) && !defined(__wasi__) // no mprotect on Windows (VirtualProtect is not worth it here) or wasm
    static size_t page; // the host may call from several threads
    size_t pg = __atomic_load_n(&page, __ATOMIC_RELAXED);
    if (!pg) { long k = sysconf(_SC_PAGESIZE); pg = k > 0 ? (size_t)k : 4096; __atomic_store_n(&page, pg, __ATOMIC_RELAXED); }
    lo = (char *)(((uintptr_t)p + pg - 1) & ~(uintptr_t)(pg - 1));
    hi = (char *)((uintptr_t)(p + n) & ~(uintptr_t)(pg - 1));
    if (hi <= lo) lo = hi = p + n;
#endif
    if (on) {
        memset(p, 0xDB, (size_t)(lo - p));
        memset(hi, 0xDB, (size_t)(p + n - hi));
#if !defined(_WIN32) && !defined(__wasi__)
        if (hi > lo && mprotect(lo, (size_t)(hi - lo), PROT_NONE)) memset(lo, 0xDB, (size_t)(hi - lo));
#endif
    }
#if !defined(_WIN32) && !defined(__wasi__)
    else if (hi > lo) mprotect(lo, (size_t)(hi - lo), PROT_READ | PROT_WRITE);
#endif
#endif
}
static void tn_lib_unbury(void) {
    tn_lib_grave *g = &tn_lib_graves[tn_lib_grave0];
    tn_lib_grave0 = (tn_lib_grave0 + 1) % TN_LIB_GRAVES;
    tn_lib_ngraves--;
    tn_lib_grave_bytes -= g->n;
    tn_lib_protect(g->p, g->used, 0);
    if (g->kind == 0) {
        tn_chunk *c = (tn_chunk *)g->p;
        c->end = g->p + g->n;
        TN_POISON(c + 1, c->end - (char *)(c + 1)); // as every spare chunk is
        c->before = tn_spare;
        tn_spare = c;
    } else if (g->kind == 2) tn_tmp_free(g->p, g->n);
}
// n bytes at p, of which the first `used` were used
static void tn_lib_bury(char *p, size_t n, size_t used, int kind) {
    if (!tn_lib_graves && !(tn_lib_graves = calloc(TN_LIB_GRAVES, sizeof(tn_lib_grave)))) tn_panic(10, 0, 0, 0);
    while (tn_lib_ngraves == TN_LIB_GRAVES || (tn_lib_ngraves && tn_lib_grave_bytes + n > TN_LIB_GRAVE_BYTES)) tn_lib_unbury();
    tn_lib_protect(p, used, 1);
    tn_lib_graves[(tn_lib_grave0 + tn_lib_ngraves++) % TN_LIB_GRAVES] = (tn_lib_grave){ p, n, used, tn_lib_by_gen, tn_lib_by, kind };
    tn_lib_grave_bytes += n;
}
static void tn_drop(tn_bigrec *r);
// tn_release(tn_lib_base) of a debug library: to graves instead of reuse. The arena goes on in a new chunk.
static void tn_lib_retire(void) {
    char *m = tn_lib_base;
    if (__atomic_load_n(&tn_loose_n, __ATOMIC_RELAXED)) tn_loose_since(m);
    while (tn_bigs && tn_after(tn_bigs, m)) {
        tn_bigrec *r = tn_bigs;
        tn_bigs = r->next;
        if (TN_OWN_BLOCK(r)) tn_lib_bury(r->owner, (size_t)-r->size, (size_t)-r->size, 2);
        else if (r->size > 0 && (size_t)((tn_arr *)r->owner)->cap * (size_t)r->size > TN_SMALL) {
            tn_arr *a = r->owner;
            tn_lib_bury(a->p, (size_t)a->cap * (size_t)r->size, (size_t)a->cap * (size_t)r->size, 2);
        } else if (r->size <= 0) tn_drop(r);
    }
    char *top = tn_cur; // the end of what the newest chunk holds; older ones are taken as full
    while (tn_now_chunk && !(m > (char *)tn_now_chunk && m <= tn_now_chunk->end)) {
        tn_chunk *c = tn_now_chunk;
        tn_now_chunk = c->before;
        size_t n = (size_t)(c->end - (char *)c), used = top > (char *)c && top <= c->end ? (size_t)(top - (char *)c) : n;
        tn_lib_bury((char *)c, n, used, 0);
    }
    char *e = tn_now_chunk ? tn_now_chunk->end : 0;
    if (m && m < e) tn_lib_bury(m, (size_t)(e - m), top > m && top <= e ? (size_t)(top - m) : (size_t)(e - m), 1);
    tn_cur = tn_end = tn_lib_base = e;
}
// A pointer that the host gives a debug library: FDG1031 if it is in a grave. `what` names the exported function
// and the parameter.
TN const void *tn_lib_chk(const void *p, const char *what) {
    if (!p || !tn_lib_ngraves) return p;
    for (int i = 0; i < tn_lib_ngraves; i++) {
        tn_lib_grave *g = &tn_lib_graves[(tn_lib_grave0 + i) % TN_LIB_GRAVES];
        if ((const char *)p >= g->p && (const char *)p < g->p + g->n) {
            const char *by = g->by ? g->by : "an exported function", *pre = tn_lib_prefix ? tn_lib_prefix : "";
            snprintf(tn_err, sizeof tn_err,
                     "{\"code\":\"FDG1031\",\"message\":\"%s is a result of %s from %llu calls ago on this thread; it was freed when the call after the "
                     "next one began. Copy it, or call %skeep() after %s and %sthread_end() when done\",\"line\":0}",
                     what, by, (unsigned long long)(tn_lib_gen - g->gen), pre, by, pre);
            tn_raise();
        }
    }
    return p;
}
// the items of a [str] from the host
TN const void *tn_lib_chk_strs(const void *p, int64_t len, const char *what) {
    tn_lib_chk(p, what);
    const struct { const char *ptr; int64_t len; } *x = p;
    for (int64_t i = 0; p && i < len; i++) tn_lib_chk(x[i].ptr, what);
    return p;
}
TN_TLS(int, tn_lib_status, )      // of the last call: 0, 1 (an error of `fail`) or 101 (a runtime error)
#define tn_lib_status TN_TL(tn_lib_status)
TN_TLS(int32_t, tn_lib_code, )    // the variant of an error enum, or -1
#define tn_lib_code TN_TL(tn_lib_code)
TN_TLS(char, tn_lib_msg, [4096])
#define tn_lib_msg TN_TL(tn_lib_msg)
TN_TLS(void *, tn_lib_foreign, [64])
#define tn_lib_foreign TN_TL(tn_lib_foreign)
// tn_lib_nforeign: at tn_grow
TN_VAR void (*tn_lib_handler)(void *, const char *);
TN_VAR void *tn_lib_handler_ctx;
TN_VAR const char *tn_lib_files;
TN_VAR const char *tn_lib_caps;        // the program's `allow` lines (spec/permissions.md), or null
TN_VAR void (*tn_lib_globals)(void);  // sets the `let` globals of the library (src/export.rs), or null
TN void tn_lib_init(void) {
    int z = 0;
    if (__atomic_load_n(&tn_lib_state, __ATOMIC_ACQUIRE) == 2) return;
    if (__atomic_compare_exchange_n(&tn_lib_state, &z, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        tn_bytes_init();
        if (tn_lib_files) tn_set_files(tn_lib_files);
        if (tn_lib_caps) tn_caps_set(tn_lib_caps);
        tn_mt_now(); // host threads may print at the same time
        __atomic_store_n(&tn_lib_state, 2, __ATOMIC_RELEASE);
    } else while (__atomic_load_n(&tn_lib_state, __ATOMIC_ACQUIRE) != 2) sched_yield();
}
// The `let` globals of a library, which it only reads (check/global.rs, constant), are set by the first call that
// needs them, inside its error guard: an error in an initial value is that call's error, and the next call tries
// again. Their values go into chunks of their own, which no arena of a thread lists, so they stay until the
// process ends. An initial value that reaches the library again through C would wait for itself: an error.
TN_VAR int tn_lib_gstate; // 0 not set, 1 being set, 2 set
TN_TLS(int, tn_lib_gmine, )
#define tn_lib_gmine TN_TL(tn_lib_gmine)
#define TN_LIB_LOOP "{\"code\":\"FDG1020\",\"message\":\"deadlock: the initial value of a global of the library calls the library again\"}"
static void tn_lib_gset(void *x) { (void)x; tn_lib_globals(); }
TN void tn_lib_globals_ready(void) {
    if (!tn_lib_globals || __atomic_load_n(&tn_lib_gstate, __ATOMIC_ACQUIRE) == 2) return;
    if (tn_lib_gmine) { memcpy(tn_err, TN_LIB_LOOP, sizeof TN_LIB_LOOP); tn_raise(); }
    for (;;) {
        int z = 0;
        if (__atomic_compare_exchange_n(&tn_lib_gstate, &z, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) break;
        if (z == 2) return;
        sched_yield(); // another thread sets them; if it fails, this one tries
    }
    tn_arena own, mine = {0};
    tn_arena_get(&own);
    tn_arena_set(&mine);
    int held = tn_held_n;
    tn_lib_gmine = 1;
    const char *err = tn_guarded(tn_lib_gset, 0);
    tn_lib_gmine = 0;
    tn_arena_get(&mine);
    tn_arena_set(&own);
    if (err) {
        // tasks of an initial value may still read the globals set before it, and the next call sets them again
        tn_unlock_to(held);
        if (tn_tasks_over()) tn_arena_free(&mine);
        __atomic_store_n(&tn_lib_gstate, 0, __ATOMIC_RELEASE);
        tn_raise_placed();
    }
    __atomic_store_n(&tn_lib_gstate, 2, __ATOMIC_RELEASE);
}
// A call from the host, or (top = 0) of a function value that C got: that one frees nothing, as the function value
// itself is memory of an earlier call.
TN void tn_lib_enter(tn_lib_frame *f, int top) {
    // A function value can grow a captured map or array in another arena.
    // Use the same owner tracking as for callbacks from C (tn_outside).
    if (!top) __atomic_store_n(&tn_cb_ran, 1, __ATOMIC_RELAXED);
    if (!tn_lib_ready) {
        tn_lib_init();
        tn_lib_ready = 1;
        __atomic_add_fetch(&tn_awake, 1, __ATOMIC_SEQ_CST); // a host thread can always go on, see tn_awake
        if (tn_lib_check && tn_now_chunk) tn_cur = tn_end; // calls of a debug library start in chunks of their own
        tn_lib_base = tn_mark();
    }
    // a thread of Fledge (a task, a worker of `parallel`, a module's) that reaches here through C holds live data
    if (top && tn_lib_depth == 0 && !tn_guard && tn_role == 0 && !tn_in_part) {
        tn_lib_swap();
        if (tn_lib_check) {
            tn_lib_retire();
            tn_lib_by = tn_lib_fn;
            tn_lib_by_gen = ++tn_lib_gen;
        } else tn_release(tn_lib_base);
        tn_del_close(-1);
    }
    tn_lib_status = 0; tn_lib_code = -1; tn_lib_msg[0] = 0;
    f->before = tn_guard; f->held = tn_held_n; f->nforeign = tn_lib_nforeign; f->depth = tn_lib_depth; f->sides = tn_sides_now();
    if (tn_lib_depth) {
        f->outer_slots = tn_cstr_nested;
        f->outer_next = tn_cstr_next;
        tn_cstr_nested = 0;
        tn_cstr_next = 0;
    }
    tn_lib_depth++;
    tn_guard = &f->j;
}
TN void tn_lib_leave(tn_lib_frame *f) {
    if (f->depth) {
        if (tn_cstr_nested) {
            tn_cstr_clear(tn_cstr_nested);
            free(tn_cstr_nested);
        }
        tn_cstr_nested = f->outer_slots;
        tn_cstr_next = f->outer_next;
    }
    tn_guard = f->before; tn_lib_depth = f->depth; tn_lib_nforeign = f->nforeign;
}
// after a runtime error, which jumped to f->j
TN void tn_lib_failed(tn_lib_frame *f) {
    tn_lib_leave(f);
    tn_sides_back(f->sides);
    tn_unlock_to(f->held);
    snprintf(tn_lib_msg, sizeof tn_lib_msg, "%s", tn_err);
    tn_lib_status = 101;
    void (*h)(void *, const char *) = __atomic_load_n(&tn_lib_handler, __ATOMIC_ACQUIRE);
    if (h) h(tn_lib_handler_ctx, tn_lib_msg);
    else if (tn_lib_check) fprintf(stderr, "%s\n", tn_lib_msg); // a debug library is loud
}
// an error that a function gave with `fail`: its text, and the variant of an error enum or -1
TN void tn_lib_fail(const char *s, int64_t n, int32_t code) {
    if (n < 0) n = (int64_t)strlen(s);
    if (n > (int64_t)sizeof tn_lib_msg - 1) n = sizeof tn_lib_msg - 1;
    memcpy(tn_lib_msg, s, (size_t)n); tn_lib_msg[n] = 0;
    tn_lib_status = 1; tn_lib_code = code;
}
// after the Fledge function returned: calls of exported functions from inside it do not count
TN void tn_lib_ok(void) { tn_lib_status = 0; tn_lib_code = -1; tn_lib_msg[0] = 0; }
TN const char *tn_lib_error(void) { return tn_lib_status ? tn_lib_msg : 0; }
TN int32_t tn_lib_error_code(void) { return tn_lib_status == 1 ? tn_lib_code : -1; }
TN void tn_lib_on_error(void (*h)(void *, const char *), void *ctx) {
    tn_lib_handler_ctx = ctx;
    __atomic_store_n(&tn_lib_handler, h, __ATOMIC_RELEASE);
}
TN void tn_lib_keep(void) {
    if (!tn_lib_ready) { tn_lib_frame f; tn_lib_enter(&f, 0); tn_lib_leave(&f); }
    tn_lib_base = tn_mark();
    tn_lib_other.base = tn_lib_other.cur;
}
// Frees all memory of this thread; the next call starts again.
TN void tn_lib_thread_end(void) {
    if (!tn_lib_ready || tn_lib_depth) return;
    while (tn_lib_ngraves) tn_lib_unbury();
    free(tn_lib_graves);
    tn_lib_graves = 0;
    tn_lib_grave0 = 0;
    tn_release(0);
    if (tn_ar.dels) { tn_dels_free(tn_ar.dels); tn_ar.dels = 0; }
    tn_lib_swap();
    tn_release(0);
    if (tn_ar.dels) { tn_dels_free(tn_ar.dels); tn_ar.dels = 0; }
    memset(&tn_lib_other, 0, sizeof tn_lib_other);
    tn_thread_buffers();
    tn_lib_ready = 0;
    __atomic_sub_fetch(&tn_awake, 1, __ATOMIC_SEQ_CST);
}
// A str of C text: len -1 means up to the zero byte; null is "".
TN tn_str *tn_lib_str(const char *p, int64_t len) {
    if (!p) return tn_mk("", 0);
    if (len < 0) len = (int64_t)strlen(p);
    return tn_mk(p, len);
}
// A str for C: a copy with a zero byte after it, in the memory of this call.
TN const char *tn_lib_cstr(tn_str *s) {
    char *r = tn_alloc(s->len + 1);
    memcpy(r, s->d, (size_t)s->len); r[s->len] = 0;
    return r;
}
// An array whose items are C memory: changes go there; a push copies the items first (tn_grow). Items of `size`
// bytes; past 64 such arrays in the open calls of this thread they are copied at once.
TN tn_arr *tn_lib_view(void *p, int64_t len, int64_t size) {
    if (len < 0 || len > INT32_MAX) tn_panic(5, 0, len, 0);
    if (len && (!p || tn_lib_nforeign >= 64)) {
        tn_arr *a = tn_arr_new(len, size, 0);
        if (p) memcpy(a->p, p, (size_t)(len * size));
        return a;
    }
    tn_arr *a = tn_alloc(sizeof(tn_arr));
    a->len = a->cap = (int32_t)len;
    a->p = len ? p : 0;
    if (len) tn_lib_foreign[tn_lib_nforeign++] = p;
    return a;
}
static int tn_lib_is_foreign(const void *p) {
    for (int i = 0; i < tn_lib_nforeign; i++) if (tn_lib_foreign[i] == p) return 1;
    return 0;
}
// [str] of n C texts
TN tn_arr *tn_lib_strs(const void *p, int64_t len) {
    if (len < 0 || len > INT32_MAX) tn_panic(5, 0, len, 0);
    const struct { const char *ptr; int64_t len; } *x = p;
    tn_arr *a = tn_arr_new(len, sizeof(tn_str *), 0);
    for (int64_t i = 0; i < len; i++) ((tn_str **)a->p)[i] = tn_lib_str(x[i].ptr, x[i].len);
    return a;
}
// [str] for C: an array of {ptr, len} in the memory of this call
TN void *tn_lib_out_strs(tn_arr *a) {
    struct { const char *ptr; int64_t len; } *r = tn_alloc(16 * (int64_t)(a->len ? a->len : 1));
    for (int64_t i = 0; i < a->len; i++) { tn_str *s = ((tn_str **)a->p)[i]; r[i].ptr = tn_lib_cstr(s); r[i].len = s->len; }
    return r;
}
// a function value for a C function pointer and its context; `code` converts and calls it
TN void *tn_lib_closure(void *code, void *fn, void *ctx) {
    void **c = tn_alloc(3 * sizeof(void *));
    c[0] = code; c[1] = fn; c[2] = ctx;
    return c;
}

#ifdef _WIN32
// For code from Cranelift on Windows, where C passes an i128 by reference and returns it in xmm0: the same
// functions with each i128 as two halves, and an i128 result written to *r.
#define TN_W(x) ((tn_u128)x##1 << 64 | x##0)
TN void tn_div_i128_w(tn_i128 *r, uint64_t a0, uint64_t a1, uint64_t b0, uint64_t b1, int64_t op, int64_t line) { *r = tn_div_i128((tn_i128)TN_W(a), (tn_i128)TN_W(b), op, line); }
TN void tn_over_i128_w(tn_i128 *r, uint64_t a0, uint64_t a1, uint64_t b0, uint64_t b1, int64_t op, int64_t line) { *r = tn_over_i128((tn_i128)TN_W(a), (tn_i128)TN_W(b), op, line); }
TN void tn_over_u128_w(tn_u128 *r, uint64_t a0, uint64_t a1, uint64_t b0, uint64_t b1, int64_t op, int64_t line) { *r = tn_over_u128(TN_W(a), TN_W(b), op, line); }
TN void tn_div_u128_w(tn_u128 *r, uint64_t a0, uint64_t a1, uint64_t b0, uint64_t b1, int64_t op, int64_t line) { *r = tn_div_u128(TN_W(a), TN_W(b), op, line); }
TN double tn_i128_f_w(uint64_t x0, uint64_t x1) { return tn_i128_f((tn_i128)TN_W(x)); }
TN double tn_u128_f_w(uint64_t x0, uint64_t x1) { return tn_u128_f(TN_W(x)); }
TN float tn_i128_f32_w(uint64_t x0, uint64_t x1) { return tn_i128_f32((tn_i128)TN_W(x)); }
TN float tn_u128_f32_w(uint64_t x0, uint64_t x1) { return tn_u128_f32(TN_W(x)); }
TN tn_str *tn_str_i128_w(uint64_t x0, uint64_t x1) { return tn_str_i128((tn_i128)TN_W(x)); }
TN tn_str *tn_str_u128_w(uint64_t x0, uint64_t x1) { return tn_str_u128(TN_W(x)); }
__attribute__((noreturn)) TN void tn_no_fit_w(uint64_t x0, uint64_t x1, int64_t neg, int64_t kind, int64_t line) { tn_no_fit(TN_W(x), neg, kind, line); }
TN tn_i128 *tn_box_w(uint64_t x0, uint64_t x1) { return tn_box((tn_i128)TN_W(x)); }
TN void tn_fold_i128_w(tn_i128 *r, tn_arr *a, int64_t op, int64_t line) { *r = tn_fold_i128(a, op, line); }
TN void tn_fold_u128_w(tn_u128 *r, tn_arr *a, int64_t op, int64_t line) { *r = tn_fold_u128(a, op, line); }
TN int64_t tn_index_i128_w(tn_arr *a, uint64_t x0, uint64_t x1) { return tn_index_i128(a, (tn_i128)TN_W(x)); }
#undef TN_W
#endif

// ---- JavaScript interop for `--target wasm32-browser` (spec/interop.md): what the generated glue calls ----
#ifdef TN_JS
static char *tn_js_buf;
static int32_t tn_js_cap;
// room for n bytes that the glue writes a text or the items of an array into
__attribute__((export_name("fledge_js_scratch"))) char *fledge_js_scratch(int32_t n) {
    if (n > tn_js_cap) {
        free(tn_js_buf);
        tn_js_cap = n < 256 ? 256 : n;
        tn_js_buf = malloc((size_t)tn_js_cap);
    }
    return tn_js_buf;
}
// a Fledge text or array of what the glue wrote there
__attribute__((export_name("fledge_js_str"))) tn_str *fledge_js_str(int32_t n) { return tn_mk(tn_js_buf, n); }
__attribute__((export_name("fledge_js_arr"))) tn_arr *fledge_js_arr(int32_t n, int32_t size) {
    tn_arr *a = tn_arr_new(n, size, 0);
    if (n) memcpy(a->p, tn_js_buf, (size_t)n * (size_t)size);
    return a;
}
__attribute__((export_name("fledge_js_flush"))) void fledge_js_flush(void) { tn_flush(); }
// main of a reactor module: the instance stays, so JavaScript can call back into it afterwards
int __main_void(void);
__attribute__((export_name("fledge_js_start"))) int fledge_js_start(void) { return __main_void(); }
#endif

#ifdef TN_LIB
// ---- for embed.rs: views of host arrays, coroutines, traps of embedded machine code ----

// Items of host arrays that a call sees in place (fledge_array). tn_grow copies them instead of freeing or moving
// them. Listed per thread, from tn_views_mark until tn_views_release.
typedef struct { const char *a, *b; } tn_span;
TN_TLS(tn_span *, tn_views, )
#define tn_views TN_TL(tn_views)
TN_TLS(int, tn_capviews, )
#define tn_capviews TN_TL(tn_capviews)
TN void tn_view_add(const void *p, int64_t n) {
    if (!p || n <= 0) return;
    if (tn_nviews == tn_capviews) {
        int cap = tn_capviews ? tn_capviews * 2 : 16;
        tn_span *v = realloc(tn_views, (size_t)cap * sizeof *v);
        if (!v) tn_panic(10, 0, 0, 0);
        tn_views = v; tn_capviews = cap;
    }
    tn_views[tn_nviews].a = p; tn_views[tn_nviews].b = (const char *)p + n; tn_nviews++;
}
// ONE in embed.rs serialises all access to this cache. Hold at most one
// ordinary chunk and one initial view table, independent of the thread count.
static tn_chunk *tn_embed_chunk;
static tn_span *tn_embed_views;
TN int64_t tn_views_mark(int outer) {
    if (outer && !tn_now_chunk && !tn_loaning && !tn_nviews) {
        if (tn_embed_chunk && !tn_spare) {
            tn_spare = tn_embed_chunk;
            tn_embed_chunk = 0;
        }
        if (tn_embed_views && !tn_views) {
            tn_views = tn_embed_views;
            tn_capviews = 16;
            tn_embed_views = 0;
        }
    }
    return tn_nviews;
}
TN void tn_views_release(int64_t m) { if (m < tn_nviews) tn_nviews = (int)m; }
// An external thread can end as soon as its outer call returns. Recycle
// spare chunks through the bounded pool used when a runtime thread exits.
TN void tn_embed_recycle(void) {
    if (tn_now_chunk || tn_loaning || tn_nviews) return;
    while (tn_spare) {
        tn_chunk *c = tn_spare;
        tn_spare = c->before;
        if (!tn_embed_chunk && c->end - (char *)c == (1 << 20)) {
            c->before = 0;
            tn_embed_chunk = c;
        } else tn_chunk_free(c);
    }
    if (tn_views) {
        if (tn_capviews == 16 && !tn_embed_views) tn_embed_views = tn_views;
        else free(tn_views);
        tn_views = 0;
        tn_capviews = 0;
    }
}
TN void tn_embed_trim(void) {
    if (tn_embed_chunk) {
        TN_UNPOISON(tn_embed_chunk, 1 << 20);
        free(tn_embed_chunk);
        tn_embed_chunk = 0;
    }
    free(tn_embed_views);
    tn_embed_views = 0;
}
static int tn_foreign(const void *p) {
    for (int i = tn_nviews; i--;) if ((const char *)p >= tn_views[i].a && (const char *)p < tn_views[i].b) return 1;
    return 0;
}

#ifndef __wasi__ // the playground has no embed.rs: no signals, no second stack
// Machine code of an embedded program stops with an illegal instruction at the places in its trap table; the
// handler turns them into runtime errors as tn_init's does, and leaves other ones to the handler of the host.
#ifdef _WIN32
static LONG CALLBACK tn_embed_exception(EXCEPTION_POINTERS *e) {
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_ILLEGAL_INSTRUCTION && tn_catching) tn_trap_at((char *)TN_WIN_PC(e), 0);
    return EXCEPTION_CONTINUE_SEARCH;
}
TN void tn_embed_traps(void) {
    static int added;
    if (!added) added = AddVectoredExceptionHandler(1, tn_embed_exception) != 0;
}
#else
static struct sigaction tn_host_ill;
static void tn_embed_ill(int s, siginfo_t *i, void *u) {
#if defined(__APPLE__) && defined(__aarch64__)
    char *pc = (char *)tn_regs_of(u)->__pc;
#elif defined(__APPLE__) && defined(__x86_64__)
    char *pc = (char *)tn_regs_of(u)->__rip;
#elif defined(__x86_64__)
    char *pc = (char *)((ucontext_t *)u)->uc_mcontext.gregs[REG_RIP];
#elif defined(__aarch64__)
    char *pc = (char *)((ucontext_t *)u)->uc_mcontext.pc;
#else
    char *pc = i->si_addr;
#endif
    if (tn_catching && tn_trap_at(pc, u)) return;
    // not ours: as the host would have it
    if (tn_host_ill.sa_flags & SA_SIGINFO) { if (tn_host_ill.sa_sigaction) { tn_host_ill.sa_sigaction(s, i, u); return; } }
    else if (tn_host_ill.sa_handler != SIG_DFL && tn_host_ill.sa_handler != SIG_IGN) { tn_host_ill.sa_handler(s); return; }
    signal(s, SIG_DFL);
}
TN void tn_embed_traps(void) {
    static int done;
    if (done) return;
    done = 1;
    struct sigaction sa; memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = tn_embed_ill; sa.sa_flags = SA_SIGINFO | SA_NODEFER;
    sigaction(SIGILL, &sa, &tn_host_ill);
}
#endif
TN const char *tn_embed_set_traps(const char *t) { const char *old = tn_traps; tn_traps = t; return old; }

#endif // __wasi__
#endif

#ifndef __wasi__
// ---- coroutines: a call that runs on a stack of its own, can stop in the middle and go on later ----
// Two users: embedded programs (fledge_co_new, a call that waits in a host function, fledge_yield) and the event loops of
// modules (tn_loop_begin below: a request of http.serve that waits for a socket lets its thread go on with others).
// Each has its own arena, so that what others make and free in between does not touch its memory. The state of the thread
// that belongs to the code that runs, not to the thread, is swapped at each switch (tn_co_swap). What is not swapped must
// not be in use when a coroutine stops: tn_loop_can looks at that for the ones of event loops.
#if (defined(__aarch64__) || defined(__x86_64__)) && !defined(_WIN32)
#define TN_CO_ASM 1 // a switch of our own: swapcontext saves the signal mask with calls of the system, 1 us on macOS
#endif
#if defined(__SANITIZE_THREAD__)
#define TN_CO_TSAN 1
#endif
#if defined(__SANITIZE_ADDRESS__)
#define TN_CO_ASAN 1
#endif
#ifdef __has_feature
#if __has_feature(thread_sanitizer)
#define TN_CO_TSAN 1
#endif
#if __has_feature(address_sanitizer)
#define TN_CO_ASAN 1
#endif
#endif
#ifdef TN_CO_TSAN
void *__tsan_get_current_fiber(void);
void *__tsan_create_fiber(unsigned flags);
void __tsan_destroy_fiber(void *fiber);
void __tsan_switch_to_fiber(void *fiber, unsigned flags);
#endif
#ifdef TN_CO_ASAN
void __sanitizer_start_switch_fiber(void **fake, const void *low, size_t size);
void __sanitizer_finish_switch_fiber(void *fake, const void **low, size_t *size);
#endif
#ifdef TN_CO_ASM
typedef struct { void *sp, *fp, *pc, *bx; } tn_regset;
#endif
typedef struct tn_loop tn_loop;
typedef struct tn_co {
#if defined(_WIN32)
    void *fiber, *back;
#elif defined(TN_CO_ASM)
    tn_regset ctx, back; // ctx first: tn_co_first finds the coroutine by its address
#else
    ucontext_t ctx, back;
#endif
#ifndef _WIN32
    char *stack;
    size_t size;
#endif
    void (*f)(void *);
    void *arg;
    int done, host; // host: of an embedded program
    char *cur, *end;
    tn_chunk *chunk;
    tn_bigrec *bigs;
    struct tn_dels *dels;
    int64_t lim_max, lim_used;
    char *lim_base;
    tn_side *sides, *ks;
    int64_t ksd;
    tn_lent *loans;
    tn_text_table texts;
    uintptr_t text_lo, text_span;
    sigjmp_buf *guard;
    struct tn_copy *copies;
    tn_str *ctext;
    tn_tr_row *tr;
    int32_t tr_n;
    tn_doing work, *doing; // a piece of work of its own: its transactions go on on another thread
    int64_t pools;
#ifdef TN_LIB // only of a host
    sigjmp_buf jmp;
    int catching;
    tn_span *views;
    int nviews, capviews;
    const char *traps;
#endif
#if !defined(__APPLE__) && !defined(_WIN32)
    uintptr_t stack_lo, stack_hi;
#endif
#ifdef TN_CO_TSAN
    void *tsan, *tsan_back;
#endif
#ifdef TN_CO_ASAN
    void *fake, *fake_back;
    const void *back_low;
    size_t back_size;
#endif
    // of an event loop
    tn_loop *loop;
    int waits, got, err;           // TN_CO_*: what it waits for; the answer, and errno with it
    int held;                      // mutexes of the thread when it began
    int32_t want;
    int64_t fd, due;               // due: in ns of tn_monotonic
    struct tn_co *prev, *next;     // in the list of those that sleep, are ready or idle
    int woken, queued;             // atomic, see tn_sleeper_wake
    struct tn_co *remote;
} tn_co;
#define TN_SWAP(a, b) do { __typeof__(a) t_ = (a); (a) = (b); (b) = t_; } while (0)
static void tn_co_swap(tn_co *c) {
    TN_SWAP(c->cur, tn_cur); TN_SWAP(c->end, tn_end); TN_SWAP(c->chunk, tn_now_chunk); TN_SWAP(c->bigs, tn_bigs); TN_SWAP(c->dels, tn_ar.dels);
    TN_SWAP(c->lim_max, tn_lim_max); TN_SWAP(c->lim_used, tn_lim_used); TN_SWAP(c->lim_base, tn_lim_base);
    TN_SWAP(c->sides, tn_sides); TN_SWAP(c->ks, tn_ks); TN_SWAP(c->ksd, tn_ksd); TN_SWAP(c->loans, tn_loans);
    TN_SWAP(c->texts, tn_texts); TN_SWAP(c->text_lo, tn_ar.text_lo); TN_SWAP(c->text_span, tn_ar.text_span);
    TN_SWAP(c->guard, tn_guard); TN_SWAP(c->doing, tn_doing_now); TN_SWAP(c->copies, tn_copies); TN_SWAP(c->ctext, tn_ctext);
    TN_SWAP(c->tr, tn_tr); TN_SWAP(c->tr_n, tn_tr_n);
#if !defined(__APPLE__) && !defined(_WIN32)
    TN_SWAP(c->stack_lo, tn_stack_lo); TN_SWAP(c->stack_hi, tn_stack_hi);
#endif
#ifdef TN_LIB
    if (!c->host) return; // these are of the process, or only a host sets them
    TN_SWAP(c->catching, tn_catching);
    sigjmp_buf j; memcpy(j, c->jmp, sizeof j); memcpy(c->jmp, tn_jmp, sizeof j); memcpy(tn_jmp, j, sizeof j);
    TN_SWAP(c->views, tn_views); TN_SWAP(c->nviews, tn_nviews); TN_SWAP(c->capviews, tn_capviews);
    TN_SWAP(c->traps, tn_traps);
#endif
}
#undef TN_SWAP
#ifdef TN_CO_ASM
// Goes on at `to` and keeps this place in `from`. The compiler saves what the clobbers name around it, so only the stack,
// the frame pointer and the place are kept here (and rbx, which code for a shared library may not name). The new place may
// be the start of tn_co_first(from, to): both are where the first two parameters of a function are.
static __attribute__((noinline)) void tn_co_jump(tn_regset *from, tn_regset *to) {
#ifdef __aarch64__
    register tn_regset *a __asm__("x0") = from, *b __asm__("x1") = to;
    __asm__ volatile(
        "mov x9, sp\n\t"
        "adr x10, 1f\n\t"
        "stp x9, x29, [x0]\n\t"
        "str x10, [x0, #16]\n\t"
        "ldp x9, x29, [x1]\n\t"
        "ldr x16, [x1, #16]\n\t"
        "mov sp, x9\n\t"
        "mov x30, xzr\n\t" // tn_co_first has no caller: the end of a backtrace
        "br x16\n"
        "1:\n\t"
        "hint #36\n" // bti j
        : "+r"(a), "+r"(b) :
        : "x2", "x3", "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17", "x19", "x20", "x21", "x22",
          "x23", "x24", "x25", "x26", "x27", "x28", "x30", "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12",
          "v13", "v14", "v15", "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31",
          "cc", "memory");
#else
    __asm__ volatile(
        "leaq 1f(%%rip), %%rax\n\t"
        "movq %%rsp, (%%rdi)\n\t"
        "movq %%rbp, 8(%%rdi)\n\t"
        "movq %%rax, 16(%%rdi)\n\t"
        "movq %%rbx, 24(%%rdi)\n\t"
        "movq (%%rsi), %%rsp\n\t"
        "movq 8(%%rsi), %%rbp\n\t"
        "movq 24(%%rsi), %%rbx\n\t"
        "jmpq *16(%%rsi)\n"
        "1:\n\t"
        ".byte 0xf3, 0x0f, 0x1e, 0xfa\n" // endbr64
        : "+D"(from), "+S"(to) :
        : "rax", "rcx", "rdx", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6",
          "xmm7", "xmm8", "xmm9", "xmm10", "xmm11", "xmm12", "xmm13", "xmm14", "xmm15", "cc", "memory");
#endif
}
#endif
// From inside c back to the one who resumed it.
static void tn_co_out(tn_co *c) {
#ifdef TN_CO_ASAN
    __sanitizer_start_switch_fiber(&c->fake, c->back_low, c->back_size);
#endif
#ifdef TN_CO_TSAN
    __tsan_switch_to_fiber(c->tsan_back, 0);
#endif
#if defined(_WIN32)
    SwitchToFiber(c->back);
#elif defined(TN_CO_ASM)
    tn_co_jump(&c->ctx, &c->back);
#else
    swapcontext(&c->ctx, &c->back);
#endif
#ifdef TN_CO_ASAN
    __sanitizer_finish_switch_fiber(c->fake, &c->back_low, &c->back_size);
#endif
}
// A coroutine that ended runs again when it gets another f (tn_loop_run).
__attribute__((noreturn)) static void tn_co_body(tn_co *c) {
#ifdef TN_CO_ASAN
    __sanitizer_finish_switch_fiber(0, &c->back_low, &c->back_size);
#endif
#ifdef _WIN32
    ULONG g = 65536; // room for the exception handler after a stack overflow: each fiber has its own
    SetThreadStackGuarantee(&g);
#endif
    for (;;) {
        c->f(c->arg);
        tn_work_end(&c->work);
        tn_release(0); // all the coroutine made: its arena goes back to the spare chunks of the thread
        if (tn_ar.dels) { tn_dels_free(tn_ar.dels); tn_ar.dels = 0; }
        c->done = 1;
        tn_co_out(c);
    }
}
#if defined(_WIN32)
static void CALLBACK tn_co_start(void *p) { tn_co_body(p); }
#elif defined(TN_CO_ASM)
__attribute__((noreturn)) static void tn_co_first(tn_regset *from, tn_regset *to) { (void)from; tn_co_body((tn_co *)to); }
#else
static void tn_co_start(unsigned hi, unsigned lo) { tn_co_body((tn_co *)(((uintptr_t)hi << 16 << 16) | (uintptr_t)lo)); }
#endif
// A coroutine that will run f(arg) on a stack of `stack` bytes; null if there is no memory for it.
static tn_co *tn_co_make(void (*f)(void *), void *arg, int64_t stack) {
    tn_co *c = calloc(1, sizeof *c);
    if (!c) return 0;
    c->f = f; c->arg = arg; c->doing = &c->work;
#ifdef _WIN32
    c->fiber = CreateFiberEx(65536, (SIZE_T)stack, 0, tn_co_start, c); // the rest is only reserved
    if (!c->fiber) { free(c); return 0; }
#else
    size_t page = (size_t)sysconf(_SC_PAGESIZE);
    size_t guard = page > 65536 ? page : 65536; // more than a page: a frame larger than one must not step over it
    size_t size = ((size_t)stack + page - 1) / page * page + guard;
    int flags = MAP_PRIVATE | MAP_ANONYMOUS;
#ifdef MAP_NORESERVE
    flags |= MAP_NORESERVE; // only pages that are used count
#endif
    char *s = mmap(0, size, PROT_READ | PROT_WRITE, flags, -1, 0);
    if (s == MAP_FAILED) { free(c); return 0; }
    if (mprotect(s, guard, PROT_NONE) != 0) { munmap(s, size); free(c); return 0; } // never a stack without its end
#ifdef MADV_NOHUGEPAGE
    madvise(s, size, MADV_NOHUGEPAGE); // else the first call takes 2 MB
#endif
    c->stack = s; c->size = size;
#ifndef __APPLE__
    c->stack_lo = (uintptr_t)s + guard; c->stack_hi = (uintptr_t)s + size;
#endif
#ifdef TN_CO_ASM
    c->ctx.sp = s + size - 16;
#ifdef __x86_64__
    c->ctx.sp = s + size - 24; // as after a call
#endif
    c->ctx.pc = (void *)tn_co_first;
#else
    getcontext(&c->ctx);
    c->ctx.uc_stack.ss_sp = s + guard;
    c->ctx.uc_stack.ss_size = size - guard;
    c->ctx.uc_link = 0;
    uintptr_t a = (uintptr_t)c;
    makecontext(&c->ctx, (void (*)(void))tn_co_start, 2, (unsigned)(a >> 16 >> 16), (unsigned)(a & 0xffffffffu));
#endif
#endif
#ifdef TN_CO_TSAN
    c->tsan = __tsan_create_fiber(0);
#endif
    return c;
}
TN tn_co *tn_co_new(void (*f)(void *), void *arg, int64_t stack) {
    tn_co *c = tn_co_make(f, arg, stack);
    if (c) c->host = 1;
    return c;
}
// Run c until it yields or ends; gives 1 when it has ended.
TN int64_t tn_co_resume(tn_co *c) {
    if (c->done) return 1;
#ifdef __APPLE__
    c->pools = tn_npools;
#endif
    tn_co_swap(c);
#ifdef TN_CO_ASAN
#ifdef _WIN32
    __sanitizer_start_switch_fiber(&c->fake_back, 0, 0);
#else
    __sanitizer_start_switch_fiber(&c->fake_back, c->stack, c->size);
#endif
#endif
#ifdef TN_CO_TSAN
    c->tsan_back = __tsan_get_current_fiber();
    __tsan_switch_to_fiber(c->tsan, 0);
#endif
#if defined(_WIN32)
    if (!IsThreadAFiber()) ConvertThreadToFiber(0);
    c->back = GetCurrentFiber();
    SwitchToFiber(c->fiber);
#elif defined(TN_CO_ASM)
    tn_co_jump(&c->back, &c->ctx);
#else
    swapcontext(&c->back, &c->ctx);
#endif
#ifdef TN_CO_ASAN
    __sanitizer_finish_switch_fiber(c->fake_back, 0, 0);
#endif
    tn_co_swap(c);
    return c->done;
}
// Inside c: whether it has Objective-C pools open, which belong to this thread and end in the order they began.
#ifdef __APPLE__
TN int32_t tn_co_pools(tn_co *c) { return tn_npools > c->pools; }
#else
TN int32_t tn_co_pools(tn_co *c) { (void)c; return 0; }
#endif
// Inside c: back to the one who resumed it.
TN void tn_co_yield(tn_co *c) { tn_co_out(c); }
// The memory of a coroutine that has ended or never started.
TN void tn_co_free(tn_co *c) {
    if (!c) return;
#ifdef TN_CO_TSAN
    __tsan_destroy_fiber(c->tsan);
#endif
#ifdef _WIN32
    if (c->fiber) DeleteFiber(c->fiber);
#else
    if (c->stack) munmap(c->stack, c->size);
#endif
#ifdef TN_LIB
    free(c->views);
#endif
    free(c->tr);
    free(c->texts.at);
    free(c);
}

// ---- event loops of modules ----
// A thread of a module that runs an event loop (h_work in std/http.c) starts each piece of work with tn_loop_run, in a
// coroutine. When code below it waits (tn_wait_fd, tn_sleeper_sleep), the coroutine sleeps and tn_loop_run gives 0; the
// loop goes on. tn_loop_event and tn_sleeper_wake make it ready, and tn_loop_turn lets the ready ones go on. A coroutine
// stays on its thread.
#define TN_LOOP_STACK ((int64_t)8 << 20) // as the threads of modules; only the pages it uses are memory
#define TN_LOOP_IDLE 64                  // ended coroutines that are kept for the next work
#define TN_LOOP_MOST 10000               // coroutines of one thread
enum { TN_WAIT_READ = 1, TN_WAIT_WRITE = 2 };
enum { TN_CO_RUNS, TN_CO_FD, TN_CO_TIME, TN_CO_WAKE }; // tn_co.waits
struct tn_loop {
    void *u;                                                    // of the module, for its functions:
    int32_t (*watch)(void *u, void *co, int64_t fd, int32_t want);  // tell tn_loop_event once when fd is ready; 0 and errno: cannot
    void (*unwatch)(void *u, void *co, int64_t fd, int32_t want);   // no more: these bits did not come
    void (*wake)(void *u);                                      // from any thread: end the wait of the loop
    tn_co *now;                    // runs
    tn_co *asleep, *idle, *ready, *ready_last;
    int64_t nasleep, nidle, n;
    int64_t rest;                  // so many of `idle` were not needed since tn_loop_tidy, the last ones
    int64_t due;                   // no coroutine that sleeps is due before this
    tn_co *remote;                 // atomic: woken by tn_sleeper_wake, newest first
};
TN_TLS(tn_loop *, tn_loop_now, )
#define tn_loop_now TN_TL(tn_loop_now)
TN int64_t tn_monotonic(void);
static void tn_loop_ready(tn_loop *l, tn_co *c, int got) {
    if (c->prev) c->prev->next = c->next; else l->asleep = c->next;
    if (c->next) c->next->prev = c->prev;
    l->nasleep--;
    c->waits = TN_CO_RUNS; c->got = got;
    c->prev = c->next = 0;
    if (l->ready_last) l->ready_last->next = c; else l->ready = c;
    l->ready_last = c;
}
// Whether the code that runs now may sleep: it is in a coroutine of a loop, and holds nothing that is the thread's.
static tn_co *tn_loop_can(void) {
    tn_loop *l = tn_loop_now;
    tn_co *c = l ? l->now : 0;
    if (!c || tn_held_n != c->held || tn_part || tn_in_part || tn_nest || tn_fnest || tn_stop_request || tn_cb_top || tn_copies || tn_ending || tn_lib_depth || tn_co_pools(c)) return 0;
    return c;
}
// Stops the coroutine that runs until tn_loop_ready: gives what that got. What C code of this thread shares is put aside:
// the text of the last error, and large texts that a call to C has (tn_cstr).
static int tn_loop_sleep(tn_co *c, int waits, int64_t ms) {
    tn_loop *l = c->loop;
    tn_cstr_slot ring[TN_CSTR_SLOTS];
    unsigned next = tn_cstr_next;
    int rings = 0;
    for (int i = 0; i < TN_CSTR_SLOTS; i++) rings |= tn_cstr_ring[i].p != 0;
    if (rings) { memcpy(ring, tn_cstr_ring, sizeof ring); memset(tn_cstr_ring, 0, sizeof ring); }
    size_t n = strlen(tn_err);
    char *err = n ? malloc(n + 1) : 0;
    if (err) memcpy(err, tn_err, n + 1);
    int64_t now = tn_monotonic();
    c->waits = waits; c->got = 0; c->err = 0;
    c->due = ms < 0 || ms > (INT64_MAX - now) / 1000000 ? INT64_MAX : now + ms * 1000000;
    if (c->due < l->due) l->due = c->due;
    c->prev = 0; c->next = l->asleep;
    if (l->asleep) l->asleep->prev = c;
    l->asleep = c;
    l->nasleep++;
    tn_co_out(c);
    if (err) { memcpy(tn_err, err, n + 1); free(err); }
    if (rings) { tn_cstr_clear(tn_cstr_ring); memcpy(tn_cstr_ring, ring, sizeof ring); }
    tn_cstr_next = next;
    return c->got;
}
static int32_t tn_loop_wait(int64_t fd, int32_t want, int64_t ms) {
    tn_co *c = tn_loop_can();
    if (!c) return -2;
    tn_loop *l = c->loop;
    c->fd = fd; c->want = want;
    if (want && !l->watch(l->u, c, fd, want)) return -1;
    int got = tn_loop_sleep(c, want ? TN_CO_FD : TN_CO_TIME, ms);
    if (got < 0) { errno = c->err; return -1; }
    if (want & ~got) l->unwatch(l->u, c, fd, want & ~got);
    return got & want;
}
// so that programs without an event loop do not have its code
TN_VAR int32_t (*tn_wait_hook)(int64_t fd, int32_t want, int64_t ms) TN_INIT(0);

TN void *tn_loop_begin(void *u, int32_t (*watch)(void *, void *, int64_t, int32_t), void (*unwatch)(void *, void *, int64_t, int32_t), void (*wake)(void *)) {
    tn_loop *l = calloc(1, sizeof *l);
    if (!l) return 0;
    l->u = u; l->watch = watch; l->unwatch = unwatch; l->wake = wake; l->due = INT64_MAX;
    tn_loop_now = l;
    __atomic_store_n(&tn_wait_hook, tn_loop_wait, __ATOMIC_RELEASE);
    return l;
}
// when no coroutine sleeps
TN void tn_loop_end(void) {
    tn_loop *l = tn_loop_now;
    if (!l) return;
    for (tn_co *c = l->idle, *n; c; c = n) { n = c->next; tn_co_free(c); }
    tn_loop_now = 0;
    free(l);
}
// Whether the ended coroutine c once used more than 512 KB of its stack (as endless recursion does): such a one is not kept,
// as the pages would stay in use. This asks the system: looking at the page would take memory for it in every coroutine
// (16 KB on macOS).
#ifndef _WIN32
static int tn_co_deep(tn_co *c) {
    if (c->size < (2 << 20)) return 0;
    size_t page = (size_t)sysconf(_SC_PAGESIZE);
    char in[1] = {0};
    return mincore((void *)(((uintptr_t)c->stack + c->size - (512 << 10)) / page * page), page, (void *)in) == 0 && in[0] & 1;
}
#else
static int tn_co_deep(tn_co *c) { (void)c; return 0; }
#endif
static int tn_loop_go(tn_loop *l, tn_co *c) {
    l->now = c;
    int64_t done = tn_co_resume(c);
    l->now = 0;
    if (!done) return 0;
    c->next = l->idle; l->idle = c;
    l->nidle++;
    return 1;
}
// Runs f(arg) in a coroutine: 1 when it ended, 0 when it sleeps, -1 when there is no room for one more now (nothing ran).
TN int32_t tn_loop_run(void (*f)(void *), void *arg) {
    tn_loop *l = tn_loop_now;
    tn_co *c = l ? l->idle : 0;
    if (c) {
        l->idle = c->next; c->next = 0;
        if (--l->nidle < l->rest) l->rest = l->nidle;
    }
    else {
        if (l && l->n < TN_LOOP_MOST && (c = tn_co_make(f, arg, TN_LOOP_STACK))) { c->loop = l; l->n++; }
        else if (l && l->nasleep) return -1;
        else { f(arg); return 1; } // on this stack: then a wait holds the thread
    }
    c->f = f; c->arg = arg;
    c->done = 0; c->tr_n = 0;
    c->work = (tn_doing){0};
    c->held = tn_held_n;
    return tn_loop_go(l, c);
}
// The fd that `co` waits for (-1: not known) is ready (got: TN_WAIT_*), or cannot be waited for (got -1, err). An event that
// comes too late is ignored.
TN void tn_loop_event(void *co, int64_t fd, int32_t got, int32_t err) {
    tn_co *c = co;
    if (c->waits != TN_CO_FD || (fd >= 0 && c->fd != fd)) return;
    c->err = err;
    tn_loop_ready(c->loop, c, got);
}
static void tn_loop_remote(tn_loop *l) {
    if (!__atomic_load_n(&l->remote, __ATOMIC_RELAXED)) return;
    tn_co *c = __atomic_exchange_n(&l->remote, 0, __ATOMIC_SEQ_CST), *first = 0, *n;
    for (; c; c = n) { n = c->remote; c->remote = first; first = c; } // the oldest first
    for (c = first; c; c = n) {
        n = c->remote;
        __atomic_store_n(&c->queued, 0, __ATOMIC_SEQ_CST); // from here on it may be put in the list again
        if (c->waits == TN_CO_WAKE && __atomic_load_n(&c->woken, __ATOMIC_SEQ_CST)) tn_loop_ready(l, c, 1);
    }
}
// Keeps `most` of the ended coroutines, those that ended last, and the spare chunks of about as many.
static void tn_loop_keep(tn_loop *l, int64_t most) {
    tn_co **p = &l->idle;
    for (int64_t i = 0; *p && i < most; i++) p = &(*p)->next;
    while (*p) {
        tn_co *c = *p;
        if (__atomic_load_n(&c->queued, __ATOMIC_SEQ_CST)) { p = &c->next; continue; }
        *p = c->next;
        l->nidle--; l->n--;
        tn_co_free(c);
    }
    tn_chunk **s = &tn_spare;
    for (int64_t i = 0; *s && i < most; i++) s = &(*s)->before;
    for (tn_chunk *c = *s, *b; c; c = b) { b = c->before; tn_chunk_free(c); }
    *s = 0;
}
// About once a second: gives back what was not needed since the last time, and stacks that recursion used much of. Else each
// thread would keep the stacks and chunks of the most requests it ever had at once.
TN void tn_loop_tidy(void) {
    tn_loop *l = tn_loop_now;
    if (!l) return;
    int64_t most = l->nidle - l->rest;
    tn_loop_keep(l, most < 2 ? 2 : most);
    for (tn_co **p = &l->idle, *c; (c = *p);) {
        if (!tn_co_deep(c) || __atomic_load_n(&c->queued, __ATOMIC_SEQ_CST)) { p = &c->next; continue; }
        *p = c->next;
        l->nidle--; l->n--;
        tn_co_free(c);
    }
    l->rest = l->nidle;
}
// Lets the coroutines go on that are ready or whose time is up. Gives how many ms the loop may wait for events, at most `most`.
TN int64_t tn_loop_turn(int64_t most) {
    tn_loop *l = tn_loop_now;
    if (!l) return most;
    tn_loop_remote(l);
    int64_t now = 0;
    if (l->due != INT64_MAX && (now = tn_monotonic()) >= l->due) {
        int64_t due = INT64_MAX;
        for (tn_co *c = l->asleep, *n; c; c = n) {
            n = c->next;
            if (c->due <= now) tn_loop_ready(l, c, 0);
            else if (c->due < due) due = c->due;
        }
        l->due = due;
    }
    tn_co *last = l->ready_last; // those that get ready meanwhile: in the next turn, after new events
    for (tn_co *c = 0; c != last;) {
        c = l->ready;
        if (!(l->ready = c->next)) l->ready_last = 0;
        c->next = 0;
        tn_loop_go(l, c);
    }
    if (l->nidle > TN_LOOP_IDLE) tn_loop_keep(l, TN_LOOP_IDLE); // after many at once
    if (l->ready || __atomic_load_n(&l->remote, __ATOMIC_SEQ_CST)) return 0;
    if (l->due == INT64_MAX) return most;
    int64_t left = (l->due - tn_monotonic() + 999999) / 1000000;
    return left < 0 ? 0 : left < most ? left : most;
}
TN int64_t tn_loop_asleep(void) { tn_loop *l = tn_loop_now; return l ? l->nasleep + (l->ready != 0) : 0; }
// For WSAPoll: the coroutine after *at (0: the first) that waits for an fd; 0 when there is none.
TN int32_t tn_loop_fds(void **at, int64_t *fd, int32_t *want) {
    tn_loop *l = tn_loop_now;
    tn_co *c = *at ? ((tn_co *)*at)->next : l ? l->asleep : 0;
    while (c && c->waits != TN_CO_FD) c = c->next;
    if (!c) return 0;
    *at = c; *fd = c->fd; *want = c->want;
    return 1;
}

// ---- waiting, for the C code of standard modules ----
// tn_wait_fd: until the socket fd is ready to be read or written (want: TN_WAIT_READ, TN_WAIT_WRITE or both), at most ms
// (below 0: for ever). Gives what is ready, 0 when the time is up, -1 and errno when it cannot be waited for. An error or
// the end of the connection counts as ready: the next read tells it. It may be ready for nothing: try, wait again.
// want 0 and fd -1: only the time. In a coroutine of an event loop other work of the thread runs meanwhile, so nothing of
// the thread may be held across it (locks, static buffers); one coroutine waits for an fd at a time, and nobody closes
// it meanwhile. Elsewhere, and where the thread's own state is in use, it holds the thread.
TN int32_t tn_wait_fd(int64_t fd, int32_t want, int64_t ms) {
    int32_t (*hook)(int64_t, int32_t, int64_t) = __atomic_load_n(&tn_wait_hook, __ATOMIC_ACQUIRE);
    if (hook) { int32_t r = hook(fd, want, ms); if (r != -2) return r; }
    int64_t end = ms < 0 ? 0 : tn_monotonic() + (ms > INT64_MAX / 4000000 ? INT64_MAX / 4 : ms * 1000000);
    for (;;) {
        int64_t left = ms < 0 ? 60000 : (end - tn_monotonic() + 999999) / 1000000;
        if (left < 0) left = 0;
        int t = left > 60000 ? 60000 : (int)left, k;
#ifdef _WIN32
        if (!want) { Sleep((DWORD)t); k = 0; }
        else {
            struct { uintptr_t fd; short events, revents; } p = { (uintptr_t)fd, (short)((want & 1 ? 0x100 : 0) | (want & 2 ? 0x10 : 0)), 0 }; // WSAPOLLFD
            static int (WINAPI *poll_)(void *, ULONG, int);
            if (!poll_) poll_ = (int (WINAPI *)(void *, ULONG, int))(uintptr_t)GetProcAddress(GetModuleHandleA("ws2_32.dll"), "WSAPoll");
            if (!poll_ || (k = poll_(&p, 1, t)) < 0 || p.revents & 4) { errno = EBADF; return -1; }
            if (k > 0) return p.revents & 3 ? want : (p.revents & 0x300 ? 1 : 0) | (p.revents & 0x10 ? 2 : 0);
        }
#else
        struct pollfd p = { .fd = want ? (int)fd : -1, .events = (short)((want & TN_WAIT_READ ? POLLIN : 0) | (want & TN_WAIT_WRITE ? POLLOUT : 0)) };
        k = poll(&p, 1, t);
        if (k < 0 && errno != EINTR) return -1;
        if (k > 0 && p.revents & POLLNVAL) { errno = EBADF; return -1; }
        if (k > 0) return p.revents & (POLLERR | POLLHUP) ? want : (p.revents & POLLIN ? TN_WAIT_READ : 0) | (p.revents & POLLOUT ? TN_WAIT_WRITE : 0);
#endif
        if (ms >= 0 && tn_monotonic() >= end) return 0;
    }
}
// Whether tn_wait_fd would let other work run now (1), or hold the thread (0).
TN int32_t tn_can_wait(void) { return __atomic_load_n(&tn_wait_hook, __ATOMIC_ACQUIRE) && tn_loop_can() != 0; }
// Waiting until other code says so, for a queue that a module keeps under its own lock: s = tn_sleeper_me(), put s in the
// queue, unlock, tn_sleeper_sleep(s, ms), lock, take s out if it is still there. Whoever wakes takes s out of the
// queue and calls tn_sleeper_wake before it unlocks: so s cannot end while it is used.
typedef struct tn_co tn_sleeper;
// who runs now; null where tn_can_wait gives 0. Forgets earlier wakes.
TN tn_sleeper *tn_sleeper_me(void) {
    tn_co *c = tn_can_wait() ? tn_loop_can() : 0;
    if (c) __atomic_store_n(&c->woken, 0, __ATOMIC_SEQ_CST);
    return c;
}
// 1: woken, also when that was before; 0: the time is up
TN int32_t tn_sleeper_sleep(tn_sleeper *c, int64_t ms) {
    if (__atomic_load_n(&c->woken, __ATOMIC_SEQ_CST)) return 1;
    return tn_loop_sleep(c, TN_CO_WAKE, ms);
}
TN void tn_sleeper_wake(tn_sleeper *c) {
    tn_loop *l = c->loop;
    __atomic_store_n(&c->woken, 1, __ATOMIC_SEQ_CST);
    if (__atomic_exchange_n(&c->queued, 1, __ATOMIC_SEQ_CST)) return; // its loop has not looked yet
    tn_co *old = __atomic_load_n(&l->remote, __ATOMIC_RELAXED);
    do c->remote = old; while (!__atomic_compare_exchange_n(&l->remote, &old, c, 0, __ATOMIC_SEQ_CST, __ATOMIC_RELAXED));
    if (!old && l != tn_loop_now) l->wake(l->u);
}
#else // __wasi__: no second stack
TN int32_t tn_wait_fd(int64_t fd, int32_t want, int64_t ms) { (void)fd; (void)want; (void)ms; errno = ENOSYS; return -1; }
TN int32_t tn_can_wait(void) { return 0; }
#endif // __wasi__

#ifdef TN_TLB
// The thread-local state of the runtime on macOS (see TN_TLB): one field for each variable.
struct tn_tlb {
    char f_tn_err[4096];
    jmp_buf *f_tn_part;
    int f_tn_in_part;
    sigjmp_buf *f_tn_guard;
    tn_doing *f_tn_doing_now;
    tn_doing f_tn_main_doing;
    int32_t f_tn_tr_n;
    tn_tr_row *f_tn_tr;
    struct tn_copy *f_tn_copies;
    tn_arena_state f_tn_ar;
    int64_t f_tn_lim_max;
    int64_t f_tn_lim_used;
    char *f_tn_lim_base;
    int f_tn_lim_soft;
    tn_frees *f_tn_fspare;
#ifdef __APPLE__
    void *f_tn_kept;
    size_t f_tn_kept_n;
#endif
    tn_side *f_tn_sides;
    tn_side *f_tn_ks;
    int64_t f_tn_ksd;
    tn_text_table f_tn_texts;
    tn_cstr_slot f_tn_cstr_ring[TN_CSTR_SLOTS];
    unsigned f_tn_cstr_next;
    int f_tn_lib_depth;
    tn_cstr_slot *f_tn_cstr_nested;
    tn_str *f_tn_ctext;
    int f_tn_lib_nforeign;
    void **f_tn_pools;
    int64_t f_tn_npools;
    int64_t f_tn_cpools;
    void *f_tn_alt_stack;
    stack_t f_tn_alt_before;
    int f_tn_cap_llm_next;
    tn_arena f_tn_left;
    void *f_tn_left_blocks;
    tn_cb *f_tn_cb_top;
    int f_tn_role;
    int64_t f_tn_my_task;
    tn_waiter f_tn_task_waiter;
    tn_mx *f_tn_held[64];
    int f_tn_held_n;
    tn_head *f_tn_dying;
    int f_tn_ending;
    struct tn_loop *f_tn_loop_now;
    int *f_tn_stop_request;
    int f_tn_fnest;
    int f_tn_nest;
#ifdef __aarch64__
    tn_chan_flow f_tn_chan_local;
#endif
    int f_tn_lib_ready;
    char *f_tn_lib_base;
    uint64_t f_tn_lib_gen;
    uint64_t f_tn_lib_by_gen;
    const char *f_tn_lib_by;
    const char *f_tn_lib_fn;
    tn_lib_arena f_tn_lib_other;
    tn_lib_grave *f_tn_lib_graves;
    int f_tn_lib_ngraves;
    int f_tn_lib_grave0;
    size_t f_tn_lib_grave_bytes;
    int f_tn_lib_status;
    int32_t f_tn_lib_code;
    char f_tn_lib_msg[4096];
    void *f_tn_lib_foreign[64];
    int f_tn_lib_gmine;
#ifdef TN_LIB
    int f_tn_nviews;
    tn_span *f_tn_views;
    int f_tn_capviews;
#endif
    int f_tn_bad_again;
    uint64_t f_tn_rnd[5];
};
TN_VAR pthread_key_t tn_thkey;
static __attribute__((noinline, cold)) struct tn_tlb *tn_tlb_new(void) {
    struct tn_tlb *t = calloc(1, sizeof *t);
    if (!t || pthread_setspecific(tn_thkey, t)) {
        static const char m[] = "{\"ok\":false,\"runtime_error\":{\"code\":\"FDG1010\",\"message\":\"out of memory\"}}\n";
        tn_write(2, m, sizeof m - 1);
        _exit(101);
    }
    return t;
}
// The block of this thread. `const`: as with `__thread`, clang may keep its address within a function; not inlined,
// so that it stays one call that clang can keep (a call, as for `__thread` on macOS).
// The slot of a key is read where pthread_getspecific reads it: in the thread's table of keys, which on macOS is at
// tpidrro_el0 (ARM64) or %gs (x86-64), as in the runtime of Go; that saves the call into libpthread.
static __attribute__((noinline, const)) struct tn_tlb *tn_tlb(void) {
    struct tn_tlb *t;
#if defined(__aarch64__)
    uintptr_t tsd;
    __asm__("mrs %0, tpidrro_el0" : "=r"(tsd));
    t = ((struct tn_tlb **)(tsd & ~(uintptr_t)7))[tn_thkey];
#elif defined(__x86_64__)
    __asm__("movq %%gs:(,%1,8), %0" : "=r"(t) : "r"((uintptr_t)tn_thkey));
#else
    t = pthread_getspecific(tn_thkey);
#endif
    return TN_LIKELY(t != 0) ? t : tn_tlb_new();
}
#define TN_TLA(T, n, d) static inline __attribute__((always_inline)) T (*tn_tl_##n(void)) d { return &tn_tlb()->f_##n; }
TN_TLA(char, tn_err, [4096])
TN_TLA(uint64_t, tn_rnd, [5])
TN_TLA(jmp_buf *, tn_part, )
TN_TLA(int, tn_in_part, )
TN_TLA(sigjmp_buf *, tn_guard, )
TN_TLA(tn_doing *, tn_doing_now, )
TN_TLA(tn_doing, tn_main_doing, )
TN_TLA(int32_t, tn_tr_n, )
TN_TLA(tn_tr_row *, tn_tr, )
TN_TLA(struct tn_copy *, tn_copies, )
TN_TLA(tn_arena_state, tn_ar, )
TN_TLA(int64_t, tn_lim_max, )
TN_TLA(int64_t, tn_lim_used, )
TN_TLA(char *, tn_lim_base, )
TN_TLA(int, tn_lim_soft, )
TN_TLA(tn_frees *, tn_fspare, )
#ifdef __APPLE__
TN_TLA(void *, tn_kept, )
TN_TLA(size_t, tn_kept_n, )
#endif
TN_TLA(tn_side *, tn_sides, )
TN_TLA(tn_side *, tn_ks, )
TN_TLA(int64_t, tn_ksd, )
TN_TLA(tn_text_table, tn_texts, )
TN_TLA(tn_cstr_slot, tn_cstr_ring, [TN_CSTR_SLOTS])
TN_TLA(unsigned, tn_cstr_next, )
TN_TLA(int, tn_lib_depth, )
TN_TLA(tn_cstr_slot *, tn_cstr_nested, )
TN_TLA(tn_str *, tn_ctext, )
TN_TLA(int, tn_lib_nforeign, )
TN_TLA(void **, tn_pools, )
TN_TLA(int64_t, tn_npools, )
TN_TLA(int64_t, tn_cpools, )
TN_TLA(void *, tn_alt_stack, )
TN_TLA(stack_t, tn_alt_before, )
TN_TLA(int, tn_cap_llm_next, )
TN_TLA(tn_arena, tn_left, )
TN_TLA(void *, tn_left_blocks, )
TN_TLA(tn_cb *, tn_cb_top, )
TN_TLA(int, tn_role, )
TN_TLA(int64_t, tn_my_task, )
TN_TLA(tn_waiter, tn_task_waiter, )
TN_TLA(tn_mx *, tn_held, [64])
TN_TLA(int, tn_held_n, )
TN_TLA(tn_head *, tn_dying, )
TN_TLA(int, tn_ending, )
TN_TLA(tn_loop *, tn_loop_now, )
TN_TLA(int *, tn_stop_request, )
TN_TLA(int, tn_fnest, )
TN_TLA(int, tn_nest, )
#ifdef __aarch64__
TN_TLA(tn_chan_flow, tn_chan_local, )
#endif
TN_TLA(int, tn_lib_ready, )
TN_TLA(char *, tn_lib_base, )
TN_TLA(uint64_t, tn_lib_gen, )
TN_TLA(uint64_t, tn_lib_by_gen, )
TN_TLA(const char *, tn_lib_by, )
TN_TLA(const char *, tn_lib_fn, )
TN_TLA(tn_lib_arena, tn_lib_other, )
TN_TLA(tn_lib_grave *, tn_lib_graves, )
TN_TLA(int, tn_lib_ngraves, )
TN_TLA(int, tn_lib_grave0, )
TN_TLA(size_t, tn_lib_grave_bytes, )
TN_TLA(int, tn_lib_status, )
TN_TLA(int32_t, tn_lib_code, )
TN_TLA(char, tn_lib_msg, [4096])
TN_TLA(void *, tn_lib_foreign, [64])
TN_TLA(int, tn_lib_gmine, )
#ifdef TN_LIB
TN_TLA(int, tn_nviews, )
TN_TLA(tn_span *, tn_views, )
TN_TLA(int, tn_capviews, )
#endif
static int *tn_bad_again(void) {
    struct tn_tlb *t = pthread_getspecific(tn_thkey);
    return t ? &t->f_tn_bad_again : 0;
}
#ifndef TN_UNIT
// before main and before any thread: the key (the block of a thread ends with it), and the locks of the runtime
__attribute__((constructor)) static void tn_tlb_start(void) {
    pthread_key_create(&tn_thkey, free);
    // from tables: one store loop each instead of a copy of the start value for each lock, which is code
    static pthread_mutex_t *const mus[] = {&tn_gspare_mu, &tn_pool.lock, &tn_loose_mu, &tn_cb_mu, &tn_dl_mu, &tn_q.mu, &tn_tk_mu, &tn_fz_mu};
    static pthread_cond_t *const cvs[] = {&tn_pool.go, &tn_pool.ended, &tn_q.work, &tn_q.done, &tn_tk_cv};
    _Pragma("clang loop unroll(disable)")
    for (size_t i = 0; i < sizeof mus / sizeof *mus; i++) *mus[i] = (pthread_mutex_t)PTHREAD_MUTEX_INITIALIZER;
    _Pragma("clang loop unroll(disable)")
    for (size_t i = 0; i < sizeof cvs / sizeof *cvs; i++) *cvs[i] = (pthread_cond_t)PTHREAD_COND_INITIALIZER;
    tn_q_once = tn_fz_once = (pthread_once_t)PTHREAD_ONCE_INIT;
}
#endif
#endif // TN_TLB


// std/fs.c
// C side of the standard module `fs` (std/fs.fdg): folders, file details, copies, temporary files.
// Every function returns 0 (or a count) on success and -1 on failure; fdg_fs_error() then gives the reason.
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifndef _WIN32
#include <dirent.h>
#include <unistd.h>
#ifdef __APPLE__
#include <ftw.h>
#include <sys/attr.h>
#include <sys/clonefile.h>
#if __has_include(<sys/vnode.h>)
#include <sys/vnode.h>
#else // the iOS SDK has no sys/vnode.h; the values of enum vtype that getattrlistbulk gives
#define VREG 1
#define VDIR 2
#endif
#endif
#else
// Windows: the functions of POSIX that are used below, for paths in UTF-8 of any length
#define WIN32_LEAN_AND_MEAN
#include <io.h>
#include <wchar.h>
#include <windows.h>
wchar_t *tn_wide(const char *path); // the runtime's: as UTF-16, 0 with errno if it is no UTF-8
static int fs_win(BOOL ok) { // 0, or -1 with errno
    if (ok) return 0;
    switch (GetLastError()) {
    case ERROR_FILE_NOT_FOUND: case ERROR_PATH_NOT_FOUND: case ERROR_INVALID_NAME: case ERROR_BAD_PATHNAME:
    case ERROR_BAD_NETPATH: case ERROR_BAD_NET_NAME: case ERROR_INVALID_DRIVE: errno = ENOENT; break;
    case ERROR_ALREADY_EXISTS: case ERROR_FILE_EXISTS: errno = EEXIST; break;
    case ERROR_DIR_NOT_EMPTY: errno = ENOTEMPTY; break;
    case ERROR_DIRECTORY: errno = ENOTDIR; break;
    case ERROR_DISK_FULL: case ERROR_HANDLE_DISK_FULL: errno = ENOSPC; break;
    case ERROR_FILENAME_EXCED_RANGE: errno = ENAMETOOLONG; break;
    case ERROR_NOT_ENOUGH_MEMORY: case ERROR_OUTOFMEMORY: errno = ENOMEM; break;
    default: errno = EACCES;
    }
    return -1;
}
static int fs_rename(const char *from, const char *to) {
    wchar_t *f = tn_wide(from), *t = f ? tn_wide(to) : 0;
    int r = t ? fs_win(MoveFileExW(f, t, MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED)) : -1;
    int e = errno; free(f); free(t); errno = e;
    return r;
}
static int fs_path(const char *path, int what) { // 0 make a folder, 1 remove a folder, 2 remove a file
    wchar_t *w = tn_wide(path);
    int r = w ? fs_win(what == 0 ? CreateDirectoryW(w, 0) : what == 1 ? RemoveDirectoryW(w) : DeleteFileW(w)) : -1;
    int e = errno; free(w); errno = e;
    return r;
}
static int fs_open(const char *path, int flags, ...) {
    wchar_t *w = tn_wide(path);
    int f = w ? _wopen(w, flags, _S_IREAD | _S_IWRITE) : -1, e = errno;
    free(w); errno = e;
    return f;
}
struct fs_stat { int64_t st_size, st_mtime; int st_mode; };
static void fs_st(struct fs_stat *st, DWORD a, FILETIME t, DWORD high, DWORD low, const wchar_t *name) {
    st->st_size = a & FILE_ATTRIBUTE_DIRECTORY ? 0 : (int64_t)((uint64_t)high << 32 | low);
    st->st_mtime = (int64_t)(((uint64_t)t.dwHighDateTime << 32 | t.dwLowDateTime) / 10000000) - 11644473600;
    const wchar_t *dot = name ? wcsrchr(name, '.') : 0;
    int run = dot && (!_wcsicmp(dot, L".exe") || !_wcsicmp(dot, L".com") || !_wcsicmp(dot, L".bat") || !_wcsicmp(dot, L".cmd"));
    st->st_mode = a & FILE_ATTRIBUTE_DIRECTORY ? _S_IFDIR | 0777 : _S_IFREG | (a & FILE_ATTRIBUTE_READONLY ? 0444 : 0666) | (run ? 0111 : 0);
}
static int fs_hstat(HANDLE h, struct fs_stat *st, const wchar_t *name) {
    BY_HANDLE_FILE_INFORMATION i;
    if (GetFileType(h) != FILE_TYPE_DISK) { *st = (struct fs_stat){ .st_mode = _S_IFCHR | 0666 }; return 0; }
    if (!GetFileInformationByHandle(h, &i)) return fs_win(0);
    fs_st(st, i.dwFileAttributes, i.ftLastWriteTime, i.nFileSizeHigh, i.nFileSizeLow, name);
    return 0;
}
static int fs_stat(const char *path, struct fs_stat *st) { // of what a link leads to
    wchar_t *w = tn_wide(path);
    if (!w) return -1;
    HANDLE h = CreateFileW(w, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, 0);
    int r;
    if (h != INVALID_HANDLE_VALUE) {
        r = fs_hstat(h, st, w);
        CloseHandle(h);
    } else { // one that the system keeps for itself still has its entry in the folder
        DWORD e = GetLastError();
        WIN32_FIND_DATAW d;
        HANDLE f = e == ERROR_SHARING_VIOLATION || e == ERROR_ACCESS_DENIED ? FindFirstFileW(w, &d) : INVALID_HANDLE_VALUE;
        if (f == INVALID_HANDLE_VALUE || d.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) { SetLastError(e); r = fs_win(0); }
        else { fs_st(st, d.dwFileAttributes, d.ftLastWriteTime, d.nFileSizeHigh, d.nFileSizeLow, w); r = 0; }
        if (f != INVALID_HANDLE_VALUE) FindClose(f);
    }
    int e = errno; free(w); errno = e;
    return r;
}
static int fs_fstat(int f, struct fs_stat *st) { return fs_hstat((HANDLE)_get_osfhandle(f), st, 0); }
// Whether path, which has no separator at its end, is a link: a symbolic link, a junction, a mounted volume, and every
// reparse point of a kind not known here. Known ones that hold their own contents are no links: files of OneDrive
// and the like (cloud), deduplicated and compressed files.
static int fs_tag_link(DWORD t) {
    return !((t & 0xffff0fff) == 0x9000001a || t == 0x80000021 || t == 0x80000013 || t == 0x80000017);
}
static int fs_win_link(const char *path) {
    wchar_t *w = tn_wide(path);
    if (!w) return errno != EINVAL; // no file has such a name
    DWORD a = GetFileAttributesW(w);
    int r = 0;
    if (a == INVALID_FILE_ATTRIBUTES) {
        DWORD e = GetLastError();
        r = e != ERROR_FILE_NOT_FOUND && e != ERROR_PATH_NOT_FOUND && e != ERROR_INVALID_NAME;
    } else if (a & FILE_ATTRIBUTE_REPARSE_POINT) {
        WIN32_FIND_DATAW d;
        HANDLE h = FindFirstFileW(w, &d);
        r = h == INVALID_HANDLE_VALUE || fs_tag_link(d.dwReserved0);
        if (h != INVALID_HANDLE_VALUE) FindClose(h);
    }
    free(w);
    return r;
}
struct fs_dirent { unsigned char d_type; char d_name[4 * MAX_PATH]; };
typedef struct { HANDLE h; int first; WIN32_FIND_DATAW d; struct fs_dirent e; } fs_dir;
static fs_dir *fs_opendir(const char *path) {
    struct fs_stat st;
    if (fs_stat(path, &st)) return 0;
    if ((st.st_mode & _S_IFMT) != _S_IFDIR) { errno = ENOTDIR; return 0; }
    size_t n = strlen(path);
    char *all = malloc(n + 3);
    fs_dir *d = calloc(1, sizeof *d);
    wchar_t *w = 0;
    if (all && d) {
        memcpy(all, path, n);
        strcpy(all + n, n && (path[n - 1] == '/' || path[n - 1] == '\\' || path[n - 1] == ':') ? "*" : "/*");
        w = tn_wide(all);
    } else errno = ENOMEM;
    if (w) {
        d->h = FindFirstFileW(w, &d->d);
        d->first = 1;
        if (d->h == INVALID_HANDLE_VALUE && GetLastError() != ERROR_FILE_NOT_FOUND) { fs_win(0); free(w); w = 0; }
    }
    int e = errno;
    if (!w) { free(d); d = 0; }
    free(w); free(all); errno = e;
    return d;
}
static struct fs_dirent *fs_readdir(fs_dir *d) {
    if (d->h == INVALID_HANDLE_VALUE) return 0; // a drive without any file
    if (!d->first && !FindNextFileW(d->h, &d->d)) {
        if (GetLastError() != ERROR_NO_MORE_FILES) fs_win(0);
        return 0;
    }
    d->first = 0;
    DWORD a = d->d.dwFileAttributes;
    d->e.d_type = a & FILE_ATTRIBUTE_DIRECTORY && !(a & FILE_ATTRIBUTE_REPARSE_POINT && fs_tag_link(d->d.dwReserved0)) ? 4 : 8;
    if (WideCharToMultiByte(CP_UTF8, 0, d->d.cFileName, -1, d->e.d_name, sizeof d->e.d_name, 0, 0) <= 0) { fs_win(0); return 0; }
    return &d->e;
}
static void fs_closedir(fs_dir *d) {
    if (d->h != INVALID_HANDLE_VALUE) FindClose(d->h);
    free(d);
}
// only to the end of this file: in a release build the C files of std are one unit
#pragma push_macro("DT_DIR")
#pragma push_macro("DT_UNKNOWN")
#undef DT_DIR
#undef DT_UNKNOWN
#define DT_DIR 4
#define DT_UNKNOWN 0
#define S_ISLNK(m) 0
#define DIR fs_dir
#define dirent fs_dirent
#define opendir fs_opendir
#define readdir fs_readdir
#define closedir fs_closedir
#define stat fs_stat
#define lstat fs_stat
#define fstat fs_fstat
#define open fs_open
#define rename fs_rename
#define mkdir(p, m) fs_path(p, 0)
#define rmdir(p) fs_path(p, 1)
#define unlink(p) fs_path(p, 2)
#endif
#ifndef O_BINARY
#define O_BINARY 0
#endif

// the runtime's check of capabilities (spec/permissions.md): stops the program unless it may read (0) or write (1)
// path; +2: the name itself, not what a link of that name leads to
void tn_cap_path(const char *path, int32_t how);
int32_t tn_caps_limited(void);

static _Thread_local char fs_err[256];
static _Thread_local char *fs_buf;
static _Thread_local size_t fs_len, fs_cap;

static _Thread_local int fs_errno;
static int64_t fs_fail(void) {
    fs_errno = errno;
    snprintf(fs_err, sizeof fs_err, "%s", strerror(errno));
    return -1;
}
static inline const char *fdg_fs_error(void) { return fs_err; }
// the errno of the last failure, and the system's text of one
static inline int32_t fdg_fs_errno(void) { return fs_errno; }
static inline const char *fdg_fs_system(int32_t e) { return strerror(e); }

static int fs_add(const char *s, size_t n) {
    if (fs_len + n + 2 > fs_cap) {
        size_t cap = fs_cap ? fs_cap * 2 : 4096;
        while (cap < fs_len + n + 2) cap *= 2;
        char *b = realloc(fs_buf, cap);
        if (!b) return -1;
        fs_buf = b;
        fs_cap = cap;
    }
    memcpy(fs_buf + fs_len, s, n);
    fs_len += n;
    fs_buf[fs_len] = 0;
    return 0;
}

// A copy of path without separators at its end: "link/" names what the link leads to, but fs.remove is about the link.
static char *fs_bare(const char *path) {
    size_t n = strlen(path), least = 1;
    char *p = malloc(n + 1);
    if (!p) return NULL;
    memcpy(p, path, n + 1);
#ifdef _WIN32
    if (n > 2 && p[1] == ':') least = 3; // C:/
    while (n > least && (p[n - 1] == '/' || p[n - 1] == '\\')) p[--n] = 0;
#else
    while (n > least && p[n - 1] == '/') p[--n] = 0;
#endif
    return p;
}

static int fs_cmp(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

// The next entry of d, or null at the end (errno 0) or for an error (errno).
static struct dirent *fs_next(DIR *d) {
    errno = 0;
    return readdir(d);
}

// The names in dir, sorted, without . and ..; fdg_fs_text() gives them with '/' in between (no name has one).
static inline int64_t fdg_fs_list(const char *dir) {
    tn_cap_path(dir, 0);
    DIR *d = opendir(dir);
    if (!d) return fs_fail();
    char *local[64], **names = local;
    int bad;
    size_t n = 0, cap = sizeof local / sizeof local[0];
    struct dirent *e;
    while ((e = fs_next(d))) {
        if (e->d_name[0] == '.' &&
            (e->d_name[1] == 0 || (e->d_name[1] == '.' && e->d_name[2] == 0))) continue;
        if (n == cap) {
            if (cap > SIZE_MAX / 2 / sizeof *names) goto list_oom;
            size_t next = cap * 2;
            char **x = names == local ? malloc(next * sizeof *names) : realloc(names, next * sizeof *names);
            if (!x) goto list_oom;
            if (names == local) memcpy(x, local, n * sizeof *names);
            names = x;
            cap = next;
        }
        char *name = strdup(e->d_name);
        if (!name) goto list_oom;
        names[n++] = name;
    }
    bad = errno; // part of a folder is not given as all of it
    closedir(d);
    if (!bad) {
        qsort(names, n, sizeof *names, fs_cmp);
        fs_len = 0;
        if (fs_add("", 0)) bad = ENOMEM;
        for (size_t i = 0; i < n && !bad; i++)
            if ((i && fs_add("/", 1)) || fs_add(names[i], strlen(names[i]))) bad = ENOMEM;
    }
    goto list_end;
list_oom:
    closedir(d);
    bad = ENOMEM;
list_end:
    for (size_t i = 0; i < n; ++i) free(names[i]);
    if (names != local) free(names);
    errno = bad;
    return bad ? fs_fail() : (int64_t)n;
}

// Paths of entries are kept in blocks that never move (struct fs_path_block), one list for each folder of a walk.
static _Thread_local int fs_with_info; // the details of each file too
struct fs_path_block { struct fs_path_block *next; size_t used, cap; char data[]; };
// where fs_path_alloc takes room: the blocks of the folder of a walk that is being read
static _Thread_local struct fs_path_block **fs_into;
static void fs_blocks_free(struct fs_path_block *b) {
    while (b) { struct fs_path_block *x = b->next; free(b); b = x; }
}
static char *fs_path_alloc(size_t n) {
    struct fs_path_block **list = fs_into;
    struct fs_path_block *b = *list;
    if (!b || n > b->cap - b->used) {
        size_t cap = n > 16384 ? n : 16384;
        if (cap > SIZE_MAX - sizeof *b) { errno = ENOMEM; return NULL; }
        b = malloc(sizeof *b + cap);
        if (!b) return NULL;
        b->next = *list;
        b->used = 0;
        b->cap = cap;
        *list = b;
    }
    char *p = b->data + b->used;
    b->used += n;
    return p;
}


struct fs_entry { char *name; size_t len; int folder; int64_t info[5]; };
// out: size, modified (seconds), modified (nanoseconds), kind (1 file, 2 folder, 3 other), mode bits
static void fs_info(const struct stat *st, int64_t *out) {
    out[0] = (int64_t)st->st_size;
#ifdef _WIN32
    out[1] = (int64_t)st->st_mtime;
    out[2] = 0;
#elif defined __APPLE__
    out[1] = (int64_t)st->st_mtimespec.tv_sec;
    out[2] = (int64_t)st->st_mtimespec.tv_nsec;
#else
    out[1] = (int64_t)st->st_mtim.tv_sec;
    out[2] = (int64_t)st->st_mtim.tv_nsec;
#endif
    out[3] = S_ISREG(st->st_mode) ? 1 : S_ISDIR(st->st_mode) ? 2 : 3;
    out[4] = (int64_t)(st->st_mode & 07777);
}
static int fs_entry_cmp(const void *a, const void *b) {
    return strcmp(((const struct fs_entry *)a)->name, ((const struct fs_entry *)b)->name);
}

// The entries of one folder of a walk.
struct fs_entries { struct fs_entry local[64], *es; size_t n, cap; };
// A new entry for the name, its path made of dir and name; 0 when memory ran out (errno).
static struct fs_entry *fs_entry_add(struct fs_entries *l, const char *dir, size_t dl, const char *name, size_t nl) {
    size_t prefix = dl + (dl && dir[dl - 1] != '/');
    if (l->n == l->cap) {
        if (l->cap > SIZE_MAX / 2 / sizeof *l->es) { errno = ENOMEM; return 0; }
        size_t next = l->cap * 2;
        struct fs_entry *x = l->es == l->local ? malloc(next * sizeof *l->es) : realloc(l->es, next * sizeof *l->es);
        if (!x) { errno = ENOMEM; return 0; }
        if (l->es == l->local) memcpy(x, l->local, l->n * sizeof *l->es);
        l->es = x;
        l->cap = next;
    }
    if (nl >= SIZE_MAX - prefix) { errno = ENOMEM; return 0; }
    char *p = fs_path_alloc(prefix + nl + 1);
    if (!p) { errno = ENOMEM; return 0; }
    memcpy(p, dir, dl);
    if (prefix != dl) p[dl] = '/';
    memcpy(p + prefix, name, nl);
    p[prefix + nl] = 0;
    struct fs_entry *e = &l->es[l->n];
    e->name = p;
    e->len = prefix + nl;
    e->folder = 0;
    return e;
}
static void fs_entries_free(struct fs_entries *l) {
    if (l->es != l->local) free(l->es);
}

static void fs_entries_sort(struct fs_entries *l) {
    struct fs_entry *es = l->es;
    size_t n = l->n;
    if (n <= 16) {
        for (size_t i = 1; i < n; ++i) {
            struct fs_entry entry = es[i];
            size_t j = i;
            while (j && strcmp(es[j - 1].name, entry.name) > 0) {
                es[j] = es[j - 1];
                --j;
            }
            if (j != i) es[j] = entry;
        }
    } else {
        size_t i = 1;
        while (i < n && strcmp(es[i - 1].name, es[i].name) <= 0) ++i;
        if (i < n) qsort(es, n, sizeof *es, fs_entry_cmp);
    }
}
#ifdef __APPLE__
// fdg_fs_walk_info on macOS: getattrlistbulk gives the names of a folder with their details, many in one call, as
// fts and so nftw do; a stat for each file would take twice as long.
// The entries of dir with their details, sorted, into l (set up empty by the caller); a folder below that cannot
// be opened has none. -1 with errno, l freed, when dir is the top one and cannot be read, or on any other failure.
static int fs_read_bulk(const char *dir, size_t dl, int top, struct fs_entries *l) {
    int fd = open(dir, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (fd < 0) return top || errno == ENAMETOOLONG ? -1 : 0;
    struct attrlist al = {0};
    al.bitmapcount = ATTR_BIT_MAP_COUNT;
    al.commonattr = ATTR_CMN_RETURNED_ATTRS | ATTR_CMN_NAME | ATTR_CMN_OBJTYPE | ATTR_CMN_MODTIME | ATTR_CMN_ACCESSMASK;
    al.fileattr = ATTR_FILE_DATALENGTH;
    static _Thread_local char *buf;
    enum { SIZE = 65536 };
    if (!buf && !(buf = malloc(SIZE))) { close(fd); errno = ENOMEM; return -1; }
    int bad = 0;
    for (;;) {
        // the layout of each entry is fixed: attributes that it has not are there with zeros
        int k = getattrlistbulk(fd, &al, buf, SIZE, FSOPT_PACK_INVAL_ATTRS);
        if (k < 0) { bad = errno; break; }
        if (k == 0) break;
        char *p = buf;
        for (int i = 0; i < k; i++) {
            char *at = p;
            uint32_t len;
            attribute_set_t got;
            attrreference_t name;
            fsobj_type_t type;
            struct timespec when;
            uint32_t mode;
            off_t size;
            memcpy(&len, at, 4);
            at += 4;
            memcpy(&got, at, sizeof got);
            at += sizeof got;
            memcpy(&name, at, sizeof name);
            const char *nm = at + name.attr_dataoffset;
            at += sizeof name;
            memcpy(&type, at, sizeof type);
            at += sizeof type;
            memcpy(&when, at, sizeof when);
            at += sizeof when;
            memcpy(&mode, at, 4);
            at += 4;
            memcpy(&size, at, sizeof size);
            const char *entry_end = p + len;
            p = (char *)entry_end;
            if (!(got.commonattr & ATTR_CMN_NAME) || name.attr_length < 1) continue;
            size_t nl = strnlen(nm, (size_t)name.attr_length);
            if (nm[0] == '.' && (nl == 1 || (nl == 2 && nm[1] == '.'))) continue;
            struct fs_entry *e = fs_entry_add(l, dir, dl, nm, nl);
            if (!e) { bad = errno; break; }
            int all = (got.commonattr & (ATTR_CMN_OBJTYPE | ATTR_CMN_MODTIME | ATTR_CMN_ACCESSMASK)) ==
                (ATTR_CMN_OBJTYPE | ATTR_CMN_MODTIME | ATTR_CMN_ACCESSMASK);
            if (all && type == VDIR) e->folder = 1;
            else if (all && type == VREG && got.fileattr & ATTR_FILE_DATALENGTH) {
                e->info[0] = (int64_t)size;
                e->info[1] = (int64_t)when.tv_sec;
                e->info[2] = (int64_t)when.tv_nsec;
                e->info[3] = 1;
                e->info[4] = (int64_t)(mode & 07777);
            } else {
                // a link (fs.info gives what it leads to), something else, or details that are missing: stat
                struct stat st;
                if (fstatat(fd, e->name + e->len - nl, &st, 0)) {
                    struct stat ls;
                    // a folder whose link is not followed, as walk does; a file gone meanwhile is left out
                    if (fstatat(fd, e->name + e->len - nl, &ls, AT_SYMLINK_NOFOLLOW) || !S_ISDIR(ls.st_mode)) continue;
                    e->folder = 1;
                } else if (!S_ISLNK(st.st_mode) && type == VDIR) e->folder = 1;
                else fs_info(&st, e->info);
            }
            l->n++;
        }
        if (bad) break;
    }
    close(fd);
    if (bad) {
        fs_entries_free(l);
        errno = bad; // part of a folder is not given as all of it
        return -1;
    }
    fs_entries_sort(l);
    return 0;
}
#endif

// The entries of dir, sorted, into l (set up empty by the caller), as fs_read_bulk; with their details when
// fs_with_info is set.
static int fs_read(const char *dir, size_t dl, int top, struct fs_entries *l) {
    DIR *d = opendir(dir);
    // a path longer than the system takes (1024 bytes on macOS) is an error, not a folder left out: the files below
    // it could not be read, removed or copied by their paths either
    if (!d) return top || errno == ENAMETOOLONG ? -1 : 0;
    struct dirent *e;
    while ((e = fs_next(d))) {
        if (e->d_name[0] == '.' &&
            (e->d_name[1] == 0 || (e->d_name[1] == '.' && e->d_name[2] == 0))) continue;
        size_t nl = strlen(e->d_name);
        struct fs_entry *x = fs_entry_add(l, dir, dl, e->d_name, nl);
        if (!x) {
            closedir(d);
            fs_entries_free(l);
            errno = ENOMEM;
            return -1;
        }
        int folder = 0;
#ifdef DT_DIR
        if (e->d_type == DT_DIR) folder = 1;
        else if (e->d_type == DT_UNKNOWN)
#endif
        {
            struct stat st;
            folder = !lstat(x->name, &st) && S_ISDIR(st.st_mode);
        }
        if (!folder && fs_with_info) {
            // as fs.info: what a link leads to
            struct stat st;
#ifdef _WIN32
            if (stat(x->name, &st)) continue; // gone meanwhile, or no longer readable
#else
            if (fstatat(dirfd(d), e->d_name, &st, 0)) continue;
#endif
            fs_info(&st, x->info);
        }
        x->folder = folder;
        l->n++;
    }
    if (errno) { // part of a folder is not given as all of it
        int bad = errno;
        closedir(d);
        fs_entries_free(l);
        errno = bad;
        return -1;
    }
    closedir(d);
    fs_entries_sort(l);
    return 0;
}

// ---------- the files below a folder, one by one (fs.walk, fs.walk_info, fs.files) ----------
// The paths of all files below a folder, at any depth, sorted per folder, a folder's files where it stands among
// its names; links to folders are not followed, folders below that cannot be read are left out. Only the folders
// that the walk is in are in memory.
// A folder that is being gone through: its entries, sorted, with their paths in blocks of its own, and the next one.
struct fs_level { struct fs_entries l; struct fs_path_block *blocks; size_t i; };
typedef struct { struct fs_level *v; size_t n, cap; int info; } fs_files;

static void fs_level_end(struct fs_level *x) {
    fs_entries_free(&x->l);
    fs_blocks_free(x->blocks);
}
// The folder dir as the next level; -1 (errno) when the top one cannot be read or memory ran out.
static int fs_level_push(fs_files *w, const char *dir, size_t dl, int top) {
    if (w->n == w->cap) {
        size_t cap = w->cap ? w->cap * 2 : 8;
        struct fs_level *v = realloc(w->v, cap * sizeof *v);
        if (!v) { errno = ENOMEM; return -1; }
        // levels move: a level's entries in its own room (as long as it has not grown) move with it
        for (size_t j = 0; j < w->n; j++)
            if (v[j].l.cap == sizeof v[j].l.local / sizeof v[j].l.local[0]) v[j].l.es = v[j].l.local;
        w->v = v;
        w->cap = cap;
    }
    struct fs_level *x = &w->v[w->n];
    x->l.es = x->l.local;
    x->l.n = 0;
    x->l.cap = sizeof x->l.local / sizeof x->l.local[0];
    x->blocks = 0;
    x->i = 0;
    fs_into = &x->blocks;
    fs_with_info = w->info;
#ifdef __APPLE__
    int r = w->info ? fs_read_bulk(dir, dl, top, &x->l) : fs_read(dir, dl, top, &x->l);
#else
    int r = fs_read(dir, dl, top, &x->l);
#endif
    fs_with_info = 0;
    fs_into = 0;
    if (r < 0) {
        int bad = errno;
        fs_blocks_free(x->blocks);
        errno = bad;
        return -1;
    }
    w->n++;
    return 0;
}
// info: the details of each file too (walk_info, files), read with the folder
static inline void *fdg_fs_files(const char *dir, int32_t info) {
    tn_cap_path(dir, 0);
    fs_files *w = calloc(1, sizeof *w);
    if (!w) { errno = ENOMEM; fs_fail(); return 0; }
    w->info = info;
    if (fs_level_push(w, dir, strlen(dir), 1) < 0) {
        fs_fail();
        free(w->v);
        free(w);
        return 0;
    }
    return w;
}
static inline void fdg_fs_files_close(void *p) {
    fs_files *w = p;
    if (!w) return;
    while (w->n) fs_level_end(&w->v[--w->n]);
    free(w->v);
    free(w);
}
static _Thread_local const char *fs_file;
// The next file for fdg_fs_file, its details in out as fdg_fs_item_info gives them: 1; 0 at the end, -1 when
// memory ran out (errno). Its path stays until the next call.
static inline int32_t fdg_fs_files_next(void *p, int64_t *out) {
    fs_files *w = p;
    while (w->n) {
        struct fs_level *x = &w->v[w->n - 1];
        if (x->i == x->l.n) {
            fs_level_end(x);
            w->n--;
            continue;
        }
        struct fs_entry *e = &x->l.es[x->i++];
        if (e->folder) {
            // a folder below that cannot be read is left out, as walk does
            if (fs_level_push(w, e->name, e->len, 0) < 0) { fs_fail(); return -1; }
            continue;
        }
        memcpy(out, e->info, sizeof e->info);
        fs_file = e->name;
        return 1;
    }
    return 0;
}
static inline const char *fdg_fs_file(void) { return fs_file ? fs_file : ""; }

static inline const char *fdg_fs_text(void) { return fs_buf ? fs_buf : ""; }

// out: size, modified (seconds), modified (nanoseconds), kind (1 file, 2 folder, 3 other), mode bits
static inline int32_t fdg_fs_kind(const char *path) {
    tn_cap_path(path, 0);
    struct stat st;
    if (stat(path, &st)) return (int32_t)fs_fail();
    return S_ISREG(st.st_mode) ? 1 : S_ISDIR(st.st_mode) ? 2 : 3;
}

static inline int32_t fdg_fs_stat(const char *path, int64_t *out) {
    tn_cap_path(path, 0);
    struct stat st;
    if (stat(path, &st)) return (int32_t)fs_fail();
    fs_info(&st, out);
    return 0;
}

// Like mkdir -p: also the folders above; a folder that is already there is fine.
static inline int32_t fdg_fs_mkdir(const char *path) {
    tn_cap_path(path, 1);
    size_t n = strlen(path);
    char *p = malloc(n + 1);
    if (!p) return (int32_t)fs_fail();
    memcpy(p, path, n + 1);
    size_t i = 1;
#ifdef _WIN32
    for (char *q = p; *q; q++) if (*q == '\\') *q = '/';
    if (n > 1 && p[1] == ':') i = 3; // C:/ is there
    else if (p[0] == '/' && p[1] == '/') { // //server/share/ too
        for (i = 2; i < n && p[i] != '/'; i++) {}
        for (i++; i < n && p[i] != '/'; i++) {}
        i++;
    }
#endif
    for (; i <= n; i++) {
        if ((p[i] == '/' || p[i] == 0) && p[i - 1] != '/') {
            char c = p[i];
            p[i] = 0;
            struct stat st;
            if (mkdir(p, 0777) && (errno != EEXIST || stat(p, &st) || !S_ISDIR(st.st_mode))) {
                if (errno == EEXIST) errno = ENOTDIR;
                free(p);
                return (int32_t)fs_fail();
            }
            p[i] = c;
        }
    }
    free(p);
    return 0;
}

// Removes a file or a link, also a link to a folder; what it leads to stays.
static inline int32_t fdg_fs_unlink(const char *path) {
    char *p = fs_bare(path);
    if (!p) return (int32_t)fs_fail();
    tn_cap_path(p, 3);
#ifdef _WIN32
    wchar_t *w = tn_wide(p);
    DWORD a = w ? GetFileAttributesW(w) : INVALID_FILE_ATTRIBUTES;
    free(w);
    int bad = a != INVALID_FILE_ATTRIBUTES && a & FILE_ATTRIBUTE_DIRECTORY && fs_win_link(p) ? rmdir(p) : unlink(p);
#else
    int bad = unlink(p);
#endif
    if (bad) fs_fail();
    free(p);
    return bad ? -1 : 0;
}
static inline int32_t fdg_fs_rmdir(const char *path) { tn_cap_path(path, 3); return rmdir(path) ? (int32_t)fs_fail() : 0; }
// Writes n bytes of text to path, replacing the file (append 0) or adding to its end (append 1); creates it.
static inline int32_t fdg_fs_write(const char *path, const char *text, int64_t n, int32_t append) {
    tn_cap_path(path, 1);
    int f = open(path, O_WRONLY | O_CREAT | O_BINARY | (append ? O_APPEND : O_TRUNC), 0666);
    if (f < 0) return (int32_t)fs_fail();
    for (int64_t w = 0; w < n;) {
        ssize_t x = write(f, text + w, (size_t)(n - w));
        if (x < 0) {
            if (errno == EINTR) continue;
            fs_fail();
            close(f);
            return -1;
        }
        w += x;
    }
    if (close(f) != 0) return (int32_t)fs_fail();
    return 0;
}
// fs.read: up to n bytes of path from byte `at` on, written in place into the text that Fledge gets (fewer at
// the end of the file); fdg_fs_read_failed tells whether it failed (fs_err says why).
char *tn_module_room(int64_t n);
void tn_module_room_end(char *p, int64_t k);
static _Thread_local int fs_read_bad;
static inline const char *fdg_fs_read(int64_t at, int64_t n, const char *path) {
    tn_cap_path(path, 0);
    fs_read_bad = 1;
    if (at < 0 || n < 0) { errno = EINVAL; fs_fail(); return ""; }
    int f = open(path, O_RDONLY | O_BINARY);
    if (f < 0) { fs_fail(); return ""; }
    struct stat st;
    if (fstat(f, &st) != 0) { fs_fail(); close(f); return ""; }
    if (S_ISDIR(st.st_mode)) { errno = EISDIR; fs_fail(); close(f); return ""; }
    // no more room than the file has, when its size is known
    if (S_ISREG(st.st_mode)) n = at >= (int64_t)st.st_size ? 0 : (n < (int64_t)st.st_size - at ? n : (int64_t)st.st_size - at);
#ifdef _WIN32
    if (_lseeki64(f, at, SEEK_SET) < 0) { fs_fail(); close(f); return ""; }
#else
    if (lseek(f, (off_t)at, SEEK_SET) < 0) { fs_fail(); close(f); return ""; }
#endif
    char *p = tn_module_room(n);
    int64_t k = 0;
    while (k < n) {
        ssize_t x = read(f, p + k, (size_t)(n - k > (1 << 30) ? 1 << 30 : n - k));
        if (x < 0) {
            if (errno == EINTR) continue;
            fs_fail(); close(f); tn_module_room_end(p, 0); return p;
        }
        if (x == 0) break;
        k += x;
    }
    close(f);
    tn_module_room_end(p, k);
    fs_read_bad = 0;
    return p;
}
static inline int32_t fdg_fs_read_failed(void) { return fs_read_bad; }
static inline int32_t fdg_fs_rename(const char *from, const char *to) { tn_cap_path(from, 3); tn_cap_path(to, 3); return rename(from, to) ? (int32_t)fs_fail() : 0; }
// Is path a link? Folders are removed without following links. -1 when its last part is `.` or `..`, which would lead
// through a link and cannot be removed anyway.
static inline int32_t fdg_fs_is_link(const char *path) {
    char *p = fs_bare(path);
    if (!p) return (int32_t)fs_fail();
    size_t n = strlen(p), i = n;
    while (i && p[i - 1] != '/'
#ifdef _WIN32
           && p[i - 1] != '\\' && p[i - 1] != ':'
#endif
    ) i--;
    if (!strcmp(p + i, ".") || !strcmp(p + i, "..")) {
        free(p);
        errno = EINVAL;
        return (int32_t)fs_fail();
    }
    tn_cap_path(p, 2);
#ifdef _WIN32
    int link = fs_win_link(p);
#else
    struct stat st;
    int link = lstat(p, &st) == 0 && S_ISLNK(st.st_mode);
#endif
    free(p);
    return link;
}

// fs.remove of a folder that is no link: everything in it, links not followed, then itself. 0 when done; -1 when
// something could not be removed, with its path in fdg_fs_text(); 2 on Windows and WASI (no dup), where fs.fdg does it
// name by name.
#if !defined _WIN32 && !defined __wasi__
// The names in the folder fd, read before any is removed (a folder that changes while it is read may skip some).
static char *fs_names(int fd, size_t *n) {
    DIR *d = fdopendir(fd);
    if (!d) { close(fd); return 0; }
    size_t cap = 4096, k = 0;
    char *b = malloc(cap);
    struct dirent *e;
    errno = 0;
    while (b && (e = readdir(d))) {
        if (e->d_name[0] == '.' && (e->d_name[1] == 0 || (e->d_name[1] == '.' && e->d_name[2] == 0))) continue;
        size_t l = strlen(e->d_name) + 1;
        if (k + l > cap) {
            char *x = realloc(b, cap *= 2);
            if (!x) { free(b); b = 0; errno = ENOMEM; break; }
            b = x;
        }
        memcpy(b + k, e->d_name, l);
        k += l;
    }
    int bad = b ? errno : ENOMEM;
    closedir(d);
    if (bad) { free(b); errno = bad; return 0; }
    *n = k;
    return b;
}
// The folders that fs_rm_dir is in, from the top one down. Only the lowest FS_RM_OPEN of them keep their folder
// open (and the top one): a tree deeper than the open files a process may have is removed too, without recursion.
#define FS_RM_OPEN 32
struct fs_rm_level { int fd; char *names; size_t n, i, at; const char *name; };
// The open folder of level k; one that was closed is opened again from the nearest open one above it, a name at a
// time, never through a link. Of the levels opened on the way only the lowest FS_RM_OPEN stay open.
static int fs_rm_fd(struct fs_rm_level *v, size_t k) {
    size_t j = k;
    while (v[j].fd < 0) j--;
    for (j++; j <= k; j++) {
        v[j].fd = openat(v[j - 1].fd, v[j].name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        if (v[j].fd < 0) return -1;
        if (j - 1 > 0 && j - 1 + FS_RM_OPEN <= k) { close(v[j - 1].fd); v[j - 1].fd = -1; }
    }
    return v[k].fd;
}
// Removes the folder `name` of `parent` and everything in it; fs_buf has its path, for errors, at its end (at).
static int fs_rm_dir(int parent, const char *name, size_t at) {
    struct fs_rm_level *v = 0;
    size_t d = 0, cap = 0;
    int r = 0, top = parent;
    for (;;) {
        // go into the folder `name` of `parent`
        if (d == cap) {
            struct fs_rm_level *x = realloc(v, (cap = cap ? cap * 2 : 16) * sizeof *v);
            if (!x) { errno = ENOMEM; r = -1; break; }
            v = x;
        }
        int fd = openat(parent, name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        size_t n = 0;
        char *names = fd < 0 ? 0 : fs_names(dup(fd), &n);
        if (!names) { if (fd >= 0) { int bad = errno; close(fd); errno = bad; } r = -1; break; }
        v[d] = (struct fs_rm_level){ fd, names, n, 0, at, name };
        d++;
        if (d > FS_RM_OPEN + 1 && v[d - 1 - FS_RM_OPEN].fd >= 0) {
            close(v[d - 1 - FS_RM_OPEN].fd);
            v[d - 1 - FS_RM_OPEN].fd = -1;
        }
        // the next folder in it, or up when it is empty
        int down = 0;
        while (d && !down && !r) {
            struct fs_rm_level *x = &v[d - 1];
            if (x->i < x->n) {
                const char *e = x->names + x->i;
                x->i += strlen(e) + 1;
                fs_len = x->at;
                if (fs_add("/", 1) || fs_add(e, strlen(e))) { errno = ENOMEM; r = -1; break; }
                int f = fs_rm_fd(v, d - 1);
                struct stat st;
                if (f < 0) { r = -1; break; }
                if (fstatat(f, e, &st, AT_SYMLINK_NOFOLLOW)) { if (errno == ENOENT) continue; r = -1; break; }
                if (S_ISDIR(st.st_mode)) { parent = f; name = e; at = fs_len; down = 1; }
                else if (unlinkat(f, e, 0) && errno != ENOENT) r = -1;
                continue;
            }
            // empty: remove it from its parent
            if (x->fd >= 0) close(x->fd);
            x->fd = -1;
            fs_len = x->at;
            if (fs_buf) fs_buf[x->at] = 0;
            int p = d == 1 ? top : fs_rm_fd(v, d - 2);
            if (d > 1 && p < 0) { r = -1; break; }
            if (unlinkat(p, x->name, AT_REMOVEDIR)) r = -1;
            free(x->names);
            x->names = 0;
            d--;
        }
        if (!down || r) break;
    }
    int bad = errno;
    while (d) {
        d--;
        if (v[d].fd >= 0) close(v[d].fd);
        free(v[d].names);
    }
    free(v);
    errno = bad;
    return r;
}
#endif
static inline int32_t fdg_fs_remove_tree(const char *path) {
    tn_cap_path(path, 3);
#if defined _WIN32 || defined __wasi__
    (void)path;
    return 2;
#else
    fs_len = 0;
    if (fs_add(path, strlen(path))) { errno = ENOMEM; return (int32_t)fs_fail(); }
    if (fs_rm_dir(AT_FDCWD, path, fs_len)) return (int32_t)fs_fail();
    return 0;
#endif
}

#ifdef _WIN32
// The file or folder that path leads to, only to ask about it; INVALID_HANDLE_VALUE if there is none.
static HANDLE fs_handle(const char *path) {
    wchar_t *w = tn_wide(path);
    HANDLE h = w ? CreateFileW(w, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, 0) : INVALID_HANDLE_VALUE;
    free(w);
    return h;
}
#endif
// Whether both paths lead to one file or folder that is there: also through links and by another name of it.
static int fs_same(const char *a, const char *b) {
#ifdef _WIN32
    HANDLE x = fs_handle(a), y = fs_handle(b);
    BY_HANDLE_FILE_INFORMATION i, j;
    // some network drives give 0 for every file
    int r = x != INVALID_HANDLE_VALUE && y != INVALID_HANDLE_VALUE && GetFileInformationByHandle(x, &i) && GetFileInformationByHandle(y, &j)
        && (i.nFileIndexHigh || i.nFileIndexLow) && i.dwVolumeSerialNumber == j.dwVolumeSerialNumber && i.nFileIndexHigh == j.nFileIndexHigh && i.nFileIndexLow == j.nFileIndexLow;
    if (x != INVALID_HANDLE_VALUE) CloseHandle(x);
    if (y != INVALID_HANDLE_VALUE) CloseHandle(y);
    return r;
#else
    struct stat i, j;
    return !stat(a, &i) && !stat(b, &j) && i.st_ino && i.st_ino == j.st_ino && i.st_dev == j.st_dev;
#endif
}
// Whether the folder from is to, or a folder above it; to need not be there yet.
static inline int32_t fdg_fs_inside(const char *from, const char *to) {
    tn_cap_path(from, 0);
    tn_cap_path(to, 1);
    int r = 0;
    // the part of to that is there
    char *p = fs_bare(to);
    struct stat st;
    while (p && stat(p, &st)) {
        size_t n = strlen(p);
#ifdef _WIN32
        while (n && p[n - 1] != '/' && p[n - 1] != '\\') n--;
#else
        while (n && p[n - 1] != '/') n--;
#endif
        if (n == strlen(p)) { free(p); return 0; } // not even the root
        if (!n) { free(p); p = strdup("."); break; }
        p[n] = 0;
        char *q = fs_bare(p);
        free(p);
        p = q;
    }
    if (!p) return 0;
#ifdef _WIN32
    // the system's own names of both: that of from begins the other
    HANDLE x = fs_handle(from), y = fs_handle(p);
    DWORD n = 32768;
    wchar_t *a = malloc(n * sizeof *a), *b = malloc(n * sizeof *b);
    if (a && b && x != INVALID_HANDLE_VALUE && y != INVALID_HANDLE_VALUE) {
        DWORD i = GetFinalPathNameByHandleW(x, a, n, 0), j = GetFinalPathNameByHandleW(y, b, n, 0);
        if (i && a[i - 1] == '\\') i--; // a drive
        r = i && i < n && j < n && i <= j && !_wcsnicmp(a, b, i) && (i == j || b[i] == '\\');
    }
    free(a);
    free(b);
    if (x != INVALID_HANDLE_VALUE) CloseHandle(x);
    if (y != INVALID_HANDLE_VALUE) CloseHandle(y);
#else
    // up from there, `..` by `..`, to the root, which is its own parent
    struct stat top, up;
    fs_len = 0;
    if (!stat(from, &top) && top.st_ino && !stat(p, &st) && !fs_add(p, strlen(p))) for (;;) {
        if (st.st_ino == top.st_ino && st.st_dev == top.st_dev) { r = 1; break; }
        if (fs_add("/..", 3) || stat(fs_buf, &up) || (up.st_ino == st.st_ino && up.st_dev == st.st_dev)) break;
        st = up;
    }
#endif
    free(p);
    return r;
}

static inline int32_t fdg_fs_copy(const char *from, const char *to) {
    tn_cap_path(from, 0);
    tn_cap_path(to, 1);
    if (fs_same(from, to)) { // opening it for the copy would empty it
        fs_errno = EINVAL;
        snprintf(fs_err, sizeof fs_err, "both are the same file");
        return -1;
    }
    int a = open(from, O_RDONLY | O_BINARY);
    if (a < 0) return (int32_t)fs_fail();
    struct stat st;
    fstat(a, &st);
    int b = open(to, O_WRONLY | O_CREAT | O_TRUNC | O_BINARY, st.st_mode & 0777);
    if (b < 0) {
        fs_fail();
        close(a);
        return -1;
    }
    static _Thread_local char buf[1 << 16];
    for (;;) {
        ssize_t k = read(a, buf, sizeof buf);
        if (k == 0) break;
        if (k < 0) {
            if (errno == EINTR) continue;
            goto bad;
        }
        for (ssize_t w = 0; w < k;) {
            ssize_t x = write(b, buf + w, (size_t)(k - w));
            if (x < 0) {
                if (errno == EINTR) continue;
                goto bad;
            }
            w += x;
        }
    }
    close(a);
    if (close(b)) return (int32_t)fs_fail();
    return 0;
bad:
    fs_fail();
    close(a);
    close(b);
    return -1;
}

#ifdef __APPLE__
static int fs_plain(const char *path, const struct stat *st, int kind, struct FTW *at) {
    (void)path; (void)at;
    return !(kind == FTW_D && S_ISDIR(st->st_mode)) && !(kind == FTW_F && S_ISREG(st->st_mode));
}
#endif
// macOS: a folder of only folders and plain files becomes a clone (APFS: one call, the data shared until changed),
// as `cp -c` does, when to does not exist yet. 1 if done; 0 when the caller copies file by file: links (copy follows
// them), other kinds of files, another volume, limited capabilities, other systems.
static inline int32_t fdg_fs_clone(const char *from, const char *to) {
#ifdef __APPLE__
    tn_cap_path(from, 0);
    tn_cap_path(to, 1);
    struct stat st;
    if (tn_caps_limited() || lstat(from, &st) || !S_ISDIR(st.st_mode) || lstat(to, &st) == 0 || errno != ENOENT) return 0;
    if (nftw(from, fs_plain, 64, FTW_PHYS) != 0) return 0;
    return clonefile(from, to, CLONE_NOFOLLOW) == 0;
#else
    (void)from; (void)to;
    return 0;
#endif
}

// A new empty file or folder in the temporary folder; fdg_fs_text() gives its path.
static inline int32_t fdg_fs_temp(int32_t folder) {
#ifdef _WIN32
    static const wchar_t *const vars[] = { L"TMPDIR", L"TEMP", L"TMP" };
    char dir[4 * MAX_PATH] = "";
    for (int i = 0; i < 3 && !*dir; i++) {
        wchar_t v[MAX_PATH + 1];
        DWORD k = GetEnvironmentVariableW(vars[i], v, MAX_PATH + 1);
        if (!k || k > MAX_PATH || WideCharToMultiByte(CP_UTF8, 0, v, -1, dir, sizeof dir, 0, 0) <= 0) *dir = 0;
    }
    if (!*dir) strcpy(dir, ".");
#else
    const char *dir = getenv("TMPDIR");
    if (!dir || !*dir) dir = "/tmp";
#endif
    tn_cap_path(dir, 1);
    size_t n = strlen(dir);
    while (n > 1 && dir[n - 1] == '/') n--;
    fs_len = 0;
    fs_add(dir, n);
    fs_add("/fledge-XXXXXX", 14);
#ifdef _WIN32
    // a new name until one is free; _mktemp_s gives 26 names per pattern, so the pattern changes too
    char *x = fs_buf + fs_len - 6;
    for (int i = 0;; i++) {
        snprintf(x, 7, "%06x", (unsigned)((GetTickCount() * 2654435761u + (unsigned)i * 40503u + GetCurrentProcessId()) & 0xffffff));
        int r = folder ? mkdir(fs_buf, 0700) : open(fs_buf, O_WRONLY | O_CREAT | O_EXCL | O_BINARY, 0600);
        if (r >= 0) {
            if (!folder) close(r);
            return 0;
        }
        if (errno != EEXIST || i > 1000) return (int32_t)fs_fail();
    }
#elif defined(__wasi__)
    // WASI has no mkdtemp: random names until one is free
    char *x = fs_buf + fs_len - 6;
    for (int i = 0;; i++) {
        snprintf(x, 7, "%06x", (unsigned)(arc4random() & 0xffffff));
        int r = folder ? mkdir(fs_buf, 0700) : open(fs_buf, O_WRONLY | O_CREAT | O_EXCL, 0600);
        if (r >= 0) {
            if (!folder) close(r);
            return 0;
        }
        if (errno != EEXIST || i > 1000) return (int32_t)fs_fail();
    }
#else
    if (folder) {
        if (!mkdtemp(fs_buf)) return (int32_t)fs_fail();
    } else {
        int fd = mkstemp(fs_buf);
        if (fd < 0) return (int32_t)fs_fail();
        close(fd);
    }
    return 0;
#endif
}

// ---------- lines of a file, one by one (fs.lines, fs.next) ----------
typedef struct {
    FILE *f;
    char *b;
    size_t cap, i, n;
} fs_lines;

static inline void *fdg_fs_lines(const char *path) {
    tn_cap_path(path, 0);
    int fd = open(path, O_RDONLY | O_BINARY);
    if (fd < 0) { fs_fail(); return 0; }
#ifdef _WIN32
    FILE *f = _fdopen(fd, "rb");
#else
    FILE *f = fdopen(fd, "rb");
#endif
    if (!f) { fs_fail(); close(fd); return 0; }
    fs_lines *l = calloc(1, sizeof *l);
    if (!l) { fclose(f); errno = ENOMEM; fs_fail(); return 0; }
    l->f = f;
    return l;
}

static inline void fdg_fs_lines_close(void *p) {
    fs_lines *l = p;
    if (!l) return;
    if (l->f) fclose(l->f);
    free(l->b);
    free(l);
}

static _Thread_local const char *fs_line;

// The next line, without its "\n" or "\r\n", for fdg_fs_line: its length; -1 at the end, -2 for a read error,
// -3 for a zero byte in the line.
static inline int64_t fdg_fs_next_line(void *p) {
    fs_lines *l = p;
    for (;;) {
        char *nl = l->i < l->n ? memchr(l->b + l->i, '\n', l->n - l->i) : 0;
        if (nl || (!l->f && l->i < l->n)) {
            size_t end = nl ? (size_t)(nl - l->b) : l->n;
            size_t from = l->i;
            l->i = nl ? end + 1 : end;
            if (end > from && l->b[end - 1] == '\r') end--;
            l->b[end] = 0; // room: the '\n', or the byte kept free after n
            if (memchr(l->b + from, 0, end - from)) return -3;
            fs_line = l->b + from;
            return (int64_t)(end - from);
        }
        if (!l->f) return -1;
        if (l->i) { memmove(l->b, l->b + l->i, l->n - l->i); l->n -= l->i; l->i = 0; }
        if (l->cap - l->n < 65536 + 1) {
            size_t cap = l->cap ? l->cap * 2 : 65536 + 1;
            while (cap - l->n < 65536 + 1) cap *= 2;
            char *b = realloc(l->b, cap);
            if (!b) { errno = ENOMEM; fs_fail(); return -2; }
            l->b = b; l->cap = cap;
        }
        size_t got = fread(l->b + l->n, 1, l->cap - l->n - 1, l->f);
        if (got == 0) {
            int bad = ferror(l->f);
            if (bad) fs_fail();
            fclose(l->f);
            l->f = 0;
            if (bad) return -2;
        }
        l->n += got;
    }
}

static inline const char *fdg_fs_line(void) { return fs_line; }
static inline _Bool fdg_fs_null(void *p) { return p == 0; }

#ifdef _WIN32
#undef S_ISLNK
#undef DIR
#undef dirent
#undef opendir
#undef readdir
#undef closedir
#undef stat
#undef lstat
#undef fstat
#undef open
#undef rename
#undef mkdir
#undef rmdir
#undef unlink
#pragma pop_macro("DT_DIR")
#pragma pop_macro("DT_UNKNOWN")
#endif

// std/process.c
// C side of the standard module `process` (std/process.fdg): running programs, environment, current folder.
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <poll.h>
#include <signal.h>
#include <spawn.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

extern char **environ;
#endif

// the runtime's checks of capabilities (spec/permissions.md); each stops the program when it is not allowed
void tn_cap_need(int32_t kind, const char *what);
void tn_cap_env(const char *name);
void tn_cap_path(const char *path, int32_t how);

// What a program writes, kept in chunks of 1 MB: no copy of all of it whenever it doubles. The chunks of the last
// program are kept for the next one (p_spare): the system's malloc keeps freed memory in the process anyway, but would
// touch new pages for the next one.
typedef struct p_chunk { struct p_chunk *next; size_t len; char d[1 << 20]; } p_chunk;
typedef struct { p_chunk *first, *last; size_t len; } pbuf;
static _Thread_local pbuf p_out, p_err;
static _Thread_local p_chunk *p_spare;
static _Thread_local char p_why[256];

static void p_clear(pbuf *b) {
    for (p_chunk *c = b->first, *next; c; c = next) {
        next = c->next;
        c->next = p_spare;
        p_spare = c;
    }
    b->first = b->last = 0;
    b->len = 0;
}
// Room at the end of b, *n bytes of it; 0 if memory ran out.
static char *p_space(pbuf *b, size_t *n) {
    p_chunk *c = b->last;
    if (!c || c->len == sizeof c->d) {
        p_chunk *x = p_spare;
        if (x) p_spare = x->next;
        else if (!(x = malloc(sizeof *x))) return 0;
        x->next = 0;
        x->len = 0;
        if (c) c->next = x;
        else b->first = x;
        b->last = c = x;
    }
    *n = sizeof c->d - c->len;
    return c->d + c->len;
}
static void p_wrote(pbuf *b, size_t n) {
    b->last->len += n;
    b->len += n;
}
static void p_add(pbuf *b, const char *s, size_t n) {
    while (n) {
        size_t k;
        char *to = p_space(b, &k);
        if (!to) return;
        if (k > n) k = n;
        memcpy(to, s, k);
        p_wrote(b, k);
        s += k;
        n -= k;
    }
}
#ifndef _WIN32
// Reads from fd straight to the end of b.
static ssize_t p_read(pbuf *b, int fd) {
    size_t n;
    char *to = p_space(b, &n);
    if (!to) {
        errno = ENOMEM;
        return -1;
    }
    ssize_t m = read(fd, to, n);
    if (m > 0) p_wrote(b, (size_t)m);
    return m;
}
#endif

// What the program wrote, as a text that Fledge takes as it is (tn_module_room), zero bytes too.
char *tn_module_room(int64_t n);
void tn_module_room_end(char *p, int64_t k);
static const char *p_text(pbuf *b) {
    char *t = tn_module_room((int64_t)b->len), *to = t;
    for (p_chunk *c = b->first; c; c = c->next) {
        memcpy(to, c->d, c->len);
        to += c->len;
    }
    tn_module_room_end(t, (int64_t)b->len);
    p_clear(b);
    return t;
}
static inline const char *fdg_process_out(void) { return p_text(&p_out); }
static inline const char *fdg_process_err(void) { return p_text(&p_err); }
static inline int64_t fdg_process_out_len(void) { return (int64_t)p_out.len; }
static inline const char *fdg_process_why(void) { return p_why; }

#ifdef _WIN32
// Windows: CreateProcessW with a command line quoted as CommandLineToArgvW reads it; one thread writes the input
// and one reads stderr while this one reads stdout. Text in and out is UTF-8.
static wchar_t *p_wide(const char *s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, 0, 0);
    wchar_t *w = malloc((size_t)(n > 0 ? n : 1) * sizeof *w);
    if (w && MultiByteToWideChar(CP_UTF8, 0, s, -1, w, n) <= 0) w[0] = 0;
    return w;
}
static char *p_utf8(const wchar_t *w, char *to, int cap) {
    if (WideCharToMultiByte(CP_UTF8, 0, w, -1, to, cap, 0, 0) <= 0) to[0] = 0;
    return to;
}
static void p_win_why(void) {
    DWORD e = GetLastError();
    if (e == ERROR_FILE_NOT_FOUND || e == ERROR_PATH_NOT_FOUND) snprintf(p_why, sizeof p_why, "%s", strerror(ENOENT));
    else if (!FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, 0, e, 0, p_why, sizeof p_why, 0))
        snprintf(p_why, sizeof p_why, "Windows error %lu", (unsigned long)e);
    size_t n = strlen(p_why);
    while (n && (p_why[n - 1] == '\n' || p_why[n - 1] == '\r' || p_why[n - 1] == '.')) p_why[--n] = 0;
}
// the command line, one piece after another
typedef struct { char *d; size_t len, cap; } p_line;
static void p_line_add(p_line *b, const char *s, size_t n) {
    if (b->len + n + 1 > b->cap) {
        size_t cap = b->cap ? b->cap : 256;
        while (cap < b->len + n + 1) cap *= 2;
        char *d = realloc(b->d, cap);
        if (!d) return;
        b->d = d;
        b->cap = cap;
    }
    memcpy(b->d + b->len, s, n);
    b->len += n;
    b->d[b->len] = 0;
}
#define p_add p_line_add
// one argument, quoted when it needs it (the rules of CommandLineToArgvW)
static void p_quote(p_line *b, const char *a) {
    if (*a && !strpbrk(a, " \t\n\v\"")) { p_add(b, a, strlen(a)); return; }
    p_add(b, "\"", 1);
    for (const char *c = a;; c++) {
        size_t bs = 0;
        while (*c == '\\') { c++; bs++; }
        if (!*c) { for (size_t i = 0; i < bs * 2; i++) p_add(b, "\\", 1); break; }
        if (*c == '"') { for (size_t i = 0; i < bs * 2 + 1; i++) p_add(b, "\\", 1); }
        else for (size_t i = 0; i < bs; i++) p_add(b, "\\", 1);
        p_add(b, c, 1);
    }
    p_add(b, "\"", 1);
}
#undef p_add
typedef struct { HANDLE h; pbuf *to; const char *from; int64_t n; } p_pipe;
static DWORD WINAPI p_reader(void *u) {
    p_pipe *p = u;
    char buf[65536];
    DWORD k;
    while (ReadFile(p->h, buf, sizeof buf, &k, 0) && k) p_add(p->to, buf, k);
    return 0;
}
static DWORD WINAPI p_writer(void *u) {
    p_pipe *p = u;
    DWORD k;
    for (int64_t at = 0; at < p->n; at += k) {
        DWORD want = p->n - at > (1 << 20) ? (1 << 20) : (DWORD)(p->n - at);
        if (!WriteFile(p->h, p->from + at, want, &k, 0) || !k) break;
    }
    CloseHandle(p->h);
    return 0;
}
static inline int32_t fdg_process_run(const char *cmd, const char *args, int32_t n, const char *input, int64_t in_len) {
    tn_cap_need('p', "run a program");
    p_clear(&p_out);
    p_clear(&p_err);
    p_why[0] = 0;
    p_line line = {0};
    p_quote(&line, cmd);
    const char *a = args;
    for (int32_t i = 0; i < n; i++) {
        p_line_add(&line, " ", 1);
        p_quote(&line, a);
        a += strlen(a) + 1;
    }
    wchar_t *wl = p_wide(line.d ? line.d : "");
    free(line.d);
    SECURITY_ATTRIBUTES sa = { sizeof sa, 0, TRUE };
    HANDLE in_r, in_w, out_r, out_w, err_r, err_w;
    if (!wl || !CreatePipe(&in_r, &in_w, &sa, 0) || !CreatePipe(&out_r, &out_w, &sa, 0) || !CreatePipe(&err_r, &err_w, &sa, 0)) {
        p_win_why();
        free(wl);
        return -1;
    }
    SetHandleInformation(in_w, HANDLE_FLAG_INHERIT, 0);
    SetHandleInformation(out_r, HANDLE_FLAG_INHERIT, 0);
    SetHandleInformation(err_r, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW si = { .cb = sizeof si, .dwFlags = STARTF_USESTDHANDLES, .hStdInput = in_r, .hStdOutput = out_w, .hStdError = err_w };
    PROCESS_INFORMATION pi;
    BOOL ok = CreateProcessW(0, wl, 0, 0, TRUE, CREATE_UNICODE_ENVIRONMENT, 0, 0, &si, &pi);
    if (!ok) p_win_why();
    free(wl);
    CloseHandle(in_r); CloseHandle(out_w); CloseHandle(err_w);
    if (!ok) { CloseHandle(in_w); CloseHandle(out_r); CloseHandle(err_r); return -1; }
    CloseHandle(pi.hThread);
    p_pipe pw = { in_w, 0, input, in_len }, pe = { err_r, &p_err, 0, 0 }, po = { out_r, &p_out, 0, 0 };
    HANDLE tw = CreateThread(0, 0, p_writer, &pw, 0, 0), te = CreateThread(0, 0, p_reader, &pe, 0, 0);
    if (!tw) CloseHandle(in_w);
    if (!te) p_reader(&pe); // no thread: read stderr first (may block a chatty child; rare)
    p_reader(&po);
    if (te) { WaitForSingleObject(te, INFINITE); CloseHandle(te); }
    if (tw) { WaitForSingleObject(tw, INFINITE); CloseHandle(tw); }
    CloseHandle(out_r); CloseHandle(err_r);
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 0;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    return (int32_t)code;
}

static _Thread_local char *p_env;
static inline int32_t fdg_process_has_env(const char *name) {
    tn_cap_env(name);
    wchar_t *w = p_wide(name);
    DWORD n = w ? GetEnvironmentVariableW(w, 0, 0) : 0;
    int has = n > 0 || (w && GetLastError() != ERROR_ENVVAR_NOT_FOUND);
    free(w);
    return has;
}
static inline const char *fdg_process_env(const char *name) {
    tn_cap_env(name);
    wchar_t *w = p_wide(name);
    DWORD n = w ? GetEnvironmentVariableW(w, 0, 0) : 0;
    wchar_t *v = n ? malloc(n * sizeof *v) : 0;
    free(p_env);
    p_env = 0;
    if (v && GetEnvironmentVariableW(w, v, n) < n) {
        int k = WideCharToMultiByte(CP_UTF8, 0, v, -1, 0, 0, 0, 0);
        if (k > 0 && (p_env = malloc((size_t)k))) p_utf8(v, p_env, k);
    }
    free(v);
    free(w);
    return p_env ? p_env : "";
}
// SetEnvironmentVariableW for children, _wputenv_s for getenv in this process
static inline int32_t fdg_process_set_env(const char *name, const char *value) {
    tn_cap_env(name);
    wchar_t *n = p_wide(name), *v = p_wide(value);
    int ok = n && v && *n && !wcschr(n, L'=') && SetEnvironmentVariableW(n, v);
    if (ok) _wputenv_s(n, v); // an empty value takes it out of getenv's copy, but GetEnvironmentVariableW has it
    free(n); free(v);
    if (!ok) { errno = EINVAL; snprintf(p_why, sizeof p_why, "%s", strerror(errno)); }
    return ok ? 0 : -1;
}
static inline int32_t fdg_process_unset_env(const char *name) {
    tn_cap_env(name);
    wchar_t *n = p_wide(name);
    int ok = n && *n && !wcschr(n, L'=');
    if (ok) { SetEnvironmentVariableW(n, 0); _wputenv_s(n, L""); }
    free(n);
    return ok ? 0 : -1;
}
static inline int32_t fdg_process_pid(void) { return (int32_t)GetCurrentProcessId(); }

static _Thread_local char p_cwd[MAX_PATH * 4 * 3];
static inline const char *fdg_process_cwd(void) {
    wchar_t w[MAX_PATH * 4];
    DWORD n = GetCurrentDirectoryW(MAX_PATH * 4, w);
    if (!n || n >= MAX_PATH * 4) return "";
    for (wchar_t *c = w; *c; c++) if (*c == L'\\') *c = L'/';
    return p_utf8(w, p_cwd, sizeof p_cwd);
}
static inline int32_t fdg_process_cd(const char *dir) {
    tn_cap_path(dir, 0);
    wchar_t *w = p_wide(dir);
    int ok = w && SetCurrentDirectoryW(w);
    if (!ok) p_win_why();
    free(w);
    return ok ? 0 : -1;
}
#else
// A channel for stdout or stderr of the program, [0] to read: on macOS a pair of sockets with buffers of 1 MB, which
// takes the output of a program more than twice as fast as a pipe and its 64 KB (libuv, and so Node and Bun, do the
// same); else a pipe.
static int p_channel(int fd[2]) {
#ifdef __APPLE__
    if (!socketpair(AF_UNIX, SOCK_STREAM, 0, fd)) {
        int size = 1 << 20;
        setsockopt(fd[0], SOL_SOCKET, SO_RCVBUF, &size, sizeof size);
        setsockopt(fd[1], SOL_SOCKET, SO_SNDBUF, &size, sizeof size);
        return 0;
    }
#endif
    return pipe(fd);
}

// Runs cmd with the arguments in args (n of them, each ended by a zero byte), feeding it input, and keeps what it
// writes to stdout and stderr. The exit code, 128 + the signal that ended it, or -1 if it could not start.
static inline int32_t fdg_process_run(const char *cmd, const char *args, int32_t n, const char *input, int64_t in_len) {
    tn_cap_need('p', "run a program");
    p_clear(&p_out);
    p_clear(&p_err);
    p_why[0] = 0;
    char **argv = calloc((size_t)n + 2, sizeof *argv);
    if (!argv) return -1;
    argv[0] = (char *)cmd;
    const char *a = args;
    for (int32_t i = 0; i < n; i++) {
        argv[i + 1] = (char *)a;
        a += strlen(a) + 1;
    }
    int in[2], out[2], err[2];
    if (pipe(in) || p_channel(out) || p_channel(err)) {
        snprintf(p_why, sizeof p_why, "%s", strerror(errno));
        free(argv);
        return -1;
    }
    posix_spawn_file_actions_t fa;
    posix_spawn_file_actions_init(&fa);
    posix_spawn_file_actions_adddup2(&fa, in[0], 0);
    posix_spawn_file_actions_adddup2(&fa, out[1], 1);
    posix_spawn_file_actions_adddup2(&fa, err[1], 2);
    int fds[6] = {in[0], in[1], out[0], out[1], err[0], err[1]};
    for (int i = 0; i < 6; i++) posix_spawn_file_actions_addclose(&fa, fds[i]);
    // the signals of a program that a shell starts: this thread may block them (those of servers do), or the program
    // may be one that ignores SIGPIPE
    posix_spawnattr_t at;
    sigset_t none, dfl;
    sigemptyset(&none);
    sigemptyset(&dfl); sigaddset(&dfl, SIGPIPE);
    posix_spawnattr_init(&at);
    posix_spawnattr_setsigmask(&at, &none);
    posix_spawnattr_setsigdefault(&at, &dfl);
    posix_spawnattr_setflags(&at, POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF);
    pid_t pid;
    int r = posix_spawnp(&pid, cmd, &fa, &at, argv, environ);
    posix_spawnattr_destroy(&at);
    posix_spawn_file_actions_destroy(&fa);
    free(argv);
    close(in[0]);
    close(out[1]);
    close(err[1]);
    if (r) {
        snprintf(p_why, sizeof p_why, "%s", strerror(r));
        close(in[1]);
        close(out[0]);
        close(err[0]);
        return -1;
    }
    // A program that ends before it has read its input must not end this one. Only this pipe or thread is concerned:
    // other threads may run programs at the same time.
#ifdef F_SETNOSIGPIPE
    fcntl(in[1], F_SETNOSIGPIPE, 1);
#else
    sigset_t was;
    int quiet = pthread_sigmask(SIG_BLOCK, &dfl, &was) == 0 && !sigismember(&was, SIGPIPE);
#endif
    int64_t sent = 0;
    if (in_len == 0) {
        close(in[1]);
        in[1] = -1;
    } else {
        fcntl(in[1], F_SETFL, O_NONBLOCK);
    }
    int open_out = 1, open_err = 1;
    while (open_out || open_err || in[1] >= 0) {
        struct pollfd p[3];
        int k = 0, io = -1, ie = -1, ii = -1;
        if (open_out) { io = k; p[k].fd = out[0]; p[k++].events = POLLIN; }
        if (open_err) { ie = k; p[k].fd = err[0]; p[k++].events = POLLIN; }
        if (in[1] >= 0) { ii = k; p[k].fd = in[1]; p[k++].events = POLLOUT; }
        if (poll(p, (nfds_t)k, -1) < 0) {
            if (errno == EINTR) continue;
            break;
        }
        if (io >= 0 && p[io].revents) {
            ssize_t m = p_read(&p_out, out[0]);
            if (m <= 0 && (m == 0 || errno != EINTR)) open_out = 0;
        }
        if (ie >= 0 && p[ie].revents) {
            ssize_t m = p_read(&p_err, err[0]);
            if (m <= 0 && (m == 0 || errno != EINTR)) open_err = 0;
        }
        if (ii >= 0 && p[ii].revents) {
            ssize_t m = write(in[1], input + sent, (size_t)(in_len - sent));
            if (m > 0) sent += m;
            if (sent >= in_len || (m < 0 && errno != EAGAIN && errno != EINTR)) {
                close(in[1]);
                in[1] = -1;
            }
        }
    }
#ifndef F_SETNOSIGPIPE
    if (quiet) {
        struct timespec now = { 0, 0 };
        while (sigtimedwait(&dfl, 0, &now) < 0 && errno == EINTR) {}
        pthread_sigmask(SIG_SETMASK, &was, 0);
    }
#endif
    if (in[1] >= 0) close(in[1]);
    close(out[0]);
    close(err[0]);
    int st = 0;
    while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
    if (WIFSIGNALED(st)) return 128 + WTERMSIG(st);
    return WEXITSTATUS(st);
}

static inline int32_t fdg_process_has_env(const char *name) { tn_cap_env(name); return getenv(name) != 0; }
static inline const char *fdg_process_env(const char *name) {
    tn_cap_env(name);
    const char *v = getenv(name);
    return v ? v : "";
}
static inline int32_t fdg_process_set_env(const char *name, const char *value) { tn_cap_env(name); return setenv(name, value, 1) ? -1 : 0; }
static inline int32_t fdg_process_unset_env(const char *name) { tn_cap_env(name); return unsetenv(name) ? -1 : 0; }
static inline int32_t fdg_process_pid(void) { return (int32_t)getpid(); }

static _Thread_local char p_cwd[4096];
static inline const char *fdg_process_cwd(void) { return getcwd(p_cwd, sizeof p_cwd) ? p_cwd : ""; }
static inline int32_t fdg_process_cd(const char *dir) {
    tn_cap_path(dir, 0);
    if (chdir(dir)) {
        snprintf(p_why, sizeof p_why, "%s", strerror(errno));
        return -1;
    }
    return 0;
}
#endif // _WIN32

static inline int64_t tn_f2i(double x) { double c = x > -9223372036854775808.0 ? x : -9223372036854775808.0; return x != x ? 0 : c >= 9223372036854775808.0 ? INT64_MAX : (int64_t)c; }
static inline int32_t tn_f2i32(double x) { double c = x > -2147483648.0 ? x : -2147483648.0; c = c < 2147483647.0 ? c : 2147483647.0; return x == x ? (int32_t)c : 0; }
static inline uint64_t tn_f2u(double x) { if (!(x > 0)) return 0; if (x >= 18446744073709551616.0) return UINT64_MAX; return (uint64_t)x; }
#if defined(__clang__) && __clang_major__ >= 14
typedef unsigned _BitInt(8) tn_u8;
typedef signed _BitInt(8) tn_i8;
#else
typedef uint8_t tn_u8;
typedef int8_t tn_i8;
#endif
typedef struct S_1_Machine S_1_Machine;
typedef struct S_1_Need S_1_Need;
typedef struct S_1_Status S_1_Status;
typedef struct S_2_Info S_2_Info;
typedef struct S_2_Found S_2_Found;
typedef struct S_2_Files S_2_Files;
typedef struct S_2_Lines S_2_Lines;
typedef struct S_3_TextSpot S_3_TextSpot;
typedef struct S_3_Node S_3_Node;
typedef struct S_3__Reader S_3__Reader;
typedef struct S_3__Builder S_3__Builder;
typedef struct S_3__Out S_3__Out;
typedef struct S_3_Row S_3_Row;
typedef struct S_3__Writer S_3__Writer;
typedef struct S_3_Composed S_3_Composed;
typedef struct S_3__Family S_3__Family;
typedef struct S_4_Output S_4_Output;
typedef struct { int32_t tag; } tn_enum;
struct S_2_Info { int64_t f0; double f1; int32_t f4; uint8_t f2; uint8_t f3; };
_Static_assert((sizeof(struct S_2_Info) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Info, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Info, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Info, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Info, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Info, f3) == 21, "layout");
_Static_assert(sizeof(struct S_2_Info) == 24, "layout");
static inline S_2_Info *B_S_2_Info(S_2_Info v) { S_2_Info *p = tn_alloc(sizeof(S_2_Info)); *p = v; return p; }
static inline S_2_Info *BI_S_2_Info(S_2_Info v, tn_side *s) { S_2_Info *p = tn_alloc_in(s, sizeof(S_2_Info)); *p = v; return p; }
struct S_3_TextSpot { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
_Static_assert((sizeof(struct S_3_TextSpot) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_3_TextSpot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_3_TextSpot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_3_TextSpot, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_3_TextSpot, f3) == 12, "layout");
_Static_assert(sizeof(struct S_3_TextSpot) == 16, "layout");
static inline S_3_TextSpot *B_S_3_TextSpot(S_3_TextSpot v) { S_3_TextSpot *p = tn_alloc(sizeof(S_3_TextSpot)); *p = v; return p; }
static inline S_3_TextSpot *BI_S_3_TextSpot(S_3_TextSpot v, tn_side *s) { S_3_TextSpot *p = tn_alloc_in(s, sizeof(S_3_TextSpot)); *p = v; return p; }
struct S_3_Row { int32_t f0; int32_t f1; };
_Static_assert((sizeof(struct S_3_Row) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Row, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Row, f1) == 4, "layout");
_Static_assert(sizeof(struct S_3_Row) == 8, "layout");
static inline S_3_Row *B_S_3_Row(S_3_Row v) { S_3_Row *p = tn_alloc(sizeof(S_3_Row)); *p = v; return p; }
static inline S_3_Row *BI_S_3_Row(S_3_Row v, tn_side *s) { S_3_Row *p = tn_alloc_in(s, sizeof(S_3_Row)); *p = v; return p; }
struct S_1_Machine { tn_str * f0; tn_str * f1; tn_arr * f2; tn_arr * f3; tn_arr * f6; tn_str * f7; tn_str * f8; uint8_t f4; uint8_t f5; };
_Static_assert((sizeof(struct S_1_Machine) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Machine, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Machine, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Machine, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Machine, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Machine, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Machine, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Machine, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Machine, f4) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Machine, f5) == 57, "layout");
struct S_1_Need { tn_str * f0; tn_str * f1; tn_str * f5; tn_str * f6; tn_str * f7; tn_str * f8; tn_str * f9; tn_str * f10; uint8_t f2; uint8_t f3; uint8_t f4; };
_Static_assert((sizeof(struct S_1_Need) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Need, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Need, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Need, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Need, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Need, f7) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Need, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Need, f9) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Need, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Need, f2) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Need, f3) == 65, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Need, f4) == 66, "layout");
struct S_1_Status { tn_str * f0; tn_str * f1; tn_str * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; uint8_t f2; };
_Static_assert((sizeof(struct S_1_Status) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Status, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Status, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Status, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Status, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Status, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Status, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Status, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Status, f2) == 56, "layout");
struct S_2_Found { tn_str * f0; S_2_Info f1; };
_Static_assert((sizeof(struct S_2_Found) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Found, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Found, f1) == 8, "layout");
struct S_2_Files { tn_str * f0; void * f2; tn_arr * f3; int32_t f1; uint8_t f4; };
_Static_assert((sizeof(struct S_2_Files) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Files, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Files, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Files, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Files, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Files, f4) == 28, "layout");
struct S_2_Lines { tn_str * f0; void * f3; int32_t f1; int32_t f2; uint8_t f4; };
_Static_assert((sizeof(struct S_2_Lines) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Lines, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Lines, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Lines, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Lines, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Lines, f4) == 24, "layout");
struct S_3_Node { tn_str * f1; tn_arr * f2; tn_arr * f3; int32_t f0; };
_Static_assert((sizeof(struct S_3_Node) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Node, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Node, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Node, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Node, f0) == 24, "layout");
struct S_3__Reader { tn_arr * f0; tn_str * f3; tn_arr * f4; tn_arr * f6; int32_t f1; int32_t f2; int32_t f5; int32_t f7; };
_Static_assert((sizeof(struct S_3__Reader) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Reader, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Reader, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Reader, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Reader, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Reader, f1) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Reader, f2) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Reader, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Reader, f7) == 44, "layout");
struct S_3__Builder { tn_arr * f0; tn_arr * f1; tn_arr * f2; int32_t f3; };
_Static_assert((sizeof(struct S_3__Builder) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Builder, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Builder, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Builder, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Builder, f3) == 24, "layout");
struct S_3__Out { tn_arr * f0; int32_t f1; };
_Static_assert((sizeof(struct S_3__Out) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Out, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Out, f1) == 8, "layout");
struct S_3__Writer { S_3__Out * f0; tn_arr * f1; tn_arr * f2; int32_t f3; int32_t f4; int32_t f5; };
_Static_assert((sizeof(struct S_3__Writer) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Writer, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Writer, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Writer, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Writer, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Writer, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Writer, f5) == 32, "layout");
struct S_3_Composed { S_3_Node * f0; tn_arr * f1; tn_map * f2; tn_map * f3; tn_map * f4; tn_str * f5; tn_arr * f6; };
_Static_assert((sizeof(struct S_3_Composed) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Composed, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Composed, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Composed, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Composed, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Composed, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Composed, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Composed, f6) == 48, "layout");
struct S_3__Family { tn_str * f0; tn_map * f1; tn_map * f2; tn_arr * f3; };
_Static_assert((sizeof(struct S_3__Family) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Family, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Family, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Family, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_3__Family, f3) == 24, "layout");
struct S_4_Output { tn_str * f1; tn_str * f2; int32_t f0; };
_Static_assert((sizeof(struct S_4_Output) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Output, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Output, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Output, f0) == 16, "layout");
static const struct { int32_t len; char d[7]; } names0 = { 6, { 111,107,32,101,114,114,0 } };
typedef struct { int32_t tag; tn_arr * f0; } V0_0;
_Static_assert((sizeof(V0_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V0_0, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V0_1;
_Static_assert((sizeof(V0_1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V0_1, f0) == 8, "layout");
static const struct { int32_t len; char d[7]; } names1 = { 6, { 111,107,32,101,114,114,0 } };
typedef struct { int32_t tag; tn_arr * f0; } V1_0;
_Static_assert((sizeof(V1_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V1_0, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V1_1;
_Static_assert((sizeof(V1_1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V1_1, f0) == 8, "layout");
static const struct { int32_t len; char d[7]; } names2 = { 6, { 111,107,32,101,114,114,0 } };
typedef struct { int32_t tag; S_2_Files * f0; } V2_0;
_Static_assert((sizeof(V2_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V2_0, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V2_1;
_Static_assert((sizeof(V2_1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V2_1, f0) == 8, "layout");
static const struct { int32_t len; char d[10]; } names3 = { 9, { 115,111,109,101,32,110,111,110,101,0 } };
typedef struct { int32_t tag; S_2_Found * f0; } V3_0;
_Static_assert((sizeof(V3_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V3_0, f0) == 8, "layout");
static const struct { int32_t len; char d[7]; } names4 = { 6, { 111,107,32,101,114,114,0 } };
typedef struct { int32_t tag; tn_str * f0; } V4_1;
_Static_assert((sizeof(V4_1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V4_1, f0) == 8, "layout");
static const struct { int32_t len; char d[7]; } names5 = { 6, { 111,107,32,101,114,114,0 } };
typedef struct { int32_t tag; S_2_Info f0; } V5_0;
_Static_assert((sizeof(V5_0) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(V5_0, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V5_1;
_Static_assert((sizeof(V5_1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V5_1, f0) == 8, "layout");
static const struct { int32_t len; char d[7]; } names6 = { 6, { 111,107,32,101,114,114,0 } };
typedef struct { int32_t tag; tn_str * f0; } V6_0;
_Static_assert((sizeof(V6_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V6_0, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V6_1;
_Static_assert((sizeof(V6_1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V6_1, f0) == 8, "layout");
static const struct { int32_t len; char d[7]; } names7 = { 6, { 111,107,32,101,114,114,0 } };
typedef struct { int32_t tag; S_2_Lines * f0; } V7_0;
_Static_assert((sizeof(V7_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V7_0, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V7_1;
_Static_assert((sizeof(V7_1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V7_1, f0) == 8, "layout");
static const struct { int32_t len; char d[10]; } names8 = { 9, { 115,111,109,101,32,110,111,110,101,0 } };
typedef struct { int32_t tag; tn_str * f0; } V8_0;
_Static_assert((sizeof(V8_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V8_0, f0) == 8, "layout");
static const struct { int32_t len; char d[7]; } names9 = { 6, { 111,107,32,101,114,114,0 } };
typedef struct { int32_t tag; S_3_Node * f0; } V9_0;
_Static_assert((sizeof(V9_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V9_0, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V9_1;
_Static_assert((sizeof(V9_1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V9_1, f0) == 8, "layout");
static const struct { int32_t len; char d[7]; } names10 = { 6, { 111,107,32,101,114,114,0 } };
typedef struct { int32_t tag; S_3_Composed * f0; } V10_0;
_Static_assert((sizeof(V10_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V10_0, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V10_1;
_Static_assert((sizeof(V10_1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V10_1, f0) == 8, "layout");
static const struct { int32_t len; char d[7]; } names11 = { 6, { 111,107,32,101,114,114,0 } };
typedef struct { int32_t tag; tn_arr * f0; } V11_0;
_Static_assert((sizeof(V11_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V11_0, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V11_1;
_Static_assert((sizeof(V11_1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V11_1, f0) == 8, "layout");
static const struct { int32_t len; char d[7]; } names12 = { 6, { 111,107,32,101,114,114,0 } };
typedef struct { int32_t tag; S_4_Output * f0; } V12_0;
_Static_assert((sizeof(V12_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V12_0, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V12_1;
_Static_assert((sizeof(V12_1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V12_1, f0) == 8, "layout");
static const tn_enum tags[] = { {0}, {1} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
#define x_fdg_process_pid fdg_process_pid
#define x_fdg_process_cwd fdg_process_cwd
#define x_fdg_fs_list fdg_fs_list
#define x_fdg_fs_text fdg_fs_text
#define x_fdg_fs_error fdg_fs_error
#define x_fdg_fs_stat fdg_fs_stat
#define x_fdg_fs_kind fdg_fs_kind
#define x_fdg_fs_mkdir fdg_fs_mkdir
#define x_fdg_fs_unlink fdg_fs_unlink
#define x_fdg_fs_rmdir fdg_fs_rmdir
#define x_fdg_fs_remove_tree fdg_fs_remove_tree
#define x_fdg_fs_rename fdg_fs_rename
#define x_fdg_fs_write fdg_fs_write
#define x_fdg_fs_is_link fdg_fs_is_link
#define x_fdg_fs_copy fdg_fs_copy
#define x_fdg_fs_inside fdg_fs_inside
#define x_fdg_fs_clone fdg_fs_clone
#define x_fdg_fs_read fdg_fs_read
#define x_fdg_fs_read_failed fdg_fs_read_failed
#define x_fdg_fs_temp fdg_fs_temp
#define x_fdg_fs_errno fdg_fs_errno
#define x_fdg_fs_system fdg_fs_system
#define x_fdg_fs_lines fdg_fs_lines
#define x_fdg_fs_lines_close fdg_fs_lines_close
#define x_fdg_fs_next_line fdg_fs_next_line
#define x_fdg_fs_line fdg_fs_line
#define x_fdg_fs_null fdg_fs_null
#define x_fdg_fs_files fdg_fs_files
#define x_fdg_fs_files_close fdg_fs_files_close
#define x_fdg_fs_files_next fdg_fs_files_next
#define x_fdg_fs_file fdg_fs_file
#define x_fdg_process_run fdg_process_run
#define x_fdg_process_out fdg_process_out
#define x_fdg_process_err fdg_process_err
#define x_fdg_process_why fdg_process_why
#define x_fdg_process_has_env fdg_process_has_env
#define x_fdg_process_env fdg_process_env
#define x_fdg_process_set_env fdg_process_set_env
#define x_fdg_process_unset_env fdg_process_unset_env
#define x_fdg_process_cd fdg_process_cd
static S_1_Machine * f__machine(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5, tn_str * v6, tn_str * v7);
static tn_str * f_tools_folder(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5, tn_str * v6);
static tn_str * f_tools_program(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5, tn_str * v6, tn_str * v7, tn_str * v8);
static tn_arr * f_tools_check(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5, tn_str * v6, tn_str * v7, tn_str * v8);
static int32_t f_tools_java(tn_str * v0);
static tn_str * f_variable(S_1_Machine * v0, tn_str * v1);
static uint8_t f__is_mark(S_1_Machine * v0, int32_t v1);
static tn_str * f__in(S_1_Machine * v0, tn_str * v1, tn_str * v2);
static int32_t f__cut(S_1_Machine * v0, tn_str * v1);
static tn_str * f__name(S_1_Machine * v0, tn_str * v1);
static tn_str * f__folder(S_1_Machine * v0, tn_str * v1);
static uint8_t f__there(tn_str * v0);
static uint8_t f__is_file(tn_str * v0);
static tn_str * f__read(tn_str * v0);
static uint8_t f__digit_toolchains(int32_t v0);
static tn_arr * f__numbers(tn_str * v0);
static uint8_t f__less(tn_arr * v0, tn_arr * v1);
static uint8_t f__before(tn_str * v0, tn_str * v1);
static tn_arr * f__folders(S_1_Machine * v0, tn_str * v1);
static tn_str * f__says(tn_str * v0, tn_arr * v1);
static uint8_t f__windows(S_1_Machine * v0);
static tn_str * f_own_folder(S_1_Machine * v0);
static tn_arr * f__more_folders(S_1_Machine * v0);
static tn_str * f_program_in(S_1_Machine * v0, tn_str * v1, tn_str * v2);
static tn_str * f_program(S_1_Machine * v0, tn_str * v1);
static tn_str * f_version_in(tn_str * v0);
static tn_str * f__version(S_1_Machine * v0, tn_str * v1);
static int32_t f_java_version(tn_str * v0);
static int32_t f__number_at(tn_str * v0, int32_t v1);
static S_1_Need * f__need(tn_str * v0, tn_str * v1);
static void f__found(S_1_Need * v0, tn_str * v1, tn_str * v2);
static void f__set(S_1_Status * v0, tn_str * v1, tn_str * v2);
static S_1_Need * f__by_name(S_1_Status * v0, S_1_Machine * v1, S_1_Need * v2, tn_str * v3, tn_str * v4);
static S_1_Need * f__cmake(S_1_Status * v0, S_1_Machine * v1);
static S_1_Need * f__ninja(S_1_Status * v0, S_1_Machine * v1);
static uint8_t f__apple_tools(S_1_Machine * v0);
static S_1_Need * f__python(S_1_Status * v0, S_1_Machine * v1);
static uint8_t f__too_old(tn_str * v0);
static uint8_t f__emsdk_in(S_1_Status * v0, S_1_Machine * v1, S_1_Need * v2, tn_str * v3);
static S_1_Need * f__emsdk(S_1_Status * v0, S_1_Machine * v1);
static tn_arr * f__jdk_places(S_1_Machine * v0);
static S_1_Need * f__jdk(S_1_Status * v0, S_1_Machine * v1);
static tn_str * f__android_sdk(S_1_Machine * v0);
static void f__newest(S_1_Machine * v0, S_1_Need * v1, tn_str * v2, tn_str * v3);
static void f__android(S_1_Status * v0, S_1_Machine * v1);
static S_1_Need * f__command_line_tools(S_1_Machine * v0);
static S_1_Need * f__xcode(S_1_Machine * v0);
static S_1_Need * f__visual_studio(S_1_Status * v0, S_1_Machine * v1);
static S_1_Need * f__compiler(S_1_Status * v0, S_1_Machine * v1);
static tn_str * f__first_program(S_1_Machine * v0, tn_arr * v1);
static S_1_Need * f__mingw(S_1_Status * v0, S_1_Machine * v1);
static S_1_Status * f__not_here(S_1_Status * v0, tn_str * v1);
static S_1_Status * f_check(tn_str * v0, S_1_Machine * v1);
static uint8_t f_has_value(S_1_Status * v0, tn_str * v1);
static tn_arr * f_missing(S_1_Status * v0);
static tn_str * f_table(S_1_Status * v0);
static S_3_Node * f__truth(uint8_t v0);
static S_3_Node * f_document(S_1_Status * v0);
static tn_arr * f_listed(S_1_Status * v0);
static tn_enum * f_list_fs(tn_str * v0);
static tn_enum * f_walk(tn_str * v0);
static tn_enum * f_walk_info(tn_str * v0);
static tn_enum * f_files_fs(tn_str * v0);
static tn_enum * f_files_next_fs(S_2_Files * v0);
static tn_str * f_files_err(S_2_Files * v0);
static tn_enum * f_files_ended(S_2_Files * v0);
static void f_files_stop(S_2_Files * v0);
static tn_str * f_join(tn_str * v0, tn_str * v1);
static tn_str * f_dir(tn_str * v0);
static tn_str * f_base(tn_str * v0);
static tn_str * f_ext(tn_str * v0);
static tn_enum * f_info_fs(tn_str * v0);
static uint8_t f_exists(tn_str * v0);
static uint8_t f_is_dir(tn_str * v0);
static tn_enum * f_make_dir(tn_str * v0);
static tn_enum * f_remove(tn_str * v0);
static tn_enum * f_copy_fs(tn_str * v0, tn_str * v1);
static tn_enum * f_read_fs(tn_str * v0, int64_t v1, int64_t v2);
static tn_enum * f_write_fs(tn_str * v0, tn_str * v1);
static tn_enum * f_append(tn_str * v0, tn_str * v1);
static tn_enum * f_rename_fs(tn_str * v0, tn_str * v1);
static tn_enum * f_temp_file(void);
static tn_enum * f_temp_dir(void);
static tn_enum * f_lines_fs(tn_str * v0);
static tn_enum * f_next(S_2_Lines * v0);
static tn_str * f_err_fs(S_2_Lines * v0);
static tn_enum * f_ended(S_2_Lines * v0);
static void f_stop(S_2_Lines * v0);
static S_3_Node * f__plain(int32_t v0, tn_str * v1);
static S_3_Node * f_text_of(tn_str * v0);
static S_3_Node * f_number_of(int32_t v0);
static S_3_Node * f_new_list(void);
static S_3_Node * f_new_object(void);
static int32_t f__place(S_3_Node * v0, tn_str * v1);
static uint8_t f_has_name(S_3_Node * v0, tn_str * v1);
static S_3_Node * f_member(S_3_Node * v0, tn_str * v1);
static tn_str * f_text_in(S_3_Node * v0, tn_str * v1, tn_str * v2);
static void f_put(S_3_Node * v0, tn_str * v1, S_3_Node * v2);
static S_3_Node * f_without(S_3_Node * v0, tn_str * v1);
static uint8_t f__wrong(S_3__Reader * v0, tn_str * v1);
static uint8_t f__at(S_3__Reader * v0, int32_t v1);
static void f__skip(S_3__Reader * v0);
static uint8_t f__digit_game_data(int32_t v0);
static int32_t f__hex(int32_t v0);
static void f__give(S_3__Reader * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static uint8_t f__string(S_3__Reader * v0, int32_t v1);
static uint8_t f__escaped_string(S_3__Reader * v0, int32_t v1, int32_t v2, int32_t v3);
static uint8_t f__word(S_3__Reader * v0, tn_str * v1);
static uint8_t f__value(S_3__Reader * v0);
static uint8_t f__many(S_3__Reader * v0, int32_t v1);
static tn_arr * f__bytes(tn_str * v0);
static int32_t f_most_rows(int32_t v0);
static tn_str * f_scan(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f__text(S_3__Builder * v0);
static S_3_Node * f__node(S_3__Builder * v0);
static tn_enum * f_parse(tn_str * v0);
static void f__say(S_3__Out * v0, tn_str * v1);
static void f__say_part(S_3__Out * v0, tn_arr * v1, int32_t v2, int32_t v3);
static void f__say_byte(S_3__Out * v0, int32_t v1);
static void f__escape(S_3__Out * v0, int32_t v1);
static void f__quote(S_3__Out * v0, tn_arr * v1, int32_t v2, int32_t v3);
static tn_str * f__written(void * v0);
static tn_str * f_quoted(tn_str * v0);
static void f__quote_all(S_3__Out * v0, tn_str * v1);
static void f__write(S_3__Out * v0, S_3_Node * v1);
static tn_str * f_write_game_data(S_3_Node * v0);
static void f__line(S_3__Writer * v0, int32_t v1);
static uint8_t f__one_line_list(S_3__Writer * v0, int32_t v1, int32_t v2);
static uint8_t f__one_line_object(S_3__Writer * v0, int32_t v1, int32_t v2);
static void f__dump_simple(S_3__Writer * v0, S_3_Row v1);
static void f__dump(S_3__Writer * v0, int32_t v1, uint8_t v2);
static int32_t f_dump(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3);
static void f__rows(S_3_Node * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_indented(S_3_Node * v0, int32_t v1);
static tn_str * f_clean(tn_str * v0);
static tn_str * f_folder_of(tn_str * v0);
static uint8_t f__inside(tn_str * v0, tn_str * v1);
static tn_enum * f__joined(tn_str * v0, tn_str * v1, tn_str * v2);
static tn_enum * f__included(tn_str * v0, S_3_Node * v1);
static tn_arr * f_wanted(tn_str * v0, tn_str * v1, tn_str * v2);
static tn_str * f__piece(tn_str * v0, tn_str * v1);
static tn_str * f__item_piece(tn_str * v0, S_3_Node * v1, int32_t v2);
static tn_enum * f__claim(S_3_Composed * v0, tn_str * v1, int32_t v2);
static tn_str * f__twice(S_3_Composed * v0, tn_str * v1, int32_t v2);
static tn_enum * f__merge(S_3_Composed * v0, tn_str * v1, S_3_Node * v2, int32_t v3);
static tn_enum * f__add(S_3_Composed * v0, tn_str * v1);
static tn_enum * f_compose(tn_str * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_origin_of(S_3_Composed * v0);
static tn_enum * f_split_up(S_3_Node * v0, tn_str * v1, int32_t v2);
static uint8_t f__is_entry(S_3_Node * v0);
static S_3_Node * f__over(S_3_Node * v0, S_3_Node * v1);
static tn_enum * f__whole(S_3__Family * v0, tn_str * v1);
static tn_enum * f__section(tn_str * v0, S_3_Node * v1);
static tn_enum * f_resolve(S_3_Node * v0);
static int32_t f_pid(void);
static tn_str * f_cwd(void);
static tn_enum * f_run_process(tn_str * v0, tn_arr * v1);
static tn_enum * f_pipe(tn_str * v0, tn_arr * v1, tn_str * v2);
static tn_enum * f_shell(tn_str * v0);
static tn_enum * f_env_process(tn_str * v0);
static tn_enum * f_set_env_process(tn_str * v0, tn_str * v1);
static void f_unset_env_process(tn_str * v0);
static tn_enum * f_cd_process(tn_str * v0);
static int64_t f_list_core(tn_str * v0);
static tn_str * f_text(void);
static tn_str * f_error(void);
static int32_t f_stat(tn_str * v0, tn_arr * v1);
static int32_t f_kind(tn_str * v0);
static int32_t f_mkdir(tn_str * v0);
static int32_t f_unlink(tn_str * v0);
static int32_t f_rmdir(tn_str * v0);
static int32_t f_remove_tree(tn_str * v0);
static int32_t f_rename_core(tn_str * v0, tn_str * v1);
static int32_t f_write_core(tn_str * v0, tn_str * v1, int64_t v2, int32_t v3);
static int32_t f_is_link(tn_str * v0);
static int32_t f_copy_core(tn_str * v0, tn_str * v1);
static int32_t f_inside(tn_str * v0, tn_str * v1);
static int32_t f_clone(tn_str * v0, tn_str * v1);
static tn_str * f_read_core(int64_t v0, int64_t v1, tn_str * v2);
static int32_t f_read_failed(void);
static int32_t f_temp(int32_t v0);
static int32_t f_last_errno(void);
static tn_str * f_system(int32_t v0);
static void * f_lines_core(tn_str * v0);
static void f_lines_close(void * v0);
static int64_t f_next_line(void * v0);
static tn_str * f_line(void);
static uint8_t f_null(void * v0);
static void * f_files_core(tn_str * v0, int32_t v1);
static void f_files_close(void * v0);
static int32_t f_files_next_core(void * v0, tn_arr * v1);
static tn_str * f_file(void);
static tn_str * f_why_core(tn_str * v0, tn_str * v1);
static inline S_2_Info f_info_core(tn_arr * v0);
static int32_t f_run_core(tn_str * v0, tn_str * v1, int32_t v2, tn_str * v3, int64_t v4);
static tn_str * f_out(void);
static tn_str * f_err_core(void);
static tn_str * f_why_core_200(void);
static int32_t f_has_env(tn_str * v0);
static tn_str * f_env_core(tn_str * v0);
static int32_t f_set_env_core(tn_str * v0, tn_str * v1);
static int32_t f_unset_env_core(tn_str * v0);
static int32_t f_cd_core(tn_str * v0);
static void f_quoted_lambda(void * v0, S_3__Out * v1);
static void f_write_lambda(void * v0, S_3__Out * v1);
static void f_indented_lambda(void * v0, S_3__Out * v1);
struct c159 { tn_str * * p159; tn_str * *o159; S_1_Machine * v0; tn_str * v1; };
static void w159(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c159 *c = c_;
tn_str * * p159 = c->p159; tn_str * *o159 = c->o159;
S_1_Machine * v0 = c->v0;
tn_str * v1 = c->v1;
tn_str * v6;
for (int64_t i159 = lo; i159 < hi; i159++) {
v6 = p159[i159];
tn_str * t160 = f__in(v0, v1, v6);
o159[i159] = t160;
}
}
struct c1091 { S_1_Need * * p1091; tn_str * *o1091; };
static void w1091(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c1091 *c = c_;
S_1_Need * * p1091 = c->p1091; tn_str * *o1091 = c->o1091;
S_1_Need * v1;
S_1_Need * v2;
int64_t k1091 = base + *acc;
for (int64_t i1091 = lo; i1091 < hi; i1091++) {
v1 = p1091[i1091];
uint8_t t1093 = v1->f2;
uint8_t t1094 = t1093;
if (t1094) {
uint8_t t1095 = v1->f3;
t1094 = (!t1095);
}
if (t1094) {
v2 = v1;
tn_str * t1096 = v2->f0;
o1091[k1091++] = t1096;
}}
*acc = k1091 - base;
}
struct c4362 { tn_str * * p4362; tn_str * *o4362; };
static void w4362(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c4362 *c = c_;
tn_str * * p4362 = c->p4362; tn_str * *o4362 = c->o4362;
tn_str * v2;
for (int64_t i4362 = lo; i4362 < hi; i4362++) {
v2 = p4362[i4362];
static const struct { int32_t len; char d[2]; } s4364 = { 1, { 39,0 } };
static const struct { int32_t len; char d[6]; } s4365 = { 5, { 39,32,45,62,32,0 } };
tn_str * t4366 = tn_concat_n((tn_str *[]){ ((tn_str *)&s4364), v2, ((tn_str *)&s4365) }, 3);
o4362[i4362] = t4366;
}
}
struct c4426 { S_3_Node * * p4426; S_3_Node * *o4426; };
static void w4426(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c4426 *c = c_;
S_3_Node * * p4426 = c->p4426; S_3_Node * *o4426 = c->o4426;
S_3_Node * v2;
int32_t t4426 = *acc;
for (int64_t i4426 = lo; i4426 < hi; i4426++) {
v2 = p4426[i4426];
uint8_t t4428 = f__is_entry(v2);
t4426 += t4428;
}
*acc = t4426;
}
static S_1_Machine * f__machine(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5, tn_str * v6, tn_str * v7) {
S_1_Machine * t1 = tn_alloc(sizeof(S_1_Machine));
t1->f0 = v0;
t1->f1 = v1;
t1->f2 = v2;
t1->f3 = v3;
t1->f4 = ((v4 & 1) != 0);
t1->f5 = ((v4 & 2) != 0);
t1->f6 = v5;
t1->f7 = v6;
t1->f8 = v7;
return t1;
}
static tn_str * f_tools_folder(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5, tn_str * v6) {
static const struct { int32_t len; char d[1]; } s2 = { 0, { 0 } };
S_1_Machine * t3 = f__machine(v0, v1, v2, v3, v4, v5, v6, ((tn_str *)&s2));
tn_str * t4 = f_own_folder(t3);
return t4;
}
static tn_str * f_tools_program(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5, tn_str * v6, tn_str * v7, tn_str * v8) {
S_1_Machine * v9;
static const struct { int32_t len; char d[1]; } s5 = { 0, { 0 } };
S_1_Machine * t6 = f__machine(v0, v1, v2, v3, v4, v5, v6, ((tn_str *)&s5));
v9 = t6;
tn_str * t7;
static const struct { int32_t len; char d[1]; } s8 = { 0, { 0 } };
uint8_t t9 = ((uint8_t)tn_streq(v7, ((tn_str *)&s8)));
switch (t9) {
case INT64_C(1):
{
tn_str * t10 = f_program(v9, v8);
t7 = t10;
break;
}
default: {
tn_str * t11 = f_program_in(v9, v7, v8);
t7 = t11;
break;
}
}
return t7;
}
static tn_arr * f_tools_check(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5, tn_str * v6, tn_str * v7, tn_str * v8) {
S_1_Machine * t12 = f__machine(v0, v1, v2, v3, v4, v5, v6, v7);
S_1_Status * t13 = f_check(v8, t12);
tn_arr * t14 = f_listed(t13);
return t14;
}
static int32_t f_tools_java(tn_str * v0) {
int32_t t15 = f_java_version(v0);
return t15;
}
static tn_str * f_variable(S_1_Machine * v0, tn_str * v1) {
int32_t v2;
tn_str * v3;
tn_arr * t16 = v0->f2;
int32_t t17 = t16->len;
int32_t t18 = t17;
tn_arr *r19 = v0->f2; int64_t l19 = r19 ? r19->len : 0; void *d19 = r19 ? r19->p : 0;
tn_arr *r20 = v0->f3; int64_t l20 = r20 ? r20->len : 0; void *d20 = r20 ? r20->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t18, l19) && tn_fits(INT64_C(0), 0, t18, l20), 1, 1.0)) {
for (v2 = 0; v2 < t18; v2++) { 
tn_str * t22 = ((tn_str * *)d19)[(int64_t)v2];
if (((uint8_t)tn_streq(t22, v1))) {
tn_str * t23 = ((tn_str * *)d20)[(int64_t)v2];
return t23;
}
}
} else {
for (v2 = 0; v2 < t18; v2++) { 
tn_arr * t25 = v0->f2;
int64_t t26 = (int64_t)v2;
if (__builtin_expect((uint64_t)t26 >= (uint64_t)t25->len, 0)) tn_panic(1, 33554472, t26, t25->len);
tn_str * t27 = ((tn_str * *)t25->p)[t26];
if (((uint8_t)tn_streq(t27, v1))) {
tn_arr * t28 = v0->f3;
int64_t t29 = (int64_t)v2;
if (__builtin_expect((uint64_t)t29 >= (uint64_t)t28->len, 0)) tn_panic(1, 33554472, t29, t28->len);
tn_str * t30 = ((tn_str * *)t28->p)[t29];
return t30;
}
}

}

tn_str * t31;
uint8_t t32 = v0->f4;
uint8_t t33 = t32;
switch (t33) {
case INT64_C(1):
{
tn_str * t34;
tn_enum * t35 = f_env_process(v1);
tn_enum * t36 = t35;
switch (t36->tag) {
case INT64_C(0):
{
v3 = ((V8_0 *)t36)->f0;
t34 = v3;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s37 = { 0, { 0 } };
t34 = ((tn_str *)&s37);
break;
}
default: __builtin_unreachable();
}
t31 = t34;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s38 = { 0, { 0 } };
t31 = ((tn_str *)&s38);
break;
}
}
return t31;
}
static uint8_t f__is_mark(S_1_Machine * v0, int32_t v1) {
uint8_t t39 = (v1 == 47);
if (!t39) {
tn_str * t40 = v0->f7;
int64_t t41 = (int64_t)0;
if (__builtin_expect((uint64_t)t41 >= (uint64_t)t40->len, 0)) tn_panic(1, 33554477, t41, t40->len);
int32_t t42 = (uint8_t)t40->d[t41];
t39 = (v1 == t42);
}
return t39;
}
static tn_str * f__in(S_1_Machine * v0, tn_str * v1, tn_str * v2) {
static const struct { int32_t len; char d[1]; } s43 = { 0, { 0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s43)))) {
static const struct { int32_t len; char d[2]; } s44 = { 1, { 47,0 } };
tn_str * t45 = v0->f7;
tn_str * t46 = tn_replace(v2, ((tn_str *)&s44), t45, 33554481);
return t46;
}
tn_str * t47;
int32_t t48 = v1->len;
int64_t t49 = ((int64_t)t48 - (int64_t)1);
if (__builtin_expect((uint64_t)t49 >= (uint64_t)v1->len, 0)) tn_panic(1, 33554482, t49, v1->len);
int32_t t50 = (uint8_t)v1->d[t49];
uint8_t t51 = f__is_mark(v0, t50);
uint8_t t52 = t51;
switch (t52) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s53 = { 0, { 0 } };
t47 = ((tn_str *)&s53);
break;
}
default: {
tn_str * t54 = v0->f7;
t47 = t54;
break;
}
}
static const struct { int32_t len; char d[2]; } s55 = { 1, { 47,0 } };
tn_str * t56 = v0->f7;
tn_str * t57 = tn_replace(v2, ((tn_str *)&s55), t56, 33554482);
tn_str * t58 = tn_concat_n((tn_str *[]){ v1, t47, t57 }, 3);
return t58;
}
static int32_t f__cut(S_1_Machine * v0, tn_str * v1) {
int32_t v2;
int32_t t59 = v1->len;
v2 = (t59 - 1);
for (;;) { 
uint8_t t60 = (v2 >= 0);
if (t60) {
int64_t t61 = (int64_t)v2;
if (__builtin_expect((uint64_t)t61 >= (uint64_t)v1->len, 0)) tn_panic(1, 33554487, t61, v1->len);
int32_t t62 = (uint8_t)v1->d[t61];
uint8_t t63 = f__is_mark(v0, t62);
t60 = (!t63);
}
if (!t60) break;
v2 = (v2 - 1);
}


return v2;
}
static tn_str * f__name(S_1_Machine * v0, tn_str * v1) {
int32_t t65 = f__cut(v0, v1);
int32_t t66; if (__builtin_expect(__builtin_add_overflow(t65, 1, &t66), 0)) tn_panic(217, 33554491, 0, 0);
int32_t t67 = v1->len;
tn_str * t68 = tn_slice(v1, t66, (int64_t)t67, 33554491);
return t68;
}
static tn_str * f__folder(S_1_Machine * v0, tn_str * v1) {
int32_t v2;
int32_t v3;
int32_t t69 = f__cut(v0, v1);
v2 = t69;
if ((v2 < 0)) {
static const struct { int32_t len; char d[1]; } s70 = { 0, { 0 } };
return ((tn_str *)&s70);
}
v3 = v2;
for (;;) { 
uint8_t t71 = (v3 > 0);
if (t71) {
int64_t t72 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t72 >= (uint64_t)v1->len, 0)) tn_panic(1, 33554497, t72, v1->len);
int32_t t73 = (uint8_t)v1->d[t72];
uint8_t t74 = f__is_mark(v0, t73);
t71 = t74;
}
if (!t71) break;
v3 = (v3 - 1);
}


int32_t t76;
uint8_t t77 = (v3 == 0);
switch (t77) {
case INT64_C(1):
{
int32_t t78; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t78), 0)) tn_panic(217, 33554498, 0, 0);
t76 = t78;
break;
}
default: {
t76 = v3;
break;
}
}
tn_str * t79 = tn_slice(v1, 0, (int64_t)t76, 33554498);
return t79;
}
static uint8_t f__there(tn_str * v0) {
static const struct { int32_t len; char d[1]; } s80 = { 0, { 0 } };
uint8_t t81 = ((uint8_t)!tn_streq(v0, ((tn_str *)&s80)));
if (t81) {
uint8_t t82 = f_exists(v0);
t81 = t82;
}
return t81;
}
static uint8_t f__is_file(tn_str * v0) {
uint8_t t83 = f__there(v0);
uint8_t t84 = t83;
if (t84) {
uint8_t t85 = f_is_dir(v0);
t84 = (!t85);
}
return t84;
}
static tn_str * f__read(tn_str * v0) {
tn_str * v1;
tn_str * t86;
tn_enum * t87 = f_read_fs(v0, INT64_C(0), INT64_C(65536));
tn_enum * t88 = t87;
switch (t88->tag) {
case INT64_C(0):
{
v1 = ((V6_0 *)t88)->f0;
t86 = v1;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s89 = { 0, { 0 } };
t86 = ((tn_str *)&s89);
break;
}
default: __builtin_unreachable();
}
return t86;
}
static uint8_t f__digit_toolchains(int32_t v0) {
uint8_t t90 = (v0 >= 48);
if (t90) {
t90 = (v0 <= 57);
}
return t90;
}
static tn_arr * f__numbers(tn_str * v0) {
tn_arr * v1;
int32_t v2;
int64_t v3;
tn_arr * t91 = tn_arr_new(0, 8, 33554512);
v1 = t91;
v2 = 0;
for (;;) { 
int32_t t92 = v0->len;
if (!(v2 < t92)) break;
int64_t t94 = (int64_t)v2;
if (__builtin_expect((uint64_t)t94 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554515, t94, v0->len);
int32_t t95 = (uint8_t)v0->d[t94];
uint8_t t96 = f__digit_toolchains(t95);
if ((!t96)) {
v2 = (v2 + 1);
continue;
}
v3 = INT64_C(0);
for (;;) { 
int32_t t97 = v0->len;
uint8_t t98 = (v2 < t97);
if (t98) {
int64_t t99 = (int64_t)v2;
if (__builtin_expect((uint64_t)t99 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554520, t99, v0->len);
int32_t t100 = (uint8_t)v0->d[t99];
uint8_t t101 = f__digit_toolchains(t100);
t98 = t101;
}
if (!t98) break;
if ((v3 < INT64_C(100000000000000000))) {
int64_t t103 = (int64_t)v2;
if (__builtin_expect((uint64_t)t103 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554521, t103, v0->len);
int32_t t104 = (uint8_t)v0->d[t103];
v3 = ((v3 * INT64_C(10)) + (((int64_t)t104) - INT64_C(48)));
}
v2 = (v2 + 1);
}


if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((int64_t *)v1->p)[v1->len++] = v3;
}


return v1;
}
static uint8_t f__less(tn_arr * v0, tn_arr * v1) {
int32_t v2;
int32_t t105 = v0->len;
int32_t t106 = v1->len;
int32_t t107 = t106 < t105 ? t106 : t105;
int32_t t108 = t107;
int64_t l109 = v0->len; void *d109 = v0->p;
int64_t l110 = v1->len; void *d110 = v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t108, l109) && tn_fits(INT64_C(0), 0, t108, l110), 1, 1.0)) {
for (v2 = 0; v2 < t108; v2++) { 
int64_t t112 = ((int64_t *)d109)[(int64_t)v2];
int64_t t113 = ((int64_t *)d110)[(int64_t)v2];
if ((t112 != t113)) {
int64_t t114 = ((int64_t *)d109)[(int64_t)v2];
int64_t t115 = ((int64_t *)d110)[(int64_t)v2];
return (t114 < t115);
}
}
} else {
for (v2 = 0; v2 < t108; v2++) { 
int64_t t117 = (int64_t)v2;
if (__builtin_expect((uint64_t)t117 >= (uint64_t)l109, 0)) tn_panic(1, 33554531, t117, l109);
int64_t t118 = ((int64_t *)d109)[t117];
int64_t t119 = (int64_t)v2;
if (__builtin_expect((uint64_t)t119 >= (uint64_t)l110, 0)) tn_panic(1, 33554531, t119, l110);
int64_t t120 = ((int64_t *)d110)[t119];
if ((t118 != t120)) {
int64_t t121 = (int64_t)v2;
if (__builtin_expect((uint64_t)t121 >= (uint64_t)l109, 0)) tn_panic(1, 33554531, t121, l109);
int64_t t122 = ((int64_t *)d109)[t121];
int64_t t123 = (int64_t)v2;
if (__builtin_expect((uint64_t)t123 >= (uint64_t)l110, 0)) tn_panic(1, 33554531, t123, l110);
int64_t t124 = ((int64_t *)d110)[t123];
return (t122 < t124);
}
}

}

int32_t t125 = v0->len;
int32_t t126 = v1->len;
return (t125 < t126);
}
static uint8_t f__before(tn_str * v0, tn_str * v1) {
tn_arr * v2;
tn_arr * v3;
char *mark = tn_mark();
tn_arr * t127 = f__numbers(v0);
v2 = t127;
tn_arr * t128 = f__numbers(v1);
v3 = t128;
uint8_t t129 = f__less(v2, v3);
uint8_t t130 = t129;
if (!t130) {
uint8_t t131 = f__less(v3, v2);
uint8_t t132 = (!t131);
if (t132) {
t132 = ((uint8_t)(tn_strcmp(v0, v1) < 0));
}
t130 = t132;
}
uint8_t t133 = t130;
tn_release(mark); return t133;
}
static tn_arr * f__folders(S_1_Machine * v0, tn_str * v1) {
tn_arr * v2;
tn_arr * v3;
tn_str * v4;
int32_t v5;
tn_str * v6;
tn_arr * t134 = tn_arr_new(0, 8, 33554544);
v2 = t134;
static const struct { int32_t len; char d[1]; } s135 = { 0, { 0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s135)))) {
return v2;
}
tn_arr * t136;
tn_enum * t137 = f_list_fs(v1);
tn_enum * t138 = t137;
switch (t138->tag) {
case INT64_C(0):
{
v3 = ((V0_0 *)t138)->f0;
t136 = v3;
break;
}
case INT64_C(1):
{
tn_arr * t139 = tn_arr_new(0, 8, 33554546);
t136 = t139;
break;
}
default: __builtin_unreachable();
}
tn_arr * t140 = t136;
tn_side sv0; tn_side_enter_f(&sv0);
char *m141 = tn_mark();
for (int64_t it140 = 0; it140 < t140->len; it140++) { tn_release(m141); tn_side_round(&sv0);
v4 = ((tn_str * *)t140->p)[it140];
tn_str * t143 = f__in(v0, v1, v4);
uint8_t t144 = f_is_dir(t143);
if ((!t144)) {
continue;
}
tn_str * t145 = tn_keep_new(v4, &sv0);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
((tn_str * *)v2->p)[v2->len++] = t145;
int32_t t146 = v2->len;
v5 = (t146 - 1);
int64_t l147 = v2->len; void *d147 = v2->p;
for (;;) { 
uint8_t t148 = (v5 > 0);
if (t148) {
int64_t t149 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t149 >= (uint64_t)l147, 0)) tn_panic(1, 33554550, t149, l147);
tn_str * t150 = ((tn_str * *)d147)[t149];
uint8_t t151 = f__before(v4, t150);
t148 = t151;
}
if (!t148) break;
int64_t t153 = (int64_t)v5;
int64_t t154 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t154 >= (uint64_t)l147, 0)) tn_panic(1, 33554551, t154, l147);
tn_str * t155 = ((tn_str * *)d147)[t154];
tn_str * t156 = tn_keep_new(t155, &sv0);
if (__builtin_expect((uint64_t)t153 >= (uint64_t)l147, 0)) tn_panic(1, 33554551, t153, l147);
{ static const int32_t D[] = { 0, 1 }; tn_drop_in(&sv0, (void *)(((tn_str * *)d147)[t153]), D); }
((tn_str * *)d147)[t153] = t156;
v5 = (v5 - 1);
}


int64_t t157 = (int64_t)v5;
tn_str * t158 = tn_keep_new(v4, &sv0);
if (__builtin_expect((uint64_t)t157 >= (uint64_t)v2->len, 0)) tn_panic(1, 33554554, t157, v2->len);
{ static const int32_t D[] = { 0, 1 }; tn_drop_in(&sv0, (void *)(((tn_str * *)v2->p)[t157]), D); }
((tn_str * *)v2->p)[t157] = t158;
}
tn_release(m141); tn_side_round(&sv0);
tn_side_exit(&sv0);
tn_arr *x159 = v2;
int64_t n159 = x159->len;
tn_str * *p159 = x159->p;
tn_arr *t159 = tn_arr_new(n159, 8, 33554556);
tn_str * *o159 = t159->p;
struct c159 c159 = { p159, o159, v0, v1 };
if (tn_par(w159, &c159, sizeof c159, n159, 619, 0)) {
} else {
for (int64_t i159 = 0; i159 < n159; i159++) {
v6 = p159[i159];
tn_str * t161 = f__in(v0, v1, v6);
o159[i159] = t161;
}
}
return t159;
}
static tn_str * f__says(tn_str * v0, tn_arr * v1) {
S_4_Output * v2;
S_4_Output * v3;
tn_str * v4;
int32_t v5;
S_4_Output * t162;
tn_enum * t163 = f_run_process(v0, v1);
tn_enum * t164 = t163;
switch (t164->tag) {
case INT64_C(0):
{
v2 = ((V12_0 *)t164)->f0;
t162 = v2;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s165 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s166 = { 0, { 0 } };
S_4_Output * t167 = tn_alloc(sizeof(S_4_Output));
t167->f0 = (-1);
t167->f1 = ((tn_str *)&s165);
t167->f2 = ((tn_str *)&s166);
t162 = t167;
break;
}
default: __builtin_unreachable();
}
v3 = t162;
tn_str * t168;
tn_str * t169 = v3->f1;
static const struct { int32_t len; char d[1]; } s170 = { 0, { 0 } };
uint8_t t171 = ((uint8_t)!tn_streq(t169, ((tn_str *)&s170)));
switch (t171) {
case INT64_C(1):
{
tn_str * t172 = v3->f1;
t168 = t172;
break;
}
default: {
tn_str * t173 = v3->f2;
t168 = t173;
break;
}
}
v4 = t168;
v5 = 0;
for (;;) { 
int32_t t174 = v4->len;
uint8_t t175 = (v5 < t174);
if (t175) {
int64_t t176 = (int64_t)v5;
if (__builtin_expect((uint64_t)t176 >= (uint64_t)v4->len, 0)) tn_panic(1, 33554566, t176, v4->len);
int32_t t177 = (uint8_t)v4->d[t176];
t175 = (t177 != 10);
}
uint8_t t178 = t175;
if (t178) {
int64_t t179 = (int64_t)v5;
if (__builtin_expect((uint64_t)t179 >= (uint64_t)v4->len, 0)) tn_panic(1, 33554566, t179, v4->len);
int32_t t180 = (uint8_t)v4->d[t179];
t178 = (t180 != 13);
}
if (!t178) break;
v5 = (v5 + 1);
}


tn_str * t182 = tn_slice(v4, 0, (int64_t)v5, 33554567);
return t182;
}
static uint8_t f__windows(S_1_Machine * v0) {
tn_str * t183 = v0->f0;
static const struct { int32_t len; char d[8]; } s184 = { 7, { 119,105,110,100,111,119,115,0 } };
return ((uint8_t)tn_streq(t183, ((tn_str *)&s184)));
}
static tn_str * f_own_folder(S_1_Machine * v0) {
tn_str * v1;
tn_str * v2;
tn_str * v3;
static const struct { int32_t len; char d[20]; } s185 = { 19, { 78,69,77,73,95,84,79,79,76,67,72,65,73,78,83,95,68,73,82,0 } };
tn_str * t186 = f_variable(v0, ((tn_str *)&s185));
v1 = t186;
static const struct { int32_t len; char d[1]; } s187 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v1, ((tn_str *)&s187)))) {
return v1;
}
tn_str * t188 = v0->f1;
static const struct { int32_t len; char d[17]; } s189 = { 16, { 46,110,101,109,105,47,116,111,111,108,99,104,97,105,110,115,0 } };
tn_str * t190 = f__in(v0, t188, ((tn_str *)&s189));
v2 = t190;
tn_str * t191 = v0->f1;
static const struct { int32_t len; char d[20]; } s192 = { 19, { 46,97,105,118,101,114,115,101,47,116,111,111,108,99,104,97,105,110,115,0 } };
tn_str * t193 = f__in(v0, t191, ((tn_str *)&s192));
v3 = t193;
tn_str * t194;
uint8_t t195 = f__there(v2);
uint8_t t196 = (!t195);
if (t196) {
uint8_t t197 = f__there(v3);
t196 = t197;
}
uint8_t t198 = t196;
switch (t198) {
case INT64_C(1):
{
t194 = v3;
break;
}
default: {
t194 = v2;
break;
}
}
return t194;
}
static tn_arr * f__more_folders(S_1_Machine * v0) {
tn_str * v1;
tn_arr * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
tn_str * v10;
tn_str * v11;
tn_str * t199 = f_own_folder(v0);
v1 = t199;
tn_str * t200;
uint8_t t201 = f__windows(v0);
uint8_t t202 = t201;
switch (t202) {
case INT64_C(1):
{
static const struct { int32_t len; char d[11]; } s203 = { 10, { 112,121,47,83,99,114,105,112,116,115,0 } };
t200 = ((tn_str *)&s203);
break;
}
default: {
static const struct { int32_t len; char d[7]; } s204 = { 6, { 112,121,47,98,105,110,0 } };
t200 = ((tn_str *)&s204);
break;
}
}
tn_str * t205 = f__in(v0, v1, t200);
static const struct { int32_t len; char d[10]; } s206 = { 9, { 99,109,97,107,101,47,98,105,110,0 } };
tn_str * t207 = f__in(v0, v1, ((tn_str *)&s206));
static const struct { int32_t len; char d[29]; } s208 = { 28, { 99,109,97,107,101,47,67,77,97,107,101,46,97,112,112,47,67,111,110,116,101,110,116,115,47,98,105,110,0 } };
tn_str * t209 = f__in(v0, v1, ((tn_str *)&s208));
static const struct { int32_t len; char d[6]; } s210 = { 5, { 110,105,110,106,97,0 } };
tn_str * t211 = f__in(v0, v1, ((tn_str *)&s210));
tn_arr * t212 = tn_arr_new(4, 8, 33554583);
((tn_str * *)t212->p)[0] = t205;
((tn_str * *)t212->p)[1] = t207;
((tn_str * *)t212->p)[2] = t209;
((tn_str * *)t212->p)[3] = t211;
v2 = t212;
tn_arr * t213 = f__folders(v0, v1);
tn_arr * t214 = t213;
tn_side sv0; tn_side_enter(&sv0);
char *m215 = tn_mark();
for (int64_t it214 = 0; it214 < t214->len; it214++) { tn_release(m215);
v3 = ((tn_str * *)t214->p)[it214];
tn_str * t217 = f__name(v0, v3);
static const struct { int32_t len; char d[8]; } s218 = { 7, { 103,114,97,100,108,101,45,0 } };
uint8_t t219 = tn_starts(t217, ((tn_str *)&s218));
if (t219) {
static const struct { int32_t len; char d[4]; } s220 = { 3, { 98,105,110,0 } };
tn_str * t221 = f__in(v0, v3, ((tn_str *)&s220));
tn_str * t222 = tn_keep_str(t221, &sv0);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
((tn_str * *)v2->p)[v2->len++] = t222;
}
}
tn_release(m215);
tn_side_exit(&sv0);
tn_arr * t223 = v0->f6;
tn_arr * t224 = t223;
for (int64_t it224 = 0; it224 < t224->len; it224++) { 
v4 = ((tn_str * *)t224->p)[it224];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
((tn_str * *)v2->p)[v2->len++] = v4;
}


tn_str * t226 = v0->f1;
static const struct { int32_t len; char d[1]; } s227 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t226, ((tn_str *)&s227)))) {
tn_str * t228 = v0->f1;
static const struct { int32_t len; char d[11]; } s229 = { 10, { 46,108,111,99,97,108,47,98,105,110,0 } };
tn_str * t230 = f__in(v0, t228, ((tn_str *)&s229));
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
((tn_str * *)v2->p)[v2->len++] = t230;
tn_str * t231 = v0->f1;
static const struct { int32_t len; char d[15]; } s232 = { 14, { 76,105,98,114,97,114,121,47,80,121,116,104,111,110,0 } };
tn_str * t233 = f__in(v0, t231, ((tn_str *)&s232));
tn_arr * t234 = f__folders(v0, t233);
tn_arr * t235 = t234;
tn_side sv1; tn_side_enter(&sv1);
char *m236 = tn_mark();
for (int64_t it235 = 0; it235 < t235->len; it235++) { tn_release(m236);
v5 = ((tn_str * *)t235->p)[it235];
static const struct { int32_t len; char d[4]; } s238 = { 3, { 98,105,110,0 } };
tn_str * t239 = f__in(v0, v5, ((tn_str *)&s238));
tn_str * t240 = tn_keep_str(t239, &sv1);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv1);
((tn_str * *)v2->p)[v2->len++] = t240;
}
tn_release(m236);
tn_side_exit(&sv1);
}
uint8_t t241 = f__windows(v0);
if ((!t241)) {
return v2;
}
static const struct { int32_t len; char d[13]; } s242 = { 12, { 80,114,111,103,114,97,109,70,105,108,101,115,0 } };
static const struct { int32_t len; char d[18]; } s243 = { 17, { 80,114,111,103,114,97,109,70,105,108,101,115,40,120,56,54,41,0 } };
tn_arr * t244 = tn_arr_new(2, 8, 33554593);
((tn_str * *)t244->p)[0] = ((tn_str *)&s242);
((tn_str * *)t244->p)[1] = ((tn_str *)&s243);
tn_arr * t245 = t244;
tn_side sv2; tn_side_enter(&sv2);
char *m246 = tn_mark();
for (int64_t it245 = 0; it245 < t245->len; it245++) { tn_release(m246);
v6 = ((tn_str * *)t245->p)[it245];
tn_str * t248 = f_variable(v0, v6);
v7 = t248;
static const struct { int32_t len; char d[1]; } s249 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v7, ((tn_str *)&s249)))) {
static const struct { int32_t len; char d[10]; } s250 = { 9, { 67,77,97,107,101,47,98,105,110,0 } };
tn_str * t251 = f__in(v0, v7, ((tn_str *)&s250));
tn_str * t252 = tn_keep_str(t251, &sv2);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv2);
((tn_str * *)v2->p)[v2->len++] = t252;
static const struct { int32_t len; char d[8]; } s253 = { 7, { 71,105,116,47,99,109,100,0 } };
tn_str * t254 = f__in(v0, v7, ((tn_str *)&s253));
tn_str * t255 = tn_keep_str(t254, &sv2);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv2);
((tn_str * *)v2->p)[v2->len++] = t255;
}
}
tn_release(m246);
tn_side_exit(&sv2);
static const struct { int32_t len; char d[13]; } s256 = { 12, { 76,79,67,65,76,65,80,80,68,65,84,65,0 } };
tn_str * t257 = f_variable(v0, ((tn_str *)&s256));
v8 = t257;
static const struct { int32_t len; char d[1]; } s258 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v8, ((tn_str *)&s258)))) {
static const struct { int32_t len; char d[16]; } s259 = { 15, { 80,114,111,103,114,97,109,115,47,80,121,116,104,111,110,0 } };
tn_str * t260 = f__in(v0, v8, ((tn_str *)&s259));
tn_arr * t261 = f__folders(v0, t260);
tn_arr * t262 = t261;
tn_side sv3; tn_side_enter(&sv3);
char *m263 = tn_mark();
for (int64_t it262 = 0; it262 < t262->len; it262++) { tn_release(m263);
v9 = ((tn_str * *)t262->p)[it262];
tn_str * t265 = tn_keep_str(v9, &sv3);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv3);
((tn_str * *)v2->p)[v2->len++] = t265;
static const struct { int32_t len; char d[8]; } s266 = { 7, { 83,99,114,105,112,116,115,0 } };
tn_str * t267 = f__in(v0, v9, ((tn_str *)&s266));
tn_str * t268 = tn_keep_str(t267, &sv3);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv3);
((tn_str * *)v2->p)[v2->len++] = t268;
}
tn_release(m263);
tn_side_exit(&sv3);
}
static const struct { int32_t len; char d[8]; } s269 = { 7, { 65,80,80,68,65,84,65,0 } };
tn_str * t270 = f_variable(v0, ((tn_str *)&s269));
v10 = t270;
static const struct { int32_t len; char d[1]; } s271 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v10, ((tn_str *)&s271)))) {
static const struct { int32_t len; char d[7]; } s272 = { 6, { 80,121,116,104,111,110,0 } };
tn_str * t273 = f__in(v0, v10, ((tn_str *)&s272));
tn_arr * t274 = f__folders(v0, t273);
tn_arr * t275 = t274;
tn_side sv4; tn_side_enter(&sv4);
char *m276 = tn_mark();
for (int64_t it275 = 0; it275 < t275->len; it275++) { tn_release(m276);
v11 = ((tn_str * *)t275->p)[it275];
static const struct { int32_t len; char d[8]; } s278 = { 7, { 83,99,114,105,112,116,115,0 } };
tn_str * t279 = f__in(v0, v11, ((tn_str *)&s278));
tn_str * t280 = tn_keep_str(t279, &sv4);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv4);
((tn_str * *)v2->p)[v2->len++] = t280;
}
tn_release(m276);
tn_side_exit(&sv4);
}
return v2;
}
static tn_str * f_program_in(S_1_Machine * v0, tn_str * v1, tn_str * v2) {
tn_str * v3;
tn_str * v4;
static const struct { int32_t len; char d[1]; } s281 = { 0, { 0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s281)))) {
static const struct { int32_t len; char d[1]; } s282 = { 0, { 0 } };
return ((tn_str *)&s282);
}
tn_arr * t283;
uint8_t t284 = f__windows(v0);
uint8_t t285 = t284;
switch (t285) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s286 = { 4, { 46,101,120,101,0 } };
static const struct { int32_t len; char d[5]; } s287 = { 4, { 46,98,97,116,0 } };
static const struct { int32_t len; char d[5]; } s288 = { 4, { 46,99,109,100,0 } };
static const struct { int32_t len; char d[1]; } s289 = { 0, { 0 } };
tn_arr * t290 = tn_arr_new(4, 8, 33554617);
((tn_str * *)t290->p)[0] = ((tn_str *)&s286);
((tn_str * *)t290->p)[1] = ((tn_str *)&s287);
((tn_str * *)t290->p)[2] = ((tn_str *)&s288);
((tn_str * *)t290->p)[3] = ((tn_str *)&s289);
t283 = t290;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s291 = { 0, { 0 } };
tn_arr * t292 = tn_arr_new(1, 8, 33554617);
((tn_str * *)t292->p)[0] = ((tn_str *)&s291);
t283 = t292;
break;
}
}
tn_arr * t293 = t283;
int32_t t294 = t293->len;
char *m295 = tn_mark();
for (int64_t it293 = 0; it293 < t294; it293++) { tn_release(m295);
v3 = ((tn_str * *)t293->p)[it293];
tn_str * t297 = tn_concat(v2, v3);
tn_str * t298 = f__in(v0, v1, t297);
v4 = t298;
uint8_t t299 = f__is_file(v4);
if (t299) {
return v4;
}
}
tn_release(m295);

static const struct { int32_t len; char d[1]; } s300 = { 0, { 0 } };
return ((tn_str *)&s300);
}
static tn_str * f_program(S_1_Machine * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
static const struct { int32_t len; char d[5]; } s301 = { 4, { 80,65,84,72,0 } };
tn_str * t302 = f_variable(v0, ((tn_str *)&s301));
tn_str * t303 = t302;
tn_str * t304;
uint8_t t305 = f__windows(v0);
uint8_t t306 = t305;
switch (t306) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s307 = { 1, { 59,0 } };
t304 = ((tn_str *)&s307);
break;
}
default: {
static const struct { int32_t len; char d[2]; } s308 = { 1, { 58,0 } };
t304 = ((tn_str *)&s308);
break;
}
}
tn_str * t309 = t304;
char *m310 = tn_mark();
int64_t att303 = 0;
for (;;) { tn_release(m310);
tn_str *pt303 = tn_split_next(t303, t309, &att303, 33554625);
if (!pt303) break;
v2 = pt303;
uint8_t t312 = f__windows(v0);
uint8_t t313 = t312;
if (t313) {
static const struct { int32_t len; char d[12]; } s314 = { 11, { 87,105,110,100,111,119,115,65,112,112,115,0 } };
int32_t t315 = tn_find(v2, ((tn_str *)&s314));
t313 = (t315 >= 0);
}
if (t313) {
continue;
}
tn_str * t316 = f_program_in(v0, v2, v1);
v3 = t316;
static const struct { int32_t len; char d[1]; } s317 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s317)))) {
return v3;
}
}
tn_release(m310);

tn_arr * t318 = f__more_folders(v0);
tn_arr * t319 = t318;
int32_t t320 = t319->len;
char *m321 = tn_mark();
for (int64_t it319 = 0; it319 < t320; it319++) { tn_release(m321);
v4 = ((tn_str * *)t319->p)[it319];
tn_str * t323 = f_program_in(v0, v4, v1);
v5 = t323;
static const struct { int32_t len; char d[1]; } s324 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v5, ((tn_str *)&s324)))) {
return v5;
}
}
tn_release(m321);

static const struct { int32_t len; char d[1]; } s325 = { 0, { 0 } };
return ((tn_str *)&s325);
}
static tn_str * f_version_in(tn_str * v0) {
tn_str * v1;
tn_str * v2;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s326 = { 0, { 0 } };
v1 = ((tn_str *)&s326);
own1 = 0;
static const struct { int32_t len; char d[2]; } s327 = { 1, { 9,0 } };
static const struct { int32_t len; char d[2]; } s328 = { 1, { 32,0 } };
tn_str * t329 = tn_replace(v0, ((tn_str *)&s327), ((tn_str *)&s328), 33554641);
tn_str * t330 = t329;
static const struct { int32_t len; char d[2]; } s331 = { 1, { 32,0 } };
tn_str * t332 = ((tn_str *)&s331);
tn_side sv0; tn_side_enter(&sv0);
char *m333 = tn_mark();
int64_t att330 = 0;
for (;;) { tn_release(m333);
tn_str *pt330 = tn_split_next(t330, t332, &att330, 33554641);
if (!pt330) break;
v2 = pt330;
static const struct { int32_t len; char d[1]; } s335 = { 0, { 0 } };
uint8_t t336 = ((uint8_t)!tn_streq(v2, ((tn_str *)&s335)));
if (t336) {
int64_t t337 = (int64_t)0;
if (__builtin_expect((uint64_t)t337 >= (uint64_t)v2->len, 0)) tn_panic(1, 33554642, t337, v2->len);
int32_t t338 = (uint8_t)v2->d[t337];
uint8_t t339 = f__digit_toolchains(t338);
t336 = t339;
}
if (t336) {
v1 = tn_set_in(v1, own1, v2, &sv0); own1 = 1;
}
}
tn_release(m333);
tn_side_exit(&sv0);
tn_str * t340;
static const struct { int32_t len; char d[1]; } s341 = { 0, { 0 } };
uint8_t t342 = ((uint8_t)tn_streq(v1, ((tn_str *)&s341)));
switch (t342) {
case INT64_C(1):
{
t340 = v0;
break;
}
default: {
own1 = 0;
t340 = v1;
break;
}
}
return t340;
}
static tn_str * f__version(S_1_Machine * v0, tn_str * v1) {
tn_str * t343;
uint8_t t344 = v0->f5;
uint8_t t345 = t344;
if (t345) {
static const struct { int32_t len; char d[1]; } s346 = { 0, { 0 } };
t345 = ((uint8_t)!tn_streq(v1, ((tn_str *)&s346)));
}
uint8_t t347 = t345;
switch (t347) {
case INT64_C(1):
{
static const struct { int32_t len; char d[10]; } s348 = { 9, { 45,45,118,101,114,115,105,111,110,0 } };
tn_arr * t349 = tn_arr_new(1, 8, 33554647);
((tn_str * *)t349->p)[0] = ((tn_str *)&s348);
tn_str * t350 = f__says(v1, t349);
tn_str * t351 = f_version_in(t350);
t343 = t351;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s352 = { 0, { 0 } };
t343 = ((tn_str *)&s352);
break;
}
}
return t343;
}
static int32_t f_java_version(tn_str * v0) {
tn_str * v1;
int32_t v2;
int32_t v3;
int32_t v4;
static const struct { int32_t len; char d[15]; } s353 = { 14, { 74,65,86,65,95,86,69,82,83,73,79,78,61,34,0 } };
v1 = ((tn_str *)&s353);
int32_t t354 = tn_find(v0, v1);
v2 = t354;
if ((v2 < 0)) {
return 0;
}
int32_t t355 = v1->len;
int32_t t356; if (__builtin_expect(__builtin_add_overflow(v2, t355, &t356), 0)) tn_panic(217, 33554654, 0, 0);
v3 = t356;
int32_t t357 = f__number_at(v0, v3);
v4 = t357;
int32_t t358;
uint8_t t359 = (v4 == 1);
switch (t359) {
case INT64_C(1):
{
int32_t t360; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t360), 0)) tn_panic(217, 33554656, 0, 0);
int32_t t361 = f__number_at(v0, t360);
t358 = t361;
break;
}
default: {
t358 = v4;
break;
}
}
return t358;
}
static int32_t f__number_at(tn_str * v0, int32_t v1) {
int32_t v2;
int32_t v3;
v2 = 0;
v3 = v1;
for (;;) { 
int32_t t362 = v0->len;
uint8_t t363 = (v3 < t362);
if (t363) {
int64_t t364 = (int64_t)v3;
if (__builtin_expect((uint64_t)t364 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554662, t364, v0->len);
int32_t t365 = (uint8_t)v0->d[t364];
uint8_t t366 = f__digit_toolchains(t365);
t363 = t366;
}
uint8_t t367 = t363;
if (t367) {
t367 = (v2 < 100000000);
}
if (!t367) break;
int32_t t369; if (__builtin_expect(__builtin_mul_overflow(v2, 10, &t369), 0)) tn_panic(217, 33554663, 0, 0);
int64_t t370 = (int64_t)v3;
if (__builtin_expect((uint64_t)t370 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554663, t370, v0->len);
int32_t t371 = (uint8_t)v0->d[t370];
int32_t t372; if (__builtin_expect(__builtin_sub_overflow((t369 + t371), 48, &t372), 0)) tn_panic(217, 33554663, 0, 0);
v2 = t372;
v3 = (v3 + 1);
}


return v2;
}
static S_1_Need * f__need(tn_str * v0, tn_str * v1) {
static const struct { int32_t len; char d[1]; } s373 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s374 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s375 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s376 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s377 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s378 = { 0, { 0 } };
S_1_Need * t379 = tn_alloc(sizeof(S_1_Need));
t379->f0 = v0;
t379->f1 = v1;
t379->f2 = 1;
t379->f3 = 0;
t379->f4 = 0;
t379->f5 = ((tn_str *)&s373);
t379->f6 = ((tn_str *)&s374);
t379->f7 = ((tn_str *)&s375);
t379->f8 = ((tn_str *)&s376);
t379->f9 = ((tn_str *)&s377);
t379->f10 = ((tn_str *)&s378);
return t379;
}
static void f__found(S_1_Need * v0, tn_str * v1, tn_str * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v0->f3 = 1;
tn_str * t380 = tn_keep_ks(v1, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f5), D); }
v0->f5 = t380;
tn_str * t381 = tn_keep_ks(v2, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f6), D); }
v0->f6 = t381;
}
static void f__set(S_1_Status * v0, tn_str * v1, tn_str * v2) {
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t382 = v0->f6;
int32_t t383 = t382->len;
int32_t t384 = t383;
tn_arr *r385 = v0->f6; int64_t l385 = r385 ? r385->len : 0; void *d385 = r385 ? r385->p : 0;
tn_arr *r386 = v0->f7; int64_t l386 = r386 ? r386->len : 0; void *d386 = r386 ? r386->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t384, l385) && tn_fits(INT64_C(0), 0, t384, l386), 1, 1.0)) {
for (v3 = 0; v3 < t384; v3++) { 
tn_str * t388 = ((tn_str * *)d385)[(int64_t)v3];
if (((uint8_t)tn_streq(t388, v1))) {
int64_t t389 = (int64_t)v3;
tn_str * t390 = tn_keep_ks(v2, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(((tn_str * *)d386)[t389]), D); }
((tn_str * *)d386)[t389] = t390;
return;
}
}
} else {
for (v3 = 0; v3 < t384; v3++) { 
tn_arr * t392 = v0->f6;
int64_t t393 = (int64_t)v3;
if (__builtin_expect((uint64_t)t393 >= (uint64_t)t392->len, 0)) tn_panic(1, 33554685, t393, t392->len);
tn_str * t394 = ((tn_str * *)t392->p)[t393];
if (((uint8_t)tn_streq(t394, v1))) {
tn_arr * t395 = v0->f7;
int64_t t396 = (int64_t)v3;
tn_str * t397 = tn_keep_ks(v2, ks);
if (__builtin_expect((uint64_t)t396 >= (uint64_t)t395->len, 0)) tn_panic(1, 33554686, t396, t395->len);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(((tn_str * *)t395->p)[t396]), D); }
((tn_str * *)t395->p)[t396] = t397;
return;
}
}

}

tn_arr * t398 = v0->f6;
tn_str * t399 = tn_keep_ks(v1, ks);
if (__builtin_expect(t398->len == t398->cap, 0)) tn_grow_in(t398, 8, ks);
((tn_str * *)t398->p)[t398->len++] = t399;
tn_arr * t400 = v0->f7;
tn_str * t401 = tn_keep_ks(v2, ks);
if (__builtin_expect(t400->len == t400->cap, 0)) tn_grow_in(t400, 8, ks);
((tn_str * *)t400->p)[t400->len++] = t401;
}
static S_1_Need * f__by_name(S_1_Status * v0, S_1_Machine * v1, S_1_Need * v2, tn_str * v3, tn_str * v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[1]; } s402 = { 0, { 0 } };
if (((uint8_t)tn_streq(v3, ((tn_str *)&s402)))) {
tn_str * t403 = tn_keep_ks(v4, ks);
v2->f7 = t403;
} else {
tn_str * t404 = f__version(v1, v3);
tn_ks = ks; tn_ksd = 0;
f__found(v2, v3, t404);
tn_arr * t405 = v0->f5;
tn_str * t406 = f__folder(v1, v3);
tn_str * t407 = tn_keep_ks(t406, ks);
if (__builtin_expect(t405->len == t405->cap, 0)) tn_grow_in(t405, 8, ks);
((tn_str * *)t405->p)[t405->len++] = t407;
}
return v2;
}
static S_1_Need * f__cmake(S_1_Status * v0, S_1_Machine * v1) {
S_1_Need * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[6]; } s408 = { 5, { 99,109,97,107,101,0 } };
static const struct { int32_t len; char d[6]; } s409 = { 5, { 67,77,97,107,101,0 } };
S_1_Need * t410 = f__need(((tn_str *)&s408), ((tn_str *)&s409));
v2 = t410;
v2->f4 = 1;
static const struct { int32_t len; char d[24]; } s411 = { 23, { 112,105,112,32,40,99,109,97,107,101,32,43,32,110,105,110,106,97,41,32,-48,-78,32,0 } };
tn_str * t412 = f_own_folder(v1);
static const struct { int32_t len; char d[3]; } s413 = { 2, { 112,121,0 } };
tn_str * t414 = f__in(v1, t412, ((tn_str *)&s413));
static const struct { int32_t len; char d[38]; } s415 = { 37, { 44,32,-48,-79,-48,-75,-48,-73,32,112,105,112,32,-30,-128,-108,32,-48,-80,-47,-128,-47,-123,-48,-72,-48,-78,32,-47,-127,32,71,105,116,72,117,98,0 } };
tn_str * t416 = tn_concat_n((tn_str *[]){ ((tn_str *)&s411), t414, ((tn_str *)&s415) }, 3);
v2->f8 = t416;
static const struct { int32_t len; char d[12]; } s417 = { 11, { -30,-119,-120,32,53,48,32,-48,-100,-48,-111,0 } };
v2->f9 = ((tn_str *)&s417);
static const struct { int32_t len; char d[6]; } s418 = { 5, { 99,109,97,107,101,0 } };
tn_str * t419 = f_program(v1, ((tn_str *)&s418));
static const struct { int32_t len; char d[26]; } s420 = { 25, { -48,-67,-48,-75,32,-47,-125,-47,-127,-47,-126,-48,-80,-48,-67,-48,-66,-48,-78,-48,-69,-48,-75,-48,-67,0 } };
tn_ks = ks; tn_ksd = 0;
S_1_Need * t421 = f__by_name(v0, v1, v2, t419, ((tn_str *)&s420));
return t421;
}
static S_1_Need * f__ninja(S_1_Status * v0, S_1_Machine * v1) {
S_1_Need * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[6]; } s422 = { 5, { 110,105,110,106,97,0 } };
static const struct { int32_t len; char d[6]; } s423 = { 5, { 78,105,110,106,97,0 } };
S_1_Need * t424 = f__need(((tn_str *)&s422), ((tn_str *)&s423));
v2 = t424;
v2->f2 = 0;
v2->f4 = 1;
static const struct { int32_t len; char d[28]; } s425 = { 27, { -48,-78,-48,-68,-48,-75,-47,-127,-47,-126,-48,-75,32,-47,-127,32,67,77,97,107,101,32,40,112,105,112,41,0 } };
v2->f8 = ((tn_str *)&s425);
static const struct { int32_t len; char d[11]; } s426 = { 10, { -30,-119,-120,32,49,32,-48,-100,-48,-111,0 } };
v2->f9 = ((tn_str *)&s426);
static const struct { int32_t len; char d[6]; } s427 = { 5, { 110,105,110,106,97,0 } };
tn_str * t428 = f_program(v1, ((tn_str *)&s427));
static const struct { int32_t len; char d[82]; } s429 = { 81, { -48,-67,-48,-75,32,-48,-67,-48,-80,-48,-71,-48,-76,-48,-75,-48,-67,32,40,-47,-127,-48,-79,-48,-66,-47,-128,-48,-70,-48,-80,32,-48,-65,-48,-66,-48,-71,-48,-76,-47,-111,-47,-126,32,-48,-79,-48,-75,-48,-73,32,-48,-67,-48,-75,-48,-77,-48,-66,44,32,-48,-68,-48,-75,-48,-76,-48,-69,-48,-75,-48,-67,-48,-67,-48,-75,-48,-75,41,0 } };
tn_ks = ks; tn_ksd = 0;
S_1_Need * t430 = f__by_name(v0, v1, v2, t428, ((tn_str *)&s429));
return t430;
}
static uint8_t f__apple_tools(S_1_Machine * v0) {
tn_str * v1;
char *mark = tn_mark();
static const struct { int32_t len; char d[36]; } s431 = { 35, { 47,76,105,98,114,97,114,121,47,68,101,118,101,108,111,112,101,114,47,67,111,109,109,97,110,100,76,105,110,101,84,111,111,108,115,0 } };
static const struct { int32_t len; char d[15]; } s432 = { 14, { 47,117,115,114,47,98,105,110,47,99,108,97,110,103,0 } };
tn_str * t433 = tn_concat(((tn_str *)&s431), ((tn_str *)&s432));
uint8_t t434 = f__there(t433);
if (t434) {
uint8_t t435 = 1;
tn_release(mark); return t435;
}
uint8_t t436 = v0->f5;
if ((!t436)) {
uint8_t t437 = 0;
tn_release(mark); return t437;
}
static const struct { int32_t len; char d[22]; } s438 = { 21, { 47,117,115,114,47,98,105,110,47,120,99,111,100,101,45,115,101,108,101,99,116,0 } };
static const struct { int32_t len; char d[3]; } s439 = { 2, { 45,112,0 } };
tn_arr * t440 = tn_arr_new(1, 8, 33554727);
((tn_str * *)t440->p)[0] = ((tn_str *)&s439);
tn_str * t441 = f__says(((tn_str *)&s438), t440);
v1 = t441;
static const struct { int32_t len; char d[2]; } s442 = { 1, { 47,0 } };
uint8_t t443 = tn_starts(v1, ((tn_str *)&s442));
uint8_t t444 = t443;
if (t444) {
uint8_t t445 = f__there(v1);
t444 = t445;
}
uint8_t t446 = t444;
tn_release(mark); return t446;
}
static S_1_Need * f__python(S_1_Status * v0, S_1_Machine * v1) {
S_1_Need * v2;
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[8]; } s447 = { 7, { 112,121,116,104,111,110,51,0 } };
static const struct { int32_t len; char d[9]; } s448 = { 8, { 80,121,116,104,111,110,32,51,0 } };
S_1_Need * t449 = f__need(((tn_str *)&s447), ((tn_str *)&s448));
v2 = t449;
tn_str * t450;
tn_str * t451 = v1->f0;
tn_str * t452 = t451;
static const struct { int32_t len; char d[6]; } s453 = { 5, { 109,97,99,111,115,0 } };
static const struct { int32_t len; char d[8]; } s454 = { 7, { 119,105,110,100,111,119,115,0 } };
if (tn_streq(t452, ((tn_str *)&s453))) {
static const struct { int32_t len; char d[110]; } s455 = { 109, { 120,99,111,100,101,45,115,101,108,101,99,116,32,45,45,105,110,115,116,97,108,108,32,40,67,111,109,109,97,110,100,32,76,105,110,101,32,84,111,111,108,115,32,-47,-127,-48,-66,-48,-76,-48,-75,-47,-128,-48,-74,-48,-80,-47,-126,32,112,121,116,104,111,110,51,41,32,-48,-72,-48,-69,-48,-72,32,104,116,116,112,115,58,47,47,119,119,119,46,112,121,116,104,111,110,46,111,114,103,47,100,111,119,110,108,111,97,100,115,47,0 } };
t450 = ((tn_str *)&s455);
} else
if (tn_streq(t452, ((tn_str *)&s454))) {
static const struct { int32_t len; char d[121]; } s456 = { 120, { 104,116,116,112,115,58,47,47,119,119,119,46,112,121,116,104,111,110,46,111,114,103,47,100,111,119,110,108,111,97,100,115,47,32,40,-48,-66,-47,-126,-48,-68,-48,-75,-47,-126,-47,-116,-47,-126,-48,-75,32,-62,-85,65,100,100,32,112,121,116,104,111,110,46,101,120,101,32,116,111,32,80,65,84,72,-62,-69,41,32,-48,-72,-48,-69,-48,-72,32,119,105,110,103,101,116,32,105,110,115,116,97,108,108,32,80,121,116,104,111,110,46,80,121,116,104,111,110,46,51,46,49,50,0 } };
t450 = ((tn_str *)&s456);
} else
if (1) {
static const struct { int32_t len; char d[119]; } s457 = { 118, { 115,117,100,111,32,97,112,116,32,105,110,115,116,97,108,108,32,112,121,116,104,111,110,51,32,112,121,116,104,111,110,51,45,118,101,110,118,32,40,-48,-72,-48,-69,-48,-72,32,-48,-65,-48,-80,-48,-70,-48,-75,-47,-126,-48,-67,-47,-117,-48,-71,32,-48,-68,-48,-75,-48,-67,-48,-75,-48,-76,-48,-74,-48,-75,-47,-128,32,-48,-78,-48,-80,-47,-120,-48,-75,-48,-77,-48,-66,32,-48,-76,-48,-72,-47,-127,-47,-126,-47,-128,-48,-72,-48,-79,-47,-125,-47,-126,-48,-72,-48,-78,-48,-80,41,0 } };
t450 = ((tn_str *)&s457);
} else
__builtin_unreachable();
v2->f10 = t450;
tn_str * t458;
uint8_t t459 = f__windows(v1);
uint8_t t460 = t459;
switch (t460) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s461 = { 6, { 112,121,116,104,111,110,0 } };
t458 = ((tn_str *)&s461);
break;
}
default: {
static const struct { int32_t len; char d[8]; } s462 = { 7, { 112,121,116,104,111,110,51,0 } };
t458 = ((tn_str *)&s462);
break;
}
}
tn_str * t463 = f_program(v1, t458);
v3 = t463;
static const struct { int32_t len; char d[1]; } s464 = { 0, { 0 } };
uint8_t t465 = ((uint8_t)tn_streq(v3, ((tn_str *)&s464)));
if (t465) {
uint8_t t466 = f__windows(v1);
t465 = t466;
}
if (t465) {
static const struct { int32_t len; char d[3]; } s467 = { 2, { 112,121,0 } };
tn_str * t468 = f_program(v1, ((tn_str *)&s467));
v3 = t468;
}
tn_str * t469 = v1->f0;
static const struct { int32_t len; char d[6]; } s470 = { 5, { 109,97,99,111,115,0 } };
uint8_t t471 = ((uint8_t)tn_streq(t469, ((tn_str *)&s470)));
if (t471) {
static const struct { int32_t len; char d[17]; } s472 = { 16, { 47,117,115,114,47,98,105,110,47,112,121,116,104,111,110,51,0 } };
t471 = ((uint8_t)tn_streq(v3, ((tn_str *)&s472)));
}
uint8_t t473 = t471;
if (t473) {
uint8_t t474 = f__apple_tools(v1);
t473 = (!t474);
}
if (t473) {
static const struct { int32_t len; char d[79]; } s475 = { 78, { 47,117,115,114,47,98,105,110,47,112,121,116,104,111,110,51,32,-48,-75,-47,-127,-47,-126,-47,-116,44,32,-48,-67,-48,-66,32,67,111,109,109,97,110,100,32,76,105,110,101,32,84,111,111,108,115,32,-48,-67,-48,-75,32,-47,-125,-47,-127,-47,-126,-48,-80,-48,-67,-48,-66,-48,-78,-48,-69,-48,-75,-48,-67,-47,-117,0 } };
v2->f7 = ((tn_str *)&s475);
v2->f4 = 1;
static const struct { int32_t len; char d[71]; } s476 = { 70, { 120,99,111,100,101,45,115,101,108,101,99,116,32,45,45,105,110,115,116,97,108,108,32,40,-48,-66,-47,-126,-48,-70,-47,-128,-48,-66,-48,-75,-47,-126,-47,-127,-47,-113,32,-47,-125,-47,-127,-47,-126,-48,-80,-48,-67,-48,-66,-48,-78,-47,-119,-48,-72,-48,-70,32,65,112,112,108,101,41,0 } };
v2->f8 = ((tn_str *)&s476);
static const struct { int32_t len; char d[13]; } s477 = { 12, { -30,-119,-120,32,55,48,48,32,-48,-100,-48,-111,0 } };
v2->f9 = ((tn_str *)&s477);
return v2;
}
static const struct { int32_t len; char d[37]; } s478 = { 36, { -48,-67,-48,-75,32,-48,-67,-48,-80,-48,-71,-48,-76,-48,-75,-48,-67,32,40,-48,-67,-47,-125,-48,-74,-48,-75,-48,-67,32,101,109,115,100,107,41,0 } };
tn_ks = ks; tn_ksd = 0;
S_1_Need * t479 = f__by_name(v0, v1, v2, v3, ((tn_str *)&s478));
return t479;
}
static uint8_t f__too_old(tn_str * v0) {
int32_t v1;
tn_arr * v2;
char *mark = tn_mark();
v1 = 0;
for (;;) { 
int32_t t480 = v0->len;
uint8_t t481 = (v1 < t480);
if (t481) {
int64_t t482 = (int64_t)v1;
if (__builtin_expect((uint64_t)t482 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554756, t482, v0->len);
int32_t t483 = (uint8_t)v0->d[t482];
uint8_t t484 = f__digit_toolchains(t483);
uint8_t t485 = t484;
if (!t485) {
int64_t t486 = (int64_t)v1;
if (__builtin_expect((uint64_t)t486 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554756, t486, v0->len);
int32_t t487 = (uint8_t)v0->d[t486];
uint8_t t488 = (t487 == 46);
if (t488) {
t488 = (v1 > 0);
}
uint8_t t489 = t488;
if (t489) {
int32_t t490; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t490), 0)) tn_panic(217, 33554756, 0, 0);
int64_t t491 = (int64_t)t490;
if (__builtin_expect((uint64_t)t491 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554756, t491, v0->len);
int32_t t492 = (uint8_t)v0->d[t491];
t489 = (t492 != 46);
}
t485 = t489;
}
t481 = t485;
}
if (!t481) break;
v1 = (v1 + 1);
}


tn_str * t494 = tn_slice(v0, 0, (int64_t)v1, 33554757);
tn_arr * t495 = f__numbers(t494);
v2 = t495;
int32_t t496 = v2->len;
uint8_t t497 = (t496 > 0);
if (t497) {
static const struct { int32_t len; char d[7]; } s498 = { 6, { 51,46,49,46,52,48,0 } };
tn_arr * t499 = f__numbers(((tn_str *)&s498));
uint8_t t500 = f__less(v2, t499);
t497 = t500;
}
uint8_t t501 = t497;
tn_release(mark); return t501;
}
static uint8_t f__emsdk_in(S_1_Status * v0, S_1_Machine * v1, S_1_Need * v2, tn_str * v3) {
tn_str * v4;
tn_str * v5;
tn_arr * v6;
tn_str * v7;
tn_str * v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[20]; } s502 = { 19, { 117,112,115,116,114,101,97,109,47,101,109,115,99,114,105,112,116,101,110,0 } };
tn_str * t503 = f__in(v1, v3, ((tn_str *)&s502));
v4 = t503;
static const struct { int32_t len; char d[5]; } s504 = { 4, { 101,109,99,99,0 } };
tn_str * t505 = f_program_in(v1, v4, ((tn_str *)&s504));
static const struct { int32_t len; char d[1]; } s506 = { 0, { 0 } };
uint8_t t507 = ((uint8_t)tn_streq(t505, ((tn_str *)&s506)));
if (!t507) {
static const struct { int32_t len; char d[12]; } s508 = { 11, { 46,101,109,115,99,114,105,112,116,101,110,0 } };
tn_str * t509 = f__in(v1, v3, ((tn_str *)&s508));
uint8_t t510 = f__is_file(t509);
t507 = (!t510);
}
if (t507) {
tn_str * t511 = v2->f7;
static const struct { int32_t len; char d[1]; } s512 = { 0, { 0 } };
uint8_t t513 = ((uint8_t)tn_streq(t511, ((tn_str *)&s512)));
if (t513) {
static const struct { int32_t len; char d[9]; } s514 = { 8, { 101,109,115,100,107,46,112,121,0 } };
tn_str * t515 = f__in(v1, v3, ((tn_str *)&s514));
uint8_t t516 = f__is_file(t515);
t513 = t516;
}
if (t513) {
static const struct { int32_t len; char d[19]; } s517 = { 18, { 101,109,115,100,107,32,-48,-75,-47,-127,-47,-126,-47,-116,32,-48,-78,32,0 } };
static const struct { int32_t len; char d[65]; } s518 = { 64, { 44,32,-48,-67,-48,-66,32,-48,-67,-48,-75,32,-47,-125,-47,-127,-47,-126,-48,-80,-48,-67,-48,-66,-48,-78,-48,-69,-48,-75,-48,-67,32,40,101,109,115,100,107,32,105,110,115,116,97,108,108,47,97,99,116,105,118,97,116,101,32,108,97,116,101,115,116,41,0 } };
tn_str * t519 = tn_concat_n((tn_str *[]){ ((tn_str *)&s517), v3, ((tn_str *)&s518) }, 3);
tn_str * t520 = tn_keep_ks(t519, ks);
v2->f7 = t520;
}
return 0;
}
static const struct { int32_t len; char d[23]; } s521 = { 22, { 101,109,115,99,114,105,112,116,101,110,45,118,101,114,115,105,111,110,46,116,120,116,0 } };
tn_str * t522 = f__in(v1, v4, ((tn_str *)&s521));
tn_str * t523 = f__read(t522);
static const struct { int32_t len; char d[2]; } s524 = { 1, { 34,0 } };
static const struct { int32_t len; char d[1]; } s525 = { 0, { 0 } };
tn_str * t526 = tn_replace(t523, ((tn_str *)&s524), ((tn_str *)&s525), 33554767);
static const struct { int32_t len; char d[2]; } s527 = { 1, { 10,0 } };
static const struct { int32_t len; char d[1]; } s528 = { 0, { 0 } };
tn_str * t529 = tn_replace(t526, ((tn_str *)&s527), ((tn_str *)&s528), 33554767);
static const struct { int32_t len; char d[2]; } s530 = { 1, { 13,0 } };
static const struct { int32_t len; char d[1]; } s531 = { 0, { 0 } };
tn_str * t532 = tn_replace(t529, ((tn_str *)&s530), ((tn_str *)&s531), 33554767);
v5 = t532;
uint8_t t533 = f__too_old(v5);
if (t533) {
static const struct { int32_t len; char d[4]; } s534 = { 3, { -48,-78,32,0 } };
static const struct { int32_t len; char d[13]; } s535 = { 12, { 32,69,109,115,99,114,105,112,116,101,110,32,0 } };
static const struct { int32_t len; char d[46]; } s536 = { 45, { 32,-30,-128,-108,32,-47,-127,-48,-69,-48,-72,-47,-120,-48,-70,-48,-66,-48,-68,32,-47,-127,-47,-126,-48,-80,-47,-128,-47,-117,-48,-71,32,40,-48,-67,-47,-125,-48,-74,-48,-75,-48,-67,32,0 } };
static const struct { int32_t len; char d[7]; } s537 = { 6, { 51,46,49,46,52,48,0 } };
static const struct { int32_t len; char d[3]; } s538 = { 2, { 43,41,0 } };
tn_str * t539 = tn_concat_n((tn_str *[]){ ((tn_str *)&s534), v3, ((tn_str *)&s535), v5, ((tn_str *)&s536), ((tn_str *)&s537), ((tn_str *)&s538) }, 7);
tn_str * t540 = tn_keep_ks(t539, ks);
v2->f7 = t540;
return 0;
}
tn_ks = ks; tn_ksd = 0;
f__found(v2, v3, v5);
tn_arr * t541 = v0->f5;
tn_str * t542 = tn_keep_ks(v3, ks);
if (__builtin_expect(t541->len == t541->cap, 0)) tn_grow_in(t541, 8, ks);
((tn_str * *)t541->p)[t541->len++] = t542;
tn_arr * t543 = v0->f5;
tn_str * t544 = tn_keep_ks(v4, ks);
if (__builtin_expect(t543->len == t543->cap, 0)) tn_grow_in(t543, 8, ks);
((tn_str * *)t543->p)[t543->len++] = t544;
static const struct { int32_t len; char d[5]; } s545 = { 4, { 110,111,100,101,0 } };
tn_str * t546 = f__in(v1, v3, ((tn_str *)&s545));
tn_arr * t547 = f__folders(v1, t546);
v6 = t547;
int32_t t548 = v6->len;
if ((t548 > 0)) {
tn_arr * t549 = v0->f5;
int32_t t550 = v6->len;
int64_t t551 = ((int64_t)t550 - (int64_t)1);
if (__builtin_expect((uint64_t)t551 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554776, t551, v6->len);
tn_str * t552 = ((tn_str * *)v6->p)[t551];
static const struct { int32_t len; char d[4]; } s553 = { 3, { 98,105,110,0 } };
tn_str * t554 = f__in(v1, t552, ((tn_str *)&s553));
tn_str * t555 = tn_keep_ks(t554, ks);
if (__builtin_expect(t549->len == t549->cap, 0)) tn_grow_in(t549, 8, ks);
((tn_str * *)t549->p)[t549->len++] = t555;
}
static const struct { int32_t len; char d[6]; } s556 = { 5, { 69,77,83,68,75,0 } };
tn_ks = ks; tn_ksd = 0;
f__set(v0, ((tn_str *)&s556), v3);
static const struct { int32_t len; char d[10]; } s557 = { 9, { 69,77,95,67,79,78,70,73,71,0 } };
static const struct { int32_t len; char d[12]; } s558 = { 11, { 46,101,109,115,99,114,105,112,116,101,110,0 } };
tn_str * t559 = f__in(v1, v3, ((tn_str *)&s558));
tn_ks = ks; tn_ksd = 0;
f__set(v0, ((tn_str *)&s557), t559);
static const struct { int32_t len; char d[7]; } s560 = { 6, { 112,121,116,104,111,110,0 } };
tn_str * t561 = f__in(v1, v3, ((tn_str *)&s560));
tn_arr * t562 = f__folders(v1, t561);
tn_arr * t563 = t562;
tn_side sv0; tn_side_enter(&sv0);
char *m564 = tn_mark();
for (int64_t it563 = 0; it563 < t563->len; it563++) { tn_release(m564);
v7 = ((tn_str * *)t563->p)[it563];
tn_str * t566;
uint8_t t567 = f__windows(v1);
uint8_t t568 = t567;
switch (t568) {
case INT64_C(1):
{
static const struct { int32_t len; char d[11]; } s569 = { 10, { 112,121,116,104,111,110,46,101,120,101,0 } };
t566 = ((tn_str *)&s569);
break;
}
default: {
static const struct { int32_t len; char d[12]; } s570 = { 11, { 98,105,110,47,112,121,116,104,111,110,51,0 } };
t566 = ((tn_str *)&s570);
break;
}
}
tn_str * t571 = f__in(v1, v7, t566);
v8 = t571;
uint8_t t572 = f__is_file(v8);
if (t572) {
static const struct { int32_t len; char d[13]; } s573 = { 12, { 69,77,83,68,75,95,80,89,84,72,79,78,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__set(v0, ((tn_str *)&s573), v8);
}
}
tn_release(m564);
tn_side_exit(&sv0);
return 1;
}
static S_1_Need * f__emsdk(S_1_Status * v0, S_1_Machine * v1) {
S_1_Need * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_str * v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[6]; } s574 = { 5, { 101,109,115,100,107,0 } };
static const struct { int32_t len; char d[19]; } s575 = { 18, { 69,109,115,99,114,105,112,116,101,110,32,40,101,109,115,100,107,41,0 } };
S_1_Need * t576 = f__need(((tn_str *)&s574), ((tn_str *)&s575));
v2 = t576;
tn_str * t577 = f_own_folder(v1);
static const struct { int32_t len; char d[6]; } s578 = { 5, { 101,109,115,100,107,0 } };
tn_str * t579 = f__in(v1, t577, ((tn_str *)&s578));
v3 = t579;
v2->f4 = 1;
static const struct { int32_t len; char d[20]; } s580 = { 19, { 103,105,116,32,99,108,111,110,101,32,101,109,115,100,107,32,-48,-78,32,0 } };
static const struct { int32_t len; char d[46]; } s581 = { 45, { 44,32,101,109,115,100,107,32,105,110,115,116,97,108,108,32,108,97,116,101,115,116,44,32,101,109,115,100,107,32,97,99,116,105,118,97,116,101,32,108,97,116,101,115,116,0 } };
tn_str * t582 = tn_concat_n((tn_str *[]){ ((tn_str *)&s580), v3, ((tn_str *)&s581) }, 3);
v2->f8 = t582;
static const struct { int32_t len; char d[60]; } s583 = { 59, { -30,-119,-120,32,52,48,48,32,-48,-100,-48,-111,32,-48,-73,-48,-80,-48,-77,-47,-128,-47,-125,-48,-73,-48,-70,-48,-72,44,32,-30,-119,-120,32,49,46,53,32,-48,-109,-48,-111,32,-48,-67,-48,-80,32,-48,-76,-48,-72,-47,-127,-48,-70,-48,-75,0 } };
v2->f9 = ((tn_str *)&s583);
static const struct { int32_t len; char d[6]; } s584 = { 5, { 69,77,83,68,75,0 } };
tn_str * t585 = f_variable(v1, ((tn_str *)&s584));
v4 = t585;
static const struct { int32_t len; char d[1]; } s586 = { 0, { 0 } };
uint8_t t587 = ((uint8_t)!tn_streq(v4, ((tn_str *)&s586)));
if (t587) {
tn_ks = ks; tn_ksd = 0;
uint8_t t588 = f__emsdk_in(v0, v1, v2, v4);
t587 = t588;
}
if (t587) {
return v2;
}
tn_ks = ks; tn_ksd = 0;
uint8_t t589 = f__emsdk_in(v0, v1, v2, v3);
if (t589) {
return v2;
}
tn_str * t590 = v1->f1;
static const struct { int32_t len; char d[1]; } s591 = { 0, { 0 } };
uint8_t t592 = ((uint8_t)!tn_streq(t590, ((tn_str *)&s591)));
if (t592) {
tn_str * t593 = v1->f1;
static const struct { int32_t len; char d[6]; } s594 = { 5, { 101,109,115,100,107,0 } };
tn_str * t595 = f__in(v1, t593, ((tn_str *)&s594));
tn_ks = ks; tn_ksd = 0;
uint8_t t596 = f__emsdk_in(v0, v1, v2, t595);
t592 = t596;
}
if (t592) {
return v2;
}
static const struct { int32_t len; char d[8]; } s597 = { 7, { 101,109,99,109,97,107,101,0 } };
tn_str * t598 = f_program(v1, ((tn_str *)&s597));
v5 = t598;
static const struct { int32_t len; char d[1]; } s599 = { 0, { 0 } };
if (((uint8_t)tn_streq(v5, ((tn_str *)&s599)))) {
tn_str * t600 = v2->f7;
static const struct { int32_t len; char d[1]; } s601 = { 0, { 0 } };
if (((uint8_t)tn_streq(t600, ((tn_str *)&s601)))) {
static const struct { int32_t len; char d[26]; } s602 = { 25, { -48,-67,-48,-75,32,-47,-125,-47,-127,-47,-126,-48,-80,-48,-67,-48,-66,-48,-78,-48,-69,-48,-75,-48,-67,0 } };
v2->f7 = ((tn_str *)&s602);
}
return v2;
}
tn_str * t603 = f__folder(v1, v5);
v6 = t603;
static const struct { int32_t len; char d[5]; } s604 = { 4, { 101,109,99,99,0 } };
tn_str * t605 = f_program(v1, ((tn_str *)&s604));
tn_str * t606 = f__version(v1, t605);
v7 = t606;
uint8_t t607 = f__too_old(v7);
if (t607) {
static const struct { int32_t len; char d[14]; } s608 = { 13, { -48,-67,-48,-80,-48,-71,-48,-76,-48,-75,-48,-67,32,0 } };
static const struct { int32_t len; char d[7]; } s609 = { 6, { 47,101,109,99,99,32,0 } };
static const struct { int32_t len; char d[46]; } s610 = { 45, { 32,-30,-128,-108,32,-47,-127,-48,-69,-48,-72,-47,-120,-48,-70,-48,-66,-48,-68,32,-47,-127,-47,-126,-48,-80,-47,-128,-47,-117,-48,-71,32,40,-48,-67,-47,-125,-48,-74,-48,-75,-48,-67,32,0 } };
static const struct { int32_t len; char d[7]; } s611 = { 6, { 51,46,49,46,52,48,0 } };
static const struct { int32_t len; char d[42]; } s612 = { 41, { 43,41,44,32,-48,-79,-47,-125,-48,-76,-48,-75,-47,-126,32,-47,-125,-47,-127,-47,-126,-48,-80,-48,-67,-48,-66,-48,-78,-48,-69,-48,-75,-48,-67,32,101,109,115,100,107,0 } };
tn_str * t613 = tn_concat_n((tn_str *[]){ ((tn_str *)&s608), v6, ((tn_str *)&s609), v7, ((tn_str *)&s610), ((tn_str *)&s611), ((tn_str *)&s612) }, 7);
v2->f7 = t613;
} else {
f__found(v2, v6, v7);
tn_arr * t614 = v0->f5;
tn_str * t615 = tn_keep_ks(v6, ks);
if (__builtin_expect(t614->len == t614->cap, 0)) tn_grow_in(t614, 8, ks);
((tn_str * *)t614->p)[t614->len++] = t615;
}
return v2;
}
static tn_arr * f__jdk_places(S_1_Machine * v0) {
tn_arr * v1;
tn_str * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
tn_str * v10;
tn_arr * t616 = tn_arr_new(0, 8, 33554815);
v1 = t616;
static const struct { int32_t len; char d[10]; } s617 = { 9, { 74,65,86,65,95,72,79,77,69,0 } };
tn_str * t618 = f_variable(v0, ((tn_str *)&s617));
v2 = t618;
static const struct { int32_t len; char d[1]; } s619 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v2, ((tn_str *)&s619)))) {
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((tn_str * *)v1->p)[v1->len++] = v2;
}
tn_str * t620 = f_own_folder(v0);
static const struct { int32_t len; char d[7]; } s621 = { 6, { 106,100,107,45,49,55,0 } };
tn_str * t622 = f__in(v0, t620, ((tn_str *)&s621));
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((tn_str * *)v1->p)[v1->len++] = t622;
tn_str * t623 = v0->f0;
static const struct { int32_t len; char d[6]; } s624 = { 5, { 109,97,99,111,115,0 } };
if (((uint8_t)tn_streq(t623, ((tn_str *)&s624)))) {
tn_str * t625;
uint8_t t626 = v0->f5;
uint8_t t627 = t626;
switch (t627) {
case INT64_C(1):
{
static const struct { int32_t len; char d[23]; } s628 = { 22, { 47,117,115,114,47,108,105,98,101,120,101,99,47,106,97,118,97,95,104,111,109,101,0 } };
static const struct { int32_t len; char d[3]; } s629 = { 2, { 45,118,0 } };
static const struct { int32_t len; char d[4]; } s630 = { 3, { 49,55,43,0 } };
tn_arr * t631 = tn_arr_new(2, 8, 33554820);
((tn_str * *)t631->p)[0] = ((tn_str *)&s629);
((tn_str * *)t631->p)[1] = ((tn_str *)&s630);
tn_str * t632 = f__says(((tn_str *)&s628), t631);
t625 = t632;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s633 = { 0, { 0 } };
t625 = ((tn_str *)&s633);
break;
}
}
v3 = t625;
static const struct { int32_t len; char d[2]; } s634 = { 1, { 47,0 } };
uint8_t t635 = tn_starts(v3, ((tn_str *)&s634));
if (t635) {
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((tn_str * *)v1->p)[v1->len++] = v3;
}
static const struct { int32_t len; char d[46]; } s636 = { 45, { 47,65,112,112,108,105,99,97,116,105,111,110,115,47,65,110,100,114,111,105,100,32,83,116,117,100,105,111,46,97,112,112,47,67,111,110,116,101,110,116,115,47,106,98,114,0 } };
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((tn_str * *)v1->p)[v1->len++] = ((tn_str *)&s636);
static const struct { int32_t len; char d[34]; } s637 = { 33, { 47,76,105,98,114,97,114,121,47,74,97,118,97,47,74,97,118,97,86,105,114,116,117,97,108,77,97,99,104,105,110,101,115,0 } };
tn_arr * t638 = f__folders(v0, ((tn_str *)&s637));
tn_arr * t639 = t638;
for (int64_t it639 = 0; it639 < t639->len; it639++) { 
v4 = ((tn_str * *)t639->p)[it639];
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((tn_str * *)v1->p)[v1->len++] = v4;
}


} else {
uint8_t t641 = f__windows(v0);
if (t641) {
static const struct { int32_t len; char d[13]; } s642 = { 12, { 80,114,111,103,114,97,109,70,105,108,101,115,0 } };
static const struct { int32_t len; char d[13]; } s643 = { 12, { 76,79,67,65,76,65,80,80,68,65,84,65,0 } };
tn_arr * t644 = tn_arr_new(2, 8, 33554825);
((tn_str * *)t644->p)[0] = ((tn_str *)&s642);
((tn_str * *)t644->p)[1] = ((tn_str *)&s643);
tn_arr * t645 = t644;
tn_side sv0; tn_side_enter(&sv0);
char *m646 = tn_mark();
for (int64_t it645 = 0; it645 < t645->len; it645++) { tn_release(m646);
v5 = ((tn_str * *)t645->p)[it645];
tn_str * t648 = f_variable(v0, v5);
v6 = t648;
static const struct { int32_t len; char d[1]; } s649 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v6, ((tn_str *)&s649)))) {
static const struct { int32_t len; char d[27]; } s650 = { 26, { 65,110,100,114,111,105,100,47,65,110,100,114,111,105,100,32,83,116,117,100,105,111,47,106,98,114,0 } };
tn_str * t651 = f__in(v0, v6, ((tn_str *)&s650));
tn_str * t652 = tn_keep_str(t651, &sv0);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
((tn_str * *)v1->p)[v1->len++] = t652;
}
}
tn_release(m646);
tn_side_exit(&sv0);
static const struct { int32_t len; char d[13]; } s653 = { 12, { 80,114,111,103,114,97,109,70,105,108,101,115,0 } };
tn_str * t654 = f_variable(v0, ((tn_str *)&s653));
v7 = t654;
static const struct { int32_t len; char d[1]; } s655 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v7, ((tn_str *)&s655)))) {
static const struct { int32_t len; char d[17]; } s656 = { 16, { 69,99,108,105,112,115,101,32,65,100,111,112,116,105,117,109,0 } };
static const struct { int32_t len; char d[5]; } s657 = { 4, { 74,97,118,97,0 } };
static const struct { int32_t len; char d[10]; } s658 = { 9, { 77,105,99,114,111,115,111,102,116,0 } };
static const struct { int32_t len; char d[5]; } s659 = { 4, { 90,117,108,117,0 } };
tn_arr * t660 = tn_arr_new(4, 8, 33554831);
((tn_str * *)t660->p)[0] = ((tn_str *)&s656);
((tn_str * *)t660->p)[1] = ((tn_str *)&s657);
((tn_str * *)t660->p)[2] = ((tn_str *)&s658);
((tn_str * *)t660->p)[3] = ((tn_str *)&s659);
tn_arr * t661 = t660;
tn_side sv1; tn_side_enter(&sv1);
char *m662 = tn_mark();
for (int64_t it661 = 0; it661 < t661->len; it661++) { tn_release(m662);
v8 = ((tn_str * *)t661->p)[it661];
tn_str * t664 = f__in(v0, v7, v8);
tn_arr * t665 = f__folders(v0, t664);
tn_arr * t666 = t665;
for (int64_t it666 = 0; it666 < t666->len; it666++) { 
v9 = ((tn_str * *)t666->p)[it666];
tn_str * t668 = tn_keep_str(v9, &sv1);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv1);
((tn_str * *)v1->p)[v1->len++] = t668;
}


}
tn_release(m662);
tn_side_exit(&sv1);
}
} else {
tn_str * t669 = v0->f1;
static const struct { int32_t len; char d[1]; } s670 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t669, ((tn_str *)&s670)))) {
tn_str * t671 = v0->f1;
static const struct { int32_t len; char d[19]; } s672 = { 18, { 97,110,100,114,111,105,100,45,115,116,117,100,105,111,47,106,98,114,0 } };
tn_str * t673 = f__in(v0, t671, ((tn_str *)&s672));
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((tn_str * *)v1->p)[v1->len++] = t673;
}
tn_arr * t674 = v0->f6;
int32_t t675 = t674->len;
if ((t675 > 0)) {
static const struct { int32_t len; char d[13]; } s676 = { 12, { 47,117,115,114,47,108,105,98,47,106,118,109,0 } };
tn_arr * t677 = f__folders(v0, ((tn_str *)&s676));
tn_arr * t678 = t677;
for (int64_t it678 = 0; it678 < t678->len; it678++) { 
v10 = ((tn_str * *)t678->p)[it678];
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((tn_str * *)v1->p)[v1->len++] = v10;
}


}
}
}
tn_str * t680 = v0->f8;
static const struct { int32_t len; char d[1]; } s681 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t680, ((tn_str *)&s681)))) {
tn_str * t682 = v0->f8;
tn_str * t683 = f__folder(v0, t682);
tn_str * t684 = f__folder(v0, t683);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((tn_str * *)v1->p)[v1->len++] = t684;
}
return v1;
}
static S_1_Need * f__jdk(S_1_Status * v0, S_1_Machine * v1) {
S_1_Need * v2;
int32_t v3;
tn_str * v4;
uint8_t v5;
tn_str * v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[4]; } s685 = { 3, { 106,100,107,0 } };
static const struct { int32_t len; char d[15]; } s686 = { 14, { 74,68,75,32,49,55,43,32,40,74,97,118,97,41,0 } };
S_1_Need * t687 = f__need(((tn_str *)&s685), ((tn_str *)&s686));
v2 = t687;
v2->f4 = 1;
static const struct { int32_t len; char d[30]; } s688 = { 29, { 84,101,109,117,114,105,110,32,74,68,75,32,49,55,32,40,65,100,111,112,116,105,117,109,41,32,-48,-78,32,0 } };
tn_str * t689 = f_own_folder(v1);
static const struct { int32_t len; char d[7]; } s690 = { 6, { 106,100,107,45,49,55,0 } };
tn_str * t691 = f__in(v1, t689, ((tn_str *)&s690));
tn_str * t692 = tn_concat(((tn_str *)&s688), t691);
v2->f8 = t692;
static const struct { int32_t len; char d[13]; } s693 = { 12, { -30,-119,-120,32,49,57,48,32,-48,-100,-48,-111,0 } };
v2->f9 = ((tn_str *)&s693);
v3 = 0;
tn_arr * t694 = f__jdk_places(v1);
tn_arr * t695 = t694;
tn_side sv0; tn_side_enter_f(&sv0);
char *m696 = tn_mark();
for (int64_t it695 = 0; it695 < t695->len; it695++) { tn_release(m696); tn_side_round(&sv0);
v4 = ((tn_str * *)t695->p)[it695];
static const struct { int32_t len; char d[8]; } s698 = { 7, { 114,101,108,101,97,115,101,0 } };
tn_str * t699 = f__in(v1, v4, ((tn_str *)&s698));
uint8_t t700 = f__is_file(t699);
uint8_t t701 = t700;
if (t701) {
static const struct { int32_t len; char d[9]; } s702 = { 8, { 98,105,110,47,106,97,118,97,0 } };
tn_str * t703 = f__in(v1, v4, ((tn_str *)&s702));
uint8_t t704 = f__is_file(t703);
uint8_t t705 = t704;
if (!t705) {
static const struct { int32_t len; char d[13]; } s706 = { 12, { 98,105,110,47,106,97,118,97,46,101,120,101,0 } };
tn_str * t707 = f__in(v1, v4, ((tn_str *)&s706));
uint8_t t708 = f__is_file(t707);
t705 = t708;
}
t701 = t705;
}
v5 = t701;
tn_str * t709;
uint8_t t710 = v5;
switch (t710) {
case INT64_C(1):
{
t709 = v4;
break;
}
default: {
static const struct { int32_t len; char d[14]; } s711 = { 13, { 67,111,110,116,101,110,116,115,47,72,111,109,101,0 } };
tn_str * t712 = f__in(v1, v4, ((tn_str *)&s711));
t709 = t712;
break;
}
}
v6 = t709;
uint8_t t713 = (!v5);
if (t713) {
static const struct { int32_t len; char d[8]; } s714 = { 7, { 114,101,108,101,97,115,101,0 } };
tn_str * t715 = f__in(v1, v6, ((tn_str *)&s714));
uint8_t t716 = f__is_file(t715);
t713 = (!t716);
}
if (t713) {
continue;
}
static const struct { int32_t len; char d[8]; } s717 = { 7, { 114,101,108,101,97,115,101,0 } };
tn_str * t718 = f__in(v1, v6, ((tn_str *)&s717));
tn_str * t719 = f__read(t718);
int32_t t720 = f_java_version(t719);
v7 = t720;
uint8_t t721 = (v7 >= 17);
if (t721) {
t721 = (v7 <= 23);
}
if (t721) {
tn_str * t722 = tn_str_int(v7);
tn_ks = &sv0; tn_ksd = 1;
f__found(v2, v6, t722);
tn_arr * t723 = v0->f5;
static const struct { int32_t len; char d[4]; } s724 = { 3, { 98,105,110,0 } };
tn_str * t725 = f__in(v1, v6, ((tn_str *)&s724));
tn_str * t726 = tn_keep_ks(t725, (ks ? ks : &sv0));
if (__builtin_expect(t723->len == t723->cap, 0)) tn_grow_in(t723, 8, (ks ? ks : &sv0));
((tn_str * *)t723->p)[t723->len++] = t726;
static const struct { int32_t len; char d[10]; } s727 = { 9, { 74,65,86,65,95,72,79,77,69,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__set(v0, ((tn_str *)&s727), v6);
S_1_Need * t728 = v2;
tn_side_exit(&sv0);
return t728;
}
if ((v7 > 23)) {
v3 = v7;
}
}
tn_release(m696); tn_side_round(&sv0);
tn_side_exit(&sv0);
tn_str * t729;
uint8_t t730 = (v3 > 0);
switch (t730) {
case INT64_C(1):
{
static const struct { int32_t len; char d[31]; } s731 = { 30, { -48,-67,-48,-80,-48,-71,-48,-76,-48,-75,-48,-67,32,-47,-126,-48,-66,-48,-69,-47,-116,-48,-70,-48,-66,32,74,68,75,32,0 } };
_Alignas(8) char b732[72];
tn_str * t733 = tn_str_int_at(b732, v3);
static const struct { int32_t len; char d[43]; } s734 = { 42, { 32,40,71,114,97,100,108,101,32,56,46,49,48,32,-47,-128,-48,-80,-48,-79,-48,-66,-47,-126,-48,-80,-48,-75,-47,-126,32,-47,-127,32,49,55,-30,-128,-109,50,51,41,0 } };
tn_str * t735 = tn_concat_n((tn_str *[]){ ((tn_str *)&s731), t733, ((tn_str *)&s734) }, 3);
t729 = t735;
break;
}
default: {
static const struct { int32_t len; char d[18]; } s736 = { 17, { -48,-67,-48,-75,32,-48,-67,-48,-80,-48,-71,-48,-76,-48,-75,-48,-67,0 } };
t729 = ((tn_str *)&s736);
break;
}
}
v2->f7 = t729;
return v2;
}
static tn_str * f__android_sdk(S_1_Machine * v0) {
tn_arr * v1;
tn_str * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
static const struct { int32_t len; char d[13]; } s737 = { 12, { 65,78,68,82,79,73,68,95,72,79,77,69,0 } };
tn_str * t738 = f_variable(v0, ((tn_str *)&s737));
static const struct { int32_t len; char d[17]; } s739 = { 16, { 65,78,68,82,79,73,68,95,83,68,75,95,82,79,79,84,0 } };
tn_str * t740 = f_variable(v0, ((tn_str *)&s739));
tn_str * t741 = f_own_folder(v0);
static const struct { int32_t len; char d[12]; } s742 = { 11, { 97,110,100,114,111,105,100,45,115,100,107,0 } };
tn_str * t743 = f__in(v0, t741, ((tn_str *)&s742));
tn_arr * t744 = tn_arr_new(3, 8, 33554875);
((tn_str * *)t744->p)[0] = t738;
((tn_str * *)t744->p)[1] = t740;
((tn_str * *)t744->p)[2] = t743;
v1 = t744;
tn_str * t745 = v0->f1;
static const struct { int32_t len; char d[1]; } s746 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t745, ((tn_str *)&s746)))) {
static const struct { int32_t len; char d[20]; } s747 = { 19, { 76,105,98,114,97,114,121,47,65,110,100,114,111,105,100,47,115,100,107,0 } };
static const struct { int32_t len; char d[12]; } s748 = { 11, { 65,110,100,114,111,105,100,47,83,100,107,0 } };
static const struct { int32_t len; char d[12]; } s749 = { 11, { 65,110,100,114,111,105,100,47,115,100,107,0 } };
tn_arr * t750 = tn_arr_new(3, 8, 33554877);
((tn_str * *)t750->p)[0] = ((tn_str *)&s747);
((tn_str * *)t750->p)[1] = ((tn_str *)&s748);
((tn_str * *)t750->p)[2] = ((tn_str *)&s749);
tn_arr * t751 = t750;
tn_side sv0; tn_side_enter(&sv0);
char *m752 = tn_mark();
for (int64_t it751 = 0; it751 < t751->len; it751++) { tn_release(m752);
v2 = ((tn_str * *)t751->p)[it751];
tn_str * t754 = v0->f1;
tn_str * t755 = f__in(v0, t754, v2);
tn_str * t756 = tn_keep_str(t755, &sv0);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
((tn_str * *)v1->p)[v1->len++] = t756;
}
tn_release(m752);
tn_side_exit(&sv0);
}
static const struct { int32_t len; char d[13]; } s757 = { 12, { 76,79,67,65,76,65,80,80,68,65,84,65,0 } };
tn_str * t758 = f_variable(v0, ((tn_str *)&s757));
v3 = t758;
static const struct { int32_t len; char d[1]; } s759 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s759)))) {
static const struct { int32_t len; char d[12]; } s760 = { 11, { 65,110,100,114,111,105,100,47,83,100,107,0 } };
tn_str * t761 = f__in(v0, v3, ((tn_str *)&s760));
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((tn_str * *)v1->p)[v1->len++] = t761;
}
tn_arr * t762 = v1;
int32_t t763 = t762->len;
char *m764 = tn_mark();
for (int64_t it762 = 0; it762 < t763; it762++) { tn_release(m764);
v4 = ((tn_str * *)t762->p)[it762];
static const struct { int32_t len; char d[1]; } s766 = { 0, { 0 } };
uint8_t t767 = ((uint8_t)!tn_streq(v4, ((tn_str *)&s766)));
if (t767) {
static const struct { int32_t len; char d[10]; } s768 = { 9, { 112,108,97,116,102,111,114,109,115,0 } };
static const struct { int32_t len; char d[14]; } s769 = { 13, { 99,109,100,108,105,110,101,45,116,111,111,108,115,0 } };
static const struct { int32_t len; char d[15]; } s770 = { 14, { 112,108,97,116,102,111,114,109,45,116,111,111,108,115,0 } };
static const struct { int32_t len; char d[4]; } s771 = { 3, { 110,100,107,0 } };
tn_arr * t772 = tn_arr_new(4, 8, 33554882);
((tn_str * *)t772->p)[0] = ((tn_str *)&s768);
((tn_str * *)t772->p)[1] = ((tn_str *)&s769);
((tn_str * *)t772->p)[2] = ((tn_str *)&s770);
((tn_str * *)t772->p)[3] = ((tn_str *)&s771);
uint8_t t773 = 0;
for (int64_t i773 = 0; i773 < t772->len; i773++) {
v5 = ((tn_str * *)t772->p)[i773];
tn_str * t774 = f__in(v0, v4, v5);
uint8_t t775 = f__there(t774);
if ((t773 = t775)) break;
}
t767 = t773;
}
if (t767) {
return v4;
}
}
tn_release(m764);

static const struct { int32_t len; char d[1]; } s776 = { 0, { 0 } };
return ((tn_str *)&s776);
}
static void f__newest(S_1_Machine * v0, S_1_Need * v1, tn_str * v2, tn_str * v3) {
tn_arr * v4;
tn_str * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t777 = f__in(v0, v2, v3);
tn_arr * t778 = f__folders(v0, t777);
v4 = t778;
int32_t t779 = v4->len;
if ((t779 == 0)) {
static const struct { int32_t len; char d[11]; } s780 = { 10, { -48,-67,-48,-75,-47,-126,32,-48,-78,32,0 } };
tn_str * t781 = tn_concat(((tn_str *)&s780), v2);
tn_str * t782 = tn_keep_ks(t781, ks);
v1->f7 = t782;
} else {
int32_t t783 = v4->len;
int64_t t784 = ((int64_t)t783 - (int64_t)1);
if (__builtin_expect((uint64_t)t784 >= (uint64_t)v4->len, 0)) tn_panic(1, 33554892, t784, v4->len);
tn_str * t785 = ((tn_str * *)v4->p)[t784];
v5 = t785;
tn_str * t786 = f__name(v0, v5);
tn_ks = ks; tn_ksd = 0;
f__found(v1, v5, t786);
}
}
static void f__android(S_1_Status * v0, S_1_Machine * v1) {
tn_str * v2;
S_1_Need * v3;
S_1_Need * v4;
S_1_Need * v5;
S_1_Need * v6;
tn_str * v7;
S_1_Need * v8;
S_1_Need * v9;
tn_str * v10;
tn_str * v11;
tn_str * t787 = f__android_sdk(v1);
v2 = t787;
static const struct { int32_t len; char d[12]; } s788 = { 11, { 97,110,100,114,111,105,100,45,115,100,107,0 } };
static const struct { int32_t len; char d[55]; } s789 = { 54, { 65,110,100,114,111,105,100,32,83,68,75,32,40,112,108,97,116,102,111,114,109,32,51,53,44,32,98,117,105,108,100,45,116,111,111,108,115,44,32,112,108,97,116,102,111,114,109,45,116,111,111,108,115,41,0 } };
S_1_Need * t790 = f__need(((tn_str *)&s788), ((tn_str *)&s789));
v3 = t790;
v3->f4 = 1;
static const struct { int32_t len; char d[58]; } s791 = { 57, { 65,110,100,114,111,105,100,32,99,111,109,109,97,110,100,32,108,105,110,101,32,116,111,111,108,115,32,43,32,115,100,107,109,97,110,97,103,101,114,58,32,112,108,97,116,102,111,114,109,45,116,111,111,108,115,44,32,0 } };
static const struct { int32_t len; char d[21]; } s792 = { 20, { 112,108,97,116,102,111,114,109,115,59,97,110,100,114,111,105,100,45,51,53,0 } };
static const struct { int32_t len; char d[3]; } s793 = { 2, { 44,32,0 } };
static const struct { int32_t len; char d[19]; } s794 = { 18, { 98,117,105,108,100,45,116,111,111,108,115,59,51,53,46,48,46,48,0 } };
static const struct { int32_t len; char d[5]; } s795 = { 4, { 32,-48,-78,32,0 } };
tn_str * t796;
static const struct { int32_t len; char d[1]; } s797 = { 0, { 0 } };
uint8_t t798 = ((uint8_t)tn_streq(v2, ((tn_str *)&s797)));
switch (t798) {
case INT64_C(1):
{
tn_str * t799 = f_own_folder(v1);
static const struct { int32_t len; char d[12]; } s800 = { 11, { 97,110,100,114,111,105,100,45,115,100,107,0 } };
tn_str * t801 = f__in(v1, t799, ((tn_str *)&s800));
t796 = t801;
break;
}
default: {
t796 = v2;
break;
}
}
static const struct { int32_t len; char d[70]; } s802 = { 69, { 32,40,-48,-69,-48,-72,-47,-122,-48,-75,-48,-67,-48,-73,-48,-72,-48,-72,32,-48,-65,-47,-128,-48,-72,-48,-67,-48,-72,-48,-68,-48,-80,-47,-114,-47,-126,-47,-127,-47,-113,32,-48,-80,-48,-78,-47,-126,-48,-66,-48,-68,-48,-80,-47,-126,-48,-72,-47,-121,-48,-75,-47,-127,-48,-70,-48,-72,41,0 } };
tn_str * t803 = tn_concat_n((tn_str *[]){ ((tn_str *)&s791), ((tn_str *)&s792), ((tn_str *)&s793), ((tn_str *)&s794), ((tn_str *)&s795), t796, ((tn_str *)&s802) }, 7);
v3->f8 = t803;
static const struct { int32_t len; char d[13]; } s804 = { 12, { -30,-119,-120,32,51,48,48,32,-48,-100,-48,-111,0 } };
v3->f9 = ((tn_str *)&s804);
static const struct { int32_t len; char d[12]; } s805 = { 11, { 97,110,100,114,111,105,100,45,110,100,107,0 } };
static const struct { int32_t len; char d[12]; } s806 = { 11, { 65,110,100,114,111,105,100,32,78,68,75,0 } };
S_1_Need * t807 = f__need(((tn_str *)&s805), ((tn_str *)&s806));
v4 = t807;
v4->f4 = 1;
static const struct { int32_t len; char d[13]; } s808 = { 12, { 115,100,107,109,97,110,97,103,101,114,32,34,0 } };
static const struct { int32_t len; char d[18]; } s809 = { 17, { 110,100,107,59,50,55,46,48,46,49,50,48,55,55,57,55,51,0 } };
static const struct { int32_t len; char d[2]; } s810 = { 1, { 34,0 } };
tn_str * t811 = tn_concat_n((tn_str *[]){ ((tn_str *)&s808), ((tn_str *)&s809), ((tn_str *)&s810) }, 3);
v4->f8 = t811;
static const struct { int32_t len; char d[58]; } s812 = { 57, { -30,-119,-120,32,55,48,48,32,-48,-100,-48,-111,32,-48,-73,-48,-80,-48,-77,-47,-128,-47,-125,-48,-73,-48,-70,-48,-72,44,32,-30,-119,-120,32,50,32,-48,-109,-48,-111,32,-48,-67,-48,-80,32,-48,-76,-48,-72,-47,-127,-48,-70,-48,-75,0 } };
v4->f9 = ((tn_str *)&s812);
static const struct { int32_t len; char d[14]; } s813 = { 13, { 97,110,100,114,111,105,100,45,99,109,97,107,101,0 } };
static const struct { int32_t len; char d[27]; } s814 = { 26, { 67,77,97,107,101,32,-48,-76,-48,-69,-47,-113,32,65,110,100,114,111,105,100,32,40,83,68,75,41,0 } };
S_1_Need * t815 = f__need(((tn_str *)&s813), ((tn_str *)&s814));
v5 = t815;
v5->f4 = 1;
static const struct { int32_t len; char d[13]; } s816 = { 12, { 115,100,107,109,97,110,97,103,101,114,32,34,0 } };
static const struct { int32_t len; char d[13]; } s817 = { 12, { 99,109,97,107,101,59,51,46,50,50,46,49,0 } };
static const struct { int32_t len; char d[2]; } s818 = { 1, { 34,0 } };
tn_str * t819 = tn_concat_n((tn_str *[]){ ((tn_str *)&s816), ((tn_str *)&s817), ((tn_str *)&s818) }, 3);
v5->f8 = t819;
static const struct { int32_t len; char d[12]; } s820 = { 11, { -30,-119,-120,32,51,48,32,-48,-100,-48,-111,0 } };
v5->f9 = ((tn_str *)&s820);
static const struct { int32_t len; char d[1]; } s821 = { 0, { 0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s821)))) {
tn_arr * t822 = tn_arr_new(3, 8, 33554912);
((S_1_Need * *)t822->p)[0] = v3;
((S_1_Need * *)t822->p)[1] = v4;
((S_1_Need * *)t822->p)[2] = v5;
tn_arr * t823 = t822;
int32_t t824 = t823->len;
for (int64_t it823 = 0; it823 < t824; it823++) { 
v6 = ((S_1_Need * *)t823->p)[it823];
static const struct { int32_t len; char d[45]; } s826 = { 44, { 65,110,100,114,111,105,100,32,83,68,75,32,-48,-67,-48,-75,32,-48,-67,-48,-80,-48,-71,-48,-76,-48,-75,-48,-67,32,40,65,78,68,82,79,73,68,95,72,79,77,69,41,0 } };
v6->f7 = ((tn_str *)&s826);
}


} else {
static const struct { int32_t len; char d[1]; } s827 = { 0, { 0 } };
v7 = ((tn_str *)&s827);
static const struct { int32_t len; char d[21]; } s828 = { 20, { 112,108,97,116,102,111,114,109,115,47,97,110,100,114,111,105,100,45,51,53,0 } };
tn_str * t829 = f__in(v1, v2, ((tn_str *)&s828));
uint8_t t830 = f__there(t829);
if ((!t830)) {
static const struct { int32_t len; char d[2]; } s831 = { 1, { 32,0 } };
static const struct { int32_t len; char d[21]; } s832 = { 20, { 112,108,97,116,102,111,114,109,115,59,97,110,100,114,111,105,100,45,51,53,0 } };
tn_str * t833 = tn_concat_n((tn_str *[]){ v7, ((tn_str *)&s831), ((tn_str *)&s832) }, 3);
v7 = t833;
}
static const struct { int32_t len; char d[12]; } s834 = { 11, { 98,117,105,108,100,45,116,111,111,108,115,0 } };
tn_str * t835 = f__in(v1, v2, ((tn_str *)&s834));
tn_arr * t836 = f__folders(v1, t835);
int32_t t837 = t836->len;
if ((t837 == 0)) {
static const struct { int32_t len; char d[2]; } s838 = { 1, { 32,0 } };
static const struct { int32_t len; char d[19]; } s839 = { 18, { 98,117,105,108,100,45,116,111,111,108,115,59,51,53,46,48,46,48,0 } };
tn_str * t840 = tn_concat_n((tn_str *[]){ v7, ((tn_str *)&s838), ((tn_str *)&s839) }, 3);
v7 = t840;
}
static const struct { int32_t len; char d[15]; } s841 = { 14, { 112,108,97,116,102,111,114,109,45,116,111,111,108,115,0 } };
tn_str * t842 = f__in(v1, v2, ((tn_str *)&s841));
uint8_t t843 = f__there(t842);
if ((!t843)) {
static const struct { int32_t len; char d[16]; } s844 = { 15, { 32,112,108,97,116,102,111,114,109,45,116,111,111,108,115,0 } };
tn_str * t845 = tn_concat(v7, ((tn_str *)&s844));
v7 = t845;
}
static const struct { int32_t len; char d[1]; } s846 = { 0, { 0 } };
if (((uint8_t)tn_streq(v7, ((tn_str *)&s846)))) {
static const struct { int32_t len; char d[1]; } s847 = { 0, { 0 } };
f__found(v3, v2, ((tn_str *)&s847));
} else {
static const struct { int32_t len; char d[4]; } s848 = { 3, { -48,-78,32,0 } };
static const struct { int32_t len; char d[9]; } s849 = { 8, { 32,-48,-67,-48,-75,-47,-126,58,0 } };
tn_str * t850 = tn_concat_n((tn_str *[]){ ((tn_str *)&s848), v2, ((tn_str *)&s849), v7 }, 4);
v3->f7 = t850;
}
static const struct { int32_t len; char d[4]; } s851 = { 3, { 110,100,107,0 } };
f__newest(v1, v4, v2, ((tn_str *)&s851));
static const struct { int32_t len; char d[6]; } s852 = { 5, { 99,109,97,107,101,0 } };
f__newest(v1, v5, v2, ((tn_str *)&s852));
static const struct { int32_t len; char d[13]; } s853 = { 12, { 65,78,68,82,79,73,68,95,72,79,77,69,0 } };
f__set(v0, ((tn_str *)&s853), v2);
tn_arr * t854 = v0->f5;
static const struct { int32_t len; char d[15]; } s855 = { 14, { 112,108,97,116,102,111,114,109,45,116,111,111,108,115,0 } };
tn_str * t856 = f__in(v1, v2, ((tn_str *)&s855));
if (__builtin_expect(t854->len == t854->cap, 0)) tn_grow(t854, 8);
((tn_str * *)t854->p)[t854->len++] = t856;
}
tn_arr * t857 = tn_arr_new(3, 8, 33554924);
((S_1_Need * *)t857->p)[0] = v3;
((S_1_Need * *)t857->p)[1] = v4;
((S_1_Need * *)t857->p)[2] = v5;
tn_arr * t858 = t857;
for (int64_t it858 = 0; it858 < t858->len; it858++) { 
v8 = ((S_1_Need * *)t858->p)[it858];
tn_arr * t860 = v0->f4;
if (__builtin_expect(t860->len == t860->cap, 0)) tn_grow(t860, 8);
((S_1_Need * *)t860->p)[t860->len++] = v8;
}


static const struct { int32_t len; char d[7]; } s861 = { 6, { 103,114,97,100,108,101,0 } };
static const struct { int32_t len; char d[7]; } s862 = { 6, { 71,114,97,100,108,101,0 } };
S_1_Need * t863 = f__need(((tn_str *)&s861), ((tn_str *)&s862));
v9 = t863;
v9->f4 = 1;
static const struct { int32_t len; char d[40]; } s864 = { 39, { 71,114,97,100,108,101,32,56,46,49,48,46,50,32,40,115,101,114,118,105,99,101,115,46,103,114,97,100,108,101,46,111,114,103,41,32,-48,-78,32,0 } };
tn_str * t865 = f_own_folder(v1);
static const struct { int32_t len; char d[14]; } s866 = { 13, { 103,114,97,100,108,101,45,56,46,49,48,46,50,0 } };
tn_str * t867 = f__in(v1, t865, ((tn_str *)&s866));
tn_str * t868 = tn_concat(((tn_str *)&s864), t867);
v9->f8 = t868;
static const struct { int32_t len; char d[13]; } s869 = { 12, { -30,-119,-120,32,49,51,48,32,-48,-100,-48,-111,0 } };
v9->f9 = ((tn_str *)&s869);
static const struct { int32_t len; char d[7]; } s870 = { 6, { 103,114,97,100,108,101,0 } };
tn_str * t871 = f_program(v1, ((tn_str *)&s870));
v10 = t871;
static const struct { int32_t len; char d[1]; } s872 = { 0, { 0 } };
if (((uint8_t)tn_streq(v10, ((tn_str *)&s872)))) {
static const struct { int32_t len; char d[18]; } s873 = { 17, { -48,-67,-48,-75,32,-48,-67,-48,-80,-48,-71,-48,-76,-48,-75,-48,-67,0 } };
v9->f7 = ((tn_str *)&s873);
} else {
tn_str * t874 = f__folder(v1, v10);
tn_str * t875 = f__folder(v1, t874);
tn_str * t876 = f__name(v1, t875);
v11 = t876;
tn_str * t877;
static const struct { int32_t len; char d[8]; } s878 = { 7, { 103,114,97,100,108,101,45,0 } };
uint8_t t879 = tn_starts(v11, ((tn_str *)&s878));
uint8_t t880 = t879;
switch (t880) {
case INT64_C(1):
{
int32_t t881 = v11->len;
tn_str * t882 = tn_slice(v11, 7, (int64_t)t881, 33554934);
t877 = t882;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s883 = { 0, { 0 } };
t877 = ((tn_str *)&s883);
break;
}
}
f__found(v9, v10, t877);
tn_arr * t884 = v0->f5;
tn_str * t885 = f__folder(v1, v10);
if (__builtin_expect(t884->len == t884->cap, 0)) tn_grow(t884, 8);
((tn_str * *)t884->p)[t884->len++] = t885;
}
tn_arr * t886 = v0->f4;
if (__builtin_expect(t886->len == t886->cap, 0)) tn_grow(t886, 8);
((S_1_Need * *)t886->p)[t886->len++] = v9;
}
static S_1_Need * f__command_line_tools(S_1_Machine * v0) {
S_1_Need * v1;
static const struct { int32_t len; char d[10]; } s887 = { 9, { 120,99,111,100,101,45,99,108,116,0 } };
static const struct { int32_t len; char d[33]; } s888 = { 32, { 88,99,111,100,101,32,67,111,109,109,97,110,100,32,76,105,110,101,32,84,111,111,108,115,32,40,99,108,97,110,103,41,0 } };
S_1_Need * t889 = f__need(((tn_str *)&s887), ((tn_str *)&s888));
v1 = t889;
v1->f4 = 1;
static const struct { int32_t len; char d[106]; } s890 = { 105, { 120,99,111,100,101,45,115,101,108,101,99,116,32,45,45,105,110,115,116,97,108,108,32,40,-48,-66,-47,-126,-48,-70,-47,-128,-48,-66,-48,-75,-47,-126,-47,-127,-47,-113,32,-47,-125,-47,-127,-47,-126,-48,-80,-48,-67,-48,-66,-48,-78,-47,-119,-48,-72,-48,-70,32,65,112,112,108,101,44,32,-48,-67,-47,-125,-48,-74,-48,-67,-48,-66,32,-48,-65,-48,-66,-48,-76,-47,-126,-48,-78,-48,-75,-47,-128,-48,-76,-48,-72,-47,-126,-47,-116,41,0 } };
v1->f8 = ((tn_str *)&s890);
static const struct { int32_t len; char d[13]; } s891 = { 12, { -30,-119,-120,32,55,48,48,32,-48,-100,-48,-111,0 } };
v1->f9 = ((tn_str *)&s891);
uint8_t t892 = f__apple_tools(v0);
if (t892) {
tn_str * t893;
uint8_t t894 = v0->f5;
uint8_t t895 = t894;
switch (t895) {
case INT64_C(1):
{
static const struct { int32_t len; char d[22]; } s896 = { 21, { 47,117,115,114,47,98,105,110,47,120,99,111,100,101,45,115,101,108,101,99,116,0 } };
static const struct { int32_t len; char d[3]; } s897 = { 2, { 45,112,0 } };
tn_arr * t898 = tn_arr_new(1, 8, 33554945);
((tn_str * *)t898->p)[0] = ((tn_str *)&s897);
tn_str * t899 = f__says(((tn_str *)&s896), t898);
t893 = t899;
break;
}
default: {
static const struct { int32_t len; char d[36]; } s900 = { 35, { 47,76,105,98,114,97,114,121,47,68,101,118,101,108,111,112,101,114,47,67,111,109,109,97,110,100,76,105,110,101,84,111,111,108,115,0 } };
t893 = ((tn_str *)&s900);
break;
}
}
static const struct { int32_t len; char d[1]; } s901 = { 0, { 0 } };
f__found(v1, t893, ((tn_str *)&s901));
} else {
static const struct { int32_t len; char d[28]; } s902 = { 27, { -48,-67,-48,-75,32,-47,-125,-47,-127,-47,-126,-48,-80,-48,-67,-48,-66,-48,-78,-48,-69,-48,-75,-48,-67,-47,-117,0 } };
v1->f7 = ((tn_str *)&s902);
}
return v1;
}
static S_1_Need * f__xcode(S_1_Machine * v0) {
S_1_Need * v1;
tn_str * v2;
static const struct { int32_t len; char d[6]; } s903 = { 5, { 120,99,111,100,101,0 } };
static const struct { int32_t len; char d[16]; } s904 = { 15, { 88,99,111,100,101,32,40,105,79,83,32,83,68,75,41,0 } };
S_1_Need * t905 = f__need(((tn_str *)&s903), ((tn_str *)&s904));
v1 = t905;
static const struct { int32_t len; char d[100]; } s906 = { 99, { -47,-125,-47,-127,-47,-126,-48,-80,-48,-67,-48,-66,-48,-78,-48,-72,-47,-126,-48,-75,32,88,99,111,100,101,32,-48,-72,-48,-73,32,65,112,112,32,83,116,111,114,101,44,32,-48,-73,-48,-80,-47,-126,-48,-75,-48,-68,58,32,115,117,100,111,32,120,99,111,100,101,45,115,101,108,101,99,116,32,45,115,32,47,65,112,112,108,105,99,97,116,105,111,110,115,47,88,99,111,100,101,46,97,112,112,0 } };
v1->f10 = ((tn_str *)&s906);
tn_str * t907;
uint8_t t908 = v0->f5;
uint8_t t909 = t908;
switch (t909) {
case INT64_C(1):
{
static const struct { int32_t len; char d[22]; } s910 = { 21, { 47,117,115,114,47,98,105,110,47,120,99,111,100,101,45,115,101,108,101,99,116,0 } };
static const struct { int32_t len; char d[3]; } s911 = { 2, { 45,112,0 } };
tn_arr * t912 = tn_arr_new(1, 8, 33554952);
((tn_str * *)t912->p)[0] = ((tn_str *)&s911);
tn_str * t913 = f__says(((tn_str *)&s910), t912);
t907 = t913;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s914 = { 0, { 0 } };
t907 = ((tn_str *)&s914);
break;
}
}
v2 = t907;
static const struct { int32_t len; char d[6]; } s915 = { 5, { 46,97,112,112,47,0 } };
int32_t t916 = tn_find(v2, ((tn_str *)&s915));
uint8_t t917 = (t916 >= 0);
if (t917) {
uint8_t t918 = f__there(v2);
t917 = t918;
}
if (t917) {
static const struct { int32_t len; char d[20]; } s919 = { 19, { 47,117,115,114,47,98,105,110,47,120,99,111,100,101,98,117,105,108,100,0 } };
static const struct { int32_t len; char d[9]; } s920 = { 8, { 45,118,101,114,115,105,111,110,0 } };
tn_arr * t921 = tn_arr_new(1, 8, 33554954);
((tn_str * *)t921->p)[0] = ((tn_str *)&s920);
tn_str * t922 = f__says(((tn_str *)&s919), t921);
f__found(v1, v2, t922);
} else {
tn_str * t923;
static const struct { int32_t len; char d[24]; } s924 = { 23, { 47,65,112,112,108,105,99,97,116,105,111,110,115,47,88,99,111,100,101,46,97,112,112,0 } };
uint8_t t925 = f__there(((tn_str *)&s924));
uint8_t t926 = t925;
switch (t926) {
case INT64_C(1):
{
static const struct { int32_t len; char d[85]; } s927 = { 84, { 88,99,111,100,101,32,-48,-75,-47,-127,-47,-126,-47,-116,44,32,-48,-67,-48,-66,32,-48,-67,-48,-75,32,-48,-78,-47,-117,-48,-79,-47,-128,-48,-80,-48,-67,58,32,115,117,100,111,32,120,99,111,100,101,45,115,101,108,101,99,116,32,45,115,32,47,65,112,112,108,105,99,97,116,105,111,110,115,47,88,99,111,100,101,46,97,112,112,0 } };
t923 = ((tn_str *)&s927);
break;
}
default: {
static const struct { int32_t len; char d[26]; } s928 = { 25, { -48,-67,-48,-75,32,-47,-125,-47,-127,-47,-126,-48,-80,-48,-67,-48,-66,-48,-78,-48,-69,-48,-75,-48,-67,0 } };
t923 = ((tn_str *)&s928);
break;
}
}
v1->f7 = t923;
}
return v1;
}
static S_1_Need * f__visual_studio(S_1_Status * v0, S_1_Machine * v1) {
S_1_Need * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[5]; } s929 = { 4, { 109,115,118,99,0 } };
static const struct { int32_t len; char d[39]; } s930 = { 38, { 86,105,115,117,97,108,32,83,116,117,100,105,111,32,50,48,50,50,32,47,32,66,117,105,108,100,32,84,111,111,108,115,32,40,67,43,43,41,0 } };
S_1_Need * t931 = f__need(((tn_str *)&s929), ((tn_str *)&s930));
v2 = t931;
static const struct { int32_t len; char d[309]; } s932 = { 308, { 119,105,110,103,101,116,32,105,110,115,116,97,108,108,32,77,105,99,114,111,115,111,102,116,46,86,105,115,117,97,108,83,116,117,100,105,111,46,50,48,50,50,46,66,117,105,108,100,84,111,111,108,115,32,45,45,111,118,101,114,114,105,100,101,32,34,45,45,97,100,100,32,77,105,99,114,111,115,111,102,116,46,86,105,115,117,97,108,83,116,117,100,105,111,46,87,111,114,107,108,111,97,100,46,86,67,84,111,111,108,115,32,45,45,105,110,99,108,117,100,101,82,101,99,111,109,109,101,110,100,101,100,32,45,45,112,97,115,115,105,118,101,34,32,-48,-72,-48,-69,-48,-72,32,104,116,116,112,115,58,47,47,118,105,115,117,97,108,115,116,117,100,105,111,46,109,105,99,114,111,115,111,102,116,46,99,111,109,47,118,105,115,117,97,108,45,99,112,112,45,98,117,105,108,100,45,116,111,111,108,115,47,32,40,-48,-67,-48,-80,-48,-77,-47,-128,-47,-125,-48,-73,-48,-70,-48,-80,32,-62,-85,-48,-96,-48,-80,-48,-73,-47,-128,-48,-80,-48,-79,-48,-66,-47,-126,-48,-70,-48,-80,32,-48,-70,-48,-69,-48,-80,-47,-127,-47,-127,-48,-72,-47,-121,-48,-75,-47,-127,-48,-70,-48,-72,-47,-123,32,-48,-65,-47,-128,-48,-72,-48,-69,-48,-66,-48,-74,-48,-75,-48,-67,-48,-72,-48,-71,32,-48,-67,-48,-80,32,67,43,43,-62,-69,41,0 } };
v2->f10 = ((tn_str *)&s932);
static const struct { int32_t len; char d[28]; } s933 = { 27, { -48,-67,-48,-75,32,-48,-67,-48,-80,-48,-71,-48,-76,-48,-75,-48,-67,32,40,118,115,119,104,101,114,101,41,0 } };
v2->f7 = ((tn_str *)&s933);
static const struct { int32_t len; char d[18]; } s934 = { 17, { 80,114,111,103,114,97,109,70,105,108,101,115,40,120,56,54,41,0 } };
tn_str * t935 = f_variable(v1, ((tn_str *)&s934));
v3 = t935;
tn_str * t936;
static const struct { int32_t len; char d[1]; } s937 = { 0, { 0 } };
uint8_t t938 = ((uint8_t)tn_streq(v3, ((tn_str *)&s937)));
switch (t938) {
case INT64_C(1):
{
static const struct { int32_t len; char d[23]; } s939 = { 22, { 67,58,92,80,114,111,103,114,97,109,32,70,105,108,101,115,32,40,120,56,54,41,0 } };
t936 = ((tn_str *)&s939);
break;
}
default: {
t936 = v3;
break;
}
}
static const struct { int32_t len; char d[46]; } s940 = { 45, { 77,105,99,114,111,115,111,102,116,32,86,105,115,117,97,108,32,83,116,117,100,105,111,47,73,110,115,116,97,108,108,101,114,47,118,115,119,104,101,114,101,46,101,120,101,0 } };
tn_str * t941 = f__in(v1, t936, ((tn_str *)&s940));
v4 = t941;
uint8_t t942 = v1->f5;
uint8_t t943 = (!t942);
if (!t943) {
uint8_t t944 = f__is_file(v4);
t943 = (!t944);
}
if (t943) {
return v2;
}
static const struct { int32_t len; char d[8]; } s945 = { 7, { 45,108,97,116,101,115,116,0 } };
static const struct { int32_t len; char d[10]; } s946 = { 9, { 45,112,114,111,100,117,99,116,115,0 } };
static const struct { int32_t len; char d[2]; } s947 = { 1, { 42,0 } };
static const struct { int32_t len; char d[10]; } s948 = { 9, { 45,114,101,113,117,105,114,101,115,0 } };
static const struct { int32_t len; char d[50]; } s949 = { 49, { 77,105,99,114,111,115,111,102,116,46,86,105,115,117,97,108,83,116,117,100,105,111,46,67,111,109,112,111,110,101,110,116,46,86,67,46,84,111,111,108,115,46,120,56,54,46,120,54,52,0 } };
static const struct { int32_t len; char d[10]; } s950 = { 9, { 45,112,114,111,112,101,114,116,121,0 } };
static const struct { int32_t len; char d[17]; } s951 = { 16, { 105,110,115,116,97,108,108,97,116,105,111,110,80,97,116,104,0 } };
tn_arr * t952 = tn_arr_new(7, 8, 33554968);
((tn_str * *)t952->p)[0] = ((tn_str *)&s945);
((tn_str * *)t952->p)[1] = ((tn_str *)&s946);
((tn_str * *)t952->p)[2] = ((tn_str *)&s947);
((tn_str * *)t952->p)[3] = ((tn_str *)&s948);
((tn_str * *)t952->p)[4] = ((tn_str *)&s949);
((tn_str * *)t952->p)[5] = ((tn_str *)&s950);
((tn_str * *)t952->p)[6] = ((tn_str *)&s951);
tn_str * t953 = f__says(v4, t952);
v5 = t953;
uint8_t t954 = f__there(v5);
if ((!t954)) {
return v2;
}
static const struct { int32_t len; char d[1]; } s955 = { 0, { 0 } };
v2->f7 = ((tn_str *)&s955);
static const struct { int32_t len; char d[8]; } s956 = { 7, { 45,108,97,116,101,115,116,0 } };
static const struct { int32_t len; char d[10]; } s957 = { 9, { 45,112,114,111,100,117,99,116,115,0 } };
static const struct { int32_t len; char d[2]; } s958 = { 1, { 42,0 } };
static const struct { int32_t len; char d[10]; } s959 = { 9, { 45,112,114,111,112,101,114,116,121,0 } };
static const struct { int32_t len; char d[30]; } s960 = { 29, { 99,97,116,97,108,111,103,95,112,114,111,100,117,99,116,68,105,115,112,108,97,121,86,101,114,115,105,111,110,0 } };
tn_arr * t961 = tn_arr_new(5, 8, 33554971);
((tn_str * *)t961->p)[0] = ((tn_str *)&s956);
((tn_str * *)t961->p)[1] = ((tn_str *)&s957);
((tn_str * *)t961->p)[2] = ((tn_str *)&s958);
((tn_str * *)t961->p)[3] = ((tn_str *)&s959);
((tn_str * *)t961->p)[4] = ((tn_str *)&s960);
tn_str * t962 = f__says(v4, t961);
f__found(v2, v5, t962);
static const struct { int32_t len; char d[45]; } s963 = { 44, { 67,111,109,109,111,110,55,47,73,68,69,47,67,111,109,109,111,110,69,120,116,101,110,115,105,111,110,115,47,77,105,99,114,111,115,111,102,116,47,67,77,97,107,101,0 } };
tn_str * t964 = f__in(v1, v5, ((tn_str *)&s963));
v6 = t964;
tn_arr * t965 = v0->f5;
static const struct { int32_t len; char d[10]; } s966 = { 9, { 67,77,97,107,101,47,98,105,110,0 } };
tn_str * t967 = f__in(v1, v6, ((tn_str *)&s966));
tn_str * t968 = tn_keep_ks(t967, ks);
if (__builtin_expect(t965->len == t965->cap, 0)) tn_grow_in(t965, 8, ks);
((tn_str * *)t965->p)[t965->len++] = t968;
tn_arr * t969 = v0->f5;
static const struct { int32_t len; char d[6]; } s970 = { 5, { 78,105,110,106,97,0 } };
tn_str * t971 = f__in(v1, v6, ((tn_str *)&s970));
tn_str * t972 = tn_keep_ks(t971, ks);
if (__builtin_expect(t969->len == t969->cap, 0)) tn_grow_in(t969, 8, ks);
((tn_str * *)t969->p)[t969->len++] = t972;
return v2;
}
static S_1_Need * f__compiler(S_1_Status * v0, S_1_Machine * v1) {
S_1_Need * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[4]; } s973 = { 3, { 99,120,120,0 } };
static const struct { int32_t len; char d[41]; } s974 = { 40, { -48,-102,-48,-66,-48,-68,-48,-65,-48,-72,-48,-69,-47,-113,-47,-126,-48,-66,-47,-128,32,67,43,43,32,40,103,43,43,32,47,32,99,108,97,110,103,43,43,41,0 } };
S_1_Need * t975 = f__need(((tn_str *)&s973), ((tn_str *)&s974));
v2 = t975;
static const struct { int32_t len; char d[130]; } s976 = { 129, { 115,117,100,111,32,97,112,116,32,105,110,115,116,97,108,108,32,98,117,105,108,100,45,101,115,115,101,110,116,105,97,108,32,108,105,98,120,49,49,45,100,101,118,32,108,105,98,103,108,45,100,101,118,32,108,105,98,97,115,111,117,110,100,50,45,100,101,118,32,40,-48,-72,-48,-69,-48,-72,32,-48,-80,-48,-67,-48,-80,-48,-69,-48,-66,-48,-77,32,-48,-78,32,-48,-78,-48,-80,-47,-120,-48,-75,-48,-68,32,-48,-76,-48,-72,-47,-127,-47,-126,-47,-128,-48,-72,-48,-79,-47,-125,-47,-126,-48,-72,-48,-78,-48,-75,41,0 } };
v2->f10 = ((tn_str *)&s976);
static const struct { int32_t len; char d[4]; } s977 = { 3, { 99,43,43,0 } };
static const struct { int32_t len; char d[4]; } s978 = { 3, { 103,43,43,0 } };
static const struct { int32_t len; char d[8]; } s979 = { 7, { 99,108,97,110,103,43,43,0 } };
tn_arr * t980 = tn_arr_new(3, 8, 33554982);
((tn_str * *)t980->p)[0] = ((tn_str *)&s977);
((tn_str * *)t980->p)[1] = ((tn_str *)&s978);
((tn_str * *)t980->p)[2] = ((tn_str *)&s979);
tn_str * t981 = f__first_program(v1, t980);
static const struct { int32_t len; char d[18]; } s982 = { 17, { -48,-67,-48,-75,32,-48,-67,-48,-80,-48,-71,-48,-76,-48,-75,-48,-67,0 } };
tn_ks = ks; tn_ksd = 0;
S_1_Need * t983 = f__by_name(v0, v1, v2, t981, ((tn_str *)&s982));
return t983;
}
static tn_str * f__first_program(S_1_Machine * v0, tn_arr * v1) {
tn_str * v2;
tn_str * v3;
tn_arr * t984 = v1;
int32_t t985 = t984->len;
char *m986 = tn_mark();
for (int64_t it984 = 0; it984 < t985; it984++) { tn_release(m986);
v2 = ((tn_str * *)t984->p)[it984];
tn_str * t988 = f_program(v0, v2);
v3 = t988;
static const struct { int32_t len; char d[1]; } s989 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s989)))) {
return v3;
}
}
tn_release(m986);

static const struct { int32_t len; char d[1]; } s990 = { 0, { 0 } };
return ((tn_str *)&s990);
}
static S_1_Need * f__mingw(S_1_Status * v0, S_1_Machine * v1) {
S_1_Need * v2;
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[6]; } s991 = { 5, { 109,105,110,103,119,0 } };
static const struct { int32_t len; char d[59]; } s992 = { 58, { 77,105,110,71,87,45,119,54,52,32,40,-48,-70,-47,-128,-48,-66,-47,-127,-47,-127,45,-48,-70,-48,-66,-48,-68,-48,-65,-48,-72,-48,-69,-47,-113,-47,-126,-48,-66,-47,-128,32,-48,-76,-48,-69,-47,-113,32,87,105,110,100,111,119,115,41,0 } };
S_1_Need * t993 = f__need(((tn_str *)&s991), ((tn_str *)&s992));
v2 = t993;
v2->f2 = 0;
tn_str * t994;
tn_str * t995 = v1->f0;
static const struct { int32_t len; char d[6]; } s996 = { 5, { 109,97,99,111,115,0 } };
uint8_t t997 = ((uint8_t)tn_streq(t995, ((tn_str *)&s996)));
switch (t997) {
case INT64_C(1):
{
static const struct { int32_t len; char d[23]; } s998 = { 22, { 98,114,101,119,32,105,110,115,116,97,108,108,32,109,105,110,103,119,45,119,54,52,0 } };
t994 = ((tn_str *)&s998);
break;
}
default: {
static const struct { int32_t len; char d[27]; } s999 = { 26, { 115,117,100,111,32,97,112,116,32,105,110,115,116,97,108,108,32,109,105,110,103,119,45,119,54,52,0 } };
t994 = ((tn_str *)&s999);
break;
}
}
v2->f10 = t994;
static const struct { int32_t len; char d[23]; } s1000 = { 22, { 120,56,54,95,54,52,45,119,54,52,45,109,105,110,103,119,51,50,45,103,43,43,0 } };
static const struct { int32_t len; char d[27]; } s1001 = { 26, { 120,56,54,95,54,52,45,119,54,52,45,109,105,110,103,119,51,50,45,99,108,97,110,103,43,43,0 } };
tn_arr * t1002 = tn_arr_new(2, 8, 33554997);
((tn_str * *)t1002->p)[0] = ((tn_str *)&s1000);
((tn_str * *)t1002->p)[1] = ((tn_str *)&s1001);
tn_str * t1003 = f__first_program(v1, t1002);
v3 = t1003;
static const struct { int32_t len; char d[1]; } s1004 = { 0, { 0 } };
if (((uint8_t)tn_streq(v3, ((tn_str *)&s1004)))) {
static const struct { int32_t len; char d[77]; } s1005 = { 76, { -48,-67,-48,-75,32,-48,-67,-48,-80,-48,-71,-48,-76,-48,-75,-48,-67,32,-30,-128,-108,32,-48,-79,-47,-125,-48,-76,-47,-125,-47,-126,32,-47,-126,-48,-66,-48,-69,-47,-116,-48,-70,-48,-66,32,-48,-72,-47,-127,-47,-123,-48,-66,-48,-76,-48,-67,-48,-72,-48,-70,-48,-72,32,43,32,98,117,105,108,100,46,98,97,116,0 } };
v2->f7 = ((tn_str *)&s1005);
} else {
static const struct { int32_t len; char d[1]; } s1006 = { 0, { 0 } };
f__found(v2, v3, ((tn_str *)&s1006));
tn_arr * t1007 = v0->f5;
tn_str * t1008 = f__folder(v1, v3);
tn_str * t1009 = tn_keep_ks(t1008, ks);
if (__builtin_expect(t1007->len == t1007->cap, 0)) tn_grow_in(t1007, 8, ks);
((tn_str * *)t1007->p)[t1007->len++] = t1009;
}
return v2;
}
static S_1_Status * f__not_here(S_1_Status * v0, tn_str * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v0->f2 = 0;
tn_str * t1010 = tn_keep_ks(v1, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f3), D); }
v0->f3 = t1010;
return v0;
}
static S_1_Status * f_check(tn_str * v0, S_1_Machine * v1) {
S_1_Status * v2;
uint8_t v3;
S_1_Need * v4;
S_1_Need * v5;
S_1_Need * v6;
S_1_Need * v7;
S_1_Need * v8;
S_1_Need * v9;
tn_arr * v10;
tn_str * v11;
tn_str * t1011 = v1->f0;
static const struct { int32_t len; char d[1]; } s1012 = { 0, { 0 } };
tn_arr * t1013 = tn_arr_new(0, 8, 33555014);
tn_arr * t1014 = tn_arr_new(0, 8, 33555014);
tn_arr * t1015 = tn_arr_new(0, 8, 33555014);
tn_arr * t1016 = tn_arr_new(0, 8, 33555014);
S_1_Status * t1017 = tn_alloc(sizeof(S_1_Status));
t1017->f0 = v0;
t1017->f1 = t1011;
t1017->f2 = 1;
t1017->f3 = ((tn_str *)&s1012);
t1017->f4 = t1013;
t1017->f5 = t1014;
t1017->f6 = t1015;
t1017->f7 = t1016;
v2 = t1017;
tn_str * t1018 = v1->f0;
static const struct { int32_t len; char d[6]; } s1019 = { 5, { 109,97,99,111,115,0 } };
v3 = ((uint8_t)tn_streq(t1018, ((tn_str *)&s1019)));
tn_str * t1020 = v0;
static const struct { int32_t len; char d[4]; } s1021 = { 3, { 119,101,98,0 } };
static const struct { int32_t len; char d[8]; } s1022 = { 7, { 97,110,100,114,111,105,100,0 } };
static const struct { int32_t len; char d[6]; } s1023 = { 5, { 109,97,99,111,115,0 } };
static const struct { int32_t len; char d[4]; } s1024 = { 3, { 105,111,115,0 } };
static const struct { int32_t len; char d[8]; } s1025 = { 7, { 119,105,110,100,111,119,115,0 } };
static const struct { int32_t len; char d[6]; } s1026 = { 5, { 108,105,110,117,120,0 } };
if (tn_streq(t1020, ((tn_str *)&s1021))) {
tn_arr * t1027 = v2->f4;
S_1_Need * t1028 = f__cmake(v2, v1);
if (__builtin_expect(t1027->len == t1027->cap, 0)) tn_grow(t1027, 8);
((S_1_Need * *)t1027->p)[t1027->len++] = t1028;
S_1_Need * t1029 = f__python(v2, v1);
v4 = t1029;
S_1_Need * t1030 = f__emsdk(v2, v1);
v5 = t1030;
uint8_t t1031 = v5->f3;
uint8_t t1032 = t1031;
if (t1032) {
static const struct { int32_t len; char d[13]; } s1033 = { 12, { 69,77,83,68,75,95,80,89,84,72,79,78,0 } };
uint8_t t1034 = f_has_value(v2, ((tn_str *)&s1033));
t1032 = t1034;
}
if (t1032) {
v4->f2 = 0;
}
S_1_Need * t1035 = f__ninja(v2, v1);
tn_arr * t1036 = tn_arr_new(3, 8, 33555022);
((S_1_Need * *)t1036->p)[0] = v4;
((S_1_Need * *)t1036->p)[1] = v5;
((S_1_Need * *)t1036->p)[2] = t1035;
tn_arr * t1037 = t1036;
for (int64_t it1037 = 0; it1037 < t1037->len; it1037++) { 
v6 = ((S_1_Need * *)t1037->p)[it1037];
tn_arr * t1039 = v2->f4;
if (__builtin_expect(t1039->len == t1039->cap, 0)) tn_grow(t1039, 8);
((S_1_Need * *)t1039->p)[t1039->len++] = v6;
}


} else
if (tn_streq(t1020, ((tn_str *)&s1022))) {
tn_arr * t1040 = v2->f4;
S_1_Need * t1041 = f__jdk(v2, v1);
if (__builtin_expect(t1040->len == t1040->cap, 0)) tn_grow(t1040, 8);
((S_1_Need * *)t1040->p)[t1040->len++] = t1041;
f__android(v2, v1);
} else
if (tn_streq(t1020, ((tn_str *)&s1023)) || tn_streq(t1020, ((tn_str *)&s1024))) {
if ((!v3)) {
tn_str * t1042;
static const struct { int32_t len; char d[4]; } s1043 = { 3, { 105,111,115,0 } };
uint8_t t1044 = ((uint8_t)tn_streq(v0, ((tn_str *)&s1043)));
switch (t1044) {
case INT64_C(1):
{
static const struct { int32_t len; char d[60]; } s1045 = { 59, { -48,-65,-47,-128,-48,-66,-48,-75,-48,-70,-47,-126,32,105,79,83,32,-47,-127,-48,-66,-48,-79,-48,-72,-47,-128,-48,-80,-48,-75,-47,-126,-47,-127,-47,-113,32,-47,-126,-48,-66,-48,-69,-47,-116,-48,-70,-48,-66,32,-48,-67,-48,-80,32,77,97,99,0 } };
t1042 = ((tn_str *)&s1045);
break;
}
default: {
static const struct { int32_t len; char d[49]; } s1046 = { 48, { 109,97,99,79,83,32,-47,-127,-48,-66,-48,-79,-48,-72,-47,-128,-48,-80,-48,-75,-47,-126,-47,-127,-47,-113,32,-47,-126,-48,-66,-48,-69,-47,-116,-48,-70,-48,-66,32,-48,-67,-48,-80,32,77,97,99,0 } };
t1042 = ((tn_str *)&s1046);
break;
}
}
S_1_Status * t1047 = f__not_here(v2, t1042);
return t1047;
}
S_1_Need * t1048;
static const struct { int32_t len; char d[4]; } s1049 = { 3, { 105,111,115,0 } };
uint8_t t1050 = ((uint8_t)tn_streq(v0, ((tn_str *)&s1049)));
switch (t1050) {
case INT64_C(1):
{
S_1_Need * t1051 = f__xcode(v1);
t1048 = t1051;
break;
}
default: {
S_1_Need * t1052 = f__command_line_tools(v1);
t1048 = t1052;
break;
}
}
S_1_Need * t1053 = f__cmake(v2, v1);
S_1_Need * t1054 = f__ninja(v2, v1);
tn_arr * t1055 = tn_arr_new(3, 8, 33555030);
((S_1_Need * *)t1055->p)[0] = t1048;
((S_1_Need * *)t1055->p)[1] = t1053;
((S_1_Need * *)t1055->p)[2] = t1054;
tn_arr * t1056 = t1055;
for (int64_t it1056 = 0; it1056 < t1056->len; it1056++) { 
v7 = ((S_1_Need * *)t1056->p)[it1056];
tn_arr * t1058 = v2->f4;
if (__builtin_expect(t1058->len == t1058->cap, 0)) tn_grow(t1058, 8);
((S_1_Need * *)t1058->p)[t1058->len++] = v7;
}


} else
if (tn_streq(t1020, ((tn_str *)&s1025))) {
S_1_Need * t1059;
uint8_t t1060 = f__windows(v1);
uint8_t t1061 = t1060;
switch (t1061) {
case INT64_C(1):
{
S_1_Need * t1062 = f__visual_studio(v2, v1);
t1059 = t1062;
break;
}
default: {
S_1_Need * t1063 = f__mingw(v2, v1);
t1059 = t1063;
break;
}
}
v8 = t1059;
tn_arr * t1064 = v2->f4;
if (__builtin_expect(t1064->len == t1064->cap, 0)) tn_grow(t1064, 8);
((S_1_Need * *)t1064->p)[t1064->len++] = v8;
uint8_t t1065 = f__windows(v1);
uint8_t t1066 = t1065;
if (!t1066) {
uint8_t t1067 = v8->f3;
t1066 = t1067;
}
if (t1066) {
tn_arr * t1068 = v2->f4;
S_1_Need * t1069 = f__cmake(v2, v1);
if (__builtin_expect(t1068->len == t1068->cap, 0)) tn_grow(t1068, 8);
((S_1_Need * *)t1068->p)[t1068->len++] = t1069;
}
} else
if (tn_streq(t1020, ((tn_str *)&s1026))) {
tn_str * t1070 = v1->f0;
static const struct { int32_t len; char d[6]; } s1071 = { 5, { 108,105,110,117,120,0 } };
if (((uint8_t)!tn_streq(t1070, ((tn_str *)&s1071)))) {
static const struct { int32_t len; char d[51]; } s1072 = { 50, { 76,105,110,117,120,32,-47,-127,-48,-66,-48,-79,-48,-72,-47,-128,-48,-80,-48,-75,-47,-126,-47,-127,-47,-113,32,-47,-126,-48,-66,-48,-69,-47,-116,-48,-70,-48,-66,32,-48,-67,-48,-80,32,76,105,110,117,120,0 } };
S_1_Status * t1073 = f__not_here(v2, ((tn_str *)&s1072));
return t1073;
}
S_1_Need * t1074 = f__compiler(v2, v1);
S_1_Need * t1075 = f__cmake(v2, v1);
S_1_Need * t1076 = f__ninja(v2, v1);
tn_arr * t1077 = tn_arr_new(3, 8, 33555039);
((S_1_Need * *)t1077->p)[0] = t1074;
((S_1_Need * *)t1077->p)[1] = t1075;
((S_1_Need * *)t1077->p)[2] = t1076;
tn_arr * t1078 = t1077;
for (int64_t it1078 = 0; it1078 < t1078->len; it1078++) { 
v9 = ((S_1_Need * *)t1078->p)[it1078];
tn_arr * t1080 = v2->f4;
if (__builtin_expect(t1080->len == t1080->cap, 0)) tn_grow(t1080, 8);
((S_1_Need * *)t1080->p)[t1080->len++] = v9;
}


} else
if (1) {
static const struct { int32_t len; char d[44]; } s1081 = { 43, { -48,-67,-48,-75,-48,-72,-48,-73,-48,-78,-48,-75,-47,-127,-47,-126,-48,-67,-48,-80,-47,-113,32,-48,-65,-48,-69,-48,-80,-47,-126,-47,-124,-48,-66,-47,-128,-48,-68,-48,-80,58,32,0 } };
tn_str * t1082 = tn_concat(((tn_str *)&s1081), v0);
S_1_Status * t1083 = f__not_here(v2, t1082);
return t1083;
} else
__builtin_unreachable();
tn_arr * t1084 = tn_arr_new(0, 8, 33555043);
v10 = t1084;
tn_arr * t1085 = v2->f5;
tn_arr * t1086 = t1085;
for (int64_t it1086 = 0; it1086 < t1086->len; it1086++) { 
v11 = ((tn_str * *)t1086->p)[it1086];
uint8_t t1088 = tn_index_str(v10, (int64_t)v11) >= 0;
if ((!t1088)) {
if (__builtin_expect(v10->len == v10->cap, 0)) tn_grow(v10, 8);
((tn_str * *)v10->p)[v10->len++] = v11;
}
}


v2->f5 = v10;
return v2;
}
static uint8_t f_has_value(S_1_Status * v0, tn_str * v1) {
tn_arr * t1089 = v0->f6;
uint8_t t1090 = tn_index_str(t1089, (int64_t)v1) >= 0;
return t1090;
}
static tn_arr * f_missing(S_1_Status * v0) {
S_1_Need * v1;
S_1_Need * v2;
tn_arr * t1092 = v0->f4;
tn_arr *x1091 = t1092;
int64_t n1091 = x1091->len;
S_1_Need * *p1091 = x1091->p;
tn_arr *t1091 = tn_arr_new(n1091, 8, 33555055);
tn_str * *o1091 = t1091->p;
struct c1091 c1091 = { p1091, o1091 };
if (tn_par(w1091, &c1091, sizeof c1091, n1091, 11, 0)) {
t1091->len = tn_par_pack(o1091, 8);
} else {
int64_t k1091 = 0;
for (int64_t i1091 = 0; i1091 < n1091; i1091++) {
v1 = p1091[i1091];
uint8_t t1097 = v1->f2;
uint8_t t1098 = t1097;
if (t1098) {
uint8_t t1099 = v1->f3;
t1098 = (!t1099);
}
if (t1098) {
v2 = v1;
tn_str * t1100 = v2->f0;
o1091[k1091++] = t1100;
}}
t1091->len = k1091;
}
return t1091;
}
static tn_str * f_table(S_1_Status * v0) {
tn_arr * v1;
tn_str * v2;
S_1_Need * v3;
int own2 = 0;
tn_arr * t1101 = f_missing(v0);
v1 = t1101;
static const struct { int32_t len; char d[31]; } s1102 = { 30, { -48,-104,-48,-67,-47,-127,-47,-126,-47,-128,-47,-125,-48,-68,-48,-75,-48,-67,-47,-126,-47,-117,32,-48,-76,-48,-69,-47,-113,32,0 } };
tn_str * t1103 = v0->f0;
static const struct { int32_t len; char d[12]; } s1104 = { 11, { 32,40,-47,-123,-48,-66,-47,-127,-47,-126,32,0 } };
tn_str * t1105 = v0->f1;
static const struct { int32_t len; char d[4]; } s1106 = { 3, { 41,58,32,0 } };
tn_str * t1107 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1102), t1103, ((tn_str *)&s1104), t1105, ((tn_str *)&s1106) }, 5);
v2 = t1107;
own2 = 0;
uint8_t t1108 = v0->f2;
if ((!t1108)) {
tn_str * t1109 = v0->f3;
static const struct { int32_t len; char d[2]; } s1110 = { 1, { 10,0 } };
v2 = tn_append(v2, own2, t1109); own2 = 1;
v2 = tn_append(v2, own2, ((tn_str *)&s1110)); own2 = 1;
} else {
tn_str * t1111;
int32_t t1112 = v1->len;
uint8_t t1113 = (t1112 == 0);
switch (t1113) {
case INT64_C(1):
{
static const struct { int32_t len; char d[21]; } s1114 = { 20, { -48,-78,-47,-127,-47,-111,32,-48,-77,-48,-66,-47,-126,-48,-66,-48,-78,-48,-66,10,0 } };
t1111 = ((tn_str *)&s1114);
break;
}
default: {
static const struct { int32_t len; char d[22]; } s1115 = { 21, { -48,-67,-48,-75,32,-47,-123,-48,-78,-48,-80,-47,-126,-48,-80,-48,-75,-47,-126,58,32,0 } };
static const struct { int32_t len; char d[2]; } s1116 = { 1, { 32,0 } };
tn_str * t1117 = tn_join(v1, ((tn_str *)&s1116));
static const struct { int32_t len; char d[2]; } s1118 = { 1, { 10,0 } };
tn_str * t1119 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1115), t1117, ((tn_str *)&s1118) }, 3);
t1111 = t1119;
break;
}
}
v2 = tn_append(v2, own2, t1111); own2 = 1;
}
tn_arr * t1120 = v0->f4;
tn_arr * t1121 = t1120;
int32_t t1122 = t1121->len;
tn_side sv0; tn_side_enter(&sv0);
char *m1123 = tn_mark();
for (int64_t it1121 = 0; it1121 < t1122; it1121++) { tn_release(m1123);
v3 = ((S_1_Need * *)t1121->p)[it1121];
tn_str * t1125;
uint8_t t1126 = v3->f3;
uint8_t t1127 = t1126;
switch (t1127) {
case INT64_C(1):
{
static const struct { int32_t len; char d[14]; } s1128 = { 13, { 32,32,91,-48,-75,-47,-127,-47,-126,-47,-116,93,32,0 } };
t1125 = ((tn_str *)&s1128);
break;
}
default: {
tn_str * t1129;
uint8_t t1130 = v3->f2;
uint8_t t1131 = t1130;
switch (t1131) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s1132 = { 12, { 32,32,91,-48,-99,-48,-107,-48,-94,93,32,32,0 } };
t1129 = ((tn_str *)&s1132);
break;
}
default: {
static const struct { int32_t len; char d[12]; } s1133 = { 11, { 32,32,91,-30,-128,-108,93,32,32,32,32,0 } };
t1129 = ((tn_str *)&s1133);
break;
}
}
t1125 = t1129;
break;
}
}
tn_str * t1134 = v3->f1;
tn_str * t1135;
uint8_t t1136 = v3->f2;
uint8_t t1137 = t1136;
switch (t1137) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s1138 = { 0, { 0 } };
t1135 = ((tn_str *)&s1138);
break;
}
default: {
static const struct { int32_t len; char d[30]; } s1139 = { 29, { 32,40,-48,-67,-48,-75,-48,-66,-48,-79,-47,-113,-48,-73,-48,-80,-47,-126,-48,-75,-48,-69,-47,-116,-48,-67,-48,-66,41,0 } };
t1135 = ((tn_str *)&s1139);
break;
}
}
v2 = tn_append_in(v2, own2, t1125, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t1134, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t1135, &sv0); own2 = 1;
uint8_t t1140 = v3->f3;
if (t1140) {
tn_str * t1141;
tn_str * t1142 = v3->f6;
static const struct { int32_t len; char d[1]; } s1143 = { 0, { 0 } };
uint8_t t1144 = ((uint8_t)tn_streq(t1142, ((tn_str *)&s1143)));
switch (t1144) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s1145 = { 0, { 0 } };
t1141 = ((tn_str *)&s1145);
break;
}
default: {
static const struct { int32_t len; char d[3]; } s1146 = { 2, { 32,32,0 } };
tn_str * t1147 = v3->f6;
tn_str * t1148 = tn_concat(((tn_str *)&s1146), t1147);
t1141 = t1148;
break;
}
}
static const struct { int32_t len; char d[3]; } s1149 = { 2, { 32,32,0 } };
tn_str * t1150 = v3->f5;
v2 = tn_append_in(v2, own2, t1141, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s1149), &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t1150, &sv0); own2 = 1;
} else {
tn_str * t1151 = v3->f7;
static const struct { int32_t len; char d[1]; } s1152 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t1151, ((tn_str *)&s1152)))) {
static const struct { int32_t len; char d[6]; } s1153 = { 5, { 32,-30,-128,-108,32,0 } };
tn_str * t1154 = v3->f7;
v2 = tn_append_in(v2, own2, ((tn_str *)&s1153), &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t1154, &sv0); own2 = 1;
}
uint8_t t1155 = v3->f4;
if (t1155) {
static const struct { int32_t len; char d[33]; } s1156 = { 32, { 10,32,32,32,32,32,32,32,32,32,32,32,-47,-125,-47,-127,-47,-126,-48,-80,-48,-67,-48,-66,-48,-78,-48,-70,-48,-80,58,32,0 } };
tn_str * t1157 = v3->f8;
tn_str * t1158;
tn_str * t1159 = v3->f9;
static const struct { int32_t len; char d[1]; } s1160 = { 0, { 0 } };
uint8_t t1161 = ((uint8_t)tn_streq(t1159, ((tn_str *)&s1160)));
switch (t1161) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s1162 = { 0, { 0 } };
t1158 = ((tn_str *)&s1162);
break;
}
default: {
static const struct { int32_t len; char d[3]; } s1163 = { 2, { 32,40,0 } };
tn_str * t1164 = v3->f9;
static const struct { int32_t len; char d[2]; } s1165 = { 1, { 41,0 } };
tn_str * t1166 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1163), t1164, ((tn_str *)&s1165) }, 3);
t1158 = t1166;
break;
}
}
v2 = tn_append_in(v2, own2, ((tn_str *)&s1156), &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t1157, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t1158, &sv0); own2 = 1;
} else {
tn_str * t1167 = v3->f10;
static const struct { int32_t len; char d[1]; } s1168 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t1167, ((tn_str *)&s1168)))) {
static const struct { int32_t len; char d[29]; } s1169 = { 28, { 10,32,32,32,32,32,32,32,32,32,32,32,-48,-78,-47,-128,-47,-125,-47,-121,-48,-67,-47,-125,-47,-114,58,32,0 } };
tn_str * t1170 = v3->f10;
v2 = tn_append_in(v2, own2, ((tn_str *)&s1169), &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t1170, &sv0); own2 = 1;
}
}
}
static const struct { int32_t len; char d[2]; } s1171 = { 1, { 10,0 } };
v2 = tn_append_in(v2, own2, ((tn_str *)&s1171), &sv0); own2 = 1;
}
tn_release(m1123);
tn_side_exit(&sv0);
own2 = 0;
return v2;
}
static S_3_Node * f__truth(uint8_t v0) {
tn_str * t1172;
uint8_t t1173 = v0;
switch (t1173) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s1174 = { 4, { 116,114,117,101,0 } };
t1172 = ((tn_str *)&s1174);
break;
}
default: {
static const struct { int32_t len; char d[6]; } s1175 = { 5, { 102,97,108,115,101,0 } };
t1172 = ((tn_str *)&s1175);
break;
}
}
tn_arr * t1176 = tn_arr_new(0, 8, 33555082);
tn_arr * t1177 = tn_arr_new(0, 8, 33555082);
S_3_Node * t1178 = tn_alloc(sizeof(S_3_Node));
t1178->f0 = 1;
t1178->f1 = t1172;
t1178->f2 = t1176;
t1178->f3 = t1177;
return t1178;
}
static S_3_Node * f_document(S_1_Status * v0) {
tn_arr * v1;
S_3_Node * v2;
S_3_Node * v3;
tn_str * v4;
S_3_Node * v5;
S_1_Need * v6;
S_3_Node * v7;
tn_arr * v8;
tn_arr * v9;
int32_t v10;
tn_arr * t1179 = f_missing(v0);
v1 = t1179;
S_3_Node * t1180 = f_new_object();
v2 = t1180;
static const struct { int32_t len; char d[7]; } s1181 = { 6, { 116,97,114,103,101,116,0 } };
tn_str * t1182 = v0->f0;
S_3_Node * t1183 = f_text_of(t1182);
f_put(v2, ((tn_str *)&s1181), t1183);
static const struct { int32_t len; char d[5]; } s1184 = { 4, { 104,111,115,116,0 } };
tn_str * t1185 = v0->f1;
S_3_Node * t1186 = f_text_of(t1185);
f_put(v2, ((tn_str *)&s1184), t1186);
static const struct { int32_t len; char d[14]; } s1187 = { 13, { 104,111,115,116,83,117,112,112,111,114,116,101,100,0 } };
uint8_t t1188 = v0->f2;
S_3_Node * t1189 = f__truth(t1188);
f_put(v2, ((tn_str *)&s1187), t1189);
tn_str * t1190 = v0->f3;
static const struct { int32_t len; char d[1]; } s1191 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t1190, ((tn_str *)&s1191)))) {
static const struct { int32_t len; char d[9]; } s1192 = { 8, { 104,111,115,116,78,111,116,101,0 } };
tn_str * t1193 = v0->f3;
S_3_Node * t1194 = f_text_of(t1193);
f_put(v2, ((tn_str *)&s1192), t1194);
}
static const struct { int32_t len; char d[3]; } s1195 = { 2, { 111,107,0 } };
int32_t t1196 = v1->len;
S_3_Node * t1197 = f__truth((t1196 == 0));
f_put(v2, ((tn_str *)&s1195), t1197);
S_3_Node * t1198 = f_new_list();
v3 = t1198;
tn_arr * t1199 = v1;
tn_side sv0; tn_side_enter(&sv0);
char *m1200 = tn_mark();
for (int64_t it1199 = 0; it1199 < t1199->len; it1199++) { tn_release(m1200);
v4 = ((tn_str * *)t1199->p)[it1199];
tn_arr * t1202 = v3->f3;
S_3_Node * t1203 = f_text_of(v4);
static const int32_t D1204[] = { 0, 3, 28, 3, 0, 10, 8, 11, 16, 14, 1, 2, 8, 10, 2, 8, 1 };
S_3_Node * t1205 = tn_keep_made(t1203, &sv0, D1204);
if (__builtin_expect(t1202->len == t1202->cap, 0)) tn_grow_in(t1202, 8, &sv0);
((S_3_Node * *)t1202->p)[t1202->len++] = t1205;
}
tn_release(m1200);
tn_side_exit(&sv0);
static const struct { int32_t len; char d[8]; } s1206 = { 7, { 109,105,115,115,105,110,103,0 } };
f_put(v2, ((tn_str *)&s1206), v3);
S_3_Node * t1207 = f_new_list();
v5 = t1207;
tn_arr * t1208 = v0->f4;
tn_arr * t1209 = t1208;
for (int64_t it1209 = 0; it1209 < t1209->len; it1209++) { 
v6 = ((S_1_Need * *)t1209->p)[it1209];
S_3_Node * t1211 = f_new_object();
v7 = t1211;
static const struct { int32_t len; char d[3]; } s1212 = { 2, { 105,100,0 } };
tn_str * t1213 = v6->f0;
S_3_Node * t1214 = f_text_of(t1213);
f_put(v7, ((tn_str *)&s1212), t1214);
static const struct { int32_t len; char d[5]; } s1215 = { 4, { 110,97,109,101,0 } };
tn_str * t1216 = v6->f1;
S_3_Node * t1217 = f_text_of(t1216);
f_put(v7, ((tn_str *)&s1215), t1217);
static const struct { int32_t len; char d[9]; } s1218 = { 8, { 114,101,113,117,105,114,101,100,0 } };
uint8_t t1219 = v6->f2;
S_3_Node * t1220 = f__truth(t1219);
f_put(v7, ((tn_str *)&s1218), t1220);
static const struct { int32_t len; char d[6]; } s1221 = { 5, { 102,111,117,110,100,0 } };
uint8_t t1222 = v6->f3;
S_3_Node * t1223 = f__truth(t1222);
f_put(v7, ((tn_str *)&s1221), t1223);
static const struct { int32_t len; char d[12]; } s1224 = { 11, { 97,117,116,111,73,110,115,116,97,108,108,0 } };
uint8_t t1225 = v6->f4;
S_3_Node * t1226 = f__truth(t1225);
f_put(v7, ((tn_str *)&s1224), t1226);
static const struct { int32_t len; char d[5]; } s1227 = { 4, { 112,97,116,104,0 } };
static const struct { int32_t len; char d[8]; } s1228 = { 7, { 118,101,114,115,105,111,110,0 } };
static const struct { int32_t len; char d[7]; } s1229 = { 6, { 100,101,116,97,105,108,0 } };
static const struct { int32_t len; char d[8]; } s1230 = { 7, { 105,110,115,116,97,108,108,0 } };
static const struct { int32_t len; char d[5]; } s1231 = { 4, { 115,105,122,101,0 } };
static const struct { int32_t len; char d[7]; } s1232 = { 6, { 109,97,110,117,97,108,0 } };
tn_arr * t1233 = tn_arr_new(6, 8, 33555103);
((tn_str * *)t1233->p)[0] = ((tn_str *)&s1227);
((tn_str * *)t1233->p)[1] = ((tn_str *)&s1228);
((tn_str * *)t1233->p)[2] = ((tn_str *)&s1229);
((tn_str * *)t1233->p)[3] = ((tn_str *)&s1230);
((tn_str * *)t1233->p)[4] = ((tn_str *)&s1231);
((tn_str * *)t1233->p)[5] = ((tn_str *)&s1232);
v8 = t1233;
tn_str * t1234 = v6->f5;
tn_str * t1235 = v6->f6;
tn_str * t1236 = v6->f7;
tn_str * t1237 = v6->f8;
tn_str * t1238 = v6->f9;
tn_str * t1239 = v6->f10;
tn_arr * t1240 = tn_arr_new(6, 8, 33555104);
((tn_str * *)t1240->p)[0] = t1234;
((tn_str * *)t1240->p)[1] = t1235;
((tn_str * *)t1240->p)[2] = t1236;
((tn_str * *)t1240->p)[3] = t1237;
((tn_str * *)t1240->p)[4] = t1238;
((tn_str * *)t1240->p)[5] = t1239;
v9 = t1240;
int32_t t1241 = v8->len;
int32_t t1242 = t1241;
{
for (v10 = 0; v10 < t1242; v10++) { 
int64_t t1244 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1244 >= (uint64_t)v9->len, 0)) tn_panic(1, 33555106, t1244, v9->len);
tn_str * t1245 = ((tn_str * *)v9->p)[t1244];
static const struct { int32_t len; char d[1]; } s1246 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t1245, ((tn_str *)&s1246)))) {
int64_t t1247 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1247 >= (uint64_t)v8->len, 0)) tn_panic(1, 33555106, t1247, v8->len);
tn_str * t1248 = ((tn_str * *)v8->p)[t1247];
int64_t t1249 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1249 >= (uint64_t)v9->len, 0)) tn_panic(1, 33555106, t1249, v9->len);
tn_str * t1250 = ((tn_str * *)v9->p)[t1249];
S_3_Node * t1251 = f_text_of(t1250);
f_put(v7, t1248, t1251);
}
}

}

tn_arr * t1252 = v5->f3;
if (__builtin_expect(t1252->len == t1252->cap, 0)) tn_grow(t1252, 8);
((S_3_Node * *)t1252->p)[t1252->len++] = v7;
}


static const struct { int32_t len; char d[13]; } s1253 = { 12, { 114,101,113,117,105,114,101,109,101,110,116,115,0 } };
f_put(v2, ((tn_str *)&s1253), v5);
return v2;
}
static tn_arr * f_listed(S_1_Status * v0) {
tn_arr * v1;
S_1_Need * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
int32_t v6;
S_3_Node * t1254 = f_document(v0);
tn_str * t1255 = f_write_game_data(t1254);
tn_str * t1256 = f_table(v0);
tn_str * t1257;
uint8_t t1258 = v0->f2;
uint8_t t1259 = t1258;
switch (t1259) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s1260 = { 1, { 49,0 } };
t1257 = ((tn_str *)&s1260);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s1261 = { 0, { 0 } };
t1257 = ((tn_str *)&s1261);
break;
}
}
tn_str * t1262 = v0->f3;
tn_arr * t1263 = v0->f4;
int32_t t1264 = t1263->len;
tn_str * t1265 = tn_str_int(t1264);
tn_arr * t1266 = v0->f5;
int32_t t1267 = t1266->len;
tn_str * t1268 = tn_str_int(t1267);
tn_arr * t1269 = tn_arr_new(6, 8, 33555117);
((tn_str * *)t1269->p)[0] = t1255;
((tn_str * *)t1269->p)[1] = t1256;
((tn_str * *)t1269->p)[2] = t1257;
((tn_str * *)t1269->p)[3] = t1262;
((tn_str * *)t1269->p)[4] = t1265;
((tn_str * *)t1269->p)[5] = t1268;
v1 = t1269;
tn_arr * t1270 = v0->f4;
tn_arr * t1271 = t1270;
tn_side sv0; tn_side_enter(&sv0);
char *m1272 = tn_mark();
for (int64_t it1271 = 0; it1271 < t1271->len; it1271++) { tn_release(m1272);
v2 = ((S_1_Need * *)t1271->p)[it1271];
tn_str * t1274;
uint8_t t1275 = v2->f2;
uint8_t t1276 = t1275;
switch (t1276) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s1277 = { 1, { 114,0 } };
t1274 = ((tn_str *)&s1277);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s1278 = { 0, { 0 } };
t1274 = ((tn_str *)&s1278);
break;
}
}
tn_str * t1279;
uint8_t t1280 = v2->f3;
uint8_t t1281 = t1280;
switch (t1281) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s1282 = { 1, { 102,0 } };
t1279 = ((tn_str *)&s1282);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s1283 = { 0, { 0 } };
t1279 = ((tn_str *)&s1283);
break;
}
}
tn_str * t1284;
uint8_t t1285 = v2->f4;
uint8_t t1286 = t1285;
switch (t1286) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s1287 = { 1, { 97,0 } };
t1284 = ((tn_str *)&s1287);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s1288 = { 0, { 0 } };
t1284 = ((tn_str *)&s1288);
break;
}
}
tn_str * t1289 = tn_concat_n((tn_str *[]){ t1274, t1279, t1284 }, 3);
v3 = t1289;
tn_str * t1290 = v2->f0;
tn_str * t1291 = v2->f1;
tn_str * t1292 = v2->f5;
tn_str * t1293 = v2->f6;
tn_str * t1294 = v2->f7;
tn_str * t1295 = v2->f8;
tn_str * t1296 = v2->f9;
tn_str * t1297 = v2->f10;
tn_arr * t1298 = tn_arr_new(9, 8, 33555120);
((tn_str * *)t1298->p)[0] = t1290;
((tn_str * *)t1298->p)[1] = t1291;
((tn_str * *)t1298->p)[2] = v3;
((tn_str * *)t1298->p)[3] = t1292;
((tn_str * *)t1298->p)[4] = t1293;
((tn_str * *)t1298->p)[5] = t1294;
((tn_str * *)t1298->p)[6] = t1295;
((tn_str * *)t1298->p)[7] = t1296;
((tn_str * *)t1298->p)[8] = t1297;
tn_arr * t1299 = t1298;
for (int64_t it1299 = 0; it1299 < t1299->len; it1299++) { 
v4 = ((tn_str * *)t1299->p)[it1299];
tn_str * t1301 = tn_keep_str(v4, &sv0);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
((tn_str * *)v1->p)[v1->len++] = t1301;
}


}
tn_release(m1272);
tn_side_exit(&sv0);
tn_arr * t1302 = v0->f5;
tn_arr * t1303 = t1302;
for (int64_t it1303 = 0; it1303 < t1303->len; it1303++) { 
v5 = ((tn_str * *)t1303->p)[it1303];
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((tn_str * *)v1->p)[v1->len++] = v5;
}


tn_arr * t1305 = v0->f6;
int32_t t1306 = t1305->len;
int32_t t1307 = t1306;
{
for (v6 = 0; v6 < t1307; v6++) { 
tn_arr * t1309 = v0->f6;
int64_t t1310 = (int64_t)v6;
if (__builtin_expect((uint64_t)t1310 >= (uint64_t)t1309->len, 0)) tn_panic(1, 33555124, t1310, t1309->len);
tn_str * t1311 = ((tn_str * *)t1309->p)[t1310];
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((tn_str * *)v1->p)[v1->len++] = t1311;
tn_arr * t1312 = v0->f7;
int64_t t1313 = (int64_t)v6;
if (__builtin_expect((uint64_t)t1313 >= (uint64_t)t1312->len, 0)) tn_panic(1, 33555125, t1313, t1312->len);
tn_str * t1314 = ((tn_str * *)t1312->p)[t1313];
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((tn_str * *)v1->p)[v1->len++] = t1314;
}

}

return v1;
}
static tn_enum * f_list_fs(tn_str * v0) {
int64_t v1;
tn_arr * v2;
int64_t t1315 = f_list_core(v0);
v1 = t1315;
if ((v1 < INT64_C(0))) {
static const struct { int32_t len; char d[5]; } s1316 = { 4, { 108,105,115,116,0 } };
tn_str * t1317 = f_why_core(((tn_str *)&s1316), v0);
tn_enum * t1318 = tn_alloc(sizeof(V0_1));
t1318->tag = 1;
((V0_1 *)t1318)->f0 = t1317;
return t1318;
}
if ((v1 == INT64_C(0))) {
tn_arr * t1319 = tn_arr_new(0, 8, 50331670);
v2 = t1319;
tn_enum * t1320 = tn_alloc(sizeof(V0_0));
t1320->tag = 0;
((V0_0 *)t1320)->f0 = v2;
return t1320;
}
tn_str * t1321 = f_text();
static const struct { int32_t len; char d[2]; } s1322 = { 1, { 47,0 } };
tn_arr * t1323 = tn_split(t1321, ((tn_str *)&s1322), 50331673);
tn_enum * t1324 = tn_alloc(sizeof(V0_0));
t1324->tag = 0;
((V0_0 *)t1324)->f0 = t1323;
return t1324;
}
static tn_enum * f_walk(tn_str * v0) {
void * v1;
tn_arr * v2;
tn_arr * v3;
int32_t v4;
void * t1325 = f_files_core(v0, 0);
v1 = t1325;
uint8_t t1326 = f_null(v1);
if (t1326) {
static const struct { int32_t len; char d[5]; } s1327 = { 4, { 108,105,115,116,0 } };
tn_str * t1328 = f_why_core(((tn_str *)&s1327), v0);
tn_enum * t1329 = tn_alloc(sizeof(V0_1));
t1329->tag = 1;
((V0_1 *)t1329)->f0 = t1328;
return t1329;
}
tn_arr * t1330 = tn_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 50331681);
v2 = t1330;
tn_arr * t1331 = tn_arr_new(0, 8, 50331682);
v3 = t1331;
int32_t t1332 = f_files_next_core(v1, v2);
v4 = t1332;
tn_side sv0; tn_side_enter(&sv0);
char *m1333 = tn_mark();
for (;;) { tn_release(m1333);
if (!(v4 > 0)) break;
tn_str * t1335 = f_file();
tn_str * t1336 = tn_keep_str(t1335, &sv0);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
((tn_str * *)v3->p)[v3->len++] = t1336;
int32_t t1337 = f_files_next_core(v1, v2);
v4 = t1337;
}
tn_release(m1333);
tn_side_exit(&sv0);
f_files_close(v1);
if ((v4 < 0)) {
static const struct { int32_t len; char d[5]; } s1338 = { 4, { 108,105,115,116,0 } };
tn_str * t1339 = f_why_core(((tn_str *)&s1338), v0);
tn_enum * t1340 = tn_alloc(sizeof(V0_1));
t1340->tag = 1;
((V0_1 *)t1340)->f0 = t1339;
return t1340;
}
tn_enum * t1341 = tn_alloc(sizeof(V0_0));
t1341->tag = 0;
((V0_0 *)t1341)->f0 = v3;
return t1341;
}
static tn_enum * f_walk_info(tn_str * v0) {
void * v1;
tn_arr * v2;
tn_arr * v3;
int32_t v4;
void * t1342 = f_files_core(v0, 1);
v1 = t1342;
uint8_t t1343 = f_null(v1);
if (t1343) {
static const struct { int32_t len; char d[5]; } s1344 = { 4, { 108,105,115,116,0 } };
tn_str * t1345 = f_why_core(((tn_str *)&s1344), v0);
tn_enum * t1346 = tn_alloc(sizeof(V1_1));
t1346->tag = 1;
((V1_1 *)t1346)->f0 = t1345;
return t1346;
}
tn_arr * t1347 = tn_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 50331705);
v2 = t1347;
tn_arr * t1348 = tn_arr_new(0, 8, 50331706);
v3 = t1348;
int32_t t1349 = f_files_next_core(v1, v2);
v4 = t1349;
tn_side sv0; tn_side_enter(&sv0);
char *m1350 = tn_mark();
for (;;) { tn_release(m1350);
if (!(v4 > 0)) break;
tn_str * t1352 = f_file();
S_2_Info t1353 = f_info_core(v2);
S_2_Found * t1354 = tn_alloc(sizeof(S_2_Found));
t1354->f0 = t1352;
t1354->f1 = t1353;
static const int32_t D1355[] = { 0, 3, 32, 1, 0, 6, 1 };
S_2_Found * t1356 = tn_keep_made(t1354, &sv0, D1355);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
((S_2_Found * *)v3->p)[v3->len++] = t1356;
int32_t t1357 = f_files_next_core(v1, v2);
v4 = t1357;
}
tn_release(m1350);
tn_side_exit(&sv0);
f_files_close(v1);
if ((v4 < 0)) {
static const struct { int32_t len; char d[5]; } s1358 = { 4, { 108,105,115,116,0 } };
tn_str * t1359 = f_why_core(((tn_str *)&s1358), v0);
tn_enum * t1360 = tn_alloc(sizeof(V1_1));
t1360->tag = 1;
((V1_1 *)t1360)->f0 = t1359;
return t1360;
}
tn_enum * t1361 = tn_alloc(sizeof(V1_0));
t1361->tag = 0;
((V1_0 *)t1361)->f0 = v3;
return t1361;
}
static tn_enum * f_files_fs(tn_str * v0) {
void * v1;
void * t1362 = f_files_core(v0, 1);
v1 = t1362;
uint8_t t1363 = f_null(v1);
if (t1363) {
static const struct { int32_t len; char d[5]; } s1364 = { 4, { 108,105,115,116,0 } };
tn_str * t1365 = f_why_core(((tn_str *)&s1364), v0);
tn_enum * t1366 = tn_alloc(sizeof(V2_1));
t1366->tag = 1;
((V2_1 *)t1366)->f0 = t1365;
return t1366;
}
tn_arr * t1367 = tn_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 50331730);
S_2_Files * t1368 = tn_alloc(sizeof(S_2_Files));
t1368->f0 = v0;
t1368->f1 = 0;
t1368->f2 = v1;
t1368->f3 = t1367;
t1368->f4 = 1;
tn_enum * t1369 = tn_alloc(sizeof(V2_0));
t1369->tag = 0;
((V2_0 *)t1369)->f0 = t1368;
return t1369;
}
static tn_enum * f_files_next_fs(S_2_Files * v0) {
int32_t v1;
uint8_t t1370 = v0->f4;
if ((!t1370)) {
return ((tn_enum *)&tags[1]);
}
void * t1371 = v0->f2;
tn_arr * t1372 = v0->f3;
int32_t t1373 = f_files_next_core(t1371, t1372);
v1 = t1373;
if ((v1 > 0)) {
tn_str * t1374 = f_file();
tn_arr * t1375 = v0->f3;
S_2_Info t1376 = f_info_core(t1375);
S_2_Found * t1377 = tn_alloc(sizeof(S_2_Found));
t1377->f0 = t1374;
t1377->f1 = t1376;
tn_enum * t1378 = tn_alloc(sizeof(V3_0));
t1378->tag = 0;
((V3_0 *)t1378)->f0 = t1377;
return t1378;
}
if ((v1 < 0)) {
int32_t t1379 = f_last_errno();
v0->f1 = t1379;
}
f_files_stop(v0);
return ((tn_enum *)&tags[1]);
}
static tn_str * f_files_err(S_2_Files * v0) {
int32_t t1380 = v0->f1;
if ((t1380 == 0)) {
static const struct { int32_t len; char d[1]; } s1381 = { 0, { 0 } };
return ((tn_str *)&s1381);
}
static const struct { int32_t len; char d[17]; } s1382 = { 16, { 102,115,58,32,99,97,110,110,111,116,32,108,105,115,116,32,0 } };
tn_str * t1383 = v0->f0;
static const struct { int32_t len; char d[3]; } s1384 = { 2, { 58,32,0 } };
int32_t t1385 = v0->f1;
tn_str * t1386 = f_system(t1385);
tn_str * t1387 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1382), t1383, ((tn_str *)&s1384), t1386 }, 4);
return t1387;
}
static tn_enum * f_files_ended(S_2_Files * v0) {
int32_t t1388 = v0->f1;
if ((t1388 != 0)) {
tn_str * t1389 = f_files_err(v0);
tn_enum * t1390 = tn_alloc(sizeof(V4_1));
t1390->tag = 1;
((V4_1 *)t1390)->f0 = t1389;
return t1390;
}
return ((tn_enum *)&tags[0]);
}
static void f_files_stop(S_2_Files * v0) {
uint8_t t1391 = v0->f4;
if (t1391) {
void * t1392 = v0->f2;
f_files_close(t1392);
v0->f4 = 0;
}
}
static tn_str * f_join(tn_str * v0, tn_str * v1) {
static const struct { int32_t len; char d[1]; } s1393 = { 0, { 0 } };
uint8_t t1394 = ((uint8_t)tn_streq(v0, ((tn_str *)&s1393)));
if (!t1394) {
static const struct { int32_t len; char d[2]; } s1395 = { 1, { 47,0 } };
uint8_t t1396 = tn_starts(v1, ((tn_str *)&s1395));
t1394 = t1396;
}
if (t1394) {
return v1;
}
static const struct { int32_t len; char d[1]; } s1397 = { 0, { 0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s1397)))) {
return v0;
}
static const struct { int32_t len; char d[2]; } s1398 = { 1, { 47,0 } };
uint8_t t1399 = tn_ends(v0, ((tn_str *)&s1398));
if (t1399) {
tn_str * t1400 = tn_concat(v0, v1);
return t1400;
}
static const struct { int32_t len; char d[2]; } s1401 = { 1, { 47,0 } };
tn_str * t1402 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s1401), v1 }, 3);
return t1402;
}
static tn_str * f_dir(tn_str * v0) {
int32_t v1;
int32_t t1403 = v0->len;
v1 = (t1403 - 1);
for (;;) { 
uint8_t t1404 = (v1 > 0);
if (t1404) {
int64_t t1405 = (int64_t)v1;
if (__builtin_expect((uint64_t)t1405 >= (uint64_t)v0->len, 0)) tn_panic(1, 50331772, t1405, v0->len);
int32_t t1406 = (uint8_t)v0->d[t1405];
t1404 = (t1406 == 47);
}
if (!t1404) break;
v1 = (v1 - 1);
}


for (;;) { 
uint8_t t1408 = (v1 >= 0);
if (t1408) {
int64_t t1409 = (int64_t)v1;
if (__builtin_expect((uint64_t)t1409 >= (uint64_t)v0->len, 0)) tn_panic(1, 50331773, t1409, v0->len);
int32_t t1410 = (uint8_t)v0->d[t1409];
t1408 = (t1410 != 47);
}
if (!t1408) break;
v1 = (v1 - 1);
}


if ((v1 < 0)) {
static const struct { int32_t len; char d[2]; } s1412 = { 1, { 46,0 } };
return ((tn_str *)&s1412);
}
for (;;) { 
uint8_t t1413 = (v1 > 0);
if (t1413) {
int64_t t1414 = ((int64_t)v1 - (int64_t)1);
if (__builtin_expect((uint64_t)t1414 >= (uint64_t)v0->len, 0)) tn_panic(1, 50331775, t1414, v0->len);
int32_t t1415 = (uint8_t)v0->d[t1414];
t1413 = (t1415 == 47);
}
if (!t1413) break;
v1 = (v1 - 1);
}


if ((v1 == 0)) {
static const struct { int32_t len; char d[2]; } s1417 = { 1, { 47,0 } };
return ((tn_str *)&s1417);
}
tn_str * t1418 = tn_slice(v0, 0, (int64_t)v1, 50331777);
return t1418;
}
static tn_str * f_base(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t t1419 = v0->len;
v1 = t1419;
for (;;) { 
uint8_t t1420 = (v1 > 1);
if (t1420) {
int64_t t1421 = ((int64_t)v1 - (int64_t)1);
if (__builtin_expect((uint64_t)t1421 >= (uint64_t)v0->len, 0)) tn_panic(1, 50331783, t1421, v0->len);
int32_t t1422 = (uint8_t)v0->d[t1421];
t1420 = (t1422 == 47);
}
if (!t1420) break;
v1 = (v1 - 1);
}


v2 = (v1 - 1);
for (;;) { 
uint8_t t1424 = (v2 >= 0);
if (t1424) {
int64_t t1425 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1425 >= (uint64_t)v0->len, 0)) tn_panic(1, 50331785, t1425, v0->len);
int32_t t1426 = (uint8_t)v0->d[t1425];
t1424 = (t1426 != 47);
}
if (!t1424) break;
v2 = (v2 - 1);
}


tn_str * t1428 = tn_slice(v0, (v2 + 1), (int64_t)v1, 50331786);
return t1428;
}
static tn_str * f_ext(tn_str * v0) {
tn_str * v1;
int32_t v2;
tn_str * t1429 = f_base(v0);
v1 = t1429;
int32_t t1430 = v1->len;
v2 = (t1430 - 1);
for (;;) { 
uint8_t t1431 = (v2 > 0);
if (t1431) {
int64_t t1432 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1432 >= (uint64_t)v1->len, 0)) tn_panic(1, 50331793, t1432, v1->len);
int32_t t1433 = (uint8_t)v1->d[t1432];
t1431 = (t1433 != 46);
}
if (!t1431) break;
v2 = (v2 - 1);
}


if ((v2 <= 0)) {
static const struct { int32_t len; char d[1]; } s1435 = { 0, { 0 } };
return ((tn_str *)&s1435);
}
int32_t t1436 = v1->len;
tn_str * t1437 = tn_slice(v1, v2, (int64_t)t1436, 50331795);
return t1437;
}
static tn_enum * f_info_fs(tn_str * v0) {
tn_arr * v1;
tn_arr * t1438 = tn_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 50331799);
v1 = t1438;
int32_t t1439 = f_stat(v0, v1);
if ((t1439 != 0)) {
static const struct { int32_t len; char d[20]; } s1440 = { 19, { 114,101,97,100,32,116,104,101,32,100,101,116,97,105,108,115,32,111,102,0 } };
tn_str * t1441 = f_why_core(((tn_str *)&s1440), v0);
tn_enum * t1442 = tn_alloc(sizeof(V5_1));
t1442->tag = 1;
((V5_1 *)t1442)->f0 = t1441;
return t1442;
}
S_2_Info t1443 = f_info_core(v1);
tn_enum * t1444 = tn_alloc(sizeof(V5_0));
t1444->tag = 0;
((V5_0 *)t1444)->f0 = t1443;
return t1444;
}
static uint8_t f_exists(tn_str * v0) {
char *mark = tn_mark();
int32_t t1445 = f_kind(v0);
uint8_t t1446 = (t1445 > 0);
tn_release(mark); return t1446;
}
static uint8_t f_is_dir(tn_str * v0) {
char *mark = tn_mark();
int32_t t1447 = f_kind(v0);
uint8_t t1448 = (t1447 == 2);
tn_release(mark); return t1448;
}
static tn_enum * f_make_dir(tn_str * v0) {
int32_t t1449 = f_mkdir(v0);
if ((t1449 != 0)) {
static const struct { int32_t len; char d[16]; } s1450 = { 15, { 109,97,107,101,32,116,104,101,32,102,111,108,100,101,114,0 } };
tn_str * t1451 = f_why_core(((tn_str *)&s1450), v0);
tn_enum * t1452 = tn_alloc(sizeof(V4_1));
t1452->tag = 1;
((V4_1 *)t1452)->f0 = t1451;
return t1452;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_remove__6(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t1453 = f_is_link(v0);
v1 = t1453;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s1454 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1455 = f_why_core(((tn_str *)&s1454), v0);
tn_enum * t1456 = tn_alloc(sizeof(V4_1));
t1456->tag = 1;
((V4_1 *)t1456)->f0 = t1455;
return t1456;
}
uint8_t t1457 = (v1 == 0);
if (t1457) {
uint8_t t1458 = f_is_dir(v0);
t1457 = t1458;
}
if (t1457) {
int32_t t1459 = f_remove_tree(v0);
v2 = t1459;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s1460 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1461 = f_text();
tn_str * t1462 = f_why_core(((tn_str *)&s1460), t1461);
tn_enum * t1463 = tn_alloc(sizeof(V4_1));
t1463->tag = 1;
((V4_1 *)t1463)->f0 = t1462;
return t1463;
}
tn_arr * t1464;
tn_enum * t1465 = f_list_fs(v0);
tn_enum * t1466 = t1465;
switch (t1466->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1466)->f0;
t1464 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1466)->f0;
tn_enum * t1467 = tn_alloc(sizeof(V4_1));
t1467->tag = 1;
((V4_1 *)t1467)->f0 = v3;
return t1467;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1468 = t1464;
int32_t t1469 = t1468->len;
char *m1470 = tn_mark();
for (int64_t it1468 = 0; it1468 < t1469; it1468++) { tn_release(m1470);
v5 = ((tn_str * *)t1468->p)[it1468];
tn_str * t1472 = f_join(v0, v5);
tn_enum * t1473 = f_remove(t1472);
tn_enum * t1474 = t1473;
switch (t1474->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1474)->f0;
tn_enum * t1475 = tn_alloc(sizeof(V4_1));
t1475->tag = 1;
((V4_1 *)t1475)->f0 = v6;
return t1475;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1470);

int32_t t1476 = f_rmdir(v0);
if ((t1476 != 0)) {
static const struct { int32_t len; char d[7]; } s1477 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1478 = f_why_core(((tn_str *)&s1477), v0);
tn_enum * t1479 = tn_alloc(sizeof(V4_1));
t1479->tag = 1;
((V4_1 *)t1479)->f0 = t1478;
return t1479;
}
return ((tn_enum *)&tags[0]);
}
int32_t t1480 = f_unlink(v0);
if ((t1480 != 0)) {
static const struct { int32_t len; char d[7]; } s1481 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1482 = f_why_core(((tn_str *)&s1481), v0);
tn_enum * t1483 = tn_alloc(sizeof(V4_1));
t1483->tag = 1;
((V4_1 *)t1483)->f0 = t1482;
return t1483;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_remove__5(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t1484 = f_is_link(v0);
v1 = t1484;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s1485 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1486 = f_why_core(((tn_str *)&s1485), v0);
tn_enum * t1487 = tn_alloc(sizeof(V4_1));
t1487->tag = 1;
((V4_1 *)t1487)->f0 = t1486;
return t1487;
}
uint8_t t1488 = (v1 == 0);
if (t1488) {
uint8_t t1489 = f_is_dir(v0);
t1488 = t1489;
}
if (t1488) {
int32_t t1490 = f_remove_tree(v0);
v2 = t1490;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s1491 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1492 = f_text();
tn_str * t1493 = f_why_core(((tn_str *)&s1491), t1492);
tn_enum * t1494 = tn_alloc(sizeof(V4_1));
t1494->tag = 1;
((V4_1 *)t1494)->f0 = t1493;
return t1494;
}
tn_arr * t1495;
tn_enum * t1496 = f_list_fs(v0);
tn_enum * t1497 = t1496;
switch (t1497->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1497)->f0;
t1495 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1497)->f0;
tn_enum * t1498 = tn_alloc(sizeof(V4_1));
t1498->tag = 1;
((V4_1 *)t1498)->f0 = v3;
return t1498;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1499 = t1495;
int32_t t1500 = t1499->len;
char *m1501 = tn_mark();
for (int64_t it1499 = 0; it1499 < t1500; it1499++) { tn_release(m1501);
v5 = ((tn_str * *)t1499->p)[it1499];
tn_str * t1503 = f_join(v0, v5);
tn_enum * t1504 = f_remove__6(t1503);
tn_enum * t1505 = t1504;
switch (t1505->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1505)->f0;
tn_enum * t1506 = tn_alloc(sizeof(V4_1));
t1506->tag = 1;
((V4_1 *)t1506)->f0 = v6;
return t1506;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1501);

int32_t t1507 = f_rmdir(v0);
if ((t1507 != 0)) {
static const struct { int32_t len; char d[7]; } s1508 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1509 = f_why_core(((tn_str *)&s1508), v0);
tn_enum * t1510 = tn_alloc(sizeof(V4_1));
t1510->tag = 1;
((V4_1 *)t1510)->f0 = t1509;
return t1510;
}
return ((tn_enum *)&tags[0]);
}
int32_t t1511 = f_unlink(v0);
if ((t1511 != 0)) {
static const struct { int32_t len; char d[7]; } s1512 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1513 = f_why_core(((tn_str *)&s1512), v0);
tn_enum * t1514 = tn_alloc(sizeof(V4_1));
t1514->tag = 1;
((V4_1 *)t1514)->f0 = t1513;
return t1514;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_remove__4(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t1515 = f_is_link(v0);
v1 = t1515;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s1516 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1517 = f_why_core(((tn_str *)&s1516), v0);
tn_enum * t1518 = tn_alloc(sizeof(V4_1));
t1518->tag = 1;
((V4_1 *)t1518)->f0 = t1517;
return t1518;
}
uint8_t t1519 = (v1 == 0);
if (t1519) {
uint8_t t1520 = f_is_dir(v0);
t1519 = t1520;
}
if (t1519) {
int32_t t1521 = f_remove_tree(v0);
v2 = t1521;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s1522 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1523 = f_text();
tn_str * t1524 = f_why_core(((tn_str *)&s1522), t1523);
tn_enum * t1525 = tn_alloc(sizeof(V4_1));
t1525->tag = 1;
((V4_1 *)t1525)->f0 = t1524;
return t1525;
}
tn_arr * t1526;
tn_enum * t1527 = f_list_fs(v0);
tn_enum * t1528 = t1527;
switch (t1528->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1528)->f0;
t1526 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1528)->f0;
tn_enum * t1529 = tn_alloc(sizeof(V4_1));
t1529->tag = 1;
((V4_1 *)t1529)->f0 = v3;
return t1529;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1530 = t1526;
int32_t t1531 = t1530->len;
char *m1532 = tn_mark();
for (int64_t it1530 = 0; it1530 < t1531; it1530++) { tn_release(m1532);
v5 = ((tn_str * *)t1530->p)[it1530];
tn_str * t1534 = f_join(v0, v5);
tn_enum * t1535 = f_remove__5(t1534);
tn_enum * t1536 = t1535;
switch (t1536->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1536)->f0;
tn_enum * t1537 = tn_alloc(sizeof(V4_1));
t1537->tag = 1;
((V4_1 *)t1537)->f0 = v6;
return t1537;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1532);

int32_t t1538 = f_rmdir(v0);
if ((t1538 != 0)) {
static const struct { int32_t len; char d[7]; } s1539 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1540 = f_why_core(((tn_str *)&s1539), v0);
tn_enum * t1541 = tn_alloc(sizeof(V4_1));
t1541->tag = 1;
((V4_1 *)t1541)->f0 = t1540;
return t1541;
}
return ((tn_enum *)&tags[0]);
}
int32_t t1542 = f_unlink(v0);
if ((t1542 != 0)) {
static const struct { int32_t len; char d[7]; } s1543 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1544 = f_why_core(((tn_str *)&s1543), v0);
tn_enum * t1545 = tn_alloc(sizeof(V4_1));
t1545->tag = 1;
((V4_1 *)t1545)->f0 = t1544;
return t1545;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_remove__3(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t1546 = f_is_link(v0);
v1 = t1546;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s1547 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1548 = f_why_core(((tn_str *)&s1547), v0);
tn_enum * t1549 = tn_alloc(sizeof(V4_1));
t1549->tag = 1;
((V4_1 *)t1549)->f0 = t1548;
return t1549;
}
uint8_t t1550 = (v1 == 0);
if (t1550) {
uint8_t t1551 = f_is_dir(v0);
t1550 = t1551;
}
if (t1550) {
int32_t t1552 = f_remove_tree(v0);
v2 = t1552;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s1553 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1554 = f_text();
tn_str * t1555 = f_why_core(((tn_str *)&s1553), t1554);
tn_enum * t1556 = tn_alloc(sizeof(V4_1));
t1556->tag = 1;
((V4_1 *)t1556)->f0 = t1555;
return t1556;
}
tn_arr * t1557;
tn_enum * t1558 = f_list_fs(v0);
tn_enum * t1559 = t1558;
switch (t1559->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1559)->f0;
t1557 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1559)->f0;
tn_enum * t1560 = tn_alloc(sizeof(V4_1));
t1560->tag = 1;
((V4_1 *)t1560)->f0 = v3;
return t1560;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1561 = t1557;
int32_t t1562 = t1561->len;
char *m1563 = tn_mark();
for (int64_t it1561 = 0; it1561 < t1562; it1561++) { tn_release(m1563);
v5 = ((tn_str * *)t1561->p)[it1561];
tn_str * t1565 = f_join(v0, v5);
tn_enum * t1566 = f_remove__4(t1565);
tn_enum * t1567 = t1566;
switch (t1567->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1567)->f0;
tn_enum * t1568 = tn_alloc(sizeof(V4_1));
t1568->tag = 1;
((V4_1 *)t1568)->f0 = v6;
return t1568;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1563);

int32_t t1569 = f_rmdir(v0);
if ((t1569 != 0)) {
static const struct { int32_t len; char d[7]; } s1570 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1571 = f_why_core(((tn_str *)&s1570), v0);
tn_enum * t1572 = tn_alloc(sizeof(V4_1));
t1572->tag = 1;
((V4_1 *)t1572)->f0 = t1571;
return t1572;
}
return ((tn_enum *)&tags[0]);
}
int32_t t1573 = f_unlink(v0);
if ((t1573 != 0)) {
static const struct { int32_t len; char d[7]; } s1574 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1575 = f_why_core(((tn_str *)&s1574), v0);
tn_enum * t1576 = tn_alloc(sizeof(V4_1));
t1576->tag = 1;
((V4_1 *)t1576)->f0 = t1575;
return t1576;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_remove__2(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t1577 = f_is_link(v0);
v1 = t1577;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s1578 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1579 = f_why_core(((tn_str *)&s1578), v0);
tn_enum * t1580 = tn_alloc(sizeof(V4_1));
t1580->tag = 1;
((V4_1 *)t1580)->f0 = t1579;
return t1580;
}
uint8_t t1581 = (v1 == 0);
if (t1581) {
uint8_t t1582 = f_is_dir(v0);
t1581 = t1582;
}
if (t1581) {
int32_t t1583 = f_remove_tree(v0);
v2 = t1583;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s1584 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1585 = f_text();
tn_str * t1586 = f_why_core(((tn_str *)&s1584), t1585);
tn_enum * t1587 = tn_alloc(sizeof(V4_1));
t1587->tag = 1;
((V4_1 *)t1587)->f0 = t1586;
return t1587;
}
tn_arr * t1588;
tn_enum * t1589 = f_list_fs(v0);
tn_enum * t1590 = t1589;
switch (t1590->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1590)->f0;
t1588 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1590)->f0;
tn_enum * t1591 = tn_alloc(sizeof(V4_1));
t1591->tag = 1;
((V4_1 *)t1591)->f0 = v3;
return t1591;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1592 = t1588;
int32_t t1593 = t1592->len;
char *m1594 = tn_mark();
for (int64_t it1592 = 0; it1592 < t1593; it1592++) { tn_release(m1594);
v5 = ((tn_str * *)t1592->p)[it1592];
tn_str * t1596 = f_join(v0, v5);
tn_enum * t1597 = f_remove__3(t1596);
tn_enum * t1598 = t1597;
switch (t1598->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1598)->f0;
tn_enum * t1599 = tn_alloc(sizeof(V4_1));
t1599->tag = 1;
((V4_1 *)t1599)->f0 = v6;
return t1599;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1594);

int32_t t1600 = f_rmdir(v0);
if ((t1600 != 0)) {
static const struct { int32_t len; char d[7]; } s1601 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1602 = f_why_core(((tn_str *)&s1601), v0);
tn_enum * t1603 = tn_alloc(sizeof(V4_1));
t1603->tag = 1;
((V4_1 *)t1603)->f0 = t1602;
return t1603;
}
return ((tn_enum *)&tags[0]);
}
int32_t t1604 = f_unlink(v0);
if ((t1604 != 0)) {
static const struct { int32_t len; char d[7]; } s1605 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1606 = f_why_core(((tn_str *)&s1605), v0);
tn_enum * t1607 = tn_alloc(sizeof(V4_1));
t1607->tag = 1;
((V4_1 *)t1607)->f0 = t1606;
return t1607;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_remove__1(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t1608 = f_is_link(v0);
v1 = t1608;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s1609 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1610 = f_why_core(((tn_str *)&s1609), v0);
tn_enum * t1611 = tn_alloc(sizeof(V4_1));
t1611->tag = 1;
((V4_1 *)t1611)->f0 = t1610;
return t1611;
}
uint8_t t1612 = (v1 == 0);
if (t1612) {
uint8_t t1613 = f_is_dir(v0);
t1612 = t1613;
}
if (t1612) {
int32_t t1614 = f_remove_tree(v0);
v2 = t1614;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s1615 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1616 = f_text();
tn_str * t1617 = f_why_core(((tn_str *)&s1615), t1616);
tn_enum * t1618 = tn_alloc(sizeof(V4_1));
t1618->tag = 1;
((V4_1 *)t1618)->f0 = t1617;
return t1618;
}
tn_arr * t1619;
tn_enum * t1620 = f_list_fs(v0);
tn_enum * t1621 = t1620;
switch (t1621->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1621)->f0;
t1619 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1621)->f0;
tn_enum * t1622 = tn_alloc(sizeof(V4_1));
t1622->tag = 1;
((V4_1 *)t1622)->f0 = v3;
return t1622;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1623 = t1619;
int32_t t1624 = t1623->len;
char *m1625 = tn_mark();
for (int64_t it1623 = 0; it1623 < t1624; it1623++) { tn_release(m1625);
v5 = ((tn_str * *)t1623->p)[it1623];
tn_str * t1627 = f_join(v0, v5);
tn_enum * t1628 = f_remove__2(t1627);
tn_enum * t1629 = t1628;
switch (t1629->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1629)->f0;
tn_enum * t1630 = tn_alloc(sizeof(V4_1));
t1630->tag = 1;
((V4_1 *)t1630)->f0 = v6;
return t1630;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1625);

int32_t t1631 = f_rmdir(v0);
if ((t1631 != 0)) {
static const struct { int32_t len; char d[7]; } s1632 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1633 = f_why_core(((tn_str *)&s1632), v0);
tn_enum * t1634 = tn_alloc(sizeof(V4_1));
t1634->tag = 1;
((V4_1 *)t1634)->f0 = t1633;
return t1634;
}
return ((tn_enum *)&tags[0]);
}
int32_t t1635 = f_unlink(v0);
if ((t1635 != 0)) {
static const struct { int32_t len; char d[7]; } s1636 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1637 = f_why_core(((tn_str *)&s1636), v0);
tn_enum * t1638 = tn_alloc(sizeof(V4_1));
t1638->tag = 1;
((V4_1 *)t1638)->f0 = t1637;
return t1638;
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_remove(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t1639 = f_is_link(v0);
v1 = t1639;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s1640 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1641 = f_why_core(((tn_str *)&s1640), v0);
tn_enum * t1642 = tn_alloc(sizeof(V4_1));
t1642->tag = 1;
((V4_1 *)t1642)->f0 = t1641;
return t1642;
}
uint8_t t1643 = (v1 == 0);
if (t1643) {
uint8_t t1644 = f_is_dir(v0);
t1643 = t1644;
}
if (t1643) {
int32_t t1645 = f_remove_tree(v0);
v2 = t1645;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s1646 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1647 = f_text();
tn_str * t1648 = f_why_core(((tn_str *)&s1646), t1647);
tn_enum * t1649 = tn_alloc(sizeof(V4_1));
t1649->tag = 1;
((V4_1 *)t1649)->f0 = t1648;
return t1649;
}
tn_arr * t1650;
tn_enum * t1651 = f_list_fs(v0);
tn_enum * t1652 = t1651;
switch (t1652->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1652)->f0;
t1650 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1652)->f0;
tn_enum * t1653 = tn_alloc(sizeof(V4_1));
t1653->tag = 1;
((V4_1 *)t1653)->f0 = v3;
return t1653;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1654 = t1650;
int32_t t1655 = t1654->len;
char *m1656 = tn_mark();
for (int64_t it1654 = 0; it1654 < t1655; it1654++) { tn_release(m1656);
v5 = ((tn_str * *)t1654->p)[it1654];
tn_str * t1658 = f_join(v0, v5);
tn_enum * t1659 = f_remove__1(t1658);
tn_enum * t1660 = t1659;
switch (t1660->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1660)->f0;
tn_enum * t1661 = tn_alloc(sizeof(V4_1));
t1661->tag = 1;
((V4_1 *)t1661)->f0 = v6;
return t1661;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1656);

int32_t t1662 = f_rmdir(v0);
if ((t1662 != 0)) {
static const struct { int32_t len; char d[7]; } s1663 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1664 = f_why_core(((tn_str *)&s1663), v0);
tn_enum * t1665 = tn_alloc(sizeof(V4_1));
t1665->tag = 1;
((V4_1 *)t1665)->f0 = t1664;
return t1665;
}
return ((tn_enum *)&tags[0]);
}
int32_t t1666 = f_unlink(v0);
if ((t1666 != 0)) {
static const struct { int32_t len; char d[7]; } s1667 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t1668 = f_why_core(((tn_str *)&s1667), v0);
tn_enum * t1669 = tn_alloc(sizeof(V4_1));
t1669->tag = 1;
((V4_1 *)t1669)->f0 = t1668;
return t1669;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_copy_fs__6(tn_str * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
uint8_t t1670 = f_is_dir(v0);
if (t1670) {
int32_t t1671 = f_inside(v0, v1);
if ((t1671 == 1)) {
static const struct { int32_t len; char d[17]; } s1672 = { 16, { 102,115,58,32,99,97,110,110,111,116,32,99,111,112,121,32,0 } };
static const struct { int32_t len; char d[5]; } s1673 = { 4, { 32,116,111,32,0 } };
static const struct { int32_t len; char d[40]; } s1674 = { 39, { 58,32,97,32,102,111,108,100,101,114,32,99,97,110,110,111,116,32,98,101,32,99,111,112,105,101,100,32,105,110,116,111,32,105,116,115,101,108,102,0 } };
tn_str * t1675 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1672), v0, ((tn_str *)&s1673), v1, ((tn_str *)&s1674) }, 5);
tn_enum * t1676 = tn_alloc(sizeof(V4_1));
t1676->tag = 1;
((V4_1 *)t1676)->f0 = t1675;
return t1676;
}
int32_t t1677 = f_clone(v0, v1);
if ((t1677 == 1)) {
return ((tn_enum *)&tags[0]);
}
tn_enum * t1678 = f_make_dir(v1);
tn_enum * t1679 = t1678;
switch (t1679->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v2 = ((V4_1 *)t1679)->f0;
tn_enum * t1680 = tn_alloc(sizeof(V4_1));
t1680->tag = 1;
((V4_1 *)t1680)->f0 = v2;
return t1680;
break;
}
default: __builtin_unreachable();
}
tn_arr * t1681;
tn_enum * t1682 = f_list_fs(v0);
tn_enum * t1683 = t1682;
switch (t1683->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1683)->f0;
t1681 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1683)->f0;
tn_enum * t1684 = tn_alloc(sizeof(V4_1));
t1684->tag = 1;
((V4_1 *)t1684)->f0 = v3;
return t1684;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1685 = t1681;
int32_t t1686 = t1685->len;
char *m1687 = tn_mark();
for (int64_t it1685 = 0; it1685 < t1686; it1685++) { tn_release(m1687);
v5 = ((tn_str * *)t1685->p)[it1685];
tn_str * t1689 = f_join(v0, v5);
tn_str * t1690 = f_join(v1, v5);
tn_enum * t1691 = f_copy_fs(t1689, t1690);
tn_enum * t1692 = t1691;
switch (t1692->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1692)->f0;
tn_enum * t1693 = tn_alloc(sizeof(V4_1));
t1693->tag = 1;
((V4_1 *)t1693)->f0 = v6;
return t1693;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1687);

return ((tn_enum *)&tags[0]);
}
int32_t t1694 = f_copy_core(v0, v1);
if ((t1694 != 0)) {
static const struct { int32_t len; char d[5]; } s1695 = { 4, { 99,111,112,121,0 } };
static const struct { int32_t len; char d[5]; } s1696 = { 4, { 32,116,111,32,0 } };
tn_str * t1697 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s1696), v1 }, 3);
tn_str * t1698 = f_why_core(((tn_str *)&s1695), t1697);
tn_enum * t1699 = tn_alloc(sizeof(V4_1));
t1699->tag = 1;
((V4_1 *)t1699)->f0 = t1698;
return t1699;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_copy_fs__5(tn_str * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
uint8_t t1700 = f_is_dir(v0);
if (t1700) {
int32_t t1701 = f_inside(v0, v1);
if ((t1701 == 1)) {
static const struct { int32_t len; char d[17]; } s1702 = { 16, { 102,115,58,32,99,97,110,110,111,116,32,99,111,112,121,32,0 } };
static const struct { int32_t len; char d[5]; } s1703 = { 4, { 32,116,111,32,0 } };
static const struct { int32_t len; char d[40]; } s1704 = { 39, { 58,32,97,32,102,111,108,100,101,114,32,99,97,110,110,111,116,32,98,101,32,99,111,112,105,101,100,32,105,110,116,111,32,105,116,115,101,108,102,0 } };
tn_str * t1705 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1702), v0, ((tn_str *)&s1703), v1, ((tn_str *)&s1704) }, 5);
tn_enum * t1706 = tn_alloc(sizeof(V4_1));
t1706->tag = 1;
((V4_1 *)t1706)->f0 = t1705;
return t1706;
}
int32_t t1707 = f_clone(v0, v1);
if ((t1707 == 1)) {
return ((tn_enum *)&tags[0]);
}
tn_enum * t1708 = f_make_dir(v1);
tn_enum * t1709 = t1708;
switch (t1709->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v2 = ((V4_1 *)t1709)->f0;
tn_enum * t1710 = tn_alloc(sizeof(V4_1));
t1710->tag = 1;
((V4_1 *)t1710)->f0 = v2;
return t1710;
break;
}
default: __builtin_unreachable();
}
tn_arr * t1711;
tn_enum * t1712 = f_list_fs(v0);
tn_enum * t1713 = t1712;
switch (t1713->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1713)->f0;
t1711 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1713)->f0;
tn_enum * t1714 = tn_alloc(sizeof(V4_1));
t1714->tag = 1;
((V4_1 *)t1714)->f0 = v3;
return t1714;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1715 = t1711;
int32_t t1716 = t1715->len;
char *m1717 = tn_mark();
for (int64_t it1715 = 0; it1715 < t1716; it1715++) { tn_release(m1717);
v5 = ((tn_str * *)t1715->p)[it1715];
tn_str * t1719 = f_join(v0, v5);
tn_str * t1720 = f_join(v1, v5);
tn_enum * t1721 = f_copy_fs__6(t1719, t1720);
tn_enum * t1722 = t1721;
switch (t1722->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1722)->f0;
tn_enum * t1723 = tn_alloc(sizeof(V4_1));
t1723->tag = 1;
((V4_1 *)t1723)->f0 = v6;
return t1723;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1717);

return ((tn_enum *)&tags[0]);
}
int32_t t1724 = f_copy_core(v0, v1);
if ((t1724 != 0)) {
static const struct { int32_t len; char d[5]; } s1725 = { 4, { 99,111,112,121,0 } };
static const struct { int32_t len; char d[5]; } s1726 = { 4, { 32,116,111,32,0 } };
tn_str * t1727 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s1726), v1 }, 3);
tn_str * t1728 = f_why_core(((tn_str *)&s1725), t1727);
tn_enum * t1729 = tn_alloc(sizeof(V4_1));
t1729->tag = 1;
((V4_1 *)t1729)->f0 = t1728;
return t1729;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_copy_fs__4(tn_str * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
uint8_t t1730 = f_is_dir(v0);
if (t1730) {
int32_t t1731 = f_inside(v0, v1);
if ((t1731 == 1)) {
static const struct { int32_t len; char d[17]; } s1732 = { 16, { 102,115,58,32,99,97,110,110,111,116,32,99,111,112,121,32,0 } };
static const struct { int32_t len; char d[5]; } s1733 = { 4, { 32,116,111,32,0 } };
static const struct { int32_t len; char d[40]; } s1734 = { 39, { 58,32,97,32,102,111,108,100,101,114,32,99,97,110,110,111,116,32,98,101,32,99,111,112,105,101,100,32,105,110,116,111,32,105,116,115,101,108,102,0 } };
tn_str * t1735 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1732), v0, ((tn_str *)&s1733), v1, ((tn_str *)&s1734) }, 5);
tn_enum * t1736 = tn_alloc(sizeof(V4_1));
t1736->tag = 1;
((V4_1 *)t1736)->f0 = t1735;
return t1736;
}
int32_t t1737 = f_clone(v0, v1);
if ((t1737 == 1)) {
return ((tn_enum *)&tags[0]);
}
tn_enum * t1738 = f_make_dir(v1);
tn_enum * t1739 = t1738;
switch (t1739->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v2 = ((V4_1 *)t1739)->f0;
tn_enum * t1740 = tn_alloc(sizeof(V4_1));
t1740->tag = 1;
((V4_1 *)t1740)->f0 = v2;
return t1740;
break;
}
default: __builtin_unreachable();
}
tn_arr * t1741;
tn_enum * t1742 = f_list_fs(v0);
tn_enum * t1743 = t1742;
switch (t1743->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1743)->f0;
t1741 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1743)->f0;
tn_enum * t1744 = tn_alloc(sizeof(V4_1));
t1744->tag = 1;
((V4_1 *)t1744)->f0 = v3;
return t1744;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1745 = t1741;
int32_t t1746 = t1745->len;
char *m1747 = tn_mark();
for (int64_t it1745 = 0; it1745 < t1746; it1745++) { tn_release(m1747);
v5 = ((tn_str * *)t1745->p)[it1745];
tn_str * t1749 = f_join(v0, v5);
tn_str * t1750 = f_join(v1, v5);
tn_enum * t1751 = f_copy_fs__5(t1749, t1750);
tn_enum * t1752 = t1751;
switch (t1752->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1752)->f0;
tn_enum * t1753 = tn_alloc(sizeof(V4_1));
t1753->tag = 1;
((V4_1 *)t1753)->f0 = v6;
return t1753;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1747);

return ((tn_enum *)&tags[0]);
}
int32_t t1754 = f_copy_core(v0, v1);
if ((t1754 != 0)) {
static const struct { int32_t len; char d[5]; } s1755 = { 4, { 99,111,112,121,0 } };
static const struct { int32_t len; char d[5]; } s1756 = { 4, { 32,116,111,32,0 } };
tn_str * t1757 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s1756), v1 }, 3);
tn_str * t1758 = f_why_core(((tn_str *)&s1755), t1757);
tn_enum * t1759 = tn_alloc(sizeof(V4_1));
t1759->tag = 1;
((V4_1 *)t1759)->f0 = t1758;
return t1759;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_copy_fs__3(tn_str * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
uint8_t t1760 = f_is_dir(v0);
if (t1760) {
int32_t t1761 = f_inside(v0, v1);
if ((t1761 == 1)) {
static const struct { int32_t len; char d[17]; } s1762 = { 16, { 102,115,58,32,99,97,110,110,111,116,32,99,111,112,121,32,0 } };
static const struct { int32_t len; char d[5]; } s1763 = { 4, { 32,116,111,32,0 } };
static const struct { int32_t len; char d[40]; } s1764 = { 39, { 58,32,97,32,102,111,108,100,101,114,32,99,97,110,110,111,116,32,98,101,32,99,111,112,105,101,100,32,105,110,116,111,32,105,116,115,101,108,102,0 } };
tn_str * t1765 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1762), v0, ((tn_str *)&s1763), v1, ((tn_str *)&s1764) }, 5);
tn_enum * t1766 = tn_alloc(sizeof(V4_1));
t1766->tag = 1;
((V4_1 *)t1766)->f0 = t1765;
return t1766;
}
int32_t t1767 = f_clone(v0, v1);
if ((t1767 == 1)) {
return ((tn_enum *)&tags[0]);
}
tn_enum * t1768 = f_make_dir(v1);
tn_enum * t1769 = t1768;
switch (t1769->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v2 = ((V4_1 *)t1769)->f0;
tn_enum * t1770 = tn_alloc(sizeof(V4_1));
t1770->tag = 1;
((V4_1 *)t1770)->f0 = v2;
return t1770;
break;
}
default: __builtin_unreachable();
}
tn_arr * t1771;
tn_enum * t1772 = f_list_fs(v0);
tn_enum * t1773 = t1772;
switch (t1773->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1773)->f0;
t1771 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1773)->f0;
tn_enum * t1774 = tn_alloc(sizeof(V4_1));
t1774->tag = 1;
((V4_1 *)t1774)->f0 = v3;
return t1774;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1775 = t1771;
int32_t t1776 = t1775->len;
char *m1777 = tn_mark();
for (int64_t it1775 = 0; it1775 < t1776; it1775++) { tn_release(m1777);
v5 = ((tn_str * *)t1775->p)[it1775];
tn_str * t1779 = f_join(v0, v5);
tn_str * t1780 = f_join(v1, v5);
tn_enum * t1781 = f_copy_fs__4(t1779, t1780);
tn_enum * t1782 = t1781;
switch (t1782->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1782)->f0;
tn_enum * t1783 = tn_alloc(sizeof(V4_1));
t1783->tag = 1;
((V4_1 *)t1783)->f0 = v6;
return t1783;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1777);

return ((tn_enum *)&tags[0]);
}
int32_t t1784 = f_copy_core(v0, v1);
if ((t1784 != 0)) {
static const struct { int32_t len; char d[5]; } s1785 = { 4, { 99,111,112,121,0 } };
static const struct { int32_t len; char d[5]; } s1786 = { 4, { 32,116,111,32,0 } };
tn_str * t1787 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s1786), v1 }, 3);
tn_str * t1788 = f_why_core(((tn_str *)&s1785), t1787);
tn_enum * t1789 = tn_alloc(sizeof(V4_1));
t1789->tag = 1;
((V4_1 *)t1789)->f0 = t1788;
return t1789;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_copy_fs__2(tn_str * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
uint8_t t1790 = f_is_dir(v0);
if (t1790) {
int32_t t1791 = f_inside(v0, v1);
if ((t1791 == 1)) {
static const struct { int32_t len; char d[17]; } s1792 = { 16, { 102,115,58,32,99,97,110,110,111,116,32,99,111,112,121,32,0 } };
static const struct { int32_t len; char d[5]; } s1793 = { 4, { 32,116,111,32,0 } };
static const struct { int32_t len; char d[40]; } s1794 = { 39, { 58,32,97,32,102,111,108,100,101,114,32,99,97,110,110,111,116,32,98,101,32,99,111,112,105,101,100,32,105,110,116,111,32,105,116,115,101,108,102,0 } };
tn_str * t1795 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1792), v0, ((tn_str *)&s1793), v1, ((tn_str *)&s1794) }, 5);
tn_enum * t1796 = tn_alloc(sizeof(V4_1));
t1796->tag = 1;
((V4_1 *)t1796)->f0 = t1795;
return t1796;
}
int32_t t1797 = f_clone(v0, v1);
if ((t1797 == 1)) {
return ((tn_enum *)&tags[0]);
}
tn_enum * t1798 = f_make_dir(v1);
tn_enum * t1799 = t1798;
switch (t1799->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v2 = ((V4_1 *)t1799)->f0;
tn_enum * t1800 = tn_alloc(sizeof(V4_1));
t1800->tag = 1;
((V4_1 *)t1800)->f0 = v2;
return t1800;
break;
}
default: __builtin_unreachable();
}
tn_arr * t1801;
tn_enum * t1802 = f_list_fs(v0);
tn_enum * t1803 = t1802;
switch (t1803->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1803)->f0;
t1801 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1803)->f0;
tn_enum * t1804 = tn_alloc(sizeof(V4_1));
t1804->tag = 1;
((V4_1 *)t1804)->f0 = v3;
return t1804;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1805 = t1801;
int32_t t1806 = t1805->len;
char *m1807 = tn_mark();
for (int64_t it1805 = 0; it1805 < t1806; it1805++) { tn_release(m1807);
v5 = ((tn_str * *)t1805->p)[it1805];
tn_str * t1809 = f_join(v0, v5);
tn_str * t1810 = f_join(v1, v5);
tn_enum * t1811 = f_copy_fs__3(t1809, t1810);
tn_enum * t1812 = t1811;
switch (t1812->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1812)->f0;
tn_enum * t1813 = tn_alloc(sizeof(V4_1));
t1813->tag = 1;
((V4_1 *)t1813)->f0 = v6;
return t1813;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1807);

return ((tn_enum *)&tags[0]);
}
int32_t t1814 = f_copy_core(v0, v1);
if ((t1814 != 0)) {
static const struct { int32_t len; char d[5]; } s1815 = { 4, { 99,111,112,121,0 } };
static const struct { int32_t len; char d[5]; } s1816 = { 4, { 32,116,111,32,0 } };
tn_str * t1817 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s1816), v1 }, 3);
tn_str * t1818 = f_why_core(((tn_str *)&s1815), t1817);
tn_enum * t1819 = tn_alloc(sizeof(V4_1));
t1819->tag = 1;
((V4_1 *)t1819)->f0 = t1818;
return t1819;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_copy_fs__1(tn_str * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
uint8_t t1820 = f_is_dir(v0);
if (t1820) {
int32_t t1821 = f_inside(v0, v1);
if ((t1821 == 1)) {
static const struct { int32_t len; char d[17]; } s1822 = { 16, { 102,115,58,32,99,97,110,110,111,116,32,99,111,112,121,32,0 } };
static const struct { int32_t len; char d[5]; } s1823 = { 4, { 32,116,111,32,0 } };
static const struct { int32_t len; char d[40]; } s1824 = { 39, { 58,32,97,32,102,111,108,100,101,114,32,99,97,110,110,111,116,32,98,101,32,99,111,112,105,101,100,32,105,110,116,111,32,105,116,115,101,108,102,0 } };
tn_str * t1825 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1822), v0, ((tn_str *)&s1823), v1, ((tn_str *)&s1824) }, 5);
tn_enum * t1826 = tn_alloc(sizeof(V4_1));
t1826->tag = 1;
((V4_1 *)t1826)->f0 = t1825;
return t1826;
}
int32_t t1827 = f_clone(v0, v1);
if ((t1827 == 1)) {
return ((tn_enum *)&tags[0]);
}
tn_enum * t1828 = f_make_dir(v1);
tn_enum * t1829 = t1828;
switch (t1829->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v2 = ((V4_1 *)t1829)->f0;
tn_enum * t1830 = tn_alloc(sizeof(V4_1));
t1830->tag = 1;
((V4_1 *)t1830)->f0 = v2;
return t1830;
break;
}
default: __builtin_unreachable();
}
tn_arr * t1831;
tn_enum * t1832 = f_list_fs(v0);
tn_enum * t1833 = t1832;
switch (t1833->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1833)->f0;
t1831 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1833)->f0;
tn_enum * t1834 = tn_alloc(sizeof(V4_1));
t1834->tag = 1;
((V4_1 *)t1834)->f0 = v3;
return t1834;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1835 = t1831;
int32_t t1836 = t1835->len;
char *m1837 = tn_mark();
for (int64_t it1835 = 0; it1835 < t1836; it1835++) { tn_release(m1837);
v5 = ((tn_str * *)t1835->p)[it1835];
tn_str * t1839 = f_join(v0, v5);
tn_str * t1840 = f_join(v1, v5);
tn_enum * t1841 = f_copy_fs__2(t1839, t1840);
tn_enum * t1842 = t1841;
switch (t1842->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1842)->f0;
tn_enum * t1843 = tn_alloc(sizeof(V4_1));
t1843->tag = 1;
((V4_1 *)t1843)->f0 = v6;
return t1843;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1837);

return ((tn_enum *)&tags[0]);
}
int32_t t1844 = f_copy_core(v0, v1);
if ((t1844 != 0)) {
static const struct { int32_t len; char d[5]; } s1845 = { 4, { 99,111,112,121,0 } };
static const struct { int32_t len; char d[5]; } s1846 = { 4, { 32,116,111,32,0 } };
tn_str * t1847 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s1846), v1 }, 3);
tn_str * t1848 = f_why_core(((tn_str *)&s1845), t1847);
tn_enum * t1849 = tn_alloc(sizeof(V4_1));
t1849->tag = 1;
((V4_1 *)t1849)->f0 = t1848;
return t1849;
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_copy_fs(tn_str * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
uint8_t t1850 = f_is_dir(v0);
if (t1850) {
int32_t t1851 = f_inside(v0, v1);
if ((t1851 == 1)) {
static const struct { int32_t len; char d[17]; } s1852 = { 16, { 102,115,58,32,99,97,110,110,111,116,32,99,111,112,121,32,0 } };
static const struct { int32_t len; char d[5]; } s1853 = { 4, { 32,116,111,32,0 } };
static const struct { int32_t len; char d[40]; } s1854 = { 39, { 58,32,97,32,102,111,108,100,101,114,32,99,97,110,110,111,116,32,98,101,32,99,111,112,105,101,100,32,105,110,116,111,32,105,116,115,101,108,102,0 } };
tn_str * t1855 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1852), v0, ((tn_str *)&s1853), v1, ((tn_str *)&s1854) }, 5);
tn_enum * t1856 = tn_alloc(sizeof(V4_1));
t1856->tag = 1;
((V4_1 *)t1856)->f0 = t1855;
return t1856;
}
int32_t t1857 = f_clone(v0, v1);
if ((t1857 == 1)) {
return ((tn_enum *)&tags[0]);
}
tn_enum * t1858 = f_make_dir(v1);
tn_enum * t1859 = t1858;
switch (t1859->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v2 = ((V4_1 *)t1859)->f0;
tn_enum * t1860 = tn_alloc(sizeof(V4_1));
t1860->tag = 1;
((V4_1 *)t1860)->f0 = v2;
return t1860;
break;
}
default: __builtin_unreachable();
}
tn_arr * t1861;
tn_enum * t1862 = f_list_fs(v0);
tn_enum * t1863 = t1862;
switch (t1863->tag) {
case INT64_C(0):
{
v4 = ((V0_0 *)t1863)->f0;
t1861 = v4;
break;
}
case INT64_C(1):
{
v3 = ((V0_1 *)t1863)->f0;
tn_enum * t1864 = tn_alloc(sizeof(V4_1));
t1864->tag = 1;
((V4_1 *)t1864)->f0 = v3;
return t1864;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t1865 = t1861;
int32_t t1866 = t1865->len;
char *m1867 = tn_mark();
for (int64_t it1865 = 0; it1865 < t1866; it1865++) { tn_release(m1867);
v5 = ((tn_str * *)t1865->p)[it1865];
tn_str * t1869 = f_join(v0, v5);
tn_str * t1870 = f_join(v1, v5);
tn_enum * t1871 = f_copy_fs__1(t1869, t1870);
tn_enum * t1872 = t1871;
switch (t1872->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v6 = ((V4_1 *)t1872)->f0;
tn_enum * t1873 = tn_alloc(sizeof(V4_1));
t1873->tag = 1;
((V4_1 *)t1873)->f0 = v6;
return t1873;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m1867);

return ((tn_enum *)&tags[0]);
}
int32_t t1874 = f_copy_core(v0, v1);
if ((t1874 != 0)) {
static const struct { int32_t len; char d[5]; } s1875 = { 4, { 99,111,112,121,0 } };
static const struct { int32_t len; char d[5]; } s1876 = { 4, { 32,116,111,32,0 } };
tn_str * t1877 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s1876), v1 }, 3);
tn_str * t1878 = f_why_core(((tn_str *)&s1875), t1877);
tn_enum * t1879 = tn_alloc(sizeof(V4_1));
t1879->tag = 1;
((V4_1 *)t1879)->f0 = t1878;
return t1879;
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_read_fs(tn_str * v0, int64_t v1, int64_t v2) {
tn_str * v3;
tn_str * t1880 = f_read_core(v1, v2, v0);
v3 = t1880;
int32_t t1881 = f_read_failed();
if ((t1881 != 0)) {
static const struct { int32_t len; char d[5]; } s1882 = { 4, { 114,101,97,100,0 } };
tn_str * t1883 = f_why_core(((tn_str *)&s1882), v0);
tn_enum * t1884 = tn_alloc(sizeof(V6_1));
t1884->tag = 1;
((V6_1 *)t1884)->f0 = t1883;
return t1884;
}
tn_enum * t1885 = tn_alloc(sizeof(V6_0));
t1885->tag = 0;
((V6_0 *)t1885)->f0 = v3;
return t1885;
}
static tn_enum * f_write_fs(tn_str * v0, tn_str * v1) {
int32_t t1886 = v1->len;
int32_t t1887 = f_write_core(v0, v1, ((int64_t)t1886), 0);
if ((t1887 != 0)) {
static const struct { int32_t len; char d[6]; } s1888 = { 5, { 119,114,105,116,101,0 } };
tn_str * t1889 = f_why_core(((tn_str *)&s1888), v0);
tn_enum * t1890 = tn_alloc(sizeof(V4_1));
t1890->tag = 1;
((V4_1 *)t1890)->f0 = t1889;
return t1890;
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_append(tn_str * v0, tn_str * v1) {
int32_t t1891 = v1->len;
int32_t t1892 = f_write_core(v0, v1, ((int64_t)t1891), 1);
if ((t1892 != 0)) {
static const struct { int32_t len; char d[10]; } s1893 = { 9, { 97,112,112,101,110,100,32,116,111,0 } };
tn_str * t1894 = f_why_core(((tn_str *)&s1893), v0);
tn_enum * t1895 = tn_alloc(sizeof(V4_1));
t1895->tag = 1;
((V4_1 *)t1895)->f0 = t1894;
return t1895;
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_rename_fs(tn_str * v0, tn_str * v1) {
int32_t t1896 = f_rename_core(v0, v1);
if ((t1896 != 0)) {
static const struct { int32_t len; char d[7]; } s1897 = { 6, { 114,101,110,97,109,101,0 } };
static const struct { int32_t len; char d[5]; } s1898 = { 4, { 32,116,111,32,0 } };
tn_str * t1899 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s1898), v1 }, 3);
tn_str * t1900 = f_why_core(((tn_str *)&s1897), t1899);
tn_enum * t1901 = tn_alloc(sizeof(V4_1));
t1901->tag = 1;
((V4_1 *)t1901)->f0 = t1900;
return t1901;
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_temp_file(void) {
int32_t t1902 = f_temp(0);
if ((t1902 != 0)) {
static const struct { int32_t len; char d[25]; } s1903 = { 24, { 109,97,107,101,32,97,32,116,101,109,112,111,114,97,114,121,32,102,105,108,101,32,105,110,0 } };
static const struct { int32_t len; char d[21]; } s1904 = { 20, { 116,104,101,32,116,101,109,112,111,114,97,114,121,32,102,111,108,100,101,114,0 } };
tn_str * t1905 = f_why_core(((tn_str *)&s1903), ((tn_str *)&s1904));
tn_enum * t1906 = tn_alloc(sizeof(V6_1));
t1906->tag = 1;
((V6_1 *)t1906)->f0 = t1905;
return t1906;
}
tn_str * t1907 = f_text();
tn_enum * t1908 = tn_alloc(sizeof(V6_0));
t1908->tag = 0;
((V6_0 *)t1908)->f0 = t1907;
return t1908;
}
static tn_enum * f_temp_dir(void) {
int32_t t1909 = f_temp(1);
if ((t1909 != 0)) {
static const struct { int32_t len; char d[27]; } s1910 = { 26, { 109,97,107,101,32,97,32,116,101,109,112,111,114,97,114,121,32,102,111,108,100,101,114,32,105,110,0 } };
static const struct { int32_t len; char d[21]; } s1911 = { 20, { 116,104,101,32,116,101,109,112,111,114,97,114,121,32,102,111,108,100,101,114,0 } };
tn_str * t1912 = f_why_core(((tn_str *)&s1910), ((tn_str *)&s1911));
tn_enum * t1913 = tn_alloc(sizeof(V6_1));
t1913->tag = 1;
((V6_1 *)t1913)->f0 = t1912;
return t1913;
}
tn_str * t1914 = f_text();
tn_enum * t1915 = tn_alloc(sizeof(V6_0));
t1915->tag = 0;
((V6_0 *)t1915)->f0 = t1914;
return t1915;
}
static tn_enum * f_lines_fs(tn_str * v0) {
void * v1;
void * t1916 = f_lines_core(v0);
v1 = t1916;
uint8_t t1917 = f_null(v1);
if (t1917) {
static const struct { int32_t len; char d[5]; } s1918 = { 4, { 114,101,97,100,0 } };
tn_str * t1919 = f_why_core(((tn_str *)&s1918), v0);
tn_enum * t1920 = tn_alloc(sizeof(V7_1));
t1920->tag = 1;
((V7_1 *)t1920)->f0 = t1919;
return t1920;
}
S_2_Lines * t1921 = tn_alloc(sizeof(S_2_Lines));
t1921->f0 = v0;
t1921->f1 = 0;
t1921->f2 = 0;
t1921->f3 = v1;
t1921->f4 = 1;
tn_enum * t1922 = tn_alloc(sizeof(V7_0));
t1922->tag = 0;
((V7_0 *)t1922)->f0 = t1921;
return t1922;
}
static tn_enum * f_next(S_2_Lines * v0) {
int64_t v1;
uint8_t t1923 = v0->f4;
if ((!t1923)) {
return ((tn_enum *)&tags[1]);
}
void * t1924 = v0->f3;
int64_t t1925 = f_next_line(t1924);
v1 = t1925;
if ((v1 >= INT64_C(0))) {
tn_str * t1926 = f_line();
tn_enum * t1927 = tn_alloc(sizeof(V8_0));
t1927->tag = 0;
((V8_0 *)t1927)->f0 = t1926;
return t1927;
}
if ((v1 < INT64_C(-1))) {
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 50331930, v1, 4);
v0->f1 = ((int32_t)v1);
int32_t t1928 = f_last_errno();
v0->f2 = t1928;
}
f_stop(v0);
return ((tn_enum *)&tags[1]);
}
static tn_str * f_err_fs(S_2_Lines * v0) {
tn_str * t1929;
int32_t t1930 = v0->f1;
int32_t t1931 = t1930;
switch (t1931) {
case INT64_C(0):
{
static const struct { int32_t len; char d[1]; } s1932 = { 0, { 0 } };
t1929 = ((tn_str *)&s1932);
break;
}
case INT64_C(-2):
{
static const struct { int32_t len; char d[17]; } s1933 = { 16, { 102,115,58,32,99,97,110,110,111,116,32,114,101,97,100,32,0 } };
tn_str * t1934 = v0->f0;
static const struct { int32_t len; char d[3]; } s1935 = { 2, { 58,32,0 } };
int32_t t1936 = v0->f2;
tn_str * t1937 = f_system(t1936);
tn_str * t1938 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1933), t1934, ((tn_str *)&s1935), t1937 }, 4);
t1929 = t1938;
break;
}
default: {
static const struct { int32_t len; char d[28]; } s1939 = { 27, { 102,115,58,32,122,101,114,111,32,98,121,116,101,32,105,110,32,97,32,108,105,110,101,32,111,102,32,0 } };
tn_str * t1940 = v0->f0;
tn_str * t1941 = tn_concat(((tn_str *)&s1939), t1940);
t1929 = t1941;
break;
}
}
return t1929;
}
static tn_enum * f_ended(S_2_Lines * v0) {
int32_t t1942 = v0->f1;
if ((t1942 != 0)) {
tn_str * t1943 = f_err_fs(v0);
tn_enum * t1944 = tn_alloc(sizeof(V4_1));
t1944->tag = 1;
((V4_1 *)t1944)->f0 = t1943;
return t1944;
}
return ((tn_enum *)&tags[0]);
}
static void f_stop(S_2_Lines * v0) {
uint8_t t1945 = v0->f4;
if (t1945) {
void * t1946 = v0->f3;
f_lines_close(t1946);
v0->f4 = 0;
}
}
static S_3_Node * f__plain(int32_t v0, tn_str * v1) {
tn_arr * t1947 = tn_arr_new(0, 8, 67108895);
tn_arr * t1948 = tn_arr_new(0, 8, 67108895);
S_3_Node * t1949 = tn_alloc(sizeof(S_3_Node));
t1949->f0 = v0;
t1949->f1 = v1;
t1949->f2 = t1947;
t1949->f3 = t1948;
return t1949;
}
static S_3_Node * f_text_of(tn_str * v0) {
S_3_Node * t1950 = f__plain(3, v0);
return t1950;
}
static S_3_Node * f_number_of(int32_t v0) {
tn_str * t1951 = tn_str_int(v0);
S_3_Node * t1952 = f__plain(2, t1951);
return t1952;
}
static S_3_Node * f_new_list(void) {
static const struct { int32_t len; char d[1]; } s1953 = { 0, { 0 } };
S_3_Node * t1954 = f__plain(4, ((tn_str *)&s1953));
return t1954;
}
static S_3_Node * f_new_object(void) {
static const struct { int32_t len; char d[1]; } s1955 = { 0, { 0 } };
S_3_Node * t1956 = f__plain(5, ((tn_str *)&s1955));
return t1956;
}
static int32_t f__place(S_3_Node * v0, tn_str * v1) {
int32_t v2;
tn_arr * t1957 = v0->f2;
int32_t t1958 = t1957->len;
int32_t t1959 = t1958;
tn_arr *r1960 = v0->f2; int64_t l1960 = r1960 ? r1960->len : 0; void *d1960 = r1960 ? r1960->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t1959, l1960), 1, 1.0)) {
for (v2 = 0; v2 < t1959; v2++) { 
tn_str * t1962 = ((tn_str * *)d1960)[(int64_t)v2];
if (((uint8_t)tn_streq(t1962, v1))) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t1959; v2++) { 
tn_arr * t1964 = v0->f2;
int64_t t1965 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1965 >= (uint64_t)t1964->len, 0)) tn_panic(1, 67108916, t1965, t1964->len);
tn_str * t1966 = ((tn_str * *)t1964->p)[t1965];
if (((uint8_t)tn_streq(t1966, v1))) {
return v2;
}
}

}

return (-1);
}
static uint8_t f_has_name(S_3_Node * v0, tn_str * v1) {
int32_t t1967 = f__place(v0, v1);
return (t1967 >= 0);
}
static S_3_Node * f_member(S_3_Node * v0, tn_str * v1) {
int32_t v2;
int32_t t1968 = f__place(v0, v1);
v2 = t1968;
S_3_Node * t1969;
uint8_t t1970 = (v2 < 0);
switch (t1970) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s1971 = { 0, { 0 } };
S_3_Node * t1972 = f__plain(0, ((tn_str *)&s1971));
t1969 = t1972;
break;
}
default: {
tn_arr * t1973 = v0->f3;
int64_t t1974 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1974 >= (uint64_t)t1973->len, 0)) tn_panic(1, 67108927, t1974, t1973->len);
S_3_Node * t1975 = ((S_3_Node * *)t1973->p)[t1974];
t1969 = t1975;
break;
}
}
return t1969;
}
static tn_str * f_text_in(S_3_Node * v0, tn_str * v1, tn_str * v2) {
S_3_Node * v3;
S_3_Node * t1976 = f_member(v0, v1);
v3 = t1976;
tn_str * t1977;
int32_t t1978 = v3->f0;
uint8_t t1979 = (t1978 == 3);
switch (t1979) {
case INT64_C(1):
{
tn_str * t1980 = v3->f1;
t1977 = t1980;
break;
}
default: {
t1977 = v2;
break;
}
}
return t1977;
}
static void f_put(S_3_Node * v0, tn_str * v1, S_3_Node * v2) {
int32_t v3;
int32_t t1981 = f__place(v0, v1);
v3 = t1981;
if ((v3 >= 0)) {
tn_arr * t1982 = v0->f3;
int64_t t1983 = (int64_t)v3;
if (__builtin_expect((uint64_t)t1983 >= (uint64_t)t1982->len, 0)) tn_panic(1, 67108938, t1983, t1982->len);
((S_3_Node * *)t1982->p)[t1983] = v2;
} else {
tn_arr * t1984 = v0->f2;
if (__builtin_expect(t1984->len == t1984->cap, 0)) tn_grow(t1984, 8);
((tn_str * *)t1984->p)[t1984->len++] = v1;
tn_arr * t1985 = v0->f3;
if (__builtin_expect(t1985->len == t1985->cap, 0)) tn_grow(t1985, 8);
((S_3_Node * *)t1985->p)[t1985->len++] = v2;
}
}
static S_3_Node * f_without(S_3_Node * v0, tn_str * v1) {
int32_t v2;
S_3_Node * v3;
int32_t v4;
int32_t t1986 = f__place(v0, v1);
v2 = t1986;
if ((v2 < 0)) {
return v0;
}
S_3_Node * t1987 = f_new_object();
v3 = t1987;
tn_arr * t1988 = v0->f2;
int32_t t1989 = t1988->len;
int32_t t1990 = t1989;
{
for (v4 = 0; v4 < t1990; v4++) { 
if ((v4 != v2)) {
tn_arr * t1992 = v3->f2;
tn_arr * t1993 = v0->f2;
int64_t t1994 = (int64_t)v4;
if (__builtin_expect((uint64_t)t1994 >= (uint64_t)t1993->len, 0)) tn_panic(1, 67108951, t1994, t1993->len);
tn_str * t1995 = ((tn_str * *)t1993->p)[t1994];
if (__builtin_expect(t1992->len == t1992->cap, 0)) tn_grow(t1992, 8);
((tn_str * *)t1992->p)[t1992->len++] = t1995;
tn_arr * t1996 = v3->f3;
tn_arr * t1997 = v0->f3;
int64_t t1998 = (int64_t)v4;
if (__builtin_expect((uint64_t)t1998 >= (uint64_t)t1997->len, 0)) tn_panic(1, 67108952, t1998, t1997->len);
S_3_Node * t1999 = ((S_3_Node * *)t1997->p)[t1998];
if (__builtin_expect(t1996->len == t1996->cap, 0)) tn_grow(t1996, 8);
((S_3_Node * *)t1996->p)[t1996->len++] = t1999;
}
}

}

return v3;
}
static uint8_t f__wrong(S_3__Reader * v0, tn_str * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t2000 = v0->f3;
static const struct { int32_t len; char d[1]; } s2001 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t2000, ((tn_str *)&s2001)))) {
return 0;
}
v2 = 1;
v3 = 1;
int32_t t2002 = v0->f1;
tn_arr * t2003 = v0->f0;
int32_t t2004 = t2003->len;
int32_t t2005 = t2004 < t2002 ? t2004 : t2002;
int32_t t2006 = t2005;
tn_arr *r2007 = v0->f0; int64_t l2007 = r2007 ? r2007->len : 0; void *d2007 = r2007 ? r2007->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t2006, l2007) && tn_counts_in(v2, INT64_C(1), 0, t2006), 1, 1.0)) {
for (v4 = 0; v4 < t2006; v4++) { 
int32_t t2009 = ((tn_u8 *)d2007)[(int64_t)v4];
if ((t2009 == 10)) {
v2 = (v2 + 1);
v3 = 1;
} else {
int32_t t2010; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t2010), 0)) tn_panic(217, 67108970, 0, 0);
v3 = t2010;
}
}
} else {
for (v4 = 0; v4 < t2006; v4++) { 
tn_arr * t2012 = v0->f0;
int64_t t2013 = (int64_t)v4;
if (__builtin_expect((uint64_t)t2013 >= (uint64_t)t2012->len, 0)) tn_panic(1, 67108966, t2013, t2012->len);
int32_t t2014 = ((tn_u8 *)t2012->p)[t2013];
if ((t2014 == 10)) {
int32_t t2015; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t2015), 0)) tn_panic(217, 67108967, 0, 0);
v2 = t2015;
v3 = 1;
} else {
int32_t t2016; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t2016), 0)) tn_panic(217, 67108970, 0, 0);
v3 = t2016;
}
}

}

static const struct { int32_t len; char d[15]; } s2017 = { 14, { 74,83,79,78,32,101,114,114,111,114,32,97,116,32,0 } };
_Alignas(8) char b2018[72];
tn_str * t2019 = tn_str_int_at(b2018, v2);
static const struct { int32_t len; char d[2]; } s2020 = { 1, { 58,0 } };
_Alignas(8) char b2021[72];
tn_str * t2022 = tn_str_int_at(b2021, v3);
static const struct { int32_t len; char d[3]; } s2023 = { 2, { 58,32,0 } };
tn_str * t2024 = tn_concat_n((tn_str *[]){ ((tn_str *)&s2017), t2019, ((tn_str *)&s2020), t2022, ((tn_str *)&s2023), v1 }, 6);
tn_str * t2025 = tn_keep_ks(t2024, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f3), D); }
v0->f3 = t2025;
return 0;
}
static uint8_t f__at(S_3__Reader * v0, int32_t v1) {
int32_t t2026 = v0->f1;
tn_arr * t2027 = v0->f0;
int32_t t2028 = t2027->len;
uint8_t t2029 = (t2026 < t2028);
if (t2029) {
tn_arr * t2030 = v0->f0;
int32_t t2031 = v0->f1;
int64_t t2032 = (int64_t)t2031;
if (__builtin_expect((uint64_t)t2032 >= (uint64_t)t2030->len, 0)) tn_panic(1, 67108978, t2032, t2030->len);
int32_t t2033 = ((tn_u8 *)t2030->p)[t2032];
t2029 = (t2033 == v1);
}
return t2029;
}
static void f__skip(S_3__Reader * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
tn_arr * t2034 = v0->f0;
v1 = t2034;
int32_t t2035 = v0->f1;
v2 = t2035;
int64_t l2036 = v1->len; void *d2036 = v1->p;
for (;;) { 
int32_t t2037 = v1->len;
if (!(v2 < t2037)) break;
int64_t t2039 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2039 >= (uint64_t)l2036, 0)) tn_panic(1, 67108985, t2039, l2036);
int32_t t2040 = ((tn_u8 *)d2036)[t2039];
v3 = t2040;
uint8_t t2041 = (v3 == 32);
if (!t2041) {
t2041 = (v3 == 9);
}
uint8_t t2042 = t2041;
if (!t2042) {
t2042 = (v3 == 10);
}
uint8_t t2043 = t2042;
if (!t2043) {
t2043 = (v3 == 13);
}
if (t2043) {
v2 = (v2 + 1);
} else {
uint8_t t2044 = (v3 == 47);
if (t2044) {
int32_t t2045 = v1->len;
t2044 = ((v2 + 1) < t2045);
}
uint8_t t2046 = t2044;
if (t2046) {
int64_t t2047 = ((int64_t)v2 + (int64_t)1);
if (__builtin_expect((uint64_t)t2047 >= (uint64_t)l2036, 0)) tn_panic(1, 67108988, t2047, l2036);
int32_t t2048 = ((tn_u8 *)d2036)[t2047];
t2046 = (t2048 == 47);
}
if (t2046) {
for (;;) { 
int32_t t2049 = v1->len;
uint8_t t2050 = (v2 < t2049);
if (t2050) {
int64_t t2051 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2051 >= (uint64_t)l2036, 0)) tn_panic(1, 67108989, t2051, l2036);
int32_t t2052 = ((tn_u8 *)d2036)[t2051];
t2050 = (t2052 != 10);
}
if (!t2050) break;
v2 = (v2 + 1);
}


} else {
break;
}
}
}


v0->f1 = v2;
}
static uint8_t f__digit_game_data(int32_t v0) {
uint8_t t2054 = (v0 >= 48);
if (t2054) {
t2054 = (v0 <= 57);
}
return t2054;
}
static int32_t f__hex(int32_t v0) {
uint8_t t2055 = f__digit_game_data(v0);
if (t2055) {
int32_t t2056; if (__builtin_expect(__builtin_sub_overflow(v0, 48, &t2056), 0)) tn_panic(217, 67109002, 0, 0);
return t2056;
}
uint8_t t2057 = (v0 >= 97);
if (t2057) {
t2057 = (v0 <= 102);
}
if (t2057) {
return ((v0 - 97) + 10);
}
int32_t t2058;
uint8_t t2059 = (v0 >= 65);
if (t2059) {
t2059 = (v0 <= 70);
}
uint8_t t2060 = t2059;
switch (t2060) {
case INT64_C(1):
{
int32_t t2061; if (__builtin_expect(__builtin_sub_overflow(v0, 65, &t2061), 0)) tn_panic(217, 67109004, 0, 0);
t2058 = (t2061 + 10);
break;
}
default: {
t2058 = (-1);
break;
}
}
return t2058;
}
static void f__give(S_3__Reader * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t2062 = v0->f4;
int32_t t2063 = v0->f5;
int64_t t2064 = (int64_t)t2063;
if (__builtin_expect((uint64_t)t2064 >= (uint64_t)t2062->len, 0)) tn_panic(1, 67109008, t2064, t2062->len);
((S_3_TextSpot *)t2062->p)[t2064] = ((S_3_TextSpot){ .f0 = v1, .f1 = v2, .f2 = v3, .f3 = v4 });
int32_t t2065 = v0->f5;
int32_t t2066; if (__builtin_expect(__builtin_add_overflow(t2065, 1, &t2066), 0)) tn_panic(217, 67109009, 0, 0);
v0->f5 = t2066;
}
static uint8_t f__string(S_3__Reader * v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t2067 = v0->f0;
v2 = t2067;
int32_t t2068 = v0->f1;
int32_t t2069; if (__builtin_expect(__builtin_add_overflow(t2068, 1, &t2069), 0)) tn_panic(217, 67109015, 0, 0);
v3 = t2069;
v4 = v3;
for (;;) { 
int32_t t2070 = v2->len;
uint8_t t2071 = (v4 < t2070);
if (t2071) {
int64_t t2072 = (int64_t)v4;
if (__builtin_expect((uint64_t)t2072 >= (uint64_t)v2->len, 0)) tn_panic(1, 67109017, t2072, v2->len);
int32_t t2073 = ((tn_u8 *)v2->p)[t2072];
t2071 = (t2073 != 34);
}
uint8_t t2074 = t2071;
if (t2074) {
int64_t t2075 = (int64_t)v4;
if (__builtin_expect((uint64_t)t2075 >= (uint64_t)v2->len, 0)) tn_panic(1, 67109017, t2075, v2->len);
int32_t t2076 = ((tn_u8 *)v2->p)[t2075];
t2074 = (t2076 != 92);
}
if (!t2074) break;
v4 = (v4 + 1);
}


int32_t t2078 = v2->len;
uint8_t t2079 = (v4 < t2078);
if (t2079) {
int64_t t2080 = (int64_t)v4;
if (__builtin_expect((uint64_t)t2080 >= (uint64_t)v2->len, 0)) tn_panic(1, 67109018, t2080, v2->len);
int32_t t2081 = ((tn_u8 *)v2->p)[t2080];
t2079 = (t2081 == 92);
}
if (t2079) {
tn_ks = ks; tn_ksd = 0;
uint8_t t2082 = f__escaped_string(v0, v1, v3, v4);
return t2082;
}
v0->f1 = v4;
int32_t t2083 = v2->len;
if ((v4 >= t2083)) {
static const struct { int32_t len; char d[20]; } s2084 = { 19, { 117,110,116,101,114,109,105,110,97,116,101,100,32,115,116,114,105,110,103,0 } };
tn_ks = ks; tn_ksd = 0;
uint8_t t2085 = f__wrong(v0, ((tn_str *)&s2084));
return t2085;
}
v0->f1 = (v4 + 1);
tn_ks = ks; tn_ksd = 0;
f__give(v0, v1, v3, v4, 0);
return 1;
}
static uint8_t f__escaped_string(S_3__Reader * v0, int32_t v1, int32_t v2, int32_t v3) {
tn_arr * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t2086 = v0->f0;
v4 = t2086;
tn_arr * t2087 = v0->f6;
v5 = t2087;
int32_t t2088 = v0->f7;
v6 = t2088;
v7 = v6;
int32_t t2089 = v3;
int64_t l2090 = v5->len; void *d2090 = v5->p;
int64_t l2091 = v4->len; void *d2091 = v4->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v2, t2089, l2091) && tn_counts_in(v7, INT64_C(1), v2, t2089), 1, 1.0)) {
for (v8 = v2; v8 < t2089; v8++) { 
int64_t t2093 = (int64_t)v7;
int32_t t2094 = ((tn_u8 *)d2091)[(int64_t)v8];
if (__builtin_expect((uint64_t)t2093 >= (uint64_t)l2090, 0)) tn_panic(1, 67109034, t2093, l2090);
((tn_u8 *)d2090)[t2093] = t2094;
v7 = (v7 + 1);
}
} else {
for (v8 = v2; v8 < t2089; v8++) { 
int64_t t2096 = (int64_t)v7;
int64_t t2097 = (int64_t)v8;
if (__builtin_expect((uint64_t)t2097 >= (uint64_t)l2091, 0)) tn_panic(1, 67109034, t2097, l2091);
int32_t t2098 = ((tn_u8 *)d2091)[t2097];
if (__builtin_expect((uint64_t)t2096 >= (uint64_t)l2090, 0)) tn_panic(1, 67109034, t2096, l2090);
((tn_u8 *)d2090)[t2096] = t2098;
int32_t t2099; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t2099), 0)) tn_panic(217, 67109035, 0, 0);
v7 = t2099;
}

}

v9 = v3;
int64_t l2100 = v4->len; void *d2100 = v4->p;
int64_t l2101 = v5->len; void *d2101 = v5->p;
tn_side sv0; tn_side_enter(&sv0);
char *m2102 = tn_mark();
for (;;) { tn_release(m2102);
int32_t t2103 = v4->len;
if (!(v9 < t2103)) break;
int64_t t2105 = (int64_t)v9;
if (__builtin_expect((uint64_t)t2105 >= (uint64_t)l2100, 0)) tn_panic(1, 67109039, t2105, l2100);
int32_t t2106 = ((tn_u8 *)d2100)[t2105];
v10 = t2106;
if ((v10 == 34)) {
break;
}
v9 = (v9 + 1);
if ((v10 != 92)) {
int64_t t2107 = (int64_t)v7;
if (__builtin_expect((uint64_t)t2107 >= (uint64_t)l2101, 0)) tn_panic(1, 67109043, t2107, l2101);
((tn_u8 *)d2101)[t2107] = v10;
int32_t t2108; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t2108), 0)) tn_panic(217, 67109044, 0, 0);
v7 = t2108;
continue;
}
v0->f1 = v9;
int32_t t2109 = v4->len;
if ((v9 >= t2109)) {
static const struct { int32_t len; char d[11]; } s2110 = { 10, { 98,97,100,32,101,115,99,97,112,101,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t2111 = f__wrong(v0, ((tn_str *)&s2110));
uint8_t t2112 = t2111;
tn_side_exit(&sv0);
return t2112;
}
int64_t t2113 = (int64_t)v9;
if (__builtin_expect((uint64_t)t2113 >= (uint64_t)l2100, 0)) tn_panic(1, 67109049, t2113, l2100);
int32_t t2114 = ((tn_u8 *)d2100)[t2113];
v11 = t2114;
v9 = (v9 + 1);
if ((v11 != 117)) {
int64_t t2115 = (int64_t)v7;
int32_t t2116;
uint8_t t2117 = (v11 == 110);
switch (t2117) {
case INT64_C(1):
{
t2116 = 10;
break;
}
default: {
int32_t t2118;
uint8_t t2119 = (v11 == 116);
switch (t2119) {
case INT64_C(1):
{
t2118 = 9;
break;
}
default: {
int32_t t2120;
uint8_t t2121 = (v11 == 114);
switch (t2121) {
case INT64_C(1):
{
t2120 = 13;
break;
}
default: {
int32_t t2122;
uint8_t t2123 = (v11 == 98);
switch (t2123) {
case INT64_C(1):
{
t2122 = 8;
break;
}
default: {
int32_t t2124;
uint8_t t2125 = (v11 == 102);
switch (t2125) {
case INT64_C(1):
{
t2124 = 12;
break;
}
default: {
t2124 = v11;
break;
}
}
t2122 = t2124;
break;
}
}
t2120 = t2122;
break;
}
}
t2118 = t2120;
break;
}
}
t2116 = t2118;
break;
}
}
if (__builtin_expect((uint8_t)t2116 != t2116, 0)) tn_panic(17, 67109052, t2116, 1);
if (__builtin_expect((uint64_t)t2115 >= (uint64_t)l2101, 0)) tn_panic(1, 67109052, t2115, l2101);
((tn_u8 *)d2101)[t2115] = t2116;
int32_t t2126; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t2126), 0)) tn_panic(217, 67109053, 0, 0);
v7 = t2126;
continue;
}
v0->f1 = v9;
v12 = 0;
tn_side sv1; tn_side_enter(&sv1);
char *m2127 = tn_mark();
int64_t t2128 = v9;
int64_t t2129 = INT64_C(0) + t2128;
if (__builtin_expect_with_probability(tn_fits_int(t2129, 0, 4) && tn_fits(t2129, 0, 4, l2100), 1, 1.0)) {
for (v13 = 0; v13 < 4; v13++) { tn_release(m2127);
int32_t t2131;
int32_t t2132; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t2132), 0)) tn_panic(217, 67109059, 0, 0);
int32_t t2133 = v4->len;
uint8_t t2134 = (t2132 <= t2133);
switch (t2134) {
case INT64_C(1):
{
int32_t t2135 = ((tn_u8 *)d2100)[((int64_t)v9 + (int64_t)v13)];
int32_t t2136 = f__hex(t2135);
t2131 = t2136;
break;
}
default: {
t2131 = (-1);
break;
}
}
v14 = t2131;
if ((v14 < 0)) {
static const struct { int32_t len; char d[14]; } s2137 = { 13, { 98,97,100,32,92,117,32,101,115,99,97,112,101,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t2138 = f__wrong(v0, ((tn_str *)&s2137));
uint8_t t2139 = t2138;
tn_side_exit(&sv1);
tn_side_exit(&sv0);
return t2139;
}
int32_t t2140; if (__builtin_expect(__builtin_mul_overflow(v12, 16, &t2140), 0)) tn_panic(217, 67109061, 0, 0);
int32_t t2141; if (__builtin_expect(__builtin_add_overflow(t2140, v14, &t2141), 0)) tn_panic(217, 67109061, 0, 0);
v12 = t2141;
}
} else {
for (v13 = 0; v13 < 4; v13++) { tn_release(m2127);
int32_t t2143;
int32_t t2144; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t2144), 0)) tn_panic(217, 67109059, 0, 0);
int32_t t2145 = v4->len;
uint8_t t2146 = (t2144 <= t2145);
switch (t2146) {
case INT64_C(1):
{
int32_t t2147; if (__builtin_expect(__builtin_add_overflow(v9, v13, &t2147), 0)) tn_panic(217, 67109059, 0, 0);
int64_t t2148 = (int64_t)t2147;
if (__builtin_expect((uint64_t)t2148 >= (uint64_t)l2100, 0)) tn_panic(1, 67109059, t2148, l2100);
int32_t t2149 = ((tn_u8 *)d2100)[t2148];
int32_t t2150 = f__hex(t2149);
t2143 = t2150;
break;
}
default: {
t2143 = (-1);
break;
}
}
v14 = t2143;
if ((v14 < 0)) {
static const struct { int32_t len; char d[14]; } s2151 = { 13, { 98,97,100,32,92,117,32,101,115,99,97,112,101,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t2152 = f__wrong(v0, ((tn_str *)&s2151));
uint8_t t2153 = t2152;
tn_side_exit(&sv1);
tn_side_exit(&sv0);
return t2153;
}
int32_t t2154; if (__builtin_expect(__builtin_mul_overflow(v12, 16, &t2154), 0)) tn_panic(217, 67109061, 0, 0);
int32_t t2155; if (__builtin_expect(__builtin_add_overflow(t2154, v14, &t2155), 0)) tn_panic(217, 67109061, 0, 0);
v12 = t2155;
}
tn_release(m2127);
}
tn_side_exit(&sv1);
int32_t t2156; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t2156), 0)) tn_panic(217, 67109063, 0, 0);
v9 = t2156;
if ((v12 >= 2048)) {
int64_t t2157 = (int64_t)v7;
int32_t t2158 = (224 | (v12 >> (12 & 31)));
if (__builtin_expect((uint8_t)t2158 != t2158, 0)) tn_panic(17, 67109065, t2158, 1);
if (__builtin_expect((uint64_t)t2157 >= (uint64_t)l2101, 0)) tn_panic(1, 67109065, t2157, l2101);
((tn_u8 *)d2101)[t2157] = t2158;
int32_t t2159; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t2159), 0)) tn_panic(217, 67109066, 0, 0);
int64_t t2160 = (int64_t)t2159;
if (__builtin_expect((uint64_t)t2160 >= (uint64_t)l2101, 0)) tn_panic(1, 67109066, t2160, l2101);
((tn_u8 *)d2101)[t2160] = (128 | ((v12 >> (6 & 31)) & 63));
int32_t t2161; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t2161), 0)) tn_panic(217, 67109067, 0, 0);
v7 = t2161;
} else {
if ((v12 >= 128)) {
int64_t t2162 = (int64_t)v7;
if (__builtin_expect((uint64_t)t2162 >= (uint64_t)l2101, 0)) tn_panic(1, 67109069, t2162, l2101);
((tn_u8 *)d2101)[t2162] = (192 | (v12 >> (6 & 31)));
int32_t t2163; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t2163), 0)) tn_panic(217, 67109070, 0, 0);
v7 = t2163;
}
}
int64_t t2164 = (int64_t)v7;
int32_t t2165;
uint8_t t2166 = (v12 < 128);
switch (t2166) {
case INT64_C(1):
{
t2165 = v12;
break;
}
default: {
t2165 = (128 | (v12 & 63));
break;
}
}
if (__builtin_expect((uint8_t)t2165 != t2165, 0)) tn_panic(17, 67109072, t2165, 1);
if (__builtin_expect((uint64_t)t2164 >= (uint64_t)l2101, 0)) tn_panic(1, 67109072, t2164, l2101);
((tn_u8 *)d2101)[t2164] = t2165;
int32_t t2167; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t2167), 0)) tn_panic(217, 67109073, 0, 0);
v7 = t2167;
}
tn_release(m2102);
tn_side_exit(&sv0);
v0->f1 = v9;
int32_t t2168 = v4->len;
if ((v9 >= t2168)) {
static const struct { int32_t len; char d[20]; } s2169 = { 19, { 117,110,116,101,114,109,105,110,97,116,101,100,32,115,116,114,105,110,103,0 } };
tn_ks = ks; tn_ksd = 0;
uint8_t t2170 = f__wrong(v0, ((tn_str *)&s2169));
return t2170;
}
v0->f1 = (v9 + 1);
v0->f7 = v7;
tn_ks = ks; tn_ksd = 0;
f__give(v0, v1, v6, v7, 1);
return 1;
}
static uint8_t f__word(S_3__Reader * v0, tn_str * v1) {
int32_t v2;
int32_t t2171 = v0->f1;
int32_t t2172 = v1->len;
int32_t t2173; if (__builtin_expect(__builtin_add_overflow(t2171, t2172, &t2173), 0)) tn_panic(217, 67109084, 0, 0);
tn_arr * t2174 = v0->f0;
int32_t t2175 = t2174->len;
if ((t2173 > t2175)) {
return 0;
}
int32_t t2176 = v1->len;
int32_t t2177 = t2176;
{
for (v2 = 0; v2 < t2177; v2++) { 
tn_arr * t2179 = v0->f0;
int32_t t2180 = v0->f1;
int32_t t2181; if (__builtin_expect(__builtin_add_overflow(t2180, v2, &t2181), 0)) tn_panic(217, 67109086, 0, 0);
int64_t t2182 = (int64_t)t2181;
if (__builtin_expect((uint64_t)t2182 >= (uint64_t)t2179->len, 0)) tn_panic(1, 67109086, t2182, t2179->len);
int32_t t2183 = ((tn_u8 *)t2179->p)[t2182];
int64_t t2184 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2184 >= (uint64_t)v1->len, 0)) tn_panic(1, 67109086, t2184, v1->len);
int32_t t2185 = (uint8_t)v1->d[t2184];
if ((t2183 != t2185)) {
return 0;
}
}

}

int32_t t2186 = v0->f1;
int32_t t2187 = v1->len;
int32_t t2188; if (__builtin_expect(__builtin_add_overflow(t2186, t2187, &t2188), 0)) tn_panic(217, 67109088, 0, 0);
v0->f1 = t2188;
return 1;
}
static uint8_t f__value(S_3__Reader * v0) {
int32_t v1;
int32_t v2;
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f__skip(v0);
int32_t t2189 = v0->f1;
tn_arr * t2190 = v0->f0;
int32_t t2191 = t2190->len;
if ((t2189 >= t2191)) {
static const struct { int32_t len; char d[15]; } s2192 = { 14, { 117,110,101,120,112,101,99,116,101,100,32,101,110,100,0 } };
tn_ks = ks; tn_ksd = 0;
uint8_t t2193 = f__wrong(v0, ((tn_str *)&s2192));
return t2193;
}
tn_arr * t2194 = v0->f0;
int32_t t2195 = v0->f1;
int64_t t2196 = (int64_t)t2195;
if (__builtin_expect((uint64_t)t2196 >= (uint64_t)t2194->len, 0)) tn_panic(1, 67109095, t2196, t2194->len);
int32_t t2197 = ((tn_u8 *)t2194->p)[t2196];
v1 = t2197;
uint8_t t2198 = (v1 == 123);
if (!t2198) {
t2198 = (v1 == 91);
}
if (t2198) {
int32_t t2199;
uint8_t t2200 = (v1 == 123);
switch (t2200) {
case INT64_C(1):
{
t2199 = 5;
break;
}
default: {
t2199 = 4;
break;
}
}
tn_ks = ks; tn_ksd = 0;
uint8_t t2201 = f__many(v0, t2199);
return t2201;
}
if ((v1 == 34)) {
tn_ks = ks; tn_ksd = 0;
uint8_t t2202 = f__string(v0, 3);
return t2202;
}
int32_t t2203 = v0->f1;
v2 = t2203;
uint8_t t2204 = f__digit_game_data(v1);
uint8_t t2205 = t2204;
if (!t2205) {
t2205 = (v1 == 45);
}
if (t2205) {
tn_arr * t2206 = v0->f0;
v3 = t2206;
int32_t t2207; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t2207), 0)) tn_panic(217, 67109101, 0, 0);
v4 = t2207;
int64_t l2208 = v3->len; void *d2208 = v3->p;
for (;;) { 
int32_t t2209 = v3->len;
if (!(v4 < t2209)) break;
int64_t t2211 = (int64_t)v4;
if (__builtin_expect((uint64_t)t2211 >= (uint64_t)l2208, 0)) tn_panic(1, 67109103, t2211, l2208);
int32_t t2212 = ((tn_u8 *)d2208)[t2211];
v5 = t2212;
uint8_t t2213 = f__digit_game_data(v5);
uint8_t t2214 = (!t2213);
if (t2214) {
t2214 = (v5 != 46);
}
uint8_t t2215 = t2214;
if (t2215) {
t2215 = (v5 != 101);
}
uint8_t t2216 = t2215;
if (t2216) {
t2216 = (v5 != 69);
}
uint8_t t2217 = t2216;
if (t2217) {
t2217 = (v5 != 43);
}
uint8_t t2218 = t2217;
if (t2218) {
t2218 = (v5 != 45);
}
if (t2218) {
break;
}
v4 = (v4 + 1);
}


v0->f1 = v4;
tn_ks = ks; tn_ksd = 0;
f__give(v0, 2, v2, v4, 0);
} else {
uint8_t t2219 = (v1 == 116);
if (t2219) {
static const struct { int32_t len; char d[5]; } s2220 = { 4, { 116,114,117,101,0 } };
uint8_t t2221 = f__word(v0, ((tn_str *)&s2220));
t2219 = t2221;
}
uint8_t t2222 = t2219;
if (!t2222) {
uint8_t t2223 = (v1 == 102);
if (t2223) {
static const struct { int32_t len; char d[6]; } s2224 = { 5, { 102,97,108,115,101,0 } };
uint8_t t2225 = f__word(v0, ((tn_str *)&s2224));
t2223 = t2225;
}
t2222 = t2223;
}
if (t2222) {
int32_t t2226 = v0->f1;
tn_ks = ks; tn_ksd = 0;
f__give(v0, 1, v2, t2226, 0);
} else {
uint8_t t2227 = (v1 == 110);
if (t2227) {
static const struct { int32_t len; char d[5]; } s2228 = { 4, { 110,117,108,108,0 } };
uint8_t t2229 = f__word(v0, ((tn_str *)&s2228));
t2227 = t2229;
}
if (t2227) {
tn_ks = ks; tn_ksd = 0;
f__give(v0, 0, v2, v2, 0);
} else {
static const struct { int32_t len; char d[23]; } s2230 = { 22, { 117,110,101,120,112,101,99,116,101,100,32,99,104,97,114,97,99,116,101,114,32,39,0 } };
tn_str * t2231 = tn_chr(v1, 67109114);
static const struct { int32_t len; char d[2]; } s2232 = { 1, { 39,0 } };
tn_str * t2233 = tn_concat_n((tn_str *[]){ ((tn_str *)&s2230), t2231, ((tn_str *)&s2232) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t2234 = f__wrong(v0, t2233);
return t2234;
}
}
}
return 1;
}
static uint8_t f__many(S_3__Reader * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t2235 = v0->f2;
if ((t2235 >= 256)) {
static const struct { int32_t len; char d[21]; } s2236 = { 20, { 110,101,115,116,105,110,103,32,100,101,101,112,101,114,32,116,104,97,110,32,0 } };
_Alignas(8) char b2237[72];
tn_str * t2238 = tn_str_int_at(b2237, 256);
static const struct { int32_t len; char d[8]; } s2239 = { 7, { 32,108,101,118,101,108,115,0 } };
tn_str * t2240 = tn_concat_n((tn_str *[]){ ((tn_str *)&s2236), t2238, ((tn_str *)&s2239) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t2241 = f__wrong(v0, t2240);
return t2241;
}
int32_t t2242 = v0->f5;
v2 = t2242;
v3 = 0;
int32_t t2243 = v0->f1;
int32_t t2244 = v0->f1;
tn_ks = ks; tn_ksd = 0;
f__give(v0, v1, t2243, t2244, 0);
int32_t t2245;
uint8_t t2246 = (v1 == 5);
switch (t2246) {
case INT64_C(1):
{
t2245 = 125;
break;
}
default: {
t2245 = 93;
break;
}
}
v4 = t2245;
int32_t t2247 = v0->f2;
int32_t t2248; if (__builtin_expect(__builtin_add_overflow(t2247, 1, &t2248), 0)) tn_panic(217, 67109126, 0, 0);
v0->f2 = t2248;
int32_t t2249 = v0->f1;
int32_t t2250; if (__builtin_expect(__builtin_add_overflow(t2249, 1, &t2250), 0)) tn_panic(217, 67109127, 0, 0);
v0->f1 = t2250;
f__skip(v0);
tn_side sv0; tn_side_enter(&sv0);
char *m2251 = tn_mark();
for (;;) { tn_release(m2251);
uint8_t t2252 = f__at(v0, v4);
if (!(!t2252)) break;
if ((v1 == 5)) {
uint8_t t2254 = f__at(v0, 34);
if ((!t2254)) {
static const struct { int32_t len; char d[13]; } s2255 = { 12, { 101,120,112,101,99,116,101,100,32,107,101,121,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t2256 = f__wrong(v0, ((tn_str *)&s2255));
uint8_t t2257 = t2256;
tn_side_exit(&sv0);
return t2257;
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t2258 = f__string(v0, 6);
if ((!t2258)) {
uint8_t t2259 = 0;
tn_side_exit(&sv0);
return t2259;
}
f__skip(v0);
uint8_t t2260 = f__at(v0, 58);
if ((!t2260)) {
static const struct { int32_t len; char d[13]; } s2261 = { 12, { 101,120,112,101,99,116,101,100,32,39,58,39,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t2262 = f__wrong(v0, ((tn_str *)&s2261));
uint8_t t2263 = t2262;
tn_side_exit(&sv0);
return t2263;
}
int32_t t2264 = v0->f1;
int32_t t2265; if (__builtin_expect(__builtin_add_overflow(t2264, 1, &t2265), 0)) tn_panic(217, 67109135, 0, 0);
v0->f1 = t2265;
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t2266 = f__value(v0);
if ((!t2266)) {
uint8_t t2267 = 0;
tn_side_exit(&sv0);
return t2267;
}
int32_t t2268; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t2268), 0)) tn_panic(217, 67109138, 0, 0);
v3 = t2268;
f__skip(v0);
uint8_t t2269 = f__at(v0, 44);
if (t2269) {
int32_t t2270 = v0->f1;
int32_t t2271; if (__builtin_expect(__builtin_add_overflow(t2270, 1, &t2271), 0)) tn_panic(217, 67109141, 0, 0);
v0->f1 = t2271;
f__skip(v0);
uint8_t t2272 = (v1 == 4);
if (t2272) {
int32_t t2273 = v0->f1;
tn_arr * t2274 = v0->f0;
int32_t t2275 = t2274->len;
t2272 = (t2273 >= t2275);
}
if (t2272) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t2276 = f__value(v0);
uint8_t t2277 = t2276;
tn_side_exit(&sv0);
return t2277;
}
} else {
uint8_t t2278 = f__at(v0, v4);
if ((!t2278)) {
static const struct { int32_t len; char d[18]; } s2279 = { 17, { 101,120,112,101,99,116,101,100,32,39,44,39,32,111,114,32,39,0 } };
tn_str * t2280 = tn_chr(v4, 67109146);
static const struct { int32_t len; char d[2]; } s2281 = { 1, { 39,0 } };
tn_str * t2282 = tn_concat_n((tn_str *[]){ ((tn_str *)&s2279), t2280, ((tn_str *)&s2281) }, 3);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t2283 = f__wrong(v0, t2282);
uint8_t t2284 = t2283;
tn_side_exit(&sv0);
return t2284;
}
}
}
tn_release(m2251);
tn_side_exit(&sv0);
int32_t t2285 = v0->f2;
int32_t t2286; if (__builtin_expect(__builtin_sub_overflow(t2285, 1, &t2286), 0)) tn_panic(217, 67109149, 0, 0);
v0->f2 = t2286;
int32_t t2287 = v0->f1;
int32_t t2288; if (__builtin_expect(__builtin_add_overflow(t2287, 1, &t2288), 0)) tn_panic(217, 67109150, 0, 0);
v0->f1 = t2288;
tn_arr * t2289 = v0->f4;
int64_t t2290 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2290 >= (uint64_t)t2289->len, 0)) tn_panic(1, 67109151, t2290, t2289->len);
((S_3_TextSpot *)t2289->p)[t2290].f3 = v3;
return 1;
}
static tn_arr * f__bytes(tn_str * v0) {
tn_arr * v1;
int32_t v2;
int32_t t2291 = v0->len;
tn_arr * t2292 = tn_arr_fill(t2291, &(uint8_t){ 0 }, 1, 67109156);
v1 = t2292;
int32_t t2293 = v0->len;
int32_t t2294 = t2293;
int64_t l2295 = v1->len; void *d2295 = v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t2294, l2295), 1, 1.0)) {
for (v2 = 0; v2 < t2294; v2++) { 
int64_t t2297 = (int64_t)v2;
int64_t t2298 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2298 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109157, t2298, v0->len);
int32_t t2299 = (uint8_t)v0->d[t2298];
((tn_u8 *)d2295)[t2297] = t2299;
}
} else {
for (v2 = 0; v2 < t2294; v2++) { 
int64_t t2301 = (int64_t)v2;
int64_t t2302 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2302 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109157, t2302, v0->len);
int32_t t2303 = (uint8_t)v0->d[t2302];
if (__builtin_expect((uint64_t)t2301 >= (uint64_t)l2295, 0)) tn_panic(1, 67109157, t2301, l2295);
((tn_u8 *)d2295)[t2301] = t2303;
}

}

return v1;
}
static int32_t f_most_rows(int32_t v0) {
return (((v0 / 2) + 256) + 2);
}
static tn_str * f_scan(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
S_3__Reader * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[1]; } s2304 = { 0, { 0 } };
S_3__Reader * t2305 = tn_alloc(sizeof(S_3__Reader));
t2305->f0 = v0;
t2305->f1 = 0;
t2305->f2 = 0;
t2305->f3 = ((tn_str *)&s2304);
t2305->f4 = v1;
t2305->f5 = 0;
t2305->f6 = v2;
t2305->f7 = 0;
v3 = t2305;
tn_ks = ks; tn_ksd = 0;
uint8_t t2306 = f__value(v3);
if (t2306) {
f__skip(v3);
int32_t t2307 = v3->f1;
int32_t t2308 = v0->len;
if ((t2307 != t2308)) {
static const struct { int32_t len; char d[20]; } s2309 = { 19, { 116,114,97,105,108,105,110,103,32,99,104,97,114,97,99,116,101,114,115,0 } };
tn_ks = ks; tn_ksd = 0;
uint8_t t2310 = f__wrong(v3, ((tn_str *)&s2309));
}
}
tn_str * t2311 = v3->f3;
return t2311;
}
static tn_str * f__text(S_3__Builder * v0) {
S_3_TextSpot v1;
tn_arr * t2312 = v0->f2;
int32_t t2313 = v0->f3;
int64_t t2314 = (int64_t)t2313;
if (__builtin_expect((uint64_t)t2314 >= (uint64_t)t2312->len, 0)) tn_panic(1, 67109178, t2314, t2312->len);
S_3_TextSpot t2315 = ((S_3_TextSpot *)t2312->p)[t2314];
v1 = t2315;
int32_t t2316 = v0->f3;
int32_t t2317; if (__builtin_expect(__builtin_add_overflow(t2316, 1, &t2317), 0)) tn_panic(217, 67109179, 0, 0);
v0->f3 = t2317;
tn_arr * t2318;
int32_t t2319 = v1.f3;
uint8_t t2320 = (t2319 > 0);
switch (t2320) {
case INT64_C(1):
{
tn_arr * t2321 = v0->f1;
t2318 = t2321;
break;
}
default: {
tn_arr * t2322 = v0->f0;
t2318 = t2322;
break;
}
}
int32_t t2323 = v1.f1;
int32_t t2324 = v1.f2;
tn_arr * t2325 = tn_arr_slice(t2318, t2323, (int64_t)t2324, 1, 67109180);
tn_str * t2326 = tn_str_bytes(t2325);
return t2326;
}
static __attribute__((always_inline)) inline S_3_Node * f__node__6(S_3__Builder * v0) {
S_3_TextSpot v1;
S_3_Node * v2;
int32_t v3;
tn_arr * t2327 = v0->f2;
int32_t t2328 = v0->f3;
int64_t t2329 = (int64_t)t2328;
if (__builtin_expect((uint64_t)t2329 >= (uint64_t)t2327->len, 0)) tn_panic(1, 67109184, t2329, t2327->len);
S_3_TextSpot t2330 = ((S_3_TextSpot *)t2327->p)[t2329];
v1 = t2330;
int32_t t2331 = v1.f0;
if ((t2331 < 4)) {
int32_t t2332 = v1.f0;
tn_str * t2333 = f__text(v0);
S_3_Node * t2334 = f__plain(t2332, t2333);
return t2334;
}
int32_t t2335 = v0->f3;
int32_t t2336; if (__builtin_expect(__builtin_add_overflow(t2335, 1, &t2336), 0)) tn_panic(217, 67109186, 0, 0);
v0->f3 = t2336;
int32_t t2337 = v1.f0;
static const struct { int32_t len; char d[1]; } s2338 = { 0, { 0 } };
S_3_Node * t2339 = f__plain(t2337, ((tn_str *)&s2338));
v2 = t2339;
int32_t t2340 = v1.f3;
int32_t t2341 = t2340;
{
for (v3 = 0; v3 < t2341; v3++) { 
int32_t t2343 = v1.f0;
if ((t2343 == 5)) {
tn_arr * t2344 = v2->f2;
tn_str * t2345 = f__text(v0);
if (__builtin_expect(t2344->len == t2344->cap, 0)) tn_grow(t2344, 8);
((tn_str * *)t2344->p)[t2344->len++] = t2345;
}
tn_arr * t2346 = v2->f3;
S_3_Node * t2347 = f__node(v0);
if (__builtin_expect(t2346->len == t2346->cap, 0)) tn_grow(t2346, 8);
((S_3_Node * *)t2346->p)[t2346->len++] = t2347;
}

}

return v2;
}
static __attribute__((always_inline)) inline S_3_Node * f__node__5(S_3__Builder * v0) {
S_3_TextSpot v1;
S_3_Node * v2;
int32_t v3;
tn_arr * t2348 = v0->f2;
int32_t t2349 = v0->f3;
int64_t t2350 = (int64_t)t2349;
if (__builtin_expect((uint64_t)t2350 >= (uint64_t)t2348->len, 0)) tn_panic(1, 67109184, t2350, t2348->len);
S_3_TextSpot t2351 = ((S_3_TextSpot *)t2348->p)[t2350];
v1 = t2351;
int32_t t2352 = v1.f0;
if ((t2352 < 4)) {
int32_t t2353 = v1.f0;
tn_str * t2354 = f__text(v0);
S_3_Node * t2355 = f__plain(t2353, t2354);
return t2355;
}
int32_t t2356 = v0->f3;
int32_t t2357; if (__builtin_expect(__builtin_add_overflow(t2356, 1, &t2357), 0)) tn_panic(217, 67109186, 0, 0);
v0->f3 = t2357;
int32_t t2358 = v1.f0;
static const struct { int32_t len; char d[1]; } s2359 = { 0, { 0 } };
S_3_Node * t2360 = f__plain(t2358, ((tn_str *)&s2359));
v2 = t2360;
int32_t t2361 = v1.f3;
int32_t t2362 = t2361;
{
for (v3 = 0; v3 < t2362; v3++) { 
int32_t t2364 = v1.f0;
if ((t2364 == 5)) {
tn_arr * t2365 = v2->f2;
tn_str * t2366 = f__text(v0);
if (__builtin_expect(t2365->len == t2365->cap, 0)) tn_grow(t2365, 8);
((tn_str * *)t2365->p)[t2365->len++] = t2366;
}
tn_arr * t2367 = v2->f3;
S_3_Node * t2368 = f__node__6(v0);
if (__builtin_expect(t2367->len == t2367->cap, 0)) tn_grow(t2367, 8);
((S_3_Node * *)t2367->p)[t2367->len++] = t2368;
}

}

return v2;
}
static __attribute__((always_inline)) inline S_3_Node * f__node__4(S_3__Builder * v0) {
S_3_TextSpot v1;
S_3_Node * v2;
int32_t v3;
tn_arr * t2369 = v0->f2;
int32_t t2370 = v0->f3;
int64_t t2371 = (int64_t)t2370;
if (__builtin_expect((uint64_t)t2371 >= (uint64_t)t2369->len, 0)) tn_panic(1, 67109184, t2371, t2369->len);
S_3_TextSpot t2372 = ((S_3_TextSpot *)t2369->p)[t2371];
v1 = t2372;
int32_t t2373 = v1.f0;
if ((t2373 < 4)) {
int32_t t2374 = v1.f0;
tn_str * t2375 = f__text(v0);
S_3_Node * t2376 = f__plain(t2374, t2375);
return t2376;
}
int32_t t2377 = v0->f3;
int32_t t2378; if (__builtin_expect(__builtin_add_overflow(t2377, 1, &t2378), 0)) tn_panic(217, 67109186, 0, 0);
v0->f3 = t2378;
int32_t t2379 = v1.f0;
static const struct { int32_t len; char d[1]; } s2380 = { 0, { 0 } };
S_3_Node * t2381 = f__plain(t2379, ((tn_str *)&s2380));
v2 = t2381;
int32_t t2382 = v1.f3;
int32_t t2383 = t2382;
{
for (v3 = 0; v3 < t2383; v3++) { 
int32_t t2385 = v1.f0;
if ((t2385 == 5)) {
tn_arr * t2386 = v2->f2;
tn_str * t2387 = f__text(v0);
if (__builtin_expect(t2386->len == t2386->cap, 0)) tn_grow(t2386, 8);
((tn_str * *)t2386->p)[t2386->len++] = t2387;
}
tn_arr * t2388 = v2->f3;
S_3_Node * t2389 = f__node__5(v0);
if (__builtin_expect(t2388->len == t2388->cap, 0)) tn_grow(t2388, 8);
((S_3_Node * *)t2388->p)[t2388->len++] = t2389;
}

}

return v2;
}
static __attribute__((always_inline)) inline S_3_Node * f__node__3(S_3__Builder * v0) {
S_3_TextSpot v1;
S_3_Node * v2;
int32_t v3;
tn_arr * t2390 = v0->f2;
int32_t t2391 = v0->f3;
int64_t t2392 = (int64_t)t2391;
if (__builtin_expect((uint64_t)t2392 >= (uint64_t)t2390->len, 0)) tn_panic(1, 67109184, t2392, t2390->len);
S_3_TextSpot t2393 = ((S_3_TextSpot *)t2390->p)[t2392];
v1 = t2393;
int32_t t2394 = v1.f0;
if ((t2394 < 4)) {
int32_t t2395 = v1.f0;
tn_str * t2396 = f__text(v0);
S_3_Node * t2397 = f__plain(t2395, t2396);
return t2397;
}
int32_t t2398 = v0->f3;
int32_t t2399; if (__builtin_expect(__builtin_add_overflow(t2398, 1, &t2399), 0)) tn_panic(217, 67109186, 0, 0);
v0->f3 = t2399;
int32_t t2400 = v1.f0;
static const struct { int32_t len; char d[1]; } s2401 = { 0, { 0 } };
S_3_Node * t2402 = f__plain(t2400, ((tn_str *)&s2401));
v2 = t2402;
int32_t t2403 = v1.f3;
int32_t t2404 = t2403;
{
for (v3 = 0; v3 < t2404; v3++) { 
int32_t t2406 = v1.f0;
if ((t2406 == 5)) {
tn_arr * t2407 = v2->f2;
tn_str * t2408 = f__text(v0);
if (__builtin_expect(t2407->len == t2407->cap, 0)) tn_grow(t2407, 8);
((tn_str * *)t2407->p)[t2407->len++] = t2408;
}
tn_arr * t2409 = v2->f3;
S_3_Node * t2410 = f__node__4(v0);
if (__builtin_expect(t2409->len == t2409->cap, 0)) tn_grow(t2409, 8);
((S_3_Node * *)t2409->p)[t2409->len++] = t2410;
}

}

return v2;
}
static __attribute__((always_inline)) inline S_3_Node * f__node__2(S_3__Builder * v0) {
S_3_TextSpot v1;
S_3_Node * v2;
int32_t v3;
tn_arr * t2411 = v0->f2;
int32_t t2412 = v0->f3;
int64_t t2413 = (int64_t)t2412;
if (__builtin_expect((uint64_t)t2413 >= (uint64_t)t2411->len, 0)) tn_panic(1, 67109184, t2413, t2411->len);
S_3_TextSpot t2414 = ((S_3_TextSpot *)t2411->p)[t2413];
v1 = t2414;
int32_t t2415 = v1.f0;
if ((t2415 < 4)) {
int32_t t2416 = v1.f0;
tn_str * t2417 = f__text(v0);
S_3_Node * t2418 = f__plain(t2416, t2417);
return t2418;
}
int32_t t2419 = v0->f3;
int32_t t2420; if (__builtin_expect(__builtin_add_overflow(t2419, 1, &t2420), 0)) tn_panic(217, 67109186, 0, 0);
v0->f3 = t2420;
int32_t t2421 = v1.f0;
static const struct { int32_t len; char d[1]; } s2422 = { 0, { 0 } };
S_3_Node * t2423 = f__plain(t2421, ((tn_str *)&s2422));
v2 = t2423;
int32_t t2424 = v1.f3;
int32_t t2425 = t2424;
{
for (v3 = 0; v3 < t2425; v3++) { 
int32_t t2427 = v1.f0;
if ((t2427 == 5)) {
tn_arr * t2428 = v2->f2;
tn_str * t2429 = f__text(v0);
if (__builtin_expect(t2428->len == t2428->cap, 0)) tn_grow(t2428, 8);
((tn_str * *)t2428->p)[t2428->len++] = t2429;
}
tn_arr * t2430 = v2->f3;
S_3_Node * t2431 = f__node__3(v0);
if (__builtin_expect(t2430->len == t2430->cap, 0)) tn_grow(t2430, 8);
((S_3_Node * *)t2430->p)[t2430->len++] = t2431;
}

}

return v2;
}
static __attribute__((always_inline)) inline S_3_Node * f__node__1(S_3__Builder * v0) {
S_3_TextSpot v1;
S_3_Node * v2;
int32_t v3;
tn_arr * t2432 = v0->f2;
int32_t t2433 = v0->f3;
int64_t t2434 = (int64_t)t2433;
if (__builtin_expect((uint64_t)t2434 >= (uint64_t)t2432->len, 0)) tn_panic(1, 67109184, t2434, t2432->len);
S_3_TextSpot t2435 = ((S_3_TextSpot *)t2432->p)[t2434];
v1 = t2435;
int32_t t2436 = v1.f0;
if ((t2436 < 4)) {
int32_t t2437 = v1.f0;
tn_str * t2438 = f__text(v0);
S_3_Node * t2439 = f__plain(t2437, t2438);
return t2439;
}
int32_t t2440 = v0->f3;
int32_t t2441; if (__builtin_expect(__builtin_add_overflow(t2440, 1, &t2441), 0)) tn_panic(217, 67109186, 0, 0);
v0->f3 = t2441;
int32_t t2442 = v1.f0;
static const struct { int32_t len; char d[1]; } s2443 = { 0, { 0 } };
S_3_Node * t2444 = f__plain(t2442, ((tn_str *)&s2443));
v2 = t2444;
int32_t t2445 = v1.f3;
int32_t t2446 = t2445;
{
for (v3 = 0; v3 < t2446; v3++) { 
int32_t t2448 = v1.f0;
if ((t2448 == 5)) {
tn_arr * t2449 = v2->f2;
tn_str * t2450 = f__text(v0);
if (__builtin_expect(t2449->len == t2449->cap, 0)) tn_grow(t2449, 8);
((tn_str * *)t2449->p)[t2449->len++] = t2450;
}
tn_arr * t2451 = v2->f3;
S_3_Node * t2452 = f__node__2(v0);
if (__builtin_expect(t2451->len == t2451->cap, 0)) tn_grow(t2451, 8);
((S_3_Node * *)t2451->p)[t2451->len++] = t2452;
}

}

return v2;
}
static S_3_Node * f__node(S_3__Builder * v0) {
S_3_TextSpot v1;
S_3_Node * v2;
int32_t v3;
tn_arr * t2453 = v0->f2;
int32_t t2454 = v0->f3;
int64_t t2455 = (int64_t)t2454;
if (__builtin_expect((uint64_t)t2455 >= (uint64_t)t2453->len, 0)) tn_panic(1, 67109184, t2455, t2453->len);
S_3_TextSpot t2456 = ((S_3_TextSpot *)t2453->p)[t2455];
v1 = t2456;
int32_t t2457 = v1.f0;
if ((t2457 < 4)) {
int32_t t2458 = v1.f0;
tn_str * t2459 = f__text(v0);
S_3_Node * t2460 = f__plain(t2458, t2459);
return t2460;
}
int32_t t2461 = v0->f3;
int32_t t2462; if (__builtin_expect(__builtin_add_overflow(t2461, 1, &t2462), 0)) tn_panic(217, 67109186, 0, 0);
v0->f3 = t2462;
int32_t t2463 = v1.f0;
static const struct { int32_t len; char d[1]; } s2464 = { 0, { 0 } };
S_3_Node * t2465 = f__plain(t2463, ((tn_str *)&s2464));
v2 = t2465;
int32_t t2466 = v1.f3;
int32_t t2467 = t2466;
{
for (v3 = 0; v3 < t2467; v3++) { 
int32_t t2469 = v1.f0;
if ((t2469 == 5)) {
tn_arr * t2470 = v2->f2;
tn_str * t2471 = f__text(v0);
if (__builtin_expect(t2470->len == t2470->cap, 0)) tn_grow(t2470, 8);
((tn_str * *)t2470->p)[t2470->len++] = t2471;
}
tn_arr * t2472 = v2->f3;
S_3_Node * t2473 = f__node__1(v0);
if (__builtin_expect(t2472->len == t2472->cap, 0)) tn_grow(t2472, 8);
((S_3_Node * *)t2472->p)[t2472->len++] = t2473;
}

}

return v2;
}
static tn_enum * f_parse(tn_str * v0) {
tn_arr * v1;
tn_arr * v2;
tn_arr * v3;
tn_str * v4;
int32_t t2474 = v0->len;
int32_t t2475 = f_most_rows(t2474);
tn_arr * t2476 = tn_arr_fill(t2475, (S_3_TextSpot[]){ ((S_3_TextSpot){ .f0 = 0, .f1 = 0, .f2 = 0, .f3 = 0 }) }, sizeof(S_3_TextSpot), 67109196);
v1 = t2476;
tn_arr * t2477 = f__bytes(v0);
v2 = t2477;
int32_t t2478 = v2->len;
tn_arr * t2479 = tn_arr_fill(t2478, &(uint8_t){ 0 }, 1, 67109198);
v3 = t2479;
tn_str * t2480 = f_scan(v2, v1, v3);
v4 = t2480;
static const struct { int32_t len; char d[1]; } s2481 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v4, ((tn_str *)&s2481)))) {
tn_enum * t2482 = tn_alloc(sizeof(V9_1));
t2482->tag = 1;
((V9_1 *)t2482)->f0 = v4;
return t2482;
}
S_3__Builder * t2483 = tn_alloc(sizeof(S_3__Builder));
t2483->f0 = v2;
t2483->f1 = v3;
t2483->f2 = v1;
t2483->f3 = 0;
S_3_Node * t2484 = f__node(t2483);
tn_enum * t2485 = tn_alloc(sizeof(V9_0));
t2485->tag = 0;
((V9_0 *)t2485)->f0 = t2484;
return t2485;
}
static void f__say(S_3__Out * v0, tn_str * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
tn_arr * t2486 = v0->f0;
v2 = t2486;
int32_t t2487 = v0->f1;
v3 = t2487;
int32_t t2488 = v1->len;
int32_t t2489; if (__builtin_expect(__builtin_add_overflow(v3, t2488, &t2489), 0)) tn_panic(217, 67109212, 0, 0);
int32_t t2490 = v2->len;
if ((t2489 <= t2490)) {
int32_t t2491 = v1->len;
int32_t t2492 = t2491;
int64_t l2493 = v2->len; void *d2493 = v2->p;
int64_t t2494 = v3;
int64_t t2495 = INT64_C(0) + t2494;
if (__builtin_expect_with_probability(tn_fits_int(t2495, 0, t2492) && tn_fits(t2495, 0, t2492, l2493), 1, 1.0)) {
for (v4 = 0; v4 < t2492; v4++) { 
int64_t t2497 = ((int64_t)v3 + (int64_t)v4);
int64_t t2498 = (int64_t)v4;
if (__builtin_expect((uint64_t)t2498 >= (uint64_t)v1->len, 0)) tn_panic(1, 67109213, t2498, v1->len);
int32_t t2499 = (uint8_t)v1->d[t2498];
((tn_u8 *)d2493)[t2497] = t2499;
}
} else {
for (v4 = 0; v4 < t2492; v4++) { 
int32_t t2501; if (__builtin_expect(__builtin_add_overflow(v3, v4, &t2501), 0)) tn_panic(217, 67109213, 0, 0);
int64_t t2502 = (int64_t)t2501;
int64_t t2503 = (int64_t)v4;
if (__builtin_expect((uint64_t)t2503 >= (uint64_t)v1->len, 0)) tn_panic(1, 67109213, t2503, v1->len);
int32_t t2504 = (uint8_t)v1->d[t2503];
if (__builtin_expect((uint64_t)t2502 >= (uint64_t)l2493, 0)) tn_panic(1, 67109213, t2502, l2493);
((tn_u8 *)d2493)[t2502] = t2504;
}

}

}
int32_t t2505 = v1->len;
int32_t t2506; if (__builtin_expect(__builtin_add_overflow(v3, t2505, &t2506), 0)) tn_panic(217, 67109215, 0, 0);
v0->f1 = t2506;
}
static void f__say_part(S_3__Out * v0, tn_arr * v1, int32_t v2, int32_t v3) {
tn_arr * v4;
int32_t v5;
int32_t v6;
tn_arr * t2507 = v0->f0;
v4 = t2507;
int32_t t2508 = v0->f1;
int32_t t2509; if (__builtin_expect(__builtin_sub_overflow(t2508, v2, &t2509), 0)) tn_panic(217, 67109220, 0, 0);
v5 = t2509;
int32_t t2510; if (__builtin_expect(__builtin_add_overflow(v3, v5, &t2510), 0)) tn_panic(217, 67109221, 0, 0);
int32_t t2511 = v4->len;
if ((t2510 <= t2511)) {
int32_t t2512 = v3;
int64_t l2513 = v4->len; void *d2513 = v4->p;
int64_t l2514 = v1->len; void *d2514 = v1->p;
int64_t t2515 = v5;
int64_t t2516 = INT64_C(0) + t2515;
if (__builtin_expect_with_probability(tn_fits_int(t2516, v2, t2512) && tn_fits(t2516, v2, t2512, l2513) && tn_fits(INT64_C(0), v2, t2512, l2514), 1, 1.0)) {
for (v6 = v2; v6 < t2512; v6++) { 
int64_t t2518 = ((int64_t)v6 + (int64_t)v5);
int32_t t2519 = ((tn_u8 *)d2514)[(int64_t)v6];
((tn_u8 *)d2513)[t2518] = t2519;
}
} else {
for (v6 = v2; v6 < t2512; v6++) { 
int32_t t2521; if (__builtin_expect(__builtin_add_overflow(v6, v5, &t2521), 0)) tn_panic(217, 67109222, 0, 0);
int64_t t2522 = (int64_t)t2521;
int64_t t2523 = (int64_t)v6;
if (__builtin_expect((uint64_t)t2523 >= (uint64_t)l2514, 0)) tn_panic(1, 67109222, t2523, l2514);
int32_t t2524 = ((tn_u8 *)d2514)[t2523];
if (__builtin_expect((uint64_t)t2522 >= (uint64_t)l2513, 0)) tn_panic(1, 67109222, t2522, l2513);
((tn_u8 *)d2513)[t2522] = t2524;
}

}

}
int32_t t2525; if (__builtin_expect(__builtin_add_overflow(v3, v5, &t2525), 0)) tn_panic(217, 67109224, 0, 0);
v0->f1 = t2525;
}
static void f__say_byte(S_3__Out * v0, int32_t v1) {
int32_t t2526 = v0->f1;
tn_arr * t2527 = v0->f0;
int32_t t2528 = t2527->len;
if ((t2526 < t2528)) {
tn_arr * t2529 = v0->f0;
int32_t t2530 = v0->f1;
int64_t t2531 = (int64_t)t2530;
if (__builtin_expect((uint8_t)v1 != v1, 0)) tn_panic(17, 67109228, v1, 1);
if (__builtin_expect((uint64_t)t2531 >= (uint64_t)t2529->len, 0)) tn_panic(1, 67109228, t2531, t2529->len);
((tn_u8 *)t2529->p)[t2531] = v1;
}
int32_t t2532 = v0->f1;
int32_t t2533; if (__builtin_expect(__builtin_add_overflow(t2532, 1, &t2533), 0)) tn_panic(217, 67109229, 0, 0);
v0->f1 = t2533;
}
static void f__escape(S_3__Out * v0, int32_t v1) {
f__say_byte(v0, 92);
uint8_t t2534 = (v1 == 34);
if (!t2534) {
t2534 = (v1 == 92);
}
if (t2534) {
f__say_byte(v0, v1);
} else {
uint8_t t2535 = (v1 == 10);
if (!t2535) {
t2535 = (v1 == 13);
}
uint8_t t2536 = t2535;
if (!t2536) {
t2536 = (v1 == 9);
}
if (t2536) {
int32_t t2537;
uint8_t t2538 = (v1 == 10);
switch (t2538) {
case INT64_C(1):
{
t2537 = 110;
break;
}
default: {
int32_t t2539;
uint8_t t2540 = (v1 == 13);
switch (t2540) {
case INT64_C(1):
{
t2539 = 114;
break;
}
default: {
t2539 = 116;
break;
}
}
t2537 = t2539;
break;
}
}
f__say_byte(v0, t2537);
} else {
tn_str * t2541;
uint8_t t2542 = (v1 < 16);
switch (t2542) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s2543 = { 4, { 117,48,48,48,0 } };
t2541 = ((tn_str *)&s2543);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s2544 = { 4, { 117,48,48,49,0 } };
t2541 = ((tn_str *)&s2544);
break;
}
}
f__say(v0, t2541);
static const struct { int32_t len; char d[17]; } s2545 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
int64_t t2546 = (int64_t)(v1 % 16);
if (__builtin_expect((uint64_t)t2546 >= (uint64_t)((tn_str *)&s2545)->len, 0)) tn_panic(1, 67109240, t2546, ((tn_str *)&s2545)->len);
int32_t t2547 = (uint8_t)((tn_str *)&s2545)->d[t2546];
f__say_byte(v0, t2547);
}
}
}
static void f__quote(S_3__Out * v0, tn_arr * v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
f__say_byte(v0, 34);
v4 = 0;
int32_t t2548 = v3;
int64_t l2549 = v1->len; void *d2549 = v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v2, t2548, l2549), 1, 1.0)) {
for (v5 = v2; v5 < t2548; v5++) { 
int32_t t2551;
int32_t t2552 = ((tn_u8 *)d2549)[(int64_t)v5];
uint8_t t2553 = (t2552 < 32);
if (!t2553) {
int32_t t2554 = ((tn_u8 *)d2549)[(int64_t)v5];
t2553 = (t2554 == 34);
}
uint8_t t2555 = t2553;
if (!t2555) {
int32_t t2556 = ((tn_u8 *)d2549)[(int64_t)v5];
t2555 = (t2556 == 92);
}
uint8_t t2557 = t2555;
switch (t2557) {
case INT64_C(1):
{
t2551 = 1;
break;
}
default: {
t2551 = 0;
break;
}
}
v4 = (v4 | t2551);
}
} else {
for (v5 = v2; v5 < t2548; v5++) { 
int32_t t2559;
int64_t t2560 = (int64_t)v5;
if (__builtin_expect((uint64_t)t2560 >= (uint64_t)l2549, 0)) tn_panic(1, 67109248, t2560, l2549);
int32_t t2561 = ((tn_u8 *)d2549)[t2560];
uint8_t t2562 = (t2561 < 32);
if (!t2562) {
int64_t t2563 = (int64_t)v5;
if (__builtin_expect((uint64_t)t2563 >= (uint64_t)l2549, 0)) tn_panic(1, 67109248, t2563, l2549);
int32_t t2564 = ((tn_u8 *)d2549)[t2563];
t2562 = (t2564 == 34);
}
uint8_t t2565 = t2562;
if (!t2565) {
int64_t t2566 = (int64_t)v5;
if (__builtin_expect((uint64_t)t2566 >= (uint64_t)l2549, 0)) tn_panic(1, 67109248, t2566, l2549);
int32_t t2567 = ((tn_u8 *)d2549)[t2566];
t2565 = (t2567 == 92);
}
uint8_t t2568 = t2565;
switch (t2568) {
case INT64_C(1):
{
t2559 = 1;
break;
}
default: {
t2559 = 0;
break;
}
}
v4 = (v4 | t2559);
}

}

if ((v4 != 0)) {
int32_t t2569 = v3;
int64_t l2570 = v1->len; void *d2570 = v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v2, t2569, l2570), 1, 1.0)) {
for (v6 = v2; v6 < t2569; v6++) { 
int32_t t2572 = ((tn_u8 *)d2570)[(int64_t)v6];
v7 = t2572;
uint8_t t2573 = (v7 < 32);
if (!t2573) {
t2573 = (v7 == 34);
}
uint8_t t2574 = t2573;
if (!t2574) {
t2574 = (v7 == 92);
}
if (t2574) {
f__escape(v0, v7);
} else {
f__say_byte(v0, v7);
}
}
} else {
for (v6 = v2; v6 < t2569; v6++) { 
int64_t t2576 = (int64_t)v6;
if (__builtin_expect((uint64_t)t2576 >= (uint64_t)l2570, 0)) tn_panic(1, 67109251, t2576, l2570);
int32_t t2577 = ((tn_u8 *)d2570)[t2576];
v7 = t2577;
uint8_t t2578 = (v7 < 32);
if (!t2578) {
t2578 = (v7 == 34);
}
uint8_t t2579 = t2578;
if (!t2579) {
t2579 = (v7 == 92);
}
if (t2579) {
f__escape(v0, v7);
} else {
f__say_byte(v0, v7);
}
}

}

} else {
f__say_part(v0, v1, v2, v3);
}
f__say_byte(v0, 34);
}
static tn_str * f__written(void * v0) {
S_3__Out * v1;
S_3__Out * v2;
tn_arr * t2580 = tn_arr_new(0, 1, 67109262);
S_3__Out * t2581 = tn_alloc(sizeof(S_3__Out));
t2581->f0 = t2580;
t2581->f1 = 0;
v1 = t2581;
((void (*)(void *, S_3__Out *))*(void **)v0)(v0, v1);
int32_t t2582 = v1->f1;
tn_arr * t2583 = tn_arr_fill(t2582, &(uint8_t){ 0 }, 1, 67109264);
S_3__Out * t2584 = tn_alloc(sizeof(S_3__Out));
t2584->f0 = t2583;
t2584->f1 = 0;
v2 = t2584;
((void (*)(void *, S_3__Out *))*(void **)v0)(v0, v2);
tn_arr * t2585 = v2->f0;
tn_str * t2586 = tn_str_bytes(t2585);
return t2586;
}
static tn_str * f_quoted(tn_str * v0) {
S_3__Out * v1;
void * t2587 = tn_alloc(16);
*(void **)t2587 = (void *)f_quoted_lambda;
*(tn_str * *)((char *)t2587 + 8) = v0;
tn_str * t2588 = f__written(t2587);
return t2588;
}
static void f__quote_all(S_3__Out * v0, tn_str * v1) {
char *mark = tn_mark();
tn_arr * t2589 = f__bytes(v1);
int32_t t2590 = v1->len;
f__quote(v0, t2589, 0, t2590);
tn_release(mark);
}
static __attribute__((always_inline)) inline void f__write__6(S_3__Out * v0, S_3_Node * v1) {
int32_t v2;
int32_t t2591 = v1->f0;
if ((t2591 == 3)) {
tn_str * t2592 = v1->f1;
f__quote_all(v0, t2592);
} else {
int32_t t2593 = v1->f0;
if ((t2593 == 0)) {
static const struct { int32_t len; char d[5]; } s2594 = { 4, { 110,117,108,108,0 } };
f__say(v0, ((tn_str *)&s2594));
} else {
int32_t t2595 = v1->f0;
if ((t2595 < 4)) {
tn_str * t2596 = v1->f1;
f__say(v0, t2596);
} else {
int32_t t2597;
int32_t t2598 = v1->f0;
uint8_t t2599 = (t2598 == 5);
switch (t2599) {
case INT64_C(1):
{
t2597 = 123;
break;
}
default: {
t2597 = 91;
break;
}
}
f__say_byte(v0, t2597);
tn_arr * t2600 = v1->f3;
int32_t t2601 = t2600->len;
int32_t t2602 = t2601;
{
for (v2 = 0; v2 < t2602; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t2604 = v1->f0;
if ((t2604 == 5)) {
tn_arr * t2605 = v1->f2;
int64_t t2606 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2606 >= (uint64_t)t2605->len, 0)) tn_panic(1, 67109287, t2606, t2605->len);
tn_str * t2607 = ((tn_str * *)t2605->p)[t2606];
f__quote_all(v0, t2607);
f__say_byte(v0, 58);
}
tn_arr * t2608 = v1->f3;
int64_t t2609 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2609 >= (uint64_t)t2608->len, 0)) tn_panic(1, 67109290, t2609, t2608->len);
S_3_Node * t2610 = ((S_3_Node * *)t2608->p)[t2609];
f__write(v0, t2610);
}

}

int32_t t2611;
int32_t t2612 = v1->f0;
uint8_t t2613 = (t2612 == 5);
switch (t2613) {
case INT64_C(1):
{
t2611 = 125;
break;
}
default: {
t2611 = 93;
break;
}
}
f__say_byte(v0, t2611);
}
}
}
}
static __attribute__((always_inline)) inline void f__write__5(S_3__Out * v0, S_3_Node * v1) {
int32_t v2;
int32_t t2614 = v1->f0;
if ((t2614 == 3)) {
tn_str * t2615 = v1->f1;
f__quote_all(v0, t2615);
} else {
int32_t t2616 = v1->f0;
if ((t2616 == 0)) {
static const struct { int32_t len; char d[5]; } s2617 = { 4, { 110,117,108,108,0 } };
f__say(v0, ((tn_str *)&s2617));
} else {
int32_t t2618 = v1->f0;
if ((t2618 < 4)) {
tn_str * t2619 = v1->f1;
f__say(v0, t2619);
} else {
int32_t t2620;
int32_t t2621 = v1->f0;
uint8_t t2622 = (t2621 == 5);
switch (t2622) {
case INT64_C(1):
{
t2620 = 123;
break;
}
default: {
t2620 = 91;
break;
}
}
f__say_byte(v0, t2620);
tn_arr * t2623 = v1->f3;
int32_t t2624 = t2623->len;
int32_t t2625 = t2624;
{
for (v2 = 0; v2 < t2625; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t2627 = v1->f0;
if ((t2627 == 5)) {
tn_arr * t2628 = v1->f2;
int64_t t2629 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2629 >= (uint64_t)t2628->len, 0)) tn_panic(1, 67109287, t2629, t2628->len);
tn_str * t2630 = ((tn_str * *)t2628->p)[t2629];
f__quote_all(v0, t2630);
f__say_byte(v0, 58);
}
tn_arr * t2631 = v1->f3;
int64_t t2632 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2632 >= (uint64_t)t2631->len, 0)) tn_panic(1, 67109290, t2632, t2631->len);
S_3_Node * t2633 = ((S_3_Node * *)t2631->p)[t2632];
f__write__6(v0, t2633);
}

}

int32_t t2634;
int32_t t2635 = v1->f0;
uint8_t t2636 = (t2635 == 5);
switch (t2636) {
case INT64_C(1):
{
t2634 = 125;
break;
}
default: {
t2634 = 93;
break;
}
}
f__say_byte(v0, t2634);
}
}
}
}
static __attribute__((always_inline)) inline void f__write__4(S_3__Out * v0, S_3_Node * v1) {
int32_t v2;
int32_t t2637 = v1->f0;
if ((t2637 == 3)) {
tn_str * t2638 = v1->f1;
f__quote_all(v0, t2638);
} else {
int32_t t2639 = v1->f0;
if ((t2639 == 0)) {
static const struct { int32_t len; char d[5]; } s2640 = { 4, { 110,117,108,108,0 } };
f__say(v0, ((tn_str *)&s2640));
} else {
int32_t t2641 = v1->f0;
if ((t2641 < 4)) {
tn_str * t2642 = v1->f1;
f__say(v0, t2642);
} else {
int32_t t2643;
int32_t t2644 = v1->f0;
uint8_t t2645 = (t2644 == 5);
switch (t2645) {
case INT64_C(1):
{
t2643 = 123;
break;
}
default: {
t2643 = 91;
break;
}
}
f__say_byte(v0, t2643);
tn_arr * t2646 = v1->f3;
int32_t t2647 = t2646->len;
int32_t t2648 = t2647;
{
for (v2 = 0; v2 < t2648; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t2650 = v1->f0;
if ((t2650 == 5)) {
tn_arr * t2651 = v1->f2;
int64_t t2652 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2652 >= (uint64_t)t2651->len, 0)) tn_panic(1, 67109287, t2652, t2651->len);
tn_str * t2653 = ((tn_str * *)t2651->p)[t2652];
f__quote_all(v0, t2653);
f__say_byte(v0, 58);
}
tn_arr * t2654 = v1->f3;
int64_t t2655 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2655 >= (uint64_t)t2654->len, 0)) tn_panic(1, 67109290, t2655, t2654->len);
S_3_Node * t2656 = ((S_3_Node * *)t2654->p)[t2655];
f__write__5(v0, t2656);
}

}

int32_t t2657;
int32_t t2658 = v1->f0;
uint8_t t2659 = (t2658 == 5);
switch (t2659) {
case INT64_C(1):
{
t2657 = 125;
break;
}
default: {
t2657 = 93;
break;
}
}
f__say_byte(v0, t2657);
}
}
}
}
static __attribute__((always_inline)) inline void f__write__3(S_3__Out * v0, S_3_Node * v1) {
int32_t v2;
int32_t t2660 = v1->f0;
if ((t2660 == 3)) {
tn_str * t2661 = v1->f1;
f__quote_all(v0, t2661);
} else {
int32_t t2662 = v1->f0;
if ((t2662 == 0)) {
static const struct { int32_t len; char d[5]; } s2663 = { 4, { 110,117,108,108,0 } };
f__say(v0, ((tn_str *)&s2663));
} else {
int32_t t2664 = v1->f0;
if ((t2664 < 4)) {
tn_str * t2665 = v1->f1;
f__say(v0, t2665);
} else {
int32_t t2666;
int32_t t2667 = v1->f0;
uint8_t t2668 = (t2667 == 5);
switch (t2668) {
case INT64_C(1):
{
t2666 = 123;
break;
}
default: {
t2666 = 91;
break;
}
}
f__say_byte(v0, t2666);
tn_arr * t2669 = v1->f3;
int32_t t2670 = t2669->len;
int32_t t2671 = t2670;
{
for (v2 = 0; v2 < t2671; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t2673 = v1->f0;
if ((t2673 == 5)) {
tn_arr * t2674 = v1->f2;
int64_t t2675 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2675 >= (uint64_t)t2674->len, 0)) tn_panic(1, 67109287, t2675, t2674->len);
tn_str * t2676 = ((tn_str * *)t2674->p)[t2675];
f__quote_all(v0, t2676);
f__say_byte(v0, 58);
}
tn_arr * t2677 = v1->f3;
int64_t t2678 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2678 >= (uint64_t)t2677->len, 0)) tn_panic(1, 67109290, t2678, t2677->len);
S_3_Node * t2679 = ((S_3_Node * *)t2677->p)[t2678];
f__write__4(v0, t2679);
}

}

int32_t t2680;
int32_t t2681 = v1->f0;
uint8_t t2682 = (t2681 == 5);
switch (t2682) {
case INT64_C(1):
{
t2680 = 125;
break;
}
default: {
t2680 = 93;
break;
}
}
f__say_byte(v0, t2680);
}
}
}
}
static __attribute__((always_inline)) inline void f__write__2(S_3__Out * v0, S_3_Node * v1) {
int32_t v2;
int32_t t2683 = v1->f0;
if ((t2683 == 3)) {
tn_str * t2684 = v1->f1;
f__quote_all(v0, t2684);
} else {
int32_t t2685 = v1->f0;
if ((t2685 == 0)) {
static const struct { int32_t len; char d[5]; } s2686 = { 4, { 110,117,108,108,0 } };
f__say(v0, ((tn_str *)&s2686));
} else {
int32_t t2687 = v1->f0;
if ((t2687 < 4)) {
tn_str * t2688 = v1->f1;
f__say(v0, t2688);
} else {
int32_t t2689;
int32_t t2690 = v1->f0;
uint8_t t2691 = (t2690 == 5);
switch (t2691) {
case INT64_C(1):
{
t2689 = 123;
break;
}
default: {
t2689 = 91;
break;
}
}
f__say_byte(v0, t2689);
tn_arr * t2692 = v1->f3;
int32_t t2693 = t2692->len;
int32_t t2694 = t2693;
{
for (v2 = 0; v2 < t2694; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t2696 = v1->f0;
if ((t2696 == 5)) {
tn_arr * t2697 = v1->f2;
int64_t t2698 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2698 >= (uint64_t)t2697->len, 0)) tn_panic(1, 67109287, t2698, t2697->len);
tn_str * t2699 = ((tn_str * *)t2697->p)[t2698];
f__quote_all(v0, t2699);
f__say_byte(v0, 58);
}
tn_arr * t2700 = v1->f3;
int64_t t2701 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2701 >= (uint64_t)t2700->len, 0)) tn_panic(1, 67109290, t2701, t2700->len);
S_3_Node * t2702 = ((S_3_Node * *)t2700->p)[t2701];
f__write__3(v0, t2702);
}

}

int32_t t2703;
int32_t t2704 = v1->f0;
uint8_t t2705 = (t2704 == 5);
switch (t2705) {
case INT64_C(1):
{
t2703 = 125;
break;
}
default: {
t2703 = 93;
break;
}
}
f__say_byte(v0, t2703);
}
}
}
}
static __attribute__((always_inline)) inline void f__write__1(S_3__Out * v0, S_3_Node * v1) {
int32_t v2;
int32_t t2706 = v1->f0;
if ((t2706 == 3)) {
tn_str * t2707 = v1->f1;
f__quote_all(v0, t2707);
} else {
int32_t t2708 = v1->f0;
if ((t2708 == 0)) {
static const struct { int32_t len; char d[5]; } s2709 = { 4, { 110,117,108,108,0 } };
f__say(v0, ((tn_str *)&s2709));
} else {
int32_t t2710 = v1->f0;
if ((t2710 < 4)) {
tn_str * t2711 = v1->f1;
f__say(v0, t2711);
} else {
int32_t t2712;
int32_t t2713 = v1->f0;
uint8_t t2714 = (t2713 == 5);
switch (t2714) {
case INT64_C(1):
{
t2712 = 123;
break;
}
default: {
t2712 = 91;
break;
}
}
f__say_byte(v0, t2712);
tn_arr * t2715 = v1->f3;
int32_t t2716 = t2715->len;
int32_t t2717 = t2716;
{
for (v2 = 0; v2 < t2717; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t2719 = v1->f0;
if ((t2719 == 5)) {
tn_arr * t2720 = v1->f2;
int64_t t2721 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2721 >= (uint64_t)t2720->len, 0)) tn_panic(1, 67109287, t2721, t2720->len);
tn_str * t2722 = ((tn_str * *)t2720->p)[t2721];
f__quote_all(v0, t2722);
f__say_byte(v0, 58);
}
tn_arr * t2723 = v1->f3;
int64_t t2724 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2724 >= (uint64_t)t2723->len, 0)) tn_panic(1, 67109290, t2724, t2723->len);
S_3_Node * t2725 = ((S_3_Node * *)t2723->p)[t2724];
f__write__2(v0, t2725);
}

}

int32_t t2726;
int32_t t2727 = v1->f0;
uint8_t t2728 = (t2727 == 5);
switch (t2728) {
case INT64_C(1):
{
t2726 = 125;
break;
}
default: {
t2726 = 93;
break;
}
}
f__say_byte(v0, t2726);
}
}
}
}
static void f__write(S_3__Out * v0, S_3_Node * v1) {
int32_t v2;
int32_t t2729 = v1->f0;
if ((t2729 == 3)) {
tn_str * t2730 = v1->f1;
f__quote_all(v0, t2730);
} else {
int32_t t2731 = v1->f0;
if ((t2731 == 0)) {
static const struct { int32_t len; char d[5]; } s2732 = { 4, { 110,117,108,108,0 } };
f__say(v0, ((tn_str *)&s2732));
} else {
int32_t t2733 = v1->f0;
if ((t2733 < 4)) {
tn_str * t2734 = v1->f1;
f__say(v0, t2734);
} else {
int32_t t2735;
int32_t t2736 = v1->f0;
uint8_t t2737 = (t2736 == 5);
switch (t2737) {
case INT64_C(1):
{
t2735 = 123;
break;
}
default: {
t2735 = 91;
break;
}
}
f__say_byte(v0, t2735);
tn_arr * t2738 = v1->f3;
int32_t t2739 = t2738->len;
int32_t t2740 = t2739;
{
for (v2 = 0; v2 < t2740; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t2742 = v1->f0;
if ((t2742 == 5)) {
tn_arr * t2743 = v1->f2;
int64_t t2744 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2744 >= (uint64_t)t2743->len, 0)) tn_panic(1, 67109287, t2744, t2743->len);
tn_str * t2745 = ((tn_str * *)t2743->p)[t2744];
f__quote_all(v0, t2745);
f__say_byte(v0, 58);
}
tn_arr * t2746 = v1->f3;
int64_t t2747 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2747 >= (uint64_t)t2746->len, 0)) tn_panic(1, 67109290, t2747, t2746->len);
S_3_Node * t2748 = ((S_3_Node * *)t2746->p)[t2747];
f__write__1(v0, t2748);
}

}

int32_t t2749;
int32_t t2750 = v1->f0;
uint8_t t2751 = (t2750 == 5);
switch (t2751) {
case INT64_C(1):
{
t2749 = 125;
break;
}
default: {
t2749 = 93;
break;
}
}
f__say_byte(v0, t2749);
}
}
}
}
static tn_str * f_write_game_data(S_3_Node * v0) {
S_3__Out * v1;
void * t2752 = tn_alloc(16);
*(void **)t2752 = (void *)f_write_lambda;
*(S_3_Node * *)((char *)t2752 + 8) = v0;
tn_str * t2753 = f__written(t2752);
return t2753;
}
static void f__line(S_3__Writer * v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
S_3__Out * t2754 = v0->f0;
tn_arr * t2755 = t2754->f0;
v2 = t2755;
S_3__Out * t2756 = v0->f0;
int32_t t2757 = t2756->f1;
v3 = t2757;
int32_t t2758; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t2758), 0)) tn_panic(217, 67109311, 0, 0);
int32_t t2759 = v0->f3;
int32_t t2760; if (__builtin_expect(__builtin_mul_overflow(v1, t2759, &t2760), 0)) tn_panic(217, 67109311, 0, 0);
int32_t t2761; if (__builtin_expect(__builtin_add_overflow(t2758, t2760, &t2761), 0)) tn_panic(217, 67109311, 0, 0);
v4 = t2761;
int32_t t2762 = v2->len;
if ((v4 <= t2762)) {
int64_t t2763 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2763 >= (uint64_t)v2->len, 0)) tn_panic(1, 67109313, t2763, v2->len);
((tn_u8 *)v2->p)[t2763] = 10;
int32_t t2764; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t2764), 0)) tn_panic(217, 67109314, 0, 0);
int32_t t2765 = v4;
int64_t l2766 = v2->len; void *d2766 = v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), t2764, t2765, l2766), 1, 1.0)) {
for (v5 = t2764; v5 < t2765; v5++) { 
int64_t t2768 = (int64_t)v5;
((tn_u8 *)d2766)[t2768] = 32;
}
} else {
for (v5 = t2764; v5 < t2765; v5++) { 
int64_t t2770 = (int64_t)v5;
if (__builtin_expect((uint64_t)t2770 >= (uint64_t)l2766, 0)) tn_panic(1, 67109314, t2770, l2766);
((tn_u8 *)d2766)[t2770] = 32;
}

}

}
S_3__Out * t2771 = v0->f0;
t2771->f1 = v4;
}
static uint8_t f__one_line_list(S_3__Writer * v0, int32_t v1, int32_t v2) {
tn_arr * v3;
uint8_t v4;
int32_t v5;
int32_t v6;
S_3_Row v7;
tn_arr * t2772 = v0->f1;
v3 = t2772;
uint8_t t2773 = (v2 > 0);
if (t2773) {
int64_t t2774 = (int64_t)v1;
if (__builtin_expect((uint64_t)t2774 >= (uint64_t)v3->len, 0)) tn_panic(1, 67109322, t2774, v3->len);
int32_t t2775 = ((S_3_Row *)v3->p)[t2774].f0;
t2773 = (t2775 == 3);
}
v4 = t2773;
v5 = 0;
int32_t t2776; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t2776), 0)) tn_panic(217, 67109324, 0, 0);
int32_t t2777 = t2776;
int64_t l2778 = v3->len; void *d2778 = v3->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v1, t2777, l2778), 1, 1.0)) {
for (v6 = v1; v6 < t2777; v6++) { 
S_3_Row t2780 = ((S_3_Row *)d2778)[(int64_t)v6];
v7 = t2780;
int32_t t2781;
int32_t t2782 = v7.f0;
uint8_t t2783 = (t2782 == 1);
switch (t2783) {
case INT64_C(1):
{
t2781 = 0;
break;
}
default: {
int32_t t2784 = v7.f1;
t2781 = t2784;
break;
}
}
int32_t t2785; if (__builtin_expect(__builtin_add_overflow(t2781, 2, &t2785), 0)) tn_panic(217, 67109326, 0, 0);
int32_t t2786; if (__builtin_expect(__builtin_add_overflow(v5, t2785, &t2786), 0)) tn_panic(217, 67109326, 0, 0);
v5 = t2786;
int32_t t2787 = v7.f0;
uint8_t t2788 = (t2787 >= 4);
if (!t2788) {
uint8_t t2789 = v4;
if (t2789) {
t2789 = (v5 >= 80);
}
t2788 = t2789;
}
if (t2788) {
return 0;
}
}
} else {
for (v6 = v1; v6 < t2777; v6++) { 
int64_t t2791 = (int64_t)v6;
if (__builtin_expect((uint64_t)t2791 >= (uint64_t)l2778, 0)) tn_panic(1, 67109325, t2791, l2778);
S_3_Row t2792 = ((S_3_Row *)d2778)[t2791];
v7 = t2792;
int32_t t2793;
int32_t t2794 = v7.f0;
uint8_t t2795 = (t2794 == 1);
switch (t2795) {
case INT64_C(1):
{
t2793 = 0;
break;
}
default: {
int32_t t2796 = v7.f1;
t2793 = t2796;
break;
}
}
int32_t t2797; if (__builtin_expect(__builtin_add_overflow(t2793, 2, &t2797), 0)) tn_panic(217, 67109326, 0, 0);
int32_t t2798; if (__builtin_expect(__builtin_add_overflow(v5, t2797, &t2798), 0)) tn_panic(217, 67109326, 0, 0);
v5 = t2798;
int32_t t2799 = v7.f0;
uint8_t t2800 = (t2799 >= 4);
if (!t2800) {
uint8_t t2801 = v4;
if (t2801) {
t2801 = (v5 >= 80);
}
t2800 = t2801;
}
if (t2800) {
return 0;
}
}

}

return 1;
}
static uint8_t f__one_line_object(S_3__Writer * v0, int32_t v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
S_3_Row v7;
int32_t v8;
if ((v2 > 4)) {
return 0;
}
tn_arr * t2802 = v0->f1;
v3 = t2802;
v4 = 0;
v5 = v1;
int32_t t2803 = v2;
int64_t l2804 = v3->len; void *d2804 = v3->p;
{
for (v6 = 0; v6 < t2803; v6++) { 
int32_t t2806; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t2806), 0)) tn_panic(217, 67109339, 0, 0);
int64_t t2807 = (int64_t)t2806;
if (__builtin_expect((uint64_t)t2807 >= (uint64_t)l2804, 0)) tn_panic(1, 67109339, t2807, l2804);
S_3_Row t2808 = ((S_3_Row *)d2804)[t2807];
v7 = t2808;
int32_t t2809 = v7.f0;
uint8_t t2810 = (t2809 == 5);
if (!t2810) {
int32_t t2811 = v7.f0;
uint8_t t2812 = (t2811 == 4);
if (t2812) {
int32_t t2813 = v7.f1;
t2812 = (t2813 > 4);
}
t2810 = t2812;
}
if (t2810) {
return 0;
}
int64_t t2814 = (int64_t)v5;
if (__builtin_expect((uint64_t)t2814 >= (uint64_t)l2804, 0)) tn_panic(1, 67109341, t2814, l2804);
int32_t t2815 = ((S_3_Row *)d2804)[t2814].f1;
int32_t t2816;
int32_t t2817 = v7.f0;
uint8_t t2818 = (t2817 == 2);
if (!t2818) {
int32_t t2819 = v7.f0;
t2818 = (t2819 == 3);
}
uint8_t t2820 = t2818;
switch (t2820) {
case INT64_C(1):
{
int32_t t2821 = v7.f1;
t2816 = t2821;
break;
}
default: {
t2816 = 0;
break;
}
}
int32_t t2822; if (__builtin_expect(__builtin_add_overflow(t2815, t2816, &t2822), 0)) tn_panic(217, 67109341, 0, 0);
int32_t t2823; if (__builtin_expect(__builtin_add_overflow(t2822, 6, &t2823), 0)) tn_panic(217, 67109341, 0, 0);
int32_t t2824; if (__builtin_expect(__builtin_add_overflow(v4, t2823, &t2824), 0)) tn_panic(217, 67109341, 0, 0);
v4 = t2824;
int32_t t2825; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t2825), 0)) tn_panic(217, 67109342, 0, 0);
v5 = t2825;
int32_t t2826 = v7.f0;
if ((t2826 == 4)) {
int32_t t2827 = v7.f1;
int32_t t2828 = t2827;
if (tn_counts_in(v5, INT64_C(1), 0, t2828)) {
for (v8 = 0; v8 < t2828; v8++) { 
int64_t t2830 = (int64_t)v5;
if (__builtin_expect((uint64_t)t2830 >= (uint64_t)l2804, 0)) tn_panic(1, 67109345, t2830, l2804);
int32_t t2831 = ((S_3_Row *)d2804)[t2830].f0;
if ((t2831 >= 4)) {
return 0;
}
v5 = (v5 + 1);
}
} else {
for (v8 = 0; v8 < t2828; v8++) { 
int64_t t2833 = (int64_t)v5;
if (__builtin_expect((uint64_t)t2833 >= (uint64_t)l2804, 0)) tn_panic(1, 67109345, t2833, l2804);
int32_t t2834 = ((S_3_Row *)d2804)[t2833].f0;
if ((t2834 >= 4)) {
return 0;
}
int32_t t2835; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t2835), 0)) tn_panic(217, 67109346, 0, 0);
v5 = t2835;
}

}

}
}

}

return (v4 <= 90);
}
static void f__dump_simple(S_3__Writer * v0, S_3_Row v1) {
int32_t v2;
int32_t t2836 = v0->f4;
int32_t t2837; if (__builtin_expect(__builtin_add_overflow(t2836, 1, &t2837), 0)) tn_panic(217, 67109355, 0, 0);
v0->f4 = t2837;
int32_t t2838 = v1.f0;
uint8_t t2839 = (t2838 == 2);
if (!t2839) {
int32_t t2840 = v1.f0;
t2839 = (t2840 == 3);
}
if (t2839) {
int32_t t2841 = v0->f5;
v2 = t2841;
int32_t t2842 = v1.f1;
int32_t t2843; if (__builtin_expect(__builtin_add_overflow(v2, t2842, &t2843), 0)) tn_panic(217, 67109358, 0, 0);
v0->f5 = t2843;
int32_t t2844 = v1.f0;
if ((t2844 == 3)) {
S_3__Out * t2845 = v0->f0;
tn_arr * t2846 = v0->f2;
int32_t t2847 = v1.f1;
int32_t t2848; if (__builtin_expect(__builtin_add_overflow(v2, t2847, &t2848), 0)) tn_panic(217, 67109359, 0, 0);
f__quote(t2845, t2846, v2, t2848);
} else {
S_3__Out * t2849 = v0->f0;
tn_arr * t2850 = v0->f2;
int32_t t2851 = v1.f1;
int32_t t2852; if (__builtin_expect(__builtin_add_overflow(v2, t2851, &t2852), 0)) tn_panic(217, 67109359, 0, 0);
f__say_part(t2849, t2850, v2, t2852);
}
} else {
S_3__Out * t2853 = v0->f0;
tn_str * t2854;
int32_t t2855 = v1.f0;
uint8_t t2856 = (t2855 == 0);
switch (t2856) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s2857 = { 4, { 110,117,108,108,0 } };
t2854 = ((tn_str *)&s2857);
break;
}
default: {
tn_str * t2858;
int32_t t2859 = v1.f1;
uint8_t t2860 = (t2859 > 0);
switch (t2860) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s2861 = { 4, { 116,114,117,101,0 } };
t2858 = ((tn_str *)&s2861);
break;
}
default: {
static const struct { int32_t len; char d[6]; } s2862 = { 5, { 102,97,108,115,101,0 } };
t2858 = ((tn_str *)&s2862);
break;
}
}
t2854 = t2858;
break;
}
}
f__say(t2853, t2854);
}
}
static __attribute__((always_inline)) inline void f__dump__3(S_3__Writer * v0, int32_t v1, uint8_t v2) {
tn_arr * v3;
S_3_Row v4;
S_3__Out * v5;
uint8_t v6;
uint8_t v7;
uint8_t v8;
int32_t v9;
int32_t v10;
S_3_Row v11;
tn_arr * t2863 = v0->f1;
v3 = t2863;
int32_t t2864 = v0->f4;
int64_t t2865 = (int64_t)t2864;
if (__builtin_expect((uint64_t)t2865 >= (uint64_t)v3->len, 0)) tn_panic(1, 67109368, t2865, v3->len);
S_3_Row t2866 = ((S_3_Row *)v3->p)[t2865];
v4 = t2866;
int32_t t2867 = v4.f0;
if ((t2867 < 4)) {
f__dump_simple(v0, v4);
return;
}
int32_t t2868 = v0->f4;
int32_t t2869; if (__builtin_expect(__builtin_add_overflow(t2868, 1, &t2869), 0)) tn_panic(217, 67109373, 0, 0);
v0->f4 = t2869;
S_3__Out * t2870 = v0->f0;
v5 = t2870;
int32_t t2871 = v4.f0;
v6 = (t2871 == 5);
uint8_t t2872 = v2;
if (t2872) {
uint8_t t2873;
uint8_t t2874 = v6;
switch (t2874) {
case INT64_C(1):
{
int32_t t2875 = v0->f4;
int32_t t2876 = v4.f1;
uint8_t t2877 = f__one_line_object(v0, t2875, t2876);
t2873 = t2877;
break;
}
default: {
int32_t t2878 = v0->f4;
int32_t t2879 = v4.f1;
uint8_t t2880 = f__one_line_list(v0, t2878, t2879);
t2873 = t2880;
break;
}
}
t2872 = t2873;
}
v7 = t2872;
uint8_t t2881 = v2;
if (t2881) {
t2881 = (!v7);
}
uint8_t t2882 = t2881;
if (t2882) {
int32_t t2883 = v4.f1;
t2882 = (t2883 > 0);
}
v8 = t2882;
int32_t t2884;
uint8_t t2885 = v6;
switch (t2885) {
case INT64_C(1):
{
t2884 = 123;
break;
}
default: {
t2884 = 91;
break;
}
}
f__say_byte(v5, t2884);
int32_t t2886 = v4.f1;
int32_t t2887 = t2886;
int64_t l2888 = v3->len; void *d2888 = v3->p;
{
for (v9 = 0; v9 < t2887; v9++) { 
if ((v9 > 0)) {
f__say_byte(v5, 44);
if (v7) {
f__say_byte(v5, 32);
}
}
if (v8) {
int32_t t2890; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t2890), 0)) tn_panic(217, 67109384, 0, 0);
f__line(v0, t2890);
}
if (v6) {
int32_t t2891 = v0->f5;
v10 = t2891;
int32_t t2892 = v0->f4;
int64_t t2893 = (int64_t)t2892;
if (__builtin_expect((uint64_t)t2893 >= (uint64_t)l2888, 0)) tn_panic(1, 67109387, t2893, l2888);
int32_t t2894 = ((S_3_Row *)d2888)[t2893].f1;
int32_t t2895; if (__builtin_expect(__builtin_add_overflow(v10, t2894, &t2895), 0)) tn_panic(217, 67109387, 0, 0);
v0->f5 = t2895;
int32_t t2896 = v0->f4;
int32_t t2897; if (__builtin_expect(__builtin_add_overflow(t2896, 1, &t2897), 0)) tn_panic(217, 67109388, 0, 0);
v0->f4 = t2897;
tn_arr * t2898 = v0->f2;
int32_t t2899 = v0->f5;
f__quote(v5, t2898, v10, t2899);
f__say_byte(v5, 58);
if (v2) {
f__say_byte(v5, 32);
}
}
int32_t t2900 = v0->f4;
int64_t t2901 = (int64_t)t2900;
if (__builtin_expect((uint64_t)t2901 >= (uint64_t)l2888, 0)) tn_panic(1, 67109393, t2901, l2888);
S_3_Row t2902 = ((S_3_Row *)d2888)[t2901];
v11 = t2902;
int32_t t2903 = v11.f0;
if ((t2903 < 4)) {
f__dump_simple(v0, v11);
} else {
int32_t t2904; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t2904), 0)) tn_panic(217, 67109394, 0, 0);
f__dump(v0, t2904, v8);
}
}

}

if (v8) {
f__line(v0, v1);
}
int32_t t2905;
uint8_t t2906 = v6;
switch (t2906) {
case INT64_C(1):
{
t2905 = 125;
break;
}
default: {
t2905 = 93;
break;
}
}
f__say_byte(v5, t2905);
}
static __attribute__((always_inline)) inline void f__dump__2(S_3__Writer * v0, int32_t v1, uint8_t v2) {
tn_arr * v3;
S_3_Row v4;
S_3__Out * v5;
uint8_t v6;
uint8_t v7;
uint8_t v8;
int32_t v9;
int32_t v10;
S_3_Row v11;
tn_arr * t2907 = v0->f1;
v3 = t2907;
int32_t t2908 = v0->f4;
int64_t t2909 = (int64_t)t2908;
if (__builtin_expect((uint64_t)t2909 >= (uint64_t)v3->len, 0)) tn_panic(1, 67109368, t2909, v3->len);
S_3_Row t2910 = ((S_3_Row *)v3->p)[t2909];
v4 = t2910;
int32_t t2911 = v4.f0;
if ((t2911 < 4)) {
f__dump_simple(v0, v4);
return;
}
int32_t t2912 = v0->f4;
int32_t t2913; if (__builtin_expect(__builtin_add_overflow(t2912, 1, &t2913), 0)) tn_panic(217, 67109373, 0, 0);
v0->f4 = t2913;
S_3__Out * t2914 = v0->f0;
v5 = t2914;
int32_t t2915 = v4.f0;
v6 = (t2915 == 5);
uint8_t t2916 = v2;
if (t2916) {
uint8_t t2917;
uint8_t t2918 = v6;
switch (t2918) {
case INT64_C(1):
{
int32_t t2919 = v0->f4;
int32_t t2920 = v4.f1;
uint8_t t2921 = f__one_line_object(v0, t2919, t2920);
t2917 = t2921;
break;
}
default: {
int32_t t2922 = v0->f4;
int32_t t2923 = v4.f1;
uint8_t t2924 = f__one_line_list(v0, t2922, t2923);
t2917 = t2924;
break;
}
}
t2916 = t2917;
}
v7 = t2916;
uint8_t t2925 = v2;
if (t2925) {
t2925 = (!v7);
}
uint8_t t2926 = t2925;
if (t2926) {
int32_t t2927 = v4.f1;
t2926 = (t2927 > 0);
}
v8 = t2926;
int32_t t2928;
uint8_t t2929 = v6;
switch (t2929) {
case INT64_C(1):
{
t2928 = 123;
break;
}
default: {
t2928 = 91;
break;
}
}
f__say_byte(v5, t2928);
int32_t t2930 = v4.f1;
int32_t t2931 = t2930;
int64_t l2932 = v3->len; void *d2932 = v3->p;
{
for (v9 = 0; v9 < t2931; v9++) { 
if ((v9 > 0)) {
f__say_byte(v5, 44);
if (v7) {
f__say_byte(v5, 32);
}
}
if (v8) {
int32_t t2934; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t2934), 0)) tn_panic(217, 67109384, 0, 0);
f__line(v0, t2934);
}
if (v6) {
int32_t t2935 = v0->f5;
v10 = t2935;
int32_t t2936 = v0->f4;
int64_t t2937 = (int64_t)t2936;
if (__builtin_expect((uint64_t)t2937 >= (uint64_t)l2932, 0)) tn_panic(1, 67109387, t2937, l2932);
int32_t t2938 = ((S_3_Row *)d2932)[t2937].f1;
int32_t t2939; if (__builtin_expect(__builtin_add_overflow(v10, t2938, &t2939), 0)) tn_panic(217, 67109387, 0, 0);
v0->f5 = t2939;
int32_t t2940 = v0->f4;
int32_t t2941; if (__builtin_expect(__builtin_add_overflow(t2940, 1, &t2941), 0)) tn_panic(217, 67109388, 0, 0);
v0->f4 = t2941;
tn_arr * t2942 = v0->f2;
int32_t t2943 = v0->f5;
f__quote(v5, t2942, v10, t2943);
f__say_byte(v5, 58);
if (v2) {
f__say_byte(v5, 32);
}
}
int32_t t2944 = v0->f4;
int64_t t2945 = (int64_t)t2944;
if (__builtin_expect((uint64_t)t2945 >= (uint64_t)l2932, 0)) tn_panic(1, 67109393, t2945, l2932);
S_3_Row t2946 = ((S_3_Row *)d2932)[t2945];
v11 = t2946;
int32_t t2947 = v11.f0;
if ((t2947 < 4)) {
f__dump_simple(v0, v11);
} else {
int32_t t2948; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t2948), 0)) tn_panic(217, 67109394, 0, 0);
f__dump__3(v0, t2948, v8);
}
}

}

if (v8) {
f__line(v0, v1);
}
int32_t t2949;
uint8_t t2950 = v6;
switch (t2950) {
case INT64_C(1):
{
t2949 = 125;
break;
}
default: {
t2949 = 93;
break;
}
}
f__say_byte(v5, t2949);
}
static __attribute__((always_inline)) inline void f__dump__1(S_3__Writer * v0, int32_t v1, uint8_t v2) {
tn_arr * v3;
S_3_Row v4;
S_3__Out * v5;
uint8_t v6;
uint8_t v7;
uint8_t v8;
int32_t v9;
int32_t v10;
S_3_Row v11;
tn_arr * t2951 = v0->f1;
v3 = t2951;
int32_t t2952 = v0->f4;
int64_t t2953 = (int64_t)t2952;
if (__builtin_expect((uint64_t)t2953 >= (uint64_t)v3->len, 0)) tn_panic(1, 67109368, t2953, v3->len);
S_3_Row t2954 = ((S_3_Row *)v3->p)[t2953];
v4 = t2954;
int32_t t2955 = v4.f0;
if ((t2955 < 4)) {
f__dump_simple(v0, v4);
return;
}
int32_t t2956 = v0->f4;
int32_t t2957; if (__builtin_expect(__builtin_add_overflow(t2956, 1, &t2957), 0)) tn_panic(217, 67109373, 0, 0);
v0->f4 = t2957;
S_3__Out * t2958 = v0->f0;
v5 = t2958;
int32_t t2959 = v4.f0;
v6 = (t2959 == 5);
uint8_t t2960 = v2;
if (t2960) {
uint8_t t2961;
uint8_t t2962 = v6;
switch (t2962) {
case INT64_C(1):
{
int32_t t2963 = v0->f4;
int32_t t2964 = v4.f1;
uint8_t t2965 = f__one_line_object(v0, t2963, t2964);
t2961 = t2965;
break;
}
default: {
int32_t t2966 = v0->f4;
int32_t t2967 = v4.f1;
uint8_t t2968 = f__one_line_list(v0, t2966, t2967);
t2961 = t2968;
break;
}
}
t2960 = t2961;
}
v7 = t2960;
uint8_t t2969 = v2;
if (t2969) {
t2969 = (!v7);
}
uint8_t t2970 = t2969;
if (t2970) {
int32_t t2971 = v4.f1;
t2970 = (t2971 > 0);
}
v8 = t2970;
int32_t t2972;
uint8_t t2973 = v6;
switch (t2973) {
case INT64_C(1):
{
t2972 = 123;
break;
}
default: {
t2972 = 91;
break;
}
}
f__say_byte(v5, t2972);
int32_t t2974 = v4.f1;
int32_t t2975 = t2974;
int64_t l2976 = v3->len; void *d2976 = v3->p;
{
for (v9 = 0; v9 < t2975; v9++) { 
if ((v9 > 0)) {
f__say_byte(v5, 44);
if (v7) {
f__say_byte(v5, 32);
}
}
if (v8) {
int32_t t2978; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t2978), 0)) tn_panic(217, 67109384, 0, 0);
f__line(v0, t2978);
}
if (v6) {
int32_t t2979 = v0->f5;
v10 = t2979;
int32_t t2980 = v0->f4;
int64_t t2981 = (int64_t)t2980;
if (__builtin_expect((uint64_t)t2981 >= (uint64_t)l2976, 0)) tn_panic(1, 67109387, t2981, l2976);
int32_t t2982 = ((S_3_Row *)d2976)[t2981].f1;
int32_t t2983; if (__builtin_expect(__builtin_add_overflow(v10, t2982, &t2983), 0)) tn_panic(217, 67109387, 0, 0);
v0->f5 = t2983;
int32_t t2984 = v0->f4;
int32_t t2985; if (__builtin_expect(__builtin_add_overflow(t2984, 1, &t2985), 0)) tn_panic(217, 67109388, 0, 0);
v0->f4 = t2985;
tn_arr * t2986 = v0->f2;
int32_t t2987 = v0->f5;
f__quote(v5, t2986, v10, t2987);
f__say_byte(v5, 58);
if (v2) {
f__say_byte(v5, 32);
}
}
int32_t t2988 = v0->f4;
int64_t t2989 = (int64_t)t2988;
if (__builtin_expect((uint64_t)t2989 >= (uint64_t)l2976, 0)) tn_panic(1, 67109393, t2989, l2976);
S_3_Row t2990 = ((S_3_Row *)d2976)[t2989];
v11 = t2990;
int32_t t2991 = v11.f0;
if ((t2991 < 4)) {
f__dump_simple(v0, v11);
} else {
int32_t t2992; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t2992), 0)) tn_panic(217, 67109394, 0, 0);
f__dump__2(v0, t2992, v8);
}
}

}

if (v8) {
f__line(v0, v1);
}
int32_t t2993;
uint8_t t2994 = v6;
switch (t2994) {
case INT64_C(1):
{
t2993 = 125;
break;
}
default: {
t2993 = 93;
break;
}
}
f__say_byte(v5, t2993);
}
static void f__dump(S_3__Writer * v0, int32_t v1, uint8_t v2) {
tn_arr * v3;
S_3_Row v4;
S_3__Out * v5;
uint8_t v6;
uint8_t v7;
uint8_t v8;
int32_t v9;
int32_t v10;
S_3_Row v11;
tn_arr * t2995 = v0->f1;
v3 = t2995;
int32_t t2996 = v0->f4;
int64_t t2997 = (int64_t)t2996;
if (__builtin_expect((uint64_t)t2997 >= (uint64_t)v3->len, 0)) tn_panic(1, 67109368, t2997, v3->len);
S_3_Row t2998 = ((S_3_Row *)v3->p)[t2997];
v4 = t2998;
int32_t t2999 = v4.f0;
if ((t2999 < 4)) {
f__dump_simple(v0, v4);
return;
}
int32_t t3000 = v0->f4;
int32_t t3001; if (__builtin_expect(__builtin_add_overflow(t3000, 1, &t3001), 0)) tn_panic(217, 67109373, 0, 0);
v0->f4 = t3001;
S_3__Out * t3002 = v0->f0;
v5 = t3002;
int32_t t3003 = v4.f0;
v6 = (t3003 == 5);
uint8_t t3004 = v2;
if (t3004) {
uint8_t t3005;
uint8_t t3006 = v6;
switch (t3006) {
case INT64_C(1):
{
int32_t t3007 = v0->f4;
int32_t t3008 = v4.f1;
uint8_t t3009 = f__one_line_object(v0, t3007, t3008);
t3005 = t3009;
break;
}
default: {
int32_t t3010 = v0->f4;
int32_t t3011 = v4.f1;
uint8_t t3012 = f__one_line_list(v0, t3010, t3011);
t3005 = t3012;
break;
}
}
t3004 = t3005;
}
v7 = t3004;
uint8_t t3013 = v2;
if (t3013) {
t3013 = (!v7);
}
uint8_t t3014 = t3013;
if (t3014) {
int32_t t3015 = v4.f1;
t3014 = (t3015 > 0);
}
v8 = t3014;
int32_t t3016;
uint8_t t3017 = v6;
switch (t3017) {
case INT64_C(1):
{
t3016 = 123;
break;
}
default: {
t3016 = 91;
break;
}
}
f__say_byte(v5, t3016);
int32_t t3018 = v4.f1;
int32_t t3019 = t3018;
int64_t l3020 = v3->len; void *d3020 = v3->p;
{
for (v9 = 0; v9 < t3019; v9++) { 
if ((v9 > 0)) {
f__say_byte(v5, 44);
if (v7) {
f__say_byte(v5, 32);
}
}
if (v8) {
int32_t t3022; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t3022), 0)) tn_panic(217, 67109384, 0, 0);
f__line(v0, t3022);
}
if (v6) {
int32_t t3023 = v0->f5;
v10 = t3023;
int32_t t3024 = v0->f4;
int64_t t3025 = (int64_t)t3024;
if (__builtin_expect((uint64_t)t3025 >= (uint64_t)l3020, 0)) tn_panic(1, 67109387, t3025, l3020);
int32_t t3026 = ((S_3_Row *)d3020)[t3025].f1;
int32_t t3027; if (__builtin_expect(__builtin_add_overflow(v10, t3026, &t3027), 0)) tn_panic(217, 67109387, 0, 0);
v0->f5 = t3027;
int32_t t3028 = v0->f4;
int32_t t3029; if (__builtin_expect(__builtin_add_overflow(t3028, 1, &t3029), 0)) tn_panic(217, 67109388, 0, 0);
v0->f4 = t3029;
tn_arr * t3030 = v0->f2;
int32_t t3031 = v0->f5;
f__quote(v5, t3030, v10, t3031);
f__say_byte(v5, 58);
if (v2) {
f__say_byte(v5, 32);
}
}
int32_t t3032 = v0->f4;
int64_t t3033 = (int64_t)t3032;
if (__builtin_expect((uint64_t)t3033 >= (uint64_t)l3020, 0)) tn_panic(1, 67109393, t3033, l3020);
S_3_Row t3034 = ((S_3_Row *)d3020)[t3033];
v11 = t3034;
int32_t t3035 = v11.f0;
if ((t3035 < 4)) {
f__dump_simple(v0, v11);
} else {
int32_t t3036; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t3036), 0)) tn_panic(217, 67109394, 0, 0);
f__dump__1(v0, t3036, v8);
}
}

}

if (v8) {
f__line(v0, v1);
}
int32_t t3037;
uint8_t t3038 = v6;
switch (t3038) {
case INT64_C(1):
{
t3037 = 125;
break;
}
default: {
t3037 = 93;
break;
}
}
f__say_byte(v5, t3037);
}
static int32_t f_dump(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3) {
S_3__Writer * v4;
char *mark = tn_mark();
S_3__Out * t3039 = tn_alloc(sizeof(S_3__Out));
t3039->f0 = v3;
t3039->f1 = 0;
int32_t t3040 = v2 > 0 ? v2 : 0;
S_3__Writer * t3041 = tn_alloc(sizeof(S_3__Writer));
t3041->f0 = t3039;
t3041->f1 = v0;
t3041->f2 = v1;
t3041->f3 = t3040;
t3041->f4 = 0;
t3041->f5 = 0;
v4 = t3041;
int32_t t3042 = v0->len;
if ((t3042 > 0)) {
f__dump(v4, 0, (v2 >= 0));
}
S_3__Out * t3043 = v4->f0;
int32_t t3044 = t3043->f1;
int32_t t3045 = t3044;
tn_release(mark); return t3045;
}
static __attribute__((always_inline)) inline void f__rows__6(S_3_Node * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t3046 = v0->f0;
if ((t3046 >= 4)) {
int32_t t3047 = v0->f0;
tn_arr * t3048 = v0->f3;
int32_t t3049 = t3048->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3047, .f1 = t3049 });
tn_arr * t3050 = v0->f3;
int32_t t3051 = t3050->len;
int32_t t3052 = t3051;
tn_side sv0; tn_side_enter(&sv0);
char *m3053 = tn_mark();
{
for (v3 = 0; v3 < t3052; v3++) { tn_release(m3053);
int32_t t3055 = v0->f0;
if ((t3055 == 5)) {
tn_arr * t3056 = v0->f2;
int64_t t3057 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3057 >= (uint64_t)t3056->len, 0)) tn_panic(1, 67109413, t3057, t3056->len);
tn_str * t3058 = ((tn_str * *)t3056->p)[t3057];
int32_t t3059 = t3058->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), (ks ? ks : &sv0));
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = 6, .f1 = t3059 });
tn_arr * t3060 = v0->f2;
int64_t t3061 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3061 >= (uint64_t)t3060->len, 0)) tn_panic(1, 67109414, t3061, t3060->len);
tn_str * t3062 = ((tn_str * *)t3060->p)[t3061];
tn_str * t3063 = t3062;
int32_t t3064 = t3063->len;
for (int64_t it3063 = 0; it3063 < t3064; it3063++) { 
v4 = (uint8_t)t3063->d[it3063];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, (ks ? ks : &sv0));
((tn_u8 *)v2->p)[v2->len++] = v4;
}


}
tn_arr * t3066 = v0->f3;
int64_t t3067 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3067 >= (uint64_t)t3066->len, 0)) tn_panic(1, 67109416, t3067, t3066->len);
S_3_Node * t3068 = ((S_3_Node * *)t3066->p)[t3067];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__rows(t3068, v1, v2);
}
tn_release(m3053);
}
tn_side_exit(&sv0);
return;
}
int32_t t3069 = v0->f0;
int32_t t3070;
int32_t t3071 = v0->f0;
uint8_t t3072 = (t3071 == 1);
switch (t3072) {
case INT64_C(1):
{
int32_t t3073;
tn_str * t3074 = v0->f1;
static const struct { int32_t len; char d[5]; } s3075 = { 4, { 116,114,117,101,0 } };
uint8_t t3076 = ((uint8_t)tn_streq(t3074, ((tn_str *)&s3075)));
switch (t3076) {
case INT64_C(1):
{
t3073 = 1;
break;
}
default: {
t3073 = 0;
break;
}
}
t3070 = t3073;
break;
}
default: {
tn_str * t3077 = v0->f1;
int32_t t3078 = t3077->len;
t3070 = t3078;
break;
}
}
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3069, .f1 = t3070 });
int32_t t3079 = v0->f0;
uint8_t t3080 = (t3079 == 2);
if (!t3080) {
int32_t t3081 = v0->f0;
t3080 = (t3081 == 3);
}
if (t3080) {
tn_str * t3082 = v0->f1;
tn_str * t3083 = t3082;
int32_t t3084 = t3083->len;
for (int64_t it3083 = 0; it3083 < t3084; it3083++) { 
v5 = (uint8_t)t3083->d[it3083];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, ks);
((tn_u8 *)v2->p)[v2->len++] = v5;
}


}
}
static __attribute__((always_inline)) inline void f__rows__5(S_3_Node * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t3086 = v0->f0;
if ((t3086 >= 4)) {
int32_t t3087 = v0->f0;
tn_arr * t3088 = v0->f3;
int32_t t3089 = t3088->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3087, .f1 = t3089 });
tn_arr * t3090 = v0->f3;
int32_t t3091 = t3090->len;
int32_t t3092 = t3091;
tn_side sv0; tn_side_enter(&sv0);
char *m3093 = tn_mark();
{
for (v3 = 0; v3 < t3092; v3++) { tn_release(m3093);
int32_t t3095 = v0->f0;
if ((t3095 == 5)) {
tn_arr * t3096 = v0->f2;
int64_t t3097 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3097 >= (uint64_t)t3096->len, 0)) tn_panic(1, 67109413, t3097, t3096->len);
tn_str * t3098 = ((tn_str * *)t3096->p)[t3097];
int32_t t3099 = t3098->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), (ks ? ks : &sv0));
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = 6, .f1 = t3099 });
tn_arr * t3100 = v0->f2;
int64_t t3101 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3101 >= (uint64_t)t3100->len, 0)) tn_panic(1, 67109414, t3101, t3100->len);
tn_str * t3102 = ((tn_str * *)t3100->p)[t3101];
tn_str * t3103 = t3102;
int32_t t3104 = t3103->len;
for (int64_t it3103 = 0; it3103 < t3104; it3103++) { 
v4 = (uint8_t)t3103->d[it3103];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, (ks ? ks : &sv0));
((tn_u8 *)v2->p)[v2->len++] = v4;
}


}
tn_arr * t3106 = v0->f3;
int64_t t3107 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3107 >= (uint64_t)t3106->len, 0)) tn_panic(1, 67109416, t3107, t3106->len);
S_3_Node * t3108 = ((S_3_Node * *)t3106->p)[t3107];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__rows__6(t3108, v1, v2);
}
tn_release(m3093);
}
tn_side_exit(&sv0);
return;
}
int32_t t3109 = v0->f0;
int32_t t3110;
int32_t t3111 = v0->f0;
uint8_t t3112 = (t3111 == 1);
switch (t3112) {
case INT64_C(1):
{
int32_t t3113;
tn_str * t3114 = v0->f1;
static const struct { int32_t len; char d[5]; } s3115 = { 4, { 116,114,117,101,0 } };
uint8_t t3116 = ((uint8_t)tn_streq(t3114, ((tn_str *)&s3115)));
switch (t3116) {
case INT64_C(1):
{
t3113 = 1;
break;
}
default: {
t3113 = 0;
break;
}
}
t3110 = t3113;
break;
}
default: {
tn_str * t3117 = v0->f1;
int32_t t3118 = t3117->len;
t3110 = t3118;
break;
}
}
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3109, .f1 = t3110 });
int32_t t3119 = v0->f0;
uint8_t t3120 = (t3119 == 2);
if (!t3120) {
int32_t t3121 = v0->f0;
t3120 = (t3121 == 3);
}
if (t3120) {
tn_str * t3122 = v0->f1;
tn_str * t3123 = t3122;
int32_t t3124 = t3123->len;
for (int64_t it3123 = 0; it3123 < t3124; it3123++) { 
v5 = (uint8_t)t3123->d[it3123];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, ks);
((tn_u8 *)v2->p)[v2->len++] = v5;
}


}
}
static __attribute__((always_inline)) inline void f__rows__4(S_3_Node * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t3126 = v0->f0;
if ((t3126 >= 4)) {
int32_t t3127 = v0->f0;
tn_arr * t3128 = v0->f3;
int32_t t3129 = t3128->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3127, .f1 = t3129 });
tn_arr * t3130 = v0->f3;
int32_t t3131 = t3130->len;
int32_t t3132 = t3131;
tn_side sv0; tn_side_enter(&sv0);
char *m3133 = tn_mark();
{
for (v3 = 0; v3 < t3132; v3++) { tn_release(m3133);
int32_t t3135 = v0->f0;
if ((t3135 == 5)) {
tn_arr * t3136 = v0->f2;
int64_t t3137 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3137 >= (uint64_t)t3136->len, 0)) tn_panic(1, 67109413, t3137, t3136->len);
tn_str * t3138 = ((tn_str * *)t3136->p)[t3137];
int32_t t3139 = t3138->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), (ks ? ks : &sv0));
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = 6, .f1 = t3139 });
tn_arr * t3140 = v0->f2;
int64_t t3141 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3141 >= (uint64_t)t3140->len, 0)) tn_panic(1, 67109414, t3141, t3140->len);
tn_str * t3142 = ((tn_str * *)t3140->p)[t3141];
tn_str * t3143 = t3142;
int32_t t3144 = t3143->len;
for (int64_t it3143 = 0; it3143 < t3144; it3143++) { 
v4 = (uint8_t)t3143->d[it3143];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, (ks ? ks : &sv0));
((tn_u8 *)v2->p)[v2->len++] = v4;
}


}
tn_arr * t3146 = v0->f3;
int64_t t3147 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3147 >= (uint64_t)t3146->len, 0)) tn_panic(1, 67109416, t3147, t3146->len);
S_3_Node * t3148 = ((S_3_Node * *)t3146->p)[t3147];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__rows__5(t3148, v1, v2);
}
tn_release(m3133);
}
tn_side_exit(&sv0);
return;
}
int32_t t3149 = v0->f0;
int32_t t3150;
int32_t t3151 = v0->f0;
uint8_t t3152 = (t3151 == 1);
switch (t3152) {
case INT64_C(1):
{
int32_t t3153;
tn_str * t3154 = v0->f1;
static const struct { int32_t len; char d[5]; } s3155 = { 4, { 116,114,117,101,0 } };
uint8_t t3156 = ((uint8_t)tn_streq(t3154, ((tn_str *)&s3155)));
switch (t3156) {
case INT64_C(1):
{
t3153 = 1;
break;
}
default: {
t3153 = 0;
break;
}
}
t3150 = t3153;
break;
}
default: {
tn_str * t3157 = v0->f1;
int32_t t3158 = t3157->len;
t3150 = t3158;
break;
}
}
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3149, .f1 = t3150 });
int32_t t3159 = v0->f0;
uint8_t t3160 = (t3159 == 2);
if (!t3160) {
int32_t t3161 = v0->f0;
t3160 = (t3161 == 3);
}
if (t3160) {
tn_str * t3162 = v0->f1;
tn_str * t3163 = t3162;
int32_t t3164 = t3163->len;
for (int64_t it3163 = 0; it3163 < t3164; it3163++) { 
v5 = (uint8_t)t3163->d[it3163];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, ks);
((tn_u8 *)v2->p)[v2->len++] = v5;
}


}
}
static __attribute__((always_inline)) inline void f__rows__3(S_3_Node * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t3166 = v0->f0;
if ((t3166 >= 4)) {
int32_t t3167 = v0->f0;
tn_arr * t3168 = v0->f3;
int32_t t3169 = t3168->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3167, .f1 = t3169 });
tn_arr * t3170 = v0->f3;
int32_t t3171 = t3170->len;
int32_t t3172 = t3171;
tn_side sv0; tn_side_enter(&sv0);
char *m3173 = tn_mark();
{
for (v3 = 0; v3 < t3172; v3++) { tn_release(m3173);
int32_t t3175 = v0->f0;
if ((t3175 == 5)) {
tn_arr * t3176 = v0->f2;
int64_t t3177 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3177 >= (uint64_t)t3176->len, 0)) tn_panic(1, 67109413, t3177, t3176->len);
tn_str * t3178 = ((tn_str * *)t3176->p)[t3177];
int32_t t3179 = t3178->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), (ks ? ks : &sv0));
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = 6, .f1 = t3179 });
tn_arr * t3180 = v0->f2;
int64_t t3181 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3181 >= (uint64_t)t3180->len, 0)) tn_panic(1, 67109414, t3181, t3180->len);
tn_str * t3182 = ((tn_str * *)t3180->p)[t3181];
tn_str * t3183 = t3182;
int32_t t3184 = t3183->len;
for (int64_t it3183 = 0; it3183 < t3184; it3183++) { 
v4 = (uint8_t)t3183->d[it3183];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, (ks ? ks : &sv0));
((tn_u8 *)v2->p)[v2->len++] = v4;
}


}
tn_arr * t3186 = v0->f3;
int64_t t3187 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3187 >= (uint64_t)t3186->len, 0)) tn_panic(1, 67109416, t3187, t3186->len);
S_3_Node * t3188 = ((S_3_Node * *)t3186->p)[t3187];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__rows__4(t3188, v1, v2);
}
tn_release(m3173);
}
tn_side_exit(&sv0);
return;
}
int32_t t3189 = v0->f0;
int32_t t3190;
int32_t t3191 = v0->f0;
uint8_t t3192 = (t3191 == 1);
switch (t3192) {
case INT64_C(1):
{
int32_t t3193;
tn_str * t3194 = v0->f1;
static const struct { int32_t len; char d[5]; } s3195 = { 4, { 116,114,117,101,0 } };
uint8_t t3196 = ((uint8_t)tn_streq(t3194, ((tn_str *)&s3195)));
switch (t3196) {
case INT64_C(1):
{
t3193 = 1;
break;
}
default: {
t3193 = 0;
break;
}
}
t3190 = t3193;
break;
}
default: {
tn_str * t3197 = v0->f1;
int32_t t3198 = t3197->len;
t3190 = t3198;
break;
}
}
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3189, .f1 = t3190 });
int32_t t3199 = v0->f0;
uint8_t t3200 = (t3199 == 2);
if (!t3200) {
int32_t t3201 = v0->f0;
t3200 = (t3201 == 3);
}
if (t3200) {
tn_str * t3202 = v0->f1;
tn_str * t3203 = t3202;
int32_t t3204 = t3203->len;
for (int64_t it3203 = 0; it3203 < t3204; it3203++) { 
v5 = (uint8_t)t3203->d[it3203];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, ks);
((tn_u8 *)v2->p)[v2->len++] = v5;
}


}
}
static __attribute__((always_inline)) inline void f__rows__2(S_3_Node * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t3206 = v0->f0;
if ((t3206 >= 4)) {
int32_t t3207 = v0->f0;
tn_arr * t3208 = v0->f3;
int32_t t3209 = t3208->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3207, .f1 = t3209 });
tn_arr * t3210 = v0->f3;
int32_t t3211 = t3210->len;
int32_t t3212 = t3211;
tn_side sv0; tn_side_enter(&sv0);
char *m3213 = tn_mark();
{
for (v3 = 0; v3 < t3212; v3++) { tn_release(m3213);
int32_t t3215 = v0->f0;
if ((t3215 == 5)) {
tn_arr * t3216 = v0->f2;
int64_t t3217 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3217 >= (uint64_t)t3216->len, 0)) tn_panic(1, 67109413, t3217, t3216->len);
tn_str * t3218 = ((tn_str * *)t3216->p)[t3217];
int32_t t3219 = t3218->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), (ks ? ks : &sv0));
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = 6, .f1 = t3219 });
tn_arr * t3220 = v0->f2;
int64_t t3221 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3221 >= (uint64_t)t3220->len, 0)) tn_panic(1, 67109414, t3221, t3220->len);
tn_str * t3222 = ((tn_str * *)t3220->p)[t3221];
tn_str * t3223 = t3222;
int32_t t3224 = t3223->len;
for (int64_t it3223 = 0; it3223 < t3224; it3223++) { 
v4 = (uint8_t)t3223->d[it3223];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, (ks ? ks : &sv0));
((tn_u8 *)v2->p)[v2->len++] = v4;
}


}
tn_arr * t3226 = v0->f3;
int64_t t3227 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3227 >= (uint64_t)t3226->len, 0)) tn_panic(1, 67109416, t3227, t3226->len);
S_3_Node * t3228 = ((S_3_Node * *)t3226->p)[t3227];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__rows__3(t3228, v1, v2);
}
tn_release(m3213);
}
tn_side_exit(&sv0);
return;
}
int32_t t3229 = v0->f0;
int32_t t3230;
int32_t t3231 = v0->f0;
uint8_t t3232 = (t3231 == 1);
switch (t3232) {
case INT64_C(1):
{
int32_t t3233;
tn_str * t3234 = v0->f1;
static const struct { int32_t len; char d[5]; } s3235 = { 4, { 116,114,117,101,0 } };
uint8_t t3236 = ((uint8_t)tn_streq(t3234, ((tn_str *)&s3235)));
switch (t3236) {
case INT64_C(1):
{
t3233 = 1;
break;
}
default: {
t3233 = 0;
break;
}
}
t3230 = t3233;
break;
}
default: {
tn_str * t3237 = v0->f1;
int32_t t3238 = t3237->len;
t3230 = t3238;
break;
}
}
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3229, .f1 = t3230 });
int32_t t3239 = v0->f0;
uint8_t t3240 = (t3239 == 2);
if (!t3240) {
int32_t t3241 = v0->f0;
t3240 = (t3241 == 3);
}
if (t3240) {
tn_str * t3242 = v0->f1;
tn_str * t3243 = t3242;
int32_t t3244 = t3243->len;
for (int64_t it3243 = 0; it3243 < t3244; it3243++) { 
v5 = (uint8_t)t3243->d[it3243];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, ks);
((tn_u8 *)v2->p)[v2->len++] = v5;
}


}
}
static __attribute__((always_inline)) inline void f__rows__1(S_3_Node * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t3246 = v0->f0;
if ((t3246 >= 4)) {
int32_t t3247 = v0->f0;
tn_arr * t3248 = v0->f3;
int32_t t3249 = t3248->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3247, .f1 = t3249 });
tn_arr * t3250 = v0->f3;
int32_t t3251 = t3250->len;
int32_t t3252 = t3251;
tn_side sv0; tn_side_enter(&sv0);
char *m3253 = tn_mark();
{
for (v3 = 0; v3 < t3252; v3++) { tn_release(m3253);
int32_t t3255 = v0->f0;
if ((t3255 == 5)) {
tn_arr * t3256 = v0->f2;
int64_t t3257 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3257 >= (uint64_t)t3256->len, 0)) tn_panic(1, 67109413, t3257, t3256->len);
tn_str * t3258 = ((tn_str * *)t3256->p)[t3257];
int32_t t3259 = t3258->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), (ks ? ks : &sv0));
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = 6, .f1 = t3259 });
tn_arr * t3260 = v0->f2;
int64_t t3261 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3261 >= (uint64_t)t3260->len, 0)) tn_panic(1, 67109414, t3261, t3260->len);
tn_str * t3262 = ((tn_str * *)t3260->p)[t3261];
tn_str * t3263 = t3262;
int32_t t3264 = t3263->len;
for (int64_t it3263 = 0; it3263 < t3264; it3263++) { 
v4 = (uint8_t)t3263->d[it3263];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, (ks ? ks : &sv0));
((tn_u8 *)v2->p)[v2->len++] = v4;
}


}
tn_arr * t3266 = v0->f3;
int64_t t3267 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3267 >= (uint64_t)t3266->len, 0)) tn_panic(1, 67109416, t3267, t3266->len);
S_3_Node * t3268 = ((S_3_Node * *)t3266->p)[t3267];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__rows__2(t3268, v1, v2);
}
tn_release(m3253);
}
tn_side_exit(&sv0);
return;
}
int32_t t3269 = v0->f0;
int32_t t3270;
int32_t t3271 = v0->f0;
uint8_t t3272 = (t3271 == 1);
switch (t3272) {
case INT64_C(1):
{
int32_t t3273;
tn_str * t3274 = v0->f1;
static const struct { int32_t len; char d[5]; } s3275 = { 4, { 116,114,117,101,0 } };
uint8_t t3276 = ((uint8_t)tn_streq(t3274, ((tn_str *)&s3275)));
switch (t3276) {
case INT64_C(1):
{
t3273 = 1;
break;
}
default: {
t3273 = 0;
break;
}
}
t3270 = t3273;
break;
}
default: {
tn_str * t3277 = v0->f1;
int32_t t3278 = t3277->len;
t3270 = t3278;
break;
}
}
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3269, .f1 = t3270 });
int32_t t3279 = v0->f0;
uint8_t t3280 = (t3279 == 2);
if (!t3280) {
int32_t t3281 = v0->f0;
t3280 = (t3281 == 3);
}
if (t3280) {
tn_str * t3282 = v0->f1;
tn_str * t3283 = t3282;
int32_t t3284 = t3283->len;
for (int64_t it3283 = 0; it3283 < t3284; it3283++) { 
v5 = (uint8_t)t3283->d[it3283];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, ks);
((tn_u8 *)v2->p)[v2->len++] = v5;
}


}
}
static void f__rows(S_3_Node * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t3286 = v0->f0;
if ((t3286 >= 4)) {
int32_t t3287 = v0->f0;
tn_arr * t3288 = v0->f3;
int32_t t3289 = t3288->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3287, .f1 = t3289 });
tn_arr * t3290 = v0->f3;
int32_t t3291 = t3290->len;
int32_t t3292 = t3291;
tn_side sv0; tn_side_enter(&sv0);
char *m3293 = tn_mark();
{
for (v3 = 0; v3 < t3292; v3++) { tn_release(m3293);
int32_t t3295 = v0->f0;
if ((t3295 == 5)) {
tn_arr * t3296 = v0->f2;
int64_t t3297 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3297 >= (uint64_t)t3296->len, 0)) tn_panic(1, 67109413, t3297, t3296->len);
tn_str * t3298 = ((tn_str * *)t3296->p)[t3297];
int32_t t3299 = t3298->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), (ks ? ks : &sv0));
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = 6, .f1 = t3299 });
tn_arr * t3300 = v0->f2;
int64_t t3301 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3301 >= (uint64_t)t3300->len, 0)) tn_panic(1, 67109414, t3301, t3300->len);
tn_str * t3302 = ((tn_str * *)t3300->p)[t3301];
tn_str * t3303 = t3302;
int32_t t3304 = t3303->len;
for (int64_t it3303 = 0; it3303 < t3304; it3303++) { 
v4 = (uint8_t)t3303->d[it3303];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, (ks ? ks : &sv0));
((tn_u8 *)v2->p)[v2->len++] = v4;
}


}
tn_arr * t3306 = v0->f3;
int64_t t3307 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3307 >= (uint64_t)t3306->len, 0)) tn_panic(1, 67109416, t3307, t3306->len);
S_3_Node * t3308 = ((S_3_Node * *)t3306->p)[t3307];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__rows__1(t3308, v1, v2);
}
tn_release(m3293);
}
tn_side_exit(&sv0);
return;
}
int32_t t3309 = v0->f0;
int32_t t3310;
int32_t t3311 = v0->f0;
uint8_t t3312 = (t3311 == 1);
switch (t3312) {
case INT64_C(1):
{
int32_t t3313;
tn_str * t3314 = v0->f1;
static const struct { int32_t len; char d[5]; } s3315 = { 4, { 116,114,117,101,0 } };
uint8_t t3316 = ((uint8_t)tn_streq(t3314, ((tn_str *)&s3315)));
switch (t3316) {
case INT64_C(1):
{
t3313 = 1;
break;
}
default: {
t3313 = 0;
break;
}
}
t3310 = t3313;
break;
}
default: {
tn_str * t3317 = v0->f1;
int32_t t3318 = t3317->len;
t3310 = t3318;
break;
}
}
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_3_Row), ks);
((S_3_Row *)v1->p)[v1->len++] = ((S_3_Row){ .f0 = t3309, .f1 = t3310 });
int32_t t3319 = v0->f0;
uint8_t t3320 = (t3319 == 2);
if (!t3320) {
int32_t t3321 = v0->f0;
t3320 = (t3321 == 3);
}
if (t3320) {
tn_str * t3322 = v0->f1;
tn_str * t3323 = t3322;
int32_t t3324 = t3323->len;
for (int64_t it3323 = 0; it3323 < t3324; it3323++) { 
v5 = (uint8_t)t3323->d[it3323];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, ks);
((tn_u8 *)v2->p)[v2->len++] = v5;
}


}
}
static tn_str * f_indented(S_3_Node * v0, int32_t v1) {
tn_arr * v2;
tn_arr * v3;
S_3__Out * v4;
tn_arr * t3326 = tn_arr_new(0, sizeof(S_3_Row), 67109426);
v2 = t3326;
tn_arr * t3327 = tn_arr_new(0, 1, 67109427);
v3 = t3327;
f__rows(v0, v2, v3);
void * t3328 = tn_alloc(28);
*(void **)t3328 = (void *)f_indented_lambda;
*(tn_arr * *)((char *)t3328 + 8) = v2;
*(tn_arr * *)((char *)t3328 + 16) = v3;
*(int32_t *)((char *)t3328 + 24) = v1;
tn_str * t3329 = f__written(t3328);
return t3329;
}
static tn_str * f_clean(tn_str * v0) {
uint8_t v1;
tn_arr * v2;
uint8_t v3;
tn_str * v4;
static const struct { int32_t len; char d[1]; } s3330 = { 0, { 0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s3330)))) {
static const struct { int32_t len; char d[1]; } s3331 = { 0, { 0 } };
return ((tn_str *)&s3331);
}
int64_t t3332 = (int64_t)0;
if (__builtin_expect((uint64_t)t3332 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109437, t3332, v0->len);
int32_t t3333 = (uint8_t)v0->d[t3332];
v1 = (t3333 == 47);
tn_arr * t3334 = tn_arr_new(0, 8, 67109438);
v2 = t3334;
v3 = 0;
tn_str * t3335 = v0;
static const struct { int32_t len; char d[2]; } s3336 = { 1, { 47,0 } };
tn_str * t3337 = ((tn_str *)&s3336);
tn_side sv0; tn_side_enter_f(&sv0);
char *m3338 = tn_mark();
int64_t att3335 = 0;
for (;;) { tn_release(m3338); tn_side_round(&sv0);
tn_str *pt3335 = tn_split_next(t3335, t3337, &att3335, 67109440);
if (!pt3335) break;
v4 = pt3335;
static const struct { int32_t len; char d[1]; } s3340 = { 0, { 0 } };
uint8_t t3341 = ((uint8_t)tn_streq(v4, ((tn_str *)&s3340)));
if (!t3341) {
static const struct { int32_t len; char d[2]; } s3342 = { 1, { 46,0 } };
t3341 = ((uint8_t)tn_streq(v4, ((tn_str *)&s3342)));
}
uint8_t t3343 = t3341;
if (!t3343) {
static const struct { int32_t len; char d[3]; } s3344 = { 2, { 46,46,0 } };
t3343 = ((uint8_t)tn_streq(v4, ((tn_str *)&s3344)));
}
v3 = t3343;
static const struct { int32_t len; char d[1]; } s3345 = { 0, { 0 } };
uint8_t t3346 = ((uint8_t)tn_streq(v4, ((tn_str *)&s3345)));
if (!t3346) {
static const struct { int32_t len; char d[2]; } s3347 = { 1, { 46,0 } };
t3346 = ((uint8_t)tn_streq(v4, ((tn_str *)&s3347)));
}
if (t3346) {
continue;
}
static const struct { int32_t len; char d[3]; } s3348 = { 2, { 46,46,0 } };
if (((uint8_t)!tn_streq(v4, ((tn_str *)&s3348)))) {
tn_str * t3349 = tn_keep_new(v4, &sv0);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
((tn_str * *)v2->p)[v2->len++] = t3349;
} else {
int32_t t3350 = v2->len;
uint8_t t3351 = (t3350 > 0);
if (t3351) {
int32_t t3352 = v2->len;
int64_t t3353 = ((int64_t)t3352 - (int64_t)1);
if (__builtin_expect((uint64_t)t3353 >= (uint64_t)v2->len, 0)) tn_panic(1, 67109445, t3353, v2->len);
tn_str * t3354 = ((tn_str * *)v2->p)[t3353];
static const struct { int32_t len; char d[3]; } s3355 = { 2, { 46,46,0 } };
t3351 = ((uint8_t)!tn_streq(t3354, ((tn_str *)&s3355)));
}
if (t3351) {
if (__builtin_expect(v2->len == 0, 0)) tn_panic(4, 67109446, 0, 0);
tn_str * t3356 = ((tn_str * *)v2->p)[--v2->len];
tn_str * t3357 = t3356;
{ static const int32_t D[] = { 0, 1 }; tn_drop_in(&sv0, (void *)(t3357), D); }
} else {
if ((!v1)) {
tn_str * t3358 = tn_keep_new(v4, &sv0);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
((tn_str * *)v2->p)[v2->len++] = t3358;
}
}
}
}
tn_release(m3338); tn_side_round(&sv0);
tn_side_exit(&sv0);
int32_t t3359 = v2->len;
if ((t3359 == 0)) {
tn_str * t3360;
uint8_t t3361 = v1;
switch (t3361) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s3362 = { 1, { 47,0 } };
t3360 = ((tn_str *)&s3362);
break;
}
default: {
static const struct { int32_t len; char d[2]; } s3363 = { 1, { 46,0 } };
t3360 = ((tn_str *)&s3363);
break;
}
}
return t3360;
}
tn_str * t3364;
uint8_t t3365 = v1;
switch (t3365) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s3366 = { 1, { 47,0 } };
t3364 = ((tn_str *)&s3366);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s3367 = { 0, { 0 } };
t3364 = ((tn_str *)&s3367);
break;
}
}
static const struct { int32_t len; char d[2]; } s3368 = { 1, { 47,0 } };
tn_str * t3369 = tn_join(v2, ((tn_str *)&s3368));
tn_str * t3370;
uint8_t t3371 = v3;
if (t3371) {
int32_t t3372 = v2->len;
int64_t t3373 = ((int64_t)t3372 - (int64_t)1);
if (__builtin_expect((uint64_t)t3373 >= (uint64_t)v2->len, 0)) tn_panic(1, 67109452, t3373, v2->len);
tn_str * t3374 = ((tn_str * *)v2->p)[t3373];
static const struct { int32_t len; char d[3]; } s3375 = { 2, { 46,46,0 } };
t3371 = ((uint8_t)!tn_streq(t3374, ((tn_str *)&s3375)));
}
uint8_t t3376 = t3371;
switch (t3376) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s3377 = { 1, { 47,0 } };
t3370 = ((tn_str *)&s3377);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s3378 = { 0, { 0 } };
t3370 = ((tn_str *)&s3378);
break;
}
}
tn_str * t3379 = tn_concat_n((tn_str *[]){ t3364, t3369, t3370 }, 3);
return t3379;
}
static tn_str * f_folder_of(tn_str * v0) {
int32_t v1;
int32_t t3380 = v0->len;
v1 = t3380;
for (;;) { 
uint8_t t3381 = (v1 > 0);
if (t3381) {
int64_t t3382 = ((int64_t)v1 - (int64_t)1);
if (__builtin_expect((uint64_t)t3382 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109458, t3382, v0->len);
int32_t t3383 = (uint8_t)v0->d[t3382];
t3381 = (t3383 != 47);
}
if (!t3381) break;
v1 = (v1 - 1);
}


tn_str * t3385 = tn_slice(v0, 0, (int64_t)v1, 67109459);
return t3385;
}
static uint8_t f__inside(tn_str * v0, tn_str * v1) {
tn_arr * v2;
tn_arr * v3;
int32_t v4;
char *mark = tn_mark();
static const struct { int32_t len; char d[2]; } s3386 = { 1, { 47,0 } };
tn_arr * t3387 = tn_split(v0, ((tn_str *)&s3386), 67109463);
v2 = t3387;
tn_arr * t3388 = tn_arr_new(0, 8, 67109464);
v3 = t3388;
static const struct { int32_t len; char d[1]; } s3389 = { 0, { 0 } };
uint8_t t3390 = ((uint8_t)!tn_streq(v1, ((tn_str *)&s3389)));
if (t3390) {
static const struct { int32_t len; char d[2]; } s3391 = { 1, { 46,0 } };
t3390 = ((uint8_t)!tn_streq(v1, ((tn_str *)&s3391)));
}
if (t3390) {
tn_str * t3392;
static const struct { int32_t len; char d[2]; } s3393 = { 1, { 47,0 } };
uint8_t t3394 = tn_ends(v1, ((tn_str *)&s3393));
uint8_t t3395 = t3394;
switch (t3395) {
case INT64_C(1):
{
int32_t t3396 = v1->len;
tn_str * t3397 = tn_slice(v1, 0, (int64_t)(t3396 - 1), 67109465);
t3392 = t3397;
break;
}
default: {
t3392 = v1;
break;
}
}
static const struct { int32_t len; char d[2]; } s3398 = { 1, { 47,0 } };
tn_arr * t3399 = tn_split(t3392, ((tn_str *)&s3398), 67109465);
v3 = t3399;
}
int32_t t3400 = v2->len;
int32_t t3401 = v3->len;
if ((t3400 <= t3401)) {
uint8_t t3402 = 0;
tn_release(mark); return t3402;
}
int32_t t3403 = v3->len;
int32_t t3404 = t3403;
int64_t l3405 = v2->len; void *d3405 = v2->p;
int64_t l3406 = v3->len; void *d3406 = v3->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t3404, l3405) && tn_fits(INT64_C(0), 0, t3404, l3406), 1, 1.0)) {
for (v4 = 0; v4 < t3404; v4++) { 
tn_str * t3408 = ((tn_str * *)d3405)[(int64_t)v4];
tn_str * t3409 = ((tn_str * *)d3406)[(int64_t)v4];
if (((uint8_t)!tn_streq(t3408, t3409))) {
uint8_t t3410 = 0;
tn_release(mark); return t3410;
}
}
} else {
for (v4 = 0; v4 < t3404; v4++) { 
int64_t t3412 = (int64_t)v4;
if (__builtin_expect((uint64_t)t3412 >= (uint64_t)l3405, 0)) tn_panic(1, 67109468, t3412, l3405);
tn_str * t3413 = ((tn_str * *)d3405)[t3412];
int64_t t3414 = (int64_t)v4;
if (__builtin_expect((uint64_t)t3414 >= (uint64_t)l3406, 0)) tn_panic(1, 67109468, t3414, l3406);
tn_str * t3415 = ((tn_str * *)d3406)[t3414];
if (((uint8_t)!tn_streq(t3413, t3415))) {
uint8_t t3416 = 0;
tn_release(mark); return t3416;
}
}

}

int32_t t3417 = v3->len;
int64_t t3418 = (int64_t)t3417;
if (__builtin_expect((uint64_t)t3418 >= (uint64_t)v2->len, 0)) tn_panic(1, 67109470, t3418, v2->len);
tn_str * t3419 = ((tn_str * *)v2->p)[t3418];
static const struct { int32_t len; char d[3]; } s3420 = { 2, { 46,46,0 } };
uint8_t t3421 = ((uint8_t)!tn_streq(t3419, ((tn_str *)&s3420)));
tn_release(mark); return t3421;
}
static tn_enum * f__joined(tn_str * v0, tn_str * v1, tn_str * v2) {
uint8_t v3;
tn_str * v4;
int32_t t3422 = v1->len;
uint8_t t3423 = (t3422 > 1);
if (t3423) {
int64_t t3424 = (int64_t)1;
if (__builtin_expect((uint64_t)t3424 >= (uint64_t)v1->len, 0)) tn_panic(1, 67109474, t3424, v1->len);
int32_t t3425 = (uint8_t)v1->d[t3424];
t3423 = (t3425 == 58);
}
v3 = t3423;
static const struct { int32_t len; char d[1]; } s3426 = { 0, { 0 } };
uint8_t t3427 = ((uint8_t)tn_streq(v1, ((tn_str *)&s3426)));
if (!t3427) {
int64_t t3428 = (int64_t)0;
if (__builtin_expect((uint64_t)t3428 >= (uint64_t)v1->len, 0)) tn_panic(1, 67109475, t3428, v1->len);
int32_t t3429 = (uint8_t)v1->d[t3428];
t3427 = (t3429 == 47);
}
uint8_t t3430 = t3427;
if (!t3430) {
t3430 = v3;
}
if (t3430) {
static const struct { int32_t len; char d[12]; } s3431 = { 11, { 58,32,105,110,99,108,117,100,101,32,39,0 } };
static const struct { int32_t len; char d[26]; } s3432 = { 25, { 39,32,109,117,115,116,32,98,101,32,97,32,114,101,108,97,116,105,118,101,32,112,97,116,104,0 } };
tn_str * t3433 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s3431), v1, ((tn_str *)&s3432) }, 4);
tn_enum * t3434 = tn_alloc(sizeof(V6_1));
t3434->tag = 1;
((V6_1 *)t3434)->f0 = t3433;
return t3434;
}
tn_str * t3435 = f_folder_of(v0);
tn_str * t3436 = tn_concat(t3435, v1);
tn_str * t3437 = f_clean(t3436);
v4 = t3437;
uint8_t t3438 = f__inside(v4, v2);
if ((!t3438)) {
static const struct { int32_t len; char d[12]; } s3439 = { 11, { 58,32,105,110,99,108,117,100,101,32,39,0 } };
static const struct { int32_t len; char d[33]; } s3440 = { 32, { 39,32,112,111,105,110,116,115,32,111,117,116,115,105,100,101,32,116,104,101,32,103,97,109,101,32,102,111,108,100,101,114,0 } };
tn_str * t3441 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s3439), v1, ((tn_str *)&s3440) }, 4);
tn_enum * t3442 = tn_alloc(sizeof(V6_1));
t3442->tag = 1;
((V6_1 *)t3442)->f0 = t3441;
return t3442;
}
tn_enum * t3443 = tn_alloc(sizeof(V6_0));
t3443->tag = 0;
((V6_0 *)t3443)->f0 = v4;
return t3443;
}
static tn_enum * f__included(tn_str * v0, S_3_Node * v1) {
S_3_Node * v2;
tn_arr * v3;
S_3_Node * v4;
static const struct { int32_t len; char d[8]; } s3444 = { 7, { 105,110,99,108,117,100,101,0 } };
S_3_Node * t3445 = f_member(v1, ((tn_str *)&s3444));
v2 = t3445;
int32_t t3446 = v2->f0;
if ((t3446 == 0)) {
tn_arr * t3447 = tn_arr_new(0, 8, 67109483);
tn_enum * t3448 = tn_alloc(sizeof(V0_0));
t3448->tag = 0;
((V0_0 *)t3448)->f0 = t3447;
return t3448;
}
int32_t t3449 = v2->f0;
if ((t3449 == 3)) {
tn_str * t3450 = v2->f1;
tn_arr * t3451 = tn_arr_new(1, 8, 67109484);
((tn_str * *)t3451->p)[0] = t3450;
tn_enum * t3452 = tn_alloc(sizeof(V0_0));
t3452->tag = 0;
((V0_0 *)t3452)->f0 = t3451;
return t3452;
}
int32_t t3453 = v2->f0;
if ((t3453 != 4)) {
static const struct { int32_t len; char d[44]; } s3454 = { 43, { 58,32,105,110,99,108,117,100,101,32,109,117,115,116,32,98,101,32,97,32,112,97,116,104,32,111,114,32,97,32,108,105,115,116,32,111,102,32,112,97,116,104,115,0 } };
tn_str * t3455 = tn_concat(v0, ((tn_str *)&s3454));
tn_enum * t3456 = tn_alloc(sizeof(V0_1));
t3456->tag = 1;
((V0_1 *)t3456)->f0 = t3455;
return t3456;
}
tn_arr * t3457 = tn_arr_new(0, 8, 67109486);
v3 = t3457;
tn_arr * t3458 = v2->f3;
tn_arr * t3459 = t3458;
tn_side sv0; tn_side_enter(&sv0);
char *m3460 = tn_mark();
for (int64_t it3459 = 0; it3459 < t3459->len; it3459++) { tn_release(m3460);
v4 = ((S_3_Node * *)t3459->p)[it3459];
int32_t t3462 = v4->f0;
if ((t3462 != 3)) {
static const struct { int32_t len; char d[31]; } s3463 = { 30, { 58,32,105,110,99,108,117,100,101,32,109,117,115,116,32,108,105,115,116,32,102,105,108,101,32,112,97,116,104,115,0 } };
tn_str * t3464 = tn_concat(v0, ((tn_str *)&s3463));
tn_str * t3465 = tn_keep_str(t3464, &sv0);
tn_enum * t3466 = tn_alloc_in(&sv0, sizeof(V0_1));
t3466->tag = 1;
((V0_1 *)t3466)->f0 = t3465;
tn_enum * t3467 = t3466;
tn_side_exit(&sv0);
return t3467;
}
tn_str * t3468 = v4->f1;
tn_str * t3469 = tn_keep_str(t3468, &sv0);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
((tn_str * *)v3->p)[v3->len++] = t3469;
}
tn_release(m3460);
tn_side_exit(&sv0);
tn_enum * t3470 = tn_alloc(sizeof(V0_0));
t3470->tag = 0;
((V0_0 *)t3470)->f0 = v3;
return t3470;
}
static tn_arr * f_wanted(tn_str * v0, tn_str * v1, tn_str * v2) {
tn_arr * v3;
S_3_Node * v4;
tn_arr * v5;
tn_str * v6;
tn_str * v7;
static const struct { int32_t len; char d[1]; } s3471 = { 0, { 0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s3471)))) {
tn_str * t3472 = f_clean(v2);
tn_arr * t3473 = tn_arr_new(1, 8, 67109497);
((tn_str * *)t3473->p)[0] = t3472;
return t3473;
}
tn_arr * t3474 = tn_arr_new(0, 8, 67109498);
v3 = t3474;
tn_enum * t3475 = f_parse(v1);
tn_enum * t3476 = t3475;
switch (t3476->tag) {
case INT64_C(0):
{
v4 = ((V9_0 *)t3476)->f0;
tn_arr * t3477;
tn_enum * t3478 = f__included(v0, v4);
tn_enum * t3479 = t3478;
switch (t3479->tag) {
case INT64_C(0):
{
v5 = ((V0_0 *)t3479)->f0;
t3477 = v5;
break;
}
case INT64_C(1):
{
tn_arr * t3480 = tn_arr_new(0, 8, 67109500);
t3477 = t3480;
break;
}
default: __builtin_unreachable();
}
tn_arr * t3481 = t3477;
tn_side sv0; tn_side_enter(&sv0);
char *m3482 = tn_mark();
for (int64_t it3481 = 0; it3481 < t3481->len; it3481++) { tn_release(m3482);
v6 = ((tn_str * *)t3481->p)[it3481];
tn_str * t3484 = f_folder_of(v2);
tn_str * t3485 = f_clean(t3484);
tn_enum * t3486 = f__joined(v0, v6, t3485);
tn_enum * t3487 = t3486;
switch (t3487->tag) {
case INT64_C(0):
{
v7 = ((V6_0 *)t3487)->f0;
tn_str * t3488 = tn_keep_str(v7, &sv0);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
((tn_str * *)v3->p)[v3->len++] = t3488;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
tn_release(m3482);
tn_side_exit(&sv0);
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
return v3;
}
static tn_str * f__piece(tn_str * v0, tn_str * v1) {
tn_str * t3489 = tn_chr(31, 67109520);
tn_str * t3490 = tn_concat_n((tn_str *[]){ v0, t3489, v1 }, 3);
return t3490;
}
static tn_str * f__item_piece(tn_str * v0, S_3_Node * v1, int32_t v2) {
S_3_Node * v3;
static const struct { int32_t len; char d[3]; } s3491 = { 2, { 105,100,0 } };
S_3_Node * t3492 = f_member(v1, ((tn_str *)&s3491));
v3 = t3492;
tn_str * t3493;
int32_t t3494 = v3->f0;
uint8_t t3495 = (t3494 == 3);
switch (t3495) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s3496 = { 1, { 35,0 } };
tn_str * t3497 = v3->f1;
tn_str * t3498 = tn_concat(((tn_str *)&s3496), t3497);
t3493 = t3498;
break;
}
default: {
static const struct { int32_t len; char d[2]; } s3499 = { 1, { 91,0 } };
_Alignas(8) char b3500[72];
tn_str * t3501 = tn_str_int_at(b3500, v2);
static const struct { int32_t len; char d[2]; } s3502 = { 1, { 93,0 } };
tn_str * t3503 = tn_concat_n((tn_str *[]){ ((tn_str *)&s3499), t3501, ((tn_str *)&s3502) }, 3);
t3493 = t3503;
break;
}
}
tn_str * t3504 = f__piece(v0, t3493);
return t3504;
}
static tn_enum * f__claim(S_3_Composed * v0, tn_str * v1, int32_t v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_map * t3505 = v0->f2;
uint8_t t3506 = tn_map_find(t3505, (int64_t)v1, 1) != 0;
if (t3506) {
tn_str * t3507 = f__twice(v0, v1, v2);
tn_enum * t3508 = tn_alloc(sizeof(V4_1));
t3508->tag = 1;
((V4_1 *)t3508)->f0 = t3507;
return t3508;
}
tn_map * t3509 = v0->f2;
*(int32_t *)tn_map_put_in(t3509, (int64_t)v1, 1, ks) = v2;
return ((tn_enum *)&tags[0]);
}
static tn_str * f__twice(S_3_Composed * v0, tn_str * v1, int32_t v2) {
tn_arr * t3510 = v0->f1;
int64_t t3511 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3511 >= (uint64_t)t3510->len, 0)) tn_panic(1, 67109534, t3511, t3510->len);
tn_str * t3512 = ((tn_str * *)t3510->p)[t3511];
static const struct { int32_t len; char d[4]; } s3513 = { 3, { 58,32,39,0 } };
tn_str * t3514 = tn_chr(31, 67109534);
static const struct { int32_t len; char d[2]; } s3515 = { 1, { 46,0 } };
tn_str * t3516 = tn_replace(v1, t3514, ((tn_str *)&s3515), 67109534);
static const struct { int32_t len; char d[25]; } s3517 = { 24, { 39,32,105,115,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,32,105,110,32,0 } };
tn_arr * t3518 = v0->f1;
tn_map * t3519 = v0->f2;
int32_t t3520 = *(int32_t *)tn_map_at(t3519, (int64_t)v1, 1, 67109534);
int64_t t3521 = (int64_t)t3520;
if (__builtin_expect((uint64_t)t3521 >= (uint64_t)t3518->len, 0)) tn_panic(1, 67109534, t3521, t3518->len);
tn_str * t3522 = ((tn_str * *)t3518->p)[t3521];
tn_str * t3523 = tn_concat_n((tn_str *[]){ t3512, ((tn_str *)&s3513), t3516, ((tn_str *)&s3517), t3522 }, 5);
return t3523;
}
static tn_enum * f__merge(S_3_Composed * v0, tn_str * v1, S_3_Node * v2, int32_t v3) {
tn_str * v4;
S_3_Node * v5;
int32_t v6;
tn_str * v7;
tn_str * v8;
int32_t t3524 = v2->f0;
if ((t3524 < 4)) {
tn_enum * t3525 = f__claim(v0, v1, v3);
tn_enum * t3526 = t3525;
switch (t3526->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v4 = ((V4_1 *)t3526)->f0;
tn_enum * t3527 = tn_alloc(sizeof(V4_1));
t3527->tag = 1;
((V4_1 *)t3527)->f0 = v4;
return t3527;
break;
}
default: __builtin_unreachable();
}
S_3_Node * t3528 = v0->f0;
tn_arr * t3529 = t3528->f2;
if (__builtin_expect(t3529->len == t3529->cap, 0)) tn_grow(t3529, 8);
((tn_str * *)t3529->p)[t3529->len++] = v1;
S_3_Node * t3530 = v0->f0;
tn_arr * t3531 = t3530->f3;
if (__builtin_expect(t3531->len == t3531->cap, 0)) tn_grow(t3531, 8);
((S_3_Node * *)t3531->p)[t3531->len++] = v2;
return ((tn_enum *)&tags[0]);
}
tn_map * t3532 = v0->f2;
uint8_t t3533 = tn_map_find(t3532, (int64_t)v1, 1) != 0;
if ((!t3533)) {
tn_map * t3534 = v0->f2;
*(int32_t *)tn_map_put(t3534, (int64_t)v1, 1) = v3;
S_3_Node * t3535 = v0->f0;
tn_arr * t3536 = t3535->f2;
if (__builtin_expect(t3536->len == t3536->cap, 0)) tn_grow(t3536, 8);
((tn_str * *)t3536->p)[t3536->len++] = v1;
S_3_Node * t3537 = v0->f0;
tn_arr * t3538 = t3537->f3;
int32_t t3539 = v2->f0;
static const struct { int32_t len; char d[1]; } s3540 = { 0, { 0 } };
S_3_Node * t3541 = f__plain(t3539, ((tn_str *)&s3540));
if (__builtin_expect(t3538->len == t3538->cap, 0)) tn_grow(t3538, 8);
((S_3_Node * *)t3538->p)[t3538->len++] = t3541;
}
S_3_Node * t3542 = v0->f0;
S_3_Node * t3543 = f_member(t3542, v1);
v5 = t3543;
int32_t t3544 = v5->f0;
int32_t t3545 = v2->f0;
if ((t3544 != t3545)) {
tn_str * t3546 = f__twice(v0, v1, v3);
tn_enum * t3547 = tn_alloc(sizeof(V4_1));
t3547->tag = 1;
((V4_1 *)t3547)->f0 = t3546;
return t3547;
}
tn_arr * t3548 = v2->f3;
int32_t t3549 = t3548->len;
int32_t t3550 = t3549;
tn_side sv0; tn_side_enter(&sv0);
char *m3551 = tn_mark();
{
for (v6 = 0; v6 < t3550; v6++) { tn_release(m3551);
int32_t t3553 = v2->f0;
if ((t3553 == 5)) {
tn_arr * t3554 = v2->f2;
int64_t t3555 = (int64_t)v6;
if (__builtin_expect((uint64_t)t3555 >= (uint64_t)t3554->len, 0)) tn_panic(1, 67109553, t3555, t3554->len);
tn_str * t3556 = ((tn_str * *)t3554->p)[t3555];
tn_str * t3557 = f__piece(v1, t3556);
tn_ks = &sv0; tn_ksd = 0;
tn_enum * t3558 = f__claim(v0, t3557, v3);
tn_enum * t3559 = t3558;
switch (t3559->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v7 = ((V4_1 *)t3559)->f0;
tn_str * t3560 = tn_keep_str(v7, &sv0);
tn_enum * t3561 = tn_alloc_in(&sv0, sizeof(V4_1));
t3561->tag = 1;
((V4_1 *)t3561)->f0 = t3560;
tn_enum * t3562 = t3561;
tn_side_exit(&sv0);
return t3562;
break;
}
default: __builtin_unreachable();
}
tn_arr * t3563 = v5->f2;
tn_arr * t3564 = v2->f2;
int64_t t3565 = (int64_t)v6;
if (__builtin_expect((uint64_t)t3565 >= (uint64_t)t3564->len, 0)) tn_panic(1, 67109554, t3565, t3564->len);
tn_str * t3566 = ((tn_str * *)t3564->p)[t3565];
tn_str * t3567 = tn_keep_str(t3566, &sv0);
if (__builtin_expect(t3563->len == t3563->cap, 0)) tn_grow_in(t3563, 8, &sv0);
((tn_str * *)t3563->p)[t3563->len++] = t3567;
} else {
tn_arr * t3568 = v2->f3;
int64_t t3569 = (int64_t)v6;
if (__builtin_expect((uint64_t)t3569 >= (uint64_t)t3568->len, 0)) tn_panic(1, 67109556, t3569, t3568->len);
S_3_Node * t3570 = ((S_3_Node * *)t3568->p)[t3569];
tn_arr * t3571 = v5->f3;
int32_t t3572 = t3571->len;
tn_str * t3573 = f__item_piece(v1, t3570, t3572);
tn_ks = &sv0; tn_ksd = 0;
tn_enum * t3574 = f__claim(v0, t3573, v3);
tn_enum * t3575 = t3574;
switch (t3575->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v8 = ((V4_1 *)t3575)->f0;
tn_str * t3576 = tn_keep_str(v8, &sv0);
tn_enum * t3577 = tn_alloc_in(&sv0, sizeof(V4_1));
t3577->tag = 1;
((V4_1 *)t3577)->f0 = t3576;
tn_enum * t3578 = t3577;
tn_side_exit(&sv0);
return t3578;
break;
}
default: __builtin_unreachable();
}
}
tn_arr * t3579 = v5->f3;
tn_arr * t3580 = v2->f3;
int64_t t3581 = (int64_t)v6;
if (__builtin_expect((uint64_t)t3581 >= (uint64_t)t3580->len, 0)) tn_panic(1, 67109558, t3581, t3580->len);
S_3_Node * t3582 = ((S_3_Node * *)t3580->p)[t3581];
if (__builtin_expect(t3579->len == t3579->cap, 0)) tn_grow_in(t3579, 8, &sv0);
((S_3_Node * *)t3579->p)[t3579->len++] = t3582;
}
tn_release(m3551);
}
tn_side_exit(&sv0);
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f__add__4(S_3_Composed * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
S_3_Node * v4;
tn_str * v5;
S_3_Node * v6;
int32_t v7;
tn_str * v8;
tn_arr * v9;
tn_arr * v10;
int32_t v11;
tn_str * v12;
tn_str * v13;
tn_str * v14;
tn_str * v15;
tn_str * v16;
tn_str * v17;
tn_str * t3583;
tn_arr * t3584 = v0->f6;
int32_t t3585 = t3584->len;
uint8_t t3586 = (t3585 == 0);
switch (t3586) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s3587 = { 0, { 0 } };
t3583 = ((tn_str *)&s3587);
break;
}
default: {
tn_arr * t3588 = v0->f6;
tn_arr * t3589 = v0->f6;
int32_t t3590 = t3589->len;
int64_t t3591 = ((int64_t)t3590 - (int64_t)1);
if (__builtin_expect((uint64_t)t3591 >= (uint64_t)t3588->len, 0)) tn_panic(1, 67109563, t3591, t3588->len);
tn_str * t3592 = ((tn_str * *)t3588->p)[t3591];
t3583 = t3592;
break;
}
}
v2 = t3583;
tn_arr * t3593 = v0->f6;
tn_arr * t3594 = t3593;
int32_t t3595 = t3594->len;
char *m3596 = tn_mark();
for (int64_t it3594 = 0; it3594 < t3595; it3594++) { tn_release(m3596);
v3 = ((tn_str * *)t3594->p)[it3594];
if (((uint8_t)tn_streq(v3, v1))) {
static const struct { int32_t len; char d[25]; } s3598 = { 24, { 58,32,105,110,99,108,117,100,101,100,32,102,114,111,109,32,105,116,115,101,108,102,32,40,0 } };
static const struct { int32_t len; char d[2]; } s3599 = { 1, { 41,0 } };
tn_str * t3600 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s3598), v2, ((tn_str *)&s3599) }, 4);
tn_enum * t3601 = tn_alloc(sizeof(V4_1));
t3601->tag = 1;
((V4_1 *)t3601)->f0 = t3600;
return t3601;
}
}
tn_release(m3596);

tn_map * t3602 = v0->f4;
uint8_t t3603 = tn_map_find(t3602, (int64_t)v1, 1) != 0;
if ((!t3603)) {
tn_str * t3604;
static const struct { int32_t len; char d[1]; } s3605 = { 0, { 0 } };
uint8_t t3606 = ((uint8_t)tn_streq(v2, ((tn_str *)&s3605)));
switch (t3606) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s3607 = { 12, { 99,97,110,110,111,116,32,111,112,101,110,32,0 } };
tn_str * t3608 = tn_concat(((tn_str *)&s3607), v1);
t3604 = t3608;
break;
}
default: {
static const struct { int32_t len; char d[12]; } s3609 = { 11, { 58,32,105,110,99,108,117,100,101,32,39,0 } };
static const struct { int32_t len; char d[12]; } s3610 = { 11, { 39,32,110,111,116,32,102,111,117,110,100,0 } };
tn_str * t3611 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s3609), v1, ((tn_str *)&s3610) }, 4);
t3604 = t3611;
break;
}
}
tn_enum * t3612 = tn_alloc(sizeof(V4_1));
t3612->tag = 1;
((V4_1 *)t3612)->f0 = t3604;
return t3612;
}
S_3_Node * t3613;
tn_map * t3614 = v0->f4;
tn_str * t3615 = *(tn_str * *)tn_map_at(t3614, (int64_t)v1, 1, 67109568);
tn_enum * t3616 = f_parse(t3615);
tn_enum * t3617 = t3616;
switch (t3617->tag) {
case INT64_C(0):
{
v4 = ((V9_0 *)t3617)->f0;
t3613 = v4;
break;
}
case INT64_C(1):
{
v5 = ((V9_1 *)t3617)->f0;
static const struct { int32_t len; char d[3]; } s3618 = { 2, { 58,32,0 } };
tn_str * t3619 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s3618), v5 }, 3);
tn_enum * t3620 = tn_alloc(sizeof(V4_1));
t3620->tag = 1;
((V4_1 *)t3620)->f0 = t3619;
return t3620;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = t3613;
int32_t t3621 = v6->f0;
if ((t3621 != 5)) {
static const struct { int32_t len; char d[26]; } s3622 = { 25, { 58,32,109,117,115,116,32,104,111,108,100,32,97,32,74,83,79,78,32,111,98,106,101,99,116,0 } };
tn_str * t3623 = tn_concat(v1, ((tn_str *)&s3622));
tn_enum * t3624 = tn_alloc(sizeof(V4_1));
t3624->tag = 1;
((V4_1 *)t3624)->f0 = t3623;
return t3624;
}
tn_arr * t3625 = v0->f1;
int32_t t3626 = t3625->len;
v7 = t3626;
tn_arr * t3627 = v0->f1;
if (__builtin_expect(t3627->len == t3627->cap, 0)) tn_grow(t3627, 8);
((tn_str * *)t3627->p)[t3627->len++] = v1;
tn_arr * t3628;
tn_enum * t3629 = f__included(v1, v6);
tn_enum * t3630 = t3629;
switch (t3630->tag) {
case INT64_C(0):
{
v9 = ((V0_0 *)t3630)->f0;
t3628 = v9;
break;
}
case INT64_C(1):
{
v8 = ((V0_1 *)t3630)->f0;
tn_enum * t3631 = tn_alloc(sizeof(V4_1));
t3631->tag = 1;
((V4_1 *)t3631)->f0 = v8;
return t3631;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v10 = t3628;
static const struct { int32_t len; char d[8]; } s3632 = { 7, { 105,110,99,108,117,100,101,0 } };
uint8_t t3633 = f_has_name(v6, ((tn_str *)&s3632));
if (t3633) {
tn_map * t3634 = v0->f3;
tn_str * t3635 = tn_str_int(v7);
static const struct { int32_t len; char d[8]; } s3636 = { 7, { 105,110,99,108,117,100,101,0 } };
S_3_Node * t3637 = f_member(v6, ((tn_str *)&s3636));
*(S_3_Node * *)tn_map_put(t3634, (int64_t)t3635, 1) = t3637;
}
tn_arr * t3638 = v6->f2;
int32_t t3639 = t3638->len;
int32_t t3640 = t3639;
{
for (v11 = 0; v11 < t3640; v11++) { 
tn_arr * t3642 = v6->f2;
int64_t t3643 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3643 >= (uint64_t)t3642->len, 0)) tn_panic(1, 67109578, t3643, t3642->len);
tn_str * t3644 = ((tn_str * *)t3642->p)[t3643];
static const struct { int32_t len; char d[8]; } s3645 = { 7, { 105,110,99,108,117,100,101,0 } };
if (((uint8_t)!tn_streq(t3644, ((tn_str *)&s3645)))) {
tn_arr * t3646 = v6->f2;
int64_t t3647 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3647 >= (uint64_t)t3646->len, 0)) tn_panic(1, 67109578, t3647, t3646->len);
tn_str * t3648 = ((tn_str * *)t3646->p)[t3647];
tn_arr * t3649 = v6->f3;
int64_t t3650 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3650 >= (uint64_t)t3649->len, 0)) tn_panic(1, 67109578, t3650, t3649->len);
S_3_Node * t3651 = ((S_3_Node * *)t3649->p)[t3650];
tn_enum * t3652 = f__merge(v0, t3648, t3651, v7);
tn_enum * t3653 = t3652;
switch (t3653->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v12 = ((V4_1 *)t3653)->f0;
tn_enum * t3654 = tn_alloc(sizeof(V4_1));
t3654->tag = 1;
((V4_1 *)t3654)->f0 = v12;
return t3654;
break;
}
default: __builtin_unreachable();
}
}
}

}

tn_arr * t3655 = v0->f6;
if (__builtin_expect(t3655->len == t3655->cap, 0)) tn_grow(t3655, 8);
((tn_str * *)t3655->p)[t3655->len++] = v1;
tn_arr * t3656 = v10;
for (int64_t it3656 = 0; it3656 < t3656->len; it3656++) { 
v13 = ((tn_str * *)t3656->p)[it3656];
tn_str * t3658;
tn_str * t3659 = v0->f5;
tn_enum * t3660 = f__joined(v1, v13, t3659);
tn_enum * t3661 = t3660;
switch (t3661->tag) {
case INT64_C(0):
{
v15 = ((V6_0 *)t3661)->f0;
t3658 = v15;
break;
}
case INT64_C(1):
{
v14 = ((V6_1 *)t3661)->f0;
tn_enum * t3662 = tn_alloc(sizeof(V4_1));
t3662->tag = 1;
((V4_1 *)t3662)->f0 = v14;
return t3662;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_enum * t3663 = f__add(v0, t3658);
tn_enum * t3664 = t3663;
switch (t3664->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v16 = ((V4_1 *)t3664)->f0;
tn_enum * t3665 = tn_alloc(sizeof(V4_1));
t3665->tag = 1;
((V4_1 *)t3665)->f0 = v16;
return t3665;
break;
}
default: __builtin_unreachable();
}
}


tn_arr * t3666 = v0->f6;
if (__builtin_expect(t3666->len == 0, 0)) tn_panic(4, 67109582, 0, 0);
tn_str * t3667 = ((tn_str * *)t3666->p)[--t3666->len];
v17 = t3667;
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f__add__3(S_3_Composed * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
S_3_Node * v4;
tn_str * v5;
S_3_Node * v6;
int32_t v7;
tn_str * v8;
tn_arr * v9;
tn_arr * v10;
int32_t v11;
tn_str * v12;
tn_str * v13;
tn_str * v14;
tn_str * v15;
tn_str * v16;
tn_str * v17;
tn_str * t3668;
tn_arr * t3669 = v0->f6;
int32_t t3670 = t3669->len;
uint8_t t3671 = (t3670 == 0);
switch (t3671) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s3672 = { 0, { 0 } };
t3668 = ((tn_str *)&s3672);
break;
}
default: {
tn_arr * t3673 = v0->f6;
tn_arr * t3674 = v0->f6;
int32_t t3675 = t3674->len;
int64_t t3676 = ((int64_t)t3675 - (int64_t)1);
if (__builtin_expect((uint64_t)t3676 >= (uint64_t)t3673->len, 0)) tn_panic(1, 67109563, t3676, t3673->len);
tn_str * t3677 = ((tn_str * *)t3673->p)[t3676];
t3668 = t3677;
break;
}
}
v2 = t3668;
tn_arr * t3678 = v0->f6;
tn_arr * t3679 = t3678;
int32_t t3680 = t3679->len;
char *m3681 = tn_mark();
for (int64_t it3679 = 0; it3679 < t3680; it3679++) { tn_release(m3681);
v3 = ((tn_str * *)t3679->p)[it3679];
if (((uint8_t)tn_streq(v3, v1))) {
static const struct { int32_t len; char d[25]; } s3683 = { 24, { 58,32,105,110,99,108,117,100,101,100,32,102,114,111,109,32,105,116,115,101,108,102,32,40,0 } };
static const struct { int32_t len; char d[2]; } s3684 = { 1, { 41,0 } };
tn_str * t3685 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s3683), v2, ((tn_str *)&s3684) }, 4);
tn_enum * t3686 = tn_alloc(sizeof(V4_1));
t3686->tag = 1;
((V4_1 *)t3686)->f0 = t3685;
return t3686;
}
}
tn_release(m3681);

tn_map * t3687 = v0->f4;
uint8_t t3688 = tn_map_find(t3687, (int64_t)v1, 1) != 0;
if ((!t3688)) {
tn_str * t3689;
static const struct { int32_t len; char d[1]; } s3690 = { 0, { 0 } };
uint8_t t3691 = ((uint8_t)tn_streq(v2, ((tn_str *)&s3690)));
switch (t3691) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s3692 = { 12, { 99,97,110,110,111,116,32,111,112,101,110,32,0 } };
tn_str * t3693 = tn_concat(((tn_str *)&s3692), v1);
t3689 = t3693;
break;
}
default: {
static const struct { int32_t len; char d[12]; } s3694 = { 11, { 58,32,105,110,99,108,117,100,101,32,39,0 } };
static const struct { int32_t len; char d[12]; } s3695 = { 11, { 39,32,110,111,116,32,102,111,117,110,100,0 } };
tn_str * t3696 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s3694), v1, ((tn_str *)&s3695) }, 4);
t3689 = t3696;
break;
}
}
tn_enum * t3697 = tn_alloc(sizeof(V4_1));
t3697->tag = 1;
((V4_1 *)t3697)->f0 = t3689;
return t3697;
}
S_3_Node * t3698;
tn_map * t3699 = v0->f4;
tn_str * t3700 = *(tn_str * *)tn_map_at(t3699, (int64_t)v1, 1, 67109568);
tn_enum * t3701 = f_parse(t3700);
tn_enum * t3702 = t3701;
switch (t3702->tag) {
case INT64_C(0):
{
v4 = ((V9_0 *)t3702)->f0;
t3698 = v4;
break;
}
case INT64_C(1):
{
v5 = ((V9_1 *)t3702)->f0;
static const struct { int32_t len; char d[3]; } s3703 = { 2, { 58,32,0 } };
tn_str * t3704 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s3703), v5 }, 3);
tn_enum * t3705 = tn_alloc(sizeof(V4_1));
t3705->tag = 1;
((V4_1 *)t3705)->f0 = t3704;
return t3705;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = t3698;
int32_t t3706 = v6->f0;
if ((t3706 != 5)) {
static const struct { int32_t len; char d[26]; } s3707 = { 25, { 58,32,109,117,115,116,32,104,111,108,100,32,97,32,74,83,79,78,32,111,98,106,101,99,116,0 } };
tn_str * t3708 = tn_concat(v1, ((tn_str *)&s3707));
tn_enum * t3709 = tn_alloc(sizeof(V4_1));
t3709->tag = 1;
((V4_1 *)t3709)->f0 = t3708;
return t3709;
}
tn_arr * t3710 = v0->f1;
int32_t t3711 = t3710->len;
v7 = t3711;
tn_arr * t3712 = v0->f1;
if (__builtin_expect(t3712->len == t3712->cap, 0)) tn_grow(t3712, 8);
((tn_str * *)t3712->p)[t3712->len++] = v1;
tn_arr * t3713;
tn_enum * t3714 = f__included(v1, v6);
tn_enum * t3715 = t3714;
switch (t3715->tag) {
case INT64_C(0):
{
v9 = ((V0_0 *)t3715)->f0;
t3713 = v9;
break;
}
case INT64_C(1):
{
v8 = ((V0_1 *)t3715)->f0;
tn_enum * t3716 = tn_alloc(sizeof(V4_1));
t3716->tag = 1;
((V4_1 *)t3716)->f0 = v8;
return t3716;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v10 = t3713;
static const struct { int32_t len; char d[8]; } s3717 = { 7, { 105,110,99,108,117,100,101,0 } };
uint8_t t3718 = f_has_name(v6, ((tn_str *)&s3717));
if (t3718) {
tn_map * t3719 = v0->f3;
tn_str * t3720 = tn_str_int(v7);
static const struct { int32_t len; char d[8]; } s3721 = { 7, { 105,110,99,108,117,100,101,0 } };
S_3_Node * t3722 = f_member(v6, ((tn_str *)&s3721));
*(S_3_Node * *)tn_map_put(t3719, (int64_t)t3720, 1) = t3722;
}
tn_arr * t3723 = v6->f2;
int32_t t3724 = t3723->len;
int32_t t3725 = t3724;
{
for (v11 = 0; v11 < t3725; v11++) { 
tn_arr * t3727 = v6->f2;
int64_t t3728 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3728 >= (uint64_t)t3727->len, 0)) tn_panic(1, 67109578, t3728, t3727->len);
tn_str * t3729 = ((tn_str * *)t3727->p)[t3728];
static const struct { int32_t len; char d[8]; } s3730 = { 7, { 105,110,99,108,117,100,101,0 } };
if (((uint8_t)!tn_streq(t3729, ((tn_str *)&s3730)))) {
tn_arr * t3731 = v6->f2;
int64_t t3732 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3732 >= (uint64_t)t3731->len, 0)) tn_panic(1, 67109578, t3732, t3731->len);
tn_str * t3733 = ((tn_str * *)t3731->p)[t3732];
tn_arr * t3734 = v6->f3;
int64_t t3735 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3735 >= (uint64_t)t3734->len, 0)) tn_panic(1, 67109578, t3735, t3734->len);
S_3_Node * t3736 = ((S_3_Node * *)t3734->p)[t3735];
tn_enum * t3737 = f__merge(v0, t3733, t3736, v7);
tn_enum * t3738 = t3737;
switch (t3738->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v12 = ((V4_1 *)t3738)->f0;
tn_enum * t3739 = tn_alloc(sizeof(V4_1));
t3739->tag = 1;
((V4_1 *)t3739)->f0 = v12;
return t3739;
break;
}
default: __builtin_unreachable();
}
}
}

}

tn_arr * t3740 = v0->f6;
if (__builtin_expect(t3740->len == t3740->cap, 0)) tn_grow(t3740, 8);
((tn_str * *)t3740->p)[t3740->len++] = v1;
tn_arr * t3741 = v10;
for (int64_t it3741 = 0; it3741 < t3741->len; it3741++) { 
v13 = ((tn_str * *)t3741->p)[it3741];
tn_str * t3743;
tn_str * t3744 = v0->f5;
tn_enum * t3745 = f__joined(v1, v13, t3744);
tn_enum * t3746 = t3745;
switch (t3746->tag) {
case INT64_C(0):
{
v15 = ((V6_0 *)t3746)->f0;
t3743 = v15;
break;
}
case INT64_C(1):
{
v14 = ((V6_1 *)t3746)->f0;
tn_enum * t3747 = tn_alloc(sizeof(V4_1));
t3747->tag = 1;
((V4_1 *)t3747)->f0 = v14;
return t3747;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_enum * t3748 = f__add__4(v0, t3743);
tn_enum * t3749 = t3748;
switch (t3749->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v16 = ((V4_1 *)t3749)->f0;
tn_enum * t3750 = tn_alloc(sizeof(V4_1));
t3750->tag = 1;
((V4_1 *)t3750)->f0 = v16;
return t3750;
break;
}
default: __builtin_unreachable();
}
}


tn_arr * t3751 = v0->f6;
if (__builtin_expect(t3751->len == 0, 0)) tn_panic(4, 67109582, 0, 0);
tn_str * t3752 = ((tn_str * *)t3751->p)[--t3751->len];
v17 = t3752;
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f__add__2(S_3_Composed * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
S_3_Node * v4;
tn_str * v5;
S_3_Node * v6;
int32_t v7;
tn_str * v8;
tn_arr * v9;
tn_arr * v10;
int32_t v11;
tn_str * v12;
tn_str * v13;
tn_str * v14;
tn_str * v15;
tn_str * v16;
tn_str * v17;
tn_str * t3753;
tn_arr * t3754 = v0->f6;
int32_t t3755 = t3754->len;
uint8_t t3756 = (t3755 == 0);
switch (t3756) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s3757 = { 0, { 0 } };
t3753 = ((tn_str *)&s3757);
break;
}
default: {
tn_arr * t3758 = v0->f6;
tn_arr * t3759 = v0->f6;
int32_t t3760 = t3759->len;
int64_t t3761 = ((int64_t)t3760 - (int64_t)1);
if (__builtin_expect((uint64_t)t3761 >= (uint64_t)t3758->len, 0)) tn_panic(1, 67109563, t3761, t3758->len);
tn_str * t3762 = ((tn_str * *)t3758->p)[t3761];
t3753 = t3762;
break;
}
}
v2 = t3753;
tn_arr * t3763 = v0->f6;
tn_arr * t3764 = t3763;
int32_t t3765 = t3764->len;
char *m3766 = tn_mark();
for (int64_t it3764 = 0; it3764 < t3765; it3764++) { tn_release(m3766);
v3 = ((tn_str * *)t3764->p)[it3764];
if (((uint8_t)tn_streq(v3, v1))) {
static const struct { int32_t len; char d[25]; } s3768 = { 24, { 58,32,105,110,99,108,117,100,101,100,32,102,114,111,109,32,105,116,115,101,108,102,32,40,0 } };
static const struct { int32_t len; char d[2]; } s3769 = { 1, { 41,0 } };
tn_str * t3770 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s3768), v2, ((tn_str *)&s3769) }, 4);
tn_enum * t3771 = tn_alloc(sizeof(V4_1));
t3771->tag = 1;
((V4_1 *)t3771)->f0 = t3770;
return t3771;
}
}
tn_release(m3766);

tn_map * t3772 = v0->f4;
uint8_t t3773 = tn_map_find(t3772, (int64_t)v1, 1) != 0;
if ((!t3773)) {
tn_str * t3774;
static const struct { int32_t len; char d[1]; } s3775 = { 0, { 0 } };
uint8_t t3776 = ((uint8_t)tn_streq(v2, ((tn_str *)&s3775)));
switch (t3776) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s3777 = { 12, { 99,97,110,110,111,116,32,111,112,101,110,32,0 } };
tn_str * t3778 = tn_concat(((tn_str *)&s3777), v1);
t3774 = t3778;
break;
}
default: {
static const struct { int32_t len; char d[12]; } s3779 = { 11, { 58,32,105,110,99,108,117,100,101,32,39,0 } };
static const struct { int32_t len; char d[12]; } s3780 = { 11, { 39,32,110,111,116,32,102,111,117,110,100,0 } };
tn_str * t3781 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s3779), v1, ((tn_str *)&s3780) }, 4);
t3774 = t3781;
break;
}
}
tn_enum * t3782 = tn_alloc(sizeof(V4_1));
t3782->tag = 1;
((V4_1 *)t3782)->f0 = t3774;
return t3782;
}
S_3_Node * t3783;
tn_map * t3784 = v0->f4;
tn_str * t3785 = *(tn_str * *)tn_map_at(t3784, (int64_t)v1, 1, 67109568);
tn_enum * t3786 = f_parse(t3785);
tn_enum * t3787 = t3786;
switch (t3787->tag) {
case INT64_C(0):
{
v4 = ((V9_0 *)t3787)->f0;
t3783 = v4;
break;
}
case INT64_C(1):
{
v5 = ((V9_1 *)t3787)->f0;
static const struct { int32_t len; char d[3]; } s3788 = { 2, { 58,32,0 } };
tn_str * t3789 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s3788), v5 }, 3);
tn_enum * t3790 = tn_alloc(sizeof(V4_1));
t3790->tag = 1;
((V4_1 *)t3790)->f0 = t3789;
return t3790;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = t3783;
int32_t t3791 = v6->f0;
if ((t3791 != 5)) {
static const struct { int32_t len; char d[26]; } s3792 = { 25, { 58,32,109,117,115,116,32,104,111,108,100,32,97,32,74,83,79,78,32,111,98,106,101,99,116,0 } };
tn_str * t3793 = tn_concat(v1, ((tn_str *)&s3792));
tn_enum * t3794 = tn_alloc(sizeof(V4_1));
t3794->tag = 1;
((V4_1 *)t3794)->f0 = t3793;
return t3794;
}
tn_arr * t3795 = v0->f1;
int32_t t3796 = t3795->len;
v7 = t3796;
tn_arr * t3797 = v0->f1;
if (__builtin_expect(t3797->len == t3797->cap, 0)) tn_grow(t3797, 8);
((tn_str * *)t3797->p)[t3797->len++] = v1;
tn_arr * t3798;
tn_enum * t3799 = f__included(v1, v6);
tn_enum * t3800 = t3799;
switch (t3800->tag) {
case INT64_C(0):
{
v9 = ((V0_0 *)t3800)->f0;
t3798 = v9;
break;
}
case INT64_C(1):
{
v8 = ((V0_1 *)t3800)->f0;
tn_enum * t3801 = tn_alloc(sizeof(V4_1));
t3801->tag = 1;
((V4_1 *)t3801)->f0 = v8;
return t3801;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v10 = t3798;
static const struct { int32_t len; char d[8]; } s3802 = { 7, { 105,110,99,108,117,100,101,0 } };
uint8_t t3803 = f_has_name(v6, ((tn_str *)&s3802));
if (t3803) {
tn_map * t3804 = v0->f3;
tn_str * t3805 = tn_str_int(v7);
static const struct { int32_t len; char d[8]; } s3806 = { 7, { 105,110,99,108,117,100,101,0 } };
S_3_Node * t3807 = f_member(v6, ((tn_str *)&s3806));
*(S_3_Node * *)tn_map_put(t3804, (int64_t)t3805, 1) = t3807;
}
tn_arr * t3808 = v6->f2;
int32_t t3809 = t3808->len;
int32_t t3810 = t3809;
{
for (v11 = 0; v11 < t3810; v11++) { 
tn_arr * t3812 = v6->f2;
int64_t t3813 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3813 >= (uint64_t)t3812->len, 0)) tn_panic(1, 67109578, t3813, t3812->len);
tn_str * t3814 = ((tn_str * *)t3812->p)[t3813];
static const struct { int32_t len; char d[8]; } s3815 = { 7, { 105,110,99,108,117,100,101,0 } };
if (((uint8_t)!tn_streq(t3814, ((tn_str *)&s3815)))) {
tn_arr * t3816 = v6->f2;
int64_t t3817 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3817 >= (uint64_t)t3816->len, 0)) tn_panic(1, 67109578, t3817, t3816->len);
tn_str * t3818 = ((tn_str * *)t3816->p)[t3817];
tn_arr * t3819 = v6->f3;
int64_t t3820 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3820 >= (uint64_t)t3819->len, 0)) tn_panic(1, 67109578, t3820, t3819->len);
S_3_Node * t3821 = ((S_3_Node * *)t3819->p)[t3820];
tn_enum * t3822 = f__merge(v0, t3818, t3821, v7);
tn_enum * t3823 = t3822;
switch (t3823->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v12 = ((V4_1 *)t3823)->f0;
tn_enum * t3824 = tn_alloc(sizeof(V4_1));
t3824->tag = 1;
((V4_1 *)t3824)->f0 = v12;
return t3824;
break;
}
default: __builtin_unreachable();
}
}
}

}

tn_arr * t3825 = v0->f6;
if (__builtin_expect(t3825->len == t3825->cap, 0)) tn_grow(t3825, 8);
((tn_str * *)t3825->p)[t3825->len++] = v1;
tn_arr * t3826 = v10;
for (int64_t it3826 = 0; it3826 < t3826->len; it3826++) { 
v13 = ((tn_str * *)t3826->p)[it3826];
tn_str * t3828;
tn_str * t3829 = v0->f5;
tn_enum * t3830 = f__joined(v1, v13, t3829);
tn_enum * t3831 = t3830;
switch (t3831->tag) {
case INT64_C(0):
{
v15 = ((V6_0 *)t3831)->f0;
t3828 = v15;
break;
}
case INT64_C(1):
{
v14 = ((V6_1 *)t3831)->f0;
tn_enum * t3832 = tn_alloc(sizeof(V4_1));
t3832->tag = 1;
((V4_1 *)t3832)->f0 = v14;
return t3832;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_enum * t3833 = f__add__3(v0, t3828);
tn_enum * t3834 = t3833;
switch (t3834->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v16 = ((V4_1 *)t3834)->f0;
tn_enum * t3835 = tn_alloc(sizeof(V4_1));
t3835->tag = 1;
((V4_1 *)t3835)->f0 = v16;
return t3835;
break;
}
default: __builtin_unreachable();
}
}


tn_arr * t3836 = v0->f6;
if (__builtin_expect(t3836->len == 0, 0)) tn_panic(4, 67109582, 0, 0);
tn_str * t3837 = ((tn_str * *)t3836->p)[--t3836->len];
v17 = t3837;
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f__add__1(S_3_Composed * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
S_3_Node * v4;
tn_str * v5;
S_3_Node * v6;
int32_t v7;
tn_str * v8;
tn_arr * v9;
tn_arr * v10;
int32_t v11;
tn_str * v12;
tn_str * v13;
tn_str * v14;
tn_str * v15;
tn_str * v16;
tn_str * v17;
tn_str * t3838;
tn_arr * t3839 = v0->f6;
int32_t t3840 = t3839->len;
uint8_t t3841 = (t3840 == 0);
switch (t3841) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s3842 = { 0, { 0 } };
t3838 = ((tn_str *)&s3842);
break;
}
default: {
tn_arr * t3843 = v0->f6;
tn_arr * t3844 = v0->f6;
int32_t t3845 = t3844->len;
int64_t t3846 = ((int64_t)t3845 - (int64_t)1);
if (__builtin_expect((uint64_t)t3846 >= (uint64_t)t3843->len, 0)) tn_panic(1, 67109563, t3846, t3843->len);
tn_str * t3847 = ((tn_str * *)t3843->p)[t3846];
t3838 = t3847;
break;
}
}
v2 = t3838;
tn_arr * t3848 = v0->f6;
tn_arr * t3849 = t3848;
int32_t t3850 = t3849->len;
char *m3851 = tn_mark();
for (int64_t it3849 = 0; it3849 < t3850; it3849++) { tn_release(m3851);
v3 = ((tn_str * *)t3849->p)[it3849];
if (((uint8_t)tn_streq(v3, v1))) {
static const struct { int32_t len; char d[25]; } s3853 = { 24, { 58,32,105,110,99,108,117,100,101,100,32,102,114,111,109,32,105,116,115,101,108,102,32,40,0 } };
static const struct { int32_t len; char d[2]; } s3854 = { 1, { 41,0 } };
tn_str * t3855 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s3853), v2, ((tn_str *)&s3854) }, 4);
tn_enum * t3856 = tn_alloc(sizeof(V4_1));
t3856->tag = 1;
((V4_1 *)t3856)->f0 = t3855;
return t3856;
}
}
tn_release(m3851);

tn_map * t3857 = v0->f4;
uint8_t t3858 = tn_map_find(t3857, (int64_t)v1, 1) != 0;
if ((!t3858)) {
tn_str * t3859;
static const struct { int32_t len; char d[1]; } s3860 = { 0, { 0 } };
uint8_t t3861 = ((uint8_t)tn_streq(v2, ((tn_str *)&s3860)));
switch (t3861) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s3862 = { 12, { 99,97,110,110,111,116,32,111,112,101,110,32,0 } };
tn_str * t3863 = tn_concat(((tn_str *)&s3862), v1);
t3859 = t3863;
break;
}
default: {
static const struct { int32_t len; char d[12]; } s3864 = { 11, { 58,32,105,110,99,108,117,100,101,32,39,0 } };
static const struct { int32_t len; char d[12]; } s3865 = { 11, { 39,32,110,111,116,32,102,111,117,110,100,0 } };
tn_str * t3866 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s3864), v1, ((tn_str *)&s3865) }, 4);
t3859 = t3866;
break;
}
}
tn_enum * t3867 = tn_alloc(sizeof(V4_1));
t3867->tag = 1;
((V4_1 *)t3867)->f0 = t3859;
return t3867;
}
S_3_Node * t3868;
tn_map * t3869 = v0->f4;
tn_str * t3870 = *(tn_str * *)tn_map_at(t3869, (int64_t)v1, 1, 67109568);
tn_enum * t3871 = f_parse(t3870);
tn_enum * t3872 = t3871;
switch (t3872->tag) {
case INT64_C(0):
{
v4 = ((V9_0 *)t3872)->f0;
t3868 = v4;
break;
}
case INT64_C(1):
{
v5 = ((V9_1 *)t3872)->f0;
static const struct { int32_t len; char d[3]; } s3873 = { 2, { 58,32,0 } };
tn_str * t3874 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s3873), v5 }, 3);
tn_enum * t3875 = tn_alloc(sizeof(V4_1));
t3875->tag = 1;
((V4_1 *)t3875)->f0 = t3874;
return t3875;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = t3868;
int32_t t3876 = v6->f0;
if ((t3876 != 5)) {
static const struct { int32_t len; char d[26]; } s3877 = { 25, { 58,32,109,117,115,116,32,104,111,108,100,32,97,32,74,83,79,78,32,111,98,106,101,99,116,0 } };
tn_str * t3878 = tn_concat(v1, ((tn_str *)&s3877));
tn_enum * t3879 = tn_alloc(sizeof(V4_1));
t3879->tag = 1;
((V4_1 *)t3879)->f0 = t3878;
return t3879;
}
tn_arr * t3880 = v0->f1;
int32_t t3881 = t3880->len;
v7 = t3881;
tn_arr * t3882 = v0->f1;
if (__builtin_expect(t3882->len == t3882->cap, 0)) tn_grow(t3882, 8);
((tn_str * *)t3882->p)[t3882->len++] = v1;
tn_arr * t3883;
tn_enum * t3884 = f__included(v1, v6);
tn_enum * t3885 = t3884;
switch (t3885->tag) {
case INT64_C(0):
{
v9 = ((V0_0 *)t3885)->f0;
t3883 = v9;
break;
}
case INT64_C(1):
{
v8 = ((V0_1 *)t3885)->f0;
tn_enum * t3886 = tn_alloc(sizeof(V4_1));
t3886->tag = 1;
((V4_1 *)t3886)->f0 = v8;
return t3886;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v10 = t3883;
static const struct { int32_t len; char d[8]; } s3887 = { 7, { 105,110,99,108,117,100,101,0 } };
uint8_t t3888 = f_has_name(v6, ((tn_str *)&s3887));
if (t3888) {
tn_map * t3889 = v0->f3;
tn_str * t3890 = tn_str_int(v7);
static const struct { int32_t len; char d[8]; } s3891 = { 7, { 105,110,99,108,117,100,101,0 } };
S_3_Node * t3892 = f_member(v6, ((tn_str *)&s3891));
*(S_3_Node * *)tn_map_put(t3889, (int64_t)t3890, 1) = t3892;
}
tn_arr * t3893 = v6->f2;
int32_t t3894 = t3893->len;
int32_t t3895 = t3894;
{
for (v11 = 0; v11 < t3895; v11++) { 
tn_arr * t3897 = v6->f2;
int64_t t3898 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3898 >= (uint64_t)t3897->len, 0)) tn_panic(1, 67109578, t3898, t3897->len);
tn_str * t3899 = ((tn_str * *)t3897->p)[t3898];
static const struct { int32_t len; char d[8]; } s3900 = { 7, { 105,110,99,108,117,100,101,0 } };
if (((uint8_t)!tn_streq(t3899, ((tn_str *)&s3900)))) {
tn_arr * t3901 = v6->f2;
int64_t t3902 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3902 >= (uint64_t)t3901->len, 0)) tn_panic(1, 67109578, t3902, t3901->len);
tn_str * t3903 = ((tn_str * *)t3901->p)[t3902];
tn_arr * t3904 = v6->f3;
int64_t t3905 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3905 >= (uint64_t)t3904->len, 0)) tn_panic(1, 67109578, t3905, t3904->len);
S_3_Node * t3906 = ((S_3_Node * *)t3904->p)[t3905];
tn_enum * t3907 = f__merge(v0, t3903, t3906, v7);
tn_enum * t3908 = t3907;
switch (t3908->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v12 = ((V4_1 *)t3908)->f0;
tn_enum * t3909 = tn_alloc(sizeof(V4_1));
t3909->tag = 1;
((V4_1 *)t3909)->f0 = v12;
return t3909;
break;
}
default: __builtin_unreachable();
}
}
}

}

tn_arr * t3910 = v0->f6;
if (__builtin_expect(t3910->len == t3910->cap, 0)) tn_grow(t3910, 8);
((tn_str * *)t3910->p)[t3910->len++] = v1;
tn_arr * t3911 = v10;
for (int64_t it3911 = 0; it3911 < t3911->len; it3911++) { 
v13 = ((tn_str * *)t3911->p)[it3911];
tn_str * t3913;
tn_str * t3914 = v0->f5;
tn_enum * t3915 = f__joined(v1, v13, t3914);
tn_enum * t3916 = t3915;
switch (t3916->tag) {
case INT64_C(0):
{
v15 = ((V6_0 *)t3916)->f0;
t3913 = v15;
break;
}
case INT64_C(1):
{
v14 = ((V6_1 *)t3916)->f0;
tn_enum * t3917 = tn_alloc(sizeof(V4_1));
t3917->tag = 1;
((V4_1 *)t3917)->f0 = v14;
return t3917;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_enum * t3918 = f__add__2(v0, t3913);
tn_enum * t3919 = t3918;
switch (t3919->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v16 = ((V4_1 *)t3919)->f0;
tn_enum * t3920 = tn_alloc(sizeof(V4_1));
t3920->tag = 1;
((V4_1 *)t3920)->f0 = v16;
return t3920;
break;
}
default: __builtin_unreachable();
}
}


tn_arr * t3921 = v0->f6;
if (__builtin_expect(t3921->len == 0, 0)) tn_panic(4, 67109582, 0, 0);
tn_str * t3922 = ((tn_str * *)t3921->p)[--t3921->len];
v17 = t3922;
return ((tn_enum *)&tags[0]);
}
static tn_enum * f__add(S_3_Composed * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
S_3_Node * v4;
tn_str * v5;
S_3_Node * v6;
int32_t v7;
tn_str * v8;
tn_arr * v9;
tn_arr * v10;
int32_t v11;
tn_str * v12;
tn_str * v13;
tn_str * v14;
tn_str * v15;
tn_str * v16;
tn_str * v17;
tn_str * t3923;
tn_arr * t3924 = v0->f6;
int32_t t3925 = t3924->len;
uint8_t t3926 = (t3925 == 0);
switch (t3926) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s3927 = { 0, { 0 } };
t3923 = ((tn_str *)&s3927);
break;
}
default: {
tn_arr * t3928 = v0->f6;
tn_arr * t3929 = v0->f6;
int32_t t3930 = t3929->len;
int64_t t3931 = ((int64_t)t3930 - (int64_t)1);
if (__builtin_expect((uint64_t)t3931 >= (uint64_t)t3928->len, 0)) tn_panic(1, 67109563, t3931, t3928->len);
tn_str * t3932 = ((tn_str * *)t3928->p)[t3931];
t3923 = t3932;
break;
}
}
v2 = t3923;
tn_arr * t3933 = v0->f6;
tn_arr * t3934 = t3933;
int32_t t3935 = t3934->len;
char *m3936 = tn_mark();
for (int64_t it3934 = 0; it3934 < t3935; it3934++) { tn_release(m3936);
v3 = ((tn_str * *)t3934->p)[it3934];
if (((uint8_t)tn_streq(v3, v1))) {
static const struct { int32_t len; char d[25]; } s3938 = { 24, { 58,32,105,110,99,108,117,100,101,100,32,102,114,111,109,32,105,116,115,101,108,102,32,40,0 } };
static const struct { int32_t len; char d[2]; } s3939 = { 1, { 41,0 } };
tn_str * t3940 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s3938), v2, ((tn_str *)&s3939) }, 4);
tn_enum * t3941 = tn_alloc(sizeof(V4_1));
t3941->tag = 1;
((V4_1 *)t3941)->f0 = t3940;
return t3941;
}
}
tn_release(m3936);

tn_map * t3942 = v0->f4;
uint8_t t3943 = tn_map_find(t3942, (int64_t)v1, 1) != 0;
if ((!t3943)) {
tn_str * t3944;
static const struct { int32_t len; char d[1]; } s3945 = { 0, { 0 } };
uint8_t t3946 = ((uint8_t)tn_streq(v2, ((tn_str *)&s3945)));
switch (t3946) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s3947 = { 12, { 99,97,110,110,111,116,32,111,112,101,110,32,0 } };
tn_str * t3948 = tn_concat(((tn_str *)&s3947), v1);
t3944 = t3948;
break;
}
default: {
static const struct { int32_t len; char d[12]; } s3949 = { 11, { 58,32,105,110,99,108,117,100,101,32,39,0 } };
static const struct { int32_t len; char d[12]; } s3950 = { 11, { 39,32,110,111,116,32,102,111,117,110,100,0 } };
tn_str * t3951 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s3949), v1, ((tn_str *)&s3950) }, 4);
t3944 = t3951;
break;
}
}
tn_enum * t3952 = tn_alloc(sizeof(V4_1));
t3952->tag = 1;
((V4_1 *)t3952)->f0 = t3944;
return t3952;
}
S_3_Node * t3953;
tn_map * t3954 = v0->f4;
tn_str * t3955 = *(tn_str * *)tn_map_at(t3954, (int64_t)v1, 1, 67109568);
tn_enum * t3956 = f_parse(t3955);
tn_enum * t3957 = t3956;
switch (t3957->tag) {
case INT64_C(0):
{
v4 = ((V9_0 *)t3957)->f0;
t3953 = v4;
break;
}
case INT64_C(1):
{
v5 = ((V9_1 *)t3957)->f0;
static const struct { int32_t len; char d[3]; } s3958 = { 2, { 58,32,0 } };
tn_str * t3959 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s3958), v5 }, 3);
tn_enum * t3960 = tn_alloc(sizeof(V4_1));
t3960->tag = 1;
((V4_1 *)t3960)->f0 = t3959;
return t3960;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = t3953;
int32_t t3961 = v6->f0;
if ((t3961 != 5)) {
static const struct { int32_t len; char d[26]; } s3962 = { 25, { 58,32,109,117,115,116,32,104,111,108,100,32,97,32,74,83,79,78,32,111,98,106,101,99,116,0 } };
tn_str * t3963 = tn_concat(v1, ((tn_str *)&s3962));
tn_enum * t3964 = tn_alloc(sizeof(V4_1));
t3964->tag = 1;
((V4_1 *)t3964)->f0 = t3963;
return t3964;
}
tn_arr * t3965 = v0->f1;
int32_t t3966 = t3965->len;
v7 = t3966;
tn_arr * t3967 = v0->f1;
if (__builtin_expect(t3967->len == t3967->cap, 0)) tn_grow(t3967, 8);
((tn_str * *)t3967->p)[t3967->len++] = v1;
tn_arr * t3968;
tn_enum * t3969 = f__included(v1, v6);
tn_enum * t3970 = t3969;
switch (t3970->tag) {
case INT64_C(0):
{
v9 = ((V0_0 *)t3970)->f0;
t3968 = v9;
break;
}
case INT64_C(1):
{
v8 = ((V0_1 *)t3970)->f0;
tn_enum * t3971 = tn_alloc(sizeof(V4_1));
t3971->tag = 1;
((V4_1 *)t3971)->f0 = v8;
return t3971;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v10 = t3968;
static const struct { int32_t len; char d[8]; } s3972 = { 7, { 105,110,99,108,117,100,101,0 } };
uint8_t t3973 = f_has_name(v6, ((tn_str *)&s3972));
if (t3973) {
tn_map * t3974 = v0->f3;
tn_str * t3975 = tn_str_int(v7);
static const struct { int32_t len; char d[8]; } s3976 = { 7, { 105,110,99,108,117,100,101,0 } };
S_3_Node * t3977 = f_member(v6, ((tn_str *)&s3976));
*(S_3_Node * *)tn_map_put(t3974, (int64_t)t3975, 1) = t3977;
}
tn_arr * t3978 = v6->f2;
int32_t t3979 = t3978->len;
int32_t t3980 = t3979;
{
for (v11 = 0; v11 < t3980; v11++) { 
tn_arr * t3982 = v6->f2;
int64_t t3983 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3983 >= (uint64_t)t3982->len, 0)) tn_panic(1, 67109578, t3983, t3982->len);
tn_str * t3984 = ((tn_str * *)t3982->p)[t3983];
static const struct { int32_t len; char d[8]; } s3985 = { 7, { 105,110,99,108,117,100,101,0 } };
if (((uint8_t)!tn_streq(t3984, ((tn_str *)&s3985)))) {
tn_arr * t3986 = v6->f2;
int64_t t3987 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3987 >= (uint64_t)t3986->len, 0)) tn_panic(1, 67109578, t3987, t3986->len);
tn_str * t3988 = ((tn_str * *)t3986->p)[t3987];
tn_arr * t3989 = v6->f3;
int64_t t3990 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3990 >= (uint64_t)t3989->len, 0)) tn_panic(1, 67109578, t3990, t3989->len);
S_3_Node * t3991 = ((S_3_Node * *)t3989->p)[t3990];
tn_enum * t3992 = f__merge(v0, t3988, t3991, v7);
tn_enum * t3993 = t3992;
switch (t3993->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v12 = ((V4_1 *)t3993)->f0;
tn_enum * t3994 = tn_alloc(sizeof(V4_1));
t3994->tag = 1;
((V4_1 *)t3994)->f0 = v12;
return t3994;
break;
}
default: __builtin_unreachable();
}
}
}

}

tn_arr * t3995 = v0->f6;
if (__builtin_expect(t3995->len == t3995->cap, 0)) tn_grow(t3995, 8);
((tn_str * *)t3995->p)[t3995->len++] = v1;
tn_arr * t3996 = v10;
for (int64_t it3996 = 0; it3996 < t3996->len; it3996++) { 
v13 = ((tn_str * *)t3996->p)[it3996];
tn_str * t3998;
tn_str * t3999 = v0->f5;
tn_enum * t4000 = f__joined(v1, v13, t3999);
tn_enum * t4001 = t4000;
switch (t4001->tag) {
case INT64_C(0):
{
v15 = ((V6_0 *)t4001)->f0;
t3998 = v15;
break;
}
case INT64_C(1):
{
v14 = ((V6_1 *)t4001)->f0;
tn_enum * t4002 = tn_alloc(sizeof(V4_1));
t4002->tag = 1;
((V4_1 *)t4002)->f0 = v14;
return t4002;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_enum * t4003 = f__add__1(v0, t3998);
tn_enum * t4004 = t4003;
switch (t4004->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v16 = ((V4_1 *)t4004)->f0;
tn_enum * t4005 = tn_alloc(sizeof(V4_1));
t4005->tag = 1;
((V4_1 *)t4005)->f0 = v16;
return t4005;
break;
}
default: __builtin_unreachable();
}
}


tn_arr * t4006 = v0->f6;
if (__builtin_expect(t4006->len == 0, 0)) tn_panic(4, 67109582, 0, 0);
tn_str * t4007 = ((tn_str * *)t4006->p)[--t4006->len];
v17 = t4007;
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_compose(tn_str * v0, tn_arr * v1, tn_arr * v2) {
S_3_Composed * v3;
int32_t v4;
tn_str * v5;
S_3_Node * t4008 = f_new_object();
tn_arr * t4009 = tn_arr_new(0, 8, 67109587);
tn_map * t4010 = tn_map_new(0);
tn_map * t4011 = tn_map_new(0);
tn_map * t4012 = tn_map_new(0);
tn_str * t4013 = f_folder_of(v0);
tn_str * t4014 = f_clean(t4013);
tn_arr * t4015 = tn_arr_new(0, 8, 67109587);
S_3_Composed * t4016 = tn_alloc(sizeof(S_3_Composed));
t4016->f0 = t4008;
t4016->f1 = t4009;
t4016->f2 = t4010;
t4016->f3 = t4011;
t4016->f4 = t4012;
t4016->f5 = t4014;
t4016->f6 = t4015;
v3 = t4016;
int32_t t4017 = v1->len;
int32_t t4018 = t4017;
int64_t l4019 = v1->len; void *d4019 = v1->p;
int64_t l4020 = v2->len; void *d4020 = v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t4018, l4019) && tn_fits(INT64_C(0), 0, t4018, l4020), 1, 1.0)) {
for (v4 = 0; v4 < t4018; v4++) { 
tn_map * t4022 = v3->f4;
tn_str * t4023 = ((tn_str * *)d4019)[(int64_t)v4];
tn_str * t4024 = ((tn_str * *)d4020)[(int64_t)v4];
*(tn_str * *)tn_map_put(t4022, (int64_t)t4023, 1) = t4024;
}
} else {
for (v4 = 0; v4 < t4018; v4++) { 
tn_map * t4026 = v3->f4;
int64_t t4027 = (int64_t)v4;
if (__builtin_expect((uint64_t)t4027 >= (uint64_t)l4019, 0)) tn_panic(1, 67109588, t4027, l4019);
tn_str * t4028 = ((tn_str * *)d4019)[t4027];
int64_t t4029 = (int64_t)v4;
if (__builtin_expect((uint64_t)t4029 >= (uint64_t)l4020, 0)) tn_panic(1, 67109588, t4029, l4020);
tn_str * t4030 = ((tn_str * *)d4020)[t4029];
*(tn_str * *)tn_map_put(t4026, (int64_t)t4028, 1) = t4030;
}

}

tn_str * t4031 = f_clean(v0);
tn_enum * t4032 = f__add(v3, t4031);
tn_enum * t4033 = t4032;
switch (t4033->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
v5 = ((V4_1 *)t4033)->f0;
tn_enum * t4034 = tn_alloc(sizeof(V10_1));
t4034->tag = 1;
((V10_1 *)t4034)->f0 = v5;
return t4034;
break;
}
default: __builtin_unreachable();
}
tn_enum * t4035 = tn_alloc(sizeof(V10_0));
t4035->tag = 0;
((V10_0 *)t4035)->f0 = v3;
return t4035;
}
static tn_str * f_origin_of(S_3_Composed * v0) {
S_3_Node * v1;
tn_str * v2;
S_3_Node * v3;
tn_str * v4;
S_3_Node * t4036 = f_new_object();
v1 = t4036;
tn_map * t4037 = v0->f2;
tn_arr * t4038 = tn_map_keys(t4037, 10, 67109596);
tn_arr * t4039 = t4038;
tn_side sv0; tn_side_enter(&sv0);
char *m4040 = tn_mark();
for (int64_t it4039 = 0; it4039 < t4039->len; it4039++) { tn_release(m4040);
v2 = ((tn_str * *)t4039->p)[it4039];
tn_arr * t4042 = v1->f2;
tn_str * t4043 = tn_keep_str(v2, &sv0);
if (__builtin_expect(t4042->len == t4042->cap, 0)) tn_grow_in(t4042, 8, &sv0);
((tn_str * *)t4042->p)[t4042->len++] = t4043;
tn_arr * t4044 = v1->f3;
tn_map * t4045 = v0->f2;
int32_t t4046 = *(int32_t *)tn_map_at(t4045, (int64_t)v2, 1, 67109598);
S_3_Node * t4047 = f_number_of(t4046);
static const int32_t D4048[] = { 0, 3, 28, 3, 0, 10, 8, 11, 16, 14, 1, 2, 8, 10, 2, 8, 1 };
S_3_Node * t4049 = tn_keep_made(t4047, &sv0, D4048);
if (__builtin_expect(t4044->len == t4044->cap, 0)) tn_grow_in(t4044, 8, &sv0);
((S_3_Node * *)t4044->p)[t4044->len++] = t4049;
}
tn_release(m4040);
tn_side_exit(&sv0);
S_3_Node * t4050 = f_new_object();
v3 = t4050;
tn_map * t4051 = v0->f3;
tn_arr * t4052 = tn_map_keys(t4051, 10, 67109601);
tn_arr * t4053 = t4052;
for (int64_t it4053 = 0; it4053 < t4053->len; it4053++) { 
v4 = ((tn_str * *)t4053->p)[it4053];
tn_map * t4055 = v0->f3;
S_3_Node * t4056 = *(S_3_Node * *)tn_map_at(t4055, (int64_t)v4, 1, 67109601);
f_put(v3, v4, t4056);
}


static const struct { int32_t len; char d[1]; } s4057 = { 0, { 0 } };
static const struct { int32_t len; char d[7]; } s4058 = { 6, { 112,108,97,99,101,115,0 } };
static const struct { int32_t len; char d[9]; } s4059 = { 8, { 105,110,99,108,117,100,101,115,0 } };
tn_arr * t4060 = tn_arr_new(2, 8, 67109602);
((tn_str * *)t4060->p)[0] = ((tn_str *)&s4058);
((tn_str * *)t4060->p)[1] = ((tn_str *)&s4059);
tn_arr * t4061 = tn_arr_new(2, 8, 67109602);
((S_3_Node * *)t4061->p)[0] = v1;
((S_3_Node * *)t4061->p)[1] = v3;
S_3_Node * t4062 = tn_alloc(sizeof(S_3_Node));
t4062->f0 = 5;
t4062->f1 = ((tn_str *)&s4057);
t4062->f2 = t4060;
t4062->f3 = t4061;
tn_str * t4063 = f_write_game_data(t4062);
return t4063;
}
static tn_enum * f_split_up(S_3_Node * v0, tn_str * v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
tn_map * v5;
tn_str * v6;
S_3_Node * v7;
S_3_Node * v8;
S_3_Node * v9;
int32_t v10;
S_3_Node * v11;
int32_t v12;
int32_t v13;
int32_t v14;
tn_str * v15;
S_3_Node * v16;
int32_t v17;
int32_t v18;
tn_str * v19;
S_3_Node * v20;
tn_arr * t4064 = tn_arr_new(0, 8, 67109607);
v3 = t4064;
int32_t t4065 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m4066 = tn_mark();
{
for (v4 = 0; v4 < t4065; v4++) { tn_release(m4066);
S_3_Node * t4068 = f_new_object();
static const int32_t D4069[] = { 0, 3, 28, 3, 0, 10, 8, 11, 16, 14, 1, 2, 8, 10, 2, 8, 1 };
S_3_Node * t4070 = tn_keep_made(t4068, &sv0, D4069);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
((S_3_Node * *)v3->p)[v3->len++] = t4070;
}
tn_release(m4066);
}
tn_side_exit(&sv0);
tn_map * t4071 = tn_map_new(0);
v5 = t4071;
static const struct { int32_t len; char d[1]; } s4072 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v1, ((tn_str *)&s4072)))) {
S_3_Node * t4073;
tn_enum * t4074 = f_parse(v1);
tn_enum * t4075 = t4074;
switch (t4075->tag) {
case INT64_C(0):
{
v7 = ((V9_0 *)t4075)->f0;
t4073 = v7;
break;
}
case INT64_C(1):
{
v6 = ((V9_1 *)t4075)->f0;
tn_enum * t4076 = tn_alloc(sizeof(V11_1));
t4076->tag = 1;
((V11_1 *)t4076)->f0 = v6;
return t4076;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t4073;
static const struct { int32_t len; char d[7]; } s4077 = { 6, { 112,108,97,99,101,115,0 } };
S_3_Node * t4078 = f_member(v8, ((tn_str *)&s4077));
v9 = t4078;
tn_arr * t4079 = v9->f2;
int32_t t4080 = t4079->len;
int32_t t4081 = t4080;
tn_arr *r4082 = v9->f2; int64_t l4082 = r4082 ? r4082->len : 0; void *d4082 = r4082 ? r4082->p : 0;
tn_arr *r4083 = v9->f3; int64_t l4083 = r4083 ? r4083->len : 0; void *d4083 = r4083 ? r4083->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t4081, l4082) && tn_fits(INT64_C(0), 0, t4081, l4083), 1, 1.0)) {
for (v10 = 0; v10 < t4081; v10++) { 
tn_str * t4085 = ((tn_str * *)d4082)[(int64_t)v10];
S_3_Node * t4086 = ((S_3_Node * *)d4083)[(int64_t)v10];
tn_str * t4087 = t4086->f1;
int32_t t4088 = tn_parse_int(t4087, 0, 67109613);
*(int32_t *)tn_map_put(v5, (int64_t)t4085, 1) = t4088;
}
} else {
for (v10 = 0; v10 < t4081; v10++) { 
tn_arr * t4090 = v9->f2;
int64_t t4091 = (int64_t)v10;
if (__builtin_expect((uint64_t)t4091 >= (uint64_t)t4090->len, 0)) tn_panic(1, 67109613, t4091, t4090->len);
tn_str * t4092 = ((tn_str * *)t4090->p)[t4091];
tn_arr * t4093 = v9->f3;
int64_t t4094 = (int64_t)v10;
if (__builtin_expect((uint64_t)t4094 >= (uint64_t)t4093->len, 0)) tn_panic(1, 67109613, t4094, t4093->len);
S_3_Node * t4095 = ((S_3_Node * *)t4093->p)[t4094];
tn_str * t4096 = t4095->f1;
int32_t t4097 = tn_parse_int(t4096, 0, 67109613);
*(int32_t *)tn_map_put(v5, (int64_t)t4092, 1) = t4097;
}

}

static const struct { int32_t len; char d[9]; } s4098 = { 8, { 105,110,99,108,117,100,101,115,0 } };
S_3_Node * t4099 = f_member(v8, ((tn_str *)&s4098));
v11 = t4099;
tn_arr * t4100 = v11->f2;
int32_t t4101 = t4100->len;
int32_t t4102 = t4101;
{
for (v12 = 0; v12 < t4102; v12++) { 
tn_arr * t4104 = v11->f2;
int64_t t4105 = (int64_t)v12;
if (__builtin_expect((uint64_t)t4105 >= (uint64_t)t4104->len, 0)) tn_panic(1, 67109616, t4105, t4104->len);
tn_str * t4106 = ((tn_str * *)t4104->p)[t4105];
int32_t t4107 = tn_parse_int(t4106, 0, 67109616);
v13 = t4107;
if ((v13 < v2)) {
int64_t t4108 = (int64_t)v13;
if (__builtin_expect((uint64_t)t4108 >= (uint64_t)v3->len, 0)) tn_panic(1, 67109617, t4108, v3->len);
S_3_Node * t4109 = ((S_3_Node * *)v3->p)[t4108];
static const struct { int32_t len; char d[8]; } s4110 = { 7, { 105,110,99,108,117,100,101,0 } };
tn_arr * t4111 = v11->f3;
int64_t t4112 = (int64_t)v12;
if (__builtin_expect((uint64_t)t4112 >= (uint64_t)t4111->len, 0)) tn_panic(1, 67109617, t4112, t4111->len);
S_3_Node * t4113 = ((S_3_Node * *)t4111->p)[t4112];
f_put(t4109, ((tn_str *)&s4110), t4113);
}
}

}

}
tn_arr * t4114 = v0->f2;
int32_t t4115 = t4114->len;
int32_t t4116 = t4115;
{
for (v14 = 0; v14 < t4116; v14++) { 
tn_arr * t4118 = v0->f2;
int64_t t4119 = (int64_t)v14;
if (__builtin_expect((uint64_t)t4119 >= (uint64_t)t4118->len, 0)) tn_panic(1, 67109621, t4119, t4118->len);
tn_str * t4120 = ((tn_str * *)t4118->p)[t4119];
v15 = t4120;
tn_arr * t4121 = v0->f3;
int64_t t4122 = (int64_t)v14;
if (__builtin_expect((uint64_t)t4122 >= (uint64_t)t4121->len, 0)) tn_panic(1, 67109622, t4122, t4121->len);
S_3_Node * t4123 = ((S_3_Node * *)t4121->p)[t4122];
v16 = t4123;
static const struct { int32_t len; char d[8]; } s4124 = { 7, { 105,110,99,108,117,100,101,0 } };
if (((uint8_t)tn_streq(v15, ((tn_str *)&s4124)))) {
continue;
}
int32_t t4125;
uint8_t t4126 = tn_map_find(v5, (int64_t)v15, 1) != 0;
uint8_t t4127 = t4126;
if (t4127) {
int32_t t4128 = *(int32_t *)tn_map_at(v5, (int64_t)v15, 1, 67109624);
t4127 = (t4128 < v2);
}
uint8_t t4129 = t4127;
switch (t4129) {
case INT64_C(1):
{
int32_t t4130 = *(int32_t *)tn_map_at(v5, (int64_t)v15, 1, 67109624);
t4125 = t4130;
break;
}
default: {
t4125 = 0;
break;
}
}
v17 = t4125;
int32_t t4131 = v16->f0;
uint8_t t4132 = (t4131 < 4);
if (!t4132) {
tn_arr * t4133 = v16->f3;
int32_t t4134 = t4133->len;
t4132 = (t4134 == 0);
}
if (t4132) {
int64_t t4135 = (int64_t)v17;
if (__builtin_expect((uint64_t)t4135 >= (uint64_t)v3->len, 0)) tn_panic(1, 67109625, t4135, v3->len);
S_3_Node * t4136 = ((S_3_Node * *)v3->p)[t4135];
f_put(t4136, v15, v16);
}
tn_arr * t4137 = v16->f3;
int32_t t4138 = t4137->len;
int32_t t4139 = t4138;
{
for (v18 = 0; v18 < t4139; v18++) { 
tn_str * t4141;
int32_t t4142 = v16->f0;
uint8_t t4143 = (t4142 == 5);
switch (t4143) {
case INT64_C(1):
{
tn_arr * t4144 = v16->f2;
int64_t t4145 = (int64_t)v18;
if (__builtin_expect((uint64_t)t4145 >= (uint64_t)t4144->len, 0)) tn_panic(1, 67109627, t4145, t4144->len);
tn_str * t4146 = ((tn_str * *)t4144->p)[t4145];
tn_str * t4147 = f__piece(v15, t4146);
t4141 = t4147;
break;
}
default: {
tn_arr * t4148 = v16->f3;
int64_t t4149 = (int64_t)v18;
if (__builtin_expect((uint64_t)t4149 >= (uint64_t)t4148->len, 0)) tn_panic(1, 67109627, t4149, t4148->len);
S_3_Node * t4150 = ((S_3_Node * *)t4148->p)[t4149];
tn_str * t4151 = f__item_piece(v15, t4150, v18);
t4141 = t4151;
break;
}
}
v19 = t4141;
uint8_t t4152 = tn_map_find(v5, (int64_t)v19, 1) != 0;
uint8_t t4153 = t4152;
if (t4153) {
int32_t t4154 = *(int32_t *)tn_map_at(v5, (int64_t)v19, 1, 67109628);
t4153 = (t4154 < v2);
}
if (t4153) {
int32_t t4155 = *(int32_t *)tn_map_at(v5, (int64_t)v19, 1, 67109628);
v17 = t4155;
}
int64_t t4156 = (int64_t)v17;
if (__builtin_expect((uint64_t)t4156 >= (uint64_t)v3->len, 0)) tn_panic(1, 67109629, t4156, v3->len);
S_3_Node * t4157 = ((S_3_Node * *)v3->p)[t4156];
S_3_Node * t4158 = f_member(t4157, v15);
v20 = t4158;
int32_t t4159 = v20->f0;
int32_t t4160 = v16->f0;
if ((t4159 != t4160)) {
int32_t t4161 = v16->f0;
static const struct { int32_t len; char d[1]; } s4162 = { 0, { 0 } };
S_3_Node * t4163 = f__plain(t4161, ((tn_str *)&s4162));
v20 = t4163;
int64_t t4164 = (int64_t)v17;
if (__builtin_expect((uint64_t)t4164 >= (uint64_t)v3->len, 0)) tn_panic(1, 67109632, t4164, v3->len);
S_3_Node * t4165 = ((S_3_Node * *)v3->p)[t4164];
f_put(t4165, v15, v20);
}
int32_t t4166 = v16->f0;
if ((t4166 == 5)) {
tn_arr * t4167 = v16->f2;
int64_t t4168 = (int64_t)v18;
if (__builtin_expect((uint64_t)t4168 >= (uint64_t)t4167->len, 0)) tn_panic(1, 67109635, t4168, t4167->len);
tn_str * t4169 = ((tn_str * *)t4167->p)[t4168];
tn_arr * t4170 = v16->f3;
int64_t t4171 = (int64_t)v18;
if (__builtin_expect((uint64_t)t4171 >= (uint64_t)t4170->len, 0)) tn_panic(1, 67109635, t4171, t4170->len);
S_3_Node * t4172 = ((S_3_Node * *)t4170->p)[t4171];
f_put(v20, t4169, t4172);
} else {
tn_arr * t4173 = v20->f3;
tn_arr * t4174 = v16->f3;
int64_t t4175 = (int64_t)v18;
if (__builtin_expect((uint64_t)t4175 >= (uint64_t)t4174->len, 0)) tn_panic(1, 67109637, t4175, t4174->len);
S_3_Node * t4176 = ((S_3_Node * *)t4174->p)[t4175];
if (__builtin_expect(t4173->len == t4173->cap, 0)) tn_grow(t4173, 8);
((S_3_Node * *)t4173->p)[t4173->len++] = t4176;
}
}

}

}

}

tn_enum * t4177 = tn_alloc(sizeof(V11_0));
t4177->tag = 0;
((V11_0 *)t4177)->f0 = v3;
return t4177;
}
static uint8_t f__is_entry(S_3_Node * v0) {
int32_t t4178 = v0->f0;
uint8_t t4179 = (t4178 == 5);
if (t4179) {
static const struct { int32_t len; char d[8]; } s4180 = { 7, { 101,120,116,101,110,100,115,0 } };
uint8_t t4181 = f_has_name(v0, ((tn_str *)&s4180));
uint8_t t4182 = t4181;
if (!t4182) {
static const struct { int32_t len; char d[9]; } s4183 = { 8, { 97,98,115,116,114,97,99,116,0 } };
uint8_t t4184 = f_has_name(v0, ((tn_str *)&s4183));
t4182 = t4184;
}
t4179 = t4182;
}
return t4179;
}
static __attribute__((always_inline)) inline S_3_Node * f__over__6(S_3_Node * v0, S_3_Node * v1) {
S_3_Node * v2;
int32_t v3;
int32_t t4185 = v0->f0;
uint8_t t4186 = (t4185 != 5);
if (!t4186) {
int32_t t4187 = v1->f0;
t4186 = (t4187 != 5);
}
if (t4186) {
return v1;
}
static const struct { int32_t len; char d[1]; } s4188 = { 0, { 0 } };
tn_arr * t4189 = v0->f2;
tn_arr * t4190 = tn_arr_copy(t4189, 8, 67109652);
tn_arr * t4191 = v0->f3;
tn_arr * t4192 = tn_arr_copy(t4191, 8, 67109652);
S_3_Node * t4193 = tn_alloc(sizeof(S_3_Node));
t4193->f0 = 5;
t4193->f1 = ((tn_str *)&s4188);
t4193->f2 = t4190;
t4193->f3 = t4192;
v2 = t4193;
tn_arr * t4194 = v1->f2;
int32_t t4195 = t4194->len;
int32_t t4196 = t4195;
{
for (v3 = 0; v3 < t4196; v3++) { 
tn_arr * t4198 = v1->f2;
int64_t t4199 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4199 >= (uint64_t)t4198->len, 0)) tn_panic(1, 67109653, t4199, t4198->len);
tn_str * t4200 = ((tn_str * *)t4198->p)[t4199];
tn_arr * t4201 = v1->f2;
int64_t t4202 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4202 >= (uint64_t)t4201->len, 0)) tn_panic(1, 67109653, t4202, t4201->len);
tn_str * t4203 = ((tn_str * *)t4201->p)[t4202];
S_3_Node * t4204 = f_member(v0, t4203);
tn_arr * t4205 = v1->f3;
int64_t t4206 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4206 >= (uint64_t)t4205->len, 0)) tn_panic(1, 67109653, t4206, t4205->len);
S_3_Node * t4207 = ((S_3_Node * *)t4205->p)[t4206];
S_3_Node * t4208 = f__over(t4204, t4207);
f_put(v2, t4200, t4208);
}

}

return v2;
}
static __attribute__((always_inline)) inline S_3_Node * f__over__5(S_3_Node * v0, S_3_Node * v1) {
S_3_Node * v2;
int32_t v3;
int32_t t4209 = v0->f0;
uint8_t t4210 = (t4209 != 5);
if (!t4210) {
int32_t t4211 = v1->f0;
t4210 = (t4211 != 5);
}
if (t4210) {
return v1;
}
static const struct { int32_t len; char d[1]; } s4212 = { 0, { 0 } };
tn_arr * t4213 = v0->f2;
tn_arr * t4214 = tn_arr_copy(t4213, 8, 67109652);
tn_arr * t4215 = v0->f3;
tn_arr * t4216 = tn_arr_copy(t4215, 8, 67109652);
S_3_Node * t4217 = tn_alloc(sizeof(S_3_Node));
t4217->f0 = 5;
t4217->f1 = ((tn_str *)&s4212);
t4217->f2 = t4214;
t4217->f3 = t4216;
v2 = t4217;
tn_arr * t4218 = v1->f2;
int32_t t4219 = t4218->len;
int32_t t4220 = t4219;
{
for (v3 = 0; v3 < t4220; v3++) { 
tn_arr * t4222 = v1->f2;
int64_t t4223 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4223 >= (uint64_t)t4222->len, 0)) tn_panic(1, 67109653, t4223, t4222->len);
tn_str * t4224 = ((tn_str * *)t4222->p)[t4223];
tn_arr * t4225 = v1->f2;
int64_t t4226 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4226 >= (uint64_t)t4225->len, 0)) tn_panic(1, 67109653, t4226, t4225->len);
tn_str * t4227 = ((tn_str * *)t4225->p)[t4226];
S_3_Node * t4228 = f_member(v0, t4227);
tn_arr * t4229 = v1->f3;
int64_t t4230 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4230 >= (uint64_t)t4229->len, 0)) tn_panic(1, 67109653, t4230, t4229->len);
S_3_Node * t4231 = ((S_3_Node * *)t4229->p)[t4230];
S_3_Node * t4232 = f__over__6(t4228, t4231);
f_put(v2, t4224, t4232);
}

}

return v2;
}
static __attribute__((always_inline)) inline S_3_Node * f__over__4(S_3_Node * v0, S_3_Node * v1) {
S_3_Node * v2;
int32_t v3;
int32_t t4233 = v0->f0;
uint8_t t4234 = (t4233 != 5);
if (!t4234) {
int32_t t4235 = v1->f0;
t4234 = (t4235 != 5);
}
if (t4234) {
return v1;
}
static const struct { int32_t len; char d[1]; } s4236 = { 0, { 0 } };
tn_arr * t4237 = v0->f2;
tn_arr * t4238 = tn_arr_copy(t4237, 8, 67109652);
tn_arr * t4239 = v0->f3;
tn_arr * t4240 = tn_arr_copy(t4239, 8, 67109652);
S_3_Node * t4241 = tn_alloc(sizeof(S_3_Node));
t4241->f0 = 5;
t4241->f1 = ((tn_str *)&s4236);
t4241->f2 = t4238;
t4241->f3 = t4240;
v2 = t4241;
tn_arr * t4242 = v1->f2;
int32_t t4243 = t4242->len;
int32_t t4244 = t4243;
{
for (v3 = 0; v3 < t4244; v3++) { 
tn_arr * t4246 = v1->f2;
int64_t t4247 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4247 >= (uint64_t)t4246->len, 0)) tn_panic(1, 67109653, t4247, t4246->len);
tn_str * t4248 = ((tn_str * *)t4246->p)[t4247];
tn_arr * t4249 = v1->f2;
int64_t t4250 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4250 >= (uint64_t)t4249->len, 0)) tn_panic(1, 67109653, t4250, t4249->len);
tn_str * t4251 = ((tn_str * *)t4249->p)[t4250];
S_3_Node * t4252 = f_member(v0, t4251);
tn_arr * t4253 = v1->f3;
int64_t t4254 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4254 >= (uint64_t)t4253->len, 0)) tn_panic(1, 67109653, t4254, t4253->len);
S_3_Node * t4255 = ((S_3_Node * *)t4253->p)[t4254];
S_3_Node * t4256 = f__over__5(t4252, t4255);
f_put(v2, t4248, t4256);
}

}

return v2;
}
static __attribute__((always_inline)) inline S_3_Node * f__over__3(S_3_Node * v0, S_3_Node * v1) {
S_3_Node * v2;
int32_t v3;
int32_t t4257 = v0->f0;
uint8_t t4258 = (t4257 != 5);
if (!t4258) {
int32_t t4259 = v1->f0;
t4258 = (t4259 != 5);
}
if (t4258) {
return v1;
}
static const struct { int32_t len; char d[1]; } s4260 = { 0, { 0 } };
tn_arr * t4261 = v0->f2;
tn_arr * t4262 = tn_arr_copy(t4261, 8, 67109652);
tn_arr * t4263 = v0->f3;
tn_arr * t4264 = tn_arr_copy(t4263, 8, 67109652);
S_3_Node * t4265 = tn_alloc(sizeof(S_3_Node));
t4265->f0 = 5;
t4265->f1 = ((tn_str *)&s4260);
t4265->f2 = t4262;
t4265->f3 = t4264;
v2 = t4265;
tn_arr * t4266 = v1->f2;
int32_t t4267 = t4266->len;
int32_t t4268 = t4267;
{
for (v3 = 0; v3 < t4268; v3++) { 
tn_arr * t4270 = v1->f2;
int64_t t4271 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4271 >= (uint64_t)t4270->len, 0)) tn_panic(1, 67109653, t4271, t4270->len);
tn_str * t4272 = ((tn_str * *)t4270->p)[t4271];
tn_arr * t4273 = v1->f2;
int64_t t4274 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4274 >= (uint64_t)t4273->len, 0)) tn_panic(1, 67109653, t4274, t4273->len);
tn_str * t4275 = ((tn_str * *)t4273->p)[t4274];
S_3_Node * t4276 = f_member(v0, t4275);
tn_arr * t4277 = v1->f3;
int64_t t4278 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4278 >= (uint64_t)t4277->len, 0)) tn_panic(1, 67109653, t4278, t4277->len);
S_3_Node * t4279 = ((S_3_Node * *)t4277->p)[t4278];
S_3_Node * t4280 = f__over__4(t4276, t4279);
f_put(v2, t4272, t4280);
}

}

return v2;
}
static __attribute__((always_inline)) inline S_3_Node * f__over__2(S_3_Node * v0, S_3_Node * v1) {
S_3_Node * v2;
int32_t v3;
int32_t t4281 = v0->f0;
uint8_t t4282 = (t4281 != 5);
if (!t4282) {
int32_t t4283 = v1->f0;
t4282 = (t4283 != 5);
}
if (t4282) {
return v1;
}
static const struct { int32_t len; char d[1]; } s4284 = { 0, { 0 } };
tn_arr * t4285 = v0->f2;
tn_arr * t4286 = tn_arr_copy(t4285, 8, 67109652);
tn_arr * t4287 = v0->f3;
tn_arr * t4288 = tn_arr_copy(t4287, 8, 67109652);
S_3_Node * t4289 = tn_alloc(sizeof(S_3_Node));
t4289->f0 = 5;
t4289->f1 = ((tn_str *)&s4284);
t4289->f2 = t4286;
t4289->f3 = t4288;
v2 = t4289;
tn_arr * t4290 = v1->f2;
int32_t t4291 = t4290->len;
int32_t t4292 = t4291;
{
for (v3 = 0; v3 < t4292; v3++) { 
tn_arr * t4294 = v1->f2;
int64_t t4295 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4295 >= (uint64_t)t4294->len, 0)) tn_panic(1, 67109653, t4295, t4294->len);
tn_str * t4296 = ((tn_str * *)t4294->p)[t4295];
tn_arr * t4297 = v1->f2;
int64_t t4298 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4298 >= (uint64_t)t4297->len, 0)) tn_panic(1, 67109653, t4298, t4297->len);
tn_str * t4299 = ((tn_str * *)t4297->p)[t4298];
S_3_Node * t4300 = f_member(v0, t4299);
tn_arr * t4301 = v1->f3;
int64_t t4302 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4302 >= (uint64_t)t4301->len, 0)) tn_panic(1, 67109653, t4302, t4301->len);
S_3_Node * t4303 = ((S_3_Node * *)t4301->p)[t4302];
S_3_Node * t4304 = f__over__3(t4300, t4303);
f_put(v2, t4296, t4304);
}

}

return v2;
}
static __attribute__((always_inline)) inline S_3_Node * f__over__1(S_3_Node * v0, S_3_Node * v1) {
S_3_Node * v2;
int32_t v3;
int32_t t4305 = v0->f0;
uint8_t t4306 = (t4305 != 5);
if (!t4306) {
int32_t t4307 = v1->f0;
t4306 = (t4307 != 5);
}
if (t4306) {
return v1;
}
static const struct { int32_t len; char d[1]; } s4308 = { 0, { 0 } };
tn_arr * t4309 = v0->f2;
tn_arr * t4310 = tn_arr_copy(t4309, 8, 67109652);
tn_arr * t4311 = v0->f3;
tn_arr * t4312 = tn_arr_copy(t4311, 8, 67109652);
S_3_Node * t4313 = tn_alloc(sizeof(S_3_Node));
t4313->f0 = 5;
t4313->f1 = ((tn_str *)&s4308);
t4313->f2 = t4310;
t4313->f3 = t4312;
v2 = t4313;
tn_arr * t4314 = v1->f2;
int32_t t4315 = t4314->len;
int32_t t4316 = t4315;
{
for (v3 = 0; v3 < t4316; v3++) { 
tn_arr * t4318 = v1->f2;
int64_t t4319 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4319 >= (uint64_t)t4318->len, 0)) tn_panic(1, 67109653, t4319, t4318->len);
tn_str * t4320 = ((tn_str * *)t4318->p)[t4319];
tn_arr * t4321 = v1->f2;
int64_t t4322 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4322 >= (uint64_t)t4321->len, 0)) tn_panic(1, 67109653, t4322, t4321->len);
tn_str * t4323 = ((tn_str * *)t4321->p)[t4322];
S_3_Node * t4324 = f_member(v0, t4323);
tn_arr * t4325 = v1->f3;
int64_t t4326 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4326 >= (uint64_t)t4325->len, 0)) tn_panic(1, 67109653, t4326, t4325->len);
S_3_Node * t4327 = ((S_3_Node * *)t4325->p)[t4326];
S_3_Node * t4328 = f__over__2(t4324, t4327);
f_put(v2, t4320, t4328);
}

}

return v2;
}
static S_3_Node * f__over(S_3_Node * v0, S_3_Node * v1) {
S_3_Node * v2;
int32_t v3;
int32_t t4329 = v0->f0;
uint8_t t4330 = (t4329 != 5);
if (!t4330) {
int32_t t4331 = v1->f0;
t4330 = (t4331 != 5);
}
if (t4330) {
return v1;
}
static const struct { int32_t len; char d[1]; } s4332 = { 0, { 0 } };
tn_arr * t4333 = v0->f2;
tn_arr * t4334 = tn_arr_copy(t4333, 8, 67109652);
tn_arr * t4335 = v0->f3;
tn_arr * t4336 = tn_arr_copy(t4335, 8, 67109652);
S_3_Node * t4337 = tn_alloc(sizeof(S_3_Node));
t4337->f0 = 5;
t4337->f1 = ((tn_str *)&s4332);
t4337->f2 = t4334;
t4337->f3 = t4336;
v2 = t4337;
tn_arr * t4338 = v1->f2;
int32_t t4339 = t4338->len;
int32_t t4340 = t4339;
{
for (v3 = 0; v3 < t4340; v3++) { 
tn_arr * t4342 = v1->f2;
int64_t t4343 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4343 >= (uint64_t)t4342->len, 0)) tn_panic(1, 67109653, t4343, t4342->len);
tn_str * t4344 = ((tn_str * *)t4342->p)[t4343];
tn_arr * t4345 = v1->f2;
int64_t t4346 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4346 >= (uint64_t)t4345->len, 0)) tn_panic(1, 67109653, t4346, t4345->len);
tn_str * t4347 = ((tn_str * *)t4345->p)[t4346];
S_3_Node * t4348 = f_member(v0, t4347);
tn_arr * t4349 = v1->f3;
int64_t t4350 = (int64_t)v3;
if (__builtin_expect((uint64_t)t4350 >= (uint64_t)t4349->len, 0)) tn_panic(1, 67109653, t4350, t4349->len);
S_3_Node * t4351 = ((S_3_Node * *)t4349->p)[t4350];
S_3_Node * t4352 = f__over__1(t4348, t4351);
f_put(v2, t4344, t4352);
}

}

return v2;
}
static tn_enum * f__whole(S_3__Family * v0, tn_str * v1) {
tn_str * v2;
S_3_Node * v3;
S_3_Node * v4;
S_3_Node * v5;
S_3_Node * v6;
tn_str * v7;
tn_str * v8;
S_3_Node * v9;
tn_map * t4353 = v0->f2;
uint8_t t4354 = tn_map_find(t4353, (int64_t)v1, 1) != 0;
if (t4354) {
tn_map * t4355 = v0->f2;
S_3_Node * t4356 = *(S_3_Node * *)tn_map_at(t4355, (int64_t)v1, 1, 67109660);
tn_enum * t4357 = tn_alloc(sizeof(V9_0));
t4357->tag = 0;
((V9_0 *)t4357)->f0 = t4356;
return t4357;
}
tn_arr * t4358 = v0->f3;
uint8_t t4359 = tn_index_str(t4358, (int64_t)v1) >= 0;
if (t4359) {
tn_str * t4360 = v0->f0;
static const struct { int32_t len; char d[17]; } s4361 = { 16, { 58,32,101,120,116,101,110,100,115,32,99,121,99,108,101,32,0 } };
tn_arr * t4363 = v0->f3;
tn_arr *x4362 = t4363;
int64_t n4362 = x4362->len;
tn_str * *p4362 = x4362->p;
tn_arr *t4362 = tn_arr_new(n4362, 8, 67109662);
tn_str * *o4362 = t4362->p;
struct c4362 c4362 = { p4362, o4362 };
if (tn_par(w4362, &c4362, sizeof c4362, n4362, 164, 0)) {
} else {
for (int64_t i4362 = 0; i4362 < n4362; i4362++) {
v2 = p4362[i4362];
static const struct { int32_t len; char d[2]; } s4367 = { 1, { 39,0 } };
static const struct { int32_t len; char d[6]; } s4368 = { 5, { 39,32,45,62,32,0 } };
tn_str * t4369 = tn_concat_n((tn_str *[]){ ((tn_str *)&s4367), v2, ((tn_str *)&s4368) }, 3);
o4362[i4362] = t4369;
}
}
static const struct { int32_t len; char d[1]; } s4370 = { 0, { 0 } };
tn_str * t4371 = tn_join(t4362, ((tn_str *)&s4370));
static const struct { int32_t len; char d[2]; } s4372 = { 1, { 39,0 } };
static const struct { int32_t len; char d[2]; } s4373 = { 1, { 39,0 } };
tn_str * t4374 = tn_concat_n((tn_str *[]){ t4360, ((tn_str *)&s4361), t4371, ((tn_str *)&s4372), v1, ((tn_str *)&s4373) }, 6);
tn_enum * t4375 = tn_alloc(sizeof(V9_1));
t4375->tag = 1;
((V9_1 *)t4375)->f0 = t4374;
return t4375;
}
tn_map * t4376 = v0->f1;
S_3_Node * t4377 = *(S_3_Node * *)tn_map_at(t4376, (int64_t)v1, 1, 67109664);
v3 = t4377;
tn_arr * t4378 = v0->f3;
if (__builtin_expect(t4378->len == t4378->cap, 0)) tn_grow(t4378, 8);
((tn_str * *)t4378->p)[t4378->len++] = v1;
static const struct { int32_t len; char d[8]; } s4379 = { 7, { 101,120,116,101,110,100,115,0 } };
S_3_Node * t4380 = f_member(v3, ((tn_str *)&s4379));
v4 = t4380;
S_3_Node * t4381 = f_new_object();
v5 = t4381;
int32_t t4382 = v4->f0;
uint8_t t4383 = (t4382 != 0);
if (t4383) {
int32_t t4384 = v4->f0;
t4383 = (t4384 != 3);
}
uint8_t t4385 = t4383;
if (t4385) {
int32_t t4386 = v4->f0;
t4385 = (t4386 != 4);
}
if (t4385) {
tn_str * t4387 = v0->f0;
static const struct { int32_t len; char d[3]; } s4388 = { 2, { 32,39,0 } };
static const struct { int32_t len; char d[45]; } s4389 = { 44, { 39,58,32,101,120,116,101,110,100,115,32,109,117,115,116,32,98,101,32,97,32,110,97,109,101,32,111,114,32,97,32,108,105,115,116,32,111,102,32,110,97,109,101,115,0 } };
tn_str * t4390 = tn_concat_n((tn_str *[]){ t4387, ((tn_str *)&s4388), v1, ((tn_str *)&s4389) }, 4);
tn_enum * t4391 = tn_alloc(sizeof(V9_1));
t4391->tag = 1;
((V9_1 *)t4391)->f0 = t4390;
return t4391;
}
tn_arr * t4392;
int32_t t4393 = v4->f0;
uint8_t t4394 = (t4393 == 3);
switch (t4394) {
case INT64_C(1):
{
tn_arr * t4395 = tn_arr_new(1, 8, 67109671);
((S_3_Node * *)t4395->p)[0] = v4;
t4392 = t4395;
break;
}
default: {
tn_arr * t4396 = v4->f3;
t4392 = t4396;
break;
}
}
tn_arr * t4397 = t4392;
for (int64_t it4397 = 0; it4397 < t4397->len; it4397++) { 
v6 = ((S_3_Node * *)t4397->p)[it4397];
tn_str * t4399;
int32_t t4400 = v6->f0;
uint8_t t4401 = (t4400 == 3);
switch (t4401) {
case INT64_C(1):
{
tn_str * t4402 = v6->f1;
t4399 = t4402;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s4403 = { 0, { 0 } };
t4399 = ((tn_str *)&s4403);
break;
}
}
v7 = t4399;
tn_map * t4404 = v0->f1;
uint8_t t4405 = tn_map_find(t4404, (int64_t)v7, 1) != 0;
if ((!t4405)) {
tn_str * t4406 = v0->f0;
static const struct { int32_t len; char d[3]; } s4407 = { 2, { 32,39,0 } };
static const struct { int32_t len; char d[21]; } s4408 = { 20, { 39,58,32,101,120,116,101,110,100,115,32,117,110,107,110,111,119,110,32,39,0 } };
static const struct { int32_t len; char d[2]; } s4409 = { 1, { 39,0 } };
tn_str * t4410 = tn_concat_n((tn_str *[]){ t4406, ((tn_str *)&s4407), v1, ((tn_str *)&s4408), v7, ((tn_str *)&s4409) }, 6);
tn_enum * t4411 = tn_alloc(sizeof(V9_1));
t4411->tag = 1;
((V9_1 *)t4411)->f0 = t4410;
return t4411;
}
S_3_Node * t4412;
tn_enum * t4413 = f__whole(v0, v7);
tn_enum * t4414 = t4413;
switch (t4414->tag) {
case INT64_C(0):
{
v9 = ((V9_0 *)t4414)->f0;
t4412 = v9;
break;
}
case INT64_C(1):
{
v8 = ((V9_1 *)t4414)->f0;
tn_enum * t4415 = tn_alloc(sizeof(V9_1));
t4415->tag = 1;
((V9_1 *)t4415)->f0 = v8;
return t4415;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[9]; } s4416 = { 8, { 97,98,115,116,114,97,99,116,0 } };
S_3_Node * t4417 = f_without(t4412, ((tn_str *)&s4416));
S_3_Node * t4418 = f__over(v5, t4417);
v5 = t4418;
}


S_3_Node * t4419 = f__over(v5, v3);
static const struct { int32_t len; char d[8]; } s4420 = { 7, { 101,120,116,101,110,100,115,0 } };
S_3_Node * t4421 = f_without(t4419, ((tn_str *)&s4420));
v5 = t4421;
tn_arr * t4422 = v0->f3;
if (__builtin_expect(t4422->len == 0, 0)) tn_panic(4, 67109677, 0, 0);
tn_str * t4423 = ((tn_str * *)t4422->p)[--t4422->len];
tn_map * t4424 = v0->f2;
*(S_3_Node * *)tn_map_put(t4424, (int64_t)v1, 1) = v5;
tn_enum * t4425 = tn_alloc(sizeof(V9_0));
t4425->tag = 0;
((V9_0 *)t4425)->f0 = v5;
return t4425;
}
static tn_enum * f__section(tn_str * v0, S_3_Node * v1) {
S_3_Node * v2;
S_3__Family * v3;
int32_t v4;
S_3_Node * v5;
tn_str * v6;
S_3_Node * v7;
tn_map * v8;
int32_t v9;
S_3_Node * v10;
uint8_t v11;
tn_str * v12;
S_3_Node * v13;
tn_arr * t4427 = v1->f3;
tn_arr *x4426 = t4427;
int64_t n4426 = x4426->len;
S_3_Node * *p4426 = x4426->p;
int32_t t4426 = 0;
struct c4426 c4426 = { p4426, 0 };
if (tn_par(w4426, &c4426, sizeof c4426, n4426, 0, 2)) {
t4426 = tn_par_sum();
} else {
for (int64_t i4426 = 0; i4426 < n4426; i4426++) {
v2 = p4426[i4426];
uint8_t t4429 = f__is_entry(v2);
t4426 += t4429;
}
}
if ((t4426 == 0)) {
tn_enum * t4430 = tn_alloc(sizeof(V9_0));
t4430->tag = 0;
((V9_0 *)t4430)->f0 = v1;
return t4430;
}
tn_map * t4431 = tn_map_new(0);
tn_map * t4432 = tn_map_new(0);
tn_arr * t4433 = tn_arr_new(0, 8, 67109684);
S_3__Family * t4434 = tn_alloc(sizeof(S_3__Family));
t4434->f0 = v0;
t4434->f1 = t4431;
t4434->f2 = t4432;
t4434->f3 = t4433;
v3 = t4434;
tn_arr * t4435 = v1->f3;
int32_t t4436 = t4435->len;
int32_t t4437 = t4436;
tn_side sv0; tn_side_enter(&sv0);
char *m4438 = tn_mark();
tn_arr *r4439 = v1->f3; int64_t l4439 = r4439 ? r4439->len : 0; void *d4439 = r4439 ? r4439->p : 0;
tn_arr *r4440 = v1->f2; int64_t l4440 = r4440 ? r4440->len : 0; void *d4440 = r4440 ? r4440->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t4437, l4439) && tn_fits(INT64_C(0), 0, t4437, l4440), 1, 1.0)) {
for (v4 = 0; v4 < t4437; v4++) { tn_release(m4438);
S_3_Node * t4442 = ((S_3_Node * *)d4439)[(int64_t)v4];
v5 = t4442;
int32_t t4443 = v1->f0;
if ((t4443 == 5)) {
int32_t t4444 = v5->f0;
if ((t4444 == 5)) {
tn_map * t4445 = v3->f1;
tn_str * t4446 = ((tn_str * *)d4440)[(int64_t)v4];
*(S_3_Node * *)tn_map_put_in(t4445, (int64_t)t4446, 1, &sv0) = v5;
}
} else {
static const struct { int32_t len; char d[3]; } s4447 = { 2, { 105,100,0 } };
S_3_Node * t4448 = f_member(v5, ((tn_str *)&s4447));
int32_t t4449 = t4448->f0;
if ((t4449 == 3)) {
static const struct { int32_t len; char d[3]; } s4450 = { 2, { 105,100,0 } };
S_3_Node * t4451 = f_member(v5, ((tn_str *)&s4450));
tn_str * t4452 = t4451->f1;
v6 = t4452;
tn_map * t4453 = v3->f1;
uint8_t t4454 = tn_map_find(t4453, (int64_t)v6, 1) != 0;
if (t4454) {
static const struct { int32_t len; char d[7]; } s4455 = { 6, { 58,32,105,100,32,39,0 } };
static const struct { int32_t len; char d[16]; } s4456 = { 15, { 39,32,105,115,32,117,115,101,100,32,116,119,105,99,101,0 } };
tn_str * t4457 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s4455), v6, ((tn_str *)&s4456) }, 4);
tn_str * t4458 = tn_keep_str(t4457, &sv0);
tn_enum * t4459 = tn_alloc_in(&sv0, sizeof(V9_1));
t4459->tag = 1;
((V9_1 *)t4459)->f0 = t4458;
tn_enum * t4460 = t4459;
tn_side_exit(&sv0);
return t4460;
}
tn_map * t4461 = v3->f1;
*(S_3_Node * *)tn_map_put_in(t4461, (int64_t)v6, 1, &sv0) = v5;
}
}
}
} else {
for (v4 = 0; v4 < t4437; v4++) { tn_release(m4438);
tn_arr * t4463 = v1->f3;
int64_t t4464 = (int64_t)v4;
if (__builtin_expect((uint64_t)t4464 >= (uint64_t)t4463->len, 0)) tn_panic(1, 67109686, t4464, t4463->len);
S_3_Node * t4465 = ((S_3_Node * *)t4463->p)[t4464];
v5 = t4465;
int32_t t4466 = v1->f0;
if ((t4466 == 5)) {
int32_t t4467 = v5->f0;
if ((t4467 == 5)) {
tn_map * t4468 = v3->f1;
tn_arr * t4469 = v1->f2;
int64_t t4470 = (int64_t)v4;
if (__builtin_expect((uint64_t)t4470 >= (uint64_t)t4469->len, 0)) tn_panic(1, 67109688, t4470, t4469->len);
tn_str * t4471 = ((tn_str * *)t4469->p)[t4470];
*(S_3_Node * *)tn_map_put_in(t4468, (int64_t)t4471, 1, &sv0) = v5;
}
} else {
static const struct { int32_t len; char d[3]; } s4472 = { 2, { 105,100,0 } };
S_3_Node * t4473 = f_member(v5, ((tn_str *)&s4472));
int32_t t4474 = t4473->f0;
if ((t4474 == 3)) {
static const struct { int32_t len; char d[3]; } s4475 = { 2, { 105,100,0 } };
S_3_Node * t4476 = f_member(v5, ((tn_str *)&s4475));
tn_str * t4477 = t4476->f1;
v6 = t4477;
tn_map * t4478 = v3->f1;
uint8_t t4479 = tn_map_find(t4478, (int64_t)v6, 1) != 0;
if (t4479) {
static const struct { int32_t len; char d[7]; } s4480 = { 6, { 58,32,105,100,32,39,0 } };
static const struct { int32_t len; char d[16]; } s4481 = { 15, { 39,32,105,115,32,117,115,101,100,32,116,119,105,99,101,0 } };
tn_str * t4482 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s4480), v6, ((tn_str *)&s4481) }, 4);
tn_str * t4483 = tn_keep_str(t4482, &sv0);
tn_enum * t4484 = tn_alloc_in(&sv0, sizeof(V9_1));
t4484->tag = 1;
((V9_1 *)t4484)->f0 = t4483;
tn_enum * t4485 = t4484;
tn_side_exit(&sv0);
return t4485;
}
tn_map * t4486 = v3->f1;
*(S_3_Node * *)tn_map_put_in(t4486, (int64_t)v6, 1, &sv0) = v5;
}
}
}
tn_release(m4438);
}
tn_side_exit(&sv0);
int32_t t4487 = v1->f0;
static const struct { int32_t len; char d[1]; } s4488 = { 0, { 0 } };
S_3_Node * t4489 = f__plain(t4487, ((tn_str *)&s4488));
v7 = t4489;
tn_map * t4490 = tn_map_new(0);
v8 = t4490;
tn_arr * t4491 = v1->f3;
int32_t t4492 = t4491->len;
int32_t t4493 = t4492;
{
for (v9 = 0; v9 < t4493; v9++) { 
tn_arr * t4495 = v1->f3;
int64_t t4496 = (int64_t)v9;
if (__builtin_expect((uint64_t)t4496 >= (uint64_t)t4495->len, 0)) tn_panic(1, 67109698, t4496, t4495->len);
S_3_Node * t4497 = ((S_3_Node * *)t4495->p)[t4496];
v10 = t4497;
uint8_t t4498;
int32_t t4499 = v1->f0;
uint8_t t4500 = (t4499 == 5);
switch (t4500) {
case INT64_C(1):
{
int32_t t4501 = v10->f0;
t4498 = (t4501 == 5);
break;
}
default: {
static const struct { int32_t len; char d[3]; } s4502 = { 2, { 105,100,0 } };
S_3_Node * t4503 = f_member(v10, ((tn_str *)&s4502));
int32_t t4504 = t4503->f0;
t4498 = (t4504 == 3);
break;
}
}
v11 = t4498;
if (v11) {
S_3_Node * t4505;
tn_str * t4506;
int32_t t4507 = v1->f0;
uint8_t t4508 = (t4507 == 5);
switch (t4508) {
case INT64_C(1):
{
tn_arr * t4509 = v1->f2;
int64_t t4510 = (int64_t)v9;
if (__builtin_expect((uint64_t)t4510 >= (uint64_t)t4509->len, 0)) tn_panic(1, 67109701, t4510, t4509->len);
tn_str * t4511 = ((tn_str * *)t4509->p)[t4510];
t4506 = t4511;
break;
}
default: {
static const struct { int32_t len; char d[3]; } s4512 = { 2, { 105,100,0 } };
S_3_Node * t4513 = f_member(v10, ((tn_str *)&s4512));
tn_str * t4514 = t4513->f1;
t4506 = t4514;
break;
}
}
tn_enum * t4515 = f__whole(v3, t4506);
tn_enum * t4516 = t4515;
switch (t4516->tag) {
case INT64_C(0):
{
v13 = ((V9_0 *)t4516)->f0;
t4505 = v13;
break;
}
case INT64_C(1):
{
v12 = ((V9_1 *)t4516)->f0;
tn_enum * t4517 = tn_alloc(sizeof(V9_1));
t4517->tag = 1;
((V9_1 *)t4517)->f0 = v12;
return t4517;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v10 = t4505;
static const struct { int32_t len; char d[9]; } s4518 = { 8, { 97,98,115,116,114,97,99,116,0 } };
S_3_Node * t4519 = f_member(v10, ((tn_str *)&s4518));
tn_str * t4520 = t4519->f1;
static const struct { int32_t len; char d[5]; } s4521 = { 4, { 116,114,117,101,0 } };
uint8_t t4522 = ((uint8_t)tn_streq(t4520, ((tn_str *)&s4521)));
if (t4522) {
static const struct { int32_t len; char d[9]; } s4523 = { 8, { 97,98,115,116,114,97,99,116,0 } };
S_3_Node * t4524 = f_member(v10, ((tn_str *)&s4523));
int32_t t4525 = t4524->f0;
t4522 = (t4525 == 1);
}
if (t4522) {
continue;
}
static const struct { int32_t len; char d[9]; } s4526 = { 8, { 97,98,115,116,114,97,99,116,0 } };
S_3_Node * t4527 = f_without(v10, ((tn_str *)&s4526));
v10 = t4527;
} else {
uint8_t t4528 = f__is_entry(v10);
if (t4528) {
static const struct { int32_t len; char d[49]; } s4529 = { 48, { 58,32,97,110,32,101,110,116,114,121,32,119,105,116,104,32,101,120,116,101,110,100,115,32,47,32,97,98,115,116,114,97,99,116,32,110,101,101,100,115,32,97,110,32,34,105,100,34,0 } };
tn_str * t4530 = tn_concat(v0, ((tn_str *)&s4529));
tn_enum * t4531 = tn_alloc(sizeof(V9_1));
t4531->tag = 1;
((V9_1 *)t4531)->f0 = t4530;
return t4531;
}
}
int32_t t4532 = v1->f0;
if ((t4532 == 5)) {
tn_arr * t4533 = v1->f2;
int64_t t4534 = (int64_t)v9;
if (__builtin_expect((uint64_t)t4534 >= (uint64_t)t4533->len, 0)) tn_panic(1, 67109708, t4534, t4533->len);
tn_str * t4535 = ((tn_str * *)t4533->p)[t4534];
uint8_t t4536 = tn_map_find(v8, (int64_t)t4535, 1) != 0;
if (t4536) {
tn_arr * t4537 = v7->f3;
tn_arr * t4538 = v1->f2;
int64_t t4539 = (int64_t)v9;
if (__builtin_expect((uint64_t)t4539 >= (uint64_t)t4538->len, 0)) tn_panic(1, 67109709, t4539, t4538->len);
tn_str * t4540 = ((tn_str * *)t4538->p)[t4539];
int32_t t4541 = *(int32_t *)tn_map_at(v8, (int64_t)t4540, 1, 67109709);
int64_t t4542 = (int64_t)t4541;
if (__builtin_expect((uint64_t)t4542 >= (uint64_t)t4537->len, 0)) tn_panic(1, 67109709, t4542, t4537->len);
((S_3_Node * *)t4537->p)[t4542] = v10;
continue;
}
tn_arr * t4543 = v1->f2;
int64_t t4544 = (int64_t)v9;
if (__builtin_expect((uint64_t)t4544 >= (uint64_t)t4543->len, 0)) tn_panic(1, 67109712, t4544, t4543->len);
tn_str * t4545 = ((tn_str * *)t4543->p)[t4544];
tn_arr * t4546 = v7->f3;
int32_t t4547 = t4546->len;
*(int32_t *)tn_map_put(v8, (int64_t)t4545, 1) = t4547;
tn_arr * t4548 = v7->f2;
tn_arr * t4549 = v1->f2;
int64_t t4550 = (int64_t)v9;
if (__builtin_expect((uint64_t)t4550 >= (uint64_t)t4549->len, 0)) tn_panic(1, 67109713, t4550, t4549->len);
tn_str * t4551 = ((tn_str * *)t4549->p)[t4550];
if (__builtin_expect(t4548->len == t4548->cap, 0)) tn_grow(t4548, 8);
((tn_str * *)t4548->p)[t4548->len++] = t4551;
}
tn_arr * t4552 = v7->f3;
if (__builtin_expect(t4552->len == t4552->cap, 0)) tn_grow(t4552, 8);
((S_3_Node * *)t4552->p)[t4552->len++] = v10;
}

}

tn_enum * t4553 = tn_alloc(sizeof(V9_0));
t4553->tag = 0;
((V9_0 *)t4553)->f0 = v7;
return t4553;
}
static tn_enum * f_resolve(S_3_Node * v0) {
S_3_Node * v1;
int32_t v2;
S_3_Node * v3;
tn_str * v4;
S_3_Node * v5;
int32_t t4554 = v0->f0;
tn_str * t4555 = v0->f1;
tn_arr * t4556 = v0->f2;
tn_arr * t4557 = tn_arr_new(0, 8, 67109722);
S_3_Node * t4558 = tn_alloc(sizeof(S_3_Node));
t4558->f0 = t4554;
t4558->f1 = t4555;
t4558->f2 = t4556;
t4558->f3 = t4557;
v1 = t4558;
tn_arr * t4559 = v0->f3;
int32_t t4560 = t4559->len;
int32_t t4561 = t4560;
{
for (v2 = 0; v2 < t4561; v2++) { 
tn_arr * t4563 = v0->f3;
int64_t t4564 = (int64_t)v2;
if (__builtin_expect((uint64_t)t4564 >= (uint64_t)t4563->len, 0)) tn_panic(1, 67109724, t4564, t4563->len);
S_3_Node * t4565 = ((S_3_Node * *)t4563->p)[t4564];
v3 = t4565;
tn_arr * t4566 = v1->f3;
S_3_Node * t4567;
int32_t t4568 = v0->f0;
uint8_t t4569 = (t4568 == 5);
if (t4569) {
int32_t t4570 = v3->f0;
t4569 = (t4570 >= 4);
}
uint8_t t4571 = t4569;
switch (t4571) {
case INT64_C(1):
{
S_3_Node * t4572;
tn_arr * t4573 = v0->f2;
int64_t t4574 = (int64_t)v2;
if (__builtin_expect((uint64_t)t4574 >= (uint64_t)t4573->len, 0)) tn_panic(1, 67109725, t4574, t4573->len);
tn_str * t4575 = ((tn_str * *)t4573->p)[t4574];
tn_enum * t4576 = f__section(t4575, v3);
tn_enum * t4577 = t4576;
switch (t4577->tag) {
case INT64_C(0):
{
v5 = ((V9_0 *)t4577)->f0;
t4572 = v5;
break;
}
case INT64_C(1):
{
v4 = ((V9_1 *)t4577)->f0;
tn_enum * t4578 = tn_alloc(sizeof(V9_1));
t4578->tag = 1;
((V9_1 *)t4578)->f0 = v4;
return t4578;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
t4567 = t4572;
break;
}
default: {
t4567 = v3;
break;
}
}
if (__builtin_expect(t4566->len == t4566->cap, 0)) tn_grow(t4566, 8);
((S_3_Node * *)t4566->p)[t4566->len++] = t4567;
}

}

tn_enum * t4579 = tn_alloc(sizeof(V9_0));
t4579->tag = 0;
((V9_0 *)t4579)->f0 = v1;
return t4579;
}
static int32_t f_pid(void) { return x_fdg_process_pid(); }
static tn_str * f_cwd(void) { return tn_from_cstr(x_fdg_process_cwd()); }
static tn_enum * f_run_process(tn_str * v0, tn_arr * v1) {
static const struct { int32_t len; char d[1]; } s4580 = { 0, { 0 } };
tn_enum * t4581 = f_pipe(v0, v1, ((tn_str *)&s4580));
return t4581;
}
static tn_enum * f_pipe(tn_str * v0, tn_arr * v1, tn_str * v2) {
tn_str * v3;
tn_str * v4;
int32_t v5;
int own3 = 0;
static const struct { int32_t len; char d[1]; } s4582 = { 0, { 0 } };
v3 = ((tn_str *)&s4582);
own3 = 0;
tn_arr * t4583 = v1;
int32_t t4584 = t4583->len;
tn_side sv0; tn_side_enter(&sv0);
char *m4585 = tn_mark();
for (int64_t it4583 = 0; it4583 < t4584; it4583++) { tn_release(m4585);
v4 = ((tn_str * *)t4583->p)[it4583];
tn_str * t4587 = tn_chr(0, 83886108);
uint8_t t4588 = tn_find(v4, t4587) >= 0;
if (t4588) {
static const struct { int32_t len; char d[25]; } s4589 = { 24, { 112,114,111,99,101,115,115,58,32,97,110,32,97,114,103,117,109,101,110,116,32,111,102,32,0 } };
static const struct { int32_t len; char d[17]; } s4590 = { 16, { 32,104,97,115,32,97,32,122,101,114,111,32,98,121,116,101,0 } };
tn_str * t4591 = tn_concat_n((tn_str *[]){ ((tn_str *)&s4589), v0, ((tn_str *)&s4590) }, 3);
tn_str * t4592 = tn_keep_str(t4591, &sv0);
tn_enum * t4593 = tn_alloc_in(&sv0, sizeof(V12_1));
t4593->tag = 1;
((V12_1 *)t4593)->f0 = t4592;
tn_enum * t4594 = t4593;
tn_side_exit(&sv0);
return t4594;
}
tn_str * t4595 = tn_chr(0, 83886111);
v3 = tn_append_in(v3, own3, v4, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, t4595, &sv0); own3 = 1;
}
tn_release(m4585);
tn_side_exit(&sv0);
own3 = 0;
int32_t t4596 = v1->len;
int32_t t4597 = v2->len;
int32_t t4598 = f_run_core(v0, v3, t4596, v2, ((int64_t)((int64_t)t4597)));
v5 = t4598;
if ((v5 < 0)) {
static const struct { int32_t len; char d[21]; } s4599 = { 20, { 112,114,111,99,101,115,115,58,32,99,97,110,110,111,116,32,114,117,110,32,0 } };
static const struct { int32_t len; char d[3]; } s4600 = { 2, { 58,32,0 } };
tn_str * t4601 = f_why_core_200();
tn_str * t4602 = tn_concat_n((tn_str *[]){ ((tn_str *)&s4599), v0, ((tn_str *)&s4600), t4601 }, 4);
tn_enum * t4603 = tn_alloc(sizeof(V12_1));
t4603->tag = 1;
((V12_1 *)t4603)->f0 = t4602;
return t4603;
}
tn_str * t4604 = f_out();
tn_str * t4605 = f_err_core();
S_4_Output * t4606 = tn_alloc(sizeof(S_4_Output));
t4606->f0 = v5;
t4606->f1 = t4604;
t4606->f2 = t4605;
tn_enum * t4607 = tn_alloc(sizeof(V12_0));
t4607->tag = 0;
((V12_0 *)t4607)->f0 = t4606;
return t4607;
}
static tn_enum * f_shell(tn_str * v0) {
static const struct { int32_t len; char d[8]; } s4608 = { 7, { 47,98,105,110,47,115,104,0 } };
static const struct { int32_t len; char d[3]; } s4609 = { 2, { 45,99,0 } };
tn_arr * t4610 = tn_arr_new(2, 8, 83886122);
((tn_str * *)t4610->p)[0] = ((tn_str *)&s4609);
((tn_str * *)t4610->p)[1] = v0;
tn_enum * t4611 = f_run_process(((tn_str *)&s4608), t4610);
return t4611;
}
static tn_enum * f_env_process(tn_str * v0) {
int32_t t4612 = f_has_env(v0);
if ((t4612 == 0)) {
return ((tn_enum *)&tags[1]);
}
tn_str * t4613 = f_env_core(v0);
tn_enum * t4614 = tn_alloc(sizeof(V8_0));
t4614->tag = 0;
((V8_0 *)t4614)->f0 = t4613;
return t4614;
}
static tn_enum * f_set_env_process(tn_str * v0, tn_str * v1) {
static const struct { int32_t len; char d[1]; } s4615 = { 0, { 0 } };
uint8_t t4616 = ((uint8_t)tn_streq(v0, ((tn_str *)&s4615)));
if (!t4616) {
static const struct { int32_t len; char d[2]; } s4617 = { 1, { 61,0 } };
uint8_t t4618 = tn_find(v0, ((tn_str *)&s4617)) >= 0;
t4616 = t4618;
}
uint8_t t4619 = t4616;
if (!t4619) {
int32_t t4620 = f_set_env_core(v0, v1);
t4619 = (t4620 != 0);
}
if (t4619) {
static const struct { int32_t len; char d[47]; } s4621 = { 46, { 112,114,111,99,101,115,115,58,32,99,97,110,110,111,116,32,115,101,116,32,116,104,101,32,101,110,118,105,114,111,110,109,101,110,116,32,118,97,114,105,97,98,108,101,32,96,0 } };
static const struct { int32_t len; char d[2]; } s4622 = { 1, { 96,0 } };
tn_str * t4623 = tn_concat_n((tn_str *[]){ ((tn_str *)&s4621), v0, ((tn_str *)&s4622) }, 3);
tn_enum * t4624 = tn_alloc(sizeof(V4_1));
t4624->tag = 1;
((V4_1 *)t4624)->f0 = t4623;
return t4624;
}
return ((tn_enum *)&tags[0]);
}
static void f_unset_env_process(tn_str * v0) {
char *mark = tn_mark();
int32_t t4625 = f_unset_env_core(v0);
tn_release(mark);
}
static tn_enum * f_cd_process(tn_str * v0) {
int32_t t4626 = f_cd_core(v0);
if ((t4626 != 0)) {
static const struct { int32_t len; char d[27]; } s4627 = { 26, { 112,114,111,99,101,115,115,58,32,99,97,110,110,111,116,32,99,104,97,110,103,101,32,116,111,32,0 } };
static const struct { int32_t len; char d[3]; } s4628 = { 2, { 58,32,0 } };
tn_str * t4629 = f_why_core_200();
tn_str * t4630 = tn_concat_n((tn_str *[]){ ((tn_str *)&s4627), v0, ((tn_str *)&s4628), t4629 }, 4);
tn_enum * t4631 = tn_alloc(sizeof(V4_1));
t4631->tag = 1;
((V4_1 *)t4631)->f0 = t4630;
return t4631;
}
return ((tn_enum *)&tags[0]);
}
static int64_t f_list_core(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_list(s0); }
static tn_str * f_text(void) { return tn_from_cstr(x_fdg_fs_text()); }
static tn_str * f_error(void) { return tn_from_cstr(x_fdg_fs_error()); }
static int32_t f_stat(tn_str * v0, tn_arr * v1) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_stat(s0, v1->p); }
static int32_t f_kind(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_kind(s0); }
static int32_t f_mkdir(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_mkdir(s0); }
static int32_t f_unlink(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_unlink(s0); }
static int32_t f_rmdir(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_rmdir(s0); }
static int32_t f_remove_tree(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_remove_tree(s0); }
static int32_t f_rename_core(tn_str * v0, tn_str * v1) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); char b1[64]; char *s1 = tn_cstr_at(v1, b1, 1); return x_fdg_fs_rename(s0, s1); }
static int32_t f_write_core(tn_str * v0, tn_str * v1, int64_t v2, int32_t v3) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_write(s0, (const char *)v1->d, v2, v3); }
static int32_t f_is_link(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_is_link(s0); }
static int32_t f_copy_core(tn_str * v0, tn_str * v1) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); char b1[64]; char *s1 = tn_cstr_at(v1, b1, 1); return x_fdg_fs_copy(s0, s1); }
static int32_t f_inside(tn_str * v0, tn_str * v1) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); char b1[64]; char *s1 = tn_cstr_at(v1, b1, 1); return x_fdg_fs_inside(s0, s1); }
static int32_t f_clone(tn_str * v0, tn_str * v1) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); char b1[64]; char *s1 = tn_cstr_at(v1, b1, 1); return x_fdg_fs_clone(s0, s1); }
static tn_str * f_read_core(int64_t v0, int64_t v1, tn_str * v2) { char b2[64]; char *s2 = tn_cstr_at(v2, b2, 2); return tn_from_cstr(x_fdg_fs_read(v0, v1, s2)); }
static int32_t f_read_failed(void) { return x_fdg_fs_read_failed(); }
static int32_t f_temp(int32_t v0) { return x_fdg_fs_temp(v0); }
static int32_t f_last_errno(void) { return x_fdg_fs_errno(); }
static tn_str * f_system(int32_t v0) { return tn_from_cstr(x_fdg_fs_system(v0)); }
static void * f_lines_core(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_lines(s0); }
static void f_lines_close(void * v0) { x_fdg_fs_lines_close(v0); }
static int64_t f_next_line(void * v0) { return x_fdg_fs_next_line(v0); }
static tn_str * f_line(void) { return tn_from_cstr(x_fdg_fs_line()); }
static uint8_t f_null(void * v0) { return x_fdg_fs_null(v0) != 0; }
static void * f_files_core(tn_str * v0, int32_t v1) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_files(s0, v1); }
static void f_files_close(void * v0) { x_fdg_fs_files_close(v0); }
static int32_t f_files_next_core(void * v0, tn_arr * v1) { return x_fdg_fs_files_next(v0, v1->p); }
static tn_str * f_file(void) { return tn_from_cstr(x_fdg_fs_file()); }
static tn_str * f_why_core(tn_str * v0, tn_str * v1) {
static const struct { int32_t len; char d[12]; } s4632 = { 11, { 102,115,58,32,99,97,110,110,111,116,32,0 } };
static const struct { int32_t len; char d[2]; } s4633 = { 1, { 32,0 } };
static const struct { int32_t len; char d[3]; } s4634 = { 2, { 58,32,0 } };
tn_str * t4635 = f_error();
tn_str * t4636 = tn_concat_n((tn_str *[]){ ((tn_str *)&s4632), v0, ((tn_str *)&s4633), v1, ((tn_str *)&s4634), t4635 }, 6);
return t4636;
}
static inline S_2_Info f_info_core(tn_arr * v0) {
int64_t t4637 = (int64_t)0;
if (__builtin_expect((uint64_t)t4637 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663336, t4637, v0->len);
int64_t t4638 = ((int64_t *)v0->p)[t4637];
int64_t t4639 = (int64_t)1;
if (__builtin_expect((uint64_t)t4639 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663336, t4639, v0->len);
int64_t t4640 = ((int64_t *)v0->p)[t4639];
int64_t t4641 = (int64_t)2;
if (__builtin_expect((uint64_t)t4641 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663336, t4641, v0->len);
int64_t t4642 = ((int64_t *)v0->p)[t4641];
int64_t t4643 = (int64_t)3;
if (__builtin_expect((uint64_t)t4643 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663336, t4643, v0->len);
int64_t t4644 = ((int64_t *)v0->p)[t4643];
int64_t t4645 = (int64_t)3;
if (__builtin_expect((uint64_t)t4645 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663336, t4645, v0->len);
int64_t t4646 = ((int64_t *)v0->p)[t4645];
int64_t t4647 = (int64_t)4;
if (__builtin_expect((uint64_t)t4647 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663336, t4647, v0->len);
int64_t t4648 = ((int64_t *)v0->p)[t4647];
if (__builtin_expect((int32_t)t4648 != t4648, 0)) tn_panic(17, 100663336, t4648, 4);
S_2_Info t4649 = (S_2_Info){ .f0 = t4638, .f1 = (((double)t4640) + (((double)t4642) / (1000000000.0))), .f2 = (t4644 == INT64_C(2)), .f3 = (t4646 == INT64_C(1)), .f4 = ((int32_t)t4648) };
return t4649;
}
static int32_t f_run_core(tn_str * v0, tn_str * v1, int32_t v2, tn_str * v3, int64_t v4) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); char b1[64]; char *s1 = tn_cstr_at(v1, b1, 1); return x_fdg_process_run(s0, s1, v2, (const char *)v3->d, v4); }
static tn_str * f_out(void) { return tn_from_cstr(x_fdg_process_out()); }
static tn_str * f_err_core(void) { return tn_from_cstr(x_fdg_process_err()); }
static tn_str * f_why_core_200(void) { return tn_from_cstr(x_fdg_process_why()); }
static int32_t f_has_env(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_process_has_env(s0); }
static tn_str * f_env_core(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return tn_from_cstr(x_fdg_process_env(s0)); }
static int32_t f_set_env_core(tn_str * v0, tn_str * v1) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); char b1[64]; char *s1 = tn_cstr_at(v1, b1, 1); return x_fdg_process_set_env(s0, s1); }
static int32_t f_unset_env_core(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_process_unset_env(s0); }
static int32_t f_cd_core(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_process_cd(s0); }
static void f_quoted_lambda(void * v0, S_3__Out * v1) {
tn_str * t4650 = *(tn_str * *)((char *)v0 + 8);
f__quote_all(v1, t4650);
}
static void f_write_lambda(void * v0, S_3__Out * v1) {
S_3_Node * t4651 = *(S_3_Node * *)((char *)v0 + 8);
f__write(v1, t4651);
}
static void f_indented_lambda(void * v0, S_3__Out * v1) {
char *mark = tn_mark();
tn_arr * t4652 = *(tn_arr * *)((char *)v0 + 8);
tn_arr * t4653 = *(tn_arr * *)((char *)v0 + 16);
int32_t t4654 = *(int32_t *)((char *)v0 + 24);
S_3__Writer * t4655 = tn_alloc(sizeof(S_3__Writer));
t4655->f0 = v1;
t4655->f1 = t4652;
t4655->f2 = t4653;
t4655->f3 = t4654;
t4655->f4 = 0;
t4655->f5 = 0;
f__dump(t4655, 0, 1);
tn_release(mark);
}
const char nemi_build_fdg_files[] = {48,32,34,110,101,109,105,95,98,117,105,108,100,95,102,100,103,46,102,100,103,34,10,50,57,32,34,116,111,111,108,99,104,97,105,110,115,46,102,100,103,34,10,55,51,51,32,34,60,115,116,100,62,47,102,115,46,102,100,103,34,10,49,48,52,51,32,34,103,97,109,101,95,100,97,116,97,46,102,100,103,34,10,49,57,50,52,32,34,60,115,116,100,62,47,112,114,111,99,101,115,115,46,102,100,103,34,10,49,57,57,52,32,34,60,115,116,100,62,47,102,115,47,105,110,116,101,114,110,97,108,47,99,111,114,101,46,102,100,103,34,10,50,48,51,54,32,34,60,115,116,100,62,47,112,114,111,99,101,115,115,47,105,110,116,101,114,110,97,108,47,99,111,114,101,46,102,100,103,34,10,0};

// ---- exported functions (src/export.rs) ----
/* nemi_build_fdg.h: the C interface of the Fledge library nemi_build_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_build_fdg_keep() keeps it until nemi_build_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_BUILD_FDG_H
#define FLEDGE_NEMI_BUILD_FDG_H
#include <stdint.h>
#include <stddef.h>
#ifndef __cplusplus
#include <stdbool.h>
#endif
#ifdef __cplusplus
extern "C" {
#endif

#ifndef FL_STATIC_ASSERT
#ifdef __cplusplus
#define FL_STATIC_ASSERT(x) static_assert(x, #x)
#else
#define FL_STATIC_ASSERT(x) _Static_assert(x, #x)
#endif
#endif

#ifndef FL_ALIGNOF
#ifdef __cplusplus
#define FL_ALIGNOF(T) alignof(T)
#else
#define FL_ALIGNOF(T) _Alignof(T)
#endif
#endif
#ifndef FL_TYPE_fl_str
#define FL_TYPE_fl_str
/* a text: len bytes at ptr, then a zero byte. Given to Fledge, len -1 means up to the zero byte. */
typedef struct { const char *ptr; int64_t len; } fl_str;
static inline fl_str fl_cstr(const char *s) { fl_str r; r.ptr = s; r.len = -1; return r; }
#endif
FL_STATIC_ASSERT(FL_ALIGNOF(fl_str) == FL_ALIGNOF(int64_t));
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif

/* the library: nemi_build_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_BUILD_FDG_ABI_VERSION 1u
uint32_t nemi_build_fdg_abi_version(void); /* compare before calling the library */
void nemi_build_fdg_init(void);
void nemi_build_fdg_keep(void); /* what calls on this thread made so far stays until nemi_build_fdg_thread_end */
void nemi_build_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_build_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_build_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_build_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */

/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_str nemi_build_fdg_tools_folder(fl_str host, fl_str home, fl_arr_str names, fl_arr_str values, int32_t flags, fl_arr_str system, fl_str mark);
/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_str nemi_build_fdg_tools_program(fl_str host, fl_str home, fl_arr_str names, fl_arr_str values, int32_t flags, fl_arr_str system, fl_str mark, fl_str dir, fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_arr_str nemi_build_fdg_tools_check(fl_str host, fl_str home, fl_arr_str names, fl_arr_str values, int32_t flags, fl_arr_str system, fl_str mark, fl_str java, fl_str target);
int32_t nemi_build_fdg_tools_java(fl_str release);

#ifdef __cplusplus
}
#endif
#endif
__attribute__((visibility("default"))) fl_str nemi_build_fdg_tools_folder(fl_str fl_a0, fl_str fl_a1, fl_arr_str fl_a2, fl_arr_str fl_a3, int32_t fl_a4, fl_arr_str fl_a5, fl_str fl_a6) {
	tn_lib_frame fr;
	volatile fl_str r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		int32_t q4 = (int32_t)(fl_a4);
		tn_arr * q5 = tn_lib_strs((fl_a5).ptr, (fl_a5).len);
		tn_str * q6 = tn_lib_str((fl_a6).ptr, (fl_a6).len);
		tn_str * x = f_tools_folder(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_build_fdg_tools_program(fl_str fl_a0, fl_str fl_a1, fl_arr_str fl_a2, fl_arr_str fl_a3, int32_t fl_a4, fl_arr_str fl_a5, fl_str fl_a6, fl_str fl_a7, fl_str fl_a8) {
	tn_lib_frame fr;
	volatile fl_str r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		int32_t q4 = (int32_t)(fl_a4);
		tn_arr * q5 = tn_lib_strs((fl_a5).ptr, (fl_a5).len);
		tn_str * q6 = tn_lib_str((fl_a6).ptr, (fl_a6).len);
		tn_str * q7 = tn_lib_str((fl_a7).ptr, (fl_a7).len);
		tn_str * q8 = tn_lib_str((fl_a8).ptr, (fl_a8).len);
		tn_str * x = f_tools_program(q0, q1, q2, q3, q4, q5, q6, q7, q8);
		tn_lib_ok();
		r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_build_fdg_tools_check(fl_str fl_a0, fl_str fl_a1, fl_arr_str fl_a2, fl_arr_str fl_a3, int32_t fl_a4, fl_arr_str fl_a5, fl_str fl_a6, fl_str fl_a7, fl_str fl_a8) {
	tn_lib_frame fr;
	volatile fl_arr_str r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		int32_t q4 = (int32_t)(fl_a4);
		tn_arr * q5 = tn_lib_strs((fl_a5).ptr, (fl_a5).len);
		tn_str * q6 = tn_lib_str((fl_a6).ptr, (fl_a6).len);
		tn_str * q7 = tn_lib_str((fl_a7).ptr, (fl_a7).len);
		tn_str * q8 = tn_lib_str((fl_a8).ptr, (fl_a8).len);
		tn_arr * x = f_tools_check(q0, q1, q2, q3, q4, q5, q6, q7, q8);
		tn_lib_ok();
		r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_build_fdg_tools_java(fl_str fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t x = f_tools_java(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) uint32_t nemi_build_fdg_abi_version(void) { return 1u; }
__attribute__((visibility("default"))) void nemi_build_fdg_init(void) { tn_lib_init(); }
__attribute__((visibility("default"))) void nemi_build_fdg_keep(void) { tn_lib_keep(); }
__attribute__((visibility("default"))) void nemi_build_fdg_thread_end(void) { tn_lib_thread_end(); }
__attribute__((visibility("default"))) const char *nemi_build_fdg_error(void) { return tn_lib_error(); }
__attribute__((visibility("default"))) int32_t nemi_build_fdg_error_code(void) { return tn_lib_error_code(); }
__attribute__((visibility("default"))) void nemi_build_fdg_on_error(void (*h)(void *, const char *), void *ctx) { tn_lib_on_error(h, ctx); }
extern const char nemi_build_fdg_files[];
__attribute__((constructor)) static void fl_files(void) { tn_lib_files = nemi_build_fdg_files; }
