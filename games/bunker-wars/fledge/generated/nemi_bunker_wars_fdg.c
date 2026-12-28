// Made by tools/fledge/generate.py from games/bunker-wars/fledge. Do not edit.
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


// std/math.c
// Native part of the module math: math.sin and math.cos of one value in one function, through one call of the
// system that gives both (src/inline.rs, `sincos`). Every mode calls these, so all give the same bits; on macOS
// they may differ from sin and cos alone in the last bit (spec/modules/math.md).
#include <math.h>
// fdg: inline
#ifdef __APPLE__
// const: a release build computes it once for the sin and the cos of one value
extern struct __double2 __sincos_stret(double) __attribute__((const));
extern struct __float2 __sincosf_stret(float) __attribute__((const));
static inline double fdg_math_sin2(double x) { return __sincos_stret(x).__sinval; }
static inline double fdg_math_cos2(double x) { return __sincos_stret(x).__cosval; }
static inline float fdg_math_sin2f(float x) { return __sincosf_stret(x).__sinval; }
static inline float fdg_math_cos2f(float x) { return __sincosf_stret(x).__cosval; }
#else
static inline double fdg_math_sin2(double x) { return sin(x); }
static inline double fdg_math_cos2(double x) { return cos(x); }
static inline float fdg_math_sin2f(float x) { return sinf(x); }
static inline float fdg_math_cos2f(float x) { return cosf(x); }
#endif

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
typedef struct S_1_BwPlan S_1_BwPlan;
typedef struct S_2_Free S_2_Free;
typedef struct S_3_Fix S_3_Fix;
typedef struct S_3_Float S_3_Float;
typedef struct S_0globals S_0globals;
typedef struct S_2_BwState__5 S_2_BwState__5;
typedef struct S_1_BwScene__6 S_1_BwScene__6;
typedef struct S_1_BwSpot__7 S_1_BwSpot__7;
typedef struct S_1_BwGun__8 S_1_BwGun__8;
typedef struct S_1_BwSide__9 S_1_BwSide__9;
typedef struct S_1_BwMarch__10 S_1_BwMarch__10;
typedef struct S_3_Flat__11 S_3_Flat__11;
typedef struct S_2_BwTimes__12 S_2_BwTimes__12;
typedef struct S_2_BwOrder__13 S_2_BwOrder__13;
typedef struct S_2_BwMind__14 S_2_BwMind__14;
typedef struct S_2_BwState__15 S_2_BwState__15;
typedef struct S_1_BwScene__16 S_1_BwScene__16;
typedef struct S_1_BwSpot__17 S_1_BwSpot__17;
typedef struct S_1_BwGun__18 S_1_BwGun__18;
typedef struct S_1_BwSide__19 S_1_BwSide__19;
typedef struct S_1_BwMarch__20 S_1_BwMarch__20;
typedef struct S_3_Flat__21 S_3_Flat__21;
typedef struct S_2_BwTimes__22 S_2_BwTimes__22;
typedef struct S_2_BwOrder__23 S_2_BwOrder__23;
typedef struct S_2_BwMind__24 S_2_BwMind__24;
typedef struct S_1_Ways__25 S_1_Ways__25;
typedef struct S_1_Battle__26 S_1_Battle__26;
typedef struct S_2_Think__27 S_2_Think__27;
typedef struct S_1_Ways__28 S_1_Ways__28;
typedef struct S_1_Battle__29 S_1_Battle__29;
typedef struct S_2_Think__30 S_2_Think__30;
typedef struct S_2_Ranks__31 S_2_Ranks__31;
typedef struct S_2_Rank__32 S_2_Rank__32;
typedef struct S_2_Ranks__33 S_2_Ranks__33;
typedef struct S_2_Rank__34 S_2_Rank__34;
typedef struct S_2_Source__35 S_2_Source__35;
typedef struct S_1_Spread__36 S_1_Spread__36;
typedef struct S_2_Source__37 S_2_Source__37;
typedef struct S_1_Spread__38 S_1_Spread__38;
typedef struct S_2_Hill__39 S_2_Hill__39;
typedef struct S_2_Hill__40 S_2_Hill__40;
typedef struct { int32_t tag; } tn_enum;
struct S_1_BwPlan { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_BwPlan) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwPlan, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwPlan, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwPlan, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwPlan, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwPlan, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwPlan, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwPlan, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwPlan, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwPlan, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwPlan, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwPlan, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwPlan, f11) == 44, "layout");
_Static_assert(sizeof(struct S_1_BwPlan) == 48, "layout");
#endif
static inline S_1_BwPlan *B_S_1_BwPlan(S_1_BwPlan v) { S_1_BwPlan *p = tn_alloc(sizeof(S_1_BwPlan)); *p = v; return p; }
static inline S_1_BwPlan *BI_S_1_BwPlan(S_1_BwPlan v, tn_side *s) { S_1_BwPlan *p = tn_alloc_in(s, sizeof(S_1_BwPlan)); *p = v; return p; }
struct S_3_Fix { int64_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_3_Fix) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Fix, f0) == 0, "layout");
_Static_assert(sizeof(struct S_3_Fix) == 8, "layout");
#endif
static inline S_3_Fix *B_S_3_Fix(S_3_Fix v) { S_3_Fix *p = tn_alloc(sizeof(S_3_Fix)); *p = v; return p; }
static inline S_3_Fix *BI_S_3_Fix(S_3_Fix v, tn_side *s) { S_3_Fix *p = tn_alloc_in(s, sizeof(S_3_Fix)); *p = v; return p; }
struct S_3_Float { double f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_3_Float) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Float, f0) == 0, "layout");
_Static_assert(sizeof(struct S_3_Float) == 8, "layout");
#endif
static inline S_3_Float *B_S_3_Float(S_3_Float v) { S_3_Float *p = tn_alloc(sizeof(S_3_Float)); *p = v; return p; }
static inline S_3_Float *BI_S_3_Float(S_3_Float v, tn_side *s) { S_3_Float *p = tn_alloc_in(s, sizeof(S_3_Float)); *p = v; return p; }
struct S_2_BwState__5 { S_3_Fix f0; S_3_Fix f1; S_3_Fix f2; S_3_Fix f3; S_3_Fix f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_BwState__5) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__5, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__5, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__5, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__5, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__5, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__5, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__5, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__5, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__5, f8) == 52, "layout");
_Static_assert(sizeof(struct S_2_BwState__5) == 56, "layout");
#endif
static inline S_2_BwState__5 *B_S_2_BwState__5(S_2_BwState__5 v) { S_2_BwState__5 *p = tn_alloc(sizeof(S_2_BwState__5)); *p = v; return p; }
static inline S_2_BwState__5 *BI_S_2_BwState__5(S_2_BwState__5 v, tn_side *s) { S_2_BwState__5 *p = tn_alloc_in(s, sizeof(S_2_BwState__5)); *p = v; return p; }
struct S_1_BwScene__6 { S_3_Fix f0; S_3_Fix f1; S_3_Fix f2; int32_t f3; int32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_BwScene__6) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwScene__6, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwScene__6, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwScene__6, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwScene__6, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwScene__6, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwScene__6, f5) == 32, "layout");
_Static_assert(sizeof(struct S_1_BwScene__6) == 40, "layout");
#endif
static inline S_1_BwScene__6 *B_S_1_BwScene__6(S_1_BwScene__6 v) { S_1_BwScene__6 *p = tn_alloc(sizeof(S_1_BwScene__6)); *p = v; return p; }
static inline S_1_BwScene__6 *BI_S_1_BwScene__6(S_1_BwScene__6 v, tn_side *s) { S_1_BwScene__6 *p = tn_alloc_in(s, sizeof(S_1_BwScene__6)); *p = v; return p; }
struct S_1_BwSpot__7 { S_3_Fix f0; S_3_Fix f1; S_3_Fix f2; S_3_Fix f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_BwSpot__7) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__7, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__7, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__7, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__7, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__7, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__7, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__7, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__7, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__7, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__7, f9) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__7, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__7, f11) == 60, "layout");
_Static_assert(sizeof(struct S_1_BwSpot__7) == 64, "layout");
#endif
static inline S_1_BwSpot__7 *B_S_1_BwSpot__7(S_1_BwSpot__7 v) { S_1_BwSpot__7 *p = tn_alloc(sizeof(S_1_BwSpot__7)); *p = v; return p; }
static inline S_1_BwSpot__7 *BI_S_1_BwSpot__7(S_1_BwSpot__7 v, tn_side *s) { S_1_BwSpot__7 *p = tn_alloc_in(s, sizeof(S_1_BwSpot__7)); *p = v; return p; }
struct S_1_BwGun__8 { S_3_Fix f0; S_3_Fix f1; S_3_Fix f2; S_3_Fix f3; int32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_BwGun__8) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwGun__8, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwGun__8, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwGun__8, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwGun__8, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwGun__8, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwGun__8, f5) == 36, "layout");
_Static_assert(sizeof(struct S_1_BwGun__8) == 40, "layout");
#endif
static inline S_1_BwGun__8 *B_S_1_BwGun__8(S_1_BwGun__8 v) { S_1_BwGun__8 *p = tn_alloc(sizeof(S_1_BwGun__8)); *p = v; return p; }
static inline S_1_BwGun__8 *BI_S_1_BwGun__8(S_1_BwGun__8 v, tn_side *s) { S_1_BwGun__8 *p = tn_alloc_in(s, sizeof(S_1_BwGun__8)); *p = v; return p; }
struct S_1_BwSide__9 { S_3_Fix f0; S_3_Fix f1; S_3_Fix f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_BwSide__9) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__9, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__9, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__9, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__9, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__9, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__9, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__9, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__9, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__9, f8) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__9, f9) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__9, f10) == 52, "layout");
_Static_assert(sizeof(struct S_1_BwSide__9) == 56, "layout");
#endif
static inline S_1_BwSide__9 *B_S_1_BwSide__9(S_1_BwSide__9 v) { S_1_BwSide__9 *p = tn_alloc(sizeof(S_1_BwSide__9)); *p = v; return p; }
static inline S_1_BwSide__9 *BI_S_1_BwSide__9(S_1_BwSide__9 v, tn_side *s) { S_1_BwSide__9 *p = tn_alloc_in(s, sizeof(S_1_BwSide__9)); *p = v; return p; }
struct S_1_BwMarch__10 { S_3_Fix f0; S_3_Fix f1; S_3_Fix f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_BwMarch__10) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__10, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__10, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__10, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__10, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__10, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__10, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__10, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__10, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__10, f8) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__10, f9) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__10, f10) == 52, "layout");
_Static_assert(sizeof(struct S_1_BwMarch__10) == 56, "layout");
#endif
static inline S_1_BwMarch__10 *B_S_1_BwMarch__10(S_1_BwMarch__10 v) { S_1_BwMarch__10 *p = tn_alloc(sizeof(S_1_BwMarch__10)); *p = v; return p; }
static inline S_1_BwMarch__10 *BI_S_1_BwMarch__10(S_1_BwMarch__10 v, tn_side *s) { S_1_BwMarch__10 *p = tn_alloc_in(s, sizeof(S_1_BwMarch__10)); *p = v; return p; }
struct S_3_Flat__11 { S_3_Fix f0; S_3_Fix f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_3_Flat__11) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Flat__11, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Flat__11, f1) == 8, "layout");
_Static_assert(sizeof(struct S_3_Flat__11) == 16, "layout");
#endif
static inline S_3_Flat__11 *B_S_3_Flat__11(S_3_Flat__11 v) { S_3_Flat__11 *p = tn_alloc(sizeof(S_3_Flat__11)); *p = v; return p; }
static inline S_3_Flat__11 *BI_S_3_Flat__11(S_3_Flat__11 v, tn_side *s) { S_3_Flat__11 *p = tn_alloc_in(s, sizeof(S_3_Flat__11)); *p = v; return p; }
struct S_2_BwTimes__12 { S_3_Fix f0; S_3_Fix f1; S_3_Fix f2; S_3_Fix f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_BwTimes__12) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwTimes__12, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwTimes__12, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwTimes__12, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwTimes__12, f3) == 24, "layout");
_Static_assert(sizeof(struct S_2_BwTimes__12) == 32, "layout");
#endif
static inline S_2_BwTimes__12 *B_S_2_BwTimes__12(S_2_BwTimes__12 v) { S_2_BwTimes__12 *p = tn_alloc(sizeof(S_2_BwTimes__12)); *p = v; return p; }
static inline S_2_BwTimes__12 *BI_S_2_BwTimes__12(S_2_BwTimes__12 v, tn_side *s) { S_2_BwTimes__12 *p = tn_alloc_in(s, sizeof(S_2_BwTimes__12)); *p = v; return p; }
struct S_2_BwOrder__13 { S_3_Fix f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_BwOrder__13) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwOrder__13, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwOrder__13, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwOrder__13, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwOrder__13, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwOrder__13, f4) == 20, "layout");
_Static_assert(sizeof(struct S_2_BwOrder__13) == 24, "layout");
#endif
static inline S_2_BwOrder__13 *B_S_2_BwOrder__13(S_2_BwOrder__13 v) { S_2_BwOrder__13 *p = tn_alloc(sizeof(S_2_BwOrder__13)); *p = v; return p; }
static inline S_2_BwOrder__13 *BI_S_2_BwOrder__13(S_2_BwOrder__13 v, tn_side *s) { S_2_BwOrder__13 *p = tn_alloc_in(s, sizeof(S_2_BwOrder__13)); *p = v; return p; }
struct S_2_BwState__15 { S_3_Float f0; S_3_Float f1; S_3_Float f2; S_3_Float f3; S_3_Float f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_BwState__15) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__15, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__15, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__15, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__15, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__15, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__15, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__15, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__15, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwState__15, f8) == 52, "layout");
_Static_assert(sizeof(struct S_2_BwState__15) == 56, "layout");
#endif
static inline S_2_BwState__15 *B_S_2_BwState__15(S_2_BwState__15 v) { S_2_BwState__15 *p = tn_alloc(sizeof(S_2_BwState__15)); *p = v; return p; }
static inline S_2_BwState__15 *BI_S_2_BwState__15(S_2_BwState__15 v, tn_side *s) { S_2_BwState__15 *p = tn_alloc_in(s, sizeof(S_2_BwState__15)); *p = v; return p; }
struct S_1_BwScene__16 { S_3_Float f0; S_3_Float f1; S_3_Float f2; int32_t f3; int32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_BwScene__16) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwScene__16, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwScene__16, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwScene__16, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwScene__16, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwScene__16, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwScene__16, f5) == 32, "layout");
_Static_assert(sizeof(struct S_1_BwScene__16) == 40, "layout");
#endif
static inline S_1_BwScene__16 *B_S_1_BwScene__16(S_1_BwScene__16 v) { S_1_BwScene__16 *p = tn_alloc(sizeof(S_1_BwScene__16)); *p = v; return p; }
static inline S_1_BwScene__16 *BI_S_1_BwScene__16(S_1_BwScene__16 v, tn_side *s) { S_1_BwScene__16 *p = tn_alloc_in(s, sizeof(S_1_BwScene__16)); *p = v; return p; }
struct S_1_BwSpot__17 { S_3_Float f0; S_3_Float f1; S_3_Float f2; S_3_Float f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_BwSpot__17) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__17, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__17, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__17, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__17, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__17, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__17, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__17, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__17, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__17, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__17, f9) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__17, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSpot__17, f11) == 60, "layout");
_Static_assert(sizeof(struct S_1_BwSpot__17) == 64, "layout");
#endif
static inline S_1_BwSpot__17 *B_S_1_BwSpot__17(S_1_BwSpot__17 v) { S_1_BwSpot__17 *p = tn_alloc(sizeof(S_1_BwSpot__17)); *p = v; return p; }
static inline S_1_BwSpot__17 *BI_S_1_BwSpot__17(S_1_BwSpot__17 v, tn_side *s) { S_1_BwSpot__17 *p = tn_alloc_in(s, sizeof(S_1_BwSpot__17)); *p = v; return p; }
struct S_1_BwGun__18 { S_3_Float f0; S_3_Float f1; S_3_Float f2; S_3_Float f3; int32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_BwGun__18) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwGun__18, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwGun__18, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwGun__18, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwGun__18, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwGun__18, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwGun__18, f5) == 36, "layout");
_Static_assert(sizeof(struct S_1_BwGun__18) == 40, "layout");
#endif
static inline S_1_BwGun__18 *B_S_1_BwGun__18(S_1_BwGun__18 v) { S_1_BwGun__18 *p = tn_alloc(sizeof(S_1_BwGun__18)); *p = v; return p; }
static inline S_1_BwGun__18 *BI_S_1_BwGun__18(S_1_BwGun__18 v, tn_side *s) { S_1_BwGun__18 *p = tn_alloc_in(s, sizeof(S_1_BwGun__18)); *p = v; return p; }
struct S_1_BwSide__19 { S_3_Float f0; S_3_Float f1; S_3_Float f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_BwSide__19) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__19, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__19, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__19, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__19, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__19, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__19, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__19, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__19, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__19, f8) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__19, f9) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwSide__19, f10) == 52, "layout");
_Static_assert(sizeof(struct S_1_BwSide__19) == 56, "layout");
#endif
static inline S_1_BwSide__19 *B_S_1_BwSide__19(S_1_BwSide__19 v) { S_1_BwSide__19 *p = tn_alloc(sizeof(S_1_BwSide__19)); *p = v; return p; }
static inline S_1_BwSide__19 *BI_S_1_BwSide__19(S_1_BwSide__19 v, tn_side *s) { S_1_BwSide__19 *p = tn_alloc_in(s, sizeof(S_1_BwSide__19)); *p = v; return p; }
struct S_1_BwMarch__20 { S_3_Float f0; S_3_Float f1; S_3_Float f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_BwMarch__20) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__20, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__20, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__20, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__20, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__20, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__20, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__20, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__20, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__20, f8) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__20, f9) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_1_BwMarch__20, f10) == 52, "layout");
_Static_assert(sizeof(struct S_1_BwMarch__20) == 56, "layout");
#endif
static inline S_1_BwMarch__20 *B_S_1_BwMarch__20(S_1_BwMarch__20 v) { S_1_BwMarch__20 *p = tn_alloc(sizeof(S_1_BwMarch__20)); *p = v; return p; }
static inline S_1_BwMarch__20 *BI_S_1_BwMarch__20(S_1_BwMarch__20 v, tn_side *s) { S_1_BwMarch__20 *p = tn_alloc_in(s, sizeof(S_1_BwMarch__20)); *p = v; return p; }
struct S_3_Flat__21 { S_3_Float f0; S_3_Float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_3_Flat__21) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Flat__21, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_3_Flat__21, f1) == 8, "layout");
_Static_assert(sizeof(struct S_3_Flat__21) == 16, "layout");
#endif
static inline S_3_Flat__21 *B_S_3_Flat__21(S_3_Flat__21 v) { S_3_Flat__21 *p = tn_alloc(sizeof(S_3_Flat__21)); *p = v; return p; }
static inline S_3_Flat__21 *BI_S_3_Flat__21(S_3_Flat__21 v, tn_side *s) { S_3_Flat__21 *p = tn_alloc_in(s, sizeof(S_3_Flat__21)); *p = v; return p; }
struct S_2_BwTimes__22 { S_3_Float f0; S_3_Float f1; S_3_Float f2; S_3_Float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_BwTimes__22) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwTimes__22, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwTimes__22, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwTimes__22, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwTimes__22, f3) == 24, "layout");
_Static_assert(sizeof(struct S_2_BwTimes__22) == 32, "layout");
#endif
static inline S_2_BwTimes__22 *B_S_2_BwTimes__22(S_2_BwTimes__22 v) { S_2_BwTimes__22 *p = tn_alloc(sizeof(S_2_BwTimes__22)); *p = v; return p; }
static inline S_2_BwTimes__22 *BI_S_2_BwTimes__22(S_2_BwTimes__22 v, tn_side *s) { S_2_BwTimes__22 *p = tn_alloc_in(s, sizeof(S_2_BwTimes__22)); *p = v; return p; }
struct S_2_BwOrder__23 { S_3_Float f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_BwOrder__23) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwOrder__23, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwOrder__23, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwOrder__23, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwOrder__23, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwOrder__23, f4) == 20, "layout");
_Static_assert(sizeof(struct S_2_BwOrder__23) == 24, "layout");
#endif
static inline S_2_BwOrder__23 *B_S_2_BwOrder__23(S_2_BwOrder__23 v) { S_2_BwOrder__23 *p = tn_alloc(sizeof(S_2_BwOrder__23)); *p = v; return p; }
static inline S_2_BwOrder__23 *BI_S_2_BwOrder__23(S_2_BwOrder__23 v, tn_side *s) { S_2_BwOrder__23 *p = tn_alloc_in(s, sizeof(S_2_BwOrder__23)); *p = v; return p; }
struct S_2_Rank__32 { S_3_Fix f2; int32_t f0; int32_t f1; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_Rank__32) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Rank__32, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Rank__32, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Rank__32, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Rank__32, f3) == 16, "layout");
_Static_assert(sizeof(struct S_2_Rank__32) == 24, "layout");
#endif
static inline S_2_Rank__32 *B_S_2_Rank__32(S_2_Rank__32 v) { S_2_Rank__32 *p = tn_alloc(sizeof(S_2_Rank__32)); *p = v; return p; }
static inline S_2_Rank__32 *BI_S_2_Rank__32(S_2_Rank__32 v, tn_side *s) { S_2_Rank__32 *p = tn_alloc_in(s, sizeof(S_2_Rank__32)); *p = v; return p; }
struct S_2_Rank__34 { S_3_Float f2; int32_t f0; int32_t f1; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_Rank__34) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Rank__34, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Rank__34, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Rank__34, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Rank__34, f3) == 16, "layout");
_Static_assert(sizeof(struct S_2_Rank__34) == 24, "layout");
#endif
static inline S_2_Rank__34 *B_S_2_Rank__34(S_2_Rank__34 v) { S_2_Rank__34 *p = tn_alloc(sizeof(S_2_Rank__34)); *p = v; return p; }
static inline S_2_Rank__34 *BI_S_2_Rank__34(S_2_Rank__34 v, tn_side *s) { S_2_Rank__34 *p = tn_alloc_in(s, sizeof(S_2_Rank__34)); *p = v; return p; }
struct S_2_Source__35 { S_3_Fix f2; int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_Source__35) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Source__35, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Source__35, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Source__35, f1) == 12, "layout");
_Static_assert(sizeof(struct S_2_Source__35) == 16, "layout");
#endif
static inline S_2_Source__35 *B_S_2_Source__35(S_2_Source__35 v) { S_2_Source__35 *p = tn_alloc(sizeof(S_2_Source__35)); *p = v; return p; }
static inline S_2_Source__35 *BI_S_2_Source__35(S_2_Source__35 v, tn_side *s) { S_2_Source__35 *p = tn_alloc_in(s, sizeof(S_2_Source__35)); *p = v; return p; }
struct S_1_Spread__36 { S_3_Fix f0; S_3_Fix f1; S_3_Fix f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_Spread__36) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Spread__36, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Spread__36, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Spread__36, f2) == 16, "layout");
_Static_assert(sizeof(struct S_1_Spread__36) == 24, "layout");
#endif
static inline S_1_Spread__36 *B_S_1_Spread__36(S_1_Spread__36 v) { S_1_Spread__36 *p = tn_alloc(sizeof(S_1_Spread__36)); *p = v; return p; }
static inline S_1_Spread__36 *BI_S_1_Spread__36(S_1_Spread__36 v, tn_side *s) { S_1_Spread__36 *p = tn_alloc_in(s, sizeof(S_1_Spread__36)); *p = v; return p; }
struct S_2_Source__37 { S_3_Float f2; int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_Source__37) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Source__37, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Source__37, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Source__37, f1) == 12, "layout");
_Static_assert(sizeof(struct S_2_Source__37) == 16, "layout");
#endif
static inline S_2_Source__37 *B_S_2_Source__37(S_2_Source__37 v) { S_2_Source__37 *p = tn_alloc(sizeof(S_2_Source__37)); *p = v; return p; }
static inline S_2_Source__37 *BI_S_2_Source__37(S_2_Source__37 v, tn_side *s) { S_2_Source__37 *p = tn_alloc_in(s, sizeof(S_2_Source__37)); *p = v; return p; }
struct S_1_Spread__38 { S_3_Float f0; S_3_Float f1; S_3_Float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_Spread__38) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Spread__38, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Spread__38, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Spread__38, f2) == 16, "layout");
_Static_assert(sizeof(struct S_1_Spread__38) == 24, "layout");
#endif
static inline S_1_Spread__38 *B_S_1_Spread__38(S_1_Spread__38 v) { S_1_Spread__38 *p = tn_alloc(sizeof(S_1_Spread__38)); *p = v; return p; }
static inline S_1_Spread__38 *BI_S_1_Spread__38(S_1_Spread__38 v, tn_side *s) { S_1_Spread__38 *p = tn_alloc_in(s, sizeof(S_1_Spread__38)); *p = v; return p; }
struct S_2_Hill__39 { S_3_Fix f0; S_3_Fix f1; S_3_Fix f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_Hill__39) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Hill__39, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Hill__39, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Hill__39, f2) == 16, "layout");
_Static_assert(sizeof(struct S_2_Hill__39) == 24, "layout");
#endif
static inline S_2_Hill__39 *B_S_2_Hill__39(S_2_Hill__39 v) { S_2_Hill__39 *p = tn_alloc(sizeof(S_2_Hill__39)); *p = v; return p; }
static inline S_2_Hill__39 *BI_S_2_Hill__39(S_2_Hill__39 v, tn_side *s) { S_2_Hill__39 *p = tn_alloc_in(s, sizeof(S_2_Hill__39)); *p = v; return p; }
struct S_2_Hill__40 { S_3_Float f0; S_3_Float f1; S_3_Float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_Hill__40) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Hill__40, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Hill__40, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Hill__40, f2) == 16, "layout");
_Static_assert(sizeof(struct S_2_Hill__40) == 24, "layout");
#endif
static inline S_2_Hill__40 *B_S_2_Hill__40(S_2_Hill__40 v) { S_2_Hill__40 *p = tn_alloc(sizeof(S_2_Hill__40)); *p = v; return p; }
static inline S_2_Hill__40 *BI_S_2_Hill__40(S_2_Hill__40 v, tn_side *s) { S_2_Hill__40 *p = tn_alloc_in(s, sizeof(S_2_Hill__40)); *p = v; return p; }
typedef struct { int32_t tag; S_3_Fix v0_0; S_3_Float v1_0; } E0;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E0) == 24, "layout");
_Static_assert(__builtin_offsetof(E0, v0_0) == 8, "layout");
_Static_assert(__builtin_offsetof(E0, v1_0) == 16, "layout");
#endif
static inline E0 *B_E0(E0 v) { E0 *p = tn_alloc(sizeof(E0)); *p = v; return p; }
static inline E0 *BI_E0(E0 v, tn_side *s) { E0 *p = tn_alloc_in(s, sizeof(E0)); *p = v; return p; }
typedef struct { int32_t tag; S_2_Rank__32 v0_0; } E2;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E2) == 32, "layout");
_Static_assert(__builtin_offsetof(E2, v0_0) == 8, "layout");
#endif
static inline E2 *B_E2(E2 v) { E2 *p = tn_alloc(sizeof(E2)); *p = v; return p; }
static inline E2 *BI_E2(E2 v, tn_side *s) { E2 *p = tn_alloc_in(s, sizeof(E2)); *p = v; return p; }
typedef struct { int32_t tag; S_2_Rank__34 v0_0; } E3;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E3) == 32, "layout");
_Static_assert(__builtin_offsetof(E3, v0_0) == 8, "layout");
#endif
static inline E3 *B_E3(E3 v) { E3 *p = tn_alloc(sizeof(E3)); *p = v; return p; }
static inline E3 *BI_E3(E3 v, tn_side *s) { E3 *p = tn_alloc_in(s, sizeof(E3)); *p = v; return p; }
struct S_2_Free { tn_arr * f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_Free) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Free, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Free, f1) == 8, "layout");
#endif
struct S_0globals { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_0globals) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f4) == 32, "layout");
#endif
struct S_2_BwMind__14 { S_3_Fix f0; S_3_Fix f1; S_3_Fix f2; S_3_Fix f3; S_3_Fix f4; S_3_Fix f5; S_3_Fix f6; S_3_Fix f7; S_3_Fix f8; S_3_Fix f9; S_3_Fix f10; S_3_Fix f11; S_3_Fix f12; S_3_Fix f13; int32_t f14; int32_t f15; int32_t f16; int32_t f17; int32_t f18; int32_t f19; int32_t f20; int32_t f21; int32_t f22; int32_t f23; int32_t f24; int32_t f25; int32_t f26; int32_t f27; int32_t f28; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_BwMind__14) + 7) / 8 == 22, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f15) == 116, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f16) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f17) == 124, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f18) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f19) == 132, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f20) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f21) == 140, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f22) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f23) == 148, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f24) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f25) == 156, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f26) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f27) == 164, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__14, f28) == 168, "layout");
#endif
struct S_2_BwMind__24 { S_3_Float f0; S_3_Float f1; S_3_Float f2; S_3_Float f3; S_3_Float f4; S_3_Float f5; S_3_Float f6; S_3_Float f7; S_3_Float f8; S_3_Float f9; S_3_Float f10; S_3_Float f11; S_3_Float f12; S_3_Float f13; int32_t f14; int32_t f15; int32_t f16; int32_t f17; int32_t f18; int32_t f19; int32_t f20; int32_t f21; int32_t f22; int32_t f23; int32_t f24; int32_t f25; int32_t f26; int32_t f27; int32_t f28; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_BwMind__24) + 7) / 8 == 22, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f15) == 116, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f16) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f17) == 124, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f18) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f19) == 132, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f20) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f21) == 140, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f22) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f23) == 148, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f24) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f25) == 156, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f26) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f27) == 164, "layout");
_Static_assert(__builtin_offsetof(struct S_2_BwMind__24, f28) == 168, "layout");
#endif
struct S_1_Ways__25 { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_Ways__25) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Ways__25, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Ways__25, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Ways__25, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Ways__25, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Ways__25, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Ways__25, f5) == 40, "layout");
struct S_1_Battle__26 { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; S_1_Ways__25 * f5; tn_arr * f6; S_3_Fix f9; S_3_Fix f10; S_3_Fix f11; int32_t f7; int32_t f8; uint8_t f12; };
_Static_assert((sizeof(struct S_1_Battle__26) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f9) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f10) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f11) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f7) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f8) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__26, f12) == 88, "layout");
#else
struct S_1_Battle__26 { S_3_Fix f9; S_3_Fix f10; S_3_Fix f11; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; S_1_Ways__25 * f5; tn_arr * f6; int32_t f7; int32_t f8; uint8_t f12; };
#endif
struct S_2_Think__27 { S_1_Battle__26 * f0; S_2_BwMind__14 * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_Think__27) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__27, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__27, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__27, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__27, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__27, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__27, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__27, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__27, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__27, f8) == 64, "layout");
#endif
struct S_1_Ways__28 { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_1_Ways__28) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Ways__28, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Ways__28, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Ways__28, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Ways__28, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Ways__28, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Ways__28, f5) == 40, "layout");
struct S_1_Battle__29 { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; S_1_Ways__28 * f5; tn_arr * f6; S_3_Float f9; S_3_Float f10; S_3_Float f11; int32_t f7; int32_t f8; uint8_t f12; };
_Static_assert((sizeof(struct S_1_Battle__29) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f9) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f10) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f11) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f7) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f8) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Battle__29, f12) == 88, "layout");
#else
struct S_1_Battle__29 { S_3_Float f9; S_3_Float f10; S_3_Float f11; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; S_1_Ways__28 * f5; tn_arr * f6; int32_t f7; int32_t f8; uint8_t f12; };
#endif
struct S_2_Think__30 { S_1_Battle__29 * f0; S_2_BwMind__24 * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_Think__30) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__30, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__30, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__30, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__30, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__30, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__30, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__30, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__30, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Think__30, f8) == 64, "layout");
#endif
struct S_2_Ranks__31 { tn_arr * f0; tn_arr * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_Ranks__31) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Ranks__31, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Ranks__31, f1) == 8, "layout");
#endif
struct S_2_Ranks__33 { tn_arr * f0; tn_arr * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_Ranks__33) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Ranks__33, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Ranks__33, f1) == 8, "layout");
#endif
static const struct { int32_t len; char d[10]; } names0 = { 9, { 70,105,120,32,70,108,111,97,116,0 } };
static const struct { int32_t len; char d[10]; } names1 = { 9, { 115,111,109,101,32,110,111,110,101,0 } };
typedef struct { int32_t tag; tn_arr * f0; } V1_0;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V1_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V1_0, f0) == 8, "layout");
#endif
static const struct { int32_t len; char d[10]; } names2 = { 9, { 115,111,109,101,32,110,111,110,101,0 } };
static const struct { int32_t len; char d[10]; } names3 = { 9, { 115,111,109,101,32,110,111,110,101,0 } };
static const tn_enum tags[] = { {0}, {1} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern double x_sin(double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sin") __attribute__((const));
extern double x_cos(double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "cos") __attribute__((const));
#define x_tan tan
#define x_asin asin
#define x_acos acos
#define x_atan atan
#define x_atan2 atan2
#define x_pow pow
#define x_exp exp
#define x_log log
#define x_log2 log2
#define x_log10 log10
#define x_ceil ceil
#define x_trunc trunc
#define x_round round
#define x_hypot hypot
extern float x_sinf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sinf") __attribute__((const));
extern float x_cosf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "cosf") __attribute__((const));
#define x_tanf tanf
#define x_asinf asinf
#define x_acosf acosf
#define x_atanf atanf
#define x_atan2f atan2f
#define x_powf powf
#define x_expf expf
#define x_logf logf
#define x_log2f log2f
#define x_log10f log10f
#define x_ceilf ceilf
#define x_truncf truncf
#define x_roundf roundf
#define x_hypotf hypotf
#define x_fdg_math_sin2 fdg_math_sin2
#define x_fdg_math_cos2 fdg_math_cos2
#define x_fdg_math_sin2f fdg_math_sin2f
#define x_fdg_math_cos2f fdg_math_cos2f
static tn_arr * f_look(S_1_BwScene__6 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, S_3_Fix v14, tn_arr * v15, tn_arr * v16);
static tn_arr * f_think(S_1_BwScene__6 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, S_2_BwMind__14 * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16, tn_arr * v17, tn_arr * v18, tn_arr * v19, tn_arr * v20);
static tn_arr * f_losses(S_1_BwScene__6 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, int32_t v11, int32_t v12, int32_t v13, int32_t v14);
static int32_t f_ways_beside(S_1_BwScene__6 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, int32_t v11);
static tn_arr * f_look_float(S_1_BwScene__16 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, S_3_Float v14, tn_arr * v15, tn_arr * v16);
static tn_arr * f_think_float(S_1_BwScene__16 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, S_2_BwMind__24 * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16, tn_arr * v17, tn_arr * v18, tn_arr * v19, tn_arr * v20);
static tn_arr * f_losses_float(S_1_BwScene__16 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, int32_t v11, int32_t v12, int32_t v13, int32_t v14);
static int32_t f_ways_beside_float(S_1_BwScene__16 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, int32_t v11);
static int32_t f__converted(S_1_BwPlan v0, int32_t v1);
static inline S_3_Fix f___real(S_3_Fix v0, S_3_Fix v1);
static inline S_3_Fix f___real_10(S_3_Fix v0, S_3_Fix v1);
static inline S_3_Fix f___real_11(S_3_Fix v0, S_3_Fix v1);
static inline S_3_Fix f___real_12(S_3_Fix v0, S_3_Fix v1);
static uint8_t f____real(S_3_Fix v0, S_3_Fix v1);
static uint8_t f___real_14(S_3_Fix v0, S_3_Fix v1);
static uint64_t f__square_root(uint64_t v0);
static inline S_3_Fix f__in_circle(S_3_Fix v0);
static int64_t f__wave(int64_t v0);
static int64_t f__bearing(int64_t v0, int64_t v1);
static inline S_3_Float f___real_19(S_3_Float v0, S_3_Float v1);
static inline S_3_Float f___real_20(S_3_Float v0, S_3_Float v1);
static inline S_3_Float f___real_21(S_3_Float v0, S_3_Float v1);
static inline S_3_Float f___real_22(S_3_Float v0, S_3_Float v1);
static uint8_t f____real_23(S_3_Float v0, S_3_Float v1);
static uint8_t f___real_24(S_3_Float v0, S_3_Float v1);
static double f_sin(double v0);
static double f_cos(double v0);
static double f_tan(double v0);
static double f_asin(double v0);
static double f_acos(double v0);
static double f_atan(double v0);
static double f_atan2(double v0, double v1);
static double f_pow(double v0, double v1);
static double f_exp(double v0);
static double f_log(double v0);
static double f_log2(double v0);
static double f_log10(double v0);
static double f_ceil(double v0);
static double f_trunc(double v0);
static double f_round(double v0);
static double f_hypot(double v0, double v1);
static float f_sinf(float v0);
static float f_cosf(float v0);
static float f_tanf(float v0);
static float f_asinf(float v0);
static float f_acosf(float v0);
static float f_atanf(float v0);
static float f_atan2f(float v0, float v1);
static float f_powf(float v0, float v1);
static float f_expf(float v0);
static float f_logf(float v0);
static float f_log2f(float v0);
static float f_log10f(float v0);
static float f_ceilf(float v0);
static float f_truncf(float v0);
static float f_roundf(float v0);
static float f_hypotf(float v0, float v1);
static uint8_t f_is_nan(double v0);
static double f_sin2(double v0);
static double f_cos2(double v0);
static float f_sin2f(float v0);
static float f_cos2f(float v0);
static inline S_3_Fix f_times_real(S_3_Fix v0, int64_t v1);
static inline S_3_Fix f_part_real(S_3_Fix v0, int64_t v1);
static inline S_3_Fix f_root_real(S_3_Fix v0);
static inline S_3_Fix f_whole_real(S_3_Fix v0, int64_t v1);
static int64_t f_steps_real(S_3_Fix v0);
static inline S_3_Fix f_minus_real(S_3_Fix v0);
static inline S_3_Fix f_from_steps_real(S_3_Fix v0, int64_t v1);
static inline S_3_Fix f_ratio_real(S_3_Fix v0, int64_t v1, int64_t v2);
static int64_t f_floored_real(S_3_Fix v0);
static int64_t f_cut_real(S_3_Fix v0);
static double f_float_real(S_3_Fix v0);
static inline S_3_Fix f_sine_real(S_3_Fix v0);
static inline S_3_Fix f_cosine_real(S_3_Fix v0);
static inline S_3_Fix f_tangent_real(S_3_Fix v0);
static inline S_3_Fix f_bearing_real(S_3_Fix v0, S_3_Fix v1);
static inline S_3_Fix f_arc_sine_real(S_3_Fix v0);
static inline S_3_Fix f_arc_cosine_real(S_3_Fix v0);
static inline S_3_Float f_times_real_81(S_3_Float v0, int64_t v1);
static inline S_3_Float f_part_real_82(S_3_Float v0, int64_t v1);
static inline S_3_Float f_root_real_83(S_3_Float v0);
static inline S_3_Float f_whole_real_84(S_3_Float v0, int64_t v1);
static int64_t f_steps_real_85(S_3_Float v0);
static inline S_3_Float f_minus_real_86(S_3_Float v0);
static inline S_3_Float f_from_steps_real_87(S_3_Float v0, int64_t v1);
static inline S_3_Float f_ratio_real_88(S_3_Float v0, int64_t v1, int64_t v2);
static int64_t f_floored_real_89(S_3_Float v0);
static int64_t f_cut_real_90(S_3_Float v0);
static double f_float_real_91(S_3_Float v0);
static inline S_3_Float f_sine_real_92(S_3_Float v0);
static inline S_3_Float f_cosine_real_93(S_3_Float v0);
static inline S_3_Float f_tangent_real_94(S_3_Float v0);
static inline S_3_Float f_bearing_real_95(S_3_Float v0, S_3_Float v1);
static inline S_3_Float f_arc_sine_real_96(S_3_Float v0);
static inline S_3_Float f_arc_cosine_real_97(S_3_Float v0);
static E0 f_times_real_98(E0 v0, int64_t v1);
static E0 f_part_real_99(E0 v0, int64_t v1);
static E0 f_root_real_100(E0 v0);
static E0 f_whole_real_101(E0 v0, int64_t v1);
static int64_t f_steps_real_102(E0 v0);
static E0 f_minus_real_103(E0 v0);
static E0 f_from_steps_real_104(E0 v0, int64_t v1);
static E0 f_ratio_real_105(E0 v0, int64_t v1, int64_t v2);
static int64_t f_floored_real_106(E0 v0);
static int64_t f_cut_real_107(E0 v0);
static double f_float_real_108(E0 v0);
static E0 f_sine_real_109(E0 v0);
static E0 f_cosine_real_110(E0 v0);
static E0 f_tangent_real_111(E0 v0);
static E0 f_arc_sine_real_112(E0 v0);
static E0 f_arc_cosine_real_113(E0 v0);
static uint8_t f____real_114(S_3_Fix v0, S_3_Fix v1);
static uint8_t f___real_115(S_3_Fix v0, S_3_Fix v1);
static uint8_t f____real_116(S_3_Fix v0, S_3_Fix v1);
static uint8_t f____real_117(S_3_Fix v0, S_3_Fix v1);
static uint8_t f____real_118(S_3_Float v0, S_3_Float v1);
static uint8_t f___real_119(S_3_Float v0, S_3_Float v1);
static uint8_t f____real_120(S_3_Float v0, S_3_Float v1);
static uint8_t f____real_121(S_3_Float v0, S_3_Float v1);
static void f_0init3(void);
static void f_0init2(void);
static S_1_Battle__26 * f_battle_of_real_Fix_(S_1_BwScene__6 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, S_1_Ways__25 * v7);
static tn_arr * f_look_real_Fix_(S_1_Battle__26 * v0, tn_arr * v1, S_3_Fix v2, tn_arr * v3, tn_arr * v4);
static tn_arr * f_think_real_Fix_(S_2_Think__27 * v0);
static tn_arr * f_losses_by_tower_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static int32_t f_ways_beside_real_Fix_(S_1_Battle__26 * v0, int32_t v1);
static S_1_Battle__29 * f_battle_of_real_Float_(S_1_BwScene__16 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, S_1_Ways__28 * v7);
static tn_arr * f_look_real_Float_(S_1_Battle__29 * v0, tn_arr * v1, S_3_Float v2, tn_arr * v3, tn_arr * v4);
static tn_arr * f_think_real_Float_(S_2_Think__30 * v0);
static tn_arr * f_losses_by_tower_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static int32_t f_ways_beside_real_Float_(S_1_Battle__29 * v0, int32_t v1);
static double f_clamp_f64_(double v0, double v1, double v2);
static inline S_3_Fix f_zero_real_Fix_(S_1_Battle__26 * v0);
static inline S_3_Fix f_front_real_Fix_(S_1_Battle__26 * v0, int32_t v1);
static inline S_3_Fix f_endless_real_Fix_(S_1_Battle__26 * v0);
static uint8_t f_ally_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2);
static inline S_3_Fix f_least_real_Fix_(S_3_Fix v0, S_3_Fix v1);
static inline S_3_Fix f_most_real_Fix_(S_3_Fix v0, S_3_Fix v1);
static inline S_3_Fix f_number_real_Fix_(S_1_Battle__26 * v0, int64_t v1);
static inline S_3_Fix f_row_time_real_Fix_(S_1_Battle__26 * v0, int32_t v1);
static S_2_Ranks__31 * f__ranks_real_Fix_(S_2_Think__27 * v0, int32_t v1);
static S_2_Free * f__free_real_Fix_(S_2_Think__27 * v0, tn_arr * v1);
static void f__fill_real_Fix_(S_2_Think__27 * v0, tn_arr * v1, S_2_Free * v2, tn_arr * v3);
static uint8_t f__send_real_Fix_(S_2_Think__27 * v0, S_2_Rank__32 v1, tn_arr * v2, tn_arr * v3);
static uint8_t f__build_real_Fix_(S_2_Think__27 * v0, S_2_Rank__32 v1, S_2_Free * v2, tn_arr * v3);
static int32_t f_losses_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_enum * v5);
static uint8_t f__beside_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2);
static inline S_3_Float f_zero_real_Float_(S_1_Battle__29 * v0);
static inline S_3_Float f_front_real_Float_(S_1_Battle__29 * v0, int32_t v1);
static inline S_3_Float f_endless_real_Float_(S_1_Battle__29 * v0);
static uint8_t f_ally_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2);
static inline S_3_Float f_least_real_Float_(S_3_Float v0, S_3_Float v1);
static inline S_3_Float f_most_real_Float_(S_3_Float v0, S_3_Float v1);
static inline S_3_Float f_number_real_Float_(S_1_Battle__29 * v0, int64_t v1);
static inline S_3_Float f_row_time_real_Float_(S_1_Battle__29 * v0, int32_t v1);
static S_2_Ranks__33 * f__ranks_real_Float_(S_2_Think__30 * v0, int32_t v1);
static S_2_Free * f__free_real_Float_(S_2_Think__30 * v0, tn_arr * v1);
static void f__fill_real_Float_(S_2_Think__30 * v0, tn_arr * v1, S_2_Free * v2, tn_arr * v3);
static uint8_t f__send_real_Float_(S_2_Think__30 * v0, S_2_Rank__34 v1, tn_arr * v2, tn_arr * v3);
static uint8_t f__build_real_Float_(S_2_Think__30 * v0, S_2_Rank__34 v1, S_2_Free * v2, tn_arr * v3);
static int32_t f_losses_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_enum * v5);
static uint8_t f__beside_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2);
static inline S_3_Fix f_distance_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2);
static uint8_t f_upgrades_real_Fix_(S_1_Battle__26 * v0, int32_t v1);
static E2 f__defense_rank_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2, int32_t v3);
static void f__add_real_Fix_(tn_arr * v0, E2 v1);
static E2 f__upgrade_rank_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2);
static E2 f__convert_rank_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2);
static E2 f__fill_rank_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2);
static E2 f__target_rank_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2, int32_t v3);
static int32_t f__whole_real_Fix_(S_3_Fix v0);
static inline S_3_Fix f__counter_attack_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2);
static int32_t f_ceiled_real_Fix_(S_3_Fix v0);
static int32_t f_count_objectives_real_Fix_(S_1_Battle__26 * v0, int32_t v1);
static uint8_t f_can_go_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2);
static int32_t f_dead_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static inline S_1_Spread__36 f_ways_to_enemies_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2);
static uint8_t f__before_frost_real_Fix_(S_2_Think__27 * v0, S_2_Rank__32 v1, int32_t v2, int32_t v3);
static uint8_t f__goes_short_real_Fix_(S_2_Think__27 * v0, S_2_Rank__32 v1, int32_t v2);
static int32_t f__covered_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2);
static inline S_3_Fix f__span_real_Fix_(S_3_Flat__11 v0, S_3_Flat__11 v1);
static uint8_t f__reaches_real_Fix_(S_1_BwGun__8 v0, S_3_Flat__11 v1, S_3_Flat__11 v2, int32_t v3, int32_t v4);
static inline S_3_Float f_distance_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2);
static uint8_t f_upgrades_real_Float_(S_1_Battle__29 * v0, int32_t v1);
static E3 f__defense_rank_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2, int32_t v3);
static void f__add_real_Float_(tn_arr * v0, E3 v1);
static E3 f__upgrade_rank_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2);
static E3 f__convert_rank_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2);
static E3 f__fill_rank_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2);
static E3 f__target_rank_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2, int32_t v3);
static int32_t f__whole_real_Float_(S_3_Float v0);
static inline S_3_Float f__counter_attack_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2);
static int32_t f_ceiled_real_Float_(S_3_Float v0);
static int32_t f_count_objectives_real_Float_(S_1_Battle__29 * v0, int32_t v1);
static uint8_t f_can_go_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2);
static int32_t f_dead_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static inline S_1_Spread__38 f_ways_to_enemies_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2);
static uint8_t f__before_frost_real_Float_(S_2_Think__30 * v0, S_2_Rank__34 v1, int32_t v2, int32_t v3);
static uint8_t f__goes_short_real_Float_(S_2_Think__30 * v0, S_2_Rank__34 v1, int32_t v2);
static int32_t f__covered_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2);
static inline S_3_Float f__span_real_Float_(S_3_Flat__21 v0, S_3_Flat__21 v1);
static uint8_t f__reaches_real_Float_(S_1_BwGun__18 v0, S_3_Flat__21 v1, S_3_Flat__21 v2, int32_t v3, int32_t v4);
static uint8_t f__can_defend_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2, int32_t v3);
static int32_t f__smithies_real_Fix_(S_2_Think__27 * v0, int32_t v1);
static inline S_3_Fix f__worth_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2, int32_t v3);
static E2 f__convert_to_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2, int32_t v3, S_3_Fix v4);
static E2 f__attack_rank_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2);
static inline S_3_Fix f__absolute_real_Fix_(S_1_Battle__26 * v0, S_3_Fix v1);
static inline S_2_Hill__39 f__hill_real_Fix_(S_2_Think__27 * v0, int32_t v1);
static inline S_1_Spread__36 f_ways_to_own_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2);
static inline S_1_Spread__36 f__ways_real_Fix_(S_1_Battle__26 * v0, int32_t v1, void * v2);
static uint8_t f__can_defend_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2, int32_t v3);
static int32_t f__smithies_real_Float_(S_2_Think__30 * v0, int32_t v1);
static inline S_3_Float f__worth_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2, int32_t v3);
static E3 f__convert_to_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2, int32_t v3, S_3_Float v4);
static E3 f__attack_rank_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2);
static inline S_3_Float f__absolute_real_Float_(S_1_Battle__29 * v0, S_3_Float v1);
static inline S_2_Hill__40 f__hill_real_Float_(S_2_Think__30 * v0, int32_t v1);
static inline S_1_Spread__38 f_ways_to_own_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2);
static inline S_1_Spread__38 f__ways_real_Float_(S_1_Battle__29 * v0, int32_t v1, void * v2);
static int32_t f_count_role_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2);
static inline S_3_Fix f__lerp_real_Fix_(S_3_Fix v0, S_3_Fix v1, S_3_Fix v2);
static int32_t f__friends_coming_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2);
static inline S_3_Fix f__help_real_Fix_(S_2_Think__27 * v0, int32_t v1, S_3_Fix v2);
static int32_t f_count_role_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2);
static inline S_3_Float f__lerp_real_Float_(S_3_Float v0, S_3_Float v1, S_3_Float v2);
static int32_t f__friends_coming_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2);
static inline S_3_Float f__help_real_Float_(S_2_Think__30 * v0, int32_t v1, S_3_Float v2);
static uint8_t f_ways_to_enemies_real_Fix__lambda(void * v0, int32_t v1);
static uint8_t f_ways_to_enemies_real_Float__lambda(void * v0, int32_t v1);
static uint8_t f_ways_to_own_real_Fix__lambda(void * v0, int32_t v1);
static uint8_t f_ways_to_own_real_Float__lambda(void * v0, int32_t v1);
typedef struct { int64_t none; } c871;
static inline uint8_t l871(c871 *c, S_2_Rank__32 v14, S_2_Rank__32 v15) {
S_3_Fix t872 = v15.f2;
S_3_Fix t873 = v14.f2;
uint8_t t874 = f___real_14(t872, t873);
uint8_t r = t874;
return r;
}
TN_SORT_BY(s871, S_2_Rank__32, c871, l871)
typedef struct { int64_t none; } c875;
static inline uint8_t l875(c875 *c, S_2_Rank__32 v16, S_2_Rank__32 v17) {
S_3_Fix t876 = v16.f2;
S_3_Fix t877 = v17.f2;
uint8_t t878 = f___real_14(t876, t877);
uint8_t r = t878;
return r;
}
TN_SORT_BY(s875, S_2_Rank__32, c875, l875)
typedef struct { int64_t none; } c1124;
static inline uint8_t l1124(c1124 *c, S_2_Source__35 v10, S_2_Source__35 v11) {
S_3_Fix t1125 = v11.f2;
S_3_Fix t1126 = v10.f2;
uint8_t t1127 = f___real_14(t1125, t1126);
uint8_t r = t1127;
return r;
}
TN_SORT_BY(s1124, S_2_Source__35, c1124, l1124)
typedef struct { int64_t none; } c1174;
static inline uint8_t l1174(c1174 *c, S_2_Source__35 v18, S_2_Source__35 v19) {
S_3_Fix t1175 = v19.f2;
S_3_Fix t1176 = v18.f2;
uint8_t t1177 = f___real_14(t1175, t1176);
uint8_t r = t1177;
return r;
}
TN_SORT_BY(s1174, S_2_Source__35, c1174, l1174)
typedef struct { int64_t none; } c1467;
static inline uint8_t l1467(c1467 *c, S_2_Rank__34 v14, S_2_Rank__34 v15) {
S_3_Float t1468 = v15.f2;
S_3_Float t1469 = v14.f2;
uint8_t t1470 = f___real_24(t1468, t1469);
uint8_t r = t1470;
return r;
}
TN_SORT_BY(s1467, S_2_Rank__34, c1467, l1467)
typedef struct { int64_t none; } c1471;
static inline uint8_t l1471(c1471 *c, S_2_Rank__34 v16, S_2_Rank__34 v17) {
S_3_Float t1472 = v16.f2;
S_3_Float t1473 = v17.f2;
uint8_t t1474 = f___real_24(t1472, t1473);
uint8_t r = t1474;
return r;
}
TN_SORT_BY(s1471, S_2_Rank__34, c1471, l1471)
typedef struct { int64_t none; } c1720;
static inline uint8_t l1720(c1720 *c, S_2_Source__37 v10, S_2_Source__37 v11) {
S_3_Float t1721 = v11.f2;
S_3_Float t1722 = v10.f2;
uint8_t t1723 = f___real_24(t1721, t1722);
uint8_t r = t1723;
return r;
}
TN_SORT_BY(s1720, S_2_Source__37, c1720, l1720)
typedef struct { int64_t none; } c1770;
static inline uint8_t l1770(c1770 *c, S_2_Source__37 v18, S_2_Source__37 v19) {
S_3_Float t1771 = v19.f2;
S_3_Float t1772 = v18.f2;
uint8_t t1773 = f___real_24(t1771, t1772);
uint8_t r = t1773;
return r;
}
TN_SORT_BY(s1770, S_2_Source__37, c1770, l1770)
static tn_arr * f_look(S_1_BwScene__6 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, S_3_Fix v14, tn_arr * v15, tn_arr * v16) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_1_Ways__25 * t1 = tn_alloc(sizeof(S_1_Ways__25));
t1->f0 = v7;
t1->f1 = v8;
t1->f2 = v9;
t1->f3 = v10;
t1->f4 = v11;
t1->f5 = v12;
S_1_Battle__26 * t2 = f_battle_of_real_Fix_(v0, v1, v2, v3, v4, v5, v6, t1);
tn_ks = ks; tn_ksd = 0;
tn_arr * t3 = f_look_real_Fix_(t2, v13, v14, v15, v16);
return t3;
}
static tn_arr * f_think(S_1_BwScene__6 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, S_2_BwMind__14 * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16, tn_arr * v17, tn_arr * v18, tn_arr * v19, tn_arr * v20) {
S_1_Battle__26 * v21;
S_1_Ways__25 * t4 = tn_alloc(sizeof(S_1_Ways__25));
t4->f0 = v7;
t4->f1 = v8;
t4->f2 = v9;
t4->f3 = v10;
t4->f4 = v11;
t4->f5 = v12;
S_1_Battle__26 * t5 = f_battle_of_real_Fix_(v0, v1, v2, v3, v4, v5, v6, t4);
v21 = t5;
S_2_Think__27 * t6 = tn_alloc(sizeof(S_2_Think__27));
t6->f0 = v21;
t6->f1 = v13;
t6->f2 = v14;
t6->f3 = v15;
t6->f4 = v16;
t6->f5 = v17;
t6->f6 = v18;
t6->f7 = v19;
t6->f8 = v20;
tn_arr * t7 = f_think_real_Fix_(t6);
return t7;
}
static tn_arr * f_losses(S_1_BwScene__6 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, int32_t v11, int32_t v12, int32_t v13, int32_t v14) {
tn_arr * t8 = tn_arr_new(0, sizeof(S_1_BwPlan), 16777236);
tn_arr * t9 = tn_arr_new(0, sizeof(S_1_BwMarch__10), 16777236);
S_1_Ways__25 * t10 = tn_alloc(sizeof(S_1_Ways__25));
t10->f0 = v5;
t10->f1 = v6;
t10->f2 = v7;
t10->f3 = v8;
t10->f4 = v9;
t10->f5 = v10;
S_1_Battle__26 * t11 = f_battle_of_real_Fix_(v0, v1, t8, v2, v3, t9, v4, t10);
tn_arr * t12 = f_losses_by_tower_real_Fix_(t11, v11, v12, v13, v14);
return t12;
}
static int32_t f_ways_beside(S_1_BwScene__6 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, int32_t v11) {
tn_arr * t13 = tn_arr_new(0, sizeof(S_1_BwPlan), 16777241);
tn_arr * t14 = tn_arr_new(0, sizeof(S_1_BwMarch__10), 16777241);
S_1_Ways__25 * t15 = tn_alloc(sizeof(S_1_Ways__25));
t15->f0 = v5;
t15->f1 = v6;
t15->f2 = v7;
t15->f3 = v8;
t15->f4 = v9;
t15->f5 = v10;
S_1_Battle__26 * t16 = f_battle_of_real_Fix_(v0, v1, t13, v2, v3, t14, v4, t15);
int32_t t17 = f_ways_beside_real_Fix_(t16, v11);
return t17;
}
static tn_arr * f_look_float(S_1_BwScene__16 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, S_3_Float v14, tn_arr * v15, tn_arr * v16) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_1_Ways__28 * t18 = tn_alloc(sizeof(S_1_Ways__28));
t18->f0 = v7;
t18->f1 = v8;
t18->f2 = v9;
t18->f3 = v10;
t18->f4 = v11;
t18->f5 = v12;
S_1_Battle__29 * t19 = f_battle_of_real_Float_(v0, v1, v2, v3, v4, v5, v6, t18);
tn_ks = ks; tn_ksd = 0;
tn_arr * t20 = f_look_real_Float_(t19, v13, v14, v15, v16);
return t20;
}
static tn_arr * f_think_float(S_1_BwScene__16 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, S_2_BwMind__24 * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16, tn_arr * v17, tn_arr * v18, tn_arr * v19, tn_arr * v20) {
S_1_Battle__29 * v21;
S_1_Ways__28 * t21 = tn_alloc(sizeof(S_1_Ways__28));
t21->f0 = v7;
t21->f1 = v8;
t21->f2 = v9;
t21->f3 = v10;
t21->f4 = v11;
t21->f5 = v12;
S_1_Battle__29 * t22 = f_battle_of_real_Float_(v0, v1, v2, v3, v4, v5, v6, t21);
v21 = t22;
S_2_Think__30 * t23 = tn_alloc(sizeof(S_2_Think__30));
t23->f0 = v21;
t23->f1 = v13;
t23->f2 = v14;
t23->f3 = v15;
t23->f4 = v16;
t23->f5 = v17;
t23->f6 = v18;
t23->f7 = v19;
t23->f8 = v20;
tn_arr * t24 = f_think_real_Float_(t23);
return t24;
}
static tn_arr * f_losses_float(S_1_BwScene__16 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, int32_t v11, int32_t v12, int32_t v13, int32_t v14) {
tn_arr * t25 = tn_arr_new(0, sizeof(S_1_BwPlan), 16777257);
tn_arr * t26 = tn_arr_new(0, sizeof(S_1_BwMarch__20), 16777257);
S_1_Ways__28 * t27 = tn_alloc(sizeof(S_1_Ways__28));
t27->f0 = v5;
t27->f1 = v6;
t27->f2 = v7;
t27->f3 = v8;
t27->f4 = v9;
t27->f5 = v10;
S_1_Battle__29 * t28 = f_battle_of_real_Float_(v0, v1, t25, v2, v3, t26, v4, t27);
tn_arr * t29 = f_losses_by_tower_real_Float_(t28, v11, v12, v13, v14);
return t29;
}
static int32_t f_ways_beside_float(S_1_BwScene__16 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, int32_t v11) {
tn_arr * t30 = tn_arr_new(0, sizeof(S_1_BwPlan), 16777262);
tn_arr * t31 = tn_arr_new(0, sizeof(S_1_BwMarch__20), 16777262);
S_1_Ways__28 * t32 = tn_alloc(sizeof(S_1_Ways__28));
t32->f0 = v5;
t32->f1 = v6;
t32->f2 = v7;
t32->f3 = v8;
t32->f4 = v9;
t32->f5 = v10;
S_1_Battle__29 * t33 = f_battle_of_real_Float_(v0, v1, t30, v2, v3, t31, v4, t32);
int32_t t34 = f_ways_beside_real_Float_(t33, v11);
return t34;
}
static int32_t f__converted(S_1_BwPlan v0, int32_t v1) {
int32_t t35;
uint8_t t36 = (v1 == 4);
switch (t36) {
case INT64_C(1):
{
int32_t t37 = v0.f4;
t35 = t37;
break;
}
default: {
int32_t t38;
uint8_t t39 = (v1 == 5);
switch (t39) {
case INT64_C(1):
{
int32_t t40 = v0.f6;
t38 = t40;
break;
}
default: {
int32_t t41 = v0.f5;
t38 = t41;
break;
}
}
t35 = t38;
break;
}
}
return t35;
}
static inline S_3_Fix f___real(S_3_Fix v0, S_3_Fix v1) {
int64_t t42 = v0.f0;
int64_t t43 = v1.f0;
return ((S_3_Fix){ .f0 = (t42 + t43) });
}
static inline S_3_Fix f___real_10(S_3_Fix v0, S_3_Fix v1) {
int64_t t44 = v0.f0;
int64_t t45 = v1.f0;
return ((S_3_Fix){ .f0 = (t44 - t45) });
}
static inline S_3_Fix f___real_11(S_3_Fix v0, S_3_Fix v1) {
int64_t t46 = v0.f0;
int64_t t47 = v1.f0;
tn_i128 t48 = ((((tn_i128)((tn_i128)t46)) * ((tn_i128)((tn_i128)t47))) + ((tn_i128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(32768)))) >> (16 & 127);
return ((S_3_Fix){ .f0 = ((int64_t)(t48)) });
}
static inline S_3_Fix f___real_12(S_3_Fix v0, S_3_Fix v1) {
int64_t v2;
int64_t t49 = v1.f0;
if ((t49 == INT64_C(0))) {
int64_t t50;
int64_t t51 = v0.f0;
uint8_t t52 = (t51 >= INT64_C(0));
switch (t52) {
case INT64_C(1):
{
t50 = INT64_C(9223372036854775807);
break;
}
default: {
t50 = (INT64_C(-9223372036854775807) - INT64_C(1));
break;
}
}
return ((S_3_Fix){ .f0 = t50 });
}
int64_t t53 = v0.f0;
int64_t t54 = v1.f0;
if (__builtin_expect(t54 == 0, 0)) tn_panic(2, 67108914, 0, 0);
if (__builtin_expect(t54 == -1 && t53 == INT64_MIN, 0)) tn_panic(3, 67108914, 0, 0);
v2 = (t53 / t54);
int64_t t55 = v0.f0;
int64_t t56 = v1.f0;
int64_t t57 = v1.f0;
int64_t t58 = ((t55 - (v2 * t56)) * INT64_C(65536));
if (__builtin_expect(t57 == 0, 0)) tn_panic(2, 67108915, 0, 0);
if (__builtin_expect(t57 == -1 && t58 == INT64_MIN, 0)) tn_panic(3, 67108915, 0, 0);
return ((S_3_Fix){ .f0 = ((v2 * INT64_C(65536)) + (t58 / t57)) });
}
static uint8_t f____real(S_3_Fix v0, S_3_Fix v1) {
int64_t t59 = v0.f0;
int64_t t60 = v1.f0;
return (t59 == t60);
}
static uint8_t f___real_14(S_3_Fix v0, S_3_Fix v1) {
int64_t t61 = v0.f0;
int64_t t62 = v1.f0;
return (t61 < t62);
}
static uint64_t f__square_root(uint64_t v0) {
uint64_t v1;
if ((v0 == UINT64_C(0))) {
return UINT64_C(0);
}
double t63 = sqrt(((double)v0));
uint64_t t64 = tn_f2u(t63);
uint64_t t65 = UINT64_C(4294967295);
uint64_t t66 = t65 < t64 ? t65 : t64;
v1 = t66;
for (;;) { 
if (!((v1 * v1) > v0)) break;
v1 = (v1 - UINT64_C(1));
}


for (;;) { 
uint8_t t68 = (v1 < UINT64_C(4294967295));
if (t68) {
t68 = (((v1 + UINT64_C(1)) * (v1 + UINT64_C(1))) <= v0);
}
if (!t68) break;
v1 = (v1 + UINT64_C(1));
}


return v1;
}
static inline S_3_Fix f__in_circle(S_3_Fix v0) {
int64_t t70 = v0.f0;
int64_t t71 = INT64_C(-65536);
int64_t t72 = t71 > t70 ? t71 : t70;
int64_t t73 = INT64_C(65536);
int64_t t74 = t73 < t72 ? t73 : t72;
return ((S_3_Fix){ .f0 = t74 });
}
static int64_t f__wave(int64_t v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
v1 = ((int32_t)(v0 & INT64_C(65535)));
v2 = (v1 >> (14 & 31));
int32_t t75;
uint8_t t76 = ((v2 & 1) == 1);
switch (t76) {
case INT64_C(1):
{
t75 = (16384 - (v1 & 16383));
break;
}
default: {
t75 = (v1 & 16383);
break;
}
}
v3 = t75;
v4 = (v3 >> (4 & 31));
v5 = (v3 & 15);
S_0globals * t77 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t78 = t77->f4;
int64_t t79 = (int64_t)v4;
if (__builtin_expect((uint64_t)t79 >= (uint64_t)t78->len, 0)) tn_panic(1, 67108978, t79, t78->len);
int32_t t80 = ((int32_t *)t78->p)[t79];
v6 = t80;
if ((v5 > 0)) {
S_0globals * t81 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t82 = t81->f4;
int64_t t83 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t83 >= (uint64_t)t82->len, 0)) tn_panic(1, 67108979, t83, t82->len);
int32_t t84 = ((int32_t *)t82->p)[t83];
S_0globals * t85 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t86 = t85->f4;
int64_t t87 = (int64_t)v4;
if (__builtin_expect((uint64_t)t87 >= (uint64_t)t86->len, 0)) tn_panic(1, 67108979, t87, t86->len);
int32_t t88 = ((int32_t *)t86->p)[t87];
int32_t t89; if (__builtin_expect(__builtin_sub_overflow(t84, t88, &t89), 0)) tn_panic(217, 67108979, 0, 0);
int32_t t90; if (__builtin_expect(__builtin_mul_overflow(t89, v5, &t90), 0)) tn_panic(217, 67108979, 0, 0);
int32_t t91; if (__builtin_expect(__builtin_add_overflow(t90, 8, &t91), 0)) tn_panic(217, 67108979, 0, 0);
int32_t t92; if (__builtin_expect(__builtin_add_overflow(v6, (t91 >> (4 & 31)), &t92), 0)) tn_panic(217, 67108979, 0, 0);
v6 = t92;
}
int64_t t93;
uint8_t t94 = (v2 >= 2);
switch (t94) {
case INT64_C(1):
{
t93 = (- ((int64_t)v6));
break;
}
default: {
t93 = ((int64_t)v6);
break;
}
}
return t93;
}
static int64_t f__bearing(int64_t v0, int64_t v1) {
int64_t v2;
int64_t v3;
int64_t v4;
uint8_t v5;
int64_t v6;
int32_t v7;
int64_t v8;
int64_t v9;
uint8_t v10;
int64_t v11;
v2 = v1;
v3 = v0;
v4 = INT64_C(0);
uint8_t t95 = (v2 == INT64_C(0));
if (t95) {
t95 = (v3 == INT64_C(0));
}
if (t95) {
return INT64_C(0);
}
if ((v2 < INT64_C(0))) {
v5 = (v3 >= INT64_C(0));
v6 = v2;
int64_t t96;
uint8_t t97 = v5;
switch (t97) {
case INT64_C(1):
{
t96 = v3;
break;
}
default: {
t96 = (- v3);
break;
}
}
v2 = t96;
int64_t t98;
uint8_t t99 = v5;
switch (t99) {
case INT64_C(1):
{
t98 = (- v6);
break;
}
default: {
t98 = v6;
break;
}
}
v3 = t98;
int64_t t100;
uint8_t t101 = v5;
switch (t101) {
case INT64_C(1):
{
t100 = INT64_C(268435456);
break;
}
default: {
t100 = INT64_C(-268435456);
break;
}
}
v4 = t100;
}
for (;;) { 
int64_t t102 = v2 < 0 ? -v2 : v2;
int64_t t103 = v3 < 0 ? -v3 : v3;
int64_t t104 = t103 > t102 ? t103 : t102;
if (!(t104 >= INT64_C(2199023255552))) break;
v2 = (v2 >> (INT64_C(1) & 63));
v3 = (v3 >> (INT64_C(1) & 63));
}


for (;;) { 
int64_t t106 = v2 < 0 ? -v2 : v2;
int64_t t107 = v3 < 0 ? -v3 : v3;
int64_t t108 = t107 > t106 ? t107 : t106;
if (!(t108 < INT64_C(1099511627776))) break;
v2 = ((int64_t)((uint64_t)v2 << (INT64_C(1) & 63)));
v3 = ((int64_t)((uint64_t)v3 << (INT64_C(1) & 63)));
}


S_0globals * t110 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t111 = t110->f3;
int32_t t112 = t111->len;
int32_t t113 = t112;
{
for (v7 = 0; v7 < t113; v7++) { 
if ((v3 == INT64_C(0))) {
break;
}
v8 = (v2 >> (v7 & 63));
v9 = (v3 >> (v7 & 63));
v10 = (v3 > INT64_C(0));
int64_t t115;
uint8_t t116 = v10;
switch (t116) {
case INT64_C(1):
{
t115 = v9;
break;
}
default: {
t115 = (- v9);
break;
}
}
v2 = (v2 + t115);
int64_t t117;
uint8_t t118 = v10;
switch (t118) {
case INT64_C(1):
{
t117 = v8;
break;
}
default: {
t117 = (- v8);
break;
}
}
v3 = (v3 - t117);
int64_t t119;
uint8_t t120 = v10;
switch (t120) {
case INT64_C(1):
{
S_0globals * t121 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t122 = t121->f3;
int64_t t123 = (int64_t)v7;
if (__builtin_expect((uint64_t)t123 >= (uint64_t)t122->len, 0)) tn_panic(1, 67109011, t123, t122->len);
int32_t t124 = ((int32_t *)t122->p)[t123];
t119 = ((int64_t)t124);
break;
}
default: {
S_0globals * t125 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t126 = t125->f3;
int64_t t127 = (int64_t)v7;
if (__builtin_expect((uint64_t)t127 >= (uint64_t)t126->len, 0)) tn_panic(1, 67109011, t127, t126->len);
int32_t t128 = ((int32_t *)t126->p)[t127];
t119 = (- ((int64_t)t128));
break;
}
}
v4 = (v4 + t119);
}

}

v11 = ((v4 + INT64_C(8192)) >> (14 & 63));
int64_t t129;
uint8_t t130 = (v11 <= INT64_C(-32768));
switch (t130) {
case INT64_C(1):
{
t129 = (v11 + INT64_C(65536));
break;
}
default: {
int64_t t131;
uint8_t t132 = (v11 > INT64_C(32768));
switch (t132) {
case INT64_C(1):
{
t131 = (v11 - INT64_C(65536));
break;
}
default: {
t131 = v11;
break;
}
}
t129 = t131;
break;
}
}
return t129;
}
static inline S_3_Float f___real_19(S_3_Float v0, S_3_Float v1) {
double t133 = v0.f0;
double t134 = v1.f0;
return ((S_3_Float){ .f0 = (t133 + t134) });
}
static inline S_3_Float f___real_20(S_3_Float v0, S_3_Float v1) {
double t135 = v0.f0;
double t136 = v1.f0;
return ((S_3_Float){ .f0 = (t135 - t136) });
}
static inline S_3_Float f___real_21(S_3_Float v0, S_3_Float v1) {
double t137 = v0.f0;
double t138 = v1.f0;
return ((S_3_Float){ .f0 = (t137 * t138) });
}
static inline S_3_Float f___real_22(S_3_Float v0, S_3_Float v1) {
double t139 = v1.f0;
if ((t139 == (0.0))) {
double t140;
double t141 = v0.f0;
uint8_t t142 = (t141 >= (0.0));
switch (t142) {
case INT64_C(1):
{
t140 = (1.7976931348623157e308);
break;
}
default: {
t140 = (-1.7976931348623157e308);
break;
}
}
return ((S_3_Float){ .f0 = t140 });
}
double t143 = v0.f0;
double t144 = v1.f0;
return ((S_3_Float){ .f0 = (t143 / t144) });
}
static uint8_t f____real_23(S_3_Float v0, S_3_Float v1) {
double t145 = v0.f0;
double t146 = v1.f0;
return (t145 == t146);
}
static uint8_t f___real_24(S_3_Float v0, S_3_Float v1) {
double t147 = v0.f0;
double t148 = v1.f0;
return ((uint8_t)tn_lt_f64(t147, t148));
}
static double f_sin(double v0) { return x_sin(v0); }
static double f_cos(double v0) { return x_cos(v0); }
static double f_tan(double v0) { return x_tan(v0); }
static double f_asin(double v0) { return x_asin(v0); }
static double f_acos(double v0) { return x_acos(v0); }
static double f_atan(double v0) { return x_atan(v0); }
static double f_atan2(double v0, double v1) { return x_atan2(v0, v1); }
static double f_pow(double v0, double v1) { return x_pow(v0, v1); }
static double f_exp(double v0) { return x_exp(v0); }
static double f_log(double v0) { return x_log(v0); }
static double f_log2(double v0) { return x_log2(v0); }
static double f_log10(double v0) { return x_log10(v0); }
static double f_ceil(double v0) { return x_ceil(v0); }
static double f_trunc(double v0) { return x_trunc(v0); }
static double f_round(double v0) { return x_round(v0); }
static double f_hypot(double v0, double v1) { return x_hypot(v0, v1); }
static float f_sinf(float v0) { return x_sinf(v0); }
static float f_cosf(float v0) { return x_cosf(v0); }
static float f_tanf(float v0) { return x_tanf(v0); }
static float f_asinf(float v0) { return x_asinf(v0); }
static float f_acosf(float v0) { return x_acosf(v0); }
static float f_atanf(float v0) { return x_atanf(v0); }
static float f_atan2f(float v0, float v1) { return x_atan2f(v0, v1); }
static float f_powf(float v0, float v1) { return x_powf(v0, v1); }
static float f_expf(float v0) { return x_expf(v0); }
static float f_logf(float v0) { return x_logf(v0); }
static float f_log2f(float v0) { return x_log2f(v0); }
static float f_log10f(float v0) { return x_log10f(v0); }
static float f_ceilf(float v0) { return x_ceilf(v0); }
static float f_truncf(float v0) { return x_truncf(v0); }
static float f_roundf(float v0) { return x_roundf(v0); }
static float f_hypotf(float v0, float v1) { return x_hypotf(v0, v1); }
static uint8_t f_is_nan(double v0) {
return (v0 != v0);
}
static double f_sin2(double v0) { return x_fdg_math_sin2(v0); }
static double f_cos2(double v0) { return x_fdg_math_cos2(v0); }
static float f_sin2f(float v0) { return x_fdg_math_sin2f(v0); }
static float f_cos2f(float v0) { return x_fdg_math_cos2f(v0); }
static inline S_3_Fix f_times_real(S_3_Fix v0, int64_t v1) {
int64_t t149 = v0.f0;
return ((S_3_Fix){ .f0 = (t149 * v1) });
}
static inline S_3_Fix f_part_real(S_3_Fix v0, int64_t v1) {
int64_t t150 = v0.f0;
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 67108932, 0, 0);
if (__builtin_expect(v1 == -1 && t150 == INT64_MIN, 0)) tn_panic(3, 67108932, 0, 0);
return ((S_3_Fix){ .f0 = (t150 / v1) });
}
static inline S_3_Fix f_root_real(S_3_Fix v0) {
int64_t t151 = v0.f0;
if ((t151 <= INT64_C(0))) {
return ((S_3_Fix){ .f0 = INT64_C(0) });
}
int64_t t152 = v0.f0;
if ((t152 < INT64_C(140737488355328))) {
int64_t t153 = v0.f0;
uint64_t t154 = f__square_root(((uint64_t)((uint64_t)((uint64_t)t153) << (16 & 63))));
return ((S_3_Fix){ .f0 = ((int64_t)t154) });
}
int64_t t155 = v0.f0;
uint64_t t156 = f__square_root(((uint64_t)t155));
return ((S_3_Fix){ .f0 = ((int64_t)((uint64_t)((int64_t)t156) << (8 & 63))) });
}
static inline S_3_Fix f_whole_real(S_3_Fix v0, int64_t v1) {
return ((S_3_Fix){ .f0 = (v1 * INT64_C(65536)) });
}
static int64_t f_steps_real(S_3_Fix v0) {
int64_t t157 = v0.f0;
return t157;
}
static inline S_3_Fix f_minus_real(S_3_Fix v0) {
int64_t t158 = v0.f0;
return ((S_3_Fix){ .f0 = (- t158) });
}
static inline S_3_Fix f_from_steps_real(S_3_Fix v0, int64_t v1) {
return ((S_3_Fix){ .f0 = v1 });
}
static inline S_3_Fix f_ratio_real(S_3_Fix v0, int64_t v1, int64_t v2) {
int64_t v3;
int64_t v4;
int64_t t159;
uint8_t t160 = (v2 < INT64_C(0));
switch (t160) {
case INT64_C(1):
{
t159 = (- v1);
break;
}
default: {
t159 = v1;
break;
}
}
v3 = (t159 * INT64_C(65536));
int64_t t161 = v2 < 0 ? -v2 : v2;
v4 = t161;
int64_t t162;
uint8_t t163 = (v3 >= INT64_C(0));
switch (t163) {
case INT64_C(1):
{
int64_t t164 = INT64_C(2);
int64_t t165 = (v3 + (v4 / t164));
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 67108945, 0, 0);
if (__builtin_expect(v4 == -1 && t165 == INT64_MIN, 0)) tn_panic(3, 67108945, 0, 0);
t162 = (t165 / v4);
break;
}
default: {
int64_t t166 = INT64_C(2);
int64_t t167 = ((- v3) + (v4 / t166));
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 67108945, 0, 0);
if (__builtin_expect(v4 == -1 && t167 == INT64_MIN, 0)) tn_panic(3, 67108945, 0, 0);
t162 = (- (t167 / v4));
break;
}
}
return ((S_3_Fix){ .f0 = t162 });
}
static int64_t f_floored_real(S_3_Fix v0) {
int64_t t168 = v0.f0;
return (t168 >> (16 & 63));
}
static int64_t f_cut_real(S_3_Fix v0) {
int64_t t169 = v0.f0;
int64_t t170 = INT64_C(65536);
return (t169 / t170);
}
static double f_float_real(S_3_Fix v0) {
int64_t t171 = v0.f0;
return (((double)t171) / (65536.0));
}
static inline S_3_Fix f_sine_real(S_3_Fix v0) {
int64_t t172 = v0.f0;
int64_t t173 = f__wave(t172);
return ((S_3_Fix){ .f0 = t173 });
}
static inline S_3_Fix f_cosine_real(S_3_Fix v0) {
int64_t t174 = v0.f0;
int64_t t175 = f__wave(((t174 & INT64_C(65535)) + INT64_C(16384)));
return ((S_3_Fix){ .f0 = t175 });
}
static inline S_3_Fix f_tangent_real(S_3_Fix v0) {
S_3_Fix v1;
S_3_Fix v2;
S_3_Fix t176 = f_sine_real(v0);
v1 = t176;
S_3_Fix t177 = f_cosine_real(v0);
v2 = t177;
int64_t t178 = v2.f0;
if ((t178 == INT64_C(0))) {
int64_t t179;
int64_t t180 = v1.f0;
uint8_t t181 = (t180 >= INT64_C(0));
switch (t181) {
case INT64_C(1):
{
t179 = INT64_C(1000000);
break;
}
default: {
t179 = INT64_C(-1000000);
break;
}
}
S_3_Fix t182 = f_whole_real(v0, t179);
return t182;
}
S_3_Fix t183 = f___real_12(v1, v2);
return t183;
}
static inline S_3_Fix f_bearing_real(S_3_Fix v0, S_3_Fix v1) {
int64_t t184 = v0.f0;
int64_t t185 = v1.f0;
int64_t t186 = f__bearing(t184, t185);
return ((S_3_Fix){ .f0 = t186 });
}
static inline S_3_Fix f_arc_sine_real(S_3_Fix v0) {
S_3_Fix v1;
S_3_Fix t187 = f__in_circle(v0);
v1 = t187;
S_3_Fix t188 = f___real_11(v1, v1);
S_3_Fix t189 = f___real_10(((S_3_Fix){ .f0 = INT64_C(65536) }), t188);
S_3_Fix t190 = f_root_real(t189);
S_3_Fix t191 = f_bearing_real(v1, t190);
return t191;
}
static inline S_3_Fix f_arc_cosine_real(S_3_Fix v0) {
S_3_Fix v1;
S_3_Fix t192 = f__in_circle(v0);
v1 = t192;
S_3_Fix t193 = f___real_11(v1, v1);
S_3_Fix t194 = f___real_10(((S_3_Fix){ .f0 = INT64_C(65536) }), t193);
S_3_Fix t195 = f_root_real(t194);
S_3_Fix t196 = f_bearing_real(t195, v1);
return t196;
}
static inline S_3_Float f_times_real_81(S_3_Float v0, int64_t v1) {
double t197 = v0.f0;
return ((S_3_Float){ .f0 = (t197 * ((double)v1)) });
}
static inline S_3_Float f_part_real_82(S_3_Float v0, int64_t v1) {
S_3_Float t198 = f___real_22(v0, ((S_3_Float){ .f0 = ((double)v1) }));
return t198;
}
static inline S_3_Float f_root_real_83(S_3_Float v0) {
double t199;
double t200 = v0.f0;
uint8_t t201 = (t200 <= (0.0));
switch (t201) {
case INT64_C(1):
{
t199 = (0.0);
break;
}
default: {
double t202 = v0.f0;
double t203 = sqrt(t202);
t199 = t203;
break;
}
}
return ((S_3_Float){ .f0 = t199 });
}
static inline S_3_Float f_whole_real_84(S_3_Float v0, int64_t v1) {
return ((S_3_Float){ .f0 = ((double)v1) });
}
static int64_t f_steps_real_85(S_3_Float v0) {
double v1;
double t204 = v0.f0;
v1 = (t204 * (65536.0));
if ((v1 != v1)) {
return INT64_C(0);
}
if ((v1 >= (9.2e18))) {
return INT64_C(9200000000000000000);
}
if ((v1 <= (-9.2e18))) {
return INT64_C(-9200000000000000000);
}
int64_t t205;
uint8_t t206 = (v1 >= (0.0));
switch (t206) {
case INT64_C(1):
{
int64_t t207 = tn_f2i((v1 + (0.5)));
t205 = t207;
break;
}
default: {
int64_t t208 = tn_f2i(((- v1) + (0.5)));
t205 = (- t208);
break;
}
}
return t205;
}
static inline S_3_Float f_minus_real_86(S_3_Float v0) {
double t209 = v0.f0;
return ((S_3_Float){ .f0 = (- t209) });
}
static inline S_3_Float f_from_steps_real_87(S_3_Float v0, int64_t v1) {
return ((S_3_Float){ .f0 = (((double)v1) / (65536.0)) });
}
static inline S_3_Float f_ratio_real_88(S_3_Float v0, int64_t v1, int64_t v2) {
return ((S_3_Float){ .f0 = (((double)v1) / ((double)v2)) });
}
static int64_t f_floored_real_89(S_3_Float v0) {
double t210 = v0.f0;
double t211 = floor(t210);
int64_t t212 = tn_f2i(t211);
return t212;
}
static int64_t f_cut_real_90(S_3_Float v0) {
double t213 = v0.f0;
int64_t t214 = tn_f2i(t213);
return t214;
}
static double f_float_real_91(S_3_Float v0) {
double t215 = v0.f0;
return t215;
}
static inline S_3_Float f_sine_real_92(S_3_Float v0) {
double t216 = v0.f0;
return ((S_3_Float){ .f0 = (f_sin((t216 * (6.283185307179586)))) });
}
static inline S_3_Float f_cosine_real_93(S_3_Float v0) {
double t217 = v0.f0;
return ((S_3_Float){ .f0 = (f_cos((t217 * (6.283185307179586)))) });
}
static inline S_3_Float f_tangent_real_94(S_3_Float v0) {
double t218 = v0.f0;
return ((S_3_Float){ .f0 = (f_tan((t218 * (6.283185307179586)))) });
}
static inline S_3_Float f_bearing_real_95(S_3_Float v0, S_3_Float v1) {
double v2;
double t219 = v0.f0;
uint8_t t220 = (t219 == (0.0));
if (t220) {
double t221 = v1.f0;
t220 = (t221 == (0.0));
}
if (t220) {
return ((S_3_Float){ .f0 = (0.0) });
}
double t222 = v0.f0;
double t223 = v1.f0;
v2 = ((f_atan2(t222, t223)) / (6.283185307179586));
double t224;
uint8_t t225 = (v2 <= (-0.5));
switch (t225) {
case INT64_C(1):
{
t224 = (0.5);
break;
}
default: {
t224 = v2;
break;
}
}
return ((S_3_Float){ .f0 = t224 });
}
static inline S_3_Float f_arc_sine_real_96(S_3_Float v0) {
double t226 = v0.f0;
double t227 = f_clamp_f64_(t226, (-1.0), (1.0));
return ((S_3_Float){ .f0 = ((f_asin(t227)) / (6.283185307179586)) });
}
static inline S_3_Float f_arc_cosine_real_97(S_3_Float v0) {
double t228 = v0.f0;
double t229 = f_clamp_f64_(t228, (-1.0), (1.0));
return ((S_3_Float){ .f0 = ((f_acos(t229)) / (6.283185307179586)) });
}
static E0 f_times_real_98(E0 v0, int64_t v1) {
S_3_Fix v2;
S_3_Float v3;
E0 t230 = v0;
switch (t230.tag) {
case INT64_C(0):
{
v2 = t230.v0_0;
S_3_Fix t231 = f_times_real(v2, v1);
return ((E0){ .tag = 0, .v0_0 = t231 });
break;
}
case INT64_C(1):
{
v3 = t230.v1_0;
S_3_Float t232 = f_times_real_81(v3, v1);
return ((E0){ .tag = 1, .v1_0 = t232 });
break;
}
default: __builtin_unreachable();
}
}
static E0 f_part_real_99(E0 v0, int64_t v1) {
S_3_Fix v2;
S_3_Float v3;
E0 t233 = v0;
switch (t233.tag) {
case INT64_C(0):
{
v2 = t233.v0_0;
S_3_Fix t234 = f_part_real(v2, v1);
return ((E0){ .tag = 0, .v0_0 = t234 });
break;
}
case INT64_C(1):
{
v3 = t233.v1_0;
S_3_Float t235 = f_part_real_82(v3, v1);
return ((E0){ .tag = 1, .v1_0 = t235 });
break;
}
default: __builtin_unreachable();
}
}
static E0 f_root_real_100(E0 v0) {
S_3_Fix v1;
S_3_Float v2;
E0 t236 = v0;
switch (t236.tag) {
case INT64_C(0):
{
v1 = t236.v0_0;
S_3_Fix t237 = f_root_real(v1);
return ((E0){ .tag = 0, .v0_0 = t237 });
break;
}
case INT64_C(1):
{
v2 = t236.v1_0;
S_3_Float t238 = f_root_real_83(v2);
return ((E0){ .tag = 1, .v1_0 = t238 });
break;
}
default: __builtin_unreachable();
}
}
static E0 f_whole_real_101(E0 v0, int64_t v1) {
S_3_Fix v2;
S_3_Float v3;
E0 t239 = v0;
switch (t239.tag) {
case INT64_C(0):
{
v2 = t239.v0_0;
S_3_Fix t240 = f_whole_real(v2, v1);
return ((E0){ .tag = 0, .v0_0 = t240 });
break;
}
case INT64_C(1):
{
v3 = t239.v1_0;
S_3_Float t241 = f_whole_real_84(v3, v1);
return ((E0){ .tag = 1, .v1_0 = t241 });
break;
}
default: __builtin_unreachable();
}
}
static int64_t f_steps_real_102(E0 v0) {
S_3_Fix v1;
S_3_Float v2;
E0 t242 = v0;
switch (t242.tag) {
case INT64_C(0):
{
v1 = t242.v0_0;
int64_t t243 = f_steps_real(v1);
return t243;
break;
}
case INT64_C(1):
{
v2 = t242.v1_0;
int64_t t244 = f_steps_real_85(v2);
return t244;
break;
}
default: __builtin_unreachable();
}
}
static E0 f_minus_real_103(E0 v0) {
S_3_Fix v1;
S_3_Float v2;
E0 t245 = v0;
switch (t245.tag) {
case INT64_C(0):
{
v1 = t245.v0_0;
S_3_Fix t246 = f_minus_real(v1);
return ((E0){ .tag = 0, .v0_0 = t246 });
break;
}
case INT64_C(1):
{
v2 = t245.v1_0;
S_3_Float t247 = f_minus_real_86(v2);
return ((E0){ .tag = 1, .v1_0 = t247 });
break;
}
default: __builtin_unreachable();
}
}
static E0 f_from_steps_real_104(E0 v0, int64_t v1) {
S_3_Fix v2;
S_3_Float v3;
E0 t248 = v0;
switch (t248.tag) {
case INT64_C(0):
{
v2 = t248.v0_0;
S_3_Fix t249 = f_from_steps_real(v2, v1);
return ((E0){ .tag = 0, .v0_0 = t249 });
break;
}
case INT64_C(1):
{
v3 = t248.v1_0;
S_3_Float t250 = f_from_steps_real_87(v3, v1);
return ((E0){ .tag = 1, .v1_0 = t250 });
break;
}
default: __builtin_unreachable();
}
}
static E0 f_ratio_real_105(E0 v0, int64_t v1, int64_t v2) {
S_3_Fix v3;
S_3_Float v4;
E0 t251 = v0;
switch (t251.tag) {
case INT64_C(0):
{
v3 = t251.v0_0;
S_3_Fix t252 = f_ratio_real(v3, v1, v2);
return ((E0){ .tag = 0, .v0_0 = t252 });
break;
}
case INT64_C(1):
{
v4 = t251.v1_0;
S_3_Float t253 = f_ratio_real_88(v4, v1, v2);
return ((E0){ .tag = 1, .v1_0 = t253 });
break;
}
default: __builtin_unreachable();
}
}
static int64_t f_floored_real_106(E0 v0) {
S_3_Fix v1;
S_3_Float v2;
E0 t254 = v0;
switch (t254.tag) {
case INT64_C(0):
{
v1 = t254.v0_0;
int64_t t255 = f_floored_real(v1);
return t255;
break;
}
case INT64_C(1):
{
v2 = t254.v1_0;
int64_t t256 = f_floored_real_89(v2);
return t256;
break;
}
default: __builtin_unreachable();
}
}
static int64_t f_cut_real_107(E0 v0) {
S_3_Fix v1;
S_3_Float v2;
E0 t257 = v0;
switch (t257.tag) {
case INT64_C(0):
{
v1 = t257.v0_0;
int64_t t258 = f_cut_real(v1);
return t258;
break;
}
case INT64_C(1):
{
v2 = t257.v1_0;
int64_t t259 = f_cut_real_90(v2);
return t259;
break;
}
default: __builtin_unreachable();
}
}
static double f_float_real_108(E0 v0) {
S_3_Fix v1;
S_3_Float v2;
E0 t260 = v0;
switch (t260.tag) {
case INT64_C(0):
{
v1 = t260.v0_0;
double t261 = f_float_real(v1);
return t261;
break;
}
case INT64_C(1):
{
v2 = t260.v1_0;
double t262 = f_float_real_91(v2);
return t262;
break;
}
default: __builtin_unreachable();
}
}
static E0 f_sine_real_109(E0 v0) {
S_3_Fix v1;
S_3_Float v2;
E0 t263 = v0;
switch (t263.tag) {
case INT64_C(0):
{
v1 = t263.v0_0;
S_3_Fix t264 = f_sine_real(v1);
return ((E0){ .tag = 0, .v0_0 = t264 });
break;
}
case INT64_C(1):
{
v2 = t263.v1_0;
S_3_Float t265 = f_sine_real_92(v2);
return ((E0){ .tag = 1, .v1_0 = t265 });
break;
}
default: __builtin_unreachable();
}
}
static E0 f_cosine_real_110(E0 v0) {
S_3_Fix v1;
S_3_Float v2;
E0 t266 = v0;
switch (t266.tag) {
case INT64_C(0):
{
v1 = t266.v0_0;
S_3_Fix t267 = f_cosine_real(v1);
return ((E0){ .tag = 0, .v0_0 = t267 });
break;
}
case INT64_C(1):
{
v2 = t266.v1_0;
S_3_Float t268 = f_cosine_real_93(v2);
return ((E0){ .tag = 1, .v1_0 = t268 });
break;
}
default: __builtin_unreachable();
}
}
static E0 f_tangent_real_111(E0 v0) {
S_3_Fix v1;
S_3_Float v2;
E0 t269 = v0;
switch (t269.tag) {
case INT64_C(0):
{
v1 = t269.v0_0;
S_3_Fix t270 = f_tangent_real(v1);
return ((E0){ .tag = 0, .v0_0 = t270 });
break;
}
case INT64_C(1):
{
v2 = t269.v1_0;
S_3_Float t271 = f_tangent_real_94(v2);
return ((E0){ .tag = 1, .v1_0 = t271 });
break;
}
default: __builtin_unreachable();
}
}
static E0 f_arc_sine_real_112(E0 v0) {
S_3_Fix v1;
S_3_Float v2;
E0 t272 = v0;
switch (t272.tag) {
case INT64_C(0):
{
v1 = t272.v0_0;
S_3_Fix t273 = f_arc_sine_real(v1);
return ((E0){ .tag = 0, .v0_0 = t273 });
break;
}
case INT64_C(1):
{
v2 = t272.v1_0;
S_3_Float t274 = f_arc_sine_real_96(v2);
return ((E0){ .tag = 1, .v1_0 = t274 });
break;
}
default: __builtin_unreachable();
}
}
static E0 f_arc_cosine_real_113(E0 v0) {
S_3_Fix v1;
S_3_Float v2;
E0 t275 = v0;
switch (t275.tag) {
case INT64_C(0):
{
v1 = t275.v0_0;
S_3_Fix t276 = f_arc_cosine_real(v1);
return ((E0){ .tag = 0, .v0_0 = t276 });
break;
}
case INT64_C(1):
{
v2 = t275.v1_0;
S_3_Float t277 = f_arc_cosine_real_97(v2);
return ((E0){ .tag = 1, .v1_0 = t277 });
break;
}
default: __builtin_unreachable();
}
}
static uint8_t f____real_114(S_3_Fix v0, S_3_Fix v1) {
uint8_t t278 = f____real(v0, v1);
return (!t278);
}
static uint8_t f___real_115(S_3_Fix v0, S_3_Fix v1) {
uint8_t t279 = f___real_14(v1, v0);
return t279;
}
static uint8_t f____real_116(S_3_Fix v0, S_3_Fix v1) {
uint8_t t280 = f___real_14(v1, v0);
return (!t280);
}
static uint8_t f____real_117(S_3_Fix v0, S_3_Fix v1) {
uint8_t t281 = f___real_14(v0, v1);
return (!t281);
}
static uint8_t f____real_118(S_3_Float v0, S_3_Float v1) {
uint8_t t282 = f____real_23(v0, v1);
return (!t282);
}
static uint8_t f___real_119(S_3_Float v0, S_3_Float v1) {
uint8_t t283 = f___real_24(v1, v0);
return t283;
}
static uint8_t f____real_120(S_3_Float v0, S_3_Float v1) {
uint8_t t284 = f___real_24(v1, v0);
return (!t284);
}
static uint8_t f____real_121(S_3_Float v0, S_3_Float v1) {
uint8_t t285 = f___real_24(v0, v1);
return (!t285);
}
static void f_0init3(void) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_0globals * t286 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t287 = tn_arr_new_in(ks, 29, 4, 67109018);
((int32_t *)t287->p)[0] = 134217728;
((int32_t *)t287->p)[1] = 79233351;
((int32_t *)t287->p)[2] = 41864727;
((int32_t *)t287->p)[3] = 21251189;
((int32_t *)t287->p)[4] = 10666833;
((int32_t *)t287->p)[5] = 5338616;
((int32_t *)t287->p)[6] = 2669960;
((int32_t *)t287->p)[7] = 1335061;
((int32_t *)t287->p)[8] = 667541;
((int32_t *)t287->p)[9] = 333772;
((int32_t *)t287->p)[10] = 166886;
((int32_t *)t287->p)[11] = 83443;
((int32_t *)t287->p)[12] = 41722;
((int32_t *)t287->p)[13] = 20861;
((int32_t *)t287->p)[14] = 10430;
((int32_t *)t287->p)[15] = 5215;
((int32_t *)t287->p)[16] = 2608;
((int32_t *)t287->p)[17] = 1304;
((int32_t *)t287->p)[18] = 652;
((int32_t *)t287->p)[19] = 326;
((int32_t *)t287->p)[20] = 163;
((int32_t *)t287->p)[21] = 81;
((int32_t *)t287->p)[22] = 41;
((int32_t *)t287->p)[23] = 20;
((int32_t *)t287->p)[24] = 10;
((int32_t *)t287->p)[25] = 5;
((int32_t *)t287->p)[26] = 3;
((int32_t *)t287->p)[27] = 1;
((int32_t *)t287->p)[28] = 1;
{ static const int32_t D[] = { 0, 2, 4, 0 }; tn_drop_ks(ks, ksd, (void *)(t286->f3), D); }
t286->f3 = t287;
S_0globals * t288 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t289 = tn_arr_new_in(ks, 1025, 4, 67109111);
((int32_t *)t289->p)[0] = 0;
((int32_t *)t289->p)[1] = 101;
((int32_t *)t289->p)[2] = 201;
((int32_t *)t289->p)[3] = 302;
((int32_t *)t289->p)[4] = 402;
((int32_t *)t289->p)[5] = 503;
((int32_t *)t289->p)[6] = 603;
((int32_t *)t289->p)[7] = 704;
((int32_t *)t289->p)[8] = 804;
((int32_t *)t289->p)[9] = 905;
((int32_t *)t289->p)[10] = 1005;
((int32_t *)t289->p)[11] = 1106;
((int32_t *)t289->p)[12] = 1206;
((int32_t *)t289->p)[13] = 1307;
((int32_t *)t289->p)[14] = 1407;
((int32_t *)t289->p)[15] = 1508;
((int32_t *)t289->p)[16] = 1608;
((int32_t *)t289->p)[17] = 1709;
((int32_t *)t289->p)[18] = 1809;
((int32_t *)t289->p)[19] = 1910;
((int32_t *)t289->p)[20] = 2010;
((int32_t *)t289->p)[21] = 2111;
((int32_t *)t289->p)[22] = 2211;
((int32_t *)t289->p)[23] = 2312;
((int32_t *)t289->p)[24] = 2412;
((int32_t *)t289->p)[25] = 2513;
((int32_t *)t289->p)[26] = 2613;
((int32_t *)t289->p)[27] = 2714;
((int32_t *)t289->p)[28] = 2814;
((int32_t *)t289->p)[29] = 2914;
((int32_t *)t289->p)[30] = 3015;
((int32_t *)t289->p)[31] = 3115;
((int32_t *)t289->p)[32] = 3216;
((int32_t *)t289->p)[33] = 3316;
((int32_t *)t289->p)[34] = 3417;
((int32_t *)t289->p)[35] = 3517;
((int32_t *)t289->p)[36] = 3617;
((int32_t *)t289->p)[37] = 3718;
((int32_t *)t289->p)[38] = 3818;
((int32_t *)t289->p)[39] = 3918;
((int32_t *)t289->p)[40] = 4019;
((int32_t *)t289->p)[41] = 4119;
((int32_t *)t289->p)[42] = 4219;
((int32_t *)t289->p)[43] = 4320;
((int32_t *)t289->p)[44] = 4420;
((int32_t *)t289->p)[45] = 4520;
((int32_t *)t289->p)[46] = 4621;
((int32_t *)t289->p)[47] = 4721;
((int32_t *)t289->p)[48] = 4821;
((int32_t *)t289->p)[49] = 4921;
((int32_t *)t289->p)[50] = 5022;
((int32_t *)t289->p)[51] = 5122;
((int32_t *)t289->p)[52] = 5222;
((int32_t *)t289->p)[53] = 5322;
((int32_t *)t289->p)[54] = 5422;
((int32_t *)t289->p)[55] = 5523;
((int32_t *)t289->p)[56] = 5623;
((int32_t *)t289->p)[57] = 5723;
((int32_t *)t289->p)[58] = 5823;
((int32_t *)t289->p)[59] = 5923;
((int32_t *)t289->p)[60] = 6023;
((int32_t *)t289->p)[61] = 6123;
((int32_t *)t289->p)[62] = 6224;
((int32_t *)t289->p)[63] = 6324;
((int32_t *)t289->p)[64] = 6424;
((int32_t *)t289->p)[65] = 6524;
((int32_t *)t289->p)[66] = 6624;
((int32_t *)t289->p)[67] = 6724;
((int32_t *)t289->p)[68] = 6824;
((int32_t *)t289->p)[69] = 6924;
((int32_t *)t289->p)[70] = 7024;
((int32_t *)t289->p)[71] = 7124;
((int32_t *)t289->p)[72] = 7224;
((int32_t *)t289->p)[73] = 7323;
((int32_t *)t289->p)[74] = 7423;
((int32_t *)t289->p)[75] = 7523;
((int32_t *)t289->p)[76] = 7623;
((int32_t *)t289->p)[77] = 7723;
((int32_t *)t289->p)[78] = 7823;
((int32_t *)t289->p)[79] = 7923;
((int32_t *)t289->p)[80] = 8022;
((int32_t *)t289->p)[81] = 8122;
((int32_t *)t289->p)[82] = 8222;
((int32_t *)t289->p)[83] = 8322;
((int32_t *)t289->p)[84] = 8421;
((int32_t *)t289->p)[85] = 8521;
((int32_t *)t289->p)[86] = 8621;
((int32_t *)t289->p)[87] = 8720;
((int32_t *)t289->p)[88] = 8820;
((int32_t *)t289->p)[89] = 8919;
((int32_t *)t289->p)[90] = 9019;
((int32_t *)t289->p)[91] = 9119;
((int32_t *)t289->p)[92] = 9218;
((int32_t *)t289->p)[93] = 9318;
((int32_t *)t289->p)[94] = 9417;
((int32_t *)t289->p)[95] = 9517;
((int32_t *)t289->p)[96] = 9616;
((int32_t *)t289->p)[97] = 9716;
((int32_t *)t289->p)[98] = 9815;
((int32_t *)t289->p)[99] = 9914;
((int32_t *)t289->p)[100] = 10014;
((int32_t *)t289->p)[101] = 10113;
((int32_t *)t289->p)[102] = 10212;
((int32_t *)t289->p)[103] = 10312;
((int32_t *)t289->p)[104] = 10411;
((int32_t *)t289->p)[105] = 10510;
((int32_t *)t289->p)[106] = 10609;
((int32_t *)t289->p)[107] = 10709;
((int32_t *)t289->p)[108] = 10808;
((int32_t *)t289->p)[109] = 10907;
((int32_t *)t289->p)[110] = 11006;
((int32_t *)t289->p)[111] = 11105;
((int32_t *)t289->p)[112] = 11204;
((int32_t *)t289->p)[113] = 11303;
((int32_t *)t289->p)[114] = 11402;
((int32_t *)t289->p)[115] = 11501;
((int32_t *)t289->p)[116] = 11600;
((int32_t *)t289->p)[117] = 11699;
((int32_t *)t289->p)[118] = 11798;
((int32_t *)t289->p)[119] = 11897;
((int32_t *)t289->p)[120] = 11996;
((int32_t *)t289->p)[121] = 12095;
((int32_t *)t289->p)[122] = 12193;
((int32_t *)t289->p)[123] = 12292;
((int32_t *)t289->p)[124] = 12391;
((int32_t *)t289->p)[125] = 12490;
((int32_t *)t289->p)[126] = 12588;
((int32_t *)t289->p)[127] = 12687;
((int32_t *)t289->p)[128] = 12785;
((int32_t *)t289->p)[129] = 12884;
((int32_t *)t289->p)[130] = 12983;
((int32_t *)t289->p)[131] = 13081;
((int32_t *)t289->p)[132] = 13180;
((int32_t *)t289->p)[133] = 13278;
((int32_t *)t289->p)[134] = 13376;
((int32_t *)t289->p)[135] = 13475;
((int32_t *)t289->p)[136] = 13573;
((int32_t *)t289->p)[137] = 13672;
((int32_t *)t289->p)[138] = 13770;
((int32_t *)t289->p)[139] = 13868;
((int32_t *)t289->p)[140] = 13966;
((int32_t *)t289->p)[141] = 14065;
((int32_t *)t289->p)[142] = 14163;
((int32_t *)t289->p)[143] = 14261;
((int32_t *)t289->p)[144] = 14359;
((int32_t *)t289->p)[145] = 14457;
((int32_t *)t289->p)[146] = 14555;
((int32_t *)t289->p)[147] = 14653;
((int32_t *)t289->p)[148] = 14751;
((int32_t *)t289->p)[149] = 14849;
((int32_t *)t289->p)[150] = 14947;
((int32_t *)t289->p)[151] = 15045;
((int32_t *)t289->p)[152] = 15143;
((int32_t *)t289->p)[153] = 15240;
((int32_t *)t289->p)[154] = 15338;
((int32_t *)t289->p)[155] = 15436;
((int32_t *)t289->p)[156] = 15534;
((int32_t *)t289->p)[157] = 15631;
((int32_t *)t289->p)[158] = 15729;
((int32_t *)t289->p)[159] = 15826;
((int32_t *)t289->p)[160] = 15924;
((int32_t *)t289->p)[161] = 16021;
((int32_t *)t289->p)[162] = 16119;
((int32_t *)t289->p)[163] = 16216;
((int32_t *)t289->p)[164] = 16314;
((int32_t *)t289->p)[165] = 16411;
((int32_t *)t289->p)[166] = 16508;
((int32_t *)t289->p)[167] = 16606;
((int32_t *)t289->p)[168] = 16703;
((int32_t *)t289->p)[169] = 16800;
((int32_t *)t289->p)[170] = 16897;
((int32_t *)t289->p)[171] = 16994;
((int32_t *)t289->p)[172] = 17091;
((int32_t *)t289->p)[173] = 17188;
((int32_t *)t289->p)[174] = 17285;
((int32_t *)t289->p)[175] = 17382;
((int32_t *)t289->p)[176] = 17479;
((int32_t *)t289->p)[177] = 17576;
((int32_t *)t289->p)[178] = 17673;
((int32_t *)t289->p)[179] = 17770;
((int32_t *)t289->p)[180] = 17867;
((int32_t *)t289->p)[181] = 17963;
((int32_t *)t289->p)[182] = 18060;
((int32_t *)t289->p)[183] = 18156;
((int32_t *)t289->p)[184] = 18253;
((int32_t *)t289->p)[185] = 18350;
((int32_t *)t289->p)[186] = 18446;
((int32_t *)t289->p)[187] = 18543;
((int32_t *)t289->p)[188] = 18639;
((int32_t *)t289->p)[189] = 18735;
((int32_t *)t289->p)[190] = 18832;
((int32_t *)t289->p)[191] = 18928;
((int32_t *)t289->p)[192] = 19024;
((int32_t *)t289->p)[193] = 19120;
((int32_t *)t289->p)[194] = 19216;
((int32_t *)t289->p)[195] = 19313;
((int32_t *)t289->p)[196] = 19409;
((int32_t *)t289->p)[197] = 19505;
((int32_t *)t289->p)[198] = 19600;
((int32_t *)t289->p)[199] = 19696;
((int32_t *)t289->p)[200] = 19792;
((int32_t *)t289->p)[201] = 19888;
((int32_t *)t289->p)[202] = 19984;
((int32_t *)t289->p)[203] = 20080;
((int32_t *)t289->p)[204] = 20175;
((int32_t *)t289->p)[205] = 20271;
((int32_t *)t289->p)[206] = 20366;
((int32_t *)t289->p)[207] = 20462;
((int32_t *)t289->p)[208] = 20557;
((int32_t *)t289->p)[209] = 20653;
((int32_t *)t289->p)[210] = 20748;
((int32_t *)t289->p)[211] = 20844;
((int32_t *)t289->p)[212] = 20939;
((int32_t *)t289->p)[213] = 21034;
((int32_t *)t289->p)[214] = 21129;
((int32_t *)t289->p)[215] = 21224;
((int32_t *)t289->p)[216] = 21320;
((int32_t *)t289->p)[217] = 21415;
((int32_t *)t289->p)[218] = 21510;
((int32_t *)t289->p)[219] = 21604;
((int32_t *)t289->p)[220] = 21699;
((int32_t *)t289->p)[221] = 21794;
((int32_t *)t289->p)[222] = 21889;
((int32_t *)t289->p)[223] = 21984;
((int32_t *)t289->p)[224] = 22078;
((int32_t *)t289->p)[225] = 22173;
((int32_t *)t289->p)[226] = 22268;
((int32_t *)t289->p)[227] = 22362;
((int32_t *)t289->p)[228] = 22457;
((int32_t *)t289->p)[229] = 22551;
((int32_t *)t289->p)[230] = 22645;
((int32_t *)t289->p)[231] = 22740;
((int32_t *)t289->p)[232] = 22834;
((int32_t *)t289->p)[233] = 22928;
((int32_t *)t289->p)[234] = 23022;
((int32_t *)t289->p)[235] = 23116;
((int32_t *)t289->p)[236] = 23210;
((int32_t *)t289->p)[237] = 23304;
((int32_t *)t289->p)[238] = 23398;
((int32_t *)t289->p)[239] = 23492;
((int32_t *)t289->p)[240] = 23586;
((int32_t *)t289->p)[241] = 23680;
((int32_t *)t289->p)[242] = 23774;
((int32_t *)t289->p)[243] = 23867;
((int32_t *)t289->p)[244] = 23961;
((int32_t *)t289->p)[245] = 24054;
((int32_t *)t289->p)[246] = 24148;
((int32_t *)t289->p)[247] = 24241;
((int32_t *)t289->p)[248] = 24335;
((int32_t *)t289->p)[249] = 24428;
((int32_t *)t289->p)[250] = 24521;
((int32_t *)t289->p)[251] = 24614;
((int32_t *)t289->p)[252] = 24708;
((int32_t *)t289->p)[253] = 24801;
((int32_t *)t289->p)[254] = 24894;
((int32_t *)t289->p)[255] = 24987;
((int32_t *)t289->p)[256] = 25080;
((int32_t *)t289->p)[257] = 25172;
((int32_t *)t289->p)[258] = 25265;
((int32_t *)t289->p)[259] = 25358;
((int32_t *)t289->p)[260] = 25451;
((int32_t *)t289->p)[261] = 25543;
((int32_t *)t289->p)[262] = 25636;
((int32_t *)t289->p)[263] = 25728;
((int32_t *)t289->p)[264] = 25821;
((int32_t *)t289->p)[265] = 25913;
((int32_t *)t289->p)[266] = 26005;
((int32_t *)t289->p)[267] = 26098;
((int32_t *)t289->p)[268] = 26190;
((int32_t *)t289->p)[269] = 26282;
((int32_t *)t289->p)[270] = 26374;
((int32_t *)t289->p)[271] = 26466;
((int32_t *)t289->p)[272] = 26558;
((int32_t *)t289->p)[273] = 26650;
((int32_t *)t289->p)[274] = 26742;
((int32_t *)t289->p)[275] = 26833;
((int32_t *)t289->p)[276] = 26925;
((int32_t *)t289->p)[277] = 27017;
((int32_t *)t289->p)[278] = 27108;
((int32_t *)t289->p)[279] = 27200;
((int32_t *)t289->p)[280] = 27291;
((int32_t *)t289->p)[281] = 27382;
((int32_t *)t289->p)[282] = 27474;
((int32_t *)t289->p)[283] = 27565;
((int32_t *)t289->p)[284] = 27656;
((int32_t *)t289->p)[285] = 27747;
((int32_t *)t289->p)[286] = 27838;
((int32_t *)t289->p)[287] = 27929;
((int32_t *)t289->p)[288] = 28020;
((int32_t *)t289->p)[289] = 28111;
((int32_t *)t289->p)[290] = 28202;
((int32_t *)t289->p)[291] = 28293;
((int32_t *)t289->p)[292] = 28383;
((int32_t *)t289->p)[293] = 28474;
((int32_t *)t289->p)[294] = 28564;
((int32_t *)t289->p)[295] = 28655;
((int32_t *)t289->p)[296] = 28745;
((int32_t *)t289->p)[297] = 28835;
((int32_t *)t289->p)[298] = 28926;
((int32_t *)t289->p)[299] = 29016;
((int32_t *)t289->p)[300] = 29106;
((int32_t *)t289->p)[301] = 29196;
((int32_t *)t289->p)[302] = 29286;
((int32_t *)t289->p)[303] = 29376;
((int32_t *)t289->p)[304] = 29466;
((int32_t *)t289->p)[305] = 29555;
((int32_t *)t289->p)[306] = 29645;
((int32_t *)t289->p)[307] = 29735;
((int32_t *)t289->p)[308] = 29824;
((int32_t *)t289->p)[309] = 29914;
((int32_t *)t289->p)[310] = 30003;
((int32_t *)t289->p)[311] = 30093;
((int32_t *)t289->p)[312] = 30182;
((int32_t *)t289->p)[313] = 30271;
((int32_t *)t289->p)[314] = 30360;
((int32_t *)t289->p)[315] = 30449;
((int32_t *)t289->p)[316] = 30538;
((int32_t *)t289->p)[317] = 30627;
((int32_t *)t289->p)[318] = 30716;
((int32_t *)t289->p)[319] = 30805;
((int32_t *)t289->p)[320] = 30893;
((int32_t *)t289->p)[321] = 30982;
((int32_t *)t289->p)[322] = 31071;
((int32_t *)t289->p)[323] = 31159;
((int32_t *)t289->p)[324] = 31248;
((int32_t *)t289->p)[325] = 31336;
((int32_t *)t289->p)[326] = 31424;
((int32_t *)t289->p)[327] = 31512;
((int32_t *)t289->p)[328] = 31600;
((int32_t *)t289->p)[329] = 31688;
((int32_t *)t289->p)[330] = 31776;
((int32_t *)t289->p)[331] = 31864;
((int32_t *)t289->p)[332] = 31952;
((int32_t *)t289->p)[333] = 32040;
((int32_t *)t289->p)[334] = 32127;
((int32_t *)t289->p)[335] = 32215;
((int32_t *)t289->p)[336] = 32303;
((int32_t *)t289->p)[337] = 32390;
((int32_t *)t289->p)[338] = 32477;
((int32_t *)t289->p)[339] = 32565;
((int32_t *)t289->p)[340] = 32652;
((int32_t *)t289->p)[341] = 32739;
((int32_t *)t289->p)[342] = 32826;
((int32_t *)t289->p)[343] = 32913;
((int32_t *)t289->p)[344] = 33000;
((int32_t *)t289->p)[345] = 33087;
((int32_t *)t289->p)[346] = 33173;
((int32_t *)t289->p)[347] = 33260;
((int32_t *)t289->p)[348] = 33347;
((int32_t *)t289->p)[349] = 33433;
((int32_t *)t289->p)[350] = 33520;
((int32_t *)t289->p)[351] = 33606;
((int32_t *)t289->p)[352] = 33692;
((int32_t *)t289->p)[353] = 33778;
((int32_t *)t289->p)[354] = 33865;
((int32_t *)t289->p)[355] = 33951;
((int32_t *)t289->p)[356] = 34037;
((int32_t *)t289->p)[357] = 34122;
((int32_t *)t289->p)[358] = 34208;
((int32_t *)t289->p)[359] = 34294;
((int32_t *)t289->p)[360] = 34380;
((int32_t *)t289->p)[361] = 34465;
((int32_t *)t289->p)[362] = 34551;
((int32_t *)t289->p)[363] = 34636;
((int32_t *)t289->p)[364] = 34721;
((int32_t *)t289->p)[365] = 34806;
((int32_t *)t289->p)[366] = 34892;
((int32_t *)t289->p)[367] = 34977;
((int32_t *)t289->p)[368] = 35062;
((int32_t *)t289->p)[369] = 35146;
((int32_t *)t289->p)[370] = 35231;
((int32_t *)t289->p)[371] = 35316;
((int32_t *)t289->p)[372] = 35401;
((int32_t *)t289->p)[373] = 35485;
((int32_t *)t289->p)[374] = 35570;
((int32_t *)t289->p)[375] = 35654;
((int32_t *)t289->p)[376] = 35738;
((int32_t *)t289->p)[377] = 35823;
((int32_t *)t289->p)[378] = 35907;
((int32_t *)t289->p)[379] = 35991;
((int32_t *)t289->p)[380] = 36075;
((int32_t *)t289->p)[381] = 36159;
((int32_t *)t289->p)[382] = 36243;
((int32_t *)t289->p)[383] = 36326;
((int32_t *)t289->p)[384] = 36410;
((int32_t *)t289->p)[385] = 36493;
((int32_t *)t289->p)[386] = 36577;
((int32_t *)t289->p)[387] = 36660;
((int32_t *)t289->p)[388] = 36744;
((int32_t *)t289->p)[389] = 36827;
((int32_t *)t289->p)[390] = 36910;
((int32_t *)t289->p)[391] = 36993;
((int32_t *)t289->p)[392] = 37076;
((int32_t *)t289->p)[393] = 37159;
((int32_t *)t289->p)[394] = 37241;
((int32_t *)t289->p)[395] = 37324;
((int32_t *)t289->p)[396] = 37407;
((int32_t *)t289->p)[397] = 37489;
((int32_t *)t289->p)[398] = 37572;
((int32_t *)t289->p)[399] = 37654;
((int32_t *)t289->p)[400] = 37736;
((int32_t *)t289->p)[401] = 37818;
((int32_t *)t289->p)[402] = 37900;
((int32_t *)t289->p)[403] = 37982;
((int32_t *)t289->p)[404] = 38064;
((int32_t *)t289->p)[405] = 38146;
((int32_t *)t289->p)[406] = 38228;
((int32_t *)t289->p)[407] = 38309;
((int32_t *)t289->p)[408] = 38391;
((int32_t *)t289->p)[409] = 38472;
((int32_t *)t289->p)[410] = 38554;
((int32_t *)t289->p)[411] = 38635;
((int32_t *)t289->p)[412] = 38716;
((int32_t *)t289->p)[413] = 38797;
((int32_t *)t289->p)[414] = 38878;
((int32_t *)t289->p)[415] = 38959;
((int32_t *)t289->p)[416] = 39040;
((int32_t *)t289->p)[417] = 39120;
((int32_t *)t289->p)[418] = 39201;
((int32_t *)t289->p)[419] = 39282;
((int32_t *)t289->p)[420] = 39362;
((int32_t *)t289->p)[421] = 39442;
((int32_t *)t289->p)[422] = 39523;
((int32_t *)t289->p)[423] = 39603;
((int32_t *)t289->p)[424] = 39683;
((int32_t *)t289->p)[425] = 39763;
((int32_t *)t289->p)[426] = 39843;
((int32_t *)t289->p)[427] = 39922;
((int32_t *)t289->p)[428] = 40002;
((int32_t *)t289->p)[429] = 40082;
((int32_t *)t289->p)[430] = 40161;
((int32_t *)t289->p)[431] = 40241;
((int32_t *)t289->p)[432] = 40320;
((int32_t *)t289->p)[433] = 40399;
((int32_t *)t289->p)[434] = 40478;
((int32_t *)t289->p)[435] = 40557;
((int32_t *)t289->p)[436] = 40636;
((int32_t *)t289->p)[437] = 40715;
((int32_t *)t289->p)[438] = 40794;
((int32_t *)t289->p)[439] = 40872;
((int32_t *)t289->p)[440] = 40951;
((int32_t *)t289->p)[441] = 41029;
((int32_t *)t289->p)[442] = 41108;
((int32_t *)t289->p)[443] = 41186;
((int32_t *)t289->p)[444] = 41264;
((int32_t *)t289->p)[445] = 41342;
((int32_t *)t289->p)[446] = 41420;
((int32_t *)t289->p)[447] = 41498;
((int32_t *)t289->p)[448] = 41576;
((int32_t *)t289->p)[449] = 41653;
((int32_t *)t289->p)[450] = 41731;
((int32_t *)t289->p)[451] = 41808;
((int32_t *)t289->p)[452] = 41886;
((int32_t *)t289->p)[453] = 41963;
((int32_t *)t289->p)[454] = 42040;
((int32_t *)t289->p)[455] = 42117;
((int32_t *)t289->p)[456] = 42194;
((int32_t *)t289->p)[457] = 42271;
((int32_t *)t289->p)[458] = 42348;
((int32_t *)t289->p)[459] = 42424;
((int32_t *)t289->p)[460] = 42501;
((int32_t *)t289->p)[461] = 42578;
((int32_t *)t289->p)[462] = 42654;
((int32_t *)t289->p)[463] = 42730;
((int32_t *)t289->p)[464] = 42806;
((int32_t *)t289->p)[465] = 42882;
((int32_t *)t289->p)[466] = 42958;
((int32_t *)t289->p)[467] = 43034;
((int32_t *)t289->p)[468] = 43110;
((int32_t *)t289->p)[469] = 43186;
((int32_t *)t289->p)[470] = 43261;
((int32_t *)t289->p)[471] = 43337;
((int32_t *)t289->p)[472] = 43412;
((int32_t *)t289->p)[473] = 43487;
((int32_t *)t289->p)[474] = 43562;
((int32_t *)t289->p)[475] = 43638;
((int32_t *)t289->p)[476] = 43713;
((int32_t *)t289->p)[477] = 43787;
((int32_t *)t289->p)[478] = 43862;
((int32_t *)t289->p)[479] = 43937;
((int32_t *)t289->p)[480] = 44011;
((int32_t *)t289->p)[481] = 44086;
((int32_t *)t289->p)[482] = 44160;
((int32_t *)t289->p)[483] = 44234;
((int32_t *)t289->p)[484] = 44308;
((int32_t *)t289->p)[485] = 44382;
((int32_t *)t289->p)[486] = 44456;
((int32_t *)t289->p)[487] = 44530;
((int32_t *)t289->p)[488] = 44604;
((int32_t *)t289->p)[489] = 44677;
((int32_t *)t289->p)[490] = 44751;
((int32_t *)t289->p)[491] = 44824;
((int32_t *)t289->p)[492] = 44898;
((int32_t *)t289->p)[493] = 44971;
((int32_t *)t289->p)[494] = 45044;
((int32_t *)t289->p)[495] = 45117;
((int32_t *)t289->p)[496] = 45190;
((int32_t *)t289->p)[497] = 45262;
((int32_t *)t289->p)[498] = 45335;
((int32_t *)t289->p)[499] = 45408;
((int32_t *)t289->p)[500] = 45480;
((int32_t *)t289->p)[501] = 45552;
((int32_t *)t289->p)[502] = 45625;
((int32_t *)t289->p)[503] = 45697;
((int32_t *)t289->p)[504] = 45769;
((int32_t *)t289->p)[505] = 45841;
((int32_t *)t289->p)[506] = 45912;
((int32_t *)t289->p)[507] = 45984;
((int32_t *)t289->p)[508] = 46056;
((int32_t *)t289->p)[509] = 46127;
((int32_t *)t289->p)[510] = 46199;
((int32_t *)t289->p)[511] = 46270;
((int32_t *)t289->p)[512] = 46341;
((int32_t *)t289->p)[513] = 46412;
((int32_t *)t289->p)[514] = 46483;
((int32_t *)t289->p)[515] = 46554;
((int32_t *)t289->p)[516] = 46624;
((int32_t *)t289->p)[517] = 46695;
((int32_t *)t289->p)[518] = 46765;
((int32_t *)t289->p)[519] = 46836;
((int32_t *)t289->p)[520] = 46906;
((int32_t *)t289->p)[521] = 46976;
((int32_t *)t289->p)[522] = 47046;
((int32_t *)t289->p)[523] = 47116;
((int32_t *)t289->p)[524] = 47186;
((int32_t *)t289->p)[525] = 47256;
((int32_t *)t289->p)[526] = 47325;
((int32_t *)t289->p)[527] = 47395;
((int32_t *)t289->p)[528] = 47464;
((int32_t *)t289->p)[529] = 47534;
((int32_t *)t289->p)[530] = 47603;
((int32_t *)t289->p)[531] = 47672;
((int32_t *)t289->p)[532] = 47741;
((int32_t *)t289->p)[533] = 47809;
((int32_t *)t289->p)[534] = 47878;
((int32_t *)t289->p)[535] = 47947;
((int32_t *)t289->p)[536] = 48015;
((int32_t *)t289->p)[537] = 48084;
((int32_t *)t289->p)[538] = 48152;
((int32_t *)t289->p)[539] = 48220;
((int32_t *)t289->p)[540] = 48288;
((int32_t *)t289->p)[541] = 48356;
((int32_t *)t289->p)[542] = 48424;
((int32_t *)t289->p)[543] = 48491;
((int32_t *)t289->p)[544] = 48559;
((int32_t *)t289->p)[545] = 48626;
((int32_t *)t289->p)[546] = 48694;
((int32_t *)t289->p)[547] = 48761;
((int32_t *)t289->p)[548] = 48828;
((int32_t *)t289->p)[549] = 48895;
((int32_t *)t289->p)[550] = 48962;
((int32_t *)t289->p)[551] = 49029;
((int32_t *)t289->p)[552] = 49095;
((int32_t *)t289->p)[553] = 49162;
((int32_t *)t289->p)[554] = 49228;
((int32_t *)t289->p)[555] = 49295;
((int32_t *)t289->p)[556] = 49361;
((int32_t *)t289->p)[557] = 49427;
((int32_t *)t289->p)[558] = 49493;
((int32_t *)t289->p)[559] = 49559;
((int32_t *)t289->p)[560] = 49624;
((int32_t *)t289->p)[561] = 49690;
((int32_t *)t289->p)[562] = 49756;
((int32_t *)t289->p)[563] = 49821;
((int32_t *)t289->p)[564] = 49886;
((int32_t *)t289->p)[565] = 49951;
((int32_t *)t289->p)[566] = 50016;
((int32_t *)t289->p)[567] = 50081;
((int32_t *)t289->p)[568] = 50146;
((int32_t *)t289->p)[569] = 50211;
((int32_t *)t289->p)[570] = 50275;
((int32_t *)t289->p)[571] = 50340;
((int32_t *)t289->p)[572] = 50404;
((int32_t *)t289->p)[573] = 50468;
((int32_t *)t289->p)[574] = 50532;
((int32_t *)t289->p)[575] = 50596;
((int32_t *)t289->p)[576] = 50660;
((int32_t *)t289->p)[577] = 50724;
((int32_t *)t289->p)[578] = 50787;
((int32_t *)t289->p)[579] = 50851;
((int32_t *)t289->p)[580] = 50914;
((int32_t *)t289->p)[581] = 50977;
((int32_t *)t289->p)[582] = 51041;
((int32_t *)t289->p)[583] = 51104;
((int32_t *)t289->p)[584] = 51166;
((int32_t *)t289->p)[585] = 51229;
((int32_t *)t289->p)[586] = 51292;
((int32_t *)t289->p)[587] = 51354;
((int32_t *)t289->p)[588] = 51417;
((int32_t *)t289->p)[589] = 51479;
((int32_t *)t289->p)[590] = 51541;
((int32_t *)t289->p)[591] = 51603;
((int32_t *)t289->p)[592] = 51665;
((int32_t *)t289->p)[593] = 51727;
((int32_t *)t289->p)[594] = 51789;
((int32_t *)t289->p)[595] = 51850;
((int32_t *)t289->p)[596] = 51911;
((int32_t *)t289->p)[597] = 51973;
((int32_t *)t289->p)[598] = 52034;
((int32_t *)t289->p)[599] = 52095;
((int32_t *)t289->p)[600] = 52156;
((int32_t *)t289->p)[601] = 52217;
((int32_t *)t289->p)[602] = 52277;
((int32_t *)t289->p)[603] = 52338;
((int32_t *)t289->p)[604] = 52398;
((int32_t *)t289->p)[605] = 52459;
((int32_t *)t289->p)[606] = 52519;
((int32_t *)t289->p)[607] = 52579;
((int32_t *)t289->p)[608] = 52639;
((int32_t *)t289->p)[609] = 52699;
((int32_t *)t289->p)[610] = 52759;
((int32_t *)t289->p)[611] = 52818;
((int32_t *)t289->p)[612] = 52878;
((int32_t *)t289->p)[613] = 52937;
((int32_t *)t289->p)[614] = 52996;
((int32_t *)t289->p)[615] = 53055;
((int32_t *)t289->p)[616] = 53114;
((int32_t *)t289->p)[617] = 53173;
((int32_t *)t289->p)[618] = 53232;
((int32_t *)t289->p)[619] = 53290;
((int32_t *)t289->p)[620] = 53349;
((int32_t *)t289->p)[621] = 53407;
((int32_t *)t289->p)[622] = 53465;
((int32_t *)t289->p)[623] = 53523;
((int32_t *)t289->p)[624] = 53581;
((int32_t *)t289->p)[625] = 53639;
((int32_t *)t289->p)[626] = 53697;
((int32_t *)t289->p)[627] = 53754;
((int32_t *)t289->p)[628] = 53812;
((int32_t *)t289->p)[629] = 53869;
((int32_t *)t289->p)[630] = 53926;
((int32_t *)t289->p)[631] = 53983;
((int32_t *)t289->p)[632] = 54040;
((int32_t *)t289->p)[633] = 54097;
((int32_t *)t289->p)[634] = 54154;
((int32_t *)t289->p)[635] = 54210;
((int32_t *)t289->p)[636] = 54267;
((int32_t *)t289->p)[637] = 54323;
((int32_t *)t289->p)[638] = 54379;
((int32_t *)t289->p)[639] = 54435;
((int32_t *)t289->p)[640] = 54491;
((int32_t *)t289->p)[641] = 54547;
((int32_t *)t289->p)[642] = 54603;
((int32_t *)t289->p)[643] = 54658;
((int32_t *)t289->p)[644] = 54714;
((int32_t *)t289->p)[645] = 54769;
((int32_t *)t289->p)[646] = 54824;
((int32_t *)t289->p)[647] = 54879;
((int32_t *)t289->p)[648] = 54934;
((int32_t *)t289->p)[649] = 54989;
((int32_t *)t289->p)[650] = 55043;
((int32_t *)t289->p)[651] = 55098;
((int32_t *)t289->p)[652] = 55152;
((int32_t *)t289->p)[653] = 55206;
((int32_t *)t289->p)[654] = 55260;
((int32_t *)t289->p)[655] = 55314;
((int32_t *)t289->p)[656] = 55368;
((int32_t *)t289->p)[657] = 55422;
((int32_t *)t289->p)[658] = 55476;
((int32_t *)t289->p)[659] = 55529;
((int32_t *)t289->p)[660] = 55582;
((int32_t *)t289->p)[661] = 55636;
((int32_t *)t289->p)[662] = 55689;
((int32_t *)t289->p)[663] = 55742;
((int32_t *)t289->p)[664] = 55794;
((int32_t *)t289->p)[665] = 55847;
((int32_t *)t289->p)[666] = 55900;
((int32_t *)t289->p)[667] = 55952;
((int32_t *)t289->p)[668] = 56004;
((int32_t *)t289->p)[669] = 56056;
((int32_t *)t289->p)[670] = 56108;
((int32_t *)t289->p)[671] = 56160;
((int32_t *)t289->p)[672] = 56212;
((int32_t *)t289->p)[673] = 56264;
((int32_t *)t289->p)[674] = 56315;
((int32_t *)t289->p)[675] = 56367;
((int32_t *)t289->p)[676] = 56418;
((int32_t *)t289->p)[677] = 56469;
((int32_t *)t289->p)[678] = 56520;
((int32_t *)t289->p)[679] = 56571;
((int32_t *)t289->p)[680] = 56621;
((int32_t *)t289->p)[681] = 56672;
((int32_t *)t289->p)[682] = 56722;
((int32_t *)t289->p)[683] = 56773;
((int32_t *)t289->p)[684] = 56823;
((int32_t *)t289->p)[685] = 56873;
((int32_t *)t289->p)[686] = 56923;
((int32_t *)t289->p)[687] = 56972;
((int32_t *)t289->p)[688] = 57022;
((int32_t *)t289->p)[689] = 57072;
((int32_t *)t289->p)[690] = 57121;
((int32_t *)t289->p)[691] = 57170;
((int32_t *)t289->p)[692] = 57219;
((int32_t *)t289->p)[693] = 57268;
((int32_t *)t289->p)[694] = 57317;
((int32_t *)t289->p)[695] = 57366;
((int32_t *)t289->p)[696] = 57414;
((int32_t *)t289->p)[697] = 57463;
((int32_t *)t289->p)[698] = 57511;
((int32_t *)t289->p)[699] = 57559;
((int32_t *)t289->p)[700] = 57607;
((int32_t *)t289->p)[701] = 57655;
((int32_t *)t289->p)[702] = 57703;
((int32_t *)t289->p)[703] = 57750;
((int32_t *)t289->p)[704] = 57798;
((int32_t *)t289->p)[705] = 57845;
((int32_t *)t289->p)[706] = 57892;
((int32_t *)t289->p)[707] = 57939;
((int32_t *)t289->p)[708] = 57986;
((int32_t *)t289->p)[709] = 58033;
((int32_t *)t289->p)[710] = 58079;
((int32_t *)t289->p)[711] = 58126;
((int32_t *)t289->p)[712] = 58172;
((int32_t *)t289->p)[713] = 58219;
((int32_t *)t289->p)[714] = 58265;
((int32_t *)t289->p)[715] = 58311;
((int32_t *)t289->p)[716] = 58356;
((int32_t *)t289->p)[717] = 58402;
((int32_t *)t289->p)[718] = 58448;
((int32_t *)t289->p)[719] = 58493;
((int32_t *)t289->p)[720] = 58538;
((int32_t *)t289->p)[721] = 58583;
((int32_t *)t289->p)[722] = 58628;
((int32_t *)t289->p)[723] = 58673;
((int32_t *)t289->p)[724] = 58718;
((int32_t *)t289->p)[725] = 58763;
((int32_t *)t289->p)[726] = 58807;
((int32_t *)t289->p)[727] = 58851;
((int32_t *)t289->p)[728] = 58896;
((int32_t *)t289->p)[729] = 58940;
((int32_t *)t289->p)[730] = 58983;
((int32_t *)t289->p)[731] = 59027;
((int32_t *)t289->p)[732] = 59071;
((int32_t *)t289->p)[733] = 59114;
((int32_t *)t289->p)[734] = 59158;
((int32_t *)t289->p)[735] = 59201;
((int32_t *)t289->p)[736] = 59244;
((int32_t *)t289->p)[737] = 59287;
((int32_t *)t289->p)[738] = 59330;
((int32_t *)t289->p)[739] = 59372;
((int32_t *)t289->p)[740] = 59415;
((int32_t *)t289->p)[741] = 59457;
((int32_t *)t289->p)[742] = 59499;
((int32_t *)t289->p)[743] = 59541;
((int32_t *)t289->p)[744] = 59583;
((int32_t *)t289->p)[745] = 59625;
((int32_t *)t289->p)[746] = 59667;
((int32_t *)t289->p)[747] = 59708;
((int32_t *)t289->p)[748] = 59750;
((int32_t *)t289->p)[749] = 59791;
((int32_t *)t289->p)[750] = 59832;
((int32_t *)t289->p)[751] = 59873;
((int32_t *)t289->p)[752] = 59914;
((int32_t *)t289->p)[753] = 59954;
((int32_t *)t289->p)[754] = 59995;
((int32_t *)t289->p)[755] = 60035;
((int32_t *)t289->p)[756] = 60075;
((int32_t *)t289->p)[757] = 60116;
((int32_t *)t289->p)[758] = 60156;
((int32_t *)t289->p)[759] = 60195;
((int32_t *)t289->p)[760] = 60235;
((int32_t *)t289->p)[761] = 60275;
((int32_t *)t289->p)[762] = 60314;
((int32_t *)t289->p)[763] = 60353;
((int32_t *)t289->p)[764] = 60392;
((int32_t *)t289->p)[765] = 60431;
((int32_t *)t289->p)[766] = 60470;
((int32_t *)t289->p)[767] = 60509;
((int32_t *)t289->p)[768] = 60547;
((int32_t *)t289->p)[769] = 60586;
((int32_t *)t289->p)[770] = 60624;
((int32_t *)t289->p)[771] = 60662;
((int32_t *)t289->p)[772] = 60700;
((int32_t *)t289->p)[773] = 60738;
((int32_t *)t289->p)[774] = 60776;
((int32_t *)t289->p)[775] = 60813;
((int32_t *)t289->p)[776] = 60851;
((int32_t *)t289->p)[777] = 60888;
((int32_t *)t289->p)[778] = 60925;
((int32_t *)t289->p)[779] = 60962;
((int32_t *)t289->p)[780] = 60999;
((int32_t *)t289->p)[781] = 61035;
((int32_t *)t289->p)[782] = 61072;
((int32_t *)t289->p)[783] = 61108;
((int32_t *)t289->p)[784] = 61145;
((int32_t *)t289->p)[785] = 61181;
((int32_t *)t289->p)[786] = 61217;
((int32_t *)t289->p)[787] = 61253;
((int32_t *)t289->p)[788] = 61288;
((int32_t *)t289->p)[789] = 61324;
((int32_t *)t289->p)[790] = 61359;
((int32_t *)t289->p)[791] = 61394;
((int32_t *)t289->p)[792] = 61429;
((int32_t *)t289->p)[793] = 61464;
((int32_t *)t289->p)[794] = 61499;
((int32_t *)t289->p)[795] = 61534;
((int32_t *)t289->p)[796] = 61568;
((int32_t *)t289->p)[797] = 61603;
((int32_t *)t289->p)[798] = 61637;
((int32_t *)t289->p)[799] = 61671;
((int32_t *)t289->p)[800] = 61705;
((int32_t *)t289->p)[801] = 61739;
((int32_t *)t289->p)[802] = 61772;
((int32_t *)t289->p)[803] = 61806;
((int32_t *)t289->p)[804] = 61839;
((int32_t *)t289->p)[805] = 61873;
((int32_t *)t289->p)[806] = 61906;
((int32_t *)t289->p)[807] = 61939;
((int32_t *)t289->p)[808] = 61971;
((int32_t *)t289->p)[809] = 62004;
((int32_t *)t289->p)[810] = 62036;
((int32_t *)t289->p)[811] = 62069;
((int32_t *)t289->p)[812] = 62101;
((int32_t *)t289->p)[813] = 62133;
((int32_t *)t289->p)[814] = 62165;
((int32_t *)t289->p)[815] = 62197;
((int32_t *)t289->p)[816] = 62228;
((int32_t *)t289->p)[817] = 62260;
((int32_t *)t289->p)[818] = 62291;
((int32_t *)t289->p)[819] = 62322;
((int32_t *)t289->p)[820] = 62353;
((int32_t *)t289->p)[821] = 62384;
((int32_t *)t289->p)[822] = 62415;
((int32_t *)t289->p)[823] = 62445;
((int32_t *)t289->p)[824] = 62476;
((int32_t *)t289->p)[825] = 62506;
((int32_t *)t289->p)[826] = 62536;
((int32_t *)t289->p)[827] = 62566;
((int32_t *)t289->p)[828] = 62596;
((int32_t *)t289->p)[829] = 62626;
((int32_t *)t289->p)[830] = 62655;
((int32_t *)t289->p)[831] = 62685;
((int32_t *)t289->p)[832] = 62714;
((int32_t *)t289->p)[833] = 62743;
((int32_t *)t289->p)[834] = 62772;
((int32_t *)t289->p)[835] = 62801;
((int32_t *)t289->p)[836] = 62830;
((int32_t *)t289->p)[837] = 62858;
((int32_t *)t289->p)[838] = 62886;
((int32_t *)t289->p)[839] = 62915;
((int32_t *)t289->p)[840] = 62943;
((int32_t *)t289->p)[841] = 62971;
((int32_t *)t289->p)[842] = 62998;
((int32_t *)t289->p)[843] = 63026;
((int32_t *)t289->p)[844] = 63054;
((int32_t *)t289->p)[845] = 63081;
((int32_t *)t289->p)[846] = 63108;
((int32_t *)t289->p)[847] = 63135;
((int32_t *)t289->p)[848] = 63162;
((int32_t *)t289->p)[849] = 63189;
((int32_t *)t289->p)[850] = 63215;
((int32_t *)t289->p)[851] = 63242;
((int32_t *)t289->p)[852] = 63268;
((int32_t *)t289->p)[853] = 63294;
((int32_t *)t289->p)[854] = 63320;
((int32_t *)t289->p)[855] = 63346;
((int32_t *)t289->p)[856] = 63372;
((int32_t *)t289->p)[857] = 63397;
((int32_t *)t289->p)[858] = 63423;
((int32_t *)t289->p)[859] = 63448;
((int32_t *)t289->p)[860] = 63473;
((int32_t *)t289->p)[861] = 63498;
((int32_t *)t289->p)[862] = 63523;
((int32_t *)t289->p)[863] = 63547;
((int32_t *)t289->p)[864] = 63572;
((int32_t *)t289->p)[865] = 63596;
((int32_t *)t289->p)[866] = 63621;
((int32_t *)t289->p)[867] = 63645;
((int32_t *)t289->p)[868] = 63668;
((int32_t *)t289->p)[869] = 63692;
((int32_t *)t289->p)[870] = 63716;
((int32_t *)t289->p)[871] = 63739;
((int32_t *)t289->p)[872] = 63763;
((int32_t *)t289->p)[873] = 63786;
((int32_t *)t289->p)[874] = 63809;
((int32_t *)t289->p)[875] = 63832;
((int32_t *)t289->p)[876] = 63854;
((int32_t *)t289->p)[877] = 63877;
((int32_t *)t289->p)[878] = 63899;
((int32_t *)t289->p)[879] = 63922;
((int32_t *)t289->p)[880] = 63944;
((int32_t *)t289->p)[881] = 63966;
((int32_t *)t289->p)[882] = 63987;
((int32_t *)t289->p)[883] = 64009;
((int32_t *)t289->p)[884] = 64031;
((int32_t *)t289->p)[885] = 64052;
((int32_t *)t289->p)[886] = 64073;
((int32_t *)t289->p)[887] = 64094;
((int32_t *)t289->p)[888] = 64115;
((int32_t *)t289->p)[889] = 64136;
((int32_t *)t289->p)[890] = 64156;
((int32_t *)t289->p)[891] = 64177;
((int32_t *)t289->p)[892] = 64197;
((int32_t *)t289->p)[893] = 64217;
((int32_t *)t289->p)[894] = 64237;
((int32_t *)t289->p)[895] = 64257;
((int32_t *)t289->p)[896] = 64277;
((int32_t *)t289->p)[897] = 64296;
((int32_t *)t289->p)[898] = 64316;
((int32_t *)t289->p)[899] = 64335;
((int32_t *)t289->p)[900] = 64354;
((int32_t *)t289->p)[901] = 64373;
((int32_t *)t289->p)[902] = 64392;
((int32_t *)t289->p)[903] = 64410;
((int32_t *)t289->p)[904] = 64429;
((int32_t *)t289->p)[905] = 64447;
((int32_t *)t289->p)[906] = 64465;
((int32_t *)t289->p)[907] = 64483;
((int32_t *)t289->p)[908] = 64501;
((int32_t *)t289->p)[909] = 64519;
((int32_t *)t289->p)[910] = 64536;
((int32_t *)t289->p)[911] = 64554;
((int32_t *)t289->p)[912] = 64571;
((int32_t *)t289->p)[913] = 64588;
((int32_t *)t289->p)[914] = 64605;
((int32_t *)t289->p)[915] = 64622;
((int32_t *)t289->p)[916] = 64639;
((int32_t *)t289->p)[917] = 64655;
((int32_t *)t289->p)[918] = 64672;
((int32_t *)t289->p)[919] = 64688;
((int32_t *)t289->p)[920] = 64704;
((int32_t *)t289->p)[921] = 64720;
((int32_t *)t289->p)[922] = 64735;
((int32_t *)t289->p)[923] = 64751;
((int32_t *)t289->p)[924] = 64766;
((int32_t *)t289->p)[925] = 64782;
((int32_t *)t289->p)[926] = 64797;
((int32_t *)t289->p)[927] = 64812;
((int32_t *)t289->p)[928] = 64827;
((int32_t *)t289->p)[929] = 64841;
((int32_t *)t289->p)[930] = 64856;
((int32_t *)t289->p)[931] = 64870;
((int32_t *)t289->p)[932] = 64884;
((int32_t *)t289->p)[933] = 64899;
((int32_t *)t289->p)[934] = 64912;
((int32_t *)t289->p)[935] = 64926;
((int32_t *)t289->p)[936] = 64940;
((int32_t *)t289->p)[937] = 64953;
((int32_t *)t289->p)[938] = 64967;
((int32_t *)t289->p)[939] = 64980;
((int32_t *)t289->p)[940] = 64993;
((int32_t *)t289->p)[941] = 65006;
((int32_t *)t289->p)[942] = 65018;
((int32_t *)t289->p)[943] = 65031;
((int32_t *)t289->p)[944] = 65043;
((int32_t *)t289->p)[945] = 65055;
((int32_t *)t289->p)[946] = 65067;
((int32_t *)t289->p)[947] = 65079;
((int32_t *)t289->p)[948] = 65091;
((int32_t *)t289->p)[949] = 65103;
((int32_t *)t289->p)[950] = 65114;
((int32_t *)t289->p)[951] = 65126;
((int32_t *)t289->p)[952] = 65137;
((int32_t *)t289->p)[953] = 65148;
((int32_t *)t289->p)[954] = 65159;
((int32_t *)t289->p)[955] = 65169;
((int32_t *)t289->p)[956] = 65180;
((int32_t *)t289->p)[957] = 65190;
((int32_t *)t289->p)[958] = 65200;
((int32_t *)t289->p)[959] = 65210;
((int32_t *)t289->p)[960] = 65220;
((int32_t *)t289->p)[961] = 65230;
((int32_t *)t289->p)[962] = 65240;
((int32_t *)t289->p)[963] = 65249;
((int32_t *)t289->p)[964] = 65259;
((int32_t *)t289->p)[965] = 65268;
((int32_t *)t289->p)[966] = 65277;
((int32_t *)t289->p)[967] = 65286;
((int32_t *)t289->p)[968] = 65294;
((int32_t *)t289->p)[969] = 65303;
((int32_t *)t289->p)[970] = 65311;
((int32_t *)t289->p)[971] = 65320;
((int32_t *)t289->p)[972] = 65328;
((int32_t *)t289->p)[973] = 65336;
((int32_t *)t289->p)[974] = 65343;
((int32_t *)t289->p)[975] = 65351;
((int32_t *)t289->p)[976] = 65358;
((int32_t *)t289->p)[977] = 65366;
((int32_t *)t289->p)[978] = 65373;
((int32_t *)t289->p)[979] = 65380;
((int32_t *)t289->p)[980] = 65387;
((int32_t *)t289->p)[981] = 65393;
((int32_t *)t289->p)[982] = 65400;
((int32_t *)t289->p)[983] = 65406;
((int32_t *)t289->p)[984] = 65413;
((int32_t *)t289->p)[985] = 65419;
((int32_t *)t289->p)[986] = 65425;
((int32_t *)t289->p)[987] = 65430;
((int32_t *)t289->p)[988] = 65436;
((int32_t *)t289->p)[989] = 65442;
((int32_t *)t289->p)[990] = 65447;
((int32_t *)t289->p)[991] = 65452;
((int32_t *)t289->p)[992] = 65457;
((int32_t *)t289->p)[993] = 65462;
((int32_t *)t289->p)[994] = 65467;
((int32_t *)t289->p)[995] = 65471;
((int32_t *)t289->p)[996] = 65476;
((int32_t *)t289->p)[997] = 65480;
((int32_t *)t289->p)[998] = 65484;
((int32_t *)t289->p)[999] = 65488;
((int32_t *)t289->p)[1000] = 65492;
((int32_t *)t289->p)[1001] = 65495;
((int32_t *)t289->p)[1002] = 65499;
((int32_t *)t289->p)[1003] = 65502;
((int32_t *)t289->p)[1004] = 65505;
((int32_t *)t289->p)[1005] = 65508;
((int32_t *)t289->p)[1006] = 65511;
((int32_t *)t289->p)[1007] = 65514;
((int32_t *)t289->p)[1008] = 65516;
((int32_t *)t289->p)[1009] = 65519;
((int32_t *)t289->p)[1010] = 65521;
((int32_t *)t289->p)[1011] = 65523;
((int32_t *)t289->p)[1012] = 65525;
((int32_t *)t289->p)[1013] = 65527;
((int32_t *)t289->p)[1014] = 65528;
((int32_t *)t289->p)[1015] = 65530;
((int32_t *)t289->p)[1016] = 65531;
((int32_t *)t289->p)[1017] = 65532;
((int32_t *)t289->p)[1018] = 65533;
((int32_t *)t289->p)[1019] = 65534;
((int32_t *)t289->p)[1020] = 65535;
((int32_t *)t289->p)[1021] = 65535;
((int32_t *)t289->p)[1022] = 65536;
((int32_t *)t289->p)[1023] = 65536;
((int32_t *)t289->p)[1024] = 65536;
{ static const int32_t D[] = { 0, 2, 4, 0 }; tn_drop_ks(ks, ksd, (void *)(t288->f4), D); }
t288->f4 = t289;
}
static void f_0init2(void) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_0globals * t290 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t291 = tn_arr_new_in(ks, 25, 4, 50331734);
((int32_t *)t291->p)[0] = 44;
((int32_t *)t291->p)[1] = 57;
((int32_t *)t291->p)[2] = 64;
((int32_t *)t291->p)[3] = 69;
((int32_t *)t291->p)[4] = 72;
((int32_t *)t291->p)[5] = 96;
((int32_t *)t291->p)[6] = 118;
((int32_t *)t291->p)[7] = 132;
((int32_t *)t291->p)[8] = 142;
((int32_t *)t291->p)[9] = 148;
((int32_t *)t291->p)[10] = 156;
((int32_t *)t291->p)[11] = 183;
((int32_t *)t291->p)[12] = 204;
((int32_t *)t291->p)[13] = 219;
((int32_t *)t291->p)[14] = 228;
((int32_t *)t291->p)[15] = 224;
((int32_t *)t291->p)[16] = 252;
((int32_t *)t291->p)[17] = 280;
((int32_t *)t291->p)[18] = 300;
((int32_t *)t291->p)[19] = 312;
((int32_t *)t291->p)[20] = 300;
((int32_t *)t291->p)[21] = 325;
((int32_t *)t291->p)[22] = 360;
((int32_t *)t291->p)[23] = 385;
((int32_t *)t291->p)[24] = 400;
{ static const int32_t D[] = { 0, 2, 4, 0 }; tn_drop_ks(ks, ksd, (void *)(t290->f0), D); }
t290->f0 = t291;
S_0globals * t292 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t293 = tn_arr_new_in(ks, 15, 4, 50331742);
((int32_t *)t293->p)[0] = 1200;
((int32_t *)t293->p)[1] = 1050;
((int32_t *)t293->p)[2] = 1260;
((int32_t *)t293->p)[3] = 1410;
((int32_t *)t293->p)[4] = 1500;
((int32_t *)t293->p)[5] = 1000;
((int32_t *)t293->p)[6] = 875;
((int32_t *)t293->p)[7] = 1050;
((int32_t *)t293->p)[8] = 1175;
((int32_t *)t293->p)[9] = 1250;
((int32_t *)t293->p)[10] = 640;
((int32_t *)t293->p)[11] = 560;
((int32_t *)t293->p)[12] = 672;
((int32_t *)t293->p)[13] = 752;
((int32_t *)t293->p)[14] = 800;
{ static const int32_t D[] = { 0, 2, 4, 0 }; tn_drop_ks(ks, ksd, (void *)(t292->f1), D); }
t292->f1 = t293;
S_0globals * t294 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t295 = tn_arr_new_in(ks, 15, 4, 50331747);
((int32_t *)t295->p)[0] = 50;
((int32_t *)t295->p)[1] = 50;
((int32_t *)t295->p)[2] = 50;
((int32_t *)t295->p)[3] = 50;
((int32_t *)t295->p)[4] = 50;
((int32_t *)t295->p)[5] = 60;
((int32_t *)t295->p)[6] = 50;
((int32_t *)t295->p)[7] = 40;
((int32_t *)t295->p)[8] = 30;
((int32_t *)t295->p)[9] = 1073741824;
((int32_t *)t295->p)[10] = 5;
((int32_t *)t295->p)[11] = 10;
((int32_t *)t295->p)[12] = 15;
((int32_t *)t295->p)[13] = 20;
((int32_t *)t295->p)[14] = 30;
{ static const int32_t D[] = { 0, 2, 4, 0 }; tn_drop_ks(ks, ksd, (void *)(t294->f2), D); }
t294->f2 = t295;
}
static S_1_Battle__26 * f_battle_of_real_Fix_(S_1_BwScene__6 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, S_1_Ways__25 * v7) {
int32_t t296 = v0.f4;
int32_t t297 = v0.f5;
S_3_Fix t298 = v0.f0;
S_3_Fix t299 = v0.f1;
S_3_Fix t300 = v0.f2;
int32_t t301 = v0.f3;
S_1_Battle__26 * t302 = tn_alloc(sizeof(S_1_Battle__26));
t302->f0 = v1;
t302->f1 = v2;
t302->f2 = v3;
t302->f3 = v4;
t302->f4 = v5;
t302->f5 = v7;
t302->f6 = v6;
t302->f7 = t296;
t302->f8 = t297;
t302->f9 = t298;
t302->f10 = t299;
t302->f11 = t300;
t302->f12 = (t301 != 0);
return t302;
}
static tn_arr * f_look_real_Fix_(S_1_Battle__26 * v0, tn_arr * v1, S_3_Fix v2, tn_arr * v3, tn_arr * v4) {
int32_t v5;
S_3_Fix v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
S_1_BwMarch__10 v10;
S_3_Fix v11;
tn_arr * v12;
int32_t v13;
S_1_BwSpot__7 v14;
S_3_Fix v15;
S_3_Fix v16;
S_3_Fix v17;
S_3_Fix v18;
S_3_Fix v19;
S_3_Fix v20;
int32_t v21;
int32_t v22;
int32_t v23;
int32_t v24;
S_1_BwMarch__10 v25;
int32_t v26;
S_3_Fix v27;
S_3_Fix v28;
S_3_Fix v29;
S_3_Fix v30;
S_1_BwMarch__10 v31;
S_3_Fix v32;
S_3_Fix v33;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t303 = v0->f0;
int32_t t304 = t303->len;
v5 = t304;
S_3_Fix t305 = f_zero_real_Fix_(v0);
v6 = t305;
#if __SIZEOF_POINTER__ == 8
tn_arr * t306 = tn_arr_new(0, 8, 50332202);
#else
tn_arr * t306 = tn_arr_new(0, 4, 50332202);
#endif
v7 = t306;
int32_t t307 = v5;
{
for (v8 = 0; v8 < t307; v8++) { 
tn_arr * t309 = tn_arr_new(0, 4, 50332203);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((tn_arr * *)v7->p)[v7->len++] = t309;
}

}

tn_arr * t310 = v0->f4;
int32_t t311 = t310->len;
int32_t t312 = t311;
{
for (v9 = 0; v9 < t312; v9++) { 
tn_arr * t314 = v0->f4;
int64_t t315 = (int64_t)v9;
if (__builtin_expect((uint64_t)t315 >= (uint64_t)t314->len, 0)) tn_panic(1, 50332205, t315, t314->len);
S_1_BwMarch__10 t316 = ((S_1_BwMarch__10 *)t314->p)[t315];
v10 = t316;
S_3_Fix t317 = v10.f0;
uint8_t t318 = f___real_14(v2, t317);
uint8_t t319 = t318;
if (t319) {
S_3_Fix t320 = v10.f2;
S_3_Fix t321 = f_part_real(t320, INT64_C(2));
S_3_Fix t322 = v10.f0;
uint8_t t323 = f___real_14(t321, t322);
t319 = t323;
}
if ((!t319)) {
int32_t t324 = v10.f6;
int64_t t325 = (int64_t)t324;
if (__builtin_expect((uint64_t)t325 >= (uint64_t)v7->len, 0)) tn_panic(1, 50332206, t325, v7->len);
tn_arr * t326 = ((tn_arr * *)v7->p)[t325];
if (__builtin_expect(t326->len == t326->cap, 0)) tn_grow(t326, 4);
((int32_t *)t326->p)[t326->len++] = v9;
}
}

}

int32_t t327 = v0->f8;
S_3_Fix t328 = f_front_real_Fix_(v0, t327);
tn_arr * t329 = v0->f3;
int32_t t330 = v0->f8;
int64_t t331 = (int64_t)t330;
if (__builtin_expect((uint64_t)t331 >= (uint64_t)t329->len, 0)) tn_panic(1, 50332208, t331, t329->len);
S_3_Fix t332 = ((S_1_BwSide__9 *)t329->p)[t331].f1;
S_3_Fix t333 = f___real_12(t328, t332);
v11 = t333;
tn_arr * t334 = tn_arr_new(0, sizeof(S_2_BwState__5), 50332209);
v12 = t334;
int32_t t335 = v5;
{
for (v13 = 0; v13 < t335; v13++) { 
tn_arr * t337 = v0->f0;
int64_t t338 = (int64_t)v13;
if (__builtin_expect((uint64_t)t338 >= (uint64_t)t337->len, 0)) tn_panic(1, 50332211, t338, t337->len);
S_1_BwSpot__7 t339 = ((S_1_BwSpot__7 *)t337->p)[t338];
v14 = t339;
v15 = v6;
v16 = v6;
S_3_Fix t340 = f_endless_real_Fix_(v0);
v17 = t340;
v18 = v17;
v19 = v6;
v20 = v6;
v21 = 0;
v22 = 0;
v23 = (-1);
int64_t t341 = (int64_t)v13;
if (__builtin_expect((uint64_t)t341 >= (uint64_t)v7->len, 0)) tn_panic(1, 50332221, t341, v7->len);
tn_arr * t342 = ((tn_arr * *)v7->p)[t341];
tn_arr * t343 = t342;
int32_t t344 = t343->len;
int64_t l345 = v3->len; void *d345 = v3->p;
for (int64_t it343 = 0; it343 < t344; it343++) { 
v24 = ((int32_t *)t343->p)[it343];
tn_arr * t347 = v0->f4;
int64_t t348 = (int64_t)v24;
if (__builtin_expect((uint64_t)t348 >= (uint64_t)t347->len, 0)) tn_panic(1, 50332222, t348, t347->len);
S_1_BwMarch__10 t349 = ((S_1_BwMarch__10 *)t347->p)[t348];
v25 = t349;
int32_t t350 = v25.f7;
int32_t t351 = v25.f8;
int32_t t352; if (__builtin_expect(__builtin_add_overflow(t350, t351, &t352), 0)) tn_panic(217, 50332223, 0, 0);
v26 = t352;
int32_t t353 = v25.f4;
int32_t t354 = v0->f7;
if ((t353 < t354)) {
int32_t t355 = v0->f7;
int32_t t356; if (__builtin_expect(__builtin_mul_overflow(v13, t355, &t356), 0)) tn_panic(217, 50332224, 0, 0);
int32_t t357 = v25.f4;
int32_t t358; if (__builtin_expect(__builtin_add_overflow(t356, t357, &t358), 0)) tn_panic(217, 50332224, 0, 0);
int64_t t359 = (int64_t)t358;
if (__builtin_expect((uint64_t)t359 >= (uint64_t)l345, 0)) tn_panic(1, 50332224, t359, l345);
int32_t t360 = ((int32_t *)d345)[t359];
int32_t t361; if (__builtin_expect(__builtin_add_overflow(t360, v26, &t361), 0)) tn_panic(217, 50332224, 0, 0);
((int32_t *)d345)[t359] = t361;
}
tn_arr * t362 = v0->f3;
int32_t t363 = v25.f4;
int64_t t364 = (int64_t)t363;
if (__builtin_expect((uint64_t)t364 >= (uint64_t)t362->len, 0)) tn_panic(1, 50332225, t364, t362->len);
S_3_Fix t365 = ((S_1_BwSide__9 *)t362->p)[t364].f1;
v27 = t365;
S_3_Fix t366 = v25.f0;
S_3_Fix t367 = f___real_12(t366, v27);
v28 = t367;
S_3_Fix t368 = v25.f1;
S_3_Fix t369 = f___real_12(t368, v27);
v29 = t369;
int32_t t370 = v25.f4;
int32_t t371 = v14.f5;
uint8_t t372 = f_ally_real_Fix_(v0, t370, t371);
if (t372) {
int32_t t373; if (__builtin_expect(__builtin_add_overflow(v22, v26, &t373), 0)) tn_panic(217, 50332229, 0, 0);
v22 = t373;
S_3_Fix t374 = v14.f0;
S_3_Fix t375 = f_times_real(t374, ((int64_t)v26));
S_3_Fix t376 = f___real(v16, t375);
v16 = t376;
S_3_Fix t377 = f_least_real_Fix_(v18, v28);
v18 = t377;
S_3_Fix t378 = f_most_real_Fix_(v20, v29);
v20 = t378;
} else {
int32_t t379; if (__builtin_expect(__builtin_add_overflow(v21, v26, &t379), 0)) tn_panic(217, 50332234, 0, 0);
v21 = t379;
tn_arr * t380 = v0->f3;
int32_t t381 = v25.f4;
int64_t t382 = (int64_t)t381;
if (__builtin_expect((uint64_t)t382 >= (uint64_t)t380->len, 0)) tn_panic(1, 50332235, t382, t380->len);
S_3_Fix t383 = ((S_1_BwSide__9 *)t380->p)[t382].f0;
S_3_Fix t384 = f_times_real(t383, ((int64_t)v26));
S_3_Fix t385 = f___real(v15, t384);
v15 = t385;
S_3_Fix t386 = f_least_real_Fix_(v17, v28);
v17 = t386;
S_3_Fix t387 = f_most_real_Fix_(v19, v29);
v19 = t387;
uint8_t t388 = (v23 < 0);
if (t388) {
int32_t t389 = v25.f4;
int32_t t390 = v0->f8;
uint8_t t391 = f_ally_real_Fix_(v0, t389, t390);
t388 = (!t391);
}
if (t388) {
int32_t t392 = v25.f4;
v23 = t392;
}
}
}


int32_t t393 = v14.f8;
int32_t t394 = v14.f10;
S_3_Fix t395 = f_number_real_Fix_(v0, (((int64_t)t393) + ((int64_t)t394)));
v30 = t395;
tn_arr * t396 = v0->f4;
tn_arr * t397 = t396;
int32_t t398 = t397->len;
for (int64_t it397 = 0; it397 < t398; it397++) { 
v31 = ((S_1_BwMarch__10 *)t397->p)[it397];
int32_t t400 = v31.f5;
uint8_t t401 = (t400 != v13);
if (!t401) {
int32_t t402 = v31.f8;
t401 = (t402 == 0);
}
if (t401) {
continue;
}
int32_t t403 = v31.f8;
S_3_Fix t404 = f_number_real_Fix_(v0, ((int64_t)t403));
S_3_Fix t405 = f_least_real_Fix_(t404, v30);
v32 = t405;
int32_t t406 = v31.f4;
int32_t t407 = v0->f8;
if ((t406 != t407)) {
int32_t t408 = v31.f4;
S_3_Fix t409 = f_row_time_real_Fix_(v0, t408);
S_3_Fix t410 = f___real_12(v11, t409);
int64_t t411 = f_floored_real(t410);
S_3_Fix t412 = f_number_real_Fix_(v0, (INT64_C(6) * t411));
S_3_Fix t413 = f_least_real_Fix_(v32, t412);
v32 = t413;
}
S_3_Fix t414 = f___real_10(v30, v32);
v30 = t414;
}


int64_t t415 = (int64_t)v13;
if (__builtin_expect((uint64_t)t415 >= (uint64_t)v1->len, 0)) tn_panic(1, 50332248, t415, v1->len);
int32_t t416 = ((int32_t *)v1->p)[t415];
S_3_Fix t417 = f_number_real_Fix_(v0, ((int64_t)t416));
S_3_Fix t418 = f___real_10(v30, t417);
v30 = t418;
S_3_Fix t419;
int32_t t420 = v14.f11;
uint8_t t421 = (t420 != 0);
switch (t421) {
case INT64_C(1):
{
S_3_Fix t422 = f_most_real_Fix_(v30, v6);
t419 = t422;
break;
}
default: {
t419 = v6;
break;
}
}
v33 = t419;
int64_t t423 = (int64_t)v13;
if (__builtin_expect((uint64_t)t423 >= (uint64_t)v4->len, 0)) tn_panic(1, 50332250, t423, v4->len);
((S_2_BwTimes__12 *)v4->p)[t423] = ((S_2_BwTimes__12){ .f0 = v17, .f1 = v18, .f2 = v19, .f3 = v20 });
tn_arr * t424 = v0->f3;
int32_t t425 = v14.f5;
int64_t t426 = (int64_t)t425;
if (__builtin_expect((uint64_t)t426 >= (uint64_t)t424->len, 0)) tn_panic(1, 50332255, t426, t424->len);
S_3_Fix t427 = ((S_1_BwSide__9 *)t424->p)[t426].f0;
S_3_Fix t428 = f___real_11(v33, t427);
S_3_Fix t429 = v14.f0;
S_3_Fix t430 = f___real_11(v33, t429);
int32_t t431; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t431), 0)) tn_panic(217, 50332257, 0, 0);
S_2_BwState__5 t432 = (S_2_BwState__5){ .f0 = v33, .f1 = v15, .f2 = v16, .f3 = t428, .f4 = t430, .f5 = t431, .f6 = v21, .f7 = v22, .f8 = v23 };
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, sizeof(S_2_BwState__5));
((S_2_BwState__5 *)v12->p)[v12->len++] = t432;
}

}

return v12;
}
static tn_arr * f_think_real_Fix_(S_2_Think__27 * v0) {
tn_arr * v1;
int32_t v2;
S_2_Ranks__31 * v3;
S_2_Free * v4;
S_2_Rank__32 v5;
tn_arr * t433 = tn_arr_new(0, sizeof(S_2_BwOrder__13), 50332178);
v1 = t433;
S_2_BwMind__14 * t434 = v0->f1;
int32_t t435 = t434->f24;
v2 = t435;
S_2_BwMind__14 * t436 = v0->f1;
int32_t t437 = t436->f22;
uint8_t t438 = (t437 == 1);
if (t438) {
t438 = (v2 == 1);
}
uint8_t t439 = t438;
if (t439) {
S_1_Battle__26 * t440 = v0->f0;
S_3_Fix t441 = t440->f9;
S_2_BwMind__14 * t442 = v0->f1;
S_3_Fix t443 = t442->f10;
uint8_t t444 = f___real_14(t441, t443);
t439 = (!t444);
}
if (t439) {
v2 = 2;
S_1_Battle__26 * t445 = v0->f0;
S_3_Fix t446 = f_zero_real_Fix_(t445);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, sizeof(S_2_BwOrder__13));
((S_2_BwOrder__13 *)v1->p)[v1->len++] = ((S_2_BwOrder__13){ .f0 = t446, .f1 = 3, .f2 = 0, .f3 = v2, .f4 = 0 });
}
S_2_Ranks__31 * t447 = f__ranks_real_Fix_(v0, v2);
v3 = t447;
tn_arr * t448 = v3->f0;
S_2_Free * t449 = f__free_real_Fix_(v0, t448);
v4 = t449;
S_2_BwMind__14 * t450 = v0->f1;
int32_t t451 = t450->f26;
if ((t451 == 0)) {
tn_arr * t452 = v3->f1;
f__fill_real_Fix_(v0, t452, v4, v1);
return v1;
}
tn_arr * t453 = v3->f0;
tn_arr * t454 = t453;
for (int64_t it454 = 0; it454 < t454->len; it454++) { 
v5 = ((S_2_Rank__32 *)t454->p)[it454];
int32_t t456 = v5.f3;
if ((t456 <= 0)) {
continue;
}
uint8_t t457;
int32_t t458 = v5.f0;
uint8_t t459 = (t458 == 3);
if (!t459) {
int32_t t460 = v5.f0;
t459 = (t460 == 0);
}
uint8_t t461 = t459;
switch (t461) {
case INT64_C(1):
{
tn_arr * t462 = v4->f0;
uint8_t t463 = f__send_real_Fix_(v0, v5, t462, v1);
t457 = t463;
break;
}
default: {
uint8_t t464 = f__build_real_Fix_(v0, v5, v4, v1);
t457 = t464;
break;
}
}
if (t457) {
break;
}
}


return v1;
}
static tn_arr * f_losses_by_tower_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
tn_arr * v5;
tn_arr * t465 = tn_arr_new(1, 4, 33554615);
((int32_t *)t465->p)[0] = 0;
v5 = t465;
int64_t t466 = (int64_t)0;
tn_enum * t467 = tn_alloc(sizeof(V1_0));
t467->tag = 0;
((V1_0 *)t467)->f0 = v5;
int32_t t468 = f_losses_real_Fix_(v0, v1, v2, v3, v4, t467);
if (__builtin_expect((uint64_t)t466 >= (uint64_t)v5->len, 0)) tn_panic(1, 33554616, t466, v5->len);
((int32_t *)v5->p)[t466] = t468;
return v5;
}
static int32_t f_ways_beside_real_Fix_(S_1_Battle__26 * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
S_1_Ways__25 * t469 = v0->f5;
tn_arr * t470 = t469->f5;
int64_t t471 = (int64_t)v1;
if (__builtin_expect((uint64_t)t471 >= (uint64_t)t470->len, 0)) tn_panic(1, 33554634, t471, t470->len);
int32_t t472 = ((int32_t *)t470->p)[t471];
if ((t472 >= 0)) {
S_1_Ways__25 * t473 = v0->f5;
tn_arr * t474 = t473->f5;
int64_t t475 = (int64_t)v1;
if (__builtin_expect((uint64_t)t475 >= (uint64_t)t474->len, 0)) tn_panic(1, 33554634, t475, t474->len);
int32_t t476 = ((int32_t *)t474->p)[t475];
return t476;
}
tn_arr * t477 = v0->f0;
int32_t t478 = t477->len;
v2 = t478;
v3 = 0;
int32_t t479 = v2;
{
for (v4 = 0; v4 < t479; v4++) { 
int32_t t481 = v2;
int32_t t482 = (v4 + 1);
int64_t t483 = v4;
int64_t t484 = v2;
int64_t t485 = t483 * t484;
int64_t t486 = INT64_C(0) + t485;
if (tn_counts_in(v3, INT64_C(1), t482, t481)) {
for (v5 = t482; v5 < t481; v5++) { 
S_1_Ways__25 * t488 = v0->f5;
tn_arr * t489 = t488->f0;
int32_t t490; if (__builtin_expect(__builtin_mul_overflow(v4, v2, &t490), 0)) tn_panic(217, 33554639, 0, 0);
int32_t t491; if (__builtin_expect(__builtin_add_overflow(t490, v5, &t491), 0)) tn_panic(217, 33554639, 0, 0);
int64_t t492 = (int64_t)t491;
if (__builtin_expect((uint64_t)t492 >= (uint64_t)t489->len, 0)) tn_panic(1, 33554639, t492, t489->len);
S_3_Fix t493 = ((S_3_Fix *)t489->p)[t492];
S_3_Fix t494 = f_zero_real_Fix_(v0);
uint8_t t495 = f___real_14(t493, t494);
uint8_t t496 = (!t495);
if (t496) {
int32_t t497; if (__builtin_expect(__builtin_mul_overflow(v4, v2, &t497), 0)) tn_panic(217, 33554639, 0, 0);
int32_t t498; if (__builtin_expect(__builtin_add_overflow(t497, v5, &t498), 0)) tn_panic(217, 33554639, 0, 0);
uint8_t t499 = f__beside_real_Fix_(v0, t498, v1);
t496 = t499;
}
if (t496) {
v3 = (v3 + 1);
}
}
} else {
for (v5 = t482; v5 < t481; v5++) { 
S_1_Ways__25 * t501 = v0->f5;
tn_arr * t502 = t501->f0;
int32_t t503; if (__builtin_expect(__builtin_mul_overflow(v4, v2, &t503), 0)) tn_panic(217, 33554639, 0, 0);
int32_t t504; if (__builtin_expect(__builtin_add_overflow(t503, v5, &t504), 0)) tn_panic(217, 33554639, 0, 0);
int64_t t505 = (int64_t)t504;
if (__builtin_expect((uint64_t)t505 >= (uint64_t)t502->len, 0)) tn_panic(1, 33554639, t505, t502->len);
S_3_Fix t506 = ((S_3_Fix *)t502->p)[t505];
S_3_Fix t507 = f_zero_real_Fix_(v0);
uint8_t t508 = f___real_14(t506, t507);
uint8_t t509 = (!t508);
if (t509) {
int32_t t510; if (__builtin_expect(__builtin_mul_overflow(v4, v2, &t510), 0)) tn_panic(217, 33554639, 0, 0);
int32_t t511; if (__builtin_expect(__builtin_add_overflow(t510, v5, &t511), 0)) tn_panic(217, 33554639, 0, 0);
uint8_t t512 = f__beside_real_Fix_(v0, t511, v1);
t509 = t512;
}
if (t509) {
int32_t t513; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t513), 0)) tn_panic(217, 33554639, 0, 0);
v3 = t513;
}
}

}

}

}

S_1_Ways__25 * t514 = v0->f5;
tn_arr * t515 = t514->f5;
int64_t t516 = (int64_t)v1;
if (__builtin_expect((uint64_t)t516 >= (uint64_t)t515->len, 0)) tn_panic(1, 33554642, t516, t515->len);
((int32_t *)t515->p)[t516] = v3;
return v3;
}
static S_1_Battle__29 * f_battle_of_real_Float_(S_1_BwScene__16 v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, S_1_Ways__28 * v7) {
int32_t t517 = v0.f4;
int32_t t518 = v0.f5;
S_3_Float t519 = v0.f0;
S_3_Float t520 = v0.f1;
S_3_Float t521 = v0.f2;
int32_t t522 = v0.f3;
S_1_Battle__29 * t523 = tn_alloc(sizeof(S_1_Battle__29));
t523->f0 = v1;
t523->f1 = v2;
t523->f2 = v3;
t523->f3 = v4;
t523->f4 = v5;
t523->f5 = v7;
t523->f6 = v6;
t523->f7 = t517;
t523->f8 = t518;
t523->f9 = t519;
t523->f10 = t520;
t523->f11 = t521;
t523->f12 = (t522 != 0);
return t523;
}
static tn_arr * f_look_real_Float_(S_1_Battle__29 * v0, tn_arr * v1, S_3_Float v2, tn_arr * v3, tn_arr * v4) {
int32_t v5;
S_3_Float v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
S_1_BwMarch__20 v10;
S_3_Float v11;
tn_arr * v12;
int32_t v13;
S_1_BwSpot__17 v14;
S_3_Float v15;
S_3_Float v16;
S_3_Float v17;
S_3_Float v18;
S_3_Float v19;
S_3_Float v20;
int32_t v21;
int32_t v22;
int32_t v23;
int32_t v24;
S_1_BwMarch__20 v25;
int32_t v26;
S_3_Float v27;
S_3_Float v28;
S_3_Float v29;
S_3_Float v30;
S_1_BwMarch__20 v31;
S_3_Float v32;
S_3_Float v33;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t524 = v0->f0;
int32_t t525 = t524->len;
v5 = t525;
S_3_Float t526 = f_zero_real_Float_(v0);
v6 = t526;
#if __SIZEOF_POINTER__ == 8
tn_arr * t527 = tn_arr_new(0, 8, 50332202);
#else
tn_arr * t527 = tn_arr_new(0, 4, 50332202);
#endif
v7 = t527;
int32_t t528 = v5;
{
for (v8 = 0; v8 < t528; v8++) { 
tn_arr * t530 = tn_arr_new(0, 4, 50332203);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((tn_arr * *)v7->p)[v7->len++] = t530;
}

}

tn_arr * t531 = v0->f4;
int32_t t532 = t531->len;
int32_t t533 = t532;
{
for (v9 = 0; v9 < t533; v9++) { 
tn_arr * t535 = v0->f4;
int64_t t536 = (int64_t)v9;
if (__builtin_expect((uint64_t)t536 >= (uint64_t)t535->len, 0)) tn_panic(1, 50332205, t536, t535->len);
S_1_BwMarch__20 t537 = ((S_1_BwMarch__20 *)t535->p)[t536];
v10 = t537;
S_3_Float t538 = v10.f0;
uint8_t t539 = f___real_24(v2, t538);
uint8_t t540 = t539;
if (t540) {
S_3_Float t541 = v10.f2;
S_3_Float t542 = f_part_real_82(t541, INT64_C(2));
S_3_Float t543 = v10.f0;
uint8_t t544 = f___real_24(t542, t543);
t540 = t544;
}
if ((!t540)) {
int32_t t545 = v10.f6;
int64_t t546 = (int64_t)t545;
if (__builtin_expect((uint64_t)t546 >= (uint64_t)v7->len, 0)) tn_panic(1, 50332206, t546, v7->len);
tn_arr * t547 = ((tn_arr * *)v7->p)[t546];
if (__builtin_expect(t547->len == t547->cap, 0)) tn_grow(t547, 4);
((int32_t *)t547->p)[t547->len++] = v9;
}
}

}

int32_t t548 = v0->f8;
S_3_Float t549 = f_front_real_Float_(v0, t548);
tn_arr * t550 = v0->f3;
int32_t t551 = v0->f8;
int64_t t552 = (int64_t)t551;
if (__builtin_expect((uint64_t)t552 >= (uint64_t)t550->len, 0)) tn_panic(1, 50332208, t552, t550->len);
S_3_Float t553 = ((S_1_BwSide__19 *)t550->p)[t552].f1;
S_3_Float t554 = f___real_22(t549, t553);
v11 = t554;
tn_arr * t555 = tn_arr_new(0, sizeof(S_2_BwState__15), 50332209);
v12 = t555;
int32_t t556 = v5;
{
for (v13 = 0; v13 < t556; v13++) { 
tn_arr * t558 = v0->f0;
int64_t t559 = (int64_t)v13;
if (__builtin_expect((uint64_t)t559 >= (uint64_t)t558->len, 0)) tn_panic(1, 50332211, t559, t558->len);
S_1_BwSpot__17 t560 = ((S_1_BwSpot__17 *)t558->p)[t559];
v14 = t560;
v15 = v6;
v16 = v6;
S_3_Float t561 = f_endless_real_Float_(v0);
v17 = t561;
v18 = v17;
v19 = v6;
v20 = v6;
v21 = 0;
v22 = 0;
v23 = (-1);
int64_t t562 = (int64_t)v13;
if (__builtin_expect((uint64_t)t562 >= (uint64_t)v7->len, 0)) tn_panic(1, 50332221, t562, v7->len);
tn_arr * t563 = ((tn_arr * *)v7->p)[t562];
tn_arr * t564 = t563;
int32_t t565 = t564->len;
int64_t l566 = v3->len; void *d566 = v3->p;
for (int64_t it564 = 0; it564 < t565; it564++) { 
v24 = ((int32_t *)t564->p)[it564];
tn_arr * t568 = v0->f4;
int64_t t569 = (int64_t)v24;
if (__builtin_expect((uint64_t)t569 >= (uint64_t)t568->len, 0)) tn_panic(1, 50332222, t569, t568->len);
S_1_BwMarch__20 t570 = ((S_1_BwMarch__20 *)t568->p)[t569];
v25 = t570;
int32_t t571 = v25.f7;
int32_t t572 = v25.f8;
int32_t t573; if (__builtin_expect(__builtin_add_overflow(t571, t572, &t573), 0)) tn_panic(217, 50332223, 0, 0);
v26 = t573;
int32_t t574 = v25.f4;
int32_t t575 = v0->f7;
if ((t574 < t575)) {
int32_t t576 = v0->f7;
int32_t t577; if (__builtin_expect(__builtin_mul_overflow(v13, t576, &t577), 0)) tn_panic(217, 50332224, 0, 0);
int32_t t578 = v25.f4;
int32_t t579; if (__builtin_expect(__builtin_add_overflow(t577, t578, &t579), 0)) tn_panic(217, 50332224, 0, 0);
int64_t t580 = (int64_t)t579;
if (__builtin_expect((uint64_t)t580 >= (uint64_t)l566, 0)) tn_panic(1, 50332224, t580, l566);
int32_t t581 = ((int32_t *)d566)[t580];
int32_t t582; if (__builtin_expect(__builtin_add_overflow(t581, v26, &t582), 0)) tn_panic(217, 50332224, 0, 0);
((int32_t *)d566)[t580] = t582;
}
tn_arr * t583 = v0->f3;
int32_t t584 = v25.f4;
int64_t t585 = (int64_t)t584;
if (__builtin_expect((uint64_t)t585 >= (uint64_t)t583->len, 0)) tn_panic(1, 50332225, t585, t583->len);
S_3_Float t586 = ((S_1_BwSide__19 *)t583->p)[t585].f1;
v27 = t586;
S_3_Float t587 = v25.f0;
S_3_Float t588 = f___real_22(t587, v27);
v28 = t588;
S_3_Float t589 = v25.f1;
S_3_Float t590 = f___real_22(t589, v27);
v29 = t590;
int32_t t591 = v25.f4;
int32_t t592 = v14.f5;
uint8_t t593 = f_ally_real_Float_(v0, t591, t592);
if (t593) {
int32_t t594; if (__builtin_expect(__builtin_add_overflow(v22, v26, &t594), 0)) tn_panic(217, 50332229, 0, 0);
v22 = t594;
S_3_Float t595 = v14.f0;
S_3_Float t596 = f_times_real_81(t595, ((int64_t)v26));
S_3_Float t597 = f___real_19(v16, t596);
v16 = t597;
S_3_Float t598 = f_least_real_Float_(v18, v28);
v18 = t598;
S_3_Float t599 = f_most_real_Float_(v20, v29);
v20 = t599;
} else {
int32_t t600; if (__builtin_expect(__builtin_add_overflow(v21, v26, &t600), 0)) tn_panic(217, 50332234, 0, 0);
v21 = t600;
tn_arr * t601 = v0->f3;
int32_t t602 = v25.f4;
int64_t t603 = (int64_t)t602;
if (__builtin_expect((uint64_t)t603 >= (uint64_t)t601->len, 0)) tn_panic(1, 50332235, t603, t601->len);
S_3_Float t604 = ((S_1_BwSide__19 *)t601->p)[t603].f0;
S_3_Float t605 = f_times_real_81(t604, ((int64_t)v26));
S_3_Float t606 = f___real_19(v15, t605);
v15 = t606;
S_3_Float t607 = f_least_real_Float_(v17, v28);
v17 = t607;
S_3_Float t608 = f_most_real_Float_(v19, v29);
v19 = t608;
uint8_t t609 = (v23 < 0);
if (t609) {
int32_t t610 = v25.f4;
int32_t t611 = v0->f8;
uint8_t t612 = f_ally_real_Float_(v0, t610, t611);
t609 = (!t612);
}
if (t609) {
int32_t t613 = v25.f4;
v23 = t613;
}
}
}


int32_t t614 = v14.f8;
int32_t t615 = v14.f10;
S_3_Float t616 = f_number_real_Float_(v0, (((int64_t)t614) + ((int64_t)t615)));
v30 = t616;
tn_arr * t617 = v0->f4;
tn_arr * t618 = t617;
int32_t t619 = t618->len;
for (int64_t it618 = 0; it618 < t619; it618++) { 
v31 = ((S_1_BwMarch__20 *)t618->p)[it618];
int32_t t621 = v31.f5;
uint8_t t622 = (t621 != v13);
if (!t622) {
int32_t t623 = v31.f8;
t622 = (t623 == 0);
}
if (t622) {
continue;
}
int32_t t624 = v31.f8;
S_3_Float t625 = f_number_real_Float_(v0, ((int64_t)t624));
S_3_Float t626 = f_least_real_Float_(t625, v30);
v32 = t626;
int32_t t627 = v31.f4;
int32_t t628 = v0->f8;
if ((t627 != t628)) {
int32_t t629 = v31.f4;
S_3_Float t630 = f_row_time_real_Float_(v0, t629);
S_3_Float t631 = f___real_22(v11, t630);
int64_t t632 = f_floored_real_89(t631);
S_3_Float t633 = f_number_real_Float_(v0, (INT64_C(6) * t632));
S_3_Float t634 = f_least_real_Float_(v32, t633);
v32 = t634;
}
S_3_Float t635 = f___real_20(v30, v32);
v30 = t635;
}


int64_t t636 = (int64_t)v13;
if (__builtin_expect((uint64_t)t636 >= (uint64_t)v1->len, 0)) tn_panic(1, 50332248, t636, v1->len);
int32_t t637 = ((int32_t *)v1->p)[t636];
S_3_Float t638 = f_number_real_Float_(v0, ((int64_t)t637));
S_3_Float t639 = f___real_20(v30, t638);
v30 = t639;
S_3_Float t640;
int32_t t641 = v14.f11;
uint8_t t642 = (t641 != 0);
switch (t642) {
case INT64_C(1):
{
S_3_Float t643 = f_most_real_Float_(v30, v6);
t640 = t643;
break;
}
default: {
t640 = v6;
break;
}
}
v33 = t640;
int64_t t644 = (int64_t)v13;
if (__builtin_expect((uint64_t)t644 >= (uint64_t)v4->len, 0)) tn_panic(1, 50332250, t644, v4->len);
((S_2_BwTimes__22 *)v4->p)[t644] = ((S_2_BwTimes__22){ .f0 = v17, .f1 = v18, .f2 = v19, .f3 = v20 });
tn_arr * t645 = v0->f3;
int32_t t646 = v14.f5;
int64_t t647 = (int64_t)t646;
if (__builtin_expect((uint64_t)t647 >= (uint64_t)t645->len, 0)) tn_panic(1, 50332255, t647, t645->len);
S_3_Float t648 = ((S_1_BwSide__19 *)t645->p)[t647].f0;
S_3_Float t649 = f___real_21(v33, t648);
S_3_Float t650 = v14.f0;
S_3_Float t651 = f___real_21(v33, t650);
int32_t t652; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t652), 0)) tn_panic(217, 50332257, 0, 0);
S_2_BwState__15 t653 = (S_2_BwState__15){ .f0 = v33, .f1 = v15, .f2 = v16, .f3 = t649, .f4 = t651, .f5 = t652, .f6 = v21, .f7 = v22, .f8 = v23 };
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, sizeof(S_2_BwState__15));
((S_2_BwState__15 *)v12->p)[v12->len++] = t653;
}

}

return v12;
}
static tn_arr * f_think_real_Float_(S_2_Think__30 * v0) {
tn_arr * v1;
int32_t v2;
S_2_Ranks__33 * v3;
S_2_Free * v4;
S_2_Rank__34 v5;
tn_arr * t654 = tn_arr_new(0, sizeof(S_2_BwOrder__23), 50332178);
v1 = t654;
S_2_BwMind__24 * t655 = v0->f1;
int32_t t656 = t655->f24;
v2 = t656;
S_2_BwMind__24 * t657 = v0->f1;
int32_t t658 = t657->f22;
uint8_t t659 = (t658 == 1);
if (t659) {
t659 = (v2 == 1);
}
uint8_t t660 = t659;
if (t660) {
S_1_Battle__29 * t661 = v0->f0;
S_3_Float t662 = t661->f9;
S_2_BwMind__24 * t663 = v0->f1;
S_3_Float t664 = t663->f10;
uint8_t t665 = f___real_24(t662, t664);
t660 = (!t665);
}
if (t660) {
v2 = 2;
S_1_Battle__29 * t666 = v0->f0;
S_3_Float t667 = f_zero_real_Float_(t666);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, sizeof(S_2_BwOrder__23));
((S_2_BwOrder__23 *)v1->p)[v1->len++] = ((S_2_BwOrder__23){ .f0 = t667, .f1 = 3, .f2 = 0, .f3 = v2, .f4 = 0 });
}
S_2_Ranks__33 * t668 = f__ranks_real_Float_(v0, v2);
v3 = t668;
tn_arr * t669 = v3->f0;
S_2_Free * t670 = f__free_real_Float_(v0, t669);
v4 = t670;
S_2_BwMind__24 * t671 = v0->f1;
int32_t t672 = t671->f26;
if ((t672 == 0)) {
tn_arr * t673 = v3->f1;
f__fill_real_Float_(v0, t673, v4, v1);
return v1;
}
tn_arr * t674 = v3->f0;
tn_arr * t675 = t674;
for (int64_t it675 = 0; it675 < t675->len; it675++) { 
v5 = ((S_2_Rank__34 *)t675->p)[it675];
int32_t t677 = v5.f3;
if ((t677 <= 0)) {
continue;
}
uint8_t t678;
int32_t t679 = v5.f0;
uint8_t t680 = (t679 == 3);
if (!t680) {
int32_t t681 = v5.f0;
t680 = (t681 == 0);
}
uint8_t t682 = t680;
switch (t682) {
case INT64_C(1):
{
tn_arr * t683 = v4->f0;
uint8_t t684 = f__send_real_Float_(v0, v5, t683, v1);
t678 = t684;
break;
}
default: {
uint8_t t685 = f__build_real_Float_(v0, v5, v4, v1);
t678 = t685;
break;
}
}
if (t678) {
break;
}
}


return v1;
}
static tn_arr * f_losses_by_tower_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
tn_arr * v5;
tn_arr * t686 = tn_arr_new(1, 4, 33554615);
((int32_t *)t686->p)[0] = 0;
v5 = t686;
int64_t t687 = (int64_t)0;
tn_enum * t688 = tn_alloc(sizeof(V1_0));
t688->tag = 0;
((V1_0 *)t688)->f0 = v5;
int32_t t689 = f_losses_real_Float_(v0, v1, v2, v3, v4, t688);
if (__builtin_expect((uint64_t)t687 >= (uint64_t)v5->len, 0)) tn_panic(1, 33554616, t687, v5->len);
((int32_t *)v5->p)[t687] = t689;
return v5;
}
static int32_t f_ways_beside_real_Float_(S_1_Battle__29 * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
S_1_Ways__28 * t690 = v0->f5;
tn_arr * t691 = t690->f5;
int64_t t692 = (int64_t)v1;
if (__builtin_expect((uint64_t)t692 >= (uint64_t)t691->len, 0)) tn_panic(1, 33554634, t692, t691->len);
int32_t t693 = ((int32_t *)t691->p)[t692];
if ((t693 >= 0)) {
S_1_Ways__28 * t694 = v0->f5;
tn_arr * t695 = t694->f5;
int64_t t696 = (int64_t)v1;
if (__builtin_expect((uint64_t)t696 >= (uint64_t)t695->len, 0)) tn_panic(1, 33554634, t696, t695->len);
int32_t t697 = ((int32_t *)t695->p)[t696];
return t697;
}
tn_arr * t698 = v0->f0;
int32_t t699 = t698->len;
v2 = t699;
v3 = 0;
int32_t t700 = v2;
{
for (v4 = 0; v4 < t700; v4++) { 
int32_t t702 = v2;
int32_t t703 = (v4 + 1);
int64_t t704 = v4;
int64_t t705 = v2;
int64_t t706 = t704 * t705;
int64_t t707 = INT64_C(0) + t706;
if (tn_counts_in(v3, INT64_C(1), t703, t702)) {
for (v5 = t703; v5 < t702; v5++) { 
S_1_Ways__28 * t709 = v0->f5;
tn_arr * t710 = t709->f0;
int32_t t711; if (__builtin_expect(__builtin_mul_overflow(v4, v2, &t711), 0)) tn_panic(217, 33554639, 0, 0);
int32_t t712; if (__builtin_expect(__builtin_add_overflow(t711, v5, &t712), 0)) tn_panic(217, 33554639, 0, 0);
int64_t t713 = (int64_t)t712;
if (__builtin_expect((uint64_t)t713 >= (uint64_t)t710->len, 0)) tn_panic(1, 33554639, t713, t710->len);
S_3_Float t714 = ((S_3_Float *)t710->p)[t713];
S_3_Float t715 = f_zero_real_Float_(v0);
uint8_t t716 = f___real_24(t714, t715);
uint8_t t717 = (!t716);
if (t717) {
int32_t t718; if (__builtin_expect(__builtin_mul_overflow(v4, v2, &t718), 0)) tn_panic(217, 33554639, 0, 0);
int32_t t719; if (__builtin_expect(__builtin_add_overflow(t718, v5, &t719), 0)) tn_panic(217, 33554639, 0, 0);
uint8_t t720 = f__beside_real_Float_(v0, t719, v1);
t717 = t720;
}
if (t717) {
v3 = (v3 + 1);
}
}
} else {
for (v5 = t703; v5 < t702; v5++) { 
S_1_Ways__28 * t722 = v0->f5;
tn_arr * t723 = t722->f0;
int32_t t724; if (__builtin_expect(__builtin_mul_overflow(v4, v2, &t724), 0)) tn_panic(217, 33554639, 0, 0);
int32_t t725; if (__builtin_expect(__builtin_add_overflow(t724, v5, &t725), 0)) tn_panic(217, 33554639, 0, 0);
int64_t t726 = (int64_t)t725;
if (__builtin_expect((uint64_t)t726 >= (uint64_t)t723->len, 0)) tn_panic(1, 33554639, t726, t723->len);
S_3_Float t727 = ((S_3_Float *)t723->p)[t726];
S_3_Float t728 = f_zero_real_Float_(v0);
uint8_t t729 = f___real_24(t727, t728);
uint8_t t730 = (!t729);
if (t730) {
int32_t t731; if (__builtin_expect(__builtin_mul_overflow(v4, v2, &t731), 0)) tn_panic(217, 33554639, 0, 0);
int32_t t732; if (__builtin_expect(__builtin_add_overflow(t731, v5, &t732), 0)) tn_panic(217, 33554639, 0, 0);
uint8_t t733 = f__beside_real_Float_(v0, t732, v1);
t730 = t733;
}
if (t730) {
int32_t t734; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t734), 0)) tn_panic(217, 33554639, 0, 0);
v3 = t734;
}
}

}

}

}

S_1_Ways__28 * t735 = v0->f5;
tn_arr * t736 = t735->f5;
int64_t t737 = (int64_t)v1;
if (__builtin_expect((uint64_t)t737 >= (uint64_t)t736->len, 0)) tn_panic(1, 33554642, t737, t736->len);
((int32_t *)t736->p)[t737] = v3;
return v3;
}
static double f_clamp_f64_(double v0, double v1, double v2) {
if (((uint8_t)tn_lt_f64(v0, v1))) {
return v1;
}
if (((uint8_t)tn_lt_f64(v2, v0))) {
return v2;
}
return v0;
}
static inline S_3_Fix f_zero_real_Fix_(S_1_Battle__26 * v0) {
S_3_Fix t738 = v0->f9;
S_3_Fix t739 = f_whole_real(t738, INT64_C(0));
return t739;
}
static inline S_3_Fix f_front_real_Fix_(S_1_Battle__26 * v0, int32_t v1) {
S_3_Fix v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
S_3_Fix v7;
S_3_Fix t740 = f_endless_real_Fix_(v0);
v2 = t740;
tn_arr * t741 = v0->f0;
int32_t t742 = t741->len;
int32_t t743 = t742;
{
for (v3 = 0; v3 < t743; v3++) { 
tn_arr * t745 = v0->f0;
int64_t t746 = (int64_t)v3;
if (__builtin_expect((uint64_t)t746 >= (uint64_t)t745->len, 0)) tn_panic(1, 33554681, t746, t745->len);
int32_t t747 = ((S_1_BwSpot__7 *)t745->p)[t746].f5;
v4 = t747;
if ((v4 == 0)) {
continue;
}
tn_arr * t748 = v0->f0;
int32_t t749 = t748->len;
int32_t t750 = t749;
tn_arr *r751 = v0->f0; int64_t l751 = r751 ? r751->len : 0; void *d751 = r751 ? r751->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v3, t750, l751), 1, 1.0)) {
for (v5 = v3; v5 < t750; v5++) { 
int64_t t753 = (int64_t)v5;
int32_t t754 = ((S_1_BwSpot__7 *)d751)[t753].f5;
v6 = t754;
uint8_t t755 = (v6 == 0);
if (!t755) {
uint8_t t756 = (v4 == v1);
if (t756) {
uint8_t t757 = f_ally_real_Fix_(v0, v6, v1);
t756 = (!t757);
}
uint8_t t758 = t756;
if (!t758) {
uint8_t t759 = (v6 == v1);
if (t759) {
uint8_t t760 = f_ally_real_Fix_(v0, v4, v1);
t759 = (!t760);
}
t758 = t759;
}
t755 = (!t758);
}
if (t755) {
continue;
}
S_3_Fix t761 = f_distance_real_Fix_(v0, v3, v5);
v7 = t761;
S_3_Fix t762 = f_zero_real_Fix_(v0);
uint8_t t763 = f___real_14(v7, t762);
if ((!t763)) {
S_3_Fix t764 = f_least_real_Fix_(v2, v7);
v2 = t764;
}
}
} else {
for (v5 = v3; v5 < t750; v5++) { 
tn_arr * t766 = v0->f0;
int64_t t767 = (int64_t)v5;
if (__builtin_expect((uint64_t)t767 >= (uint64_t)t766->len, 0)) tn_panic(1, 33554684, t767, t766->len);
int32_t t768 = ((S_1_BwSpot__7 *)t766->p)[t767].f5;
v6 = t768;
uint8_t t769 = (v6 == 0);
if (!t769) {
uint8_t t770 = (v4 == v1);
if (t770) {
uint8_t t771 = f_ally_real_Fix_(v0, v6, v1);
t770 = (!t771);
}
uint8_t t772 = t770;
if (!t772) {
uint8_t t773 = (v6 == v1);
if (t773) {
uint8_t t774 = f_ally_real_Fix_(v0, v4, v1);
t773 = (!t774);
}
t772 = t773;
}
t769 = (!t772);
}
if (t769) {
continue;
}
S_3_Fix t775 = f_distance_real_Fix_(v0, v3, v5);
v7 = t775;
S_3_Fix t776 = f_zero_real_Fix_(v0);
uint8_t t777 = f___real_14(v7, t776);
if ((!t777)) {
S_3_Fix t778 = f_least_real_Fix_(v2, v7);
v2 = t778;
}
}

}

}

}

S_3_Fix t779;
S_3_Fix t780 = f_endless_real_Fix_(v0);
uint8_t t781 = f____real(v2, t780);
uint8_t t782 = t781;
switch (t782) {
case INT64_C(1):
{
S_3_Fix t783 = f_zero_real_Fix_(v0);
t779 = t783;
break;
}
default: {
t779 = v2;
break;
}
}
return t779;
}
static inline S_3_Fix f_endless_real_Fix_(S_1_Battle__26 * v0) {
S_3_Fix t784 = v0->f9;
S_3_Fix t785 = f_whole_real(t784, INT64_C(1073741824));
return t785;
}
static uint8_t f_ally_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2) {
if ((v1 == v2)) {
return 1;
}
uint8_t t786 = (v1 == 0);
if (!t786) {
t786 = (v2 == 0);
}
uint8_t t787 = t786;
if (!t787) {
int32_t t788 = v0->f7;
t787 = (v1 >= t788);
}
uint8_t t789 = t787;
if (!t789) {
int32_t t790 = v0->f7;
t789 = (v2 >= t790);
}
if (t789) {
return 0;
}
tn_arr * t791 = v0->f6;
int32_t t792 = v0->f7;
int32_t t793; if (__builtin_expect(__builtin_mul_overflow(v1, t792, &t793), 0)) tn_panic(217, 33554531, 0, 0);
int32_t t794; if (__builtin_expect(__builtin_add_overflow(t793, v2, &t794), 0)) tn_panic(217, 33554531, 0, 0);
int64_t t795 = (int64_t)t794;
if (__builtin_expect((uint64_t)t795 >= (uint64_t)t791->len, 0)) tn_panic(1, 33554531, t795, t791->len);
int32_t t796 = ((tn_u8 *)t791->p)[t795];
return (t796 != 0);
}
static inline S_3_Fix f_least_real_Fix_(S_3_Fix v0, S_3_Fix v1) {
S_3_Fix t797;
uint8_t t798 = f___real_14(v1, v0);
uint8_t t799 = t798;
switch (t799) {
case INT64_C(1):
{
t797 = v1;
break;
}
default: {
t797 = v0;
break;
}
}
return t797;
}
static inline S_3_Fix f_most_real_Fix_(S_3_Fix v0, S_3_Fix v1) {
S_3_Fix t800;
uint8_t t801 = f___real_14(v0, v1);
uint8_t t802 = t801;
switch (t802) {
case INT64_C(1):
{
t800 = v1;
break;
}
default: {
t800 = v0;
break;
}
}
return t800;
}
static inline S_3_Fix f_number_real_Fix_(S_1_Battle__26 * v0, int64_t v1) {
S_3_Fix t803 = v0->f9;
S_3_Fix t804 = f_whole_real(t803, v1);
return t804;
}
static inline S_3_Fix f_row_time_real_Fix_(S_1_Battle__26 * v0, int32_t v1) {
S_3_Fix t805;
uint8_t t806 = v0->f12;
uint8_t t807 = t806;
switch (t807) {
case INT64_C(1):
{
S_3_Fix t808 = v0->f10;
tn_arr * t809 = v0->f3;
int64_t t810 = (int64_t)v1;
if (__builtin_expect((uint64_t)t810 >= (uint64_t)t809->len, 0)) tn_panic(1, 33554695, t810, t809->len);
S_3_Fix t811 = ((S_1_BwSide__9 *)t809->p)[t810].f1;
S_3_Fix t812 = f___real_12(t808, t811);
t805 = t812;
break;
}
default: {
S_3_Fix t813 = f_number_real_Fix_(v0, INT64_C(6));
S_3_Fix t814 = v0->f11;
S_3_Fix t815 = f___real_12(t813, t814);
t805 = t815;
break;
}
}
return t805;
}
static S_2_Ranks__31 * f__ranks_real_Fix_(S_2_Think__27 * v0, int32_t v1) {
S_1_Battle__26 * v2;
int32_t v3;
S_3_Fix v4;
tn_arr * v5;
tn_arr * v6;
uint8_t v7;
int32_t v8;
S_1_BwSpot__7 v9;
S_3_Fix v10;
S_2_Rank__32 v11;
S_3_Fix v12;
S_3_Fix v13;
S_2_Rank__32 v14;
S_2_Rank__32 v15;
S_2_Rank__32 v16;
S_2_Rank__32 v17;
S_1_Battle__26 * t816 = v0->f0;
v2 = t816;
int32_t t817 = v2->f8;
v3 = t817;
S_3_Fix t818 = f_zero_real_Fix_(v2);
v4 = t818;
tn_arr * t819 = tn_arr_new(0, sizeof(S_2_Rank__32), 50331985);
v5 = t819;
tn_arr * t820 = tn_arr_new(0, sizeof(S_2_Rank__32), 50331986);
v6 = t820;
S_3_Fix t821 = v2->f9;
S_2_BwMind__14 * t822 = v0->f1;
S_3_Fix t823 = t822->f7;
uint8_t t824 = f___real_14(t821, t823);
uint8_t t825 = (!t824);
if (t825) {
S_2_BwMind__14 * t826 = v0->f1;
int32_t t827 = t826->f17;
uint8_t t828 = (t827 != 0);
if (t828) {
uint8_t t829 = f_upgrades_real_Fix_(v2, v3);
t828 = t829;
}
t825 = (!t828);
}
v7 = t825;
tn_arr * t830 = v2->f0;
int32_t t831 = t830->len;
int32_t t832 = t831;
{
for (v8 = 0; v8 < t832; v8++) { 
tn_arr * t834 = v2->f0;
int64_t t835 = (int64_t)v8;
if (__builtin_expect((uint64_t)t835 >= (uint64_t)t834->len, 0)) tn_panic(1, 50331989, t835, t834->len);
S_1_BwSpot__7 t836 = ((S_1_BwSpot__7 *)t834->p)[t835];
v9 = t836;
int32_t t837 = v9.f5;
uint8_t t838 = f_ally_real_Fix_(v2, t837, v3);
if (t838) {
E2 t839 = f__defense_rank_real_Fix_(v0, v3, v8, v1);
f__add_real_Fix_(v5, t839);
uint8_t t840 = v7;
if (t840) {
int32_t t841 = v9.f5;
t840 = (t841 == v3);
}
if (t840) {
E2 t842 = f__upgrade_rank_real_Fix_(v0, v3, v8);
f__add_real_Fix_(v5, t842);
E2 t843 = f__convert_rank_real_Fix_(v0, v3, v8);
f__add_real_Fix_(v5, t843);
}
E2 t844 = f__fill_rank_real_Fix_(v0, v3, v8);
f__add_real_Fix_(v6, t844);
continue;
}
tn_arr * t845 = v0->f4;
int64_t t846 = (int64_t)v8;
if (__builtin_expect((uint64_t)t846 >= (uint64_t)t845->len, 0)) tn_panic(1, 50331999, t846, t845->len);
S_3_Fix t847 = ((S_3_Fix *)t845->p)[t846];
v10 = t847;
uint8_t t848 = f___real_14(v4, v10);
uint8_t t849 = t848;
if (t849) {
S_3_Fix t850 = v9.f3;
uint8_t t851 = f___real_14(t850, v10);
t849 = t851;
}
if (t849) {
continue;
}
E2 t852 = f__target_rank_real_Fix_(v0, v3, v8, v1);
E2 t853 = t852;
switch (t853.tag) {
case INT64_C(0):
{
v11 = t853.v0_0;
S_3_Fix t854 = v11.f2;
v12 = t854;
int32_t t855 = v9.f5;
if ((t855 != 0)) {
S_3_Fix t856 = f_number_real_Fix_(v2, INT64_C(5));
S_3_Fix t857 = v2->f9;
S_3_Fix t858 = f_least_real_Fix_(t856, t857);
S_3_Fix t859 = f_number_real_Fix_(v2, INT64_C(5));
S_3_Fix t860 = f___real_12(t858, t859);
v13 = t860;
uint8_t t861 = f___real_14(v12, v4);
if ((!t861)) {
S_3_Fix t862 = f___real_11(v12, v13);
v12 = t862;
} else {
S_3_Fix t863;
uint8_t t864 = f___real_14(v4, v13);
uint8_t t865 = t864;
switch (t865) {
case INT64_C(1):
{
S_3_Fix t866 = f___real_12(v12, v13);
t863 = t866;
break;
}
default: {
S_3_Fix t867 = f_endless_real_Fix_(v2);
S_3_Fix t868 = f_minus_real(t867);
t863 = t868;
break;
}
}
v12 = t863;
}
}
int32_t t869 = v11.f0;
int32_t t870 = v11.f3;
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, sizeof(S_2_Rank__32));
((S_2_Rank__32 *)v5->p)[v5->len++] = ((S_2_Rank__32){ .f0 = t869, .f1 = v8, .f2 = v12, .f3 = t870 });
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}

}

c871 q871 = { 0 };
s871(&q871, v5, 1);
c875 q875 = { 0 };
s875(&q875, v6, 1);
S_2_Ranks__31 * t879 = tn_alloc(sizeof(S_2_Ranks__31));
t879->f0 = v5;
t879->f1 = v6;
return t879;
}
static S_2_Free * f__free_real_Fix_(S_2_Think__27 * v0, tn_arr * v1) {
S_1_Battle__26 * v2;
int32_t v3;
tn_arr * v4;
S_2_Rank__32 v5;
S_2_BwState__5 v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
S_3_Fix v15;
int32_t v16;
S_1_Battle__26 * t880 = v0->f0;
v2 = t880;
tn_arr * t881 = v2->f0;
int32_t t882 = t881->len;
v3 = t882;
tn_arr * t883 = tn_arr_fill(v3, &(int32_t){ 0 }, 4, 50332028);
v4 = t883;
tn_arr * t884 = v1;
int32_t t885 = t884->len;
int64_t l886 = v4->len; void *d886 = v4->p;
for (int64_t it884 = 0; it884 < t885; it884++) { 
v5 = ((S_2_Rank__32 *)t884->p)[it884];
int32_t t888 = v5.f0;
uint8_t t889 = (t888 != 0);
if (!t889) {
tn_arr * t890 = v2->f0;
int32_t t891 = v5.f1;
int64_t t892 = (int64_t)t891;
if (__builtin_expect((uint64_t)t892 >= (uint64_t)t890->len, 0)) tn_panic(1, 50332030, t892, t890->len);
int32_t t893 = ((S_1_BwSpot__7 *)t890->p)[t892].f5;
int32_t t894 = v2->f8;
t889 = (t893 != t894);
}
if (t889) {
continue;
}
tn_arr * t895 = v0->f2;
int32_t t896 = v5.f1;
int64_t t897 = (int64_t)t896;
if (__builtin_expect((uint64_t)t897 >= (uint64_t)t895->len, 0)) tn_panic(1, 50332031, t897, t895->len);
S_2_BwState__5 t898 = ((S_2_BwState__5 *)t895->p)[t897];
v6 = t898;
int32_t t899 = v5.f3;
int32_t t900 = v6.f7;
int32_t t901; if (__builtin_expect(__builtin_add_overflow(t899, t900, &t901), 0)) tn_panic(217, 50332032, 0, 0);
v7 = t901;
S_3_Fix t902 = v6.f0;
int32_t t903 = f__whole_real_Fix_(t902);
v8 = t903;
int32_t t904 = v5.f1;
int64_t t905 = (int64_t)t904;
int32_t t906;
uint8_t t907 = (v7 >= 0);
switch (t907) {
case INT64_C(1):
{
t906 = v8;
break;
}
default: {
int32_t t908; if (__builtin_expect(__builtin_add_overflow(v8, v7, &t908), 0)) tn_panic(217, 50332034, 0, 0);
int32_t t909; if (__builtin_expect(__builtin_add_overflow(t908, 5, &t909), 0)) tn_panic(217, 50332034, 0, 0);
t906 = t909;
break;
}
}
if (__builtin_expect((uint64_t)t905 >= (uint64_t)l886, 0)) tn_panic(1, 50332034, t905, l886);
((int32_t *)d886)[t905] = t906;
}


S_3_Fix t910 = f_zero_real_Fix_(v2);
S_2_BwMind__14 * t911 = v0->f1;
S_3_Fix t912 = t911->f1;
uint8_t t913 = f___real_14(t910, t912);
if (t913) {
int32_t t914 = v3;
{
for (v9 = 0; v9 < t914; v9++) { 
tn_arr * t916 = v2->f0;
int64_t t917 = (int64_t)v9;
if (__builtin_expect((uint64_t)t917 >= (uint64_t)t916->len, 0)) tn_panic(1, 50332038, t917, t916->len);
int32_t t918 = ((S_1_BwSpot__7 *)t916->p)[t917].f5;
int32_t t919 = v2->f8;
uint8_t t920 = (t918 == t919);
if (t920) {
int64_t t921 = (int64_t)v9;
if (__builtin_expect((uint64_t)t921 >= (uint64_t)v4->len, 0)) tn_panic(1, 50332038, t921, v4->len);
int32_t t922 = ((int32_t *)v4->p)[t921];
t920 = (t922 == 0);
}
if (t920) {
int64_t t923 = (int64_t)v9;
int32_t t924 = v2->f8;
S_3_Fix t925 = f__counter_attack_real_Fix_(v0, t924, v9);
S_2_BwMind__14 * t926 = v0->f1;
S_3_Fix t927 = t926->f1;
S_3_Fix t928 = f___real_11(t925, t927);
int32_t t929 = f_ceiled_real_Fix_(t928);
if (__builtin_expect((uint64_t)t923 >= (uint64_t)v4->len, 0)) tn_panic(1, 50332038, t923, v4->len);
((int32_t *)v4->p)[t923] = t929;
}
}

}

}
tn_arr * t930 = tn_arr_fill(v3, &(int32_t){ 0 }, 4, 50332041);
v10 = t930;
v11 = 0;
int32_t t931 = v3;
int64_t l932 = v10->len; void *d932 = v10->p;
int64_t l933 = v4->len; void *d933 = v4->p;
tn_arr *r934 = v2->f0; int64_t l934 = r934 ? r934->len : 0; void *d934 = r934 ? r934->p : 0;
tn_arr *r935 = v0->f2; int64_t l935 = r935 ? r935->len : 0; void *d935 = r935 ? r935->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t931, l934) && tn_fits(INT64_C(0), 0, t931, l932) && tn_fits(INT64_C(0), 0, t931, l935) && tn_fits(INT64_C(0), 0, t931, l933), 1, 1.0)) {
for (v12 = 0; v12 < t931; v12++) { 
int64_t t937 = (int64_t)v12;
int32_t t938 = ((S_1_BwSpot__7 *)d934)[t937].f5;
int32_t t939 = v2->f8;
if ((t938 != t939)) {
continue;
}
int64_t t940 = (int64_t)v12;
int64_t t941 = (int64_t)v12;
S_3_Fix t942 = ((S_2_BwState__5 *)d935)[t941].f0;
int32_t t943 = f__whole_real_Fix_(t942);
((int32_t *)d932)[t940] = t943;
int32_t t944 = ((int32_t *)d933)[(int64_t)v12];
if ((t944 > 0)) {
int64_t t945 = (int64_t)v12;
int32_t t946 = ((int32_t *)d932)[(int64_t)v12];
int32_t t947 = ((int32_t *)d933)[(int64_t)v12];
int32_t t948; if (__builtin_expect(__builtin_sub_overflow(t946, t947, &t948), 0)) tn_panic(217, 50332046, 0, 0);
int32_t t949 = 0 > t948 ? 0 : t948;
((int32_t *)d932)[t945] = t949;
}
int32_t t950 = ((int32_t *)d932)[(int64_t)v12];
int32_t t951; if (__builtin_expect(__builtin_add_overflow(v11, t950, &t951), 0)) tn_panic(217, 50332047, 0, 0);
v11 = t951;
}
} else {
for (v12 = 0; v12 < t931; v12++) { 
tn_arr * t953 = v2->f0;
int64_t t954 = (int64_t)v12;
if (__builtin_expect((uint64_t)t954 >= (uint64_t)t953->len, 0)) tn_panic(1, 50332044, t954, t953->len);
int32_t t955 = ((S_1_BwSpot__7 *)t953->p)[t954].f5;
int32_t t956 = v2->f8;
if ((t955 != t956)) {
continue;
}
int64_t t957 = (int64_t)v12;
tn_arr * t958 = v0->f2;
int64_t t959 = (int64_t)v12;
if (__builtin_expect((uint64_t)t959 >= (uint64_t)t958->len, 0)) tn_panic(1, 50332045, t959, t958->len);
S_3_Fix t960 = ((S_2_BwState__5 *)t958->p)[t959].f0;
int32_t t961 = f__whole_real_Fix_(t960);
if (__builtin_expect((uint64_t)t957 >= (uint64_t)l932, 0)) tn_panic(1, 50332045, t957, l932);
((int32_t *)d932)[t957] = t961;
int64_t t962 = (int64_t)v12;
if (__builtin_expect((uint64_t)t962 >= (uint64_t)l933, 0)) tn_panic(1, 50332046, t962, l933);
int32_t t963 = ((int32_t *)d933)[t962];
if ((t963 > 0)) {
int64_t t964 = (int64_t)v12;
int64_t t965 = (int64_t)v12;
if (__builtin_expect((uint64_t)t965 >= (uint64_t)l932, 0)) tn_panic(1, 50332046, t965, l932);
int32_t t966 = ((int32_t *)d932)[t965];
int64_t t967 = (int64_t)v12;
if (__builtin_expect((uint64_t)t967 >= (uint64_t)l933, 0)) tn_panic(1, 50332046, t967, l933);
int32_t t968 = ((int32_t *)d933)[t967];
int32_t t969; if (__builtin_expect(__builtin_sub_overflow(t966, t968, &t969), 0)) tn_panic(217, 50332046, 0, 0);
int32_t t970 = 0 > t969 ? 0 : t969;
if (__builtin_expect((uint64_t)t964 >= (uint64_t)l932, 0)) tn_panic(1, 50332046, t964, l932);
((int32_t *)d932)[t964] = t970;
}
int64_t t971 = (int64_t)v12;
if (__builtin_expect((uint64_t)t971 >= (uint64_t)l932, 0)) tn_panic(1, 50332047, t971, l932);
int32_t t972 = ((int32_t *)d932)[t971];
int32_t t973; if (__builtin_expect(__builtin_add_overflow(v11, t972, &t973), 0)) tn_panic(217, 50332047, 0, 0);
v11 = t973;
}

}

S_2_BwMind__14 * t974 = v0->f1;
int32_t t975 = t974->f23;
if ((t975 == 1)) {
int32_t t976 = f_count_objectives_real_Fix_(v2, (-1));
v13 = t976;
int32_t t977 = v2->f8;
int32_t t978 = f_count_objectives_real_Fix_(v2, t977);
int32_t t979; if (__builtin_expect(__builtin_sub_overflow(v13, t978, &t979), 0)) tn_panic(217, 50332052, 0, 0);
int32_t t980 = f_count_objectives_real_Fix_(v2, 0);
int32_t t981; if (__builtin_expect(__builtin_sub_overflow(t979, t980, &t981), 0)) tn_panic(217, 50332052, 0, 0);
v14 = t981;
S_3_Fix t982 = v2->f9;
S_3_Fix t983 = f_ratio_real(t982, INT64_C(2), INT64_C(3));
S_3_Fix t984 = f_number_real_Fix_(v2, ((int64_t)v14));
int64_t t985 = INT64_C(1);
int64_t t986 = (((int64_t)v13) - INT64_C(1));
int64_t t987 = t986 > t985 ? t986 : t985;
S_3_Fix t988 = f_part_real(t984, t987);
S_3_Fix t989 = f___real_11(t983, t988);
v15 = t989;
int32_t t990 = v3;
int64_t l991 = v10->len; void *d991 = v10->p;
tn_arr *r992 = v2->f1; int64_t l992 = r992 ? r992->len : 0; void *d992 = r992 ? r992->p : 0;
tn_arr *r993 = v0->f2; int64_t l993 = r993 ? r993->len : 0; void *d993 = r993 ? r993->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t990, l991) && tn_fits(INT64_C(0), 0, t990, l992) && tn_fits(INT64_C(0), 0, t990, l993), 1, 1.0)) {
for (v16 = 0; v16 < t990; v16++) { 
int32_t t995 = ((int32_t *)d991)[(int64_t)v16];
uint8_t t996 = (t995 == 0);
if (!t996) {
int64_t t997 = (int64_t)v16;
int32_t t998 = ((S_1_BwPlan *)d992)[t997].f1;
t996 = (t998 == 0);
}
if (t996) {
continue;
}
int64_t t999 = (int64_t)v16;
S_3_Fix t1000 = f_zero_real_Fix_(v2);
int32_t t1001 = ((int32_t *)d991)[(int64_t)v16];
S_3_Fix t1002 = f_number_real_Fix_(v2, ((int64_t)t1001));
int64_t t1003 = (int64_t)v16;
S_3_Fix t1004 = ((S_2_BwState__5 *)d993)[t1003].f0;
S_3_Fix t1005 = f___real_11(t1004, v15);
S_3_Fix t1006 = f___real_10(t1002, t1005);
S_3_Fix t1007 = f_most_real_Fix_(t1000, t1006);
int32_t t1008 = f__whole_real_Fix_(t1007);
((int32_t *)d991)[t999] = t1008;
}
} else {
for (v16 = 0; v16 < t990; v16++) { 
int64_t t1010 = (int64_t)v16;
if (__builtin_expect((uint64_t)t1010 >= (uint64_t)l991, 0)) tn_panic(1, 50332055, t1010, l991);
int32_t t1011 = ((int32_t *)d991)[t1010];
uint8_t t1012 = (t1011 == 0);
if (!t1012) {
tn_arr * t1013 = v2->f1;
int64_t t1014 = (int64_t)v16;
if (__builtin_expect((uint64_t)t1014 >= (uint64_t)t1013->len, 0)) tn_panic(1, 50332055, t1014, t1013->len);
int32_t t1015 = ((S_1_BwPlan *)t1013->p)[t1014].f1;
t1012 = (t1015 == 0);
}
if (t1012) {
continue;
}
int64_t t1016 = (int64_t)v16;
S_3_Fix t1017 = f_zero_real_Fix_(v2);
int64_t t1018 = (int64_t)v16;
if (__builtin_expect((uint64_t)t1018 >= (uint64_t)l991, 0)) tn_panic(1, 50332056, t1018, l991);
int32_t t1019 = ((int32_t *)d991)[t1018];
S_3_Fix t1020 = f_number_real_Fix_(v2, ((int64_t)t1019));
tn_arr * t1021 = v0->f2;
int64_t t1022 = (int64_t)v16;
if (__builtin_expect((uint64_t)t1022 >= (uint64_t)t1021->len, 0)) tn_panic(1, 50332056, t1022, t1021->len);
S_3_Fix t1023 = ((S_2_BwState__5 *)t1021->p)[t1022].f0;
S_3_Fix t1024 = f___real_11(t1023, v15);
S_3_Fix t1025 = f___real_10(t1020, t1024);
S_3_Fix t1026 = f_most_real_Fix_(t1017, t1025);
int32_t t1027 = f__whole_real_Fix_(t1026);
if (__builtin_expect((uint64_t)t1016 >= (uint64_t)l991, 0)) tn_panic(1, 50332056, t1016, l991);
((int32_t *)d991)[t1016] = t1027;
}

}

}
S_2_Free * t1028 = tn_alloc(sizeof(S_2_Free));
t1028->f0 = v10;
t1028->f1 = v11;
return t1028;
}
static void f__fill_real_Fix_(S_2_Think__27 * v0, tn_arr * v1, S_2_Free * v2, tn_arr * v3) {
S_1_Battle__26 * v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_1_Battle__26 * t1029 = v0->f0;
v4 = t1029;
S_2_BwMind__14 * t1030 = v0->f1;
int32_t t1031 = t1030->f27;
v5 = t1031;
int32_t t1032 = v1->len;
uint8_t t1033 = (t1032 == 0);
if (!t1033) {
t1033 = (v5 < 3);
}
if (t1033) {
return;
}
int32_t t1034 = (v5 - 3);
int32_t t1035 = 4 < t1034 ? 4 : t1034;
v6 = t1035;
v7 = 0;
int32_t t1036 = v1->len;
int32_t t1037 = (v6 + 1);
int32_t t1038 = t1036 < t1037 ? t1036 : t1037;
int32_t t1039 = t1038;
int64_t l1040 = v1->len; void *d1040 = v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t1039, l1040), 1, 1.0)) {
for (v8 = 0; v8 < t1039; v8++) { 
int64_t t1042 = (int64_t)v8;
int32_t t1043 = ((S_2_Rank__32 *)d1040)[t1042].f3;
int64_t t1044 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1044 >= (uint64_t)l1040, 0)) tn_panic(1, 50332147, t1044, l1040);
int32_t t1045 = ((S_2_Rank__32 *)d1040)[t1044].f3;
uint8_t t1046 = (t1043 > t1045);
if (t1046) {
int64_t t1047 = (int64_t)v8;
int32_t t1048 = ((S_2_Rank__32 *)d1040)[t1047].f3;
int32_t t1049 = v2->f1;
t1046 = (t1048 <= t1049);
}
if (t1046) {
v7 = v8;
}
}
} else {
for (v8 = 0; v8 < t1039; v8++) { 
int64_t t1051 = (int64_t)v8;
if (__builtin_expect((uint64_t)t1051 >= (uint64_t)l1040, 0)) tn_panic(1, 50332147, t1051, l1040);
int32_t t1052 = ((S_2_Rank__32 *)d1040)[t1051].f3;
int64_t t1053 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1053 >= (uint64_t)l1040, 0)) tn_panic(1, 50332147, t1053, l1040);
int32_t t1054 = ((S_2_Rank__32 *)d1040)[t1053].f3;
uint8_t t1055 = (t1052 > t1054);
if (t1055) {
int64_t t1056 = (int64_t)v8;
if (__builtin_expect((uint64_t)t1056 >= (uint64_t)l1040, 0)) tn_panic(1, 50332147, t1056, l1040);
int32_t t1057 = ((S_2_Rank__32 *)d1040)[t1056].f3;
int32_t t1058 = v2->f1;
t1055 = (t1057 <= t1058);
}
if (t1055) {
v7 = v8;
}
}

}

int64_t t1059 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1059 >= (uint64_t)v1->len, 0)) tn_panic(1, 50332149, t1059, v1->len);
int32_t t1060 = ((S_2_Rank__32 *)v1->p)[t1059].f1;
v9 = t1060;
int64_t t1061 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1061 >= (uint64_t)v1->len, 0)) tn_panic(1, 50332150, t1061, v1->len);
int32_t t1062 = ((S_2_Rank__32 *)v1->p)[t1061].f3;
S_2_BwMind__14 * t1063 = v0->f1;
int32_t t1064 = t1063->f14;
int32_t t1065 = t1064 > t1062 ? t1064 : t1062;
v10 = t1065;
v11 = 0;
int32_t t1066 = v1->len;
v12 = (t1066 - 1);
for (;;) { 
uint8_t t1067 = (v12 >= (v6 + 2));
if (t1067) {
t1067 = (v10 > 0);
}
if (!t1067) break;
int64_t t1069 = (int64_t)v12;
if (__builtin_expect((uint64_t)t1069 >= (uint64_t)v1->len, 0)) tn_panic(1, 50332154, t1069, v1->len);
int32_t t1070 = ((S_2_Rank__32 *)v1->p)[t1069].f1;
v13 = t1070;
tn_arr * t1071 = v2->f0;
int64_t t1072 = (int64_t)v13;
if (__builtin_expect((uint64_t)t1072 >= (uint64_t)t1071->len, 0)) tn_panic(1, 50332155, t1072, t1071->len);
int32_t t1073 = ((int32_t *)t1071->p)[t1072];
v14 = t1073;
v12 = (v12 - 1);
S_2_BwMind__14 * t1074 = v0->f1;
int32_t t1075 = t1074->f14;
uint8_t t1076 = (v14 < t1075);
if (!t1076) {
uint8_t t1077 = f_can_go_real_Fix_(v4, v13, v9);
t1076 = (!t1077);
}
if (t1076) {
continue;
}
int32_t t1078 = v4->f8;
int32_t t1079 = f_dead_real_Fix_(v4, v13, v9, v14, t1078);
v15 = t1079;
if ((v15 > v14)) {
continue;
}
S_3_Fix t1080 = f_zero_real_Fix_(v4);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, sizeof(S_2_BwOrder__13), ks);
((S_2_BwOrder__13 *)v3->p)[v3->len++] = ((S_2_BwOrder__13){ .f0 = t1080, .f1 = 0, .f2 = v13, .f3 = v9, .f4 = v14 });
int32_t t1081; if (__builtin_expect(__builtin_sub_overflow(v10, v14, &t1081), 0)) tn_panic(217, 50332161, 0, 0);
v10 = t1081;
int32_t t1082; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t1082), 0)) tn_panic(217, 50332162, 0, 0);
v11 = t1082;
S_2_BwMind__14 * t1083 = v0->f1;
int32_t t1084 = t1083->f16;
uint8_t t1085 = (t1084 > 0);
if (t1085) {
S_2_BwMind__14 * t1086 = v0->f1;
int32_t t1087 = t1086->f16;
t1085 = (v11 >= t1087);
}
if (t1085) {
break;
}
}


}
static uint8_t f__send_real_Fix_(S_2_Think__27 * v0, S_2_Rank__32 v1, tn_arr * v2, tn_arr * v3) {
S_1_Battle__26 * v4;
S_1_BwSpot__7 v5;
tn_arr * v6;
int32_t v7;
S_3_Fix v8;
S_3_Fix v9;
S_2_Source__35 v10;
S_2_Source__35 v11;
S_3_Fix v12;
tn_arr * v13;
int32_t v14;
S_2_Source__35 v15;
int32_t v16;
int32_t v17;
S_2_Source__35 v18;
S_2_Source__35 v19;
S_3_Fix v20;
S_2_Source__35 v21;
int32_t v22;
int32_t v23;
S_2_Source__35 v24;
S_1_Battle__26 * t1088 = v0->f0;
v4 = t1088;
tn_arr * t1089 = v4->f0;
int32_t t1090 = v1.f1;
int64_t t1091 = (int64_t)t1090;
if (__builtin_expect((uint64_t)t1091 >= (uint64_t)t1089->len, 0)) tn_panic(1, 50332092, t1091, t1089->len);
S_1_BwSpot__7 t1092 = ((S_1_BwSpot__7 *)t1089->p)[t1091];
v5 = t1092;
tn_arr * t1093 = tn_arr_new(0, sizeof(S_2_Source__35), 50332093);
v6 = t1093;
int32_t t1094 = v2->len;
int32_t t1095 = t1094;
{
for (v7 = 0; v7 < t1095; v7++) { 
tn_arr * t1097 = v4->f0;
int64_t t1098 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1098 >= (uint64_t)t1097->len, 0)) tn_panic(1, 50332095, t1098, t1097->len);
int32_t t1099 = ((S_1_BwSpot__7 *)t1097->p)[t1098].f11;
uint8_t t1100 = (t1099 == 0);
if (!t1100) {
int32_t t1101 = v1.f1;
t1100 = (v7 == t1101);
}
uint8_t t1102 = t1100;
if (!t1102) {
int64_t t1103 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1103 >= (uint64_t)v2->len, 0)) tn_panic(1, 50332095, t1103, v2->len);
int32_t t1104 = ((int32_t *)v2->p)[t1103];
t1102 = (t1104 <= 0);
}
uint8_t t1105 = t1102;
if (!t1105) {
int32_t t1106 = v1.f1;
uint8_t t1107 = f_can_go_real_Fix_(v4, v7, t1106);
t1105 = (!t1107);
}
if (t1105) {
continue;
}
int32_t t1108 = v1.f1;
S_3_Fix t1109 = f_distance_real_Fix_(v4, v7, t1108);
v8 = t1109;
S_3_Fix t1110 = f_zero_real_Fix_(v4);
uint8_t t1111 = f___real_14(t1110, v8);
if ((!t1111)) {
continue;
}
S_3_Fix t1112;
int32_t t1113 = v1.f0;
uint8_t t1114 = (t1113 == 0);
switch (t1114) {
case INT64_C(1):
{
int32_t t1115 = v4->f8;
S_1_Spread__36 t1116 = f_ways_to_enemies_real_Fix_(v4, v7, t1115);
S_3_Fix t1117 = t1116.f1;
t1112 = t1117;
break;
}
default: {
tn_arr * t1118 = v0->f2;
int64_t t1119 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1119 >= (uint64_t)t1118->len, 0)) tn_panic(1, 50332098, t1119, t1118->len);
S_3_Fix t1120 = ((S_2_BwState__5 *)t1118->p)[t1119].f0;
t1112 = t1120;
break;
}
}
S_3_Fix t1121 = f___real_12(t1112, v8);
v9 = t1121;
int64_t t1122 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1122 >= (uint64_t)v2->len, 0)) tn_panic(1, 50332099, t1122, v2->len);
int32_t t1123 = ((int32_t *)v2->p)[t1122];
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_2_Source__35));
((S_2_Source__35 *)v6->p)[v6->len++] = ((S_2_Source__35){ .f0 = v7, .f1 = t1123, .f2 = v9 });
}

}

c1124 q1124 = { 0 };
s1124(&q1124, v6, 1);
S_3_Fix t1128 = v5.f1;
tn_arr * t1129 = v4->f3;
int32_t t1130 = v4->f8;
int64_t t1131 = (int64_t)t1130;
if (__builtin_expect((uint64_t)t1131 >= (uint64_t)t1129->len, 0)) tn_panic(1, 50332102, t1131, t1129->len);
S_3_Fix t1132 = ((S_1_BwSide__9 *)t1129->p)[t1131].f0;
S_3_Fix t1133 = f___real_12(t1128, t1132);
v12 = t1133;
tn_arr * t1134 = tn_arr_new(0, sizeof(S_2_Source__35), 50332103);
v13 = t1134;
int32_t t1135 = v1.f3;
v14 = t1135;
tn_arr * t1136 = v6;
for (int64_t it1136 = 0; it1136 < t1136->len; it1136++) { 
v15 = ((S_2_Source__35 *)t1136->p)[it1136];
int32_t t1138 = 0 > v14 ? 0 : v14;
int32_t t1139 = v15.f1;
int32_t t1140 = t1139 < t1138 ? t1139 : t1138;
v16 = t1140;
int32_t t1141 = v15.f0;
int32_t t1142 = v1.f1;
int32_t t1143 = v4->f8;
int32_t t1144 = f_dead_real_Fix_(v4, t1141, t1142, v16, t1143);
v17 = t1144;
char *m1145 = tn_mark();
for (;;) { tn_release(m1145);
int32_t t1146 = v15.f1;
uint8_t t1147 = (v16 < t1146);
if (t1147) {
S_3_Fix t1148 = f_number_real_Fix_(v4, ((int64_t)v16));
S_3_Fix t1149 = f_times_real(v12, ((int64_t)v17));
S_3_Fix t1150 = f___real_10(t1148, t1149);
S_3_Fix t1151 = f_number_real_Fix_(v4, ((int64_t)v14));
uint8_t t1152 = f___real_14(t1150, t1151);
t1147 = t1152;
}
if (!t1147) break;
v16 = (v16 + 1);
int32_t t1154 = v15.f0;
int32_t t1155 = v1.f1;
int32_t t1156 = v4->f8;
int32_t t1157 = f_dead_real_Fix_(v4, t1154, t1155, v16, t1156);
v17 = t1157;
}
tn_release(m1145);

uint8_t t1158 = (v17 <= v16);
if (t1158) {
int32_t t1159 = v15.f0;
uint8_t t1160 = f__before_frost_real_Fix_(v0, v1, t1159, v16);
t1158 = t1160;
}
if (t1158) {
int32_t t1161 = v15.f0;
int32_t t1162 = v1.f1;
int32_t t1163 = v15.f0;
S_3_Fix t1164 = f_distance_real_Fix_(v4, t1162, t1163);
if (__builtin_expect(v13->len == v13->cap, 0)) tn_grow(v13, sizeof(S_2_Source__35));
((S_2_Source__35 *)v13->p)[v13->len++] = ((S_2_Source__35){ .f0 = t1161, .f1 = v16, .f2 = t1164 });
int32_t t1165; if (__builtin_expect(__builtin_sub_overflow(v16, v17, &t1165), 0)) tn_panic(217, 50332114, 0, 0);
int32_t t1166; if (__builtin_expect(__builtin_sub_overflow(v14, t1165, &t1166), 0)) tn_panic(217, 50332114, 0, 0);
v14 = t1166;
}
if ((v14 <= 0)) {
break;
}
}


int32_t t1167 = v13->len;
uint8_t t1168 = (t1167 == 0);
if (!t1168) {
uint8_t t1169 = f__goes_short_real_Fix_(v0, v1, v14);
t1168 = (!t1169);
}
if (t1168) {
return 0;
}
int32_t t1170 = v1.f0;
uint8_t t1171 = (t1170 == 3);
if (t1171) {
S_2_BwMind__14 * t1172 = v0->f1;
int32_t t1173 = t1172->f18;
t1171 = (t1173 != 0);
}
if (t1171) {
c1174 q1174 = { 0 };
s1174(&q1174, v13, 1);
int64_t t1178 = (int64_t)0;
if (__builtin_expect((uint64_t)t1178 >= (uint64_t)v13->len, 0)) tn_panic(1, 50332122, t1178, v13->len);
S_3_Fix t1179 = ((S_2_Source__35 *)v13->p)[t1178].f2;
v20 = t1179;
tn_arr * t1180 = v13;
for (int64_t it1180 = 0; it1180 < t1180->len; it1180++) { 
v21 = ((S_2_Source__35 *)t1180->p)[it1180];
S_3_Fix t1182 = v21.f2;
S_3_Fix t1183 = f___real_10(v20, t1182);
tn_arr * t1184 = v4->f3;
int32_t t1185 = v4->f8;
int64_t t1186 = (int64_t)t1185;
if (__builtin_expect((uint64_t)t1186 >= (uint64_t)t1184->len, 0)) tn_panic(1, 50332124, t1186, t1184->len);
S_3_Fix t1187 = ((S_1_BwSide__9 *)t1184->p)[t1186].f1;
S_3_Fix t1188 = f___real_12(t1183, t1187);
int32_t t1189 = v21.f0;
int32_t t1190 = v1.f1;
int32_t t1191 = v21.f1;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_2_BwOrder__13));
((S_2_BwOrder__13 *)v3->p)[v3->len++] = ((S_2_BwOrder__13){ .f0 = t1188, .f1 = 2, .f2 = t1189, .f3 = t1190, .f4 = t1191 });
}


return 1;
}
int32_t t1192;
int32_t t1193 = v1.f0;
uint8_t t1194 = (t1193 == 3);
switch (t1194) {
case INT64_C(1):
{
S_2_BwMind__14 * t1195 = v0->f1;
int32_t t1196 = t1195->f15;
t1192 = t1196;
break;
}
default: {
S_2_BwMind__14 * t1197 = v0->f1;
int32_t t1198 = t1197->f16;
t1192 = t1198;
break;
}
}
v22 = t1192;
v23 = 0;
tn_arr * t1199 = v13;
for (int64_t it1199 = 0; it1199 < t1199->len; it1199++) { 
v24 = ((S_2_Source__35 *)t1199->p)[it1199];
int32_t t1201 = v5.f5;
int32_t t1202 = v4->f8;
uint8_t t1203 = (t1201 == t1202);
if (!t1203) {
S_3_Fix t1204 = v5.f3;
tn_arr * t1205 = v0->f4;
int32_t t1206 = v1.f1;
int64_t t1207 = (int64_t)t1206;
if (__builtin_expect((uint64_t)t1207 >= (uint64_t)t1205->len, 0)) tn_panic(1, 50332131, t1207, t1205->len);
S_3_Fix t1208 = ((S_3_Fix *)t1205->p)[t1207];
uint8_t t1209 = f___real_14(t1204, t1208);
t1203 = (!t1209);
}
if (t1203) {
S_3_Fix t1210 = f_zero_real_Fix_(v4);
int32_t t1211 = v24.f0;
int32_t t1212 = v1.f1;
int32_t t1213 = v24.f1;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_2_BwOrder__13));
((S_2_BwOrder__13 *)v3->p)[v3->len++] = ((S_2_BwOrder__13){ .f0 = t1210, .f1 = 0, .f2 = t1211, .f3 = t1212, .f4 = t1213 });
int32_t t1214; if (__builtin_expect(__builtin_add_overflow(v23, 1, &t1214), 0)) tn_panic(217, 50332133, 0, 0);
v23 = t1214;
}
uint8_t t1215 = (v22 > 0);
if (t1215) {
t1215 = (v23 >= v22);
}
if (t1215) {
break;
}
}


return 1;
}
static uint8_t f__build_real_Fix_(S_2_Think__27 * v0, S_2_Rank__32 v1, S_2_Free * v2, tn_arr * v3) {
S_1_BwPlan v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_1_Battle__26 * t1216 = v0->f0;
tn_arr * t1217 = t1216->f1;
int32_t t1218 = v1.f1;
int64_t t1219 = (int64_t)t1218;
if (__builtin_expect((uint64_t)t1219 >= (uint64_t)t1217->len, 0)) tn_panic(1, 50332168, t1219, t1217->len);
S_1_BwPlan t1220 = ((S_1_BwPlan *)t1217->p)[t1219];
v4 = t1220;
int32_t t1221 = v4.f0;
uint8_t t1222 = (t1221 != 0);
if (!t1222) {
tn_arr * t1223 = v2->f0;
int32_t t1224 = v1.f1;
int64_t t1225 = (int64_t)t1224;
if (__builtin_expect((uint64_t)t1225 >= (uint64_t)t1223->len, 0)) tn_panic(1, 50332169, t1225, t1223->len);
int32_t t1226 = ((int32_t *)t1223->p)[t1225];
int32_t t1227 = v1.f3;
t1222 = (t1226 < t1227);
}
uint8_t t1228 = t1222;
if (!t1228) {
int32_t t1229 = v1.f0;
uint8_t t1230 = (t1229 != 1);
if (t1230) {
S_2_BwMind__14 * t1231 = v0->f1;
int32_t t1232 = t1231->f19;
t1230 = (t1232 == 0);
}
t1228 = t1230;
}
if (t1228) {
return 0;
}
int32_t t1233;
int32_t t1234 = v1.f0;
uint8_t t1235 = (t1234 == 1);
switch (t1235) {
case INT64_C(1):
{
int32_t t1236 = v4.f3;
t1233 = t1236;
break;
}
default: {
int32_t t1237 = v1.f0;
int32_t t1238 = f__converted(v4, t1237);
t1233 = t1238;
break;
}
}
v5 = t1233;
if ((v5 < 0)) {
return 0;
}
S_1_Battle__26 * t1239 = v0->f0;
S_3_Fix t1240 = f_zero_real_Fix_(t1239);
int32_t t1241 = v1.f1;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, sizeof(S_2_BwOrder__13), ks);
((S_2_BwOrder__13 *)v3->p)[v3->len++] = ((S_2_BwOrder__13){ .f0 = t1240, .f1 = 1, .f2 = t1241, .f3 = v5, .f4 = 0 });
return 1;
}
static int32_t f_losses_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_enum * v5) {
int32_t v6;
int32_t v7;
S_3_Fix v8;
S_3_Fix v9;
int32_t v10;
int32_t v11;
int32_t v12;
S_3_Fix v13;
int64_t v14;
S_3_Fix v15;
S_3_Fix v16;
tn_arr * v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t1242 = (v1 == v2);
if (!t1242) {
S_3_Fix t1243 = f_distance_real_Fix_(v0, v1, v2);
S_3_Fix t1244 = f_zero_real_Fix_(v0);
uint8_t t1245 = f___real_14(t1243, t1244);
t1242 = t1245;
}
if (t1242) {
return 0;
}
tn_arr * t1246 = v0->f0;
int32_t t1247 = t1246->len;
v6 = t1247;
int32_t t1248 = v2 < v1 ? v2 : v1;
int32_t t1249; if (__builtin_expect(__builtin_mul_overflow(t1248, v6, &t1249), 0)) tn_panic(217, 33554583, 0, 0);
int32_t t1250 = v2 > v1 ? v2 : v1;
int32_t t1251; if (__builtin_expect(__builtin_add_overflow(t1249, t1250, &t1251), 0)) tn_panic(217, 33554583, 0, 0);
v7 = t1251;
tn_arr * t1252 = v0->f3;
int64_t t1253 = (int64_t)v4;
if (__builtin_expect((uint64_t)t1253 >= (uint64_t)t1252->len, 0)) tn_panic(1, 33554584, t1253, t1252->len);
S_3_Fix t1254 = ((S_1_BwSide__9 *)t1252->p)[t1253].f1;
v8 = t1254;
S_3_Fix t1255 = f_zero_real_Fix_(v0);
v9 = t1255;
int32_t t1256 = v6;
{
for (v10 = 0; v10 < t1256; v10++) { 
tn_arr * t1258 = v0->f0;
int64_t t1259 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1259 >= (uint64_t)t1258->len, 0)) tn_panic(1, 33554587, t1259, t1258->len);
int32_t t1260 = ((S_1_BwSpot__7 *)t1258->p)[t1259].f5;
v11 = t1260;
tn_arr * t1261 = v0->f2;
int64_t t1262 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1262 >= (uint64_t)t1261->len, 0)) tn_panic(1, 33554588, t1262, t1261->len);
int32_t t1263 = ((S_1_BwGun__8 *)t1261->p)[t1262].f4;
uint8_t t1264 = (t1263 == 0);
if (!t1264) {
t1264 = (v11 == 0);
}
uint8_t t1265 = t1264;
if (!t1265) {
int32_t t1266 = v0->f8;
uint8_t t1267 = f_ally_real_Fix_(v0, v11, t1266);
t1265 = t1267;
}
if (t1265) {
continue;
}
int32_t t1268 = f__covered_real_Fix_(v0, v7, v10);
v12 = t1268;
if ((v12 <= 0)) {
continue;
}
S_3_Fix t1269 = v0->f9;
S_3_Fix t1270 = f_from_steps_real(t1269, ((int64_t)v12));
v13 = t1270;
v14 = INT64_C(0);
if ((v3 <= 0)) {
S_3_Fix t1271 = v0->f10;
tn_arr * t1272 = v0->f2;
int64_t t1273 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1273 >= (uint64_t)t1272->len, 0)) tn_panic(1, 33554594, t1273, t1272->len);
S_3_Fix t1274 = ((S_1_BwGun__8 *)t1272->p)[t1273].f3;
S_3_Fix t1275 = f___real_11(t1271, t1274);
S_3_Fix t1276 = f_part_real(t1275, INT64_C(8));
S_3_Fix t1277 = f___real_10(v8, t1276);
v15 = t1277;
int64_t t1278;
S_3_Fix t1279 = f_zero_real_Fix_(v0);
uint8_t t1280 = f___real_14(t1279, v15);
uint8_t t1281 = t1280;
switch (t1281) {
case INT64_C(1):
{
S_3_Fix t1282 = f___real_12(v13, v15);
int64_t t1283 = f_floored_real(t1282);
t1278 = t1283;
break;
}
default: {
t1278 = INT64_C(1000000);
break;
}
}
v14 = t1278;
} else {
S_3_Fix t1284 = v0->f10;
int64_t t1285 = (((int64_t)v3) - INT64_C(1));
int64_t t1286 = INT64_C(8);
int64_t t1287 = INT64_C(0);
int64_t t1288 = (t1285 / t1286);
int64_t t1289 = t1288 > t1287 ? t1288 : t1287;
S_3_Fix t1290 = f_times_real(t1284, t1289);
S_3_Fix t1291 = f___real(v13, t1290);
S_3_Fix t1292 = f___real_12(t1291, v8);
tn_arr * t1293 = v0->f2;
int64_t t1294 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1294 >= (uint64_t)t1293->len, 0)) tn_panic(1, 33554597, t1294, t1293->len);
S_3_Fix t1295 = ((S_1_BwGun__8 *)t1293->p)[t1294].f3;
S_3_Fix t1296 = f___real_12(t1292, t1295);
v16 = t1296;
int32_t t1297 = f_ceiled_real_Fix_(v16);
v14 = ((int64_t)t1297);
}
if ((v14 > INT64_C(0))) {
tn_enum * t1298 = v5;
switch (t1298->tag) {
case INT64_C(0):
{
v17 = ((V1_0 *)t1298)->f0;
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow_in(v17, 4, ks);
((int32_t *)v17->p)[v17->len++] = v10;
if (__builtin_expect((int32_t)v14 != v14, 0)) tn_panic(17, 33554603, v14, 4);
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow_in(v17, 4, ks);
((int32_t *)v17->p)[v17->len++] = ((int32_t)v14);
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
S_3_Fix t1299 = f_number_real_Fix_(v0, v14);
S_3_Fix t1300 = f___real(v9, t1299);
v9 = t1300;
}

}

int64_t t1301 = f_floored_real(v9);
if (__builtin_expect((int32_t)t1301 != t1301, 0)) tn_panic(17, 33554608, t1301, 4);
return ((int32_t)t1301);
}
static uint8_t f__beside_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2) {
int32_t v3;
S_3_Flat__11 v4;
S_3_Flat__11 v5;
int32_t v6;
int32_t v7;
S_1_Ways__25 * t1302 = v0->f5;
tn_arr * t1303 = t1302->f2;
int64_t t1304 = (int64_t)v1;
if (__builtin_expect((uint64_t)t1304 >= (uint64_t)t1303->len, 0)) tn_panic(1, 33554621, t1304, t1303->len);
int32_t t1305 = ((int32_t *)t1303->p)[t1304];
int32_t t1306; if (__builtin_expect(__builtin_add_overflow(t1305, 1, &t1306), 0)) tn_panic(217, 33554621, 0, 0);
S_1_Ways__25 * t1307 = v0->f5;
tn_arr * t1308 = t1307->f2;
int32_t t1309; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t1309), 0)) tn_panic(217, 33554621, 0, 0);
int64_t t1310 = (int64_t)t1309;
if (__builtin_expect((uint64_t)t1310 >= (uint64_t)t1308->len, 0)) tn_panic(1, 33554621, t1310, t1308->len);
int32_t t1311 = ((int32_t *)t1308->p)[t1310];
int32_t t1312 = t1311;
{
for (v3 = t1306; v3 < t1312; v3++) { 
S_1_Ways__25 * t1314 = v0->f5;
tn_arr * t1315 = t1314->f3;
int64_t t1316 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t1316 >= (uint64_t)t1315->len, 0)) tn_panic(1, 33554622, t1316, t1315->len);
S_3_Flat__11 t1317 = ((S_3_Flat__11 *)t1315->p)[t1316];
v4 = t1317;
S_1_Ways__25 * t1318 = v0->f5;
tn_arr * t1319 = t1318->f3;
int64_t t1320 = (int64_t)v3;
if (__builtin_expect((uint64_t)t1320 >= (uint64_t)t1319->len, 0)) tn_panic(1, 33554623, t1320, t1319->len);
S_3_Flat__11 t1321 = ((S_3_Flat__11 *)t1319->p)[t1320];
v5 = t1321;
S_3_Fix t1322 = f__span_real_Fix_(v4, v5);
S_3_Fix t1323 = f_times_real(t1322, INT64_C(2));
int64_t t1324 = f_cut_real(t1323);
if (__builtin_expect((int32_t)t1324 != t1324, 0)) tn_panic(17, 33554624, t1324, 4);
int32_t t1325 = ((int32_t)t1324);
int32_t t1326 = t1325 > 1 ? t1325 : 1;
v6 = t1326;
int32_t t1327; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t1327), 0)) tn_panic(217, 33554625, 0, 0);
int32_t t1328 = t1327;
{
for (v7 = 0; v7 < t1328; v7++) { 
tn_arr * t1330 = v0->f2;
int64_t t1331 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1331 >= (uint64_t)t1330->len, 0)) tn_panic(1, 33554626, t1331, t1330->len);
S_1_BwGun__8 t1332 = ((S_1_BwGun__8 *)t1330->p)[t1331];
uint8_t t1333 = f__reaches_real_Fix_(t1332, v4, v5, v7, v6);
if (t1333) {
return 1;
}
}

}

}

}

return 0;
}
static inline S_3_Float f_zero_real_Float_(S_1_Battle__29 * v0) {
S_3_Float t1334 = v0->f9;
S_3_Float t1335 = f_whole_real_84(t1334, INT64_C(0));
return t1335;
}
static inline S_3_Float f_front_real_Float_(S_1_Battle__29 * v0, int32_t v1) {
S_3_Float v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
S_3_Float v7;
S_3_Float t1336 = f_endless_real_Float_(v0);
v2 = t1336;
tn_arr * t1337 = v0->f0;
int32_t t1338 = t1337->len;
int32_t t1339 = t1338;
{
for (v3 = 0; v3 < t1339; v3++) { 
tn_arr * t1341 = v0->f0;
int64_t t1342 = (int64_t)v3;
if (__builtin_expect((uint64_t)t1342 >= (uint64_t)t1341->len, 0)) tn_panic(1, 33554681, t1342, t1341->len);
int32_t t1343 = ((S_1_BwSpot__17 *)t1341->p)[t1342].f5;
v4 = t1343;
if ((v4 == 0)) {
continue;
}
tn_arr * t1344 = v0->f0;
int32_t t1345 = t1344->len;
int32_t t1346 = t1345;
tn_arr *r1347 = v0->f0; int64_t l1347 = r1347 ? r1347->len : 0; void *d1347 = r1347 ? r1347->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v3, t1346, l1347), 1, 1.0)) {
for (v5 = v3; v5 < t1346; v5++) { 
int64_t t1349 = (int64_t)v5;
int32_t t1350 = ((S_1_BwSpot__17 *)d1347)[t1349].f5;
v6 = t1350;
uint8_t t1351 = (v6 == 0);
if (!t1351) {
uint8_t t1352 = (v4 == v1);
if (t1352) {
uint8_t t1353 = f_ally_real_Float_(v0, v6, v1);
t1352 = (!t1353);
}
uint8_t t1354 = t1352;
if (!t1354) {
uint8_t t1355 = (v6 == v1);
if (t1355) {
uint8_t t1356 = f_ally_real_Float_(v0, v4, v1);
t1355 = (!t1356);
}
t1354 = t1355;
}
t1351 = (!t1354);
}
if (t1351) {
continue;
}
S_3_Float t1357 = f_distance_real_Float_(v0, v3, v5);
v7 = t1357;
S_3_Float t1358 = f_zero_real_Float_(v0);
uint8_t t1359 = f___real_24(v7, t1358);
if ((!t1359)) {
S_3_Float t1360 = f_least_real_Float_(v2, v7);
v2 = t1360;
}
}
} else {
for (v5 = v3; v5 < t1346; v5++) { 
tn_arr * t1362 = v0->f0;
int64_t t1363 = (int64_t)v5;
if (__builtin_expect((uint64_t)t1363 >= (uint64_t)t1362->len, 0)) tn_panic(1, 33554684, t1363, t1362->len);
int32_t t1364 = ((S_1_BwSpot__17 *)t1362->p)[t1363].f5;
v6 = t1364;
uint8_t t1365 = (v6 == 0);
if (!t1365) {
uint8_t t1366 = (v4 == v1);
if (t1366) {
uint8_t t1367 = f_ally_real_Float_(v0, v6, v1);
t1366 = (!t1367);
}
uint8_t t1368 = t1366;
if (!t1368) {
uint8_t t1369 = (v6 == v1);
if (t1369) {
uint8_t t1370 = f_ally_real_Float_(v0, v4, v1);
t1369 = (!t1370);
}
t1368 = t1369;
}
t1365 = (!t1368);
}
if (t1365) {
continue;
}
S_3_Float t1371 = f_distance_real_Float_(v0, v3, v5);
v7 = t1371;
S_3_Float t1372 = f_zero_real_Float_(v0);
uint8_t t1373 = f___real_24(v7, t1372);
if ((!t1373)) {
S_3_Float t1374 = f_least_real_Float_(v2, v7);
v2 = t1374;
}
}

}

}

}

S_3_Float t1375;
S_3_Float t1376 = f_endless_real_Float_(v0);
uint8_t t1377 = f____real_23(v2, t1376);
uint8_t t1378 = t1377;
switch (t1378) {
case INT64_C(1):
{
S_3_Float t1379 = f_zero_real_Float_(v0);
t1375 = t1379;
break;
}
default: {
t1375 = v2;
break;
}
}
return t1375;
}
static inline S_3_Float f_endless_real_Float_(S_1_Battle__29 * v0) {
S_3_Float t1380 = v0->f9;
S_3_Float t1381 = f_whole_real_84(t1380, INT64_C(1073741824));
return t1381;
}
static uint8_t f_ally_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2) {
if ((v1 == v2)) {
return 1;
}
uint8_t t1382 = (v1 == 0);
if (!t1382) {
t1382 = (v2 == 0);
}
uint8_t t1383 = t1382;
if (!t1383) {
int32_t t1384 = v0->f7;
t1383 = (v1 >= t1384);
}
uint8_t t1385 = t1383;
if (!t1385) {
int32_t t1386 = v0->f7;
t1385 = (v2 >= t1386);
}
if (t1385) {
return 0;
}
tn_arr * t1387 = v0->f6;
int32_t t1388 = v0->f7;
int32_t t1389; if (__builtin_expect(__builtin_mul_overflow(v1, t1388, &t1389), 0)) tn_panic(217, 33554531, 0, 0);
int32_t t1390; if (__builtin_expect(__builtin_add_overflow(t1389, v2, &t1390), 0)) tn_panic(217, 33554531, 0, 0);
int64_t t1391 = (int64_t)t1390;
if (__builtin_expect((uint64_t)t1391 >= (uint64_t)t1387->len, 0)) tn_panic(1, 33554531, t1391, t1387->len);
int32_t t1392 = ((tn_u8 *)t1387->p)[t1391];
return (t1392 != 0);
}
static inline S_3_Float f_least_real_Float_(S_3_Float v0, S_3_Float v1) {
S_3_Float t1393;
uint8_t t1394 = f___real_24(v1, v0);
uint8_t t1395 = t1394;
switch (t1395) {
case INT64_C(1):
{
t1393 = v1;
break;
}
default: {
t1393 = v0;
break;
}
}
return t1393;
}
static inline S_3_Float f_most_real_Float_(S_3_Float v0, S_3_Float v1) {
S_3_Float t1396;
uint8_t t1397 = f___real_24(v0, v1);
uint8_t t1398 = t1397;
switch (t1398) {
case INT64_C(1):
{
t1396 = v1;
break;
}
default: {
t1396 = v0;
break;
}
}
return t1396;
}
static inline S_3_Float f_number_real_Float_(S_1_Battle__29 * v0, int64_t v1) {
S_3_Float t1399 = v0->f9;
S_3_Float t1400 = f_whole_real_84(t1399, v1);
return t1400;
}
static inline S_3_Float f_row_time_real_Float_(S_1_Battle__29 * v0, int32_t v1) {
S_3_Float t1401;
uint8_t t1402 = v0->f12;
uint8_t t1403 = t1402;
switch (t1403) {
case INT64_C(1):
{
S_3_Float t1404 = v0->f10;
tn_arr * t1405 = v0->f3;
int64_t t1406 = (int64_t)v1;
if (__builtin_expect((uint64_t)t1406 >= (uint64_t)t1405->len, 0)) tn_panic(1, 33554695, t1406, t1405->len);
S_3_Float t1407 = ((S_1_BwSide__19 *)t1405->p)[t1406].f1;
S_3_Float t1408 = f___real_22(t1404, t1407);
t1401 = t1408;
break;
}
default: {
S_3_Float t1409 = f_number_real_Float_(v0, INT64_C(6));
S_3_Float t1410 = v0->f11;
S_3_Float t1411 = f___real_22(t1409, t1410);
t1401 = t1411;
break;
}
}
return t1401;
}
static S_2_Ranks__33 * f__ranks_real_Float_(S_2_Think__30 * v0, int32_t v1) {
S_1_Battle__29 * v2;
int32_t v3;
S_3_Float v4;
tn_arr * v5;
tn_arr * v6;
uint8_t v7;
int32_t v8;
S_1_BwSpot__17 v9;
S_3_Float v10;
S_2_Rank__34 v11;
S_3_Float v12;
S_3_Float v13;
S_2_Rank__34 v14;
S_2_Rank__34 v15;
S_2_Rank__34 v16;
S_2_Rank__34 v17;
S_1_Battle__29 * t1412 = v0->f0;
v2 = t1412;
int32_t t1413 = v2->f8;
v3 = t1413;
S_3_Float t1414 = f_zero_real_Float_(v2);
v4 = t1414;
tn_arr * t1415 = tn_arr_new(0, sizeof(S_2_Rank__34), 50331985);
v5 = t1415;
tn_arr * t1416 = tn_arr_new(0, sizeof(S_2_Rank__34), 50331986);
v6 = t1416;
S_3_Float t1417 = v2->f9;
S_2_BwMind__24 * t1418 = v0->f1;
S_3_Float t1419 = t1418->f7;
uint8_t t1420 = f___real_24(t1417, t1419);
uint8_t t1421 = (!t1420);
if (t1421) {
S_2_BwMind__24 * t1422 = v0->f1;
int32_t t1423 = t1422->f17;
uint8_t t1424 = (t1423 != 0);
if (t1424) {
uint8_t t1425 = f_upgrades_real_Float_(v2, v3);
t1424 = t1425;
}
t1421 = (!t1424);
}
v7 = t1421;
tn_arr * t1426 = v2->f0;
int32_t t1427 = t1426->len;
int32_t t1428 = t1427;
{
for (v8 = 0; v8 < t1428; v8++) { 
tn_arr * t1430 = v2->f0;
int64_t t1431 = (int64_t)v8;
if (__builtin_expect((uint64_t)t1431 >= (uint64_t)t1430->len, 0)) tn_panic(1, 50331989, t1431, t1430->len);
S_1_BwSpot__17 t1432 = ((S_1_BwSpot__17 *)t1430->p)[t1431];
v9 = t1432;
int32_t t1433 = v9.f5;
uint8_t t1434 = f_ally_real_Float_(v2, t1433, v3);
if (t1434) {
E3 t1435 = f__defense_rank_real_Float_(v0, v3, v8, v1);
f__add_real_Float_(v5, t1435);
uint8_t t1436 = v7;
if (t1436) {
int32_t t1437 = v9.f5;
t1436 = (t1437 == v3);
}
if (t1436) {
E3 t1438 = f__upgrade_rank_real_Float_(v0, v3, v8);
f__add_real_Float_(v5, t1438);
E3 t1439 = f__convert_rank_real_Float_(v0, v3, v8);
f__add_real_Float_(v5, t1439);
}
E3 t1440 = f__fill_rank_real_Float_(v0, v3, v8);
f__add_real_Float_(v6, t1440);
continue;
}
tn_arr * t1441 = v0->f4;
int64_t t1442 = (int64_t)v8;
if (__builtin_expect((uint64_t)t1442 >= (uint64_t)t1441->len, 0)) tn_panic(1, 50331999, t1442, t1441->len);
S_3_Float t1443 = ((S_3_Float *)t1441->p)[t1442];
v10 = t1443;
uint8_t t1444 = f___real_24(v4, v10);
uint8_t t1445 = t1444;
if (t1445) {
S_3_Float t1446 = v9.f3;
uint8_t t1447 = f___real_24(t1446, v10);
t1445 = t1447;
}
if (t1445) {
continue;
}
E3 t1448 = f__target_rank_real_Float_(v0, v3, v8, v1);
E3 t1449 = t1448;
switch (t1449.tag) {
case INT64_C(0):
{
v11 = t1449.v0_0;
S_3_Float t1450 = v11.f2;
v12 = t1450;
int32_t t1451 = v9.f5;
if ((t1451 != 0)) {
S_3_Float t1452 = f_number_real_Float_(v2, INT64_C(5));
S_3_Float t1453 = v2->f9;
S_3_Float t1454 = f_least_real_Float_(t1452, t1453);
S_3_Float t1455 = f_number_real_Float_(v2, INT64_C(5));
S_3_Float t1456 = f___real_22(t1454, t1455);
v13 = t1456;
uint8_t t1457 = f___real_24(v12, v4);
if ((!t1457)) {
S_3_Float t1458 = f___real_21(v12, v13);
v12 = t1458;
} else {
S_3_Float t1459;
uint8_t t1460 = f___real_24(v4, v13);
uint8_t t1461 = t1460;
switch (t1461) {
case INT64_C(1):
{
S_3_Float t1462 = f___real_22(v12, v13);
t1459 = t1462;
break;
}
default: {
S_3_Float t1463 = f_endless_real_Float_(v2);
S_3_Float t1464 = f_minus_real_86(t1463);
t1459 = t1464;
break;
}
}
v12 = t1459;
}
}
int32_t t1465 = v11.f0;
int32_t t1466 = v11.f3;
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, sizeof(S_2_Rank__34));
((S_2_Rank__34 *)v5->p)[v5->len++] = ((S_2_Rank__34){ .f0 = t1465, .f1 = v8, .f2 = v12, .f3 = t1466 });
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}

}

c1467 q1467 = { 0 };
s1467(&q1467, v5, 1);
c1471 q1471 = { 0 };
s1471(&q1471, v6, 1);
S_2_Ranks__33 * t1475 = tn_alloc(sizeof(S_2_Ranks__33));
t1475->f0 = v5;
t1475->f1 = v6;
return t1475;
}
static S_2_Free * f__free_real_Float_(S_2_Think__30 * v0, tn_arr * v1) {
S_1_Battle__29 * v2;
int32_t v3;
tn_arr * v4;
S_2_Rank__34 v5;
S_2_BwState__15 v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
S_3_Float v15;
int32_t v16;
S_1_Battle__29 * t1476 = v0->f0;
v2 = t1476;
tn_arr * t1477 = v2->f0;
int32_t t1478 = t1477->len;
v3 = t1478;
tn_arr * t1479 = tn_arr_fill(v3, &(int32_t){ 0 }, 4, 50332028);
v4 = t1479;
tn_arr * t1480 = v1;
int32_t t1481 = t1480->len;
int64_t l1482 = v4->len; void *d1482 = v4->p;
for (int64_t it1480 = 0; it1480 < t1481; it1480++) { 
v5 = ((S_2_Rank__34 *)t1480->p)[it1480];
int32_t t1484 = v5.f0;
uint8_t t1485 = (t1484 != 0);
if (!t1485) {
tn_arr * t1486 = v2->f0;
int32_t t1487 = v5.f1;
int64_t t1488 = (int64_t)t1487;
if (__builtin_expect((uint64_t)t1488 >= (uint64_t)t1486->len, 0)) tn_panic(1, 50332030, t1488, t1486->len);
int32_t t1489 = ((S_1_BwSpot__17 *)t1486->p)[t1488].f5;
int32_t t1490 = v2->f8;
t1485 = (t1489 != t1490);
}
if (t1485) {
continue;
}
tn_arr * t1491 = v0->f2;
int32_t t1492 = v5.f1;
int64_t t1493 = (int64_t)t1492;
if (__builtin_expect((uint64_t)t1493 >= (uint64_t)t1491->len, 0)) tn_panic(1, 50332031, t1493, t1491->len);
S_2_BwState__15 t1494 = ((S_2_BwState__15 *)t1491->p)[t1493];
v6 = t1494;
int32_t t1495 = v5.f3;
int32_t t1496 = v6.f7;
int32_t t1497; if (__builtin_expect(__builtin_add_overflow(t1495, t1496, &t1497), 0)) tn_panic(217, 50332032, 0, 0);
v7 = t1497;
S_3_Float t1498 = v6.f0;
int32_t t1499 = f__whole_real_Float_(t1498);
v8 = t1499;
int32_t t1500 = v5.f1;
int64_t t1501 = (int64_t)t1500;
int32_t t1502;
uint8_t t1503 = (v7 >= 0);
switch (t1503) {
case INT64_C(1):
{
t1502 = v8;
break;
}
default: {
int32_t t1504; if (__builtin_expect(__builtin_add_overflow(v8, v7, &t1504), 0)) tn_panic(217, 50332034, 0, 0);
int32_t t1505; if (__builtin_expect(__builtin_add_overflow(t1504, 5, &t1505), 0)) tn_panic(217, 50332034, 0, 0);
t1502 = t1505;
break;
}
}
if (__builtin_expect((uint64_t)t1501 >= (uint64_t)l1482, 0)) tn_panic(1, 50332034, t1501, l1482);
((int32_t *)d1482)[t1501] = t1502;
}


S_3_Float t1506 = f_zero_real_Float_(v2);
S_2_BwMind__24 * t1507 = v0->f1;
S_3_Float t1508 = t1507->f1;
uint8_t t1509 = f___real_24(t1506, t1508);
if (t1509) {
int32_t t1510 = v3;
{
for (v9 = 0; v9 < t1510; v9++) { 
tn_arr * t1512 = v2->f0;
int64_t t1513 = (int64_t)v9;
if (__builtin_expect((uint64_t)t1513 >= (uint64_t)t1512->len, 0)) tn_panic(1, 50332038, t1513, t1512->len);
int32_t t1514 = ((S_1_BwSpot__17 *)t1512->p)[t1513].f5;
int32_t t1515 = v2->f8;
uint8_t t1516 = (t1514 == t1515);
if (t1516) {
int64_t t1517 = (int64_t)v9;
if (__builtin_expect((uint64_t)t1517 >= (uint64_t)v4->len, 0)) tn_panic(1, 50332038, t1517, v4->len);
int32_t t1518 = ((int32_t *)v4->p)[t1517];
t1516 = (t1518 == 0);
}
if (t1516) {
int64_t t1519 = (int64_t)v9;
int32_t t1520 = v2->f8;
S_3_Float t1521 = f__counter_attack_real_Float_(v0, t1520, v9);
S_2_BwMind__24 * t1522 = v0->f1;
S_3_Float t1523 = t1522->f1;
S_3_Float t1524 = f___real_21(t1521, t1523);
int32_t t1525 = f_ceiled_real_Float_(t1524);
if (__builtin_expect((uint64_t)t1519 >= (uint64_t)v4->len, 0)) tn_panic(1, 50332038, t1519, v4->len);
((int32_t *)v4->p)[t1519] = t1525;
}
}

}

}
tn_arr * t1526 = tn_arr_fill(v3, &(int32_t){ 0 }, 4, 50332041);
v10 = t1526;
v11 = 0;
int32_t t1527 = v3;
int64_t l1528 = v10->len; void *d1528 = v10->p;
int64_t l1529 = v4->len; void *d1529 = v4->p;
tn_arr *r1530 = v2->f0; int64_t l1530 = r1530 ? r1530->len : 0; void *d1530 = r1530 ? r1530->p : 0;
tn_arr *r1531 = v0->f2; int64_t l1531 = r1531 ? r1531->len : 0; void *d1531 = r1531 ? r1531->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t1527, l1530) && tn_fits(INT64_C(0), 0, t1527, l1528) && tn_fits(INT64_C(0), 0, t1527, l1531) && tn_fits(INT64_C(0), 0, t1527, l1529), 1, 1.0)) {
for (v12 = 0; v12 < t1527; v12++) { 
int64_t t1533 = (int64_t)v12;
int32_t t1534 = ((S_1_BwSpot__17 *)d1530)[t1533].f5;
int32_t t1535 = v2->f8;
if ((t1534 != t1535)) {
continue;
}
int64_t t1536 = (int64_t)v12;
int64_t t1537 = (int64_t)v12;
S_3_Float t1538 = ((S_2_BwState__15 *)d1531)[t1537].f0;
int32_t t1539 = f__whole_real_Float_(t1538);
((int32_t *)d1528)[t1536] = t1539;
int32_t t1540 = ((int32_t *)d1529)[(int64_t)v12];
if ((t1540 > 0)) {
int64_t t1541 = (int64_t)v12;
int32_t t1542 = ((int32_t *)d1528)[(int64_t)v12];
int32_t t1543 = ((int32_t *)d1529)[(int64_t)v12];
int32_t t1544; if (__builtin_expect(__builtin_sub_overflow(t1542, t1543, &t1544), 0)) tn_panic(217, 50332046, 0, 0);
int32_t t1545 = 0 > t1544 ? 0 : t1544;
((int32_t *)d1528)[t1541] = t1545;
}
int32_t t1546 = ((int32_t *)d1528)[(int64_t)v12];
int32_t t1547; if (__builtin_expect(__builtin_add_overflow(v11, t1546, &t1547), 0)) tn_panic(217, 50332047, 0, 0);
v11 = t1547;
}
} else {
for (v12 = 0; v12 < t1527; v12++) { 
tn_arr * t1549 = v2->f0;
int64_t t1550 = (int64_t)v12;
if (__builtin_expect((uint64_t)t1550 >= (uint64_t)t1549->len, 0)) tn_panic(1, 50332044, t1550, t1549->len);
int32_t t1551 = ((S_1_BwSpot__17 *)t1549->p)[t1550].f5;
int32_t t1552 = v2->f8;
if ((t1551 != t1552)) {
continue;
}
int64_t t1553 = (int64_t)v12;
tn_arr * t1554 = v0->f2;
int64_t t1555 = (int64_t)v12;
if (__builtin_expect((uint64_t)t1555 >= (uint64_t)t1554->len, 0)) tn_panic(1, 50332045, t1555, t1554->len);
S_3_Float t1556 = ((S_2_BwState__15 *)t1554->p)[t1555].f0;
int32_t t1557 = f__whole_real_Float_(t1556);
if (__builtin_expect((uint64_t)t1553 >= (uint64_t)l1528, 0)) tn_panic(1, 50332045, t1553, l1528);
((int32_t *)d1528)[t1553] = t1557;
int64_t t1558 = (int64_t)v12;
if (__builtin_expect((uint64_t)t1558 >= (uint64_t)l1529, 0)) tn_panic(1, 50332046, t1558, l1529);
int32_t t1559 = ((int32_t *)d1529)[t1558];
if ((t1559 > 0)) {
int64_t t1560 = (int64_t)v12;
int64_t t1561 = (int64_t)v12;
if (__builtin_expect((uint64_t)t1561 >= (uint64_t)l1528, 0)) tn_panic(1, 50332046, t1561, l1528);
int32_t t1562 = ((int32_t *)d1528)[t1561];
int64_t t1563 = (int64_t)v12;
if (__builtin_expect((uint64_t)t1563 >= (uint64_t)l1529, 0)) tn_panic(1, 50332046, t1563, l1529);
int32_t t1564 = ((int32_t *)d1529)[t1563];
int32_t t1565; if (__builtin_expect(__builtin_sub_overflow(t1562, t1564, &t1565), 0)) tn_panic(217, 50332046, 0, 0);
int32_t t1566 = 0 > t1565 ? 0 : t1565;
if (__builtin_expect((uint64_t)t1560 >= (uint64_t)l1528, 0)) tn_panic(1, 50332046, t1560, l1528);
((int32_t *)d1528)[t1560] = t1566;
}
int64_t t1567 = (int64_t)v12;
if (__builtin_expect((uint64_t)t1567 >= (uint64_t)l1528, 0)) tn_panic(1, 50332047, t1567, l1528);
int32_t t1568 = ((int32_t *)d1528)[t1567];
int32_t t1569; if (__builtin_expect(__builtin_add_overflow(v11, t1568, &t1569), 0)) tn_panic(217, 50332047, 0, 0);
v11 = t1569;
}

}

S_2_BwMind__24 * t1570 = v0->f1;
int32_t t1571 = t1570->f23;
if ((t1571 == 1)) {
int32_t t1572 = f_count_objectives_real_Float_(v2, (-1));
v13 = t1572;
int32_t t1573 = v2->f8;
int32_t t1574 = f_count_objectives_real_Float_(v2, t1573);
int32_t t1575; if (__builtin_expect(__builtin_sub_overflow(v13, t1574, &t1575), 0)) tn_panic(217, 50332052, 0, 0);
int32_t t1576 = f_count_objectives_real_Float_(v2, 0);
int32_t t1577; if (__builtin_expect(__builtin_sub_overflow(t1575, t1576, &t1577), 0)) tn_panic(217, 50332052, 0, 0);
v14 = t1577;
S_3_Float t1578 = v2->f9;
S_3_Float t1579 = f_ratio_real_88(t1578, INT64_C(2), INT64_C(3));
S_3_Float t1580 = f_number_real_Float_(v2, ((int64_t)v14));
int64_t t1581 = INT64_C(1);
int64_t t1582 = (((int64_t)v13) - INT64_C(1));
int64_t t1583 = t1582 > t1581 ? t1582 : t1581;
S_3_Float t1584 = f_part_real_82(t1580, t1583);
S_3_Float t1585 = f___real_21(t1579, t1584);
v15 = t1585;
int32_t t1586 = v3;
int64_t l1587 = v10->len; void *d1587 = v10->p;
tn_arr *r1588 = v2->f1; int64_t l1588 = r1588 ? r1588->len : 0; void *d1588 = r1588 ? r1588->p : 0;
tn_arr *r1589 = v0->f2; int64_t l1589 = r1589 ? r1589->len : 0; void *d1589 = r1589 ? r1589->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t1586, l1587) && tn_fits(INT64_C(0), 0, t1586, l1588) && tn_fits(INT64_C(0), 0, t1586, l1589), 1, 1.0)) {
for (v16 = 0; v16 < t1586; v16++) { 
int32_t t1591 = ((int32_t *)d1587)[(int64_t)v16];
uint8_t t1592 = (t1591 == 0);
if (!t1592) {
int64_t t1593 = (int64_t)v16;
int32_t t1594 = ((S_1_BwPlan *)d1588)[t1593].f1;
t1592 = (t1594 == 0);
}
if (t1592) {
continue;
}
int64_t t1595 = (int64_t)v16;
S_3_Float t1596 = f_zero_real_Float_(v2);
int32_t t1597 = ((int32_t *)d1587)[(int64_t)v16];
S_3_Float t1598 = f_number_real_Float_(v2, ((int64_t)t1597));
int64_t t1599 = (int64_t)v16;
S_3_Float t1600 = ((S_2_BwState__15 *)d1589)[t1599].f0;
S_3_Float t1601 = f___real_21(t1600, v15);
S_3_Float t1602 = f___real_20(t1598, t1601);
S_3_Float t1603 = f_most_real_Float_(t1596, t1602);
int32_t t1604 = f__whole_real_Float_(t1603);
((int32_t *)d1587)[t1595] = t1604;
}
} else {
for (v16 = 0; v16 < t1586; v16++) { 
int64_t t1606 = (int64_t)v16;
if (__builtin_expect((uint64_t)t1606 >= (uint64_t)l1587, 0)) tn_panic(1, 50332055, t1606, l1587);
int32_t t1607 = ((int32_t *)d1587)[t1606];
uint8_t t1608 = (t1607 == 0);
if (!t1608) {
tn_arr * t1609 = v2->f1;
int64_t t1610 = (int64_t)v16;
if (__builtin_expect((uint64_t)t1610 >= (uint64_t)t1609->len, 0)) tn_panic(1, 50332055, t1610, t1609->len);
int32_t t1611 = ((S_1_BwPlan *)t1609->p)[t1610].f1;
t1608 = (t1611 == 0);
}
if (t1608) {
continue;
}
int64_t t1612 = (int64_t)v16;
S_3_Float t1613 = f_zero_real_Float_(v2);
int64_t t1614 = (int64_t)v16;
if (__builtin_expect((uint64_t)t1614 >= (uint64_t)l1587, 0)) tn_panic(1, 50332056, t1614, l1587);
int32_t t1615 = ((int32_t *)d1587)[t1614];
S_3_Float t1616 = f_number_real_Float_(v2, ((int64_t)t1615));
tn_arr * t1617 = v0->f2;
int64_t t1618 = (int64_t)v16;
if (__builtin_expect((uint64_t)t1618 >= (uint64_t)t1617->len, 0)) tn_panic(1, 50332056, t1618, t1617->len);
S_3_Float t1619 = ((S_2_BwState__15 *)t1617->p)[t1618].f0;
S_3_Float t1620 = f___real_21(t1619, v15);
S_3_Float t1621 = f___real_20(t1616, t1620);
S_3_Float t1622 = f_most_real_Float_(t1613, t1621);
int32_t t1623 = f__whole_real_Float_(t1622);
if (__builtin_expect((uint64_t)t1612 >= (uint64_t)l1587, 0)) tn_panic(1, 50332056, t1612, l1587);
((int32_t *)d1587)[t1612] = t1623;
}

}

}
S_2_Free * t1624 = tn_alloc(sizeof(S_2_Free));
t1624->f0 = v10;
t1624->f1 = v11;
return t1624;
}
static void f__fill_real_Float_(S_2_Think__30 * v0, tn_arr * v1, S_2_Free * v2, tn_arr * v3) {
S_1_Battle__29 * v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_1_Battle__29 * t1625 = v0->f0;
v4 = t1625;
S_2_BwMind__24 * t1626 = v0->f1;
int32_t t1627 = t1626->f27;
v5 = t1627;
int32_t t1628 = v1->len;
uint8_t t1629 = (t1628 == 0);
if (!t1629) {
t1629 = (v5 < 3);
}
if (t1629) {
return;
}
int32_t t1630 = (v5 - 3);
int32_t t1631 = 4 < t1630 ? 4 : t1630;
v6 = t1631;
v7 = 0;
int32_t t1632 = v1->len;
int32_t t1633 = (v6 + 1);
int32_t t1634 = t1632 < t1633 ? t1632 : t1633;
int32_t t1635 = t1634;
int64_t l1636 = v1->len; void *d1636 = v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t1635, l1636), 1, 1.0)) {
for (v8 = 0; v8 < t1635; v8++) { 
int64_t t1638 = (int64_t)v8;
int32_t t1639 = ((S_2_Rank__34 *)d1636)[t1638].f3;
int64_t t1640 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1640 >= (uint64_t)l1636, 0)) tn_panic(1, 50332147, t1640, l1636);
int32_t t1641 = ((S_2_Rank__34 *)d1636)[t1640].f3;
uint8_t t1642 = (t1639 > t1641);
if (t1642) {
int64_t t1643 = (int64_t)v8;
int32_t t1644 = ((S_2_Rank__34 *)d1636)[t1643].f3;
int32_t t1645 = v2->f1;
t1642 = (t1644 <= t1645);
}
if (t1642) {
v7 = v8;
}
}
} else {
for (v8 = 0; v8 < t1635; v8++) { 
int64_t t1647 = (int64_t)v8;
if (__builtin_expect((uint64_t)t1647 >= (uint64_t)l1636, 0)) tn_panic(1, 50332147, t1647, l1636);
int32_t t1648 = ((S_2_Rank__34 *)d1636)[t1647].f3;
int64_t t1649 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1649 >= (uint64_t)l1636, 0)) tn_panic(1, 50332147, t1649, l1636);
int32_t t1650 = ((S_2_Rank__34 *)d1636)[t1649].f3;
uint8_t t1651 = (t1648 > t1650);
if (t1651) {
int64_t t1652 = (int64_t)v8;
if (__builtin_expect((uint64_t)t1652 >= (uint64_t)l1636, 0)) tn_panic(1, 50332147, t1652, l1636);
int32_t t1653 = ((S_2_Rank__34 *)d1636)[t1652].f3;
int32_t t1654 = v2->f1;
t1651 = (t1653 <= t1654);
}
if (t1651) {
v7 = v8;
}
}

}

int64_t t1655 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1655 >= (uint64_t)v1->len, 0)) tn_panic(1, 50332149, t1655, v1->len);
int32_t t1656 = ((S_2_Rank__34 *)v1->p)[t1655].f1;
v9 = t1656;
int64_t t1657 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1657 >= (uint64_t)v1->len, 0)) tn_panic(1, 50332150, t1657, v1->len);
int32_t t1658 = ((S_2_Rank__34 *)v1->p)[t1657].f3;
S_2_BwMind__24 * t1659 = v0->f1;
int32_t t1660 = t1659->f14;
int32_t t1661 = t1660 > t1658 ? t1660 : t1658;
v10 = t1661;
v11 = 0;
int32_t t1662 = v1->len;
v12 = (t1662 - 1);
for (;;) { 
uint8_t t1663 = (v12 >= (v6 + 2));
if (t1663) {
t1663 = (v10 > 0);
}
if (!t1663) break;
int64_t t1665 = (int64_t)v12;
if (__builtin_expect((uint64_t)t1665 >= (uint64_t)v1->len, 0)) tn_panic(1, 50332154, t1665, v1->len);
int32_t t1666 = ((S_2_Rank__34 *)v1->p)[t1665].f1;
v13 = t1666;
tn_arr * t1667 = v2->f0;
int64_t t1668 = (int64_t)v13;
if (__builtin_expect((uint64_t)t1668 >= (uint64_t)t1667->len, 0)) tn_panic(1, 50332155, t1668, t1667->len);
int32_t t1669 = ((int32_t *)t1667->p)[t1668];
v14 = t1669;
v12 = (v12 - 1);
S_2_BwMind__24 * t1670 = v0->f1;
int32_t t1671 = t1670->f14;
uint8_t t1672 = (v14 < t1671);
if (!t1672) {
uint8_t t1673 = f_can_go_real_Float_(v4, v13, v9);
t1672 = (!t1673);
}
if (t1672) {
continue;
}
int32_t t1674 = v4->f8;
int32_t t1675 = f_dead_real_Float_(v4, v13, v9, v14, t1674);
v15 = t1675;
if ((v15 > v14)) {
continue;
}
S_3_Float t1676 = f_zero_real_Float_(v4);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, sizeof(S_2_BwOrder__23), ks);
((S_2_BwOrder__23 *)v3->p)[v3->len++] = ((S_2_BwOrder__23){ .f0 = t1676, .f1 = 0, .f2 = v13, .f3 = v9, .f4 = v14 });
int32_t t1677; if (__builtin_expect(__builtin_sub_overflow(v10, v14, &t1677), 0)) tn_panic(217, 50332161, 0, 0);
v10 = t1677;
int32_t t1678; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t1678), 0)) tn_panic(217, 50332162, 0, 0);
v11 = t1678;
S_2_BwMind__24 * t1679 = v0->f1;
int32_t t1680 = t1679->f16;
uint8_t t1681 = (t1680 > 0);
if (t1681) {
S_2_BwMind__24 * t1682 = v0->f1;
int32_t t1683 = t1682->f16;
t1681 = (v11 >= t1683);
}
if (t1681) {
break;
}
}


}
static uint8_t f__send_real_Float_(S_2_Think__30 * v0, S_2_Rank__34 v1, tn_arr * v2, tn_arr * v3) {
S_1_Battle__29 * v4;
S_1_BwSpot__17 v5;
tn_arr * v6;
int32_t v7;
S_3_Float v8;
S_3_Float v9;
S_2_Source__37 v10;
S_2_Source__37 v11;
S_3_Float v12;
tn_arr * v13;
int32_t v14;
S_2_Source__37 v15;
int32_t v16;
int32_t v17;
S_2_Source__37 v18;
S_2_Source__37 v19;
S_3_Float v20;
S_2_Source__37 v21;
int32_t v22;
int32_t v23;
S_2_Source__37 v24;
S_1_Battle__29 * t1684 = v0->f0;
v4 = t1684;
tn_arr * t1685 = v4->f0;
int32_t t1686 = v1.f1;
int64_t t1687 = (int64_t)t1686;
if (__builtin_expect((uint64_t)t1687 >= (uint64_t)t1685->len, 0)) tn_panic(1, 50332092, t1687, t1685->len);
S_1_BwSpot__17 t1688 = ((S_1_BwSpot__17 *)t1685->p)[t1687];
v5 = t1688;
tn_arr * t1689 = tn_arr_new(0, sizeof(S_2_Source__37), 50332093);
v6 = t1689;
int32_t t1690 = v2->len;
int32_t t1691 = t1690;
{
for (v7 = 0; v7 < t1691; v7++) { 
tn_arr * t1693 = v4->f0;
int64_t t1694 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1694 >= (uint64_t)t1693->len, 0)) tn_panic(1, 50332095, t1694, t1693->len);
int32_t t1695 = ((S_1_BwSpot__17 *)t1693->p)[t1694].f11;
uint8_t t1696 = (t1695 == 0);
if (!t1696) {
int32_t t1697 = v1.f1;
t1696 = (v7 == t1697);
}
uint8_t t1698 = t1696;
if (!t1698) {
int64_t t1699 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1699 >= (uint64_t)v2->len, 0)) tn_panic(1, 50332095, t1699, v2->len);
int32_t t1700 = ((int32_t *)v2->p)[t1699];
t1698 = (t1700 <= 0);
}
uint8_t t1701 = t1698;
if (!t1701) {
int32_t t1702 = v1.f1;
uint8_t t1703 = f_can_go_real_Float_(v4, v7, t1702);
t1701 = (!t1703);
}
if (t1701) {
continue;
}
int32_t t1704 = v1.f1;
S_3_Float t1705 = f_distance_real_Float_(v4, v7, t1704);
v8 = t1705;
S_3_Float t1706 = f_zero_real_Float_(v4);
uint8_t t1707 = f___real_24(t1706, v8);
if ((!t1707)) {
continue;
}
S_3_Float t1708;
int32_t t1709 = v1.f0;
uint8_t t1710 = (t1709 == 0);
switch (t1710) {
case INT64_C(1):
{
int32_t t1711 = v4->f8;
S_1_Spread__38 t1712 = f_ways_to_enemies_real_Float_(v4, v7, t1711);
S_3_Float t1713 = t1712.f1;
t1708 = t1713;
break;
}
default: {
tn_arr * t1714 = v0->f2;
int64_t t1715 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1715 >= (uint64_t)t1714->len, 0)) tn_panic(1, 50332098, t1715, t1714->len);
S_3_Float t1716 = ((S_2_BwState__15 *)t1714->p)[t1715].f0;
t1708 = t1716;
break;
}
}
S_3_Float t1717 = f___real_22(t1708, v8);
v9 = t1717;
int64_t t1718 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1718 >= (uint64_t)v2->len, 0)) tn_panic(1, 50332099, t1718, v2->len);
int32_t t1719 = ((int32_t *)v2->p)[t1718];
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_2_Source__37));
((S_2_Source__37 *)v6->p)[v6->len++] = ((S_2_Source__37){ .f0 = v7, .f1 = t1719, .f2 = v9 });
}

}

c1720 q1720 = { 0 };
s1720(&q1720, v6, 1);
S_3_Float t1724 = v5.f1;
tn_arr * t1725 = v4->f3;
int32_t t1726 = v4->f8;
int64_t t1727 = (int64_t)t1726;
if (__builtin_expect((uint64_t)t1727 >= (uint64_t)t1725->len, 0)) tn_panic(1, 50332102, t1727, t1725->len);
S_3_Float t1728 = ((S_1_BwSide__19 *)t1725->p)[t1727].f0;
S_3_Float t1729 = f___real_22(t1724, t1728);
v12 = t1729;
tn_arr * t1730 = tn_arr_new(0, sizeof(S_2_Source__37), 50332103);
v13 = t1730;
int32_t t1731 = v1.f3;
v14 = t1731;
tn_arr * t1732 = v6;
for (int64_t it1732 = 0; it1732 < t1732->len; it1732++) { 
v15 = ((S_2_Source__37 *)t1732->p)[it1732];
int32_t t1734 = 0 > v14 ? 0 : v14;
int32_t t1735 = v15.f1;
int32_t t1736 = t1735 < t1734 ? t1735 : t1734;
v16 = t1736;
int32_t t1737 = v15.f0;
int32_t t1738 = v1.f1;
int32_t t1739 = v4->f8;
int32_t t1740 = f_dead_real_Float_(v4, t1737, t1738, v16, t1739);
v17 = t1740;
char *m1741 = tn_mark();
for (;;) { tn_release(m1741);
int32_t t1742 = v15.f1;
uint8_t t1743 = (v16 < t1742);
if (t1743) {
S_3_Float t1744 = f_number_real_Float_(v4, ((int64_t)v16));
S_3_Float t1745 = f_times_real_81(v12, ((int64_t)v17));
S_3_Float t1746 = f___real_20(t1744, t1745);
S_3_Float t1747 = f_number_real_Float_(v4, ((int64_t)v14));
uint8_t t1748 = f___real_24(t1746, t1747);
t1743 = t1748;
}
if (!t1743) break;
v16 = (v16 + 1);
int32_t t1750 = v15.f0;
int32_t t1751 = v1.f1;
int32_t t1752 = v4->f8;
int32_t t1753 = f_dead_real_Float_(v4, t1750, t1751, v16, t1752);
v17 = t1753;
}
tn_release(m1741);

uint8_t t1754 = (v17 <= v16);
if (t1754) {
int32_t t1755 = v15.f0;
uint8_t t1756 = f__before_frost_real_Float_(v0, v1, t1755, v16);
t1754 = t1756;
}
if (t1754) {
int32_t t1757 = v15.f0;
int32_t t1758 = v1.f1;
int32_t t1759 = v15.f0;
S_3_Float t1760 = f_distance_real_Float_(v4, t1758, t1759);
if (__builtin_expect(v13->len == v13->cap, 0)) tn_grow(v13, sizeof(S_2_Source__37));
((S_2_Source__37 *)v13->p)[v13->len++] = ((S_2_Source__37){ .f0 = t1757, .f1 = v16, .f2 = t1760 });
int32_t t1761; if (__builtin_expect(__builtin_sub_overflow(v16, v17, &t1761), 0)) tn_panic(217, 50332114, 0, 0);
int32_t t1762; if (__builtin_expect(__builtin_sub_overflow(v14, t1761, &t1762), 0)) tn_panic(217, 50332114, 0, 0);
v14 = t1762;
}
if ((v14 <= 0)) {
break;
}
}


int32_t t1763 = v13->len;
uint8_t t1764 = (t1763 == 0);
if (!t1764) {
uint8_t t1765 = f__goes_short_real_Float_(v0, v1, v14);
t1764 = (!t1765);
}
if (t1764) {
return 0;
}
int32_t t1766 = v1.f0;
uint8_t t1767 = (t1766 == 3);
if (t1767) {
S_2_BwMind__24 * t1768 = v0->f1;
int32_t t1769 = t1768->f18;
t1767 = (t1769 != 0);
}
if (t1767) {
c1770 q1770 = { 0 };
s1770(&q1770, v13, 1);
int64_t t1774 = (int64_t)0;
if (__builtin_expect((uint64_t)t1774 >= (uint64_t)v13->len, 0)) tn_panic(1, 50332122, t1774, v13->len);
S_3_Float t1775 = ((S_2_Source__37 *)v13->p)[t1774].f2;
v20 = t1775;
tn_arr * t1776 = v13;
for (int64_t it1776 = 0; it1776 < t1776->len; it1776++) { 
v21 = ((S_2_Source__37 *)t1776->p)[it1776];
S_3_Float t1778 = v21.f2;
S_3_Float t1779 = f___real_20(v20, t1778);
tn_arr * t1780 = v4->f3;
int32_t t1781 = v4->f8;
int64_t t1782 = (int64_t)t1781;
if (__builtin_expect((uint64_t)t1782 >= (uint64_t)t1780->len, 0)) tn_panic(1, 50332124, t1782, t1780->len);
S_3_Float t1783 = ((S_1_BwSide__19 *)t1780->p)[t1782].f1;
S_3_Float t1784 = f___real_22(t1779, t1783);
int32_t t1785 = v21.f0;
int32_t t1786 = v1.f1;
int32_t t1787 = v21.f1;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_2_BwOrder__23));
((S_2_BwOrder__23 *)v3->p)[v3->len++] = ((S_2_BwOrder__23){ .f0 = t1784, .f1 = 2, .f2 = t1785, .f3 = t1786, .f4 = t1787 });
}


return 1;
}
int32_t t1788;
int32_t t1789 = v1.f0;
uint8_t t1790 = (t1789 == 3);
switch (t1790) {
case INT64_C(1):
{
S_2_BwMind__24 * t1791 = v0->f1;
int32_t t1792 = t1791->f15;
t1788 = t1792;
break;
}
default: {
S_2_BwMind__24 * t1793 = v0->f1;
int32_t t1794 = t1793->f16;
t1788 = t1794;
break;
}
}
v22 = t1788;
v23 = 0;
tn_arr * t1795 = v13;
for (int64_t it1795 = 0; it1795 < t1795->len; it1795++) { 
v24 = ((S_2_Source__37 *)t1795->p)[it1795];
int32_t t1797 = v5.f5;
int32_t t1798 = v4->f8;
uint8_t t1799 = (t1797 == t1798);
if (!t1799) {
S_3_Float t1800 = v5.f3;
tn_arr * t1801 = v0->f4;
int32_t t1802 = v1.f1;
int64_t t1803 = (int64_t)t1802;
if (__builtin_expect((uint64_t)t1803 >= (uint64_t)t1801->len, 0)) tn_panic(1, 50332131, t1803, t1801->len);
S_3_Float t1804 = ((S_3_Float *)t1801->p)[t1803];
uint8_t t1805 = f___real_24(t1800, t1804);
t1799 = (!t1805);
}
if (t1799) {
S_3_Float t1806 = f_zero_real_Float_(v4);
int32_t t1807 = v24.f0;
int32_t t1808 = v1.f1;
int32_t t1809 = v24.f1;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_2_BwOrder__23));
((S_2_BwOrder__23 *)v3->p)[v3->len++] = ((S_2_BwOrder__23){ .f0 = t1806, .f1 = 0, .f2 = t1807, .f3 = t1808, .f4 = t1809 });
int32_t t1810; if (__builtin_expect(__builtin_add_overflow(v23, 1, &t1810), 0)) tn_panic(217, 50332133, 0, 0);
v23 = t1810;
}
uint8_t t1811 = (v22 > 0);
if (t1811) {
t1811 = (v23 >= v22);
}
if (t1811) {
break;
}
}


return 1;
}
static uint8_t f__build_real_Float_(S_2_Think__30 * v0, S_2_Rank__34 v1, S_2_Free * v2, tn_arr * v3) {
S_1_BwPlan v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_1_Battle__29 * t1812 = v0->f0;
tn_arr * t1813 = t1812->f1;
int32_t t1814 = v1.f1;
int64_t t1815 = (int64_t)t1814;
if (__builtin_expect((uint64_t)t1815 >= (uint64_t)t1813->len, 0)) tn_panic(1, 50332168, t1815, t1813->len);
S_1_BwPlan t1816 = ((S_1_BwPlan *)t1813->p)[t1815];
v4 = t1816;
int32_t t1817 = v4.f0;
uint8_t t1818 = (t1817 != 0);
if (!t1818) {
tn_arr * t1819 = v2->f0;
int32_t t1820 = v1.f1;
int64_t t1821 = (int64_t)t1820;
if (__builtin_expect((uint64_t)t1821 >= (uint64_t)t1819->len, 0)) tn_panic(1, 50332169, t1821, t1819->len);
int32_t t1822 = ((int32_t *)t1819->p)[t1821];
int32_t t1823 = v1.f3;
t1818 = (t1822 < t1823);
}
uint8_t t1824 = t1818;
if (!t1824) {
int32_t t1825 = v1.f0;
uint8_t t1826 = (t1825 != 1);
if (t1826) {
S_2_BwMind__24 * t1827 = v0->f1;
int32_t t1828 = t1827->f19;
t1826 = (t1828 == 0);
}
t1824 = t1826;
}
if (t1824) {
return 0;
}
int32_t t1829;
int32_t t1830 = v1.f0;
uint8_t t1831 = (t1830 == 1);
switch (t1831) {
case INT64_C(1):
{
int32_t t1832 = v4.f3;
t1829 = t1832;
break;
}
default: {
int32_t t1833 = v1.f0;
int32_t t1834 = f__converted(v4, t1833);
t1829 = t1834;
break;
}
}
v5 = t1829;
if ((v5 < 0)) {
return 0;
}
S_1_Battle__29 * t1835 = v0->f0;
S_3_Float t1836 = f_zero_real_Float_(t1835);
int32_t t1837 = v1.f1;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, sizeof(S_2_BwOrder__23), ks);
((S_2_BwOrder__23 *)v3->p)[v3->len++] = ((S_2_BwOrder__23){ .f0 = t1836, .f1 = 1, .f2 = t1837, .f3 = v5, .f4 = 0 });
return 1;
}
static int32_t f_losses_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_enum * v5) {
int32_t v6;
int32_t v7;
S_3_Float v8;
S_3_Float v9;
int32_t v10;
int32_t v11;
int32_t v12;
S_3_Float v13;
int64_t v14;
S_3_Float v15;
S_3_Float v16;
tn_arr * v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t1838 = (v1 == v2);
if (!t1838) {
S_3_Float t1839 = f_distance_real_Float_(v0, v1, v2);
S_3_Float t1840 = f_zero_real_Float_(v0);
uint8_t t1841 = f___real_24(t1839, t1840);
t1838 = t1841;
}
if (t1838) {
return 0;
}
tn_arr * t1842 = v0->f0;
int32_t t1843 = t1842->len;
v6 = t1843;
int32_t t1844 = v2 < v1 ? v2 : v1;
int32_t t1845; if (__builtin_expect(__builtin_mul_overflow(t1844, v6, &t1845), 0)) tn_panic(217, 33554583, 0, 0);
int32_t t1846 = v2 > v1 ? v2 : v1;
int32_t t1847; if (__builtin_expect(__builtin_add_overflow(t1845, t1846, &t1847), 0)) tn_panic(217, 33554583, 0, 0);
v7 = t1847;
tn_arr * t1848 = v0->f3;
int64_t t1849 = (int64_t)v4;
if (__builtin_expect((uint64_t)t1849 >= (uint64_t)t1848->len, 0)) tn_panic(1, 33554584, t1849, t1848->len);
S_3_Float t1850 = ((S_1_BwSide__19 *)t1848->p)[t1849].f1;
v8 = t1850;
S_3_Float t1851 = f_zero_real_Float_(v0);
v9 = t1851;
int32_t t1852 = v6;
{
for (v10 = 0; v10 < t1852; v10++) { 
tn_arr * t1854 = v0->f0;
int64_t t1855 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1855 >= (uint64_t)t1854->len, 0)) tn_panic(1, 33554587, t1855, t1854->len);
int32_t t1856 = ((S_1_BwSpot__17 *)t1854->p)[t1855].f5;
v11 = t1856;
tn_arr * t1857 = v0->f2;
int64_t t1858 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1858 >= (uint64_t)t1857->len, 0)) tn_panic(1, 33554588, t1858, t1857->len);
int32_t t1859 = ((S_1_BwGun__18 *)t1857->p)[t1858].f4;
uint8_t t1860 = (t1859 == 0);
if (!t1860) {
t1860 = (v11 == 0);
}
uint8_t t1861 = t1860;
if (!t1861) {
int32_t t1862 = v0->f8;
uint8_t t1863 = f_ally_real_Float_(v0, v11, t1862);
t1861 = t1863;
}
if (t1861) {
continue;
}
int32_t t1864 = f__covered_real_Float_(v0, v7, v10);
v12 = t1864;
if ((v12 <= 0)) {
continue;
}
S_3_Float t1865 = v0->f9;
S_3_Float t1866 = f_from_steps_real_87(t1865, ((int64_t)v12));
v13 = t1866;
v14 = INT64_C(0);
if ((v3 <= 0)) {
S_3_Float t1867 = v0->f10;
tn_arr * t1868 = v0->f2;
int64_t t1869 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1869 >= (uint64_t)t1868->len, 0)) tn_panic(1, 33554594, t1869, t1868->len);
S_3_Float t1870 = ((S_1_BwGun__18 *)t1868->p)[t1869].f3;
S_3_Float t1871 = f___real_21(t1867, t1870);
S_3_Float t1872 = f_part_real_82(t1871, INT64_C(8));
S_3_Float t1873 = f___real_20(v8, t1872);
v15 = t1873;
int64_t t1874;
S_3_Float t1875 = f_zero_real_Float_(v0);
uint8_t t1876 = f___real_24(t1875, v15);
uint8_t t1877 = t1876;
switch (t1877) {
case INT64_C(1):
{
S_3_Float t1878 = f___real_22(v13, v15);
int64_t t1879 = f_floored_real_89(t1878);
t1874 = t1879;
break;
}
default: {
t1874 = INT64_C(1000000);
break;
}
}
v14 = t1874;
} else {
S_3_Float t1880 = v0->f10;
int64_t t1881 = (((int64_t)v3) - INT64_C(1));
int64_t t1882 = INT64_C(8);
int64_t t1883 = INT64_C(0);
int64_t t1884 = (t1881 / t1882);
int64_t t1885 = t1884 > t1883 ? t1884 : t1883;
S_3_Float t1886 = f_times_real_81(t1880, t1885);
S_3_Float t1887 = f___real_19(v13, t1886);
S_3_Float t1888 = f___real_22(t1887, v8);
tn_arr * t1889 = v0->f2;
int64_t t1890 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1890 >= (uint64_t)t1889->len, 0)) tn_panic(1, 33554597, t1890, t1889->len);
S_3_Float t1891 = ((S_1_BwGun__18 *)t1889->p)[t1890].f3;
S_3_Float t1892 = f___real_22(t1888, t1891);
v16 = t1892;
int32_t t1893 = f_ceiled_real_Float_(v16);
v14 = ((int64_t)t1893);
}
if ((v14 > INT64_C(0))) {
tn_enum * t1894 = v5;
switch (t1894->tag) {
case INT64_C(0):
{
v17 = ((V1_0 *)t1894)->f0;
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow_in(v17, 4, ks);
((int32_t *)v17->p)[v17->len++] = v10;
if (__builtin_expect((int32_t)v14 != v14, 0)) tn_panic(17, 33554603, v14, 4);
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow_in(v17, 4, ks);
((int32_t *)v17->p)[v17->len++] = ((int32_t)v14);
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
S_3_Float t1895 = f_number_real_Float_(v0, v14);
S_3_Float t1896 = f___real_19(v9, t1895);
v9 = t1896;
}

}

int64_t t1897 = f_floored_real_89(v9);
if (__builtin_expect((int32_t)t1897 != t1897, 0)) tn_panic(17, 33554608, t1897, 4);
return ((int32_t)t1897);
}
static uint8_t f__beside_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2) {
int32_t v3;
S_3_Flat__21 v4;
S_3_Flat__21 v5;
int32_t v6;
int32_t v7;
S_1_Ways__28 * t1898 = v0->f5;
tn_arr * t1899 = t1898->f2;
int64_t t1900 = (int64_t)v1;
if (__builtin_expect((uint64_t)t1900 >= (uint64_t)t1899->len, 0)) tn_panic(1, 33554621, t1900, t1899->len);
int32_t t1901 = ((int32_t *)t1899->p)[t1900];
int32_t t1902; if (__builtin_expect(__builtin_add_overflow(t1901, 1, &t1902), 0)) tn_panic(217, 33554621, 0, 0);
S_1_Ways__28 * t1903 = v0->f5;
tn_arr * t1904 = t1903->f2;
int32_t t1905; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t1905), 0)) tn_panic(217, 33554621, 0, 0);
int64_t t1906 = (int64_t)t1905;
if (__builtin_expect((uint64_t)t1906 >= (uint64_t)t1904->len, 0)) tn_panic(1, 33554621, t1906, t1904->len);
int32_t t1907 = ((int32_t *)t1904->p)[t1906];
int32_t t1908 = t1907;
{
for (v3 = t1902; v3 < t1908; v3++) { 
S_1_Ways__28 * t1910 = v0->f5;
tn_arr * t1911 = t1910->f3;
int64_t t1912 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t1912 >= (uint64_t)t1911->len, 0)) tn_panic(1, 33554622, t1912, t1911->len);
S_3_Flat__21 t1913 = ((S_3_Flat__21 *)t1911->p)[t1912];
v4 = t1913;
S_1_Ways__28 * t1914 = v0->f5;
tn_arr * t1915 = t1914->f3;
int64_t t1916 = (int64_t)v3;
if (__builtin_expect((uint64_t)t1916 >= (uint64_t)t1915->len, 0)) tn_panic(1, 33554623, t1916, t1915->len);
S_3_Flat__21 t1917 = ((S_3_Flat__21 *)t1915->p)[t1916];
v5 = t1917;
S_3_Float t1918 = f__span_real_Float_(v4, v5);
S_3_Float t1919 = f_times_real_81(t1918, INT64_C(2));
int64_t t1920 = f_cut_real_90(t1919);
if (__builtin_expect((int32_t)t1920 != t1920, 0)) tn_panic(17, 33554624, t1920, 4);
int32_t t1921 = ((int32_t)t1920);
int32_t t1922 = t1921 > 1 ? t1921 : 1;
v6 = t1922;
int32_t t1923; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t1923), 0)) tn_panic(217, 33554625, 0, 0);
int32_t t1924 = t1923;
{
for (v7 = 0; v7 < t1924; v7++) { 
tn_arr * t1926 = v0->f2;
int64_t t1927 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1927 >= (uint64_t)t1926->len, 0)) tn_panic(1, 33554626, t1927, t1926->len);
S_1_BwGun__18 t1928 = ((S_1_BwGun__18 *)t1926->p)[t1927];
uint8_t t1929 = f__reaches_real_Float_(t1928, v4, v5, v7, v6);
if (t1929) {
return 1;
}
}

}

}

}

return 0;
}
static inline S_3_Fix f_distance_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2) {
int32_t v3;
tn_arr * t1930 = v0->f0;
int32_t t1931 = t1930->len;
v3 = t1931;
uint8_t t1932 = (v1 < 0);
if (!t1932) {
t1932 = (v2 < 0);
}
uint8_t t1933 = t1932;
if (!t1933) {
t1933 = (v1 >= v3);
}
uint8_t t1934 = t1933;
if (!t1934) {
t1934 = (v2 >= v3);
}
if (t1934) {
S_3_Fix t1935 = f_number_real_Fix_(v0, INT64_C(-1));
return t1935;
}
S_3_Fix t1936;
uint8_t t1937 = (v1 == v2);
switch (t1937) {
case INT64_C(1):
{
S_3_Fix t1938 = f_zero_real_Fix_(v0);
t1936 = t1938;
break;
}
default: {
S_1_Ways__25 * t1939 = v0->f5;
tn_arr * t1940 = t1939->f0;
int32_t t1941; if (__builtin_expect(__builtin_mul_overflow(v1, v3, &t1941), 0)) tn_panic(217, 33554540, 0, 0);
int32_t t1942; if (__builtin_expect(__builtin_add_overflow(t1941, v2, &t1942), 0)) tn_panic(217, 33554540, 0, 0);
int64_t t1943 = (int64_t)t1942;
if (__builtin_expect((uint64_t)t1943 >= (uint64_t)t1940->len, 0)) tn_panic(1, 33554540, t1943, t1940->len);
S_3_Fix t1944 = ((S_3_Fix *)t1940->p)[t1943];
t1936 = t1944;
break;
}
}
return t1936;
}
static uint8_t f_upgrades_real_Fix_(S_1_Battle__26 * v0, int32_t v1) {
int32_t v2;
tn_arr * t1945 = v0->f0;
int32_t t1946 = t1945->len;
int32_t t1947 = t1946;
tn_arr *r1948 = v0->f0; int64_t l1948 = r1948 ? r1948->len : 0; void *d1948 = r1948 ? r1948->p : 0;
tn_arr *r1949 = v0->f1; int64_t l1949 = r1949 ? r1949->len : 0; void *d1949 = r1949 ? r1949->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t1947, l1948) && tn_fits(INT64_C(0), 0, t1947, l1949), 1, 1.0)) {
for (v2 = 0; v2 < t1947; v2++) { 
int64_t t1951 = (int64_t)v2;
int32_t t1952 = ((S_1_BwSpot__7 *)d1948)[t1951].f5;
uint8_t t1953 = (t1952 == v1);
if (t1953) {
int64_t t1954 = (int64_t)v2;
int32_t t1955 = ((S_1_BwPlan *)d1949)[t1954].f0;
t1953 = (t1955 != 0);
}
if (t1953) {
return 1;
}
}
} else {
for (v2 = 0; v2 < t1947; v2++) { 
tn_arr * t1957 = v0->f0;
int64_t t1958 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1958 >= (uint64_t)t1957->len, 0)) tn_panic(1, 33554709, t1958, t1957->len);
int32_t t1959 = ((S_1_BwSpot__7 *)t1957->p)[t1958].f5;
uint8_t t1960 = (t1959 == v1);
if (t1960) {
tn_arr * t1961 = v0->f1;
int64_t t1962 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1962 >= (uint64_t)t1961->len, 0)) tn_panic(1, 33554709, t1962, t1961->len);
int32_t t1963 = ((S_1_BwPlan *)t1961->p)[t1962].f0;
t1960 = (t1963 != 0);
}
if (t1960) {
return 1;
}
}

}

return 0;
}
static E2 f__defense_rank_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2, int32_t v3) {
S_1_Battle__26 * v4;
S_2_BwState__5 v5;
S_2_Rank__32 v6;
S_2_Rank__32 v7;
int32_t v8;
S_3_Fix v9;
S_1_Battle__26 * t1964 = v0->f0;
v4 = t1964;
tn_arr * t1965 = v0->f2;
int64_t t1966 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1966 >= (uint64_t)t1965->len, 0)) tn_panic(1, 50331914, t1966, t1965->len);
S_2_BwState__5 t1967 = ((S_2_BwState__5 *)t1965->p)[t1966];
v5 = t1967;
int32_t t1968 = v5.f8;
uint8_t t1969 = (t1968 < 0);
if (!t1969) {
int32_t t1970 = v5.f8;
uint8_t t1971 = f__can_defend_real_Fix_(v0, v1, v2, t1970);
t1969 = (!t1971);
}
if (t1969) {
return ((E2){ .tag = 1 });
}
S_2_Rank__32 t1972;
int32_t t1973 = v5.f8;
E2 t1974 = f__target_rank_real_Fix_(v0, t1973, v2, v3);
E2 t1975 = t1974;
switch (t1975.tag) {
case INT64_C(0):
{
v6 = t1975.v0_0;
t1972 = v6;
break;
}
case INT64_C(1):
{
return ((E2){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v7 = t1972;
int32_t t1976;
int32_t t1977 = v5.f8;
int32_t t1978 = v4->f7;
uint8_t t1979 = (t1977 < t1978);
switch (t1979) {
case INT64_C(1):
{
tn_arr * t1980 = v0->f3;
int32_t t1981 = v4->f7;
int32_t t1982; if (__builtin_expect(__builtin_mul_overflow(v2, t1981, &t1982), 0)) tn_panic(217, 50331917, 0, 0);
int32_t t1983 = v5.f8;
int32_t t1984; if (__builtin_expect(__builtin_add_overflow(t1982, t1983, &t1984), 0)) tn_panic(217, 50331917, 0, 0);
int64_t t1985 = (int64_t)t1984;
if (__builtin_expect((uint64_t)t1985 >= (uint64_t)t1980->len, 0)) tn_panic(1, 50331917, t1985, t1980->len);
int32_t t1986 = ((int32_t *)t1980->p)[t1985];
t1976 = t1986;
break;
}
default: {
t1976 = 0;
break;
}
}
v8 = t1976;
S_3_Fix t1987 = f_number_real_Fix_(v4, ((int64_t)v8));
tn_arr * t1988 = v4->f3;
int32_t t1989 = v5.f8;
int64_t t1990 = (int64_t)t1989;
if (__builtin_expect((uint64_t)t1990 >= (uint64_t)t1988->len, 0)) tn_panic(1, 50331918, t1990, t1988->len);
S_3_Fix t1991 = ((S_1_BwSide__9 *)t1988->p)[t1990].f0;
S_3_Fix t1992 = f___real_11(t1987, t1991);
S_3_Fix t1993 = v5.f0;
int32_t t1994 = v5.f7;
S_3_Fix t1995 = f_number_real_Fix_(v4, ((int64_t)t1994));
S_3_Fix t1996 = f___real(t1993, t1995);
tn_arr * t1997 = v4->f0;
int64_t t1998 = (int64_t)v2;
if (__builtin_expect((uint64_t)t1998 >= (uint64_t)t1997->len, 0)) tn_panic(1, 50331918, t1998, t1997->len);
S_3_Fix t1999 = ((S_1_BwSpot__7 *)t1997->p)[t1998].f0;
S_3_Fix t2000 = f___real_11(t1996, t1999);
S_3_Fix t2001 = f___real_10(t1992, t2000);
S_3_Fix t2002 = f_number_real_Fix_(v4, INT64_C(5));
S_3_Fix t2003 = f___real(t2001, t2002);
v9 = t2003;
S_3_Fix t2004 = v7.f2;
int32_t t2005 = f_ceiled_real_Fix_(v9);
return ((E2){ .tag = 0, .v0_0 = ((S_2_Rank__32){ .f0 = 0, .f1 = v2, .f2 = t2004, .f3 = t2005 }) });
}
static void f__add_real_Fix_(tn_arr * v0, E2 v1) {
S_2_Rank__32 v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
E2 t2006 = v1;
switch (t2006.tag) {
case INT64_C(0):
{
v2 = t2006.v0_0;
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_2_Rank__32), ks);
((S_2_Rank__32 *)v0->p)[v0->len++] = v2;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
static E2 f__upgrade_rank_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2) {
S_1_BwSpot__7 v3;
S_1_BwPlan v4;
int32_t v5;
S_1_Battle__26 * t2007 = v0->f0;
tn_arr * t2008 = t2007->f0;
int64_t t2009 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2009 >= (uint64_t)t2008->len, 0)) tn_panic(1, 50331923, t2009, t2008->len);
S_1_BwSpot__7 t2010 = ((S_1_BwSpot__7 *)t2008->p)[t2009];
v3 = t2010;
int32_t t2011 = v3.f11;
uint8_t t2012 = (t2011 == 0);
if (!t2012) {
int32_t t2013 = v3.f7;
t2012 = (t2013 < 1);
}
uint8_t t2014 = t2012;
if (!t2014) {
int32_t t2015 = v3.f7;
t2014 = (t2015 > 3);
}
if (t2014) {
return ((E2){ .tag = 1 });
}
S_1_Battle__26 * t2016 = v0->f0;
tn_arr * t2017 = t2016->f1;
int64_t t2018 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2018 >= (uint64_t)t2017->len, 0)) tn_panic(1, 50331925, t2018, t2017->len);
S_1_BwPlan t2019 = ((S_1_BwPlan *)t2017->p)[t2018];
v4 = t2019;
int32_t t2020;
int32_t t2021 = v4.f3;
uint8_t t2022 = (t2021 >= 0);
switch (t2022) {
case INT64_C(1):
{
int32_t t2023 = v4.f7;
t2020 = t2023;
break;
}
default: {
t2020 = 0;
break;
}
}
v5 = t2020;
int32_t t2024 = v3.f6;
if ((t2024 == 1)) {
S_1_Battle__26 * t2025 = v0->f0;
S_3_Fix t2026 = t2025->f9;
S_0globals * t2027 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t2028 = t2027->f1;
int32_t t2029 = v3.f7;
int32_t t2030; if (__builtin_expect(__builtin_sub_overflow(t2029, 1, &t2030), 0)) tn_panic(217, 50331928, 0, 0);
int32_t t2031; if (__builtin_expect(__builtin_mul_overflow(t2030, 5, &t2031), 0)) tn_panic(217, 50331928, 0, 0);
int32_t t2032 = f__smithies_real_Fix_(v0, v1);
int32_t t2033; if (__builtin_expect(__builtin_add_overflow(t2031, t2032, &t2033), 0)) tn_panic(217, 50331928, 0, 0);
int64_t t2034 = (int64_t)t2033;
if (__builtin_expect((uint64_t)t2034 >= (uint64_t)t2028->len, 0)) tn_panic(1, 50331928, t2034, t2028->len);
int32_t t2035 = ((int32_t *)t2028->p)[t2034];
S_3_Fix t2036 = f_ratio_real(t2026, ((int64_t)t2035), INT64_C(40));
return ((E2){ .tag = 0, .v0_0 = ((S_2_Rank__32){ .f0 = 1, .f1 = v2, .f2 = t2036, .f3 = v5 }) });
}
int32_t t2037 = v3.f6;
if ((t2037 == 2)) {
int32_t t2038 = v3.f7;
S_3_Fix t2039 = f__worth_real_Fix_(v0, v1, v2, t2038);
return ((E2){ .tag = 0, .v0_0 = ((S_2_Rank__32){ .f0 = 1, .f1 = v2, .f2 = t2039, .f3 = v5 }) });
}
return ((E2){ .tag = 1 });
}
static E2 f__convert_rank_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2) {
S_1_BwSpot__7 v3;
S_3_Fix v4;
E2 v5;
S_1_Battle__26 * t2040 = v0->f0;
tn_arr * t2041 = t2040->f0;
int64_t t2042 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2042 >= (uint64_t)t2041->len, 0)) tn_panic(1, 50331946, t2042, t2041->len);
S_1_BwSpot__7 t2043 = ((S_1_BwSpot__7 *)t2041->p)[t2042];
v3 = t2043;
int32_t t2044 = v3.f11;
uint8_t t2045 = (t2044 == 0);
if (!t2045) {
int32_t t2046 = v3.f6;
t2045 = (t2046 < 1);
}
uint8_t t2047 = t2045;
if (!t2047) {
int32_t t2048 = v3.f6;
t2047 = (t2048 > 3);
}
if (t2047) {
return ((E2){ .tag = 1 });
}
int32_t t2049 = v3.f7;
S_3_Fix t2050 = f__worth_real_Fix_(v0, v1, v2, t2049);
v4 = t2050;
int32_t t2051;
int32_t t2052 = v3.f6;
uint8_t t2053 = (t2052 == 1);
switch (t2053) {
case INT64_C(1):
{
t2051 = 5;
break;
}
default: {
t2051 = 4;
break;
}
}
E2 t2054 = f__convert_to_real_Fix_(v0, v1, v2, t2051, v4);
v5 = t2054;
uint8_t t2055;
E2 t2056 = v5;
switch (t2056.tag) {
case INT64_C(0):
{
t2055 = 1;
break;
}
case INT64_C(1):
{
t2055 = 0;
break;
}
default: __builtin_unreachable();
}
if (t2055) {
return v5;
}
int32_t t2057;
int32_t t2058 = v3.f6;
uint8_t t2059 = (t2058 == 2);
switch (t2059) {
case INT64_C(1):
{
t2057 = 5;
break;
}
default: {
t2057 = 6;
break;
}
}
E2 t2060 = f__convert_to_real_Fix_(v0, v1, v2, t2057, v4);
return t2060;
}
static E2 f__fill_rank_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2) {
S_1_Battle__26 * v3;
S_1_Spread__36 v4;
uint8_t v5;
S_3_Fix v6;
int32_t v7;
int32_t v8;
int32_t v9;
S_3_Fix v10;
S_2_BwState__5 v11;
S_1_Battle__26 * t2061 = v0->f0;
v3 = t2061;
tn_arr * t2062 = v3->f0;
int64_t t2063 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2063 >= (uint64_t)t2062->len, 0)) tn_panic(1, 50331957, t2063, t2062->len);
int32_t t2064 = ((S_1_BwSpot__7 *)t2062->p)[t2063].f11;
if ((t2064 == 0)) {
return ((E2){ .tag = 1 });
}
S_1_Spread__36 t2065 = f_ways_to_enemies_real_Fix_(v3, v2, v1);
v4 = t2065;
S_3_Fix t2066 = v4.f0;
S_3_Fix t2067 = f_zero_real_Fix_(v3);
uint8_t t2068 = f____real(t2066, t2067);
uint8_t t2069 = t2068;
if (!t2069) {
S_3_Fix t2070 = v4.f1;
S_3_Fix t2071 = f_zero_real_Fix_(v3);
uint8_t t2072 = f____real(t2070, t2071);
t2069 = t2072;
}
if (t2069) {
return ((E2){ .tag = 1 });
}
S_2_BwMind__14 * t2073 = v0->f1;
int32_t t2074 = t2073->f23;
uint8_t t2075 = (t2074 == 1);
if (t2075) {
tn_arr * t2076 = v3->f1;
int64_t t2077 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2077 >= (uint64_t)t2076->len, 0)) tn_panic(1, 50331960, t2077, t2076->len);
int32_t t2078 = ((S_1_BwPlan *)t2076->p)[t2077].f1;
t2075 = (t2078 != 0);
}
v5 = t2075;
S_3_Fix t2079;
uint8_t t2080 = v5;
switch (t2080) {
case INT64_C(1):
{
S_3_Fix t2081 = v4.f1;
t2079 = t2081;
break;
}
default: {
S_3_Fix t2082 = v4.f0;
S_3_Fix t2083 = v4.f1;
S_3_Fix t2084 = f___real(t2082, t2083);
S_3_Fix t2085 = f_part_real(t2084, INT64_C(2));
t2079 = t2085;
break;
}
}
v6 = t2079;
v7 = 0;
tn_arr * t2086 = v3->f0;
int32_t t2087 = t2086->len;
int32_t t2088 = t2087;
tn_arr *r2089 = v3->f0; int64_t l2089 = r2089 ? r2089->len : 0; void *d2089 = r2089 ? r2089->p : 0;
tn_arr *r2090 = v0->f2; int64_t l2090 = r2090 ? r2090->len : 0; void *d2090 = r2090 ? r2090->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t2088, l2089) && tn_fits(INT64_C(0), 0, t2088, l2090), 1, 1.0)) {
for (v8 = 0; v8 < t2088; v8++) { 
int64_t t2092 = (int64_t)v8;
int32_t t2093 = ((S_1_BwSpot__7 *)d2089)[t2092].f5;
v9 = t2093;
uint8_t t2094 = (v9 == 0);
if (!t2094) {
uint8_t t2095 = f_ally_real_Fix_(v3, v9, v1);
t2094 = t2095;
}
if (t2094) {
continue;
}
S_3_Fix t2096 = f_distance_real_Fix_(v3, v2, v8);
v10 = t2096;
S_3_Fix t2097 = f_zero_real_Fix_(v3);
uint8_t t2098 = f___real_14(v10, t2097);
uint8_t t2099 = (!t2098);
if (t2099) {
uint8_t t2100 = f___real_14(v6, v10);
t2099 = (!t2100);
}
if (t2099) {
int64_t t2101 = (int64_t)v8;
S_3_Fix t2102 = ((S_2_BwState__5 *)d2090)[t2101].f0;
int32_t t2103 = f__whole_real_Fix_(t2102);
int32_t t2104; if (__builtin_expect(__builtin_add_overflow(v7, t2103, &t2104), 0)) tn_panic(217, 50331967, 0, 0);
v7 = t2104;
}
}
} else {
for (v8 = 0; v8 < t2088; v8++) { 
tn_arr * t2106 = v3->f0;
int64_t t2107 = (int64_t)v8;
if (__builtin_expect((uint64_t)t2107 >= (uint64_t)t2106->len, 0)) tn_panic(1, 50331964, t2107, t2106->len);
int32_t t2108 = ((S_1_BwSpot__7 *)t2106->p)[t2107].f5;
v9 = t2108;
uint8_t t2109 = (v9 == 0);
if (!t2109) {
uint8_t t2110 = f_ally_real_Fix_(v3, v9, v1);
t2109 = t2110;
}
if (t2109) {
continue;
}
S_3_Fix t2111 = f_distance_real_Fix_(v3, v2, v8);
v10 = t2111;
S_3_Fix t2112 = f_zero_real_Fix_(v3);
uint8_t t2113 = f___real_14(v10, t2112);
uint8_t t2114 = (!t2113);
if (t2114) {
uint8_t t2115 = f___real_14(v6, v10);
t2114 = (!t2115);
}
if (t2114) {
tn_arr * t2116 = v0->f2;
int64_t t2117 = (int64_t)v8;
if (__builtin_expect((uint64_t)t2117 >= (uint64_t)t2116->len, 0)) tn_panic(1, 50331967, t2117, t2116->len);
S_3_Fix t2118 = ((S_2_BwState__5 *)t2116->p)[t2117].f0;
int32_t t2119 = f__whole_real_Fix_(t2118);
int32_t t2120; if (__builtin_expect(__builtin_add_overflow(v7, t2119, &t2120), 0)) tn_panic(217, 50331967, 0, 0);
v7 = t2120;
}
}

}

tn_arr * t2121 = v0->f2;
int64_t t2122 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2122 >= (uint64_t)t2121->len, 0)) tn_panic(1, 50331969, t2122, t2121->len);
S_2_BwState__5 t2123 = ((S_2_BwState__5 *)t2121->p)[t2122];
v11 = t2123;
S_3_Fix t2124;
uint8_t t2125 = v5;
switch (t2125) {
case INT64_C(1):
{
S_3_Fix t2126 = v4.f0;
t2124 = t2126;
break;
}
default: {
t2124 = v6;
break;
}
}
S_3_Fix t2127 = v11.f0;
int32_t t2128 = f__whole_real_Fix_(t2127);
int32_t t2129; if (__builtin_expect(__builtin_sub_overflow(v7, t2128, &t2129), 0)) tn_panic(217, 50331970, 0, 0);
int32_t t2130 = v11.f7;
int32_t t2131; if (__builtin_expect(__builtin_sub_overflow(t2129, t2130, &t2131), 0)) tn_panic(217, 50331970, 0, 0);
return ((E2){ .tag = 0, .v0_0 = ((S_2_Rank__32){ .f0 = 2, .f1 = v2, .f2 = t2124, .f3 = t2131 }) });
}
static E2 f__target_rank_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2, int32_t v3) {
S_1_Battle__26 * v4;
S_2_Rank__32 v5;
S_2_Rank__32 v6;
S_3_Fix v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
S_3_Fix v13;
S_2_Hill__39 v14;
S_3_Fix v15;
S_3_Fix v16;
S_1_Battle__26 * t2132 = v0->f0;
v4 = t2132;
S_2_BwMind__14 * t2133 = v0->f1;
int32_t t2134 = t2133->f22;
if ((t2134 == 1)) {
if ((v3 == 0)) {
S_2_BwMind__14 * t2135 = v0->f1;
int32_t t2136 = t2135->f25;
if ((v2 != t2136)) {
return ((E2){ .tag = 1 });
}
S_3_Fix t2137 = f_number_real_Fix_(v4, INT64_C(1000));
return ((E2){ .tag = 0, .v0_0 = ((S_2_Rank__32){ .f0 = 3, .f1 = v2, .f2 = t2137, .f3 = 5 }) });
}
uint8_t t2138 = (v3 == 1);
if (t2138) {
tn_arr * t2139 = v0->f8;
uint8_t t2140 = tn_index_i32(t2139, (int64_t)((int64_t)v2)) >= 0;
t2138 = t2140;
}
if (t2138) {
return ((E2){ .tag = 1 });
}
}
S_2_Rank__32 t2141;
E2 t2142 = f__attack_rank_real_Fix_(v0, v1, v2);
E2 t2143 = t2142;
switch (t2143.tag) {
case INT64_C(0):
{
v5 = t2143.v0_0;
t2141 = v5;
break;
}
case INT64_C(1):
{
return ((E2){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = t2141;
S_3_Fix t2144 = v6.f2;
v7 = t2144;
S_2_BwMind__14 * t2145 = v0->f1;
int32_t t2146 = t2145->f23;
uint8_t t2147 = (t2146 == 1);
if (t2147) {
tn_arr * t2148 = v4->f1;
int64_t t2149 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2149 >= (uint64_t)t2148->len, 0)) tn_panic(1, 50331881, t2149, t2148->len);
int32_t t2150 = ((S_1_BwPlan *)t2148->p)[t2149].f1;
t2147 = (t2150 != 0);
}
if (t2147) {
int32_t t2151 = f_count_objectives_real_Fix_(v4, (-1));
v8 = t2151;
int32_t t2152 = v4->f8;
int32_t t2153 = f_count_objectives_real_Fix_(v4, t2152);
v9 = t2153;
int32_t t2154; if (__builtin_expect(__builtin_sub_overflow(v8, v9, &t2154), 0)) tn_panic(217, 50331885, 0, 0);
int32_t t2155 = f_count_objectives_real_Fix_(v4, 0);
int32_t t2156; if (__builtin_expect(__builtin_sub_overflow(t2154, t2155, &t2156), 0)) tn_panic(217, 50331885, 0, 0);
v10 = t2156;
int32_t t2157 = v10 > v9 ? v10 : v9;
v11 = t2157;
int32_t t2158; if (__builtin_expect(__builtin_sub_overflow(v8, v11, &t2158), 0)) tn_panic(217, 50331887, 0, 0);
v12 = t2158;
S_3_Fix t2159;
uint8_t t2160 = (v12 > 0);
switch (t2160) {
case INT64_C(1):
{
int64_t t2161 = (((int64_t)v9) - ((int64_t)v10));
int64_t t2162 = t2161 < 0 ? -t2161 : t2161;
S_3_Fix t2163 = f_number_real_Fix_(v4, (((int64_t)v11) + t2162));
S_3_Fix t2164 = f_part_real(t2163, ((int64_t)v12));
t2159 = t2164;
break;
}
default: {
S_3_Fix t2165 = f_endless_real_Fix_(v4);
S_3_Fix t2166 = f_part_real(t2165, INT64_C(1024));
t2159 = t2166;
break;
}
}
v13 = t2159;
S_3_Fix t2167 = f__absolute_real_Fix_(v4, v7);
S_3_Fix t2168 = v4->f9;
S_3_Fix t2169 = f_ratio_real(t2168, INT64_C(1), INT64_C(5));
S_3_Fix t2170 = f___real(t2169, v13);
S_3_Fix t2171 = f___real_11(t2167, t2170);
S_3_Fix t2172 = f___real(v7, t2171);
v7 = t2172;
} else {
S_2_BwMind__14 * t2173 = v0->f1;
int32_t t2174 = t2173->f23;
uint8_t t2175 = (t2174 == 2);
if (t2175) {
tn_arr * t2176 = v4->f1;
int64_t t2177 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2177 >= (uint64_t)t2176->len, 0)) tn_panic(1, 50331890, t2177, t2176->len);
int32_t t2178 = ((S_1_BwPlan *)t2176->p)[t2177].f2;
t2175 = (t2178 != 0);
}
if (t2175) {
S_2_Hill__39 t2179 = f__hill_real_Fix_(v0, v1);
v14 = t2179;
S_2_BwMind__14 * t2180 = v0->f1;
S_3_Fix t2181 = t2180->f13;
S_3_Fix t2182 = f_number_real_Fix_(v4, INT64_C(1));
S_3_Fix t2183 = f_most_real_Fix_(t2181, t2182);
v15 = t2183;
S_3_Fix t2184 = f_number_real_Fix_(v4, INT64_C(1));
S_3_Fix t2185 = v14.f1;
S_2_BwMind__14 * t2186 = v0->f1;
int32_t t2187 = t2186->f28;
int64_t t2188 = INT64_C(1);
int64_t t2189 = ((int64_t)t2187);
int64_t t2190 = t2189 > t2188 ? t2189 : t2188;
S_3_Fix t2191 = f_times_real(v15, t2190);
S_3_Fix t2192 = f___real_12(t2185, t2191);
S_3_Fix t2193 = f___real_10(t2184, t2192);
v16 = t2193;
S_3_Fix t2194 = f_zero_real_Fix_(v4);
S_3_Fix t2195 = f_most_real_Fix_(t2194, v7);
S_3_Fix t2196 = f_number_real_Fix_(v4, INT64_C(200));
S_3_Fix t2197 = f___real_11(t2196, v16);
S_3_Fix t2198 = v14.f0;
S_3_Fix t2199 = v14.f2;
S_3_Fix t2200 = f___real_10(t2198, t2199);
S_3_Fix t2201 = f__absolute_real_Fix_(v4, t2200);
S_3_Fix t2202 = f___real_11(t2197, t2201);
S_3_Fix t2203 = f___real(t2195, t2202);
v7 = t2203;
}
}
int32_t t2204 = v6.f0;
int32_t t2205 = v6.f3;
return ((E2){ .tag = 0, .v0_0 = ((S_2_Rank__32){ .f0 = t2204, .f1 = v2, .f2 = v7, .f3 = t2205 }) });
}
static int32_t f__whole_real_Fix_(S_3_Fix v0) {
int64_t t2206 = f_cut_real(v0);
if (__builtin_expect((int32_t)t2206 != t2206, 0)) tn_panic(17, 50331755, t2206, 4);
return ((int32_t)t2206);
}
static inline S_3_Fix f__counter_attack_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2) {
S_1_Battle__26 * v3;
S_1_Spread__36 v4;
S_3_Fix v5;
S_3_Fix v6;
int32_t v7;
int32_t v8;
S_3_Fix v9;
S_1_Battle__26 * t2207 = v0->f0;
v3 = t2207;
S_1_Spread__36 t2208 = f_ways_to_own_real_Fix_(v3, v2, v1);
v4 = t2208;
S_3_Fix t2209 = v4.f0;
S_3_Fix t2210 = v4.f1;
S_3_Fix t2211 = f___real(t2209, t2210);
S_3_Fix t2212 = f_part_real(t2211, INT64_C(2));
S_2_BwMind__14 * t2213 = v0->f1;
S_3_Fix t2214 = t2213->f2;
S_3_Fix t2215 = f___real_11(t2212, t2214);
v5 = t2215;
S_3_Fix t2216 = f_zero_real_Fix_(v3);
v6 = t2216;
tn_arr * t2217 = v3->f0;
int32_t t2218 = t2217->len;
int32_t t2219 = t2218;
tn_arr *r2220 = v3->f0; int64_t l2220 = r2220 ? r2220->len : 0; void *d2220 = r2220 ? r2220->p : 0;
tn_arr *r2221 = v0->f2; int64_t l2221 = r2221 ? r2221->len : 0; void *d2221 = r2221 ? r2221->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t2219, l2220) && tn_fits(INT64_C(0), 0, t2219, l2221), 1, 1.0)) {
for (v7 = 0; v7 < t2219; v7++) { 
int64_t t2223 = (int64_t)v7;
int32_t t2224 = ((S_1_BwSpot__7 *)d2220)[t2223].f5;
v8 = t2224;
uint8_t t2225 = (v8 == 0);
if (!t2225) {
uint8_t t2226 = f_ally_real_Fix_(v3, v8, v1);
t2225 = t2226;
}
if (t2225) {
continue;
}
S_3_Fix t2227 = f_distance_real_Fix_(v3, v2, v7);
v9 = t2227;
S_3_Fix t2228 = f_zero_real_Fix_(v3);
uint8_t t2229 = f___real_14(v9, t2228);
uint8_t t2230 = (!t2229);
if (t2230) {
uint8_t t2231 = f___real_14(v5, v9);
t2230 = (!t2231);
}
if (t2230) {
int64_t t2232 = (int64_t)v7;
S_3_Fix t2233 = ((S_2_BwState__5 *)d2221)[t2232].f0;
S_3_Fix t2234 = f___real(v6, t2233);
v6 = t2234;
}
}
} else {
for (v7 = 0; v7 < t2219; v7++) { 
tn_arr * t2236 = v3->f0;
int64_t t2237 = (int64_t)v7;
if (__builtin_expect((uint64_t)t2237 >= (uint64_t)t2236->len, 0)) tn_panic(1, 50331784, t2237, t2236->len);
int32_t t2238 = ((S_1_BwSpot__7 *)t2236->p)[t2237].f5;
v8 = t2238;
uint8_t t2239 = (v8 == 0);
if (!t2239) {
uint8_t t2240 = f_ally_real_Fix_(v3, v8, v1);
t2239 = t2240;
}
if (t2239) {
continue;
}
S_3_Fix t2241 = f_distance_real_Fix_(v3, v2, v7);
v9 = t2241;
S_3_Fix t2242 = f_zero_real_Fix_(v3);
uint8_t t2243 = f___real_14(v9, t2242);
uint8_t t2244 = (!t2243);
if (t2244) {
uint8_t t2245 = f___real_14(v5, v9);
t2244 = (!t2245);
}
if (t2244) {
tn_arr * t2246 = v0->f2;
int64_t t2247 = (int64_t)v7;
if (__builtin_expect((uint64_t)t2247 >= (uint64_t)t2246->len, 0)) tn_panic(1, 50331787, t2247, t2246->len);
S_3_Fix t2248 = ((S_2_BwState__5 *)t2246->p)[t2247].f0;
S_3_Fix t2249 = f___real(v6, t2248);
v6 = t2249;
}
}

}

return v6;
}
static int32_t f_ceiled_real_Fix_(S_3_Fix v0) {
S_3_Fix t2250 = f_from_steps_real(v0, INT64_C(65535));
S_3_Fix t2251 = f___real(v0, t2250);
int64_t t2252 = f_floored_real(t2251);
if (__builtin_expect((int32_t)t2252 != t2252, 0)) tn_panic(17, 33554526, t2252, 4);
return ((int32_t)t2252);
}
static int32_t f_count_objectives_real_Fix_(S_1_Battle__26 * v0, int32_t v1) {
int32_t v2;
int32_t v3;
v2 = 0;
tn_arr * t2253 = v0->f0;
int32_t t2254 = t2253->len;
int32_t t2255 = t2254;
tn_arr *r2256 = v0->f1; int64_t l2256 = r2256 ? r2256->len : 0; void *d2256 = r2256 ? r2256->p : 0;
tn_arr *r2257 = v0->f0; int64_t l2257 = r2257 ? r2257->len : 0; void *d2257 = r2257 ? r2257->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t2255, l2256) && tn_fits(INT64_C(0), 0, t2255, l2257) && tn_counts_in(v2, INT64_C(1), 0, t2255), 1, 1.0)) {
for (v3 = 0; v3 < t2255; v3++) { 
int64_t t2259 = (int64_t)v3;
int32_t t2260 = ((S_1_BwPlan *)d2256)[t2259].f1;
uint8_t t2261 = (t2260 != 0);
if (t2261) {
uint8_t t2262 = (v1 < 0);
if (!t2262) {
int64_t t2263 = (int64_t)v3;
int32_t t2264 = ((S_1_BwSpot__7 *)d2257)[t2263].f5;
t2262 = (t2264 == v1);
}
t2261 = t2262;
}
if (t2261) {
v2 = (v2 + 1);
}
}
} else {
for (v3 = 0; v3 < t2255; v3++) { 
tn_arr * t2266 = v0->f1;
int64_t t2267 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2267 >= (uint64_t)t2266->len, 0)) tn_panic(1, 33554717, t2267, t2266->len);
int32_t t2268 = ((S_1_BwPlan *)t2266->p)[t2267].f1;
uint8_t t2269 = (t2268 != 0);
if (t2269) {
uint8_t t2270 = (v1 < 0);
if (!t2270) {
tn_arr * t2271 = v0->f0;
int64_t t2272 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2272 >= (uint64_t)t2271->len, 0)) tn_panic(1, 33554717, t2272, t2271->len);
int32_t t2273 = ((S_1_BwSpot__7 *)t2271->p)[t2272].f5;
t2270 = (t2273 == v1);
}
t2269 = t2270;
}
if (t2269) {
int32_t t2274; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t2274), 0)) tn_panic(217, 33554717, 0, 0);
v2 = t2274;
}
}

}

return v2;
}
static uint8_t f_can_go_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2) {
uint8_t t2275 = (v1 != v2);
if (t2275) {
S_1_Ways__25 * t2276 = v0->f5;
tn_arr * t2277 = t2276->f1;
tn_arr * t2278 = v0->f0;
int32_t t2279 = t2278->len;
int32_t t2280; if (__builtin_expect(__builtin_mul_overflow(v1, t2279, &t2280), 0)) tn_panic(217, 33554543, 0, 0);
int32_t t2281; if (__builtin_expect(__builtin_add_overflow(t2280, v2, &t2281), 0)) tn_panic(217, 33554543, 0, 0);
int64_t t2282 = (int64_t)t2281;
if (__builtin_expect((uint64_t)t2282 >= (uint64_t)t2277->len, 0)) tn_panic(1, 33554543, t2282, t2277->len);
int32_t t2283 = ((tn_u8 *)t2277->p)[t2282];
t2275 = (t2283 != 0);
}
return t2275;
}
static int32_t f_dead_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
int32_t t2284 = f_losses_real_Fix_(v0, v1, v2, v3, v4, ((tn_enum *)&tags[1]));
return t2284;
}
static inline S_1_Spread__36 f_ways_to_enemies_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2) {
int32_t v3;
#if __SIZEOF_POINTER__ == 8
void * t2285 = tn_alloc(20);
#else
void * t2285 = tn_alloc(16);
#endif
*(void **)t2285 = (void *)f_ways_to_enemies_real_Fix__lambda;
*(S_1_Battle__26 * *)((char *)t2285 + 8) = v0;
#if __SIZEOF_POINTER__ == 8
*(int32_t *)((char *)t2285 + 16) = v2;
#else
*(int32_t *)((char *)t2285 + 12) = v2;
#endif
S_1_Spread__36 t2286 = f__ways_real_Fix_(v0, v1, t2285);
return t2286;
}
static uint8_t f__before_frost_real_Fix_(S_2_Think__27 * v0, S_2_Rank__32 v1, int32_t v2, int32_t v3) {
S_1_Battle__26 * v4;
S_2_BwMind__14 * v5;
S_3_Fix v6;
S_3_Fix v7;
S_1_Battle__26 * t2287 = v0->f0;
v4 = t2287;
S_2_BwMind__14 * t2288 = v0->f1;
v5 = t2288;
int32_t t2289 = v5->f22;
uint8_t t2290 = (t2289 != 2);
if (!t2290) {
S_3_Fix t2291 = f_zero_real_Fix_(v4);
S_3_Fix t2292 = v5->f8;
uint8_t t2293 = f___real_14(t2291, t2292);
t2290 = (!t2293);
}
if (t2290) {
return 1;
}
uint8_t t2294;
int32_t t2295 = v1.f0;
uint8_t t2296 = (t2295 == 3);
switch (t2296) {
case INT64_C(1):
{
int32_t t2297 = v5->f20;
t2294 = (t2297 == 0);
break;
}
default: {
int32_t t2298 = v5->f21;
t2294 = (t2298 == 0);
break;
}
}
if (t2294) {
return 1;
}
S_3_Fix t2299 = v4->f9;
S_3_Fix t2300 = v5->f8;
S_3_Fix t2301 = v4->f9;
S_3_Fix t2302 = v5->f8;
S_3_Fix t2303 = f___real_12(t2301, t2302);
int64_t t2304 = f_floored_real(t2303);
S_3_Fix t2305 = f_times_real(t2300, t2304);
S_3_Fix t2306 = f___real_10(t2299, t2305);
v6 = t2306;
S_3_Fix t2307 = v5->f9;
uint8_t t2308 = f___real_14(v6, t2307);
if (t2308) {
return 0;
}
int32_t t2309 = v1.f1;
S_3_Fix t2310 = f_distance_real_Fix_(v4, t2309, v2);
tn_arr * t2311 = v4->f3;
int32_t t2312 = v4->f8;
int64_t t2313 = (int64_t)t2312;
if (__builtin_expect((uint64_t)t2313 >= (uint64_t)t2311->len, 0)) tn_panic(1, 50332070, t2313, t2311->len);
S_3_Fix t2314 = ((S_1_BwSide__9 *)t2311->p)[t2313].f1;
S_3_Fix t2315 = f___real_12(t2310, t2314);
v7 = t2315;
S_3_Fix t2316 = v5->f8;
S_3_Fix t2317 = f___real_10(t2316, v6);
int32_t t2318 = v4->f8;
S_3_Fix t2319 = f_row_time_real_Fix_(v4, t2318);
int64_t t2320 = ((int64_t)v3);
int64_t t2321 = INT64_C(6);
S_3_Fix t2322 = f_times_real(t2319, (t2320 / t2321));
S_3_Fix t2323 = f___real(v7, t2322);
uint8_t t2324 = f___real_14(t2317, t2323);
return (!t2324);
}
static uint8_t f__goes_short_real_Fix_(S_2_Think__27 * v0, S_2_Rank__32 v1, int32_t v2) {
S_1_Battle__26 * v3;
S_2_Hill__39 v4;
S_3_Fix v5;
S_3_Fix v6;
S_1_Battle__26 * t2325 = v0->f0;
v3 = t2325;
uint8_t t2326 = (v2 <= 0);
if (!t2326) {
int32_t t2327 = v1.f0;
uint8_t t2328 = (t2327 == 0);
if (t2328) {
t2328 = (v2 < 5);
}
t2326 = t2328;
}
if (t2326) {
return 1;
}
S_2_BwMind__14 * t2329 = v0->f1;
int32_t t2330 = t2329->f23;
uint8_t t2331 = (t2330 != 2);
if (!t2331) {
tn_arr * t2332 = v3->f1;
int32_t t2333 = v1.f1;
int64_t t2334 = (int64_t)t2333;
if (__builtin_expect((uint64_t)t2334 >= (uint64_t)t2332->len, 0)) tn_panic(1, 50332078, t2334, t2332->len);
int32_t t2335 = ((S_1_BwPlan *)t2332->p)[t2334].f2;
t2331 = (t2335 == 0);
}
if (t2331) {
return 0;
}
int32_t t2336 = v3->f8;
S_2_Hill__39 t2337 = f__hill_real_Fix_(v0, t2336);
v4 = t2337;
S_3_Fix t2338 = v4.f0;
S_3_Fix t2339 = v4.f2;
S_3_Fix t2340 = f_least_real_Fix_(t2338, t2339);
v5 = t2340;
S_3_Fix t2341;
S_3_Fix t2342 = f_zero_real_Fix_(v3);
uint8_t t2343 = f___real_14(t2342, v5);
uint8_t t2344 = t2343;
switch (t2344) {
case INT64_C(1):
{
S_3_Fix t2345 = v4.f0;
S_3_Fix t2346 = v4.f2;
S_3_Fix t2347 = f___real_10(t2345, t2346);
S_3_Fix t2348 = f__absolute_real_Fix_(v3, t2347);
S_3_Fix t2349 = f___real_12(t2348, v5);
t2341 = t2349;
break;
}
default: {
S_3_Fix t2350 = f_endless_real_Fix_(v3);
t2341 = t2350;
break;
}
}
v6 = t2341;
S_3_Fix t2351 = v3->f9;
S_3_Fix t2352 = f_ratio_real(t2351, INT64_C(1), INT64_C(2));
uint8_t t2353 = f___real_14(v6, t2352);
uint8_t t2354 = (!t2353);
if (t2354) {
int32_t t2355 = v1.f3;
t2354 = (v2 < (t2355 / 3));
}
return t2354;
}
static int32_t f__covered_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2) {
int32_t v3;
S_1_BwGun__8 v4;
S_3_Fix v5;
S_3_Fix v6;
int32_t v7;
S_3_Flat__11 v8;
S_3_Flat__11 v9;
S_3_Fix v10;
int32_t v11;
S_3_Fix v12;
int32_t v13;
tn_arr * t2356 = v0->f0;
int32_t t2357 = t2356->len;
int32_t t2358; if (__builtin_expect(__builtin_mul_overflow(v1, t2357, &t2358), 0)) tn_panic(217, 33554560, 0, 0);
int32_t t2359; if (__builtin_expect(__builtin_add_overflow(t2358, v2, &t2359), 0)) tn_panic(217, 33554560, 0, 0);
v3 = t2359;
S_1_Ways__25 * t2360 = v0->f5;
tn_arr * t2361 = t2360->f4;
int64_t t2362 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2362 >= (uint64_t)t2361->len, 0)) tn_panic(1, 33554561, t2362, t2361->len);
int32_t t2363 = ((int32_t *)t2361->p)[t2362];
if ((t2363 >= 0)) {
S_1_Ways__25 * t2364 = v0->f5;
tn_arr * t2365 = t2364->f4;
int64_t t2366 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2366 >= (uint64_t)t2365->len, 0)) tn_panic(1, 33554561, t2366, t2365->len);
int32_t t2367 = ((int32_t *)t2365->p)[t2366];
return t2367;
}
tn_arr * t2368 = v0->f2;
int64_t t2369 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2369 >= (uint64_t)t2368->len, 0)) tn_panic(1, 33554562, t2369, t2368->len);
S_1_BwGun__8 t2370 = ((S_1_BwGun__8 *)t2368->p)[t2369];
v4 = t2370;
S_3_Fix t2371 = f_zero_real_Fix_(v0);
v5 = t2371;
S_3_Fix t2372 = v0->f9;
S_3_Fix t2373 = f_ratio_real(t2372, INT64_C(1), INT64_C(4));
v6 = t2373;
S_1_Ways__25 * t2374 = v0->f5;
tn_arr * t2375 = t2374->f2;
int64_t t2376 = (int64_t)v1;
if (__builtin_expect((uint64_t)t2376 >= (uint64_t)t2375->len, 0)) tn_panic(1, 33554565, t2376, t2375->len);
int32_t t2377 = ((int32_t *)t2375->p)[t2376];
int32_t t2378; if (__builtin_expect(__builtin_add_overflow(t2377, 1, &t2378), 0)) tn_panic(217, 33554565, 0, 0);
S_1_Ways__25 * t2379 = v0->f5;
tn_arr * t2380 = t2379->f2;
int32_t t2381; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t2381), 0)) tn_panic(217, 33554565, 0, 0);
int64_t t2382 = (int64_t)t2381;
if (__builtin_expect((uint64_t)t2382 >= (uint64_t)t2380->len, 0)) tn_panic(1, 33554565, t2382, t2380->len);
int32_t t2383 = ((int32_t *)t2380->p)[t2382];
int32_t t2384 = t2383;
{
for (v7 = t2378; v7 < t2384; v7++) { 
S_1_Ways__25 * t2386 = v0->f5;
tn_arr * t2387 = t2386->f3;
int64_t t2388 = ((int64_t)v7 - (int64_t)1);
if (__builtin_expect((uint64_t)t2388 >= (uint64_t)t2387->len, 0)) tn_panic(1, 33554566, t2388, t2387->len);
S_3_Flat__11 t2389 = ((S_3_Flat__11 *)t2387->p)[t2388];
v8 = t2389;
S_1_Ways__25 * t2390 = v0->f5;
tn_arr * t2391 = t2390->f3;
int64_t t2392 = (int64_t)v7;
if (__builtin_expect((uint64_t)t2392 >= (uint64_t)t2391->len, 0)) tn_panic(1, 33554567, t2392, t2391->len);
S_3_Flat__11 t2393 = ((S_3_Flat__11 *)t2391->p)[t2392];
v9 = t2393;
S_3_Fix t2394 = f__span_real_Fix_(v8, v9);
v10 = t2394;
S_3_Fix t2395 = f___real_12(v10, v6);
int64_t t2396 = f_cut_real(t2395);
if (__builtin_expect((int32_t)t2396 != t2396, 0)) tn_panic(17, 33554569, t2396, 4);
int32_t t2397 = ((int32_t)t2396);
int32_t t2398 = t2397 > 1 ? t2397 : 1;
v11 = t2398;
S_3_Fix t2399 = f_part_real(v10, ((int64_t)v11));
v12 = t2399;
int32_t t2400 = v11;
{
for (v13 = 0; v13 < t2400; v13++) { 
uint8_t t2402 = f__reaches_real_Fix_(v4, v8, v9, v13, v11);
if (t2402) {
S_3_Fix t2403 = f___real(v5, v12);
v5 = t2403;
}
}

}

}

}

S_1_Ways__25 * t2404 = v0->f5;
tn_arr * t2405 = t2404->f4;
int64_t t2406 = (int64_t)v3;
int64_t t2407 = f_steps_real(v5);
int64_t t2408 = INT64_C(2147483647);
int64_t t2409 = t2408 < t2407 ? t2408 : t2407;
if (__builtin_expect((int32_t)t2409 != t2409, 0)) tn_panic(17, 33554575, t2409, 4);
if (__builtin_expect((uint64_t)t2406 >= (uint64_t)t2405->len, 0)) tn_panic(1, 33554575, t2406, t2405->len);
((int32_t *)t2405->p)[t2406] = ((int32_t)t2409);
S_1_Ways__25 * t2410 = v0->f5;
tn_arr * t2411 = t2410->f4;
int64_t t2412 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2412 >= (uint64_t)t2411->len, 0)) tn_panic(1, 33554576, t2412, t2411->len);
int32_t t2413 = ((int32_t *)t2411->p)[t2412];
return t2413;
}
static inline S_3_Fix f__span_real_Fix_(S_3_Flat__11 v0, S_3_Flat__11 v1) {
S_3_Fix v2;
S_3_Fix v3;
S_3_Fix t2414 = v1.f0;
S_3_Fix t2415 = v0.f0;
S_3_Fix t2416 = f___real_10(t2414, t2415);
v2 = t2416;
S_3_Fix t2417 = v1.f1;
S_3_Fix t2418 = v0.f1;
S_3_Fix t2419 = f___real_10(t2417, t2418);
v3 = t2419;
S_3_Fix t2420 = f___real_11(v2, v2);
S_3_Fix t2421 = f___real_11(v3, v3);
S_3_Fix t2422 = f___real(t2420, t2421);
S_3_Fix t2423 = f_root_real(t2422);
return t2423;
}
static uint8_t f__reaches_real_Fix_(S_1_BwGun__8 v0, S_3_Flat__11 v1, S_3_Flat__11 v2, int32_t v3, int32_t v4) {
S_3_Fix v5;
S_3_Fix v6;
S_3_Fix v7;
S_3_Fix t2424 = v1.f0;
S_3_Fix t2425 = f_whole_real(t2424, ((int64_t)v3));
S_3_Fix t2426 = f_part_real(t2425, ((int64_t)v4));
v5 = t2426;
S_3_Fix t2427 = v1.f0;
S_3_Fix t2428 = v2.f0;
S_3_Fix t2429 = v1.f0;
S_3_Fix t2430 = f___real_10(t2428, t2429);
S_3_Fix t2431 = f___real_11(t2430, v5);
S_3_Fix t2432 = f___real(t2427, t2431);
S_3_Fix t2433 = v0.f0;
S_3_Fix t2434 = f___real_10(t2432, t2433);
v6 = t2434;
S_3_Fix t2435 = v1.f1;
S_3_Fix t2436 = v2.f1;
S_3_Fix t2437 = v1.f1;
S_3_Fix t2438 = f___real_10(t2436, t2437);
S_3_Fix t2439 = f___real_11(t2438, v5);
S_3_Fix t2440 = f___real(t2435, t2439);
S_3_Fix t2441 = v0.f1;
S_3_Fix t2442 = f___real_10(t2440, t2441);
v7 = t2442;
S_3_Fix t2443 = v0.f2;
S_3_Fix t2444 = v0.f2;
S_3_Fix t2445 = f___real_11(t2443, t2444);
S_3_Fix t2446 = f___real_11(v6, v6);
S_3_Fix t2447 = f___real_11(v7, v7);
S_3_Fix t2448 = f___real(t2446, t2447);
uint8_t t2449 = f___real_14(t2445, t2448);
return (!t2449);
}
static inline S_3_Float f_distance_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2) {
int32_t v3;
tn_arr * t2450 = v0->f0;
int32_t t2451 = t2450->len;
v3 = t2451;
uint8_t t2452 = (v1 < 0);
if (!t2452) {
t2452 = (v2 < 0);
}
uint8_t t2453 = t2452;
if (!t2453) {
t2453 = (v1 >= v3);
}
uint8_t t2454 = t2453;
if (!t2454) {
t2454 = (v2 >= v3);
}
if (t2454) {
S_3_Float t2455 = f_number_real_Float_(v0, INT64_C(-1));
return t2455;
}
S_3_Float t2456;
uint8_t t2457 = (v1 == v2);
switch (t2457) {
case INT64_C(1):
{
S_3_Float t2458 = f_zero_real_Float_(v0);
t2456 = t2458;
break;
}
default: {
S_1_Ways__28 * t2459 = v0->f5;
tn_arr * t2460 = t2459->f0;
int32_t t2461; if (__builtin_expect(__builtin_mul_overflow(v1, v3, &t2461), 0)) tn_panic(217, 33554540, 0, 0);
int32_t t2462; if (__builtin_expect(__builtin_add_overflow(t2461, v2, &t2462), 0)) tn_panic(217, 33554540, 0, 0);
int64_t t2463 = (int64_t)t2462;
if (__builtin_expect((uint64_t)t2463 >= (uint64_t)t2460->len, 0)) tn_panic(1, 33554540, t2463, t2460->len);
S_3_Float t2464 = ((S_3_Float *)t2460->p)[t2463];
t2456 = t2464;
break;
}
}
return t2456;
}
static uint8_t f_upgrades_real_Float_(S_1_Battle__29 * v0, int32_t v1) {
int32_t v2;
tn_arr * t2465 = v0->f0;
int32_t t2466 = t2465->len;
int32_t t2467 = t2466;
tn_arr *r2468 = v0->f0; int64_t l2468 = r2468 ? r2468->len : 0; void *d2468 = r2468 ? r2468->p : 0;
tn_arr *r2469 = v0->f1; int64_t l2469 = r2469 ? r2469->len : 0; void *d2469 = r2469 ? r2469->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t2467, l2468) && tn_fits(INT64_C(0), 0, t2467, l2469), 1, 1.0)) {
for (v2 = 0; v2 < t2467; v2++) { 
int64_t t2471 = (int64_t)v2;
int32_t t2472 = ((S_1_BwSpot__17 *)d2468)[t2471].f5;
uint8_t t2473 = (t2472 == v1);
if (t2473) {
int64_t t2474 = (int64_t)v2;
int32_t t2475 = ((S_1_BwPlan *)d2469)[t2474].f0;
t2473 = (t2475 != 0);
}
if (t2473) {
return 1;
}
}
} else {
for (v2 = 0; v2 < t2467; v2++) { 
tn_arr * t2477 = v0->f0;
int64_t t2478 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2478 >= (uint64_t)t2477->len, 0)) tn_panic(1, 33554709, t2478, t2477->len);
int32_t t2479 = ((S_1_BwSpot__17 *)t2477->p)[t2478].f5;
uint8_t t2480 = (t2479 == v1);
if (t2480) {
tn_arr * t2481 = v0->f1;
int64_t t2482 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2482 >= (uint64_t)t2481->len, 0)) tn_panic(1, 33554709, t2482, t2481->len);
int32_t t2483 = ((S_1_BwPlan *)t2481->p)[t2482].f0;
t2480 = (t2483 != 0);
}
if (t2480) {
return 1;
}
}

}

return 0;
}
static E3 f__defense_rank_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2, int32_t v3) {
S_1_Battle__29 * v4;
S_2_BwState__15 v5;
S_2_Rank__34 v6;
S_2_Rank__34 v7;
int32_t v8;
S_3_Float v9;
S_1_Battle__29 * t2484 = v0->f0;
v4 = t2484;
tn_arr * t2485 = v0->f2;
int64_t t2486 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2486 >= (uint64_t)t2485->len, 0)) tn_panic(1, 50331914, t2486, t2485->len);
S_2_BwState__15 t2487 = ((S_2_BwState__15 *)t2485->p)[t2486];
v5 = t2487;
int32_t t2488 = v5.f8;
uint8_t t2489 = (t2488 < 0);
if (!t2489) {
int32_t t2490 = v5.f8;
uint8_t t2491 = f__can_defend_real_Float_(v0, v1, v2, t2490);
t2489 = (!t2491);
}
if (t2489) {
return ((E3){ .tag = 1 });
}
S_2_Rank__34 t2492;
int32_t t2493 = v5.f8;
E3 t2494 = f__target_rank_real_Float_(v0, t2493, v2, v3);
E3 t2495 = t2494;
switch (t2495.tag) {
case INT64_C(0):
{
v6 = t2495.v0_0;
t2492 = v6;
break;
}
case INT64_C(1):
{
return ((E3){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v7 = t2492;
int32_t t2496;
int32_t t2497 = v5.f8;
int32_t t2498 = v4->f7;
uint8_t t2499 = (t2497 < t2498);
switch (t2499) {
case INT64_C(1):
{
tn_arr * t2500 = v0->f3;
int32_t t2501 = v4->f7;
int32_t t2502; if (__builtin_expect(__builtin_mul_overflow(v2, t2501, &t2502), 0)) tn_panic(217, 50331917, 0, 0);
int32_t t2503 = v5.f8;
int32_t t2504; if (__builtin_expect(__builtin_add_overflow(t2502, t2503, &t2504), 0)) tn_panic(217, 50331917, 0, 0);
int64_t t2505 = (int64_t)t2504;
if (__builtin_expect((uint64_t)t2505 >= (uint64_t)t2500->len, 0)) tn_panic(1, 50331917, t2505, t2500->len);
int32_t t2506 = ((int32_t *)t2500->p)[t2505];
t2496 = t2506;
break;
}
default: {
t2496 = 0;
break;
}
}
v8 = t2496;
S_3_Float t2507 = f_number_real_Float_(v4, ((int64_t)v8));
tn_arr * t2508 = v4->f3;
int32_t t2509 = v5.f8;
int64_t t2510 = (int64_t)t2509;
if (__builtin_expect((uint64_t)t2510 >= (uint64_t)t2508->len, 0)) tn_panic(1, 50331918, t2510, t2508->len);
S_3_Float t2511 = ((S_1_BwSide__19 *)t2508->p)[t2510].f0;
S_3_Float t2512 = f___real_21(t2507, t2511);
S_3_Float t2513 = v5.f0;
int32_t t2514 = v5.f7;
S_3_Float t2515 = f_number_real_Float_(v4, ((int64_t)t2514));
S_3_Float t2516 = f___real_19(t2513, t2515);
tn_arr * t2517 = v4->f0;
int64_t t2518 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2518 >= (uint64_t)t2517->len, 0)) tn_panic(1, 50331918, t2518, t2517->len);
S_3_Float t2519 = ((S_1_BwSpot__17 *)t2517->p)[t2518].f0;
S_3_Float t2520 = f___real_21(t2516, t2519);
S_3_Float t2521 = f___real_20(t2512, t2520);
S_3_Float t2522 = f_number_real_Float_(v4, INT64_C(5));
S_3_Float t2523 = f___real_19(t2521, t2522);
v9 = t2523;
S_3_Float t2524 = v7.f2;
int32_t t2525 = f_ceiled_real_Float_(v9);
return ((E3){ .tag = 0, .v0_0 = ((S_2_Rank__34){ .f0 = 0, .f1 = v2, .f2 = t2524, .f3 = t2525 }) });
}
static void f__add_real_Float_(tn_arr * v0, E3 v1) {
S_2_Rank__34 v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
E3 t2526 = v1;
switch (t2526.tag) {
case INT64_C(0):
{
v2 = t2526.v0_0;
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_2_Rank__34), ks);
((S_2_Rank__34 *)v0->p)[v0->len++] = v2;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
static E3 f__upgrade_rank_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2) {
S_1_BwSpot__17 v3;
S_1_BwPlan v4;
int32_t v5;
S_1_Battle__29 * t2527 = v0->f0;
tn_arr * t2528 = t2527->f0;
int64_t t2529 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2529 >= (uint64_t)t2528->len, 0)) tn_panic(1, 50331923, t2529, t2528->len);
S_1_BwSpot__17 t2530 = ((S_1_BwSpot__17 *)t2528->p)[t2529];
v3 = t2530;
int32_t t2531 = v3.f11;
uint8_t t2532 = (t2531 == 0);
if (!t2532) {
int32_t t2533 = v3.f7;
t2532 = (t2533 < 1);
}
uint8_t t2534 = t2532;
if (!t2534) {
int32_t t2535 = v3.f7;
t2534 = (t2535 > 3);
}
if (t2534) {
return ((E3){ .tag = 1 });
}
S_1_Battle__29 * t2536 = v0->f0;
tn_arr * t2537 = t2536->f1;
int64_t t2538 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2538 >= (uint64_t)t2537->len, 0)) tn_panic(1, 50331925, t2538, t2537->len);
S_1_BwPlan t2539 = ((S_1_BwPlan *)t2537->p)[t2538];
v4 = t2539;
int32_t t2540;
int32_t t2541 = v4.f3;
uint8_t t2542 = (t2541 >= 0);
switch (t2542) {
case INT64_C(1):
{
int32_t t2543 = v4.f7;
t2540 = t2543;
break;
}
default: {
t2540 = 0;
break;
}
}
v5 = t2540;
int32_t t2544 = v3.f6;
if ((t2544 == 1)) {
S_1_Battle__29 * t2545 = v0->f0;
S_3_Float t2546 = t2545->f9;
S_0globals * t2547 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t2548 = t2547->f1;
int32_t t2549 = v3.f7;
int32_t t2550; if (__builtin_expect(__builtin_sub_overflow(t2549, 1, &t2550), 0)) tn_panic(217, 50331928, 0, 0);
int32_t t2551; if (__builtin_expect(__builtin_mul_overflow(t2550, 5, &t2551), 0)) tn_panic(217, 50331928, 0, 0);
int32_t t2552 = f__smithies_real_Float_(v0, v1);
int32_t t2553; if (__builtin_expect(__builtin_add_overflow(t2551, t2552, &t2553), 0)) tn_panic(217, 50331928, 0, 0);
int64_t t2554 = (int64_t)t2553;
if (__builtin_expect((uint64_t)t2554 >= (uint64_t)t2548->len, 0)) tn_panic(1, 50331928, t2554, t2548->len);
int32_t t2555 = ((int32_t *)t2548->p)[t2554];
S_3_Float t2556 = f_ratio_real_88(t2546, ((int64_t)t2555), INT64_C(40));
return ((E3){ .tag = 0, .v0_0 = ((S_2_Rank__34){ .f0 = 1, .f1 = v2, .f2 = t2556, .f3 = v5 }) });
}
int32_t t2557 = v3.f6;
if ((t2557 == 2)) {
int32_t t2558 = v3.f7;
S_3_Float t2559 = f__worth_real_Float_(v0, v1, v2, t2558);
return ((E3){ .tag = 0, .v0_0 = ((S_2_Rank__34){ .f0 = 1, .f1 = v2, .f2 = t2559, .f3 = v5 }) });
}
return ((E3){ .tag = 1 });
}
static E3 f__convert_rank_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2) {
S_1_BwSpot__17 v3;
S_3_Float v4;
E3 v5;
S_1_Battle__29 * t2560 = v0->f0;
tn_arr * t2561 = t2560->f0;
int64_t t2562 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2562 >= (uint64_t)t2561->len, 0)) tn_panic(1, 50331946, t2562, t2561->len);
S_1_BwSpot__17 t2563 = ((S_1_BwSpot__17 *)t2561->p)[t2562];
v3 = t2563;
int32_t t2564 = v3.f11;
uint8_t t2565 = (t2564 == 0);
if (!t2565) {
int32_t t2566 = v3.f6;
t2565 = (t2566 < 1);
}
uint8_t t2567 = t2565;
if (!t2567) {
int32_t t2568 = v3.f6;
t2567 = (t2568 > 3);
}
if (t2567) {
return ((E3){ .tag = 1 });
}
int32_t t2569 = v3.f7;
S_3_Float t2570 = f__worth_real_Float_(v0, v1, v2, t2569);
v4 = t2570;
int32_t t2571;
int32_t t2572 = v3.f6;
uint8_t t2573 = (t2572 == 1);
switch (t2573) {
case INT64_C(1):
{
t2571 = 5;
break;
}
default: {
t2571 = 4;
break;
}
}
E3 t2574 = f__convert_to_real_Float_(v0, v1, v2, t2571, v4);
v5 = t2574;
uint8_t t2575;
E3 t2576 = v5;
switch (t2576.tag) {
case INT64_C(0):
{
t2575 = 1;
break;
}
case INT64_C(1):
{
t2575 = 0;
break;
}
default: __builtin_unreachable();
}
if (t2575) {
return v5;
}
int32_t t2577;
int32_t t2578 = v3.f6;
uint8_t t2579 = (t2578 == 2);
switch (t2579) {
case INT64_C(1):
{
t2577 = 5;
break;
}
default: {
t2577 = 6;
break;
}
}
E3 t2580 = f__convert_to_real_Float_(v0, v1, v2, t2577, v4);
return t2580;
}
static E3 f__fill_rank_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2) {
S_1_Battle__29 * v3;
S_1_Spread__38 v4;
uint8_t v5;
S_3_Float v6;
int32_t v7;
int32_t v8;
int32_t v9;
S_3_Float v10;
S_2_BwState__15 v11;
S_1_Battle__29 * t2581 = v0->f0;
v3 = t2581;
tn_arr * t2582 = v3->f0;
int64_t t2583 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2583 >= (uint64_t)t2582->len, 0)) tn_panic(1, 50331957, t2583, t2582->len);
int32_t t2584 = ((S_1_BwSpot__17 *)t2582->p)[t2583].f11;
if ((t2584 == 0)) {
return ((E3){ .tag = 1 });
}
S_1_Spread__38 t2585 = f_ways_to_enemies_real_Float_(v3, v2, v1);
v4 = t2585;
S_3_Float t2586 = v4.f0;
S_3_Float t2587 = f_zero_real_Float_(v3);
uint8_t t2588 = f____real_23(t2586, t2587);
uint8_t t2589 = t2588;
if (!t2589) {
S_3_Float t2590 = v4.f1;
S_3_Float t2591 = f_zero_real_Float_(v3);
uint8_t t2592 = f____real_23(t2590, t2591);
t2589 = t2592;
}
if (t2589) {
return ((E3){ .tag = 1 });
}
S_2_BwMind__24 * t2593 = v0->f1;
int32_t t2594 = t2593->f23;
uint8_t t2595 = (t2594 == 1);
if (t2595) {
tn_arr * t2596 = v3->f1;
int64_t t2597 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2597 >= (uint64_t)t2596->len, 0)) tn_panic(1, 50331960, t2597, t2596->len);
int32_t t2598 = ((S_1_BwPlan *)t2596->p)[t2597].f1;
t2595 = (t2598 != 0);
}
v5 = t2595;
S_3_Float t2599;
uint8_t t2600 = v5;
switch (t2600) {
case INT64_C(1):
{
S_3_Float t2601 = v4.f1;
t2599 = t2601;
break;
}
default: {
S_3_Float t2602 = v4.f0;
S_3_Float t2603 = v4.f1;
S_3_Float t2604 = f___real_19(t2602, t2603);
S_3_Float t2605 = f_part_real_82(t2604, INT64_C(2));
t2599 = t2605;
break;
}
}
v6 = t2599;
v7 = 0;
tn_arr * t2606 = v3->f0;
int32_t t2607 = t2606->len;
int32_t t2608 = t2607;
tn_arr *r2609 = v3->f0; int64_t l2609 = r2609 ? r2609->len : 0; void *d2609 = r2609 ? r2609->p : 0;
tn_arr *r2610 = v0->f2; int64_t l2610 = r2610 ? r2610->len : 0; void *d2610 = r2610 ? r2610->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t2608, l2609) && tn_fits(INT64_C(0), 0, t2608, l2610), 1, 1.0)) {
for (v8 = 0; v8 < t2608; v8++) { 
int64_t t2612 = (int64_t)v8;
int32_t t2613 = ((S_1_BwSpot__17 *)d2609)[t2612].f5;
v9 = t2613;
uint8_t t2614 = (v9 == 0);
if (!t2614) {
uint8_t t2615 = f_ally_real_Float_(v3, v9, v1);
t2614 = t2615;
}
if (t2614) {
continue;
}
S_3_Float t2616 = f_distance_real_Float_(v3, v2, v8);
v10 = t2616;
S_3_Float t2617 = f_zero_real_Float_(v3);
uint8_t t2618 = f___real_24(v10, t2617);
uint8_t t2619 = (!t2618);
if (t2619) {
uint8_t t2620 = f___real_24(v6, v10);
t2619 = (!t2620);
}
if (t2619) {
int64_t t2621 = (int64_t)v8;
S_3_Float t2622 = ((S_2_BwState__15 *)d2610)[t2621].f0;
int32_t t2623 = f__whole_real_Float_(t2622);
int32_t t2624; if (__builtin_expect(__builtin_add_overflow(v7, t2623, &t2624), 0)) tn_panic(217, 50331967, 0, 0);
v7 = t2624;
}
}
} else {
for (v8 = 0; v8 < t2608; v8++) { 
tn_arr * t2626 = v3->f0;
int64_t t2627 = (int64_t)v8;
if (__builtin_expect((uint64_t)t2627 >= (uint64_t)t2626->len, 0)) tn_panic(1, 50331964, t2627, t2626->len);
int32_t t2628 = ((S_1_BwSpot__17 *)t2626->p)[t2627].f5;
v9 = t2628;
uint8_t t2629 = (v9 == 0);
if (!t2629) {
uint8_t t2630 = f_ally_real_Float_(v3, v9, v1);
t2629 = t2630;
}
if (t2629) {
continue;
}
S_3_Float t2631 = f_distance_real_Float_(v3, v2, v8);
v10 = t2631;
S_3_Float t2632 = f_zero_real_Float_(v3);
uint8_t t2633 = f___real_24(v10, t2632);
uint8_t t2634 = (!t2633);
if (t2634) {
uint8_t t2635 = f___real_24(v6, v10);
t2634 = (!t2635);
}
if (t2634) {
tn_arr * t2636 = v0->f2;
int64_t t2637 = (int64_t)v8;
if (__builtin_expect((uint64_t)t2637 >= (uint64_t)t2636->len, 0)) tn_panic(1, 50331967, t2637, t2636->len);
S_3_Float t2638 = ((S_2_BwState__15 *)t2636->p)[t2637].f0;
int32_t t2639 = f__whole_real_Float_(t2638);
int32_t t2640; if (__builtin_expect(__builtin_add_overflow(v7, t2639, &t2640), 0)) tn_panic(217, 50331967, 0, 0);
v7 = t2640;
}
}

}

tn_arr * t2641 = v0->f2;
int64_t t2642 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2642 >= (uint64_t)t2641->len, 0)) tn_panic(1, 50331969, t2642, t2641->len);
S_2_BwState__15 t2643 = ((S_2_BwState__15 *)t2641->p)[t2642];
v11 = t2643;
S_3_Float t2644;
uint8_t t2645 = v5;
switch (t2645) {
case INT64_C(1):
{
S_3_Float t2646 = v4.f0;
t2644 = t2646;
break;
}
default: {
t2644 = v6;
break;
}
}
S_3_Float t2647 = v11.f0;
int32_t t2648 = f__whole_real_Float_(t2647);
int32_t t2649; if (__builtin_expect(__builtin_sub_overflow(v7, t2648, &t2649), 0)) tn_panic(217, 50331970, 0, 0);
int32_t t2650 = v11.f7;
int32_t t2651; if (__builtin_expect(__builtin_sub_overflow(t2649, t2650, &t2651), 0)) tn_panic(217, 50331970, 0, 0);
return ((E3){ .tag = 0, .v0_0 = ((S_2_Rank__34){ .f0 = 2, .f1 = v2, .f2 = t2644, .f3 = t2651 }) });
}
static E3 f__target_rank_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2, int32_t v3) {
S_1_Battle__29 * v4;
S_2_Rank__34 v5;
S_2_Rank__34 v6;
S_3_Float v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
S_3_Float v13;
S_2_Hill__40 v14;
S_3_Float v15;
S_3_Float v16;
S_1_Battle__29 * t2652 = v0->f0;
v4 = t2652;
S_2_BwMind__24 * t2653 = v0->f1;
int32_t t2654 = t2653->f22;
if ((t2654 == 1)) {
if ((v3 == 0)) {
S_2_BwMind__24 * t2655 = v0->f1;
int32_t t2656 = t2655->f25;
if ((v2 != t2656)) {
return ((E3){ .tag = 1 });
}
S_3_Float t2657 = f_number_real_Float_(v4, INT64_C(1000));
return ((E3){ .tag = 0, .v0_0 = ((S_2_Rank__34){ .f0 = 3, .f1 = v2, .f2 = t2657, .f3 = 5 }) });
}
uint8_t t2658 = (v3 == 1);
if (t2658) {
tn_arr * t2659 = v0->f8;
uint8_t t2660 = tn_index_i32(t2659, (int64_t)((int64_t)v2)) >= 0;
t2658 = t2660;
}
if (t2658) {
return ((E3){ .tag = 1 });
}
}
S_2_Rank__34 t2661;
E3 t2662 = f__attack_rank_real_Float_(v0, v1, v2);
E3 t2663 = t2662;
switch (t2663.tag) {
case INT64_C(0):
{
v5 = t2663.v0_0;
t2661 = v5;
break;
}
case INT64_C(1):
{
return ((E3){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = t2661;
S_3_Float t2664 = v6.f2;
v7 = t2664;
S_2_BwMind__24 * t2665 = v0->f1;
int32_t t2666 = t2665->f23;
uint8_t t2667 = (t2666 == 1);
if (t2667) {
tn_arr * t2668 = v4->f1;
int64_t t2669 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2669 >= (uint64_t)t2668->len, 0)) tn_panic(1, 50331881, t2669, t2668->len);
int32_t t2670 = ((S_1_BwPlan *)t2668->p)[t2669].f1;
t2667 = (t2670 != 0);
}
if (t2667) {
int32_t t2671 = f_count_objectives_real_Float_(v4, (-1));
v8 = t2671;
int32_t t2672 = v4->f8;
int32_t t2673 = f_count_objectives_real_Float_(v4, t2672);
v9 = t2673;
int32_t t2674; if (__builtin_expect(__builtin_sub_overflow(v8, v9, &t2674), 0)) tn_panic(217, 50331885, 0, 0);
int32_t t2675 = f_count_objectives_real_Float_(v4, 0);
int32_t t2676; if (__builtin_expect(__builtin_sub_overflow(t2674, t2675, &t2676), 0)) tn_panic(217, 50331885, 0, 0);
v10 = t2676;
int32_t t2677 = v10 > v9 ? v10 : v9;
v11 = t2677;
int32_t t2678; if (__builtin_expect(__builtin_sub_overflow(v8, v11, &t2678), 0)) tn_panic(217, 50331887, 0, 0);
v12 = t2678;
S_3_Float t2679;
uint8_t t2680 = (v12 > 0);
switch (t2680) {
case INT64_C(1):
{
int64_t t2681 = (((int64_t)v9) - ((int64_t)v10));
int64_t t2682 = t2681 < 0 ? -t2681 : t2681;
S_3_Float t2683 = f_number_real_Float_(v4, (((int64_t)v11) + t2682));
S_3_Float t2684 = f_part_real_82(t2683, ((int64_t)v12));
t2679 = t2684;
break;
}
default: {
S_3_Float t2685 = f_endless_real_Float_(v4);
S_3_Float t2686 = f_part_real_82(t2685, INT64_C(1024));
t2679 = t2686;
break;
}
}
v13 = t2679;
S_3_Float t2687 = f__absolute_real_Float_(v4, v7);
S_3_Float t2688 = v4->f9;
S_3_Float t2689 = f_ratio_real_88(t2688, INT64_C(1), INT64_C(5));
S_3_Float t2690 = f___real_19(t2689, v13);
S_3_Float t2691 = f___real_21(t2687, t2690);
S_3_Float t2692 = f___real_19(v7, t2691);
v7 = t2692;
} else {
S_2_BwMind__24 * t2693 = v0->f1;
int32_t t2694 = t2693->f23;
uint8_t t2695 = (t2694 == 2);
if (t2695) {
tn_arr * t2696 = v4->f1;
int64_t t2697 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2697 >= (uint64_t)t2696->len, 0)) tn_panic(1, 50331890, t2697, t2696->len);
int32_t t2698 = ((S_1_BwPlan *)t2696->p)[t2697].f2;
t2695 = (t2698 != 0);
}
if (t2695) {
S_2_Hill__40 t2699 = f__hill_real_Float_(v0, v1);
v14 = t2699;
S_2_BwMind__24 * t2700 = v0->f1;
S_3_Float t2701 = t2700->f13;
S_3_Float t2702 = f_number_real_Float_(v4, INT64_C(1));
S_3_Float t2703 = f_most_real_Float_(t2701, t2702);
v15 = t2703;
S_3_Float t2704 = f_number_real_Float_(v4, INT64_C(1));
S_3_Float t2705 = v14.f1;
S_2_BwMind__24 * t2706 = v0->f1;
int32_t t2707 = t2706->f28;
int64_t t2708 = INT64_C(1);
int64_t t2709 = ((int64_t)t2707);
int64_t t2710 = t2709 > t2708 ? t2709 : t2708;
S_3_Float t2711 = f_times_real_81(v15, t2710);
S_3_Float t2712 = f___real_22(t2705, t2711);
S_3_Float t2713 = f___real_20(t2704, t2712);
v16 = t2713;
S_3_Float t2714 = f_zero_real_Float_(v4);
S_3_Float t2715 = f_most_real_Float_(t2714, v7);
S_3_Float t2716 = f_number_real_Float_(v4, INT64_C(200));
S_3_Float t2717 = f___real_21(t2716, v16);
S_3_Float t2718 = v14.f0;
S_3_Float t2719 = v14.f2;
S_3_Float t2720 = f___real_20(t2718, t2719);
S_3_Float t2721 = f__absolute_real_Float_(v4, t2720);
S_3_Float t2722 = f___real_21(t2717, t2721);
S_3_Float t2723 = f___real_19(t2715, t2722);
v7 = t2723;
}
}
int32_t t2724 = v6.f0;
int32_t t2725 = v6.f3;
return ((E3){ .tag = 0, .v0_0 = ((S_2_Rank__34){ .f0 = t2724, .f1 = v2, .f2 = v7, .f3 = t2725 }) });
}
static int32_t f__whole_real_Float_(S_3_Float v0) {
int64_t t2726 = f_cut_real_90(v0);
if (__builtin_expect((int32_t)t2726 != t2726, 0)) tn_panic(17, 50331755, t2726, 4);
return ((int32_t)t2726);
}
static inline S_3_Float f__counter_attack_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2) {
S_1_Battle__29 * v3;
S_1_Spread__38 v4;
S_3_Float v5;
S_3_Float v6;
int32_t v7;
int32_t v8;
S_3_Float v9;
S_1_Battle__29 * t2727 = v0->f0;
v3 = t2727;
S_1_Spread__38 t2728 = f_ways_to_own_real_Float_(v3, v2, v1);
v4 = t2728;
S_3_Float t2729 = v4.f0;
S_3_Float t2730 = v4.f1;
S_3_Float t2731 = f___real_19(t2729, t2730);
S_3_Float t2732 = f_part_real_82(t2731, INT64_C(2));
S_2_BwMind__24 * t2733 = v0->f1;
S_3_Float t2734 = t2733->f2;
S_3_Float t2735 = f___real_21(t2732, t2734);
v5 = t2735;
S_3_Float t2736 = f_zero_real_Float_(v3);
v6 = t2736;
tn_arr * t2737 = v3->f0;
int32_t t2738 = t2737->len;
int32_t t2739 = t2738;
tn_arr *r2740 = v3->f0; int64_t l2740 = r2740 ? r2740->len : 0; void *d2740 = r2740 ? r2740->p : 0;
tn_arr *r2741 = v0->f2; int64_t l2741 = r2741 ? r2741->len : 0; void *d2741 = r2741 ? r2741->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t2739, l2740) && tn_fits(INT64_C(0), 0, t2739, l2741), 1, 1.0)) {
for (v7 = 0; v7 < t2739; v7++) { 
int64_t t2743 = (int64_t)v7;
int32_t t2744 = ((S_1_BwSpot__17 *)d2740)[t2743].f5;
v8 = t2744;
uint8_t t2745 = (v8 == 0);
if (!t2745) {
uint8_t t2746 = f_ally_real_Float_(v3, v8, v1);
t2745 = t2746;
}
if (t2745) {
continue;
}
S_3_Float t2747 = f_distance_real_Float_(v3, v2, v7);
v9 = t2747;
S_3_Float t2748 = f_zero_real_Float_(v3);
uint8_t t2749 = f___real_24(v9, t2748);
uint8_t t2750 = (!t2749);
if (t2750) {
uint8_t t2751 = f___real_24(v5, v9);
t2750 = (!t2751);
}
if (t2750) {
int64_t t2752 = (int64_t)v7;
S_3_Float t2753 = ((S_2_BwState__15 *)d2741)[t2752].f0;
S_3_Float t2754 = f___real_19(v6, t2753);
v6 = t2754;
}
}
} else {
for (v7 = 0; v7 < t2739; v7++) { 
tn_arr * t2756 = v3->f0;
int64_t t2757 = (int64_t)v7;
if (__builtin_expect((uint64_t)t2757 >= (uint64_t)t2756->len, 0)) tn_panic(1, 50331784, t2757, t2756->len);
int32_t t2758 = ((S_1_BwSpot__17 *)t2756->p)[t2757].f5;
v8 = t2758;
uint8_t t2759 = (v8 == 0);
if (!t2759) {
uint8_t t2760 = f_ally_real_Float_(v3, v8, v1);
t2759 = t2760;
}
if (t2759) {
continue;
}
S_3_Float t2761 = f_distance_real_Float_(v3, v2, v7);
v9 = t2761;
S_3_Float t2762 = f_zero_real_Float_(v3);
uint8_t t2763 = f___real_24(v9, t2762);
uint8_t t2764 = (!t2763);
if (t2764) {
uint8_t t2765 = f___real_24(v5, v9);
t2764 = (!t2765);
}
if (t2764) {
tn_arr * t2766 = v0->f2;
int64_t t2767 = (int64_t)v7;
if (__builtin_expect((uint64_t)t2767 >= (uint64_t)t2766->len, 0)) tn_panic(1, 50331787, t2767, t2766->len);
S_3_Float t2768 = ((S_2_BwState__15 *)t2766->p)[t2767].f0;
S_3_Float t2769 = f___real_19(v6, t2768);
v6 = t2769;
}
}

}

return v6;
}
static int32_t f_ceiled_real_Float_(S_3_Float v0) {
S_3_Float t2770 = f_from_steps_real_87(v0, INT64_C(65535));
S_3_Float t2771 = f___real_19(v0, t2770);
int64_t t2772 = f_floored_real_89(t2771);
if (__builtin_expect((int32_t)t2772 != t2772, 0)) tn_panic(17, 33554526, t2772, 4);
return ((int32_t)t2772);
}
static int32_t f_count_objectives_real_Float_(S_1_Battle__29 * v0, int32_t v1) {
int32_t v2;
int32_t v3;
v2 = 0;
tn_arr * t2773 = v0->f0;
int32_t t2774 = t2773->len;
int32_t t2775 = t2774;
tn_arr *r2776 = v0->f1; int64_t l2776 = r2776 ? r2776->len : 0; void *d2776 = r2776 ? r2776->p : 0;
tn_arr *r2777 = v0->f0; int64_t l2777 = r2777 ? r2777->len : 0; void *d2777 = r2777 ? r2777->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t2775, l2776) && tn_fits(INT64_C(0), 0, t2775, l2777) && tn_counts_in(v2, INT64_C(1), 0, t2775), 1, 1.0)) {
for (v3 = 0; v3 < t2775; v3++) { 
int64_t t2779 = (int64_t)v3;
int32_t t2780 = ((S_1_BwPlan *)d2776)[t2779].f1;
uint8_t t2781 = (t2780 != 0);
if (t2781) {
uint8_t t2782 = (v1 < 0);
if (!t2782) {
int64_t t2783 = (int64_t)v3;
int32_t t2784 = ((S_1_BwSpot__17 *)d2777)[t2783].f5;
t2782 = (t2784 == v1);
}
t2781 = t2782;
}
if (t2781) {
v2 = (v2 + 1);
}
}
} else {
for (v3 = 0; v3 < t2775; v3++) { 
tn_arr * t2786 = v0->f1;
int64_t t2787 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2787 >= (uint64_t)t2786->len, 0)) tn_panic(1, 33554717, t2787, t2786->len);
int32_t t2788 = ((S_1_BwPlan *)t2786->p)[t2787].f1;
uint8_t t2789 = (t2788 != 0);
if (t2789) {
uint8_t t2790 = (v1 < 0);
if (!t2790) {
tn_arr * t2791 = v0->f0;
int64_t t2792 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2792 >= (uint64_t)t2791->len, 0)) tn_panic(1, 33554717, t2792, t2791->len);
int32_t t2793 = ((S_1_BwSpot__17 *)t2791->p)[t2792].f5;
t2790 = (t2793 == v1);
}
t2789 = t2790;
}
if (t2789) {
int32_t t2794; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t2794), 0)) tn_panic(217, 33554717, 0, 0);
v2 = t2794;
}
}

}

return v2;
}
static uint8_t f_can_go_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2) {
uint8_t t2795 = (v1 != v2);
if (t2795) {
S_1_Ways__28 * t2796 = v0->f5;
tn_arr * t2797 = t2796->f1;
tn_arr * t2798 = v0->f0;
int32_t t2799 = t2798->len;
int32_t t2800; if (__builtin_expect(__builtin_mul_overflow(v1, t2799, &t2800), 0)) tn_panic(217, 33554543, 0, 0);
int32_t t2801; if (__builtin_expect(__builtin_add_overflow(t2800, v2, &t2801), 0)) tn_panic(217, 33554543, 0, 0);
int64_t t2802 = (int64_t)t2801;
if (__builtin_expect((uint64_t)t2802 >= (uint64_t)t2797->len, 0)) tn_panic(1, 33554543, t2802, t2797->len);
int32_t t2803 = ((tn_u8 *)t2797->p)[t2802];
t2795 = (t2803 != 0);
}
return t2795;
}
static int32_t f_dead_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
int32_t t2804 = f_losses_real_Float_(v0, v1, v2, v3, v4, ((tn_enum *)&tags[1]));
return t2804;
}
static inline S_1_Spread__38 f_ways_to_enemies_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2) {
int32_t v3;
#if __SIZEOF_POINTER__ == 8
void * t2805 = tn_alloc(20);
#else
void * t2805 = tn_alloc(16);
#endif
*(void **)t2805 = (void *)f_ways_to_enemies_real_Float__lambda;
*(S_1_Battle__29 * *)((char *)t2805 + 8) = v0;
#if __SIZEOF_POINTER__ == 8
*(int32_t *)((char *)t2805 + 16) = v2;
#else
*(int32_t *)((char *)t2805 + 12) = v2;
#endif
S_1_Spread__38 t2806 = f__ways_real_Float_(v0, v1, t2805);
return t2806;
}
static uint8_t f__before_frost_real_Float_(S_2_Think__30 * v0, S_2_Rank__34 v1, int32_t v2, int32_t v3) {
S_1_Battle__29 * v4;
S_2_BwMind__24 * v5;
S_3_Float v6;
S_3_Float v7;
S_1_Battle__29 * t2807 = v0->f0;
v4 = t2807;
S_2_BwMind__24 * t2808 = v0->f1;
v5 = t2808;
int32_t t2809 = v5->f22;
uint8_t t2810 = (t2809 != 2);
if (!t2810) {
S_3_Float t2811 = f_zero_real_Float_(v4);
S_3_Float t2812 = v5->f8;
uint8_t t2813 = f___real_24(t2811, t2812);
t2810 = (!t2813);
}
if (t2810) {
return 1;
}
uint8_t t2814;
int32_t t2815 = v1.f0;
uint8_t t2816 = (t2815 == 3);
switch (t2816) {
case INT64_C(1):
{
int32_t t2817 = v5->f20;
t2814 = (t2817 == 0);
break;
}
default: {
int32_t t2818 = v5->f21;
t2814 = (t2818 == 0);
break;
}
}
if (t2814) {
return 1;
}
S_3_Float t2819 = v4->f9;
S_3_Float t2820 = v5->f8;
S_3_Float t2821 = v4->f9;
S_3_Float t2822 = v5->f8;
S_3_Float t2823 = f___real_22(t2821, t2822);
int64_t t2824 = f_floored_real_89(t2823);
S_3_Float t2825 = f_times_real_81(t2820, t2824);
S_3_Float t2826 = f___real_20(t2819, t2825);
v6 = t2826;
S_3_Float t2827 = v5->f9;
uint8_t t2828 = f___real_24(v6, t2827);
if (t2828) {
return 0;
}
int32_t t2829 = v1.f1;
S_3_Float t2830 = f_distance_real_Float_(v4, t2829, v2);
tn_arr * t2831 = v4->f3;
int32_t t2832 = v4->f8;
int64_t t2833 = (int64_t)t2832;
if (__builtin_expect((uint64_t)t2833 >= (uint64_t)t2831->len, 0)) tn_panic(1, 50332070, t2833, t2831->len);
S_3_Float t2834 = ((S_1_BwSide__19 *)t2831->p)[t2833].f1;
S_3_Float t2835 = f___real_22(t2830, t2834);
v7 = t2835;
S_3_Float t2836 = v5->f8;
S_3_Float t2837 = f___real_20(t2836, v6);
int32_t t2838 = v4->f8;
S_3_Float t2839 = f_row_time_real_Float_(v4, t2838);
int64_t t2840 = ((int64_t)v3);
int64_t t2841 = INT64_C(6);
S_3_Float t2842 = f_times_real_81(t2839, (t2840 / t2841));
S_3_Float t2843 = f___real_19(v7, t2842);
uint8_t t2844 = f___real_24(t2837, t2843);
return (!t2844);
}
static uint8_t f__goes_short_real_Float_(S_2_Think__30 * v0, S_2_Rank__34 v1, int32_t v2) {
S_1_Battle__29 * v3;
S_2_Hill__40 v4;
S_3_Float v5;
S_3_Float v6;
S_1_Battle__29 * t2845 = v0->f0;
v3 = t2845;
uint8_t t2846 = (v2 <= 0);
if (!t2846) {
int32_t t2847 = v1.f0;
uint8_t t2848 = (t2847 == 0);
if (t2848) {
t2848 = (v2 < 5);
}
t2846 = t2848;
}
if (t2846) {
return 1;
}
S_2_BwMind__24 * t2849 = v0->f1;
int32_t t2850 = t2849->f23;
uint8_t t2851 = (t2850 != 2);
if (!t2851) {
tn_arr * t2852 = v3->f1;
int32_t t2853 = v1.f1;
int64_t t2854 = (int64_t)t2853;
if (__builtin_expect((uint64_t)t2854 >= (uint64_t)t2852->len, 0)) tn_panic(1, 50332078, t2854, t2852->len);
int32_t t2855 = ((S_1_BwPlan *)t2852->p)[t2854].f2;
t2851 = (t2855 == 0);
}
if (t2851) {
return 0;
}
int32_t t2856 = v3->f8;
S_2_Hill__40 t2857 = f__hill_real_Float_(v0, t2856);
v4 = t2857;
S_3_Float t2858 = v4.f0;
S_3_Float t2859 = v4.f2;
S_3_Float t2860 = f_least_real_Float_(t2858, t2859);
v5 = t2860;
S_3_Float t2861;
S_3_Float t2862 = f_zero_real_Float_(v3);
uint8_t t2863 = f___real_24(t2862, v5);
uint8_t t2864 = t2863;
switch (t2864) {
case INT64_C(1):
{
S_3_Float t2865 = v4.f0;
S_3_Float t2866 = v4.f2;
S_3_Float t2867 = f___real_20(t2865, t2866);
S_3_Float t2868 = f__absolute_real_Float_(v3, t2867);
S_3_Float t2869 = f___real_22(t2868, v5);
t2861 = t2869;
break;
}
default: {
S_3_Float t2870 = f_endless_real_Float_(v3);
t2861 = t2870;
break;
}
}
v6 = t2861;
S_3_Float t2871 = v3->f9;
S_3_Float t2872 = f_ratio_real_88(t2871, INT64_C(1), INT64_C(2));
uint8_t t2873 = f___real_24(v6, t2872);
uint8_t t2874 = (!t2873);
if (t2874) {
int32_t t2875 = v1.f3;
t2874 = (v2 < (t2875 / 3));
}
return t2874;
}
static int32_t f__covered_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2) {
int32_t v3;
S_1_BwGun__18 v4;
S_3_Float v5;
S_3_Float v6;
int32_t v7;
S_3_Flat__21 v8;
S_3_Flat__21 v9;
S_3_Float v10;
int32_t v11;
S_3_Float v12;
int32_t v13;
tn_arr * t2876 = v0->f0;
int32_t t2877 = t2876->len;
int32_t t2878; if (__builtin_expect(__builtin_mul_overflow(v1, t2877, &t2878), 0)) tn_panic(217, 33554560, 0, 0);
int32_t t2879; if (__builtin_expect(__builtin_add_overflow(t2878, v2, &t2879), 0)) tn_panic(217, 33554560, 0, 0);
v3 = t2879;
S_1_Ways__28 * t2880 = v0->f5;
tn_arr * t2881 = t2880->f4;
int64_t t2882 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2882 >= (uint64_t)t2881->len, 0)) tn_panic(1, 33554561, t2882, t2881->len);
int32_t t2883 = ((int32_t *)t2881->p)[t2882];
if ((t2883 >= 0)) {
S_1_Ways__28 * t2884 = v0->f5;
tn_arr * t2885 = t2884->f4;
int64_t t2886 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2886 >= (uint64_t)t2885->len, 0)) tn_panic(1, 33554561, t2886, t2885->len);
int32_t t2887 = ((int32_t *)t2885->p)[t2886];
return t2887;
}
tn_arr * t2888 = v0->f2;
int64_t t2889 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2889 >= (uint64_t)t2888->len, 0)) tn_panic(1, 33554562, t2889, t2888->len);
S_1_BwGun__18 t2890 = ((S_1_BwGun__18 *)t2888->p)[t2889];
v4 = t2890;
S_3_Float t2891 = f_zero_real_Float_(v0);
v5 = t2891;
S_3_Float t2892 = v0->f9;
S_3_Float t2893 = f_ratio_real_88(t2892, INT64_C(1), INT64_C(4));
v6 = t2893;
S_1_Ways__28 * t2894 = v0->f5;
tn_arr * t2895 = t2894->f2;
int64_t t2896 = (int64_t)v1;
if (__builtin_expect((uint64_t)t2896 >= (uint64_t)t2895->len, 0)) tn_panic(1, 33554565, t2896, t2895->len);
int32_t t2897 = ((int32_t *)t2895->p)[t2896];
int32_t t2898; if (__builtin_expect(__builtin_add_overflow(t2897, 1, &t2898), 0)) tn_panic(217, 33554565, 0, 0);
S_1_Ways__28 * t2899 = v0->f5;
tn_arr * t2900 = t2899->f2;
int32_t t2901; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t2901), 0)) tn_panic(217, 33554565, 0, 0);
int64_t t2902 = (int64_t)t2901;
if (__builtin_expect((uint64_t)t2902 >= (uint64_t)t2900->len, 0)) tn_panic(1, 33554565, t2902, t2900->len);
int32_t t2903 = ((int32_t *)t2900->p)[t2902];
int32_t t2904 = t2903;
{
for (v7 = t2898; v7 < t2904; v7++) { 
S_1_Ways__28 * t2906 = v0->f5;
tn_arr * t2907 = t2906->f3;
int64_t t2908 = ((int64_t)v7 - (int64_t)1);
if (__builtin_expect((uint64_t)t2908 >= (uint64_t)t2907->len, 0)) tn_panic(1, 33554566, t2908, t2907->len);
S_3_Flat__21 t2909 = ((S_3_Flat__21 *)t2907->p)[t2908];
v8 = t2909;
S_1_Ways__28 * t2910 = v0->f5;
tn_arr * t2911 = t2910->f3;
int64_t t2912 = (int64_t)v7;
if (__builtin_expect((uint64_t)t2912 >= (uint64_t)t2911->len, 0)) tn_panic(1, 33554567, t2912, t2911->len);
S_3_Flat__21 t2913 = ((S_3_Flat__21 *)t2911->p)[t2912];
v9 = t2913;
S_3_Float t2914 = f__span_real_Float_(v8, v9);
v10 = t2914;
S_3_Float t2915 = f___real_22(v10, v6);
int64_t t2916 = f_cut_real_90(t2915);
if (__builtin_expect((int32_t)t2916 != t2916, 0)) tn_panic(17, 33554569, t2916, 4);
int32_t t2917 = ((int32_t)t2916);
int32_t t2918 = t2917 > 1 ? t2917 : 1;
v11 = t2918;
S_3_Float t2919 = f_part_real_82(v10, ((int64_t)v11));
v12 = t2919;
int32_t t2920 = v11;
{
for (v13 = 0; v13 < t2920; v13++) { 
uint8_t t2922 = f__reaches_real_Float_(v4, v8, v9, v13, v11);
if (t2922) {
S_3_Float t2923 = f___real_19(v5, v12);
v5 = t2923;
}
}

}

}

}

S_1_Ways__28 * t2924 = v0->f5;
tn_arr * t2925 = t2924->f4;
int64_t t2926 = (int64_t)v3;
int64_t t2927 = f_steps_real_85(v5);
int64_t t2928 = INT64_C(2147483647);
int64_t t2929 = t2928 < t2927 ? t2928 : t2927;
if (__builtin_expect((int32_t)t2929 != t2929, 0)) tn_panic(17, 33554575, t2929, 4);
if (__builtin_expect((uint64_t)t2926 >= (uint64_t)t2925->len, 0)) tn_panic(1, 33554575, t2926, t2925->len);
((int32_t *)t2925->p)[t2926] = ((int32_t)t2929);
S_1_Ways__28 * t2930 = v0->f5;
tn_arr * t2931 = t2930->f4;
int64_t t2932 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2932 >= (uint64_t)t2931->len, 0)) tn_panic(1, 33554576, t2932, t2931->len);
int32_t t2933 = ((int32_t *)t2931->p)[t2932];
return t2933;
}
static inline S_3_Float f__span_real_Float_(S_3_Flat__21 v0, S_3_Flat__21 v1) {
S_3_Float v2;
S_3_Float v3;
S_3_Float t2934 = v1.f0;
S_3_Float t2935 = v0.f0;
S_3_Float t2936 = f___real_20(t2934, t2935);
v2 = t2936;
S_3_Float t2937 = v1.f1;
S_3_Float t2938 = v0.f1;
S_3_Float t2939 = f___real_20(t2937, t2938);
v3 = t2939;
S_3_Float t2940 = f___real_21(v2, v2);
S_3_Float t2941 = f___real_21(v3, v3);
S_3_Float t2942 = f___real_19(t2940, t2941);
S_3_Float t2943 = f_root_real_83(t2942);
return t2943;
}
static uint8_t f__reaches_real_Float_(S_1_BwGun__18 v0, S_3_Flat__21 v1, S_3_Flat__21 v2, int32_t v3, int32_t v4) {
S_3_Float v5;
S_3_Float v6;
S_3_Float v7;
S_3_Float t2944 = v1.f0;
S_3_Float t2945 = f_whole_real_84(t2944, ((int64_t)v3));
S_3_Float t2946 = f_part_real_82(t2945, ((int64_t)v4));
v5 = t2946;
S_3_Float t2947 = v1.f0;
S_3_Float t2948 = v2.f0;
S_3_Float t2949 = v1.f0;
S_3_Float t2950 = f___real_20(t2948, t2949);
S_3_Float t2951 = f___real_21(t2950, v5);
S_3_Float t2952 = f___real_19(t2947, t2951);
S_3_Float t2953 = v0.f0;
S_3_Float t2954 = f___real_20(t2952, t2953);
v6 = t2954;
S_3_Float t2955 = v1.f1;
S_3_Float t2956 = v2.f1;
S_3_Float t2957 = v1.f1;
S_3_Float t2958 = f___real_20(t2956, t2957);
S_3_Float t2959 = f___real_21(t2958, v5);
S_3_Float t2960 = f___real_19(t2955, t2959);
S_3_Float t2961 = v0.f1;
S_3_Float t2962 = f___real_20(t2960, t2961);
v7 = t2962;
S_3_Float t2963 = v0.f2;
S_3_Float t2964 = v0.f2;
S_3_Float t2965 = f___real_21(t2963, t2964);
S_3_Float t2966 = f___real_21(v6, v6);
S_3_Float t2967 = f___real_21(v7, v7);
S_3_Float t2968 = f___real_19(t2966, t2967);
uint8_t t2969 = f___real_24(t2965, t2968);
return (!t2969);
}
static uint8_t f__can_defend_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2, int32_t v3) {
S_1_Battle__26 * v4;
S_3_Fix v5;
S_3_Fix v6;
S_3_Fix v7;
S_3_Fix v8;
S_3_Fix v9;
S_1_Battle__26 * t2970 = v0->f0;
v4 = t2970;
tn_arr * t2971 = v4->f0;
int64_t t2972 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2972 >= (uint64_t)t2971->len, 0)) tn_panic(1, 50331901, t2972, t2971->len);
int32_t t2973 = ((S_1_BwSpot__7 *)t2971->p)[t2972].f11;
if ((t2973 == 0)) {
return 0;
}
S_1_Spread__36 t2974 = f_ways_to_own_real_Fix_(v4, v2, v1);
S_3_Fix t2975 = t2974.f1;
v5 = t2975;
S_3_Fix t2976 = f_zero_real_Fix_(v4);
uint8_t t2977 = f____real(v5, t2976);
if (t2977) {
return 0;
}
S_1_Spread__36 t2978 = f_ways_to_own_real_Fix_(v4, v2, v3);
S_3_Fix t2979 = t2978.f1;
v6 = t2979;
S_3_Fix t2980 = f_zero_real_Fix_(v4);
uint8_t t2981 = f____real(v6, t2980);
if (t2981) {
return 1;
}
tn_arr * t2982 = v0->f2;
int64_t t2983 = (int64_t)v2;
if (__builtin_expect((uint64_t)t2983 >= (uint64_t)t2982->len, 0)) tn_panic(1, 50331906, t2983, t2982->len);
S_3_Fix t2984 = ((S_2_BwState__5 *)t2982->p)[t2983].f0;
S_3_Fix t2985 = f_part_real(t2984, INT64_C(6));
S_3_Fix t2986 = f_row_time_real_Fix_(v4, v3);
S_3_Fix t2987 = f___real_11(t2985, t2986);
v7 = t2987;
tn_arr * t2988 = v4->f3;
int64_t t2989 = (int64_t)v1;
if (__builtin_expect((uint64_t)t2989 >= (uint64_t)t2988->len, 0)) tn_panic(1, 50331907, t2989, t2988->len);
S_3_Fix t2990 = ((S_1_BwSide__9 *)t2988->p)[t2989].f1;
S_3_Fix t2991 = f___real_12(v5, t2990);
v8 = t2991;
tn_arr * t2992 = v4->f3;
int64_t t2993 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2993 >= (uint64_t)t2992->len, 0)) tn_panic(1, 50331908, t2993, t2992->len);
S_3_Fix t2994 = ((S_1_BwSide__9 *)t2992->p)[t2993].f1;
S_3_Fix t2995 = f___real_12(v6, t2994);
S_3_Fix t2996 = f___real(t2995, v7);
v9 = t2996;
S_3_Fix t2997 = f_zero_real_Fix_(v4);
uint8_t t2998 = f___real_14(t2997, v8);
uint8_t t2999 = (!t2998);
if (!t2999) {
S_3_Fix t3000 = f___real_12(v9, v8);
S_2_BwMind__14 * t3001 = v0->f1;
S_3_Fix t3002 = t3001->f3;
uint8_t t3003 = f___real_14(t3000, t3002);
t2999 = (!t3003);
}
return t2999;
}
static int32_t f__smithies_real_Fix_(S_2_Think__27 * v0, int32_t v1) {
S_1_Battle__26 * t3004 = v0->f0;
tn_arr * t3005 = t3004->f3;
int64_t t3006 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3006 >= (uint64_t)t3005->len, 0)) tn_panic(1, 50331756, t3006, t3005->len);
int32_t t3007 = ((S_1_BwSide__9 *)t3005->p)[t3006].f8;
int32_t t3008 = 4 < t3007 ? 4 : t3007;
return t3008;
}
static inline S_3_Fix f__worth_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2, int32_t v3) {
S_1_Battle__26 * v4;
S_1_BwSpot__7 v5;
int32_t v6;
S_3_Fix v7;
int32_t v8;
S_3_Fix v9;
S_3_Fix v10;
S_1_Battle__26 * t3009 = v0->f0;
v4 = t3009;
tn_arr * t3010 = v4->f0;
int64_t t3011 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3011 >= (uint64_t)t3010->len, 0)) tn_panic(1, 50331761, t3011, t3010->len);
S_1_BwSpot__7 t3012 = ((S_1_BwSpot__7 *)t3010->p)[t3011];
v5 = t3012;
int32_t t3013 = f__smithies_real_Fix_(v0, v1);
v6 = t3013;
S_3_Fix t3014 = f_zero_real_Fix_(v4);
v7 = t3014;
tn_arr * t3015 = v4->f1;
int64_t t3016 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3016 >= (uint64_t)t3015->len, 0)) tn_panic(1, 50331764, t3016, t3015->len);
int32_t t3017 = ((S_1_BwPlan *)t3015->p)[t3016].f1;
uint8_t t3018 = (t3017 != 0);
if (!t3018) {
tn_arr * t3019 = v4->f1;
int64_t t3020 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3020 >= (uint64_t)t3019->len, 0)) tn_panic(1, 50331764, t3020, t3019->len);
int32_t t3021 = ((S_1_BwPlan *)t3019->p)[t3020].f2;
t3018 = (t3021 != 0);
}
if (t3018) {
S_3_Fix t3022 = v4->f9;
S_0globals * t3023 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t3024 = t3023->f0;
int32_t t3025; if (__builtin_expect(__builtin_add_overflow(20, v6, &t3025), 0)) tn_panic(217, 50331765, 0, 0);
int64_t t3026 = (int64_t)t3025;
if (__builtin_expect((uint64_t)t3026 >= (uint64_t)t3024->len, 0)) tn_panic(1, 50331765, t3026, t3024->len);
int32_t t3027 = ((int32_t *)t3024->p)[t3026];
S_3_Fix t3028 = f_ratio_real(t3022, ((int64_t)t3027), INT64_C(2));
v7 = t3028;
} else {
int32_t t3029 = v5.f6;
if ((t3029 == 1)) {
S_3_Fix t3030 = v4->f9;
S_0globals * t3031 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t3032 = t3031->f0;
int32_t t3033 = 1 > v3 ? 1 : v3;
int32_t t3034 = 5 < t3033 ? 5 : t3033;
int32_t t3035; if (__builtin_expect(__builtin_add_overflow(((t3034 - 1) * 5), v6, &t3035), 0)) tn_panic(217, 50331767, 0, 0);
int64_t t3036 = (int64_t)t3035;
if (__builtin_expect((uint64_t)t3036 >= (uint64_t)t3032->len, 0)) tn_panic(1, 50331767, t3036, t3032->len);
int32_t t3037 = ((int32_t *)t3032->p)[t3036];
S_3_Fix t3038 = f_ratio_real(t3030, ((int64_t)t3037), INT64_C(2));
v7 = t3038;
} else {
int32_t t3039 = v5.f6;
uint8_t t3040 = (t3039 == 2);
if (!t3040) {
int32_t t3041 = v5.f6;
t3040 = (t3041 == 3);
}
if (t3040) {
int32_t t3042 = f_count_role_real_Fix_(v4, (-1), 1);
v8 = t3042;
S_3_Fix t3043;
uint8_t t3044 = (v8 > 0);
switch (t3044) {
case INT64_C(1):
{
int32_t t3045 = f_count_role_real_Fix_(v4, v1, 1);
S_3_Fix t3046 = f_number_real_Fix_(v4, (((int64_t)t3045) * INT64_C(2)));
S_3_Fix t3047 = f_part_real(t3046, ((int64_t)v8));
t3043 = t3047;
break;
}
default: {
S_3_Fix t3048 = f_zero_real_Fix_(v4);
t3043 = t3048;
break;
}
}
v9 = t3043;
S_3_Fix t3049;
int32_t t3050 = v5.f6;
uint8_t t3051 = (t3050 == 2);
switch (t3051) {
case INT64_C(1):
{
S_2_BwMind__14 * t3052 = v0->f1;
S_3_Fix t3053 = t3052->f4;
t3049 = t3053;
break;
}
default: {
S_2_BwMind__14 * t3054 = v0->f1;
S_3_Fix t3055 = t3054->f5;
t3049 = t3055;
break;
}
}
v10 = t3049;
S_3_Fix t3056 = f_times_real(v10, INT64_C(5));
int32_t t3057 = f_ways_beside_real_Fix_(v4, v2);
S_3_Fix t3058 = f_times_real(t3056, ((int64_t)t3057));
S_3_Fix t3059 = f___real_11(t3058, v9);
v7 = t3059;
}
}
}
tn_arr * t3060 = v0->f5;
int64_t t3061 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3061 >= (uint64_t)t3060->len, 0)) tn_panic(1, 50331774, t3061, t3060->len);
S_3_Fix t3062 = ((S_3_Fix *)t3060->p)[t3061];
S_3_Fix t3063 = f___real_11(v7, t3062);
return t3063;
}
static E2 f__convert_to_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2, int32_t v3, S_3_Fix v4) {
S_1_BwPlan v5;
S_3_Fix v6;
S_1_Battle__26 * t3064 = v0->f0;
tn_arr * t3065 = t3064->f1;
int64_t t3066 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3066 >= (uint64_t)t3065->len, 0)) tn_panic(1, 50331937, t3066, t3065->len);
S_1_BwPlan t3067 = ((S_1_BwPlan *)t3065->p)[t3066];
v5 = t3067;
int32_t t3068 = f__converted(v5, v3);
if ((t3068 < 0)) {
return ((E2){ .tag = 1 });
}
uint8_t t3069 = (v3 == 5);
if (t3069) {
int32_t t3070 = v5.f11;
t3069 = (t3070 > 0);
}
uint8_t t3071 = t3069;
if (t3071) {
S_1_Battle__26 * t3072 = v0->f0;
tn_arr * t3073 = t3072->f3;
int64_t t3074 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3074 >= (uint64_t)t3073->len, 0)) tn_panic(1, 50331939, t3074, t3073->len);
int32_t t3075 = ((S_1_BwSide__9 *)t3073->p)[t3074].f8;
int32_t t3076 = v5.f11;
t3071 = (t3075 >= t3076);
}
if (t3071) {
return ((E2){ .tag = 1 });
}
S_1_Battle__26 * t3077 = v0->f0;
S_0globals * t3078 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t3079 = t3078->f2;
int32_t t3080; if (__builtin_expect(__builtin_sub_overflow(v3, 4, &t3080), 0)) tn_panic(217, 50331940, 0, 0);
int32_t t3081; if (__builtin_expect(__builtin_mul_overflow(t3080, 5, &t3081), 0)) tn_panic(217, 50331940, 0, 0);
int32_t t3082 = f__smithies_real_Fix_(v0, v1);
int32_t t3083; if (__builtin_expect(__builtin_add_overflow(t3081, t3082, &t3083), 0)) tn_panic(217, 50331940, 0, 0);
int64_t t3084 = (int64_t)t3083;
if (__builtin_expect((uint64_t)t3084 >= (uint64_t)t3079->len, 0)) tn_panic(1, 50331940, t3084, t3079->len);
int32_t t3085 = ((int32_t *)t3079->p)[t3084];
S_3_Fix t3086 = f_number_real_Fix_(t3077, ((int64_t)t3085));
v6 = t3086;
uint8_t t3087 = f___real_14(v4, v6);
if ((!t3087)) {
return ((E2){ .tag = 1 });
}
int32_t t3088;
uint8_t t3089 = (v3 == 4);
switch (t3089) {
case INT64_C(1):
{
int32_t t3090 = v5.f8;
t3088 = t3090;
break;
}
default: {
int32_t t3091;
uint8_t t3092 = (v3 == 5);
switch (t3092) {
case INT64_C(1):
{
int32_t t3093 = v5.f10;
t3091 = t3093;
break;
}
default: {
int32_t t3094 = v5.f9;
t3091 = t3094;
break;
}
}
t3088 = t3091;
break;
}
}
return ((E2){ .tag = 0, .v0_0 = ((S_2_Rank__32){ .f0 = v3, .f1 = v2, .f2 = v6, .f3 = t3088 }) });
}
static E2 f__attack_rank_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2) {
S_1_Battle__26 * v3;
S_3_Fix v4;
S_1_BwSpot__7 v5;
S_3_Fix v6;
S_1_Spread__36 v7;
S_3_Fix v8;
S_3_Fix v9;
S_3_Fix v10;
S_1_BwSide__9 v11;
S_2_BwState__5 v12;
S_3_Fix v13;
int32_t v14;
S_3_Fix v15;
S_3_Fix v16;
S_3_Fix v17;
S_3_Fix v18;
S_3_Fix v19;
S_3_Fix v20;
S_3_Fix v21;
S_3_Fix v22;
int32_t v23;
S_3_Fix v24;
S_1_Battle__26 * t3095 = v0->f0;
v3 = t3095;
S_3_Fix t3096 = f_zero_real_Fix_(v3);
v4 = t3096;
tn_arr * t3097 = v3->f0;
int64_t t3098 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3098 >= (uint64_t)t3097->len, 0)) tn_panic(1, 50331817, t3098, t3097->len);
S_1_BwSpot__7 t3099 = ((S_1_BwSpot__7 *)t3097->p)[t3098];
v5 = t3099;
int32_t t3100 = v5.f11;
if ((t3100 == 0)) {
return ((E2){ .tag = 1 });
}
int32_t t3101 = v5.f7;
S_3_Fix t3102 = f__worth_real_Fix_(v0, v1, v2, t3101);
int32_t t3103 = v5.f7;
int32_t t3104; if (__builtin_expect(__builtin_sub_overflow(t3103, 1, &t3104), 0)) tn_panic(217, 50331819, 0, 0);
S_3_Fix t3105 = f__worth_real_Fix_(v0, v1, v2, t3104);
S_3_Fix t3106 = f___real(t3102, t3105);
v6 = t3106;
S_1_Spread__36 t3107 = f_ways_to_own_real_Fix_(v3, v2, v1);
v7 = t3107;
S_3_Fix t3108 = v3->f9;
S_3_Fix t3109 = f_ratio_real(t3108, INT64_C(1), INT64_C(2));
v8 = t3109;
S_2_BwMind__14 * t3110 = v0->f1;
S_3_Fix t3111 = t3110->f0;
v9 = t3111;
S_3_Fix t3112 = v7.f2;
v10 = t3112;
uint8_t t3113 = f____real(v9, v4);
if (t3113) {
S_3_Fix t3114 = v7.f0;
v10 = t3114;
} else {
uint8_t t3115 = f___real_14(v9, v8);
if (t3115) {
S_3_Fix t3116 = v7.f0;
S_3_Fix t3117 = v7.f1;
S_3_Fix t3118 = f_times_real(v9, INT64_C(2));
S_3_Fix t3119 = f__lerp_real_Fix_(t3116, t3117, t3118);
v10 = t3119;
} else {
uint8_t t3120 = f____real(v9, v8);
if (t3120) {
S_3_Fix t3121 = v7.f1;
v10 = t3121;
} else {
S_3_Fix t3122 = f_number_real_Fix_(v3, INT64_C(1));
uint8_t t3123 = f___real_14(v9, t3122);
if (t3123) {
S_3_Fix t3124 = v7.f1;
S_3_Fix t3125 = v7.f2;
S_3_Fix t3126 = f___real_10(v9, v8);
S_3_Fix t3127 = f_times_real(t3126, INT64_C(2));
S_3_Fix t3128 = f__lerp_real_Fix_(t3124, t3125, t3127);
v10 = t3128;
}
}
}
}
uint8_t t3129 = f____real(v10, v4);
if (t3129) {
return ((E2){ .tag = 1 });
}
tn_arr * t3130 = v3->f3;
int64_t t3131 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3131 >= (uint64_t)t3130->len, 0)) tn_panic(1, 50331834, t3131, t3130->len);
S_1_BwSide__9 t3132 = ((S_1_BwSide__9 *)t3130->p)[t3131];
v11 = t3132;
tn_arr * t3133 = v0->f2;
int64_t t3134 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3134 >= (uint64_t)t3133->len, 0)) tn_panic(1, 50331835, t3134, t3133->len);
S_2_BwState__5 t3135 = ((S_2_BwState__5 *)t3133->p)[t3134];
v12 = t3135;
S_2_BwMind__14 * t3136 = v0->f1;
S_3_Fix t3137 = t3136->f6;
S_3_Fix t3138 = f___real_11(v10, t3137);
S_3_Fix t3139 = v11.f1;
S_3_Fix t3140 = f___real_12(t3138, t3139);
v13 = t3140;
int32_t t3141 = f__friends_coming_real_Fix_(v0, v2, v1);
v14 = t3141;
S_3_Fix t3142;
int32_t t3143 = v5.f5;
uint8_t t3144 = (t3143 == 0);
switch (t3144) {
case INT64_C(1):
{
S_3_Fix t3145 = f__counter_attack_real_Fix_(v0, v1, v2);
t3142 = t3145;
break;
}
default: {
S_3_Fix t3146 = f__help_real_Fix_(v0, v2, v13);
t3142 = t3146;
break;
}
}
v15 = t3142;
S_3_Fix t3147 = f_row_time_real_Fix_(v3, v1);
v16 = t3147;
S_3_Fix t3148 = v5.f2;
S_3_Fix t3149 = f___real_11(t3148, v13);
int32_t t3150 = v5.f9;
S_3_Fix t3151 = f_number_real_Fix_(v3, ((int64_t)t3150));
S_3_Fix t3152 = v12.f0;
S_3_Fix t3153 = f___real_10(t3151, t3152);
S_3_Fix t3154 = f_most_real_Fix_(v4, t3153);
S_3_Fix t3155 = f_least_real_Fix_(t3149, t3154);
v17 = t3155;
S_3_Fix t3156 = v12.f0;
S_3_Fix t3157 = f___real(t3156, v17);
S_3_Fix t3158 = v5.f1;
S_3_Fix t3159 = f___real_11(t3157, t3158);
S_3_Fix t3160 = v11.f0;
S_3_Fix t3161 = f___real_12(t3159, t3160);
v18 = t3161;
S_3_Fix t3162 = f_part_real(v18, INT64_C(6));
int64_t t3163 = f_floored_real(t3162);
S_3_Fix t3164 = f_times_real(v16, t3163);
v19 = t3164;
S_3_Fix t3165 = v5.f2;
S_3_Fix t3166 = f___real_11(t3165, v19);
S_3_Fix t3167 = f_most_real_Fix_(v17, t3166);
v20 = t3167;
S_3_Fix t3168 = v12.f0;
S_3_Fix t3169 = f_number_real_Fix_(v3, INT64_C(1));
S_3_Fix t3170 = f___real(t3168, t3169);
S_3_Fix t3171 = f___real(t3170, v20);
int32_t t3172 = v12.f5;
S_3_Fix t3173 = f_number_real_Fix_(v3, (((int64_t)t3172) - ((int64_t)v14)));
S_3_Fix t3174 = f___real(t3171, t3173);
S_3_Fix t3175 = f___real(t3174, v15);
v21 = t3175;
S_3_Fix t3176 = v11.f0;
S_3_Fix t3177 = v5.f1;
S_3_Fix t3178 = f___real_12(t3176, t3177);
S_3_Fix t3179 = v5.f2;
S_3_Fix t3180 = f___real_11(t3179, v16);
S_3_Fix t3181 = f_part_real(t3180, INT64_C(6));
S_3_Fix t3182 = f___real_10(t3178, t3181);
v22 = t3182;
int32_t t3183;
uint8_t t3184 = f___real_14(v4, v22);
uint8_t t3185 = t3184;
switch (t3185) {
case INT64_C(1):
{
S_3_Fix t3186 = f___real_12(v21, v22);
int32_t t3187 = f_ceiled_real_Fix_(t3186);
t3183 = t3187;
break;
}
default: {
t3183 = 1048576;
break;
}
}
int32_t t3188; if (__builtin_expect(__builtin_sub_overflow(t3183, v14, &t3188), 0)) tn_panic(217, 50331847, 0, 0);
v23 = t3188;
if ((v23 >= 0)) {
S_2_BwMind__14 * t3189 = v0->f1;
int32_t t3190 = t3189->f14;
int32_t t3191 = t3190 > v23 ? t3190 : v23;
v23 = t3191;
}
S_3_Fix t3192 = v7.f1;
S_2_BwMind__14 * t3193 = v0->f1;
S_3_Fix t3194 = t3193->f12;
S_3_Fix t3195 = f___real_12(t3192, t3194);
v24 = t3195;
uint8_t t3196 = f___real_14(v4, v24);
if ((!t3196)) {
return ((E2){ .tag = 1 });
}
S_3_Fix t3197 = f_number_real_Fix_(v3, ((int64_t)v23));
S_3_Fix t3198 = f___real_10(v6, t3197);
S_3_Fix t3199 = f___real_12(t3198, v24);
return ((E2){ .tag = 0, .v0_0 = ((S_2_Rank__32){ .f0 = 3, .f1 = v2, .f2 = t3199, .f3 = v23 }) });
}
static inline S_3_Fix f__absolute_real_Fix_(S_1_Battle__26 * v0, S_3_Fix v1) {
S_3_Fix t3200;
S_3_Fix t3201 = f_zero_real_Fix_(v0);
uint8_t t3202 = f___real_14(v1, t3201);
uint8_t t3203 = t3202;
switch (t3203) {
case INT64_C(1):
{
S_3_Fix t3204 = f_minus_real(v1);
t3200 = t3204;
break;
}
default: {
t3200 = v1;
break;
}
}
return t3200;
}
static inline S_2_Hill__39 f__hill_real_Fix_(S_2_Think__27 * v0, int32_t v1) {
S_3_Fix v2;
S_3_Fix v3;
S_3_Fix v4;
int32_t v5;
S_1_Battle__26 * t3205 = v0->f0;
S_3_Fix t3206 = f_zero_real_Fix_(t3205);
v2 = t3206;
S_2_BwMind__14 * t3207 = v0->f1;
S_3_Fix t3208 = t3207->f13;
v3 = t3208;
S_1_Battle__26 * t3209 = v0->f0;
S_3_Fix t3210 = f_zero_real_Fix_(t3209);
v4 = t3210;
tn_arr * t3211 = v0->f6;
int32_t t3212 = t3211->len;
int32_t t3213 = t3212;
tn_arr *r3214 = v0->f7; int64_t l3214 = r3214 ? r3214->len : 0; void *d3214 = r3214 ? r3214->p : 0;
tn_arr *r3215 = v0->f6; int64_t l3215 = r3215 ? r3215->len : 0; void *d3215 = r3215 ? r3215->p : 0;
tn_arr *r3216 = v0->f7; int64_t l3216 = r3216 ? r3216->len : 0; void *d3216 = r3216 ? r3216->p : 0;
tn_arr *r3217 = v0->f7; int64_t l3217 = r3217 ? r3217->len : 0; void *d3217 = r3217 ? r3217->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t3213, l3214) && tn_fits(INT64_C(0), 0, t3213, l3215) && tn_fits(INT64_C(0), 0, t3213, l3216) && tn_fits(INT64_C(0), 0, t3213, l3217), 1, 1.0)) {
for (v5 = 0; v5 < t3213; v5++) { 
S_3_Fix t3219 = ((S_3_Fix *)d3214)[(int64_t)v5];
S_3_Fix t3220 = f___real(v2, t3219);
v2 = t3220;
int32_t t3221 = ((int32_t *)d3215)[(int64_t)v5];
if ((t3221 == v1)) {
S_3_Fix t3222 = ((S_3_Fix *)d3216)[(int64_t)v5];
v4 = t3222;
} else {
S_3_Fix t3223 = ((S_3_Fix *)d3217)[(int64_t)v5];
S_3_Fix t3224 = f_least_real_Fix_(v3, t3223);
v3 = t3224;
}
}
} else {
for (v5 = 0; v5 < t3213; v5++) { 
tn_arr * t3226 = v0->f7;
int64_t t3227 = (int64_t)v5;
if (__builtin_expect((uint64_t)t3227 >= (uint64_t)t3226->len, 0)) tn_panic(1, 50331863, t3227, t3226->len);
S_3_Fix t3228 = ((S_3_Fix *)t3226->p)[t3227];
S_3_Fix t3229 = f___real(v2, t3228);
v2 = t3229;
tn_arr * t3230 = v0->f6;
int64_t t3231 = (int64_t)v5;
if (__builtin_expect((uint64_t)t3231 >= (uint64_t)t3230->len, 0)) tn_panic(1, 50331864, t3231, t3230->len);
int32_t t3232 = ((int32_t *)t3230->p)[t3231];
if ((t3232 == v1)) {
tn_arr * t3233 = v0->f7;
int64_t t3234 = (int64_t)v5;
if (__builtin_expect((uint64_t)t3234 >= (uint64_t)t3233->len, 0)) tn_panic(1, 50331864, t3234, t3233->len);
S_3_Fix t3235 = ((S_3_Fix *)t3233->p)[t3234];
v4 = t3235;
} else {
tn_arr * t3236 = v0->f7;
int64_t t3237 = (int64_t)v5;
if (__builtin_expect((uint64_t)t3237 >= (uint64_t)t3236->len, 0)) tn_panic(1, 50331864, t3237, t3236->len);
S_3_Fix t3238 = ((S_3_Fix *)t3236->p)[t3237];
S_3_Fix t3239 = f_least_real_Fix_(v3, t3238);
v3 = t3239;
}
}

}

return ((S_2_Hill__39){ .f0 = v4, .f1 = v2, .f2 = v3 });
}
static inline S_1_Spread__36 f_ways_to_own_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2) {
int32_t v3;
void * t3240 = tn_alloc(12);
*(void **)t3240 = (void *)f_ways_to_own_real_Fix__lambda;
*(int32_t *)((char *)t3240 + 8) = v2;
S_1_Spread__36 t3241 = f__ways_real_Fix_(v0, v1, t3240);
return t3241;
}
static inline S_1_Spread__36 f__ways_real_Fix_(S_1_Battle__26 * v0, int32_t v1, void * v2) {
S_3_Fix v3;
S_3_Fix v4;
S_3_Fix v5;
int32_t v6;
int32_t v7;
S_3_Fix v8;
S_3_Fix t3242 = f_endless_real_Fix_(v0);
v3 = t3242;
S_3_Fix t3243 = f_zero_real_Fix_(v0);
v4 = t3243;
S_3_Fix t3244 = f_zero_real_Fix_(v0);
v5 = t3244;
v6 = 0;
uint8_t t3245 = (v1 >= 0);
if (t3245) {
tn_arr * t3246 = v0->f0;
int32_t t3247 = t3246->len;
t3245 = (v1 < t3247);
}
uint8_t t3248 = t3245;
if (t3248) {
tn_arr * t3249 = v0->f0;
int64_t t3250 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3250 >= (uint64_t)t3249->len, 0)) tn_panic(1, 33554656, t3250, t3249->len);
int32_t t3251 = ((S_1_BwSpot__7 *)t3249->p)[t3250].f11;
t3248 = (t3251 != 0);
}
if (t3248) {
tn_arr * t3252 = v0->f0;
int32_t t3253 = t3252->len;
int32_t t3254 = t3253;
{
for (v7 = 0; v7 < t3254; v7++) { 
uint8_t t3256 = (v7 == v1);
if (!t3256) {
tn_arr * t3257 = v0->f0;
int64_t t3258 = (int64_t)v7;
if (__builtin_expect((uint64_t)t3258 >= (uint64_t)t3257->len, 0)) tn_panic(1, 33554658, t3258, t3257->len);
int32_t t3259 = ((S_1_BwSpot__7 *)t3257->p)[t3258].f5;
uint8_t t3260 = ((uint8_t (*)(void *, int32_t))*(void **)v2)(v2, t3259);
t3256 = (!t3260);
}
if (t3256) {
continue;
}
int32_t t3261; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t3261), 0)) tn_panic(217, 33554659, 0, 0);
v6 = t3261;
S_3_Fix t3262 = f_distance_real_Fix_(v0, v1, v7);
v8 = t3262;
S_3_Fix t3263 = f_zero_real_Fix_(v0);
uint8_t t3264 = f___real_14(v8, t3263);
if (t3264) {
continue;
}
S_3_Fix t3265 = f_least_real_Fix_(v3, v8);
v3 = t3265;
S_3_Fix t3266 = f_most_real_Fix_(v4, v8);
v4 = t3266;
S_3_Fix t3267 = f___real(v5, v8);
v5 = t3267;
}

}

}
S_3_Fix t3268;
S_3_Fix t3269 = f_endless_real_Fix_(v0);
uint8_t t3270 = f____real(v3, t3269);
uint8_t t3271 = t3270;
switch (t3271) {
case INT64_C(1):
{
S_3_Fix t3272 = f_zero_real_Fix_(v0);
t3268 = t3272;
break;
}
default: {
t3268 = v3;
break;
}
}
S_3_Fix t3273;
uint8_t t3274 = (v6 > 0);
switch (t3274) {
case INT64_C(1):
{
S_3_Fix t3275 = f_part_real(v5, ((int64_t)v6));
t3273 = t3275;
break;
}
default: {
S_3_Fix t3276 = f_zero_real_Fix_(v0);
t3273 = t3276;
break;
}
}
return ((S_1_Spread__36){ .f0 = t3268, .f1 = t3273, .f2 = v4 });
}
static uint8_t f__can_defend_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2, int32_t v3) {
S_1_Battle__29 * v4;
S_3_Float v5;
S_3_Float v6;
S_3_Float v7;
S_3_Float v8;
S_3_Float v9;
S_1_Battle__29 * t3277 = v0->f0;
v4 = t3277;
tn_arr * t3278 = v4->f0;
int64_t t3279 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3279 >= (uint64_t)t3278->len, 0)) tn_panic(1, 50331901, t3279, t3278->len);
int32_t t3280 = ((S_1_BwSpot__17 *)t3278->p)[t3279].f11;
if ((t3280 == 0)) {
return 0;
}
S_1_Spread__38 t3281 = f_ways_to_own_real_Float_(v4, v2, v1);
S_3_Float t3282 = t3281.f1;
v5 = t3282;
S_3_Float t3283 = f_zero_real_Float_(v4);
uint8_t t3284 = f____real_23(v5, t3283);
if (t3284) {
return 0;
}
S_1_Spread__38 t3285 = f_ways_to_own_real_Float_(v4, v2, v3);
S_3_Float t3286 = t3285.f1;
v6 = t3286;
S_3_Float t3287 = f_zero_real_Float_(v4);
uint8_t t3288 = f____real_23(v6, t3287);
if (t3288) {
return 1;
}
tn_arr * t3289 = v0->f2;
int64_t t3290 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3290 >= (uint64_t)t3289->len, 0)) tn_panic(1, 50331906, t3290, t3289->len);
S_3_Float t3291 = ((S_2_BwState__15 *)t3289->p)[t3290].f0;
S_3_Float t3292 = f_part_real_82(t3291, INT64_C(6));
S_3_Float t3293 = f_row_time_real_Float_(v4, v3);
S_3_Float t3294 = f___real_21(t3292, t3293);
v7 = t3294;
tn_arr * t3295 = v4->f3;
int64_t t3296 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3296 >= (uint64_t)t3295->len, 0)) tn_panic(1, 50331907, t3296, t3295->len);
S_3_Float t3297 = ((S_1_BwSide__19 *)t3295->p)[t3296].f1;
S_3_Float t3298 = f___real_22(v5, t3297);
v8 = t3298;
tn_arr * t3299 = v4->f3;
int64_t t3300 = (int64_t)v3;
if (__builtin_expect((uint64_t)t3300 >= (uint64_t)t3299->len, 0)) tn_panic(1, 50331908, t3300, t3299->len);
S_3_Float t3301 = ((S_1_BwSide__19 *)t3299->p)[t3300].f1;
S_3_Float t3302 = f___real_22(v6, t3301);
S_3_Float t3303 = f___real_19(t3302, v7);
v9 = t3303;
S_3_Float t3304 = f_zero_real_Float_(v4);
uint8_t t3305 = f___real_24(t3304, v8);
uint8_t t3306 = (!t3305);
if (!t3306) {
S_3_Float t3307 = f___real_22(v9, v8);
S_2_BwMind__24 * t3308 = v0->f1;
S_3_Float t3309 = t3308->f3;
uint8_t t3310 = f___real_24(t3307, t3309);
t3306 = (!t3310);
}
return t3306;
}
static int32_t f__smithies_real_Float_(S_2_Think__30 * v0, int32_t v1) {
S_1_Battle__29 * t3311 = v0->f0;
tn_arr * t3312 = t3311->f3;
int64_t t3313 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3313 >= (uint64_t)t3312->len, 0)) tn_panic(1, 50331756, t3313, t3312->len);
int32_t t3314 = ((S_1_BwSide__19 *)t3312->p)[t3313].f8;
int32_t t3315 = 4 < t3314 ? 4 : t3314;
return t3315;
}
static inline S_3_Float f__worth_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2, int32_t v3) {
S_1_Battle__29 * v4;
S_1_BwSpot__17 v5;
int32_t v6;
S_3_Float v7;
int32_t v8;
S_3_Float v9;
S_3_Float v10;
S_1_Battle__29 * t3316 = v0->f0;
v4 = t3316;
tn_arr * t3317 = v4->f0;
int64_t t3318 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3318 >= (uint64_t)t3317->len, 0)) tn_panic(1, 50331761, t3318, t3317->len);
S_1_BwSpot__17 t3319 = ((S_1_BwSpot__17 *)t3317->p)[t3318];
v5 = t3319;
int32_t t3320 = f__smithies_real_Float_(v0, v1);
v6 = t3320;
S_3_Float t3321 = f_zero_real_Float_(v4);
v7 = t3321;
tn_arr * t3322 = v4->f1;
int64_t t3323 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3323 >= (uint64_t)t3322->len, 0)) tn_panic(1, 50331764, t3323, t3322->len);
int32_t t3324 = ((S_1_BwPlan *)t3322->p)[t3323].f1;
uint8_t t3325 = (t3324 != 0);
if (!t3325) {
tn_arr * t3326 = v4->f1;
int64_t t3327 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3327 >= (uint64_t)t3326->len, 0)) tn_panic(1, 50331764, t3327, t3326->len);
int32_t t3328 = ((S_1_BwPlan *)t3326->p)[t3327].f2;
t3325 = (t3328 != 0);
}
if (t3325) {
S_3_Float t3329 = v4->f9;
S_0globals * t3330 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t3331 = t3330->f0;
int32_t t3332; if (__builtin_expect(__builtin_add_overflow(20, v6, &t3332), 0)) tn_panic(217, 50331765, 0, 0);
int64_t t3333 = (int64_t)t3332;
if (__builtin_expect((uint64_t)t3333 >= (uint64_t)t3331->len, 0)) tn_panic(1, 50331765, t3333, t3331->len);
int32_t t3334 = ((int32_t *)t3331->p)[t3333];
S_3_Float t3335 = f_ratio_real_88(t3329, ((int64_t)t3334), INT64_C(2));
v7 = t3335;
} else {
int32_t t3336 = v5.f6;
if ((t3336 == 1)) {
S_3_Float t3337 = v4->f9;
S_0globals * t3338 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t3339 = t3338->f0;
int32_t t3340 = 1 > v3 ? 1 : v3;
int32_t t3341 = 5 < t3340 ? 5 : t3340;
int32_t t3342; if (__builtin_expect(__builtin_add_overflow(((t3341 - 1) * 5), v6, &t3342), 0)) tn_panic(217, 50331767, 0, 0);
int64_t t3343 = (int64_t)t3342;
if (__builtin_expect((uint64_t)t3343 >= (uint64_t)t3339->len, 0)) tn_panic(1, 50331767, t3343, t3339->len);
int32_t t3344 = ((int32_t *)t3339->p)[t3343];
S_3_Float t3345 = f_ratio_real_88(t3337, ((int64_t)t3344), INT64_C(2));
v7 = t3345;
} else {
int32_t t3346 = v5.f6;
uint8_t t3347 = (t3346 == 2);
if (!t3347) {
int32_t t3348 = v5.f6;
t3347 = (t3348 == 3);
}
if (t3347) {
int32_t t3349 = f_count_role_real_Float_(v4, (-1), 1);
v8 = t3349;
S_3_Float t3350;
uint8_t t3351 = (v8 > 0);
switch (t3351) {
case INT64_C(1):
{
int32_t t3352 = f_count_role_real_Float_(v4, v1, 1);
S_3_Float t3353 = f_number_real_Float_(v4, (((int64_t)t3352) * INT64_C(2)));
S_3_Float t3354 = f_part_real_82(t3353, ((int64_t)v8));
t3350 = t3354;
break;
}
default: {
S_3_Float t3355 = f_zero_real_Float_(v4);
t3350 = t3355;
break;
}
}
v9 = t3350;
S_3_Float t3356;
int32_t t3357 = v5.f6;
uint8_t t3358 = (t3357 == 2);
switch (t3358) {
case INT64_C(1):
{
S_2_BwMind__24 * t3359 = v0->f1;
S_3_Float t3360 = t3359->f4;
t3356 = t3360;
break;
}
default: {
S_2_BwMind__24 * t3361 = v0->f1;
S_3_Float t3362 = t3361->f5;
t3356 = t3362;
break;
}
}
v10 = t3356;
S_3_Float t3363 = f_times_real_81(v10, INT64_C(5));
int32_t t3364 = f_ways_beside_real_Float_(v4, v2);
S_3_Float t3365 = f_times_real_81(t3363, ((int64_t)t3364));
S_3_Float t3366 = f___real_21(t3365, v9);
v7 = t3366;
}
}
}
tn_arr * t3367 = v0->f5;
int64_t t3368 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3368 >= (uint64_t)t3367->len, 0)) tn_panic(1, 50331774, t3368, t3367->len);
S_3_Float t3369 = ((S_3_Float *)t3367->p)[t3368];
S_3_Float t3370 = f___real_21(v7, t3369);
return t3370;
}
static E3 f__convert_to_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2, int32_t v3, S_3_Float v4) {
S_1_BwPlan v5;
S_3_Float v6;
S_1_Battle__29 * t3371 = v0->f0;
tn_arr * t3372 = t3371->f1;
int64_t t3373 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3373 >= (uint64_t)t3372->len, 0)) tn_panic(1, 50331937, t3373, t3372->len);
S_1_BwPlan t3374 = ((S_1_BwPlan *)t3372->p)[t3373];
v5 = t3374;
int32_t t3375 = f__converted(v5, v3);
if ((t3375 < 0)) {
return ((E3){ .tag = 1 });
}
uint8_t t3376 = (v3 == 5);
if (t3376) {
int32_t t3377 = v5.f11;
t3376 = (t3377 > 0);
}
uint8_t t3378 = t3376;
if (t3378) {
S_1_Battle__29 * t3379 = v0->f0;
tn_arr * t3380 = t3379->f3;
int64_t t3381 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3381 >= (uint64_t)t3380->len, 0)) tn_panic(1, 50331939, t3381, t3380->len);
int32_t t3382 = ((S_1_BwSide__19 *)t3380->p)[t3381].f8;
int32_t t3383 = v5.f11;
t3378 = (t3382 >= t3383);
}
if (t3378) {
return ((E3){ .tag = 1 });
}
S_1_Battle__29 * t3384 = v0->f0;
S_0globals * t3385 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t3386 = t3385->f2;
int32_t t3387; if (__builtin_expect(__builtin_sub_overflow(v3, 4, &t3387), 0)) tn_panic(217, 50331940, 0, 0);
int32_t t3388; if (__builtin_expect(__builtin_mul_overflow(t3387, 5, &t3388), 0)) tn_panic(217, 50331940, 0, 0);
int32_t t3389 = f__smithies_real_Float_(v0, v1);
int32_t t3390; if (__builtin_expect(__builtin_add_overflow(t3388, t3389, &t3390), 0)) tn_panic(217, 50331940, 0, 0);
int64_t t3391 = (int64_t)t3390;
if (__builtin_expect((uint64_t)t3391 >= (uint64_t)t3386->len, 0)) tn_panic(1, 50331940, t3391, t3386->len);
int32_t t3392 = ((int32_t *)t3386->p)[t3391];
S_3_Float t3393 = f_number_real_Float_(t3384, ((int64_t)t3392));
v6 = t3393;
uint8_t t3394 = f___real_24(v4, v6);
if ((!t3394)) {
return ((E3){ .tag = 1 });
}
int32_t t3395;
uint8_t t3396 = (v3 == 4);
switch (t3396) {
case INT64_C(1):
{
int32_t t3397 = v5.f8;
t3395 = t3397;
break;
}
default: {
int32_t t3398;
uint8_t t3399 = (v3 == 5);
switch (t3399) {
case INT64_C(1):
{
int32_t t3400 = v5.f10;
t3398 = t3400;
break;
}
default: {
int32_t t3401 = v5.f9;
t3398 = t3401;
break;
}
}
t3395 = t3398;
break;
}
}
return ((E3){ .tag = 0, .v0_0 = ((S_2_Rank__34){ .f0 = v3, .f1 = v2, .f2 = v6, .f3 = t3395 }) });
}
static E3 f__attack_rank_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2) {
S_1_Battle__29 * v3;
S_3_Float v4;
S_1_BwSpot__17 v5;
S_3_Float v6;
S_1_Spread__38 v7;
S_3_Float v8;
S_3_Float v9;
S_3_Float v10;
S_1_BwSide__19 v11;
S_2_BwState__15 v12;
S_3_Float v13;
int32_t v14;
S_3_Float v15;
S_3_Float v16;
S_3_Float v17;
S_3_Float v18;
S_3_Float v19;
S_3_Float v20;
S_3_Float v21;
S_3_Float v22;
int32_t v23;
S_3_Float v24;
S_1_Battle__29 * t3402 = v0->f0;
v3 = t3402;
S_3_Float t3403 = f_zero_real_Float_(v3);
v4 = t3403;
tn_arr * t3404 = v3->f0;
int64_t t3405 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3405 >= (uint64_t)t3404->len, 0)) tn_panic(1, 50331817, t3405, t3404->len);
S_1_BwSpot__17 t3406 = ((S_1_BwSpot__17 *)t3404->p)[t3405];
v5 = t3406;
int32_t t3407 = v5.f11;
if ((t3407 == 0)) {
return ((E3){ .tag = 1 });
}
int32_t t3408 = v5.f7;
S_3_Float t3409 = f__worth_real_Float_(v0, v1, v2, t3408);
int32_t t3410 = v5.f7;
int32_t t3411; if (__builtin_expect(__builtin_sub_overflow(t3410, 1, &t3411), 0)) tn_panic(217, 50331819, 0, 0);
S_3_Float t3412 = f__worth_real_Float_(v0, v1, v2, t3411);
S_3_Float t3413 = f___real_19(t3409, t3412);
v6 = t3413;
S_1_Spread__38 t3414 = f_ways_to_own_real_Float_(v3, v2, v1);
v7 = t3414;
S_3_Float t3415 = v3->f9;
S_3_Float t3416 = f_ratio_real_88(t3415, INT64_C(1), INT64_C(2));
v8 = t3416;
S_2_BwMind__24 * t3417 = v0->f1;
S_3_Float t3418 = t3417->f0;
v9 = t3418;
S_3_Float t3419 = v7.f2;
v10 = t3419;
uint8_t t3420 = f____real_23(v9, v4);
if (t3420) {
S_3_Float t3421 = v7.f0;
v10 = t3421;
} else {
uint8_t t3422 = f___real_24(v9, v8);
if (t3422) {
S_3_Float t3423 = v7.f0;
S_3_Float t3424 = v7.f1;
S_3_Float t3425 = f_times_real_81(v9, INT64_C(2));
S_3_Float t3426 = f__lerp_real_Float_(t3423, t3424, t3425);
v10 = t3426;
} else {
uint8_t t3427 = f____real_23(v9, v8);
if (t3427) {
S_3_Float t3428 = v7.f1;
v10 = t3428;
} else {
S_3_Float t3429 = f_number_real_Float_(v3, INT64_C(1));
uint8_t t3430 = f___real_24(v9, t3429);
if (t3430) {
S_3_Float t3431 = v7.f1;
S_3_Float t3432 = v7.f2;
S_3_Float t3433 = f___real_20(v9, v8);
S_3_Float t3434 = f_times_real_81(t3433, INT64_C(2));
S_3_Float t3435 = f__lerp_real_Float_(t3431, t3432, t3434);
v10 = t3435;
}
}
}
}
uint8_t t3436 = f____real_23(v10, v4);
if (t3436) {
return ((E3){ .tag = 1 });
}
tn_arr * t3437 = v3->f3;
int64_t t3438 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3438 >= (uint64_t)t3437->len, 0)) tn_panic(1, 50331834, t3438, t3437->len);
S_1_BwSide__19 t3439 = ((S_1_BwSide__19 *)t3437->p)[t3438];
v11 = t3439;
tn_arr * t3440 = v0->f2;
int64_t t3441 = (int64_t)v2;
if (__builtin_expect((uint64_t)t3441 >= (uint64_t)t3440->len, 0)) tn_panic(1, 50331835, t3441, t3440->len);
S_2_BwState__15 t3442 = ((S_2_BwState__15 *)t3440->p)[t3441];
v12 = t3442;
S_2_BwMind__24 * t3443 = v0->f1;
S_3_Float t3444 = t3443->f6;
S_3_Float t3445 = f___real_21(v10, t3444);
S_3_Float t3446 = v11.f1;
S_3_Float t3447 = f___real_22(t3445, t3446);
v13 = t3447;
int32_t t3448 = f__friends_coming_real_Float_(v0, v2, v1);
v14 = t3448;
S_3_Float t3449;
int32_t t3450 = v5.f5;
uint8_t t3451 = (t3450 == 0);
switch (t3451) {
case INT64_C(1):
{
S_3_Float t3452 = f__counter_attack_real_Float_(v0, v1, v2);
t3449 = t3452;
break;
}
default: {
S_3_Float t3453 = f__help_real_Float_(v0, v2, v13);
t3449 = t3453;
break;
}
}
v15 = t3449;
S_3_Float t3454 = f_row_time_real_Float_(v3, v1);
v16 = t3454;
S_3_Float t3455 = v5.f2;
S_3_Float t3456 = f___real_21(t3455, v13);
int32_t t3457 = v5.f9;
S_3_Float t3458 = f_number_real_Float_(v3, ((int64_t)t3457));
S_3_Float t3459 = v12.f0;
S_3_Float t3460 = f___real_20(t3458, t3459);
S_3_Float t3461 = f_most_real_Float_(v4, t3460);
S_3_Float t3462 = f_least_real_Float_(t3456, t3461);
v17 = t3462;
S_3_Float t3463 = v12.f0;
S_3_Float t3464 = f___real_19(t3463, v17);
S_3_Float t3465 = v5.f1;
S_3_Float t3466 = f___real_21(t3464, t3465);
S_3_Float t3467 = v11.f0;
S_3_Float t3468 = f___real_22(t3466, t3467);
v18 = t3468;
S_3_Float t3469 = f_part_real_82(v18, INT64_C(6));
int64_t t3470 = f_floored_real_89(t3469);
S_3_Float t3471 = f_times_real_81(v16, t3470);
v19 = t3471;
S_3_Float t3472 = v5.f2;
S_3_Float t3473 = f___real_21(t3472, v19);
S_3_Float t3474 = f_most_real_Float_(v17, t3473);
v20 = t3474;
S_3_Float t3475 = v12.f0;
S_3_Float t3476 = f_number_real_Float_(v3, INT64_C(1));
S_3_Float t3477 = f___real_19(t3475, t3476);
S_3_Float t3478 = f___real_19(t3477, v20);
int32_t t3479 = v12.f5;
S_3_Float t3480 = f_number_real_Float_(v3, (((int64_t)t3479) - ((int64_t)v14)));
S_3_Float t3481 = f___real_19(t3478, t3480);
S_3_Float t3482 = f___real_19(t3481, v15);
v21 = t3482;
S_3_Float t3483 = v11.f0;
S_3_Float t3484 = v5.f1;
S_3_Float t3485 = f___real_22(t3483, t3484);
S_3_Float t3486 = v5.f2;
S_3_Float t3487 = f___real_21(t3486, v16);
S_3_Float t3488 = f_part_real_82(t3487, INT64_C(6));
S_3_Float t3489 = f___real_20(t3485, t3488);
v22 = t3489;
int32_t t3490;
uint8_t t3491 = f___real_24(v4, v22);
uint8_t t3492 = t3491;
switch (t3492) {
case INT64_C(1):
{
S_3_Float t3493 = f___real_22(v21, v22);
int32_t t3494 = f_ceiled_real_Float_(t3493);
t3490 = t3494;
break;
}
default: {
t3490 = 1048576;
break;
}
}
int32_t t3495; if (__builtin_expect(__builtin_sub_overflow(t3490, v14, &t3495), 0)) tn_panic(217, 50331847, 0, 0);
v23 = t3495;
if ((v23 >= 0)) {
S_2_BwMind__24 * t3496 = v0->f1;
int32_t t3497 = t3496->f14;
int32_t t3498 = t3497 > v23 ? t3497 : v23;
v23 = t3498;
}
S_3_Float t3499 = v7.f1;
S_2_BwMind__24 * t3500 = v0->f1;
S_3_Float t3501 = t3500->f12;
S_3_Float t3502 = f___real_22(t3499, t3501);
v24 = t3502;
uint8_t t3503 = f___real_24(v4, v24);
if ((!t3503)) {
return ((E3){ .tag = 1 });
}
S_3_Float t3504 = f_number_real_Float_(v3, ((int64_t)v23));
S_3_Float t3505 = f___real_20(v6, t3504);
S_3_Float t3506 = f___real_22(t3505, v24);
return ((E3){ .tag = 0, .v0_0 = ((S_2_Rank__34){ .f0 = 3, .f1 = v2, .f2 = t3506, .f3 = v23 }) });
}
static inline S_3_Float f__absolute_real_Float_(S_1_Battle__29 * v0, S_3_Float v1) {
S_3_Float t3507;
S_3_Float t3508 = f_zero_real_Float_(v0);
uint8_t t3509 = f___real_24(v1, t3508);
uint8_t t3510 = t3509;
switch (t3510) {
case INT64_C(1):
{
S_3_Float t3511 = f_minus_real_86(v1);
t3507 = t3511;
break;
}
default: {
t3507 = v1;
break;
}
}
return t3507;
}
static inline S_2_Hill__40 f__hill_real_Float_(S_2_Think__30 * v0, int32_t v1) {
S_3_Float v2;
S_3_Float v3;
S_3_Float v4;
int32_t v5;
S_1_Battle__29 * t3512 = v0->f0;
S_3_Float t3513 = f_zero_real_Float_(t3512);
v2 = t3513;
S_2_BwMind__24 * t3514 = v0->f1;
S_3_Float t3515 = t3514->f13;
v3 = t3515;
S_1_Battle__29 * t3516 = v0->f0;
S_3_Float t3517 = f_zero_real_Float_(t3516);
v4 = t3517;
tn_arr * t3518 = v0->f6;
int32_t t3519 = t3518->len;
int32_t t3520 = t3519;
tn_arr *r3521 = v0->f7; int64_t l3521 = r3521 ? r3521->len : 0; void *d3521 = r3521 ? r3521->p : 0;
tn_arr *r3522 = v0->f6; int64_t l3522 = r3522 ? r3522->len : 0; void *d3522 = r3522 ? r3522->p : 0;
tn_arr *r3523 = v0->f7; int64_t l3523 = r3523 ? r3523->len : 0; void *d3523 = r3523 ? r3523->p : 0;
tn_arr *r3524 = v0->f7; int64_t l3524 = r3524 ? r3524->len : 0; void *d3524 = r3524 ? r3524->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t3520, l3521) && tn_fits(INT64_C(0), 0, t3520, l3522) && tn_fits(INT64_C(0), 0, t3520, l3523) && tn_fits(INT64_C(0), 0, t3520, l3524), 1, 1.0)) {
for (v5 = 0; v5 < t3520; v5++) { 
S_3_Float t3526 = ((S_3_Float *)d3521)[(int64_t)v5];
S_3_Float t3527 = f___real_19(v2, t3526);
v2 = t3527;
int32_t t3528 = ((int32_t *)d3522)[(int64_t)v5];
if ((t3528 == v1)) {
S_3_Float t3529 = ((S_3_Float *)d3523)[(int64_t)v5];
v4 = t3529;
} else {
S_3_Float t3530 = ((S_3_Float *)d3524)[(int64_t)v5];
S_3_Float t3531 = f_least_real_Float_(v3, t3530);
v3 = t3531;
}
}
} else {
for (v5 = 0; v5 < t3520; v5++) { 
tn_arr * t3533 = v0->f7;
int64_t t3534 = (int64_t)v5;
if (__builtin_expect((uint64_t)t3534 >= (uint64_t)t3533->len, 0)) tn_panic(1, 50331863, t3534, t3533->len);
S_3_Float t3535 = ((S_3_Float *)t3533->p)[t3534];
S_3_Float t3536 = f___real_19(v2, t3535);
v2 = t3536;
tn_arr * t3537 = v0->f6;
int64_t t3538 = (int64_t)v5;
if (__builtin_expect((uint64_t)t3538 >= (uint64_t)t3537->len, 0)) tn_panic(1, 50331864, t3538, t3537->len);
int32_t t3539 = ((int32_t *)t3537->p)[t3538];
if ((t3539 == v1)) {
tn_arr * t3540 = v0->f7;
int64_t t3541 = (int64_t)v5;
if (__builtin_expect((uint64_t)t3541 >= (uint64_t)t3540->len, 0)) tn_panic(1, 50331864, t3541, t3540->len);
S_3_Float t3542 = ((S_3_Float *)t3540->p)[t3541];
v4 = t3542;
} else {
tn_arr * t3543 = v0->f7;
int64_t t3544 = (int64_t)v5;
if (__builtin_expect((uint64_t)t3544 >= (uint64_t)t3543->len, 0)) tn_panic(1, 50331864, t3544, t3543->len);
S_3_Float t3545 = ((S_3_Float *)t3543->p)[t3544];
S_3_Float t3546 = f_least_real_Float_(v3, t3545);
v3 = t3546;
}
}

}

return ((S_2_Hill__40){ .f0 = v4, .f1 = v2, .f2 = v3 });
}
static inline S_1_Spread__38 f_ways_to_own_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2) {
int32_t v3;
void * t3547 = tn_alloc(12);
*(void **)t3547 = (void *)f_ways_to_own_real_Float__lambda;
*(int32_t *)((char *)t3547 + 8) = v2;
S_1_Spread__38 t3548 = f__ways_real_Float_(v0, v1, t3547);
return t3548;
}
static inline S_1_Spread__38 f__ways_real_Float_(S_1_Battle__29 * v0, int32_t v1, void * v2) {
S_3_Float v3;
S_3_Float v4;
S_3_Float v5;
int32_t v6;
int32_t v7;
S_3_Float v8;
S_3_Float t3549 = f_endless_real_Float_(v0);
v3 = t3549;
S_3_Float t3550 = f_zero_real_Float_(v0);
v4 = t3550;
S_3_Float t3551 = f_zero_real_Float_(v0);
v5 = t3551;
v6 = 0;
uint8_t t3552 = (v1 >= 0);
if (t3552) {
tn_arr * t3553 = v0->f0;
int32_t t3554 = t3553->len;
t3552 = (v1 < t3554);
}
uint8_t t3555 = t3552;
if (t3555) {
tn_arr * t3556 = v0->f0;
int64_t t3557 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3557 >= (uint64_t)t3556->len, 0)) tn_panic(1, 33554656, t3557, t3556->len);
int32_t t3558 = ((S_1_BwSpot__17 *)t3556->p)[t3557].f11;
t3555 = (t3558 != 0);
}
if (t3555) {
tn_arr * t3559 = v0->f0;
int32_t t3560 = t3559->len;
int32_t t3561 = t3560;
{
for (v7 = 0; v7 < t3561; v7++) { 
uint8_t t3563 = (v7 == v1);
if (!t3563) {
tn_arr * t3564 = v0->f0;
int64_t t3565 = (int64_t)v7;
if (__builtin_expect((uint64_t)t3565 >= (uint64_t)t3564->len, 0)) tn_panic(1, 33554658, t3565, t3564->len);
int32_t t3566 = ((S_1_BwSpot__17 *)t3564->p)[t3565].f5;
uint8_t t3567 = ((uint8_t (*)(void *, int32_t))*(void **)v2)(v2, t3566);
t3563 = (!t3567);
}
if (t3563) {
continue;
}
int32_t t3568; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t3568), 0)) tn_panic(217, 33554659, 0, 0);
v6 = t3568;
S_3_Float t3569 = f_distance_real_Float_(v0, v1, v7);
v8 = t3569;
S_3_Float t3570 = f_zero_real_Float_(v0);
uint8_t t3571 = f___real_24(v8, t3570);
if (t3571) {
continue;
}
S_3_Float t3572 = f_least_real_Float_(v3, v8);
v3 = t3572;
S_3_Float t3573 = f_most_real_Float_(v4, v8);
v4 = t3573;
S_3_Float t3574 = f___real_19(v5, v8);
v5 = t3574;
}

}

}
S_3_Float t3575;
S_3_Float t3576 = f_endless_real_Float_(v0);
uint8_t t3577 = f____real_23(v3, t3576);
uint8_t t3578 = t3577;
switch (t3578) {
case INT64_C(1):
{
S_3_Float t3579 = f_zero_real_Float_(v0);
t3575 = t3579;
break;
}
default: {
t3575 = v3;
break;
}
}
S_3_Float t3580;
uint8_t t3581 = (v6 > 0);
switch (t3581) {
case INT64_C(1):
{
S_3_Float t3582 = f_part_real_82(v5, ((int64_t)v6));
t3580 = t3582;
break;
}
default: {
S_3_Float t3583 = f_zero_real_Float_(v0);
t3580 = t3583;
break;
}
}
return ((S_1_Spread__38){ .f0 = t3575, .f1 = t3580, .f2 = v4 });
}
static int32_t f_count_role_real_Fix_(S_1_Battle__26 * v0, int32_t v1, int32_t v2) {
int32_t v3;
S_1_BwSpot__7 v4;
v3 = 0;
tn_arr * t3584 = v0->f0;
tn_arr * t3585 = t3584;
int32_t t3586 = t3585->len;
if (tn_counts(v3, INT64_C(1), t3586)) {
for (int64_t it3585 = 0; it3585 < t3586; it3585++) { 
v4 = ((S_1_BwSpot__7 *)t3585->p)[it3585];
int32_t t3588 = v4.f6;
uint8_t t3589 = (t3588 == v2);
if (t3589) {
uint8_t t3590 = (v1 < 0);
if (!t3590) {
int32_t t3591 = v4.f5;
t3590 = (t3591 == v1);
}
t3589 = t3590;
}
if (t3589) {
v3 = (v3 + 1);
}
}

} else
for (int64_t it3585 = 0; it3585 < t3586; it3585++) { 
v4 = ((S_1_BwSpot__7 *)t3585->p)[it3585];
int32_t t3593 = v4.f6;
uint8_t t3594 = (t3593 == v2);
if (t3594) {
uint8_t t3595 = (v1 < 0);
if (!t3595) {
int32_t t3596 = v4.f5;
t3595 = (t3596 == v1);
}
t3594 = t3595;
}
if (t3594) {
int32_t t3597; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t3597), 0)) tn_panic(217, 33554702, 0, 0);
v3 = t3597;
}
}


return v3;
}
static inline S_3_Fix f__lerp_real_Fix_(S_3_Fix v0, S_3_Fix v1, S_3_Fix v2) {
S_3_Fix t3598 = f___real_10(v1, v0);
S_3_Fix t3599 = f___real_11(t3598, v2);
S_3_Fix t3600 = f___real(v0, t3599);
return t3600;
}
static int32_t f__friends_coming_real_Fix_(S_2_Think__27 * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
v3 = 0;
S_1_Battle__26 * t3601 = v0->f0;
int32_t t3602 = t3601->f7;
int32_t t3603 = t3602;
{
for (v4 = 0; v4 < t3603; v4++) { 
tn_arr * t3605 = v0->f3;
S_1_Battle__26 * t3606 = v0->f0;
int32_t t3607 = t3606->f7;
int32_t t3608; if (__builtin_expect(__builtin_mul_overflow(v1, t3607, &t3608), 0)) tn_panic(217, 50331808, 0, 0);
int32_t t3609; if (__builtin_expect(__builtin_add_overflow(t3608, v4, &t3609), 0)) tn_panic(217, 50331808, 0, 0);
int64_t t3610 = (int64_t)t3609;
if (__builtin_expect((uint64_t)t3610 >= (uint64_t)t3605->len, 0)) tn_panic(1, 50331808, t3610, t3605->len);
int32_t t3611 = ((int32_t *)t3605->p)[t3610];
v5 = t3611;
uint8_t t3612 = (v5 != 0);
if (t3612) {
S_1_Battle__26 * t3613 = v0->f0;
uint8_t t3614 = f_ally_real_Fix_(t3613, v4, v2);
t3612 = t3614;
}
if (t3612) {
int32_t t3615; if (__builtin_expect(__builtin_add_overflow(v3, v5, &t3615), 0)) tn_panic(217, 50331809, 0, 0);
v3 = t3615;
}
}

}

return v3;
}
static inline S_3_Fix f__help_real_Fix_(S_2_Think__27 * v0, int32_t v1, S_3_Fix v2) {
S_1_Battle__26 * v3;
int32_t v4;
S_3_Fix v5;
S_3_Fix v6;
S_2_BwState__5 v7;
S_3_Fix v8;
S_1_Battle__26 * t3616 = v0->f0;
v3 = t3616;
tn_arr * t3617 = v3->f0;
int64_t t3618 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3618 >= (uint64_t)t3617->len, 0)) tn_panic(1, 50331795, t3618, t3617->len);
int32_t t3619 = ((S_1_BwSpot__7 *)t3617->p)[t3618].f5;
v4 = t3619;
S_1_Spread__36 t3620 = f_ways_to_own_real_Fix_(v3, v1, v4);
S_3_Fix t3621 = t3620.f1;
v5 = t3621;
S_3_Fix t3622 = f_zero_real_Fix_(v3);
uint8_t t3623 = f____real(v5, t3622);
if (t3623) {
S_3_Fix t3624 = f_zero_real_Fix_(v3);
return t3624;
}
S_3_Fix t3625 = f_number_real_Fix_(v3, INT64_C(6));
tn_arr * t3626 = v3->f3;
int64_t t3627 = (int64_t)v4;
if (__builtin_expect((uint64_t)t3627 >= (uint64_t)t3626->len, 0)) tn_panic(1, 50331798, t3627, t3626->len);
S_3_Fix t3628 = ((S_1_BwSide__9 *)t3626->p)[t3627].f1;
S_3_Fix t3629 = f___real_12(v5, t3628);
S_3_Fix t3630 = f___real_10(v2, t3629);
S_3_Fix t3631 = f___real_11(t3625, t3630);
S_3_Fix t3632 = f_row_time_real_Fix_(v3, v4);
S_3_Fix t3633 = f___real_12(t3631, t3632);
v6 = t3633;
tn_arr * t3634 = v0->f2;
int64_t t3635 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3635 >= (uint64_t)t3634->len, 0)) tn_panic(1, 50331799, t3635, t3634->len);
S_2_BwState__5 t3636 = ((S_2_BwState__5 *)t3634->p)[t3635];
v7 = t3636;
tn_arr * t3637 = v3->f3;
int64_t t3638 = (int64_t)v4;
if (__builtin_expect((uint64_t)t3638 >= (uint64_t)t3637->len, 0)) tn_panic(1, 50331800, t3638, t3637->len);
int32_t t3639 = ((S_1_BwSide__9 *)t3637->p)[t3638].f6;
int32_t t3640 = v7.f7;
S_3_Fix t3641 = f_number_real_Fix_(v3, (((int64_t)t3639) - ((int64_t)t3640)));
S_3_Fix t3642 = v7.f0;
S_3_Fix t3643 = f___real_10(t3641, t3642);
v8 = t3643;
S_3_Fix t3644 = f_zero_real_Fix_(v3);
uint8_t t3645 = f___real_14(v6, t3644);
if (t3645) {
S_3_Fix t3646 = f_zero_real_Fix_(v3);
return t3646;
}
S_3_Fix t3647;
uint8_t t3648 = f___real_14(v8, v6);
uint8_t t3649 = t3648;
switch (t3649) {
case INT64_C(1):
{
t3647 = v8;
break;
}
default: {
t3647 = v6;
break;
}
}
return t3647;
}
static int32_t f_count_role_real_Float_(S_1_Battle__29 * v0, int32_t v1, int32_t v2) {
int32_t v3;
S_1_BwSpot__17 v4;
v3 = 0;
tn_arr * t3650 = v0->f0;
tn_arr * t3651 = t3650;
int32_t t3652 = t3651->len;
if (tn_counts(v3, INT64_C(1), t3652)) {
for (int64_t it3651 = 0; it3651 < t3652; it3651++) { 
v4 = ((S_1_BwSpot__17 *)t3651->p)[it3651];
int32_t t3654 = v4.f6;
uint8_t t3655 = (t3654 == v2);
if (t3655) {
uint8_t t3656 = (v1 < 0);
if (!t3656) {
int32_t t3657 = v4.f5;
t3656 = (t3657 == v1);
}
t3655 = t3656;
}
if (t3655) {
v3 = (v3 + 1);
}
}

} else
for (int64_t it3651 = 0; it3651 < t3652; it3651++) { 
v4 = ((S_1_BwSpot__17 *)t3651->p)[it3651];
int32_t t3659 = v4.f6;
uint8_t t3660 = (t3659 == v2);
if (t3660) {
uint8_t t3661 = (v1 < 0);
if (!t3661) {
int32_t t3662 = v4.f5;
t3661 = (t3662 == v1);
}
t3660 = t3661;
}
if (t3660) {
int32_t t3663; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t3663), 0)) tn_panic(217, 33554702, 0, 0);
v3 = t3663;
}
}


return v3;
}
static inline S_3_Float f__lerp_real_Float_(S_3_Float v0, S_3_Float v1, S_3_Float v2) {
S_3_Float t3664 = f___real_20(v1, v0);
S_3_Float t3665 = f___real_21(t3664, v2);
S_3_Float t3666 = f___real_19(v0, t3665);
return t3666;
}
static int32_t f__friends_coming_real_Float_(S_2_Think__30 * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
v3 = 0;
S_1_Battle__29 * t3667 = v0->f0;
int32_t t3668 = t3667->f7;
int32_t t3669 = t3668;
{
for (v4 = 0; v4 < t3669; v4++) { 
tn_arr * t3671 = v0->f3;
S_1_Battle__29 * t3672 = v0->f0;
int32_t t3673 = t3672->f7;
int32_t t3674; if (__builtin_expect(__builtin_mul_overflow(v1, t3673, &t3674), 0)) tn_panic(217, 50331808, 0, 0);
int32_t t3675; if (__builtin_expect(__builtin_add_overflow(t3674, v4, &t3675), 0)) tn_panic(217, 50331808, 0, 0);
int64_t t3676 = (int64_t)t3675;
if (__builtin_expect((uint64_t)t3676 >= (uint64_t)t3671->len, 0)) tn_panic(1, 50331808, t3676, t3671->len);
int32_t t3677 = ((int32_t *)t3671->p)[t3676];
v5 = t3677;
uint8_t t3678 = (v5 != 0);
if (t3678) {
S_1_Battle__29 * t3679 = v0->f0;
uint8_t t3680 = f_ally_real_Float_(t3679, v4, v2);
t3678 = t3680;
}
if (t3678) {
int32_t t3681; if (__builtin_expect(__builtin_add_overflow(v3, v5, &t3681), 0)) tn_panic(217, 50331809, 0, 0);
v3 = t3681;
}
}

}

return v3;
}
static inline S_3_Float f__help_real_Float_(S_2_Think__30 * v0, int32_t v1, S_3_Float v2) {
S_1_Battle__29 * v3;
int32_t v4;
S_3_Float v5;
S_3_Float v6;
S_2_BwState__15 v7;
S_3_Float v8;
S_1_Battle__29 * t3682 = v0->f0;
v3 = t3682;
tn_arr * t3683 = v3->f0;
int64_t t3684 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3684 >= (uint64_t)t3683->len, 0)) tn_panic(1, 50331795, t3684, t3683->len);
int32_t t3685 = ((S_1_BwSpot__17 *)t3683->p)[t3684].f5;
v4 = t3685;
S_1_Spread__38 t3686 = f_ways_to_own_real_Float_(v3, v1, v4);
S_3_Float t3687 = t3686.f1;
v5 = t3687;
S_3_Float t3688 = f_zero_real_Float_(v3);
uint8_t t3689 = f____real_23(v5, t3688);
if (t3689) {
S_3_Float t3690 = f_zero_real_Float_(v3);
return t3690;
}
S_3_Float t3691 = f_number_real_Float_(v3, INT64_C(6));
tn_arr * t3692 = v3->f3;
int64_t t3693 = (int64_t)v4;
if (__builtin_expect((uint64_t)t3693 >= (uint64_t)t3692->len, 0)) tn_panic(1, 50331798, t3693, t3692->len);
S_3_Float t3694 = ((S_1_BwSide__19 *)t3692->p)[t3693].f1;
S_3_Float t3695 = f___real_22(v5, t3694);
S_3_Float t3696 = f___real_20(v2, t3695);
S_3_Float t3697 = f___real_21(t3691, t3696);
S_3_Float t3698 = f_row_time_real_Float_(v3, v4);
S_3_Float t3699 = f___real_22(t3697, t3698);
v6 = t3699;
tn_arr * t3700 = v0->f2;
int64_t t3701 = (int64_t)v1;
if (__builtin_expect((uint64_t)t3701 >= (uint64_t)t3700->len, 0)) tn_panic(1, 50331799, t3701, t3700->len);
S_2_BwState__15 t3702 = ((S_2_BwState__15 *)t3700->p)[t3701];
v7 = t3702;
tn_arr * t3703 = v3->f3;
int64_t t3704 = (int64_t)v4;
if (__builtin_expect((uint64_t)t3704 >= (uint64_t)t3703->len, 0)) tn_panic(1, 50331800, t3704, t3703->len);
int32_t t3705 = ((S_1_BwSide__19 *)t3703->p)[t3704].f6;
int32_t t3706 = v7.f7;
S_3_Float t3707 = f_number_real_Float_(v3, (((int64_t)t3705) - ((int64_t)t3706)));
S_3_Float t3708 = v7.f0;
S_3_Float t3709 = f___real_20(t3707, t3708);
v8 = t3709;
S_3_Float t3710 = f_zero_real_Float_(v3);
uint8_t t3711 = f___real_24(v6, t3710);
if (t3711) {
S_3_Float t3712 = f_zero_real_Float_(v3);
return t3712;
}
S_3_Float t3713;
uint8_t t3714 = f___real_24(v8, v6);
uint8_t t3715 = t3714;
switch (t3715) {
case INT64_C(1):
{
t3713 = v8;
break;
}
default: {
t3713 = v6;
break;
}
}
return t3713;
}
static uint8_t f_ways_to_enemies_real_Fix__lambda(void * v0, int32_t v1) {
uint8_t t3716 = (v1 != 0);
if (t3716) {
S_1_Battle__26 * t3717 = *(S_1_Battle__26 * *)((char *)v0 + 8);
#if __SIZEOF_POINTER__ == 8
int32_t t3718 = *(int32_t *)((char *)v0 + 16);
#else
int32_t t3718 = *(int32_t *)((char *)v0 + 12);
#endif
uint8_t t3719 = f_ally_real_Fix_(t3717, v1, t3718);
t3716 = (!t3719);
}
return t3716;
}
static uint8_t f_ways_to_enemies_real_Float__lambda(void * v0, int32_t v1) {
uint8_t t3720 = (v1 != 0);
if (t3720) {
S_1_Battle__29 * t3721 = *(S_1_Battle__29 * *)((char *)v0 + 8);
#if __SIZEOF_POINTER__ == 8
int32_t t3722 = *(int32_t *)((char *)v0 + 16);
#else
int32_t t3722 = *(int32_t *)((char *)v0 + 12);
#endif
uint8_t t3723 = f_ally_real_Float_(t3721, v1, t3722);
t3720 = (!t3723);
}
return t3720;
}
static uint8_t f_ways_to_own_real_Fix__lambda(void * v0, int32_t v1) {
int32_t t3724 = *(int32_t *)((char *)v0 + 8);
return (v1 == t3724);
}
static uint8_t f_ways_to_own_real_Float__lambda(void * v0, int32_t v1) {
int32_t t3725 = *(int32_t *)((char *)v0 + 8);
return (v1 == t3725);
}
const char nemi_bunker_wars_fdg_files[] = {48,32,34,110,101,109,105,95,98,117,110,107,101,114,95,119,97,114,115,95,102,100,103,46,102,100,103,34,10,52,56,32,34,98,97,116,116,108,101,46,102,100,103,34,10,51,51,55,32,34,114,97,110,107,115,46,102,100,103,34,10,57,53,52,32,34,114,101,97,108,46,102,100,103,34,10,49,50,54,56,32,34,60,115,116,100,62,47,109,97,116,104,46,102,100,103,34,10,49,51,50,55,32,34,60,115,116,100,62,47,109,97,116,104,47,105,110,116,101,114,110,97,108,47,99,111,114,101,46,102,100,103,34,10,0};

// ---- exported functions (src/export.rs) ----
/* nemi_bunker_wars_fdg.h: the C interface of the Fledge library nemi_bunker_wars_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_bunker_wars_fdg_keep() keeps it until nemi_bunker_wars_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_BUNKER_WARS_FDG_H
#define FLEDGE_NEMI_BUNKER_WARS_FDG_H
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
typedef struct Fix { int64_t raw; } Fix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Fix) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Fix) == 8);
FL_STATIC_ASSERT(offsetof(Fix, raw) == 0);
typedef struct BwState__5 { Fix available; Fix attack_coming; Fix defense_coming; Fix attack; Fix defense; int32_t coming; int32_t attackers; int32_t defenders; int32_t enemy; } BwState__5; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwState__5) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwState__5) == 8);
FL_STATIC_ASSERT(offsetof(BwState__5, available) == 0);
FL_STATIC_ASSERT(offsetof(BwState__5, attack_coming) == 8);
FL_STATIC_ASSERT(offsetof(BwState__5, defense_coming) == 16);
FL_STATIC_ASSERT(offsetof(BwState__5, attack) == 24);
FL_STATIC_ASSERT(offsetof(BwState__5, defense) == 32);
FL_STATIC_ASSERT(offsetof(BwState__5, coming) == 40);
FL_STATIC_ASSERT(offsetof(BwState__5, attackers) == 44);
FL_STATIC_ASSERT(offsetof(BwState__5, defenders) == 48);
FL_STATIC_ASSERT(offsetof(BwState__5, enemy) == 52);
typedef struct BwScene__6 { Fix time; Fix row_distance; Fix release; int32_t rows; int32_t slots; int32_t me; } BwScene__6; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScene__6) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScene__6) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__6, time) == 0);
FL_STATIC_ASSERT(offsetof(BwScene__6, row_distance) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__6, release) == 16);
FL_STATIC_ASSERT(offsetof(BwScene__6, rows) == 24);
FL_STATIC_ASSERT(offsetof(BwScene__6, slots) == 28);
FL_STATIC_ASSERT(offsetof(BwScene__6, me) == 32);
typedef struct BwSpot__7 { Fix defense; Fix next_defense; Fix production; Fix screen_time; int32_t kind; int32_t owner; int32_t role; int32_t level; int32_t units; int32_t room; int32_t leaving; int32_t on_screen; } BwSpot__7; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpot__7) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpot__7) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__7, defense) == 0);
FL_STATIC_ASSERT(offsetof(BwSpot__7, next_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__7, production) == 16);
FL_STATIC_ASSERT(offsetof(BwSpot__7, screen_time) == 24);
FL_STATIC_ASSERT(offsetof(BwSpot__7, kind) == 32);
FL_STATIC_ASSERT(offsetof(BwSpot__7, owner) == 36);
FL_STATIC_ASSERT(offsetof(BwSpot__7, role) == 40);
FL_STATIC_ASSERT(offsetof(BwSpot__7, level) == 44);
FL_STATIC_ASSERT(offsetof(BwSpot__7, units) == 48);
FL_STATIC_ASSERT(offsetof(BwSpot__7, room) == 52);
FL_STATIC_ASSERT(offsetof(BwSpot__7, leaving) == 56);
FL_STATIC_ASSERT(offsetof(BwSpot__7, on_screen) == 60);
typedef struct BwPlan { int32_t upgrading; int32_t dominates; int32_t hill; int32_t next_level; int32_t to_house; int32_t to_tower; int32_t to_smithy; int32_t upgrade_cost; int32_t house_cost; int32_t tower_cost; int32_t smithy_cost; int32_t smithies; } BwPlan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwPlan) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BwPlan) == 4);
FL_STATIC_ASSERT(offsetof(BwPlan, upgrading) == 0);
FL_STATIC_ASSERT(offsetof(BwPlan, dominates) == 4);
FL_STATIC_ASSERT(offsetof(BwPlan, hill) == 8);
FL_STATIC_ASSERT(offsetof(BwPlan, next_level) == 12);
FL_STATIC_ASSERT(offsetof(BwPlan, to_house) == 16);
FL_STATIC_ASSERT(offsetof(BwPlan, to_tower) == 20);
FL_STATIC_ASSERT(offsetof(BwPlan, to_smithy) == 24);
FL_STATIC_ASSERT(offsetof(BwPlan, upgrade_cost) == 28);
FL_STATIC_ASSERT(offsetof(BwPlan, house_cost) == 32);
FL_STATIC_ASSERT(offsetof(BwPlan, tower_cost) == 36);
FL_STATIC_ASSERT(offsetof(BwPlan, smithy_cost) == 40);
FL_STATIC_ASSERT(offsetof(BwPlan, smithies) == 44);
typedef struct BwGun__8 { Fix x; Fix z; Fix range; Fix cooldown; int32_t shoots; int32_t spare; } BwGun__8; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwGun__8) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwGun__8) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__8, x) == 0);
FL_STATIC_ASSERT(offsetof(BwGun__8, z) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__8, range) == 16);
FL_STATIC_ASSERT(offsetof(BwGun__8, cooldown) == 24);
FL_STATIC_ASSERT(offsetof(BwGun__8, shoots) == 32);
FL_STATIC_ASSERT(offsetof(BwGun__8, spare) == 36);
typedef struct BwSide__9 { Fix damage; Fix speed; Fix morale; int32_t alive; int32_t neutral; int32_t team; int32_t units; int32_t room; int32_t smithies; int32_t morale_level; int32_t unit; } BwSide__9; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSide__9) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSide__9) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__9, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwSide__9, speed) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__9, morale) == 16);
FL_STATIC_ASSERT(offsetof(BwSide__9, alive) == 24);
FL_STATIC_ASSERT(offsetof(BwSide__9, neutral) == 28);
FL_STATIC_ASSERT(offsetof(BwSide__9, team) == 32);
FL_STATIC_ASSERT(offsetof(BwSide__9, units) == 36);
FL_STATIC_ASSERT(offsetof(BwSide__9, room) == 40);
FL_STATIC_ASSERT(offsetof(BwSide__9, smithies) == 44);
FL_STATIC_ASSERT(offsetof(BwSide__9, morale_level) == 48);
FL_STATIC_ASSERT(offsetof(BwSide__9, unit) == 52);
typedef struct BwMarch__10 { Fix nearest; Fix farthest; Fix length; int32_t id; int32_t owner; int32_t from; int32_t to; int32_t outside; int32_t inside; int32_t fake; int32_t spare; } BwMarch__10; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMarch__10) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMarch__10) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__10, nearest) == 0);
FL_STATIC_ASSERT(offsetof(BwMarch__10, farthest) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__10, length) == 16);
FL_STATIC_ASSERT(offsetof(BwMarch__10, id) == 24);
FL_STATIC_ASSERT(offsetof(BwMarch__10, owner) == 28);
FL_STATIC_ASSERT(offsetof(BwMarch__10, from) == 32);
FL_STATIC_ASSERT(offsetof(BwMarch__10, to) == 36);
FL_STATIC_ASSERT(offsetof(BwMarch__10, outside) == 40);
FL_STATIC_ASSERT(offsetof(BwMarch__10, inside) == 44);
FL_STATIC_ASSERT(offsetof(BwMarch__10, fake) == 48);
FL_STATIC_ASSERT(offsetof(BwMarch__10, spare) == 52);
typedef struct Flat__11 { Fix x; Fix y; } Flat__11; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__11) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__11) == 8);
FL_STATIC_ASSERT(offsetof(Flat__11, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__11, y) == 8);
typedef struct BwTimes__12 { Fix first_attack; Fix first_defense; Fix last_attack; Fix last_defense; } BwTimes__12; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwTimes__12) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwTimes__12) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__12, first_attack) == 0);
FL_STATIC_ASSERT(offsetof(BwTimes__12, first_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__12, last_attack) == 16);
FL_STATIC_ASSERT(offsetof(BwTimes__12, last_defense) == 24);
typedef struct BwOrder__13 { Fix wait; int32_t kind; int32_t from; int32_t to; int32_t units; } BwOrder__13; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOrder__13) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOrder__13) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__13, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwOrder__13, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__13, from) == 12);
FL_STATIC_ASSERT(offsetof(BwOrder__13, to) == 16);
FL_STATIC_ASSERT(offsetof(BwOrder__13, units) == 20);
typedef struct BwMind__14 { Fix safety; Fix reserve; Fix scan; Fix defend_time; Fix tower_factor; Fix smithy_factor; Fix distance_factor; Fix upgrade_after; Fix frost_every; Fix frost_rest; Fix develop; Fix near; Fix far; Fix hill_goal; int32_t min_group; int32_t attacks; int32_t defenses; int32_t one_upgrade; int32_t structured; int32_t converts; int32_t frost_attacks; int32_t frost_defenses; int32_t custom; int32_t mode; int32_t state; int32_t target; int32_t attacking; int32_t own_points; int32_t players; } BwMind__14; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMind__14) == 176);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMind__14) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__14, safety) == 0);
FL_STATIC_ASSERT(offsetof(BwMind__14, reserve) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__14, scan) == 16);
FL_STATIC_ASSERT(offsetof(BwMind__14, defend_time) == 24);
FL_STATIC_ASSERT(offsetof(BwMind__14, tower_factor) == 32);
FL_STATIC_ASSERT(offsetof(BwMind__14, smithy_factor) == 40);
FL_STATIC_ASSERT(offsetof(BwMind__14, distance_factor) == 48);
FL_STATIC_ASSERT(offsetof(BwMind__14, upgrade_after) == 56);
FL_STATIC_ASSERT(offsetof(BwMind__14, frost_every) == 64);
FL_STATIC_ASSERT(offsetof(BwMind__14, frost_rest) == 72);
FL_STATIC_ASSERT(offsetof(BwMind__14, develop) == 80);
FL_STATIC_ASSERT(offsetof(BwMind__14, near) == 88);
FL_STATIC_ASSERT(offsetof(BwMind__14, far) == 96);
FL_STATIC_ASSERT(offsetof(BwMind__14, hill_goal) == 104);
FL_STATIC_ASSERT(offsetof(BwMind__14, min_group) == 112);
FL_STATIC_ASSERT(offsetof(BwMind__14, attacks) == 116);
FL_STATIC_ASSERT(offsetof(BwMind__14, defenses) == 120);
FL_STATIC_ASSERT(offsetof(BwMind__14, one_upgrade) == 124);
FL_STATIC_ASSERT(offsetof(BwMind__14, structured) == 128);
FL_STATIC_ASSERT(offsetof(BwMind__14, converts) == 132);
FL_STATIC_ASSERT(offsetof(BwMind__14, frost_attacks) == 136);
FL_STATIC_ASSERT(offsetof(BwMind__14, frost_defenses) == 140);
FL_STATIC_ASSERT(offsetof(BwMind__14, custom) == 144);
FL_STATIC_ASSERT(offsetof(BwMind__14, mode) == 148);
FL_STATIC_ASSERT(offsetof(BwMind__14, state) == 152);
FL_STATIC_ASSERT(offsetof(BwMind__14, target) == 156);
FL_STATIC_ASSERT(offsetof(BwMind__14, attacking) == 160);
FL_STATIC_ASSERT(offsetof(BwMind__14, own_points) == 164);
FL_STATIC_ASSERT(offsetof(BwMind__14, players) == 168);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct BwState__15 { Float available; Float attack_coming; Float defense_coming; Float attack; Float defense; int32_t coming; int32_t attackers; int32_t defenders; int32_t enemy; } BwState__15; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwState__15) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwState__15) == 8);
FL_STATIC_ASSERT(offsetof(BwState__15, available) == 0);
FL_STATIC_ASSERT(offsetof(BwState__15, attack_coming) == 8);
FL_STATIC_ASSERT(offsetof(BwState__15, defense_coming) == 16);
FL_STATIC_ASSERT(offsetof(BwState__15, attack) == 24);
FL_STATIC_ASSERT(offsetof(BwState__15, defense) == 32);
FL_STATIC_ASSERT(offsetof(BwState__15, coming) == 40);
FL_STATIC_ASSERT(offsetof(BwState__15, attackers) == 44);
FL_STATIC_ASSERT(offsetof(BwState__15, defenders) == 48);
FL_STATIC_ASSERT(offsetof(BwState__15, enemy) == 52);
typedef struct BwScene__16 { Float time; Float row_distance; Float release; int32_t rows; int32_t slots; int32_t me; } BwScene__16; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwScene__16) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwScene__16) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__16, time) == 0);
FL_STATIC_ASSERT(offsetof(BwScene__16, row_distance) == 8);
FL_STATIC_ASSERT(offsetof(BwScene__16, release) == 16);
FL_STATIC_ASSERT(offsetof(BwScene__16, rows) == 24);
FL_STATIC_ASSERT(offsetof(BwScene__16, slots) == 28);
FL_STATIC_ASSERT(offsetof(BwScene__16, me) == 32);
typedef struct BwSpot__17 { Float defense; Float next_defense; Float production; Float screen_time; int32_t kind; int32_t owner; int32_t role; int32_t level; int32_t units; int32_t room; int32_t leaving; int32_t on_screen; } BwSpot__17; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSpot__17) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSpot__17) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__17, defense) == 0);
FL_STATIC_ASSERT(offsetof(BwSpot__17, next_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwSpot__17, production) == 16);
FL_STATIC_ASSERT(offsetof(BwSpot__17, screen_time) == 24);
FL_STATIC_ASSERT(offsetof(BwSpot__17, kind) == 32);
FL_STATIC_ASSERT(offsetof(BwSpot__17, owner) == 36);
FL_STATIC_ASSERT(offsetof(BwSpot__17, role) == 40);
FL_STATIC_ASSERT(offsetof(BwSpot__17, level) == 44);
FL_STATIC_ASSERT(offsetof(BwSpot__17, units) == 48);
FL_STATIC_ASSERT(offsetof(BwSpot__17, room) == 52);
FL_STATIC_ASSERT(offsetof(BwSpot__17, leaving) == 56);
FL_STATIC_ASSERT(offsetof(BwSpot__17, on_screen) == 60);
typedef struct BwGun__18 { Float x; Float z; Float range; Float cooldown; int32_t shoots; int32_t spare; } BwGun__18; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwGun__18) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BwGun__18) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__18, x) == 0);
FL_STATIC_ASSERT(offsetof(BwGun__18, z) == 8);
FL_STATIC_ASSERT(offsetof(BwGun__18, range) == 16);
FL_STATIC_ASSERT(offsetof(BwGun__18, cooldown) == 24);
FL_STATIC_ASSERT(offsetof(BwGun__18, shoots) == 32);
FL_STATIC_ASSERT(offsetof(BwGun__18, spare) == 36);
typedef struct BwSide__19 { Float damage; Float speed; Float morale; int32_t alive; int32_t neutral; int32_t team; int32_t units; int32_t room; int32_t smithies; int32_t morale_level; int32_t unit; } BwSide__19; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwSide__19) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwSide__19) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__19, damage) == 0);
FL_STATIC_ASSERT(offsetof(BwSide__19, speed) == 8);
FL_STATIC_ASSERT(offsetof(BwSide__19, morale) == 16);
FL_STATIC_ASSERT(offsetof(BwSide__19, alive) == 24);
FL_STATIC_ASSERT(offsetof(BwSide__19, neutral) == 28);
FL_STATIC_ASSERT(offsetof(BwSide__19, team) == 32);
FL_STATIC_ASSERT(offsetof(BwSide__19, units) == 36);
FL_STATIC_ASSERT(offsetof(BwSide__19, room) == 40);
FL_STATIC_ASSERT(offsetof(BwSide__19, smithies) == 44);
FL_STATIC_ASSERT(offsetof(BwSide__19, morale_level) == 48);
FL_STATIC_ASSERT(offsetof(BwSide__19, unit) == 52);
typedef struct BwMarch__20 { Float nearest; Float farthest; Float length; int32_t id; int32_t owner; int32_t from; int32_t to; int32_t outside; int32_t inside; int32_t fake; int32_t spare; } BwMarch__20; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMarch__20) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMarch__20) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__20, nearest) == 0);
FL_STATIC_ASSERT(offsetof(BwMarch__20, farthest) == 8);
FL_STATIC_ASSERT(offsetof(BwMarch__20, length) == 16);
FL_STATIC_ASSERT(offsetof(BwMarch__20, id) == 24);
FL_STATIC_ASSERT(offsetof(BwMarch__20, owner) == 28);
FL_STATIC_ASSERT(offsetof(BwMarch__20, from) == 32);
FL_STATIC_ASSERT(offsetof(BwMarch__20, to) == 36);
FL_STATIC_ASSERT(offsetof(BwMarch__20, outside) == 40);
FL_STATIC_ASSERT(offsetof(BwMarch__20, inside) == 44);
FL_STATIC_ASSERT(offsetof(BwMarch__20, fake) == 48);
FL_STATIC_ASSERT(offsetof(BwMarch__20, spare) == 52);
typedef struct Flat__21 { Float x; Float y; } Flat__21; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__21) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__21) == 8);
FL_STATIC_ASSERT(offsetof(Flat__21, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__21, y) == 8);
typedef struct BwTimes__22 { Float first_attack; Float first_defense; Float last_attack; Float last_defense; } BwTimes__22; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwTimes__22) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BwTimes__22) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__22, first_attack) == 0);
FL_STATIC_ASSERT(offsetof(BwTimes__22, first_defense) == 8);
FL_STATIC_ASSERT(offsetof(BwTimes__22, last_attack) == 16);
FL_STATIC_ASSERT(offsetof(BwTimes__22, last_defense) == 24);
typedef struct BwOrder__23 { Float wait; int32_t kind; int32_t from; int32_t to; int32_t units; } BwOrder__23; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwOrder__23) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BwOrder__23) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__23, wait) == 0);
FL_STATIC_ASSERT(offsetof(BwOrder__23, kind) == 8);
FL_STATIC_ASSERT(offsetof(BwOrder__23, from) == 12);
FL_STATIC_ASSERT(offsetof(BwOrder__23, to) == 16);
FL_STATIC_ASSERT(offsetof(BwOrder__23, units) == 20);
typedef struct BwMind__24 { Float safety; Float reserve; Float scan; Float defend_time; Float tower_factor; Float smithy_factor; Float distance_factor; Float upgrade_after; Float frost_every; Float frost_rest; Float develop; Float near; Float far; Float hill_goal; int32_t min_group; int32_t attacks; int32_t defenses; int32_t one_upgrade; int32_t structured; int32_t converts; int32_t frost_attacks; int32_t frost_defenses; int32_t custom; int32_t mode; int32_t state; int32_t target; int32_t attacking; int32_t own_points; int32_t players; } BwMind__24; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BwMind__24) == 176);
FL_STATIC_ASSERT(FL_ALIGNOF(BwMind__24) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__24, safety) == 0);
FL_STATIC_ASSERT(offsetof(BwMind__24, reserve) == 8);
FL_STATIC_ASSERT(offsetof(BwMind__24, scan) == 16);
FL_STATIC_ASSERT(offsetof(BwMind__24, defend_time) == 24);
FL_STATIC_ASSERT(offsetof(BwMind__24, tower_factor) == 32);
FL_STATIC_ASSERT(offsetof(BwMind__24, smithy_factor) == 40);
FL_STATIC_ASSERT(offsetof(BwMind__24, distance_factor) == 48);
FL_STATIC_ASSERT(offsetof(BwMind__24, upgrade_after) == 56);
FL_STATIC_ASSERT(offsetof(BwMind__24, frost_every) == 64);
FL_STATIC_ASSERT(offsetof(BwMind__24, frost_rest) == 72);
FL_STATIC_ASSERT(offsetof(BwMind__24, develop) == 80);
FL_STATIC_ASSERT(offsetof(BwMind__24, near) == 88);
FL_STATIC_ASSERT(offsetof(BwMind__24, far) == 96);
FL_STATIC_ASSERT(offsetof(BwMind__24, hill_goal) == 104);
FL_STATIC_ASSERT(offsetof(BwMind__24, min_group) == 112);
FL_STATIC_ASSERT(offsetof(BwMind__24, attacks) == 116);
FL_STATIC_ASSERT(offsetof(BwMind__24, defenses) == 120);
FL_STATIC_ASSERT(offsetof(BwMind__24, one_upgrade) == 124);
FL_STATIC_ASSERT(offsetof(BwMind__24, structured) == 128);
FL_STATIC_ASSERT(offsetof(BwMind__24, converts) == 132);
FL_STATIC_ASSERT(offsetof(BwMind__24, frost_attacks) == 136);
FL_STATIC_ASSERT(offsetof(BwMind__24, frost_defenses) == 140);
FL_STATIC_ASSERT(offsetof(BwMind__24, custom) == 144);
FL_STATIC_ASSERT(offsetof(BwMind__24, mode) == 148);
FL_STATIC_ASSERT(offsetof(BwMind__24, state) == 152);
FL_STATIC_ASSERT(offsetof(BwMind__24, target) == 156);
FL_STATIC_ASSERT(offsetof(BwMind__24, attacking) == 160);
FL_STATIC_ASSERT(offsetof(BwMind__24, own_points) == 164);
FL_STATIC_ASSERT(offsetof(BwMind__24, players) == 168);
#ifndef FL_TYPE_fl_arr_BwState__5
#define FL_TYPE_fl_arr_BwState__5
typedef struct { BwState__5 *ptr; int64_t len; } fl_arr_BwState__5;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwState__5) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSpot__7
#define FL_TYPE_fl_arr_BwSpot__7
typedef struct { BwSpot__7 *ptr; int64_t len; } fl_arr_BwSpot__7;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSpot__7) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwPlan
#define FL_TYPE_fl_arr_BwPlan
typedef struct { BwPlan *ptr; int64_t len; } fl_arr_BwPlan;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwPlan) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwGun__8
#define FL_TYPE_fl_arr_BwGun__8
typedef struct { BwGun__8 *ptr; int64_t len; } fl_arr_BwGun__8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwGun__8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSide__9
#define FL_TYPE_fl_arr_BwSide__9
typedef struct { BwSide__9 *ptr; int64_t len; } fl_arr_BwSide__9;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSide__9) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwMarch__10
#define FL_TYPE_fl_arr_BwMarch__10
typedef struct { BwMarch__10 *ptr; int64_t len; } fl_arr_BwMarch__10;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwMarch__10) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Fix
#define FL_TYPE_fl_arr_Fix
typedef struct { Fix *ptr; int64_t len; } fl_arr_Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Fix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Flat__11
#define FL_TYPE_fl_arr_Flat__11
typedef struct { Flat__11 *ptr; int64_t len; } fl_arr_Flat__11;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flat__11) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwTimes__12
#define FL_TYPE_fl_arr_BwTimes__12
typedef struct { BwTimes__12 *ptr; int64_t len; } fl_arr_BwTimes__12;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwTimes__12) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOrder__13
#define FL_TYPE_fl_arr_BwOrder__13
typedef struct { BwOrder__13 *ptr; int64_t len; } fl_arr_BwOrder__13;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOrder__13) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwState__15
#define FL_TYPE_fl_arr_BwState__15
typedef struct { BwState__15 *ptr; int64_t len; } fl_arr_BwState__15;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwState__15) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSpot__17
#define FL_TYPE_fl_arr_BwSpot__17
typedef struct { BwSpot__17 *ptr; int64_t len; } fl_arr_BwSpot__17;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSpot__17) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwGun__18
#define FL_TYPE_fl_arr_BwGun__18
typedef struct { BwGun__18 *ptr; int64_t len; } fl_arr_BwGun__18;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwGun__18) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwSide__19
#define FL_TYPE_fl_arr_BwSide__19
typedef struct { BwSide__19 *ptr; int64_t len; } fl_arr_BwSide__19;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwSide__19) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwMarch__20
#define FL_TYPE_fl_arr_BwMarch__20
typedef struct { BwMarch__20 *ptr; int64_t len; } fl_arr_BwMarch__20;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwMarch__20) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Flat__21
#define FL_TYPE_fl_arr_Flat__21
typedef struct { Flat__21 *ptr; int64_t len; } fl_arr_Flat__21;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flat__21) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwTimes__22
#define FL_TYPE_fl_arr_BwTimes__22
typedef struct { BwTimes__22 *ptr; int64_t len; } fl_arr_BwTimes__22;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwTimes__22) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BwOrder__23
#define FL_TYPE_fl_arr_BwOrder__23
typedef struct { BwOrder__23 *ptr; int64_t len; } fl_arr_BwOrder__23;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BwOrder__23) == FL_ALIGNOF(int64_t));
#endif

/* the library: nemi_bunker_wars_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_BUNKER_WARS_FDG_ABI_VERSION 1u
uint32_t nemi_bunker_wars_fdg_abi_version(void); /* compare before calling the library */
void nemi_bunker_wars_fdg_init(void);
void nemi_bunker_wars_fdg_keep(void); /* what calls on this thread made so far stays until nemi_bunker_wars_fdg_thread_end */
void nemi_bunker_wars_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_bunker_wars_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_bunker_wars_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_bunker_wars_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */

/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwState__5 nemi_bw_look(BwScene__6 s, fl_arr_BwSpot__7 spots, fl_arr_BwPlan plans, fl_arr_BwGun__8 guns, fl_arr_BwSide__9 sides, fl_arr_BwMarch__10 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__11 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_int reserved, Fix near, fl_arr_int coming, fl_arr_BwTimes__12 times);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwOrder__13 nemi_bw_think(BwScene__6 s, fl_arr_BwSpot__7 spots, fl_arr_BwPlan plans, fl_arr_BwGun__8 guns, fl_arr_BwSide__9 sides, fl_arr_BwMarch__10 marches, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__11 corners, fl_arr_int cover, fl_arr_int beside, BwMind__14 m, fl_arr_BwState__5 states, fl_arr_int coming, fl_arr_Fix attack_after, fl_arr_Fix factor, fl_arr_int slots, fl_arr_Fix hill, fl_arr_int side);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_losses(BwScene__6 s, fl_arr_BwSpot__7 spots, fl_arr_BwGun__8 guns, fl_arr_BwSide__9 sides, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__11 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to, int32_t count, int32_t owner);
int32_t nemi_bw_ways_beside(BwScene__6 s, fl_arr_BwSpot__7 spots, fl_arr_BwGun__8 guns, fl_arr_BwSide__9 sides, fl_arr_u8 allied, fl_arr_Fix length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__11 corners, fl_arr_int cover, fl_arr_int beside, int32_t tower);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwState__15 nemi_bw_look_float(BwScene__16 s, fl_arr_BwSpot__17 spots, fl_arr_BwPlan plans, fl_arr_BwGun__18 guns, fl_arr_BwSide__19 sides, fl_arr_BwMarch__20 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__21 corners, fl_arr_int cover, fl_arr_int beside, fl_arr_int reserved, Float near, fl_arr_int coming, fl_arr_BwTimes__22 times);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_BwOrder__23 nemi_bw_think_float(BwScene__16 s, fl_arr_BwSpot__17 spots, fl_arr_BwPlan plans, fl_arr_BwGun__18 guns, fl_arr_BwSide__19 sides, fl_arr_BwMarch__20 marches, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__21 corners, fl_arr_int cover, fl_arr_int beside, BwMind__24 m, fl_arr_BwState__15 states, fl_arr_int coming, fl_arr_Float attack_after, fl_arr_Float factor, fl_arr_int slots, fl_arr_Float hill, fl_arr_int side);
/* the result lives until the call after next on this thread: copy it, or call nemi_bunker_wars_fdg_keep() to keep it until nemi_bunker_wars_fdg_thread_end() */
fl_arr_int nemi_bw_losses_float(BwScene__16 s, fl_arr_BwSpot__17 spots, fl_arr_BwGun__18 guns, fl_arr_BwSide__19 sides, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__21 corners, fl_arr_int cover, fl_arr_int beside, int32_t from, int32_t to, int32_t count, int32_t owner);
int32_t nemi_bw_ways_beside_float(BwScene__16 s, fl_arr_BwSpot__17 spots, fl_arr_BwGun__18 guns, fl_arr_BwSide__19 sides, fl_arr_u8 allied, fl_arr_Float length, fl_arr_u8 open, fl_arr_int at, fl_arr_Flat__21 corners, fl_arr_int cover, fl_arr_int beside, int32_t tower);

#ifdef __cplusplus
}
#endif
#endif
static inline Fix fl_out_Fix(S_3_Fix v) { Fix r; memcpy(&r, &v, sizeof r); return r; }
static inline S_3_Fix fl_in_Fix(Fix v) { S_3_Fix r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(Fix) == sizeof(S_3_Fix));
static inline BwState__5 fl_out_BwState__5(S_2_BwState__5 v) { BwState__5 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_2_BwState__5 fl_in_BwState__5(BwState__5 v) { S_2_BwState__5 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwState__5) == sizeof(S_2_BwState__5));
static inline BwScene__6 fl_out_BwScene__6(S_1_BwScene__6 v) { BwScene__6 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_1_BwScene__6 fl_in_BwScene__6(BwScene__6 v) { S_1_BwScene__6 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwScene__6) == sizeof(S_1_BwScene__6));
static inline BwSpot__7 fl_out_BwSpot__7(S_1_BwSpot__7 v) { BwSpot__7 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_1_BwSpot__7 fl_in_BwSpot__7(BwSpot__7 v) { S_1_BwSpot__7 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwSpot__7) == sizeof(S_1_BwSpot__7));
static inline BwPlan fl_out_BwPlan(S_1_BwPlan v) { BwPlan r; memcpy(&r, &v, sizeof r); return r; }
static inline S_1_BwPlan fl_in_BwPlan(BwPlan v) { S_1_BwPlan r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwPlan) == sizeof(S_1_BwPlan));
static inline BwGun__8 fl_out_BwGun__8(S_1_BwGun__8 v) { BwGun__8 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_1_BwGun__8 fl_in_BwGun__8(BwGun__8 v) { S_1_BwGun__8 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwGun__8) == sizeof(S_1_BwGun__8));
static inline BwSide__9 fl_out_BwSide__9(S_1_BwSide__9 v) { BwSide__9 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_1_BwSide__9 fl_in_BwSide__9(BwSide__9 v) { S_1_BwSide__9 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwSide__9) == sizeof(S_1_BwSide__9));
static inline BwMarch__10 fl_out_BwMarch__10(S_1_BwMarch__10 v) { BwMarch__10 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_1_BwMarch__10 fl_in_BwMarch__10(BwMarch__10 v) { S_1_BwMarch__10 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwMarch__10) == sizeof(S_1_BwMarch__10));
static inline Flat__11 fl_out_Flat__11(S_3_Flat__11 v) { Flat__11 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_3_Flat__11 fl_in_Flat__11(Flat__11 v) { S_3_Flat__11 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(Flat__11) == sizeof(S_3_Flat__11));
static inline BwTimes__12 fl_out_BwTimes__12(S_2_BwTimes__12 v) { BwTimes__12 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_2_BwTimes__12 fl_in_BwTimes__12(BwTimes__12 v) { S_2_BwTimes__12 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwTimes__12) == sizeof(S_2_BwTimes__12));
static inline BwOrder__13 fl_out_BwOrder__13(S_2_BwOrder__13 v) { BwOrder__13 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_2_BwOrder__13 fl_in_BwOrder__13(BwOrder__13 v) { S_2_BwOrder__13 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwOrder__13) == sizeof(S_2_BwOrder__13));
static inline BwMind__14 fl_out_BwMind__14(S_2_BwMind__14 v) { BwMind__14 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_2_BwMind__14 *fl_inp_BwMind__14(BwMind__14 v) { S_2_BwMind__14 *r = tn_alloc(sizeof *r); memcpy(r, &v, sizeof *r); return r; }
FL_STATIC_ASSERT(sizeof(BwMind__14) == sizeof(S_2_BwMind__14));
static inline Float fl_out_Float(S_3_Float v) { Float r; memcpy(&r, &v, sizeof r); return r; }
static inline S_3_Float fl_in_Float(Float v) { S_3_Float r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(Float) == sizeof(S_3_Float));
static inline BwState__15 fl_out_BwState__15(S_2_BwState__15 v) { BwState__15 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_2_BwState__15 fl_in_BwState__15(BwState__15 v) { S_2_BwState__15 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwState__15) == sizeof(S_2_BwState__15));
static inline BwScene__16 fl_out_BwScene__16(S_1_BwScene__16 v) { BwScene__16 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_1_BwScene__16 fl_in_BwScene__16(BwScene__16 v) { S_1_BwScene__16 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwScene__16) == sizeof(S_1_BwScene__16));
static inline BwSpot__17 fl_out_BwSpot__17(S_1_BwSpot__17 v) { BwSpot__17 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_1_BwSpot__17 fl_in_BwSpot__17(BwSpot__17 v) { S_1_BwSpot__17 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwSpot__17) == sizeof(S_1_BwSpot__17));
static inline BwGun__18 fl_out_BwGun__18(S_1_BwGun__18 v) { BwGun__18 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_1_BwGun__18 fl_in_BwGun__18(BwGun__18 v) { S_1_BwGun__18 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwGun__18) == sizeof(S_1_BwGun__18));
static inline BwSide__19 fl_out_BwSide__19(S_1_BwSide__19 v) { BwSide__19 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_1_BwSide__19 fl_in_BwSide__19(BwSide__19 v) { S_1_BwSide__19 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwSide__19) == sizeof(S_1_BwSide__19));
static inline BwMarch__20 fl_out_BwMarch__20(S_1_BwMarch__20 v) { BwMarch__20 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_1_BwMarch__20 fl_in_BwMarch__20(BwMarch__20 v) { S_1_BwMarch__20 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwMarch__20) == sizeof(S_1_BwMarch__20));
static inline Flat__21 fl_out_Flat__21(S_3_Flat__21 v) { Flat__21 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_3_Flat__21 fl_in_Flat__21(Flat__21 v) { S_3_Flat__21 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(Flat__21) == sizeof(S_3_Flat__21));
static inline BwTimes__22 fl_out_BwTimes__22(S_2_BwTimes__22 v) { BwTimes__22 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_2_BwTimes__22 fl_in_BwTimes__22(BwTimes__22 v) { S_2_BwTimes__22 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwTimes__22) == sizeof(S_2_BwTimes__22));
static inline BwOrder__23 fl_out_BwOrder__23(S_2_BwOrder__23 v) { BwOrder__23 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_2_BwOrder__23 fl_in_BwOrder__23(BwOrder__23 v) { S_2_BwOrder__23 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BwOrder__23) == sizeof(S_2_BwOrder__23));
static inline BwMind__24 fl_out_BwMind__24(S_2_BwMind__24 v) { BwMind__24 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_2_BwMind__24 *fl_inp_BwMind__24(BwMind__24 v) { S_2_BwMind__24 *r = tn_alloc(sizeof *r); memcpy(r, &v, sizeof *r); return r; }
FL_STATIC_ASSERT(sizeof(BwMind__24) == sizeof(S_2_BwMind__24));
__attribute__((visibility("default"))) fl_arr_BwState__5 nemi_bw_look(BwScene__6 fl_a0, fl_arr_BwSpot__7 fl_a1, fl_arr_BwPlan fl_a2, fl_arr_BwGun__8 fl_a3, fl_arr_BwSide__9 fl_a4, fl_arr_BwMarch__10 fl_a5, fl_arr_u8 fl_a6, fl_arr_Fix fl_a7, fl_arr_u8 fl_a8, fl_arr_int fl_a9, fl_arr_Flat__11 fl_a10, fl_arr_int fl_a11, fl_arr_int fl_a12, fl_arr_int fl_a13, Fix fl_a14, fl_arr_int fl_a15, fl_arr_BwTimes__12 fl_a16) {
	tn_lib_frame fr;
	volatile fl_arr_BwState__5 r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_1_BwScene__6 q0 = fl_in_BwScene__6(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_1_BwSpot__7));
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_1_BwPlan));
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(S_1_BwGun__8));
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(S_1_BwSide__9));
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(S_1_BwMarch__10));
		tn_arr * q6 = tn_lib_view((fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(S_3_Fix));
		tn_arr * q8 = tn_lib_view((fl_a8).ptr, (fl_a8).len, sizeof(uint8_t));
		tn_arr * q9 = tn_lib_view((fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_arr * q10 = tn_lib_view((fl_a10).ptr, (fl_a10).len, sizeof(S_3_Flat__11));
		tn_arr * q11 = tn_lib_view((fl_a11).ptr, (fl_a11).len, sizeof(int32_t));
		tn_arr * q12 = tn_lib_view((fl_a12).ptr, (fl_a12).len, sizeof(int32_t));
		tn_arr * q13 = tn_lib_view((fl_a13).ptr, (fl_a13).len, sizeof(int32_t));
		S_3_Fix q14 = fl_in_Fix(fl_a14);
		tn_arr * q15 = tn_lib_view((fl_a15).ptr, (fl_a15).len, sizeof(int32_t));
		tn_arr * q16 = tn_lib_view((fl_a16).ptr, (fl_a16).len, sizeof(S_2_BwTimes__12));
		tn_arr * x = f_look(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16);
		tn_lib_ok();
		r = (fl_arr_BwState__5){ (BwState__5 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) fl_arr_BwOrder__13 nemi_bw_think(BwScene__6 fl_a0, fl_arr_BwSpot__7 fl_a1, fl_arr_BwPlan fl_a2, fl_arr_BwGun__8 fl_a3, fl_arr_BwSide__9 fl_a4, fl_arr_BwMarch__10 fl_a5, fl_arr_u8 fl_a6, fl_arr_Fix fl_a7, fl_arr_u8 fl_a8, fl_arr_int fl_a9, fl_arr_Flat__11 fl_a10, fl_arr_int fl_a11, fl_arr_int fl_a12, BwMind__14 fl_a13, fl_arr_BwState__5 fl_a14, fl_arr_int fl_a15, fl_arr_Fix fl_a16, fl_arr_Fix fl_a17, fl_arr_int fl_a18, fl_arr_Fix fl_a19, fl_arr_int fl_a20) {
	tn_lib_frame fr;
	volatile fl_arr_BwOrder__13 r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_1_BwScene__6 q0 = fl_in_BwScene__6(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_1_BwSpot__7));
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_1_BwPlan));
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(S_1_BwGun__8));
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(S_1_BwSide__9));
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(S_1_BwMarch__10));
		tn_arr * q6 = tn_lib_view((fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(S_3_Fix));
		tn_arr * q8 = tn_lib_view((fl_a8).ptr, (fl_a8).len, sizeof(uint8_t));
		tn_arr * q9 = tn_lib_view((fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_arr * q10 = tn_lib_view((fl_a10).ptr, (fl_a10).len, sizeof(S_3_Flat__11));
		tn_arr * q11 = tn_lib_view((fl_a11).ptr, (fl_a11).len, sizeof(int32_t));
		tn_arr * q12 = tn_lib_view((fl_a12).ptr, (fl_a12).len, sizeof(int32_t));
		S_2_BwMind__14 * q13 = fl_inp_BwMind__14(fl_a13);
		tn_arr * q14 = tn_lib_view((fl_a14).ptr, (fl_a14).len, sizeof(S_2_BwState__5));
		tn_arr * q15 = tn_lib_view((fl_a15).ptr, (fl_a15).len, sizeof(int32_t));
		tn_arr * q16 = tn_lib_view((fl_a16).ptr, (fl_a16).len, sizeof(S_3_Fix));
		tn_arr * q17 = tn_lib_view((fl_a17).ptr, (fl_a17).len, sizeof(S_3_Fix));
		tn_arr * q18 = tn_lib_view((fl_a18).ptr, (fl_a18).len, sizeof(int32_t));
		tn_arr * q19 = tn_lib_view((fl_a19).ptr, (fl_a19).len, sizeof(S_3_Fix));
		tn_arr * q20 = tn_lib_view((fl_a20).ptr, (fl_a20).len, sizeof(int32_t));
		tn_arr * x = f_think(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16, q17, q18, q19, q20);
		tn_lib_ok();
		r = (fl_arr_BwOrder__13){ (BwOrder__13 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) fl_arr_int nemi_bw_losses(BwScene__6 fl_a0, fl_arr_BwSpot__7 fl_a1, fl_arr_BwGun__8 fl_a2, fl_arr_BwSide__9 fl_a3, fl_arr_u8 fl_a4, fl_arr_Fix fl_a5, fl_arr_u8 fl_a6, fl_arr_int fl_a7, fl_arr_Flat__11 fl_a8, fl_arr_int fl_a9, fl_arr_int fl_a10, int32_t fl_a11, int32_t fl_a12, int32_t fl_a13, int32_t fl_a14) {
	tn_lib_frame fr;
	volatile fl_arr_int r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_1_BwScene__6 q0 = fl_in_BwScene__6(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_1_BwSpot__7));
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_1_BwGun__8));
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(S_1_BwSide__9));
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(S_3_Fix));
		tn_arr * q6 = tn_lib_view((fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(int32_t));
		tn_arr * q8 = tn_lib_view((fl_a8).ptr, (fl_a8).len, sizeof(S_3_Flat__11));
		tn_arr * q9 = tn_lib_view((fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_arr * q10 = tn_lib_view((fl_a10).ptr, (fl_a10).len, sizeof(int32_t));
		int32_t q11 = (int32_t)(fl_a11);
		int32_t q12 = (int32_t)(fl_a12);
		int32_t q13 = (int32_t)(fl_a13);
		int32_t q14 = (int32_t)(fl_a14);
		tn_arr * x = f_losses(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14);
		tn_lib_ok();
		r = (fl_arr_int){ (int32_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_bw_ways_beside(BwScene__6 fl_a0, fl_arr_BwSpot__7 fl_a1, fl_arr_BwGun__8 fl_a2, fl_arr_BwSide__9 fl_a3, fl_arr_u8 fl_a4, fl_arr_Fix fl_a5, fl_arr_u8 fl_a6, fl_arr_int fl_a7, fl_arr_Flat__11 fl_a8, fl_arr_int fl_a9, fl_arr_int fl_a10, int32_t fl_a11) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_1_BwScene__6 q0 = fl_in_BwScene__6(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_1_BwSpot__7));
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_1_BwGun__8));
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(S_1_BwSide__9));
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(S_3_Fix));
		tn_arr * q6 = tn_lib_view((fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(int32_t));
		tn_arr * q8 = tn_lib_view((fl_a8).ptr, (fl_a8).len, sizeof(S_3_Flat__11));
		tn_arr * q9 = tn_lib_view((fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_arr * q10 = tn_lib_view((fl_a10).ptr, (fl_a10).len, sizeof(int32_t));
		int32_t q11 = (int32_t)(fl_a11);
		int32_t x = f_ways_beside(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) fl_arr_BwState__15 nemi_bw_look_float(BwScene__16 fl_a0, fl_arr_BwSpot__17 fl_a1, fl_arr_BwPlan fl_a2, fl_arr_BwGun__18 fl_a3, fl_arr_BwSide__19 fl_a4, fl_arr_BwMarch__20 fl_a5, fl_arr_u8 fl_a6, fl_arr_Float fl_a7, fl_arr_u8 fl_a8, fl_arr_int fl_a9, fl_arr_Flat__21 fl_a10, fl_arr_int fl_a11, fl_arr_int fl_a12, fl_arr_int fl_a13, Float fl_a14, fl_arr_int fl_a15, fl_arr_BwTimes__22 fl_a16) {
	tn_lib_frame fr;
	volatile fl_arr_BwState__15 r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_1_BwScene__16 q0 = fl_in_BwScene__16(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_1_BwSpot__17));
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_1_BwPlan));
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(S_1_BwGun__18));
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(S_1_BwSide__19));
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(S_1_BwMarch__20));
		tn_arr * q6 = tn_lib_view((fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(S_3_Float));
		tn_arr * q8 = tn_lib_view((fl_a8).ptr, (fl_a8).len, sizeof(uint8_t));
		tn_arr * q9 = tn_lib_view((fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_arr * q10 = tn_lib_view((fl_a10).ptr, (fl_a10).len, sizeof(S_3_Flat__21));
		tn_arr * q11 = tn_lib_view((fl_a11).ptr, (fl_a11).len, sizeof(int32_t));
		tn_arr * q12 = tn_lib_view((fl_a12).ptr, (fl_a12).len, sizeof(int32_t));
		tn_arr * q13 = tn_lib_view((fl_a13).ptr, (fl_a13).len, sizeof(int32_t));
		S_3_Float q14 = fl_in_Float(fl_a14);
		tn_arr * q15 = tn_lib_view((fl_a15).ptr, (fl_a15).len, sizeof(int32_t));
		tn_arr * q16 = tn_lib_view((fl_a16).ptr, (fl_a16).len, sizeof(S_2_BwTimes__22));
		tn_arr * x = f_look_float(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16);
		tn_lib_ok();
		r = (fl_arr_BwState__15){ (BwState__15 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) fl_arr_BwOrder__23 nemi_bw_think_float(BwScene__16 fl_a0, fl_arr_BwSpot__17 fl_a1, fl_arr_BwPlan fl_a2, fl_arr_BwGun__18 fl_a3, fl_arr_BwSide__19 fl_a4, fl_arr_BwMarch__20 fl_a5, fl_arr_u8 fl_a6, fl_arr_Float fl_a7, fl_arr_u8 fl_a8, fl_arr_int fl_a9, fl_arr_Flat__21 fl_a10, fl_arr_int fl_a11, fl_arr_int fl_a12, BwMind__24 fl_a13, fl_arr_BwState__15 fl_a14, fl_arr_int fl_a15, fl_arr_Float fl_a16, fl_arr_Float fl_a17, fl_arr_int fl_a18, fl_arr_Float fl_a19, fl_arr_int fl_a20) {
	tn_lib_frame fr;
	volatile fl_arr_BwOrder__23 r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_1_BwScene__16 q0 = fl_in_BwScene__16(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_1_BwSpot__17));
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_1_BwPlan));
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(S_1_BwGun__18));
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(S_1_BwSide__19));
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(S_1_BwMarch__20));
		tn_arr * q6 = tn_lib_view((fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(S_3_Float));
		tn_arr * q8 = tn_lib_view((fl_a8).ptr, (fl_a8).len, sizeof(uint8_t));
		tn_arr * q9 = tn_lib_view((fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_arr * q10 = tn_lib_view((fl_a10).ptr, (fl_a10).len, sizeof(S_3_Flat__21));
		tn_arr * q11 = tn_lib_view((fl_a11).ptr, (fl_a11).len, sizeof(int32_t));
		tn_arr * q12 = tn_lib_view((fl_a12).ptr, (fl_a12).len, sizeof(int32_t));
		S_2_BwMind__24 * q13 = fl_inp_BwMind__24(fl_a13);
		tn_arr * q14 = tn_lib_view((fl_a14).ptr, (fl_a14).len, sizeof(S_2_BwState__15));
		tn_arr * q15 = tn_lib_view((fl_a15).ptr, (fl_a15).len, sizeof(int32_t));
		tn_arr * q16 = tn_lib_view((fl_a16).ptr, (fl_a16).len, sizeof(S_3_Float));
		tn_arr * q17 = tn_lib_view((fl_a17).ptr, (fl_a17).len, sizeof(S_3_Float));
		tn_arr * q18 = tn_lib_view((fl_a18).ptr, (fl_a18).len, sizeof(int32_t));
		tn_arr * q19 = tn_lib_view((fl_a19).ptr, (fl_a19).len, sizeof(S_3_Float));
		tn_arr * q20 = tn_lib_view((fl_a20).ptr, (fl_a20).len, sizeof(int32_t));
		tn_arr * x = f_think_float(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16, q17, q18, q19, q20);
		tn_lib_ok();
		r = (fl_arr_BwOrder__23){ (BwOrder__23 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) fl_arr_int nemi_bw_losses_float(BwScene__16 fl_a0, fl_arr_BwSpot__17 fl_a1, fl_arr_BwGun__18 fl_a2, fl_arr_BwSide__19 fl_a3, fl_arr_u8 fl_a4, fl_arr_Float fl_a5, fl_arr_u8 fl_a6, fl_arr_int fl_a7, fl_arr_Flat__21 fl_a8, fl_arr_int fl_a9, fl_arr_int fl_a10, int32_t fl_a11, int32_t fl_a12, int32_t fl_a13, int32_t fl_a14) {
	tn_lib_frame fr;
	volatile fl_arr_int r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_1_BwScene__16 q0 = fl_in_BwScene__16(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_1_BwSpot__17));
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_1_BwGun__18));
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(S_1_BwSide__19));
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(S_3_Float));
		tn_arr * q6 = tn_lib_view((fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(int32_t));
		tn_arr * q8 = tn_lib_view((fl_a8).ptr, (fl_a8).len, sizeof(S_3_Flat__21));
		tn_arr * q9 = tn_lib_view((fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_arr * q10 = tn_lib_view((fl_a10).ptr, (fl_a10).len, sizeof(int32_t));
		int32_t q11 = (int32_t)(fl_a11);
		int32_t q12 = (int32_t)(fl_a12);
		int32_t q13 = (int32_t)(fl_a13);
		int32_t q14 = (int32_t)(fl_a14);
		tn_arr * x = f_losses_float(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14);
		tn_lib_ok();
		r = (fl_arr_int){ (int32_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_bw_ways_beside_float(BwScene__16 fl_a0, fl_arr_BwSpot__17 fl_a1, fl_arr_BwGun__18 fl_a2, fl_arr_BwSide__19 fl_a3, fl_arr_u8 fl_a4, fl_arr_Float fl_a5, fl_arr_u8 fl_a6, fl_arr_int fl_a7, fl_arr_Flat__21 fl_a8, fl_arr_int fl_a9, fl_arr_int fl_a10, int32_t fl_a11) {
	tn_lib_frame fr;
	volatile int32_t r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_1_BwScene__16 q0 = fl_in_BwScene__16(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_1_BwSpot__17));
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_1_BwGun__18));
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(S_1_BwSide__19));
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(S_3_Float));
		tn_arr * q6 = tn_lib_view((fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(int32_t));
		tn_arr * q8 = tn_lib_view((fl_a8).ptr, (fl_a8).len, sizeof(S_3_Flat__21));
		tn_arr * q9 = tn_lib_view((fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_arr * q10 = tn_lib_view((fl_a10).ptr, (fl_a10).len, sizeof(int32_t));
		int32_t q11 = (int32_t)(fl_a11);
		int32_t x = f_ways_beside_float(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11);
		tn_lib_ok();
		r = (int32_t)(x);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) uint32_t nemi_bunker_wars_fdg_abi_version(void) { return 1u; }
__attribute__((visibility("default"))) void nemi_bunker_wars_fdg_init(void) { tn_lib_init(); }
__attribute__((visibility("default"))) void nemi_bunker_wars_fdg_keep(void) { tn_lib_keep(); }
__attribute__((visibility("default"))) void nemi_bunker_wars_fdg_thread_end(void) { tn_lib_thread_end(); }
__attribute__((visibility("default"))) const char *nemi_bunker_wars_fdg_error(void) { return tn_lib_error(); }
__attribute__((visibility("default"))) int32_t nemi_bunker_wars_fdg_error_code(void) { return tn_lib_error_code(); }
__attribute__((visibility("default"))) void nemi_bunker_wars_fdg_on_error(void (*h)(void *, const char *), void *ctx) { tn_lib_on_error(h, ctx); }
static void fl_globals(void) { f_0init3(); f_0init2(); }
__attribute__((constructor)) static void fl_globals_set(void) { tn_lib_globals = fl_globals; }
extern const char nemi_bunker_wars_fdg_files[];
__attribute__((constructor)) static void fl_files(void) { tn_lib_files = nemi_bunker_wars_fdg_files; }
