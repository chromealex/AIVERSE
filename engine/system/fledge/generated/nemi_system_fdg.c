// Made by tools/fledge/generate.py from engine/system/fledge. Do not edit.
// 32-bit ARM and x86, where only Clang has integers of this size.
#ifndef __SIZEOF_INT128__
#define __int128 _BitInt(128)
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


// std/c.c
// C side of the standard module `c` (std/c.fdg): pointers that Fledge code holds as `ptr`.
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
// fdg: inline
// Copied into each unit of a release build that may call it (src/inline.rs); its state is in one place.
#if defined(FDG_HOME)
#define FDG_SHARED
#elif defined(TN_UNIT)
#define FDG_SHARED extern
#else
#define FDG_SHARED static
#endif

static inline void *fdg_c_null(void) { return 0; }
static inline _Bool fdg_c_is_null(const void *p) { return p == 0; }
// A NULL char * gives an empty text; the copy into a Fledge str is made by the caller.
static inline const char *fdg_c_text(const char *p) { return p ? p : ""; }
static inline void *fdg_c_alloc(int64_t n) { return calloc(n > 0 ? (size_t)n : 1, 1); }
static inline void *fdg_c_offset(char *p, int64_t n) { return p + n; }
static inline void *fdg_c_ptr_at(void **p, int64_t i) { return p[i]; }
static inline void fdg_c_copy(void *to, const void *from, int64_t n) { if (n > 0) memcpy(to, from, (size_t)n); }
static inline int32_t fdg_c_errno(void) { return errno; }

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
typedef struct S_0globals S_0globals;
struct S_0globals { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_0globals) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f5) == 40, "layout");
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern int64_t x_nemi_system_library(const char *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_library");
extern int64_t x_nemi_system_symbol(int64_t, const char *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_symbol");
extern int64_t x_nemi_system_call(int64_t, int64_t, int64_t, int64_t, int64_t, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_call");
extern int64_t x_nemi_system_call_row(int64_t, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_call_row");
extern int64_t x_nemi_system_peek(int64_t, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_peek");
extern int32_t x_nemi_system_errno(void) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_errno");
extern void x_nemi_system_copy(int64_t, int64_t, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_copy");
extern int64_t x_nemi_system_address(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_address");
extern void * x_nemi_system_pointer(int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_pointer");
extern int64_t x_nemi_system_picker(void) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_picker");
extern int32_t x_nemi_system_text(int64_t, void *, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_text");
extern int32_t x_nemi_system_v6(void) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_v6");
extern _Bool x_nemi_system_has_length(void) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_has_length");
extern int64_t x_nemi_system_socket(int32_t, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_socket");
extern _Bool x_nemi_system_set(int64_t, int32_t, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_set");
extern _Bool x_nemi_system_bind(int64_t, void *, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_bind");
extern _Bool x_nemi_system_listen(int64_t, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_listen");
extern _Bool x_nemi_system_connect(int64_t, void *, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_connect");
extern int32_t x_nemi_system_connected(int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_connected");
extern int64_t x_nemi_system_accept(int64_t, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_accept");
extern int32_t x_nemi_system_send_to(int64_t, void *, int32_t, void *, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_send_to");
extern int32_t x_nemi_system_recv_from(int64_t, void *, int32_t, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_recv_from");
extern int32_t x_nemi_system_send(int64_t, void *, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_send");
extern int32_t x_nemi_system_recv(int64_t, void *, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_recv");
extern _Bool x_nemi_system_name(int64_t, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_name");
extern void x_nemi_system_close(int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_close");
extern int32_t x_nemi_system_print(int32_t, void *, int32_t, void *, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_print");
extern void * x_nemi_system_look_up(const char *, const char *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_look_up");
extern int32_t x_nemi_system_found(void *, int32_t, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_found");
extern void x_nemi_system_forget(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_forget");
extern int32_t x_nemi_system_subnets(int64_t, void *, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_system_subnets");
#define x_fdg_c_null fdg_c_null
#define x_fdg_c_is_null fdg_c_is_null
#define x_fdg_c_text fdg_c_text
#define x_fdg_c_alloc fdg_c_alloc
extern void x_free(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "free");
#define x_fdg_c_offset fdg_c_offset
#define x_fdg_c_ptr_at fdg_c_ptr_at
#define x_fdg_c_errno fdg_c_errno
#define x_fdg_c_copy fdg_c_copy
static inline int64_t f_nemi_system_fdg_udp_open(int32_t v0, int32_t v1, uint8_t v2, uint8_t v3);
static inline uint8_t f_nemi_system_fdg_udp_send(int64_t v0, uint8_t v1, tn_arr * v2, void * v3, int32_t v4);
static inline uint8_t f_nemi_system_fdg_udp_broadcast(int64_t v0, uint8_t v1, tn_arr * v2, void * v3, int32_t v4);
static inline int32_t f_nemi_system_fdg_udp_recv(int64_t v0, tn_arr * v1, void * v2, int32_t v3);
static inline int64_t f_nemi_system_fdg_tcp_connect(tn_arr * v0);
static inline int32_t f_nemi_system_fdg_tcp_state(int64_t v0);
static inline int32_t f_nemi_system_fdg_tcp_send(int64_t v0, void * v1, int32_t v2);
static inline int32_t f_nemi_system_fdg_tcp_recv(int64_t v0, void * v1, int32_t v2);
static inline int64_t f_nemi_system_fdg_tcp_listen(int32_t v0, uint8_t v1);
static inline int64_t f_nemi_system_fdg_tcp_accept(int64_t v0, tn_arr * v1);
static void f_nemi_system_fdg_close(int64_t v0);
static inline int32_t f_nemi_system_fdg_port(int64_t v0);
static inline uint8_t f_nemi_system_fdg_is_v6(int64_t v0);
static inline int32_t f_nemi_system_fdg_family(tn_arr * v0);
static inline int32_t f_nemi_system_fdg_size(tn_arr * v0);
static inline int32_t f_nemi_system_fdg_text(tn_arr * v0, tn_arr * v1);
static inline int32_t f_nemi_system_fdg_resolve(tn_str * v0, int32_t v1, uint8_t v2, tn_arr * v3);
static inline uint8_t f_nemi_system_fdg_ssl_available(void);
static inline uint8_t f_nemi_system_fdg_ssl_client(tn_arr * v0, tn_str * v1, uint8_t v2, tn_str * v3, tn_arr * v4, void * v5);
static inline uint8_t f_nemi_system_fdg_ssl_server(tn_arr * v0, tn_str * v1, tn_str * v2, tn_arr * v3, tn_arr * v4, void * v5);
static void f_nemi_system_fdg_ssl_close(tn_arr * v0);
static void f_nemi_system_fdg_ssl_put(tn_arr * v0, void * v1, int32_t v2);
static inline int32_t f_nemi_system_fdg_ssl_take(tn_arr * v0, void * v1, int32_t v2);
static inline int32_t f_nemi_system_fdg_ssl_shake(tn_arr * v0, void * v1, void * v2);
static inline int32_t f_nemi_system_fdg_ssl_write(tn_arr * v0, void * v1, int64_t v2, void * v3);
static inline int32_t f_nemi_system_fdg_ssl_read(tn_arr * v0, void * v1, int32_t v2, void * v3);
static inline uint8_t f_nemi_system_fdg_schannel_client(tn_arr * v0, uint8_t v1, tn_str * v2, void * v3);
static void f_nemi_system_fdg_schannel_close(tn_arr * v0);
static inline int32_t f_nemi_system_fdg_schannel_shake(tn_arr * v0, tn_str * v1, tn_arr * v2, void * v3, int32_t v4, void * v5, void * v6, void * v7);
static inline int32_t f_nemi_system_fdg_schannel_write(tn_arr * v0, void * v1, int32_t v2, void * v3, void * v4);
static inline int32_t f_nemi_system_fdg_schannel_read(tn_arr * v0, tn_str * v1, void * v2, int32_t v3, void * v4, void * v5, void * v6, void * v7);
static void f_nemi_system_fdg_v4l2_list(void * v0, void * v1);
static inline uint8_t f_nemi_system_fdg_v4l2_start(tn_arr * v0, tn_str * v1, int32_t v2, void * v3, void * v4, void * v5);
static inline uint8_t f_nemi_system_fdg_v4l2_next(tn_arr * v0, void * v1, void * v2);
static void f_nemi_system_fdg_v4l2_stop(tn_arr * v0);
static inline uint8_t f_nemi_system_fdg_x11_open(tn_arr * v0, tn_arr * v1, tn_str * v2);
static inline int32_t f_nemi_system_fdg_x11_close(tn_arr * v0);
static inline int32_t f_nemi_system_fdg_x11_events(tn_arr * v0, void * v1, void * v2);
static inline int32_t f_nemi_system_fdg_x11_title(tn_arr * v0, tn_str * v1);
static inline int32_t f_nemi_system_fdg_x11_fullscreen(tn_arr * v0, uint8_t v1);
static inline uint8_t f_nemi_system_fdg_x11_lock(tn_arr * v0, uint8_t v1);
static inline uint8_t f_nemi_system_fdg_x11_cursor(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6);
static inline uint8_t f_nemi_system_fdg_x11_gl_start(tn_arr * v0, uint8_t v1);
static inline int32_t f_nemi_system_fdg_x11_gl_show(tn_arr * v0);
static inline int32_t f_nemi_system_fdg_x11_gl_stop(tn_arr * v0);
static inline int32_t f_nemi_system_fdg_window_kind(int32_t v0);
static inline uint8_t f_nemi_system_fdg_win32_open(tn_arr * v0, tn_arr * v1, tn_str * v2, void * v3, uint8_t v4);
static inline int32_t f_nemi_system_fdg_win32_events(tn_arr * v0);
static inline int64_t f_nemi_system_fdg_win32_message(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, void * v5, void * v6);
static inline uint8_t f_nemi_system_fdg_win32_lock(tn_arr * v0, uint8_t v1);
static inline uint8_t f_nemi_system_fdg_win32_cursor(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static inline uint8_t f_nemi_system_fdg_win32_copy_text(tn_arr * v0, tn_str * v1);
static inline uint8_t f_nemi_system_fdg_win32_copy_png(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_nemi_system_fdg_win32_browse(tn_str * v0);
static inline int32_t f_nemi_system_fdg_win32_show(tn_arr * v0, int32_t v1, int32_t v2);
static inline int32_t f_nemi_system_fdg_win32_close(tn_arr * v0);
static inline int32_t f_nemi_system_fdg_win32_title(tn_arr * v0, tn_str * v1);
static inline int32_t f_nemi_system_fdg_win32_wait(tn_arr * v0, int32_t v1);
static inline int32_t f_nemi_system_fdg_win32_gl_show(tn_arr * v0);
static inline int32_t f_nemi_system_fdg_win32_measure(tn_arr * v0);
static inline int32_t f_nemi_system_fdg_win32_fullscreen(tn_arr * v0, uint8_t v1);
static inline int32_t f_nemi_system_fdg_win32_copied(tn_arr * v0, void * v1);
static inline int32_t f_nemi_system_fdg_win32_complain(tn_str * v0);
static inline int32_t f_nemi_system_fdg_win32_variable(tn_str * v0, void * v1);
static inline int32_t f_nemi_system_fdg_win32_content(void * v0);
static inline int32_t f_nemi_system_fdg_pads_find(tn_arr * v0, int64_t v1, void * v2);
static inline uint8_t f_nemi_system_fdg_pads_read(tn_arr * v0, int32_t v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_nemi_system_fdg_pads_motors(tn_arr * v0, int32_t v1, uint8_t v2);
static inline int32_t f_nemi_system_fdg_pads_shake(tn_arr * v0, int32_t v1, float v2, float v3);
static inline uint8_t f_nemi_system_fdg_xinput_read(tn_arr * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4);
static inline uint8_t f_nemi_system_fdg_xinput_motors(tn_arr * v0);
static inline int32_t f_nemi_system_fdg_xinput_shake(tn_arr * v0, int32_t v1, float v2, float v3);
static inline int32_t f_nemi_system_fdg_memory(uint8_t v0, tn_arr * v1);
static inline int32_t f_nemi_system_fdg_linux_release(void * v0);
static inline int32_t f_nemi_system_fdg_windows_version(void * v0);
static inline int32_t f_nemi_system_fdg_android_property(tn_str * v0, void * v1);
static inline int32_t f_nemi_system_fdg_android_heat(tn_arr * v0);
static inline uint8_t f_nemi_system_fdg_speech_there(tn_str * v0);
static inline uint8_t f_nemi_system_fdg_speech_say(tn_arr * v0, tn_str * v1, tn_str * v2, uint8_t v3);
static inline int32_t f_nemi_system_fdg_speech_stop(tn_arr * v0);
static tn_str * f__name_camera_v4l2(int32_t v0);
static inline uint8_t f__ask(int32_t v0, int64_t v1, tn_arr * v2);
static tn_str * f__error(void);
static inline int32_t f__open_camera_v4l2(tn_str * v0);
static void f__close(int32_t v0);
static tn_str * f__card(int32_t v0);
static void f__modes(int32_t v0, void * v1);
static inline int32_t f__rate(int32_t v0, int32_t v1, int32_t v2, int32_t v3);
static void f_list(void * v0, void * v1);
static inline uint8_t f_start(tn_arr * v0, tn_str * v1, int32_t v2, void * v3, void * v4, void * v5);
static inline uint8_t f__share(tn_arr * v0, int32_t v1, tn_str * v2, void * v3);
static tn_arr * f__buffer(int32_t v0);
static inline uint8_t f__fail_camera_v4l2(void * v0, tn_str * v1, tn_str * v2);
static inline uint8_t f_next(tn_arr * v0, void * v1, void * v2);
static void f_stop_camera_v4l2(tn_arr * v0);
static inline int64_t f__library(tn_str * v0);
static inline int64_t f_symbol(int64_t v0, tn_str * v1);
static inline int64_t f_call(int64_t v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5);
static inline int64_t f__call_row(int64_t v0, tn_arr * v1);
static inline int64_t f_peek(int64_t v0, int32_t v1);
static inline int32_t f_errno_native(void);
static void f_copy(int64_t v0, int64_t v1, int64_t v2);
static inline int64_t f_at_bytes(tn_arr * v0);
static inline int64_t f_at_longs(tn_arr * v0);
static inline int64_t f_at_ints(tn_arr * v0);
static inline int64_t f_at_shorts(tn_arr * v0);
static void * f_pointer(int64_t v0);
static inline int64_t f_at(void * v0);
static inline int64_t f_picker(void);
static inline int32_t f__text(int64_t v0, tn_arr * v1, int32_t v2);
static inline int64_t f_call_many(int64_t v0, tn_arr * v1);
static inline int64_t f_library(tn_arr * v0);
static inline int32_t f_small(int64_t v0);
static tn_arr * f_text_native(tn_str * v0);
static tn_str * f_from_text(int64_t v0, int32_t v1);
static inline int64_t f_system(tn_str * v0, int64_t v1, int64_t v2, int64_t v3);
static inline int64_t f_system_many(tn_str * v0, tn_arr * v1);
static tn_arr * f_wide(tn_str * v0);
static tn_str * f_from_wide(int64_t v0);
static inline float f__part(int32_t v0);
static inline int32_t f__motor(float v0);
static inline int32_t f__open_pads(tn_str * v0, int32_t v1);
static void f_linux_find(tn_arr * v0, int64_t v1, void * v2);
static inline uint8_t f_linux_read(tn_arr * v0, int32_t v1, tn_arr * v2, tn_arr * v3);
static void f__axis(tn_arr * v0, tn_arr * v1, int32_t v2, float v3);
static inline uint8_t f_linux_motors(tn_arr * v0, int32_t v1, uint8_t v2);
static inline int32_t f__event_device(int32_t v0);
static void f_linux_shake(tn_arr * v0, int32_t v1, float v2, float v3);
static void f__xinput(tn_arr * v0);
static inline uint8_t f_windows_read(tn_arr * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4);
static inline float f__stick(int32_t v0);
static inline uint8_t f_windows_motors(tn_arr * v0);
static void f_windows_shake(tn_arr * v0, int32_t v1, float v2, float v3);
static inline uint8_t f_there(tn_str * v0);
static inline uint8_t f__run(tn_arr * v0, tn_arr * v1, uint8_t v2);
static inline uint8_t f_say(tn_arr * v0, tn_str * v1, tn_str * v2, uint8_t v3);
static void f_stop_speech_linux(tn_arr * v0);
static inline int32_t f__v6_family(void);
static inline uint8_t f__has_length(void);
static inline int64_t f__socket(int32_t v0, uint8_t v1);
static inline uint8_t f__set_sockets(int64_t v0, int32_t v1, int32_t v2);
static inline uint8_t f__bind(int64_t v0, tn_arr * v1, int32_t v2);
static inline uint8_t f__listen(int64_t v0, int32_t v1);
static inline uint8_t f__connect(int64_t v0, tn_arr * v1, int32_t v2);
static inline int32_t f__connected(int64_t v0);
static inline int64_t f__accept(int64_t v0, tn_arr * v1);
static inline int32_t f__send_to(int64_t v0, void * v1, int32_t v2, tn_arr * v3, int32_t v4);
static inline int32_t f__recv_from(int64_t v0, void * v1, int32_t v2, tn_arr * v3);
static inline int32_t f__send(int64_t v0, void * v1, int32_t v2);
static inline int32_t f__recv(int64_t v0, void * v1, int32_t v2);
static inline uint8_t f__name_sockets(int64_t v0, tn_arr * v1);
static void f_close_sockets(int64_t v0);
static inline int32_t f__print(int32_t v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4);
static void * f__look_up(tn_str * v0, tn_str * v1, uint8_t v2);
static inline int32_t f__found(void * v0, int32_t v1, tn_arr * v2);
static void f__forget(void * v0);
static inline int32_t f__subnets(int64_t v0, tn_arr * v1, int32_t v2);
static inline int32_t f_family(tn_arr * v0);
static void f__put_family(tn_arr * v0, int32_t v1, int32_t v2);
static inline int32_t f__port(tn_arr * v0);
static tn_arr * f__own(int32_t v0, int32_t v1, uint8_t v2);
static inline int32_t f_size(int32_t v0);
static inline int32_t f__write(tn_arr * v0, int32_t v1, tn_str * v2);
static inline int32_t f_text_sockets(tn_arr * v0, tn_arr * v1);
static inline int32_t f_resolve(tn_str * v0, int32_t v1, uint8_t v2, tn_arr * v3);
static inline int64_t f__udp(int32_t v0, int32_t v1, uint8_t v2);
static inline int64_t f_udp_open(int32_t v0, int32_t v1, uint8_t v2, uint8_t v3);
static inline uint8_t f_udp_send(int64_t v0, uint8_t v1, tn_arr * v2, void * v3, int32_t v4);
static inline uint8_t f_udp_broadcast(int64_t v0, uint8_t v1, tn_arr * v2, void * v3, int32_t v4);
static inline int32_t f_udp_recv(int64_t v0, tn_arr * v1, void * v2, int32_t v3);
static inline uint8_t f__is_v4(tn_arr * v0);
static inline int32_t f_local_port(int64_t v0);
static inline uint8_t f_is_v6(int64_t v0);
static inline int64_t f_tcp_connect(tn_arr * v0);
static inline int32_t f_tcp_state(int64_t v0);
static inline int32_t f_tcp_send(int64_t v0, void * v1, int32_t v2);
static inline int32_t f_tcp_recv(int64_t v0, void * v1, int32_t v2);
static inline int32_t f__progress(int32_t v0);
static inline int64_t f_tcp_listen(int32_t v0, uint8_t v1);
static inline int64_t f__listener(int32_t v0, int32_t v1, uint8_t v2);
static inline int64_t f_tcp_accept(int64_t v0, tn_arr * v1);
static tn_arr * f__find_tls_openssl(void);
static inline uint8_t f_available(void);
static inline int64_t f__call_tls_openssl(int32_t v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline int32_t f__int(int32_t v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4);
static tn_str * f__last_error(void);
static inline uint8_t f__fail_tls_openssl(tn_arr * v0, void * v1, tn_str * v2);
static tn_arr * f__wire(tn_arr * v0);
static inline uint8_t f__start(tn_arr * v0, int32_t v1, void * v2);
static inline uint8_t f__link(tn_arr * v0, void * v1);
static inline uint8_t f__add_roots(tn_arr * v0, tn_str * v1);
static inline uint8_t f__is_number(tn_str * v0);
static inline uint8_t f_client_tls_openssl(tn_arr * v0, tn_str * v1, uint8_t v2, tn_str * v3, tn_arr * v4, void * v5);
static inline uint8_t f_server(tn_arr * v0, tn_str * v1, tn_str * v2, tn_arr * v3, tn_arr * v4, void * v5);
static void f_close_tls_openssl(tn_arr * v0);
static void f_put(tn_arr * v0, void * v1, int32_t v2);
static inline int32_t f_take(tn_arr * v0, void * v1, int32_t v2);
static inline uint8_t f__wants_more(tn_arr * v0, int32_t v1);
static inline int32_t f_shake_tls_openssl(tn_arr * v0, void * v1, void * v2);
static inline int32_t f_write_tls_openssl(tn_arr * v0, void * v1, int64_t v2, void * v3);
static inline int32_t f_read_tls_openssl(tn_arr * v0, void * v1, int32_t v2, void * v3);
static tn_arr * f__find_tls_schannel(void);
static inline int64_t f__call_tls_schannel(int32_t v0, tn_arr * v1);
static inline int64_t f__status(int32_t v0, tn_arr * v1);
static tn_str * f__hex(int64_t v0);
static tn_str * f__why(int64_t v0);
static inline uint8_t f__fail_tls_schannel(tn_arr * v0, void * v1, tn_str * v2);
static inline int64_t f__two(int64_t v0, int64_t v1);
static void f__set_tls_schannel(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int64_t v4);
static inline int32_t f__size(tn_arr * v0, int32_t v1);
static inline int32_t f__kind(tn_arr * v0, int32_t v1);
static tn_arr * f__list(tn_arr * v0);
static inline uint8_t f__manual(tn_arr * v0);
static inline uint8_t f_client_tls_schannel(tn_arr * v0, uint8_t v1, tn_str * v2, void * v3);
static inline uint8_t f__load_roots(tn_arr * v0, tn_str * v1);
static inline int32_t f__after(tn_str * v0, tn_str * v1, int32_t v2);
static void f_close_tls_schannel(tn_arr * v0);
static tn_arr * f__offer(tn_arr * v0);
static inline int32_t f_shake_tls_schannel(tn_arr * v0, tn_str * v1, tn_arr * v2, int64_t v3, int32_t v4, void * v5, void * v6, void * v7);
static void f__opened(tn_arr * v0, void * v1, void * v2);
static tn_str * f__check(tn_arr * v0, tn_str * v1);
static tn_str * f__policy(int64_t v0, tn_str * v1, uint8_t v2);
static inline int32_t f_write_tls_schannel(tn_arr * v0, int64_t v1, int32_t v2, void * v3, void * v4);
static inline int32_t f_read_tls_schannel(tn_arr * v0, tn_str * v1, int64_t v2, int32_t v3, void * v4, void * v5, void * v6, void * v7);
static void f_simple(void * v0, int32_t v1);
static tn_str * f__file(tn_str * v0);
static inline int64_t f__number(tn_str * v0, int32_t v1);
static inline int64_t f__line(tn_str * v0, tn_str * v1);
static void f_linux_memory(tn_arr * v0);
static tn_str * f_linux_release(void);
static tn_str * f_android_property(tn_str * v0);
static inline int32_t f_android_heat(tn_arr * v0);
static void f_windows_memory(tn_arr * v0);
static tn_str * f_windows_version(void);
static inline int64_t f__user(tn_arr * v0, tn_str * v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5);
static inline int64_t f__user_many(tn_arr * v0, tn_str * v1, tn_arr * v2);
static void f__libraries(tn_arr * v0);
static inline int32_t f__low(int64_t v0);
static inline int32_t f__high(int64_t v0);
static inline uint8_t f__held(tn_arr * v0, int32_t v1);
static inline int32_t f__modifiers_window_win32(tn_arr * v0);
static inline float f__scale(tn_arr * v0);
static void f_measure(tn_arr * v0);
static inline int64_t f__style(tn_arr * v0);
static tn_arr * f__frame(tn_arr * v0, int64_t v1);
static inline uint8_t f_open_window_win32(tn_arr * v0, tn_arr * v1, tn_str * v2, int64_t v3, uint8_t v4);
static void f_show(tn_arr * v0, int32_t v1, int32_t v2);
static void f_close_window_win32(tn_arr * v0);
static void f_title_window_win32(tn_arr * v0, tn_str * v1);
static inline int32_t f_events_window_win32(tn_arr * v0);
static void f_wait(tn_arr * v0, int32_t v1);
static void f_gl_show_window_win32(tn_arr * v0);
static inline int64_t f_message(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, void * v5, void * v6);
static void f__mouse(tn_arr * v0, int64_t v1, int32_t v2, int32_t v3, void * v4);
static void f__raw(tn_arr * v0, int64_t v1, void * v2);
static void f__key(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, void * v4);
static void f__letter(tn_arr * v0, int32_t v1, void * v2);
static void f__least(int64_t v0, int64_t v1, int32_t v2, float v3);
static void f_fullscreen_window_win32(tn_arr * v0, uint8_t v1);
static inline uint8_t f_lock_window_win32(tn_arr * v0, uint8_t v1);
static inline uint8_t f_cursor_window_win32(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static inline int64_t f__picture(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static void f_copied(tn_arr * v0, void * v1);
static inline uint8_t f_copy_text(tn_arr * v0, tn_str * v1);
static inline uint8_t f_copy_png(tn_arr * v0, tn_arr * v1);
static inline uint8_t f__put(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3);
static inline uint8_t f_browse(tn_str * v0);
static void f_complain(tn_str * v0);
static void f_variable(tn_str * v0, void * v1);
static void f_content(void * v0);
static inline int64_t f__x(tn_arr * v0, tn_str * v1, int64_t v2, int64_t v3, int64_t v4);
static inline int64_t f__x_many(tn_arr * v0, tn_str * v1, tn_arr * v2);
static inline int64_t f__atom(tn_arr * v0, tn_str * v1);
static inline int64_t f__bit(uint8_t v0, int64_t v1);
static inline int32_t f__modifiers_window_x11(int64_t v0);
static void f__state(tn_arr * v0, uint8_t v1, tn_str * v2, tn_str * v3);
static void f_fullscreen_window_x11(tn_arr * v0, uint8_t v1);
static void f_title_window_x11(tn_arr * v0, tn_str * v1);
static void f__sizes(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_open_window_x11(tn_arr * v0, tn_arr * v1, tn_str * v2);
static void f_close_window_x11(tn_arr * v0);
static void f_events_window_x11(tn_arr * v0, void * v1, void * v2);
static void f__one(tn_arr * v0, tn_arr * v1, int64_t v2, void * v3, void * v4);
static void f__moved(tn_arr * v0, int32_t v1, int32_t v2, int64_t v3, void * v4);
static void f__to_the_middle(tn_arr * v0);
static void f__pressed(tn_arr * v0, uint8_t v1, int32_t v2, float v3, float v4, int64_t v5, void * v6);
static void f__finger(tn_arr * v0, int32_t v1, float v2, float v3, int32_t v4, void * v5);
static void f__typed(tn_arr * v0, int64_t v1, void * v2);
static inline uint8_t f_lock_window_x11(tn_arr * v0, uint8_t v1);
static inline uint8_t f_cursor_window_x11(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6);
static inline int64_t f__coloured(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static inline int64_t f__two_colours(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static inline int64_t f__egl(tn_arr * v0, tn_str * v1, tn_arr * v2);
static inline uint8_t f_gl_start(tn_arr * v0, uint8_t v1);
static void f_gl_show_window_x11(tn_arr * v0);
static void f_gl_stop(tn_arr * v0);
static void * f_null(void);
static inline uint8_t f_is_null(void * v0);
static tn_str * f_text_c(void * v0);
static void * f_alloc(int64_t v0);
static void f_free(void * v0);
static void * f_offset(void * v0, int64_t v1);
static void * f_ptr_at(void * v0, int64_t v1);
static inline int32_t f_errno_c(void);
static tn_arr * f_bytes(void * v0, int32_t v1);
static void f_write_c(void * v0, tn_arr * v1);
static void f_copy_in(tn_arr * v0, void * v1, int64_t v2);
static void f_copy_out(void * v0, tn_arr * v1, int64_t v2);
static void f_0init7(void);
static void f_0init6(void);
static void f_0init3(void);
static inline int64_t f_nemi_system_fdg_udp_open(int32_t v0, int32_t v1, uint8_t v2, uint8_t v3) {
int64_t t1 = f_udp_open(v0, v1, v2, v3);
return t1;
}
static inline uint8_t f_nemi_system_fdg_udp_send(int64_t v0, uint8_t v1, tn_arr * v2, void * v3, int32_t v4) {
uint8_t t2 = f_udp_send(v0, v1, v2, v3, v4);
return t2;
}
static inline uint8_t f_nemi_system_fdg_udp_broadcast(int64_t v0, uint8_t v1, tn_arr * v2, void * v3, int32_t v4) {
uint8_t t3 = f_udp_broadcast(v0, v1, v2, v3, v4);
return t3;
}
static inline int32_t f_nemi_system_fdg_udp_recv(int64_t v0, tn_arr * v1, void * v2, int32_t v3) {
int32_t t4 = f_udp_recv(v0, v1, v2, v3);
return t4;
}
static inline int64_t f_nemi_system_fdg_tcp_connect(tn_arr * v0) {
int64_t t5 = f_tcp_connect(v0);
return t5;
}
static inline int32_t f_nemi_system_fdg_tcp_state(int64_t v0) {
int32_t t6 = f_tcp_state(v0);
return t6;
}
static inline int32_t f_nemi_system_fdg_tcp_send(int64_t v0, void * v1, int32_t v2) {
int32_t t7 = f_tcp_send(v0, v1, v2);
return t7;
}
static inline int32_t f_nemi_system_fdg_tcp_recv(int64_t v0, void * v1, int32_t v2) {
int32_t t8 = f_tcp_recv(v0, v1, v2);
return t8;
}
static inline int64_t f_nemi_system_fdg_tcp_listen(int32_t v0, uint8_t v1) {
int64_t t9 = f_tcp_listen(v0, v1);
return t9;
}
static inline int64_t f_nemi_system_fdg_tcp_accept(int64_t v0, tn_arr * v1) {
int64_t t10 = f_tcp_accept(v0, v1);
return t10;
}
static void f_nemi_system_fdg_close(int64_t v0) {
f_close_sockets(v0);
}
static inline int32_t f_nemi_system_fdg_port(int64_t v0) {
int32_t t11 = f_local_port(v0);
return t11;
}
static inline uint8_t f_nemi_system_fdg_is_v6(int64_t v0) {
uint8_t t12 = f_is_v6(v0);
return t12;
}
static inline int32_t f_nemi_system_fdg_family(tn_arr * v0) {
int32_t t13 = f_family(v0);
return t13;
}
static inline int32_t f_nemi_system_fdg_size(tn_arr * v0) {
int32_t t14 = f_family(v0);
int32_t t15 = f_size(t14);
return t15;
}
static inline int32_t f_nemi_system_fdg_text(tn_arr * v0, tn_arr * v1) {
int32_t t16 = f_text_sockets(v0, v1);
return t16;
}
static inline int32_t f_nemi_system_fdg_resolve(tn_str * v0, int32_t v1, uint8_t v2, tn_arr * v3) {
int32_t t17 = f_resolve(v0, v1, v2, v3);
return t17;
}
static inline uint8_t f_nemi_system_fdg_ssl_available(void) {
uint8_t t18 = f_available();
return t18;
}
static inline uint8_t f_nemi_system_fdg_ssl_client(tn_arr * v0, tn_str * v1, uint8_t v2, tn_str * v3, tn_arr * v4, void * v5) {
uint8_t t19 = f_client_tls_openssl(v0, v1, v2, v3, v4, v5);
return t19;
}
static inline uint8_t f_nemi_system_fdg_ssl_server(tn_arr * v0, tn_str * v1, tn_str * v2, tn_arr * v3, tn_arr * v4, void * v5) {
uint8_t t20 = f_server(v0, v1, v2, v3, v4, v5);
return t20;
}
static void f_nemi_system_fdg_ssl_close(tn_arr * v0) {
f_close_tls_openssl(v0);
}
static void f_nemi_system_fdg_ssl_put(tn_arr * v0, void * v1, int32_t v2) {
f_put(v0, v1, v2);
}
static inline int32_t f_nemi_system_fdg_ssl_take(tn_arr * v0, void * v1, int32_t v2) {
int32_t t21 = f_take(v0, v1, v2);
return t21;
}
static inline int32_t f_nemi_system_fdg_ssl_shake(tn_arr * v0, void * v1, void * v2) {
int32_t t22 = f_shake_tls_openssl(v0, v1, v2);
return t22;
}
static inline int32_t f_nemi_system_fdg_ssl_write(tn_arr * v0, void * v1, int64_t v2, void * v3) {
int32_t t23 = f_write_tls_openssl(v0, v1, v2, v3);
return t23;
}
static inline int32_t f_nemi_system_fdg_ssl_read(tn_arr * v0, void * v1, int32_t v2, void * v3) {
int32_t t24 = f_read_tls_openssl(v0, v1, v2, v3);
return t24;
}
static inline uint8_t f_nemi_system_fdg_schannel_client(tn_arr * v0, uint8_t v1, tn_str * v2, void * v3) {
uint8_t t25 = f_client_tls_schannel(v0, v1, v2, v3);
return t25;
}
static void f_nemi_system_fdg_schannel_close(tn_arr * v0) {
f_close_tls_schannel(v0);
}
static inline int32_t f_nemi_system_fdg_schannel_shake(tn_arr * v0, tn_str * v1, tn_arr * v2, void * v3, int32_t v4, void * v5, void * v6, void * v7) {
int64_t t26 = f_at(v3);
int32_t t27 = f_shake_tls_schannel(v0, v1, v2, t26, v4, v5, v6, v7);
return t27;
}
static inline int32_t f_nemi_system_fdg_schannel_write(tn_arr * v0, void * v1, int32_t v2, void * v3, void * v4) {
int64_t t28 = f_at(v1);
int32_t t29 = f_write_tls_schannel(v0, t28, v2, v3, v4);
return t29;
}
static inline int32_t f_nemi_system_fdg_schannel_read(tn_arr * v0, tn_str * v1, void * v2, int32_t v3, void * v4, void * v5, void * v6, void * v7) {
int64_t t30 = f_at(v2);
int32_t t31 = f_read_tls_schannel(v0, v1, t30, v3, v4, v5, v6, v7);
return t31;
}
static void f_nemi_system_fdg_v4l2_list(void * v0, void * v1) {
f_list(v0, v1);
}
static inline uint8_t f_nemi_system_fdg_v4l2_start(tn_arr * v0, tn_str * v1, int32_t v2, void * v3, void * v4, void * v5) {
uint8_t t32 = f_start(v0, v1, v2, v3, v4, v5);
return t32;
}
static inline uint8_t f_nemi_system_fdg_v4l2_next(tn_arr * v0, void * v1, void * v2) {
uint8_t t33 = f_next(v0, v1, v2);
return t33;
}
static void f_nemi_system_fdg_v4l2_stop(tn_arr * v0) {
f_stop_camera_v4l2(v0);
}
static inline uint8_t f_nemi_system_fdg_x11_open(tn_arr * v0, tn_arr * v1, tn_str * v2) {
uint8_t t34 = f_open_window_x11(v0, v1, v2);
return t34;
}
static inline int32_t f_nemi_system_fdg_x11_close(tn_arr * v0) {
f_close_window_x11(v0);
return 0;
}
static inline int32_t f_nemi_system_fdg_x11_events(tn_arr * v0, void * v1, void * v2) {
f_events_window_x11(v0, v1, v2);
return 0;
}
static inline int32_t f_nemi_system_fdg_x11_title(tn_arr * v0, tn_str * v1) {
f_title_window_x11(v0, v1);
return 0;
}
static inline int32_t f_nemi_system_fdg_x11_fullscreen(tn_arr * v0, uint8_t v1) {
f_fullscreen_window_x11(v0, v1);
return 0;
}
static inline uint8_t f_nemi_system_fdg_x11_lock(tn_arr * v0, uint8_t v1) {
uint8_t t35 = f_lock_window_x11(v0, v1);
return t35;
}
static inline uint8_t f_nemi_system_fdg_x11_cursor(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6) {
uint8_t t36 = f_cursor_window_x11(v0, v1, v2, v3, v4, v5, v6);
return t36;
}
static inline uint8_t f_nemi_system_fdg_x11_gl_start(tn_arr * v0, uint8_t v1) {
uint8_t t37 = f_gl_start(v0, v1);
return t37;
}
static inline int32_t f_nemi_system_fdg_x11_gl_show(tn_arr * v0) {
f_gl_show_window_x11(v0);
return 0;
}
static inline int32_t f_nemi_system_fdg_x11_gl_stop(tn_arr * v0) {
f_gl_stop(v0);
return 0;
}
static inline int32_t f_nemi_system_fdg_window_kind(int32_t v0) {
tn_arr * v1;
char *mark = tn_mark();
tn_arr * t38 = tn_arr_new(15, 4, 16777368);
((int32_t *)t38->p)[0] = 0;
((int32_t *)t38->p)[1] = 1;
((int32_t *)t38->p)[2] = 2;
((int32_t *)t38->p)[3] = 3;
((int32_t *)t38->p)[4] = 4;
((int32_t *)t38->p)[5] = 5;
((int32_t *)t38->p)[6] = 6;
((int32_t *)t38->p)[7] = 7;
((int32_t *)t38->p)[8] = 8;
((int32_t *)t38->p)[9] = 9;
((int32_t *)t38->p)[10] = 11;
((int32_t *)t38->p)[11] = 12;
((int32_t *)t38->p)[12] = 13;
((int32_t *)t38->p)[13] = 14;
((int32_t *)t38->p)[14] = 256;
v1 = t38;
int64_t t39 = (int64_t)v0;
if (__builtin_expect((uint64_t)t39 >= (uint64_t)v1->len, 0)) tn_panic(1, 16777369, t39, v1->len);
int32_t t40 = ((int32_t *)v1->p)[t39];
int32_t t41 = t40;
tn_release(mark); return t41;
}
static inline uint8_t f_nemi_system_fdg_win32_open(tn_arr * v0, tn_arr * v1, tn_str * v2, void * v3, uint8_t v4) {
int64_t t42 = f_at(v3);
uint8_t t43 = f_open_window_win32(v0, v1, v2, t42, v4);
return t43;
}
static inline int32_t f_nemi_system_fdg_win32_events(tn_arr * v0) {
int32_t t44 = f_events_window_win32(v0);
return t44;
}
static inline int64_t f_nemi_system_fdg_win32_message(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, void * v5, void * v6) {
int64_t t45 = f_message(v0, v1, v2, v3, v4, v5, v6);
return t45;
}
static inline uint8_t f_nemi_system_fdg_win32_lock(tn_arr * v0, uint8_t v1) {
uint8_t t46 = f_lock_window_win32(v0, v1);
return t46;
}
static inline uint8_t f_nemi_system_fdg_win32_cursor(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
uint8_t t47 = f_cursor_window_win32(v0, v1, v2, v3, v4, v5);
return t47;
}
static inline uint8_t f_nemi_system_fdg_win32_copy_text(tn_arr * v0, tn_str * v1) {
uint8_t t48 = f_copy_text(v0, v1);
return t48;
}
static inline uint8_t f_nemi_system_fdg_win32_copy_png(tn_arr * v0, tn_arr * v1) {
uint8_t t49 = f_copy_png(v0, v1);
return t49;
}
static inline uint8_t f_nemi_system_fdg_win32_browse(tn_str * v0) {
uint8_t t50 = f_browse(v0);
return t50;
}
static inline int32_t f_nemi_system_fdg_win32_show(tn_arr * v0, int32_t v1, int32_t v2) {
f_show(v0, v1, v2);
return 0;
}
static inline int32_t f_nemi_system_fdg_win32_close(tn_arr * v0) {
f_close_window_win32(v0);
return 0;
}
static inline int32_t f_nemi_system_fdg_win32_title(tn_arr * v0, tn_str * v1) {
f_title_window_win32(v0, v1);
return 0;
}
static inline int32_t f_nemi_system_fdg_win32_wait(tn_arr * v0, int32_t v1) {
f_wait(v0, v1);
return 0;
}
static inline int32_t f_nemi_system_fdg_win32_gl_show(tn_arr * v0) {
f_gl_show_window_win32(v0);
return 0;
}
static inline int32_t f_nemi_system_fdg_win32_measure(tn_arr * v0) {
f_measure(v0);
return 0;
}
static inline int32_t f_nemi_system_fdg_win32_fullscreen(tn_arr * v0, uint8_t v1) {
f_fullscreen_window_win32(v0, v1);
return 0;
}
static inline int32_t f_nemi_system_fdg_win32_copied(tn_arr * v0, void * v1) {
f_copied(v0, v1);
return 0;
}
static inline int32_t f_nemi_system_fdg_win32_complain(tn_str * v0) {
f_complain(v0);
return 0;
}
static inline int32_t f_nemi_system_fdg_win32_variable(tn_str * v0, void * v1) {
f_variable(v0, v1);
return 0;
}
static inline int32_t f_nemi_system_fdg_win32_content(void * v0) {
f_content(v0);
return 0;
}
static inline int32_t f_nemi_system_fdg_pads_find(tn_arr * v0, int64_t v1, void * v2) {
f_linux_find(v0, v1, v2);
return 0;
}
static inline uint8_t f_nemi_system_fdg_pads_read(tn_arr * v0, int32_t v1, tn_arr * v2, tn_arr * v3) {
uint8_t t51 = f_linux_read(v0, v1, v2, v3);
return t51;
}
static inline uint8_t f_nemi_system_fdg_pads_motors(tn_arr * v0, int32_t v1, uint8_t v2) {
uint8_t t52 = f_linux_motors(v0, v1, v2);
return t52;
}
static inline int32_t f_nemi_system_fdg_pads_shake(tn_arr * v0, int32_t v1, float v2, float v3) {
f_linux_shake(v0, v1, v2, v3);
return 0;
}
static inline uint8_t f_nemi_system_fdg_xinput_read(tn_arr * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4) {
uint8_t t53 = f_windows_read(v0, v1, v2, v3, v4);
return t53;
}
static inline uint8_t f_nemi_system_fdg_xinput_motors(tn_arr * v0) {
uint8_t t54 = f_windows_motors(v0);
return t54;
}
static inline int32_t f_nemi_system_fdg_xinput_shake(tn_arr * v0, int32_t v1, float v2, float v3) {
f_windows_shake(v0, v1, v2, v3);
return 0;
}
static inline int32_t f_nemi_system_fdg_memory(uint8_t v0, tn_arr * v1) {
if (v0) {
f_windows_memory(v1);
} else {
f_linux_memory(v1);
}
return 0;
}
static inline int32_t f_nemi_system_fdg_linux_release(void * v0) {
tn_str * t55 = f_linux_release();
((void (*)(void *, tn_str *))*(void **)v0)(v0, t55);
return 0;
}
static inline int32_t f_nemi_system_fdg_windows_version(void * v0) {
tn_str * t56 = f_windows_version();
((void (*)(void *, tn_str *))*(void **)v0)(v0, t56);
return 0;
}
static inline int32_t f_nemi_system_fdg_android_property(tn_str * v0, void * v1) {
tn_str * t57 = f_android_property(v0);
((void (*)(void *, tn_str *))*(void **)v1)(v1, t57);
return 0;
}
static inline int32_t f_nemi_system_fdg_android_heat(tn_arr * v0) {
int32_t t58 = f_android_heat(v0);
return t58;
}
static inline uint8_t f_nemi_system_fdg_speech_there(tn_str * v0) {
uint8_t t59 = f_there(v0);
return t59;
}
static inline uint8_t f_nemi_system_fdg_speech_say(tn_arr * v0, tn_str * v1, tn_str * v2, uint8_t v3) {
uint8_t t60 = f_say(v0, v1, v2, v3);
return t60;
}
static inline int32_t f_nemi_system_fdg_speech_stop(tn_arr * v0) {
f_stop_speech_linux(v0);
return 0;
}
static tn_str * f__name_camera_v4l2(int32_t v0) {
tn_str * t61;
uint8_t t62 = (v0 == 842094158);
switch (t62) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s63 = { 4, { 110,118,49,50,0 } };
t61 = ((tn_str *)&s63);
break;
}
default: {
tn_str * t64;
uint8_t t65 = (v0 == 1448695129);
switch (t65) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s66 = { 4, { 121,117,121,118,0 } };
t64 = ((tn_str *)&s66);
break;
}
default: {
tn_str * t67;
uint8_t t68 = (v0 == 1196444237);
switch (t68) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s69 = { 5, { 109,106,112,101,103,0 } };
t67 = ((tn_str *)&s69);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s70 = { 0, { 0 } };
t67 = ((tn_str *)&s70);
break;
}
}
t64 = t67;
break;
}
}
t61 = t64;
break;
}
}
return t61;
}
static inline uint8_t f__ask(int32_t v0, int64_t v1, tn_arr * v2) {
char *mark = tn_mark();
char *m71 = tn_mark();
for (;;) { tn_release(m71);
static const struct { int32_t len; char d[6]; } s72 = { 5, { 105,111,99,116,108,0 } };
int64_t t73 = f_at_ints(v2);
int64_t t74 = f_system(((tn_str *)&s72), ((int64_t)v0), v1, t73);
int32_t t75 = f_small(t74);
if (!(t75 < 0)) break;
int32_t t77 = f_errno_native();
if ((t77 != 4)) {
uint8_t t78 = 0;
tn_release(mark); return t78;
}
}
tn_release(m71);

uint8_t t79 = 1;
tn_release(mark); return t79;
}
static tn_str * f__error(void) {
static const struct { int32_t len; char d[9]; } s80 = { 8, { 115,116,114,101,114,114,111,114,0 } };
int32_t t81 = f_errno_native();
int64_t t82 = f_system(((tn_str *)&s80), ((int64_t)t81), INT64_C(0), INT64_C(0));
tn_str * t83 = f_from_text(t82, 256);
return t83;
}
static inline int32_t f__open_camera_v4l2(tn_str * v0) {
tn_arr * v1;
tn_arr * t84 = f_text_native(v0);
v1 = t84;
static const struct { int32_t len; char d[5]; } s85 = { 4, { 111,112,101,110,0 } };
int64_t t86 = f_at_bytes(v1);
int64_t t87 = f_system(((tn_str *)&s85), t86, INT64_C(526338), INT64_C(0));
int32_t t88 = f_small(t87);
return t88;
}
static void f__close(int32_t v0) {
char *mark = tn_mark();
static const struct { int32_t len; char d[6]; } s89 = { 5, { 99,108,111,115,101,0 } };
int64_t t90 = f_system(((tn_str *)&s89), ((int64_t)v0), INT64_C(0), INT64_C(0));
tn_release(mark);
}
static tn_str * f__card(int32_t v0) {
tn_arr * v1;
int32_t v2;
tn_str * v3;
tn_arr * t91 = tn_arr_fill(26, &(int32_t){ 0 }, 4, 33554500);
v1 = t91;
uint8_t t92 = f__ask(v0, INT64_C(2154321408), v1);
if ((!t92)) {
static const struct { int32_t len; char d[1]; } s93 = { 0, { 0 } };
return ((tn_str *)&s93);
}
int32_t t94;
int64_t t95 = (int64_t)21;
if (__builtin_expect((uint64_t)t95 >= (uint64_t)v1->len, 0)) tn_panic(1, 33554502, t95, v1->len);
int32_t t96 = ((int32_t *)v1->p)[t95];
uint8_t t97 = (t96 < 0);
switch (t97) {
case INT64_C(1):
{
int64_t t98 = (int64_t)22;
if (__builtin_expect((uint64_t)t98 >= (uint64_t)v1->len, 0)) tn_panic(1, 33554502, t98, v1->len);
int32_t t99 = ((int32_t *)v1->p)[t98];
t94 = t99;
break;
}
default: {
int64_t t100 = (int64_t)21;
if (__builtin_expect((uint64_t)t100 >= (uint64_t)v1->len, 0)) tn_panic(1, 33554502, t100, v1->len);
int32_t t101 = ((int32_t *)v1->p)[t100];
t94 = t101;
break;
}
}
v2 = t94;
uint8_t t102 = ((v2 & 1) == 0);
if (!t102) {
t102 = ((v2 & 67108864) == 0);
}
if (t102) {
static const struct { int32_t len; char d[1]; } s103 = { 0, { 0 } };
return ((tn_str *)&s103);
}
int64_t t104 = f_at_ints(v1);
tn_str * t105 = f_from_text((t104 + INT64_C(16)), 32);
v3 = t105;
tn_str * t106;
static const struct { int32_t len; char d[1]; } s107 = { 0, { 0 } };
uint8_t t108 = ((uint8_t)tn_streq(v3, ((tn_str *)&s107)));
switch (t108) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s109 = { 6, { 99,97,109,101,114,97,0 } };
t106 = ((tn_str *)&s109);
break;
}
default: {
t106 = v3;
break;
}
}
return t106;
}
static void f__modes(int32_t v0, void * v1) {
int32_t v2;
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_arr * v6;
v2 = 0;
for (;;) { 
if (!1) break;
tn_arr * t111 = tn_arr_fill(16, &(int32_t){ 0 }, 4, 33554511);
v3 = t111;
int64_t t112 = (int64_t)0;
if (__builtin_expect((uint64_t)t112 >= (uint64_t)v3->len, 0)) tn_panic(1, 33554512, t112, v3->len);
((int32_t *)v3->p)[t112] = v2;
int64_t t113 = (int64_t)1;
if (__builtin_expect((uint64_t)t113 >= (uint64_t)v3->len, 0)) tn_panic(1, 33554513, t113, v3->len);
((int32_t *)v3->p)[t113] = 1;
uint8_t t114 = f__ask(v0, INT64_C(3225441794), v3);
if ((!t114)) {
break;
}
int32_t t115; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t115), 0)) tn_panic(217, 33554515, 0, 0);
v2 = t115;
int64_t t116 = (int64_t)11;
if (__builtin_expect((uint64_t)t116 >= (uint64_t)v3->len, 0)) tn_panic(1, 33554516, t116, v3->len);
int32_t t117 = ((int32_t *)v3->p)[t116];
v4 = t117;
tn_str * t118 = f__name_camera_v4l2(v4);
static const struct { int32_t len; char d[1]; } s119 = { 0, { 0 } };
if (((uint8_t)tn_streq(t118, ((tn_str *)&s119)))) {
continue;
}
v5 = 0;
for (;;) { 
if (!1) break;
tn_arr * t121 = tn_arr_fill(11, &(int32_t){ 0 }, 4, 33554520);
v6 = t121;
int64_t t122 = (int64_t)0;
if (__builtin_expect((uint64_t)t122 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554521, t122, v6->len);
((int32_t *)v6->p)[t122] = v5;
int64_t t123 = (int64_t)1;
if (__builtin_expect((uint64_t)t123 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554522, t123, v6->len);
((int32_t *)v6->p)[t123] = v4;
uint8_t t124 = f__ask(v0, INT64_C(3224131146), v6);
if ((!t124)) {
break;
}
int32_t t125; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t125), 0)) tn_panic(217, 33554524, 0, 0);
v5 = t125;
int64_t t126 = (int64_t)2;
if (__builtin_expect((uint64_t)t126 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554525, t126, v6->len);
int32_t t127 = ((int32_t *)v6->p)[t126];
if ((t127 != 1)) {
int64_t t128 = (int64_t)4;
if (__builtin_expect((uint64_t)t128 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554526, t128, v6->len);
int32_t t129 = ((int32_t *)v6->p)[t128];
int64_t t130 = (int64_t)7;
if (__builtin_expect((uint64_t)t130 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554526, t130, v6->len);
int32_t t131 = ((int32_t *)v6->p)[t130];
tn_str * t132 = f__name_camera_v4l2(v4);
((void (*)(void *, int32_t, int32_t, int32_t, tn_str *))*(void **)v1)(v1, t129, t131, 0, t132);
break;
}
int64_t t133 = (int64_t)3;
if (__builtin_expect((uint64_t)t133 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554529, t133, v6->len);
int32_t t134 = ((int32_t *)v6->p)[t133];
int64_t t135 = (int64_t)4;
if (__builtin_expect((uint64_t)t135 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554529, t135, v6->len);
int32_t t136 = ((int32_t *)v6->p)[t135];
int64_t t137 = (int64_t)3;
if (__builtin_expect((uint64_t)t137 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554529, t137, v6->len);
int32_t t138 = ((int32_t *)v6->p)[t137];
int64_t t139 = (int64_t)4;
if (__builtin_expect((uint64_t)t139 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554529, t139, v6->len);
int32_t t140 = ((int32_t *)v6->p)[t139];
int32_t t141 = f__rate(v0, v4, t138, t140);
tn_str * t142 = f__name_camera_v4l2(v4);
((void (*)(void *, int32_t, int32_t, int32_t, tn_str *))*(void **)v1)(v1, t134, t136, t141, t142);
}


}


}
static inline int32_t f__rate(int32_t v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t v5;
tn_arr * v6;
char *mark = tn_mark();
v4 = 0;
v5 = 0;
char *m143 = tn_mark();
for (;;) { tn_release(m143);
if (!1) break;
tn_arr * t145 = tn_arr_fill(13, &(int32_t){ 0 }, 4, 33554539);
v6 = t145;
int64_t t146 = (int64_t)0;
if (__builtin_expect((uint64_t)t146 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554540, t146, v6->len);
((int32_t *)v6->p)[t146] = v5;
int64_t t147 = (int64_t)1;
if (__builtin_expect((uint64_t)t147 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554541, t147, v6->len);
((int32_t *)v6->p)[t147] = v1;
int64_t t148 = (int64_t)2;
if (__builtin_expect((uint64_t)t148 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554542, t148, v6->len);
((int32_t *)v6->p)[t148] = v2;
int64_t t149 = (int64_t)3;
if (__builtin_expect((uint64_t)t149 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554543, t149, v6->len);
((int32_t *)v6->p)[t149] = v3;
uint8_t t150 = f__ask(v0, INT64_C(3224655435), v6);
if ((!t150)) {
break;
}
int32_t t151; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t151), 0)) tn_panic(217, 33554545, 0, 0);
v5 = t151;
int64_t t152 = (int64_t)4;
if (__builtin_expect((uint64_t)t152 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554546, t152, v6->len);
int32_t t153 = ((int32_t *)v6->p)[t152];
uint8_t t154 = (t153 == 1);
if (t154) {
int64_t t155 = (int64_t)5;
if (__builtin_expect((uint64_t)t155 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554546, t155, v6->len);
int32_t t156 = ((int32_t *)v6->p)[t155];
t154 = (t156 != 0);
}
uint8_t t157 = t154;
if (t157) {
int64_t t158 = (int64_t)6;
if (__builtin_expect((uint64_t)t158 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554546, t158, v6->len);
int32_t t159 = ((int32_t *)v6->p)[t158];
int64_t t160 = (int64_t)5;
if (__builtin_expect((uint64_t)t160 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554546, t160, v6->len);
int32_t t161 = ((int32_t *)v6->p)[t160];
if (__builtin_expect(t161 == 0, 0)) tn_panic(2, 33554546, 0, 0);
if (__builtin_expect(t161 == -1 && t159 == INT32_MIN, 0)) tn_panic(3, 33554546, 0, 0);
t157 = ((t159 / t161) > v4);
}
if (t157) {
int64_t t162 = (int64_t)6;
if (__builtin_expect((uint64_t)t162 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554546, t162, v6->len);
int32_t t163 = ((int32_t *)v6->p)[t162];
int64_t t164 = (int64_t)5;
if (__builtin_expect((uint64_t)t164 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554546, t164, v6->len);
int32_t t165 = ((int32_t *)v6->p)[t164];
if (__builtin_expect(t165 == 0, 0)) tn_panic(2, 33554546, 0, 0);
if (__builtin_expect(t165 == -1 && t163 == INT32_MIN, 0)) tn_panic(3, 33554546, 0, 0);
v4 = (t163 / t165);
}
}
tn_release(m143);

int32_t t166 = v4;
tn_release(mark); return t166;
}
static void f_list(void * v0, void * v1) {
int32_t v2;
tn_str * v3;
int32_t v4;
tn_str * v5;
{
for (v2 = 0; v2 < 64; v2++) { 
static const struct { int32_t len; char d[11]; } s168 = { 10, { 47,100,101,118,47,118,105,100,101,111,0 } };
_Alignas(8) char b169[72];
tn_str * t170 = tn_str_int_at(b169, v2);
tn_str * t171 = tn_concat(((tn_str *)&s168), t170);
v3 = t171;
int32_t t172 = f__open_camera_v4l2(v3);
v4 = t172;
if ((v4 < 0)) {
continue;
}
tn_str * t173 = f__card(v4);
v5 = t173;
static const struct { int32_t len; char d[1]; } s174 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v5, ((tn_str *)&s174)))) {
((void (*)(void *, tn_str *, tn_str *))*(void **)v0)(v0, v3, v5);
f__modes(v4, v1);
}
f__close(v4);
}

}

}
static inline uint8_t f_start(tn_arr * v0, tn_str * v1, int32_t v2, void * v3, void * v4, void * v5) {
int32_t v6;
int32_t v7;
int32_t v8;
tn_arr * v9;
tn_arr * v10;
int32_t t175 = f__open_camera_v4l2(v1);
v6 = t175;
if ((v6 < 0)) {
tn_str * t176 = f__error();
uint8_t t177 = f__fail_camera_v4l2(v5, v1, t176);
return t177;
}
int64_t t178 = (int64_t)0;
if (__builtin_expect((uint64_t)t178 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554571, t178, v0->len);
((int64_t *)v0->p)[t178] = (((int64_t)v6) + INT64_C(1));
tn_str * t179 = f__card(v6);
static const struct { int32_t len; char d[1]; } s180 = { 0, { 0 } };
if (((uint8_t)tn_streq(t179, ((tn_str *)&s180)))) {
static const struct { int32_t len; char d[27]; } s181 = { 26, { 110,111,116,32,97,32,118,105,100,101,111,32,99,97,112,116,117,114,101,32,100,101,118,105,99,101,0 } };
uint8_t t182 = f__fail_camera_v4l2(v5, v1, ((tn_str *)&s181));
return t182;
}
f__modes(v6, v3);
int32_t t183 = ((int32_t (*)(void *, int32_t))*(void **)v4)(v4, 0);
v7 = t183;
if ((v7 <= 0)) {
static const struct { int32_t len; char d[34]; } s184 = { 33, { 110,111,32,78,86,49,50,44,32,89,85,89,86,32,111,114,32,77,111,116,105,111,110,45,74,80,69,71,32,109,111,100,101,0 } };
uint8_t t185 = f__fail_camera_v4l2(v5, v1, ((tn_str *)&s184));
return t185;
}
int32_t t186 = ((int32_t (*)(void *, int32_t))*(void **)v4)(v4, 2);
v8 = t186;
tn_arr * t187 = tn_arr_fill(52, &(int32_t){ 0 }, 4, 33554577);
v9 = t187;
int64_t t188 = (int64_t)0;
if (__builtin_expect((uint64_t)t188 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554578, t188, v9->len);
((int32_t *)v9->p)[t188] = 1;
int64_t t189 = (int64_t)2;
if (__builtin_expect((uint64_t)t189 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554579, t189, v9->len);
((int32_t *)v9->p)[t189] = v7;
int64_t t190 = (int64_t)3;
int32_t t191 = ((int32_t (*)(void *, int32_t))*(void **)v4)(v4, 1);
if (__builtin_expect((uint64_t)t190 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554580, t190, v9->len);
((int32_t *)v9->p)[t190] = t191;
int64_t t192 = (int64_t)4;
int32_t t193;
uint8_t t194 = (v8 == 0);
switch (t194) {
case INT64_C(1):
{
t193 = 842094158;
break;
}
default: {
int32_t t195;
uint8_t t196 = (v8 == 1);
switch (t196) {
case INT64_C(1):
{
t195 = 1448695129;
break;
}
default: {
t195 = 1196444237;
break;
}
}
t193 = t195;
break;
}
}
if (__builtin_expect((uint64_t)t192 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554581, t192, v9->len);
((int32_t *)v9->p)[t192] = t193;
int64_t t197 = (int64_t)5;
if (__builtin_expect((uint64_t)t197 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554582, t197, v9->len);
((int32_t *)v9->p)[t197] = 1;
uint8_t t198 = f__ask(v6, INT64_C(3234878981), v9);
if ((!t198)) {
static const struct { int32_t len; char d[15]; } s199 = { 14, { 86,73,68,73,79,67,95,83,95,70,77,84,58,32,0 } };
tn_str * t200 = f__error();
tn_str * t201 = tn_concat(((tn_str *)&s199), t200);
uint8_t t202 = f__fail_camera_v4l2(v5, v1, t201);
return t202;
}
int64_t t203 = (int64_t)1;
int64_t t204 = (int64_t)4;
if (__builtin_expect((uint64_t)t204 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554584, t204, v9->len);
int32_t t205 = ((int32_t *)v9->p)[t204];
if (__builtin_expect((uint64_t)t203 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554584, t203, v0->len);
((int64_t *)v0->p)[t203] = ((int64_t)t205);
int64_t t206 = (int64_t)3;
int64_t t207 = (int64_t)2;
if (__builtin_expect((uint64_t)t207 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554585, t207, v9->len);
int32_t t208 = ((int32_t *)v9->p)[t207];
if (__builtin_expect((uint64_t)t206 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554585, t206, v0->len);
((int64_t *)v0->p)[t206] = ((int64_t)t208);
int64_t t209 = (int64_t)4;
int64_t t210 = (int64_t)3;
if (__builtin_expect((uint64_t)t210 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554586, t210, v9->len);
int32_t t211 = ((int32_t *)v9->p)[t210];
if (__builtin_expect((uint64_t)t209 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554586, t209, v0->len);
((int64_t *)v0->p)[t209] = ((int64_t)t211);
int64_t t212 = (int64_t)2;
int64_t t213;
int64_t t214 = (int64_t)6;
if (__builtin_expect((uint64_t)t214 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554587, t214, v9->len);
int32_t t215 = ((int32_t *)v9->p)[t214];
uint8_t t216 = (t215 != 0);
switch (t216) {
case INT64_C(1):
{
int64_t t217 = (int64_t)6;
if (__builtin_expect((uint64_t)t217 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554587, t217, v9->len);
int32_t t218 = ((int32_t *)v9->p)[t217];
t213 = ((int64_t)t218);
break;
}
default: {
int64_t t219 = (int64_t)2;
if (__builtin_expect((uint64_t)t219 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554587, t219, v9->len);
int32_t t220 = ((int32_t *)v9->p)[t219];
int64_t t221;
int64_t t222 = (int64_t)4;
if (__builtin_expect((uint64_t)t222 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554587, t222, v9->len);
int32_t t223 = ((int32_t *)v9->p)[t222];
uint8_t t224 = (t223 == 1448695129);
switch (t224) {
case INT64_C(1):
{
t221 = INT64_C(2);
break;
}
default: {
t221 = INT64_C(1);
break;
}
}
t213 = (((int64_t)t220) * t221);
break;
}
}
if (__builtin_expect((uint64_t)t212 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554587, t212, v0->len);
((int64_t *)v0->p)[t212] = t213;
int64_t t225 = (int64_t)6;
int64_t t226;
int64_t t227 = (int64_t)12;
if (__builtin_expect((uint64_t)t227 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554588, t227, v9->len);
int32_t t228 = ((int32_t *)v9->p)[t227];
uint8_t t229 = (t228 == 1);
switch (t229) {
case INT64_C(1):
{
t226 = INT64_C(1);
break;
}
default: {
t226 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t225 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554588, t225, v0->len);
((int64_t *)v0->p)[t225] = t226;
int64_t t230 = (int64_t)4;
if (__builtin_expect((uint64_t)t230 >= (uint64_t)v9->len, 0)) tn_panic(1, 33554589, t230, v9->len);
int32_t t231 = ((int32_t *)v9->p)[t230];
tn_str * t232 = f__name_camera_v4l2(t231);
static const struct { int32_t len; char d[1]; } s233 = { 0, { 0 } };
if (((uint8_t)tn_streq(t232, ((tn_str *)&s233)))) {
static const struct { int32_t len; char d[47]; } s234 = { 46, { 100,114,105,118,101,114,32,115,119,105,116,99,104,101,100,32,116,111,32,97,110,32,117,110,115,117,112,112,111,114,116,101,100,32,112,105,120,101,108,32,102,111,114,109,97,116,0 } };
uint8_t t235 = f__fail_camera_v4l2(v5, v1, ((tn_str *)&s234));
return t235;
}
if ((v2 > 0)) {
tn_arr * t236 = tn_arr_fill(51, &(int32_t){ 0 }, 4, 33554591);
v10 = t236;
int64_t t237 = (int64_t)0;
if (__builtin_expect((uint64_t)t237 >= (uint64_t)v10->len, 0)) tn_panic(1, 33554592, t237, v10->len);
((int32_t *)v10->p)[t237] = 1;
int64_t t238 = (int64_t)3;
if (__builtin_expect((uint64_t)t238 >= (uint64_t)v10->len, 0)) tn_panic(1, 33554593, t238, v10->len);
((int32_t *)v10->p)[t238] = 1;
int64_t t239 = (int64_t)4;
if (__builtin_expect((uint64_t)t239 >= (uint64_t)v10->len, 0)) tn_panic(1, 33554594, t239, v10->len);
((int32_t *)v10->p)[t239] = v2;
uint8_t t240 = f__ask(v6, INT64_C(3234616854), v10);
uint8_t t241 = t240;
if (t241) {
int64_t t242 = (int64_t)3;
if (__builtin_expect((uint64_t)t242 >= (uint64_t)v10->len, 0)) tn_panic(1, 33554595, t242, v10->len);
int32_t t243 = ((int32_t *)v10->p)[t242];
t241 = (t243 != 0);
}
if (t241) {
int64_t t244 = (int64_t)5;
int64_t t245 = (int64_t)4;
if (__builtin_expect((uint64_t)t245 >= (uint64_t)v10->len, 0)) tn_panic(1, 33554595, t245, v10->len);
int32_t t246 = ((int32_t *)v10->p)[t245];
int64_t t247 = (int64_t)3;
if (__builtin_expect((uint64_t)t247 >= (uint64_t)v10->len, 0)) tn_panic(1, 33554595, t247, v10->len);
int32_t t248 = ((int32_t *)v10->p)[t247];
int64_t t249 = ((int64_t)t246);
int64_t t250 = ((int64_t)t248);
if (__builtin_expect(t250 == 0, 0)) tn_panic(2, 33554595, 0, 0);
if (__builtin_expect((uint64_t)t244 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554595, t244, v0->len);
((int64_t *)v0->p)[t244] = (t249 / t250);
}
}
uint8_t t251 = f__share(v0, v6, v1, v5);
return t251;
}
static inline uint8_t f__share(tn_arr * v0, int32_t v1, tn_str * v2, void * v3) {
tn_arr * v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
int64_t v8;
tn_arr * v9;
tn_arr * t252 = tn_arr_new(5, 4, 33554602);
((int32_t *)t252->p)[0] = 4;
((int32_t *)t252->p)[1] = 1;
((int32_t *)t252->p)[2] = 1;
((int32_t *)t252->p)[3] = 0;
((int32_t *)t252->p)[4] = 0;
v4 = t252;
uint8_t t253 = f__ask(v1, INT64_C(3222558216), v4);
uint8_t t254 = (!t253);
if (!t254) {
int64_t t255 = (int64_t)0;
if (__builtin_expect((uint64_t)t255 >= (uint64_t)v4->len, 0)) tn_panic(1, 33554603, t255, v4->len);
int32_t t256 = ((int32_t *)v4->p)[t255];
t254 = (t256 < 2);
}
if (t254) {
static const struct { int32_t len; char d[32]; } s257 = { 31, { 99,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,99,97,112,116,117,114,101,32,98,117,102,102,101,114,115,0 } };
uint8_t t258 = f__fail_camera_v4l2(v3, v2, ((tn_str *)&s257));
return t258;
}
int32_t t259;
int64_t t260 = (int64_t)0;
if (__builtin_expect((uint64_t)t260 >= (uint64_t)v4->len, 0)) tn_panic(1, 33554604, t260, v4->len);
int32_t t261 = ((int32_t *)v4->p)[t260];
uint8_t t262 = (t261 < 32);
switch (t262) {
case INT64_C(1):
{
int64_t t263 = (int64_t)0;
if (__builtin_expect((uint64_t)t263 >= (uint64_t)v4->len, 0)) tn_panic(1, 33554604, t263, v4->len);
int32_t t264 = ((int32_t *)v4->p)[t263];
t259 = t264;
break;
}
default: {
t259 = 32;
break;
}
}
int32_t t265 = t259;
{
for (v5 = 0; v5 < t265; v5++) { 
tn_arr * t267 = f__buffer(v5);
v6 = t267;
uint8_t t268 = f__ask(v1, INT64_C(3227014665), v6);
if ((!t268)) {
static const struct { int32_t len; char d[16]; } s269 = { 15, { 86,73,68,73,79,67,95,81,85,69,82,89,66,85,70,0 } };
uint8_t t270 = f__fail_camera_v4l2(v3, v2, ((tn_str *)&s269));
return t270;
}
int64_t t271 = (int64_t)18;
if (__builtin_expect((uint64_t)t271 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554607, t271, v6->len);
int32_t t272 = ((int32_t *)v6->p)[t271];
v7 = t272;
static const struct { int32_t len; char d[5]; } s273 = { 4, { 109,109,97,112,0 } };
int64_t t274 = (int64_t)16;
if (__builtin_expect((uint64_t)t274 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554608, t274, v6->len);
int32_t t275 = ((int32_t *)v6->p)[t274];
tn_arr * t276 = tn_arr_new(6, 8, 33554608);
((int64_t *)t276->p)[0] = INT64_C(0);
((int64_t *)t276->p)[1] = ((int64_t)v7);
((int64_t *)t276->p)[2] = INT64_C(3);
((int64_t *)t276->p)[3] = INT64_C(1);
((int64_t *)t276->p)[4] = ((int64_t)v1);
((int64_t *)t276->p)[5] = ((int64_t)t275);
int64_t t277 = f_system_many(((tn_str *)&s273), t276);
v8 = t277;
if ((v8 == INT64_C(-1))) {
static const struct { int32_t len; char d[5]; } s278 = { 4, { 109,109,97,112,0 } };
uint8_t t279 = f__fail_camera_v4l2(v3, v2, ((tn_str *)&s278));
return t279;
}
int32_t t280; if (__builtin_expect(__builtin_mul_overflow(v5, 2, &t280), 0)) tn_panic(217, 33554610, 0, 0);
int32_t t281; if (__builtin_expect(__builtin_add_overflow((7 + 1), t280, &t281), 0)) tn_panic(217, 33554610, 0, 0);
int64_t t282 = (int64_t)t281;
if (__builtin_expect((uint64_t)t282 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554610, t282, v0->len);
((int64_t *)v0->p)[t282] = v8;
int32_t t283; if (__builtin_expect(__builtin_mul_overflow(v5, 2, &t283), 0)) tn_panic(217, 33554611, 0, 0);
int32_t t284; if (__builtin_expect(__builtin_add_overflow((7 + 2), t283, &t284), 0)) tn_panic(217, 33554611, 0, 0);
int64_t t285 = (int64_t)t284;
if (__builtin_expect((uint64_t)t285 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554611, t285, v0->len);
((int64_t *)v0->p)[t285] = ((int64_t)v7);
int64_t t286 = (int64_t)7;
if (__builtin_expect((uint64_t)t286 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554612, t286, v0->len);
((int64_t *)v0->p)[t286] = (((int64_t)v5) + INT64_C(1));
uint8_t t287 = f__ask(v1, INT64_C(3227014671), v6);
if ((!t287)) {
static const struct { int32_t len; char d[12]; } s288 = { 11, { 86,73,68,73,79,67,95,81,66,85,70,0 } };
uint8_t t289 = f__fail_camera_v4l2(v3, v2, ((tn_str *)&s288));
return t289;
}
}

}

tn_arr * t290 = tn_arr_new(1, 4, 33554615);
((int32_t *)t290->p)[0] = 1;
v9 = t290;
uint8_t t291 = f__ask(v1, INT64_C(1074026002), v9);
uint8_t t292 = t291;
if (!t292) {
static const struct { int32_t len; char d[18]; } s293 = { 17, { 86,73,68,73,79,67,95,83,84,82,69,65,77,79,78,58,32,0 } };
tn_str * t294 = f__error();
tn_str * t295 = tn_concat(((tn_str *)&s293), t294);
uint8_t t296 = f__fail_camera_v4l2(v3, v2, t295);
t292 = t296;
}
return t292;
}
static tn_arr * f__buffer(int32_t v0) {
tn_arr * v1;
tn_arr * t297 = tn_arr_fill(22, &(int32_t){ 0 }, 4, 33554620);
v1 = t297;
int64_t t298 = (int64_t)0;
if (__builtin_expect((uint64_t)t298 >= (uint64_t)v1->len, 0)) tn_panic(1, 33554621, t298, v1->len);
((int32_t *)v1->p)[t298] = v0;
int64_t t299 = (int64_t)1;
if (__builtin_expect((uint64_t)t299 >= (uint64_t)v1->len, 0)) tn_panic(1, 33554622, t299, v1->len);
((int32_t *)v1->p)[t299] = 1;
int64_t t300 = (int64_t)15;
if (__builtin_expect((uint64_t)t300 >= (uint64_t)v1->len, 0)) tn_panic(1, 33554623, t300, v1->len);
((int32_t *)v1->p)[t300] = 1;
return v1;
}
static inline uint8_t f__fail_camera_v4l2(void * v0, tn_str * v1, tn_str * v2) {
tn_str * t301;
static const struct { int32_t len; char d[1]; } s302 = { 0, { 0 } };
uint8_t t303 = ((uint8_t)tn_streq(v1, ((tn_str *)&s302)));
switch (t303) {
case INT64_C(1):
{
t301 = v2;
break;
}
default: {
static const struct { int32_t len; char d[3]; } s304 = { 2, { 58,32,0 } };
tn_str * t305 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s304), v2 }, 3);
t301 = t305;
break;
}
}
((void (*)(void *, tn_str *))*(void **)v0)(v0, t301);
return 0;
}
static inline uint8_t f_next(tn_arr * v0, void * v1, void * v2) {
int32_t v3;
tn_arr * v4;
int32_t v5;
tn_arr * v6;
int64_t v7;
int64_t t306 = (int64_t)0;
if (__builtin_expect((uint64_t)t306 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554634, t306, v0->len);
int64_t t307 = ((int64_t *)v0->p)[t306];
if (__builtin_expect((int32_t)t307 != t307, 0)) tn_panic(17, 33554634, t307, 4);
int32_t t308; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t307), 1, &t308), 0)) tn_panic(217, 33554634, 0, 0);
v3 = t308;
tn_arr * t309 = tn_arr_new(2, 4, 33554635);
((int32_t *)t309->p)[0] = v3;
((int32_t *)t309->p)[1] = 1;
v4 = t309;
static const struct { int32_t len; char d[5]; } s310 = { 4, { 112,111,108,108,0 } };
int64_t t311 = f_at_ints(v4);
int64_t t312 = f_system(((tn_str *)&s310), t311, INT64_C(1), INT64_C(100));
int32_t t313 = f_small(t312);
v5 = t313;
uint8_t t314 = (v5 < 0);
if (t314) {
int32_t t315 = f_errno_native();
t314 = (t315 != 4);
}
if (t314) {
static const struct { int32_t len; char d[1]; } s316 = { 0, { 0 } };
static const struct { int32_t len; char d[7]; } s317 = { 6, { 112,111,108,108,58,32,0 } };
tn_str * t318 = f__error();
tn_str * t319 = tn_concat(((tn_str *)&s317), t318);
uint8_t t320 = f__fail_camera_v4l2(v2, ((tn_str *)&s316), t319);
return t320;
}
if ((v5 <= 0)) {
return 1;
}
tn_arr * t321 = f__buffer(0);
v6 = t321;
uint8_t t322 = f__ask(v3, INT64_C(3227014673), v6);
if ((!t322)) {
int32_t t323 = f_errno_native();
uint8_t t324 = (t323 == 11);
if (!t324) {
static const struct { int32_t len; char d[1]; } s325 = { 0, { 0 } };
static const struct { int32_t len; char d[15]; } s326 = { 14, { 86,73,68,73,79,67,95,68,81,66,85,70,58,32,0 } };
tn_str * t327 = f__error();
tn_str * t328 = tn_concat(((tn_str *)&s326), t327);
uint8_t t329 = f__fail_camera_v4l2(v2, ((tn_str *)&s325), t328);
t324 = t329;
}
return t324;
}
int64_t t330 = (int64_t)3;
if (__builtin_expect((uint64_t)t330 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554641, t330, v6->len);
int32_t t331 = ((int32_t *)v6->p)[t330];
uint8_t t332 = ((t331 & 64) == 0);
if (t332) {
int64_t t333 = (int64_t)0;
if (__builtin_expect((uint64_t)t333 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554641, t333, v6->len);
int32_t t334 = ((int32_t *)v6->p)[t333];
t332 = (t334 >= 0);
}
uint8_t t335 = t332;
if (t335) {
int64_t t336 = (int64_t)0;
if (__builtin_expect((uint64_t)t336 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554641, t336, v6->len);
int32_t t337 = ((int32_t *)v6->p)[t336];
int64_t t338 = (int64_t)7;
if (__builtin_expect((uint64_t)t338 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554641, t338, v0->len);
int64_t t339 = ((int64_t *)v0->p)[t338];
if (__builtin_expect((int32_t)t339 != t339, 0)) tn_panic(17, 33554641, t339, 4);
t335 = (t337 < ((int32_t)t339));
}
uint8_t t340 = t335;
if (t340) {
int64_t t341 = (int64_t)2;
if (__builtin_expect((uint64_t)t341 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554641, t341, v6->len);
int32_t t342 = ((int32_t *)v6->p)[t341];
t340 = (t342 > 0);
}
if (t340) {
int64_t t343 = f_at_ints(v6);
v7 = (t343 + INT64_C(24));
int64_t t344 = (int64_t)0;
if (__builtin_expect((uint64_t)t344 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554643, t344, v6->len);
int32_t t345 = ((int32_t *)v6->p)[t344];
int32_t t346; if (__builtin_expect(__builtin_mul_overflow(t345, 2, &t346), 0)) tn_panic(217, 33554643, 0, 0);
int32_t t347; if (__builtin_expect(__builtin_add_overflow((7 + 1), t346, &t347), 0)) tn_panic(217, 33554643, 0, 0);
int64_t t348 = (int64_t)t347;
if (__builtin_expect((uint64_t)t348 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554643, t348, v0->len);
int64_t t349 = ((int64_t *)v0->p)[t348];
void * t350 = f_pointer(t349);
int64_t t351 = (int64_t)2;
if (__builtin_expect((uint64_t)t351 >= (uint64_t)v6->len, 0)) tn_panic(1, 33554643, t351, v6->len);
int32_t t352 = ((int32_t *)v6->p)[t351];
int64_t t353 = f_peek(v7, 8);
int64_t t354 = f_peek((v7 + INT64_C(8)), 8);
((void (*)(void *, void *, int32_t, int64_t))*(void **)v1)(v1, t350, t352, ((t353 * INT64_C(1000000)) + t354));
}
uint8_t t355 = f__ask(v3, INT64_C(3227014671), v6);
return 1;
}
static void f_stop_camera_v4l2(tn_arr * v0) {
int32_t v1;
tn_arr * v2;
int32_t v3;
char *mark = tn_mark();
int64_t t356 = (int64_t)0;
if (__builtin_expect((uint64_t)t356 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554650, t356, v0->len);
int64_t t357 = ((int64_t *)v0->p)[t356];
if ((t357 == INT64_C(0))) {
{ tn_release(mark); return; }
}
int64_t t358 = (int64_t)0;
if (__builtin_expect((uint64_t)t358 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554651, t358, v0->len);
int64_t t359 = ((int64_t *)v0->p)[t358];
if (__builtin_expect((int32_t)t359 != t359, 0)) tn_panic(17, 33554651, t359, 4);
int32_t t360; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t359), 1, &t360), 0)) tn_panic(217, 33554651, 0, 0);
v1 = t360;
tn_arr * t361 = tn_arr_new(1, 4, 33554652);
((int32_t *)t361->p)[0] = 1;
v2 = t361;
uint8_t t362 = f__ask(v1, INT64_C(1074026003), v2);
int64_t t363 = (int64_t)7;
if (__builtin_expect((uint64_t)t363 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554654, t363, v0->len);
int64_t t364 = ((int64_t *)v0->p)[t363];
if (__builtin_expect((int32_t)t364 != t364, 0)) tn_panic(17, 33554654, t364, 4);
int32_t t365 = ((int32_t)t364);
int64_t l366 = v0->len; void *d366 = v0->p;
char *m367 = tn_mark();
{
for (v3 = 0; v3 < t365; v3++) { tn_release(m367);
static const struct { int32_t len; char d[7]; } s369 = { 6, { 109,117,110,109,97,112,0 } };
int32_t t370; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t370), 0)) tn_panic(217, 33554654, 0, 0);
int32_t t371; if (__builtin_expect(__builtin_add_overflow((7 + 1), t370, &t371), 0)) tn_panic(217, 33554654, 0, 0);
int64_t t372 = (int64_t)t371;
if (__builtin_expect((uint64_t)t372 >= (uint64_t)l366, 0)) tn_panic(1, 33554654, t372, l366);
int64_t t373 = ((int64_t *)d366)[t372];
int32_t t374; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t374), 0)) tn_panic(217, 33554654, 0, 0);
int32_t t375; if (__builtin_expect(__builtin_add_overflow((7 + 2), t374, &t375), 0)) tn_panic(217, 33554654, 0, 0);
int64_t t376 = (int64_t)t375;
if (__builtin_expect((uint64_t)t376 >= (uint64_t)l366, 0)) tn_panic(1, 33554654, t376, l366);
int64_t t377 = ((int64_t *)d366)[t376];
int64_t t378 = f_system(((tn_str *)&s369), t373, t377, INT64_C(0));
}
tn_release(m367);
}

f__close(v1);
int64_t t379 = (int64_t)0;
if (__builtin_expect((uint64_t)t379 >= (uint64_t)v0->len, 0)) tn_panic(1, 33554656, t379, v0->len);
((int64_t *)v0->p)[t379] = INT64_C(0);
tn_release(mark);
}
static inline int64_t f__library(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_nemi_system_library(s0); }
static inline int64_t f_symbol(int64_t v0, tn_str * v1) { char b1[64]; char *s1 = tn_cstr_at(v1, b1, 1); return x_nemi_system_symbol(v0, s1); }
static inline int64_t f_call(int64_t v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5) { return x_nemi_system_call(v0, v1, v2, v3, v4, v5); }
static inline int64_t f__call_row(int64_t v0, tn_arr * v1) { return x_nemi_system_call_row(v0, v1->p); }
static inline int64_t f_peek(int64_t v0, int32_t v1) { return x_nemi_system_peek(v0, v1); }
static inline int32_t f_errno_native(void) { return x_nemi_system_errno(); }
static void f_copy(int64_t v0, int64_t v1, int64_t v2) { x_nemi_system_copy(v0, v1, v2); }
static inline int64_t f_at_bytes(tn_arr * v0) { return x_nemi_system_address(v0->p); }
static inline int64_t f_at_longs(tn_arr * v0) { return x_nemi_system_address(v0->p); }
static inline int64_t f_at_ints(tn_arr * v0) { return x_nemi_system_address(v0->p); }
static inline int64_t f_at_shorts(tn_arr * v0) { return x_nemi_system_address(v0->p); }
static void * f_pointer(int64_t v0) { return x_nemi_system_pointer(v0); }
static inline int64_t f_at(void * v0) { return x_nemi_system_address(v0); }
static inline int64_t f_picker(void) { return x_nemi_system_picker(); }
static inline int32_t f__text(int64_t v0, tn_arr * v1, int32_t v2) { return x_nemi_system_text(v0, v1->p, v2); }
static inline int64_t f_call_many(int64_t v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
tn_arr * t380 = tn_arr_fill(12, &(int64_t){ INT64_C(0) }, 8, 50331669);
v2 = t380;
int32_t t381 = v1->len;
int32_t t382 = t381;
int64_t l383 = v2->len; void *d383 = v2->p;
int64_t l384 = v1->len; void *d384 = v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t382, l383) && tn_fits(INT64_C(0), 0, t382, l384), 1, 1.0)) {
for (v3 = 0; v3 < t382; v3++) { 
int64_t t386 = (int64_t)v3;
int64_t t387 = ((int64_t *)d384)[(int64_t)v3];
((int64_t *)d383)[t386] = t387;
}
} else {
for (v3 = 0; v3 < t382; v3++) { 
int64_t t389 = (int64_t)v3;
int64_t t390 = (int64_t)v3;
if (__builtin_expect((uint64_t)t390 >= (uint64_t)l384, 0)) tn_panic(1, 50331670, t390, l384);
int64_t t391 = ((int64_t *)d384)[t390];
if (__builtin_expect((uint64_t)t389 >= (uint64_t)l383, 0)) tn_panic(1, 50331670, t389, l383);
((int64_t *)d383)[t389] = t391;
}

}

int64_t t392 = f__call_row(v0, v2);
return t392;
}
static inline int64_t f_library(tn_arr * v0) {
tn_str * v1;
int64_t v2;
char *mark = tn_mark();
tn_arr * t393 = v0;
int32_t t394 = t393->len;
char *m395 = tn_mark();
for (int64_t it393 = 0; it393 < t394; it393++) { tn_release(m395);
v1 = ((tn_str * *)t393->p)[it393];
int64_t t397 = f__library(v1);
v2 = t397;
if ((v2 != INT64_C(0))) {
int64_t t398 = v2;
tn_release(mark); return t398;
}
}
tn_release(m395);

int64_t t399 = INT64_C(0);
tn_release(mark); return t399;
}
static inline int32_t f_small(int64_t v0) {
int64_t v1;
v1 = (v0 & INT64_C(4294967295));
int64_t t400;
uint8_t t401 = (v1 > INT64_C(2147483647));
switch (t401) {
case INT64_C(1):
{
t400 = (v1 - INT64_C(4294967296));
break;
}
default: {
t400 = v1;
break;
}
}
if (__builtin_expect((int32_t)t400 != t400, 0)) tn_panic(17, 50331686, t400, 4);
return ((int32_t)t400);
}
static tn_arr * f_text_native(tn_str * v0) {
tn_arr * v1;
int32_t v2;
int32_t t402 = v0->len;
int32_t t403; if (__builtin_expect(__builtin_add_overflow(t402, 1, &t403), 0)) tn_panic(217, 50331691, 0, 0);
tn_arr * t404 = tn_arr_fill(t403, &(uint8_t){ 0 }, 1, 50331691);
v1 = t404;
int32_t t405 = v0->len;
int32_t t406 = t405;
int64_t l407 = v1->len; void *d407 = v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t406, l407), 1, 1.0)) {
for (v2 = 0; v2 < t406; v2++) { 
int64_t t409 = (int64_t)v2;
int64_t t410 = (int64_t)v2;
if (__builtin_expect((uint64_t)t410 >= (uint64_t)v0->len, 0)) tn_panic(1, 50331692, t410, v0->len);
int32_t t411 = (uint8_t)v0->d[t410];
((tn_u8 *)d407)[t409] = t411;
}
} else {
for (v2 = 0; v2 < t406; v2++) { 
int64_t t413 = (int64_t)v2;
int64_t t414 = (int64_t)v2;
if (__builtin_expect((uint64_t)t414 >= (uint64_t)v0->len, 0)) tn_panic(1, 50331692, t414, v0->len);
int32_t t415 = (uint8_t)v0->d[t414];
if (__builtin_expect((uint64_t)t413 >= (uint64_t)l407, 0)) tn_panic(1, 50331692, t413, l407);
((tn_u8 *)d407)[t413] = t415;
}

}

return v1;
}
static tn_str * f_from_text(int64_t v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
tn_arr * t416 = tn_arr_fill(v1, &(uint8_t){ 0 }, 1, 50331698);
v2 = t416;
int32_t t417 = f__text(v0, v2, v1);
v3 = t417;
tn_arr * t418 = tn_arr_slice(v2, 0, (int64_t)v3, 1, 50331700);
tn_str * t419 = tn_str_bytes(t418);
return t419;
}
static inline int64_t f_system(tn_str * v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t t420 = f_symbol(INT64_C(0), v0);
int64_t t421 = f_call(t420, v1, v2, v3, INT64_C(0), INT64_C(0));
return t421;
}
static inline int64_t f_system_many(tn_str * v0, tn_arr * v1) {
int64_t t422 = f_symbol(INT64_C(0), v0);
int64_t t423 = f_call_many(t422, v1);
return t423;
}
static tn_arr * f_wide(tn_str * v0) {
int64_t v1;
tn_arr * v2;
int32_t v3;
tn_arr * v4;
static const struct { int32_t len; char d[13]; } s424 = { 12, { 107,101,114,110,101,108,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t425 = tn_arr_new(1, 8, 50331710);
#else
tn_arr * t425 = tn_arr_new(1, 4, 50331710);
#endif
((tn_str * *)t425->p)[0] = ((tn_str *)&s424);
int64_t t426 = f_library(t425);
static const struct { int32_t len; char d[20]; } s427 = { 19, { 77,117,108,116,105,66,121,116,101,84,111,87,105,100,101,67,104,97,114,0 } };
int64_t t428 = f_symbol(t426, ((tn_str *)&s427));
v1 = t428;
tn_arr * t429 = f_text_native(v0);
v2 = t429;
int64_t t430 = f_at_bytes(v2);
tn_arr * t431 = tn_arr_new(6, 8, 50331712);
((int64_t *)t431->p)[0] = INT64_C(65001);
((int64_t *)t431->p)[1] = INT64_C(0);
((int64_t *)t431->p)[2] = t430;
((int64_t *)t431->p)[3] = INT64_C(-1);
((int64_t *)t431->p)[4] = INT64_C(0);
((int64_t *)t431->p)[5] = INT64_C(0);
int64_t t432 = f_call_many(v1, t431);
int32_t t433 = f_small(t432);
v3 = t433;
int32_t t434 = 1 > v3 ? 1 : v3;
tn_arr * t435 = tn_arr_fill(t434, &(uint16_t){ 0 }, 2, 50331713);
v4 = t435;
if ((v3 > 1)) {
int64_t t436 = f_at_bytes(v2);
int64_t t437 = f_at_shorts(v4);
tn_arr * t438 = tn_arr_new(6, 8, 50331714);
((int64_t *)t438->p)[0] = INT64_C(65001);
((int64_t *)t438->p)[1] = INT64_C(0);
((int64_t *)t438->p)[2] = t436;
((int64_t *)t438->p)[3] = INT64_C(-1);
((int64_t *)t438->p)[4] = t437;
((int64_t *)t438->p)[5] = ((int64_t)v3);
int64_t t439 = f_call_many(v1, t438);
}
return v4;
}
static tn_str * f_from_wide(int64_t v0) {
int64_t v1;
int32_t v2;
tn_arr * v3;
static const struct { int32_t len; char d[13]; } s440 = { 12, { 107,101,114,110,101,108,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t441 = tn_arr_new(1, 8, 50331720);
#else
tn_arr * t441 = tn_arr_new(1, 4, 50331720);
#endif
((tn_str * *)t441->p)[0] = ((tn_str *)&s440);
int64_t t442 = f_library(t441);
static const struct { int32_t len; char d[20]; } s443 = { 19, { 87,105,100,101,67,104,97,114,84,111,77,117,108,116,105,66,121,116,101,0 } };
int64_t t444 = f_symbol(t442, ((tn_str *)&s443));
v1 = t444;
tn_arr * t445 = tn_arr_new(8, 8, 50331721);
((int64_t *)t445->p)[0] = INT64_C(65001);
((int64_t *)t445->p)[1] = INT64_C(0);
((int64_t *)t445->p)[2] = v0;
((int64_t *)t445->p)[3] = INT64_C(-1);
((int64_t *)t445->p)[4] = INT64_C(0);
((int64_t *)t445->p)[5] = INT64_C(0);
((int64_t *)t445->p)[6] = INT64_C(0);
((int64_t *)t445->p)[7] = INT64_C(0);
int64_t t446 = f_call_many(v1, t445);
int32_t t447 = f_small(t446);
v2 = t447;
if ((v2 <= 1)) {
static const struct { int32_t len; char d[1]; } s448 = { 0, { 0 } };
return ((tn_str *)&s448);
}
tn_arr * t449 = tn_arr_fill(v2, &(uint8_t){ 0 }, 1, 50331723);
v3 = t449;
int64_t t450 = f_at_bytes(v3);
tn_arr * t451 = tn_arr_new(8, 8, 50331724);
((int64_t *)t451->p)[0] = INT64_C(65001);
((int64_t *)t451->p)[1] = INT64_C(0);
((int64_t *)t451->p)[2] = v0;
((int64_t *)t451->p)[3] = INT64_C(-1);
((int64_t *)t451->p)[4] = t450;
((int64_t *)t451->p)[5] = ((int64_t)v2);
((int64_t *)t451->p)[6] = INT64_C(0);
((int64_t *)t451->p)[7] = INT64_C(0);
int64_t t452 = f_call_many(v1, t451);
tn_arr * t453 = tn_arr_slice(v3, 0, (int64_t)(v2 - 1), 1, 50331725);
tn_str * t454 = tn_str_bytes(t453);
return t454;
}
static inline float f__part(int32_t v0) {
float t455;
uint8_t t456 = (v0 < 0);
switch (t456) {
case INT64_C(1):
{
t455 = (((float)v0) / (32768.0f));
break;
}
default: {
t455 = (((float)v0) / (32767.0f));
break;
}
}
return t455;
}
static inline int32_t f__motor(float v0) {
float t457 = tn_min_f32(v0, (1.0f));
float t458 = tn_max_f32((0.0f), t457);
int32_t t459 = tn_f2i32((t458 * (65535.0f)));
return t459;
}
static inline int32_t f__open_pads(tn_str * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t460 = f_text_native(v0);
v2 = t460;
static const struct { int32_t len; char d[5]; } s461 = { 4, { 111,112,101,110,0 } };
int64_t t462 = f_at_bytes(v2);
int64_t t463 = f_system(((tn_str *)&s461), t462, ((int64_t)v1), INT64_C(0));
int32_t t464 = f_small(t463);
return t464;
}
static void f_linux_find(tn_arr * v0, int64_t v1, void * v2) {
int32_t v3;
int32_t v4;
tn_arr * v5;
int32_t v6;
int64_t t465 = (int64_t)16;
if (__builtin_expect((uint64_t)t465 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108907, t465, v0->len);
((int64_t *)v0->p)[t465] = v1;
{
for (v3 = 0; v3 < 4; v3++) { 
int64_t t467 = ((int64_t)0 + (int64_t)v3);
if (__builtin_expect((uint64_t)t467 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108909, t467, v0->len);
int64_t t468 = ((int64_t *)v0->p)[t467];
if ((t468 != INT64_C(0))) {
continue;
}
static const struct { int32_t len; char d[14]; } s469 = { 13, { 47,100,101,118,47,105,110,112,117,116,47,106,115,0 } };
_Alignas(8) char b470[72];
tn_str * t471 = tn_str_int_at(b470, v3);
tn_str * t472 = tn_concat(((tn_str *)&s469), t471);
int32_t t473 = f__open_pads(t472, 2048);
v4 = t473;
if ((v4 < 0)) {
continue;
}
int64_t t474 = ((int64_t)0 + (int64_t)v3);
if (__builtin_expect((uint64_t)t474 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108912, t474, v0->len);
((int64_t *)v0->p)[t474] = (((int64_t)v4) + INT64_C(1));
tn_arr * t475 = tn_arr_fill(128, &(uint8_t){ 0 }, 1, 67108913);
v5 = t475;
static const struct { int32_t len; char d[6]; } s476 = { 5, { 105,111,99,116,108,0 } };
int64_t t477 = f_at_bytes(v5);
int64_t t478 = f_system(((tn_str *)&s476), ((int64_t)v4), INT64_C(2155899411), t477);
int32_t t479 = f_small(t478);
v6 = t479;
tn_str * t480;
uint8_t t481 = (v6 < 0);
switch (t481) {
case INT64_C(1):
{
static const struct { int32_t len; char d[9]; } s482 = { 8, { 106,111,121,115,116,105,99,107,0 } };
t480 = ((tn_str *)&s482);
break;
}
default: {
int64_t t483 = f_at_bytes(v5);
tn_str * t484 = f_from_text(t483, 128);
t480 = t484;
break;
}
}
((void (*)(void *, int32_t, tn_str *))*(void **)v2)(v2, v3, t480);
}

}

}
static inline uint8_t f_linux_read(tn_arr * v0, int32_t v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
tn_arr * v5;
int64_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
char *mark = tn_mark();
int64_t t485 = ((int64_t)0 + (int64_t)v1);
if (__builtin_expect((uint64_t)t485 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108921, t485, v0->len);
int64_t t486 = ((int64_t *)v0->p)[t485];
if ((t486 == INT64_C(0))) {
uint8_t t487 = 0;
tn_release(mark); return t487;
}
int64_t t488 = ((int64_t)0 + (int64_t)v1);
if (__builtin_expect((uint64_t)t488 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108922, t488, v0->len);
int64_t t489 = ((int64_t *)v0->p)[t488];
if (__builtin_expect((int32_t)t489 != t489, 0)) tn_panic(17, 67108922, t489, 4);
int32_t t490; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t489), 1, &t490), 0)) tn_panic(217, 67108922, 0, 0);
v4 = t490;
tn_arr * t491 = tn_arr_new(2, 4, 67108923);
((int32_t *)t491->p)[0] = 0;
((int32_t *)t491->p)[1] = 0;
v5 = t491;
int64_t t492 = f_at_ints(v5);
v6 = t492;
int64_t l493 = v0->len; void *d493 = v0->p;
int64_t l494 = v5->len; void *d494 = v5->p;
int64_t l495 = v2->len; void *d495 = v2->p;
char *m496 = tn_mark();
for (;;) { tn_release(m496);
if (!1) break;
static const struct { int32_t len; char d[5]; } s498 = { 4, { 114,101,97,100,0 } };
int64_t t499 = f_system(((tn_str *)&s498), ((int64_t)v4), v6, INT64_C(8));
int32_t t500 = f_small(t499);
v7 = t500;
if ((v7 != 8)) {
uint8_t t501 = (v7 >= 0);
if (!t501) {
int32_t t502 = f_errno_native();
t501 = (t502 == 11);
}
if (t501) {
uint8_t t503 = 1;
tn_release(mark); return t503;
}
static const struct { int32_t len; char d[6]; } s504 = { 5, { 99,108,111,115,101,0 } };
int64_t t505 = f_system(((tn_str *)&s504), ((int64_t)v4), INT64_C(0), INT64_C(0));
int64_t t506 = ((int64_t)0 + (int64_t)v1);
if (__builtin_expect((uint64_t)t506 >= (uint64_t)l493, 0)) tn_panic(1, 67108930, t506, l493);
((int64_t *)d493)[t506] = INT64_C(0);
uint8_t t507 = 0;
tn_release(mark); return t507;
}
int64_t t508 = (int64_t)1;
if (__builtin_expect((uint64_t)t508 >= (uint64_t)l494, 0)) tn_panic(1, 67108933, t508, l494);
int32_t t509 = ((int32_t *)d494)[t508];
v8 = (t509 >> (16 & 31));
int64_t t510 = (int64_t)1;
if (__builtin_expect((uint64_t)t510 >= (uint64_t)l494, 0)) tn_panic(1, 67108934, t510, l494);
int32_t t511 = ((int32_t *)d494)[t510];
v9 = ((t511 >> (24 & 31)) & 255);
int64_t t512 = (int64_t)1;
if (__builtin_expect((uint64_t)t512 >= (uint64_t)l494, 0)) tn_panic(1, 67108935, t512, l494);
int32_t t513 = ((int32_t *)d494)[t512];
v10 = (t513 & 65535);
int32_t t514;
uint8_t t515 = (v10 >= 32768);
switch (t515) {
case INT64_C(1):
{
t514 = (v10 - 65536);
break;
}
default: {
t514 = v10;
break;
}
}
v11 = t514;
if (((v8 & 1) != 0)) {
S_0globals * t516 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t517 = t516->f0;
int32_t t518 = t517->len;
if ((v9 < t518)) {
S_0globals * t519 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t520 = t519->f0;
int64_t t521 = (int64_t)v9;
if (__builtin_expect((uint64_t)t521 >= (uint64_t)t520->len, 0)) tn_panic(1, 67108938, t521, t520->len);
int32_t t522 = ((int32_t *)t520->p)[t521];
int64_t t523 = (int64_t)t522;
if (__builtin_expect((uint64_t)t523 >= (uint64_t)l495, 0)) tn_panic(1, 67108938, t523, l495);
((tn_u8 *)d495)[t523] = (v11 != 0);
}
} else {
if (((v8 & 2) != 0)) {
float t524 = f__part(v11);
f__axis(v2, v3, v9, t524);
}
}
}
tn_release(m496);

uint8_t t525 = 1;
tn_release(mark); return t525;
}
static void f__axis(tn_arr * v0, tn_arr * v1, int32_t v2, float v3) {
int32_t v4;
if ((v2 == 0)) {
int64_t t526 = (int64_t)0;
if (__builtin_expect((uint64_t)t526 >= (uint64_t)v1->len, 0)) tn_panic(1, 67108945, t526, v1->len);
((float *)v1->p)[t526] = v3;
}
if ((v2 == 1)) {
int64_t t527 = (int64_t)1;
if (__builtin_expect((uint64_t)t527 >= (uint64_t)v1->len, 0)) tn_panic(1, 67108946, t527, v1->len);
((float *)v1->p)[t527] = v3;
}
if ((v2 == 2)) {
int64_t t528 = (int64_t)4;
if (__builtin_expect((uint64_t)t528 >= (uint64_t)v1->len, 0)) tn_panic(1, 67108947, t528, v1->len);
((float *)v1->p)[t528] = ((v3 + (1.0f)) * (0.5f));
}
if ((v2 == 3)) {
int64_t t529 = (int64_t)2;
if (__builtin_expect((uint64_t)t529 >= (uint64_t)v1->len, 0)) tn_panic(1, 67108948, t529, v1->len);
((float *)v1->p)[t529] = v3;
}
if ((v2 == 4)) {
int64_t t530 = (int64_t)3;
if (__builtin_expect((uint64_t)t530 >= (uint64_t)v1->len, 0)) tn_panic(1, 67108949, t530, v1->len);
((float *)v1->p)[t530] = v3;
}
if ((v2 == 5)) {
int64_t t531 = (int64_t)5;
if (__builtin_expect((uint64_t)t531 >= (uint64_t)v1->len, 0)) tn_panic(1, 67108950, t531, v1->len);
((float *)v1->p)[t531] = ((v3 + (1.0f)) * (0.5f));
}
uint8_t t532 = (v2 == 6);
if (!t532) {
t532 = (v2 == 7);
}
if (t532) {
int32_t t533;
uint8_t t534 = (v2 == 6);
switch (t534) {
case INT64_C(1):
{
t533 = (10 + 2);
break;
}
default: {
t533 = 10;
break;
}
}
v4 = t533;
int64_t t535 = (int64_t)v4;
if (__builtin_expect((uint64_t)t535 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108953, t535, v0->len);
((tn_u8 *)v0->p)[t535] = (v3 < (-0.5f));
int32_t t536; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t536), 0)) tn_panic(217, 67108954, 0, 0);
int64_t t537 = (int64_t)t536;
if (__builtin_expect((uint64_t)t537 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108954, t537, v0->len);
((tn_u8 *)v0->p)[t537] = (v3 > (0.5f));
}
}
static inline uint8_t f_linux_motors(tn_arr * v0, int32_t v1, uint8_t v2) {
char *mark = tn_mark();
uint8_t t538 = (v1 < 0);
if (!t538) {
t538 = (v1 >= 4);
}
if (t538) {
uint8_t t539 = 0;
tn_release(mark); return t539;
}
if ((!v2)) {
int64_t t540 = ((int64_t)4 + (int64_t)v1);
if (__builtin_expect((uint64_t)t540 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108964, t540, v0->len);
int64_t t541 = ((int64_t *)v0->p)[t540];
if ((t541 != INT64_C(0))) {
static const struct { int32_t len; char d[6]; } s542 = { 5, { 99,108,111,115,101,0 } };
int64_t t543 = ((int64_t)4 + (int64_t)v1);
if (__builtin_expect((uint64_t)t543 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108964, t543, v0->len);
int64_t t544 = ((int64_t *)v0->p)[t543];
int64_t t545 = f_system(((tn_str *)&s542), (t544 - INT64_C(1)), INT64_C(0), INT64_C(0));
}
int64_t t546 = ((int64_t)4 + (int64_t)v1);
if (__builtin_expect((uint64_t)t546 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108965, t546, v0->len);
((int64_t *)v0->p)[t546] = INT64_C(0);
int64_t t547 = ((int64_t)8 + (int64_t)v1);
if (__builtin_expect((uint64_t)t547 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108966, t547, v0->len);
((int64_t *)v0->p)[t547] = INT64_C(0);
int64_t t548 = ((int64_t)12 + (int64_t)v1);
if (__builtin_expect((uint64_t)t548 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108967, t548, v0->len);
((int64_t *)v0->p)[t548] = INT64_C(0);
uint8_t t549 = 0;
tn_release(mark); return t549;
}
int64_t t550 = ((int64_t)4 + (int64_t)v1);
if (__builtin_expect((uint64_t)t550 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108970, t550, v0->len);
int64_t t551 = ((int64_t *)v0->p)[t550];
uint8_t t552 = (t551 == INT64_C(0));
if (t552) {
int64_t t553 = ((int64_t)8 + (int64_t)v1);
if (__builtin_expect((uint64_t)t553 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108970, t553, v0->len);
int64_t t554 = ((int64_t *)v0->p)[t553];
t552 = (t554 == INT64_C(0));
}
if (t552) {
int64_t t555 = ((int64_t)8 + (int64_t)v1);
if (__builtin_expect((uint64_t)t555 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108971, t555, v0->len);
((int64_t *)v0->p)[t555] = INT64_C(1);
int64_t t556 = ((int64_t)4 + (int64_t)v1);
int32_t t557 = f__event_device(v1);
if (__builtin_expect((uint64_t)t556 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108972, t556, v0->len);
((int64_t *)v0->p)[t556] = (((int64_t)t557) + INT64_C(1));
}
int64_t t558 = ((int64_t)4 + (int64_t)v1);
if (__builtin_expect((uint64_t)t558 >= (uint64_t)v0->len, 0)) tn_panic(1, 67108974, t558, v0->len);
int64_t t559 = ((int64_t *)v0->p)[t558];
uint8_t t560 = (t559 != INT64_C(0));
tn_release(mark); return t560;
}
static inline int32_t f__event_device(int32_t v0) {
tn_arr * v1;
int64_t v2;
int32_t v3;
int64_t v4;
tn_str * v5;
tn_arr * v6;
int32_t v7;
char *mark = tn_mark();
static const struct { int32_t len; char d[20]; } s561 = { 19, { 47,115,121,115,47,99,108,97,115,115,47,105,110,112,117,116,47,106,115,0 } };
_Alignas(8) char b562[72];
tn_str * t563 = tn_str_int_at(b562, v0);
static const struct { int32_t len; char d[8]; } s564 = { 7, { 47,100,101,118,105,99,101,0 } };
tn_str * t565 = tn_concat_n((tn_str *[]){ ((tn_str *)&s561), t563, ((tn_str *)&s564) }, 3);
tn_arr * t566 = f_text_native(t565);
v1 = t566;
static const struct { int32_t len; char d[8]; } s567 = { 7, { 111,112,101,110,100,105,114,0 } };
int64_t t568 = f_at_bytes(v1);
int64_t t569 = f_system(((tn_str *)&s567), t568, INT64_C(0), INT64_C(0));
v2 = t569;
if ((v2 == INT64_C(0))) {
int32_t t570 = (-1);
tn_release(mark); return t570;
}
v3 = (-1);
char *m571 = tn_mark();
for (;;) { tn_release(m571);
if (!1) break;
static const struct { int32_t len; char d[8]; } s573 = { 7, { 114,101,97,100,100,105,114,0 } };
int64_t t574 = f_system(((tn_str *)&s573), v2, INT64_C(0), INT64_C(0));
v4 = t574;
if ((v4 == INT64_C(0))) {
break;
}
tn_str * t575 = f_from_text((v4 + INT64_C(19)), 255);
v5 = t575;
static const struct { int32_t len; char d[6]; } s576 = { 5, { 101,118,101,110,116,0 } };
uint8_t t577 = tn_starts(v5, ((tn_str *)&s576));
if (t577) {
static const struct { int32_t len; char d[12]; } s578 = { 11, { 47,100,101,118,47,105,110,112,117,116,47,0 } };
tn_str * t579 = tn_concat(((tn_str *)&s578), v5);
int32_t t580 = f__open_pads(t579, (2048 | 2));
v3 = t580;
break;
}
}
tn_release(m571);

static const struct { int32_t len; char d[9]; } s581 = { 8, { 99,108,111,115,101,100,105,114,0 } };
int64_t t582 = f_system(((tn_str *)&s581), v2, INT64_C(0), INT64_C(0));
if ((v3 < 0)) {
int32_t t583 = (-1);
tn_release(mark); return t583;
}
tn_arr * t584 = tn_arr_new(2, 8, 67108993);
((int64_t *)t584->p)[0] = INT64_C(0);
((int64_t *)t584->p)[1] = INT64_C(0);
v6 = t584;
static const struct { int32_t len; char d[6]; } s585 = { 5, { 105,111,99,116,108,0 } };
int64_t t586 = f_at_longs(v6);
int64_t t587 = f_system(((tn_str *)&s585), ((int64_t)v3), INT64_C(2148549941), t586);
int32_t t588 = f_small(t587);
v7 = t588;
uint8_t t589 = (v7 < 0);
if (!t589) {
int64_t t590 = (int64_t)1;
if (__builtin_expect((uint64_t)t590 >= (uint64_t)v6->len, 0)) tn_panic(1, 67108995, t590, v6->len);
int64_t t591 = ((int64_t *)v6->p)[t590];
t589 = (((t591 >> ((80 - 64) & 63)) & INT64_C(1)) == INT64_C(0));
}
if (t589) {
static const struct { int32_t len; char d[6]; } s592 = { 5, { 99,108,111,115,101,0 } };
int64_t t593 = f_system(((tn_str *)&s592), ((int64_t)v3), INT64_C(0), INT64_C(0));
int32_t t594 = (-1);
tn_release(mark); return t594;
}
int32_t t595 = v3;
tn_release(mark); return t595;
}
static void f_linux_shake(tn_arr * v0, int32_t v1, float v2, float v3) {
int64_t v4;
tn_arr * v5;
int32_t v6;
tn_arr * v7;
char *mark = tn_mark();
int32_t t596; if (__builtin_expect(__builtin_add_overflow(4, v1, &t596), 0)) tn_panic(217, 67109003, 0, 0);
int64_t t597 = (int64_t)t596;
if (__builtin_expect((uint64_t)t597 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109003, t597, v0->len);
int64_t t598 = ((int64_t *)v0->p)[t597];
v4 = (t598 - INT64_C(1));
tn_arr * t599 = tn_arr_fill(12, &(int32_t){ 0 }, 4, 67109004);
v5 = t599;
int64_t t600 = (int64_t)0;
int32_t t601; if (__builtin_expect(__builtin_add_overflow(12, v1, &t601), 0)) tn_panic(217, 67109005, 0, 0);
int64_t t602 = (int64_t)t601;
if (__builtin_expect((uint64_t)t602 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109005, t602, v0->len);
int64_t t603 = ((int64_t *)v0->p)[t602];
if (__builtin_expect((int32_t)t603 != t603, 0)) tn_panic(17, 67109005, t603, 4);
int32_t t604; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t603), 1, &t604), 0)) tn_panic(217, 67109005, 0, 0);
if (__builtin_expect((uint64_t)t600 >= (uint64_t)v5->len, 0)) tn_panic(1, 67109005, t600, v5->len);
((int32_t *)v5->p)[t600] = (80 | ((int32_t)((uint32_t)t604 << (16 & 31))));
int64_t t605 = (int64_t)2;
if (__builtin_expect((uint64_t)t605 >= (uint64_t)v5->len, 0)) tn_panic(1, 67109006, t605, v5->len);
((int32_t *)v5->p)[t605] = ((int32_t)((uint32_t)250 << (16 & 31)));
int64_t t606 = (int64_t)4;
int32_t t607 = f__motor(v2);
int32_t t608 = f__motor(v3);
if (__builtin_expect((uint64_t)t606 >= (uint64_t)v5->len, 0)) tn_panic(1, 67109007, t606, v5->len);
((int32_t *)v5->p)[t606] = (t607 | ((int32_t)((uint32_t)t608 << (16 & 31))));
static const struct { int32_t len; char d[6]; } s609 = { 5, { 105,111,99,116,108,0 } };
int64_t t610 = f_at_ints(v5);
int64_t t611 = f_system(((tn_str *)&s609), v4, INT64_C(1076905344), t610);
int32_t t612 = f_small(t611);
if ((t612 < 0)) {
static const struct { int32_t len; char d[6]; } s613 = { 5, { 99,108,111,115,101,0 } };
int64_t t614 = f_system(((tn_str *)&s613), v4, INT64_C(0), INT64_C(0));
int32_t t615; if (__builtin_expect(__builtin_add_overflow(4, v1, &t615), 0)) tn_panic(217, 67109010, 0, 0);
int64_t t616 = (int64_t)t615;
if (__builtin_expect((uint64_t)t616 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109010, t616, v0->len);
((int64_t *)v0->p)[t616] = INT64_C(0);
{ tn_release(mark); return; }
}
int64_t t617 = (int64_t)0;
if (__builtin_expect((uint64_t)t617 >= (uint64_t)v5->len, 0)) tn_panic(1, 67109013, t617, v5->len);
int32_t t618 = ((int32_t *)v5->p)[t617];
v6 = ((t618 >> (16 & 31)) & 65535);
int32_t t619; if (__builtin_expect(__builtin_add_overflow(12, v1, &t619), 0)) tn_panic(217, 67109014, 0, 0);
int64_t t620 = (int64_t)t619;
if (__builtin_expect((uint64_t)t620 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109014, t620, v0->len);
((int64_t *)v0->p)[t620] = (((int64_t)v6) + INT64_C(1));
int32_t t621;
uint8_t t622 = ((uint8_t)tn_lt_f32((0.0f), v2));
if (!t622) {
t622 = ((uint8_t)tn_lt_f32((0.0f), v3));
}
uint8_t t623 = t622;
switch (t623) {
case INT64_C(1):
{
t621 = 1;
break;
}
default: {
t621 = 0;
break;
}
}
tn_arr * t624 = tn_arr_new(6, 4, 67109015);
((int32_t *)t624->p)[0] = 0;
((int32_t *)t624->p)[1] = 0;
((int32_t *)t624->p)[2] = 0;
((int32_t *)t624->p)[3] = 0;
((int32_t *)t624->p)[4] = (21 | ((int32_t)((uint32_t)v6 << (16 & 31))));
((int32_t *)t624->p)[5] = t621;
v7 = t624;
static const struct { int32_t len; char d[6]; } s625 = { 5, { 119,114,105,116,101,0 } };
int64_t t626 = f_at_ints(v7);
int64_t t627 = f_system(((tn_str *)&s625), v4, t626, INT64_C(24));
tn_release(mark);
}
static void f__xinput(tn_arr * v0) {
int64_t v1;
char *mark = tn_mark();
int64_t t628 = (int64_t)2;
if (__builtin_expect((uint64_t)t628 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109026, t628, v0->len);
int64_t t629 = ((int64_t *)v0->p)[t628];
if ((t629 != INT64_C(0))) {
{ tn_release(mark); return; }
}
int64_t t630 = (int64_t)2;
if (__builtin_expect((uint64_t)t630 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109027, t630, v0->len);
((int64_t *)v0->p)[t630] = INT64_C(1);
static const struct { int32_t len; char d[14]; } s631 = { 13, { 120,105,110,112,117,116,49,95,52,46,100,108,108,0 } };
static const struct { int32_t len; char d[16]; } s632 = { 15, { 120,105,110,112,117,116,57,95,49,95,48,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t633 = tn_arr_new(2, 8, 67109028);
#else
tn_arr * t633 = tn_arr_new(2, 4, 67109028);
#endif
((tn_str * *)t633->p)[0] = ((tn_str *)&s631);
((tn_str * *)t633->p)[1] = ((tn_str *)&s632);
int64_t t634 = f_library(t633);
v1 = t634;
if ((v1 == INT64_C(0))) {
{ tn_release(mark); return; }
}
int64_t t635 = (int64_t)0;
static const struct { int32_t len; char d[15]; } s636 = { 14, { 88,73,110,112,117,116,71,101,116,83,116,97,116,101,0 } };
int64_t t637 = f_symbol(v1, ((tn_str *)&s636));
if (__builtin_expect((uint64_t)t635 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109030, t635, v0->len);
((int64_t *)v0->p)[t635] = t637;
int64_t t638 = (int64_t)1;
static const struct { int32_t len; char d[15]; } s639 = { 14, { 88,73,110,112,117,116,83,101,116,83,116,97,116,101,0 } };
int64_t t640 = f_symbol(v1, ((tn_str *)&s639));
if (__builtin_expect((uint64_t)t638 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109031, t638, v0->len);
((int64_t *)v0->p)[t638] = t640;
tn_release(mark);
}
static inline uint8_t f_windows_read(tn_arr * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4) {
tn_arr * v5;
int32_t v6;
char *mark = tn_mark();
f__xinput(v0);
int64_t t641 = (int64_t)0;
if (__builtin_expect((uint64_t)t641 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109040, t641, v0->len);
int64_t t642 = ((int64_t *)v0->p)[t641];
if ((t642 == INT64_C(0))) {
int32_t t643; if (__builtin_expect(__builtin_add_overflow(4, v1, &t643), 0)) tn_panic(217, 67109041, 0, 0);
int64_t t644 = (int64_t)t643;
if (__builtin_expect((uint64_t)t644 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109041, t644, v0->len);
((int64_t *)v0->p)[t644] = INT64_C(9223372036854775807);
uint8_t t645 = 0;
tn_release(mark); return t645;
}
tn_arr * t646 = tn_arr_new(4, 4, 67109044);
((int32_t *)t646->p)[0] = 0;
((int32_t *)t646->p)[1] = 0;
((int32_t *)t646->p)[2] = 0;
((int32_t *)t646->p)[3] = 0;
v5 = t646;
int64_t t647 = (int64_t)0;
if (__builtin_expect((uint64_t)t647 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109045, t647, v0->len);
int64_t t648 = ((int64_t *)v0->p)[t647];
int64_t t649 = f_at_ints(v5);
int64_t t650 = f_call(t648, ((int64_t)v1), t649, INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t651 = f_small(t650);
if ((t651 != 0)) {
int32_t t652; if (__builtin_expect(__builtin_add_overflow(4, v1, &t652), 0)) tn_panic(217, 67109046, 0, 0);
int64_t t653 = (int64_t)t652;
if (__builtin_expect((uint64_t)t653 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109046, t653, v0->len);
((int64_t *)v0->p)[t653] = (v2 + INT64_C(2000));
uint8_t t654 = 0;
tn_release(mark); return t654;
}
int64_t l655 = v3->len; void *d655 = v3->p;
int64_t l656 = v5->len; void *d656 = v5->p;
{
for (v6 = 0; v6 < 16; v6++) { 
S_0globals * t658 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t659 = t658->f1;
int64_t t660 = (int64_t)v6;
if (__builtin_expect((uint64_t)t660 >= (uint64_t)t659->len, 0)) tn_panic(1, 67109050, t660, t659->len);
int32_t t661 = ((int32_t *)t659->p)[t660];
if ((t661 >= 0)) {
S_0globals * t662 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t663 = t662->f1;
int64_t t664 = (int64_t)v6;
if (__builtin_expect((uint64_t)t664 >= (uint64_t)t663->len, 0)) tn_panic(1, 67109050, t664, t663->len);
int32_t t665 = ((int32_t *)t663->p)[t664];
int64_t t666 = (int64_t)t665;
int64_t t667 = (int64_t)1;
if (__builtin_expect((uint64_t)t667 >= (uint64_t)l656, 0)) tn_panic(1, 67109050, t667, l656);
int32_t t668 = ((int32_t *)d656)[t667];
if (__builtin_expect((uint64_t)t666 >= (uint64_t)l655, 0)) tn_panic(1, 67109050, t666, l655);
((tn_u8 *)d655)[t666] = (((t668 >> (v6 & 31)) & 1) != 0);
}
}

}

int64_t t669 = (int64_t)4;
int64_t t670 = (int64_t)1;
if (__builtin_expect((uint64_t)t670 >= (uint64_t)v5->len, 0)) tn_panic(1, 67109052, t670, v5->len);
int32_t t671 = ((int32_t *)v5->p)[t670];
if (__builtin_expect((uint64_t)t669 >= (uint64_t)v4->len, 0)) tn_panic(1, 67109052, t669, v4->len);
((float *)v4->p)[t669] = (((float)((t671 >> (16 & 31)) & 255)) / (255.0f));
int64_t t672 = (int64_t)5;
int64_t t673 = (int64_t)1;
if (__builtin_expect((uint64_t)t673 >= (uint64_t)v5->len, 0)) tn_panic(1, 67109053, t673, v5->len);
int32_t t674 = ((int32_t *)v5->p)[t673];
if (__builtin_expect((uint64_t)t672 >= (uint64_t)v4->len, 0)) tn_panic(1, 67109053, t672, v4->len);
((float *)v4->p)[t672] = (((float)((t674 >> (24 & 31)) & 255)) / (255.0f));
int64_t t675 = (int64_t)0;
int64_t t676 = (int64_t)2;
if (__builtin_expect((uint64_t)t676 >= (uint64_t)v5->len, 0)) tn_panic(1, 67109054, t676, v5->len);
int32_t t677 = ((int32_t *)v5->p)[t676];
float t678 = f__stick(t677);
if (__builtin_expect((uint64_t)t675 >= (uint64_t)v4->len, 0)) tn_panic(1, 67109054, t675, v4->len);
((float *)v4->p)[t675] = t678;
int64_t t679 = (int64_t)1;
int64_t t680 = (int64_t)2;
if (__builtin_expect((uint64_t)t680 >= (uint64_t)v5->len, 0)) tn_panic(1, 67109055, t680, v5->len);
int32_t t681 = ((int32_t *)v5->p)[t680];
float t682 = f__stick((t681 >> (16 & 31)));
if (__builtin_expect((uint64_t)t679 >= (uint64_t)v4->len, 0)) tn_panic(1, 67109055, t679, v4->len);
((float *)v4->p)[t679] = (- t682);
int64_t t683 = (int64_t)2;
int64_t t684 = (int64_t)3;
if (__builtin_expect((uint64_t)t684 >= (uint64_t)v5->len, 0)) tn_panic(1, 67109056, t684, v5->len);
int32_t t685 = ((int32_t *)v5->p)[t684];
float t686 = f__stick(t685);
if (__builtin_expect((uint64_t)t683 >= (uint64_t)v4->len, 0)) tn_panic(1, 67109056, t683, v4->len);
((float *)v4->p)[t683] = t686;
int64_t t687 = (int64_t)3;
int64_t t688 = (int64_t)3;
if (__builtin_expect((uint64_t)t688 >= (uint64_t)v5->len, 0)) tn_panic(1, 67109057, t688, v5->len);
int32_t t689 = ((int32_t *)v5->p)[t688];
float t690 = f__stick((t689 >> (16 & 31)));
if (__builtin_expect((uint64_t)t687 >= (uint64_t)v4->len, 0)) tn_panic(1, 67109057, t687, v4->len);
((float *)v4->p)[t687] = (- t690);
uint8_t t691 = 1;
tn_release(mark); return t691;
}
static inline float f__stick(int32_t v0) {
int32_t v1;
v1 = (v0 & 65535);
int32_t t692;
uint8_t t693 = (v1 >= 32768);
switch (t693) {
case INT64_C(1):
{
t692 = (v1 - 65536);
break;
}
default: {
t692 = v1;
break;
}
}
float t694 = f__part(t692);
return t694;
}
static inline uint8_t f_windows_motors(tn_arr * v0) {
f__xinput(v0);
int64_t t695 = (int64_t)1;
if (__builtin_expect((uint64_t)t695 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109068, t695, v0->len);
int64_t t696 = ((int64_t *)v0->p)[t695];
return (t696 != INT64_C(0));
}
static void f_windows_shake(tn_arr * v0, int32_t v1, float v2, float v3) {
tn_arr * v4;
char *mark = tn_mark();
uint8_t t697 = f_windows_motors(v0);
if ((!t697)) {
{ tn_release(mark); return; }
}
int32_t t698 = f__motor(v2);
int32_t t699 = f__motor(v3);
tn_arr * t700 = tn_arr_new(1, 4, 67109074);
((int32_t *)t700->p)[0] = (t698 | ((int32_t)((uint32_t)t699 << (16 & 31))));
v4 = t700;
int64_t t701 = (int64_t)1;
if (__builtin_expect((uint64_t)t701 >= (uint64_t)v0->len, 0)) tn_panic(1, 67109075, t701, v0->len);
int64_t t702 = ((int64_t *)v0->p)[t701];
int64_t t703 = f_at_ints(v4);
int64_t t704 = f_call(t702, ((int64_t)v1), t703, INT64_C(0), INT64_C(0), INT64_C(0));
tn_release(mark);
}
static inline uint8_t f_there(tn_str * v0) {
tn_str * v1;
tn_arr * v2;
char *mark = tn_mark();
tn_str * t705 = v0;
static const struct { int32_t len; char d[2]; } s706 = { 1, { 58,0 } };
tn_str * t707 = ((tn_str *)&s706);
char *m708 = tn_mark();
int64_t att705 = 0;
for (;;) { tn_release(m708);
tn_str *pt705 = tn_split_next(t705, t707, &att705, 83886087);
if (!pt705) break;
v1 = pt705;
static const struct { int32_t len; char d[1]; } s710 = { 0, { 0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s710)))) {
continue;
}
static const struct { int32_t len; char d[9]; } s711 = { 8, { 47,115,112,100,45,115,97,121,0 } };
tn_str * t712 = tn_concat(v1, ((tn_str *)&s711));
tn_arr * t713 = f_text_native(t712);
v2 = t713;
static const struct { int32_t len; char d[7]; } s714 = { 6, { 97,99,99,101,115,115,0 } };
int64_t t715 = f_at_bytes(v2);
int64_t t716 = f_system(((tn_str *)&s714), t715, INT64_C(1), INT64_C(0));
int32_t t717 = f_small(t716);
if ((t717 == 0)) {
uint8_t t718 = 1;
tn_release(mark); return t718;
}
}
tn_release(m708);

uint8_t t719 = 0;
tn_release(mark); return t719;
}
static inline uint8_t f__run(tn_arr * v0, tn_arr * v1, uint8_t v2) {
tn_arr * v3;
int64_t v4;
int32_t v5;
int32_t v6;
tn_str * v7;
tn_arr * v8;
tn_arr * v9;
int32_t v10;
int32_t v11;
int32_t v12;
tn_arr * v13;
int64_t v14;
int32_t v15;
int32_t v16;
char *mark = tn_mark();
tn_arr * t720 = tn_arr_new(1, 4, 83886098);
((int32_t *)t720->p)[0] = 0;
v3 = t720;
int64_t t721 = f_at_ints(v3);
v4 = t721;
int32_t t722 = v0->len;
int32_t t723 = t722;
int64_t l724 = v0->len; void *d724 = v0->p;
char *m725 = tn_mark();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t723, l724), 1, 1.0)) {
for (v5 = 0; v5 < t723; v5++) { tn_release(m725);
int64_t t727 = ((int64_t *)d724)[(int64_t)v5];
uint8_t t728 = (t727 != INT64_C(0));
if (t728) {
static const struct { int32_t len; char d[8]; } s729 = { 7, { 119,97,105,116,112,105,100,0 } };
int64_t t730 = ((int64_t *)d724)[(int64_t)v5];
int64_t t731 = f_system(((tn_str *)&s729), t730, v4, INT64_C(1));
int32_t t732 = f_small(t731);
t728 = (t732 != 0);
}
if (t728) {
int64_t t733 = (int64_t)v5;
((int64_t *)d724)[t733] = INT64_C(0);
}
}
} else {
for (v5 = 0; v5 < t723; v5++) { tn_release(m725);
int64_t t735 = (int64_t)v5;
if (__builtin_expect((uint64_t)t735 >= (uint64_t)l724, 0)) tn_panic(1, 83886101, t735, l724);
int64_t t736 = ((int64_t *)d724)[t735];
uint8_t t737 = (t736 != INT64_C(0));
if (t737) {
static const struct { int32_t len; char d[8]; } s738 = { 7, { 119,97,105,116,112,105,100,0 } };
int64_t t739 = (int64_t)v5;
if (__builtin_expect((uint64_t)t739 >= (uint64_t)l724, 0)) tn_panic(1, 83886101, t739, l724);
int64_t t740 = ((int64_t *)d724)[t739];
int64_t t741 = f_system(((tn_str *)&s738), t740, v4, INT64_C(1));
int32_t t742 = f_small(t741);
t737 = (t742 != 0);
}
if (t737) {
int64_t t743 = (int64_t)v5;
if (__builtin_expect((uint64_t)t743 >= (uint64_t)l724, 0)) tn_panic(1, 83886101, t743, l724);
((int64_t *)d724)[t743] = INT64_C(0);
}
}
tn_release(m725);
}

v6 = 0;
tn_arr * t744 = v1;
int32_t t745 = t744->len;
for (int64_t it744 = 0; it744 < t745; it744++) { 
v7 = ((tn_str * *)t744->p)[it744];
int32_t t747 = v7->len;
int32_t t748; if (__builtin_expect(__builtin_add_overflow(t747, 1, &t748), 0)) tn_panic(217, 83886104, 0, 0);
int32_t t749; if (__builtin_expect(__builtin_add_overflow(v6, t748, &t749), 0)) tn_panic(217, 83886104, 0, 0);
v6 = t749;
}


tn_arr * t750 = tn_arr_fill(v6, &(uint8_t){ 0 }, 1, 83886105);
v8 = t750;
int32_t t751 = v1->len;
int32_t t752; if (__builtin_expect(__builtin_add_overflow(t751, 1, &t752), 0)) tn_panic(217, 83886106, 0, 0);
tn_arr * t753 = tn_arr_fill(t752, &(int64_t){ INT64_C(0) }, 8, 83886106);
v9 = t753;
v10 = 0;
int32_t t754 = v1->len;
int32_t t755 = t754;
int64_t l756 = v9->len; void *d756 = v9->p;
int64_t l757 = v1->len; void *d757 = v1->p;
int64_t l758 = v8->len; void *d758 = v8->p;
{
for (v11 = 0; v11 < t755; v11++) { 
int64_t t760 = (int64_t)v11;
int64_t t761 = f_at_bytes(v8);
if (__builtin_expect((uint64_t)t760 >= (uint64_t)l756, 0)) tn_panic(1, 83886109, t760, l756);
((int64_t *)d756)[t760] = (t761 + ((int64_t)v10));
int64_t t762 = (int64_t)v11;
if (__builtin_expect((uint64_t)t762 >= (uint64_t)l757, 0)) tn_panic(1, 83886110, t762, l757);
tn_str * t763 = ((tn_str * *)d757)[t762];
int32_t t764 = t763->len;
int32_t t765 = t764;
int64_t t766 = v10;
int64_t t767 = INT64_C(0) + t766;
if (__builtin_expect_with_probability(tn_fits_int(t767, 0, t765) && tn_fits(t767, 0, t765, l758), 1, 1.0)) {
for (v12 = 0; v12 < t765; v12++) { 
int64_t t769 = ((int64_t)v10 + (int64_t)v12);
int64_t t770 = (int64_t)v11;
if (__builtin_expect((uint64_t)t770 >= (uint64_t)l757, 0)) tn_panic(1, 83886110, t770, l757);
tn_str * t771 = ((tn_str * *)d757)[t770];
int64_t t772 = (int64_t)v12;
if (__builtin_expect((uint64_t)t772 >= (uint64_t)t771->len, 0)) tn_panic(1, 83886110, t772, t771->len);
int32_t t773 = (uint8_t)t771->d[t772];
((tn_u8 *)d758)[t769] = t773;
}
} else {
for (v12 = 0; v12 < t765; v12++) { 
int32_t t775; if (__builtin_expect(__builtin_add_overflow(v10, v12, &t775), 0)) tn_panic(217, 83886110, 0, 0);
int64_t t776 = (int64_t)t775;
int64_t t777 = (int64_t)v11;
if (__builtin_expect((uint64_t)t777 >= (uint64_t)l757, 0)) tn_panic(1, 83886110, t777, l757);
tn_str * t778 = ((tn_str * *)d757)[t777];
int64_t t779 = (int64_t)v12;
if (__builtin_expect((uint64_t)t779 >= (uint64_t)t778->len, 0)) tn_panic(1, 83886110, t779, t778->len);
int32_t t780 = (uint8_t)t778->d[t779];
if (__builtin_expect((uint64_t)t776 >= (uint64_t)l758, 0)) tn_panic(1, 83886110, t776, l758);
((tn_u8 *)d758)[t776] = t780;
}

}

int64_t t781 = (int64_t)v11;
if (__builtin_expect((uint64_t)t781 >= (uint64_t)l757, 0)) tn_panic(1, 83886111, t781, l757);
tn_str * t782 = ((tn_str * *)d757)[t781];
int32_t t783 = t782->len;
int32_t t784; if (__builtin_expect(__builtin_add_overflow(t783, 1, &t784), 0)) tn_panic(217, 83886111, 0, 0);
int32_t t785; if (__builtin_expect(__builtin_add_overflow(v10, t784, &t785), 0)) tn_panic(217, 83886111, 0, 0);
v10 = t785;
}

}

tn_arr * t786 = tn_arr_new(1, 4, 83886113);
((int32_t *)t786->p)[0] = 0;
v13 = t786;
static const struct { int32_t len; char d[8]; } s787 = { 7, { 101,110,118,105,114,111,110,0 } };
int64_t t788 = f_symbol(INT64_C(0), ((tn_str *)&s787));
int64_t t789 = f_peek(t788, 8);
v14 = t789;
static const struct { int32_t len; char d[13]; } s790 = { 12, { 112,111,115,105,120,95,115,112,97,119,110,112,0 } };
int64_t t791 = f_at_ints(v13);
int64_t t792 = (int64_t)0;
if (__builtin_expect((uint64_t)t792 >= (uint64_t)v9->len, 0)) tn_panic(1, 83886115, t792, v9->len);
int64_t t793 = ((int64_t *)v9->p)[t792];
int64_t t794 = f_at_longs(v9);
tn_arr * t795 = tn_arr_new(6, 8, 83886115);
((int64_t *)t795->p)[0] = t791;
((int64_t *)t795->p)[1] = t793;
((int64_t *)t795->p)[2] = INT64_C(0);
((int64_t *)t795->p)[3] = INT64_C(0);
((int64_t *)t795->p)[4] = t794;
((int64_t *)t795->p)[5] = v14;
int64_t t796 = f_system_many(((tn_str *)&s790), t795);
int32_t t797 = f_small(t796);
if ((t797 != 0)) {
uint8_t t798 = 0;
tn_release(mark); return t798;
}
v15 = (-1);
int32_t t799 = v0->len;
int32_t t800 = t799;
int64_t l801 = v0->len; void *d801 = v0->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t800, l801), 1, 1.0)) {
for (v16 = 0; v16 < t800; v16++) { 
int64_t t803 = ((int64_t *)d801)[(int64_t)v16];
if ((t803 == INT64_C(0))) {
v15 = v16;
}
}
} else {
for (v16 = 0; v16 < t800; v16++) { 
int64_t t805 = (int64_t)v16;
if (__builtin_expect((uint64_t)t805 >= (uint64_t)l801, 0)) tn_panic(1, 83886118, t805, l801);
int64_t t806 = ((int64_t *)d801)[t805];
if ((t806 == INT64_C(0))) {
v15 = v16;
}
}

}

uint8_t t807 = v2;
if (!t807) {
t807 = (v15 < 0);
}
if (t807) {
static const struct { int32_t len; char d[8]; } s808 = { 7, { 119,97,105,116,112,105,100,0 } };
int64_t t809 = (int64_t)0;
if (__builtin_expect((uint64_t)t809 >= (uint64_t)v13->len, 0)) tn_panic(1, 83886120, t809, v13->len);
int32_t t810 = ((int32_t *)v13->p)[t809];
int64_t t811 = f_system(((tn_str *)&s808), ((int64_t)t810), v4, INT64_C(0));
} else {
int64_t t812 = (int64_t)v15;
int64_t t813 = (int64_t)0;
if (__builtin_expect((uint64_t)t813 >= (uint64_t)v13->len, 0)) tn_panic(1, 83886120, t813, v13->len);
int32_t t814 = ((int32_t *)v13->p)[t813];
if (__builtin_expect((uint64_t)t812 >= (uint64_t)v0->len, 0)) tn_panic(1, 83886120, t812, v0->len);
((int64_t *)v0->p)[t812] = ((int64_t)t814);
}
uint8_t t815 = 1;
tn_release(mark); return t815;
}
static inline uint8_t f_say(tn_arr * v0, tn_str * v1, tn_str * v2, uint8_t v3) {
if (v3) {
static const struct { int32_t len; char d[8]; } s816 = { 7, { 115,112,100,45,115,97,121,0 } };
static const struct { int32_t len; char d[3]; } s817 = { 2, { 45,67,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t818 = tn_arr_new(2, 8, 83886126);
#else
tn_arr * t818 = tn_arr_new(2, 4, 83886126);
#endif
((tn_str * *)t818->p)[0] = ((tn_str *)&s816);
((tn_str * *)t818->p)[1] = ((tn_str *)&s817);
uint8_t t819 = f__run(v0, t818, 1);
}
tn_arr * t820;
static const struct { int32_t len; char d[1]; } s821 = { 0, { 0 } };
uint8_t t822 = ((uint8_t)tn_streq(v2, ((tn_str *)&s821)));
switch (t822) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s823 = { 7, { 115,112,100,45,115,97,121,0 } };
static const struct { int32_t len; char d[3]; } s824 = { 2, { 45,45,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t825 = tn_arr_new(3, 8, 83886127);
#else
tn_arr * t825 = tn_arr_new(3, 4, 83886127);
#endif
((tn_str * *)t825->p)[0] = ((tn_str *)&s823);
((tn_str * *)t825->p)[1] = ((tn_str *)&s824);
((tn_str * *)t825->p)[2] = v1;
t820 = t825;
break;
}
default: {
static const struct { int32_t len; char d[8]; } s826 = { 7, { 115,112,100,45,115,97,121,0 } };
static const struct { int32_t len; char d[3]; } s827 = { 2, { 45,108,0 } };
static const struct { int32_t len; char d[3]; } s828 = { 2, { 45,45,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t829 = tn_arr_new(5, 8, 83886127);
#else
tn_arr * t829 = tn_arr_new(5, 4, 83886127);
#endif
((tn_str * *)t829->p)[0] = ((tn_str *)&s826);
((tn_str * *)t829->p)[1] = ((tn_str *)&s827);
((tn_str * *)t829->p)[2] = v2;
((tn_str * *)t829->p)[3] = ((tn_str *)&s828);
((tn_str * *)t829->p)[4] = v1;
t820 = t829;
break;
}
}
uint8_t t830 = f__run(v0, t820, 0);
return t830;
}
static void f_stop_speech_linux(tn_arr * v0) {
char *mark = tn_mark();
static const struct { int32_t len; char d[8]; } s831 = { 7, { 115,112,100,45,115,97,121,0 } };
static const struct { int32_t len; char d[3]; } s832 = { 2, { 45,67,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t833 = tn_arr_new(2, 8, 83886130);
#else
tn_arr * t833 = tn_arr_new(2, 4, 83886130);
#endif
((tn_str * *)t833->p)[0] = ((tn_str *)&s831);
((tn_str * *)t833->p)[1] = ((tn_str *)&s832);
uint8_t t834 = f__run(v0, t833, 0);
tn_release(mark);
}
static inline int32_t f__v6_family(void) { return x_nemi_system_v6(); }
static inline uint8_t f__has_length(void) { return x_nemi_system_has_length() != 0; }
static inline int64_t f__socket(int32_t v0, uint8_t v1) { return x_nemi_system_socket(v0, v1); }
static inline uint8_t f__set_sockets(int64_t v0, int32_t v1, int32_t v2) { return x_nemi_system_set(v0, v1, v2) != 0; }
static inline uint8_t f__bind(int64_t v0, tn_arr * v1, int32_t v2) { return x_nemi_system_bind(v0, v1->p, v2) != 0; }
static inline uint8_t f__listen(int64_t v0, int32_t v1) { return x_nemi_system_listen(v0, v1) != 0; }
static inline uint8_t f__connect(int64_t v0, tn_arr * v1, int32_t v2) { return x_nemi_system_connect(v0, v1->p, v2) != 0; }
static inline int32_t f__connected(int64_t v0) { return x_nemi_system_connected(v0); }
static inline int64_t f__accept(int64_t v0, tn_arr * v1) { return x_nemi_system_accept(v0, v1->p); }
static inline int32_t f__send_to(int64_t v0, void * v1, int32_t v2, tn_arr * v3, int32_t v4) { return x_nemi_system_send_to(v0, v1, v2, v3->p, v4); }
static inline int32_t f__recv_from(int64_t v0, void * v1, int32_t v2, tn_arr * v3) { return x_nemi_system_recv_from(v0, v1, v2, v3->p); }
static inline int32_t f__send(int64_t v0, void * v1, int32_t v2) { return x_nemi_system_send(v0, v1, v2); }
static inline int32_t f__recv(int64_t v0, void * v1, int32_t v2) { return x_nemi_system_recv(v0, v1, v2); }
static inline uint8_t f__name_sockets(int64_t v0, tn_arr * v1) { return x_nemi_system_name(v0, v1->p) != 0; }
static void f_close_sockets(int64_t v0) { x_nemi_system_close(v0); }
static inline int32_t f__print(int32_t v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4) { return x_nemi_system_print(v0, v1->p, v2, v3->p, v4); }
static void * f__look_up(tn_str * v0, tn_str * v1, uint8_t v2) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); char b1[64]; char *s1 = tn_cstr_at(v1, b1, 1); return x_nemi_system_look_up(s0, s1, v2); }
static inline int32_t f__found(void * v0, int32_t v1, tn_arr * v2) { return x_nemi_system_found(v0, v1, v2->p); }
static void f__forget(void * v0) { x_nemi_system_forget(v0); }
static inline int32_t f__subnets(int64_t v0, tn_arr * v1, int32_t v2) { return x_nemi_system_subnets(v0, v1->p, v2); }
static inline int32_t f_family(tn_arr * v0) {
int32_t t835;
uint8_t t836 = f__has_length();
uint8_t t837 = t836;
switch (t837) {
case INT64_C(1):
{
int64_t t838 = (int64_t)1;
if (__builtin_expect((uint64_t)t838 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663345, t838, v0->len);
int32_t t839 = ((tn_u8 *)v0->p)[t838];
t835 = t839;
break;
}
default: {
int64_t t840 = (int64_t)0;
if (__builtin_expect((uint64_t)t840 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663345, t840, v0->len);
int32_t t841 = ((tn_u8 *)v0->p)[t840];
int64_t t842 = (int64_t)1;
if (__builtin_expect((uint64_t)t842 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663345, t842, v0->len);
int32_t t843 = ((tn_u8 *)v0->p)[t842];
t835 = (t841 | ((int32_t)((uint32_t)t843 << (8 & 31))));
break;
}
}
return t835;
}
static void f__put_family(tn_arr * v0, int32_t v1, int32_t v2) {
uint8_t t844 = f__has_length();
if (t844) {
int64_t t845 = (int64_t)0;
if (__builtin_expect((uint8_t)v2 != v2, 0)) tn_panic(17, 100663349, v2, 1);
if (__builtin_expect((uint64_t)t845 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663349, t845, v0->len);
((tn_u8 *)v0->p)[t845] = v2;
int64_t t846 = (int64_t)1;
if (__builtin_expect((uint8_t)v1 != v1, 0)) tn_panic(17, 100663350, v1, 1);
if (__builtin_expect((uint64_t)t846 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663350, t846, v0->len);
((tn_u8 *)v0->p)[t846] = v1;
} else {
int64_t t847 = (int64_t)0;
if (__builtin_expect((uint8_t)v1 != v1, 0)) tn_panic(17, 100663352, v1, 1);
if (__builtin_expect((uint64_t)t847 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663352, t847, v0->len);
((tn_u8 *)v0->p)[t847] = v1;
int64_t t848 = (int64_t)1;
if (__builtin_expect((uint64_t)t848 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663353, t848, v0->len);
((tn_u8 *)v0->p)[t848] = 0;
}
}
static inline int32_t f__port(tn_arr * v0) {
int64_t t849 = (int64_t)2;
if (__builtin_expect((uint64_t)t849 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663357, t849, v0->len);
int32_t t850 = ((tn_u8 *)v0->p)[t849];
int64_t t851 = ((int64_t)2 + (int64_t)1);
if (__builtin_expect((uint64_t)t851 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663357, t851, v0->len);
int32_t t852 = ((tn_u8 *)v0->p)[t851];
return (((int32_t)((uint32_t)t850 << (8 & 31))) | t852);
}
static tn_arr * f__own(int32_t v0, int32_t v1, uint8_t v2) {
tn_arr * v3;
tn_arr * t853 = tn_arr_fill(128, &(uint8_t){ 0 }, 1, 100663361);
v3 = t853;
int32_t t854 = f_size(v0);
f__put_family(v3, v0, t854);
int64_t t855 = (int64_t)2;
if (__builtin_expect((uint64_t)t855 >= (uint64_t)v3->len, 0)) tn_panic(1, 100663363, t855, v3->len);
((tn_u8 *)v3->p)[t855] = ((v1 >> (8 & 31)) & 255);
int64_t t856 = ((int64_t)2 + (int64_t)1);
if (__builtin_expect((uint64_t)t856 >= (uint64_t)v3->len, 0)) tn_panic(1, 100663364, t856, v3->len);
((tn_u8 *)v3->p)[t856] = (v1 & 255);
uint8_t t857 = v2;
if (t857) {
t857 = (v0 == 2);
}
if (t857) {
int64_t t858 = (int64_t)4;
if (__builtin_expect((uint64_t)t858 >= (uint64_t)v3->len, 0)) tn_panic(1, 100663366, t858, v3->len);
((tn_u8 *)v3->p)[t858] = 127;
int64_t t859 = ((int64_t)4 + (int64_t)3);
if (__builtin_expect((uint64_t)t859 >= (uint64_t)v3->len, 0)) tn_panic(1, 100663367, t859, v3->len);
((tn_u8 *)v3->p)[t859] = 1;
}
return v3;
}
static inline int32_t f_size(int32_t v0) {
int32_t t860;
uint8_t t861 = (v0 == 2);
switch (t861) {
case INT64_C(1):
{
t860 = 16;
break;
}
default: {
int32_t t862;
int32_t t863 = f__v6_family();
uint8_t t864 = (v0 == t863);
switch (t864) {
case INT64_C(1):
{
t862 = 28;
break;
}
default: {
t862 = 0;
break;
}
}
t860 = t862;
break;
}
}
return t860;
}
static inline int32_t f__write(tn_arr * v0, int32_t v1, tn_str * v2) {
int32_t v3;
int32_t t865 = v2->len;
int32_t t866 = t865;
int64_t l867 = v0->len; void *d867 = v0->p;
int64_t t868 = v1;
int64_t t869 = INT64_C(0) + t868;
if (__builtin_expect_with_probability(tn_fits_int(t869, 0, t866) && tn_fits(t869, 0, t866, l867), 1, 1.0)) {
for (v3 = 0; v3 < t866; v3++) { 
int64_t t871 = ((int64_t)v1 + (int64_t)v3);
int64_t t872 = (int64_t)v3;
if (__builtin_expect((uint64_t)t872 >= (uint64_t)v2->len, 0)) tn_panic(1, 100663375, t872, v2->len);
int32_t t873 = (uint8_t)v2->d[t872];
((tn_u8 *)d867)[t871] = t873;
}
} else {
for (v3 = 0; v3 < t866; v3++) { 
int32_t t875; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t875), 0)) tn_panic(217, 100663375, 0, 0);
int64_t t876 = (int64_t)t875;
int64_t t877 = (int64_t)v3;
if (__builtin_expect((uint64_t)t877 >= (uint64_t)v2->len, 0)) tn_panic(1, 100663375, t877, v2->len);
int32_t t878 = (uint8_t)v2->d[t877];
if (__builtin_expect((uint64_t)t876 >= (uint64_t)l867, 0)) tn_panic(1, 100663375, t876, l867);
((tn_u8 *)d867)[t876] = t878;
}

}

int32_t t879 = v2->len;
int32_t t880; if (__builtin_expect(__builtin_add_overflow(v1, t879, &t880), 0)) tn_panic(217, 100663376, 0, 0);
return t880;
}
static inline int32_t f_text_sockets(tn_arr * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
tn_arr * v4;
int32_t v5;
int32_t v6;
int32_t t881 = f_family(v0);
v2 = t881;
if ((v2 == 2)) {
int32_t t882 = v1->len;
int32_t t883 = f__print(v2, v0, 4, v1, t882);
v3 = t883;
static const struct { int32_t len; char d[2]; } s884 = { 1, { 58,0 } };
int32_t t885 = f__port(v0);
_Alignas(8) char b886[72];
tn_str * t887 = tn_str_int_at(b886, t885);
tn_str * t888 = tn_concat(((tn_str *)&s884), t887);
int32_t t889 = f__write(v1, v3, t888);
return t889;
}
int32_t t890 = f__v6_family();
if ((v2 == t890)) {
tn_arr * t891 = tn_arr_fill(64, &(uint8_t){ 0 }, 1, 100663387);
v4 = t891;
int32_t t892 = v4->len;
int32_t t893 = f__print(v2, v0, 8, v4, t892);
v5 = t893;
int64_t t894 = (int64_t)0;
if (__builtin_expect((uint64_t)t894 >= (uint64_t)v1->len, 0)) tn_panic(1, 100663389, t894, v1->len);
((tn_u8 *)v1->p)[t894] = 91;
int32_t t895 = v5;
int64_t l896 = v1->len; void *d896 = v1->p;
int64_t l897 = v4->len; void *d897 = v4->p;
int64_t t898 = 1;
int64_t t899 = INT64_C(0) + t898;
if (__builtin_expect_with_probability(tn_fits(t899, 0, t895, l896) && tn_fits(INT64_C(0), 0, t895, l897), 1, 1.0)) {
for (v6 = 0; v6 < t895; v6++) { 
int64_t t901 = ((int64_t)1 + (int64_t)v6);
int32_t t902 = ((tn_u8 *)d897)[(int64_t)v6];
((tn_u8 *)d896)[t901] = t902;
}
} else {
for (v6 = 0; v6 < t895; v6++) { 
int64_t t904 = ((int64_t)1 + (int64_t)v6);
int64_t t905 = (int64_t)v6;
if (__builtin_expect((uint64_t)t905 >= (uint64_t)l897, 0)) tn_panic(1, 100663390, t905, l897);
int32_t t906 = ((tn_u8 *)d897)[t905];
if (__builtin_expect((uint64_t)t904 >= (uint64_t)l896, 0)) tn_panic(1, 100663390, t904, l896);
((tn_u8 *)d896)[t904] = t906;
}

}

int32_t t907; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t907), 0)) tn_panic(217, 100663391, 0, 0);
static const struct { int32_t len; char d[3]; } s908 = { 2, { 93,58,0 } };
int32_t t909 = f__port(v0);
_Alignas(8) char b910[72];
tn_str * t911 = tn_str_int_at(b910, t909);
tn_str * t912 = tn_concat(((tn_str *)&s908), t911);
int32_t t913 = f__write(v1, t907, t912);
return t913;
}
static const struct { int32_t len; char d[2]; } s914 = { 1, { 63,0 } };
int32_t t915 = f__write(v1, 0, ((tn_str *)&s914));
return t915;
}
static inline int32_t f_resolve(tn_str * v0, int32_t v1, uint8_t v2, tn_arr * v3) {
tn_str * v4;
void * v5;
int32_t v6;
int32_t v7;
char *mark = tn_mark();
tn_str * t916 = tn_str_int(v1);
v4 = t916;
void * t917 = f__look_up(v0, v4, 1);
v5 = t917;
uint8_t t918 = f_is_null(v5);
if (t918) {
void * t919 = f__look_up(v0, v4, 0);
v5 = t919;
}
uint8_t t920 = f_is_null(v5);
if (t920) {
int32_t t921 = 0;
tn_release(mark); return t921;
}
v6 = 0;
int32_t t922 = f__found(v5, 0, v3);
v7 = t922;
for (;;) { 
uint8_t t923 = v2;
if (t923) {
t923 = (v7 > 0);
}
uint8_t t924 = t923;
if (t924) {
int32_t t925 = f_family(v3);
t924 = (t925 != 2);
}
if (!t924) break;
int32_t t927; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t927), 0)) tn_panic(217, 100663406, 0, 0);
v6 = t927;
int32_t t928 = f__found(v5, v6, v3);
v7 = t928;
}


if ((v7 == 0)) {
int32_t t929 = f__found(v5, 0, v3);
v7 = t929;
}
f__forget(v5);
int32_t t930 = v7;
tn_release(mark); return t930;
}
static inline int64_t f__udp(int32_t v0, int32_t v1, uint8_t v2) {
int64_t v3;
char *mark = tn_mark();
int64_t t931 = f__socket(v0, 0);
v3 = t931;
if ((v3 < INT64_C(0))) {
int64_t t932 = INT64_C(-1);
tn_release(mark); return t932;
}
if ((v0 != 2)) {
uint8_t t933 = f__set_sockets(v3, 0, 1);
}
tn_arr * t934 = f__own(v0, v1, v2);
int32_t t935 = f_size(v0);
uint8_t t936 = f__bind(v3, t934, t935);
if ((!t936)) {
f_close_sockets(v3);
int64_t t937 = INT64_C(-1);
tn_release(mark); return t937;
}
uint8_t t938 = f__set_sockets(v3, 1, 1048576);
uint8_t t939 = f__set_sockets(v3, 5, 1);
int64_t t940 = v3;
tn_release(mark); return t940;
}
static inline int64_t f_udp_open(int32_t v0, int32_t v1, uint8_t v2, uint8_t v3) {
int32_t v4;
int64_t v5;
int32_t t941 = f__v6_family();
v4 = t941;
v5 = INT64_C(-1);
uint8_t t942 = v2;
if (!t942) {
t942 = (v1 == 2);
}
if (t942) {
int64_t t943 = f__udp(2, v0, v2);
v5 = t943;
} else {
if ((v1 == v4)) {
int64_t t944 = f__udp(v4, v0, 0);
v5 = t944;
} else {
int64_t t945 = f__udp(v4, v0, 0);
v5 = t945;
if ((v5 < INT64_C(0))) {
int64_t t946 = f__udp(2, v0, 0);
v5 = t946;
}
}
}
uint8_t t947 = (v5 >= INT64_C(0));
if (t947) {
t947 = v3;
}
uint8_t t948 = t947;
if (t948) {
uint8_t t949 = f__set_sockets(v5, 2, 1);
t948 = (!t949);
}
if (t948) {
f_close_sockets(v5);
return INT64_C(-1);
}
return v5;
}
static inline uint8_t f_udp_send(int64_t v0, uint8_t v1, tn_arr * v2, void * v3, int32_t v4) {
int32_t v5;
tn_arr * v6;
int32_t v7;
char *mark = tn_mark();
int32_t t950 = f_family(v2);
v5 = t950;
uint8_t t951 = (!v1);
if (!t951) {
t951 = (v5 != 2);
}
if (t951) {
int32_t t952 = f_size(v5);
int32_t t953 = f__send_to(v0, v3, v4, v2, t952);
uint8_t t954 = (t953 == v4);
tn_release(mark); return t954;
}
tn_arr * t955 = tn_arr_fill(28, &(uint8_t){ 0 }, 1, 100663447);
v6 = t955;
int32_t t956 = f__v6_family();
f__put_family(v6, t956, 28);
int64_t t957 = (int64_t)2;
int64_t t958 = (int64_t)2;
if (__builtin_expect((uint64_t)t958 >= (uint64_t)v2->len, 0)) tn_panic(1, 100663449, t958, v2->len);
int32_t t959 = ((tn_u8 *)v2->p)[t958];
if (__builtin_expect((uint64_t)t957 >= (uint64_t)v6->len, 0)) tn_panic(1, 100663449, t957, v6->len);
((tn_u8 *)v6->p)[t957] = t959;
int64_t t960 = ((int64_t)2 + (int64_t)1);
int64_t t961 = ((int64_t)2 + (int64_t)1);
if (__builtin_expect((uint64_t)t961 >= (uint64_t)v2->len, 0)) tn_panic(1, 100663450, t961, v2->len);
int32_t t962 = ((tn_u8 *)v2->p)[t961];
if (__builtin_expect((uint64_t)t960 >= (uint64_t)v6->len, 0)) tn_panic(1, 100663450, t960, v6->len);
((tn_u8 *)v6->p)[t960] = t962;
int64_t t963 = ((int64_t)8 + (int64_t)10);
if (__builtin_expect((uint64_t)t963 >= (uint64_t)v6->len, 0)) tn_panic(1, 100663451, t963, v6->len);
((tn_u8 *)v6->p)[t963] = 255;
int64_t t964 = ((int64_t)8 + (int64_t)11);
if (__builtin_expect((uint64_t)t964 >= (uint64_t)v6->len, 0)) tn_panic(1, 100663452, t964, v6->len);
((tn_u8 *)v6->p)[t964] = 255;
int64_t l965 = v6->len; void *d965 = v6->p;
int64_t l966 = v2->len; void *d966 = v2->p;
int64_t t967 = 8;
int64_t t968 = 12;
int64_t t969 = t967 + t968;
int64_t t970 = INT64_C(0) + t969;
int64_t t971 = 4;
int64_t t972 = INT64_C(0) + t971;
if (__builtin_expect_with_probability(tn_fits(t970, 0, 4, l965) && tn_fits(t972, 0, 4, l966), 1, 1.0)) {
for (v7 = 0; v7 < 4; v7++) { 
int64_t t974 = (((int64_t)8 + (int64_t)12) + (int64_t)v7);
int32_t t975 = ((tn_u8 *)d966)[((int64_t)4 + (int64_t)v7)];
((tn_u8 *)d965)[t974] = t975;
}
} else {
for (v7 = 0; v7 < 4; v7++) { 
int64_t t977 = (((int64_t)8 + (int64_t)12) + (int64_t)v7);
int64_t t978 = ((int64_t)4 + (int64_t)v7);
if (__builtin_expect((uint64_t)t978 >= (uint64_t)l966, 0)) tn_panic(1, 100663453, t978, l966);
int32_t t979 = ((tn_u8 *)d966)[t978];
if (__builtin_expect((uint64_t)t977 >= (uint64_t)l965, 0)) tn_panic(1, 100663453, t977, l965);
((tn_u8 *)d965)[t977] = t979;
}

}

int32_t t980 = f__send_to(v0, v3, v4, v6, 28);
uint8_t t981 = (t980 == v4);
tn_release(mark); return t981;
}
static inline uint8_t f_udp_broadcast(int64_t v0, uint8_t v1, tn_arr * v2, void * v3, int32_t v4) {
int32_t v5;
tn_arr * v6;
int32_t v7;
tn_arr * v8;
uint8_t v9;
int32_t v10;
int64_t v11;
int64_t v12;
int32_t v13;
int64_t v14;
int64_t v15;
tn_arr * v16;
int32_t v17;
int32_t v18;
int32_t t982 = f_family(v2);
if ((t982 != 2)) {
return 0;
}
int64_t l983 = v2->len; void *d983 = v2->p;
int64_t t984 = 4;
int64_t t985 = INT64_C(0) + t984;
if (__builtin_expect_with_probability(tn_fits(t985, 0, 4, l983), 1, 1.0)) {
for (v5 = 0; v5 < 4; v5++) { 
int32_t t987 = ((tn_u8 *)d983)[((int64_t)4 + (int64_t)v5)];
if ((t987 != 255)) {
uint8_t t988 = f_udp_send(v0, v1, v2, v3, v4);
return t988;
}
}
} else {
for (v5 = 0; v5 < 4; v5++) { 
int64_t t990 = ((int64_t)4 + (int64_t)v5);
if (__builtin_expect((uint64_t)t990 >= (uint64_t)l983, 0)) tn_panic(1, 100663460, t990, l983);
int32_t t991 = ((tn_u8 *)d983)[t990];
if ((t991 != 255)) {
uint8_t t992 = f_udp_send(v0, v1, v2, v3, v4);
return t992;
}
}

}

tn_arr * t993 = tn_arr_fill((1024 * 8), &(uint8_t){ 0 }, 1, 100663461);
v6 = t993;
int32_t t994 = f__subnets(v0, v6, 1024);
v7 = t994;
tn_arr * t995 = tn_arr_new(0, 8, 100663463);
v8 = t995;
v9 = 0;
int32_t t996 = v7;
tn_side sv0; tn_side_enter(&sv0);
char *m997 = tn_mark();
{
for (v10 = 0; v10 < t996; v10++) { tn_release(m997);
v11 = INT64_C(0);
v12 = INT64_C(0);
int64_t l999 = v6->len; void *d999 = v6->p;
int64_t t1000 = v10;
int64_t t1001 = 8;
int64_t t1002 = t1000 * t1001;
int64_t t1003 = INT64_C(0) + t1002;
int64_t t1004 = v10;
int64_t t1005 = 8;
int64_t t1006 = t1004 * t1005;
int64_t t1007 = 4;
int64_t t1008 = t1006 + t1007;
int64_t t1009 = INT64_C(0) + t1008;
if (__builtin_expect_with_probability(t1002 == (int32_t)t1002 && tn_fits_int(t1003, 0, 4) && tn_fits(t1003, 0, 4, l999) && t1006 == (int32_t)t1006 && t1008 == (int32_t)t1008 && tn_fits_int(t1009, 0, 4) && tn_fits(t1009, 0, 4, l999), 1, 1.0)) {
for (v13 = 0; v13 < 4; v13++) { 
int32_t t1011 = ((tn_u8 *)d999)[(((int64_t)v10 * (int64_t)8) + (int64_t)v13)];
v11 = (((int64_t)((uint64_t)v11 << (8 & 63))) | ((int64_t)((int64_t)t1011)));
int32_t t1012 = ((tn_u8 *)d999)[((((int64_t)v10 * (int64_t)8) + (int64_t)4) + (int64_t)v13)];
v12 = (((int64_t)((uint64_t)v12 << (8 & 63))) | ((int64_t)((int64_t)t1012)));
}
} else {
for (v13 = 0; v13 < 4; v13++) { 
int32_t t1014; if (__builtin_expect(__builtin_mul_overflow(v10, 8, &t1014), 0)) tn_panic(217, 100663469, 0, 0);
int32_t t1015; if (__builtin_expect(__builtin_add_overflow(t1014, v13, &t1015), 0)) tn_panic(217, 100663469, 0, 0);
int64_t t1016 = (int64_t)t1015;
if (__builtin_expect((uint64_t)t1016 >= (uint64_t)l999, 0)) tn_panic(1, 100663469, t1016, l999);
int32_t t1017 = ((tn_u8 *)d999)[t1016];
v11 = (((int64_t)((uint64_t)v11 << (8 & 63))) | ((int64_t)((int64_t)t1017)));
int32_t t1018; if (__builtin_expect(__builtin_mul_overflow(v10, 8, &t1018), 0)) tn_panic(217, 100663470, 0, 0);
int32_t t1019; if (__builtin_expect(__builtin_add_overflow(t1018, 4, &t1019), 0)) tn_panic(217, 100663470, 0, 0);
int32_t t1020; if (__builtin_expect(__builtin_add_overflow(t1019, v13, &t1020), 0)) tn_panic(217, 100663470, 0, 0);
int64_t t1021 = (int64_t)t1020;
if (__builtin_expect((uint64_t)t1021 >= (uint64_t)l999, 0)) tn_panic(1, 100663470, t1021, l999);
int32_t t1022 = ((tn_u8 *)d999)[t1021];
v12 = (((int64_t)((uint64_t)v12 << (8 & 63))) | ((int64_t)((int64_t)t1022)));
}

}

v14 = (INT64_C(4294967295) - v12);
uint8_t t1023 = (v14 <= INT64_C(1));
if (!t1023) {
t1023 = (v12 == INT64_C(0));
}
if (t1023) {
continue;
}
v15 = (v11 | v14);
uint8_t t1024 = tn_index_i64(v8, (int64_t)v15) >= 0;
if (t1024) {
continue;
}
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
((int64_t *)v8->p)[v8->len++] = v15;
tn_arr * t1025 = tn_arr_fill(128, &(uint8_t){ 0 }, 1, 100663477);
v16 = t1025;
int64_t l1026 = v16->len; void *d1026 = v16->p;
int64_t l1027 = v2->len; void *d1027 = v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 16, l1026) && tn_fits(INT64_C(0), 0, 16, l1027), 1, 1.0)) {
for (v17 = 0; v17 < 16; v17++) { 
int64_t t1029 = (int64_t)v17;
int32_t t1030 = ((tn_u8 *)d1027)[(int64_t)v17];
((tn_u8 *)d1026)[t1029] = t1030;
}
} else {
for (v17 = 0; v17 < 16; v17++) { 
int64_t t1032 = (int64_t)v17;
int64_t t1033 = (int64_t)v17;
if (__builtin_expect((uint64_t)t1033 >= (uint64_t)l1027, 0)) tn_panic(1, 100663478, t1033, l1027);
int32_t t1034 = ((tn_u8 *)d1027)[t1033];
if (__builtin_expect((uint64_t)t1032 >= (uint64_t)l1026, 0)) tn_panic(1, 100663478, t1032, l1026);
((tn_u8 *)d1026)[t1032] = t1034;
}

}

int64_t l1035 = v16->len; void *d1035 = v16->p;
int64_t t1036 = 4;
int64_t t1037 = INT64_C(0) + t1036;
if (__builtin_expect_with_probability(tn_fits(t1037, 0, 4, l1035), 1, 1.0)) {
for (v18 = 0; v18 < 4; v18++) { 
int64_t t1039 = ((int64_t)4 + (int64_t)v18);
((tn_u8 *)d1035)[t1039] = ((int32_t)((v15 >> ((24 - (v18 * 8)) & 63)) & INT64_C(255)));
}
} else {
for (v18 = 0; v18 < 4; v18++) { 
int64_t t1041 = ((int64_t)4 + (int64_t)v18);
if (__builtin_expect((uint64_t)t1041 >= (uint64_t)l1035, 0)) tn_panic(1, 100663479, t1041, l1035);
((tn_u8 *)d1035)[t1041] = ((int32_t)((v15 >> ((24 - (v18 * 8)) & 63)) & INT64_C(255)));
}

}

uint8_t t1042 = f_udp_send(v0, v1, v16, v3, v4);
if (t1042) {
v9 = 1;
}
}
tn_release(m997);
}
tn_side_exit(&sv0);
uint8_t t1043 = v9;
if (!t1043) {
uint8_t t1044 = f_udp_send(v0, v1, v2, v3, v4);
t1043 = t1044;
}
return t1043;
}
static inline int32_t f_udp_recv(int64_t v0, tn_arr * v1, void * v2, int32_t v3) {
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t t1045 = f__recv_from(v0, v2, v3, v1);
v4 = t1045;
if ((v4 < 0)) {
return (-1);
}
int32_t t1046 = f_family(v1);
v5 = t1046;
int32_t t1047 = f__v6_family();
if ((v5 != t1047)) {
int32_t t1048 = f_size(v5);
return (((int32_t)((uint32_t)v4 << (5 & 31))) | t1048);
}
uint8_t t1049 = f__is_v4(v1);
if (t1049) {
int64_t l1050 = v1->len; void *d1050 = v1->p;
int64_t t1051 = 4;
int64_t t1052 = INT64_C(0) + t1051;
int64_t t1053 = 8;
int64_t t1054 = 12;
int64_t t1055 = t1053 + t1054;
int64_t t1056 = INT64_C(0) + t1055;
if (__builtin_expect_with_probability(tn_fits(t1052, 0, 4, l1050) && tn_fits(t1056, 0, 4, l1050), 1, 1.0)) {
for (v6 = 0; v6 < 4; v6++) { 
int64_t t1058 = ((int64_t)4 + (int64_t)v6);
int32_t t1059 = ((tn_u8 *)d1050)[(((int64_t)8 + (int64_t)12) + (int64_t)v6)];
((tn_u8 *)d1050)[t1058] = t1059;
}
} else {
for (v6 = 0; v6 < 4; v6++) { 
int64_t t1061 = ((int64_t)4 + (int64_t)v6);
int64_t t1062 = (((int64_t)8 + (int64_t)12) + (int64_t)v6);
if (__builtin_expect((uint64_t)t1062 >= (uint64_t)l1050, 0)) tn_panic(1, 100663493, t1062, l1050);
int32_t t1063 = ((tn_u8 *)d1050)[t1062];
if (__builtin_expect((uint64_t)t1061 >= (uint64_t)l1050, 0)) tn_panic(1, 100663493, t1061, l1050);
((tn_u8 *)d1050)[t1061] = t1063;
}

}

f__put_family(v1, 2, 16);
int64_t l1064 = v1->len; void *d1064 = v1->p;
int32_t t1065 = (4 + 4);
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), t1065, 28, l1064), 1, 1.0)) {
for (v7 = t1065; v7 < 28; v7++) { 
int64_t t1067 = (int64_t)v7;
((tn_u8 *)d1064)[t1067] = 0;
}
} else {
for (v7 = t1065; v7 < 28; v7++) { 
int64_t t1069 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1069 >= (uint64_t)l1064, 0)) tn_panic(1, 100663495, t1069, l1064);
((tn_u8 *)d1064)[t1069] = 0;
}

}

return (((int32_t)((uint32_t)v4 << (5 & 31))) | 16);
}
return (((int32_t)((uint32_t)v4 << (5 & 31))) | 28);
}
static inline uint8_t f__is_v4(tn_arr * v0) {
int32_t v1;
int64_t l1070 = v0->len; void *d1070 = v0->p;
int64_t t1071 = 8;
int64_t t1072 = INT64_C(0) + t1071;
if (__builtin_expect_with_probability(tn_fits(t1072, 0, 10, l1070), 1, 1.0)) {
for (v1 = 0; v1 < 10; v1++) { 
int32_t t1074 = ((tn_u8 *)d1070)[((int64_t)8 + (int64_t)v1)];
if ((t1074 != 0)) {
return 0;
}
}
} else {
for (v1 = 0; v1 < 10; v1++) { 
int64_t t1076 = ((int64_t)8 + (int64_t)v1);
if (__builtin_expect((uint64_t)t1076 >= (uint64_t)l1070, 0)) tn_panic(1, 100663502, t1076, l1070);
int32_t t1077 = ((tn_u8 *)d1070)[t1076];
if ((t1077 != 0)) {
return 0;
}
}

}

int64_t t1078 = ((int64_t)8 + (int64_t)10);
if (__builtin_expect((uint64_t)t1078 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663503, t1078, v0->len);
int32_t t1079 = ((tn_u8 *)v0->p)[t1078];
uint8_t t1080 = (t1079 == 255);
if (t1080) {
int64_t t1081 = ((int64_t)8 + (int64_t)11);
if (__builtin_expect((uint64_t)t1081 >= (uint64_t)v0->len, 0)) tn_panic(1, 100663503, t1081, v0->len);
int32_t t1082 = ((tn_u8 *)v0->p)[t1081];
t1080 = (t1082 == 255);
}
return t1080;
}
static inline int32_t f_local_port(int64_t v0) {
tn_arr * v1;
tn_arr * t1083 = tn_arr_fill(128, &(uint8_t){ 0 }, 1, 100663507);
v1 = t1083;
int32_t t1084;
uint8_t t1085 = f__name_sockets(v0, v1);
uint8_t t1086 = t1085;
switch (t1086) {
case INT64_C(1):
{
int32_t t1087 = f__port(v1);
t1084 = t1087;
break;
}
default: {
t1084 = 0;
break;
}
}
return t1084;
}
static inline uint8_t f_is_v6(int64_t v0) {
tn_arr * v1;
char *mark = tn_mark();
tn_arr * t1088 = tn_arr_fill(128, &(uint8_t){ 0 }, 1, 100663512);
v1 = t1088;
uint8_t t1089 = f__name_sockets(v0, v1);
uint8_t t1090 = t1089;
if (t1090) {
int32_t t1091 = f_family(v1);
int32_t t1092 = f__v6_family();
t1090 = (t1091 == t1092);
}
uint8_t t1093 = t1090;
tn_release(mark); return t1093;
}
static inline int64_t f_tcp_connect(tn_arr * v0) {
int32_t v1;
int64_t v2;
int32_t t1094 = f_family(v0);
v1 = t1094;
int64_t t1095 = f__socket(v1, 1);
v2 = t1095;
if ((v2 < INT64_C(0))) {
return INT64_C(-1);
}
uint8_t t1096 = f__set_sockets(v2, 5, 1);
uint8_t t1097 = f__set_sockets(v2, 4, 1);
int32_t t1098 = f_size(v1);
uint8_t t1099 = f__connect(v2, v0, t1098);
if (t1099) {
return v2;
}
f_close_sockets(v2);
return INT64_C(-1);
}
static inline int32_t f_tcp_state(int64_t v0) {
int32_t t1100 = f__connected(v0);
return t1100;
}
static inline int32_t f_tcp_send(int64_t v0, void * v1, int32_t v2) {
int32_t t1101 = f__send(v0, v1, v2);
int32_t t1102 = f__progress(t1101);
return t1102;
}
static inline int32_t f_tcp_recv(int64_t v0, void * v1, int32_t v2) {
int32_t v3;
int32_t t1103 = f__recv(v0, v1, v2);
v3 = t1103;
int32_t t1104;
uint8_t t1105 = (v3 == 0);
switch (t1105) {
case INT64_C(1):
{
t1104 = (-1);
break;
}
default: {
int32_t t1106 = f__progress(v3);
t1104 = t1106;
break;
}
}
return t1104;
}
static inline int32_t f__progress(int32_t v0) {
int32_t t1107;
uint8_t t1108 = (v0 == (-1));
switch (t1108) {
case INT64_C(1):
{
t1107 = 0;
break;
}
default: {
int32_t t1109;
uint8_t t1110 = (v0 < 0);
switch (t1110) {
case INT64_C(1):
{
t1109 = (-1);
break;
}
default: {
t1109 = v0;
break;
}
}
t1107 = t1109;
break;
}
}
return t1107;
}
static inline int64_t f_tcp_listen(int32_t v0, uint8_t v1) {
int64_t v2;
if ((!v1)) {
int32_t t1111 = f__v6_family();
int64_t t1112 = f__listener(t1111, v0, 0);
v2 = t1112;
if ((v2 >= INT64_C(0))) {
return v2;
}
}
int64_t t1113 = f__listener(2, v0, v1);
return t1113;
}
static inline int64_t f__listener(int32_t v0, int32_t v1, uint8_t v2) {
int64_t v3;
char *mark = tn_mark();
int64_t t1114 = f__socket(v0, 1);
v3 = t1114;
if ((v3 < INT64_C(0))) {
int64_t t1115 = INT64_C(-1);
tn_release(mark); return t1115;
}
uint8_t t1116 = f__set_sockets(v3, 3, 1);
if ((v0 != 2)) {
uint8_t t1117 = f__set_sockets(v3, 0, 1);
}
tn_arr * t1118 = f__own(v0, v1, v2);
int32_t t1119 = f_size(v0);
uint8_t t1120 = f__bind(v3, t1118, t1119);
uint8_t t1121 = (!t1120);
if (!t1121) {
uint8_t t1122 = f__listen(v3, 64);
t1121 = (!t1122);
}
if (t1121) {
f_close_sockets(v3);
int64_t t1123 = INT64_C(-1);
tn_release(mark); return t1123;
}
uint8_t t1124 = f__set_sockets(v3, 5, 1);
int64_t t1125 = v3;
tn_release(mark); return t1125;
}
static inline int64_t f_tcp_accept(int64_t v0, tn_arr * v1) {
int64_t v2;
int64_t t1126 = f__accept(v0, v1);
v2 = t1126;
if ((v2 < INT64_C(0))) {
return INT64_C(-1);
}
uint8_t t1127 = f__set_sockets(v2, 5, 1);
uint8_t t1128 = f__set_sockets(v2, 4, 1);
return v2;
}
static tn_arr * f__find_tls_openssl(void) {
int64_t v0;
int64_t v1;
tn_arr * v2;
int32_t v3;
int64_t v4;
static const struct { int32_t len; char d[15]; } s1129 = { 14, { 108,105,98,99,114,121,112,116,111,46,115,111,46,51,0 } };
static const struct { int32_t len; char d[17]; } s1130 = { 16, { 108,105,98,99,114,121,112,116,111,46,115,111,46,49,46,49,0 } };
static const struct { int32_t len; char d[13]; } s1131 = { 12, { 108,105,98,99,114,121,112,116,111,46,115,111,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t1132 = tn_arr_new(3, 8, 117440600);
#else
tn_arr * t1132 = tn_arr_new(3, 4, 117440600);
#endif
((tn_str * *)t1132->p)[0] = ((tn_str *)&s1129);
((tn_str * *)t1132->p)[1] = ((tn_str *)&s1130);
((tn_str * *)t1132->p)[2] = ((tn_str *)&s1131);
int64_t t1133 = f_library(t1132);
v0 = t1133;
static const struct { int32_t len; char d[12]; } s1134 = { 11, { 108,105,98,115,115,108,46,115,111,46,51,0 } };
static const struct { int32_t len; char d[14]; } s1135 = { 13, { 108,105,98,115,115,108,46,115,111,46,49,46,49,0 } };
static const struct { int32_t len; char d[10]; } s1136 = { 9, { 108,105,98,115,115,108,46,115,111,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t1137 = tn_arr_new(3, 8, 117440601);
#else
tn_arr * t1137 = tn_arr_new(3, 4, 117440601);
#endif
((tn_str * *)t1137->p)[0] = ((tn_str *)&s1134);
((tn_str * *)t1137->p)[1] = ((tn_str *)&s1135);
((tn_str * *)t1137->p)[2] = ((tn_str *)&s1136);
int64_t t1138 = f_library(t1137);
v1 = t1138;
tn_arr * t1139 = tn_arr_new(0, 8, 117440602);
v2 = t1139;
uint8_t t1140 = (v0 == INT64_C(0));
if (!t1140) {
t1140 = (v1 == INT64_C(0));
}
if (t1140) {
return v2;
}
S_0globals * t1141 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1142 = t1141->f2;
int32_t t1143 = t1142->len;
int32_t t1144 = t1143;
tn_side sv0; tn_side_enter(&sv0);
char *m1145 = tn_mark();
{
for (v3 = 0; v3 < t1144; v3++) { tn_release(m1145);
int64_t t1147;
uint8_t t1148 = (v3 < 25);
switch (t1148) {
case INT64_C(1):
{
t1147 = v1;
break;
}
default: {
t1147 = v0;
break;
}
}
S_0globals * t1149 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1150 = t1149->f2;
int64_t t1151 = (int64_t)v3;
if (__builtin_expect((uint64_t)t1151 >= (uint64_t)t1150->len, 0)) tn_panic(1, 117440605, t1151, t1150->len);
tn_str * t1152 = ((tn_str * *)t1150->p)[t1151];
int64_t t1153 = f_symbol(t1147, t1152);
v4 = t1153;
if ((v4 == INT64_C(0))) {
tn_arr * t1154 = tn_arr_new_in(&sv0, 0, 8, 117440606);
tn_arr * t1155 = t1154;
tn_side_exit(&sv0);
return t1155;
}
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
((int64_t *)v2->p)[v2->len++] = v4;
}
tn_release(m1145);
}
tn_side_exit(&sv0);
return v2;
}
static inline uint8_t f_available(void) {
S_0globals * t1156 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1157 = t1156->f3;
int32_t t1158 = t1157->len;
return (t1158 > 0);
}
static inline int64_t f__call_tls_openssl(int32_t v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4) {
S_0globals * t1159 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1160 = t1159->f3;
int64_t t1161 = (int64_t)v0;
if (__builtin_expect((uint64_t)t1161 >= (uint64_t)t1160->len, 0)) tn_panic(1, 117440614, t1161, t1160->len);
int64_t t1162 = ((int64_t *)t1160->p)[t1161];
int64_t t1163 = f_call(t1162, v1, v2, v3, v4, INT64_C(0));
return t1163;
}
static inline int32_t f__int(int32_t v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4) {
S_0globals * t1164 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1165 = t1164->f3;
int64_t t1166 = (int64_t)v0;
if (__builtin_expect((uint64_t)t1166 >= (uint64_t)t1165->len, 0)) tn_panic(1, 117440616, t1166, t1165->len);
int64_t t1167 = ((int64_t *)t1165->p)[t1166];
int64_t t1168 = f_call(t1167, v1, v2, v3, v4, INT64_C(0));
int32_t t1169 = f_small(t1168);
return t1169;
}
static tn_str * f__last_error(void) {
tn_str * v0;
int64_t v1;
tn_arr * v2;
tn_str * v3;
int own0 = 0;
static const struct { int32_t len; char d[1]; } s1170 = { 0, { 0 } };
v0 = ((tn_str *)&s1170);
own0 = 0;
int64_t t1171 = f__call_tls_openssl(38, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
v1 = t1171;
tn_side sv0; tn_side_enter(&sv0);
char *m1172 = tn_mark();
for (;;) { tn_release(m1172);
if (!(v1 != INT64_C(0))) break;
tn_arr * t1174 = tn_arr_fill(256, &(uint8_t){ 0 }, 1, 117440622);
v2 = t1174;
int64_t t1175 = f_at_bytes(v2);
int32_t t1176 = v2->len;
int64_t t1177 = f__call_tls_openssl(39, v1, t1175, ((int64_t)t1176), INT64_C(0));
int64_t t1178 = f_at_bytes(v2);
int32_t t1179 = v2->len;
tn_str * t1180 = f_from_text(t1178, t1179);
v3 = t1180;
tn_str * t1181;
static const struct { int32_t len; char d[1]; } s1182 = { 0, { 0 } };
uint8_t t1183 = ((uint8_t)tn_streq(v0, ((tn_str *)&s1182)));
switch (t1183) {
case INT64_C(1):
{
t1181 = v3;
break;
}
default: {
static const struct { int32_t len; char d[3]; } s1184 = { 2, { 59,32,0 } };
tn_str * t1185 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s1184), v3 }, 3);
t1181 = t1185;
break;
}
}
v0 = tn_set_in(v0, own0, t1181, &sv0); own0 = 1;
int64_t t1186 = f__call_tls_openssl(38, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
v1 = t1186;
}
tn_release(m1172);
tn_side_exit(&sv0);
tn_str * t1187;
static const struct { int32_t len; char d[1]; } s1188 = { 0, { 0 } };
uint8_t t1189 = ((uint8_t)tn_streq(v0, ((tn_str *)&s1188)));
switch (t1189) {
case INT64_C(1):
{
static const struct { int32_t len; char d[18]; } s1190 = { 17, { 117,110,107,110,111,119,110,32,84,76,83,32,101,114,114,111,114,0 } };
t1187 = ((tn_str *)&s1190);
break;
}
default: {
own0 = 0;
t1187 = v0;
break;
}
}
return t1187;
}
static inline uint8_t f__fail_tls_openssl(tn_arr * v0, void * v1, tn_str * v2) {
((void (*)(void *, tn_str *))*(void **)v1)(v1, v2);
int64_t t1191 = (int64_t)4;
if (__builtin_expect((uint64_t)t1191 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440633, t1191, v0->len);
((int64_t *)v0->p)[t1191] = INT64_C(3);
return 0;
}
static tn_arr * f__wire(tn_arr * v0) {
tn_arr * v1;
tn_str * v2;
int32_t v3;
tn_arr * t1192 = tn_arr_new(0, 1, 117440639);
v1 = t1192;
tn_arr * t1193 = v0;
for (int64_t it1193 = 0; it1193 < t1193->len; it1193++) { 
v2 = ((tn_str * *)t1193->p)[it1193];
int32_t t1195 = v2->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = (t1195 & 255);
int32_t t1196 = v2->len;
int32_t t1197 = t1196;
{
for (v3 = 0; v3 < t1197; v3++) { 
int64_t t1199 = (int64_t)v3;
if (__builtin_expect((uint64_t)t1199 >= (uint64_t)v2->len, 0)) tn_panic(1, 117440642, t1199, v2->len);
int32_t t1200 = (uint8_t)v2->d[t1199];
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = t1200;
}

}

}


return v1;
}
static inline uint8_t f__start(tn_arr * v0, int32_t v1, void * v2) {
uint8_t t1201 = f_available();
if ((!t1201)) {
static const struct { int32_t len; char d[48]; } s1202 = { 47, { 79,112,101,110,83,83,76,32,40,108,105,98,115,115,108,46,115,111,46,51,32,47,32,108,105,98,115,115,108,46,115,111,46,49,46,49,41,32,110,111,116,32,102,111,117,110,100,0 } };
uint8_t t1203 = f__fail_tls_openssl(v0, v2, ((tn_str *)&s1202));
return t1203;
}
int64_t t1204 = (int64_t)0;
int64_t t1205 = f__call_tls_openssl(v1, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t1206 = f__call_tls_openssl(2, t1205, INT64_C(0), INT64_C(0), INT64_C(0));
if (__builtin_expect((uint64_t)t1204 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440649, t1204, v0->len);
((int64_t *)v0->p)[t1204] = t1206;
int64_t t1207 = (int64_t)0;
if (__builtin_expect((uint64_t)t1207 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440650, t1207, v0->len);
int64_t t1208 = ((int64_t *)v0->p)[t1207];
uint8_t t1209 = (t1208 != INT64_C(0));
if (!t1209) {
tn_str * t1210 = f__last_error();
uint8_t t1211 = f__fail_tls_openssl(v0, v2, t1210);
t1209 = t1211;
}
return t1209;
}
static inline uint8_t f__link(tn_arr * v0, void * v1) {
int64_t t1212 = (int64_t)1;
int64_t t1213 = (int64_t)0;
if (__builtin_expect((uint64_t)t1213 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440654, t1213, v0->len);
int64_t t1214 = ((int64_t *)v0->p)[t1213];
int64_t t1215 = f__call_tls_openssl(11, t1214, INT64_C(0), INT64_C(0), INT64_C(0));
if (__builtin_expect((uint64_t)t1212 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440654, t1212, v0->len);
((int64_t *)v0->p)[t1212] = t1215;
int64_t t1216 = (int64_t)2;
int64_t t1217 = f__call_tls_openssl(26, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t1218 = f__call_tls_openssl(25, t1217, INT64_C(0), INT64_C(0), INT64_C(0));
if (__builtin_expect((uint64_t)t1216 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440655, t1216, v0->len);
((int64_t *)v0->p)[t1216] = t1218;
int64_t t1219 = (int64_t)3;
int64_t t1220 = f__call_tls_openssl(26, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t1221 = f__call_tls_openssl(25, t1220, INT64_C(0), INT64_C(0), INT64_C(0));
if (__builtin_expect((uint64_t)t1219 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440656, t1219, v0->len);
((int64_t *)v0->p)[t1219] = t1221;
int64_t t1222 = (int64_t)1;
if (__builtin_expect((uint64_t)t1222 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440657, t1222, v0->len);
int64_t t1223 = ((int64_t *)v0->p)[t1222];
uint8_t t1224 = (t1223 == INT64_C(0));
if (!t1224) {
int64_t t1225 = (int64_t)2;
if (__builtin_expect((uint64_t)t1225 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440657, t1225, v0->len);
int64_t t1226 = ((int64_t *)v0->p)[t1225];
t1224 = (t1226 == INT64_C(0));
}
uint8_t t1227 = t1224;
if (!t1227) {
int64_t t1228 = (int64_t)3;
if (__builtin_expect((uint64_t)t1228 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440657, t1228, v0->len);
int64_t t1229 = ((int64_t *)v0->p)[t1228];
t1227 = (t1229 == INT64_C(0));
}
if (t1227) {
tn_str * t1230 = f__last_error();
uint8_t t1231 = f__fail_tls_openssl(v0, v1, t1230);
return t1231;
}
int64_t t1232 = (int64_t)2;
if (__builtin_expect((uint64_t)t1232 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440658, t1232, v0->len);
int64_t t1233 = ((int64_t *)v0->p)[t1232];
int64_t t1234 = f__call_tls_openssl(31, t1233, INT64_C(130), INT64_C(-1), INT64_C(0));
int64_t t1235 = (int64_t)1;
if (__builtin_expect((uint64_t)t1235 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440659, t1235, v0->len);
int64_t t1236 = ((int64_t *)v0->p)[t1235];
int64_t t1237 = (int64_t)2;
if (__builtin_expect((uint64_t)t1237 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440659, t1237, v0->len);
int64_t t1238 = ((int64_t *)v0->p)[t1237];
int64_t t1239 = (int64_t)3;
if (__builtin_expect((uint64_t)t1239 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440659, t1239, v0->len);
int64_t t1240 = ((int64_t *)v0->p)[t1239];
int64_t t1241 = f__call_tls_openssl(13, t1236, t1238, t1240, INT64_C(0));
return 1;
}
static inline uint8_t f__add_roots(tn_arr * v0, tn_str * v1) {
tn_arr * v2;
int64_t v3;
int64_t v4;
int32_t v5;
int64_t v6;
char *mark = tn_mark();
tn_arr * t1242 = f_text_native(v1);
v2 = t1242;
int64_t t1243 = f_at_bytes(v2);
int32_t t1244 = v1->len;
int64_t t1245 = f__call_tls_openssl(27, t1243, ((int64_t)t1244), INT64_C(0), INT64_C(0));
v3 = t1245;
int64_t t1246 = (int64_t)0;
if (__builtin_expect((uint64_t)t1246 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440666, t1246, v0->len);
int64_t t1247 = ((int64_t *)v0->p)[t1246];
int64_t t1248 = f__call_tls_openssl(7, t1247, INT64_C(0), INT64_C(0), INT64_C(0));
v4 = t1248;
v5 = 0;
int64_t t1249 = f__call_tls_openssl(32, v3, INT64_C(0), INT64_C(0), INT64_C(0));
v6 = t1249;
for (;;) { 
if (!(v6 != INT64_C(0))) break;
int64_t t1251 = f__call_tls_openssl(36, v4, v6, INT64_C(0), INT64_C(0));
int64_t t1252 = f__call_tls_openssl(34, v6, INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t1253; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t1253), 0)) tn_panic(217, 117440672, 0, 0);
v5 = t1253;
int64_t t1254 = f__call_tls_openssl(32, v3, INT64_C(0), INT64_C(0), INT64_C(0));
v6 = t1254;
}


int64_t t1255 = f__call_tls_openssl(28, v3, INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t1256 = f__call_tls_openssl(40, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
uint8_t t1257 = (v5 > 0);
tn_release(mark); return t1257;
}
static inline uint8_t f__is_number(tn_str * v0) {
uint8_t v1;
int32_t v2;
v1 = 1;
int32_t t1258 = v0->len;
int32_t t1259 = t1258;
{
for (v2 = 0; v2 < t1259; v2++) { 
int64_t t1261 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1261 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440683, t1261, v0->len);
int32_t t1262 = (uint8_t)v0->d[t1261];
if ((t1262 == 58)) {
return 1;
}
int64_t t1263 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1263 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440684, t1263, v0->len);
int32_t t1264 = (uint8_t)v0->d[t1263];
uint8_t t1265 = (t1264 != 46);
if (t1265) {
int64_t t1266 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1266 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440684, t1266, v0->len);
int32_t t1267 = (uint8_t)v0->d[t1266];
uint8_t t1268 = (t1267 < 48);
if (!t1268) {
int64_t t1269 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1269 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440684, t1269, v0->len);
int32_t t1270 = (uint8_t)v0->d[t1269];
t1268 = (t1270 > 57);
}
t1265 = t1268;
}
if (t1265) {
v1 = 0;
}
}

}

return v1;
}
static inline uint8_t f_client_tls_openssl(tn_arr * v0, tn_str * v1, uint8_t v2, tn_str * v3, tn_arr * v4, void * v5) {
tn_arr * v6;
tn_arr * v7;
uint8_t t1271 = f__start(v0, 0, v5);
if ((!t1271)) {
return 0;
}
int64_t t1272 = (int64_t)0;
if (__builtin_expect((uint64_t)t1272 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440692, t1272, v0->len);
int64_t t1273 = ((int64_t *)v0->p)[t1272];
int64_t t1274 = f__call_tls_openssl(4, t1273, INT64_C(123), INT64_C(771), INT64_C(0));
if (v2) {
int64_t t1275 = (int64_t)0;
if (__builtin_expect((uint64_t)t1275 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440694, t1275, v0->len);
int64_t t1276 = ((int64_t *)v0->p)[t1275];
int64_t t1277 = f__call_tls_openssl(5, t1276, INT64_C(1), INT64_C(0), INT64_C(0));
int64_t t1278 = (int64_t)0;
if (__builtin_expect((uint64_t)t1278 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440695, t1278, v0->len);
int64_t t1279 = ((int64_t *)v0->p)[t1278];
int64_t t1280 = f__call_tls_openssl(6, t1279, INT64_C(0), INT64_C(0), INT64_C(0));
static const struct { int32_t len; char d[1]; } s1281 = { 0, { 0 } };
uint8_t t1282 = ((uint8_t)!tn_streq(v3, ((tn_str *)&s1281)));
if (t1282) {
uint8_t t1283 = f__add_roots(v0, v3);
t1282 = (!t1283);
}
if (t1282) {
static const struct { int32_t len; char d[38]; } s1284 = { 37, { 84,108,115,67,111,110,102,105,103,58,58,99,97,80,101,109,32,104,111,108,100,115,32,110,111,32,99,101,114,116,105,102,105,99,97,116,101,0 } };
uint8_t t1285 = f__fail_tls_openssl(v0, v5, ((tn_str *)&s1284));
return t1285;
}
}
uint8_t t1286 = f__link(v0, v5);
if ((!t1286)) {
return 0;
}
int64_t t1287 = (int64_t)1;
if (__builtin_expect((uint64_t)t1287 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440699, t1287, v0->len);
int64_t t1288 = ((int64_t *)v0->p)[t1287];
int64_t t1289 = f__call_tls_openssl(14, t1288, INT64_C(0), INT64_C(0), INT64_C(0));
tn_arr * t1290 = f_text_native(v1);
v6 = t1290;
uint8_t t1291 = f__is_number(v1);
if ((!t1291)) {
int64_t t1292 = (int64_t)1;
if (__builtin_expect((uint64_t)t1292 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440701, t1292, v0->len);
int64_t t1293 = ((int64_t *)v0->p)[t1292];
int64_t t1294 = f_at_bytes(v6);
int64_t t1295 = f__call_tls_openssl(20, t1293, INT64_C(55), INT64_C(0), t1294);
}
uint8_t t1296 = v2;
if (t1296) {
int64_t t1297 = (int64_t)1;
if (__builtin_expect((uint64_t)t1297 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440702, t1297, v0->len);
int64_t t1298 = ((int64_t *)v0->p)[t1297];
int64_t t1299 = f_at_bytes(v6);
int32_t t1300 = f__int(21, t1298, t1299, INT64_C(0), INT64_C(0));
t1296 = (t1300 != 1);
}
if (t1296) {
static const struct { int32_t len; char d[30]; } s1301 = { 29, { 99,97,110,110,111,116,32,115,101,116,32,101,120,112,101,99,116,101,100,32,104,111,115,116,32,110,97,109,101,0 } };
uint8_t t1302 = f__fail_tls_openssl(v0, v5, ((tn_str *)&s1301));
return t1302;
}
int32_t t1303 = v4->len;
if ((t1303 > 0)) {
tn_arr * t1304 = f__wire(v4);
v7 = t1304;
int64_t t1305 = (int64_t)1;
if (__builtin_expect((uint64_t)t1305 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440705, t1305, v0->len);
int64_t t1306 = ((int64_t *)v0->p)[t1305];
int64_t t1307 = f_at_bytes(v7);
int32_t t1308 = v7->len;
int64_t t1309 = f__call_tls_openssl(22, t1306, t1307, ((int64_t)t1308), INT64_C(0));
}
return 1;
}
static inline uint8_t f_server(tn_arr * v0, tn_str * v1, tn_str * v2, tn_arr * v3, tn_arr * v4, void * v5) {
tn_arr * v6;
tn_arr * v7;
int64_t v8;
int64_t v9;
int64_t v10;
uint8_t v11;
tn_arr * v12;
int32_t v13;
uint8_t t1310 = f__start(v0, 1, v5);
if ((!t1310)) {
return 0;
}
tn_arr * t1311 = f_text_native(v1);
v6 = t1311;
tn_arr * t1312 = f_text_native(v2);
v7 = t1312;
int64_t t1313 = f_at_bytes(v6);
int32_t t1314 = v1->len;
int64_t t1315 = f__call_tls_openssl(27, t1313, ((int64_t)t1314), INT64_C(0), INT64_C(0));
v8 = t1315;
int64_t t1316 = f__call_tls_openssl(32, v8, INT64_C(0), INT64_C(0), INT64_C(0));
v9 = t1316;
int64_t t1317 = f__call_tls_openssl(28, v8, INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t1318 = f_at_bytes(v7);
int32_t t1319 = v2->len;
int64_t t1320 = f__call_tls_openssl(27, t1318, ((int64_t)t1319), INT64_C(0), INT64_C(0));
v8 = t1320;
int64_t t1321 = f__call_tls_openssl(33, v8, INT64_C(0), INT64_C(0), INT64_C(0));
v10 = t1321;
int64_t t1322 = f__call_tls_openssl(28, v8, INT64_C(0), INT64_C(0), INT64_C(0));
uint8_t t1323 = (v9 != INT64_C(0));
if (t1323) {
t1323 = (v10 != INT64_C(0));
}
uint8_t t1324 = t1323;
if (t1324) {
int64_t t1325 = (int64_t)0;
if (__builtin_expect((uint64_t)t1325 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440721, t1325, v0->len);
int64_t t1326 = ((int64_t *)v0->p)[t1325];
int32_t t1327 = f__int(8, t1326, v9, INT64_C(0), INT64_C(0));
t1324 = (t1327 == 1);
}
uint8_t t1328 = t1324;
if (t1328) {
int64_t t1329 = (int64_t)0;
if (__builtin_expect((uint64_t)t1329 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440721, t1329, v0->len);
int64_t t1330 = ((int64_t *)v0->p)[t1329];
int32_t t1331 = f__int(9, t1330, v10, INT64_C(0), INT64_C(0));
t1328 = (t1331 == 1);
}
v11 = t1328;
if ((v9 != INT64_C(0))) {
int64_t t1332 = f__call_tls_openssl(34, v9, INT64_C(0), INT64_C(0), INT64_C(0));
}
if ((v10 != INT64_C(0))) {
int64_t t1333 = f__call_tls_openssl(35, v10, INT64_C(0), INT64_C(0), INT64_C(0));
}
if ((!v11)) {
static const struct { int32_t len; char d[29]; } s1334 = { 28, { 98,97,100,32,115,101,114,118,101,114,32,99,101,114,116,105,102,105,99,97,116,101,47,107,101,121,58,32,0 } };
tn_str * t1335 = f__last_error();
tn_str * t1336 = tn_concat(((tn_str *)&s1334), t1335);
uint8_t t1337 = f__fail_tls_openssl(v0, v5, t1336);
return t1337;
}
tn_arr * t1338 = f__wire(v3);
v12 = t1338;
int32_t t1339 = v12->len;
uint8_t t1340 = (t1339 > 0);
if (t1340) {
int32_t t1341 = v12->len;
int32_t t1342; if (__builtin_expect(__builtin_add_overflow(t1341, 4, &t1342), 0)) tn_panic(217, 117440726, 0, 0);
int32_t t1343 = v4->len;
t1340 = (t1342 <= t1343);
}
if (t1340) {
int64_t t1344 = (int64_t)0;
int32_t t1345 = v12->len;
if (__builtin_expect((uint64_t)t1344 >= (uint64_t)v4->len, 0)) tn_panic(1, 117440727, t1344, v4->len);
((tn_u8 *)v4->p)[t1344] = (t1345 & 255);
int64_t t1346 = (int64_t)1;
int32_t t1347 = v12->len;
if (__builtin_expect((uint64_t)t1346 >= (uint64_t)v4->len, 0)) tn_panic(1, 117440728, t1346, v4->len);
((tn_u8 *)v4->p)[t1346] = ((t1347 >> (8 & 31)) & 255);
int64_t t1348 = (int64_t)2;
if (__builtin_expect((uint64_t)t1348 >= (uint64_t)v4->len, 0)) tn_panic(1, 117440729, t1348, v4->len);
((tn_u8 *)v4->p)[t1348] = 0;
int64_t t1349 = (int64_t)3;
if (__builtin_expect((uint64_t)t1349 >= (uint64_t)v4->len, 0)) tn_panic(1, 117440730, t1349, v4->len);
((tn_u8 *)v4->p)[t1349] = 0;
int32_t t1350 = v12->len;
int32_t t1351 = t1350;
int64_t l1352 = v4->len; void *d1352 = v4->p;
int64_t l1353 = v12->len; void *d1353 = v12->p;
int64_t t1354 = 4;
int64_t t1355 = INT64_C(0) + t1354;
if (__builtin_expect_with_probability(tn_fits_int(t1355, 0, t1351) && tn_fits(t1355, 0, t1351, l1352) && tn_fits(INT64_C(0), 0, t1351, l1353), 1, 1.0)) {
for (v13 = 0; v13 < t1351; v13++) { 
int64_t t1357 = ((int64_t)4 + (int64_t)v13);
int32_t t1358 = ((tn_u8 *)d1353)[(int64_t)v13];
((tn_u8 *)d1352)[t1357] = t1358;
}
} else {
for (v13 = 0; v13 < t1351; v13++) { 
int32_t t1360; if (__builtin_expect(__builtin_add_overflow(4, v13, &t1360), 0)) tn_panic(217, 117440731, 0, 0);
int64_t t1361 = (int64_t)t1360;
int64_t t1362 = (int64_t)v13;
if (__builtin_expect((uint64_t)t1362 >= (uint64_t)l1353, 0)) tn_panic(1, 117440731, t1362, l1353);
int32_t t1363 = ((tn_u8 *)d1353)[t1362];
if (__builtin_expect((uint64_t)t1361 >= (uint64_t)l1352, 0)) tn_panic(1, 117440731, t1361, l1352);
((tn_u8 *)d1352)[t1361] = t1363;
}

}

int64_t t1364 = (int64_t)0;
if (__builtin_expect((uint64_t)t1364 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440732, t1364, v0->len);
int64_t t1365 = ((int64_t *)v0->p)[t1364];
int64_t t1366 = f_picker();
int64_t t1367 = f_at_bytes(v4);
int64_t t1368 = f__call_tls_openssl(10, t1365, t1366, t1367, INT64_C(0));
}
uint8_t t1369 = f__link(v0, v5);
if ((!t1369)) {
return 0;
}
int64_t t1370 = (int64_t)1;
if (__builtin_expect((uint64_t)t1370 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440735, t1370, v0->len);
int64_t t1371 = ((int64_t *)v0->p)[t1370];
int64_t t1372 = f__call_tls_openssl(15, t1371, INT64_C(0), INT64_C(0), INT64_C(0));
return 1;
}
static void f_close_tls_openssl(tn_arr * v0) {
int64_t t1373 = (int64_t)1;
if (__builtin_expect((uint64_t)t1373 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440740, t1373, v0->len);
int64_t t1374 = ((int64_t *)v0->p)[t1373];
if ((t1374 != INT64_C(0))) {
int64_t t1375 = (int64_t)1;
if (__builtin_expect((uint64_t)t1375 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440740, t1375, v0->len);
int64_t t1376 = ((int64_t *)v0->p)[t1375];
int64_t t1377 = f__call_tls_openssl(12, t1376, INT64_C(0), INT64_C(0), INT64_C(0));
}
int64_t t1378 = (int64_t)0;
if (__builtin_expect((uint64_t)t1378 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440741, t1378, v0->len);
int64_t t1379 = ((int64_t *)v0->p)[t1378];
if ((t1379 != INT64_C(0))) {
int64_t t1380 = (int64_t)0;
if (__builtin_expect((uint64_t)t1380 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440741, t1380, v0->len);
int64_t t1381 = ((int64_t *)v0->p)[t1380];
int64_t t1382 = f__call_tls_openssl(3, t1381, INT64_C(0), INT64_C(0), INT64_C(0));
}
int64_t t1383 = (int64_t)1;
if (__builtin_expect((uint64_t)t1383 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440742, t1383, v0->len);
((int64_t *)v0->p)[t1383] = INT64_C(0);
int64_t t1384 = (int64_t)0;
if (__builtin_expect((uint64_t)t1384 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440743, t1384, v0->len);
((int64_t *)v0->p)[t1384] = INT64_C(0);
}
static void f_put(tn_arr * v0, void * v1, int32_t v2) {
if ((v2 > 0)) {
int64_t t1385 = (int64_t)2;
if (__builtin_expect((uint64_t)t1385 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440747, t1385, v0->len);
int64_t t1386 = ((int64_t *)v0->p)[t1385];
int64_t t1387 = f_at(v1);
int64_t t1388 = f__call_tls_openssl(30, t1386, t1387, ((int64_t)v2), INT64_C(0));
}
}
static inline int32_t f_take(tn_arr * v0, void * v1, int32_t v2) {
int32_t v3;
int64_t t1389 = (int64_t)3;
if (__builtin_expect((uint64_t)t1389 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440751, t1389, v0->len);
int64_t t1390 = ((int64_t *)v0->p)[t1389];
int64_t t1391 = f_at(v1);
int32_t t1392 = f__int(29, t1390, t1391, ((int64_t)v2), INT64_C(0));
v3 = t1392;
int32_t t1393;
uint8_t t1394 = (v3 > 0);
switch (t1394) {
case INT64_C(1):
{
t1393 = v3;
break;
}
default: {
t1393 = 0;
break;
}
}
return t1393;
}
static inline uint8_t f__wants_more(tn_arr * v0, int32_t v1) {
int32_t v2;
int64_t t1395 = (int64_t)1;
if (__builtin_expect((uint64_t)t1395 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440756, t1395, v0->len);
int64_t t1396 = ((int64_t *)v0->p)[t1395];
int32_t t1397 = f__int(19, t1396, ((int64_t)v1), INT64_C(0), INT64_C(0));
v2 = t1397;
uint8_t t1398 = (v2 == 2);
if (!t1398) {
t1398 = (v2 == 3);
}
return t1398;
}
static inline int32_t f_shake_tls_openssl(tn_arr * v0, void * v1, void * v2) {
int32_t v3;
int64_t v4;
tn_str * v5;
tn_arr * v6;
int32_t v7;
int64_t t1399 = f__call_tls_openssl(40, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t1400 = (int64_t)1;
if (__builtin_expect((uint64_t)t1400 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440763, t1400, v0->len);
int64_t t1401 = ((int64_t *)v0->p)[t1400];
int32_t t1402 = f__int(16, t1401, INT64_C(0), INT64_C(0), INT64_C(0));
v3 = t1402;
if ((v3 != 1)) {
uint8_t t1403 = f__wants_more(v0, v3);
if (t1403) {
return 0;
}
int64_t t1404 = (int64_t)1;
if (__builtin_expect((uint64_t)t1404 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440766, t1404, v0->len);
int64_t t1405 = ((int64_t *)v0->p)[t1404];
int64_t t1406 = f__call_tls_openssl(24, t1405, INT64_C(0), INT64_C(0), INT64_C(0));
v4 = t1406;
if ((v4 != INT64_C(0))) {
int64_t t1407 = f__call_tls_openssl(37, v4, INT64_C(0), INT64_C(0), INT64_C(0));
tn_str * t1408 = f_from_text(t1407, 512);
v5 = t1408;
static const struct { int32_t len; char d[34]; } s1409 = { 33, { 99,101,114,116,105,102,105,99,97,116,101,32,118,101,114,105,102,105,99,97,116,105,111,110,32,102,97,105,108,101,100,58,32,0 } };
tn_str * t1410 = tn_concat(((tn_str *)&s1409), v5);
uint8_t t1411 = f__fail_tls_openssl(v0, v1, t1410);
} else {
static const struct { int32_t len; char d[19]; } s1412 = { 18, { 104,97,110,100,115,104,97,107,101,32,102,97,105,108,101,100,58,32,0 } };
tn_str * t1413 = f__last_error();
tn_str * t1414 = tn_concat(((tn_str *)&s1412), t1413);
uint8_t t1415 = f__fail_tls_openssl(v0, v1, t1414);
}
return 3;
}
int64_t t1416 = (int64_t)4;
if (__builtin_expect((uint64_t)t1416 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440773, t1416, v0->len);
((int64_t *)v0->p)[t1416] = INT64_C(1);
tn_arr * t1417 = tn_arr_new(2, 8, 117440774);
((int64_t *)t1417->p)[0] = INT64_C(0);
((int64_t *)t1417->p)[1] = INT64_C(0);
v6 = t1417;
int64_t t1418 = (int64_t)1;
if (__builtin_expect((uint64_t)t1418 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440775, t1418, v0->len);
int64_t t1419 = ((int64_t *)v0->p)[t1418];
int64_t t1420 = f_at_longs(v6);
int64_t t1421 = f_at_longs(v6);
int64_t t1422 = f__call_tls_openssl(23, t1419, t1420, (t1421 + INT64_C(8)), INT64_C(0));
int64_t t1423 = (int64_t)1;
if (__builtin_expect((uint64_t)t1423 >= (uint64_t)v6->len, 0)) tn_panic(1, 117440776, t1423, v6->len);
int64_t t1424 = ((int64_t *)v6->p)[t1423];
int32_t t1425 = f_small(t1424);
v7 = t1425;
int64_t t1426 = (int64_t)0;
if (__builtin_expect((uint64_t)t1426 >= (uint64_t)v6->len, 0)) tn_panic(1, 117440777, t1426, v6->len);
int64_t t1427 = ((int64_t *)v6->p)[t1426];
uint8_t t1428 = (t1427 != INT64_C(0));
if (t1428) {
t1428 = (v7 > 0);
}
if (t1428) {
int64_t t1429 = (int64_t)0;
if (__builtin_expect((uint64_t)t1429 >= (uint64_t)v6->len, 0)) tn_panic(1, 117440777, t1429, v6->len);
int64_t t1430 = ((int64_t *)v6->p)[t1429];
tn_str * t1431 = f_from_text(t1430, v7);
((void (*)(void *, tn_str *))*(void **)v2)(v2, t1431);
}
return 1;
}
static inline int32_t f_write_tls_openssl(tn_arr * v0, void * v1, int64_t v2, void * v3) {
int32_t v4;
int64_t t1432 = f__call_tls_openssl(40, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t1433 = (int64_t)1;
if (__builtin_expect((uint64_t)t1433 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440784, t1433, v0->len);
int64_t t1434 = ((int64_t *)v0->p)[t1433];
int64_t t1435 = f_at(v1);
int64_t t1436;
uint8_t t1437 = (v2 > INT64_C(1073741824));
switch (t1437) {
case INT64_C(1):
{
t1436 = INT64_C(1073741824);
break;
}
default: {
t1436 = v2;
break;
}
}
int32_t t1438 = f__int(18, t1434, t1435, t1436, INT64_C(0));
v4 = t1438;
if ((v4 > 0)) {
return v4;
}
uint8_t t1439 = f__wants_more(v0, v4);
if ((!t1439)) {
static const struct { int32_t len; char d[15]; } s1440 = { 14, { 119,114,105,116,101,32,102,97,105,108,101,100,58,32,0 } };
tn_str * t1441 = f__last_error();
tn_str * t1442 = tn_concat(((tn_str *)&s1440), t1441);
uint8_t t1443 = f__fail_tls_openssl(v0, v3, t1442);
}
return 0;
}
static inline int32_t f_read_tls_openssl(tn_arr * v0, void * v1, int32_t v2, void * v3) {
int32_t v4;
int32_t v5;
int64_t t1444 = f__call_tls_openssl(40, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t1445 = (int64_t)1;
if (__builtin_expect((uint64_t)t1445 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440793, t1445, v0->len);
int64_t t1446 = ((int64_t *)v0->p)[t1445];
int64_t t1447 = f_at(v1);
int32_t t1448 = f__int(17, t1446, t1447, ((int64_t)v2), INT64_C(0));
v4 = t1448;
if ((v4 > 0)) {
return v4;
}
int64_t t1449 = (int64_t)1;
if (__builtin_expect((uint64_t)t1449 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440795, t1449, v0->len);
int64_t t1450 = ((int64_t *)v0->p)[t1449];
int32_t t1451 = f__int(19, t1450, ((int64_t)v4), INT64_C(0), INT64_C(0));
v5 = t1451;
if ((v5 == 6)) {
int64_t t1452 = (int64_t)4;
if (__builtin_expect((uint64_t)t1452 >= (uint64_t)v0->len, 0)) tn_panic(1, 117440796, t1452, v0->len);
((int64_t *)v0->p)[t1452] = INT64_C(2);
} else {
uint8_t t1453 = (v5 != 2);
if (t1453) {
t1453 = (v5 != 3);
}
if (t1453) {
static const struct { int32_t len; char d[14]; } s1454 = { 13, { 114,101,97,100,32,102,97,105,108,101,100,58,32,0 } };
tn_str * t1455 = f__last_error();
tn_str * t1456 = tn_concat(((tn_str *)&s1454), t1455);
uint8_t t1457 = f__fail_tls_openssl(v0, v3, t1456);
}
}
return 0;
}
static tn_arr * f__find_tls_schannel(void) {
int64_t v0;
int64_t v1;
int64_t v2;
tn_arr * v3;
int32_t v4;
int64_t v5;
static const struct { int32_t len; char d[12]; } s1458 = { 11, { 115,101,99,117,114,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t1459 = tn_arr_new(1, 8, 134217818);
#else
tn_arr * t1459 = tn_arr_new(1, 4, 134217818);
#endif
((tn_str * *)t1459->p)[0] = ((tn_str *)&s1458);
int64_t t1460 = f_library(t1459);
v0 = t1460;
static const struct { int32_t len; char d[12]; } s1461 = { 11, { 99,114,121,112,116,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t1462 = tn_arr_new(1, 8, 134217819);
#else
tn_arr * t1462 = tn_arr_new(1, 4, 134217819);
#endif
((tn_str * *)t1462->p)[0] = ((tn_str *)&s1461);
int64_t t1463 = f_library(t1462);
v1 = t1463;
static const struct { int32_t len; char d[13]; } s1464 = { 12, { 107,101,114,110,101,108,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t1465 = tn_arr_new(1, 8, 134217820);
#else
tn_arr * t1465 = tn_arr_new(1, 4, 134217820);
#endif
((tn_str * *)t1465->p)[0] = ((tn_str *)&s1464);
int64_t t1466 = f_library(t1465);
v2 = t1466;
tn_arr * t1467 = tn_arr_new(0, 8, 134217821);
v3 = t1467;
uint8_t t1468 = (v0 == INT64_C(0));
if (!t1468) {
t1468 = (v1 == INT64_C(0));
}
uint8_t t1469 = t1468;
if (!t1469) {
t1469 = (v2 == INT64_C(0));
}
if (t1469) {
return v3;
}
S_0globals * t1470 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1471 = t1470->f4;
int32_t t1472 = t1471->len;
int32_t t1473 = t1472;
tn_side sv0; tn_side_enter(&sv0);
char *m1474 = tn_mark();
{
for (v4 = 0; v4 < t1473; v4++) { tn_release(m1474);
int64_t t1476;
uint8_t t1477 = (v4 < 8);
switch (t1477) {
case INT64_C(1):
{
t1476 = v0;
break;
}
default: {
int64_t t1478;
uint8_t t1479 = (v4 < 18);
switch (t1479) {
case INT64_C(1):
{
t1478 = v1;
break;
}
default: {
t1478 = v2;
break;
}
}
t1476 = t1478;
break;
}
}
S_0globals * t1480 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1481 = t1480->f4;
int64_t t1482 = (int64_t)v4;
if (__builtin_expect((uint64_t)t1482 >= (uint64_t)t1481->len, 0)) tn_panic(1, 134217824, t1482, t1481->len);
tn_str * t1483 = ((tn_str * *)t1481->p)[t1482];
int64_t t1484 = f_symbol(t1476, t1483);
v5 = t1484;
if ((v5 == INT64_C(0))) {
tn_arr * t1485 = tn_arr_new_in(&sv0, 0, 8, 134217825);
tn_arr * t1486 = t1485;
tn_side_exit(&sv0);
return t1486;
}
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
((int64_t *)v3->p)[v3->len++] = v5;
}
tn_release(m1474);
}
tn_side_exit(&sv0);
return v3;
}
static inline int64_t f__call_tls_schannel(int32_t v0, tn_arr * v1) {
S_0globals * t1487 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1488 = t1487->f5;
int64_t t1489 = (int64_t)v0;
if (__builtin_expect((uint64_t)t1489 >= (uint64_t)t1488->len, 0)) tn_panic(1, 134217831, t1489, t1488->len);
int64_t t1490 = ((int64_t *)t1488->p)[t1489];
int64_t t1491 = f_call_many(t1490, v1);
return t1491;
}
static inline int64_t f__status(int32_t v0, tn_arr * v1) {
char *mark = tn_mark();
int64_t t1492 = f__call_tls_schannel(v0, v1);
int64_t t1493 = (t1492 & INT64_C(4294967295));
tn_release(mark); return t1493;
}
static tn_str * f__hex(int64_t v0) {
tn_str * v1;
int32_t v2;
int32_t v3;
tn_str * v4;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s1494 = { 0, { 0 } };
v1 = ((tn_str *)&s1494);
own1 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m1495 = tn_mark();
{
for (v2 = 0; v2 < 8; v2++) { tn_release(m1495);
v3 = ((int32_t)((v0 >> ((28 - (v2 * 4)) & 63)) & INT64_C(15)));
static const struct { int32_t len; char d[17]; } s1497 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
tn_str * t1498 = tn_slice(((tn_str *)&s1497), v3, (int64_t)(v3 + 1), 134217840);
v4 = t1498;
v1 = tn_append_in(v1, own1, v4, &sv0); own1 = 1;
}
tn_release(m1495);
}
tn_side_exit(&sv0);
own1 = 0;
return v1;
}
static tn_str * f__why(int64_t v0) {
tn_arr * v1;
tn_str * v2;
tn_str * v3;
tn_arr * t1499 = tn_arr_fill(256, &(uint8_t){ 0 }, 1, 134217847);
v1 = t1499;
int64_t t1500 = f_at_bytes(v1);
int32_t t1501 = v1->len;
tn_arr * t1502 = tn_arr_new(7, 8, 134217848);
((int64_t *)t1502->p)[0] = (INT64_C(4096) | INT64_C(512));
((int64_t *)t1502->p)[1] = INT64_C(0);
((int64_t *)t1502->p)[2] = v0;
((int64_t *)t1502->p)[3] = INT64_C(0);
((int64_t *)t1502->p)[4] = t1500;
((int64_t *)t1502->p)[5] = ((int64_t)t1501);
((int64_t *)t1502->p)[6] = INT64_C(0);
int64_t t1503 = f__call_tls_schannel(18, t1502);
int64_t t1504 = f_at_bytes(v1);
int32_t t1505 = v1->len;
tn_str * t1506 = f_from_text(t1504, t1505);
tn_str * t1507 = tn_strip(t1506);
v2 = t1507;
static const struct { int32_t len; char d[3]; } s1508 = { 2, { 48,120,0 } };
tn_str * t1509 = f__hex(v0);
tn_str * t1510 = tn_concat(((tn_str *)&s1508), t1509);
v3 = t1510;
static const struct { int32_t len; char d[1]; } s1511 = { 0, { 0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s1511)))) {
return v3;
}
static const struct { int32_t len; char d[3]; } s1512 = { 2, { 32,40,0 } };
static const struct { int32_t len; char d[2]; } s1513 = { 1, { 41,0 } };
tn_str * t1514 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s1512), v3, ((tn_str *)&s1513) }, 4);
return t1514;
}
static inline uint8_t f__fail_tls_schannel(tn_arr * v0, void * v1, tn_str * v2) {
((void (*)(void *, tn_str *))*(void **)v1)(v1, v2);
int64_t t1515 = (int64_t)10;
if (__builtin_expect((uint64_t)t1515 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217857, t1515, v0->len);
((int64_t *)v0->p)[t1515] = INT64_C(3);
return 0;
}
static inline int64_t f__two(int64_t v0, int64_t v1) {
return ((v0 & INT64_C(4294967295)) | ((int64_t)((uint64_t)v1 << (32 & 63))));
}
static void f__set_tls_schannel(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int64_t v4) {
int32_t t1516; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t1516), 0)) tn_panic(217, 134217865, 0, 0);
int64_t t1517 = (int64_t)t1516;
int64_t t1518 = f__two(((int64_t)v2), ((int64_t)v3));
if (__builtin_expect((uint64_t)t1517 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217865, t1517, v0->len);
((int64_t *)v0->p)[t1517] = t1518;
int32_t t1519; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t1519), 0)) tn_panic(217, 134217866, 0, 0);
int32_t t1520; if (__builtin_expect(__builtin_add_overflow(t1519, 1, &t1520), 0)) tn_panic(217, 134217866, 0, 0);
int64_t t1521 = (int64_t)t1520;
if (__builtin_expect((uint64_t)t1521 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217866, t1521, v0->len);
((int64_t *)v0->p)[t1521] = v4;
}
static inline int32_t f__size(tn_arr * v0, int32_t v1) {
int32_t t1522; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t1522), 0)) tn_panic(217, 134217869, 0, 0);
int64_t t1523 = (int64_t)t1522;
if (__builtin_expect((uint64_t)t1523 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217869, t1523, v0->len);
int64_t t1524 = ((int64_t *)v0->p)[t1523];
return ((int32_t)(t1524 & INT64_C(2147483647)));
}
static inline int32_t f__kind(tn_arr * v0, int32_t v1) {
int32_t t1525; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t1525), 0)) tn_panic(217, 134217871, 0, 0);
int64_t t1526 = (int64_t)t1525;
if (__builtin_expect((uint64_t)t1526 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217871, t1526, v0->len);
int64_t t1527 = ((int64_t *)v0->p)[t1526];
return ((int32_t)((t1527 >> (32 & 63)) & INT64_C(2147483647)));
}
static tn_arr * f__list(tn_arr * v0) {
int32_t t1528 = v0->len;
int64_t t1529 = ((int64_t)t1528);
int64_t t1530 = INT64_C(2);
int64_t t1531 = f__two(INT64_C(0), (t1529 / t1530));
int64_t t1532 = f_at_longs(v0);
tn_arr * t1533 = tn_arr_new(2, 8, 134217873);
((int64_t *)t1533->p)[0] = t1531;
((int64_t *)t1533->p)[1] = t1532;
return t1533;
}
static inline uint8_t f__manual(tn_arr * v0) {
int64_t t1534 = (int64_t)11;
if (__builtin_expect((uint64_t)t1534 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217875, t1534, v0->len);
int64_t t1535 = ((int64_t *)v0->p)[t1534];
uint8_t t1536 = (t1535 == INT64_C(0));
if (!t1536) {
int64_t t1537 = (int64_t)6;
if (__builtin_expect((uint64_t)t1537 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217875, t1537, v0->len);
int64_t t1538 = ((int64_t *)v0->p)[t1537];
t1536 = (t1538 != INT64_C(0));
}
return t1536;
}
static inline uint8_t f_client_tls_schannel(tn_arr * v0, uint8_t v1, tn_str * v2, void * v3) {
int32_t v4;
tn_arr * v5;
tn_arr * v6;
tn_arr * v7;
tn_arr * v8;
int64_t v9;
tn_arr * v10;
S_0globals * t1539 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1540 = t1539->f5;
int32_t t1541 = t1540->len;
if ((t1541 == 0)) {
static const struct { int32_t len; char d[19]; } s1542 = { 18, { 83,67,104,97,110,110,101,108,32,110,111,116,32,102,111,117,110,100,0 } };
uint8_t t1543 = f__fail_tls_schannel(v0, v3, ((tn_str *)&s1542));
return t1543;
}
int64_t t1544 = (int64_t)11;
int64_t t1545;
uint8_t t1546 = v1;
switch (t1546) {
case INT64_C(1):
{
t1545 = INT64_C(1);
break;
}
default: {
t1545 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t1544 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217880, t1544, v0->len);
((int64_t *)v0->p)[t1544] = t1545;
uint8_t t1547 = v1;
if (t1547) {
static const struct { int32_t len; char d[1]; } s1548 = { 0, { 0 } };
t1547 = ((uint8_t)!tn_streq(v2, ((tn_str *)&s1548)));
}
uint8_t t1549 = t1547;
if (t1549) {
uint8_t t1550 = f__load_roots(v0, v2);
t1549 = (!t1550);
}
if (t1549) {
static const struct { int32_t len; char d[38]; } s1551 = { 37, { 84,108,115,67,111,110,102,105,103,58,58,99,97,80,101,109,32,104,111,108,100,115,32,110,111,32,99,101,114,116,105,102,105,99,97,116,101,0 } };
uint8_t t1552 = f__fail_tls_schannel(v0, v3, ((tn_str *)&s1551));
return t1552;
}
int32_t t1553;
uint8_t t1554 = f__manual(v0);
uint8_t t1555 = t1554;
switch (t1555) {
case INT64_C(1):
{
t1553 = 8;
break;
}
default: {
t1553 = 32;
break;
}
}
v4 = ((16 | 4194304) | t1553);
static const struct { int32_t len; char d[45]; } s1556 = { 44, { 77,105,99,114,111,115,111,102,116,32,85,110,105,102,105,101,100,32,83,101,99,117,114,105,116,121,32,80,114,111,116,111,99,111,108,32,80,114,111,118,105,100,101,114,0 } };
tn_arr * t1557 = f_text_native(((tn_str *)&s1556));
v5 = t1557;
tn_arr * t1558 = tn_arr_fill(9, &(int64_t){ INT64_C(0) }, 8, 134217884);
v6 = t1558;
int64_t t1559 = (int64_t)0;
if (__builtin_expect((uint64_t)t1559 >= (uint64_t)v6->len, 0)) tn_panic(1, 134217885, t1559, v6->len);
((int64_t *)v6->p)[t1559] = INT64_C(5);
int64_t t1560 = (int64_t)6;
int64_t t1561 = f__two(INT64_C(0), ((int64_t)v4));
if (__builtin_expect((uint64_t)t1560 >= (uint64_t)v6->len, 0)) tn_panic(1, 134217886, t1560, v6->len);
((int64_t *)v6->p)[t1560] = t1561;
tn_arr * t1562 = tn_arr_new(1, 8, 134217887);
((int64_t *)t1562->p)[0] = INT64_C(0);
v7 = t1562;
int64_t t1563 = f_at_bytes(v5);
int64_t t1564 = f_at_longs(v6);
int64_t t1565 = f_at_longs(v0);
int64_t t1566 = f_at_longs(v7);
tn_arr * t1567 = tn_arr_new(9, 8, 134217888);
((int64_t *)t1567->p)[0] = INT64_C(0);
((int64_t *)t1567->p)[1] = t1563;
((int64_t *)t1567->p)[2] = INT64_C(2);
((int64_t *)t1567->p)[3] = INT64_C(0);
((int64_t *)t1567->p)[4] = t1564;
((int64_t *)t1567->p)[5] = INT64_C(0);
((int64_t *)t1567->p)[6] = INT64_C(0);
((int64_t *)t1567->p)[7] = t1565;
((int64_t *)t1567->p)[8] = t1566;
v8 = t1567;
int64_t t1568 = f__status(0, v8);
v9 = t1568;
if ((v9 != INT64_C(0))) {
tn_arr * t1569 = tn_arr_fill(10, &(int64_t){ INT64_C(0) }, 8, 134217891);
v10 = t1569;
int64_t t1570 = (int64_t)0;
if (__builtin_expect((uint64_t)t1570 >= (uint64_t)v10->len, 0)) tn_panic(1, 134217892, t1570, v10->len);
((int64_t *)v10->p)[t1570] = INT64_C(4);
int64_t t1571 = (int64_t)7;
if (__builtin_expect((uint64_t)t1571 >= (uint64_t)v10->len, 0)) tn_panic(1, 134217893, t1571, v10->len);
((int64_t *)v10->p)[t1571] = INT64_C(2048);
int64_t t1572 = (int64_t)9;
if (__builtin_expect((uint64_t)t1572 >= (uint64_t)v10->len, 0)) tn_panic(1, 134217894, t1572, v10->len);
((int64_t *)v10->p)[t1572] = ((int64_t)v4);
int64_t t1573 = (int64_t)4;
int64_t t1574 = f_at_longs(v10);
if (__builtin_expect((uint64_t)t1573 >= (uint64_t)v8->len, 0)) tn_panic(1, 134217895, t1573, v8->len);
((int64_t *)v8->p)[t1573] = t1574;
int64_t t1575 = f__status(0, v8);
v9 = t1575;
}
if ((v9 != INT64_C(0))) {
static const struct { int32_t len; char d[27]; } s1576 = { 26, { 65,99,113,117,105,114,101,67,114,101,100,101,110,116,105,97,108,115,72,97,110,100,108,101,58,32,0 } };
tn_str * t1577 = f__why(v9);
tn_str * t1578 = tn_concat(((tn_str *)&s1576), t1577);
uint8_t t1579 = f__fail_tls_schannel(v0, v3, t1578);
return t1579;
}
int64_t t1580 = (int64_t)4;
if (__builtin_expect((uint64_t)t1580 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217899, t1580, v0->len);
((int64_t *)v0->p)[t1580] = INT64_C(1);
return 1;
}
static inline uint8_t f__load_roots(tn_arr * v0, tn_str * v1) {
tn_arr * v2;
int64_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
tn_arr * v8;
tn_arr * v9;
char *mark = tn_mark();
int64_t t1581 = (int64_t)6;
tn_arr * t1582 = tn_arr_new(1, 8, 134217904);
((int64_t *)t1582->p)[0] = INT64_C(2);
int64_t t1583 = f__call_tls_schannel(8, t1582);
if (__builtin_expect((uint64_t)t1581 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217904, t1581, v0->len);
((int64_t *)v0->p)[t1581] = t1583;
tn_arr * t1584 = f_text_native(v1);
v2 = t1584;
int64_t t1585 = f_at_bytes(v2);
v3 = t1585;
v4 = 0;
static const struct { int32_t len; char d[28]; } s1586 = { 27, { 45,45,45,45,45,66,69,71,73,78,32,67,69,82,84,73,70,73,67,65,84,69,45,45,45,45,45,0 } };
int32_t t1587 = f__after(v1, ((tn_str *)&s1586), 0);
v5 = t1587;
int64_t l1588 = v0->len; void *d1588 = v0->p;
char *m1589 = tn_mark();
for (;;) { tn_release(m1589);
if (!(v5 >= 0)) break;
v6 = (v5 - 27);
static const struct { int32_t len; char d[26]; } s1591 = { 25, { 45,45,45,45,45,69,78,68,32,67,69,82,84,73,70,73,67,65,84,69,45,45,45,45,45,0 } };
int32_t t1592 = f__after(v1, ((tn_str *)&s1591), v5);
v7 = t1592;
if ((v7 < 0)) {
break;
}
tn_arr * t1593 = tn_arr_new(1, 4, 134217913);
((int32_t *)t1593->p)[0] = 0;
v8 = t1593;
int64_t t1594 = f_at_ints(v8);
tn_arr * t1595 = tn_arr_new(7, 8, 134217914);
((int64_t *)t1595->p)[0] = (v3 + ((int64_t)v6));
((int64_t *)t1595->p)[1] = (((int64_t)v7) - ((int64_t)v6));
((int64_t *)t1595->p)[2] = INT64_C(0);
((int64_t *)t1595->p)[3] = INT64_C(0);
((int64_t *)t1595->p)[4] = t1594;
((int64_t *)t1595->p)[5] = INT64_C(0);
((int64_t *)t1595->p)[6] = INT64_C(0);
int64_t t1596 = f__call_tls_schannel(10, t1595);
int64_t t1597 = (int64_t)0;
if (__builtin_expect((uint64_t)t1597 >= (uint64_t)v8->len, 0)) tn_panic(1, 134217915, t1597, v8->len);
int32_t t1598 = ((int32_t *)v8->p)[t1597];
if ((t1598 > 0)) {
int64_t t1599 = (int64_t)0;
if (__builtin_expect((uint64_t)t1599 >= (uint64_t)v8->len, 0)) tn_panic(1, 134217916, t1599, v8->len);
int32_t t1600 = ((int32_t *)v8->p)[t1599];
tn_arr * t1601 = tn_arr_fill(t1600, &(uint8_t){ 0 }, 1, 134217916);
v9 = t1601;
int64_t t1602 = f_at_bytes(v9);
int64_t t1603 = f_at_ints(v8);
tn_arr * t1604 = tn_arr_new(7, 8, 134217917);
((int64_t *)t1604->p)[0] = (v3 + ((int64_t)v6));
((int64_t *)t1604->p)[1] = (((int64_t)v7) - ((int64_t)v6));
((int64_t *)t1604->p)[2] = INT64_C(0);
((int64_t *)t1604->p)[3] = t1602;
((int64_t *)t1604->p)[4] = t1603;
((int64_t *)t1604->p)[5] = INT64_C(0);
((int64_t *)t1604->p)[6] = INT64_C(0);
int64_t t1605 = f__call_tls_schannel(10, t1604);
int32_t t1606 = f_small(t1605);
uint8_t t1607 = (t1606 != 0);
if (t1607) {
int64_t t1608 = (int64_t)6;
if (__builtin_expect((uint64_t)t1608 >= (uint64_t)l1588, 0)) tn_panic(1, 134217918, t1608, l1588);
int64_t t1609 = ((int64_t *)d1588)[t1608];
int64_t t1610 = f_at_bytes(v9);
int64_t t1611 = (int64_t)0;
if (__builtin_expect((uint64_t)t1611 >= (uint64_t)v8->len, 0)) tn_panic(1, 134217921, t1611, v8->len);
int32_t t1612 = ((int32_t *)v8->p)[t1611];
tn_arr * t1613 = tn_arr_new(6, 8, 134217917);
((int64_t *)t1613->p)[0] = t1609;
((int64_t *)t1613->p)[1] = INT64_C(1);
((int64_t *)t1613->p)[2] = t1610;
((int64_t *)t1613->p)[3] = ((int64_t)t1612);
((int64_t *)t1613->p)[4] = INT64_C(4);
((int64_t *)t1613->p)[5] = INT64_C(0);
int64_t t1614 = f__call_tls_schannel(11, t1613);
int32_t t1615 = f_small(t1614);
t1607 = (t1615 != 0);
}
if (t1607) {
int32_t t1616; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t1616), 0)) tn_panic(217, 134217924, 0, 0);
v4 = t1616;
}
}
static const struct { int32_t len; char d[28]; } s1617 = { 27, { 45,45,45,45,45,66,69,71,73,78,32,67,69,82,84,73,70,73,67,65,84,69,45,45,45,45,45,0 } };
int32_t t1618 = f__after(v1, ((tn_str *)&s1617), v7);
v5 = t1618;
}
tn_release(m1589);

uint8_t t1619 = (v4 > 0);
tn_release(mark); return t1619;
}
static inline int32_t f__after(tn_str * v0, tn_str * v1, int32_t v2) {
int32_t v3;
char *mark = tn_mark();
int32_t t1620 = v0->len;
int32_t t1621 = v1->len;
int32_t t1622; if (__builtin_expect(__builtin_add_overflow((t1620 - t1621), 1, &t1622), 0)) tn_panic(217, 134217933, 0, 0);
int32_t t1623 = t1622;
char *m1624 = tn_mark();
{
for (v3 = v2; v3 < t1623; v3++) { tn_release(m1624);
int64_t t1626 = (int64_t)v3;
if (__builtin_expect((uint64_t)t1626 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217933, t1626, v0->len);
int32_t t1627 = (uint8_t)v0->d[t1626];
int64_t t1628 = (int64_t)0;
if (__builtin_expect((uint64_t)t1628 >= (uint64_t)v1->len, 0)) tn_panic(1, 134217933, t1628, v1->len);
int32_t t1629 = (uint8_t)v1->d[t1628];
uint8_t t1630 = (t1627 == t1629);
if (t1630) {
int32_t t1631 = v1->len;
int32_t t1632; if (__builtin_expect(__builtin_add_overflow(v3, t1631, &t1632), 0)) tn_panic(217, 134217933, 0, 0);
tn_str * t1633 = tn_slice(v0, v3, (int64_t)t1632, 134217933);
t1630 = ((uint8_t)tn_streq(t1633, v1));
}
if (t1630) {
int32_t t1634 = v1->len;
int32_t t1635; if (__builtin_expect(__builtin_add_overflow(v3, t1634, &t1635), 0)) tn_panic(217, 134217933, 0, 0);
int32_t t1636 = t1635;
tn_release(mark); return t1636;
}
}
tn_release(m1624);
}

int32_t t1637 = (-1);
tn_release(mark); return t1637;
}
static void f_close_tls_schannel(tn_arr * v0) {
int32_t v1;
char *mark = tn_mark();
int64_t t1638 = (int64_t)5;
if (__builtin_expect((uint64_t)t1638 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217938, t1638, v0->len);
int64_t t1639 = ((int64_t *)v0->p)[t1638];
if ((t1639 != INT64_C(0))) {
int64_t t1640 = f_at_longs(v0);
tn_arr * t1641 = tn_arr_new(1, 8, 134217938);
((int64_t *)t1641->p)[0] = (t1640 + (INT64_C(2) * INT64_C(8)));
int64_t t1642 = f__call_tls_schannel(1, t1641);
}
int64_t t1643 = (int64_t)4;
if (__builtin_expect((uint64_t)t1643 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217939, t1643, v0->len);
int64_t t1644 = ((int64_t *)v0->p)[t1643];
if ((t1644 != INT64_C(0))) {
int64_t t1645 = f_at_longs(v0);
tn_arr * t1646 = tn_arr_new(1, 8, 134217939);
((int64_t *)t1646->p)[0] = t1645;
int64_t t1647 = f__call_tls_schannel(2, t1646);
}
int64_t t1648 = (int64_t)6;
if (__builtin_expect((uint64_t)t1648 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217940, t1648, v0->len);
int64_t t1649 = ((int64_t *)v0->p)[t1648];
if ((t1649 != INT64_C(0))) {
int64_t t1650 = (int64_t)6;
if (__builtin_expect((uint64_t)t1650 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217940, t1650, v0->len);
int64_t t1651 = ((int64_t *)v0->p)[t1650];
tn_arr * t1652 = tn_arr_new(2, 8, 134217940);
((int64_t *)t1652->p)[0] = t1651;
((int64_t *)t1652->p)[1] = INT64_C(0);
int64_t t1653 = f__call_tls_schannel(9, t1652);
}
int32_t t1654 = v0->len;
int32_t t1655 = t1654;
int64_t l1656 = v0->len; void *d1656 = v0->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t1655, l1656), 1, 1.0)) {
for (v1 = 0; v1 < t1655; v1++) { 
int64_t t1658 = (int64_t)v1;
((int64_t *)d1656)[t1658] = INT64_C(0);
}
} else {
for (v1 = 0; v1 < t1655; v1++) { 
int64_t t1660 = (int64_t)v1;
if (__builtin_expect((uint64_t)t1660 >= (uint64_t)l1656, 0)) tn_panic(1, 134217941, t1660, l1656);
((int64_t *)d1656)[t1660] = INT64_C(0);
}

}

tn_release(mark);
}
static tn_arr * f__offer(tn_arr * v0) {
tn_arr * v1;
tn_str * v2;
int32_t v3;
int32_t v4;
tn_arr * t1661 = tn_arr_fill(10, &(uint8_t){ 0 }, 1, 134217946);
v1 = t1661;
tn_arr * t1662 = v0;
for (int64_t it1662 = 0; it1662 < t1662->len; it1662++) { 
v2 = ((tn_str * *)t1662->p)[it1662];
int32_t t1664 = v2->len;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = (t1664 & 255);
int32_t t1665 = v2->len;
int32_t t1666 = t1665;
{
for (v3 = 0; v3 < t1666; v3++) { 
int64_t t1668 = (int64_t)v3;
if (__builtin_expect((uint64_t)t1668 >= (uint64_t)v2->len, 0)) tn_panic(1, 134217949, t1668, v2->len);
int32_t t1669 = (uint8_t)v2->d[t1668];
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = t1669;
}

}

}


int32_t t1670 = v1->len;
v4 = (t1670 - 10);
int64_t t1671 = (int64_t)0;
if (__builtin_expect((uint64_t)t1671 >= (uint64_t)v1->len, 0)) tn_panic(1, 134217952, t1671, v1->len);
((tn_u8 *)v1->p)[t1671] = ((v4 + 6) & 255);
int64_t t1672 = (int64_t)1;
int32_t t1673 = ((v4 + 6) >> (8 & 31));
if (__builtin_expect((uint8_t)t1673 != t1673, 0)) tn_panic(17, 134217953, t1673, 1);
if (__builtin_expect((uint64_t)t1672 >= (uint64_t)v1->len, 0)) tn_panic(1, 134217953, t1672, v1->len);
((tn_u8 *)v1->p)[t1672] = t1673;
int64_t t1674 = (int64_t)4;
if (__builtin_expect((uint64_t)t1674 >= (uint64_t)v1->len, 0)) tn_panic(1, 134217954, t1674, v1->len);
((tn_u8 *)v1->p)[t1674] = 2;
int64_t t1675 = (int64_t)8;
if (__builtin_expect((uint64_t)t1675 >= (uint64_t)v1->len, 0)) tn_panic(1, 134217955, t1675, v1->len);
((tn_u8 *)v1->p)[t1675] = (v4 & 255);
int64_t t1676 = (int64_t)9;
int32_t t1677 = (v4 >> (8 & 31));
if (__builtin_expect((uint8_t)t1677 != t1677, 0)) tn_panic(17, 134217956, t1677, 1);
if (__builtin_expect((uint64_t)t1676 >= (uint64_t)v1->len, 0)) tn_panic(1, 134217956, t1676, v1->len);
((tn_u8 *)v1->p)[t1676] = t1677;
return v1;
}
static inline int32_t f_shake_tls_schannel(tn_arr * v0, tn_str * v1, tn_arr * v2, int64_t v3, int32_t v4, void * v5, void * v6, void * v7) {
tn_arr * v8;
int64_t v9;
int32_t v10;
uint8_t v11;
tn_arr * v12;
tn_arr * v13;
tn_arr * v14;
tn_arr * v15;
tn_arr * v16;
tn_arr * v17;
tn_arr * v18;
tn_arr * v19;
int64_t v20;
tn_str * v21;
tn_arr * t1678 = f_text_native(v1);
v8 = t1678;
int64_t t1679 = f_at_longs(v0);
v9 = t1679;
v10 = 0;
for (;;) { 
if (!1) break;
int64_t t1681 = (int64_t)5;
if (__builtin_expect((uint64_t)t1681 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217966, t1681, v0->len);
int64_t t1682 = ((int64_t *)v0->p)[t1681];
v11 = (t1682 == INT64_C(0));
uint8_t t1683 = (!v11);
if (t1683) {
t1683 = (v10 == v4);
}
if (t1683) {
return v10;
}
tn_arr * t1684 = tn_arr_fill(4, &(int64_t){ INT64_C(0) }, 8, 134217968);
v12 = t1684;
int32_t t1685; if (__builtin_expect(__builtin_sub_overflow(v4, v10, &t1685), 0)) tn_panic(217, 134217969, 0, 0);
f__set_tls_schannel(v12, 0, t1685, 2, (v3 + ((int64_t)v10)));
tn_arr * t1686;
uint8_t t1687 = v11;
switch (t1687) {
case INT64_C(1):
{
t1686 = v2;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_arr * t1688 = tn_arr_new(0, 8, 134217970);
#else
tn_arr * t1688 = tn_arr_new(0, 4, 134217970);
#endif
t1686 = t1688;
break;
}
}
tn_arr * t1689 = f__offer(t1686);
v13 = t1689;
tn_arr * t1690 = tn_arr_fill(2, &(int64_t){ INT64_C(0) }, 8, 134217971);
v14 = t1690;
int32_t t1691 = v13->len;
int64_t t1692 = f_at_bytes(v13);
f__set_tls_schannel(v14, 0, t1691, 18, t1692);
int64_t t1693 = f__two(INT64_C(0), INT64_C(2));
tn_arr * t1694 = tn_arr_new(2, 8, 134217973);
((int64_t *)t1694->p)[0] = t1693;
((int64_t *)t1694->p)[1] = INT64_C(0);
v15 = t1694;
tn_arr * t1695 = f__list(v12);
v16 = t1695;
tn_arr * t1696 = f__list(v14);
v17 = t1696;
tn_arr * t1697 = f__list(v15);
v18 = t1697;
tn_arr * t1698 = tn_arr_new(2, 8, 134217977);
((int64_t *)t1698->p)[0] = INT64_C(0);
((int64_t *)t1698->p)[1] = INT64_C(0);
v19 = t1698;
int64_t t1699;
uint8_t t1700 = v11;
switch (t1700) {
case INT64_C(1):
{
t1699 = INT64_C(0);
break;
}
default: {
t1699 = (v9 + (INT64_C(2) * INT64_C(8)));
break;
}
}
int64_t t1701 = f_at_bytes(v8);
int64_t t1702;
uint8_t t1703 = f__manual(v0);
uint8_t t1704 = t1703;
switch (t1704) {
case INT64_C(1):
{
t1702 = (INT64_C(49436) | INT64_C(524288));
break;
}
default: {
t1702 = INT64_C(49436);
break;
}
}
int64_t t1705;
uint8_t t1706 = v11;
switch (t1706) {
case INT64_C(1):
{
int64_t t1707;
int32_t t1708 = v2->len;
uint8_t t1709 = (t1708 == 0);
switch (t1709) {
case INT64_C(1):
{
t1707 = INT64_C(0);
break;
}
default: {
int64_t t1710 = f_at_longs(v17);
t1707 = t1710;
break;
}
}
t1705 = t1707;
break;
}
default: {
int64_t t1711 = f_at_longs(v16);
t1705 = t1711;
break;
}
}
int64_t t1712 = f_at_longs(v18);
int64_t t1713 = f_at_longs(v19);
tn_arr * t1714 = tn_arr_new(12, 8, 134217978);
((int64_t *)t1714->p)[0] = v9;
((int64_t *)t1714->p)[1] = t1699;
((int64_t *)t1714->p)[2] = t1701;
((int64_t *)t1714->p)[3] = t1702;
((int64_t *)t1714->p)[4] = INT64_C(0);
((int64_t *)t1714->p)[5] = INT64_C(0);
((int64_t *)t1714->p)[6] = t1705;
((int64_t *)t1714->p)[7] = INT64_C(0);
((int64_t *)t1714->p)[8] = (v9 + (INT64_C(2) * INT64_C(8)));
((int64_t *)t1714->p)[9] = t1712;
((int64_t *)t1714->p)[10] = t1713;
((int64_t *)t1714->p)[11] = INT64_C(0);
int64_t t1715 = f__status(3, t1714);
v20 = t1715;
int64_t t1716 = (int64_t)5;
if (__builtin_expect((uint64_t)t1716 >= (uint64_t)v0->len, 0)) tn_panic(1, 134217992, t1716, v0->len);
((int64_t *)v0->p)[t1716] = INT64_C(1);
int32_t t1717 = f__size(v15, 0);
uint8_t t1718 = (t1717 > 0);
if (t1718) {
int64_t t1719 = (int64_t)1;
if (__builtin_expect((uint64_t)t1719 >= (uint64_t)v15->len, 0)) tn_panic(1, 134217993, t1719, v15->len);
int64_t t1720 = ((int64_t *)v15->p)[t1719];
t1718 = (t1720 != INT64_C(0));
}
if (t1718) {
int64_t t1721 = (int64_t)1;
if (__builtin_expect((uint64_t)t1721 >= (uint64_t)v15->len, 0)) tn_panic(1, 134217994, t1721, v15->len);
int64_t t1722 = ((int64_t *)v15->p)[t1721];
void * t1723 = f_pointer(t1722);
int32_t t1724 = f__size(v15, 0);
((void (*)(void *, void *, int32_t))*(void **)v5)(v5, t1723, t1724);
int64_t t1725 = (int64_t)1;
if (__builtin_expect((uint64_t)t1725 >= (uint64_t)v15->len, 0)) tn_panic(1, 134217995, t1725, v15->len);
int64_t t1726 = ((int64_t *)v15->p)[t1725];
tn_arr * t1727 = tn_arr_new(1, 8, 134217995);
((int64_t *)t1727->p)[0] = t1726;
int64_t t1728 = f__call_tls_schannel(4, t1727);
}
if ((v20 == INT64_C(2148074264))) {
return v10;
}
int32_t t1729 = f__kind(v12, 1);
uint8_t t1730 = (t1729 == 5);
if (t1730) {
int32_t t1731 = f__size(v12, 1);
t1730 = (t1731 > 0);
}
if (t1730) {
int32_t t1732 = f__size(v12, 1);
int32_t t1733; if (__builtin_expect(__builtin_sub_overflow(v4, t1732, &t1733), 0)) tn_panic(217, 134217998, 0, 0);
v10 = t1733;
} else {
uint8_t t1734 = (v20 == INT64_C(0));
if (!t1734) {
t1734 = (v20 == INT64_C(590610));
}
if (t1734) {
v10 = v4;
}
}
uint8_t t1735 = (v20 == INT64_C(590610));
if (!t1735) {
t1735 = (v20 == INT64_C(590624));
}
if (t1735) {
continue;
}
if ((v20 != INT64_C(0))) {
static const struct { int32_t len; char d[12]; } s1736 = { 11, { 104,97,110,100,115,104,97,107,101,58,32,0 } };
tn_str * t1737 = f__why(v20);
tn_str * t1738 = tn_concat(((tn_str *)&s1736), t1737);
uint8_t t1739 = f__fail_tls_schannel(v0, v6, t1738);
return v10;
}
int64_t t1740 = (int64_t)6;
if (__builtin_expect((uint64_t)t1740 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218004, t1740, v0->len);
int64_t t1741 = ((int64_t *)v0->p)[t1740];
uint8_t t1742 = (t1741 != INT64_C(0));
if (t1742) {
int64_t t1743 = (int64_t)11;
if (__builtin_expect((uint64_t)t1743 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218004, t1743, v0->len);
int64_t t1744 = ((int64_t *)v0->p)[t1743];
t1742 = (t1744 != INT64_C(0));
}
if (t1742) {
tn_str * t1745 = f__check(v0, v1);
v21 = t1745;
static const struct { int32_t len; char d[1]; } s1746 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v21, ((tn_str *)&s1746)))) {
static const struct { int32_t len; char d[34]; } s1747 = { 33, { 99,101,114,116,105,102,105,99,97,116,101,32,118,101,114,105,102,105,99,97,116,105,111,110,32,102,97,105,108,101,100,58,32,0 } };
tn_str * t1748 = tn_concat(((tn_str *)&s1747), v21);
uint8_t t1749 = f__fail_tls_schannel(v0, v6, t1748);
return v10;
}
}
f__opened(v0, v6, v7);
return v10;
}


return v10;
}
static void f__opened(tn_arr * v0, void * v1, void * v2) {
int64_t v3;
tn_arr * v4;
int64_t v5;
tn_arr * v6;
int64_t t1750 = f_at_longs(v0);
v3 = (t1750 + (INT64_C(2) * INT64_C(8)));
tn_arr * t1751 = tn_arr_fill(264, &(uint8_t){ 0 }, 1, 134218019);
v4 = t1751;
int64_t t1752 = f_at_bytes(v4);
tn_arr * t1753 = tn_arr_new(3, 8, 134218020);
((int64_t *)t1753->p)[0] = v3;
((int64_t *)t1753->p)[1] = INT64_C(35);
((int64_t *)t1753->p)[2] = t1752;
int64_t t1754 = f__status(5, t1753);
uint8_t t1755 = (t1754 == INT64_C(0));
if (t1755) {
int64_t t1756 = (int64_t)0;
if (__builtin_expect((uint64_t)t1756 >= (uint64_t)v4->len, 0)) tn_panic(1, 134218020, t1756, v4->len);
int32_t t1757 = ((tn_u8 *)v4->p)[t1756];
t1755 = (t1757 == 1);
}
if (t1755) {
int64_t t1758 = f_at_bytes(v4);
v5 = (t1758 + INT64_C(9));
int64_t t1759 = (int64_t)8;
if (__builtin_expect((uint64_t)t1759 >= (uint64_t)v4->len, 0)) tn_panic(1, 134218022, t1759, v4->len);
int32_t t1760 = ((tn_u8 *)v4->p)[t1759];
tn_str * t1761 = f_from_text(v5, t1760);
((void (*)(void *, tn_str *))*(void **)v2)(v2, t1761);
}
tn_arr * t1762 = tn_arr_fill(5, &(int32_t){ 0 }, 4, 134218024);
v6 = t1762;
int64_t t1763 = f_at_ints(v6);
tn_arr * t1764 = tn_arr_new(3, 8, 134218025);
((int64_t *)t1764->p)[0] = v3;
((int64_t *)t1764->p)[1] = INT64_C(4);
((int64_t *)t1764->p)[2] = t1763;
int64_t t1765 = f__status(5, t1764);
if ((t1765 != INT64_C(0))) {
static const struct { int32_t len; char d[26]; } s1766 = { 25, { 99,97,110,110,111,116,32,113,117,101,114,121,32,115,116,114,101,97,109,32,115,105,122,101,115,0 } };
uint8_t t1767 = f__fail_tls_schannel(v0, v1, ((tn_str *)&s1766));
return;
}
int64_t t1768 = (int64_t)7;
int64_t t1769 = (int64_t)0;
if (__builtin_expect((uint64_t)t1769 >= (uint64_t)v6->len, 0)) tn_panic(1, 134218029, t1769, v6->len);
int32_t t1770 = ((int32_t *)v6->p)[t1769];
if (__builtin_expect((uint64_t)t1768 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218029, t1768, v0->len);
((int64_t *)v0->p)[t1768] = ((int64_t)t1770);
int64_t t1771 = (int64_t)8;
int64_t t1772 = (int64_t)1;
if (__builtin_expect((uint64_t)t1772 >= (uint64_t)v6->len, 0)) tn_panic(1, 134218030, t1772, v6->len);
int32_t t1773 = ((int32_t *)v6->p)[t1772];
if (__builtin_expect((uint64_t)t1771 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218030, t1771, v0->len);
((int64_t *)v0->p)[t1771] = ((int64_t)t1773);
int64_t t1774 = (int64_t)9;
int64_t t1775 = (int64_t)2;
if (__builtin_expect((uint64_t)t1775 >= (uint64_t)v6->len, 0)) tn_panic(1, 134218031, t1775, v6->len);
int32_t t1776 = ((int32_t *)v6->p)[t1775];
if (__builtin_expect((uint64_t)t1774 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218031, t1774, v0->len);
((int64_t *)v0->p)[t1774] = ((int64_t)t1776);
int64_t t1777 = (int64_t)10;
if (__builtin_expect((uint64_t)t1777 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218032, t1777, v0->len);
((int64_t *)v0->p)[t1777] = INT64_C(1);
}
static tn_str * f__check(tn_arr * v0, tn_str * v1) {
tn_arr * v2;
int64_t v3;
int64_t v4;
int64_t v5;
tn_arr * v6;
tn_arr * v7;
uint8_t v8;
int64_t v9;
tn_str * v10;
int64_t v11;
int64_t v12;
int64_t v13;
int64_t v14;
tn_arr * t1778 = tn_arr_new(1, 8, 134218038);
((int64_t *)t1778->p)[0] = INT64_C(0);
v2 = t1778;
int64_t t1779 = f_at_longs(v0);
int64_t t1780 = f_at_longs(v2);
tn_arr * t1781 = tn_arr_new(3, 8, 134218039);
((int64_t *)t1781->p)[0] = (t1779 + (INT64_C(2) * INT64_C(8)));
((int64_t *)t1781->p)[1] = INT64_C(83);
((int64_t *)t1781->p)[2] = t1780;
int64_t t1782 = f__status(5, t1781);
uint8_t t1783 = (t1782 != INT64_C(0));
if (!t1783) {
int64_t t1784 = (int64_t)0;
if (__builtin_expect((uint64_t)t1784 >= (uint64_t)v2->len, 0)) tn_panic(1, 134218039, t1784, v2->len);
int64_t t1785 = ((int64_t *)v2->p)[t1784];
t1783 = (t1785 == INT64_C(0));
}
if (t1783) {
static const struct { int32_t len; char d[22]; } s1786 = { 21, { 110,111,32,115,101,114,118,101,114,32,99,101,114,116,105,102,105,99,97,116,101,0 } };
return ((tn_str *)&s1786);
}
int64_t t1787 = (int64_t)0;
if (__builtin_expect((uint64_t)t1787 >= (uint64_t)v2->len, 0)) tn_panic(1, 134218042, t1787, v2->len);
int64_t t1788 = ((int64_t *)v2->p)[t1787];
v3 = t1788;
tn_arr * t1789 = tn_arr_new(1, 8, 134218043);
((int64_t *)t1789->p)[0] = INT64_C(11);
int64_t t1790 = f__call_tls_schannel(8, t1789);
v4 = t1790;
int64_t t1791 = f_peek((v3 + INT64_C(32)), 8);
v5 = t1791;
if ((v5 != INT64_C(0))) {
tn_arr * t1792 = tn_arr_new(2, 8, 134218045);
((int64_t *)t1792->p)[0] = v4;
((int64_t *)t1792->p)[1] = v5;
int64_t t1793 = f__call_tls_schannel(12, t1792);
}
int64_t t1794 = (int64_t)6;
if (__builtin_expect((uint64_t)t1794 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218046, t1794, v0->len);
int64_t t1795 = ((int64_t *)v0->p)[t1794];
tn_arr * t1796 = tn_arr_new(2, 8, 134218046);
((int64_t *)t1796->p)[0] = v4;
((int64_t *)t1796->p)[1] = t1795;
int64_t t1797 = f__call_tls_schannel(12, t1796);
tn_arr * t1798 = tn_arr_new(4, 8, 134218047);
((int64_t *)t1798->p)[0] = INT64_C(32);
((int64_t *)t1798->p)[1] = INT64_C(0);
((int64_t *)t1798->p)[2] = INT64_C(0);
((int64_t *)t1798->p)[3] = INT64_C(0);
v6 = t1798;
tn_arr * t1799 = tn_arr_new(1, 8, 134218048);
((int64_t *)t1799->p)[0] = INT64_C(0);
v7 = t1799;
int64_t t1800 = f_at_longs(v6);
int64_t t1801 = f_at_longs(v7);
tn_arr * t1802 = tn_arr_new(8, 8, 134218049);
((int64_t *)t1802->p)[0] = INT64_C(0);
((int64_t *)t1802->p)[1] = v3;
((int64_t *)t1802->p)[2] = INT64_C(0);
((int64_t *)t1802->p)[3] = v4;
((int64_t *)t1802->p)[4] = t1800;
((int64_t *)t1802->p)[5] = INT64_C(0);
((int64_t *)t1802->p)[6] = INT64_C(0);
((int64_t *)t1802->p)[7] = t1801;
int64_t t1803 = f__call_tls_schannel(13, t1802);
int32_t t1804 = f_small(t1803);
v8 = (t1804 != 0);
int64_t t1805 = (int64_t)0;
if (__builtin_expect((uint64_t)t1805 >= (uint64_t)v7->len, 0)) tn_panic(1, 134218050, t1805, v7->len);
int64_t t1806 = ((int64_t *)v7->p)[t1805];
v9 = t1806;
static const struct { int32_t len; char d[1]; } s1807 = { 0, { 0 } };
v10 = ((tn_str *)&s1807);
int64_t t1808;
uint8_t t1809 = (v9 != INT64_C(0));
if (t1809) {
int64_t t1810 = f_peek((v9 + INT64_C(12)), 4);
t1809 = (t1810 > INT64_C(0));
}
uint8_t t1811 = t1809;
switch (t1811) {
case INT64_C(1):
{
int64_t t1812 = f_peek((v9 + INT64_C(16)), 8);
int64_t t1813 = f_peek(t1812, 8);
t1808 = t1813;
break;
}
default: {
t1808 = INT64_C(0);
break;
}
}
v11 = t1808;
int64_t t1814;
uint8_t t1815 = (v11 != INT64_C(0));
switch (t1815) {
case INT64_C(1):
{
int64_t t1816 = f_peek((v11 + INT64_C(12)), 4);
t1814 = t1816;
break;
}
default: {
t1814 = INT64_C(0);
break;
}
}
v12 = t1814;
uint8_t t1817 = (!v8);
if (!t1817) {
t1817 = (v12 == INT64_C(0));
}
if (t1817) {
static const struct { int32_t len; char d[37]; } s1818 = { 36, { 99,97,110,110,111,116,32,98,117,105,108,100,32,116,104,101,32,99,101,114,116,105,102,105,99,97,116,101,32,99,104,97,105,110,58,32,0 } };
tn_arr * t1819 = tn_arr_new(0, 8, 134218054);
int64_t t1820 = f__status(19, t1819);
tn_str * t1821 = f__why(t1820);
tn_str * t1822 = tn_concat(((tn_str *)&s1818), t1821);
v10 = t1822;
} else {
int64_t t1823 = f_peek((v11 + INT64_C(16)), 8);
int64_t t1824 = f_peek((t1823 + ((v12 - INT64_C(1)) * INT64_C(8))), 8);
v13 = t1824;
int64_t t1825 = (int64_t)6;
if (__builtin_expect((uint64_t)t1825 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218056, t1825, v0->len);
int64_t t1826 = ((int64_t *)v0->p)[t1825];
int64_t t1827 = f_peek((v13 + INT64_C(8)), 8);
tn_arr * t1828 = tn_arr_new(6, 8, 134218056);
((int64_t *)t1828->p)[0] = t1826;
((int64_t *)t1828->p)[1] = INT64_C(1);
((int64_t *)t1828->p)[2] = INT64_C(0);
((int64_t *)t1828->p)[3] = INT64_C(851968);
((int64_t *)t1828->p)[4] = t1827;
((int64_t *)t1828->p)[5] = INT64_C(0);
int64_t t1829 = f__call_tls_schannel(14, t1828);
v14 = t1829;
tn_str * t1830 = f__policy(v9, v1, (v14 != INT64_C(0)));
v10 = t1830;
if ((v14 != INT64_C(0))) {
tn_arr * t1831 = tn_arr_new(1, 8, 134218058);
((int64_t *)t1831->p)[0] = v14;
int64_t t1832 = f__call_tls_schannel(16, t1831);
}
}
if ((v9 != INT64_C(0))) {
tn_arr * t1833 = tn_arr_new(1, 8, 134218060);
((int64_t *)t1833->p)[0] = v9;
int64_t t1834 = f__call_tls_schannel(17, t1833);
}
tn_arr * t1835 = tn_arr_new(2, 8, 134218061);
((int64_t *)t1835->p)[0] = v4;
((int64_t *)t1835->p)[1] = INT64_C(0);
int64_t t1836 = f__call_tls_schannel(9, t1835);
tn_arr * t1837 = tn_arr_new(1, 8, 134218062);
((int64_t *)t1837->p)[0] = v3;
int64_t t1838 = f__call_tls_schannel(16, t1837);
return v10;
}
static tn_str * f__policy(int64_t v0, tn_str * v1, uint8_t v2) {
tn_arr * v3;
int32_t v4;
tn_arr * v5;
tn_arr * v6;
tn_arr * v7;
int64_t v8;
int32_t t1839 = v1->len;
int32_t t1840; if (__builtin_expect(__builtin_add_overflow(t1839, 1, &t1840), 0)) tn_panic(217, 134218067, 0, 0);
tn_arr * t1841 = tn_arr_fill(t1840, &(uint16_t){ 0 }, 2, 134218067);
v3 = t1841;
int32_t t1842 = v1->len;
int32_t t1843 = t1842;
int64_t l1844 = v3->len; void *d1844 = v3->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t1843, l1844), 1, 1.0)) {
for (v4 = 0; v4 < t1843; v4++) { 
int64_t t1846 = (int64_t)v4;
int64_t t1847 = (int64_t)v4;
if (__builtin_expect((uint64_t)t1847 >= (uint64_t)v1->len, 0)) tn_panic(1, 134218068, t1847, v1->len);
int32_t t1848 = (uint8_t)v1->d[t1847];
((uint16_t *)d1844)[t1846] = t1848;
}
} else {
for (v4 = 0; v4 < t1843; v4++) { 
int64_t t1850 = (int64_t)v4;
int64_t t1851 = (int64_t)v4;
if (__builtin_expect((uint64_t)t1851 >= (uint64_t)v1->len, 0)) tn_panic(1, 134218068, t1851, v1->len);
int32_t t1852 = (uint8_t)v1->d[t1851];
if (__builtin_expect((uint64_t)t1850 >= (uint64_t)l1844, 0)) tn_panic(1, 134218068, t1850, l1844);
((uint16_t *)d1844)[t1850] = t1852;
}

}

int64_t t1853 = f__two(INT64_C(24), INT64_C(2));
int64_t t1854;
uint8_t t1855 = v2;
switch (t1855) {
case INT64_C(1):
{
t1854 = INT64_C(256);
break;
}
default: {
t1854 = INT64_C(0);
break;
}
}
int64_t t1856 = f_at_shorts(v3);
tn_arr * t1857 = tn_arr_new(3, 8, 134218069);
((int64_t *)t1857->p)[0] = t1853;
((int64_t *)t1857->p)[1] = t1854;
((int64_t *)t1857->p)[2] = t1856;
v5 = t1857;
int64_t t1858 = f_at_longs(v5);
tn_arr * t1859 = tn_arr_new(2, 8, 134218070);
((int64_t *)t1859->p)[0] = INT64_C(16);
((int64_t *)t1859->p)[1] = t1858;
v6 = t1859;
tn_arr * t1860 = tn_arr_new(3, 8, 134218071);
((int64_t *)t1860->p)[0] = INT64_C(24);
((int64_t *)t1860->p)[1] = INT64_C(0);
((int64_t *)t1860->p)[2] = INT64_C(0);
v7 = t1860;
int64_t t1861 = f_at_longs(v6);
int64_t t1862 = f_at_longs(v7);
tn_arr * t1863 = tn_arr_new(4, 8, 134218072);
((int64_t *)t1863->p)[0] = INT64_C(4);
((int64_t *)t1863->p)[1] = v0;
((int64_t *)t1863->p)[2] = t1861;
((int64_t *)t1863->p)[3] = t1862;
int64_t t1864 = f__call_tls_schannel(15, t1863);
int32_t t1865 = f_small(t1864);
if ((t1865 == 0)) {
static const struct { int32_t len; char d[28]; } s1866 = { 27, { 99,104,97,105,110,32,112,111,108,105,99,121,32,99,104,101,99,107,32,102,97,105,108,101,100,58,32,0 } };
tn_arr * t1867 = tn_arr_new(0, 8, 134218073);
int64_t t1868 = f__status(19, t1867);
tn_str * t1869 = f__why(t1868);
tn_str * t1870 = tn_concat(((tn_str *)&s1866), t1869);
return t1870;
}
int64_t t1871 = (int64_t)0;
if (__builtin_expect((uint64_t)t1871 >= (uint64_t)v7->len, 0)) tn_panic(1, 134218075, t1871, v7->len);
int64_t t1872 = ((int64_t *)v7->p)[t1871];
v8 = ((t1872 >> (32 & 63)) & INT64_C(4294967295));
tn_str * t1873;
uint8_t t1874 = (v8 == INT64_C(0));
switch (t1874) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s1875 = { 0, { 0 } };
t1873 = ((tn_str *)&s1875);
break;
}
default: {
tn_str * t1876 = f__why(v8);
t1873 = t1876;
break;
}
}
return t1873;
}
static inline int32_t f_write_tls_schannel(tn_arr * v0, int64_t v1, int32_t v2, void * v3, void * v4) {
int32_t v5;
int32_t v6;
int32_t v7;
tn_arr * v8;
int64_t v9;
int32_t v10;
int32_t v11;
tn_arr * v12;
tn_arr * v13;
int64_t v14;
int64_t t1877 = (int64_t)7;
if (__builtin_expect((uint64_t)t1877 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218081, t1877, v0->len);
int64_t t1878 = ((int64_t *)v0->p)[t1877];
if (__builtin_expect((int32_t)t1878 != t1878, 0)) tn_panic(17, 134218081, t1878, 4);
v5 = ((int32_t)t1878);
int64_t t1879 = (int64_t)8;
if (__builtin_expect((uint64_t)t1879 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218082, t1879, v0->len);
int64_t t1880 = ((int64_t *)v0->p)[t1879];
if (__builtin_expect((int32_t)t1880 != t1880, 0)) tn_panic(17, 134218082, t1880, 4);
v6 = ((int32_t)t1880);
int64_t t1881 = (int64_t)9;
if (__builtin_expect((uint64_t)t1881 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218083, t1881, v0->len);
int64_t t1882 = ((int64_t *)v0->p)[t1881];
if (__builtin_expect((int32_t)t1882 != t1882, 0)) tn_panic(17, 134218083, t1882, 4);
v7 = ((int32_t)t1882);
int32_t t1883;
uint8_t t1884 = (v2 < v7);
switch (t1884) {
case INT64_C(1):
{
t1883 = v2;
break;
}
default: {
t1883 = v7;
break;
}
}
int32_t t1885; if (__builtin_expect(__builtin_add_overflow(v5, t1883, &t1885), 0)) tn_panic(217, 134218084, 0, 0);
int32_t t1886; if (__builtin_expect(__builtin_add_overflow(t1885, v6, &t1886), 0)) tn_panic(217, 134218084, 0, 0);
tn_arr * t1887 = tn_arr_fill(t1886, &(uint8_t){ 0 }, 1, 134218084);
v8 = t1887;
int64_t t1888 = f_at_bytes(v8);
v9 = t1888;
v10 = 0;
for (;;) { 
if (!(v10 < v2)) break;
int32_t t1890;
int32_t t1891; if (__builtin_expect(__builtin_sub_overflow(v2, v10, &t1891), 0)) tn_panic(217, 134218088, 0, 0);
uint8_t t1892 = (t1891 < v7);
switch (t1892) {
case INT64_C(1):
{
int32_t t1893; if (__builtin_expect(__builtin_sub_overflow(v2, v10, &t1893), 0)) tn_panic(217, 134218088, 0, 0);
t1890 = t1893;
break;
}
default: {
t1890 = v7;
break;
}
}
v11 = t1890;
f_copy((v9 + ((int64_t)v5)), (v1 + ((int64_t)v10)), ((int64_t)v11));
tn_arr * t1894 = tn_arr_fill(8, &(int64_t){ INT64_C(0) }, 8, 134218090);
v12 = t1894;
f__set_tls_schannel(v12, 0, v5, 7, v9);
f__set_tls_schannel(v12, 1, v11, 1, (v9 + ((int64_t)v5)));
f__set_tls_schannel(v12, 2, v6, 6, ((v9 + ((int64_t)v5)) + ((int64_t)v11)));
tn_arr * t1895 = f__list(v12);
v13 = t1895;
int64_t t1896 = f_at_longs(v0);
int64_t t1897 = f_at_longs(v13);
tn_arr * t1898 = tn_arr_new(4, 8, 134218095);
((int64_t *)t1898->p)[0] = (t1896 + (INT64_C(2) * INT64_C(8)));
((int64_t *)t1898->p)[1] = INT64_C(0);
((int64_t *)t1898->p)[2] = t1897;
((int64_t *)t1898->p)[3] = INT64_C(0);
int64_t t1899 = f__status(6, t1898);
v14 = t1899;
if ((v14 != INT64_C(0))) {
static const struct { int32_t len; char d[17]; } s1900 = { 16, { 69,110,99,114,121,112,116,77,101,115,115,97,103,101,58,32,0 } };
tn_str * t1901 = f__why(v14);
tn_str * t1902 = tn_concat(((tn_str *)&s1900), t1901);
uint8_t t1903 = f__fail_tls_schannel(v0, v4, t1902);
return v10;
}
void * t1904 = f_pointer(v9);
int32_t t1905 = f__size(v12, 0);
int32_t t1906 = f__size(v12, 1);
int32_t t1907; if (__builtin_expect(__builtin_add_overflow(t1905, t1906, &t1907), 0)) tn_panic(217, 134218100, 0, 0);
int32_t t1908 = f__size(v12, 2);
int32_t t1909; if (__builtin_expect(__builtin_add_overflow(t1907, t1908, &t1909), 0)) tn_panic(217, 134218100, 0, 0);
((void (*)(void *, void *, int32_t))*(void **)v3)(v3, t1904, t1909);
int32_t t1910; if (__builtin_expect(__builtin_add_overflow(v10, v11, &t1910), 0)) tn_panic(217, 134218101, 0, 0);
v10 = t1910;
}


return v10;
}
static inline int32_t f_read_tls_schannel(tn_arr * v0, tn_str * v1, int64_t v2, int32_t v3, void * v4, void * v5, void * v6, void * v7) {
int32_t v8;
tn_arr * v9;
tn_arr * v10;
int64_t v11;
int32_t v12;
int32_t v13;
v8 = 0;
for (;;) { 
uint8_t t1911 = (v8 < v3);
if (t1911) {
int64_t t1912 = (int64_t)10;
if (__builtin_expect((uint64_t)t1912 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218109, t1912, v0->len);
int64_t t1913 = ((int64_t *)v0->p)[t1912];
t1911 = (t1913 == INT64_C(1));
}
if (!t1911) break;
tn_arr * t1915 = tn_arr_fill(8, &(int64_t){ INT64_C(0) }, 8, 134218110);
v9 = t1915;
int32_t t1916; if (__builtin_expect(__builtin_sub_overflow(v3, v8, &t1916), 0)) tn_panic(217, 134218111, 0, 0);
f__set_tls_schannel(v9, 0, t1916, 1, (v2 + ((int64_t)v8)));
tn_arr * t1917 = f__list(v9);
v10 = t1917;
int64_t t1918 = f_at_longs(v0);
int64_t t1919 = f_at_longs(v10);
tn_arr * t1920 = tn_arr_new(4, 8, 134218113);
((int64_t *)t1920->p)[0] = (t1918 + (INT64_C(2) * INT64_C(8)));
((int64_t *)t1920->p)[1] = t1919;
((int64_t *)t1920->p)[2] = INT64_C(0);
((int64_t *)t1920->p)[3] = INT64_C(0);
int64_t t1921 = f__status(7, t1920);
v11 = t1921;
if ((v11 == INT64_C(2148074264))) {
return v8;
}
if ((v11 == INT64_C(590615))) {
int64_t t1922 = (int64_t)10;
if (__builtin_expect((uint64_t)t1922 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218116, t1922, v0->len);
((int64_t *)v0->p)[t1922] = INT64_C(2);
return v8;
}
uint8_t t1923 = (v11 != INT64_C(0));
if (t1923) {
t1923 = (v11 != INT64_C(590625));
}
if (t1923) {
static const struct { int32_t len; char d[17]; } s1924 = { 16, { 68,101,99,114,121,112,116,77,101,115,115,97,103,101,58,32,0 } };
tn_str * t1925 = f__why(v11);
tn_str * t1926 = tn_concat(((tn_str *)&s1924), t1925);
uint8_t t1927 = f__fail_tls_schannel(v0, v6, t1926);
return v8;
}
v8 = v3;
{
for (v12 = 0; v12 < 4; v12++) { 
int32_t t1929 = f__size(v9, v12);
v13 = t1929;
if ((v13 == 0)) {
continue;
}
int32_t t1930 = f__kind(v9, v12);
if ((t1930 == 1)) {
int64_t t1931 = (((int64_t)v12 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t1931 >= (uint64_t)v9->len, 0)) tn_panic(1, 134218127, t1931, v9->len);
int64_t t1932 = ((int64_t *)v9->p)[t1931];
void * t1933 = f_pointer(t1932);
((void (*)(void *, void *, int32_t))*(void **)v4)(v4, t1933, v13);
} else {
int32_t t1934 = f__kind(v9, v12);
if ((t1934 == 5)) {
int32_t t1935; if (__builtin_expect(__builtin_sub_overflow(v3, v13, &t1935), 0)) tn_panic(217, 134218127, 0, 0);
v8 = t1935;
}
}
}

}

if ((v11 == INT64_C(590625))) {
int64_t t1936 = (int64_t)10;
if (__builtin_expect((uint64_t)t1936 >= (uint64_t)v0->len, 0)) tn_panic(1, 134218130, t1936, v0->len);
((int64_t *)v0->p)[t1936] = INT64_C(0);
#if __SIZEOF_POINTER__ == 8
tn_arr * t1937 = tn_arr_new(0, 8, 134218131);
#else
tn_arr * t1937 = tn_arr_new(0, 4, 134218131);
#endif
int32_t t1938; if (__builtin_expect(__builtin_sub_overflow(v3, v8, &t1938), 0)) tn_panic(217, 134218131, 0, 0);
int32_t t1939 = f_shake_tls_schannel(v0, v1, t1937, (v2 + ((int64_t)v8)), t1938, v5, v6, v7);
int32_t t1940; if (__builtin_expect(__builtin_add_overflow(v8, t1939, &t1940), 0)) tn_panic(217, 134218131, 0, 0);
v8 = t1940;
}
}


return v8;
}
static void f_simple(void * v0, int32_t v1) {
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v0)(v0, v1, (0.0f), (0.0f), (0.0f), (0.0f), INT64_C(0), 0);
}
static tn_str * f__file(tn_str * v0) {
tn_arr * v1;
int32_t v2;
tn_arr * v3;
int32_t v4;
tn_arr * t1941 = f_text_native(v0);
v1 = t1941;
static const struct { int32_t len; char d[5]; } s1942 = { 4, { 111,112,101,110,0 } };
int64_t t1943 = f_at_bytes(v1);
int64_t t1944 = f_system(((tn_str *)&s1942), t1943, INT64_C(524288), INT64_C(0));
int32_t t1945 = f_small(t1944);
v2 = t1945;
if ((v2 < 0)) {
static const struct { int32_t len; char d[1]; } s1946 = { 0, { 0 } };
return ((tn_str *)&s1946);
}
tn_arr * t1947 = tn_arr_fill(8192, &(uint8_t){ 0 }, 1, 167772175);
v3 = t1947;
static const struct { int32_t len; char d[5]; } s1948 = { 4, { 114,101,97,100,0 } };
int64_t t1949 = f_at_bytes(v3);
int64_t t1950 = f_system(((tn_str *)&s1948), ((int64_t)v2), t1949, INT64_C(8192));
int32_t t1951 = f_small(t1950);
v4 = t1951;
static const struct { int32_t len; char d[6]; } s1952 = { 5, { 99,108,111,115,101,0 } };
int64_t t1953 = f_system(((tn_str *)&s1952), ((int64_t)v2), INT64_C(0), INT64_C(0));
tn_str * t1954;
uint8_t t1955 = (v4 > 0);
switch (t1955) {
case INT64_C(1):
{
tn_arr * t1956 = tn_arr_slice(v3, 0, (int64_t)v4, 1, 167772178);
tn_str * t1957 = tn_str_bytes(t1956);
t1954 = t1957;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s1958 = { 0, { 0 } };
t1954 = ((tn_str *)&s1958);
break;
}
}
return t1954;
}
static inline int64_t f__number(tn_str * v0, int32_t v1) {
int32_t v2;
int64_t v3;
v2 = v1;
for (;;) { 
int32_t t1959 = v0->len;
uint8_t t1960 = (v2 < t1959);
if (t1960) {
int64_t t1961 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1961 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772184, t1961, v0->len);
int32_t t1962 = (uint8_t)v0->d[t1961];
uint8_t t1963 = (t1962 == 32);
if (!t1963) {
int64_t t1964 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1964 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772184, t1964, v0->len);
int32_t t1965 = (uint8_t)v0->d[t1964];
t1963 = (t1965 == 9);
}
t1960 = t1963;
}
if (!t1960) break;
v2 = (v2 + 1);
}


v3 = INT64_C(-1);
for (;;) { 
int32_t t1967 = v0->len;
uint8_t t1968 = (v2 < t1967);
if (t1968) {
int64_t t1969 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1969 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772186, t1969, v0->len);
int32_t t1970 = (uint8_t)v0->d[t1969];
t1968 = (t1970 >= 48);
}
uint8_t t1971 = t1968;
if (t1971) {
int64_t t1972 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1972 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772186, t1972, v0->len);
int32_t t1973 = (uint8_t)v0->d[t1972];
t1971 = (t1973 <= 57);
}
if (!t1971) break;
int64_t t1975 = INT64_C(0);
int64_t t1976 = t1975 > v3 ? t1975 : v3;
int64_t t1977 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1977 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772187, t1977, v0->len);
int32_t t1978 = (uint8_t)v0->d[t1977];
v3 = ((t1976 * INT64_C(10)) + (((int64_t)t1978) - INT64_C(48)));
v2 = (v2 + 1);
}


return v3;
}
static inline int64_t f__line(tn_str * v0, tn_str * v1) {
tn_str * v2;
int64_t v3;
char *mark = tn_mark();
tn_str * t1979 = v0;
static const struct { int32_t len; char d[2]; } s1980 = { 1, { 10,0 } };
tn_str * t1981 = ((tn_str *)&s1980);
tn_side sv0; tn_side_enter(&sv0);
char *m1982 = tn_mark();
int64_t att1979 = 0;
for (;;) { tn_release(m1982);
tn_str *pt1979 = tn_split_next(t1979, t1981, &att1979, 167772195);
if (!pt1979) break;
v2 = pt1979;
uint8_t t1984 = tn_starts(v2, v1);
if (t1984) {
int32_t t1985 = v1->len;
int64_t t1986 = f__number(v2, t1985);
v3 = t1986;
int64_t t1987;
uint8_t t1988 = (v3 < INT64_C(0));
switch (t1988) {
case INT64_C(1):
{
t1987 = INT64_C(-1);
break;
}
default: {
t1987 = (v3 * INT64_C(1024));
break;
}
}
int64_t t1989 = t1987;
tn_side_exit(&sv0);
int64_t t1990 = t1989;
tn_release(mark); return t1990;
}
}
tn_release(m1982);
tn_side_exit(&sv0);
int64_t t1991 = INT64_C(-1);
tn_release(mark); return t1991;
}
static void f_linux_memory(tn_arr * v0) {
tn_str * v1;
int32_t v2;
int64_t v3;
tn_str * v4;
char *mark = tn_mark();
static const struct { int32_t len; char d[17]; } s1992 = { 16, { 47,112,114,111,99,47,115,101,108,102,47,115,116,97,116,109,0 } };
tn_str * t1993 = f__file(((tn_str *)&s1992));
v1 = t1993;
v2 = 0;
for (;;) { 
int32_t t1994 = v1->len;
uint8_t t1995 = (v2 < t1994);
if (t1995) {
int64_t t1996 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1996 >= (uint64_t)v1->len, 0)) tn_panic(1, 167772208, t1996, v1->len);
int32_t t1997 = (uint8_t)v1->d[t1996];
t1995 = (t1997 != 32);
}
if (!t1995) break;
v2 = (v2 + 1);
}


int64_t t1999 = f__number(v1, v2);
v3 = t1999;
int64_t t2000 = (int64_t)0;
int64_t t2001;
uint8_t t2002 = (v3 < INT64_C(0));
switch (t2002) {
case INT64_C(1):
{
t2001 = INT64_C(-1);
break;
}
default: {
static const struct { int32_t len; char d[12]; } s2003 = { 11, { 103,101,116,112,97,103,101,115,105,122,101,0 } };
int64_t t2004 = f_system(((tn_str *)&s2003), INT64_C(0), INT64_C(0), INT64_C(0));
t2001 = (v3 * t2004);
break;
}
}
if (__builtin_expect((uint64_t)t2000 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772210, t2000, v0->len);
((int64_t *)v0->p)[t2000] = t2001;
static const struct { int32_t len; char d[14]; } s2005 = { 13, { 47,112,114,111,99,47,109,101,109,105,110,102,111,0 } };
tn_str * t2006 = f__file(((tn_str *)&s2005));
v4 = t2006;
int64_t t2007 = (int64_t)1;
static const struct { int32_t len; char d[14]; } s2008 = { 13, { 77,101,109,65,118,97,105,108,97,98,108,101,58,0 } };
int64_t t2009 = f__line(v4, ((tn_str *)&s2008));
if (__builtin_expect((uint64_t)t2007 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772212, t2007, v0->len);
((int64_t *)v0->p)[t2007] = t2009;
int64_t t2010 = (int64_t)2;
static const struct { int32_t len; char d[10]; } s2011 = { 9, { 77,101,109,84,111,116,97,108,58,0 } };
int64_t t2012 = f__line(v4, ((tn_str *)&s2011));
if (__builtin_expect((uint64_t)t2010 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772213, t2010, v0->len);
((int64_t *)v0->p)[t2010] = t2012;
tn_release(mark);
}
static tn_str * f_linux_release(void) {
tn_arr * v0;
tn_arr * t2013 = tn_arr_fill(400, &(uint8_t){ 0 }, 1, 167772217);
v0 = t2013;
static const struct { int32_t len; char d[6]; } s2014 = { 5, { 117,110,97,109,101,0 } };
int64_t t2015 = f_at_bytes(v0);
int64_t t2016 = f_system(((tn_str *)&s2014), t2015, INT64_C(0), INT64_C(0));
int32_t t2017 = f_small(t2016);
if ((t2017 != 0)) {
static const struct { int32_t len; char d[1]; } s2018 = { 0, { 0 } };
return ((tn_str *)&s2018);
}
int64_t t2019 = f_at_bytes(v0);
tn_str * t2020 = f_from_text((t2019 + INT64_C(130)), 65);
return t2020;
}
static tn_str * f_android_property(tn_str * v0) {
tn_arr * v1;
tn_arr * v2;
int32_t v3;
tn_arr * t2021 = f_text_native(v0);
v1 = t2021;
tn_arr * t2022 = tn_arr_fill(92, &(uint8_t){ 0 }, 1, 167772224);
v2 = t2022;
static const struct { int32_t len; char d[22]; } s2023 = { 21, { 95,95,115,121,115,116,101,109,95,112,114,111,112,101,114,116,121,95,103,101,116,0 } };
int64_t t2024 = f_at_bytes(v1);
int64_t t2025 = f_at_bytes(v2);
int64_t t2026 = f_system(((tn_str *)&s2023), t2024, t2025, INT64_C(0));
int32_t t2027 = f_small(t2026);
v3 = t2027;
tn_str * t2028;
uint8_t t2029 = (v3 > 0);
switch (t2029) {
case INT64_C(1):
{
int64_t t2030 = f_at_bytes(v2);
tn_str * t2031 = f_from_text(t2030, 92);
t2028 = t2031;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s2032 = { 0, { 0 } };
t2028 = ((tn_str *)&s2032);
break;
}
}
return t2028;
}
static inline int32_t f_android_heat(tn_arr * v0) {
int64_t v1;
int64_t v2;
int64_t v3;
int64_t t2033 = (int64_t)0;
if (__builtin_expect((uint64_t)t2033 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772231, t2033, v0->len);
int64_t t2034 = ((int64_t *)v0->p)[t2033];
if ((t2034 == INT64_C(0))) {
int64_t t2035 = (int64_t)0;
if (__builtin_expect((uint64_t)t2035 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772232, t2035, v0->len);
((int64_t *)v0->p)[t2035] = INT64_C(-1);
static const struct { int32_t len; char d[14]; } s2036 = { 13, { 108,105,98,97,110,100,114,111,105,100,46,115,111,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t2037 = tn_arr_new(1, 8, 167772233);
#else
tn_arr * t2037 = tn_arr_new(1, 4, 167772233);
#endif
((tn_str * *)t2037->p)[0] = ((tn_str *)&s2036);
int64_t t2038 = f_library(t2037);
v1 = t2038;
if ((v1 == INT64_C(0))) {
return (-1);
}
static const struct { int32_t len; char d[24]; } s2039 = { 23, { 65,84,104,101,114,109,97,108,95,97,99,113,117,105,114,101,77,97,110,97,103,101,114,0 } };
int64_t t2040 = f_symbol(v1, ((tn_str *)&s2039));
v2 = t2040;
static const struct { int32_t len; char d[33]; } s2041 = { 32, { 65,84,104,101,114,109,97,108,95,103,101,116,67,117,114,114,101,110,116,84,104,101,114,109,97,108,83,116,97,116,117,115,0 } };
int64_t t2042 = f_symbol(v1, ((tn_str *)&s2041));
v3 = t2042;
uint8_t t2043 = (v2 == INT64_C(0));
if (!t2043) {
t2043 = (v3 == INT64_C(0));
}
if (t2043) {
return (-1);
}
int64_t t2044 = (int64_t)1;
int64_t t2045 = f_call(v2, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
if (__builtin_expect((uint64_t)t2044 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772238, t2044, v0->len);
((int64_t *)v0->p)[t2044] = t2045;
int64_t t2046 = (int64_t)1;
if (__builtin_expect((uint64_t)t2046 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772239, t2046, v0->len);
int64_t t2047 = ((int64_t *)v0->p)[t2046];
if ((t2047 != INT64_C(0))) {
int64_t t2048 = (int64_t)0;
if (__builtin_expect((uint64_t)t2048 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772239, t2048, v0->len);
((int64_t *)v0->p)[t2048] = v3;
}
}
int32_t t2049;
int64_t t2050 = (int64_t)0;
if (__builtin_expect((uint64_t)t2050 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772241, t2050, v0->len);
int64_t t2051 = ((int64_t *)v0->p)[t2050];
uint8_t t2052 = (t2051 == INT64_C(-1));
switch (t2052) {
case INT64_C(1):
{
t2049 = (-1);
break;
}
default: {
int64_t t2053 = (int64_t)0;
if (__builtin_expect((uint64_t)t2053 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772241, t2053, v0->len);
int64_t t2054 = ((int64_t *)v0->p)[t2053];
int64_t t2055 = (int64_t)1;
if (__builtin_expect((uint64_t)t2055 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772241, t2055, v0->len);
int64_t t2056 = ((int64_t *)v0->p)[t2055];
int64_t t2057 = f_call(t2054, t2056, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t2058 = f_small(t2057);
t2049 = t2058;
break;
}
}
return t2049;
}
static void f_windows_memory(tn_arr * v0) {
int64_t v1;
tn_arr * v2;
int64_t v3;
tn_arr * v4;
char *mark = tn_mark();
static const struct { int32_t len; char d[13]; } s2059 = { 12, { 107,101,114,110,101,108,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t2060 = tn_arr_new(1, 8, 167772245);
#else
tn_arr * t2060 = tn_arr_new(1, 4, 167772245);
#endif
((tn_str * *)t2060->p)[0] = ((tn_str *)&s2059);
int64_t t2061 = f_library(t2060);
v1 = t2061;
int64_t t2062 = (int64_t)0;
if (__builtin_expect((uint64_t)t2062 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772246, t2062, v0->len);
((int64_t *)v0->p)[t2062] = INT64_C(-1);
int64_t t2063 = (int64_t)1;
if (__builtin_expect((uint64_t)t2063 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772247, t2063, v0->len);
((int64_t *)v0->p)[t2063] = INT64_C(-1);
int64_t t2064 = (int64_t)2;
if (__builtin_expect((uint64_t)t2064 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772248, t2064, v0->len);
((int64_t *)v0->p)[t2064] = INT64_C(-1);
tn_arr * t2065 = tn_arr_fill(9, &(int64_t){ INT64_C(0) }, 8, 167772249);
v2 = t2065;
int64_t t2066 = (int64_t)0;
if (__builtin_expect((uint64_t)t2066 >= (uint64_t)v2->len, 0)) tn_panic(1, 167772250, t2066, v2->len);
((int64_t *)v2->p)[t2066] = INT64_C(72);
static const struct { int32_t len; char d[24]; } s2067 = { 23, { 75,51,50,71,101,116,80,114,111,99,101,115,115,77,101,109,111,114,121,73,110,102,111,0 } };
int64_t t2068 = f_symbol(v1, ((tn_str *)&s2067));
v3 = t2068;
uint8_t t2069 = (v3 != INT64_C(0));
if (t2069) {
int64_t t2070 = f_at_longs(v2);
int64_t t2071 = f_call(v3, INT64_C(-1), t2070, INT64_C(72), INT64_C(0), INT64_C(0));
int32_t t2072 = f_small(t2071);
t2069 = (t2072 != 0);
}
if (t2069) {
int64_t t2073 = (int64_t)0;
int64_t t2074 = (int64_t)2;
if (__builtin_expect((uint64_t)t2074 >= (uint64_t)v2->len, 0)) tn_panic(1, 167772252, t2074, v2->len);
int64_t t2075 = ((int64_t *)v2->p)[t2074];
if (__builtin_expect((uint64_t)t2073 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772252, t2073, v0->len);
((int64_t *)v0->p)[t2073] = t2075;
}
tn_arr * t2076 = tn_arr_fill(8, &(int64_t){ INT64_C(0) }, 8, 167772253);
v4 = t2076;
int64_t t2077 = (int64_t)0;
if (__builtin_expect((uint64_t)t2077 >= (uint64_t)v4->len, 0)) tn_panic(1, 167772254, t2077, v4->len);
((int64_t *)v4->p)[t2077] = INT64_C(64);
static const struct { int32_t len; char d[21]; } s2078 = { 20, { 71,108,111,98,97,108,77,101,109,111,114,121,83,116,97,116,117,115,69,120,0 } };
int64_t t2079 = f_symbol(v1, ((tn_str *)&s2078));
int64_t t2080 = f_at_longs(v4);
int64_t t2081 = f_call(t2079, t2080, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t2082 = f_small(t2081);
if ((t2082 != 0)) {
int64_t t2083 = (int64_t)2;
int64_t t2084 = (int64_t)1;
if (__builtin_expect((uint64_t)t2084 >= (uint64_t)v4->len, 0)) tn_panic(1, 167772256, t2084, v4->len);
int64_t t2085 = ((int64_t *)v4->p)[t2084];
if (__builtin_expect((uint64_t)t2083 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772256, t2083, v0->len);
((int64_t *)v0->p)[t2083] = t2085;
int64_t t2086 = (int64_t)1;
int64_t t2087 = (int64_t)2;
if (__builtin_expect((uint64_t)t2087 >= (uint64_t)v4->len, 0)) tn_panic(1, 167772257, t2087, v4->len);
int64_t t2088 = ((int64_t *)v4->p)[t2087];
if (__builtin_expect((uint64_t)t2086 >= (uint64_t)v0->len, 0)) tn_panic(1, 167772257, t2086, v0->len);
((int64_t *)v0->p)[t2086] = t2088;
}
tn_release(mark);
}
static tn_str * f_windows_version(void) {
int64_t v0;
tn_arr * v1;
static const struct { int32_t len; char d[10]; } s2089 = { 9, { 110,116,100,108,108,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t2090 = tn_arr_new(1, 8, 167772262);
#else
tn_arr * t2090 = tn_arr_new(1, 4, 167772262);
#endif
((tn_str * *)t2090->p)[0] = ((tn_str *)&s2089);
int64_t t2091 = f_library(t2090);
static const struct { int32_t len; char d[14]; } s2092 = { 13, { 82,116,108,71,101,116,86,101,114,115,105,111,110,0 } };
int64_t t2093 = f_symbol(t2091, ((tn_str *)&s2092));
v0 = t2093;
tn_arr * t2094 = tn_arr_fill(69, &(int32_t){ 0 }, 4, 167772263);
v1 = t2094;
int64_t t2095 = (int64_t)0;
if (__builtin_expect((uint64_t)t2095 >= (uint64_t)v1->len, 0)) tn_panic(1, 167772264, t2095, v1->len);
((int32_t *)v1->p)[t2095] = 276;
uint8_t t2096 = (v0 == INT64_C(0));
if (!t2096) {
int64_t t2097 = f_at_ints(v1);
int64_t t2098 = f_call(v0, t2097, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t2099 = f_small(t2098);
t2096 = (t2099 != 0);
}
if (t2096) {
static const struct { int32_t len; char d[1]; } s2100 = { 0, { 0 } };
return ((tn_str *)&s2100);
}
int64_t t2101 = (int64_t)1;
if (__builtin_expect((uint64_t)t2101 >= (uint64_t)v1->len, 0)) tn_panic(1, 167772266, t2101, v1->len);
int32_t t2102 = ((int32_t *)v1->p)[t2101];
_Alignas(8) char b2103[72];
tn_str * t2104 = tn_str_int_at(b2103, t2102);
static const struct { int32_t len; char d[2]; } s2105 = { 1, { 46,0 } };
int64_t t2106 = (int64_t)2;
if (__builtin_expect((uint64_t)t2106 >= (uint64_t)v1->len, 0)) tn_panic(1, 167772266, t2106, v1->len);
int32_t t2107 = ((int32_t *)v1->p)[t2106];
_Alignas(8) char b2108[72];
tn_str * t2109 = tn_str_int_at(b2108, t2107);
static const struct { int32_t len; char d[2]; } s2110 = { 1, { 46,0 } };
int64_t t2111 = (int64_t)3;
if (__builtin_expect((uint64_t)t2111 >= (uint64_t)v1->len, 0)) tn_panic(1, 167772266, t2111, v1->len);
int32_t t2112 = ((int32_t *)v1->p)[t2111];
_Alignas(8) char b2113[72];
tn_str * t2114 = tn_str_int_at(b2113, t2112);
tn_str * t2115 = tn_concat_n((tn_str *[]){ t2104, ((tn_str *)&s2105), t2109, ((tn_str *)&s2110), t2114 }, 5);
return t2115;
}
static inline int64_t f__user(tn_arr * v0, tn_str * v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5) {
int64_t t2116 = (int64_t)14;
if (__builtin_expect((uint64_t)t2116 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549425, t2116, v0->len);
int64_t t2117 = ((int64_t *)v0->p)[t2116];
int64_t t2118 = f_symbol(t2117, v1);
int64_t t2119 = f_call(t2118, v2, v3, v4, v5, INT64_C(0));
return t2119;
}
static inline int64_t f__user_many(tn_arr * v0, tn_str * v1, tn_arr * v2) {
int64_t t2120 = (int64_t)14;
if (__builtin_expect((uint64_t)t2120 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549427, t2120, v0->len);
int64_t t2121 = ((int64_t *)v0->p)[t2120];
int64_t t2122 = f_symbol(t2121, v1);
int64_t t2123 = f_call_many(t2122, v2);
return t2123;
}
static void f__libraries(tn_arr * v0) {
int64_t v1;
char *mark = tn_mark();
int64_t t2124 = (int64_t)14;
if (__builtin_expect((uint64_t)t2124 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549430, t2124, v0->len);
int64_t t2125 = ((int64_t *)v0->p)[t2124];
if ((t2125 != INT64_C(0))) {
{ tn_release(mark); return; }
}
int64_t t2126 = (int64_t)16;
static const struct { int32_t len; char d[13]; } s2127 = { 12, { 107,101,114,110,101,108,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t2128 = tn_arr_new(1, 8, 184549431);
#else
tn_arr * t2128 = tn_arr_new(1, 4, 184549431);
#endif
((tn_str * *)t2128->p)[0] = ((tn_str *)&s2127);
int64_t t2129 = f_library(t2128);
if (__builtin_expect((uint64_t)t2126 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549431, t2126, v0->len);
((int64_t *)v0->p)[t2126] = t2129;
int64_t t2130 = (int64_t)15;
static const struct { int32_t len; char d[10]; } s2131 = { 9, { 103,100,105,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t2132 = tn_arr_new(1, 8, 184549432);
#else
tn_arr * t2132 = tn_arr_new(1, 4, 184549432);
#endif
((tn_str * *)t2132->p)[0] = ((tn_str *)&s2131);
int64_t t2133 = f_library(t2132);
if (__builtin_expect((uint64_t)t2130 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549432, t2130, v0->len);
((int64_t *)v0->p)[t2130] = t2133;
static const struct { int32_t len; char d[11]; } s2134 = { 10, { 117,115,101,114,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t2135 = tn_arr_new(1, 8, 184549433);
#else
tn_arr * t2135 = tn_arr_new(1, 4, 184549433);
#endif
((tn_str * *)t2135->p)[0] = ((tn_str *)&s2134);
int64_t t2136 = f_library(t2135);
v1 = t2136;
int64_t t2137 = (int64_t)17;
static const struct { int32_t len; char d[13]; } s2138 = { 12, { 80,101,101,107,77,101,115,115,97,103,101,87,0 } };
int64_t t2139 = f_symbol(v1, ((tn_str *)&s2138));
if (__builtin_expect((uint64_t)t2137 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549434, t2137, v0->len);
((int64_t *)v0->p)[t2137] = t2139;
int64_t t2140 = (int64_t)18;
static const struct { int32_t len; char d[17]; } s2141 = { 16, { 84,114,97,110,115,108,97,116,101,77,101,115,115,97,103,101,0 } };
int64_t t2142 = f_symbol(v1, ((tn_str *)&s2141));
if (__builtin_expect((uint64_t)t2140 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549435, t2140, v0->len);
((int64_t *)v0->p)[t2140] = t2142;
int64_t t2143 = (int64_t)19;
static const struct { int32_t len; char d[17]; } s2144 = { 16, { 68,105,115,112,97,116,99,104,77,101,115,115,97,103,101,87,0 } };
int64_t t2145 = f_symbol(v1, ((tn_str *)&s2144));
if (__builtin_expect((uint64_t)t2143 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549436, t2143, v0->len);
((int64_t *)v0->p)[t2143] = t2145;
int64_t t2146 = (int64_t)20;
static const struct { int32_t len; char d[15]; } s2147 = { 14, { 68,101,102,87,105,110,100,111,119,80,114,111,99,87,0 } };
int64_t t2148 = f_symbol(v1, ((tn_str *)&s2147));
if (__builtin_expect((uint64_t)t2146 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549437, t2146, v0->len);
((int64_t *)v0->p)[t2146] = t2148;
int64_t t2149 = (int64_t)21;
static const struct { int32_t len; char d[12]; } s2150 = { 11, { 71,101,116,75,101,121,83,116,97,116,101,0 } };
int64_t t2151 = f_symbol(v1, ((tn_str *)&s2150));
if (__builtin_expect((uint64_t)t2149 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549438, t2149, v0->len);
((int64_t *)v0->p)[t2149] = t2151;
int64_t t2152 = (int64_t)22;
static const struct { int32_t len; char d[9]; } s2153 = { 8, { 73,115,73,99,111,110,105,99,0 } };
int64_t t2154 = f_symbol(v1, ((tn_str *)&s2153));
if (__builtin_expect((uint64_t)t2152 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549439, t2152, v0->len);
((int64_t *)v0->p)[t2152] = t2154;
int64_t t2155 = (int64_t)24;
static const struct { int32_t len; char d[16]; } s2156 = { 15, { 71,101,116,68,112,105,70,111,114,87,105,110,100,111,119,0 } };
int64_t t2157 = f_symbol(v1, ((tn_str *)&s2156));
if (__builtin_expect((uint64_t)t2155 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549440, t2155, v0->len);
((int64_t *)v0->p)[t2155] = t2157;
int64_t t2158 = (int64_t)23;
int64_t t2159 = (int64_t)15;
if (__builtin_expect((uint64_t)t2159 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549441, t2159, v0->len);
int64_t t2160 = ((int64_t *)v0->p)[t2159];
static const struct { int32_t len; char d[12]; } s2161 = { 11, { 83,119,97,112,66,117,102,102,101,114,115,0 } };
int64_t t2162 = f_symbol(t2160, ((tn_str *)&s2161));
if (__builtin_expect((uint64_t)t2158 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549441, t2158, v0->len);
((int64_t *)v0->p)[t2158] = t2162;
int64_t t2163 = (int64_t)14;
if (__builtin_expect((uint64_t)t2163 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549442, t2163, v0->len);
((int64_t *)v0->p)[t2163] = v1;
tn_release(mark);
}
static inline int32_t f__low(int64_t v0) {
int32_t v1;
v1 = ((int32_t)(v0 & INT64_C(65535)));
int32_t t2164;
uint8_t t2165 = (v1 >= 32768);
switch (t2165) {
case INT64_C(1):
{
t2164 = (v1 - 65536);
break;
}
default: {
t2164 = v1;
break;
}
}
return t2164;
}
static inline int32_t f__high(int64_t v0) {
int32_t t2166 = f__low((v0 >> (16 & 63)));
return t2166;
}
static inline uint8_t f__held(tn_arr * v0, int32_t v1) {
int64_t t2167 = (int64_t)21;
if (__builtin_expect((uint64_t)t2167 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549452, t2167, v0->len);
int64_t t2168 = ((int64_t *)v0->p)[t2167];
int64_t t2169 = f_call(t2168, ((int64_t)v1), INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
return ((t2169 & INT64_C(32768)) != INT64_C(0));
}
static inline int32_t f__modifiers_window_win32(tn_arr * v0) {
int32_t v1;
v1 = 0;
uint8_t t2170 = f__held(v0, 16);
if (t2170) {
v1 = (v1 | 1);
}
uint8_t t2171 = f__held(v0, 17);
if (t2171) {
v1 = (v1 | 2);
}
uint8_t t2172 = f__held(v0, 18);
if (t2172) {
v1 = (v1 | 4);
}
uint8_t t2173 = f__held(v0, 91);
uint8_t t2174 = t2173;
if (!t2174) {
uint8_t t2175 = f__held(v0, 92);
t2174 = t2175;
}
if (t2174) {
v1 = (v1 | 8);
}
return v1;
}
static inline float f__scale(tn_arr * v0) {
int64_t t2176 = (int64_t)4;
if (__builtin_expect((uint64_t)t2176 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549463, t2176, v0->len);
int64_t t2177 = ((int64_t *)v0->p)[t2176];
return (((float)t2177) / (96.0f));
}
static void f_measure(tn_arr * v0) {
tn_arr * v1;
char *mark = tn_mark();
tn_arr * t2178 = tn_arr_fill(4, &(int32_t){ 0 }, 4, 184549467);
v1 = t2178;
static const struct { int32_t len; char d[14]; } s2179 = { 13, { 71,101,116,67,108,105,101,110,116,82,101,99,116,0 } };
int64_t t2180 = (int64_t)0;
if (__builtin_expect((uint64_t)t2180 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549468, t2180, v0->len);
int64_t t2181 = ((int64_t *)v0->p)[t2180];
int64_t t2182 = f_at_ints(v1);
int64_t t2183 = f__user(v0, ((tn_str *)&s2179), t2181, t2182, INT64_C(0), INT64_C(0));
int64_t t2184 = (int64_t)4;
int64_t t2185;
int64_t t2186 = (int64_t)12;
if (__builtin_expect((uint64_t)t2186 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549469, t2186, v0->len);
int64_t t2187 = ((int64_t *)v0->p)[t2186];
uint8_t t2188 = (t2187 != INT64_C(0));
if (t2188) {
int64_t t2189 = (int64_t)24;
if (__builtin_expect((uint64_t)t2189 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549469, t2189, v0->len);
int64_t t2190 = ((int64_t *)v0->p)[t2189];
t2188 = (t2190 != INT64_C(0));
}
uint8_t t2191 = t2188;
switch (t2191) {
case INT64_C(1):
{
int64_t t2192 = (int64_t)24;
if (__builtin_expect((uint64_t)t2192 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549469, t2192, v0->len);
int64_t t2193 = ((int64_t *)v0->p)[t2192];
int64_t t2194 = (int64_t)0;
if (__builtin_expect((uint64_t)t2194 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549469, t2194, v0->len);
int64_t t2195 = ((int64_t *)v0->p)[t2194];
int64_t t2196 = f_call(t2193, t2195, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t2197 = f_small(t2196);
t2185 = ((int64_t)t2197);
break;
}
default: {
t2185 = INT64_C(96);
break;
}
}
if (__builtin_expect((uint64_t)t2184 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549469, t2184, v0->len);
((int64_t *)v0->p)[t2184] = t2185;
int64_t t2198 = (int64_t)2;
int64_t t2199 = (int64_t)2;
if (__builtin_expect((uint64_t)t2199 >= (uint64_t)v1->len, 0)) tn_panic(1, 184549470, t2199, v1->len);
int32_t t2200 = ((int32_t *)v1->p)[t2199];
int64_t t2201 = (int64_t)0;
if (__builtin_expect((uint64_t)t2201 >= (uint64_t)v1->len, 0)) tn_panic(1, 184549470, t2201, v1->len);
int32_t t2202 = ((int32_t *)v1->p)[t2201];
if (__builtin_expect((uint64_t)t2198 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549470, t2198, v0->len);
((int64_t *)v0->p)[t2198] = (((int64_t)t2200) - ((int64_t)t2202));
int64_t t2203 = (int64_t)3;
int64_t t2204 = (int64_t)3;
if (__builtin_expect((uint64_t)t2204 >= (uint64_t)v1->len, 0)) tn_panic(1, 184549471, t2204, v1->len);
int32_t t2205 = ((int32_t *)v1->p)[t2204];
int64_t t2206 = (int64_t)1;
if (__builtin_expect((uint64_t)t2206 >= (uint64_t)v1->len, 0)) tn_panic(1, 184549471, t2206, v1->len);
int32_t t2207 = ((int32_t *)v1->p)[t2206];
if (__builtin_expect((uint64_t)t2203 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549471, t2203, v0->len);
((int64_t *)v0->p)[t2203] = (((int64_t)t2205) - ((int64_t)t2207));
tn_release(mark);
}
static inline int64_t f__style(tn_arr * v0) {
int64_t t2208;
int64_t t2209 = (int64_t)11;
if (__builtin_expect((uint64_t)t2209 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549474, t2209, v0->len);
int64_t t2210 = ((int64_t *)v0->p)[t2209];
uint8_t t2211 = (t2210 != INT64_C(0));
switch (t2211) {
case INT64_C(1):
{
t2208 = INT64_C(13565952);
break;
}
default: {
t2208 = (INT64_C(13565952) - INT64_C(327680));
break;
}
}
return t2208;
}
static tn_arr * f__frame(tn_arr * v0, int64_t v1) {
tn_arr * v2;
int64_t v3;
int64_t v4;
tn_arr * t2212 = tn_arr_new(4, 4, 184549478);
((int32_t *)t2212->p)[0] = 0;
((int32_t *)t2212->p)[1] = 0;
((int32_t *)t2212->p)[2] = 100;
((int32_t *)t2212->p)[3] = 100;
v2 = t2212;
static const struct { int32_t len; char d[18]; } s2213 = { 17, { 71,101,116,87,105,110,100,111,119,76,111,110,103,80,116,114,87,0 } };
int64_t t2214 = f__user(v0, ((tn_str *)&s2213), v1, INT64_C(-16), INT64_C(0), INT64_C(0));
v3 = t2214;
static const struct { int32_t len; char d[18]; } s2215 = { 17, { 71,101,116,87,105,110,100,111,119,76,111,110,103,80,116,114,87,0 } };
int64_t t2216 = f__user(v0, ((tn_str *)&s2215), v1, INT64_C(-20), INT64_C(0), INT64_C(0));
v4 = t2216;
static const struct { int32_t len; char d[19]; } s2217 = { 18, { 65,100,106,117,115,116,87,105,110,100,111,119,82,101,99,116,69,120,0 } };
int64_t t2218 = f_at_ints(v2);
int64_t t2219 = f__user(v0, ((tn_str *)&s2217), t2218, v3, INT64_C(0), v4);
int64_t t2220 = (int64_t)2;
if (__builtin_expect((uint64_t)t2220 >= (uint64_t)v2->len, 0)) tn_panic(1, 184549482, t2220, v2->len);
int32_t t2221 = ((int32_t *)v2->p)[t2220];
int64_t t2222 = (int64_t)0;
if (__builtin_expect((uint64_t)t2222 >= (uint64_t)v2->len, 0)) tn_panic(1, 184549482, t2222, v2->len);
int32_t t2223 = ((int32_t *)v2->p)[t2222];
int32_t t2224; if (__builtin_expect(__builtin_sub_overflow(t2221, t2223, &t2224), 0)) tn_panic(217, 184549482, 0, 0);
int32_t t2225; if (__builtin_expect(__builtin_sub_overflow(t2224, 100, &t2225), 0)) tn_panic(217, 184549482, 0, 0);
int64_t t2226 = (int64_t)3;
if (__builtin_expect((uint64_t)t2226 >= (uint64_t)v2->len, 0)) tn_panic(1, 184549482, t2226, v2->len);
int32_t t2227 = ((int32_t *)v2->p)[t2226];
int64_t t2228 = (int64_t)1;
if (__builtin_expect((uint64_t)t2228 >= (uint64_t)v2->len, 0)) tn_panic(1, 184549482, t2228, v2->len);
int32_t t2229 = ((int32_t *)v2->p)[t2228];
int32_t t2230; if (__builtin_expect(__builtin_sub_overflow(t2227, t2229, &t2230), 0)) tn_panic(217, 184549482, 0, 0);
int32_t t2231; if (__builtin_expect(__builtin_sub_overflow(t2230, 100, &t2231), 0)) tn_panic(217, 184549482, 0, 0);
tn_arr * t2232 = tn_arr_new(2, 4, 184549482);
((int32_t *)t2232->p)[0] = t2225;
((int32_t *)t2232->p)[1] = t2231;
return t2232;
}
static inline uint8_t f_open_window_win32(tn_arr * v0, tn_arr * v1, tn_str * v2, int64_t v3, uint8_t v4) {
int64_t v5;
int64_t v6;
tn_arr * v7;
int64_t v8;
int64_t v9;
tn_arr * v10;
tn_arr * v11;
tn_arr * v12;
int32_t v13;
char *mark = tn_mark();
f__libraries(v0);
int64_t t2233 = (int64_t)11;
int64_t t2234 = (int64_t)4;
if (__builtin_expect((uint64_t)t2234 >= (uint64_t)v1->len, 0)) tn_panic(1, 184549488, t2234, v1->len);
int32_t t2235 = ((int32_t *)v1->p)[t2234];
if (__builtin_expect((uint64_t)t2233 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549488, t2233, v0->len);
((int64_t *)v0->p)[t2233] = ((int64_t)t2235);
int64_t t2236 = (int64_t)13;
int64_t t2237 = (int64_t)5;
if (__builtin_expect((uint64_t)t2237 >= (uint64_t)v1->len, 0)) tn_panic(1, 184549489, t2237, v1->len);
int32_t t2238 = ((int32_t *)v1->p)[t2237];
if (__builtin_expect((uint64_t)t2236 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549489, t2236, v0->len);
((int64_t *)v0->p)[t2236] = ((int64_t)t2238);
int64_t t2239 = (int64_t)9;
int64_t t2240 = (int64_t)2;
if (__builtin_expect((uint64_t)t2240 >= (uint64_t)v1->len, 0)) tn_panic(1, 184549490, t2240, v1->len);
int32_t t2241 = ((int32_t *)v1->p)[t2240];
if (__builtin_expect((uint64_t)t2239 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549490, t2239, v0->len);
((int64_t *)v0->p)[t2239] = ((int64_t)t2241);
int64_t t2242 = (int64_t)10;
int64_t t2243 = (int64_t)3;
if (__builtin_expect((uint64_t)t2243 >= (uint64_t)v1->len, 0)) tn_panic(1, 184549491, t2243, v1->len);
int32_t t2244 = ((int32_t *)v1->p)[t2243];
if (__builtin_expect((uint64_t)t2242 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549491, t2242, v0->len);
((int64_t *)v0->p)[t2242] = ((int64_t)t2244);
int64_t t2245 = (int64_t)12;
int64_t t2246;
uint8_t t2247 = v4;
switch (t2247) {
case INT64_C(1):
{
t2246 = INT64_C(1);
break;
}
default: {
t2246 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t2245 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549492, t2245, v0->len);
((int64_t *)v0->p)[t2245] = t2246;
int64_t t2248 = (int64_t)4;
if (__builtin_expect((uint64_t)t2248 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549493, t2248, v0->len);
((int64_t *)v0->p)[t2248] = INT64_C(96);
int64_t t2249 = (int64_t)14;
if (__builtin_expect((uint64_t)t2249 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549494, t2249, v0->len);
int64_t t2250 = ((int64_t *)v0->p)[t2249];
static const struct { int32_t len; char d[30]; } s2251 = { 29, { 83,101,116,80,114,111,99,101,115,115,68,112,105,65,119,97,114,101,110,101,115,115,67,111,110,116,101,120,116,0 } };
int64_t t2252 = f_symbol(t2250, ((tn_str *)&s2251));
v5 = t2252;
if ((v5 != INT64_C(0))) {
int64_t t2253 = f_call(v5, INT64_C(-4), INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
}
int64_t t2254 = (int64_t)16;
if (__builtin_expect((uint64_t)t2254 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549496, t2254, v0->len);
int64_t t2255 = ((int64_t *)v0->p)[t2254];
static const struct { int32_t len; char d[17]; } s2256 = { 16, { 71,101,116,77,111,100,117,108,101,72,97,110,100,108,101,87,0 } };
int64_t t2257 = f_symbol(t2255, ((tn_str *)&s2256));
int64_t t2258 = f_call(t2257, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
v6 = t2258;
static const struct { int32_t len; char d[11]; } s2259 = { 10, { 78,69,77,73,87,105,110,100,111,119,0 } };
tn_arr * t2260 = f_wide(((tn_str *)&s2259));
v7 = t2260;
int64_t t2261 = (int64_t)15;
if (__builtin_expect((uint64_t)t2261 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549499, t2261, v0->len);
int64_t t2262 = ((int64_t *)v0->p)[t2261];
static const struct { int32_t len; char d[17]; } s2263 = { 16, { 67,114,101,97,116,101,83,111,108,105,100,66,114,117,115,104,0 } };
int64_t t2264 = f_symbol(t2262, ((tn_str *)&s2263));
int64_t t2265 = (int64_t)9;
if (__builtin_expect((uint64_t)t2265 >= (uint64_t)v1->len, 0)) tn_panic(1, 184549499, t2265, v1->len);
int32_t t2266 = ((int32_t *)v1->p)[t2265];
int64_t t2267 = f_call(t2264, ((int64_t)t2266), INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
v8 = t2267;
static const struct { int32_t len; char d[10]; } s2268 = { 9, { 76,111,97,100,73,99,111,110,87,0 } };
int64_t t2269 = f__user(v0, ((tn_str *)&s2268), v6, INT64_C(1), INT64_C(0), INT64_C(0));
v9 = t2269;
static const struct { int32_t len; char d[12]; } s2270 = { 11, { 76,111,97,100,67,117,114,115,111,114,87,0 } };
int64_t t2271 = f__user(v0, ((tn_str *)&s2270), INT64_C(0), INT64_C(32512), INT64_C(0), INT64_C(0));
int64_t t2272 = f_at_shorts(v7);
tn_arr * t2273 = tn_arr_new(10, 8, 184549502);
((int64_t *)t2273->p)[0] = (INT64_C(80) | ((int64_t)((uint64_t)INT64_C(35) << (32 & 63))));
((int64_t *)t2273->p)[1] = v3;
((int64_t *)t2273->p)[2] = INT64_C(0);
((int64_t *)t2273->p)[3] = v6;
((int64_t *)t2273->p)[4] = v9;
((int64_t *)t2273->p)[5] = t2271;
((int64_t *)t2273->p)[6] = v8;
((int64_t *)t2273->p)[7] = INT64_C(0);
((int64_t *)t2273->p)[8] = t2272;
((int64_t *)t2273->p)[9] = INT64_C(0);
v10 = t2273;
static const struct { int32_t len; char d[17]; } s2274 = { 16, { 82,101,103,105,115,116,101,114,67,108,97,115,115,69,120,87,0 } };
int64_t t2275 = f_at_longs(v10);
int64_t t2276 = f__user(v0, ((tn_str *)&s2274), t2275, INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t2277 = (int64_t)0;
if (__builtin_expect((uint64_t)t2277 >= (uint64_t)v1->len, 0)) tn_panic(1, 184549504, t2277, v1->len);
int32_t t2278 = ((int32_t *)v1->p)[t2277];
int64_t t2279 = (int64_t)1;
if (__builtin_expect((uint64_t)t2279 >= (uint64_t)v1->len, 0)) tn_panic(1, 184549504, t2279, v1->len);
int32_t t2280 = ((int32_t *)v1->p)[t2279];
tn_arr * t2281 = tn_arr_new(4, 4, 184549504);
((int32_t *)t2281->p)[0] = 0;
((int32_t *)t2281->p)[1] = 0;
((int32_t *)t2281->p)[2] = t2278;
((int32_t *)t2281->p)[3] = t2280;
v11 = t2281;
static const struct { int32_t len; char d[17]; } s2282 = { 16, { 65,100,106,117,115,116,87,105,110,100,111,119,82,101,99,116,0 } };
int64_t t2283 = f_at_ints(v11);
int64_t t2284 = f__style(v0);
int64_t t2285 = f__user(v0, ((tn_str *)&s2282), t2283, t2284, INT64_C(0), INT64_C(0));
tn_arr * t2286 = f_wide(v2);
v12 = t2286;
int32_t t2287;
int64_t t2288 = (int64_t)7;
if (__builtin_expect((uint64_t)t2288 >= (uint64_t)v1->len, 0)) tn_panic(1, 184549507, t2288, v1->len);
int32_t t2289 = ((int32_t *)v1->p)[t2288];
uint8_t t2290 = (t2289 == 2);
switch (t2290) {
case INT64_C(1):
{
t2287 = 134217728;
break;
}
default: {
t2287 = 0;
break;
}
}
v13 = t2287;
int64_t t2291 = (int64_t)0;
static const struct { int32_t len; char d[16]; } s2292 = { 15, { 67,114,101,97,116,101,87,105,110,100,111,119,69,120,87,0 } };
int64_t t2293 = f_at_shorts(v7);
int64_t t2294 = f_at_shorts(v12);
int64_t t2295 = f__style(v0);
int64_t t2296 = (int64_t)2;
if (__builtin_expect((uint64_t)t2296 >= (uint64_t)v11->len, 0)) tn_panic(1, 184549508, t2296, v11->len);
int32_t t2297 = ((int32_t *)v11->p)[t2296];
int64_t t2298 = (int64_t)0;
if (__builtin_expect((uint64_t)t2298 >= (uint64_t)v11->len, 0)) tn_panic(1, 184549508, t2298, v11->len);
int32_t t2299 = ((int32_t *)v11->p)[t2298];
int64_t t2300 = (int64_t)3;
if (__builtin_expect((uint64_t)t2300 >= (uint64_t)v11->len, 0)) tn_panic(1, 184549508, t2300, v11->len);
int32_t t2301 = ((int32_t *)v11->p)[t2300];
int64_t t2302 = (int64_t)1;
if (__builtin_expect((uint64_t)t2302 >= (uint64_t)v11->len, 0)) tn_panic(1, 184549508, t2302, v11->len);
int32_t t2303 = ((int32_t *)v11->p)[t2302];
tn_arr * t2304 = tn_arr_new(12, 8, 184549508);
((int64_t *)t2304->p)[0] = ((int64_t)v13);
((int64_t *)t2304->p)[1] = t2293;
((int64_t *)t2304->p)[2] = t2294;
((int64_t *)t2304->p)[3] = t2295;
((int64_t *)t2304->p)[4] = INT64_C(2147483648);
((int64_t *)t2304->p)[5] = INT64_C(2147483648);
((int64_t *)t2304->p)[6] = (((int64_t)t2297) - ((int64_t)t2299));
((int64_t *)t2304->p)[7] = (((int64_t)t2301) - ((int64_t)t2303));
((int64_t *)t2304->p)[8] = INT64_C(0);
((int64_t *)t2304->p)[9] = INT64_C(0);
((int64_t *)t2304->p)[10] = v6;
((int64_t *)t2304->p)[11] = INT64_C(0);
int64_t t2305 = f__user_many(v0, ((tn_str *)&s2292), t2304);
if (__builtin_expect((uint64_t)t2291 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549508, t2291, v0->len);
((int64_t *)v0->p)[t2291] = t2305;
int64_t t2306 = (int64_t)1;
static const struct { int32_t len; char d[6]; } s2307 = { 5, { 71,101,116,68,67,0 } };
int64_t t2308 = (int64_t)0;
if (__builtin_expect((uint64_t)t2308 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549509, t2308, v0->len);
int64_t t2309 = ((int64_t *)v0->p)[t2308];
int64_t t2310 = f__user(v0, ((tn_str *)&s2307), t2309, INT64_C(0), INT64_C(0), INT64_C(0));
if (__builtin_expect((uint64_t)t2306 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549509, t2306, v0->len);
((int64_t *)v0->p)[t2306] = t2310;
int64_t t2311 = (int64_t)0;
if (__builtin_expect((uint64_t)t2311 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549510, t2311, v0->len);
int64_t t2312 = ((int64_t *)v0->p)[t2311];
uint8_t t2313 = (t2312 != INT64_C(0));
tn_release(mark); return t2313;
}
static void f_show(tn_arr * v0, int32_t v1, int32_t v2) {
uint8_t v3;
char *mark = tn_mark();
uint8_t t2314 = (v1 == 1);
if (t2314) {
int64_t t2315 = (int64_t)11;
if (__builtin_expect((uint64_t)t2315 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549515, t2315, v0->len);
int64_t t2316 = ((int64_t *)v0->p)[t2315];
t2314 = (t2316 != INT64_C(0));
}
v3 = t2314;
static const struct { int32_t len; char d[11]; } s2317 = { 10, { 83,104,111,119,87,105,110,100,111,119,0 } };
int64_t t2318 = (int64_t)0;
if (__builtin_expect((uint64_t)t2318 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549516, t2318, v0->len);
int64_t t2319 = ((int64_t *)v0->p)[t2318];
int64_t t2320;
uint8_t t2321 = (v2 != 0);
switch (t2321) {
case INT64_C(1):
{
t2320 = INT64_C(4);
break;
}
default: {
int64_t t2322;
uint8_t t2323 = v3;
switch (t2323) {
case INT64_C(1):
{
t2322 = INT64_C(3);
break;
}
default: {
t2322 = INT64_C(5);
break;
}
}
t2320 = t2322;
break;
}
}
int64_t t2324 = f__user(v0, ((tn_str *)&s2317), t2319, t2320, INT64_C(0), INT64_C(0));
uint8_t t2325 = (v2 == 0);
if (t2325) {
t2325 = (v1 == 2);
}
if (t2325) {
f_fullscreen_window_win32(v0, 1);
}
f_measure(v0);
tn_release(mark);
}
static void f_close_window_win32(tn_arr * v0) {
char *mark = tn_mark();
static const struct { int32_t len; char d[10]; } s2326 = { 9, { 82,101,108,101,97,115,101,68,67,0 } };
int64_t t2327 = (int64_t)0;
if (__builtin_expect((uint64_t)t2327 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549522, t2327, v0->len);
int64_t t2328 = ((int64_t *)v0->p)[t2327];
int64_t t2329 = (int64_t)1;
if (__builtin_expect((uint64_t)t2329 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549522, t2329, v0->len);
int64_t t2330 = ((int64_t *)v0->p)[t2329];
int64_t t2331 = f__user(v0, ((tn_str *)&s2326), t2328, t2330, INT64_C(0), INT64_C(0));
static const struct { int32_t len; char d[14]; } s2332 = { 13, { 68,101,115,116,114,111,121,87,105,110,100,111,119,0 } };
int64_t t2333 = (int64_t)0;
if (__builtin_expect((uint64_t)t2333 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549523, t2333, v0->len);
int64_t t2334 = ((int64_t *)v0->p)[t2333];
int64_t t2335 = f__user(v0, ((tn_str *)&s2332), t2334, INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t2336 = (int64_t)0;
if (__builtin_expect((uint64_t)t2336 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549524, t2336, v0->len);
((int64_t *)v0->p)[t2336] = INT64_C(0);
tn_release(mark);
}
static void f_title_window_win32(tn_arr * v0, tn_str * v1) {
tn_arr * v2;
char *mark = tn_mark();
int64_t t2337 = (int64_t)0;
if (__builtin_expect((uint64_t)t2337 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549528, t2337, v0->len);
int64_t t2338 = ((int64_t *)v0->p)[t2337];
if ((t2338 == INT64_C(0))) {
{ tn_release(mark); return; }
}
tn_arr * t2339 = f_wide(v1);
v2 = t2339;
static const struct { int32_t len; char d[15]; } s2340 = { 14, { 83,101,116,87,105,110,100,111,119,84,101,120,116,87,0 } };
int64_t t2341 = (int64_t)0;
if (__builtin_expect((uint64_t)t2341 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549530, t2341, v0->len);
int64_t t2342 = ((int64_t *)v0->p)[t2341];
int64_t t2343 = f_at_shorts(v2);
int64_t t2344 = f__user(v0, ((tn_str *)&s2340), t2342, t2343, INT64_C(0), INT64_C(0));
tn_release(mark);
}
static inline int32_t f_events_window_win32(tn_arr * v0) {
tn_arr * v1;
int64_t v2;
uint8_t v3;
char *mark = tn_mark();
tn_arr * t2345 = tn_arr_fill(6, &(int64_t){ INT64_C(0) }, 8, 184549535);
v1 = t2345;
int64_t t2346 = f_at_longs(v1);
v2 = t2346;
v3 = 0;
int64_t l2347 = v1->len; void *d2347 = v1->p;
int64_t l2348 = v0->len; void *d2348 = v0->p;
for (;;) { 
int64_t t2349 = (int64_t)17;
if (__builtin_expect((uint64_t)t2349 >= (uint64_t)l2348, 0)) tn_panic(1, 184549538, t2349, l2348);
int64_t t2350 = ((int64_t *)d2348)[t2349];
int64_t t2351 = f_call(t2350, v2, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(1));
int32_t t2352 = f_small(t2351);
if (!(t2352 != 0)) break;
int64_t t2354 = (int64_t)1;
if (__builtin_expect((uint64_t)t2354 >= (uint64_t)l2347, 0)) tn_panic(1, 184549539, t2354, l2347);
int64_t t2355 = ((int64_t *)d2347)[t2354];
if (((t2355 & INT64_C(4294967295)) == INT64_C(18))) {
v3 = 1;
}
int64_t t2356 = (int64_t)18;
if (__builtin_expect((uint64_t)t2356 >= (uint64_t)l2348, 0)) tn_panic(1, 184549540, t2356, l2348);
int64_t t2357 = ((int64_t *)d2348)[t2356];
int64_t t2358 = f_call(t2357, v2, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t2359 = (int64_t)19;
if (__builtin_expect((uint64_t)t2359 >= (uint64_t)l2348, 0)) tn_panic(1, 184549541, t2359, l2348);
int64_t t2360 = ((int64_t *)d2348)[t2359];
int64_t t2361 = f_call(t2360, v2, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
}


if (v3) {
int32_t t2362 = 1;
tn_release(mark); return t2362;
}
int32_t t2363;
int64_t t2364 = (int64_t)22;
if (__builtin_expect((uint64_t)t2364 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549544, t2364, v0->len);
int64_t t2365 = ((int64_t *)v0->p)[t2364];
int64_t t2366 = (int64_t)0;
if (__builtin_expect((uint64_t)t2366 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549544, t2366, v0->len);
int64_t t2367 = ((int64_t *)v0->p)[t2366];
int64_t t2368 = f_call(t2365, t2367, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t2369 = f_small(t2368);
uint8_t t2370 = (t2369 != 0);
if (!t2370) {
int64_t t2371 = (int64_t)2;
if (__builtin_expect((uint64_t)t2371 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549544, t2371, v0->len);
int64_t t2372 = ((int64_t *)v0->p)[t2371];
t2370 = (t2372 <= INT64_C(0));
}
uint8_t t2373 = t2370;
if (!t2373) {
int64_t t2374 = (int64_t)3;
if (__builtin_expect((uint64_t)t2374 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549544, t2374, v0->len);
int64_t t2375 = ((int64_t *)v0->p)[t2374];
t2373 = (t2375 <= INT64_C(0));
}
uint8_t t2376 = t2373;
switch (t2376) {
case INT64_C(1):
{
t2363 = 2;
break;
}
default: {
t2363 = 0;
break;
}
}
int32_t t2377 = t2363;
tn_release(mark); return t2377;
}
static void f_wait(tn_arr * v0, int32_t v1) {
char *mark = tn_mark();
int64_t t2378 = (int64_t)16;
if (__builtin_expect((uint64_t)t2378 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549547, t2378, v0->len);
int64_t t2379 = ((int64_t *)v0->p)[t2378];
static const struct { int32_t len; char d[6]; } s2380 = { 5, { 83,108,101,101,112,0 } };
int64_t t2381 = f_symbol(t2379, ((tn_str *)&s2380));
int64_t t2382 = f_call(t2381, ((int64_t)v1), INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
tn_release(mark);
}
static void f_gl_show_window_win32(tn_arr * v0) {
int64_t t2383 = (int64_t)23;
if (__builtin_expect((uint64_t)t2383 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549549, t2383, v0->len);
int64_t t2384 = ((int64_t *)v0->p)[t2383];
int64_t t2385 = (int64_t)1;
if (__builtin_expect((uint64_t)t2385 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549549, t2385, v0->len);
int64_t t2386 = ((int64_t *)v0->p)[t2385];
int64_t t2387 = f_call(t2384, t2386, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
}
static inline int64_t f_message(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, void * v5, void * v6) {
uint8_t v7;
tn_arr * v8;
float v9;
float v10;
tn_arr * v11;
tn_arr * v12;
tn_arr * v13;
if ((v2 == INT64_C(512))) {
int64_t t2388 = (int64_t)6;
if (__builtin_expect((uint64_t)t2388 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549555, t2388, v0->len);
int64_t t2389 = ((int64_t *)v0->p)[t2388];
if ((t2389 == INT64_C(0))) {
f__mouse(v0, v4, 2, 0, v5);
}
return INT64_C(0);
} else {
uint8_t t2390 = (v2 >= INT64_C(513));
if (t2390) {
t2390 = (v2 <= INT64_C(520));
}
uint8_t t2391 = t2390;
if (t2391) {
int64_t t2392 = (v2 - INT64_C(513));
int64_t t2393 = INT64_C(3);
t2391 = ((t2392 % t2393) != INT64_C(2));
}
if (t2391) {
int64_t t2394 = (v2 - INT64_C(513));
int64_t t2395 = INT64_C(3);
v7 = ((t2394 % t2395) == INT64_C(0));
if (v7) {
static const struct { int32_t len; char d[11]; } s2396 = { 10, { 83,101,116,67,97,112,116,117,114,101,0 } };
int64_t t2397 = f__user(v0, ((tn_str *)&s2396), v1, INT64_C(0), INT64_C(0), INT64_C(0));
} else {
static const struct { int32_t len; char d[15]; } s2398 = { 14, { 82,101,108,101,97,115,101,67,97,112,116,117,114,101,0 } };
int64_t t2399 = f__user(v0, ((tn_str *)&s2398), INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
}
int32_t t2400;
uint8_t t2401 = v7;
switch (t2401) {
case INT64_C(1):
{
t2400 = 0;
break;
}
default: {
t2400 = 1;
break;
}
}
int64_t t2402 = (v2 - INT64_C(513));
int64_t t2403 = INT64_C(3);
f__mouse(v0, v4, t2400, ((int32_t)(t2402 / t2403)), v5);
return INT64_C(0);
} else {
uint8_t t2404 = (v2 == INT64_C(522));
if (!t2404) {
t2404 = (v2 == INT64_C(526));
}
if (t2404) {
int32_t t2405 = f__low(v4);
int32_t t2406 = f__high(v4);
tn_arr * t2407 = tn_arr_new(2, 4, 184549563);
((int32_t *)t2407->p)[0] = t2405;
((int32_t *)t2407->p)[1] = t2406;
v8 = t2407;
static const struct { int32_t len; char d[15]; } s2408 = { 14, { 83,99,114,101,101,110,84,111,67,108,105,101,110,116,0 } };
int64_t t2409 = f_at_ints(v8);
int64_t t2410 = f__user(v0, ((tn_str *)&s2408), v1, t2409, INT64_C(0), INT64_C(0));
int32_t t2411 = f__high(v3);
v9 = (((float)t2411) / (120.0f));
float t2412;
uint8_t t2413 = (v2 == INT64_C(526));
switch (t2413) {
case INT64_C(1):
{
t2412 = (- v9);
break;
}
default: {
t2412 = (0.0f);
break;
}
}
v10 = t2412;
int64_t t2414 = (int64_t)0;
if (__builtin_expect((uint64_t)t2414 >= (uint64_t)v8->len, 0)) tn_panic(1, 184549567, t2414, v8->len);
int32_t t2415 = ((int32_t *)v8->p)[t2414];
float t2416 = f__scale(v0);
int64_t t2417 = (int64_t)1;
if (__builtin_expect((uint64_t)t2417 >= (uint64_t)v8->len, 0)) tn_panic(1, 184549567, t2417, v8->len);
int32_t t2418 = ((int32_t *)v8->p)[t2417];
float t2419 = f__scale(v0);
float t2420;
uint8_t t2421 = (v2 == INT64_C(522));
switch (t2421) {
case INT64_C(1):
{
t2420 = v9;
break;
}
default: {
t2420 = (0.0f);
break;
}
}
int32_t t2422 = f__modifiers_window_win32(v0);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v5)(v5, 3, (((float)t2415) / t2416), (((float)t2418) / t2419), v10, t2420, INT64_C(0), t2422);
return INT64_C(0);
} else {
if ((v2 == INT64_C(255))) {
int64_t t2423 = (int64_t)6;
if (__builtin_expect((uint64_t)t2423 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549570, t2423, v0->len);
int64_t t2424 = ((int64_t *)v0->p)[t2423];
if ((t2424 != INT64_C(0))) {
f__raw(v0, v4, v5);
}
} else {
uint8_t t2425 = (v2 == INT64_C(256));
if (!t2425) {
t2425 = (v2 == INT64_C(257));
}
uint8_t t2426 = t2425;
if (!t2426) {
t2426 = (v2 == INT64_C(260));
}
uint8_t t2427 = t2426;
if (!t2427) {
t2427 = (v2 == INT64_C(261));
}
if (t2427) {
f__key(v0, v2, v3, v4, v5);
uint8_t t2428 = (v2 == INT64_C(260));
if (t2428) {
t2428 = (v3 == INT64_C(115));
}
if ((!t2428)) {
return INT64_C(0);
}
} else {
if ((v2 == INT64_C(258))) {
f__letter(v0, ((int32_t)(v3 & INT64_C(65535))), v5);
return INT64_C(0);
} else {
if ((v2 == INT64_C(32))) {
uint8_t t2429 = ((v4 & INT64_C(65535)) == INT64_C(1));
if (t2429) {
int64_t t2430 = (int64_t)7;
if (__builtin_expect((uint64_t)t2430 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549578, t2430, v0->len);
int64_t t2431 = ((int64_t *)v0->p)[t2430];
t2429 = (t2431 != INT64_C(0));
}
if (t2429) {
static const struct { int32_t len; char d[10]; } s2432 = { 9, { 83,101,116,67,117,114,115,111,114,0 } };
int64_t t2433 = (int64_t)7;
if (__builtin_expect((uint64_t)t2433 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549579, t2433, v0->len);
int64_t t2434 = ((int64_t *)v0->p)[t2433];
int64_t t2435 = f__user(v0, ((tn_str *)&s2432), t2434, INT64_C(0), INT64_C(0), INT64_C(0));
return INT64_C(1);
}
} else {
if ((v2 == INT64_C(5))) {
f_measure(v0);
f_simple(v5, 11);
return INT64_C(0);
} else {
if ((v2 == INT64_C(736))) {
tn_arr * t2436 = tn_arr_fill(4, &(int32_t){ 0 }, 4, 184549587);
v11 = t2436;
int64_t t2437 = f_at_ints(v11);
f_copy(t2437, v4, INT64_C(16));
static const struct { int32_t len; char d[13]; } s2438 = { 12, { 83,101,116,87,105,110,100,111,119,80,111,115,0 } };
int64_t t2439 = (int64_t)0;
if (__builtin_expect((uint64_t)t2439 >= (uint64_t)v11->len, 0)) tn_panic(1, 184549589, t2439, v11->len);
int32_t t2440 = ((int32_t *)v11->p)[t2439];
int64_t t2441 = (int64_t)1;
if (__builtin_expect((uint64_t)t2441 >= (uint64_t)v11->len, 0)) tn_panic(1, 184549589, t2441, v11->len);
int32_t t2442 = ((int32_t *)v11->p)[t2441];
int64_t t2443 = (int64_t)2;
if (__builtin_expect((uint64_t)t2443 >= (uint64_t)v11->len, 0)) tn_panic(1, 184549589, t2443, v11->len);
int32_t t2444 = ((int32_t *)v11->p)[t2443];
int64_t t2445 = (int64_t)0;
if (__builtin_expect((uint64_t)t2445 >= (uint64_t)v11->len, 0)) tn_panic(1, 184549589, t2445, v11->len);
int32_t t2446 = ((int32_t *)v11->p)[t2445];
int64_t t2447 = (int64_t)3;
if (__builtin_expect((uint64_t)t2447 >= (uint64_t)v11->len, 0)) tn_panic(1, 184549589, t2447, v11->len);
int32_t t2448 = ((int32_t *)v11->p)[t2447];
int64_t t2449 = (int64_t)1;
if (__builtin_expect((uint64_t)t2449 >= (uint64_t)v11->len, 0)) tn_panic(1, 184549589, t2449, v11->len);
int32_t t2450 = ((int32_t *)v11->p)[t2449];
tn_arr * t2451 = tn_arr_new(7, 8, 184549589);
((int64_t *)t2451->p)[0] = v1;
((int64_t *)t2451->p)[1] = INT64_C(0);
((int64_t *)t2451->p)[2] = ((int64_t)t2440);
((int64_t *)t2451->p)[3] = ((int64_t)t2442);
((int64_t *)t2451->p)[4] = (((int64_t)t2444) - ((int64_t)t2446));
((int64_t *)t2451->p)[5] = (((int64_t)t2448) - ((int64_t)t2450));
((int64_t *)t2451->p)[6] = INT64_C(20);
int64_t t2452 = f__user_many(v0, ((tn_str *)&s2438), t2451);
f_measure(v0);
return INT64_C(0);
} else {
if ((v2 == INT64_C(36))) {
int64_t t2453 = (int64_t)9;
if (__builtin_expect((uint64_t)t2453 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549593, t2453, v0->len);
int64_t t2454 = ((int64_t *)v0->p)[t2453];
uint8_t t2455 = (t2454 > INT64_C(0));
if (!t2455) {
int64_t t2456 = (int64_t)10;
if (__builtin_expect((uint64_t)t2456 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549593, t2456, v0->len);
int64_t t2457 = ((int64_t *)v0->p)[t2456];
t2455 = (t2457 > INT64_C(0));
}
uint8_t t2458 = t2455;
if (t2458) {
int64_t t2459 = (int64_t)5;
if (__builtin_expect((uint64_t)t2459 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549593, t2459, v0->len);
int64_t t2460 = ((int64_t *)v0->p)[t2459];
t2458 = (t2460 == INT64_C(0));
}
if (t2458) {
tn_arr * t2461 = f__frame(v0, v1);
v12 = t2461;
int64_t t2462 = (int64_t)9;
if (__builtin_expect((uint64_t)t2462 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549595, t2462, v0->len);
int64_t t2463 = ((int64_t *)v0->p)[t2462];
int64_t t2464 = (int64_t)0;
if (__builtin_expect((uint64_t)t2464 >= (uint64_t)v12->len, 0)) tn_panic(1, 184549595, t2464, v12->len);
int32_t t2465 = ((int32_t *)v12->p)[t2464];
float t2466 = f__scale(v0);
f__least((v4 + INT64_C(24)), t2463, t2465, t2466);
int64_t t2467 = (int64_t)10;
if (__builtin_expect((uint64_t)t2467 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549596, t2467, v0->len);
int64_t t2468 = ((int64_t *)v0->p)[t2467];
int64_t t2469 = (int64_t)1;
if (__builtin_expect((uint64_t)t2469 >= (uint64_t)v12->len, 0)) tn_panic(1, 184549596, t2469, v12->len);
int32_t t2470 = ((int32_t *)v12->p)[t2469];
float t2471 = f__scale(v0);
f__least((v4 + INT64_C(28)), t2468, t2470, t2471);
return INT64_C(0);
}
} else {
if ((v2 == INT64_C(532))) {
int64_t t2472 = (int64_t)13;
if (__builtin_expect((uint64_t)t2472 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549600, t2472, v0->len);
int64_t t2473 = ((int64_t *)v0->p)[t2472];
if ((t2473 != INT64_C(0))) {
tn_arr * t2474 = f__frame(v0, v1);
v13 = t2474;
void * t2475 = f_pointer(v4);
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 184549602, v3, 4);
int64_t t2476 = (int64_t)0;
if (__builtin_expect((uint64_t)t2476 >= (uint64_t)v13->len, 0)) tn_panic(1, 184549602, t2476, v13->len);
int32_t t2477 = ((int32_t *)v13->p)[t2476];
int64_t t2478 = (int64_t)1;
if (__builtin_expect((uint64_t)t2478 >= (uint64_t)v13->len, 0)) tn_panic(1, 184549602, t2478, v13->len);
int32_t t2479 = ((int32_t *)v13->p)[t2478];
((void (*)(void *, void *, int32_t, int32_t, int32_t))*(void **)v6)(v6, t2475, ((int32_t)v3), t2477, t2479);
return INT64_C(1);
}
} else {
if ((v2 == INT64_C(7))) {
f_simple(v5, 12);
return INT64_C(0);
} else {
if ((v2 == INT64_C(8))) {
uint8_t t2480 = f_lock_window_win32(v0, 0);
f_simple(v5, 13);
return INT64_C(0);
} else {
if ((v2 == INT64_C(16))) {
f_simple(v5, 14);
return INT64_C(0);
}
}
}
}
}
}
}
}
}
}
}
}
}
}
int64_t t2481 = (int64_t)20;
if (__builtin_expect((uint64_t)t2481 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549616, t2481, v0->len);
int64_t t2482 = ((int64_t *)v0->p)[t2481];
int64_t t2483 = f_call(t2482, v1, v2, v3, v4, INT64_C(0));
return t2483;
}
static void f__mouse(tn_arr * v0, int64_t v1, int32_t v2, int32_t v3, void * v4) {
int32_t t2484 = f__low(v1);
float t2485 = f__scale(v0);
int32_t t2486 = f__high(v1);
float t2487 = f__scale(v0);
int32_t t2488 = f__modifiers_window_win32(v0);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v4)(v4, v2, (((float)t2484) / t2485), (((float)t2486) / t2487), (0.0f), (0.0f), ((int64_t)v3), t2488);
}
static void f__raw(tn_arr * v0, int64_t v1, void * v2) {
tn_arr * v3;
tn_arr * v4;
int32_t v5;
tn_arr * t2489 = tn_arr_fill(12, &(int32_t){ 0 }, 4, 184549625);
v3 = t2489;
tn_arr * t2490 = tn_arr_new(1, 4, 184549626);
((int32_t *)t2490->p)[0] = 48;
v4 = t2490;
int64_t t2491 = (int64_t)14;
if (__builtin_expect((uint64_t)t2491 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549627, t2491, v0->len);
int64_t t2492 = ((int64_t *)v0->p)[t2491];
static const struct { int32_t len; char d[16]; } s2493 = { 15, { 71,101,116,82,97,119,73,110,112,117,116,68,97,116,97,0 } };
int64_t t2494 = f_symbol(t2492, ((tn_str *)&s2493));
int64_t t2495 = f_at_ints(v3);
int64_t t2496 = f_at_ints(v4);
int64_t t2497 = f_call(t2494, v1, INT64_C(268435459), t2495, t2496, INT64_C(24));
int32_t t2498 = f_small(t2497);
v5 = t2498;
uint8_t t2499 = (v5 == 48);
if (t2499) {
int64_t t2500 = (int64_t)0;
if (__builtin_expect((uint64_t)t2500 >= (uint64_t)v3->len, 0)) tn_panic(1, 184549628, t2500, v3->len);
int32_t t2501 = ((int32_t *)v3->p)[t2500];
t2499 = (t2501 == 0);
}
if (t2499) {
int64_t t2502 = (int64_t)9;
if (__builtin_expect((uint64_t)t2502 >= (uint64_t)v3->len, 0)) tn_panic(1, 184549628, t2502, v3->len);
int32_t t2503 = ((int32_t *)v3->p)[t2502];
int64_t t2504 = (int64_t)10;
if (__builtin_expect((uint64_t)t2504 >= (uint64_t)v3->len, 0)) tn_panic(1, 184549628, t2504, v3->len);
int32_t t2505 = ((int32_t *)v3->p)[t2504];
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v2)(v2, 2, (0.0f), (0.0f), ((float)t2503), ((float)t2505), INT64_C(0), 0);
}
}
static void f__key(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, void * v4) {
int32_t v5;
uint8_t v6;
int32_t t2506 = f__modifiers_window_win32(v0);
v5 = t2506;
if ((((v3 >> (30 & 63)) & INT64_C(1)) != INT64_C(0))) {
v5 = (v5 | 256);
}
if ((v1 >= INT64_C(260))) {
v5 = (v5 | 512);
}
uint8_t t2507;
uint8_t t2508 = (v2 == INT64_C(16));
switch (t2508) {
case INT64_C(1):
{
static const struct { int32_t len; char d[15]; } s2509 = { 14, { 77,97,112,86,105,114,116,117,97,108,75,101,121,87,0 } };
int64_t t2510 = f__user(v0, ((tn_str *)&s2509), ((v3 >> (16 & 63)) & INT64_C(255)), INT64_C(3), INT64_C(0), INT64_C(0));
int32_t t2511 = f_small(t2510);
t2507 = (t2511 == 161);
break;
}
default: {
uint8_t t2512 = (v2 == INT64_C(17));
if (!t2512) {
t2512 = (v2 == INT64_C(18));
}
uint8_t t2513 = t2512;
if (t2513) {
t2513 = (((v3 >> (24 & 63)) & INT64_C(1)) != INT64_C(0));
}
t2507 = t2513;
break;
}
}
v6 = t2507;
if (v6) {
v5 = (v5 | 1024);
}
int32_t t2514;
uint8_t t2515 = (v1 == INT64_C(256));
if (!t2515) {
t2515 = (v1 == INT64_C(260));
}
uint8_t t2516 = t2515;
switch (t2516) {
case INT64_C(1):
{
t2514 = 4;
break;
}
default: {
t2514 = 5;
break;
}
}
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v4)(v4, t2514, (0.0f), (0.0f), (0.0f), (0.0f), v2, v5);
}
static void f__letter(tn_arr * v0, int32_t v1, void * v2) {
int32_t v3;
v3 = v1;
uint8_t t2517 = (v1 >= 55296);
if (t2517) {
t2517 = (v1 <= 56319);
}
if (t2517) {
int64_t t2518 = (int64_t)8;
if (__builtin_expect((uint64_t)t2518 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549643, t2518, v0->len);
((int64_t *)v0->p)[t2518] = ((int64_t)v1);
return;
}
uint8_t t2519 = (v1 >= 56320);
if (t2519) {
t2519 = (v1 <= 57343);
}
uint8_t t2520 = t2519;
if (t2520) {
int64_t t2521 = (int64_t)8;
if (__builtin_expect((uint64_t)t2521 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549646, t2521, v0->len);
int64_t t2522 = ((int64_t *)v0->p)[t2521];
t2520 = (t2522 != INT64_C(0));
}
if (t2520) {
int64_t t2523 = (int64_t)8;
if (__builtin_expect((uint64_t)t2523 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549647, t2523, v0->len);
int64_t t2524 = ((int64_t *)v0->p)[t2523];
if (__builtin_expect((int32_t)t2524 != t2524, 0)) tn_panic(17, 184549647, t2524, 4);
int32_t t2525; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t2524), 55296, &t2525), 0)) tn_panic(217, 184549647, 0, 0);
int32_t t2526; if (__builtin_expect(__builtin_add_overflow(65536, ((int32_t)((uint32_t)t2525 << (10 & 31))), &t2526), 0)) tn_panic(217, 184549647, 0, 0);
int32_t t2527; if (__builtin_expect(__builtin_add_overflow(t2526, (v1 - 56320), &t2527), 0)) tn_panic(217, 184549647, 0, 0);
v3 = t2527;
int64_t t2528 = (int64_t)8;
if (__builtin_expect((uint64_t)t2528 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549648, t2528, v0->len);
((int64_t *)v0->p)[t2528] = INT64_C(0);
}
uint8_t t2529 = (v3 >= 32);
if (t2529) {
t2529 = (v3 != 127);
}
if (t2529) {
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v2)(v2, 6, (0.0f), (0.0f), (0.0f), (0.0f), ((int64_t)v3), 0);
}
}
static void f__least(int64_t v0, int64_t v1, int32_t v2, float v3) {
tn_arr * v4;
char *mark = tn_mark();
if ((v1 <= INT64_C(0))) {
{ tn_release(mark); return; }
}
int32_t t2530 = tn_f2i32((((float)v1) * v3));
int32_t t2531; if (__builtin_expect(__builtin_add_overflow(t2530, v2, &t2531), 0)) tn_panic(217, 184549655, 0, 0);
tn_arr * t2532 = tn_arr_new(1, 4, 184549655);
((int32_t *)t2532->p)[0] = t2531;
v4 = t2532;
int64_t t2533 = f_at_ints(v4);
f_copy(v0, t2533, INT64_C(4));
tn_release(mark);
}
static void f_fullscreen_window_win32(tn_arr * v0, uint8_t v1) {
int64_t v2;
int64_t v3;
int64_t v4;
tn_arr * v5;
int64_t v6;
char *mark = tn_mark();
int64_t t2534 = (int64_t)0;
if (__builtin_expect((uint64_t)t2534 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549661, t2534, v0->len);
int64_t t2535 = ((int64_t *)v0->p)[t2534];
uint8_t t2536 = (t2535 == INT64_C(0));
if (!t2536) {
int64_t t2537 = (int64_t)5;
if (__builtin_expect((uint64_t)t2537 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549661, t2537, v0->len);
int64_t t2538 = ((int64_t *)v0->p)[t2537];
t2536 = (v1 == (t2538 != INT64_C(0)));
}
if (t2536) {
{ tn_release(mark); return; }
}
int64_t t2539 = (int64_t)0;
if (__builtin_expect((uint64_t)t2539 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549662, t2539, v0->len);
int64_t t2540 = ((int64_t *)v0->p)[t2539];
v2 = t2540;
static const struct { int32_t len; char d[18]; } s2541 = { 17, { 71,101,116,87,105,110,100,111,119,76,111,110,103,80,116,114,87,0 } };
int64_t t2542 = f__user(v0, ((tn_str *)&s2541), v2, INT64_C(-16), INT64_C(0), INT64_C(0));
v3 = t2542;
int64_t t2543 = f_at_longs(v0);
v4 = (t2543 + (INT64_C(29) * INT64_C(8)));
if (v1) {
tn_arr * t2544 = tn_arr_fill(10, &(int32_t){ 0 }, 4, 184549666);
v5 = t2544;
int64_t t2545 = (int64_t)0;
if (__builtin_expect((uint64_t)t2545 >= (uint64_t)v5->len, 0)) tn_panic(1, 184549667, t2545, v5->len);
((int32_t *)v5->p)[t2545] = 40;
int64_t t2546 = (int64_t)29;
if (__builtin_expect((uint64_t)t2546 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549668, t2546, v0->len);
((int64_t *)v0->p)[t2546] = INT64_C(44);
static const struct { int32_t len; char d[19]; } s2547 = { 18, { 71,101,116,87,105,110,100,111,119,80,108,97,99,101,109,101,110,116,0 } };
int64_t t2548 = f__user(v0, ((tn_str *)&s2547), v2, v4, INT64_C(0), INT64_C(0));
int32_t t2549 = f_small(t2548);
if ((t2549 == 0)) {
{ tn_release(mark); return; }
}
static const struct { int32_t len; char d[18]; } s2550 = { 17, { 77,111,110,105,116,111,114,70,114,111,109,87,105,110,100,111,119,0 } };
int64_t t2551 = f__user(v0, ((tn_str *)&s2550), v2, INT64_C(1), INT64_C(0), INT64_C(0));
v6 = t2551;
static const struct { int32_t len; char d[16]; } s2552 = { 15, { 71,101,116,77,111,110,105,116,111,114,73,110,102,111,87,0 } };
int64_t t2553 = f_at_ints(v5);
int64_t t2554 = f__user(v0, ((tn_str *)&s2552), v6, t2553, INT64_C(0), INT64_C(0));
int32_t t2555 = f_small(t2554);
if ((t2555 == 0)) {
{ tn_release(mark); return; }
}
int64_t t2556 = (int64_t)28;
if (__builtin_expect((uint64_t)t2556 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549672, t2556, v0->len);
((int64_t *)v0->p)[t2556] = v3;
static const struct { int32_t len; char d[18]; } s2557 = { 17, { 83,101,116,87,105,110,100,111,119,76,111,110,103,80,116,114,87,0 } };
int64_t t2558 = f__user(v0, ((tn_str *)&s2557), v2, INT64_C(-16), (v3 - (v3 & INT64_C(13565952))), INT64_C(0));
static const struct { int32_t len; char d[13]; } s2559 = { 12, { 83,101,116,87,105,110,100,111,119,80,111,115,0 } };
int64_t t2560 = (int64_t)1;
if (__builtin_expect((uint64_t)t2560 >= (uint64_t)v5->len, 0)) tn_panic(1, 184549674, t2560, v5->len);
int32_t t2561 = ((int32_t *)v5->p)[t2560];
int64_t t2562 = (int64_t)2;
if (__builtin_expect((uint64_t)t2562 >= (uint64_t)v5->len, 0)) tn_panic(1, 184549674, t2562, v5->len);
int32_t t2563 = ((int32_t *)v5->p)[t2562];
int64_t t2564 = (int64_t)3;
if (__builtin_expect((uint64_t)t2564 >= (uint64_t)v5->len, 0)) tn_panic(1, 184549674, t2564, v5->len);
int32_t t2565 = ((int32_t *)v5->p)[t2564];
int64_t t2566 = (int64_t)1;
if (__builtin_expect((uint64_t)t2566 >= (uint64_t)v5->len, 0)) tn_panic(1, 184549674, t2566, v5->len);
int32_t t2567 = ((int32_t *)v5->p)[t2566];
int64_t t2568 = (int64_t)4;
if (__builtin_expect((uint64_t)t2568 >= (uint64_t)v5->len, 0)) tn_panic(1, 184549674, t2568, v5->len);
int32_t t2569 = ((int32_t *)v5->p)[t2568];
int64_t t2570 = (int64_t)2;
if (__builtin_expect((uint64_t)t2570 >= (uint64_t)v5->len, 0)) tn_panic(1, 184549674, t2570, v5->len);
int32_t t2571 = ((int32_t *)v5->p)[t2570];
tn_arr * t2572 = tn_arr_new(7, 8, 184549674);
((int64_t *)t2572->p)[0] = v2;
((int64_t *)t2572->p)[1] = INT64_C(0);
((int64_t *)t2572->p)[2] = ((int64_t)t2561);
((int64_t *)t2572->p)[3] = ((int64_t)t2563);
((int64_t *)t2572->p)[4] = (((int64_t)t2565) - ((int64_t)t2567));
((int64_t *)t2572->p)[5] = (((int64_t)t2569) - ((int64_t)t2571));
((int64_t *)t2572->p)[6] = INT64_C(544);
int64_t t2573 = f__user_many(v0, ((tn_str *)&s2559), t2572);
} else {
static const struct { int32_t len; char d[18]; } s2574 = { 17, { 83,101,116,87,105,110,100,111,119,76,111,110,103,80,116,114,87,0 } };
int64_t t2575 = (int64_t)28;
if (__builtin_expect((uint64_t)t2575 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549676, t2575, v0->len);
int64_t t2576 = ((int64_t *)v0->p)[t2575];
int64_t t2577 = f__user(v0, ((tn_str *)&s2574), v2, INT64_C(-16), t2576, INT64_C(0));
static const struct { int32_t len; char d[19]; } s2578 = { 18, { 83,101,116,87,105,110,100,111,119,80,108,97,99,101,109,101,110,116,0 } };
int64_t t2579 = f__user(v0, ((tn_str *)&s2578), v2, v4, INT64_C(0), INT64_C(0));
static const struct { int32_t len; char d[13]; } s2580 = { 12, { 83,101,116,87,105,110,100,111,119,80,111,115,0 } };
tn_arr * t2581 = tn_arr_new(7, 8, 184549678);
((int64_t *)t2581->p)[0] = v2;
((int64_t *)t2581->p)[1] = INT64_C(0);
((int64_t *)t2581->p)[2] = INT64_C(0);
((int64_t *)t2581->p)[3] = INT64_C(0);
((int64_t *)t2581->p)[4] = INT64_C(0);
((int64_t *)t2581->p)[5] = INT64_C(0);
((int64_t *)t2581->p)[6] = INT64_C(551);
int64_t t2582 = f__user_many(v0, ((tn_str *)&s2580), t2581);
}
int64_t t2583 = (int64_t)5;
int64_t t2584;
uint8_t t2585 = v1;
switch (t2585) {
case INT64_C(1):
{
t2584 = INT64_C(1);
break;
}
default: {
t2584 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t2583 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549680, t2583, v0->len);
((int64_t *)v0->p)[t2583] = t2584;
tn_release(mark);
}
static inline uint8_t f_lock_window_win32(tn_arr * v0, uint8_t v1) {
tn_arr * v2;
tn_arr * v3;
int64_t v4;
char *mark = tn_mark();
int64_t t2586 = (int64_t)6;
if (__builtin_expect((uint64_t)t2586 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549685, t2586, v0->len);
int64_t t2587 = ((int64_t *)v0->p)[t2586];
if ((v1 == (t2587 != INT64_C(0)))) {
uint8_t t2588 = 1;
tn_release(mark); return t2588;
}
int64_t t2589;
uint8_t t2590 = v1;
switch (t2590) {
case INT64_C(1):
{
t2589 = INT64_C(0);
break;
}
default: {
t2589 = INT64_C(1);
break;
}
}
int64_t t2591;
uint8_t t2592 = v1;
switch (t2592) {
case INT64_C(1):
{
int64_t t2593 = (int64_t)0;
if (__builtin_expect((uint64_t)t2593 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549686, t2593, v0->len);
int64_t t2594 = ((int64_t *)v0->p)[t2593];
t2591 = t2594;
break;
}
default: {
t2591 = INT64_C(0);
break;
}
}
tn_arr * t2595 = tn_arr_new(2, 8, 184549686);
((int64_t *)t2595->p)[0] = (INT64_C(131073) | ((int64_t)((uint64_t)t2589 << (32 & 63))));
((int64_t *)t2595->p)[1] = t2591;
v2 = t2595;
static const struct { int32_t len; char d[24]; } s2596 = { 23, { 82,101,103,105,115,116,101,114,82,97,119,73,110,112,117,116,68,101,118,105,99,101,115,0 } };
int64_t t2597 = f_at_longs(v2);
int64_t t2598 = f__user(v0, ((tn_str *)&s2596), t2597, INT64_C(1), INT64_C(16), INT64_C(0));
int32_t t2599 = f_small(t2598);
if ((t2599 == 0)) {
uint8_t t2600 = 0;
tn_release(mark); return t2600;
}
if (v1) {
tn_arr * t2601 = tn_arr_fill(4, &(int32_t){ 0 }, 4, 184549689);
v3 = t2601;
int64_t t2602 = f_at_ints(v3);
v4 = t2602;
static const struct { int32_t len; char d[14]; } s2603 = { 13, { 71,101,116,67,108,105,101,110,116,82,101,99,116,0 } };
int64_t t2604 = (int64_t)0;
if (__builtin_expect((uint64_t)t2604 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549691, t2604, v0->len);
int64_t t2605 = ((int64_t *)v0->p)[t2604];
int64_t t2606 = f__user(v0, ((tn_str *)&s2603), t2605, v4, INT64_C(0), INT64_C(0));
static const struct { int32_t len; char d[15]; } s2607 = { 14, { 67,108,105,101,110,116,84,111,83,99,114,101,101,110,0 } };
int64_t t2608 = (int64_t)0;
if (__builtin_expect((uint64_t)t2608 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549692, t2608, v0->len);
int64_t t2609 = ((int64_t *)v0->p)[t2608];
int64_t t2610 = f__user(v0, ((tn_str *)&s2607), t2609, v4, INT64_C(0), INT64_C(0));
static const struct { int32_t len; char d[15]; } s2611 = { 14, { 67,108,105,101,110,116,84,111,83,99,114,101,101,110,0 } };
int64_t t2612 = (int64_t)0;
if (__builtin_expect((uint64_t)t2612 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549693, t2612, v0->len);
int64_t t2613 = ((int64_t *)v0->p)[t2612];
int64_t t2614 = f__user(v0, ((tn_str *)&s2611), t2613, (v4 + INT64_C(8)), INT64_C(0), INT64_C(0));
static const struct { int32_t len; char d[11]; } s2615 = { 10, { 67,108,105,112,67,117,114,115,111,114,0 } };
int64_t t2616 = f__user(v0, ((tn_str *)&s2615), v4, INT64_C(0), INT64_C(0), INT64_C(0));
} else {
static const struct { int32_t len; char d[11]; } s2617 = { 10, { 67,108,105,112,67,117,114,115,111,114,0 } };
int64_t t2618 = f__user(v0, ((tn_str *)&s2617), INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
}
static const struct { int32_t len; char d[11]; } s2619 = { 10, { 83,104,111,119,67,117,114,115,111,114,0 } };
int64_t t2620;
uint8_t t2621 = v1;
switch (t2621) {
case INT64_C(1):
{
t2620 = INT64_C(0);
break;
}
default: {
t2620 = INT64_C(1);
break;
}
}
int64_t t2622 = f__user(v0, ((tn_str *)&s2619), t2620, INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t2623 = (int64_t)6;
int64_t t2624;
uint8_t t2625 = v1;
switch (t2625) {
case INT64_C(1):
{
t2624 = INT64_C(1);
break;
}
default: {
t2624 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t2623 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549697, t2623, v0->len);
((int64_t *)v0->p)[t2623] = t2624;
uint8_t t2626 = 1;
tn_release(mark); return t2626;
}
static inline uint8_t f_cursor_window_win32(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
int64_t v6;
char *mark = tn_mark();
f__libraries(v0);
v6 = INT64_C(0);
int32_t t2627 = v1->len;
if ((t2627 != 0)) {
int64_t t2628 = f__picture(v0, v1, v2, v3, v4, v5);
v6 = t2628;
if ((v6 == INT64_C(0))) {
uint8_t t2629 = 0;
tn_release(mark); return t2629;
}
}
static const struct { int32_t len; char d[10]; } s2630 = { 9, { 83,101,116,67,117,114,115,111,114,0 } };
int64_t t2631;
uint8_t t2632 = (v6 != INT64_C(0));
switch (t2632) {
case INT64_C(1):
{
t2631 = v6;
break;
}
default: {
static const struct { int32_t len; char d[12]; } s2633 = { 11, { 76,111,97,100,67,117,114,115,111,114,87,0 } };
int64_t t2634 = f__user(v0, ((tn_str *)&s2633), INT64_C(0), INT64_C(32512), INT64_C(0), INT64_C(0));
t2631 = t2634;
break;
}
}
int64_t t2635 = f__user(v0, ((tn_str *)&s2630), t2631, INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t2636 = (int64_t)7;
if (__builtin_expect((uint64_t)t2636 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549710, t2636, v0->len);
int64_t t2637 = ((int64_t *)v0->p)[t2636];
if ((t2637 != INT64_C(0))) {
static const struct { int32_t len; char d[14]; } s2638 = { 13, { 68,101,115,116,114,111,121,67,117,114,115,111,114,0 } };
int64_t t2639 = (int64_t)7;
if (__builtin_expect((uint64_t)t2639 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549710, t2639, v0->len);
int64_t t2640 = ((int64_t *)v0->p)[t2639];
int64_t t2641 = f__user(v0, ((tn_str *)&s2638), t2640, INT64_C(0), INT64_C(0), INT64_C(0));
}
int64_t t2642 = (int64_t)7;
if (__builtin_expect((uint64_t)t2642 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549711, t2642, v0->len);
((int64_t *)v0->p)[t2642] = v6;
uint8_t t2643 = 1;
tn_release(mark); return t2643;
}
static inline int64_t f__picture(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
tn_arr * v6;
tn_arr * v7;
int64_t v8;
tn_arr * v9;
int64_t v10;
int64_t v11;
int64_t v12;
tn_arr * v13;
char *mark = tn_mark();
tn_arr * t2644 = tn_arr_fill(11, &(int32_t){ 0 }, 4, 184549716);
v6 = t2644;
int64_t t2645 = (int64_t)0;
if (__builtin_expect((uint64_t)t2645 >= (uint64_t)v6->len, 0)) tn_panic(1, 184549717, t2645, v6->len);
((int32_t *)v6->p)[t2645] = 40;
int64_t t2646 = (int64_t)1;
if (__builtin_expect((uint64_t)t2646 >= (uint64_t)v6->len, 0)) tn_panic(1, 184549718, t2646, v6->len);
((int32_t *)v6->p)[t2646] = v2;
int64_t t2647 = (int64_t)2;
int32_t t2648; if (__builtin_expect(__builtin_sub_overflow(0, v3, &t2648), 0)) tn_panic(217, 184549719, 0, 0);
if (__builtin_expect((uint64_t)t2647 >= (uint64_t)v6->len, 0)) tn_panic(1, 184549719, t2647, v6->len);
((int32_t *)v6->p)[t2647] = t2648;
int64_t t2649 = (int64_t)3;
if (__builtin_expect((uint64_t)t2649 >= (uint64_t)v6->len, 0)) tn_panic(1, 184549720, t2649, v6->len);
((int32_t *)v6->p)[t2649] = (1 | ((int32_t)((uint32_t)32 << (16 & 31))));
tn_arr * t2650 = tn_arr_new(1, 8, 184549721);
((int64_t *)t2650->p)[0] = INT64_C(0);
v7 = t2650;
int64_t t2651 = (int64_t)15;
if (__builtin_expect((uint64_t)t2651 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549722, t2651, v0->len);
int64_t t2652 = ((int64_t *)v0->p)[t2651];
static const struct { int32_t len; char d[17]; } s2653 = { 16, { 67,114,101,97,116,101,68,73,66,83,101,99,116,105,111,110,0 } };
int64_t t2654 = f_symbol(t2652, ((tn_str *)&s2653));
int64_t t2655 = f_at_ints(v6);
int64_t t2656 = f_at_longs(v7);
tn_arr * t2657 = tn_arr_new(6, 8, 184549722);
((int64_t *)t2657->p)[0] = INT64_C(0);
((int64_t *)t2657->p)[1] = t2655;
((int64_t *)t2657->p)[2] = INT64_C(0);
((int64_t *)t2657->p)[3] = t2656;
((int64_t *)t2657->p)[4] = INT64_C(0);
((int64_t *)t2657->p)[5] = INT64_C(0);
int64_t t2658 = f_call_many(t2654, t2657);
v8 = t2658;
if ((v8 == INT64_C(0))) {
int64_t t2659 = INT64_C(0);
tn_release(mark); return t2659;
}
int64_t t2660 = (int64_t)0;
if (__builtin_expect((uint64_t)t2660 >= (uint64_t)v7->len, 0)) tn_panic(1, 184549724, t2660, v7->len);
int64_t t2661 = ((int64_t *)v7->p)[t2660];
int64_t t2662 = f_at_bytes(v1);
f_copy(t2661, t2662, ((((int64_t)v2) * ((int64_t)v3)) * INT64_C(4)));
int32_t t2663; if (__builtin_expect(__builtin_add_overflow(v2, 15, &t2663), 0)) tn_panic(217, 184549725, 0, 0);
int32_t t2664; if (__builtin_expect(__builtin_mul_overflow(((t2663 / 16) * 2), v3, &t2664), 0)) tn_panic(217, 184549725, 0, 0);
tn_arr * t2665 = tn_arr_fill(t2664, &(uint8_t){ 0 }, 1, 184549725);
v9 = t2665;
int64_t t2666 = (int64_t)15;
if (__builtin_expect((uint64_t)t2666 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549726, t2666, v0->len);
int64_t t2667 = ((int64_t *)v0->p)[t2666];
static const struct { int32_t len; char d[13]; } s2668 = { 12, { 67,114,101,97,116,101,66,105,116,109,97,112,0 } };
int64_t t2669 = f_symbol(t2667, ((tn_str *)&s2668));
int64_t t2670 = f_at_bytes(v9);
int64_t t2671 = f_call(t2669, ((int64_t)v2), ((int64_t)v3), INT64_C(1), INT64_C(1), t2670);
v10 = t2671;
int64_t t2672 = (int64_t)15;
if (__builtin_expect((uint64_t)t2672 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549727, t2672, v0->len);
int64_t t2673 = ((int64_t *)v0->p)[t2672];
static const struct { int32_t len; char d[13]; } s2674 = { 12, { 68,101,108,101,116,101,79,98,106,101,99,116,0 } };
int64_t t2675 = f_symbol(t2673, ((tn_str *)&s2674));
v11 = t2675;
v12 = INT64_C(0);
if ((v10 != INT64_C(0))) {
tn_arr * t2676 = tn_arr_new(4, 8, 184549730);
((int64_t *)t2676->p)[0] = ((int64_t)((uint64_t)((int64_t)((int64_t)v4)) << (32 & 63)));
((int64_t *)t2676->p)[1] = ((int64_t)v5);
((int64_t *)t2676->p)[2] = v10;
((int64_t *)t2676->p)[3] = v8;
v13 = t2676;
static const struct { int32_t len; char d[19]; } s2677 = { 18, { 67,114,101,97,116,101,73,99,111,110,73,110,100,105,114,101,99,116,0 } };
int64_t t2678 = f_at_longs(v13);
int64_t t2679 = f__user(v0, ((tn_str *)&s2677), t2678, INT64_C(0), INT64_C(0), INT64_C(0));
v12 = t2679;
int64_t t2680 = f_call(v11, v10, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
}
int64_t t2681 = f_call(v11, v8, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t2682 = v12;
tn_release(mark); return t2682;
}
static void f_copied(tn_arr * v0, void * v1) {
int64_t v2;
int64_t v3;
f__libraries(v0);
static const struct { int32_t len; char d[14]; } s2683 = { 13, { 79,112,101,110,67,108,105,112,98,111,97,114,100,0 } };
int64_t t2684 = (int64_t)0;
if (__builtin_expect((uint64_t)t2684 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549741, t2684, v0->len);
int64_t t2685 = ((int64_t *)v0->p)[t2684];
int64_t t2686 = f__user(v0, ((tn_str *)&s2683), t2685, INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t2687 = f_small(t2686);
if ((t2687 == 0)) {
return;
}
static const struct { int32_t len; char d[17]; } s2688 = { 16, { 71,101,116,67,108,105,112,98,111,97,114,100,68,97,116,97,0 } };
int64_t t2689 = f__user(v0, ((tn_str *)&s2688), INT64_C(13), INT64_C(0), INT64_C(0), INT64_C(0));
v2 = t2689;
if ((v2 != INT64_C(0))) {
int64_t t2690 = (int64_t)16;
if (__builtin_expect((uint64_t)t2690 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549744, t2690, v0->len);
int64_t t2691 = ((int64_t *)v0->p)[t2690];
static const struct { int32_t len; char d[11]; } s2692 = { 10, { 71,108,111,98,97,108,76,111,99,107,0 } };
int64_t t2693 = f_symbol(t2691, ((tn_str *)&s2692));
int64_t t2694 = f_call(t2693, v2, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
v3 = t2694;
if ((v3 != INT64_C(0))) {
tn_str * t2695 = f_from_wide(v3);
((void (*)(void *, tn_str *))*(void **)v1)(v1, t2695);
int64_t t2696 = (int64_t)16;
if (__builtin_expect((uint64_t)t2696 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549747, t2696, v0->len);
int64_t t2697 = ((int64_t *)v0->p)[t2696];
static const struct { int32_t len; char d[13]; } s2698 = { 12, { 71,108,111,98,97,108,85,110,108,111,99,107,0 } };
int64_t t2699 = f_symbol(t2697, ((tn_str *)&s2698));
int64_t t2700 = f_call(t2699, v2, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
}
}
static const struct { int32_t len; char d[15]; } s2701 = { 14, { 67,108,111,115,101,67,108,105,112,98,111,97,114,100,0 } };
int64_t t2702 = f__user(v0, ((tn_str *)&s2701), INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
}
static inline uint8_t f_copy_text(tn_arr * v0, tn_str * v1) {
tn_arr * v2;
f__libraries(v0);
tn_arr * t2703 = f_wide(v1);
v2 = t2703;
int64_t t2704 = f_at_shorts(v2);
int32_t t2705 = v2->len;
uint8_t t2706 = f__put(v0, INT64_C(13), t2704, (((int64_t)t2705) * INT64_C(2)));
return t2706;
}
static inline uint8_t f_copy_png(tn_arr * v0, tn_arr * v1) {
tn_arr * v2;
int64_t v3;
char *mark = tn_mark();
f__libraries(v0);
static const struct { int32_t len; char d[4]; } s2707 = { 3, { 80,78,71,0 } };
tn_arr * t2708 = f_wide(((tn_str *)&s2707));
v2 = t2708;
static const struct { int32_t len; char d[25]; } s2709 = { 24, { 82,101,103,105,115,116,101,114,67,108,105,112,98,111,97,114,100,70,111,114,109,97,116,87,0 } };
int64_t t2710 = f_at_shorts(v2);
int64_t t2711 = f__user(v0, ((tn_str *)&s2709), t2710, INT64_C(0), INT64_C(0), INT64_C(0));
v3 = (t2711 & INT64_C(4294967295));
uint8_t t2712 = (v3 != INT64_C(0));
if (t2712) {
int64_t t2713 = f_at_bytes(v1);
int32_t t2714 = v1->len;
uint8_t t2715 = f__put(v0, v3, t2713, ((int64_t)t2714));
t2712 = t2715;
}
uint8_t t2716 = t2712;
tn_release(mark); return t2716;
}
static inline uint8_t f__put(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t v4;
int64_t v5;
int64_t v6;
uint8_t v7;
char *mark = tn_mark();
int64_t t2717 = (int64_t)16;
if (__builtin_expect((uint64_t)t2717 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549768, t2717, v0->len);
int64_t t2718 = ((int64_t *)v0->p)[t2717];
static const struct { int32_t len; char d[11]; } s2719 = { 10, { 71,108,111,98,97,108,70,114,101,101,0 } };
int64_t t2720 = f_symbol(t2718, ((tn_str *)&s2719));
v4 = t2720;
int64_t t2721 = (int64_t)16;
if (__builtin_expect((uint64_t)t2721 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549769, t2721, v0->len);
int64_t t2722 = ((int64_t *)v0->p)[t2721];
static const struct { int32_t len; char d[12]; } s2723 = { 11, { 71,108,111,98,97,108,65,108,108,111,99,0 } };
int64_t t2724 = f_symbol(t2722, ((tn_str *)&s2723));
int64_t t2725 = f_call(t2724, INT64_C(2), v3, INT64_C(0), INT64_C(0), INT64_C(0));
v5 = t2725;
if ((v5 == INT64_C(0))) {
uint8_t t2726 = 0;
tn_release(mark); return t2726;
}
int64_t t2727 = (int64_t)16;
if (__builtin_expect((uint64_t)t2727 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549771, t2727, v0->len);
int64_t t2728 = ((int64_t *)v0->p)[t2727];
static const struct { int32_t len; char d[11]; } s2729 = { 10, { 71,108,111,98,97,108,76,111,99,107,0 } };
int64_t t2730 = f_symbol(t2728, ((tn_str *)&s2729));
int64_t t2731 = f_call(t2730, v5, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
v6 = t2731;
if ((v6 != INT64_C(0))) {
f_copy(v6, v2, v3);
int64_t t2732 = (int64_t)16;
if (__builtin_expect((uint64_t)t2732 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549774, t2732, v0->len);
int64_t t2733 = ((int64_t *)v0->p)[t2732];
static const struct { int32_t len; char d[13]; } s2734 = { 12, { 71,108,111,98,97,108,85,110,108,111,99,107,0 } };
int64_t t2735 = f_symbol(t2733, ((tn_str *)&s2734));
int64_t t2736 = f_call(t2735, v5, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
static const struct { int32_t len; char d[14]; } s2737 = { 13, { 79,112,101,110,67,108,105,112,98,111,97,114,100,0 } };
int64_t t2738 = (int64_t)0;
if (__builtin_expect((uint64_t)t2738 >= (uint64_t)v0->len, 0)) tn_panic(1, 184549775, t2738, v0->len);
int64_t t2739 = ((int64_t *)v0->p)[t2738];
int64_t t2740 = f__user(v0, ((tn_str *)&s2737), t2739, INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t2741 = f_small(t2740);
if ((t2741 != 0)) {
static const struct { int32_t len; char d[15]; } s2742 = { 14, { 69,109,112,116,121,67,108,105,112,98,111,97,114,100,0 } };
int64_t t2743 = f__user(v0, ((tn_str *)&s2742), INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t2744 = f_small(t2743);
uint8_t t2745 = (t2744 != 0);
if (t2745) {
static const struct { int32_t len; char d[17]; } s2746 = { 16, { 83,101,116,67,108,105,112,98,111,97,114,100,68,97,116,97,0 } };
int64_t t2747 = f__user(v0, ((tn_str *)&s2746), v1, v5, INT64_C(0), INT64_C(0));
t2745 = (t2747 != INT64_C(0));
}
v7 = t2745;
static const struct { int32_t len; char d[15]; } s2748 = { 14, { 67,108,111,115,101,67,108,105,112,98,111,97,114,100,0 } };
int64_t t2749 = f__user(v0, ((tn_str *)&s2748), INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
if (v7) {
uint8_t t2750 = 1;
tn_release(mark); return t2750;
}
}
}
int64_t t2751 = f_call(v4, v5, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
uint8_t t2752 = 0;
tn_release(mark); return t2752;
}
static inline uint8_t f_browse(tn_str * v0) {
tn_arr * v1;
tn_arr * v2;
int64_t v3;
char *mark = tn_mark();
static const struct { int32_t len; char d[5]; } s2753 = { 4, { 111,112,101,110,0 } };
tn_arr * t2754 = f_wide(((tn_str *)&s2753));
v1 = t2754;
tn_arr * t2755 = f_wide(v0);
v2 = t2755;
static const struct { int32_t len; char d[12]; } s2756 = { 11, { 115,104,101,108,108,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t2757 = tn_arr_new(1, 8, 184549789);
#else
tn_arr * t2757 = tn_arr_new(1, 4, 184549789);
#endif
((tn_str * *)t2757->p)[0] = ((tn_str *)&s2756);
int64_t t2758 = f_library(t2757);
v3 = t2758;
static const struct { int32_t len; char d[14]; } s2759 = { 13, { 83,104,101,108,108,69,120,101,99,117,116,101,87,0 } };
int64_t t2760 = f_symbol(v3, ((tn_str *)&s2759));
int64_t t2761 = f_at_shorts(v1);
int64_t t2762 = f_at_shorts(v2);
tn_arr * t2763 = tn_arr_new(6, 8, 184549790);
((int64_t *)t2763->p)[0] = INT64_C(0);
((int64_t *)t2763->p)[1] = t2761;
((int64_t *)t2763->p)[2] = t2762;
((int64_t *)t2763->p)[3] = INT64_C(0);
((int64_t *)t2763->p)[4] = INT64_C(0);
((int64_t *)t2763->p)[5] = INT64_C(1);
int64_t t2764 = f_call_many(t2760, t2763);
uint8_t t2765 = (t2764 > INT64_C(32));
tn_release(mark); return t2765;
}
static void f_complain(tn_str * v0) {
tn_arr * v1;
tn_arr * v2;
char *mark = tn_mark();
tn_arr * t2766 = f_wide(v0);
v1 = t2766;
static const struct { int32_t len; char d[5]; } s2767 = { 4, { 78,101,109,105,0 } };
tn_arr * t2768 = f_wide(((tn_str *)&s2767));
v2 = t2768;
static const struct { int32_t len; char d[11]; } s2769 = { 10, { 117,115,101,114,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t2770 = tn_arr_new(1, 8, 184549796);
#else
tn_arr * t2770 = tn_arr_new(1, 4, 184549796);
#endif
((tn_str * *)t2770->p)[0] = ((tn_str *)&s2769);
int64_t t2771 = f_library(t2770);
static const struct { int32_t len; char d[12]; } s2772 = { 11, { 77,101,115,115,97,103,101,66,111,120,87,0 } };
int64_t t2773 = f_symbol(t2771, ((tn_str *)&s2772));
int64_t t2774 = f_at_shorts(v1);
int64_t t2775 = f_at_shorts(v2);
int64_t t2776 = f_call(t2773, INT64_C(0), t2774, t2775, INT64_C(16), INT64_C(0));
tn_release(mark);
}
static void f_variable(tn_str * v0, void * v1) {
tn_arr * v2;
tn_arr * v3;
int64_t v4;
int32_t v5;
tn_arr * t2777 = f_wide(v0);
v2 = t2777;
tn_arr * t2778 = tn_arr_fill(2048, &(uint16_t){ 0 }, 2, 184549802);
v3 = t2778;
static const struct { int32_t len; char d[13]; } s2779 = { 12, { 107,101,114,110,101,108,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t2780 = tn_arr_new(1, 8, 184549803);
#else
tn_arr * t2780 = tn_arr_new(1, 4, 184549803);
#endif
((tn_str * *)t2780->p)[0] = ((tn_str *)&s2779);
int64_t t2781 = f_library(t2780);
static const struct { int32_t len; char d[24]; } s2782 = { 23, { 71,101,116,69,110,118,105,114,111,110,109,101,110,116,86,97,114,105,97,98,108,101,87,0 } };
int64_t t2783 = f_symbol(t2781, ((tn_str *)&s2782));
v4 = t2783;
int64_t t2784 = f_at_shorts(v2);
int64_t t2785 = f_at_shorts(v3);
int64_t t2786 = f_call(v4, t2784, t2785, INT64_C(2048), INT64_C(0), INT64_C(0));
int32_t t2787 = f_small(t2786);
v5 = t2787;
tn_str * t2788;
uint8_t t2789 = (v5 > 0);
if (t2789) {
t2789 = (v5 < 2048);
}
uint8_t t2790 = t2789;
switch (t2790) {
case INT64_C(1):
{
int64_t t2791 = f_at_shorts(v3);
tn_str * t2792 = f_from_wide(t2791);
t2788 = t2792;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s2793 = { 0, { 0 } };
t2788 = ((tn_str *)&s2793);
break;
}
}
((void (*)(void *, tn_str *))*(void **)v1)(v1, t2788);
}
static void f_content(void * v0) {
int64_t v1;
tn_arr * v2;
tn_str * v3;
int32_t v4;
tn_str * v5;
tn_arr * v6;
uint8_t v7;
static const struct { int32_t len; char d[13]; } s2794 = { 12, { 107,101,114,110,101,108,51,50,46,100,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t2795 = tn_arr_new(1, 8, 184549810);
#else
tn_arr * t2795 = tn_arr_new(1, 4, 184549810);
#endif
((tn_str * *)t2795->p)[0] = ((tn_str *)&s2794);
int64_t t2796 = f_library(t2795);
v1 = t2796;
tn_arr * t2797 = tn_arr_fill(32768, &(uint16_t){ 0 }, 2, 184549811);
v2 = t2797;
static const struct { int32_t len; char d[19]; } s2798 = { 18, { 71,101,116,77,111,100,117,108,101,70,105,108,101,78,97,109,101,87,0 } };
int64_t t2799 = f_symbol(v1, ((tn_str *)&s2798));
int64_t t2800 = f_at_shorts(v2);
int64_t t2801 = f_call(t2799, INT64_C(0), t2800, INT64_C(32767), INT64_C(0), INT64_C(0));
int64_t t2802 = f_at_shorts(v2);
tn_str * t2803 = f_from_wide(t2802);
v3 = t2803;
int32_t t2804 = v3->len;
v4 = t2804;
for (;;) { 
uint8_t t2805 = (v4 > 0);
if (t2805) {
int64_t t2806 = ((int64_t)v4 - (int64_t)1);
if (__builtin_expect((uint64_t)t2806 >= (uint64_t)v3->len, 0)) tn_panic(1, 184549815, t2806, v3->len);
int32_t t2807 = (uint8_t)v3->d[t2806];
t2805 = (t2807 != 92);
}
uint8_t t2808 = t2805;
if (t2808) {
int64_t t2809 = ((int64_t)v4 - (int64_t)1);
if (__builtin_expect((uint64_t)t2809 >= (uint64_t)v3->len, 0)) tn_panic(1, 184549815, t2809, v3->len);
int32_t t2810 = (uint8_t)v3->d[t2809];
t2808 = (t2810 != 47);
}
if (!t2808) break;
v4 = (v4 - 1);
}


int32_t t2812 = (v4 - 1);
int32_t t2813 = 0 > t2812 ? 0 : t2812;
tn_str * t2814 = tn_slice(v3, 0, (int64_t)t2813, 184549816);
static const struct { int32_t len; char d[9]; } s2815 = { 8, { 92,99,111,110,116,101,110,116,0 } };
tn_str * t2816 = tn_concat(t2814, ((tn_str *)&s2815));
v5 = t2816;
tn_arr * t2817 = f_wide(v5);
v6 = t2817;
static const struct { int32_t len; char d[19]; } s2818 = { 18, { 71,101,116,70,105,108,101,65,116,116,114,105,98,117,116,101,115,87,0 } };
int64_t t2819 = f_symbol(v1, ((tn_str *)&s2818));
int64_t t2820 = f_at_shorts(v6);
int64_t t2821 = f_call(t2819, t2820, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t2822 = f_small(t2821);
v7 = (t2822 != (-1));
tn_str * t2823;
uint8_t t2824 = v7;
switch (t2824) {
case INT64_C(1):
{
t2823 = v5;
break;
}
default: {
static const struct { int32_t len; char d[8]; } s2825 = { 7, { 99,111,110,116,101,110,116,0 } };
t2823 = ((tn_str *)&s2825);
break;
}
}
((void (*)(void *, tn_str *))*(void **)v0)(v0, t2823);
}
static inline int64_t f__x(tn_arr * v0, tn_str * v1, int64_t v2, int64_t v3, int64_t v4) {
int64_t t2826 = (int64_t)0;
if (__builtin_expect((uint64_t)t2826 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326635, t2826, v0->len);
int64_t t2827 = ((int64_t *)v0->p)[t2826];
int64_t t2828 = f_symbol(t2827, v1);
int64_t t2829 = f_call(t2828, v2, v3, v4, INT64_C(0), INT64_C(0));
return t2829;
}
static inline int64_t f__x_many(tn_arr * v0, tn_str * v1, tn_arr * v2) {
int64_t t2830 = (int64_t)0;
if (__builtin_expect((uint64_t)t2830 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326637, t2830, v0->len);
int64_t t2831 = ((int64_t *)v0->p)[t2830];
int64_t t2832 = f_symbol(t2831, v1);
int64_t t2833 = f_call_many(t2832, v2);
return t2833;
}
static inline int64_t f__atom(tn_arr * v0, tn_str * v1) {
tn_arr * v2;
tn_arr * t2834 = f_text_native(v1);
v2 = t2834;
static const struct { int32_t len; char d[12]; } s2835 = { 11, { 88,73,110,116,101,114,110,65,116,111,109,0 } };
int64_t t2836 = (int64_t)1;
if (__builtin_expect((uint64_t)t2836 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326641, t2836, v0->len);
int64_t t2837 = ((int64_t *)v0->p)[t2836];
int64_t t2838 = f_at_bytes(v2);
int64_t t2839 = f__x(v0, ((tn_str *)&s2835), t2837, t2838, INT64_C(0));
return t2839;
}
static inline int64_t f__bit(uint8_t v0, int64_t v1) {
int64_t t2840;
uint8_t t2841 = v0;
switch (t2841) {
case INT64_C(1):
{
t2840 = v1;
break;
}
default: {
t2840 = INT64_C(0);
break;
}
}
return t2840;
}
static inline int32_t f__modifiers_window_x11(int64_t v0) {
int64_t t2842 = f__bit(((v0 & INT64_C(1)) != INT64_C(0)), INT64_C(1));
int64_t t2843 = f__bit(((v0 & INT64_C(4)) != INT64_C(0)), INT64_C(2));
int64_t t2844 = f__bit(((v0 & INT64_C(8)) != INT64_C(0)), INT64_C(4));
int64_t t2845 = f__bit(((v0 & INT64_C(64)) != INT64_C(0)), INT64_C(8));
int64_t t2846 = (((t2842 | t2843) | t2844) | t2845);
if (__builtin_expect((int32_t)t2846 != t2846, 0)) tn_panic(17, 201326647, t2846, 4);
return ((int32_t)t2846);
}
static void f__state(tn_arr * v0, uint8_t v1, tn_str * v2, tn_str * v3) {
tn_arr * v4;
char *mark = tn_mark();
tn_arr * t2847 = tn_arr_fill(24, &(int64_t){ INT64_C(0) }, 8, 201326652);
v4 = t2847;
int64_t t2848 = (int64_t)0;
if (__builtin_expect((uint64_t)t2848 >= (uint64_t)v4->len, 0)) tn_panic(1, 201326653, t2848, v4->len);
((int64_t *)v4->p)[t2848] = INT64_C(33);
int64_t t2849 = (int64_t)4;
int64_t t2850 = (int64_t)2;
if (__builtin_expect((uint64_t)t2850 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326654, t2850, v0->len);
int64_t t2851 = ((int64_t *)v0->p)[t2850];
if (__builtin_expect((uint64_t)t2849 >= (uint64_t)v4->len, 0)) tn_panic(1, 201326654, t2849, v4->len);
((int64_t *)v4->p)[t2849] = t2851;
int64_t t2852 = (int64_t)5;
static const struct { int32_t len; char d[14]; } s2853 = { 13, { 95,78,69,84,95,87,77,95,83,84,65,84,69,0 } };
int64_t t2854 = f__atom(v0, ((tn_str *)&s2853));
if (__builtin_expect((uint64_t)t2852 >= (uint64_t)v4->len, 0)) tn_panic(1, 201326655, t2852, v4->len);
((int64_t *)v4->p)[t2852] = t2854;
int64_t t2855 = (int64_t)6;
if (__builtin_expect((uint64_t)t2855 >= (uint64_t)v4->len, 0)) tn_panic(1, 201326656, t2855, v4->len);
((int64_t *)v4->p)[t2855] = INT64_C(32);
int64_t t2856 = (int64_t)7;
int64_t t2857;
uint8_t t2858 = v1;
switch (t2858) {
case INT64_C(1):
{
t2857 = INT64_C(1);
break;
}
default: {
t2857 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t2856 >= (uint64_t)v4->len, 0)) tn_panic(1, 201326657, t2856, v4->len);
((int64_t *)v4->p)[t2856] = t2857;
int64_t t2859 = (int64_t)8;
int64_t t2860 = f__atom(v0, v2);
if (__builtin_expect((uint64_t)t2859 >= (uint64_t)v4->len, 0)) tn_panic(1, 201326658, t2859, v4->len);
((int64_t *)v4->p)[t2859] = t2860;
int64_t t2861 = (int64_t)9;
int64_t t2862;
static const struct { int32_t len; char d[1]; } s2863 = { 0, { 0 } };
uint8_t t2864 = ((uint8_t)tn_streq(v3, ((tn_str *)&s2863)));
switch (t2864) {
case INT64_C(1):
{
t2862 = INT64_C(1);
break;
}
default: {
int64_t t2865 = f__atom(v0, v3);
t2862 = t2865;
break;
}
}
if (__builtin_expect((uint64_t)t2861 >= (uint64_t)v4->len, 0)) tn_panic(1, 201326659, t2861, v4->len);
((int64_t *)v4->p)[t2861] = t2862;
int64_t t2866 = (int64_t)10;
int64_t t2867;
static const struct { int32_t len; char d[1]; } s2868 = { 0, { 0 } };
uint8_t t2869 = ((uint8_t)tn_streq(v3, ((tn_str *)&s2868)));
switch (t2869) {
case INT64_C(1):
{
t2867 = INT64_C(0);
break;
}
default: {
t2867 = INT64_C(1);
break;
}
}
if (__builtin_expect((uint64_t)t2866 >= (uint64_t)v4->len, 0)) tn_panic(1, 201326660, t2866, v4->len);
((int64_t *)v4->p)[t2866] = t2867;
static const struct { int32_t len; char d[11]; } s2870 = { 10, { 88,83,101,110,100,69,118,101,110,116,0 } };
int64_t t2871 = (int64_t)1;
if (__builtin_expect((uint64_t)t2871 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326661, t2871, v0->len);
int64_t t2872 = ((int64_t *)v0->p)[t2871];
static const struct { int32_t len; char d[19]; } s2873 = { 18, { 88,68,101,102,97,117,108,116,82,111,111,116,87,105,110,100,111,119,0 } };
int64_t t2874 = (int64_t)1;
if (__builtin_expect((uint64_t)t2874 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326661, t2874, v0->len);
int64_t t2875 = ((int64_t *)v0->p)[t2874];
int64_t t2876 = f__x(v0, ((tn_str *)&s2873), t2875, INT64_C(0), INT64_C(0));
int64_t t2877 = f_at_longs(v4);
tn_arr * t2878 = tn_arr_new(5, 8, 201326661);
((int64_t *)t2878->p)[0] = t2872;
((int64_t *)t2878->p)[1] = t2876;
((int64_t *)t2878->p)[2] = INT64_C(0);
((int64_t *)t2878->p)[3] = INT64_C(1572864);
((int64_t *)t2878->p)[4] = t2877;
int64_t t2879 = f__x_many(v0, ((tn_str *)&s2870), t2878);
static const struct { int32_t len; char d[7]; } s2880 = { 6, { 88,70,108,117,115,104,0 } };
int64_t t2881 = (int64_t)1;
if (__builtin_expect((uint64_t)t2881 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326662, t2881, v0->len);
int64_t t2882 = ((int64_t *)v0->p)[t2881];
int64_t t2883 = f__x(v0, ((tn_str *)&s2880), t2882, INT64_C(0), INT64_C(0));
tn_release(mark);
}
static void f_fullscreen_window_x11(tn_arr * v0, uint8_t v1) {
int64_t t2884 = (int64_t)2;
if (__builtin_expect((uint64_t)t2884 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326666, t2884, v0->len);
int64_t t2885 = ((int64_t *)v0->p)[t2884];
if ((t2885 != INT64_C(0))) {
static const struct { int32_t len; char d[25]; } s2886 = { 24, { 95,78,69,84,95,87,77,95,83,84,65,84,69,95,70,85,76,76,83,67,82,69,69,78,0 } };
static const struct { int32_t len; char d[1]; } s2887 = { 0, { 0 } };
f__state(v0, v1, ((tn_str *)&s2886), ((tn_str *)&s2887));
}
}
static void f_title_window_x11(tn_arr * v0, tn_str * v1) {
tn_arr * v2;
char *mark = tn_mark();
int64_t t2888 = (int64_t)2;
if (__builtin_expect((uint64_t)t2888 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326670, t2888, v0->len);
int64_t t2889 = ((int64_t *)v0->p)[t2888];
if ((t2889 == INT64_C(0))) {
{ tn_release(mark); return; }
}
tn_arr * t2890 = f_text_native(v1);
v2 = t2890;
static const struct { int32_t len; char d[11]; } s2891 = { 10, { 88,83,116,111,114,101,78,97,109,101,0 } };
int64_t t2892 = (int64_t)1;
if (__builtin_expect((uint64_t)t2892 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326672, t2892, v0->len);
int64_t t2893 = ((int64_t *)v0->p)[t2892];
int64_t t2894 = (int64_t)2;
if (__builtin_expect((uint64_t)t2894 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326672, t2894, v0->len);
int64_t t2895 = ((int64_t *)v0->p)[t2894];
int64_t t2896 = f_at_bytes(v2);
int64_t t2897 = f__x(v0, ((tn_str *)&s2891), t2893, t2895, t2896);
tn_release(mark);
}
static void f__sizes(tn_arr * v0, tn_arr * v1) {
tn_arr * v2;
uint8_t v3;
int32_t v4;
char *mark = tn_mark();
tn_arr * t2898 = tn_arr_fill(20, &(int32_t){ 0 }, 4, 201326677);
v2 = t2898;
int64_t t2899 = (int64_t)4;
if (__builtin_expect((uint64_t)t2899 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326678, t2899, v1->len);
int32_t t2900 = ((int32_t *)v1->p)[t2899];
v3 = (t2900 == 0);
if (v3) {
int64_t t2901 = (int64_t)0;
if (__builtin_expect((uint64_t)t2901 >= (uint64_t)v2->len, 0)) tn_panic(1, 201326680, t2901, v2->len);
((int32_t *)v2->p)[t2901] = 48;
int64_t t2902 = (int64_t)6;
int64_t t2903 = (int64_t)0;
if (__builtin_expect((uint64_t)t2903 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326681, t2903, v1->len);
int32_t t2904 = ((int32_t *)v1->p)[t2903];
if (__builtin_expect((uint64_t)t2902 >= (uint64_t)v2->len, 0)) tn_panic(1, 201326681, t2902, v2->len);
((int32_t *)v2->p)[t2902] = t2904;
int64_t t2905 = (int64_t)7;
int64_t t2906 = (int64_t)1;
if (__builtin_expect((uint64_t)t2906 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326682, t2906, v1->len);
int32_t t2907 = ((int32_t *)v1->p)[t2906];
if (__builtin_expect((uint64_t)t2905 >= (uint64_t)v2->len, 0)) tn_panic(1, 201326682, t2905, v2->len);
((int32_t *)v2->p)[t2905] = t2907;
int64_t t2908 = (int64_t)8;
int64_t t2909 = (int64_t)0;
if (__builtin_expect((uint64_t)t2909 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326683, t2909, v1->len);
int32_t t2910 = ((int32_t *)v1->p)[t2909];
if (__builtin_expect((uint64_t)t2908 >= (uint64_t)v2->len, 0)) tn_panic(1, 201326683, t2908, v2->len);
((int32_t *)v2->p)[t2908] = t2910;
int64_t t2911 = (int64_t)9;
int64_t t2912 = (int64_t)1;
if (__builtin_expect((uint64_t)t2912 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326684, t2912, v1->len);
int32_t t2913 = ((int32_t *)v1->p)[t2912];
if (__builtin_expect((uint64_t)t2911 >= (uint64_t)v2->len, 0)) tn_panic(1, 201326684, t2911, v2->len);
((int32_t *)v2->p)[t2911] = t2913;
} else {
int64_t t2914 = (int64_t)2;
if (__builtin_expect((uint64_t)t2914 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326685, t2914, v1->len);
int32_t t2915 = ((int32_t *)v1->p)[t2914];
uint8_t t2916 = (t2915 > 0);
if (!t2916) {
int64_t t2917 = (int64_t)3;
if (__builtin_expect((uint64_t)t2917 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326685, t2917, v1->len);
int32_t t2918 = ((int32_t *)v1->p)[t2917];
t2916 = (t2918 > 0);
}
if (t2916) {
int64_t t2919 = (int64_t)0;
if (__builtin_expect((uint64_t)t2919 >= (uint64_t)v2->len, 0)) tn_panic(1, 201326686, t2919, v2->len);
((int32_t *)v2->p)[t2919] = 16;
int64_t t2920 = (int64_t)6;
int64_t t2921 = (int64_t)2;
if (__builtin_expect((uint64_t)t2921 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326687, t2921, v1->len);
int32_t t2922 = ((int32_t *)v1->p)[t2921];
int32_t t2923 = t2922 > 1 ? t2922 : 1;
if (__builtin_expect((uint64_t)t2920 >= (uint64_t)v2->len, 0)) tn_panic(1, 201326687, t2920, v2->len);
((int32_t *)v2->p)[t2920] = t2923;
int64_t t2924 = (int64_t)7;
int64_t t2925 = (int64_t)3;
if (__builtin_expect((uint64_t)t2925 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326688, t2925, v1->len);
int32_t t2926 = ((int32_t *)v1->p)[t2925];
int32_t t2927 = t2926 > 1 ? t2926 : 1;
if (__builtin_expect((uint64_t)t2924 >= (uint64_t)v2->len, 0)) tn_panic(1, 201326688, t2924, v2->len);
((int32_t *)v2->p)[t2924] = t2927;
}
}
int64_t t2928 = (int64_t)5;
if (__builtin_expect((uint64_t)t2928 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326690, t2928, v1->len);
int32_t t2929 = ((int32_t *)v1->p)[t2928];
uint8_t t2930 = (t2929 != 0);
if (t2930) {
t2930 = (!v3);
}
if (t2930) {
int64_t t2931 = (int64_t)0;
int64_t t2932 = (int64_t)0;
if (__builtin_expect((uint64_t)t2932 >= (uint64_t)v2->len, 0)) tn_panic(1, 201326691, t2932, v2->len);
int32_t t2933 = ((int32_t *)v2->p)[t2932];
if (__builtin_expect((uint64_t)t2931 >= (uint64_t)v2->len, 0)) tn_panic(1, 201326691, t2931, v2->len);
((int32_t *)v2->p)[t2931] = (t2933 | 128);
int64_t l2934 = v2->len; void *d2934 = v2->p;
int64_t l2935 = v1->len; void *d2935 = v1->p;
{
for (v4 = 0; v4 < 2; v4++) { 
int64_t t2937 = ((int64_t)12 + ((int64_t)v4 * (int64_t)2));
int64_t t2938 = (int64_t)0;
if (__builtin_expect((uint64_t)t2938 >= (uint64_t)l2935, 0)) tn_panic(1, 201326693, t2938, l2935);
int32_t t2939 = ((int32_t *)d2935)[t2938];
if (__builtin_expect((uint64_t)t2937 >= (uint64_t)l2934, 0)) tn_panic(1, 201326693, t2937, l2934);
((int32_t *)d2934)[t2937] = t2939;
int64_t t2940 = ((int64_t)13 + ((int64_t)v4 * (int64_t)2));
int64_t t2941 = (int64_t)1;
if (__builtin_expect((uint64_t)t2941 >= (uint64_t)l2935, 0)) tn_panic(1, 201326694, t2941, l2935);
int32_t t2942 = ((int32_t *)d2935)[t2941];
if (__builtin_expect((uint64_t)t2940 >= (uint64_t)l2934, 0)) tn_panic(1, 201326694, t2940, l2934);
((int32_t *)d2934)[t2940] = t2942;
}

}

}
int64_t t2943 = (int64_t)0;
if (__builtin_expect((uint64_t)t2943 >= (uint64_t)v2->len, 0)) tn_panic(1, 201326697, t2943, v2->len);
int32_t t2944 = ((int32_t *)v2->p)[t2943];
if ((t2944 != 0)) {
static const struct { int32_t len; char d[18]; } s2945 = { 17, { 88,83,101,116,87,77,78,111,114,109,97,108,72,105,110,116,115,0 } };
int64_t t2946 = (int64_t)1;
if (__builtin_expect((uint64_t)t2946 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326697, t2946, v0->len);
int64_t t2947 = ((int64_t *)v0->p)[t2946];
int64_t t2948 = (int64_t)2;
if (__builtin_expect((uint64_t)t2948 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326697, t2948, v0->len);
int64_t t2949 = ((int64_t *)v0->p)[t2948];
int64_t t2950 = f_at_ints(v2);
int64_t t2951 = f__x(v0, ((tn_str *)&s2945), t2947, t2949, t2950);
}
tn_release(mark);
}
static inline uint8_t f_open_window_x11(tn_arr * v0, tn_arr * v1, tn_str * v2) {
int64_t v3;
tn_arr * v4;
int64_t v5;
tn_arr * v6;
int32_t v7;
tn_arr * v8;
tn_arr * v9;
int64_t v10;
tn_arr * v11;
tn_arr * v12;
char *mark = tn_mark();
int64_t t2952 = (int64_t)0;
static const struct { int32_t len; char d[12]; } s2953 = { 11, { 108,105,98,88,49,49,46,115,111,46,54,0 } };
static const struct { int32_t len; char d[10]; } s2954 = { 9, { 108,105,98,88,49,49,46,115,111,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t2955 = tn_arr_new(2, 8, 201326702);
#else
tn_arr * t2955 = tn_arr_new(2, 4, 201326702);
#endif
((tn_str * *)t2955->p)[0] = ((tn_str *)&s2953);
((tn_str * *)t2955->p)[1] = ((tn_str *)&s2954);
int64_t t2956 = f_library(t2955);
if (__builtin_expect((uint64_t)t2952 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326702, t2952, v0->len);
((int64_t *)v0->p)[t2952] = t2956;
int64_t t2957 = (int64_t)0;
if (__builtin_expect((uint64_t)t2957 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326703, t2957, v0->len);
int64_t t2958 = ((int64_t *)v0->p)[t2957];
if ((t2958 == INT64_C(0))) {
uint8_t t2959 = 0;
tn_release(mark); return t2959;
}
int64_t t2960 = (int64_t)1;
static const struct { int32_t len; char d[13]; } s2961 = { 12, { 88,79,112,101,110,68,105,115,112,108,97,121,0 } };
int64_t t2962 = f__x(v0, ((tn_str *)&s2961), INT64_C(0), INT64_C(0), INT64_C(0));
if (__builtin_expect((uint64_t)t2960 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326704, t2960, v0->len);
((int64_t *)v0->p)[t2960] = t2962;
int64_t t2963 = (int64_t)1;
if (__builtin_expect((uint64_t)t2963 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326705, t2963, v0->len);
int64_t t2964 = ((int64_t *)v0->p)[t2963];
if ((t2964 == INT64_C(0))) {
uint8_t t2965 = 0;
tn_release(mark); return t2965;
}
int64_t t2966 = (int64_t)10;
int64_t t2967 = (int64_t)0;
if (__builtin_expect((uint64_t)t2967 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326706, t2967, v0->len);
int64_t t2968 = ((int64_t *)v0->p)[t2967];
static const struct { int32_t len; char d[9]; } s2969 = { 8, { 88,80,101,110,100,105,110,103,0 } };
int64_t t2970 = f_symbol(t2968, ((tn_str *)&s2969));
if (__builtin_expect((uint64_t)t2966 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326706, t2966, v0->len);
((int64_t *)v0->p)[t2966] = t2970;
int64_t t2971 = (int64_t)11;
int64_t t2972 = (int64_t)0;
if (__builtin_expect((uint64_t)t2972 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326707, t2972, v0->len);
int64_t t2973 = ((int64_t *)v0->p)[t2972];
static const struct { int32_t len; char d[11]; } s2974 = { 10, { 88,78,101,120,116,69,118,101,110,116,0 } };
int64_t t2975 = f_symbol(t2973, ((tn_str *)&s2974));
if (__builtin_expect((uint64_t)t2971 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326707, t2971, v0->len);
((int64_t *)v0->p)[t2971] = t2975;
int64_t t2976 = (int64_t)12;
int64_t t2977 = (int64_t)0;
if (__builtin_expect((uint64_t)t2977 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326708, t2977, v0->len);
int64_t t2978 = ((int64_t *)v0->p)[t2977];
static const struct { int32_t len; char d[13]; } s2979 = { 12, { 88,70,105,108,116,101,114,69,118,101,110,116,0 } };
int64_t t2980 = f_symbol(t2978, ((tn_str *)&s2979));
if (__builtin_expect((uint64_t)t2976 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326708, t2976, v0->len);
((int64_t *)v0->p)[t2976] = t2980;
int64_t t2981 = (int64_t)6;
int64_t t2982 = (int64_t)0;
if (__builtin_expect((uint64_t)t2982 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326709, t2982, v1->len);
int32_t t2983 = ((int32_t *)v1->p)[t2982];
if (__builtin_expect((uint64_t)t2981 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326709, t2981, v0->len);
((int64_t *)v0->p)[t2981] = ((int64_t)t2983);
int64_t t2984 = (int64_t)7;
int64_t t2985 = (int64_t)1;
if (__builtin_expect((uint64_t)t2985 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326710, t2985, v1->len);
int32_t t2986 = ((int32_t *)v1->p)[t2985];
if (__builtin_expect((uint64_t)t2984 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326710, t2984, v0->len);
((int64_t *)v0->p)[t2984] = ((int64_t)t2986);
int64_t t2987 = (int64_t)8;
int64_t t2988 = (int64_t)8;
if (__builtin_expect((uint64_t)t2988 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326711, t2988, v1->len);
int32_t t2989 = ((int32_t *)v1->p)[t2988];
if (__builtin_expect((uint64_t)t2987 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326711, t2987, v0->len);
((int64_t *)v0->p)[t2987] = ((int64_t)t2989);
int64_t t2990 = (int64_t)1;
if (__builtin_expect((uint64_t)t2990 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326712, t2990, v0->len);
int64_t t2991 = ((int64_t *)v0->p)[t2990];
v3 = t2991;
tn_arr * t2992 = tn_arr_fill(14, &(int64_t){ INT64_C(0) }, 8, 201326713);
v4 = t2992;
int64_t t2993 = (int64_t)9;
if (__builtin_expect((uint64_t)t2993 >= (uint64_t)v4->len, 0)) tn_panic(1, 201326714, t2993, v4->len);
((int64_t *)v4->p)[t2993] = INT64_C(2261071);
static const struct { int32_t len; char d[19]; } s2994 = { 18, { 88,68,101,102,97,117,108,116,82,111,111,116,87,105,110,100,111,119,0 } };
int64_t t2995 = f__x(v0, ((tn_str *)&s2994), v3, INT64_C(0), INT64_C(0));
v5 = t2995;
int64_t t2996 = (int64_t)2;
static const struct { int32_t len; char d[14]; } s2997 = { 13, { 88,67,114,101,97,116,101,87,105,110,100,111,119,0 } };
int64_t t2998 = (int64_t)6;
if (__builtin_expect((uint64_t)t2998 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326716, t2998, v0->len);
int64_t t2999 = ((int64_t *)v0->p)[t2998];
int64_t t3000 = (int64_t)7;
if (__builtin_expect((uint64_t)t3000 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326716, t3000, v0->len);
int64_t t3001 = ((int64_t *)v0->p)[t3000];
int64_t t3002 = f_at_longs(v4);
tn_arr * t3003 = tn_arr_new(12, 8, 201326716);
((int64_t *)t3003->p)[0] = v3;
((int64_t *)t3003->p)[1] = v5;
((int64_t *)t3003->p)[2] = INT64_C(0);
((int64_t *)t3003->p)[3] = INT64_C(0);
((int64_t *)t3003->p)[4] = t2999;
((int64_t *)t3003->p)[5] = t3001;
((int64_t *)t3003->p)[6] = INT64_C(0);
((int64_t *)t3003->p)[7] = INT64_C(0);
((int64_t *)t3003->p)[8] = INT64_C(1);
((int64_t *)t3003->p)[9] = INT64_C(0);
((int64_t *)t3003->p)[10] = INT64_C(2048);
((int64_t *)t3003->p)[11] = t3002;
int64_t t3004 = f__x_many(v0, ((tn_str *)&s2997), t3003);
if (__builtin_expect((uint64_t)t2996 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326716, t2996, v0->len);
((int64_t *)v0->p)[t2996] = t3004;
f_title_window_x11(v0, v2);
int64_t t3005 = (int64_t)3;
static const struct { int32_t len; char d[17]; } s3006 = { 16, { 87,77,95,68,69,76,69,84,69,95,87,73,78,68,79,87,0 } };
int64_t t3007 = f__atom(v0, ((tn_str *)&s3006));
if (__builtin_expect((uint64_t)t3005 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326718, t3005, v0->len);
((int64_t *)v0->p)[t3005] = t3007;
int64_t t3008 = (int64_t)3;
if (__builtin_expect((uint64_t)t3008 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326719, t3008, v0->len);
int64_t t3009 = ((int64_t *)v0->p)[t3008];
tn_arr * t3010 = tn_arr_new(1, 8, 201326719);
((int64_t *)t3010->p)[0] = t3009;
v6 = t3010;
static const struct { int32_t len; char d[16]; } s3011 = { 15, { 88,83,101,116,87,77,80,114,111,116,111,99,111,108,115,0 } };
int64_t t3012 = (int64_t)2;
if (__builtin_expect((uint64_t)t3012 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326720, t3012, v0->len);
int64_t t3013 = ((int64_t *)v0->p)[t3012];
int64_t t3014 = f_at_longs(v6);
tn_arr * t3015 = tn_arr_new(4, 8, 201326720);
((int64_t *)t3015->p)[0] = v3;
((int64_t *)t3015->p)[1] = t3013;
((int64_t *)t3015->p)[2] = t3014;
((int64_t *)t3015->p)[3] = INT64_C(1);
int64_t t3016 = f__x_many(v0, ((tn_str *)&s3011), t3015);
f__sizes(v0, v1);
int64_t t3017 = (int64_t)7;
if (__builtin_expect((uint64_t)t3017 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326724, t3017, v1->len);
int32_t t3018 = ((int32_t *)v1->p)[t3017];
v7 = t3018;
if ((v7 != 0)) {
tn_arr * t3019 = tn_arr_new(1, 8, 201326726);
((int64_t *)t3019->p)[0] = INT64_C(0);
v8 = t3019;
static const struct { int32_t len; char d[16]; } s3020 = { 15, { 88,67,104,97,110,103,101,80,114,111,112,101,114,116,121,0 } };
int64_t t3021 = (int64_t)2;
if (__builtin_expect((uint64_t)t3021 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326727, t3021, v0->len);
int64_t t3022 = ((int64_t *)v0->p)[t3021];
static const struct { int32_t len; char d[18]; } s3023 = { 17, { 95,78,69,84,95,87,77,95,85,83,69,82,95,84,73,77,69,0 } };
int64_t t3024 = f__atom(v0, ((tn_str *)&s3023));
int64_t t3025 = f_at_longs(v8);
tn_arr * t3026 = tn_arr_new(8, 8, 201326727);
((int64_t *)t3026->p)[0] = v3;
((int64_t *)t3026->p)[1] = t3022;
((int64_t *)t3026->p)[2] = t3024;
((int64_t *)t3026->p)[3] = INT64_C(6);
((int64_t *)t3026->p)[4] = INT64_C(32);
((int64_t *)t3026->p)[5] = INT64_C(0);
((int64_t *)t3026->p)[6] = t3025;
((int64_t *)t3026->p)[7] = INT64_C(1);
int64_t t3027 = f__x_many(v0, ((tn_str *)&s3020), t3026);
if ((v7 == 2)) {
tn_arr * t3028 = tn_arr_new(7, 8, 201326729);
((int64_t *)t3028->p)[0] = INT64_C(1);
((int64_t *)t3028->p)[1] = INT64_C(0);
((int64_t *)t3028->p)[2] = INT64_C(0);
((int64_t *)t3028->p)[3] = INT64_C(0);
((int64_t *)t3028->p)[4] = INT64_C(0);
((int64_t *)t3028->p)[5] = INT64_C(0);
((int64_t *)t3028->p)[6] = INT64_C(0);
v9 = t3028;
static const struct { int32_t len; char d[12]; } s3029 = { 11, { 88,83,101,116,87,77,72,105,110,116,115,0 } };
int64_t t3030 = (int64_t)2;
if (__builtin_expect((uint64_t)t3030 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326730, t3030, v0->len);
int64_t t3031 = ((int64_t *)v0->p)[t3030];
int64_t t3032 = f_at_longs(v9);
int64_t t3033 = f__x(v0, ((tn_str *)&s3029), v3, t3031, t3032);
}
}
static const struct { int32_t len; char d[11]; } s3034 = { 10, { 88,77,97,112,87,105,110,100,111,119,0 } };
int64_t t3035 = (int64_t)2;
if (__builtin_expect((uint64_t)t3035 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326733, t3035, v0->len);
int64_t t3036 = ((int64_t *)v0->p)[t3035];
int64_t t3037 = f__x(v0, ((tn_str *)&s3034), v3, t3036, INT64_C(0));
uint8_t t3038 = (v7 == 0);
if (t3038) {
int64_t t3039 = (int64_t)6;
if (__builtin_expect((uint64_t)t3039 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326734, t3039, v1->len);
int32_t t3040 = ((int32_t *)v1->p)[t3039];
t3038 = (t3040 == 1);
}
if (t3038) {
static const struct { int32_t len; char d[29]; } s3041 = { 28, { 95,78,69,84,95,87,77,95,83,84,65,84,69,95,77,65,88,73,77,73,90,69,68,95,86,69,82,84,0 } };
static const struct { int32_t len; char d[29]; } s3042 = { 28, { 95,78,69,84,95,87,77,95,83,84,65,84,69,95,77,65,88,73,77,73,90,69,68,95,72,79,82,90,0 } };
f__state(v0, 1, ((tn_str *)&s3041), ((tn_str *)&s3042));
}
static const struct { int32_t len; char d[8]; } s3043 = { 7, { 88,79,112,101,110,73,77,0 } };
tn_arr * t3044 = tn_arr_new(4, 8, 201326735);
((int64_t *)t3044->p)[0] = v3;
((int64_t *)t3044->p)[1] = INT64_C(0);
((int64_t *)t3044->p)[2] = INT64_C(0);
((int64_t *)t3044->p)[3] = INT64_C(0);
int64_t t3045 = f__x_many(v0, ((tn_str *)&s3043), t3044);
v10 = t3045;
if ((v10 != INT64_C(0))) {
static const struct { int32_t len; char d[11]; } s3046 = { 10, { 105,110,112,117,116,83,116,121,108,101,0 } };
tn_arr * t3047 = f_text_native(((tn_str *)&s3046));
v11 = t3047;
static const struct { int32_t len; char d[13]; } s3048 = { 12, { 99,108,105,101,110,116,87,105,110,100,111,119,0 } };
tn_arr * t3049 = f_text_native(((tn_str *)&s3048));
v12 = t3049;
int64_t t3050 = (int64_t)4;
static const struct { int32_t len; char d[10]; } s3051 = { 9, { 88,67,114,101,97,116,101,73,67,0 } };
int64_t t3052 = f_at_bytes(v11);
int64_t t3053 = f_at_bytes(v12);
int64_t t3054 = (int64_t)2;
if (__builtin_expect((uint64_t)t3054 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326739, t3054, v0->len);
int64_t t3055 = ((int64_t *)v0->p)[t3054];
tn_arr * t3056 = tn_arr_new(6, 8, 201326739);
((int64_t *)t3056->p)[0] = v10;
((int64_t *)t3056->p)[1] = t3052;
((int64_t *)t3056->p)[2] = INT64_C(1032);
((int64_t *)t3056->p)[3] = t3053;
((int64_t *)t3056->p)[4] = t3055;
((int64_t *)t3056->p)[5] = INT64_C(0);
int64_t t3057 = f__x_many(v0, ((tn_str *)&s3051), t3056);
if (__builtin_expect((uint64_t)t3050 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326739, t3050, v0->len);
((int64_t *)v0->p)[t3050] = t3057;
}
uint8_t t3058 = 1;
tn_release(mark); return t3058;
}
static void f_close_window_x11(tn_arr * v0) {
char *mark = tn_mark();
static const struct { int32_t len; char d[15]; } s3059 = { 14, { 88,68,101,115,116,114,111,121,87,105,110,100,111,119,0 } };
int64_t t3060 = (int64_t)1;
if (__builtin_expect((uint64_t)t3060 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326745, t3060, v0->len);
int64_t t3061 = ((int64_t *)v0->p)[t3060];
int64_t t3062 = (int64_t)2;
if (__builtin_expect((uint64_t)t3062 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326745, t3062, v0->len);
int64_t t3063 = ((int64_t *)v0->p)[t3062];
int64_t t3064 = f__x(v0, ((tn_str *)&s3059), t3061, t3063, INT64_C(0));
static const struct { int32_t len; char d[14]; } s3065 = { 13, { 88,67,108,111,115,101,68,105,115,112,108,97,121,0 } };
int64_t t3066 = (int64_t)1;
if (__builtin_expect((uint64_t)t3066 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326746, t3066, v0->len);
int64_t t3067 = ((int64_t *)v0->p)[t3066];
int64_t t3068 = f__x(v0, ((tn_str *)&s3065), t3067, INT64_C(0), INT64_C(0));
int64_t t3069 = (int64_t)1;
if (__builtin_expect((uint64_t)t3069 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326747, t3069, v0->len);
((int64_t *)v0->p)[t3069] = INT64_C(0);
int64_t t3070 = (int64_t)2;
if (__builtin_expect((uint64_t)t3070 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326748, t3070, v0->len);
((int64_t *)v0->p)[t3070] = INT64_C(0);
tn_release(mark);
}
static void f_events_window_x11(tn_arr * v0, void * v1, void * v2) {
tn_arr * v3;
int64_t v4;
tn_arr * t3071 = tn_arr_fill(24, &(int64_t){ INT64_C(0) }, 8, 201326753);
v3 = t3071;
int64_t t3072 = f_at_longs(v3);
v4 = t3072;
for (;;) { 
int64_t t3073 = (int64_t)10;
if (__builtin_expect((uint64_t)t3073 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326755, t3073, v0->len);
int64_t t3074 = ((int64_t *)v0->p)[t3073];
int64_t t3075 = (int64_t)1;
if (__builtin_expect((uint64_t)t3075 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326755, t3075, v0->len);
int64_t t3076 = ((int64_t *)v0->p)[t3075];
int64_t t3077 = f_call(t3074, t3076, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t3078 = f_small(t3077);
if (!(t3078 != 0)) break;
int64_t t3080 = (int64_t)11;
if (__builtin_expect((uint64_t)t3080 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326756, t3080, v0->len);
int64_t t3081 = ((int64_t *)v0->p)[t3080];
int64_t t3082 = (int64_t)1;
if (__builtin_expect((uint64_t)t3082 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326756, t3082, v0->len);
int64_t t3083 = ((int64_t *)v0->p)[t3082];
int64_t t3084 = f_call(t3081, t3083, v4, INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t3085 = (int64_t)4;
if (__builtin_expect((uint64_t)t3085 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326757, t3085, v0->len);
int64_t t3086 = ((int64_t *)v0->p)[t3085];
uint8_t t3087 = (t3086 != INT64_C(0));
if (t3087) {
int64_t t3088 = (int64_t)12;
if (__builtin_expect((uint64_t)t3088 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326757, t3088, v0->len);
int64_t t3089 = ((int64_t *)v0->p)[t3088];
int64_t t3090 = f_call(t3089, v4, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t3091 = f_small(t3090);
t3087 = (t3091 != 0);
}
if (t3087) {
continue;
}
f__one(v0, v3, v4, v1, v2);
}


}
static void f__one(tn_arr * v0, tn_arr * v1, int64_t v2, void * v3, void * v4) {
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int64_t v10;
int64_t v11;
int64_t t3092 = (int64_t)0;
if (__builtin_expect((uint64_t)t3092 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326763, t3092, v1->len);
int64_t t3093 = ((int64_t *)v1->p)[t3092];
int32_t t3094 = f_small(t3093);
v5 = t3094;
if ((v5 == 33)) {
int64_t t3095 = (int64_t)7;
if (__builtin_expect((uint64_t)t3095 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326765, t3095, v1->len);
int64_t t3096 = ((int64_t *)v1->p)[t3095];
int64_t t3097 = (int64_t)3;
if (__builtin_expect((uint64_t)t3097 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326765, t3097, v0->len);
int64_t t3098 = ((int64_t *)v0->p)[t3097];
if ((t3096 == t3098)) {
f_simple(v3, 14);
}
} else {
if ((v5 == 22)) {
int64_t t3099 = (int64_t)7;
if (__builtin_expect((uint64_t)t3099 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326767, t3099, v1->len);
int64_t t3100 = ((int64_t *)v1->p)[t3099];
int32_t t3101 = f_small(t3100);
v6 = t3101;
int64_t t3102 = (int64_t)7;
if (__builtin_expect((uint64_t)t3102 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326768, t3102, v1->len);
int64_t t3103 = ((int64_t *)v1->p)[t3102];
int32_t t3104 = f_small((t3103 >> (32 & 63)));
v7 = t3104;
int64_t t3105 = (int64_t)6;
if (__builtin_expect((uint64_t)t3105 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326769, t3105, v0->len);
int64_t t3106 = ((int64_t *)v0->p)[t3105];
uint8_t t3107 = (((int64_t)v6) == t3106);
if (t3107) {
int64_t t3108 = (int64_t)7;
if (__builtin_expect((uint64_t)t3108 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326769, t3108, v0->len);
int64_t t3109 = ((int64_t *)v0->p)[t3108];
t3107 = (((int64_t)v7) == t3109);
}
if (t3107) {
return;
}
int64_t t3110 = (int64_t)6;
if (__builtin_expect((uint64_t)t3110 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326770, t3110, v0->len);
((int64_t *)v0->p)[t3110] = ((int64_t)v6);
int64_t t3111 = (int64_t)7;
if (__builtin_expect((uint64_t)t3111 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326771, t3111, v0->len);
((int64_t *)v0->p)[t3111] = ((int64_t)v7);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v3)(v3, 11, ((float)v6), ((float)v7), (0.0f), (0.0f), INT64_C(0), 0);
} else {
if ((v5 == 9)) {
f_simple(v3, 12);
} else {
if ((v5 == 10)) {
uint8_t t3112 = f_lock_window_x11(v0, 0);
f_simple(v3, 13);
} else {
uint8_t t3113 = (v5 >= 2);
if (t3113) {
t3113 = (v5 <= 6);
}
if (t3113) {
int64_t t3114 = (int64_t)8;
if (__builtin_expect((uint64_t)t3114 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326779, t3114, v1->len);
int64_t t3115 = ((int64_t *)v1->p)[t3114];
int32_t t3116 = f_small(t3115);
v8 = t3116;
int64_t t3117 = (int64_t)8;
if (__builtin_expect((uint64_t)t3117 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326780, t3117, v1->len);
int64_t t3118 = ((int64_t *)v1->p)[t3117];
int32_t t3119 = f_small((t3118 >> (32 & 63)));
v9 = t3119;
int64_t t3120 = (int64_t)10;
if (__builtin_expect((uint64_t)t3120 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326781, t3120, v1->len);
int64_t t3121 = ((int64_t *)v1->p)[t3120];
v10 = (t3121 & INT64_C(4294967295));
if ((v5 == 6)) {
f__moved(v0, v8, v9, v10, v3);
} else {
uint8_t t3122 = (v5 == 4);
if (!t3122) {
t3122 = (v5 == 5);
}
if (t3122) {
int64_t t3123 = (int64_t)10;
if (__builtin_expect((uint64_t)t3123 >= (uint64_t)v1->len, 0)) tn_panic(1, 201326785, t3123, v1->len);
int64_t t3124 = ((int64_t *)v1->p)[t3123];
int32_t t3125 = f_small((t3124 >> (32 & 63)));
f__pressed(v0, (v5 == 4), t3125, ((float)v8), ((float)v9), v10, v3);
} else {
static const struct { int32_t len; char d[14]; } s3126 = { 13, { 88,76,111,111,107,117,112,75,101,121,115,121,109,0 } };
int64_t t3127 = f__x(v0, ((tn_str *)&s3126), v2, INT64_C(0), INT64_C(0));
v11 = t3127;
int32_t t3128;
uint8_t t3129 = (v5 == 2);
switch (t3129) {
case INT64_C(1):
{
t3128 = 4;
break;
}
default: {
t3128 = 5;
break;
}
}
int32_t t3130 = f__modifiers_window_x11(v10);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v3)(v3, t3128, (0.0f), (0.0f), (0.0f), (0.0f), v11, t3130);
if ((v5 == 2)) {
f__typed(v0, v2, v4);
}
}
}
}
}
}
}
}
}
static void f__moved(tn_arr * v0, int32_t v1, int32_t v2, int64_t v3, void * v4) {
int32_t v5;
int32_t v6;
int64_t t3131 = (int64_t)8;
if (__builtin_expect((uint64_t)t3131 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326795, t3131, v0->len);
int64_t t3132 = ((int64_t *)v0->p)[t3131];
if ((t3132 != INT64_C(0))) {
if (((v3 & INT64_C(256)) != INT64_C(0))) {
f__finger(v0, 8, ((float)v1), ((float)v2), 0, v4);
}
return;
}
int64_t t3133 = (int64_t)5;
if (__builtin_expect((uint64_t)t3133 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326799, t3133, v0->len);
int64_t t3134 = ((int64_t *)v0->p)[t3133];
if ((t3134 == INT64_C(0))) {
int32_t t3135 = f__modifiers_window_x11(v3);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v4)(v4, 2, ((float)v1), ((float)v2), (0.0f), (0.0f), INT64_C(0), t3135);
return;
}
int64_t t3136 = (int64_t)6;
if (__builtin_expect((uint64_t)t3136 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326803, t3136, v0->len);
int64_t t3137 = ((int64_t *)v0->p)[t3136];
if (__builtin_expect((int32_t)t3137 != t3137, 0)) tn_panic(17, 201326803, t3137, 4);
int32_t t3138 = ((int32_t)t3137);
v5 = (t3138 / 2);
int64_t t3139 = (int64_t)7;
if (__builtin_expect((uint64_t)t3139 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326804, t3139, v0->len);
int64_t t3140 = ((int64_t *)v0->p)[t3139];
if (__builtin_expect((int32_t)t3140 != t3140, 0)) tn_panic(17, 201326804, t3140, 4);
int32_t t3141 = ((int32_t)t3140);
v6 = (t3141 / 2);
uint8_t t3142 = (v1 == v5);
if (t3142) {
t3142 = (v2 == v6);
}
if (t3142) {
return;
}
f__to_the_middle(v0);
int32_t t3143; if (__builtin_expect(__builtin_sub_overflow(v1, v5, &t3143), 0)) tn_panic(217, 201326807, 0, 0);
int32_t t3144; if (__builtin_expect(__builtin_sub_overflow(v2, v6, &t3144), 0)) tn_panic(217, 201326807, 0, 0);
int32_t t3145 = f__modifiers_window_x11(v3);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v4)(v4, 2, ((float)v1), ((float)v2), ((float)t3143), ((float)t3144), INT64_C(0), t3145);
}
static void f__to_the_middle(tn_arr * v0) {
char *mark = tn_mark();
static const struct { int32_t len; char d[13]; } s3146 = { 12, { 88,87,97,114,112,80,111,105,110,116,101,114,0 } };
int64_t t3147 = (int64_t)1;
if (__builtin_expect((uint64_t)t3147 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326811, t3147, v0->len);
int64_t t3148 = ((int64_t *)v0->p)[t3147];
int64_t t3149 = (int64_t)2;
if (__builtin_expect((uint64_t)t3149 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326811, t3149, v0->len);
int64_t t3150 = ((int64_t *)v0->p)[t3149];
int64_t t3151 = (int64_t)6;
if (__builtin_expect((uint64_t)t3151 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326811, t3151, v0->len);
int64_t t3152 = ((int64_t *)v0->p)[t3151];
int64_t t3153 = INT64_C(2);
int64_t t3154 = (int64_t)7;
if (__builtin_expect((uint64_t)t3154 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326811, t3154, v0->len);
int64_t t3155 = ((int64_t *)v0->p)[t3154];
int64_t t3156 = INT64_C(2);
tn_arr * t3157 = tn_arr_new(9, 8, 201326811);
((int64_t *)t3157->p)[0] = t3148;
((int64_t *)t3157->p)[1] = INT64_C(0);
((int64_t *)t3157->p)[2] = t3150;
((int64_t *)t3157->p)[3] = INT64_C(0);
((int64_t *)t3157->p)[4] = INT64_C(0);
((int64_t *)t3157->p)[5] = INT64_C(0);
((int64_t *)t3157->p)[6] = INT64_C(0);
((int64_t *)t3157->p)[7] = (t3152 / t3153);
((int64_t *)t3157->p)[8] = (t3155 / t3156);
int64_t t3158 = f__x_many(v0, ((tn_str *)&s3146), t3157);
tn_release(mark);
}
static void f__pressed(tn_arr * v0, uint8_t v1, int32_t v2, float v3, float v4, int64_t v5, void * v6) {
float v7;
float v8;
uint8_t t3159 = (v2 >= 4);
if (t3159) {
t3159 = (v2 <= 7);
}
if (t3159) {
if ((!v1)) {
return;
}
float t3160;
uint8_t t3161 = (v2 == 6);
switch (t3161) {
case INT64_C(1):
{
t3160 = (1.0f);
break;
}
default: {
float t3162;
uint8_t t3163 = (v2 == 7);
switch (t3163) {
case INT64_C(1):
{
t3162 = (-1.0f);
break;
}
default: {
t3162 = (0.0f);
break;
}
}
t3160 = t3162;
break;
}
}
v7 = t3160;
float t3164;
uint8_t t3165 = (v2 == 4);
switch (t3165) {
case INT64_C(1):
{
t3164 = (1.0f);
break;
}
default: {
float t3166;
uint8_t t3167 = (v2 == 5);
switch (t3167) {
case INT64_C(1):
{
t3166 = (-1.0f);
break;
}
default: {
t3166 = (0.0f);
break;
}
}
t3164 = t3166;
break;
}
}
v8 = t3164;
int32_t t3168 = f__modifiers_window_x11(v5);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v6)(v6, 3, v3, v4, v7, v8, INT64_C(0), t3168);
} else {
int64_t t3169 = (int64_t)8;
if (__builtin_expect((uint64_t)t3169 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326820, t3169, v0->len);
int64_t t3170 = ((int64_t *)v0->p)[t3169];
uint8_t t3171 = (t3170 != INT64_C(0));
if (t3171) {
t3171 = (v2 == 1);
}
if (t3171) {
if (v1) {
int64_t t3172 = (int64_t)9;
int64_t t3173;
uint8_t t3174 = ((v5 & INT64_C(4)) != INT64_C(0));
switch (t3174) {
case INT64_C(1):
{
t3173 = INT64_C(1);
break;
}
default: {
t3173 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t3172 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326821, t3172, v0->len);
((int64_t *)v0->p)[t3172] = t3173;
}
int32_t t3175;
uint8_t t3176 = v1;
switch (t3176) {
case INT64_C(1):
{
t3175 = 7;
break;
}
default: {
t3175 = 9;
break;
}
}
int32_t t3177 = f__modifiers_window_x11(v5);
f__finger(v0, t3175, v3, v4, t3177, v6);
if ((!v1)) {
int64_t t3178 = (int64_t)9;
if (__builtin_expect((uint64_t)t3178 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326823, t3178, v0->len);
((int64_t *)v0->p)[t3178] = INT64_C(0);
}
} else {
int32_t t3179;
uint8_t t3180 = v1;
switch (t3180) {
case INT64_C(1):
{
t3179 = 0;
break;
}
default: {
t3179 = 1;
break;
}
}
int64_t t3181;
uint8_t t3182 = (v2 == 1);
switch (t3182) {
case INT64_C(1):
{
t3181 = INT64_C(0);
break;
}
default: {
int64_t t3183;
uint8_t t3184 = (v2 == 3);
switch (t3184) {
case INT64_C(1):
{
t3183 = INT64_C(1);
break;
}
default: {
t3183 = INT64_C(2);
break;
}
}
t3181 = t3183;
break;
}
}
int32_t t3185 = f__modifiers_window_x11(v5);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v6)(v6, t3179, v3, v4, (0.0f), (0.0f), t3181, t3185);
}
}
}
static void f__finger(tn_arr * v0, int32_t v1, float v2, float v3, int32_t v4, void * v5) {
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v5)(v5, v1, v2, v3, (0.0f), (0.0f), INT64_C(1), v4);
int64_t t3186 = (int64_t)9;
if (__builtin_expect((uint64_t)t3186 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326832, t3186, v0->len);
int64_t t3187 = ((int64_t *)v0->p)[t3186];
if ((t3187 != INT64_C(0))) {
int64_t t3188 = (int64_t)6;
if (__builtin_expect((uint64_t)t3188 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326832, t3188, v0->len);
int64_t t3189 = ((int64_t *)v0->p)[t3188];
int64_t t3190 = (int64_t)7;
if (__builtin_expect((uint64_t)t3190 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326832, t3190, v0->len);
int64_t t3191 = ((int64_t *)v0->p)[t3190];
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v5)(v5, v1, (((float)t3189) - v2), (((float)t3191) - v3), (0.0f), (0.0f), INT64_C(2), v4);
}
}
static void f__typed(tn_arr * v0, int64_t v1, void * v2) {
tn_arr * v3;
tn_arr * v4;
int64_t v5;
int64_t v6;
int32_t v7;
tn_arr * t3192 = tn_arr_fill(16, &(uint8_t){ 0 }, 1, 201326836);
v3 = t3192;
tn_arr * t3193 = tn_arr_new(2, 8, 201326837);
((int64_t *)t3193->p)[0] = INT64_C(0);
((int64_t *)t3193->p)[1] = INT64_C(0);
v4 = t3193;
int64_t t3194 = f_at_bytes(v3);
v5 = t3194;
int64_t t3195 = f_at_longs(v4);
v6 = t3195;
int64_t t3196;
int64_t t3197 = (int64_t)4;
if (__builtin_expect((uint64_t)t3197 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326840, t3197, v0->len);
int64_t t3198 = ((int64_t *)v0->p)[t3197];
uint8_t t3199 = (t3198 != INT64_C(0));
switch (t3199) {
case INT64_C(1):
{
static const struct { int32_t len; char d[18]; } s3200 = { 17, { 88,117,116,102,56,76,111,111,107,117,112,83,116,114,105,110,103,0 } };
int64_t t3201 = (int64_t)4;
if (__builtin_expect((uint64_t)t3201 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326840, t3201, v0->len);
int64_t t3202 = ((int64_t *)v0->p)[t3201];
tn_arr * t3203 = tn_arr_new(6, 8, 201326840);
((int64_t *)t3203->p)[0] = t3202;
((int64_t *)t3203->p)[1] = v1;
((int64_t *)t3203->p)[2] = v5;
((int64_t *)t3203->p)[3] = INT64_C(15);
((int64_t *)t3203->p)[4] = v6;
((int64_t *)t3203->p)[5] = (v6 + INT64_C(8));
int64_t t3204 = f__x_many(v0, ((tn_str *)&s3200), t3203);
t3196 = t3204;
break;
}
default: {
static const struct { int32_t len; char d[14]; } s3205 = { 13, { 88,76,111,111,107,117,112,83,116,114,105,110,103,0 } };
tn_arr * t3206 = tn_arr_new(5, 8, 201326840);
((int64_t *)t3206->p)[0] = v1;
((int64_t *)t3206->p)[1] = v5;
((int64_t *)t3206->p)[2] = INT64_C(15);
((int64_t *)t3206->p)[3] = v6;
((int64_t *)t3206->p)[4] = INT64_C(0);
int64_t t3207 = f__x_many(v0, ((tn_str *)&s3205), t3206);
t3196 = t3207;
break;
}
}
int32_t t3208 = f_small(t3196);
v7 = t3208;
if ((v7 > 0)) {
int32_t t3209 = 15 < v7 ? 15 : v7;
tn_arr * t3210 = tn_arr_slice(v3, 0, (int64_t)t3209, 1, 201326841);
tn_str * t3211 = tn_str_bytes(t3210);
((void (*)(void *, tn_str *))*(void **)v2)(v2, t3211);
}
}
static inline uint8_t f_lock_window_x11(tn_arr * v0, uint8_t v1) {
tn_arr * v2;
int64_t v3;
int64_t v4;
int64_t v5;
int32_t v6;
char *mark = tn_mark();
int64_t t3212 = (int64_t)5;
if (__builtin_expect((uint64_t)t3212 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326846, t3212, v0->len);
int64_t t3213 = ((int64_t *)v0->p)[t3212];
if ((v1 == (t3213 != INT64_C(0)))) {
uint8_t t3214 = 1;
tn_release(mark); return t3214;
}
int64_t t3215 = (int64_t)2;
if (__builtin_expect((uint64_t)t3215 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326847, t3215, v0->len);
int64_t t3216 = ((int64_t *)v0->p)[t3215];
if ((t3216 == INT64_C(0))) {
uint8_t t3217 = 0;
tn_release(mark); return t3217;
}
if (v1) {
tn_arr * t3218 = tn_arr_new(2, 8, 201326849);
((int64_t *)t3218->p)[0] = INT64_C(0);
((int64_t *)t3218->p)[1] = INT64_C(0);
v2 = t3218;
int64_t t3219 = f_at_longs(v2);
v3 = t3219;
static const struct { int32_t len; char d[22]; } s3220 = { 21, { 88,67,114,101,97,116,101,66,105,116,109,97,112,70,114,111,109,68,97,116,97,0 } };
int64_t t3221 = (int64_t)1;
if (__builtin_expect((uint64_t)t3221 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326851, t3221, v0->len);
int64_t t3222 = ((int64_t *)v0->p)[t3221];
int64_t t3223 = (int64_t)2;
if (__builtin_expect((uint64_t)t3223 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326851, t3223, v0->len);
int64_t t3224 = ((int64_t *)v0->p)[t3223];
tn_arr * t3225 = tn_arr_new(5, 8, 201326851);
((int64_t *)t3225->p)[0] = t3222;
((int64_t *)t3225->p)[1] = t3224;
((int64_t *)t3225->p)[2] = v3;
((int64_t *)t3225->p)[3] = INT64_C(8);
((int64_t *)t3225->p)[4] = INT64_C(8);
int64_t t3226 = f__x_many(v0, ((tn_str *)&s3220), t3225);
v4 = t3226;
static const struct { int32_t len; char d[20]; } s3227 = { 19, { 88,67,114,101,97,116,101,80,105,120,109,97,112,67,117,114,115,111,114,0 } };
int64_t t3228 = (int64_t)1;
if (__builtin_expect((uint64_t)t3228 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326852, t3228, v0->len);
int64_t t3229 = ((int64_t *)v0->p)[t3228];
tn_arr * t3230 = tn_arr_new(7, 8, 201326852);
((int64_t *)t3230->p)[0] = t3229;
((int64_t *)t3230->p)[1] = v4;
((int64_t *)t3230->p)[2] = v4;
((int64_t *)t3230->p)[3] = v3;
((int64_t *)t3230->p)[4] = v3;
((int64_t *)t3230->p)[5] = INT64_C(0);
((int64_t *)t3230->p)[6] = INT64_C(0);
int64_t t3231 = f__x_many(v0, ((tn_str *)&s3227), t3230);
v5 = t3231;
static const struct { int32_t len; char d[13]; } s3232 = { 12, { 88,71,114,97,98,80,111,105,110,116,101,114,0 } };
int64_t t3233 = (int64_t)1;
if (__builtin_expect((uint64_t)t3233 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326853, t3233, v0->len);
int64_t t3234 = ((int64_t *)v0->p)[t3233];
int64_t t3235 = (int64_t)2;
if (__builtin_expect((uint64_t)t3235 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326853, t3235, v0->len);
int64_t t3236 = ((int64_t *)v0->p)[t3235];
int64_t t3237 = (int64_t)2;
if (__builtin_expect((uint64_t)t3237 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326853, t3237, v0->len);
int64_t t3238 = ((int64_t *)v0->p)[t3237];
tn_arr * t3239 = tn_arr_new(9, 8, 201326853);
((int64_t *)t3239->p)[0] = t3234;
((int64_t *)t3239->p)[1] = t3236;
((int64_t *)t3239->p)[2] = INT64_C(1);
((int64_t *)t3239->p)[3] = INT64_C(76);
((int64_t *)t3239->p)[4] = INT64_C(1);
((int64_t *)t3239->p)[5] = INT64_C(1);
((int64_t *)t3239->p)[6] = t3238;
((int64_t *)t3239->p)[7] = v5;
((int64_t *)t3239->p)[8] = INT64_C(0);
int64_t t3240 = f__x_many(v0, ((tn_str *)&s3232), t3239);
int32_t t3241 = f_small(t3240);
v6 = t3241;
static const struct { int32_t len; char d[12]; } s3242 = { 11, { 88,70,114,101,101,67,117,114,115,111,114,0 } };
int64_t t3243 = (int64_t)1;
if (__builtin_expect((uint64_t)t3243 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326854, t3243, v0->len);
int64_t t3244 = ((int64_t *)v0->p)[t3243];
int64_t t3245 = f__x(v0, ((tn_str *)&s3242), t3244, v5, INT64_C(0));
static const struct { int32_t len; char d[12]; } s3246 = { 11, { 88,70,114,101,101,80,105,120,109,97,112,0 } };
int64_t t3247 = (int64_t)1;
if (__builtin_expect((uint64_t)t3247 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326855, t3247, v0->len);
int64_t t3248 = ((int64_t *)v0->p)[t3247];
int64_t t3249 = f__x(v0, ((tn_str *)&s3246), t3248, v4, INT64_C(0));
if ((v6 != 0)) {
uint8_t t3250 = 0;
tn_release(mark); return t3250;
}
f__to_the_middle(v0);
} else {
static const struct { int32_t len; char d[15]; } s3251 = { 14, { 88,85,110,103,114,97,98,80,111,105,110,116,101,114,0 } };
int64_t t3252 = (int64_t)1;
if (__builtin_expect((uint64_t)t3252 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326858, t3252, v0->len);
int64_t t3253 = ((int64_t *)v0->p)[t3252];
int64_t t3254 = f__x(v0, ((tn_str *)&s3251), t3253, INT64_C(0), INT64_C(0));
}
int64_t t3255 = (int64_t)5;
int64_t t3256;
uint8_t t3257 = v1;
switch (t3257) {
case INT64_C(1):
{
t3256 = INT64_C(1);
break;
}
default: {
t3256 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t3255 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326859, t3255, v0->len);
((int64_t *)v0->p)[t3255] = t3256;
uint8_t t3258 = 1;
tn_release(mark); return t3258;
}
static inline uint8_t f_cursor_window_x11(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6) {
int64_t v7;
int64_t v8;
char *mark = tn_mark();
int64_t t3259 = (int64_t)2;
if (__builtin_expect((uint64_t)t3259 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326865, t3259, v0->len);
int64_t t3260 = ((int64_t *)v0->p)[t3259];
if ((t3260 == INT64_C(0))) {
uint8_t t3261 = 0;
tn_release(mark); return t3261;
}
int32_t t3262 = v1->len;
if ((t3262 == 0)) {
static const struct { int32_t len; char d[16]; } s3263 = { 15, { 88,85,110,100,101,102,105,110,101,67,117,114,115,111,114,0 } };
int64_t t3264 = (int64_t)1;
if (__builtin_expect((uint64_t)t3264 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326867, t3264, v0->len);
int64_t t3265 = ((int64_t *)v0->p)[t3264];
int64_t t3266 = (int64_t)2;
if (__builtin_expect((uint64_t)t3266 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326867, t3266, v0->len);
int64_t t3267 = ((int64_t *)v0->p)[t3266];
int64_t t3268 = f__x(v0, ((tn_str *)&s3263), t3265, t3267, INT64_C(0));
uint8_t t3269 = 1;
tn_release(mark); return t3269;
}
int64_t t3270 = f__coloured(v0, v2, v3, v4, v5, v6);
v7 = t3270;
int64_t t3271;
uint8_t t3272 = (v7 != INT64_C(0));
switch (t3272) {
case INT64_C(1):
{
t3271 = v7;
break;
}
default: {
int64_t t3273 = f__two_colours(v0, v1, v3, v4, v5, v6);
t3271 = t3273;
break;
}
}
v8 = t3271;
if ((v8 == INT64_C(0))) {
uint8_t t3274 = 0;
tn_release(mark); return t3274;
}
static const struct { int32_t len; char d[14]; } s3275 = { 13, { 88,68,101,102,105,110,101,67,117,114,115,111,114,0 } };
int64_t t3276 = (int64_t)1;
if (__builtin_expect((uint64_t)t3276 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326873, t3276, v0->len);
int64_t t3277 = ((int64_t *)v0->p)[t3276];
int64_t t3278 = (int64_t)2;
if (__builtin_expect((uint64_t)t3278 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326873, t3278, v0->len);
int64_t t3279 = ((int64_t *)v0->p)[t3278];
int64_t t3280 = f__x(v0, ((tn_str *)&s3275), t3277, t3279, v8);
static const struct { int32_t len; char d[12]; } s3281 = { 11, { 88,70,114,101,101,67,117,114,115,111,114,0 } };
int64_t t3282 = (int64_t)1;
if (__builtin_expect((uint64_t)t3282 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326874, t3282, v0->len);
int64_t t3283 = ((int64_t *)v0->p)[t3282];
int64_t t3284 = f__x(v0, ((tn_str *)&s3281), t3283, v8, INT64_C(0));
uint8_t t3285 = 1;
tn_release(mark); return t3285;
}
static inline int64_t f__coloured(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
int64_t v6;
int64_t v7;
tn_arr * v8;
int64_t v9;
char *mark = tn_mark();
static const struct { int32_t len; char d[16]; } s3286 = { 15, { 108,105,98,88,99,117,114,115,111,114,46,115,111,46,49,0 } };
static const struct { int32_t len; char d[14]; } s3287 = { 13, { 108,105,98,88,99,117,114,115,111,114,46,115,111,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t3288 = tn_arr_new(2, 8, 201326879);
#else
tn_arr * t3288 = tn_arr_new(2, 4, 201326879);
#endif
((tn_str * *)t3288->p)[0] = ((tn_str *)&s3286);
((tn_str * *)t3288->p)[1] = ((tn_str *)&s3287);
int64_t t3289 = f_library(t3288);
v6 = t3289;
if ((v6 == INT64_C(0))) {
int64_t t3290 = INT64_C(0);
tn_release(mark); return t3290;
}
static const struct { int32_t len; char d[19]; } s3291 = { 18, { 88,99,117,114,115,111,114,73,109,97,103,101,67,114,101,97,116,101,0 } };
int64_t t3292 = f_symbol(v6, ((tn_str *)&s3291));
int64_t t3293 = f_call(t3292, ((int64_t)v2), ((int64_t)v3), INT64_C(0), INT64_C(0), INT64_C(0));
v7 = t3293;
if ((v7 == INT64_C(0))) {
int64_t t3294 = INT64_C(0);
tn_release(mark); return t3294;
}
tn_arr * t3295 = tn_arr_new(2, 4, 201326883);
((int32_t *)t3295->p)[0] = v4;
((int32_t *)t3295->p)[1] = v5;
v8 = t3295;
int64_t t3296 = f_at_ints(v8);
f_copy((v7 + INT64_C(16)), t3296, INT64_C(8));
int64_t t3297 = f_peek((v7 + INT64_C(32)), 8);
int64_t t3298 = f_at_bytes(v1);
f_copy(t3297, t3298, ((((int64_t)v2) * ((int64_t)v3)) * INT64_C(4)));
static const struct { int32_t len; char d[23]; } s3299 = { 22, { 88,99,117,114,115,111,114,73,109,97,103,101,76,111,97,100,67,117,114,115,111,114,0 } };
int64_t t3300 = f_symbol(v6, ((tn_str *)&s3299));
int64_t t3301 = (int64_t)1;
if (__builtin_expect((uint64_t)t3301 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326886, t3301, v0->len);
int64_t t3302 = ((int64_t *)v0->p)[t3301];
int64_t t3303 = f_call(t3300, t3302, v7, INT64_C(0), INT64_C(0), INT64_C(0));
v9 = t3303;
static const struct { int32_t len; char d[20]; } s3304 = { 19, { 88,99,117,114,115,111,114,73,109,97,103,101,68,101,115,116,114,111,121,0 } };
int64_t t3305 = f_symbol(v6, ((tn_str *)&s3304));
int64_t t3306 = f_call(t3305, v7, INT64_C(0), INT64_C(0), INT64_C(0), INT64_C(0));
int64_t t3307 = v9;
tn_release(mark); return t3307;
}
static inline int64_t f__two_colours(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
int32_t v6;
tn_arr * v7;
tn_arr * v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int64_t v14;
int64_t v15;
tn_arr * v16;
int64_t v17;
int64_t v18;
char *mark = tn_mark();
int32_t t3308; if (__builtin_expect(__builtin_add_overflow(v2, 7, &t3308), 0)) tn_panic(217, 201326893, 0, 0);
v6 = (t3308 / 8);
int32_t t3309; if (__builtin_expect(__builtin_mul_overflow(v6, v3, &t3309), 0)) tn_panic(217, 201326894, 0, 0);
tn_arr * t3310 = tn_arr_fill(t3309, &(uint8_t){ 0 }, 1, 201326894);
v7 = t3310;
int32_t t3311; if (__builtin_expect(__builtin_mul_overflow(v6, v3, &t3311), 0)) tn_panic(217, 201326895, 0, 0);
tn_arr * t3312 = tn_arr_fill(t3311, &(uint8_t){ 0 }, 1, 201326895);
v8 = t3312;
int32_t t3313 = v3;
int64_t l3314 = v1->len; void *d3314 = v1->p;
int64_t l3315 = v8->len; void *d3315 = v8->p;
int64_t l3316 = v7->len; void *d3316 = v7->p;
{
for (v9 = 0; v9 < t3313; v9++) { 
int32_t t3318 = v2;
{
for (v10 = 0; v10 < t3318; v10++) { 
int32_t t3320; if (__builtin_expect(__builtin_mul_overflow(v9, v2, &t3320), 0)) tn_panic(217, 201326898, 0, 0);
int32_t t3321; if (__builtin_expect(__builtin_add_overflow(t3320, v10, &t3321), 0)) tn_panic(217, 201326898, 0, 0);
int32_t t3322; if (__builtin_expect(__builtin_mul_overflow(4, t3321, &t3322), 0)) tn_panic(217, 201326898, 0, 0);
v11 = t3322;
int32_t t3323; if (__builtin_expect(__builtin_mul_overflow(v9, v6, &t3323), 0)) tn_panic(217, 201326899, 0, 0);
int32_t t3324; if (__builtin_expect(__builtin_add_overflow(t3323, (v10 / 8), &t3324), 0)) tn_panic(217, 201326899, 0, 0);
v12 = t3324;
v13 = ((int32_t)((uint32_t)1 << ((v10 % 8) & 31)));
int32_t t3325; if (__builtin_expect(__builtin_add_overflow(v11, 3, &t3325), 0)) tn_panic(217, 201326901, 0, 0);
int64_t t3326 = (int64_t)t3325;
if (__builtin_expect((uint64_t)t3326 >= (uint64_t)l3314, 0)) tn_panic(1, 201326901, t3326, l3314);
int32_t t3327 = ((tn_u8 *)d3314)[t3326];
if ((t3327 >= 128)) {
int64_t t3328 = (int64_t)v12;
int64_t t3329 = (int64_t)v12;
if (__builtin_expect((uint64_t)t3329 >= (uint64_t)l3315, 0)) tn_panic(1, 201326901, t3329, l3315);
int32_t t3330 = ((tn_u8 *)d3315)[t3329];
int32_t t3331 = (t3330 | v13);
if (__builtin_expect((uint8_t)t3331 != t3331, 0)) tn_panic(17, 201326901, t3331, 1);
if (__builtin_expect((uint64_t)t3328 >= (uint64_t)l3315, 0)) tn_panic(1, 201326901, t3328, l3315);
((tn_u8 *)d3315)[t3328] = t3331;
}
int64_t t3332 = (int64_t)v11;
if (__builtin_expect((uint64_t)t3332 >= (uint64_t)l3314, 0)) tn_panic(1, 201326902, t3332, l3314);
int32_t t3333 = ((tn_u8 *)d3314)[t3332];
int32_t t3334; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t3334), 0)) tn_panic(217, 201326902, 0, 0);
int64_t t3335 = (int64_t)t3334;
if (__builtin_expect((uint64_t)t3335 >= (uint64_t)l3314, 0)) tn_panic(1, 201326902, t3335, l3314);
int32_t t3336 = ((tn_u8 *)d3314)[t3335];
int32_t t3337; if (__builtin_expect(__builtin_add_overflow(v11, 2, &t3337), 0)) tn_panic(217, 201326902, 0, 0);
int64_t t3338 = (int64_t)t3337;
if (__builtin_expect((uint64_t)t3338 >= (uint64_t)l3314, 0)) tn_panic(1, 201326902, t3338, l3314);
int32_t t3339 = ((tn_u8 *)d3314)[t3338];
if ((((t3333 + t3336) + t3339) >= 384)) {
int64_t t3340 = (int64_t)v12;
int64_t t3341 = (int64_t)v12;
if (__builtin_expect((uint64_t)t3341 >= (uint64_t)l3316, 0)) tn_panic(1, 201326902, t3341, l3316);
int32_t t3342 = ((tn_u8 *)d3316)[t3341];
int32_t t3343 = (t3342 | v13);
if (__builtin_expect((uint8_t)t3343 != t3343, 0)) tn_panic(17, 201326902, t3343, 1);
if (__builtin_expect((uint64_t)t3340 >= (uint64_t)l3316, 0)) tn_panic(1, 201326902, t3340, l3316);
((tn_u8 *)d3316)[t3340] = t3343;
}
}

}

}

}

static const struct { int32_t len; char d[22]; } s3344 = { 21, { 88,67,114,101,97,116,101,66,105,116,109,97,112,70,114,111,109,68,97,116,97,0 } };
int64_t t3345 = (int64_t)1;
if (__builtin_expect((uint64_t)t3345 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326905, t3345, v0->len);
int64_t t3346 = ((int64_t *)v0->p)[t3345];
int64_t t3347 = (int64_t)2;
if (__builtin_expect((uint64_t)t3347 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326905, t3347, v0->len);
int64_t t3348 = ((int64_t *)v0->p)[t3347];
int64_t t3349 = f_at_bytes(v7);
tn_arr * t3350 = tn_arr_new(5, 8, 201326905);
((int64_t *)t3350->p)[0] = t3346;
((int64_t *)t3350->p)[1] = t3348;
((int64_t *)t3350->p)[2] = t3349;
((int64_t *)t3350->p)[3] = ((int64_t)v2);
((int64_t *)t3350->p)[4] = ((int64_t)v3);
int64_t t3351 = f__x_many(v0, ((tn_str *)&s3344), t3350);
v14 = t3351;
static const struct { int32_t len; char d[22]; } s3352 = { 21, { 88,67,114,101,97,116,101,66,105,116,109,97,112,70,114,111,109,68,97,116,97,0 } };
int64_t t3353 = (int64_t)1;
if (__builtin_expect((uint64_t)t3353 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326906, t3353, v0->len);
int64_t t3354 = ((int64_t *)v0->p)[t3353];
int64_t t3355 = (int64_t)2;
if (__builtin_expect((uint64_t)t3355 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326906, t3355, v0->len);
int64_t t3356 = ((int64_t *)v0->p)[t3355];
int64_t t3357 = f_at_bytes(v8);
tn_arr * t3358 = tn_arr_new(5, 8, 201326906);
((int64_t *)t3358->p)[0] = t3354;
((int64_t *)t3358->p)[1] = t3356;
((int64_t *)t3358->p)[2] = t3357;
((int64_t *)t3358->p)[3] = ((int64_t)v2);
((int64_t *)t3358->p)[4] = ((int64_t)v3);
int64_t t3359 = f__x_many(v0, ((tn_str *)&s3352), t3358);
v15 = t3359;
tn_arr * t3360 = tn_arr_new(16, 2, 201326907);
((uint16_t *)t3360->p)[0] = 0;
((uint16_t *)t3360->p)[1] = 0;
((uint16_t *)t3360->p)[2] = 0;
((uint16_t *)t3360->p)[3] = 0;
((uint16_t *)t3360->p)[4] = 65535;
((uint16_t *)t3360->p)[5] = 65535;
((uint16_t *)t3360->p)[6] = 65535;
((uint16_t *)t3360->p)[7] = 0;
((uint16_t *)t3360->p)[8] = 0;
((uint16_t *)t3360->p)[9] = 0;
((uint16_t *)t3360->p)[10] = 0;
((uint16_t *)t3360->p)[11] = 0;
((uint16_t *)t3360->p)[12] = 0;
((uint16_t *)t3360->p)[13] = 0;
((uint16_t *)t3360->p)[14] = 0;
((uint16_t *)t3360->p)[15] = 0;
v16 = t3360;
int64_t t3361 = f_at_shorts(v16);
v17 = t3361;
int64_t t3362;
uint8_t t3363 = (v14 != INT64_C(0));
if (t3363) {
t3363 = (v15 != INT64_C(0));
}
uint8_t t3364 = t3363;
switch (t3364) {
case INT64_C(1):
{
static const struct { int32_t len; char d[20]; } s3365 = { 19, { 88,67,114,101,97,116,101,80,105,120,109,97,112,67,117,114,115,111,114,0 } };
int64_t t3366 = (int64_t)1;
if (__builtin_expect((uint64_t)t3366 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326909, t3366, v0->len);
int64_t t3367 = ((int64_t *)v0->p)[t3366];
tn_arr * t3368 = tn_arr_new(7, 8, 201326909);
((int64_t *)t3368->p)[0] = t3367;
((int64_t *)t3368->p)[1] = v14;
((int64_t *)t3368->p)[2] = v15;
((int64_t *)t3368->p)[3] = v17;
((int64_t *)t3368->p)[4] = (v17 + INT64_C(16));
((int64_t *)t3368->p)[5] = ((int64_t)v4);
((int64_t *)t3368->p)[6] = ((int64_t)v5);
int64_t t3369 = f__x_many(v0, ((tn_str *)&s3365), t3368);
t3362 = t3369;
break;
}
default: {
t3362 = INT64_C(0);
break;
}
}
v18 = t3362;
if ((v14 != INT64_C(0))) {
static const struct { int32_t len; char d[12]; } s3370 = { 11, { 88,70,114,101,101,80,105,120,109,97,112,0 } };
int64_t t3371 = (int64_t)1;
if (__builtin_expect((uint64_t)t3371 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326910, t3371, v0->len);
int64_t t3372 = ((int64_t *)v0->p)[t3371];
int64_t t3373 = f__x(v0, ((tn_str *)&s3370), t3372, v14, INT64_C(0));
}
if ((v15 != INT64_C(0))) {
static const struct { int32_t len; char d[12]; } s3374 = { 11, { 88,70,114,101,101,80,105,120,109,97,112,0 } };
int64_t t3375 = (int64_t)1;
if (__builtin_expect((uint64_t)t3375 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326911, t3375, v0->len);
int64_t t3376 = ((int64_t *)v0->p)[t3375];
int64_t t3377 = f__x(v0, ((tn_str *)&s3374), t3376, v15, INT64_C(0));
}
int64_t t3378 = v18;
tn_release(mark); return t3378;
}
static inline int64_t f__egl(tn_arr * v0, tn_str * v1, tn_arr * v2) {
int64_t t3379 = (int64_t)13;
if (__builtin_expect((uint64_t)t3379 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326915, t3379, v0->len);
int64_t t3380 = ((int64_t *)v0->p)[t3379];
int64_t t3381 = f_symbol(t3380, v1);
int64_t t3382 = f_call_many(t3381, v2);
return t3382;
}
static inline uint8_t f_gl_start(tn_arr * v0, uint8_t v1) {
int64_t v2;
tn_arr * v3;
tn_arr * v4;
int64_t v5;
int32_t v6;
tn_arr * v7;
char *mark = tn_mark();
int64_t t3383 = (int64_t)13;
static const struct { int32_t len; char d[12]; } s3384 = { 11, { 108,105,98,69,71,76,46,115,111,46,49,0 } };
static const struct { int32_t len; char d[10]; } s3385 = { 9, { 108,105,98,69,71,76,46,115,111,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t3386 = tn_arr_new(2, 8, 201326919);
#else
tn_arr * t3386 = tn_arr_new(2, 4, 201326919);
#endif
((tn_str * *)t3386->p)[0] = ((tn_str *)&s3384);
((tn_str * *)t3386->p)[1] = ((tn_str *)&s3385);
int64_t t3387 = f_library(t3386);
if (__builtin_expect((uint64_t)t3383 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326919, t3383, v0->len);
((int64_t *)v0->p)[t3383] = t3387;
int64_t t3388 = (int64_t)13;
if (__builtin_expect((uint64_t)t3388 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326920, t3388, v0->len);
int64_t t3389 = ((int64_t *)v0->p)[t3388];
if ((t3389 == INT64_C(0))) {
uint8_t t3390 = 0;
tn_release(mark); return t3390;
}
static const struct { int32_t len; char d[14]; } s3391 = { 13, { 101,103,108,71,101,116,68,105,115,112,108,97,121,0 } };
int64_t t3392 = (int64_t)1;
if (__builtin_expect((uint64_t)t3392 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326921, t3392, v0->len);
int64_t t3393 = ((int64_t *)v0->p)[t3392];
tn_arr * t3394 = tn_arr_new(1, 8, 201326921);
((int64_t *)t3394->p)[0] = t3393;
int64_t t3395 = f__egl(v0, ((tn_str *)&s3391), t3394);
v2 = t3395;
int64_t t3396 = (int64_t)14;
if (__builtin_expect((uint64_t)t3396 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326922, t3396, v0->len);
((int64_t *)v0->p)[t3396] = v2;
static const struct { int32_t len; char d[14]; } s3397 = { 13, { 101,103,108,73,110,105,116,105,97,108,105,122,101,0 } };
tn_arr * t3398 = tn_arr_new(3, 8, 201326923);
((int64_t *)t3398->p)[0] = v2;
((int64_t *)t3398->p)[1] = INT64_C(0);
((int64_t *)t3398->p)[2] = INT64_C(0);
int64_t t3399 = f__egl(v0, ((tn_str *)&s3397), t3398);
static const struct { int32_t len; char d[11]; } s3400 = { 10, { 101,103,108,66,105,110,100,65,80,73,0 } };
int64_t t3401;
uint8_t t3402 = v1;
switch (t3402) {
case INT64_C(1):
{
t3401 = INT64_C(12450);
break;
}
default: {
t3401 = INT64_C(12448);
break;
}
}
tn_arr * t3403 = tn_arr_new(1, 8, 201326924);
((int64_t *)t3403->p)[0] = t3401;
int64_t t3404 = f__egl(v0, ((tn_str *)&s3400), t3403);
int32_t t3405;
uint8_t t3406 = v1;
switch (t3406) {
case INT64_C(1):
{
t3405 = 8;
break;
}
default: {
t3405 = 64;
break;
}
}
tn_arr * t3407 = tn_arr_new(13, 4, 201326926);
((int32_t *)t3407->p)[0] = 12352;
((int32_t *)t3407->p)[1] = t3405;
((int32_t *)t3407->p)[2] = 12339;
((int32_t *)t3407->p)[3] = 4;
((int32_t *)t3407->p)[4] = 12324;
((int32_t *)t3407->p)[5] = 8;
((int32_t *)t3407->p)[6] = 12323;
((int32_t *)t3407->p)[7] = 8;
((int32_t *)t3407->p)[8] = 12322;
((int32_t *)t3407->p)[9] = 8;
((int32_t *)t3407->p)[10] = 12325;
((int32_t *)t3407->p)[11] = 24;
((int32_t *)t3407->p)[12] = 12344;
v3 = t3407;
tn_arr * t3408 = tn_arr_new(2, 8, 201326927);
((int64_t *)t3408->p)[0] = INT64_C(0);
((int64_t *)t3408->p)[1] = INT64_C(0);
v4 = t3408;
int64_t t3409 = f_at_longs(v4);
v5 = t3409;
static const struct { int32_t len; char d[16]; } s3410 = { 15, { 101,103,108,67,104,111,111,115,101,67,111,110,102,105,103,0 } };
int64_t t3411 = f_at_ints(v3);
tn_arr * t3412 = tn_arr_new(5, 8, 201326929);
((int64_t *)t3412->p)[0] = v2;
((int64_t *)t3412->p)[1] = t3411;
((int64_t *)t3412->p)[2] = v5;
((int64_t *)t3412->p)[3] = INT64_C(1);
((int64_t *)t3412->p)[4] = (v5 + INT64_C(8));
int64_t t3413 = f__egl(v0, ((tn_str *)&s3410), t3412);
int32_t t3414 = f_small(t3413);
v6 = t3414;
uint8_t t3415 = (v6 == 0);
if (!t3415) {
int64_t t3416 = (int64_t)1;
if (__builtin_expect((uint64_t)t3416 >= (uint64_t)v4->len, 0)) tn_panic(1, 201326930, t3416, v4->len);
int64_t t3417 = ((int64_t *)v4->p)[t3416];
int32_t t3418 = f_small(t3417);
t3415 = (t3418 == 0);
}
if (t3415) {
uint8_t t3419 = 0;
tn_release(mark); return t3419;
}
tn_arr * t3420;
uint8_t t3421 = v1;
switch (t3421) {
case INT64_C(1):
{
tn_arr * t3422 = tn_arr_new(7, 4, 201326931);
((int32_t *)t3422->p)[0] = 12440;
((int32_t *)t3422->p)[1] = 3;
((int32_t *)t3422->p)[2] = 12539;
((int32_t *)t3422->p)[3] = 3;
((int32_t *)t3422->p)[4] = 12541;
((int32_t *)t3422->p)[5] = 1;
((int32_t *)t3422->p)[6] = 12344;
t3420 = t3422;
break;
}
default: {
tn_arr * t3423 = tn_arr_new(3, 4, 201326931);
((int32_t *)t3423->p)[0] = 12440;
((int32_t *)t3423->p)[1] = 3;
((int32_t *)t3423->p)[2] = 12344;
t3420 = t3423;
break;
}
}
v7 = t3420;
int64_t t3424 = (int64_t)16;
static const struct { int32_t len; char d[17]; } s3425 = { 16, { 101,103,108,67,114,101,97,116,101,67,111,110,116,101,120,116,0 } };
int64_t t3426 = (int64_t)0;
if (__builtin_expect((uint64_t)t3426 >= (uint64_t)v4->len, 0)) tn_panic(1, 201326932, t3426, v4->len);
int64_t t3427 = ((int64_t *)v4->p)[t3426];
int64_t t3428 = f_at_ints(v7);
tn_arr * t3429 = tn_arr_new(4, 8, 201326932);
((int64_t *)t3429->p)[0] = v2;
((int64_t *)t3429->p)[1] = t3427;
((int64_t *)t3429->p)[2] = INT64_C(0);
((int64_t *)t3429->p)[3] = t3428;
int64_t t3430 = f__egl(v0, ((tn_str *)&s3425), t3429);
if (__builtin_expect((uint64_t)t3424 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326932, t3424, v0->len);
((int64_t *)v0->p)[t3424] = t3430;
int64_t t3431 = (int64_t)15;
static const struct { int32_t len; char d[23]; } s3432 = { 22, { 101,103,108,67,114,101,97,116,101,87,105,110,100,111,119,83,117,114,102,97,99,101,0 } };
int64_t t3433 = (int64_t)0;
if (__builtin_expect((uint64_t)t3433 >= (uint64_t)v4->len, 0)) tn_panic(1, 201326933, t3433, v4->len);
int64_t t3434 = ((int64_t *)v4->p)[t3433];
int64_t t3435 = (int64_t)2;
if (__builtin_expect((uint64_t)t3435 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326933, t3435, v0->len);
int64_t t3436 = ((int64_t *)v0->p)[t3435];
tn_arr * t3437 = tn_arr_new(4, 8, 201326933);
((int64_t *)t3437->p)[0] = v2;
((int64_t *)t3437->p)[1] = t3434;
((int64_t *)t3437->p)[2] = t3436;
((int64_t *)t3437->p)[3] = INT64_C(0);
int64_t t3438 = f__egl(v0, ((tn_str *)&s3432), t3437);
if (__builtin_expect((uint64_t)t3431 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326933, t3431, v0->len);
((int64_t *)v0->p)[t3431] = t3438;
static const struct { int32_t len; char d[15]; } s3439 = { 14, { 101,103,108,77,97,107,101,67,117,114,114,101,110,116,0 } };
int64_t t3440 = (int64_t)15;
if (__builtin_expect((uint64_t)t3440 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326934, t3440, v0->len);
int64_t t3441 = ((int64_t *)v0->p)[t3440];
int64_t t3442 = (int64_t)15;
if (__builtin_expect((uint64_t)t3442 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326934, t3442, v0->len);
int64_t t3443 = ((int64_t *)v0->p)[t3442];
int64_t t3444 = (int64_t)16;
if (__builtin_expect((uint64_t)t3444 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326934, t3444, v0->len);
int64_t t3445 = ((int64_t *)v0->p)[t3444];
tn_arr * t3446 = tn_arr_new(4, 8, 201326934);
((int64_t *)t3446->p)[0] = v2;
((int64_t *)t3446->p)[1] = t3441;
((int64_t *)t3446->p)[2] = t3443;
((int64_t *)t3446->p)[3] = t3445;
int64_t t3447 = f__egl(v0, ((tn_str *)&s3439), t3446);
static const struct { int32_t len; char d[16]; } s3448 = { 15, { 101,103,108,83,119,97,112,73,110,116,101,114,118,97,108,0 } };
tn_arr * t3449 = tn_arr_new(2, 8, 201326935);
((int64_t *)t3449->p)[0] = v2;
((int64_t *)t3449->p)[1] = INT64_C(1);
int64_t t3450 = f__egl(v0, ((tn_str *)&s3448), t3449);
int64_t t3451 = (int64_t)17;
int64_t t3452 = (int64_t)13;
if (__builtin_expect((uint64_t)t3452 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326936, t3452, v0->len);
int64_t t3453 = ((int64_t *)v0->p)[t3452];
static const struct { int32_t len; char d[15]; } s3454 = { 14, { 101,103,108,83,119,97,112,66,117,102,102,101,114,115,0 } };
int64_t t3455 = f_symbol(t3453, ((tn_str *)&s3454));
if (__builtin_expect((uint64_t)t3451 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326936, t3451, v0->len);
((int64_t *)v0->p)[t3451] = t3455;
uint8_t t3456 = 1;
tn_release(mark); return t3456;
}
static void f_gl_show_window_x11(tn_arr * v0) {
int64_t t3457 = (int64_t)17;
if (__builtin_expect((uint64_t)t3457 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326940, t3457, v0->len);
int64_t t3458 = ((int64_t *)v0->p)[t3457];
int64_t t3459 = (int64_t)14;
if (__builtin_expect((uint64_t)t3459 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326940, t3459, v0->len);
int64_t t3460 = ((int64_t *)v0->p)[t3459];
int64_t t3461 = (int64_t)15;
if (__builtin_expect((uint64_t)t3461 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326940, t3461, v0->len);
int64_t t3462 = ((int64_t *)v0->p)[t3461];
int64_t t3463 = f_call(t3458, t3460, t3462, INT64_C(0), INT64_C(0), INT64_C(0));
}
static void f_gl_stop(tn_arr * v0) {
int64_t v1;
char *mark = tn_mark();
int64_t t3464 = (int64_t)14;
if (__builtin_expect((uint64_t)t3464 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326943, t3464, v0->len);
int64_t t3465 = ((int64_t *)v0->p)[t3464];
v1 = t3465;
static const struct { int32_t len; char d[15]; } s3466 = { 14, { 101,103,108,77,97,107,101,67,117,114,114,101,110,116,0 } };
tn_arr * t3467 = tn_arr_new(4, 8, 201326944);
((int64_t *)t3467->p)[0] = v1;
((int64_t *)t3467->p)[1] = INT64_C(0);
((int64_t *)t3467->p)[2] = INT64_C(0);
((int64_t *)t3467->p)[3] = INT64_C(0);
int64_t t3468 = f__egl(v0, ((tn_str *)&s3466), t3467);
static const struct { int32_t len; char d[18]; } s3469 = { 17, { 101,103,108,68,101,115,116,114,111,121,83,117,114,102,97,99,101,0 } };
int64_t t3470 = (int64_t)15;
if (__builtin_expect((uint64_t)t3470 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326945, t3470, v0->len);
int64_t t3471 = ((int64_t *)v0->p)[t3470];
tn_arr * t3472 = tn_arr_new(2, 8, 201326945);
((int64_t *)t3472->p)[0] = v1;
((int64_t *)t3472->p)[1] = t3471;
int64_t t3473 = f__egl(v0, ((tn_str *)&s3469), t3472);
static const struct { int32_t len; char d[18]; } s3474 = { 17, { 101,103,108,68,101,115,116,114,111,121,67,111,110,116,101,120,116,0 } };
int64_t t3475 = (int64_t)16;
if (__builtin_expect((uint64_t)t3475 >= (uint64_t)v0->len, 0)) tn_panic(1, 201326946, t3475, v0->len);
int64_t t3476 = ((int64_t *)v0->p)[t3475];
tn_arr * t3477 = tn_arr_new(2, 8, 201326946);
((int64_t *)t3477->p)[0] = v1;
((int64_t *)t3477->p)[1] = t3476;
int64_t t3478 = f__egl(v0, ((tn_str *)&s3474), t3477);
static const struct { int32_t len; char d[13]; } s3479 = { 12, { 101,103,108,84,101,114,109,105,110,97,116,101,0 } };
tn_arr * t3480 = tn_arr_new(1, 8, 201326947);
((int64_t *)t3480->p)[0] = v1;
int64_t t3481 = f__egl(v0, ((tn_str *)&s3479), t3480);
tn_release(mark);
}
static void * f_null(void) { return x_fdg_c_null(); }
static inline uint8_t f_is_null(void * v0) { return x_fdg_c_is_null(v0) != 0; }
static tn_str * f_text_c(void * v0) { return tn_from_cstr(x_fdg_c_text(v0)); }
static void * f_alloc(int64_t v0) { return x_fdg_c_alloc(v0); }
static void f_free(void * v0) { x_free(v0); }
static void * f_offset(void * v0, int64_t v1) { return x_fdg_c_offset(v0, v1); }
static void * f_ptr_at(void * v0, int64_t v1) { return x_fdg_c_ptr_at(v0, v1); }
static inline int32_t f_errno_c(void) { return x_fdg_c_errno(); }
static tn_arr * f_bytes(void * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t3482 = tn_arr_fill(v1, &(uint8_t){ 0 }, 1, 218103829);
v2 = t3482;
f_copy_in(v2, v0, ((int64_t)((int64_t)v1)));
return v2;
}
static void f_write_c(void * v0, tn_arr * v1) {
int32_t t3483 = v1->len;
f_copy_out(v0, v1, ((int64_t)((int64_t)t3483)));
}
static void f_copy_in(tn_arr * v0, void * v1, int64_t v2) { x_fdg_c_copy(v0->p, v1, v2); }
static void f_copy_out(void * v0, tn_arr * v1, int64_t v2) { x_fdg_c_copy(v0, v1->p, v2); }
static void f_0init7(void) {
S_0globals * t3484 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
static const struct { int32_t len; char d[26]; } s3485 = { 25, { 65,99,113,117,105,114,101,67,114,101,100,101,110,116,105,97,108,115,72,97,110,100,108,101,65,0 } };
static const struct { int32_t len; char d[22]; } s3486 = { 21, { 68,101,108,101,116,101,83,101,99,117,114,105,116,121,67,111,110,116,101,120,116,0 } };
static const struct { int32_t len; char d[22]; } s3487 = { 21, { 70,114,101,101,67,114,101,100,101,110,116,105,97,108,115,72,97,110,100,108,101,0 } };
static const struct { int32_t len; char d[27]; } s3488 = { 26, { 73,110,105,116,105,97,108,105,122,101,83,101,99,117,114,105,116,121,67,111,110,116,101,120,116,65,0 } };
static const struct { int32_t len; char d[18]; } s3489 = { 17, { 70,114,101,101,67,111,110,116,101,120,116,66,117,102,102,101,114,0 } };
static const struct { int32_t len; char d[24]; } s3490 = { 23, { 81,117,101,114,121,67,111,110,116,101,120,116,65,116,116,114,105,98,117,116,101,115,65,0 } };
static const struct { int32_t len; char d[15]; } s3491 = { 14, { 69,110,99,114,121,112,116,77,101,115,115,97,103,101,0 } };
static const struct { int32_t len; char d[15]; } s3492 = { 14, { 68,101,99,114,121,112,116,77,101,115,115,97,103,101,0 } };
static const struct { int32_t len; char d[14]; } s3493 = { 13, { 67,101,114,116,79,112,101,110,83,116,111,114,101,0 } };
static const struct { int32_t len; char d[15]; } s3494 = { 14, { 67,101,114,116,67,108,111,115,101,83,116,111,114,101,0 } };
static const struct { int32_t len; char d[21]; } s3495 = { 20, { 67,114,121,112,116,83,116,114,105,110,103,84,111,66,105,110,97,114,121,65,0 } };
static const struct { int32_t len; char d[33]; } s3496 = { 32, { 67,101,114,116,65,100,100,69,110,99,111,100,101,100,67,101,114,116,105,102,105,99,97,116,101,84,111,83,116,111,114,101,0 } };
static const struct { int32_t len; char d[25]; } s3497 = { 24, { 67,101,114,116,65,100,100,83,116,111,114,101,84,111,67,111,108,108,101,99,116,105,111,110,0 } };
static const struct { int32_t len; char d[24]; } s3498 = { 23, { 67,101,114,116,71,101,116,67,101,114,116,105,102,105,99,97,116,101,67,104,97,105,110,0 } };
static const struct { int32_t len; char d[27]; } s3499 = { 26, { 67,101,114,116,70,105,110,100,67,101,114,116,105,102,105,99,97,116,101,73,110,83,116,111,114,101,0 } };
static const struct { int32_t len; char d[33]; } s3500 = { 32, { 67,101,114,116,86,101,114,105,102,121,67,101,114,116,105,102,105,99,97,116,101,67,104,97,105,110,80,111,108,105,99,121,0 } };
static const struct { int32_t len; char d[27]; } s3501 = { 26, { 67,101,114,116,70,114,101,101,67,101,114,116,105,102,105,99,97,116,101,67,111,110,116,101,120,116,0 } };
static const struct { int32_t len; char d[25]; } s3502 = { 24, { 67,101,114,116,70,114,101,101,67,101,114,116,105,102,105,99,97,116,101,67,104,97,105,110,0 } };
static const struct { int32_t len; char d[15]; } s3503 = { 14, { 70,111,114,109,97,116,77,101,115,115,97,103,101,65,0 } };
static const struct { int32_t len; char d[13]; } s3504 = { 12, { 71,101,116,76,97,115,116,69,114,114,111,114,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t3505 = tn_arr_new(20, 8, 134217755);
#else
tn_arr * t3505 = tn_arr_new(20, 4, 134217755);
#endif
((tn_str * *)t3505->p)[0] = ((tn_str *)&s3485);
((tn_str * *)t3505->p)[1] = ((tn_str *)&s3486);
((tn_str * *)t3505->p)[2] = ((tn_str *)&s3487);
((tn_str * *)t3505->p)[3] = ((tn_str *)&s3488);
((tn_str * *)t3505->p)[4] = ((tn_str *)&s3489);
((tn_str * *)t3505->p)[5] = ((tn_str *)&s3490);
((tn_str * *)t3505->p)[6] = ((tn_str *)&s3491);
((tn_str * *)t3505->p)[7] = ((tn_str *)&s3492);
((tn_str * *)t3505->p)[8] = ((tn_str *)&s3493);
((tn_str * *)t3505->p)[9] = ((tn_str *)&s3494);
((tn_str * *)t3505->p)[10] = ((tn_str *)&s3495);
((tn_str * *)t3505->p)[11] = ((tn_str *)&s3496);
((tn_str * *)t3505->p)[12] = ((tn_str *)&s3497);
((tn_str * *)t3505->p)[13] = ((tn_str *)&s3498);
((tn_str * *)t3505->p)[14] = ((tn_str *)&s3499);
((tn_str * *)t3505->p)[15] = ((tn_str *)&s3500);
((tn_str * *)t3505->p)[16] = ((tn_str *)&s3501);
((tn_str * *)t3505->p)[17] = ((tn_str *)&s3502);
((tn_str * *)t3505->p)[18] = ((tn_str *)&s3503);
((tn_str * *)t3505->p)[19] = ((tn_str *)&s3504);
t3484->f4 = t3505;
S_0globals * t3506 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t3507 = f__find_tls_schannel();
t3506->f5 = t3507;
}
static void f_0init6(void) {
S_0globals * t3508 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
static const struct { int32_t len; char d[18]; } s3509 = { 17, { 84,76,83,95,99,108,105,101,110,116,95,109,101,116,104,111,100,0 } };
static const struct { int32_t len; char d[18]; } s3510 = { 17, { 84,76,83,95,115,101,114,118,101,114,95,109,101,116,104,111,100,0 } };
static const struct { int32_t len; char d[12]; } s3511 = { 11, { 83,83,76,95,67,84,88,95,110,101,119,0 } };
static const struct { int32_t len; char d[13]; } s3512 = { 12, { 83,83,76,95,67,84,88,95,102,114,101,101,0 } };
static const struct { int32_t len; char d[13]; } s3513 = { 12, { 83,83,76,95,67,84,88,95,99,116,114,108,0 } };
static const struct { int32_t len; char d[19]; } s3514 = { 18, { 83,83,76,95,67,84,88,95,115,101,116,95,118,101,114,105,102,121,0 } };
static const struct { int32_t len; char d[33]; } s3515 = { 32, { 83,83,76,95,67,84,88,95,115,101,116,95,100,101,102,97,117,108,116,95,118,101,114,105,102,121,95,112,97,116,104,115,0 } };
static const struct { int32_t len; char d[23]; } s3516 = { 22, { 83,83,76,95,67,84,88,95,103,101,116,95,99,101,114,116,95,115,116,111,114,101,0 } };
static const struct { int32_t len; char d[24]; } s3517 = { 23, { 83,83,76,95,67,84,88,95,117,115,101,95,99,101,114,116,105,102,105,99,97,116,101,0 } };
static const struct { int32_t len; char d[23]; } s3518 = { 22, { 83,83,76,95,67,84,88,95,117,115,101,95,80,114,105,118,97,116,101,75,101,121,0 } };
static const struct { int32_t len; char d[27]; } s3519 = { 26, { 83,83,76,95,67,84,88,95,115,101,116,95,97,108,112,110,95,115,101,108,101,99,116,95,99,98,0 } };
static const struct { int32_t len; char d[8]; } s3520 = { 7, { 83,83,76,95,110,101,119,0 } };
static const struct { int32_t len; char d[9]; } s3521 = { 8, { 83,83,76,95,102,114,101,101,0 } };
static const struct { int32_t len; char d[12]; } s3522 = { 11, { 83,83,76,95,115,101,116,95,98,105,111,0 } };
static const struct { int32_t len; char d[22]; } s3523 = { 21, { 83,83,76,95,115,101,116,95,99,111,110,110,101,99,116,95,115,116,97,116,101,0 } };
static const struct { int32_t len; char d[21]; } s3524 = { 20, { 83,83,76,95,115,101,116,95,97,99,99,101,112,116,95,115,116,97,116,101,0 } };
static const struct { int32_t len; char d[17]; } s3525 = { 16, { 83,83,76,95,100,111,95,104,97,110,100,115,104,97,107,101,0 } };
static const struct { int32_t len; char d[9]; } s3526 = { 8, { 83,83,76,95,114,101,97,100,0 } };
static const struct { int32_t len; char d[10]; } s3527 = { 9, { 83,83,76,95,119,114,105,116,101,0 } };
static const struct { int32_t len; char d[14]; } s3528 = { 13, { 83,83,76,95,103,101,116,95,101,114,114,111,114,0 } };
static const struct { int32_t len; char d[9]; } s3529 = { 8, { 83,83,76,95,99,116,114,108,0 } };
static const struct { int32_t len; char d[14]; } s3530 = { 13, { 83,83,76,95,115,101,116,49,95,104,111,115,116,0 } };
static const struct { int32_t len; char d[20]; } s3531 = { 19, { 83,83,76,95,115,101,116,95,97,108,112,110,95,112,114,111,116,111,115,0 } };
static const struct { int32_t len; char d[23]; } s3532 = { 22, { 83,83,76,95,103,101,116,48,95,97,108,112,110,95,115,101,108,101,99,116,101,100,0 } };
static const struct { int32_t len; char d[22]; } s3533 = { 21, { 83,83,76,95,103,101,116,95,118,101,114,105,102,121,95,114,101,115,117,108,116,0 } };
static const struct { int32_t len; char d[8]; } s3534 = { 7, { 66,73,79,95,110,101,119,0 } };
static const struct { int32_t len; char d[10]; } s3535 = { 9, { 66,73,79,95,115,95,109,101,109,0 } };
static const struct { int32_t len; char d[16]; } s3536 = { 15, { 66,73,79,95,110,101,119,95,109,101,109,95,98,117,102,0 } };
static const struct { int32_t len; char d[9]; } s3537 = { 8, { 66,73,79,95,102,114,101,101,0 } };
static const struct { int32_t len; char d[9]; } s3538 = { 8, { 66,73,79,95,114,101,97,100,0 } };
static const struct { int32_t len; char d[10]; } s3539 = { 9, { 66,73,79,95,119,114,105,116,101,0 } };
static const struct { int32_t len; char d[9]; } s3540 = { 8, { 66,73,79,95,99,116,114,108,0 } };
static const struct { int32_t len; char d[18]; } s3541 = { 17, { 80,69,77,95,114,101,97,100,95,98,105,111,95,88,53,48,57,0 } };
static const struct { int32_t len; char d[24]; } s3542 = { 23, { 80,69,77,95,114,101,97,100,95,98,105,111,95,80,114,105,118,97,116,101,75,101,121,0 } };
static const struct { int32_t len; char d[10]; } s3543 = { 9, { 88,53,48,57,95,102,114,101,101,0 } };
static const struct { int32_t len; char d[14]; } s3544 = { 13, { 69,86,80,95,80,75,69,89,95,102,114,101,101,0 } };
static const struct { int32_t len; char d[20]; } s3545 = { 19, { 88,53,48,57,95,83,84,79,82,69,95,97,100,100,95,99,101,114,116,0 } };
static const struct { int32_t len; char d[30]; } s3546 = { 29, { 88,53,48,57,95,118,101,114,105,102,121,95,99,101,114,116,95,101,114,114,111,114,95,115,116,114,105,110,103,0 } };
static const struct { int32_t len; char d[14]; } s3547 = { 13, { 69,82,82,95,103,101,116,95,101,114,114,111,114,0 } };
static const struct { int32_t len; char d[19]; } s3548 = { 18, { 69,82,82,95,101,114,114,111,114,95,115,116,114,105,110,103,95,110,0 } };
static const struct { int32_t len; char d[16]; } s3549 = { 15, { 69,82,82,95,99,108,101,97,114,95,101,114,114,111,114,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t3550 = tn_arr_new(41, 8, 117440561);
#else
tn_arr * t3550 = tn_arr_new(41, 4, 117440561);
#endif
((tn_str * *)t3550->p)[0] = ((tn_str *)&s3509);
((tn_str * *)t3550->p)[1] = ((tn_str *)&s3510);
((tn_str * *)t3550->p)[2] = ((tn_str *)&s3511);
((tn_str * *)t3550->p)[3] = ((tn_str *)&s3512);
((tn_str * *)t3550->p)[4] = ((tn_str *)&s3513);
((tn_str * *)t3550->p)[5] = ((tn_str *)&s3514);
((tn_str * *)t3550->p)[6] = ((tn_str *)&s3515);
((tn_str * *)t3550->p)[7] = ((tn_str *)&s3516);
((tn_str * *)t3550->p)[8] = ((tn_str *)&s3517);
((tn_str * *)t3550->p)[9] = ((tn_str *)&s3518);
((tn_str * *)t3550->p)[10] = ((tn_str *)&s3519);
((tn_str * *)t3550->p)[11] = ((tn_str *)&s3520);
((tn_str * *)t3550->p)[12] = ((tn_str *)&s3521);
((tn_str * *)t3550->p)[13] = ((tn_str *)&s3522);
((tn_str * *)t3550->p)[14] = ((tn_str *)&s3523);
((tn_str * *)t3550->p)[15] = ((tn_str *)&s3524);
((tn_str * *)t3550->p)[16] = ((tn_str *)&s3525);
((tn_str * *)t3550->p)[17] = ((tn_str *)&s3526);
((tn_str * *)t3550->p)[18] = ((tn_str *)&s3527);
((tn_str * *)t3550->p)[19] = ((tn_str *)&s3528);
((tn_str * *)t3550->p)[20] = ((tn_str *)&s3529);
((tn_str * *)t3550->p)[21] = ((tn_str *)&s3530);
((tn_str * *)t3550->p)[22] = ((tn_str *)&s3531);
((tn_str * *)t3550->p)[23] = ((tn_str *)&s3532);
((tn_str * *)t3550->p)[24] = ((tn_str *)&s3533);
((tn_str * *)t3550->p)[25] = ((tn_str *)&s3534);
((tn_str * *)t3550->p)[26] = ((tn_str *)&s3535);
((tn_str * *)t3550->p)[27] = ((tn_str *)&s3536);
((tn_str * *)t3550->p)[28] = ((tn_str *)&s3537);
((tn_str * *)t3550->p)[29] = ((tn_str *)&s3538);
((tn_str * *)t3550->p)[30] = ((tn_str *)&s3539);
((tn_str * *)t3550->p)[31] = ((tn_str *)&s3540);
((tn_str * *)t3550->p)[32] = ((tn_str *)&s3541);
((tn_str * *)t3550->p)[33] = ((tn_str *)&s3542);
((tn_str * *)t3550->p)[34] = ((tn_str *)&s3543);
((tn_str * *)t3550->p)[35] = ((tn_str *)&s3544);
((tn_str * *)t3550->p)[36] = ((tn_str *)&s3545);
((tn_str * *)t3550->p)[37] = ((tn_str *)&s3546);
((tn_str * *)t3550->p)[38] = ((tn_str *)&s3547);
((tn_str * *)t3550->p)[39] = ((tn_str *)&s3548);
((tn_str * *)t3550->p)[40] = ((tn_str *)&s3549);
t3508->f2 = t3550;
S_0globals * t3551 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t3552 = f__find_tls_openssl();
t3551->f3 = t3552;
}
static void f_0init3(void) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_0globals * t3553 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t3554 = tn_arr_new_in(ks, 11, 4, 67108898);
((int32_t *)t3554->p)[0] = 0;
((int32_t *)t3554->p)[1] = 1;
((int32_t *)t3554->p)[2] = 2;
((int32_t *)t3554->p)[3] = 3;
((int32_t *)t3554->p)[4] = 4;
((int32_t *)t3554->p)[5] = 5;
((int32_t *)t3554->p)[6] = 6;
((int32_t *)t3554->p)[7] = 7;
((int32_t *)t3554->p)[8] = 14;
((int32_t *)t3554->p)[9] = 8;
((int32_t *)t3554->p)[10] = 9;
{ static const int32_t D[] = { 0, 2, 4, 0 }; tn_drop_ks(ks, ksd, (void *)(t3553->f0), D); }
t3553->f0 = t3554;
S_0globals * t3555 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t3556 = tn_arr_new_in(ks, 16, 4, 67109035);
((int32_t *)t3556->p)[0] = 10;
((int32_t *)t3556->p)[1] = 11;
((int32_t *)t3556->p)[2] = 12;
((int32_t *)t3556->p)[3] = 13;
((int32_t *)t3556->p)[4] = 7;
((int32_t *)t3556->p)[5] = 6;
((int32_t *)t3556->p)[6] = 8;
((int32_t *)t3556->p)[7] = 9;
((int32_t *)t3556->p)[8] = 4;
((int32_t *)t3556->p)[9] = 5;
((int32_t *)t3556->p)[10] = (-1);
((int32_t *)t3556->p)[11] = (-1);
((int32_t *)t3556->p)[12] = 0;
((int32_t *)t3556->p)[13] = 1;
((int32_t *)t3556->p)[14] = 2;
((int32_t *)t3556->p)[15] = 3;
{ static const int32_t D[] = { 0, 2, 4, 0 }; tn_drop_ks(ks, ksd, (void *)(t3555->f1), D); }
t3555->f1 = t3556;
}
const char nemi_system_fdg_files[] = {48,32,34,110,101,109,105,95,115,121,115,116,101,109,95,102,100,103,46,102,100,103,34,10,50,56,53,32,34,99,97,109,101,114,97,95,118,52,108,50,46,102,100,103,34,10,53,49,49,32,34,110,97,116,105,118,101,46,102,100,103,34,10,53,57,48,32,34,112,97,100,115,46,102,100,103,34,10,56,48,51,32,34,115,112,101,101,99,104,95,108,105,110,117,120,46,102,100,103,34,10,56,53,52,32,34,115,111,99,107,101,116,115,46,102,100,103,34,10,49,49,50,55,32,34,116,108,115,95,111,112,101,110,115,115,108,46,102,100,103,34,10,49,52,49,52,32,34,116,108,115,95,115,99,104,97,110,110,101,108,46,102,100,103,34,10,49,56,50,50,32,34,100,101,115,107,116,111,112,46,102,100,103,34,10,49,56,55,49,32,34,118,105,116,97,108,115,46,102,100,103,34,10,49,57,55,57,32,34,119,105,110,100,111,119,95,119,105,110,51,50,46,102,100,103,34,10,50,52,50,52,32,34,119,105,110,100,111,119,95,120,49,49,46,102,100,103,34,10,50,55,56,49,32,34,60,115,116,100,62,47,99,46,102,100,103,34,10,50,56,49,49,32,34,60,115,116,100,62,47,99,47,105,110,116,101,114,110,97,108,47,99,111,114,101,46,102,100,103,34,10,0};

// ---- exported functions (src/export.rs) ----
/* nemi_system_fdg.h: the C interface of the Fledge library nemi_system_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_system_fdg_keep() keeps it until nemi_system_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_SYSTEM_FDG_H
#define FLEDGE_NEMI_SYSTEM_FDG_H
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
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_int__void
#define FL_TYPE_fl_fn_ptr_int__void
typedef struct { void (*fn)(void *ctx, void *, int32_t); void *ctx; } fl_fn_ptr_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str__void
#define FL_TYPE_fl_fn_str_str__void
typedef struct { void (*fn)(void *ctx, fl_str, fl_str); void *ctx; } fl_fn_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int_int_str__void
#define FL_TYPE_fl_fn_int_int_int_str__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t, int32_t, fl_str); void *ctx; } fl_fn_int_int_int_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_int_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__int
#define FL_TYPE_fl_fn_int__int
typedef struct { int32_t (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_int_long__void
#define FL_TYPE_fl_fn_ptr_int_long__void
typedef struct { void (*fn)(void *ctx, void *, int32_t, int64_t); void *ctx; } fl_fn_ptr_int_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int_long__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_f32_f32_f32_f32_long_int__void
#define FL_TYPE_fl_fn_int_f32_f32_f32_f32_long_int__void
typedef struct { void (*fn)(void *ctx, int32_t, float, float, float, float, int64_t, int32_t); void *ctx; } fl_fn_int_f32_f32_f32_f32_long_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_f32_f32_f32_f32_long_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_int_int_int__void
#define FL_TYPE_fl_fn_ptr_int_int_int__void
typedef struct { void (*fn)(void *ctx, void *, int32_t, int32_t, int32_t); void *ctx; } fl_fn_ptr_int_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_str__void
#define FL_TYPE_fl_fn_int_str__void
typedef struct { void (*fn)(void *ctx, int32_t, fl_str); void *ctx; } fl_fn_int_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_bool
#define FL_TYPE_fl_arr_bool
typedef struct { bool *ptr; int64_t len; } fl_arr_bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_bool) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif

/* the library: nemi_system_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_SYSTEM_FDG_ABI_VERSION 1u
uint32_t nemi_system_fdg_abi_version(void); /* compare before calling the library */
void nemi_system_fdg_init(void);
void nemi_system_fdg_keep(void); /* what calls on this thread made so far stays until nemi_system_fdg_thread_end */
void nemi_system_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_system_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_system_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_system_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */

int64_t nemi_system_fdg_udp_open(int32_t port, int32_t family, bool loopback, bool broadcast);
bool nemi_system_fdg_udp_send(int64_t socket, bool v6, fl_arr_u8 to, void *data, int32_t size);
bool nemi_system_fdg_udp_broadcast(int64_t socket, bool v6, fl_arr_u8 to, void *data, int32_t size);
int32_t nemi_system_fdg_udp_recv(int64_t socket, fl_arr_u8 from, void *data, int32_t size);
int64_t nemi_system_fdg_tcp_connect(fl_arr_u8 to);
int32_t nemi_system_fdg_tcp_state(int64_t socket);
int32_t nemi_system_fdg_tcp_send(int64_t socket, void *data, int32_t size);
int32_t nemi_system_fdg_tcp_recv(int64_t socket, void *data, int32_t size);
int64_t nemi_system_fdg_tcp_listen(int32_t port, bool loopback);
int64_t nemi_system_fdg_tcp_accept(int64_t listener, fl_arr_u8 from);
void nemi_system_fdg_close(int64_t socket);
int32_t nemi_system_fdg_port(int64_t socket);
bool nemi_system_fdg_is_v6(int64_t socket);
int32_t nemi_system_fdg_family(fl_arr_u8 address);
int32_t nemi_system_fdg_size(fl_arr_u8 address);
int32_t nemi_system_fdg_text(fl_arr_u8 address, fl_arr_u8 a1);
int32_t nemi_system_fdg_resolve(fl_str host, int32_t port, bool prefer_v4, fl_arr_u8 a3);
bool nemi_system_fdg_ssl_available(void);
bool nemi_system_fdg_ssl_client(fl_arr_long row, fl_str host, bool verify, fl_str roots, fl_arr_str protocols, fl_fn_str__void told);
bool nemi_system_fdg_ssl_server(fl_arr_long row, fl_str certificate, fl_str key, fl_arr_str protocols, fl_arr_u8 kept, fl_fn_str__void told);
void nemi_system_fdg_ssl_close(fl_arr_long row);
void nemi_system_fdg_ssl_put(fl_arr_long row, void *data, int32_t size);
int32_t nemi_system_fdg_ssl_take(fl_arr_long row, void *room, int32_t size);
int32_t nemi_system_fdg_ssl_shake(fl_arr_long row, fl_fn_str__void told, fl_fn_str__void chosen);
int32_t nemi_system_fdg_ssl_write(fl_arr_long row, void *data, int64_t size, fl_fn_str__void told);
int32_t nemi_system_fdg_ssl_read(fl_arr_long row, void *room, int32_t size, fl_fn_str__void told);
bool nemi_system_fdg_schannel_client(fl_arr_long row, bool verify, fl_str roots, fl_fn_str__void told);
void nemi_system_fdg_schannel_close(fl_arr_long row);
int32_t nemi_system_fdg_schannel_shake(fl_arr_long row, fl_str host, fl_arr_str protocols, void *data, int32_t size, fl_fn_ptr_int__void send, fl_fn_str__void told, fl_fn_str__void chosen);
int32_t nemi_system_fdg_schannel_write(fl_arr_long row, void *data, int32_t size, fl_fn_ptr_int__void send, fl_fn_str__void told);
int32_t nemi_system_fdg_schannel_read(fl_arr_long row, fl_str host, void *data, int32_t size, fl_fn_ptr_int__void take, fl_fn_ptr_int__void send, fl_fn_str__void told, fl_fn_str__void chosen);
void nemi_system_fdg_v4l2_list(fl_fn_str_str__void found, fl_fn_int_int_int_str__void mode);
bool nemi_system_fdg_v4l2_start(fl_arr_long row, fl_str path, int32_t fps, fl_fn_int_int_int_str__void mode, fl_fn_int__int choose, fl_fn_str__void told);
bool nemi_system_fdg_v4l2_next(fl_arr_long row, fl_fn_ptr_int_long__void picture, fl_fn_str__void told);
void nemi_system_fdg_v4l2_stop(fl_arr_long row);
bool nemi_system_fdg_x11_open(fl_arr_long row, fl_arr_int wish, fl_str title);
int32_t nemi_system_fdg_x11_close(fl_arr_long row);
int32_t nemi_system_fdg_x11_events(fl_arr_long row, fl_fn_int_f32_f32_f32_f32_long_int__void tell, fl_fn_str__void typed);
int32_t nemi_system_fdg_x11_title(fl_arr_long row, fl_str title);
int32_t nemi_system_fdg_x11_fullscreen(fl_arr_long row, bool on);
bool nemi_system_fdg_x11_lock(fl_arr_long row, bool on);
bool nemi_system_fdg_x11_cursor(fl_arr_long row, fl_arr_u8 rgba, fl_arr_u8 bgra, int32_t width, int32_t height, int32_t x, int32_t y);
bool nemi_system_fdg_x11_gl_start(fl_arr_long row, bool whole);
int32_t nemi_system_fdg_x11_gl_show(fl_arr_long row);
int32_t nemi_system_fdg_x11_gl_stop(fl_arr_long row);
int32_t nemi_system_fdg_window_kind(int32_t i);
bool nemi_system_fdg_win32_open(fl_arr_long row, fl_arr_int wish, fl_str title, void *messages, bool scaled);
int32_t nemi_system_fdg_win32_events(fl_arr_long row);
int64_t nemi_system_fdg_win32_message(fl_arr_long row, int64_t own, int64_t kind, int64_t w, int64_t l, fl_fn_int_f32_f32_f32_f32_long_int__void tell, fl_fn_ptr_int_int_int__void shape);
bool nemi_system_fdg_win32_lock(fl_arr_long row, bool on);
bool nemi_system_fdg_win32_cursor(fl_arr_long row, fl_arr_u8 bgra, int32_t width, int32_t height, int32_t x, int32_t y);
bool nemi_system_fdg_win32_copy_text(fl_arr_long row, fl_str text);
bool nemi_system_fdg_win32_copy_png(fl_arr_long row, fl_arr_u8 file);
bool nemi_system_fdg_win32_browse(fl_str url);
int32_t nemi_system_fdg_win32_show(fl_arr_long row, int32_t mode, int32_t presence);
int32_t nemi_system_fdg_win32_close(fl_arr_long row);
int32_t nemi_system_fdg_win32_title(fl_arr_long row, fl_str text);
int32_t nemi_system_fdg_win32_wait(fl_arr_long row, int32_t milliseconds);
int32_t nemi_system_fdg_win32_gl_show(fl_arr_long row);
int32_t nemi_system_fdg_win32_measure(fl_arr_long row);
int32_t nemi_system_fdg_win32_fullscreen(fl_arr_long row, bool on);
int32_t nemi_system_fdg_win32_copied(fl_arr_long row, fl_fn_str__void told);
int32_t nemi_system_fdg_win32_complain(fl_str text);
int32_t nemi_system_fdg_win32_variable(fl_str name, fl_fn_str__void told);
int32_t nemi_system_fdg_win32_content(fl_fn_str__void told);
int32_t nemi_system_fdg_pads_find(fl_arr_long row, int64_t now, fl_fn_int_str__void found);
bool nemi_system_fdg_pads_read(fl_arr_long row, int32_t pad, fl_arr_bool buttons, fl_arr_f32 axes);
bool nemi_system_fdg_pads_motors(fl_arr_long row, int32_t pad, bool connected);
int32_t nemi_system_fdg_pads_shake(fl_arr_long row, int32_t pad, float low, float high);
bool nemi_system_fdg_xinput_read(fl_arr_long row, int32_t pad, int64_t now, fl_arr_bool buttons, fl_arr_f32 axes);
bool nemi_system_fdg_xinput_motors(fl_arr_long row);
int32_t nemi_system_fdg_xinput_shake(fl_arr_long row, int32_t pad, float low, float high);
int32_t nemi_system_fdg_memory(bool windows, fl_arr_long a1);
int32_t nemi_system_fdg_linux_release(fl_fn_str__void told);
int32_t nemi_system_fdg_windows_version(fl_fn_str__void told);
int32_t nemi_system_fdg_android_property(fl_str name, fl_fn_str__void told);
int32_t nemi_system_fdg_android_heat(fl_arr_long row);
bool nemi_system_fdg_speech_there(fl_str path);
bool nemi_system_fdg_speech_say(fl_arr_long running, fl_str text, fl_str language, bool interrupt);
int32_t nemi_system_fdg_speech_stop(fl_arr_long running);

#ifdef __cplusplus
}
#endif
#endif
static void fl_tramp0(void *self, tn_str * b0) {
	((void (*)(void *, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len });
}
static void fl_shim0(void *ctx, fl_str a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, tn_str *))*(void **)ctx)(ctx, tn_lib_str((a0).ptr, (a0).len));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp1(void *self, void * b0, int32_t b1) {
	((void (*)(void *, void *, int32_t))((void **)self)[1])(((void **)self)[2], (void *)(b0), (int32_t)(b1));
}
static void fl_shim1(void *ctx, void * a0, int32_t a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, void *, int32_t))*(void **)ctx)(ctx, (void *)(a0), (int32_t)(a1));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp2(void *self, tn_str * b0, tn_str * b1) {
	((void (*)(void *, fl_str, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len }, (fl_str){ tn_lib_cstr(b1), (b1)->len });
}
static void fl_shim2(void *ctx, fl_str a0, fl_str a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, tn_str *, tn_str *))*(void **)ctx)(ctx, tn_lib_str((a0).ptr, (a0).len), tn_lib_str((a1).ptr, (a1).len));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp3(void *self, int32_t b0, int32_t b1, int32_t b2, tn_str * b3) {
	((void (*)(void *, int32_t, int32_t, int32_t, fl_str))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (int32_t)(b1), (int32_t)(b2), (fl_str){ tn_lib_cstr(b3), (b3)->len });
}
static void fl_shim3(void *ctx, int32_t a0, int32_t a1, int32_t a2, fl_str a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, int32_t, int32_t, int32_t, tn_str *))*(void **)ctx)(ctx, (int32_t)(a0), (int32_t)(a1), (int32_t)(a2), tn_lib_str((a3).ptr, (a3).len));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static int32_t fl_tramp4(void *self, int32_t b0) {
	int32_t r = ((int32_t (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (int32_t)(r);
}
static int32_t fl_shim4(void *ctx, int32_t a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t x = ((int32_t (*)(void *, int32_t))*(void **)ctx)(ctx, (int32_t)(a0));
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
static void fl_tramp5(void *self, void * b0, int32_t b1, int64_t b2) {
	((void (*)(void *, void *, int32_t, int64_t))((void **)self)[1])(((void **)self)[2], (void *)(b0), (int32_t)(b1), (int64_t)(b2));
}
static void fl_shim5(void *ctx, void * a0, int32_t a1, int64_t a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, void *, int32_t, int64_t))*(void **)ctx)(ctx, (void *)(a0), (int32_t)(a1), (int64_t)(a2));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp6(void *self, int32_t b0, float b1, float b2, float b3, float b4, int64_t b5, int32_t b6) {
	((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (float)(b1), (float)(b2), (float)(b3), (float)(b4), (int64_t)(b5), (int32_t)(b6));
}
static void fl_shim6(void *ctx, int32_t a0, float a1, float a2, float a3, float a4, int64_t a5, int32_t a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)ctx)(ctx, (int32_t)(a0), (float)(a1), (float)(a2), (float)(a3), (float)(a4), (int64_t)(a5), (int32_t)(a6));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp7(void *self, void * b0, int32_t b1, int32_t b2, int32_t b3) {
	((void (*)(void *, void *, int32_t, int32_t, int32_t))((void **)self)[1])(((void **)self)[2], (void *)(b0), (int32_t)(b1), (int32_t)(b2), (int32_t)(b3));
}
static void fl_shim7(void *ctx, void * a0, int32_t a1, int32_t a2, int32_t a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, void *, int32_t, int32_t, int32_t))*(void **)ctx)(ctx, (void *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp8(void *self, int32_t b0, tn_str * b1) {
	((void (*)(void *, int32_t, fl_str))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (fl_str){ tn_lib_cstr(b1), (b1)->len });
}
static void fl_shim8(void *ctx, int32_t a0, fl_str a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, int32_t, tn_str *))*(void **)ctx)(ctx, (int32_t)(a0), tn_lib_str((a1).ptr, (a1).len));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int64_t nemi_system_fdg_udp_open(int32_t fl_a0, int32_t fl_a1, bool fl_a2, bool fl_a3) {
	tn_lib_frame fr;
	volatile int64_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		int64_t x = f_nemi_system_fdg_udp_open(q0, q1, q2, q3);
		tn_lib_ok();
		r = (int64_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_udp_send(int64_t fl_a0, bool fl_a1, fl_arr_u8 fl_a2, void *fl_a3, int32_t fl_a4) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		void * q3 = (void *)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		uint8_t x = f_nemi_system_fdg_udp_send(q0, q1, q2, q3, q4);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_udp_broadcast(int64_t fl_a0, bool fl_a1, fl_arr_u8 fl_a2, void *fl_a3, int32_t fl_a4) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		void * q3 = (void *)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		uint8_t x = f_nemi_system_fdg_udp_broadcast(q0, q1, q2, q3, q4);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_udp_recv(int64_t fl_a0, fl_arr_u8 fl_a1, void *fl_a2, int32_t fl_a3) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		void * q2 = (void *)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t x = f_nemi_system_fdg_udp_recv(q0, q1, q2, q3);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int64_t nemi_system_fdg_tcp_connect(fl_arr_u8 fl_a0) {
	tn_lib_frame fr;
	volatile int64_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		int64_t x = f_nemi_system_fdg_tcp_connect(q0);
		tn_lib_ok();
		r = (int64_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_tcp_state(int64_t fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		int32_t x = f_nemi_system_fdg_tcp_state(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_tcp_send(int64_t fl_a0, void *fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		void * q1 = (void *)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t x = f_nemi_system_fdg_tcp_send(q0, q1, q2);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_tcp_recv(int64_t fl_a0, void *fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		void * q1 = (void *)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t x = f_nemi_system_fdg_tcp_recv(q0, q1, q2);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int64_t nemi_system_fdg_tcp_listen(int32_t fl_a0, bool fl_a1) {
	tn_lib_frame fr;
	volatile int64_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		int64_t x = f_nemi_system_fdg_tcp_listen(q0, q1);
		tn_lib_ok();
		r = (int64_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int64_t nemi_system_fdg_tcp_accept(int64_t fl_a0, fl_arr_u8 fl_a1) {
	tn_lib_frame fr;
	volatile int64_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		int64_t x = f_nemi_system_fdg_tcp_accept(q0, q1);
		tn_lib_ok();
		r = (int64_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) void nemi_system_fdg_close(int64_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		f_nemi_system_fdg_close(q0);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_port(int64_t fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		int32_t x = f_nemi_system_fdg_port(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_is_v6(int64_t fl_a0) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		uint8_t x = f_nemi_system_fdg_is_v6(q0);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_family(fl_arr_u8 fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		int32_t x = f_nemi_system_fdg_family(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_size(fl_arr_u8 fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		int32_t x = f_nemi_system_fdg_size(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_text(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		int32_t x = f_nemi_system_fdg_text(q0, q1);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_resolve(fl_str fl_a0, int32_t fl_a1, bool fl_a2, fl_arr_u8 fl_a3) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t q1 = (int32_t)(fl_a1);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		int32_t x = f_nemi_system_fdg_resolve(q0, q1, q2, q3);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_ssl_available(void) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t x = f_nemi_system_fdg_ssl_available();
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_ssl_client(fl_arr_long fl_a0, fl_str fl_a1, bool fl_a2, fl_str fl_a3, fl_arr_str fl_a4, fl_fn_str__void fl_a5) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_str * q3 = tn_lib_str((fl_a3).ptr, (fl_a3).len);
		tn_arr * q4 = tn_lib_strs((fl_a4).ptr, (fl_a4).len);
		void * q5 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a5).fn, (fl_a5).ctx);
		uint8_t x = f_nemi_system_fdg_ssl_client(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_ssl_server(fl_arr_long fl_a0, fl_str fl_a1, fl_str fl_a2, fl_arr_str fl_a3, fl_arr_u8 fl_a4, fl_fn_str__void fl_a5) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		void * q5 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a5).fn, (fl_a5).ctx);
		uint8_t x = f_nemi_system_fdg_ssl_server(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) void nemi_system_fdg_ssl_close(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		f_nemi_system_fdg_ssl_close(q0);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_system_fdg_ssl_put(fl_arr_long fl_a0, void *fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		void * q1 = (void *)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		f_nemi_system_fdg_ssl_put(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_ssl_take(fl_arr_long fl_a0, void *fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		void * q1 = (void *)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t x = f_nemi_system_fdg_ssl_take(q0, q1, q2);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_ssl_shake(fl_arr_long fl_a0, fl_fn_str__void fl_a1, fl_fn_str__void fl_a2) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		void * q1 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a1).fn, (fl_a1).ctx);
		void * q2 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a2).fn, (fl_a2).ctx);
		int32_t x = f_nemi_system_fdg_ssl_shake(q0, q1, q2);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_ssl_write(fl_arr_long fl_a0, void *fl_a1, int64_t fl_a2, fl_fn_str__void fl_a3) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		void * q1 = (void *)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		void * q3 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a3).fn, (fl_a3).ctx);
		int32_t x = f_nemi_system_fdg_ssl_write(q0, q1, q2, q3);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_ssl_read(fl_arr_long fl_a0, void *fl_a1, int32_t fl_a2, fl_fn_str__void fl_a3) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		void * q1 = (void *)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		void * q3 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a3).fn, (fl_a3).ctx);
		int32_t x = f_nemi_system_fdg_ssl_read(q0, q1, q2, q3);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_schannel_client(fl_arr_long fl_a0, bool fl_a1, fl_str fl_a2, fl_fn_str__void fl_a3) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		void * q3 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a3).fn, (fl_a3).ctx);
		uint8_t x = f_nemi_system_fdg_schannel_client(q0, q1, q2, q3);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) void nemi_system_fdg_schannel_close(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		f_nemi_system_fdg_schannel_close(q0);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_schannel_shake(fl_arr_long fl_a0, fl_str fl_a1, fl_arr_str fl_a2, void *fl_a3, int32_t fl_a4, fl_fn_ptr_int__void fl_a5, fl_fn_str__void fl_a6, fl_fn_str__void fl_a7) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		void * q3 = (void *)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		void * q5 = tn_lib_closure((void *)fl_tramp1, (void *)(fl_a5).fn, (fl_a5).ctx);
		void * q6 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a6).fn, (fl_a6).ctx);
		void * q7 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a7).fn, (fl_a7).ctx);
		int32_t x = f_nemi_system_fdg_schannel_shake(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_schannel_write(fl_arr_long fl_a0, void *fl_a1, int32_t fl_a2, fl_fn_ptr_int__void fl_a3, fl_fn_str__void fl_a4) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		void * q1 = (void *)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		void * q3 = tn_lib_closure((void *)fl_tramp1, (void *)(fl_a3).fn, (fl_a3).ctx);
		void * q4 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a4).fn, (fl_a4).ctx);
		int32_t x = f_nemi_system_fdg_schannel_write(q0, q1, q2, q3, q4);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_schannel_read(fl_arr_long fl_a0, fl_str fl_a1, void *fl_a2, int32_t fl_a3, fl_fn_ptr_int__void fl_a4, fl_fn_ptr_int__void fl_a5, fl_fn_str__void fl_a6, fl_fn_str__void fl_a7) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		void * q2 = (void *)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		void * q4 = tn_lib_closure((void *)fl_tramp1, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp1, (void *)(fl_a5).fn, (fl_a5).ctx);
		void * q6 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a6).fn, (fl_a6).ctx);
		void * q7 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a7).fn, (fl_a7).ctx);
		int32_t x = f_nemi_system_fdg_schannel_read(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) void nemi_system_fdg_v4l2_list(fl_fn_str_str__void fl_a0, fl_fn_int_int_int_str__void fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = tn_lib_closure((void *)fl_tramp2, (void *)(fl_a0).fn, (fl_a0).ctx);
		void * q1 = tn_lib_closure((void *)fl_tramp3, (void *)(fl_a1).fn, (fl_a1).ctx);
		f_nemi_system_fdg_v4l2_list(q0, q1);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_system_fdg_v4l2_start(fl_arr_long fl_a0, fl_str fl_a1, int32_t fl_a2, fl_fn_int_int_int_str__void fl_a3, fl_fn_int__int fl_a4, fl_fn_str__void fl_a5) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		int32_t q2 = (int32_t)(fl_a2);
		void * q3 = tn_lib_closure((void *)fl_tramp3, (void *)(fl_a3).fn, (fl_a3).ctx);
		void * q4 = tn_lib_closure((void *)fl_tramp4, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a5).fn, (fl_a5).ctx);
		uint8_t x = f_nemi_system_fdg_v4l2_start(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_v4l2_next(fl_arr_long fl_a0, fl_fn_ptr_int_long__void fl_a1, fl_fn_str__void fl_a2) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		void * q1 = tn_lib_closure((void *)fl_tramp5, (void *)(fl_a1).fn, (fl_a1).ctx);
		void * q2 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a2).fn, (fl_a2).ctx);
		uint8_t x = f_nemi_system_fdg_v4l2_next(q0, q1, q2);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) void nemi_system_fdg_v4l2_stop(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		f_nemi_system_fdg_v4l2_stop(q0);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_system_fdg_x11_open(fl_arr_long fl_a0, fl_arr_int fl_a1, fl_str fl_a2) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		uint8_t x = f_nemi_system_fdg_x11_open(q0, q1, q2);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_x11_close(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t x = f_nemi_system_fdg_x11_close(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_x11_events(fl_arr_long fl_a0, fl_fn_int_f32_f32_f32_f32_long_int__void fl_a1, fl_fn_str__void fl_a2) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		void * q1 = tn_lib_closure((void *)fl_tramp6, (void *)(fl_a1).fn, (fl_a1).ctx);
		void * q2 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a2).fn, (fl_a2).ctx);
		int32_t x = f_nemi_system_fdg_x11_events(q0, q1, q2);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_x11_title(fl_arr_long fl_a0, fl_str fl_a1) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		int32_t x = f_nemi_system_fdg_x11_title(q0, q1);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_x11_fullscreen(fl_arr_long fl_a0, bool fl_a1) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		int32_t x = f_nemi_system_fdg_x11_fullscreen(q0, q1);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_x11_lock(fl_arr_long fl_a0, bool fl_a1) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		uint8_t x = f_nemi_system_fdg_x11_lock(q0, q1);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_x11_cursor(fl_arr_long fl_a0, fl_arr_u8 fl_a1, fl_arr_u8 fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		uint8_t x = f_nemi_system_fdg_x11_cursor(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_x11_gl_start(fl_arr_long fl_a0, bool fl_a1) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		uint8_t x = f_nemi_system_fdg_x11_gl_start(q0, q1);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_x11_gl_show(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t x = f_nemi_system_fdg_x11_gl_show(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_x11_gl_stop(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t x = f_nemi_system_fdg_x11_gl_stop(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_window_kind(int32_t fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t x = f_nemi_system_fdg_window_kind(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_win32_open(fl_arr_long fl_a0, fl_arr_int fl_a1, fl_str fl_a2, void *fl_a3, bool fl_a4) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		void * q3 = (void *)(fl_a3);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		uint8_t x = f_nemi_system_fdg_win32_open(q0, q1, q2, q3, q4);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_win32_events(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t x = f_nemi_system_fdg_win32_events(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int64_t nemi_system_fdg_win32_message(fl_arr_long fl_a0, int64_t fl_a1, int64_t fl_a2, int64_t fl_a3, int64_t fl_a4, fl_fn_int_f32_f32_f32_f32_long_int__void fl_a5, fl_fn_ptr_int_int_int__void fl_a6) {
	tn_lib_frame fr;
	volatile int64_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int64_t q1 = (int64_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		void * q5 = tn_lib_closure((void *)fl_tramp6, (void *)(fl_a5).fn, (fl_a5).ctx);
		void * q6 = tn_lib_closure((void *)fl_tramp7, (void *)(fl_a6).fn, (fl_a6).ctx);
		int64_t x = f_nemi_system_fdg_win32_message(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		r = (int64_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_win32_lock(fl_arr_long fl_a0, bool fl_a1) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		uint8_t x = f_nemi_system_fdg_win32_lock(q0, q1);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_win32_cursor(fl_arr_long fl_a0, fl_arr_u8 fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		uint8_t x = f_nemi_system_fdg_win32_cursor(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_win32_copy_text(fl_arr_long fl_a0, fl_str fl_a1) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		uint8_t x = f_nemi_system_fdg_win32_copy_text(q0, q1);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_win32_copy_png(fl_arr_long fl_a0, fl_arr_u8 fl_a1) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		uint8_t x = f_nemi_system_fdg_win32_copy_png(q0, q1);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_win32_browse(fl_str fl_a0) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t x = f_nemi_system_fdg_win32_browse(q0);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_win32_show(fl_arr_long fl_a0, int32_t fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t x = f_nemi_system_fdg_win32_show(q0, q1, q2);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_win32_close(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t x = f_nemi_system_fdg_win32_close(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_win32_title(fl_arr_long fl_a0, fl_str fl_a1) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		int32_t x = f_nemi_system_fdg_win32_title(q0, q1);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_win32_wait(fl_arr_long fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t q1 = (int32_t)(fl_a1);
		int32_t x = f_nemi_system_fdg_win32_wait(q0, q1);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_win32_gl_show(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t x = f_nemi_system_fdg_win32_gl_show(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_win32_measure(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t x = f_nemi_system_fdg_win32_measure(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_win32_fullscreen(fl_arr_long fl_a0, bool fl_a1) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		int32_t x = f_nemi_system_fdg_win32_fullscreen(q0, q1);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_win32_copied(fl_arr_long fl_a0, fl_fn_str__void fl_a1) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		void * q1 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a1).fn, (fl_a1).ctx);
		int32_t x = f_nemi_system_fdg_win32_copied(q0, q1);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_win32_complain(fl_str fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t x = f_nemi_system_fdg_win32_complain(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_win32_variable(fl_str fl_a0, fl_fn_str__void fl_a1) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		void * q1 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a1).fn, (fl_a1).ctx);
		int32_t x = f_nemi_system_fdg_win32_variable(q0, q1);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_win32_content(fl_fn_str__void fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a0).fn, (fl_a0).ctx);
		int32_t x = f_nemi_system_fdg_win32_content(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_pads_find(fl_arr_long fl_a0, int64_t fl_a1, fl_fn_int_str__void fl_a2) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int64_t q1 = (int64_t)(fl_a1);
		void * q2 = tn_lib_closure((void *)fl_tramp8, (void *)(fl_a2).fn, (fl_a2).ctx);
		int32_t x = f_nemi_system_fdg_pads_find(q0, q1, q2);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_pads_read(fl_arr_long fl_a0, int32_t fl_a1, fl_arr_bool fl_a2, fl_arr_f32 fl_a3) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(bool));
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(float));
		uint8_t x = f_nemi_system_fdg_pads_read(q0, q1, q2, q3);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_pads_motors(fl_arr_long fl_a0, int32_t fl_a1, bool fl_a2) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t q1 = (int32_t)(fl_a1);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		uint8_t x = f_nemi_system_fdg_pads_motors(q0, q1, q2);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_pads_shake(fl_arr_long fl_a0, int32_t fl_a1, float fl_a2, float fl_a3) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t q1 = (int32_t)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		int32_t x = f_nemi_system_fdg_pads_shake(q0, q1, q2, q3);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_xinput_read(fl_arr_long fl_a0, int32_t fl_a1, int64_t fl_a2, fl_arr_bool fl_a3, fl_arr_f32 fl_a4) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t q1 = (int32_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(bool));
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(float));
		uint8_t x = f_nemi_system_fdg_xinput_read(q0, q1, q2, q3, q4);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_xinput_motors(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		uint8_t x = f_nemi_system_fdg_xinput_motors(q0);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_xinput_shake(fl_arr_long fl_a0, int32_t fl_a1, float fl_a2, float fl_a3) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t q1 = (int32_t)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		int32_t x = f_nemi_system_fdg_xinput_shake(q0, q1, q2, q3);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_memory(bool fl_a0, fl_arr_long fl_a1) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q0 = (uint8_t)((fl_a0) != 0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		int32_t x = f_nemi_system_fdg_memory(q0, q1);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_linux_release(fl_fn_str__void fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a0).fn, (fl_a0).ctx);
		int32_t x = f_nemi_system_fdg_linux_release(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_windows_version(fl_fn_str__void fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a0).fn, (fl_a0).ctx);
		int32_t x = f_nemi_system_fdg_windows_version(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_android_property(fl_str fl_a0, fl_fn_str__void fl_a1) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		void * q1 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a1).fn, (fl_a1).ctx);
		int32_t x = f_nemi_system_fdg_android_property(q0, q1);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_android_heat(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t x = f_nemi_system_fdg_android_heat(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_speech_there(fl_str fl_a0) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t x = f_nemi_system_fdg_speech_there(q0);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) bool nemi_system_fdg_speech_say(fl_arr_long fl_a0, fl_str fl_a1, fl_str fl_a2, bool fl_a3) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		uint8_t x = f_nemi_system_fdg_speech_say(q0, q1, q2, q3);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_system_fdg_speech_stop(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t x = f_nemi_system_fdg_speech_stop(q0);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) uint32_t nemi_system_fdg_abi_version(void) { return 1u; }
__attribute__((visibility("default"))) void nemi_system_fdg_init(void) { tn_lib_init(); }
__attribute__((visibility("default"))) void nemi_system_fdg_keep(void) { tn_lib_keep(); }
__attribute__((visibility("default"))) void nemi_system_fdg_thread_end(void) { tn_lib_thread_end(); }
__attribute__((visibility("default"))) const char *nemi_system_fdg_error(void) { return tn_lib_error(); }
__attribute__((visibility("default"))) int32_t nemi_system_fdg_error_code(void) { return tn_lib_error_code(); }
__attribute__((visibility("default"))) void nemi_system_fdg_on_error(void (*h)(void *, const char *), void *ctx) { tn_lib_on_error(h, ctx); }
static void fl_globals(void) { f_0init7(); f_0init6(); f_0init3(); }
__attribute__((constructor)) static void fl_globals_set(void) { tn_lib_globals = fl_globals; }
extern const char nemi_system_fdg_files[];
__attribute__((constructor)) static void fl_files(void) { tn_lib_files = nemi_system_fdg_files; }
