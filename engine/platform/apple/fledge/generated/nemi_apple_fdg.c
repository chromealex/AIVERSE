// Made by tools/fledge/generate.py from engine/platform/apple/fledge. Do not edit.
#if __SIZEOF_POINTER__ == 8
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
#if defined(__clang__) && __clang_major__ >= 15
#define TN_MASKS 1
typedef unsigned char tn_m2 __attribute__((ext_vector_type(2)));
typedef unsigned char tn_m4 __attribute__((ext_vector_type(4)));
typedef unsigned char tn_m8 __attribute__((ext_vector_type(8)));
typedef unsigned char tn_m16 __attribute__((ext_vector_type(16)));
#define TN_MASK(S, n, c) __extension__({ tn_m##n m_ = __builtin_convertvector((c), tn_m##n) & (tn_m##n)1; S r_; __builtin_memcpy(&r_, &m_, n); r_; })
#define TN_BYTES(n, m) __extension__({ tn_m##n m_; __builtin_memcpy(&m_, &(m), n); m_; })
#else
#define TN_MASKS 0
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
#if defined(__linux__) && defined(__x86_64__) && defined(__LP64__) && !defined(__SANITIZE_ADDRESS__) && !defined(__SANITIZE_THREAD__)
#if defined(__has_feature)
#if __has_feature(address_sanitizer) || __has_feature(thread_sanitizer) || __has_feature(memory_sanitizer)
#define TN_LIBC_JMP 1 // they follow the jumps of the C library
#endif
#endif
#ifndef TN_LIBC_JMP
// setjmp of our own: each call of an exported function has one (tn_lib_enter), and in a small one that of the C library
// was most of the time: it hides the pointers and asks for the signal mask. The mask needs no care here: the handlers
// are set with SA_NODEFER, so nothing is blocked in them.
#ifdef __clang__
#define TN_JMP_FN static __attribute__((naked, noinline, unused))
#else
#define TN_JMP_FN static __attribute__((naked, noinline, noipa, unused))
#endif
TN_JMP_FN __attribute__((returns_twice)) int tn_setjmp(jmp_buf b) {
    __asm__("xorl %eax, %eax\n\t"
            ".byte 0xf3, 0x48, 0x0f, 0x1e, 0xc8\n\t" // rdsspq %rax; does nothing for a thread without a shadow stack
            "movq %rax, (%rdi)\n\t"
            "movq %rbx, 8(%rdi)\n\t"
            "movq %rbp, 16(%rdi)\n\t"
            "movq %r12, 24(%rdi)\n\t"
            "movq %r13, 32(%rdi)\n\t"
            "movq %r14, 40(%rdi)\n\t"
            "movq %r15, 48(%rdi)\n\t"
            "movq (%rsp), %rdx\n\t"
            "leaq 8(%rsp), %rcx\n\t" // rsp after the return
            "movq %rcx, 56(%rdi)\n\t"
            "movq %rdx, 64(%rdi)\n\t"
            "xorl %eax, %eax\n\t"
            "ret");
}
TN_JMP_FN __attribute__((noreturn)) void tn_longjmp(jmp_buf b, int v) {
    __asm__("movl %esi, %eax\n\t"
            "movq (%rdi), %r8\n\t"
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
            "movq 8(%rdi), %rbx\n\t"
            "movq 16(%rdi), %rbp\n\t"
            "movq 24(%rdi), %r12\n\t"
            "movq 32(%rdi), %r13\n\t"
            "movq 40(%rdi), %r14\n\t"
            "movq 48(%rdi), %r15\n\t"
            "movq 64(%rdi), %rdx\n\t"
            "movq 56(%rdi), %rsp\n\t"
            "jmpq *%rdx");
}
_Static_assert(sizeof(jmp_buf) >= 72, "tn_setjmp writes 72 bytes");
#undef setjmp
#undef longjmp
#undef sigsetjmp
#undef siglongjmp
#define setjmp(b) tn_setjmp(b)
#define longjmp(b, v) tn_longjmp((b), (v))
#define sigsetjmp(b, mask) tn_setjmp(b)
#define siglongjmp(b, v) tn_longjmp((b), (v))
#endif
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
// GCC takes no `noinline` beside gnu_inline and put the whole text of a panic into each function with a check, so
// there each unit has one copy of those it calls.
#if defined(TN_UNIT) && defined(__clang__)
#define TN_FAR extern inline __attribute__((gnu_inline, noinline))
#elif defined(TN_UNIT)
#define TN_FAR static __attribute__((unused, noinline))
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
#define tn_big_data tn_big
#elif defined(__wasi__)
// no mmap: aligned blocks from malloc, which wasm grows in pages that start zeroed but are reused after a free
__attribute__((malloc)) static void *tn_big(size_t n) {
    n = tn_round(n);
    void *p = aligned_alloc(TN_BIG, n);
    if (p) memset(p, 0, n);
    return p;
}
static void tn_unmap(void *p, size_t n) { (void)n; free(p); }
#define tn_big_data tn_big
#else
// Data of arrays begins somewhere in the first page of its block (tn_big_data), not at its first byte: a loop over
// several arrays whose blocks all begin at the start of a huge page is up to four times slower, as their items share
// a few places of the cache. So a block has TN_BIG_MORE bytes after its last huge page, and tn_unmap finds its start.
#define TN_BIG_MORE ((size_t)1 << 16)
static char *tn_big_start(const void *p) { return (char *)((uintptr_t)p & ~(uintptr_t)(TN_BIG - 1)); }
// A few freed blocks of one TN_BIG each stay mapped for the next tn_big of that size: a loop that makes and drops
// a text of 1 to 2 MB in each round (a piece of a file, its encryption) then touches no new pages. Any thread takes
// them; at most TN_BIG_KEPT, so they hold 8 MB at most.
#define TN_BIG_KEPT 4
TN_VAR void *tn_big_kept[TN_BIG_KEPT];
static void tn_unmap_now(void *p, size_t n) {
    p = tn_big_start(p);
    TN_UNROOT(p, n + TN_BIG_MORE);
    munmap(p, n + TN_BIG_MORE);
}
static void tn_unmap(void *p, size_t n) {
    p = tn_big_start(p);
#ifndef TN_ASAN
    if (n == TN_BIG)
        for (int i = 0; i < TN_BIG_KEPT; i++) {
            void *none = 0;
            if (__atomic_compare_exchange_n(&tn_big_kept[i], &none, p, 0, __ATOMIC_RELEASE, __ATOMIC_RELAXED)) return;
        }
#endif
    tn_unmap_now(p, n);
}
__attribute__((malloc)) static void *tn_big(size_t n) {
#ifndef TN_ASAN
    if (tn_round(n) == TN_BIG)
        for (int i = 0; i < TN_BIG_KEPT; i++) {
            void *k = __atomic_exchange_n(&tn_big_kept[i], 0, __ATOMIC_ACQUIRE);
            if (k) return memset(k, 0, n < TN_BIG ? n + 4096 : n + TN_BIG_MORE); // zeroed as from mmap, as far as asked, wherever the data begins
        }
#endif
    n = tn_round(n);
    char *p = mmap(0, n + TN_BIG + TN_BIG_MORE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED) return 0;
    size_t skip = tn_round((size_t)p) - (size_t)p;
    if (skip) munmap(p, skip);
    if (skip < TN_BIG) munmap(p + skip + n + TN_BIG_MORE, TN_BIG - skip);
#ifdef MADV_HUGEPAGE
    madvise(p + skip, n + TN_BIG_MORE, MADV_HUGEPAGE); // all of it: mremap moves only one mapping
#endif
    TN_ROOT(p + skip, n + TN_BIG_MORE);
    return p + skip;
}
__attribute__((malloc)) static void *tn_big_data(size_t n) {
    static uint32_t turn;
    char *p = tn_big(n);
    return p ? p + (__atomic_fetch_add(&turn, 1, __ATOMIC_RELAXED) * 17 & 63) * 64 : 0;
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
static void tn_sides_forget(void);
TN_COLD TN_FAR void tn_release_slow(char *m) {
    if (__atomic_load_n(&tn_loose_n, __ATOMIC_RELAXED)) tn_loose_since(m);
    if (tn_lim_max) tn_lim_settle();
    tn_drop_after(m);
    tn_sides_forget();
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
typedef struct tn_side { char *cur, *end; tn_chunk *chunk, *bottom; tn_bigrec *bigs; char *cur0; tn_chunk *chunk0; tn_frees *f; int64_t np; struct tn_side *up, *over, *by; char *cur1; tn_chunk *chunk1; tn_frees *f1; int32_t np1, lets; tn_chunk *hit, *hit1; } tn_side;
_Static_assert(sizeof(tn_side) <= 144, "tn_side must fit the slots in clif.rs and interp.rs");
_Static_assert(_Alignof(tn_side) <= _Alignof(uint64_t), "tn_side must be aligned in the interpreter slot");
// A loop in a function that got the arena ks of its caller (tn_ks) frees what it replaces there too: while it runs, ks has
// the marks and lists of this loop (tn_side_enter_ks), and its own ones wait in cur1, chunk1, f1, np1. `by` is the side
// arena of that loop, whose `over` is ks. Nothing else stores into ks meanwhile: such a loop calls no function that takes it.
// `lets`: the caller lets the function free what its own loop made too (tn_ksd). Then blocks from before this loop began
// go to the lists of the caller's loop, which frees them when its next round begins: this round of it may still hold them.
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
// the same when the function that calls may let it do so or not
TN void tn_ks_pass(tn_side *s, int64_t ksd) { tn_ks_set(s); tn_ksd = s && ksd; }
TN void tn_side_enter(tn_side *s) {
    if (!tn_sides && tn_ar.text_lo) tn_text_none();
    s->up = tn_sides; tn_sides = s;
    s->cur = tn_cur; s->end = tn_end; s->chunk = tn_now_chunk; s->bigs = tn_bigs;
    s->cur0 = tn_cur; s->chunk0 = tn_now_chunk; s->f = 0; s->np = 0; s->over = s->by = 0; s->lets = 0; s->hit = 0;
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
// a chunk leaves an arena: no loop may take it for one of the arena below it (tn_young_from)
static void tn_sides_forget(void) { for (tn_side *d = tn_sides; d; d = d->up) d->hit = d->hit1 = 0; }
static void tn_frees_back(tn_side *s) {
    if (s->f > TN_FREES_ON) {
        tn_frees *f = s->f;
        for (int32_t i = 0; i < f->nused; i++) { f->free[f->used[i]].n = 0; f->listed[f->used[i]] = 0; }
        f->nused = 0; f->np = 0;
        f->next = tn_fspare;
        tn_fspare = f;
    }
}
static void tn_frees_join(tn_side *s, tn_frees *f);
// The loop that had ks ended: ks has its own marks and lists again.
static __attribute__((noinline)) void tn_over_done(tn_side *ks) {
    tn_frees *f = ks->lets ? ks->f : 0;
    if (!f) tn_frees_back(ks);
    ks->cur0 = ks->cur1; ks->chunk0 = ks->chunk1; ks->f = ks->f1; ks->np = ks->np1; ks->hit = ks->hit1; ks->by = 0; ks->lets = 0;
    if (f) tn_frees_join(ks, f);
}
static void tn_over_end(tn_side *ks) { if (ks && ks->by) tn_over_done(ks); }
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
    void *p = n < TN_MAP ? tn_mem(n) : tn_big_data(n);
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
        char *start = tn_big_start(p); // the data keeps its place in the first page
        size_t was = tn_round(old) + TN_BIG_MORE, now = tn_round(n) + TN_BIG_MORE;
        if (q) { TN_UNROOT(q, now); TN_UNROOT(start, was); }
        if (q) q = mremap(start, was, now, MREMAP_MAYMOVE | MREMAP_FIXED, q);
        if (q && q != MAP_FAILED) TN_ROOT(q, now);
        if (!q || q == MAP_FAILED) tn_panic(10, 0, 0, 0);
        q = (char *)q + ((char *)p - start);
#elif defined(__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__) // macOS: move the pages to the new place, copy nothing
        if (!q) tn_panic(10, 0, 0, 0);
        char *start = tn_big_start(p); // the data keeps its place in the first page
        uint64_t to = (uint64_t)(uintptr_t)q;
        q = (char *)q + ((char *)p - start);
        int cur, max;
        if (mach_vm_remap(mach_task_self_, &to, tn_round(old < n ? old : n) + TN_BIG_MORE, 0, TN_VM_FIXED_OVERWRITE, mach_task_self_, (uint64_t)(uintptr_t)start, 0, &cur, &max, 1) != 0)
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
    if (n && !*(const char *)x) { // zeros: no copies that read what was just written
        int64_t z = 1;
        while (z < size && !((const char *)x)[z]) z++;
        if (z >= size) { memset(a->p, 0, (size_t)(n * size)); return a; }
    }
    // item by item first: a copy of what was just written waits for it
    int64_t k = 0, end = n * size;
    for (; k < end && k < 64; k += size) memcpy((char *)a->p + k, x, (size_t)size);
    // copies what is there, up to 4 KB at a time
    while (k < end) {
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
    if (size == 4 && (uint64_t)n <= TN_SMALL / 4) {
        tn_arr *a = tn_alloc((int64_t)sizeof(tn_arr) + n * 4);
        a->len = a->cap = (int32_t)n;
        a->p = n ? a + 1 : 0;
        for (int64_t i = 0; i < n; i++) memcpy((char *)a->p + i * 4, x, 4);
        return a;
    }
    uint64_t b[2] = { 0, 0 };
    if (size > 16) return tn_arr_fill_with(n, x, size, line); // a value struct (spec/values.md)
    memcpy(b, x, (size_t)size);
    if (n >= 0 && n * size <= TN_SMALL && !(b[0] | b[1])) {
        tn_arr *a = tn_arr_new(n, size, line);
        if (n) memset(a->p, 0, (size_t)(n * size));
        return a;
    }
    if (n * size <= TN_SMALL || n > INT32_MAX || (b[0] | b[1])) return tn_arr_fill_with(n, x, size, line);
    tn_arr *a = tn_alloc(sizeof(tn_arr)); a->len = a->cap = (int32_t)n;
    size_t all = (size_t)(n * size);
    tn_lim_take((int64_t)all);
    a->p = 0;
    tn_own_big(a, size);
    a->p = all < TN_MAP ? tn_mem0(all) : tn_big_data(all); // the same source as in tn_data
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
        tn_cap_path(path, 1);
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
// i128(s) and u128(s), as tn_parse_int
static tn_u128 tn_parse_128(tn_str *s, int is_signed, int64_t line) {
    const char *a, *z;
    tn_trim(s, &a, &z);
    int neg = a < z && *a == '-', r = 0;
    if (a < z && (*a == '-' || *a == '+')) a++;
    tn_u128 v = 0, max = ~(tn_u128)0, most = is_signed ? (max >> 1) + (tn_u128)neg : neg ? 0 : max;
    if (a == z || tn_digits(a, z) != z) r = 1;
    for (; !r && a < z; a++) {
        unsigned d = (unsigned)(*a - '0');
        if (v > most / 10 || d > most - v * 10) r = 2;
        else v = v * 10 + d;
    }
    if (r) {
        char why[32];
        sprintf(why, " is %s %s", r == 1 ? "not a valid" : "out of range for", is_signed ? "i128" : "u128");
        tn_fail(15, line, "", s, why);
    }
    return neg ? 0 - v : v;
}
TN tn_i128 tn_parse_i128(tn_str *s, int64_t line) { return (tn_i128)tn_parse_128(s, 1, line); }
TN tn_u128 tn_parse_u128(tn_str *s, int64_t line) { return tn_parse_128(s, 0, line); }
// i128(x) and u128(x) of a float: towards zero, limited to the range, NaN is 0. By halves, as the conversion of C
// calls a function that not every platform has
static tn_u128 tn_f2w(double a) {
    uint64_t hi = (uint64_t)(a / 18446744073709551616.0);
    return (tn_u128)hi << 64 | (uint64_t)(a - (double)hi * 18446744073709551616.0);
}
TN tn_i128 tn_f2i128(double x) {
    if (x != x) return 0;
    if (x >= 0x1p127) return ~TN_I128_MIN;
    if (x <= -0x1p127) return TN_I128_MIN;
    return x < 0 ? -(tn_i128)tn_f2w(-x) : (tn_i128)tn_f2w(x);
}
TN tn_u128 tn_f2u128(double x) { return x >= 0x1p128 ? ~(tn_u128)0 : x > 0 ? tn_f2w(x) : 0; }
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
    munmap(p + from, n + TN_BIG_MORE - from);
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
#if !defined(_WIN32) && !defined(__wasi__)
        if ((uintptr_t)s & (TN_BIG - 1)) r = 0; // not at the start of its block
#endif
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
    TN_UNROOT(base, tn_round((size_t)size) + TN_BIG_MORE);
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
static int tn_young_own(const void *p, tn_side *s);
// Whether p was made in the arena below s since chunk c0 was filled up to m. *hit is the chunk that gave the last yes: freed
// blocks are used again, so most values lie in a few chunks, while a program that keeps much has a hundred.
static int tn_young_from(const void *p, tn_side *s, const tn_chunk *c0, const char *m, tn_chunk **hit) {
    tn_chunk *h = *hit;
    if (h && (const char *)p > (const char *)h && (const char *)p < h->end) return h != c0 || (const char *)p >= m;
    for (tn_chunk *c = s->chunk; c; c = c->before) {
        int in = (const char *)p > (const char *)c && (const char *)p < c->end;
        if (in) *hit = c;
        if (c == c0) return in && (const char *)p >= m;
        if (in) return 1;
    }
    return 0;
}
// whether p was made in the arena below s since the loop began; s is the current side arena
static int tn_young_since(const void *p, tn_side *s) { return tn_young_from(p, s, s->chunk0, s->cur0, &s->hit); }
// the same, or what the loop below that may be freed here too (`lets`)
static int tn_young_in(const void *p, tn_side *s) { return s->lets ? tn_young_own(p, s) : tn_young_since(p, s); }
// the same since the loop began that has s, also while s is lent to a loop of a function it called (tn_side_enter_ks)
static __attribute__((noinline)) int tn_young_own(const void *p, tn_side *s) {
    return s->by ? tn_young_from(p, s, s->chunk1, s->cur1, &s->hit1) : tn_young_since(p, s);
}
// Notes p for the start of the next round: a block of 4 * what bytes, or with bit 0 of `what` set a value whose shape
// is at what - 1 (shapes are static int32_t data, so bit 0 of their address is free). A pair (i, 0) before a value says that
// its shape begins at d[i], not at d[1].
#define TN_NOTE_VALUE 1
static tn_frees *tn_frees_new(void) {
    tn_frees *f = tn_fspare;
    if (f) tn_fspare = f->next;
    else if (!(f = calloc(1, sizeof(tn_frees)))) return TN_FREES_ON;
    return f;
}
static __attribute__((noinline)) int tn_note_room(tn_frees **at, int64_t n) { // room for n more words
    if (*at == TN_FREES_ON) *at = tn_frees_new();
    tn_frees *f = *at;
    if (f <= TN_FREES_ON) return 0;
    if (f->np + n > f->pcap) {
        int64_t cap = f->pcap ? f->pcap * 2 : 64;
        while (cap < f->np + n) cap *= 2;
        void **v = realloc(f->pend, (size_t)cap * sizeof(void *));
        if (!v) return 0; // the block stays unused
        f->pend = v; f->pcap = cap;
    }
    return 1;
}
static int tn_note_f(tn_frees **at, void *p, intptr_t what) {
    if (!tn_note_room(at, 2)) return 0;
    tn_frees *f = *at;
    f->pend[f->np++] = p;
    f->pend[f->np++] = (void *)what;
    return 1;
}
// p is from before the loop that has s: the loop of the caller frees it
static __attribute__((noinline)) int tn_note_below(tn_side *s, void *p, intptr_t what) {
    if (tn_young_since(p, s)) return 0;
    if (tn_note_f(&s->f1, p, what)) s->np1 = 1;
    return 1;
}
// The same for a part p, of shape d[i], of a value that the loop made: `g.list[0] = pop(g.q)`. The round of the caller may hold
// it or something in it, so all of it waits for that round, also blocks that it got in this loop.
static __attribute__((noinline)) void tn_note_part(tn_side *s, void *p, const int32_t *d, int32_t i) {
    if (!tn_note_room(&s->f1, 4)) return;
    if (i != 1) tn_note_f(&s->f1, (void *)(intptr_t)i, 0);
    tn_note_f(&s->f1, p, (intptr_t)d + TN_NOTE_VALUE);
    s->np1 = 1;
}
static void tn_note(tn_side *s, void *p, intptr_t what) {
    if (__builtin_expect(s->lets != 0, 0) && tn_note_below(s, p, what)) return;
    if (!tn_note_f(&s->f, p, what)) return;
    s->np = 1;
    if (s->by) s->by->np = 1; // the loop that has s looks only at its own
}
// a block of n bytes that is free from the next round on
static void tn_pend(tn_side *s, void *p, int64_t n) {
    n = (n + 7) & ~(int64_t)7;
    if (n >= 8 && n <= TN_SMALL) tn_note(s, p, (intptr_t)(n >> 3) << 1);
}
static void tn_drop_v(tn_side *s, void *p, const int32_t *d, int32_t i, int depth);
static __attribute__((noinline)) void *tn_reuse_below(tn_side *s, int64_t n) { // what waits free for the caller's loop
    tn_fstack *l = &s->f1->free[n >> 3];
    if (!l->n) return 0;
    void *p = l->v[--l->n];
    TN_UNPOISON(p, n);
    return p;
}
static void *tn_reuse(tn_side *s, int64_t n) {
    if (s->f <= TN_FREES_ON || n > TN_SMALL) return 0;
    tn_fstack *l = &s->f->free[n >> 3];
    if (!l->n) return s->lets && s->f1 > TN_FREES_ON ? tn_reuse_below(s, n) : 0;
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
TN void tn_side_enter_ks(tn_side *s, tn_side *ks, int64_t ksd) {
    tn_side_enter_f(s);
    if (!ks) return;
    TN_LENT(ks, "at the start of a loop");
    ks->cur1 = ks->cur0; ks->chunk1 = ks->chunk0; ks->f1 = ks->f; ks->np1 = ks->np != 0; ks->hit1 = ks->hit; ks->hit = 0;
    ks->cur0 = ks->cur; ks->chunk0 = ks->chunk; ks->np = 0; ks->by = s;
    ks->lets = ksd && ks->f;
    ks->f = ks->lets && ks->f1 > TN_FREES_ON ? tn_frees_new() : TN_FREES_ON; // lists at once: there may be blocks in f1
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
// a block of a value that s frees now
static inline __attribute__((always_inline)) void tn_freed_in(tn_side *s, void *p, int64_t k) {
    if (__builtin_expect(s->lets != 0, 0) && !tn_young_since(p, s)) tn_note(s, p, (intptr_t)k << 1);
    else tn_freed(s->f, p, k);
}
// Lists f of a loop that ended (tn_side_enter_ks) go to those of s, the loop of the caller: nothing refers to the free blocks,
// and what waits is freed when the next round of s begins.
static void tn_frees_join(tn_side *s, tn_frees *f) {
    if (f <= TN_FREES_ON) return;
    if (s->f == TN_FREES_ON) { s->f = f; s->np = f->np != 0; return; }
    for (int32_t i = 0; i < f->nused; i++) {
        int64_t k = f->used[i];
        for (int32_t j = 0; j < f->free[k].n; j++) tn_freed(s->f, f->free[k].v[j], k);
    }
    if (tn_note_room(&s->f, f->np)) for (int64_t i = 0; i < f->np; i += 2) if (tn_note_f(&s->f, f->pend[i], (intptr_t)f->pend[i + 1])) s->np = 1;
    tn_side old = { .f = f };
    tn_frees_back(&old);
}
// at the start of each round: what earlier rounds freed can be used again
TN_COLD TN_FAR void tn_side_round_slow(tn_side *s) {
    tn_frees *f = s->f;
    if (s->over && s->over->np) tn_side_round_slow(s->over);
    s->np = 0;
    if (f <= TN_FREES_ON || !f->np) return;
    int32_t at = 1;
    for (int64_t i = 0; i < f->np; i += 2) { // a value appends its blocks
        intptr_t what = (intptr_t)f->pend[i + 1];
        if (!what) { at = (int32_t)(intptr_t)f->pend[i]; continue; }
        if (what & TN_NOTE_VALUE) { tn_drop_v(s, f->pend[i], (const int32_t *)(what - TN_NOTE_VALUE), at, 0); at = 1; }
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
static void tn_objc_unrec(tn_side *s, void *o, const int32_t *d, int32_t i);
static void tn_handle_unrec(tn_side *s, void *h, const int32_t *d, int32_t i);
static void tn_drop_v(tn_side *s, void *p, const int32_t *d, int32_t i, int depth) {
    if (i && p && d[i] == 7) { tn_objc_unrec(s, p, d, i); return; } // an objc.id: its record, not the object, is young
    if (i && p && d[i] == 8) { tn_handle_unrec(s, p, d, i); return; } // the same for a task, channel, mutex...
    if (!i || !p || depth > 10000 || !tn_young_in(p, s)) return;
    if (__builtin_expect(s->lets != 0, 0) && !tn_young_since(p, s)) { tn_note_part(s, p, d, i); return; }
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
        if (a->p && b > 0 && b <= TN_SMALL && (a->p == (void *)(a + 1) || tn_young_in(a->p, s))) tn_freed_in(s, a->p, (b + 7) >> 3);
        tn_freed_in(s, a, (int64_t)(sizeof(tn_arr) + 7) >> 3);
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
        static const int32_t key[] = { 0, 1 }; // a text; static, as a note may hold it (tn_note_part)
        tn_map *m = p;
        int64_t box = d[i + 3];
        for (int64_t j = 0; j < m->n; j++) {
            tn_ent *x = tn_map_nth(m, j);
            if (!x) continue;
            if (d[i + 1]) tn_drop_v(s, (void *)x->key, key, 1, depth + 1);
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
static void tn_objc_unrec(tn_side *s, void *o, const int32_t *d, int32_t i) {
    for (tn_bigrec **q = &s->bigs; *q && tn_young_in(*q, s); q = &(*q)->next) {
        tn_bigrec *r = *q;
        if (r->owner != o || r->size != TN_OBJC) continue;
        if (s->lets && !tn_young_since(r, s)) { tn_note_part(s, o, d, i); return; } // the round of the caller has it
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
static void tn_objc_unrec(tn_side *s, void *o, const int32_t *d, int32_t i) { (void)s, (void)o, (void)d, (void)i; }
#endif
// a store into older data replaces p, a value of shape d (own::shape)
TN void tn_drop_in(tn_side *s, void *p, const int32_t *d) {
    if (!p || (d[1] < 7 && !tn_young_in(p, s))) return;
    if (d[1] == 1) tn_pend(s, p, 4 + ((tn_str *)p)->len); // a text never changes: no walk for its one block
    else tn_note(s, p, (intptr_t)d + TN_NOTE_VALUE);
}
// a store in a function that took the arena ks of its caller replaces p there: freed when the caller let it (tn_ksd)
TN void tn_drop_ks(tn_side *ks, int64_t ksd, void *p, const int32_t *d) { if (ksd && ks) tn_drop_in(ks, p, d); }
// `x.items = filter(x.items, f)`: the items of a that b leaves out have no place any more. b has the others in the same order;
// when it does not, f changed x.items meanwhile, and all stay
TN_FAR void tn_drop_rest(tn_side *s, int64_t leave, tn_arr *a, tn_arr *b, const int32_t *d) {
    if (!s || !leave || a->len == b->len) return;
    void **x = a->p, **y = b->p;
    int64_t n = a->len, m = b->len, k = 0;
    for (int64_t i = 0; i < n && k < m; i++) k += x[i] == y[k];
    if (k < m) return;
    k = 0;
    for (int64_t i = 0; i < n; i++) {
        if (k < m && x[i] == y[k]) k++;
        else tn_drop_in(s, x[i], d);
    }
}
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
static void tn_handle_unrec(tn_side *s, void *h, const int32_t *d, int32_t i) {
    int k = 0;
    for (tn_bigrec **q = &s->bigs; *q && k < 256 && tn_young_in(*q, s); q = &(*q)->next, k++) {
        tn_bigrec *r = *q;
        if (r->owner != h || r->size != TN_HANDLE) continue;
        if (s->lets && !tn_young_since(r, s)) { tn_note_part(s, h, d, i); return; } // the round of the caller has it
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
    char *mark; // of a call whose result is a number: its memory goes when it returns, see tn_lib_enter_num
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
TN_TLS(struct tn_lib_memory *, tn_lib_mem, ) // the memory of its own that calls use now, or null: the arenas of the thread
#define tn_lib_mem TN_TL(tn_lib_mem)
// One value at a time: two in one register would be read before the store of the newer one is done, which waits.
#define TN_LIB_SWAP(T, x, y) do { __typeof__(T) a_ = (x); __typeof__(T) b_ = (y); __asm__("" : "+r"(a_), "+r"(b_)); (x) = b_; (y) = a_; } while (0)
static void tn_lib_swap(void) {
    TN_LIB_SWAP(char *, tn_cur, tn_lib_other.cur);
    TN_LIB_SWAP(char *, tn_end, tn_lib_other.end);
    TN_LIB_SWAP(tn_chunk *, tn_now_chunk, tn_lib_other.chunk);
    TN_LIB_SWAP(char *, tn_lib_base, tn_lib_other.base);
    if (tn_bigs || tn_lib_other.bigs) TN_LIB_SWAP(tn_bigrec *, tn_bigs, tn_lib_other.bigs);
    if (tn_loans || tn_lib_other.loans) TN_LIB_SWAP(struct tn_lent *, tn_loans, tn_lib_other.loans);
    if (tn_ar.dels || tn_lib_other.dels) TN_LIB_SWAP(struct tn_dels *, tn_ar.dels, tn_lib_other.dels);
    if (tn_lib_check) {
        TN_LIB_SWAP(uint64_t, tn_lib_by_gen, tn_lib_other.gen);
        TN_LIB_SWAP(const char *, tn_lib_by, tn_lib_other.by);
    }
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
#define TN_LIB_FREED UINT64_MAX // `gen` of what was in a memory of its own (tn_lib_memory)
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
            if (g->gen == TN_LIB_FREED) {
                snprintf(tn_err, sizeof tn_err, "{\"code\":\"FDG1031\",\"message\":\"%s lies in a memory that %smemory_free() has freed\",\"line\":0}", what, pre);
                tn_raise();
            }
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
TN_FAR void tn_lib_globals_set(void) {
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
TN_INLINE void tn_lib_globals_ready(void) {
    if (__builtin_expect(tn_lib_globals && __atomic_load_n(&tn_lib_gstate, __ATOMIC_ACQUIRE) != 2, 0)) tn_lib_globals_set();
}
// A call from the host, or (top = 0) of a function value that C got: that one frees nothing, as the function value
// itself is memory of an earlier call.
TN_COLD TN_FAR void tn_lib_first(void) {
    tn_lib_init();
    tn_lib_ready = 1;
    __atomic_add_fetch(&tn_awake, 1, __ATOMIC_SEQ_CST); // a host thread can always go on, see tn_awake
    if (tn_lib_check && tn_now_chunk) tn_cur = tn_end; // calls of a debug library start in chunks of their own
    tn_lib_base = tn_mark();
}
TN_FAR void tn_lib_turn(void) {
    if (tn_lib_mem) return; // nothing of a memory of its own goes before all of it does
    tn_lib_swap();
    if (tn_lib_check) {
        tn_lib_retire();
        tn_lib_by = tn_lib_fn;
        tn_lib_by_gen = ++tn_lib_gen;
    } else {
        // an arena without a chunk gets one that stays: else the first memory of every call took it from the spare
        // ones, and the next call gave it back
        if (__builtin_expect(!tn_now_chunk, 0)) { tn_alloc(8); tn_lib_base = tn_mark(); }
        tn_release(tn_lib_base);
    }
    tn_del_close(-1);
}
// Inline, as small functions are called often: the arenas turn only after a call that left something in its own.
TN_INLINE void tn_lib_enter(tn_lib_frame *f, int top) {
    // A function value can grow a captured map or array in another arena.
    // Use the same owner tracking as for callbacks from C (tn_outside).
    if (!top && !__atomic_load_n(&tn_cb_ran, __ATOMIC_RELAXED)) __atomic_store_n(&tn_cb_ran, 1, __ATOMIC_RELAXED);
    if (__builtin_expect(!tn_lib_ready, 0)) tn_lib_first();
    // a thread of Fledge (a task, a worker of `parallel`, a module's) that reaches here through C holds live data
    if (top && tn_lib_depth == 0 && !tn_guard && tn_role == 0 && !tn_in_part && (tn_cur != tn_lib_base || !tn_now_chunk || tn_ar.dels || tn_lib_check)) tn_lib_turn();
    f->mark = 0;
    tn_lib_status = 0;
    f->before = tn_guard; f->held = tn_held_n; f->nforeign = tn_lib_nforeign; f->depth = tn_lib_depth; f->sides = tn_sides_now();
    if (f->depth) {
        f->outer_slots = tn_cstr_nested;
        f->outer_next = tn_cstr_next;
        tn_cstr_nested = 0;
        tn_cstr_next = 0;
    }
    tn_lib_depth = f->depth + 1;
    tn_guard = &f->j;
}
TN_FAR void tn_lib_nested(tn_lib_frame *f) {
    if (tn_cstr_nested) {
        tn_cstr_clear(tn_cstr_nested);
        free(tn_cstr_nested);
    }
    tn_cstr_nested = f->outer_slots;
    tn_cstr_next = f->outer_next;
}
TN_INLINE void tn_lib_leave(tn_lib_frame *f) {
    if (f->depth) tn_lib_nested(f);
    tn_guard = f->before; tn_lib_depth = f->depth; tn_lib_nforeign = f->nforeign;
}
// A call from the host that gives a number, a bool, a struct of those or nothing: no one can hold its memory after it. So it works above
// the result of the call before, in the same arena, and gives its memory back when it returns; the arenas do not take
// turns, and what earlier calls gave stays valid. All that is rare goes to tn_lib_enter. A task that is left running can
// read the memory of the call that started it: then nothing is given back here, and the next calls take turns again.
static inline int tn_lib_tasks(void) { return __atomic_load_n(&tn_tasks, __ATOMIC_RELAXED) != 0; }
TN_INLINE void tn_lib_enter_num(tn_lib_frame *f) {
    if (TN_LIKELY(tn_lib_ready && !tn_lib_check && tn_lib_depth == 0 && !tn_guard && tn_role == 0 && !tn_in_part && tn_now_chunk && !tn_ar.dels && !tn_lib_tasks())) {
        f->mark = tn_mark();
        tn_lib_status = 0;
        f->before = 0; f->held = tn_held_n; f->nforeign = tn_lib_nforeign; f->depth = 0; f->sides = tn_sides_now();
        tn_lib_depth = 1;
        tn_guard = &f->j;
    } else tn_lib_enter(f, 1);
}
TN_INLINE void tn_lib_leave_num(tn_lib_frame *f) {
    if (TN_LIKELY(f->mark != 0)) {
        if (!__builtin_expect(tn_lib_tasks(), 0)) {
            if (__builtin_expect(tn_ar.dels != 0, 0)) tn_del_close(-1);
            if (tn_cur != f->mark) tn_release(f->mark);
        }
        tn_guard = 0; tn_lib_depth = 0; tn_lib_nforeign = f->nforeign;
    } else tn_lib_leave(f);
}
// after a runtime error, which jumped to f->j
TN void tn_lib_failed(tn_lib_frame *f) {
    tn_lib_leave(f);
    tn_sides_back(f->sides);
    tn_unlock_to(f->held);
    snprintf(tn_lib_msg, sizeof tn_lib_msg, "%s", tn_err);
    if (f->mark && !tn_lib_tasks()) { tn_del_close(-1); tn_release(f->mark); }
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
TN_INLINE void tn_lib_ok(void) { tn_lib_status = 0; }
TN const char *tn_lib_error(void) { return tn_lib_status ? tn_lib_msg : 0; }
TN int32_t tn_lib_error_code(void) { return tn_lib_status == 1 ? tn_lib_code : -1; }
TN void tn_lib_on_error(void (*h)(void *, const char *), void *ctx) {
    tn_lib_handler_ctx = ctx;
    __atomic_store_n(&tn_lib_handler, h, __ATOMIC_RELEASE);
}
TN void tn_lib_keep(void) {
    if (tn_lib_mem) return;
    if (!tn_lib_ready) { tn_lib_frame f; tn_lib_enter(&f, 0); tn_lib_leave(&f); }
    tn_lib_base = tn_mark();
    tn_lib_other.base = tn_lib_other.cur;
}
// A memory of its own for data that C holds, such as an object that a function value captured: between two calls of
// tn_lib_memory_use the thread allocates there and not in its two arenas. Nothing in it goes when calls end (tn_lib_turn),
// all of it goes at once (tn_lib_memory_free), and any thread may use it, one at a time. What belongs to an arena changes
// with it, as for a coroutine (tn_co_swap), so a callback in the middle of a call may use another memory.
typedef struct { tn_arena a; tn_side *sides, *ks; int64_t ksd; tn_text_table texts; uintptr_t text_lo, text_span; char *base; uint64_t gen; const char *by; int more; } tn_lib_state_of;
typedef struct tn_lib_memory {
    tn_lib_state_of s;
    int busy;  // a thread uses it now
    int from;  // the depth of calls when it was entered
    int held;  // the depth of the call in it that a callback left, else 0
    int freed; // debug libraries keep the head
} tn_lib_memory;
TN_TLS(tn_lib_state_of, tn_lib_own, ) // that of the thread while tn_lib_mem is set
#define tn_lib_own TN_TL(tn_lib_own)
// Between calls most of it is empty, and then it is neither saved nor loaded: `more` says that a saved state has the rest too.
// The state that is in use has zeros there, so that a short save leaves it right. An empty table of texts stays with the thread.
static int tn_lib_state_get(tn_lib_state_of *s) {
    tn_arena_get(&s->a);
    s->base = tn_lib_base;
    if (__builtin_expect(!(tn_lib_depth | tn_lib_check) && !tn_texts.n && !tn_ar.text_lo, 1)) return 0;
    s->sides = tn_sides; s->ks = tn_ks; s->ksd = tn_ksd; s->texts = tn_texts; s->text_lo = tn_ar.text_lo; s->text_span = tn_ar.text_span;
    s->gen = tn_lib_by_gen; s->by = tn_lib_by;
    return s->more = 1;
}
static void tn_lib_state_set(tn_lib_state_of *s, int all) {
    tn_arena_set(&s->a);
    tn_lib_base = s->base;
    if (__builtin_expect(!(all | s->more), 1)) return;
    tn_text_table texts = tn_texts;
    tn_sides = s->sides; tn_ks = s->ks; tn_ksd = s->ksd; tn_texts = s->texts; tn_ar.text_lo = s->text_lo; tn_ar.text_span = s->text_span;
    tn_lib_by_gen = s->gen; tn_lib_by = s->by;
    if (!all) free(texts.at); // an empty one, that nobody saved
    s->sides = s->ks = 0; s->ksd = 0; s->texts = (tn_text_table){ 0, 0, 0 }; s->text_lo = s->text_span = 0; s->more = 0;
}
// a mistake of the host outside of a call: as a runtime error of one
static int tn_lib_misuse(const char *what) {
    snprintf(tn_lib_msg, sizeof tn_lib_msg, "{\"code\":\"FDG1031\",\"message\":\"%s\",\"line\":0}", what);
    tn_lib_status = 101;
    void (*h)(void *, const char *) = __atomic_load_n(&tn_lib_handler, __ATOMIC_ACQUIRE);
    if (h) h(tn_lib_handler_ctx, tn_lib_msg);
    else fprintf(stderr, "%s\n", tn_lib_msg);
    return 0;
}
// bytes: about how much it will hold, for its first block; more is made as needed
TN tn_lib_memory *tn_lib_memory_new(int64_t bytes) {
    tn_lib_memory *m = calloc(1, sizeof *m);
    if (!m) return 0;
    if (tn_lib_check) {
        tn_chunk *c = tn_lib_chunk();
        c->before = 0;
        m->s.a.chunk = c; m->s.a.cur = (char *)(c + 1); m->s.a.end = c->end;
        m->s.gen = TN_LIB_FREED;
    } else tn_arena_sized(&m->s.a, bytes < 1024 ? 1024 : bytes > 1 << 20 ? 1 << 20 : ((size_t)bytes + sizeof(tn_chunk) + 15) & ~(size_t)15);
    return m;
}
// Calls on this thread allocate in m from now on, or null: as before the first memory. Gives what they used until now.
TN tn_lib_memory *tn_lib_memory_use(tn_lib_memory *m) {
    if (__builtin_expect(!tn_lib_ready, 0)) tn_lib_first();
    tn_lib_memory *old = tn_lib_mem;
    if (m == old) return old;
    // a check for mistakes, not a lock: two threads that come in the same moment may both pass
    if (m && (m->freed || __atomic_load_n(&m->busy, __ATOMIC_ACQUIRE))) {
        tn_lib_misuse(m->freed ? "a memory is used after memory_free()" : "a memory is used by two threads at once");
        return old;
    }
    int all;
    if (old) {
        all = tn_lib_state_get(&old->s);
        if (tn_lib_depth > old->from && !old->held) old->held = tn_lib_depth;
        __atomic_store_n(&old->busy, 0, __ATOMIC_RELEASE);
    } else all = tn_lib_state_get(&tn_lib_own);
    if (m) __atomic_store_n(&m->busy, 1, __ATOMIC_RELAXED);
    tn_lib_mem = m;
    tn_lib_state_set(m ? &m->s : &tn_lib_own, all);
    if (m) {
        if (!m->held) m->from = tn_lib_depth;
        else if (tn_lib_depth <= m->held) m->held = 0;
    }
    return old;
}
// All of it goes. 1, or 0 when it is in use: by this thread, by another one or by a call that a callback interrupted.
TN int32_t tn_lib_memory_free(tn_lib_memory *m) {
    if (!m) return 1;
    if (m->freed) return tn_lib_misuse("a memory is freed twice");
    if (m == tn_lib_mem || m->held || __atomic_load_n(&m->busy, __ATOMIC_ACQUIRE)) return tn_lib_misuse("a memory that is in use cannot be freed");
    tn_lib_memory *old = tn_lib_memory_use(m);
    if (tn_lib_mem != m) return 0;
    if (tn_lib_check) {
        tn_lib_base = 0;
        tn_lib_retire();
        tn_lib_by_gen = TN_LIB_FREED;
    } else {
        tn_arena_get(&m->s.a);
        tn_arena_free(&m->s.a);
        tn_arena_set(&m->s.a);
    }
    if (tn_ar.dels) { tn_dels_free(tn_ar.dels); tn_ar.dels = 0; }
    free(tn_texts.at);
    tn_texts = (tn_text_table){ 0, 0, 0 };
    tn_lib_memory_use(old);
    if (tn_lib_check) m->freed = 1; else free(m);
    return 1;
}
// Frees all memory of this thread; the next call starts again.
TN void tn_lib_thread_end(void) {
    if (!tn_lib_ready || tn_lib_depth || tn_lib_mem) return;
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
TN_FAR tn_arr *tn_lib_view_slow(void *p, int64_t len, int64_t size) {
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
// Inline: a small function with several arrays spends most of its call here.
// For a call with n arrays of the host: whether their headers and their notes surely fit, so that
// tn_lib_view_in need not ask each time. Nothing else may take memory between the two.
#define TN_HEADER ((int64_t)(sizeof(tn_arr) + 7) & ~(int64_t)7)
TN_INLINE int tn_lib_room(int64_t n) { return tn_lib_nforeign + n <= 64 && n * TN_HEADER <= tn_end - tn_cur; }
TN_INLINE tn_arr *tn_lib_view_in(int *room, void *p, int64_t len, int64_t size) {
    if (TN_LIKELY(*room && (uint64_t)len <= INT32_MAX && (p || !len))) {
        tn_arr *a = (tn_arr *)tn_cur;
        tn_cur += TN_HEADER;
        TN_UNPOISON(a, TN_HEADER);
        a->len = a->cap = (int32_t)len;
        if (len) tn_lib_foreign[tn_lib_nforeign++] = p; else p = 0;
        a->p = p;
        return a;
    }
    *room = 0; // the slow way may take more memory than a header
    return tn_lib_view_slow(p, len, size);
}
TN_INLINE tn_arr *tn_lib_view(void *p, int64_t len, int64_t size) {
    int64_t n = (int64_t)(sizeof(tn_arr) + 7) & ~(int64_t)7;
    if (TN_LIKELY(p && len > 0 && len <= INT32_MAX && tn_lib_nforeign < 64 && n <= tn_end - tn_cur)) {
        tn_arr *a = (tn_arr *)tn_cur;
        tn_cur += n;
        TN_UNPOISON(a, n);
        a->len = a->cap = (int32_t)len;
        a->p = p;
        tn_lib_foreign[tn_lib_nforeign++] = p;
        return a;
    }
    return tn_lib_view_slow(p, len, size);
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
TN void tn_parse_i128_w(tn_i128 *r, tn_str *s, int64_t line) { *r = tn_parse_i128(s, line); }
TN void tn_parse_u128_w(tn_u128 *r, tn_str *s, int64_t line) { *r = tn_parse_u128(s, line); }
TN void tn_f2i128_w(tn_i128 *r, double x) { *r = tn_f2i128(x); }
TN void tn_f2u128_w(tn_u128 *r, double x) { *r = tn_f2u128(x); }
#undef TN_W
#endif

// ---- JavaScript interop for `--target wasm32-browser` (spec/interop.md): what the generated glue calls ----
#ifdef TN_JS
// an imported function: of the module "js" that the glue gives, in a library of the program that emcc links
#ifdef TN_JS_LIB
#define TN_JS_FROM(name)
#define TN_JS_AS(name) __asm__(name)
#else
#define TN_JS_FROM(name) __attribute__((import_module("js"), import_name(name)))
#define TN_JS_AS(name)
#endif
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
#ifdef TN_JS_LIB
// around a call of a Fledge function value from JavaScript, outside of any exported function: there a runtime error
// ends the program, as in one of its threads. What the function makes lives as long as what an exported one gives.
static tn_lib_frame tn_js_frames[16];
static int tn_js_depth;
__attribute__((used)) void fledge_js_enter(void) { if (tn_js_depth++ < 16) tn_lib_enter(&tn_js_frames[tn_js_depth - 1], 0); }
__attribute__((used)) void fledge_js_leave(void) { if (--tn_js_depth < 16) tn_lib_leave(&tn_js_frames[tn_js_depth]); }
#else
// main of a reactor module: the instance stays, so JavaScript can call back into it afterwards
int __main_void(void);
__attribute__((export_name("fledge_js_start"))) int fledge_js_start(void) { return __main_void(); }
#endif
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
    struct tn_lib_memory *f_tn_lib_mem;
    tn_lib_state_of f_tn_lib_own;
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
TN_TLA(struct tn_lib_memory *, tn_lib_mem, )
TN_TLA(tn_lib_state_of, tn_lib_own, )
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


// std/objc.c
// C side of the standard module `objc` (std/objc.fdg): Objective-C blocks made from Fledge function values, and
// messages that return a struct, which `extern fn` cannot express. Everything else (objc_msgSend, classes,
// selectors, retain and release) is called from Fledge directly with `extern fn`.
// The runtime library is linked without libobjc, so the few runtime symbols used here are looked up by name.
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#if defined(__APPLE__)
#include <dlfcn.h>
#endif
// fdg: inline
// (src/inline.rs) the small functions, such as the readers of a struct result, are inlined in a release build; the
// copies in each unit keep their own caches and share the variables marked FDG_OBJC_SHARED
#if defined(TN_UNIT) && !defined(FDG_HOME)
#define FDG_OBJC_SHARED extern
#else
#define FDG_OBJC_SHARED
#endif

// A block as clang lays it out (https://clang.llvm.org/docs/Block-ABI-Apple.html), with one captured word: the
// Fledge function value. Its invoke function is the same for every signature: it is called as
// invoke(block, a, b, ...) and calls the function value as code(f, a, b, ...), so it puts f where the block was
// and jumps. Floats, further arguments and the result are untouched.
struct fdg_objc_desc {
    unsigned long reserved, size;
};
struct fdg_objc_block {
    void *isa;
    int flags, reserved;
    void *invoke;
    struct fdg_objc_desc *desc;
    void *fn;
};
static struct fdg_objc_desc fdg_objc_desc = {0, sizeof(struct fdg_objc_block)};

#if defined(__APPLE__) && (defined(__aarch64__) || defined(__x86_64__))
//
// Around the call it changes to an arena for callbacks and back (tn_cb_enter in src/runtime.c): C may call while any
// region of Fledge code is open, and what the function keeps must not end with that region. The stack stays as the
// caller made it, for arguments on it, so the return address waits in the runtime and 1: is returned to instead.
void tn_cb_enter(void *fn, void *ret);
void *tn_cb_leave(void *result);
#if defined(TN_UNIT) && !defined(FDG_HOME)
extern void (*fledge_cb_enter)(void *, void *);
extern void *(*fledge_cb_leave)(void *);
#else
void (*fledge_cb_enter)(void *, void *) = tn_cb_enter;
void *(*fledge_cb_leave)(void *) = tn_cb_leave;
#endif
static __attribute__((naked)) void fdg_objc_invoke(void) {
#if defined(__aarch64__)
    __asm__ volatile("ldr x0, [x0, #32]\n"   // the function value, after isa, flags, invoke and desc
                     "stp x29, x30, [sp, #-208]!\n"
                     "mov x29, sp\n"
                     "stp x0, x1, [sp, #16]\n"
                     "stp x2, x3, [sp, #32]\n"
                     "stp x4, x5, [sp, #48]\n"
                     "stp x6, x7, [sp, #64]\n"
                     "stp q0, q1, [sp, #80]\n"
                     "stp q2, q3, [sp, #112]\n"
                     "stp q4, q5, [sp, #144]\n"
                     "stp q6, q7, [sp, #176]\n"
                     "mov x1, x30\n"
                     "adrp x16, _fledge_cb_enter@GOTPAGE\n"
                     "ldr x16, [x16, _fledge_cb_enter@GOTPAGEOFF]\n"
                     "ldr x16, [x16]\n"
                     "blr x16\n"
                     "ldp x0, x1, [sp, #16]\n"
                     "ldp x2, x3, [sp, #32]\n"
                     "ldp x4, x5, [sp, #48]\n"
                     "ldp x6, x7, [sp, #64]\n"
                     "ldp q0, q1, [sp, #80]\n"
                     "ldp q2, q3, [sp, #112]\n"
                     "ldp q4, q5, [sp, #144]\n"
                     "ldp q6, q7, [sp, #176]\n"
                     "ldp x29, x30, [sp], #208\n"
                     "adr x30, 1f\n"
                     "ldr x16, [x0]\n"       // its code
                     "br x16\n"
                     "1:\n"
                     "stp x0, x1, [sp, #-80]!\n"
                     "stp q0, q1, [sp, #16]\n"
                     "stp q2, q3, [sp, #48]\n"
                     "adrp x16, _fledge_cb_leave@GOTPAGE\n"
                     "ldr x16, [x16, _fledge_cb_leave@GOTPAGEOFF]\n"
                     "ldr x16, [x16]\n"
                     "blr x16\n"
                     "mov x30, x0\n"
                     "ldp q0, q1, [sp, #16]\n"
                     "ldp q2, q3, [sp, #48]\n"
                     "ldp x0, x1, [sp], #80\n"
                     "ret\n");
#else
    __asm__ volatile("movq 32(%rdi), %rdi\n"
                     "pushq %rdi\n"
                     "pushq %rsi\n"
                     "pushq %rdx\n"
                     "pushq %rcx\n"
                     "pushq %r8\n"
                     "pushq %r9\n"
                     "subq $136, %rsp\n"
                     "movups %xmm0, (%rsp)\n"
                     "movups %xmm1, 16(%rsp)\n"
                     "movups %xmm2, 32(%rsp)\n"
                     "movups %xmm3, 48(%rsp)\n"
                     "movups %xmm4, 64(%rsp)\n"
                     "movups %xmm5, 80(%rsp)\n"
                     "movups %xmm6, 96(%rsp)\n"
                     "movups %xmm7, 112(%rsp)\n"
                     "movq 184(%rsp), %rsi\n" // the return address
                     "movq _fledge_cb_enter@GOTPCREL(%rip), %rax\n"
                     "callq *(%rax)\n"
                     "movups (%rsp), %xmm0\n"
                     "movups 16(%rsp), %xmm1\n"
                     "movups 32(%rsp), %xmm2\n"
                     "movups 48(%rsp), %xmm3\n"
                     "movups 64(%rsp), %xmm4\n"
                     "movups 80(%rsp), %xmm5\n"
                     "movups 96(%rsp), %xmm6\n"
                     "movups 112(%rsp), %xmm7\n"
                     "addq $136, %rsp\n"
                     "popq %r9\n"
                     "popq %r8\n"
                     "popq %rcx\n"
                     "popq %rdx\n"
                     "popq %rsi\n"
                     "popq %rdi\n"
                     "leaq 1f(%rip), %rax\n"
                     "movq %rax, (%rsp)\n"
                     "jmpq *(%rdi)\n"
                     "1:\n"
                     "subq $48, %rsp\n"
                     "movq %rax, (%rsp)\n"
                     "movq %rdx, 8(%rsp)\n"
                     "movups %xmm0, 16(%rsp)\n"
                     "movups %xmm1, 32(%rsp)\n"
                     "movq %rax, %rdi\n"
                     "movq _fledge_cb_leave@GOTPCREL(%rip), %rax\n"
                     "callq *(%rax)\n"
                     "movq %rax, %r11\n"
                     "movq (%rsp), %rax\n"
                     "movq 8(%rsp), %rdx\n"
                     "movups 16(%rsp), %xmm0\n"
                     "movups 32(%rsp), %xmm1\n"
                     "addq $48, %rsp\n"
                     "jmpq *%r11\n");
#endif
}
static void *fdg_objc_fn(const char *name) { return dlsym(RTLD_DEFAULT, name); }
#define FDG_OBJC 1
// objc_msgSend (and objc_msgSend_stret on x86-64) for the helpers below; set with the first selector, which every
// message needs first (fdg_objc_sel). The runtime library is linked without libobjc, so they are not named here.
FDG_OBJC_SHARED void *fledge_objc_send, *fledge_objc_send_stret, *fledge_objc_claim;
#endif
// (FDG_OBJC is undefined, so 0, on other systems)
#if FDG_OBJC
int tn_once(int *state); // src/runtime.c
void tn_once_end(int *state, int ok);
// the functions and the class that the helpers below need, found on the first use
static void *(*fdg_objc_reg)(const char *);
static const char *(*fdg_objc_name)(void *);
static void *fdg_objc_malloc_block, *fdg_objc_retain_sel;
static void fdg_objc_ready(void) {
    static int once;
    if (!tn_once(&once)) return;
    fledge_objc_send = fdg_objc_fn("objc_msgSend");
    fledge_objc_claim = fdg_objc_fn("objc_retainAutoreleasedReturnValue");
#if defined(__x86_64__)
    fledge_objc_send_stret = fdg_objc_fn("objc_msgSend_stret");
#endif
    fdg_objc_reg = (void *(*)(const char *))fdg_objc_fn("sel_registerName");
    fdg_objc_name = (const char *(*)(void *))fdg_objc_fn("sel_getName");
    fdg_objc_malloc_block = fdg_objc_fn("_NSConcreteMallocBlock");
    fdg_objc_retain_sel = fdg_objc_reg("retainCount");
    tn_once_end(&once, 1);
}
#endif

// Messages whose result is a struct (tools/objc_bindgen.py). `extern fn` returns one value, so these helpers put
// the registers of the result into an array that Fledge made, whose address the binding passes as the last
// integer argument of its declaration, padded so that it lands in a register the method does not read (x7 on
// arm64, r9 on x86-64). They take no stack arguments.
// fdg_objc_msg_regs: the result registers: x0, x1, d0..d3 (arm64); rax, rdx, xmm0, xmm1 (x86-64), one u64 each.
static inline void fdg_objc_msg_regs(void) __attribute__((naked));
// fdg_objc_msg_mem (arm64): a result in memory, which arm64 writes through x8: the array is the struct.
static inline void fdg_objc_msg_mem(void) __attribute__((naked));
// fdg_objc_msg_stret (x86-64): objc_msgSend_stret, whose first argument is the array to write.
static inline void fdg_objc_msg_stret(void) __attribute__((naked));
// fdg_objc_msg_claim: a message whose result is an object the caller does not own (+0), taken over as ARC does: the
// marker after the call (mov x29, x29 on arm64; mov %rax, %rdi on x86-64) lets objc_autoreleaseReturnValue in the
// method hand the object over instead of putting it in the autorelease pool, and objc_retainAutoreleasedReturnValue
// takes it, +1 (objc.own). Without the hand-over it is an ordinary retain. No stack arguments.
static inline void fdg_objc_msg_claim(void) __attribute__((naked));
#if FDG_OBJC && defined(__aarch64__)
static inline void fdg_objc_msg_regs(void) {
    __asm__ volatile("stp x29, x30, [sp, #-32]!\n"
                     "mov x29, sp\n"
                     "str x7, [sp, #16]\n"
                     "adrp x16, _fledge_objc_send@GOTPAGE\n"
                     "ldr x16, [x16, _fledge_objc_send@GOTPAGEOFF]\n"
                     "ldr x16, [x16]\n"
                     "blr x16\n"
                     "ldr x9, [sp, #16]\n"
                     "stp x0, x1, [x9]\n"
                     "stp d0, d1, [x9, #16]\n"
                     "stp d2, d3, [x9, #32]\n"
                     "ldp x29, x30, [sp], #32\n"
                     "ret\n");
}
static inline void fdg_objc_msg_mem(void) {
    __asm__ volatile("mov x8, x7\n"
                     "adrp x16, _fledge_objc_send@GOTPAGE\n"
                     "ldr x16, [x16, _fledge_objc_send@GOTPAGEOFF]\n"
                     "ldr x16, [x16]\n"
                     "br x16\n");
}
static inline void fdg_objc_msg_stret(void) { __asm__ volatile("brk #1\n"); }
static inline void fdg_objc_msg_claim(void) {
    __asm__ volatile("stp x29, x30, [sp, #-16]!\n"
                     "mov x29, sp\n"
                     "adrp x16, _fledge_objc_send@GOTPAGE\n"
                     "ldr x16, [x16, _fledge_objc_send@GOTPAGEOFF]\n"
                     "ldr x16, [x16]\n"
                     "blr x16\n"
                     "mov x29, x29\n"
                     "adrp x16, _fledge_objc_claim@GOTPAGE\n"
                     "ldr x16, [x16, _fledge_objc_claim@GOTPAGEOFF]\n"
                     "ldr x16, [x16]\n"
                     "blr x16\n"
                     "ldp x29, x30, [sp], #16\n"
                     "ret\n");
}
#elif FDG_OBJC && defined(__x86_64__)
static inline void fdg_objc_msg_regs(void) {
    __asm__ volatile("pushq %rbp\n"
                     "movq %rsp, %rbp\n"
                     "pushq %r9\n"
                     "subq $8, %rsp\n"
                     "movq _fledge_objc_send@GOTPCREL(%rip), %r11\n"
                     "callq *(%r11)\n"
                     "movq -8(%rbp), %r9\n"
                     "movq %rax, (%r9)\n"
                     "movq %rdx, 8(%r9)\n"
                     "movsd %xmm0, 16(%r9)\n"
                     "movsd %xmm1, 24(%r9)\n"
                     "leave\n"
                     "retq\n");
}
static inline void fdg_objc_msg_mem(void) { __asm__ volatile("ud2\n"); }
static inline void fdg_objc_msg_stret(void) {
    __asm__ volatile("movq _fledge_objc_send_stret@GOTPCREL(%rip), %r11\n"
                     "jmpq *(%r11)\n");
}
static inline void fdg_objc_msg_claim(void) {
    __asm__ volatile("pushq %rbp\n"
                     "movq %rsp, %rbp\n"
                     "movq _fledge_objc_send@GOTPCREL(%rip), %r11\n"
                     "callq *(%r11)\n"
                     "movq %rax, %rdi\n"
                     "movq _fledge_objc_claim@GOTPCREL(%rip), %r11\n"
                     "callq *(%r11)\n"
                     "popq %rbp\n"
                     "retq\n");
}
#else
static inline void fdg_objc_msg_regs(void) {}
static inline void fdg_objc_msg_mem(void) {}
static inline void fdg_objc_msg_stret(void) {}
static inline void fdg_objc_msg_claim(void) {}
#endif
// The words of a struct result, for fdg_objc_msg_* to write without an array made for each call: the binding
// passes fdg_objc_out() where it passed the array, and reads the fields right after the call, before anything else
// of this thread can send a message.
static _Thread_local uint64_t fdg_objc_out_w[16];
static inline void *fdg_objc_out(void) { return fdg_objc_out_w; }
// word i of out (the address that fdg_objc_out gave, read once for each call: an access of a thread-local costs a call
// on macOS), as u64, f64, or the f32 in half h
static inline uint64_t fdg_objc_word(const void *out, int64_t i) {
    uint64_t w;
    memcpy(&w, (const uint64_t *)out + (i & 15), 8);
    return w;
}
static inline double fdg_objc_word_f64(const void *out, int64_t i) {
    double d;
    memcpy(&d, (const uint64_t *)out + (i & 15), 8);
    return d;
}
static inline float fdg_objc_word_f32(const void *out, int64_t i, int64_t h) {
    float f;
    memcpy(&f, (const char *)((const uint64_t *)out + (i & 15)) + 4 * (h & 1), 4);
    return f;
}
// A field of a struct result, from the array of fdg_objc_msg_*: the f64 in word i, the f32 in half h of word i.
static inline double fdg_objc_f64_at(const uint64_t *w, int64_t i) {
    double d;
    memcpy(&d, w + i, 8);
    return d;
}
static inline float fdg_objc_f32_at(const uint64_t *w, int64_t i, int64_t h) {
    float f;
    memcpy(&f, (const char *)(w + i) + 4 * h, 4);
    return f;
}
#ifndef FDG_OBJC
#define FDG_OBJC 0
#endif

// The runtime keeps objects of Fledge values (objc.id) by records in the arena of their region (src/runtime.c).
void *tn_objc_take(void *o, int64_t own);
void *tn_objc_push(void);
void tn_objc_pop(void *t);

// A heap block that calls f, owned by the current region (an objc.id): the API that keeps the block copies it,
// as for blocks of Objective-C. Released for the last time, the block is freed (not f).
static inline void *fdg_objc_block(void *f) {
#if FDG_OBJC
    fdg_objc_ready();
    struct fdg_objc_block *b = calloc(1, sizeof *b);
    b->isa = fdg_objc_malloc_block;
    b->flags = (1 << 24) | 2; // BLOCK_NEEDS_FREE, one reference
    b->invoke = (void *)fdg_objc_invoke;
    b->desc = &fdg_objc_desc;
    b->fn = f;
    return tn_objc_take(b, 1);
#else
    (void)f;
    return 0;
#endif
}

// The selector of a name, given as the bytes of a Fledge str (not zero-terminated). Selectors are cached by the
// address of the bytes, which is the same each time for a literal in the program; the name is compared too, so a
// str at a reused address is never mistaken. Threads may race on an entry: each reads one pointer and checks it.
static inline void *fdg_objc_sel(const char *s, int64_t n) {
#if FDG_OBJC
    static struct { const char *at; void *sel; } cache[512];
    fdg_objc_ready();
    size_t h = ((uintptr_t)s >> 3 ^ (uintptr_t)s >> 12) & 511;
    void *sel = __atomic_load_n(&cache[h].sel, __ATOMIC_ACQUIRE);
    if (sel && __atomic_load_n(&cache[h].at, __ATOMIC_RELAXED) == s) {
        const char *k = fdg_objc_name(sel);
        if (memcmp(k, s, (size_t)n) == 0 && k[n] == 0) return sel;
    }
    char b[256], *c = n < 256 ? b : malloc((size_t)n + 1);
    memcpy(c, s, (size_t)n);
    c[n] = 0;
    sel = fdg_objc_reg(c);
    if (c != b) free(c);
    __atomic_store_n(&cache[h].at, s, __ATOMIC_RELAXED);
    __atomic_store_n(&cache[h].sel, sel, __ATOMIC_RELEASE);
    return sel;
#else
    (void)s, (void)n;
    return 0;
#endif
}
// The selector of a literal of the program, kept by its address: literals are made once and never freed, so the
// address stands for the name (as a selector reference of clang does). An open table that only grows; a
// reader takes no lock. A full table falls back to fdg_objc_sel.
#define FDG_OBJC_LITS 8192
static inline void *fdg_objc_sel_lit(const char *s, int64_t n) {
#if FDG_OBJC
    static struct { const char *at; void *sel; } t[FDG_OBJC_LITS];
    static int used;
    static int lock;
    size_t h = (size_t)(((uintptr_t)s * 0x9E3779B97F4A7C15ull) >> 51);
    for (int k = 0; k < 64; k++, h = (h + 1) & (FDG_OBJC_LITS - 1)) {
        const char *at = __atomic_load_n(&t[h].at, __ATOMIC_ACQUIRE);
        if (at == s) return t[h].sel;
        if (!at) {
            void *sel = fdg_objc_sel(s, n);
            while (__atomic_exchange_n(&lock, 1, __ATOMIC_ACQUIRE)) {}
            // another thread may have taken this slot meanwhile: then look on
            if (!t[h].at && used < FDG_OBJC_LITS / 2) {
                t[h].sel = sel;
                __atomic_store_n(&t[h].at, s, __ATOMIC_RELEASE);
                used++;
                __atomic_store_n(&lock, 0, __ATOMIC_RELEASE);
                return sel;
            }
            int full = used >= FDG_OBJC_LITS / 2;
            __atomic_store_n(&lock, 0, __ATOMIC_RELEASE);
            if (full) return sel;
            if (__atomic_load_n(&t[h].at, __ATOMIC_ACQUIRE) == s) return t[h].sel;
        }
    }
    return fdg_objc_sel(s, n);
#else
    (void)s, (void)n;
    return 0;
#endif
}
static inline _Bool fdg_objc_is_null(const void *p) { return p == 0; }
// objc.id (spec/modules/objc.md): a result the caller does not own gets a reference of the region, one it owns is given
static inline void *fdg_objc_take(void *o) { return tn_objc_take(o, 0); }
static inline void *fdg_objc_own(void *o) { return tn_objc_take(o, 1); }
static inline void *fdg_objc_nil(void) { return 0; }
static inline _Bool fdg_objc_is_nil(const void *o) { return o == 0; }
static inline void *fdg_objc_raw(void *o) { return o; }
static inline void *fdg_objc_pool(void) { return tn_objc_push(); }
static inline void fdg_objc_drain(void *p) { tn_objc_pop(p); }
static inline int64_t fdg_objc_retain_count(void *o) {
#if FDG_OBJC
    fdg_objc_ready();
    return o ? ((int64_t(*)(void *, void *))fledge_objc_send)(o, fdg_objc_retain_sel) : 0;
#else
    (void)o;
    return 0;
#endif
}
// The method family of a selector, by the rules of ARC: 1 for alloc, new, copy and mutableCopy (the result is
// +1), 2 for init (it consumes the receiver and gives +1), else 0. A family word ends the name or is followed by
// a character that is not a small letter: "newBuffer" is in the family new, "newly" is not.
static inline int32_t fdg_objc_family(const char *s, int64_t n) {
    static const char *const words[] = {"alloc", "new", "copy", "mutableCopy", "init"};
    while (n > 0 && *s == '_') s++, n--;
    for (int k = 0; k < 5; k++) {
        int64_t w = (int64_t)strlen(words[k]);
        if (n >= w && memcmp(s, words[k], (size_t)w) == 0 && (n == w || !(s[w] >= 'a' && s[w] <= 'z')))
            return k == 4 ? 2 : 1;
    }
    return 0;
}
// Does method `sel` of o give an object or a class? A method without a result leaves anything in the register of the
// result, so objc.send asks the runtime first. A method that o only forwards is known by its signature.
static inline _Bool fdg_objc_gives(void *o, void *sel) {
#if FDG_OBJC
    static void *(*method)(void *, void *), *(*class_of)(void *);
    static const char *(*types)(void *);
    static void *(*send)(void *, void *, void *);
    static void *sig, *ret;
    if (!__atomic_load_n(&ret, __ATOMIC_ACQUIRE)) {
        void *(*reg)(const char *) = (void *(*)(const char *))fdg_objc_fn("sel_registerName");
        class_of = (void *(*)(void *))fdg_objc_fn("object_getClass");
        types = (const char *(*)(void *))fdg_objc_fn("method_getTypeEncoding");
        method = (void *(*)(void *, void *))fdg_objc_fn("class_getInstanceMethod");
        send = (void *(*)(void *, void *, void *))fdg_objc_fn("objc_msgSend");
        sig = reg("methodSignatureForSelector:");
        __atomic_store_n(&ret, reg("methodReturnType"), __ATOMIC_RELEASE);
    }
    if (!o) return 0;
    void *m = method(class_of(o), sel);
    const char *t = m ? types(m) : 0;
    if (!m && method(class_of(o), sig)) t = (const char *)send(send(o, sig, sel), ret, 0);
    while (t && *t && strchr("rnNoORVA", *t)) t++; // const, in, out, ...
    return t && (*t == '@' || *t == '#');
#else
    (void)o, (void)sel;
    return 0;
#endif
}
// The address of an object as a number, as a key of a Fledge map.
static inline int64_t fdg_objc_key(void *o) { return (int64_t)(intptr_t)o; }

// Messages whose result is a struct: the C compiler knows how the platform returns it (registers, or memory the
// caller gives). The fields go to `out`, an array that Fledge made. The arguments are integers or pointers;
// unused ones are ignored by the method.
#if FDG_OBJC
typedef struct { double v[2]; } fdg_objc_d2;
typedef struct { double v[4]; } fdg_objc_d4;
typedef struct { uint64_t v[2]; } fdg_objc_u2;
typedef struct { uint64_t v[3]; } fdg_objc_u3;
typedef struct { uint64_t v[4]; } fdg_objc_u4;
typedef struct { uint64_t v[6]; } fdg_objc_u6;
static void *fdg_objc_send(void) {
    fdg_objc_ready();
    return fledge_objc_send;
}
#if defined(__x86_64__)
// x86-64 returns structs of more than 16 bytes through objc_msgSend_stret
static void *fdg_objc_send_big(void) {
    fdg_objc_ready();
    return fledge_objc_send_stret;
}
#else
#define fdg_objc_send_big fdg_objc_send
#endif
#define FDG_OBJC_RET(T, SEND)                                                                  \
    T r = ((T(*)(void *, void *, uint64_t, uint64_t))SEND())(o, s, a, b);                      \
    memcpy(out, r.v, sizeof r.v);
static inline void fdg_objc_ret_d2(double *out, void *o, void *s, uint64_t a, uint64_t b) { FDG_OBJC_RET(fdg_objc_d2, fdg_objc_send) }
static inline void fdg_objc_ret_d4(double *out, void *o, void *s, uint64_t a, uint64_t b) { FDG_OBJC_RET(fdg_objc_d4, fdg_objc_send_big) }
static inline void fdg_objc_ret_u2(uint64_t *out, void *o, void *s, uint64_t a, uint64_t b) { FDG_OBJC_RET(fdg_objc_u2, fdg_objc_send) }
static inline void fdg_objc_ret_u3(uint64_t *out, void *o, void *s, uint64_t a, uint64_t b) { FDG_OBJC_RET(fdg_objc_u3, fdg_objc_send_big) }
static inline void fdg_objc_ret_u4(uint64_t *out, void *o, void *s, uint64_t a, uint64_t b) { FDG_OBJC_RET(fdg_objc_u4, fdg_objc_send_big) }
static inline void fdg_objc_ret_u6(uint64_t *out, void *o, void *s, uint64_t a, uint64_t b) { FDG_OBJC_RET(fdg_objc_u6, fdg_objc_send_big) }
#else
static inline void fdg_objc_ret_d2(double *out, void *o, void *s, uint64_t a, uint64_t b) { (void)out, (void)o, (void)s, (void)a, (void)b; }
static inline void fdg_objc_ret_d4(double *out, void *o, void *s, uint64_t a, uint64_t b) { (void)out, (void)o, (void)s, (void)a, (void)b; }
static inline void fdg_objc_ret_u2(uint64_t *out, void *o, void *s, uint64_t a, uint64_t b) { (void)out, (void)o, (void)s, (void)a, (void)b; }
static inline void fdg_objc_ret_u3(uint64_t *out, void *o, void *s, uint64_t a, uint64_t b) { (void)out, (void)o, (void)s, (void)a, (void)b; }
static inline void fdg_objc_ret_u4(uint64_t *out, void *o, void *s, uint64_t a, uint64_t b) { (void)out, (void)o, (void)s, (void)a, (void)b; }
static inline void fdg_objc_ret_u6(uint64_t *out, void *o, void *s, uint64_t a, uint64_t b) { (void)out, (void)o, (void)s, (void)a, (void)b; }
#endif

#if defined(__x86_64__) && defined(__GNUC__) && !defined(__AVX512DQ__)
#include <emmintrin.h>
static inline int64_t tn_f2i(double x) { int64_t r = _mm_cvttsd_si64(_mm_set_sd(x)); return __builtin_expect(r != INT64_MIN, 1) ? r : x != x ? 0 : x > 0 ? INT64_MAX : INT64_MIN; }
#else
static inline int64_t tn_f2i(double x) { double c = x > -9223372036854775808.0 ? x : -9223372036854775808.0; return x != x ? 0 : c >= 9223372036854775808.0 ? INT64_MAX : (int64_t)c; }
#endif
static inline int32_t tn_f2i32(double x) { double c = x > -2147483648.0 ? x : -2147483648.0; c = c < 2147483647.0 ? c : 2147483647.0; return x == x ? (int32_t)c : 0; }
static inline uint64_t tn_f2u(double x) { if (!(x > 0)) return 0; if (x >= 18446744073709551616.0) return UINT64_MAX; return (uint64_t)x; }
#if defined(__clang__) && __clang_major__ >= 14
typedef unsigned _BitInt(8) tn_u8;
typedef signed _BitInt(8) tn_i8;
#else
typedef uint8_t tn_u8;
typedef int8_t tn_i8;
#endif
typedef struct S_1_Tell S_1_Tell;
typedef struct S_1__Size S_1__Size;
typedef struct S_2_Motor S_2_Motor;
typedef struct S_2_Pad S_2_Pad;
typedef struct S_2_Haptics S_2_Haptics;
typedef struct S_4_Host S_4_Host;
typedef struct S_4_Mac S_4_Mac;
typedef struct S_5_Host S_5_Host;
typedef struct S_5_Phone S_5_Phone;
typedef struct S_8_Pair S_8_Pair;
typedef struct S_8_Rect S_8_Rect;
typedef struct { int32_t tag; } tn_enum;
struct S_1__Size { double f0; double f1; };
_Static_assert((sizeof(struct S_1__Size) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_1__Size, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1__Size, f1) == 8, "layout");
_Static_assert(sizeof(struct S_1__Size) == 16, "layout");
static inline S_1__Size *B_S_1__Size(S_1__Size v) { S_1__Size *p = tn_alloc(sizeof(S_1__Size)); *p = v; return p; }
static inline S_1__Size *BI_S_1__Size(S_1__Size v, tn_side *s) { S_1__Size *p = tn_alloc_in(s, sizeof(S_1__Size)); *p = v; return p; }
struct S_8_Pair { double f0; double f1; };
_Static_assert((sizeof(struct S_8_Pair) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_8_Pair, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_8_Pair, f1) == 8, "layout");
_Static_assert(sizeof(struct S_8_Pair) == 16, "layout");
static inline S_8_Pair *B_S_8_Pair(S_8_Pair v) { S_8_Pair *p = tn_alloc(sizeof(S_8_Pair)); *p = v; return p; }
static inline S_8_Pair *BI_S_8_Pair(S_8_Pair v, tn_side *s) { S_8_Pair *p = tn_alloc_in(s, sizeof(S_8_Pair)); *p = v; return p; }
struct S_8_Rect { double f0; double f1; double f2; double f3; };
_Static_assert((sizeof(struct S_8_Rect) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_8_Rect, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_8_Rect, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_8_Rect, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_8_Rect, f3) == 24, "layout");
_Static_assert(sizeof(struct S_8_Rect) == 32, "layout");
static inline S_8_Rect *B_S_8_Rect(S_8_Rect v) { S_8_Rect *p = tn_alloc(sizeof(S_8_Rect)); *p = v; return p; }
static inline S_8_Rect *BI_S_8_Rect(S_8_Rect v, tn_side *s) { S_8_Rect *p = tn_alloc_in(s, sizeof(S_8_Rect)); *p = v; return p; }
struct S_1_Tell { void * f0; void * f1; void * f2; };
_Static_assert((sizeof(struct S_1_Tell) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Tell, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Tell, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_1_Tell, f2) == 16, "layout");
struct S_2_Motor { void * f0; void * f1; float f3; uint8_t f2; };
_Static_assert((sizeof(struct S_2_Motor) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Motor, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Motor, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Motor, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Motor, f2) == 20, "layout");
struct S_2_Pad { void * f0; S_2_Motor * f1; S_2_Motor * f2; };
_Static_assert((sizeof(struct S_2_Pad) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Pad, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Pad, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Pad, f2) == 16, "layout");
struct S_2_Haptics { tn_arr * f0; void * f1; void * f3; double f4; uint8_t f2; };
_Static_assert((sizeof(struct S_2_Haptics) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Haptics, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Haptics, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Haptics, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Haptics, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_2_Haptics, f2) == 32, "layout");
struct S_4_Host { void * f0; void * f1; void * f2; void * f3; void * f4; void * f5; void * f6; void * f7; void * f8; void * f9; void * f10; void * f11; void * f12; };
_Static_assert((sizeof(struct S_4_Host) + 7) / 8 == 13, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Host, f12) == 96, "layout");
struct S_4_Mac { S_4_Host * f0; tn_arr * f1; void * f3; void * f4; void * f5; void * f6; void * f7; void * f8; int32_t f2; uint8_t f9; uint8_t f10; };
_Static_assert((sizeof(struct S_4_Mac) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Mac, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Mac, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Mac, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Mac, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Mac, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Mac, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Mac, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Mac, f8) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Mac, f2) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Mac, f9) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_4_Mac, f10) == 69, "layout");
struct S_5_Host { void * f0; void * f1; void * f2; void * f3; void * f4; void * f5; void * f6; void * f7; void * f8; void * f9; void * f10; void * f11; };
_Static_assert((sizeof(struct S_5_Host) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Host, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Host, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Host, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Host, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Host, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Host, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Host, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Host, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Host, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Host, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Host, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Host, f11) == 88, "layout");
struct S_5_Phone { S_5_Host * f0; double f1; void * f3; void * f4; void * f5; void * f6; void * f7; int32_t f2; };
_Static_assert((sizeof(struct S_5_Phone) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Phone, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Phone, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Phone, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Phone, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Phone, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Phone, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Phone, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_5_Phone, f2) == 56, "layout");
static const struct { int32_t len; char d[7]; } names0 = { 6, { 111,107,32,101,114,114,0 } };
typedef struct { int32_t tag; void * f0; } V0_0;
_Static_assert((sizeof(V0_0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V0_0, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V0_1;
_Static_assert((sizeof(V0_1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V0_1, f0) == 8, "layout");
static const tn_enum tags[] = { {0}, {1} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
#define x_fdg_objc_block_p_p fdg_objc_block
extern void * x_nemi_apple_constant(const char *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_constant");
extern int32_t x_nemi_apple_ask(const char *, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_ask");
extern _Bool x_nemi_apple_is_desktop(void) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_desktop");
extern void x_nemi_apple_keep_place(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_keep_place");
extern void x_nemi_apple_super(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_super");
extern _Bool x_nemi_apple_super_yes(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_super_yes");
extern void x_nemi_apple_super_pair(void *, void *, void *, double, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_super_pair");
extern void x_nemi_apple_super_bool(void *, void *, void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_super_bool");
extern void x_nemi_apple_attach(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_attach");
extern void * x_nemi_apple_attached(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_attached");
extern void x_nemi_apple_copy(void *, void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_copy");
extern _Bool x_nemi_apple_null(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_null");
extern void * x_nemi_apple_nothing(void) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_nothing");
extern void * x_NSSearchPathForDirectoriesInDomains(int64_t, int64_t, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "NSSearchPathForDirectoriesInDomains");
extern void x_nemi_apple_rate(void *, float, float, float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_rate");
extern int32_t x_nemi_apple_main(int32_t, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_main");
extern void * x_object_getClass(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "object_getClass");
extern void x_nemi_apple_answer(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_answer");
extern void x_nemi_apple_set_http(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_http");
extern _Bool x_nemi_apple_http_redirects(int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_http_redirects");
extern _Bool x_nemi_apple_http_accepts(int64_t, int32_t, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_http_accepts");
extern void x_nemi_apple_http_header(int64_t, const char *, int64_t, const char *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_http_header");
extern _Bool x_nemi_apple_http_body(int64_t, void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_http_body");
extern void x_nemi_apple_http_ended(int64_t, int64_t, const char *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_http_ended");
extern void x_nemi_apple_set_plugins(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_plugins");
extern void x_nemi_apple_plugin_answered(int64_t, _Bool, const char *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_plugin_answered");
extern void * x_nemi_apple_plugin_call(void *, void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_plugin_call");
extern void * x_nemi_apple_claim(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_claim");
extern void x_nemi_apple_transform(void *, void *, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_transform");
extern void x_nemi_apple_projection(void *, int64_t, double, double, double, double, void *, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_projection");
extern void x_nemi_apple_picture_place(void *, int64_t, double, double, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_picture_place");
extern void x_nemi_apple_point(void *, void *, void *, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_point");
extern void * x_nemi_apple_anchor(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_anchor");
extern int32_t x_nemi_apple_outline(void *, void *, int32_t, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_outline");
extern _Bool x_nemi_apple_lock(void *, _Bool, int64_t, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_lock");
extern void x_nemi_apple_unlock(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_unlock");
extern void * x_nemi_apple_pixels(void *, _Bool, int32_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_pixels");
extern int64_t x_nemi_apple_count(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_count");
extern void * x_nemi_apple_at(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_at");
extern void * x_nemi_apple_list(void) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_list");
extern void x_nemi_apple_add(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_add");
extern void * x_nemi_apple_value_of(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_value_of");
extern void * x_nemi_apple_dictionary_of(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_dictionary_of");
extern int64_t x_nemi_apple_utf8(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_utf8");
extern int64_t x_nemi_apple_length(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_length");
extern int32_t x_nemi_apple_unit(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_unit");
extern void * x_nemi_apple_joined(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_joined");
extern _Bool x_nemi_apple_path_exists(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_path_exists");
extern void * x_nemi_apple_data(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_data");
extern void * x_nemi_apple_url(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_url");
extern _Bool x_nemi_apple_is_file(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_file");
extern void * x_nemi_apple_application(void) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_application");
extern _Bool x_nemi_apple_set_policy(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_policy");
extern void x_nemi_apple_set_menu(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_menu");
extern void x_nemi_apple_set_submenu(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_submenu");
extern void * x_nemi_apple_new_menu_item(void *, void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_menu_item");
extern void x_nemi_apple_add_item(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_add_item");
extern void x_nemi_apple_set_delegate(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_delegate");
extern void x_nemi_apple_activate(void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_activate");
extern _Bool x_nemi_apple_is_active(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_active");
extern void x_nemi_apple_register_defaults(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_register_defaults");
extern _Bool x_nemi_apple_open_url(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_open_url");
extern void * x_nemi_apple_begin_activity(void *, int64_t, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_begin_activity");
extern void x_nemi_apple_end_activity(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_end_activity");
extern void * x_nemi_apple_timer(double, void *, void *, void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_timer");
extern void x_nemi_apple_add_timer(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_add_timer");
extern void * x_nemi_apple_new_window(void *, double, double, double, double, int64_t, int64_t, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_window");
extern void * x_nemi_apple_new_view(void *, double, double, double, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_view");
extern void * x_nemi_apple_new_area(void *, double, double, double, double, int64_t, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_area");
extern void x_nemi_apple_add_area(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_add_area");
extern void x_nemi_apple_first_front(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_first_front");
extern void x_nemi_apple_center(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_center");
extern void x_nemi_apple_hide(void) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_hide");
extern void x_nemi_apple_unhide(void) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_unhide");
extern void x_nemi_apple_set_least_size(void *, double, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_least_size");
extern void x_nemi_apple_set_aspect(void *, double, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_aspect");
extern void x_nemi_apple_set_behavior(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_behavior");
extern void x_nemi_apple_set_title(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_title");
extern void x_nemi_apple_set_released(void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_released");
extern void x_nemi_apple_set_moves(void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_moves");
extern void x_nemi_apple_set_background(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_background");
extern void * x_nemi_apple_color(double, double, double, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_color");
extern void x_nemi_apple_set_view(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_view");
extern void * x_nemi_apple_content_view(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_content_view");
struct tn_c10 { double f0; double f1; double f2; double f3; };
extern struct tn_c10 x_nemi_apple_frame(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_frame");
extern struct tn_c10 x_nemi_apple_visible_frame(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_visible_frame");
extern struct tn_c10 x_nemi_apple_bounds(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_bounds");
extern void x_nemi_apple_set_origin(void *, double, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_origin");
extern void x_nemi_apple_set_frame(void *, double, double, double, double, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_frame");
extern void x_nemi_apple_order_back(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_order_back");
extern void x_nemi_apple_order_front(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_order_front");
extern _Bool x_nemi_apple_make_first(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_make_first");
extern void x_nemi_apple_toggle_fullscreen(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_toggle_fullscreen");
extern int64_t x_nemi_apple_style(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_style");
extern _Bool x_nemi_apple_is_miniaturized(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_miniaturized");
extern _Bool x_nemi_apple_is_visible(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_visible");
extern void * x_nemi_apple_window_of(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_window_of");
extern void * x_nemi_apple_screen_of(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_screen_of");
extern double x_nemi_apple_scale_of(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_scale_of");
extern void * x_nemi_apple_layer_of(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_layer_of");
extern void x_nemi_apple_set_layer_scale(void *, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_layer_scale");
extern void x_nemi_apple_set_wants_layer(void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_wants_layer");
extern void x_nemi_apple_set_redraw(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_redraw");
extern void x_nemi_apple_set_sync(void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_sync");
extern struct tn_c10 x_nemi_apple_safe_insets(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_safe_insets");
extern void x_nemi_apple_add_cursor_area(void *, double, double, double, double, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_add_cursor_area");
extern void x_nemi_apple_renew_cursors(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_renew_cursors");
struct tn_c9 { double f0; double f1; };
extern struct tn_c9 x_nemi_apple_place_of(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_place_of");
extern struct tn_c9 x_nemi_apple_place_in(void *, double, double, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_place_in");
extern int64_t x_nemi_apple_flags(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_flags");
extern double x_nemi_apple_delta_x(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_delta_x");
extern double x_nemi_apple_delta_y(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_delta_y");
extern double x_nemi_apple_scroll_x(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_scroll_x");
extern double x_nemi_apple_scroll_y(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_scroll_y");
extern _Bool x_nemi_apple_is_precise(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_precise");
extern double x_nemi_apple_magnification(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_magnification");
extern int32_t x_nemi_apple_key_code(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_key_code");
extern _Bool x_nemi_apple_is_repeat(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_repeat");
extern void * x_nemi_apple_characters(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_characters");
extern void * x_nemi_apple_new_bitmap(void *, void *, int64_t, int64_t, int64_t, int64_t, _Bool, _Bool, void *, int64_t, int64_t, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_bitmap");
extern void * x_nemi_apple_bitmap_data(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_bitmap_data");
extern void * x_nemi_apple_new_image(void *, double, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_image");
extern void x_nemi_apple_add_picture(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_add_picture");
extern void * x_nemi_apple_new_cursor(void *, void *, double, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_cursor");
extern void * x_nemi_apple_text_of_kind(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_text_of_kind");
extern int64_t x_nemi_apple_clear(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_clear");
extern _Bool x_nemi_apple_set_text(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_text");
extern _Bool x_nemi_apple_set_data(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_data");
extern _Bool x_nemi_apple_is_speaking(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_speaking");
extern _Bool x_nemi_apple_stop_speaking(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_stop_speaking");
extern void * x_nemi_apple_utterance(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_utterance");
extern void * x_nemi_apple_voice(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_voice");
extern void x_nemi_apple_set_voice(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_voice");
extern void x_nemi_apple_speak(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_speak");
extern _Bool x_nemi_apple_voice_over(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_voice_over");
extern int64_t x_nemi_apple_allowed(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_allowed");
extern void x_nemi_apple_ask_for(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_ask_for");
extern _Bool x_nemi_apple_is_pressed(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_pressed");
extern float x_nemi_apple_value(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_value");
extern void * x_nemi_apple_name_of(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_name_of");
extern void * x_nemi_apple_new_phone_window(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_phone_window");
extern void * x_nemi_apple_new_recognizer(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_recognizer");
extern void x_nemi_apple_add_recognizer(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_add_recognizer");
extern void x_nemi_apple_set_scrolls(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_scrolls");
extern void x_nemi_apple_set_touches(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_touches");
extern void x_nemi_apple_set_many_touches(void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_many_touches");
extern void x_nemi_apple_set_content_scale(void *, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_content_scale");
extern double x_nemi_apple_native_scale(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_native_scale");
extern struct tn_c9 x_nemi_apple_place_of_touch(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_place_of_touch");
extern struct tn_c9 x_nemi_apple_moved_by(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_moved_by");
extern void x_nemi_apple_set_moved_by(void *, double, double, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_moved_by");
extern int64_t x_nemi_apple_touch_type(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_touch_type");
extern int64_t x_nemi_apple_buttons(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_buttons");
extern int64_t x_nemi_apple_hid_code(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_hid_code");
extern _Bool x_nemi_apple_is_first(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_first");
extern _Bool x_nemi_apple_become_first(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_become_first");
extern _Bool x_nemi_apple_resign_first(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_resign_first");
extern void x_nemi_apple_observe(void *, void *, void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_observe");
extern struct tn_c10 x_nemi_apple_rect_of(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_rect_of");
extern struct tn_c10 x_nemi_apple_rect_from(void *, double, double, double, double, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_rect_from");
extern void * x_nemi_apple_display_link(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_display_link");
extern void x_nemi_apple_add_link(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_add_link");
extern void x_nemi_apple_set_paused(void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_paused");
extern void x_nemi_apple_layout_now(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_layout_now");
extern void x_nemi_apple_set_scene(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_scene");
extern void x_nemi_apple_set_root(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_root");
extern void x_nemi_apple_show_window(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_show_window");
extern void x_nemi_apple_later(void *, void *, void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_later");
extern _Bool x_nemi_apple_answers(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_answers");
extern void * x_nemi_apple_number_of(_Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_number_of");
extern void x_nemi_apple_put(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_put");
extern _Bool x_nemi_apple_open_in_place(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_open_in_place");
extern _Bool x_nemi_apple_give_url(void *, void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_give_url");
extern _Bool x_nemi_apple_give_activity(void *, void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_give_activity");
extern void x_nemi_apple_open_outside(void *, void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_open_outside");
extern void x_nemi_apple_paste(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_paste");
extern void x_nemi_apple_paste_data(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_paste_data");
extern _Bool x_nemi_apple_contains(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_contains");
extern void x_nemi_apple_set_only(void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_only");
extern void x_nemi_apple_set_shutdown(void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_shutdown");
extern _Bool x_nemi_apple_start_engine(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_start_engine");
extern void * x_nemi_apple_new_engine(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_engine");
extern void * x_nemi_apple_engine_for(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_engine_for");
extern void * x_nemi_apple_new_parameter(void *, void *, float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_parameter");
extern void * x_nemi_apple_new_change(void *, void *, float, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_change");
extern void * x_nemi_apple_new_event(void *, void *, void *, double, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_event");
extern void * x_nemi_apple_new_pattern(void *, void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_pattern");
extern void * x_nemi_apple_looped_player(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_looped_player");
extern void * x_nemi_apple_player_of(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_player_of");
extern void x_nemi_apple_set_loop(void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_loop");
extern _Bool x_nemi_apple_play(void *, double, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_play");
extern _Bool x_nemi_apple_stop_player(void *, double, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_stop_player");
extern _Bool x_nemi_apple_change(void *, void *, double, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_change");
extern _Bool x_nemi_apple_has_haptics(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_has_haptics");
extern void x_nemi_apple_end_engine(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_end_engine");
extern void * x_nemi_apple_request(void *, int64_t, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_request");
extern void x_nemi_apple_set_method(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_method");
extern void x_nemi_apple_set_header(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_header");
extern void x_nemi_apple_set_body(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_body");
extern void x_nemi_apple_set_cookies(void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_cookies");
extern void x_nemi_apple_set_credentials(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_credentials");
extern void x_nemi_apple_set_cache(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_cache");
extern void x_nemi_apple_set_most_time(void *, double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_most_time");
extern void * x_nemi_apple_session(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_session");
extern void * x_nemi_apple_data_task(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_data_task");
extern void x_nemi_apple_set_note(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_note");
extern void * x_nemi_apple_note(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_note");
extern int64_t x_nemi_apple_as_number(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_as_number");
extern int64_t x_nemi_apple_expected(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_expected");
extern int64_t x_nemi_apple_status(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_status");
extern void * x_nemi_apple_header(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_header");
extern void * x_nemi_apple_bytes(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_bytes");
extern int64_t x_nemi_apple_error_code(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_error_code");
extern void x_nemi_apple_cancel(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_cancel");
extern void * x_nemi_apple_info(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_info");
extern _Bool x_nemi_apple_conforms(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_conforms");
extern void * x_nemi_apple_new_object(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_object");
extern void * x_nemi_apple_of_json(void *, int64_t, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_of_json");
extern void * x_nemi_apple_json(void *, int64_t, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_json");
extern void * x_nemi_apple_long_of(int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_long_of");
extern _Bool x_nemi_apple_is_key(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_key");
extern void * x_nemi_apple_new_text(void *, void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_new_text");
extern _Bool x_nemi_apple_is_supported(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_supported");
extern _Bool x_nemi_apple_can_see(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_can_see");
extern void x_nemi_apple_set_seen(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_seen");
extern void x_nemi_apple_set_planes(void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_planes");
extern void x_nemi_apple_set_light(void *, _Bool) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_set_light");
extern void x_nemi_apple_run_session(void *, void *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_run_session");
extern void x_nemi_apple_add_anchor(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_add_anchor");
extern void x_nemi_apple_remove_anchor(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_remove_anchor");
extern double x_nemi_apple_taken_at(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_taken_at");
extern int64_t x_nemi_apple_tracking(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_tracking");
extern double x_nemi_apple_brightness(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_brightness");
extern double x_nemi_apple_warmth(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_warmth");
extern void * x_nemi_apple_picture(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_picture");
extern void * x_nemi_apple_depth_map(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_depth_map");
extern void * x_nemi_apple_sureness(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_sureness");
extern int64_t x_nemi_apple_alignment(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_alignment");
extern int64_t x_nemi_apple_class_of_plane(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_class_of_plane");
extern float x_nemi_apple_wide(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_wide");
extern float x_nemi_apple_high(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_high");
extern _Bool x_nemi_apple_is_tracked(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_is_tracked");
extern int64_t x_nemi_apple_orientation(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_orientation");
extern void x_nemi_apple_remove(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nemi_apple_remove");
extern void * x_objc_getClass(const char *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_getClass");
extern void * x_objc_getProtocol(const char *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_getProtocol");
#define x_fdg_objc_take fdg_objc_take
#define x_fdg_objc_own fdg_objc_own
#define x_fdg_objc_nil fdg_objc_nil
#define x_fdg_objc_is_nil fdg_objc_is_nil
#define x_fdg_objc_raw fdg_objc_raw
#define x_fdg_objc_key fdg_objc_key
extern void * x_objc_retain(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_retain");
extern void x_objc_release(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_release");
extern void * x_objc_autorelease(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_autorelease");
#define x_fdg_objc_retain_count fdg_objc_retain_count
#define x_fdg_objc_pool fdg_objc_pool
#define x_fdg_objc_drain fdg_objc_drain
#define x_fdg_objc_ret_d2 fdg_objc_ret_d2
#define x_fdg_objc_ret_d4 fdg_objc_ret_d4
#define x_fdg_objc_ret_u2 fdg_objc_ret_u2
#define x_fdg_objc_ret_u3 fdg_objc_ret_u3
#define x_fdg_objc_ret_u4 fdg_objc_ret_u4
#define x_fdg_objc_ret_u6 fdg_objc_ret_u6
#define x_fdg_objc_f64_at fdg_objc_f64_at
#define x_fdg_objc_f32_at fdg_objc_f32_at
#define x_fdg_objc_out fdg_objc_out
#define x_fdg_objc_word fdg_objc_word
#define x_fdg_objc_word_f64 fdg_objc_word_f64
#define x_fdg_objc_word_f32 fdg_objc_word_f32
#define x_fdg_objc_sel fdg_objc_sel
#define x_fdg_objc_sel_lit fdg_objc_sel_lit
extern void tn_x_objc_msgSend(void) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_msgSend");
#ifdef __wasm__
extern void * x_objc_msgSend_p_p_p(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_msgSend");
#else
#define x_objc_msgSend_p_p_p ((void * (*)(void *, void *))(void *)tn_x_objc_msgSend)
#endif
#ifdef __wasm__
extern void * x_objc_msgSend_p_p_p_p(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_msgSend");
#else
#define x_objc_msgSend_p_p_p_p ((void * (*)(void *, void *, void *))(void *)tn_x_objc_msgSend)
#endif
#ifdef __wasm__
extern void * x_objc_msgSend_p_p_s_p(void *, void *, const char *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_msgSend");
#else
#define x_objc_msgSend_p_p_s_p ((void * (*)(void *, void *, const char *))(void *)tn_x_objc_msgSend)
#endif
#ifdef __wasm__
extern const char * x_objc_msgSend_p_p_s(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_msgSend");
#else
#define x_objc_msgSend_p_p_s ((const char * (*)(void *, void *))(void *)tn_x_objc_msgSend)
#endif
#ifdef __wasm__
extern _Bool x_objc_msgSend_p_p_p_b(void *, void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_msgSend");
#else
#define x_objc_msgSend_p_p_p_b ((_Bool (*)(void *, void *, void *))(void *)tn_x_objc_msgSend)
#endif
#define x_fdg_objc_family fdg_objc_family
#define x_fdg_objc_gives fdg_objc_gives
extern void * x_objc_allocateClassPair(void *, const char *, int64_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_allocateClassPair");
extern void x_objc_registerClassPair(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "objc_registerClassPair");
extern _Bool x_class_addMethod(void *, void *, void *, const char *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "class_addMethod");
extern _Bool x_class_addProtocol(void *, void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "class_addProtocol");
extern void * x_imp_implementationWithBlock(void *) __asm__(TN_S1(__USER_LABEL_PREFIX__) "imp_implementationWithBlock");
#define x_fdg_objc_is_null fdg_objc_is_null
static void f_mac_run(int32_t v0, void * v1, void * v2, void * v3, void * v4, void * v5, void * v6, void * v7, void * v8, void * v9, void * v10, void * v11, void * v12, void * v13);
static void f_mac_title(void * v0, tn_str * v1);
static void f_mac_fill(void * v0, uint8_t v1);
static inline uint8_t f_mac_cursor(void * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static inline uint8_t f_mac_lock(uint8_t v0);
static inline int32_t f_phone_run(int32_t v0, void * v1, double v2, void * v3, void * v4, void * v5, void * v6, void * v7, void * v8, void * v9, void * v10, void * v11, void * v12, void * v13, void * v14);
static void f_phone_keyboard(void * v0, uint8_t v1);
static tn_str * f_clipboard_nemi_apple_fdg(void);
static void f_copy_text_nemi_apple_fdg(tn_str * v0);
static inline uint8_t f_copy_png_nemi_apple_fdg(void * v0, int64_t v1);
static inline uint8_t f_open_link_nemi_apple_fdg(tn_str * v0);
static tn_str * f_content_nemi_apple_fdg(void);
static tn_str * f_folder_nemi_apple_fdg(int64_t v0);
static inline int32_t f_allowed_nemi_apple_fdg(uint8_t v0);
static void f_ask_nemi_apple_fdg(uint8_t v0);
static void * f_new_speaker_nemi_apple_fdg(void);
static inline uint8_t f_say_nemi_apple_fdg(void * v0, tn_str * v1, tn_str * v2, uint8_t v3);
static void f_hush_nemi_apple_fdg(void * v0);
static inline uint8_t f_reads_screen_nemi_apple_fdg(void);
static void f_read_pads_nemi_apple_fdg(tn_arr * v0, tn_arr * v1);
static tn_str * f_vendor_nemi_apple_fdg(int32_t v0);
static void * f_open_haptics(void);
static void * f_http_start(void * v0);
static void * f_http_common(void * v0);
static void * f_http_send(void * v0, void * v1, int64_t v2, tn_str * v3, tn_str * v4, tn_arr * v5, void * v6, int64_t v7, double v8, uint8_t v9);
static void f_http_cancel(void * v0);
static void f_http_release(void * v0);
static void * f_plugin_start(void * v0);
static inline uint8_t f_plugin_available(tn_str * v0);
static void f_plugin_call_nemi_apple_fdg(void * v0, tn_str * v1, tn_str * v2, void * v3, int64_t v4, int64_t v5);
static void f_plugin_event(void * v0, void * v1, void * v2, void * v3);
static void * f_plugin_presenter(void);
static inline uint8_t f_ar_supported(void);
static void * f_ar_start(uint8_t v0, uint8_t v1, uint8_t v2, uint8_t v3);
static void f_ar_stop(void * v0);
static inline double f_ar_poll(void * v0, tn_arr * v1, double v2, int32_t v3, int32_t v4, tn_arr * v5, void * v6, void * v7, void * v8, void * v9);
static inline int64_t f_ar_add(void * v0, tn_arr * v1, tn_arr * v2);
static void f_ar_remove(void * v0, int64_t v1);
static void f_ar_picture(void * v0, int32_t v1, int32_t v2, tn_arr * v3, void * v4);
static void f_ar_depth(void * v0, int32_t v1, int32_t v2, tn_arr * v3, void * v4, void * v5);
static void * f__of(void);
static inline uint8_t f_supported(void);
static void * f__frame(void);
static void * f__planes(void);
static void * f__numbers(void);
static void * f__anchors(void);
static void f__table(void * v0, void * v1);
static void * f_start_ar(uint8_t v0, uint8_t v1, uint8_t v2, uint8_t v3);
static void f_stop(void * v0);
static inline int64_t f__orientation(void);
static inline S_1__Size f__size(int32_t v0, int32_t v1);
static inline int32_t f__quarters(int64_t v0);
static inline double f_poll(void * v0, tn_arr * v1, double v2, int32_t v3, int32_t v4, tn_arr * v5, void * v6, S_1_Tell * v7);
static inline int64_t f__number_ar(void * v0, void * v1, tn_arr * v2);
static void f__plane(void * v0, int64_t v1, tn_arr * v2, S_1_Tell * v3);
static inline int64_t f_add_ar(void * v0, tn_arr * v1, tn_arr * v2);
static void f_remove_ar(void * v0, int64_t v1);
static void f_picture_ar(void * v0, int32_t v1, int32_t v2, tn_arr * v3, void * v4);
static void f__way(void * v0, int32_t v1, int32_t v2, tn_arr * v3);
static void f_depth(void * v0, int32_t v1, int32_t v2, tn_arr * v3, void * v4, void * v5);
static inline uint8_t f__show_ar(void * v0, int64_t v1, void * v2);
static void * f__none(void);
static S_2_Motor * f__no_motor(void);
static S_2_Pad * f__no_pad(void);
static void * f__event(float v0, float v1, double v2, double v3);
static void * f__pattern(void * v0);
static S_2_Motor * f__motor(void * v0, tn_str * v1);
static S_2_Pad * f__open(void * v0);
static inline uint8_t f__ready(S_2_Haptics * v0, int32_t v1);
static void f__set(S_2_Motor * v0, float v1);
static void f__motors(S_2_Haptics * v0, int32_t v1, float v2, float v3);
static inline uint8_t f__phone(S_2_Haptics * v0);
static void f__add(S_2_Haptics * v0, float v1, float v2, float v3);
static void f__play(S_2_Haptics * v0);
static void * f_open(void);
static inline int32_t f__do(S_2_Haptics * v0, int32_t v1, int32_t v2, float v3, float v4, float v5);
static inline int64_t f__call(void * v0);
static void f__redirect(void * v0, void * v1, void * v2, void * v3, void * v4, void * v5);
static void f__response(void * v0, void * v1, void * v2, void * v3, void * v4);
static void f__data_http(void * v0, void * v1, void * v2, void * v3);
static void f__ended(void * v0, void * v1, void * v2, void * v3);
static void * f__block_redirect(void * v0);
static void * f__block_response(void * v0);
static void * f__block_four(void * v0);
static void * f_start_http(void * v0);
static void * f_common(void * v0);
static void * f_send_http(void * v0, void * v1, int64_t v2, tn_str * v3, tn_str * v4, tn_arr * v5, void * v6, int64_t v7, double v8, uint8_t v9);
static void f_cancel_http(void * v0);
static void f_release_http(void * v0);
static inline uint8_t f__truth(S_4_Mac * v0, int32_t v1);
static void f__measure(S_4_Mac * v0, void * v1);
static inline S_8_Pair f__point(void * v0, void * v1);
static void f__mouse(S_4_Mac * v0, void * v1, void * v2, int32_t v3, int32_t v4);
static void f__wheel(S_4_Mac * v0, void * v1, void * v2);
static void f__pinch(S_4_Mac * v0, void * v1, void * v2);
static void f__key(S_4_Mac * v0, void * v1, int32_t v2);
static void f__modifier(S_4_Mac * v0, void * v1);
static void * f__cursor_name(void);
static void f__cursors(S_4_Mac * v0, void * v1);
static void f__resize(S_4_Mac * v0, void * v1, double v2, double v3);
static void * f__with_size(void * v0);
static inline uint8_t f__yes_mac(void * v0);
static void f__on_mac(void * v0, tn_str * v1, void * v2);
static inline S_8_Pair f__beyond(double v0, double v1);
static void * f__hidden_class(void);
static void f__start(S_4_Mac * v0, void * v1);
static void f__show_mac(S_4_Mac * v0);
static void f__begin(S_4_Mac * v0, void * v1);
static void f__still(S_4_Mac * v0);
static void f__turn_mac(S_4_Mac * v0);
static void f__edges_mac(S_4_Mac * v0);
static void f__files(S_4_Mac * v0, void * v1);
static void f__finish(S_4_Mac * v0);
static inline uint8_t f__asked(S_4_Mac * v0);
static void f__closing(S_4_Mac * v0);
static void f__filled(S_4_Mac * v0, uint8_t v1);
static void f__leave(S_4_Mac * v0);
static void * f__menu(void);
static void f_run_mac(int32_t v0, S_4_Host * v1);
static void f_title(void * v0, tn_str * v1);
static void f_fill(void * v0, uint8_t v1);
static inline uint8_t f_cursor(void * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static inline uint8_t f_lock_mac(uint8_t v0);
static void * f__gives_long(void * v0);
static void * f__with_bool(void * v0);
static void * f__app(void);
static void * f__screen(void * v0);
static void * f__new_view_phone(S_5_Phone * v0);
static void f__edges_phone(S_5_Phone * v0, void * v1);
static void f__lay(S_5_Phone * v0, void * v1);
static void f__new_edges(S_5_Phone * v0, void * v1);
static void f__touches(S_5_Phone * v0, void * v1, void * v2, void * v3, int32_t v4);
static void f__hover(S_5_Phone * v0, void * v1, void * v2);
static void f__scroll(S_5_Phone * v0, void * v1, void * v2);
static void f__keyboard(S_5_Phone * v0, void * v1, void * v2);
static inline uint8_t f__resign(S_5_Phone * v0, void * v1);
static inline uint8_t f__is_text(void * v0);
static void f__presses(S_5_Phone * v0, void * v1, uint8_t v2);
static void f__seen(S_5_Phone * v0, void * v1, uint8_t v2);
static void f_keyboard(void * v0, uint8_t v1);
static void f__loaded(S_5_Phone * v0, void * v1);
static void f__turn_phone(S_5_Phone * v0);
static void f__connect(S_5_Phone * v0, void * v1, void * v2, void * v3);
static void f__links(void * v0);
static void f__open_links(void * v0);
static void f__nothing(void * v0);
static void f__activity(void * v0);
static void f__away(S_5_Phone * v0);
static void f__again(S_5_Phone * v0);
static void * f__layer_class(void * v0);
static inline uint8_t f__yes_phone(void * v0);
static inline int64_t f__no(void * v0);
static inline int64_t f__done(void * v0);
static inline int64_t f__zero(void * v0);
static void f__on_phone(void * v0, tn_str * v1, void * v2);
static void f__on2(void * v0, tn_str * v1, void * v2);
static void f__gives(void * v0, tn_str * v1, void * v2);
static void * f__four(void * v0);
static void * f__three_yes(void * v0);
static inline uint8_t f__launched(void * v0, void * v1, void * v2);
static inline int32_t f_run_phone(int32_t v0, void * v1, double v2, S_5_Host * v3);
static void f__keep(S_5_Phone * v0, void * v1);
static tn_str * f_json_plugins(void * v0);
static void * f__class_name(void * v0);
static void * f__class(void * v0);
static inline uint8_t f_available(tn_str * v0);
static void * f__number_plugins(void);
static void f__answer_plugins(void * v0, uint8_t v1, tn_str * v2);
static void f__ok(void * v0, void * v1);
static void f__fail(void * v0, void * v1);
static void * f__instance(void * v0, void * v1);
static void f__run(void * v0, void * v1);
static void * f_start_plugins(void * v0);
static void f_call(void * v0, tn_str * v1, tn_str * v2, void * v3, int64_t v4, int64_t v5);
static void f_event(void * v0, void * v1, void * v2, void * v3);
static void * f_presenter(void);
static void * f__board(void);
static tn_str * f_clipboard_small(void);
static void f_copy_text_small(tn_str * v0);
static inline uint8_t f_copy_png_small(void * v0, int64_t v1);
static inline uint8_t f_open_link_small(tn_str * v0);
static tn_str * f_content_small(void);
static tn_str * f_folder_small(int64_t v0);
static void * f__media(uint8_t v0);
static inline int32_t f_allowed_small(uint8_t v0);
static void * f__answer_small(void * v0);
static void f__answered(uint8_t v0);
static void f_ask_small(uint8_t v0);
static void * f_new_speaker_small(void);
static inline uint8_t f_say_small(void * v0, tn_str * v1, tn_str * v2, uint8_t v3);
static void f_hush_small(void * v0);
static inline uint8_t f_reads_screen_small(void);
static void * f_pads(void);
static void * f_pad(void * v0, int32_t v1);
static tn_str * f_vendor_small(int32_t v0);
static void f__stick(void * v0, tn_str * v1, tn_arr * v2, int32_t v3);
static void f_read_pads_small(tn_arr * v0, tn_arr * v1);
static void * f__constant(tn_str * v0);
static void * f_constant(tn_str * v0);
static inline int32_t f_ask_api(tn_str * v0, int32_t v1);
static inline uint8_t f_is_desktop(void);
static void f_keep_place(void * v0);
static void f_above(void * v0, void * v1, void * v2);
static inline uint8_t f_above_yes(void * v0, void * v1, void * v2);
static void f_above_pair(void * v0, void * v1, void * v2, double v3, double v4);
static void f_above_bool(void * v0, void * v1, void * v2, uint8_t v3);
static void f_attach(void * v0, void * v1, void * v2);
static void * f__attached(void * v0, void * v1);
static void * f_attached(void * v0, void * v1);
static void f_copy(void * v0, tn_arr * v1, int64_t v2);
static inline uint8_t f_null_api(void * v0);
static void * f_no_planes(void);
static void * f__folders(int64_t v0, int64_t v1, uint8_t v2);
static void * f_folders(int64_t v0);
static void f_frame_rate(void * v0, float v1, float v2, float v3);
static inline int32_t f_start_phone(int32_t v0, void * v1, void * v2);
static void * f__class_of(void * v0);
static void * f_class_of(void * v0);
static void f_answer(void * v0, int64_t v1);
static void f_set_http(void * v0);
static inline uint8_t f_http_redirects(int64_t v0);
static inline uint8_t f_http_accepts(int64_t v0, int32_t v1, int64_t v2);
static void f_http_header(int64_t v0, tn_str * v1, int64_t v2, tn_str * v3, int64_t v4);
static inline uint8_t f_http_body(int64_t v0, void * v1, int64_t v2);
static void f_http_ended(int64_t v0, int64_t v1, tn_str * v2, int64_t v3);
static void f_set_plugins(void * v0);
static void f_plugin_answered(int64_t v0, uint8_t v1, tn_str * v2, int64_t v3);
static void * f__plugin_call(void * v0, void * v1, void * v2, void * v3);
static void * f_plugin_call_api(void * v0, void * v1, void * v2, void * v3);
static void * f__claim(void * v0, void * v1);
static void * f_claim(void * v0, void * v1);
static tn_str * f_utf8_text(void * v0);
static void f_transform(void * v0, tn_arr * v1, int32_t v2);
static void f_projection(void * v0, int64_t v1, double v2, double v3, double v4, double v5, tn_arr * v6, int32_t v7);
static void f_picture_place(void * v0, int64_t v1, double v2, double v3, tn_arr * v4);
static void f_point(void * v0, void * v1, tn_arr * v2, int32_t v3);
static void * f__anchor(void * v0, tn_arr * v1);
static void * f_anchor(void * v0, tn_arr * v1);
static inline int32_t f_outline(void * v0, tn_arr * v1, int32_t v2, int32_t v3);
static inline uint8_t f_lock_api(void * v0, uint8_t v1, int64_t v2, tn_arr * v3);
static void f_unlock(void * v0);
static void * f_pixels(void * v0, uint8_t v1, int32_t v2);
static inline int64_t f_count(void * v0);
static void * f__at(void * v0, int64_t v1);
static void * f_at(void * v0, int64_t v1);
static void * f__list(void);
static void * f_list(void);
static void f_add_api(void * v0, void * v1);
static void * f__value_of(void * v0, void * v1);
static void * f_value_of(void * v0, void * v1);
static void * f__dictionary_of(void * v0, void * v1);
static void * f_dictionary_of(void * v0, void * v1);
static inline int64_t f_utf8(void * v0, int64_t v1);
static inline int64_t f_length(void * v0);
static inline int32_t f_unit(void * v0, int64_t v1);
static void * f__joined(void * v0, void * v1);
static void * f_joined(void * v0, void * v1);
static inline uint8_t f_path_exists(void * v0, void * v1);
static void * f__data_api(void * v0, int64_t v1);
static void * f_data(void * v0, int64_t v1);
static void * f__url(void * v0);
static void * f_url(void * v0);
static inline uint8_t f_is_file(void * v0);
static void * f__application(void);
static void * f_application(void);
static inline uint8_t f_set_policy(void * v0, int64_t v1);
static void f_set_menu(void * v0, void * v1);
static void f_set_submenu(void * v0, void * v1);
static void * f__new_menu_item(void * v0, void * v1, void * v2, void * v3);
static void * f_new_menu_item(void * v0, void * v1, void * v2, void * v3);
static void f_add_item(void * v0, void * v1);
static void f_set_delegate(void * v0, void * v1);
static void f_activate(void * v0, uint8_t v1);
static inline uint8_t f_is_active(void * v0);
static void f_register_defaults(void * v0, void * v1);
static inline uint8_t f_open_url(void * v0, void * v1);
static void * f__begin_activity(void * v0, int64_t v1, void * v2);
static void * f_begin_activity(void * v0, int64_t v1, void * v2);
static void f_end_activity(void * v0, void * v1);
static void * f__timer(double v0, void * v1, void * v2, void * v3, uint8_t v4);
static void * f_timer(double v0, void * v1, void * v2, void * v3, uint8_t v4);
static void f_add_timer(void * v0, void * v1, void * v2);
static void * f__new_window(void * v0, double v1, double v2, double v3, double v4, int64_t v5, int64_t v6, uint8_t v7);
static void * f_new_window(void * v0, double v1, double v2, double v3, double v4, int64_t v5, int64_t v6, uint8_t v7);
static void * f__new_view_api(void * v0, double v1, double v2, double v3, double v4);
static void * f_new_view(void * v0, double v1, double v2, double v3, double v4);
static void * f__new_area(void * v0, double v1, double v2, double v3, double v4, int64_t v5, void * v6, void * v7);
static void * f_new_area(void * v0, double v1, double v2, double v3, double v4, int64_t v5, void * v6, void * v7);
static void f_add_area(void * v0, void * v1);
static void f_first_front(void * v0);
static void f_center(void * v0);
static void f_hide(void);
static void f_unhide(void);
static void f_set_least_size(void * v0, double v1, double v2);
static void f_set_aspect(void * v0, double v1, double v2);
static void f_set_behavior(void * v0, int64_t v1);
static void f_set_title(void * v0, void * v1);
static void f_set_released(void * v0, uint8_t v1);
static void f_set_moves(void * v0, uint8_t v1);
static void f_set_background(void * v0, void * v1);
static void * f__color(double v0, double v1, double v2, double v3);
static void * f_color(double v0, double v1, double v2, double v3);
static void f_set_view(void * v0, void * v1);
static void * f__content_view(void * v0);
static void * f_content_view(void * v0);
static inline S_8_Rect f_frame(void * v0);
static inline S_8_Rect f_visible_frame(void * v0);
static inline S_8_Rect f_bounds(void * v0);
static void f_set_origin(void * v0, double v1, double v2);
static void f_set_frame(void * v0, double v1, double v2, double v3, double v4, uint8_t v5);
static void f_order_back(void * v0, void * v1);
static void f_order_front(void * v0, void * v1);
static inline uint8_t f_make_first(void * v0, void * v1);
static void f_toggle_fullscreen(void * v0, void * v1);
static inline int64_t f_style(void * v0);
static inline uint8_t f_is_miniaturized(void * v0);
static inline uint8_t f_is_visible(void * v0);
static void * f__window_of(void * v0);
static void * f_window_of(void * v0);
static void * f__screen_of(void * v0);
static void * f_screen_of(void * v0);
static inline double f_scale_of(void * v0);
static void * f__layer_of(void * v0);
static void * f_layer_of(void * v0);
static void f_set_layer_scale(void * v0, double v1);
static void f_set_wants_layer(void * v0, uint8_t v1);
static void f_set_redraw(void * v0, int64_t v1);
static void f_set_sync(void * v0, uint8_t v1);
static inline S_8_Rect f_safe_insets(void * v0);
static void f_add_cursor_area(void * v0, double v1, double v2, double v3, double v4, void * v5);
static void f_renew_cursors(void * v0, void * v1);
static inline S_8_Pair f_place_of(void * v0);
static inline S_8_Pair f_place_in(void * v0, double v1, double v2, void * v3);
static inline int64_t f_flags(void * v0);
static inline double f_delta_x(void * v0);
static inline double f_delta_y(void * v0);
static inline double f_scroll_x(void * v0);
static inline double f_scroll_y(void * v0);
static inline uint8_t f_is_precise(void * v0);
static inline double f_magnification(void * v0);
static inline int32_t f_key_code(void * v0);
static inline uint8_t f_is_repeat(void * v0);
static void * f__characters(void * v0);
static void * f_characters(void * v0);
static void * f__new_bitmap(void * v0, void * v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5, uint8_t v6, uint8_t v7, void * v8, int64_t v9, int64_t v10, int64_t v11);
static void * f_new_bitmap(void * v0, void * v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5, uint8_t v6, uint8_t v7, void * v8, int64_t v9, int64_t v10, int64_t v11);
static void * f_bitmap_data(void * v0);
static void * f__new_image(void * v0, double v1, double v2);
static void * f_new_image(void * v0, double v1, double v2);
static void f_add_picture(void * v0, void * v1);
static void * f__new_cursor(void * v0, void * v1, double v2, double v3);
static void * f_new_cursor(void * v0, void * v1, double v2, double v3);
static void * f__text_of_kind(void * v0, void * v1);
static void * f_text_of_kind(void * v0, void * v1);
static inline int64_t f_clear(void * v0);
static inline uint8_t f_set_text(void * v0, void * v1, void * v2);
static inline uint8_t f_set_data(void * v0, void * v1, void * v2);
static inline uint8_t f_is_speaking(void * v0);
static inline uint8_t f_stop_speaking(void * v0, int64_t v1);
static void * f__utterance(void * v0);
static void * f_utterance(void * v0);
static void * f__voice(void * v0);
static void * f_voice(void * v0);
static void f_set_voice(void * v0, void * v1);
static void f_speak(void * v0, void * v1);
static inline uint8_t f_voice_over(void * v0);
static inline int64_t f_allowed_api(void * v0);
static void f_ask_for(void * v0, void * v1);
static inline uint8_t f_is_pressed(void * v0);
static inline float f_value(void * v0);
static void * f__name_of(void * v0);
static void * f_name_of(void * v0);
static void * f__new_phone_window(void * v0, void * v1);
static void * f_new_phone_window(void * v0, void * v1);
static void * f__new_recognizer(void * v0, void * v1, void * v2);
static void * f_new_recognizer(void * v0, void * v1, void * v2);
static void f_add_recognizer(void * v0, void * v1);
static void f_set_scrolls(void * v0, int64_t v1);
static void f_set_touches(void * v0, void * v1);
static void f_set_many_touches(void * v0, uint8_t v1);
static void f_set_content_scale(void * v0, double v1);
static inline double f_native_scale(void * v0);
static inline S_8_Pair f_place_of_touch(void * v0, void * v1);
static inline S_8_Pair f_moved_by(void * v0, void * v1);
static void f_set_moved_by(void * v0, double v1, double v2, void * v3);
static inline int64_t f_touch_type(void * v0);
static inline int64_t f_buttons(void * v0);
static inline int64_t f_hid_code(void * v0);
static inline uint8_t f_is_first(void * v0);
static inline uint8_t f_become_first(void * v0);
static inline uint8_t f_resign_first(void * v0);
static void f_observe(void * v0, void * v1, void * v2, void * v3, void * v4);
static inline S_8_Rect f_rect_of(void * v0);
static inline S_8_Rect f_rect_from(void * v0, double v1, double v2, double v3, double v4, void * v5);
static void * f__display_link(void * v0, void * v1);
static void * f_display_link(void * v0, void * v1);
static void f_add_link(void * v0, void * v1, void * v2);
static void f_set_paused(void * v0, uint8_t v1);
static void f_layout_now(void * v0);
static void f_set_scene(void * v0, void * v1);
static void f_set_root(void * v0, void * v1);
static void f_show_window(void * v0);
static void f_later(void * v0, void * v1, void * v2, uint8_t v3);
static inline uint8_t f_answers(void * v0, void * v1);
static void * f__number_of(uint8_t v0);
static void * f_number_of(uint8_t v0);
static void f_put(void * v0, void * v1, void * v2);
static inline uint8_t f_open_in_place(void * v0);
static inline uint8_t f_give_url(void * v0, void * v1, void * v2, void * v3);
static inline uint8_t f_give_activity(void * v0, void * v1, void * v2, void * v3);
static void f_open_outside(void * v0, void * v1, void * v2, void * v3);
static void f_paste(void * v0, void * v1);
static void f_paste_data(void * v0, void * v1, void * v2);
static inline uint8_t f_contains(void * v0, void * v1);
static void f_set_only(void * v0, uint8_t v1);
static void f_set_shutdown(void * v0, uint8_t v1);
static inline uint8_t f_start_engine(void * v0, void * v1);
static void * f__new_engine(void * v0, void * v1);
static void * f_new_engine(void * v0, void * v1);
static void * f__engine_for(void * v0, void * v1);
static void * f_engine_for(void * v0, void * v1);
static void * f__new_parameter(void * v0, void * v1, float v2);
static void * f_new_parameter(void * v0, void * v1, float v2);
static void * f__new_change(void * v0, void * v1, float v2, double v3);
static void * f_new_change(void * v0, void * v1, float v2, double v3);
static void * f__new_event(void * v0, void * v1, void * v2, double v3, double v4);
static void * f_new_event(void * v0, void * v1, void * v2, double v3, double v4);
static void * f__new_pattern(void * v0, void * v1, void * v2, void * v3);
static void * f_new_pattern(void * v0, void * v1, void * v2, void * v3);
static void * f__looped_player(void * v0, void * v1, void * v2);
static void * f_looped_player(void * v0, void * v1, void * v2);
static void * f__player_of(void * v0, void * v1, void * v2);
static void * f_player_of(void * v0, void * v1, void * v2);
static void f_set_loop(void * v0, uint8_t v1);
static inline uint8_t f_play(void * v0, double v1, void * v2);
static inline uint8_t f_stop_player(void * v0, double v1, void * v2);
static inline uint8_t f_change(void * v0, void * v1, double v2, void * v3);
static inline uint8_t f_has_haptics(void * v0);
static void f_end_engine(void * v0, void * v1);
static void * f__request(void * v0, int64_t v1, double v2);
static void * f_request(void * v0, int64_t v1, double v2);
static void f_set_method(void * v0, void * v1);
static void f_set_header(void * v0, void * v1, void * v2);
static void f_set_body(void * v0, void * v1);
static void f_set_cookies(void * v0, uint8_t v1);
static void f_set_credentials(void * v0, void * v1);
static void f_set_cache(void * v0, void * v1);
static void f_set_most_time(void * v0, double v1);
static void * f__session(void * v0, void * v1, void * v2);
static void * f_session(void * v0, void * v1, void * v2);
static void * f__data_task(void * v0, void * v1);
static void * f_data_task(void * v0, void * v1);
static void f_set_note(void * v0, void * v1);
static void * f__note(void * v0);
static void * f_note(void * v0);
static inline int64_t f_as_number(void * v0);
static inline int64_t f_expected(void * v0);
static inline int64_t f_status(void * v0);
static void * f__header(void * v0, void * v1);
static void * f_header(void * v0, void * v1);
static void * f_bytes(void * v0);
static inline int64_t f_error_code(void * v0);
static void f_cancel_api(void * v0);
static void * f__info(void * v0, void * v1);
static void * f_info(void * v0, void * v1);
static inline uint8_t f_conforms(void * v0, void * v1);
static void * f__new_object(void * v0);
static void * f_new_object(void * v0);
static void * f__of_json(void * v0, int64_t v1, void * v2);
static void * f_of_json(void * v0, int64_t v1, void * v2);
static void * f__json(void * v0, int64_t v1, void * v2);
static void * f_json_api(void * v0, int64_t v1, void * v2);
static void * f__long_of(int64_t v0);
static void * f_long_of(int64_t v0);
static inline uint8_t f_is_key(void * v0);
static void * f__new_text(void * v0, void * v1, int64_t v2);
static void * f_new_text(void * v0, void * v1, int64_t v2);
static inline uint8_t f_is_supported(void * v0);
static inline uint8_t f_can_see(void * v0, int64_t v1);
static void f_set_seen(void * v0, int64_t v1);
static void f_set_planes(void * v0, int64_t v1);
static void f_set_light(void * v0, uint8_t v1);
static void f_run_session(void * v0, void * v1, int64_t v2);
static void f_add_anchor(void * v0, void * v1);
static void f_remove_anchor(void * v0, void * v1);
static inline double f_taken_at(void * v0);
static inline int64_t f_tracking(void * v0);
static inline double f_brightness(void * v0);
static inline double f_warmth(void * v0);
static void * f_picture_api(void * v0);
static void * f_depth_map(void * v0);
static void * f_sureness(void * v0);
static inline int64_t f_alignment(void * v0);
static inline int64_t f_class_of_plane(void * v0);
static inline float f_wide(void * v0);
static inline float f_high(void * v0);
static inline uint8_t f_is_tracked(void * v0);
static inline int64_t f_orientation(void * v0);
static void f_remove_api(void * v0, void * v1);
static void * f_cls(tn_str * v0);
static void * f_sel_objc(tn_str * v0);
static void * f_protocol(tn_str * v0);
static void * f_take(void * v0);
static void * f_own(void * v0);
static void * f_nil(void);
static inline uint8_t f_is_nil(void * v0);
static void * f_raw(void * v0);
static void * f_borrow(void * v0);
static inline int64_t f_key(void * v0);
static void * f_retain(void * v0);
static void f_release_objc(void * v0);
static void * f_autorelease(void * v0);
static inline int64_t f_retain_count(void * v0);
static void * f_pool(void);
static void f_drain(void * v0);
static void * f_lend(void * v0);
static void * f_send_objc(void * v0, tn_str * v1);
static void * f_send1(void * v0, tn_str * v1, void * v2);
static void * f_new(tn_str * v0);
static void * f_nsstr(tn_str * v0);
static tn_str * f_text(void * v0);
static inline uint8_t f_is_a(void * v0, tn_str * v1);
static tn_str * f_describe(void * v0);
static tn_enum * f_subclass(tn_str * v0, tn_str * v1, tn_arr * v2);
static void f_register_objc(void * v0);
static inline uint8_t f_method(void * v0, tn_str * v1, tn_str * v2, void * v3);
static void * f_block(void * v0);
static void * f_block1(void * v0);
static void * f_block2(void * v0);
static void * f_block3(void * v0);
static void * f_block1_bool(void * v0);
static void * f_block2_bool(void * v0);
static void * f_block1_id(void * v0);
static void * f_block2_id(void * v0);
static void f_struct_f64x2(tn_arr * v0, void * v1, void * v2, uint64_t v3, uint64_t v4);
static void f_struct_f64x4(tn_arr * v0, void * v1, void * v2, uint64_t v3, uint64_t v4);
static void f_struct_u64x2(tn_arr * v0, void * v1, void * v2, uint64_t v3, uint64_t v4);
static void f_struct_u64x3(tn_arr * v0, void * v1, void * v2, uint64_t v3, uint64_t v4);
static void f_struct_u64x4(tn_arr * v0, void * v1, void * v2, uint64_t v3, uint64_t v4);
static void f_struct_u64x6(tn_arr * v0, void * v1, void * v2, uint64_t v3, uint64_t v4);
static inline double f_f64_at(tn_arr * v0, int64_t v1);
static inline float f_f32_at(tn_arr * v0, int64_t v1, int64_t v2);
static void * f_out(void);
static inline uint64_t f_word(void * v0, int64_t v1);
static inline double f_word_f64(void * v0, int64_t v1);
static inline float f_word_f32(void * v0, int64_t v1, int64_t v2);
static void f_simple(void * v0, int32_t v1);
static inline int32_t f_modifiers(int64_t v0);
static void * f_sel_core(tn_str * v0, int64_t v1);
static void * f_sel_at(tn_str * v0, int64_t v1);
static void * f_objc_sel_literal(tn_str * v0);
static void * f_send_core(void * v0, void * v1);
static void * f_send_p(void * v0, void * v1, void * v2);
static void * f_send_s(void * v0, void * v1, tn_str * v2);
static tn_str * f_send_text(void * v0, void * v1);
static inline uint8_t f_send_bool(void * v0, void * v1, void * v2);
static inline int32_t f_family(tn_str * v0, int64_t v1);
static inline uint8_t f_gives(void * v0, void * v1);
static void * f_result(tn_str * v0, uint8_t v1, void * v2);
static void * f_new_class(void * v0, tn_str * v1, int64_t v2);
static void f_register_core(void * v0);
static inline uint8_t f_add_method(void * v0, void * v1, void * v2, tn_str * v3);
static inline uint8_t f_add_protocol(void * v0, void * v1);
static void * f_imp(void * v0);
static inline uint8_t f_null_core(void * v0);
static inline int32_t f_open_lambda(void * v0, int32_t v1, int32_t v2, float v3, float v4, float v5);
static void f_start_lambda_http(void * v0, void * v1, void * v2, void * v3, void * v4, void * v5, void * v6);
static void f_start_lambda_http_567(void * v0, void * v1, void * v2, void * v3, void * v4, void * v5);
static void f_start_lambda_http_568(void * v0, void * v1, void * v2, void * v3, void * v4);
static void f_start_lambda_http_569(void * v0, void * v1, void * v2, void * v3, void * v4);
static inline uint8_t f__hidden_class_lambda(void * v0, void * v1);
static inline uint8_t f_run_lambda_mac(void * v0, void * v1);
static void * f_run_lambda_mac_572(void * v0, void * v1);
static void f_run_lambda_mac_573(void * v0, void * v1);
static void f_run_lambda_mac_574(void * v0, void * v1);
static void f_run_lambda_mac_575(void * v0, void * v1, double v2, double v3);
static void f_run_lambda_mac_576(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_577(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_578(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_579(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_580(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_581(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_582(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_583(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_584(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_585(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_586(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_587(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_588(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_589(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_590(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_591(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_592(void * v0, void * v1);
static inline uint8_t f_run_lambda_mac_593(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_594(void * v0, void * v1, void * v2, void * v3);
static inline uint8_t f_run_lambda_mac_595(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_596(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_597(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_598(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_599(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_600(void * v0, void * v1, void * v2);
static void f_run_lambda_mac_601(void * v0, void * v1, void * v2);
static void f__activity_lambda(void * v0, void * v1);
static void * f_run_lambda_phone(void * v0, void * v1);
static inline int64_t f_run_lambda_phone_604(void * v0, void * v1);
static inline int64_t f_run_lambda_phone_605(void * v0, void * v1);
static inline int64_t f_run_lambda_phone_606(void * v0, void * v1);
static inline uint8_t f_run_lambda_phone_607(void * v0, void * v1);
static inline uint8_t f_run_lambda_phone_608(void * v0, void * v1);
static void f_run_lambda_phone_609(void * v0, void * v1, void * v2);
static void f_run_lambda_phone_610(void * v0, void * v1);
static inline uint8_t f_run_lambda_phone_611(void * v0, void * v1);
static void f_run_lambda_phone_612(void * v0, void * v1, void * v2);
static void f_run_lambda_phone_613(void * v0, void * v1, void * v2);
static void f_run_lambda_phone_614(void * v0, void * v1);
static void f_run_lambda_phone_615(void * v0, void * v1);
static void f_run_lambda_phone_616(void * v0, void * v1, void * v2, void * v3);
static void f_run_lambda_phone_617(void * v0, void * v1, void * v2, void * v3);
static void f_run_lambda_phone_618(void * v0, void * v1, void * v2, void * v3);
static void f_run_lambda_phone_619(void * v0, void * v1, void * v2, void * v3);
static void f_run_lambda_phone_620(void * v0, void * v1, void * v2);
static void f_run_lambda_phone_621(void * v0, void * v1, void * v2);
static void f_run_lambda_phone_622(void * v0, void * v1);
static inline uint8_t f_run_lambda_phone_623(void * v0, void * v1);
static void f_run_lambda_phone_624(void * v0, void * v1, uint8_t v2);
static void f_run_lambda_phone_625(void * v0, void * v1, void * v2, void * v3);
static void f_run_lambda_phone_626(void * v0, void * v1, void * v2, void * v3);
static void f_run_lambda_phone_627(void * v0, void * v1, void * v2, void * v3);
static void f_run_lambda_phone_628(void * v0, void * v1);
static void f_run_lambda_phone_629(void * v0, void * v1);
static void f_run_lambda_phone_630(void * v0, void * v1, void * v2, void * v3, void * v4);
static void f_run_lambda_phone_631(void * v0, void * v1, void * v2);
static void f_run_lambda_phone_632(void * v0, void * v1, void * v2);
static void f_run_lambda_phone_633(void * v0, void * v1, void * v2);
static void f_run_lambda_phone_634(void * v0, void * v1, void * v2, void * v3);
static void f_run_lambda_phone_635(void * v0, void * v1, void * v2, void * v3);
static inline uint8_t f_run_lambda_phone_636(void * v0, void * v1, void * v2, void * v3);
static void * f_run_lambda_phone_637(void * v0, void * v1);
static void f_run_lambda_phone_638(void * v0, void * v1, void * v2);
static void f_run_lambda_phone_639(void * v0, void * v1, void * v2);
static void f_start_lambda_plugins(void * v0, void * v1, void * v2);
static void f_start_lambda_plugins_641(void * v0, void * v1, void * v2);
static void f_start_lambda_plugins_642(void * v0, void * v1, void * v2);
static void f_ask_lambda(void * v0, uint8_t v1);
static void f_mac_run(int32_t v0, void * v1, void * v2, void * v3, void * v4, void * v5, void * v6, void * v7, void * v8, void * v9, void * v10, void * v11, void * v12, void * v13) {
S_4_Host * t1 = tn_alloc(sizeof(S_4_Host));
t1->f0 = v1;
t1->f1 = v2;
t1->f2 = v3;
t1->f3 = v4;
t1->f4 = v5;
t1->f5 = v6;
t1->f6 = v7;
t1->f7 = v8;
t1->f8 = v9;
t1->f9 = v10;
t1->f10 = v11;
t1->f11 = v12;
t1->f12 = v13;
f_run_mac(v0, t1);
}
static void f_mac_title(void * v0, tn_str * v1) {
f_title(v0, v1);
}
static void f_mac_fill(void * v0, uint8_t v1) {
f_fill(v0, v1);
}
static inline uint8_t f_mac_cursor(void * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
uint8_t t2 = f_cursor(v0, v1, v2, v3, v4, v5);
return t2;
}
static inline uint8_t f_mac_lock(uint8_t v0) {
uint8_t t3 = f_lock_mac(v0);
return t3;
}
static inline int32_t f_phone_run(int32_t v0, void * v1, double v2, void * v3, void * v4, void * v5, void * v6, void * v7, void * v8, void * v9, void * v10, void * v11, void * v12, void * v13, void * v14) {
S_5_Host * t4 = tn_alloc(sizeof(S_5_Host));
t4->f0 = v3;
t4->f1 = v4;
t4->f2 = v5;
t4->f3 = v6;
t4->f4 = v7;
t4->f5 = v8;
t4->f6 = v9;
t4->f7 = v10;
t4->f8 = v11;
t4->f9 = v12;
t4->f10 = v13;
t4->f11 = v14;
int32_t t5 = f_run_phone(v0, v1, v2, t4);
return t5;
}
static void f_phone_keyboard(void * v0, uint8_t v1) {
f_keyboard(v0, v1);
}
static tn_str * f_clipboard_nemi_apple_fdg(void) {
tn_str * t6 = f_clipboard_small();
return t6;
}
static void f_copy_text_nemi_apple_fdg(tn_str * v0) {
f_copy_text_small(v0);
}
static inline uint8_t f_copy_png_nemi_apple_fdg(void * v0, int64_t v1) {
uint8_t t7 = f_copy_png_small(v0, v1);
return t7;
}
static inline uint8_t f_open_link_nemi_apple_fdg(tn_str * v0) {
uint8_t t8 = f_open_link_small(v0);
return t8;
}
static tn_str * f_content_nemi_apple_fdg(void) {
tn_str * t9 = f_content_small();
return t9;
}
static tn_str * f_folder_nemi_apple_fdg(int64_t v0) {
tn_str * t10 = f_folder_small(v0);
return t10;
}
static inline int32_t f_allowed_nemi_apple_fdg(uint8_t v0) {
int32_t t11 = f_allowed_small(v0);
return t11;
}
static void f_ask_nemi_apple_fdg(uint8_t v0) {
f_ask_small(v0);
}
static void * f_new_speaker_nemi_apple_fdg(void) {
void * t12 = f_new_speaker_small();
return t12;
}
static inline uint8_t f_say_nemi_apple_fdg(void * v0, tn_str * v1, tn_str * v2, uint8_t v3) {
uint8_t t13 = f_say_small(v0, v1, v2, v3);
return t13;
}
static void f_hush_nemi_apple_fdg(void * v0) {
f_hush_small(v0);
}
static inline uint8_t f_reads_screen_nemi_apple_fdg(void) {
uint8_t t14 = f_reads_screen_small();
return t14;
}
static void f_read_pads_nemi_apple_fdg(tn_arr * v0, tn_arr * v1) {
f_read_pads_small(v0, v1);
}
static tn_str * f_vendor_nemi_apple_fdg(int32_t v0) {
tn_str * t15 = f_vendor_small(v0);
return t15;
}
static void * f_open_haptics(void) {
void * t16 = f_open();
return t16;
}
static void * f_http_start(void * v0) {
void * t17 = f_start_http(v0);
return t17;
}
static void * f_http_common(void * v0) {
void * t18 = f_common(v0);
return t18;
}
static void * f_http_send(void * v0, void * v1, int64_t v2, tn_str * v3, tn_str * v4, tn_arr * v5, void * v6, int64_t v7, double v8, uint8_t v9) {
void * t19 = f_send_http(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9);
return t19;
}
static void f_http_cancel(void * v0) {
f_cancel_http(v0);
}
static void f_http_release(void * v0) {
f_release_http(v0);
}
static void * f_plugin_start(void * v0) {
void * t20 = f_start_plugins(v0);
return t20;
}
static inline uint8_t f_plugin_available(tn_str * v0) {
uint8_t t21 = f_available(v0);
return t21;
}
static void f_plugin_call_nemi_apple_fdg(void * v0, tn_str * v1, tn_str * v2, void * v3, int64_t v4, int64_t v5) {
f_call(v0, v1, v2, v3, v4, v5);
}
static void f_plugin_event(void * v0, void * v1, void * v2, void * v3) {
f_event(v0, v1, v2, v3);
}
static void * f_plugin_presenter(void) {
void * t22 = f_presenter();
return t22;
}
static inline uint8_t f_ar_supported(void) {
uint8_t t23 = f_supported();
return t23;
}
static void * f_ar_start(uint8_t v0, uint8_t v1, uint8_t v2, uint8_t v3) {
void * t24 = f_start_ar(v0, v1, v2, v3);
return t24;
}
static void f_ar_stop(void * v0) {
f_stop(v0);
}
static inline double f_ar_poll(void * v0, tn_arr * v1, double v2, int32_t v3, int32_t v4, tn_arr * v5, void * v6, void * v7, void * v8, void * v9) {
S_1_Tell * t25 = tn_alloc(sizeof(S_1_Tell));
t25->f0 = v7;
t25->f1 = v8;
t25->f2 = v9;
double t26 = f_poll(v0, v1, v2, v3, v4, v5, v6, t25);
return t26;
}
static inline int64_t f_ar_add(void * v0, tn_arr * v1, tn_arr * v2) {
int64_t t27 = f_add_ar(v0, v1, v2);
return t27;
}
static void f_ar_remove(void * v0, int64_t v1) {
f_remove_ar(v0, v1);
}
static void f_ar_picture(void * v0, int32_t v1, int32_t v2, tn_arr * v3, void * v4) {
f_picture_ar(v0, v1, v2, v3, v4);
}
static void f_ar_depth(void * v0, int32_t v1, int32_t v2, tn_arr * v3, void * v4, void * v5) {
f_depth(v0, v1, v2, v3, v4, v5);
}
static void * f__of(void) {
static const struct { int32_t len; char d[29]; } s28 = { 28, { 65,82,87,111,114,108,100,84,114,97,99,107,105,110,103,67,111,110,102,105,103,117,114,97,116,105,111,110,0 } };
void * t29 = f_cls(((tn_str *)&s28));
return t29;
}
static inline uint8_t f_supported(void) {
char *mark = tn_mark();
tn_objc_pool();
void * t30 = f__of();
uint8_t t31 = f_is_supported(t30);
uint8_t t32 = t31;
tn_release(mark); return t32;
}
static void * f__frame(void) {
static const struct { int32_t len; char d[10]; } s34 = { 9, { 110,101,109,105,70,114,97,109,101,0 } };
static void *sel33;
if (!sel33) sel33 = f_objc_sel_literal(((tn_str *)&s34));
return sel33;
}
static void * f__planes(void) {
static const struct { int32_t len; char d[11]; } s36 = { 10, { 110,101,109,105,80,108,97,110,101,115,0 } };
static void *sel35;
if (!sel35) sel35 = f_objc_sel_literal(((tn_str *)&s36));
return sel35;
}
static void * f__numbers(void) {
static const struct { int32_t len; char d[12]; } s38 = { 11, { 110,101,109,105,78,117,109,98,101,114,115,0 } };
static void *sel37;
if (!sel37) sel37 = f_objc_sel_literal(((tn_str *)&s38));
return sel37;
}
static void * f__anchors(void) {
static const struct { int32_t len; char d[12]; } s40 = { 11, { 110,101,109,105,65,110,99,104,111,114,115,0 } };
static void *sel39;
if (!sel39) sel39 = f_objc_sel_literal(((tn_str *)&s40));
return sel39;
}
static void f__table(void * v0, void * v1) {
char *mark = tn_mark();
tn_objc_pool();
static const struct { int32_t len; char d[20]; } s41 = { 19, { 78,83,77,117,116,97,98,108,101,68,105,99,116,105,111,110,97,114,121,0 } };
void * t42 = f_cls(((tn_str *)&s41));
static const struct { int32_t len; char d[11]; } s43 = { 10, { 100,105,99,116,105,111,110,97,114,121,0 } };
void * t44 = f_send_objc(t42, ((tn_str *)&s43));
f_attach(v0, v1, t44);
tn_release(mark);
}
static void * f_start_ar(uint8_t v0, uint8_t v1, uint8_t v2, uint8_t v3) {
void * v4;
void * v5;
char *mark = tn_mark();
tn_objc_pool();
static const struct { int32_t len; char d[29]; } s45 = { 28, { 65,82,87,111,114,108,100,84,114,97,99,107,105,110,103,67,111,110,102,105,103,117,114,97,116,105,111,110,0 } };
void * t46 = f_new(((tn_str *)&s45));
v4 = t46;
int64_t t47;
uint8_t t48 = v0;
switch (t48) {
case INT64_C(1):
{
t47 = INT64_C(1);
break;
}
default: {
t47 = INT64_C(0);
break;
}
}
int64_t t49;
uint8_t t50 = v1;
switch (t50) {
case INT64_C(1):
{
t49 = INT64_C(2);
break;
}
default: {
t49 = INT64_C(0);
break;
}
}
f_set_planes(v4, (t47 | t49));
f_set_light(v4, v2);
uint8_t t51 = v3;
if (t51) {
void * t52 = f__of();
uint8_t t53 = f_can_see(t52, INT64_C(16));
t51 = t53;
}
if (t51) {
f_set_seen(v4, INT64_C(16));
} else {
uint8_t t54 = v3;
if (t54) {
void * t55 = f__of();
uint8_t t56 = f_can_see(t55, INT64_C(8));
t54 = t56;
}
if (t54) {
f_set_seen(v4, INT64_C(8));
}
}
static const struct { int32_t len; char d[10]; } s57 = { 9, { 65,82,83,101,115,115,105,111,110,0 } };
void * t58 = f_new(((tn_str *)&s57));
v5 = t58;
void * t59 = f__planes();
f__table(v5, t59);
void * t60 = f__numbers();
f__table(v5, t60);
void * t61 = f__anchors();
f__table(v5, t61);
f_run_session(v5, v4, INT64_C(3));
void * t62 = f_lend(v5);
void * t63 = t62;
tn_release(mark); return t63;
}
static void f_stop(void * v0) {
char *mark = tn_mark();
tn_objc_pool();
void * t64 = f_borrow(v0);
static const struct { int32_t len; char d[6]; } s65 = { 5, { 112,97,117,115,101,0 } };
void * t66 = f_send_objc(t64, ((tn_str *)&s65));
f_release_objc(v0);
tn_release(mark);
}
static inline int64_t f__orientation(void) {
void * v0;
int32_t v1;
void * v2;
char *mark = tn_mark();
tn_objc_pool();
static const struct { int32_t len; char d[14]; } s67 = { 13, { 85,73,65,112,112,108,105,99,97,116,105,111,110,0 } };
void * t68 = f_cls(((tn_str *)&s67));
static const struct { int32_t len; char d[18]; } s69 = { 17, { 115,104,97,114,101,100,65,112,112,108,105,99,97,116,105,111,110,0 } };
void * t70 = f_send_objc(t68, ((tn_str *)&s69));
static const struct { int32_t len; char d[16]; } s71 = { 15, { 99,111,110,110,101,99,116,101,100,83,99,101,110,101,115,0 } };
void * t72 = f_send_objc(t70, ((tn_str *)&s71));
static const struct { int32_t len; char d[11]; } s73 = { 10, { 97,108,108,79,98,106,101,99,116,115,0 } };
void * t74 = f_send_objc(t72, ((tn_str *)&s73));
v0 = t74;
int64_t t75 = f_count(v0);
if (__builtin_expect((int32_t)t75 != t75, 0)) tn_panic(17, 33554503, t75, 4);
int32_t t76 = ((int32_t)t75);
void *op77 = tn_objc_loop(); int64_t oc77 = 0;
char *m77 = tn_mark();
{
for (v1 = 0; v1 < t76; v1++) { tn_release(m77); tn_objc_round(op77, &oc77);
void * t79 = f_at(v0, ((int64_t)v1));
v2 = t79;
static const struct { int32_t len; char d[14]; } s80 = { 13, { 85,73,87,105,110,100,111,119,83,99,101,110,101,0 } };
uint8_t t81 = f_is_a(v2, ((tn_str *)&s80));
if (t81) {
int64_t t82 = f_orientation(v2);
int64_t t83 = t82;
tn_release(mark); return t83;
}
}
tn_release(m77); tn_objc_round(op77, &oc77);
}

int64_t t84 = INT64_C(1);
tn_release(mark); return t84;
}
static inline S_1__Size f__size(int32_t v0, int32_t v1) {
S_8_Rect v2;
char *mark = tn_mark();
tn_objc_pool();
uint8_t t85 = (v0 > 0);
if (t85) {
t85 = (v1 > 0);
}
if (t85) {
S_1__Size t86 = ((S_1__Size){ .f0 = ((double)v0), .f1 = ((double)v1) });
tn_release(mark); return t86;
}
static const struct { int32_t len; char d[9]; } s87 = { 8, { 85,73,83,99,114,101,101,110,0 } };
void * t88 = f_cls(((tn_str *)&s87));
static const struct { int32_t len; char d[11]; } s89 = { 10, { 109,97,105,110,83,99,114,101,101,110,0 } };
void * t90 = f_send_objc(t88, ((tn_str *)&s89));
S_8_Rect t91 = f_bounds(t90);
v2 = t91;
double t92 = v2.f2;
double t93 = v2.f3;
S_1__Size t94 = ((S_1__Size){ .f0 = t92, .f1 = t93 });
tn_release(mark); return t94;
}
static inline int32_t f__quarters(int64_t v0) {
int64_t t95 = v0;
switch (t95) {
case INT64_C(3):
{
return 0;
break;
}
case INT64_C(4):
{
return 2;
break;
}
case INT64_C(2):
{
return 3;
break;
}
default: {
return 1;
break;
}
}
}
static inline double f_poll(void * v0, tn_arr * v1, double v2, int32_t v3, int32_t v4, tn_arr * v5, void * v6, S_1_Tell * v7) {
void * v8;
void * v9;
double v10;
void * v11;
int64_t v12;
S_1__Size v13;
void * v14;
void * v15;
void * v16;
int32_t v17;
void * v18;
void * v19;
void * v20;
void * t96 = f_borrow(v0);
v8 = t96;
static const struct { int32_t len; char d[13]; } s97 = { 12, { 99,117,114,114,101,110,116,70,114,97,109,101,0 } };
void * t98 = f_send_objc(v8, ((tn_str *)&s97));
v9 = t98;
uint8_t t99 = f_is_nil(v9);
if (t99) {
return v2;
}
double t100 = f_taken_at(v9);
v10 = t100;
if ((v10 == v2)) {
return v2;
}
void * t101 = f__frame();
f_attach(v8, t101, v9);
static const struct { int32_t len; char d[7]; } s102 = { 6, { 99,97,109,101,114,97,0 } };
void * t103 = f_send_objc(v9, ((tn_str *)&s102));
v11 = t103;
int64_t t104 = f__orientation();
v12 = t104;
S_1__Size t105 = f__size(v3, v4);
v13 = t105;
f_transform(v11, v5, 0);
double t106 = v13.f0;
double t107 = v13.f1;
f_projection(v11, v12, t106, t107, (0.1), (100.0), v5, 16);
int64_t t108 = f_tracking(v11);
if (__builtin_expect((int32_t)t108 != t108, 0)) tn_panic(17, 33554547, t108, 4);
int32_t t109 = f__quarters(v12);
((void (*)(void *, int32_t, int32_t))*(void **)v6)(v6, ((int32_t)t108), t109);
void * t110 = f__planes();
void * t111 = f_attached(v8, t110);
v14 = t111;
void * t112 = f__numbers();
void * t113 = f_attached(v8, t112);
v15 = t113;
static const struct { int32_t len; char d[8]; } s114 = { 7, { 97,110,99,104,111,114,115,0 } };
void * t115 = f_send_objc(v9, ((tn_str *)&s114));
v16 = t115;
int64_t t116 = f_count(v16);
if (__builtin_expect((int32_t)t116 != t116, 0)) tn_panic(17, 33554551, t116, 4);
int32_t t117 = ((int32_t)t116);
{
for (v17 = 0; v17 < t117; v17++) { 
void * t119 = f_at(v16, ((int64_t)v17));
v18 = t119;
static const struct { int32_t len; char d[14]; } s120 = { 13, { 65,82,80,108,97,110,101,65,110,99,104,111,114,0 } };
uint8_t t121 = f_is_a(v18, ((tn_str *)&s120));
if (t121) {
static const struct { int32_t len; char d[11]; } s122 = { 10, { 105,100,101,110,116,105,102,105,101,114,0 } };
void * t123 = f_send_objc(v18, ((tn_str *)&s122));
int64_t t124 = f__number_ar(v14, t123, v1);
f__plane(v18, t124, v5, v7);
continue;
}
static const struct { int32_t len; char d[11]; } s125 = { 10, { 105,100,101,110,116,105,102,105,101,114,0 } };
void * t126 = f_send_objc(v18, ((tn_str *)&s125));
void * t127 = f_value_of(v15, t126);
v19 = t127;
uint8_t t128 = f_is_nil(v19);
if (t128) {
continue;
}
f_transform(v18, v5, 0);
void * t129 = v7->f2;
int64_t t130 = f_as_number(v19);
static const struct { int32_t len; char d[10]; } s132 = { 9, { 105,115,84,114,97,99,107,101,100,0 } };
static void *sel131;
if (!sel131) sel131 = f_objc_sel_literal(((tn_str *)&s132));
uint8_t t133 = f_answers(v18, sel131);
uint8_t t134 = (!t133);
if (!t134) {
uint8_t t135 = f_is_tracked(v18);
t134 = t135;
}
((void (*)(void *, int64_t, uint8_t))*(void **)t129)(t129, t130, t134);
}

}

static const struct { int32_t len; char d[14]; } s136 = { 13, { 108,105,103,104,116,69,115,116,105,109,97,116,101,0 } };
void * t137 = f_send_objc(v9, ((tn_str *)&s136));
v20 = t137;
uint8_t t138 = f_is_nil(v20);
if ((!t138)) {
void * t139 = v7->f0;
double t140 = f_brightness(v20);
double t141 = f_warmth(v20);
((void (*)(void *, float, float))*(void **)t139)(t139, ((float)t140), ((float)t141));
}
return v10;
}
static inline int64_t f__number_ar(void * v0, void * v1, tn_arr * v2) {
void * v3;
int64_t v4;
char *mark = tn_mark();
tn_objc_pool();
void * t142 = f_value_of(v0, v1);
v3 = t142;
uint8_t t143 = f_is_nil(v3);
if ((!t143)) {
int64_t t144 = f_as_number(v3);
int64_t t145 = t144;
tn_release(mark); return t145;
}
int64_t t146 = (int64_t)0;
if (__builtin_expect((uint64_t)t146 >= (uint64_t)v2->len, 0)) tn_panic(1, 33554570, t146, v2->len);
int64_t t147 = ((int64_t *)v2->p)[t146];
v4 = t147;
int64_t t148 = (int64_t)0;
if (__builtin_expect((uint64_t)t148 >= (uint64_t)v2->len, 0)) tn_panic(1, 33554571, t148, v2->len);
((int64_t *)v2->p)[t148] = (v4 + INT64_C(1));
void * t149 = f_long_of(v4);
f_put(v0, t149, v1);
int64_t t150 = v4;
tn_release(mark); return t150;
}
static void f__plane(void * v0, int64_t v1, tn_arr * v2, S_1_Tell * v3) {
void * v4;
int32_t v5;
f_transform(v0, v2, 0);
static const struct { int32_t len; char d[12]; } s152 = { 11, { 112,108,97,110,101,69,120,116,101,110,116,0 } };
static void *sel151;
if (!sel151) sel151 = f_objc_sel_literal(((tn_str *)&s152));
uint8_t t153 = f_answers(v0, sel151);
if (t153) {
static const struct { int32_t len; char d[12]; } s154 = { 11, { 112,108,97,110,101,69,120,116,101,110,116,0 } };
void * t155 = f_send_objc(v0, ((tn_str *)&s154));
v4 = t155;
int64_t t156 = (int64_t)16;
float t157 = f_wide(v4);
if (__builtin_expect((uint64_t)t156 >= (uint64_t)v2->len, 0)) tn_panic(1, 33554580, t156, v2->len);
((float *)v2->p)[t156] = t157;
int64_t t158 = ((int64_t)16 + (int64_t)2);
float t159 = f_high(v4);
if (__builtin_expect((uint64_t)t158 >= (uint64_t)v2->len, 0)) tn_panic(1, 33554581, t158, v2->len);
((float *)v2->p)[t158] = t159;
} else {
static const struct { int32_t len; char d[7]; } s161 = { 6, { 101,120,116,101,110,116,0 } };
static void *sel160;
if (!sel160) sel160 = f_objc_sel_literal(((tn_str *)&s161));
f_point(v0, sel160, v2, 16);
}
static const struct { int32_t len; char d[7]; } s163 = { 6, { 99,101,110,116,101,114,0 } };
static void *sel162;
if (!sel162) sel162 = f_objc_sel_literal(((tn_str *)&s163));
f_point(v0, sel162, v2, 19);
static const struct { int32_t len; char d[9]; } s164 = { 8, { 103,101,111,109,101,116,114,121,0 } };
void * t165 = f_send_objc(v0, ((tn_str *)&s164));
int32_t t166 = f_outline(t165, v2, 22, 64);
v5 = t166;
void * t167 = v3->f1;
int32_t t168;
int64_t t169 = f_class_of_plane(v0);
uint8_t t170 = (t169 == INT64_C(3));
switch (t170) {
case INT64_C(1):
{
t168 = 1;
break;
}
default: {
int32_t t171;
int64_t t172 = f_alignment(v0);
uint8_t t173 = (t172 == INT64_C(1));
switch (t173) {
case INT64_C(1):
{
t171 = 2;
break;
}
default: {
t171 = 0;
break;
}
}
t168 = t171;
break;
}
}
((void (*)(void *, int64_t, int32_t, int32_t))*(void **)t167)(t167, v1, t168, v5);
}
static inline int64_t f_add_ar(void * v0, tn_arr * v1, tn_arr * v2) {
void * v3;
void * v4;
int64_t v5;
char *mark = tn_mark();
tn_objc_pool();
void * t174 = f_borrow(v0);
v3 = t174;
static const struct { int32_t len; char d[9]; } s175 = { 8, { 65,82,65,110,99,104,111,114,0 } };
void * t176 = f_cls(((tn_str *)&s175));
void * t177 = f_anchor(t176, v2);
v4 = t177;
int64_t t178 = (int64_t)1;
if (__builtin_expect((uint64_t)t178 >= (uint64_t)v1->len, 0)) tn_panic(1, 33554593, t178, v1->len);
int64_t t179 = ((int64_t *)v1->p)[t178];
v5 = t179;
int64_t t180 = (int64_t)1;
if (__builtin_expect((uint64_t)t180 >= (uint64_t)v1->len, 0)) tn_panic(1, 33554594, t180, v1->len);
((int64_t *)v1->p)[t180] = (v5 + INT64_C(1));
void * t181 = f__anchors();
void * t182 = f_attached(v3, t181);
void * t183 = f_long_of(v5);
f_put(t182, v4, t183);
void * t184 = f__numbers();
void * t185 = f_attached(v3, t184);
void * t186 = f_long_of(v5);
static const struct { int32_t len; char d[11]; } s187 = { 10, { 105,100,101,110,116,105,102,105,101,114,0 } };
void * t188 = f_send_objc(v4, ((tn_str *)&s187));
f_put(t185, t186, t188);
f_add_anchor(v3, v4);
int64_t t189 = v5;
tn_release(mark); return t189;
}
static void f_remove_ar(void * v0, int64_t v1) {
void * v2;
void * v3;
void * v4;
char *mark = tn_mark();
tn_objc_pool();
void * t190 = f_borrow(v0);
v2 = t190;
void * t191 = f__anchors();
void * t192 = f_attached(v2, t191);
v3 = t192;
void * t193 = f_long_of(v1);
void * t194 = f_value_of(v3, t193);
v4 = t194;
uint8_t t195 = f_is_nil(v4);
if (t195) {
{ tn_release(mark); return; }
}
f_remove_anchor(v2, v4);
void * t196 = f__numbers();
void * t197 = f_attached(v2, t196);
static const struct { int32_t len; char d[11]; } s198 = { 10, { 105,100,101,110,116,105,102,105,101,114,0 } };
void * t199 = f_send_objc(v4, ((tn_str *)&s198));
f_remove_api(t197, t199);
void * t200 = f_long_of(v1);
f_remove_api(v3, t200);
tn_release(mark);
}
static void f_picture_ar(void * v0, int32_t v1, int32_t v2, tn_arr * v3, void * v4) {
void * v5;
void * v6;
tn_arr * v7;
void * t201 = f_borrow(v0);
void * t202 = f__frame();
void * t203 = f_attached(t201, t202);
v5 = t203;
uint8_t t204 = f_is_nil(v5);
if (t204) {
return;
}
void * t205 = f_picture_api(v5);
v6 = t205;
tn_arr * t206 = tn_arr_fill(6, &(int32_t){ 0 }, 4, 33554617);
v7 = t206;
uint8_t t207 = f_lock_api(v6, 1, INT64_C(0), v7);
if ((!t207)) {
return;
}
f__way(v5, v1, v2, v3);
void * t208 = f_pixels(v6, 1, 0);
void * t209 = f_pixels(v6, 1, 1);
int64_t t210 = (int64_t)0;
if (__builtin_expect((uint64_t)t210 >= (uint64_t)v7->len, 0)) tn_panic(1, 33554620, t210, v7->len);
int32_t t211 = ((int32_t *)v7->p)[t210];
int64_t t212 = (int64_t)1;
if (__builtin_expect((uint64_t)t212 >= (uint64_t)v7->len, 0)) tn_panic(1, 33554620, t212, v7->len);
int32_t t213 = ((int32_t *)v7->p)[t212];
int64_t t214 = (int64_t)2;
if (__builtin_expect((uint64_t)t214 >= (uint64_t)v7->len, 0)) tn_panic(1, 33554620, t214, v7->len);
int32_t t215 = ((int32_t *)v7->p)[t214];
int64_t t216 = (int64_t)5;
if (__builtin_expect((uint64_t)t216 >= (uint64_t)v7->len, 0)) tn_panic(1, 33554620, t216, v7->len);
int32_t t217 = ((int32_t *)v7->p)[t216];
((void (*)(void *, void *, void *, int32_t, int32_t, int32_t, int32_t))*(void **)v4)(v4, t208, t209, t211, t213, t215, t217);
f_unlock(v6);
}
static void f__way(void * v0, int32_t v1, int32_t v2, tn_arr * v3) {
S_1__Size v4;
S_1__Size t218 = f__size(v1, v2);
v4 = t218;
int64_t t219 = f__orientation();
double t220 = v4.f0;
double t221 = v4.f1;
f_picture_place(v0, t219, t220, t221, v3);
}
static void f_depth(void * v0, int32_t v1, int32_t v2, tn_arr * v3, void * v4, void * v5) {
void * v6;
void * v7;
void * v8;
void * t222 = f_borrow(v0);
void * t223 = f__frame();
void * t224 = f_attached(t222, t223);
v6 = t224;
static const struct { int32_t len; char d[19]; } s225 = { 18, { 115,109,111,111,116,104,101,100,83,99,101,110,101,68,101,112,116,104,0 } };
void * t226 = f_send_objc(v6, ((tn_str *)&s225));
v7 = t226;
void * t227;
uint8_t t228 = f_is_nil(v7);
uint8_t t229 = t228;
switch (t229) {
case INT64_C(1):
{
static const struct { int32_t len; char d[11]; } s230 = { 10, { 115,99,101,110,101,68,101,112,116,104,0 } };
void * t231 = f_send_objc(v6, ((tn_str *)&s230));
t227 = t231;
break;
}
default: {
t227 = v7;
break;
}
}
v8 = t227;
uint8_t t232 = f_is_nil(v8);
if (t232) {
return;
}
f__way(v6, v1, v2, v3);
void * t233 = f_depth_map(v8);
uint8_t t234 = f__show_ar(t233, INT64_C(1717855600), v4);
if (t234) {
void * t235 = f_sureness(v8);
uint8_t t236 = f__show_ar(t235, INT64_C(0), v5);
}
}
static inline uint8_t f__show_ar(void * v0, int64_t v1, void * v2) {
tn_arr * v3;
tn_arr * t237 = tn_arr_new(3, 4, 33554640);
((int32_t *)t237->p)[0] = 0;
((int32_t *)t237->p)[1] = 0;
((int32_t *)t237->p)[2] = 0;
v3 = t237;
uint8_t t238 = f_lock_api(v0, 0, v1, v3);
if ((!t238)) {
return 0;
}
void * t239 = f_pixels(v0, 0, 0);
int64_t t240 = (int64_t)0;
if (__builtin_expect((uint64_t)t240 >= (uint64_t)v3->len, 0)) tn_panic(1, 33554642, t240, v3->len);
int32_t t241 = ((int32_t *)v3->p)[t240];
int64_t t242 = (int64_t)1;
if (__builtin_expect((uint64_t)t242 >= (uint64_t)v3->len, 0)) tn_panic(1, 33554642, t242, v3->len);
int32_t t243 = ((int32_t *)v3->p)[t242];
int64_t t244 = (int64_t)2;
if (__builtin_expect((uint64_t)t244 >= (uint64_t)v3->len, 0)) tn_panic(1, 33554642, t244, v3->len);
int32_t t245 = ((int32_t *)v3->p)[t244];
((void (*)(void *, void *, int32_t, int32_t, int32_t))*(void **)v2)(v2, t239, t241, t243, t245);
f_unlock(v0);
return 1;
}
static void * f__none(void) {
void * t246 = f_no_planes();
return t246;
}
static S_2_Motor * f__no_motor(void) {
void * t247 = f_nil();
void * t248 = f_nil();
S_2_Motor * t249 = tn_alloc(sizeof(S_2_Motor));
t249->f0 = t247;
t249->f1 = t248;
t249->f2 = 0;
t249->f3 = (0.0f);
return t249;
}
static S_2_Pad * f__no_pad(void) {
void * t250 = f_nil();
S_2_Motor * t251 = f__no_motor();
S_2_Motor * t252 = f__no_motor();
S_2_Pad * t253 = tn_alloc(sizeof(S_2_Pad));
t253->f0 = t250;
t253->f1 = t251;
t253->f2 = t252;
return t253;
}
static void * f__event(float v0, float v1, double v2, double v3) {
void * v4;
void * t254 = f_list();
v4 = t254;
static const struct { int32_t len; char d[23]; } s255 = { 22, { 67,72,72,97,112,116,105,99,69,118,101,110,116,80,97,114,97,109,101,116,101,114,0 } };
void * t256 = f_cls(((tn_str *)&s255));
static const struct { int32_t len; char d[40]; } s257 = { 39, { 67,72,72,97,112,116,105,99,69,118,101,110,116,80,97,114,97,109,101,116,101,114,73,68,72,97,112,116,105,99,73,110,116,101,110,115,105,116,121,0 } };
void * t258 = f_constant(((tn_str *)&s257));
void * t259 = f_new_parameter(t256, t258, v0);
f_add_api(v4, t259);
static const struct { int32_t len; char d[23]; } s260 = { 22, { 67,72,72,97,112,116,105,99,69,118,101,110,116,80,97,114,97,109,101,116,101,114,0 } };
void * t261 = f_cls(((tn_str *)&s260));
static const struct { int32_t len; char d[40]; } s262 = { 39, { 67,72,72,97,112,116,105,99,69,118,101,110,116,80,97,114,97,109,101,116,101,114,73,68,72,97,112,116,105,99,83,104,97,114,112,110,101,115,115,0 } };
void * t263 = f_constant(((tn_str *)&s262));
void * t264 = f_new_parameter(t261, t263, v1);
f_add_api(v4, t264);
static const struct { int32_t len; char d[14]; } s265 = { 13, { 67,72,72,97,112,116,105,99,69,118,101,110,116,0 } };
void * t266 = f_cls(((tn_str *)&s265));
static const struct { int32_t len; char d[34]; } s267 = { 33, { 67,72,72,97,112,116,105,99,69,118,101,110,116,84,121,112,101,72,97,112,116,105,99,67,111,110,116,105,110,117,111,117,115,0 } };
void * t268 = f_constant(((tn_str *)&s267));
void * t269 = f_new_event(t266, t268, v4, v2, v3);
return t269;
}
static void * f__pattern(void * v0) {
static const struct { int32_t len; char d[16]; } s270 = { 15, { 67,72,72,97,112,116,105,99,80,97,116,116,101,114,110,0 } };
void * t271 = f_cls(((tn_str *)&s270));
void * t272 = f_list();
void * t273 = f__none();
void * t274 = f_new_pattern(t271, v0, t272, t273);
return t274;
}
static S_2_Motor * f__motor(void * v0, tn_str * v1) {
void * v2;
void * v3;
void * v4;
void * t275 = f_constant(v1);
void * t276 = f_engine_for(v0, t275);
v2 = t276;
f_set_only(v2, 1);
f_set_shutdown(v2, 0);
void * t277 = f__none();
uint8_t t278 = f_start_engine(v2, t277);
if ((!t278)) {
S_2_Motor * t279 = f__no_motor();
return t279;
}
void * t280 = f_list();
v3 = t280;
void * t281 = f__event((1.0f), (0.5f), (0.0), (30.0));
f_add_api(v3, t281);
void * t282 = f__pattern(v3);
void * t283 = f__none();
void * t284 = f_looped_player(v2, t282, t283);
v4 = t284;
f_set_loop(v4, 1);
S_2_Motor * t285 = tn_alloc(sizeof(S_2_Motor));
t285->f0 = v2;
t285->f1 = v4;
t285->f2 = 0;
t285->f3 = (0.0f);
return t285;
}
static S_2_Pad * f__open(void * v0) {
void * v1;
void * v2;
S_2_Pad * v3;
static const struct { int32_t len; char d[8]; } s286 = { 7, { 104,97,112,116,105,99,115,0 } };
void * t287 = f_send_objc(v0, ((tn_str *)&s286));
v1 = t287;
uint8_t t288 = f_is_nil(v1);
if (t288) {
S_2_Motor * t289 = f__no_motor();
S_2_Motor * t290 = f__no_motor();
S_2_Pad * t291 = tn_alloc(sizeof(S_2_Pad));
t291->f0 = v0;
t291->f1 = t289;
t291->f2 = t290;
return t291;
}
static const struct { int32_t len; char d[20]; } s292 = { 19, { 115,117,112,112,111,114,116,101,100,76,111,99,97,108,105,116,105,101,115,0 } };
void * t293 = f_send_objc(v1, ((tn_str *)&s292));
v2 = t293;
static const struct { int32_t len; char d[28]; } s294 = { 27, { 71,67,72,97,112,116,105,99,115,76,111,99,97,108,105,116,121,76,101,102,116,72,97,110,100,108,101,0 } };
void * t295 = f_constant(((tn_str *)&s294));
uint8_t t296 = f_contains(v2, t295);
uint8_t t297 = t296;
if (t297) {
static const struct { int32_t len; char d[29]; } s298 = { 28, { 71,67,72,97,112,116,105,99,115,76,111,99,97,108,105,116,121,82,105,103,104,116,72,97,110,100,108,101,0 } };
void * t299 = f_constant(((tn_str *)&s298));
uint8_t t300 = f_contains(v2, t299);
t297 = t300;
}
if (t297) {
static const struct { int32_t len; char d[28]; } s301 = { 27, { 71,67,72,97,112,116,105,99,115,76,111,99,97,108,105,116,121,76,101,102,116,72,97,110,100,108,101,0 } };
S_2_Motor * t302 = f__motor(v1, ((tn_str *)&s301));
static const struct { int32_t len; char d[29]; } s303 = { 28, { 71,67,72,97,112,116,105,99,115,76,111,99,97,108,105,116,121,82,105,103,104,116,72,97,110,100,108,101,0 } };
S_2_Motor * t304 = f__motor(v1, ((tn_str *)&s303));
S_2_Pad * t305 = tn_alloc(sizeof(S_2_Pad));
t305->f0 = v0;
t305->f1 = t302;
t305->f2 = t304;
v3 = t305;
S_2_Motor * t306 = v3->f1;
void * t307 = t306->f0;
uint8_t t308 = f_is_nil(t307);
uint8_t t309 = (!t308);
if (t309) {
S_2_Motor * t310 = v3->f2;
void * t311 = t310->f0;
uint8_t t312 = f_is_nil(t311);
t309 = (!t312);
}
if (t309) {
return v3;
}
}
static const struct { int32_t len; char d[25]; } s313 = { 24, { 71,67,72,97,112,116,105,99,115,76,111,99,97,108,105,116,121,68,101,102,97,117,108,116,0 } };
S_2_Motor * t314 = f__motor(v1, ((tn_str *)&s313));
S_2_Motor * t315 = f__no_motor();
S_2_Pad * t316 = tn_alloc(sizeof(S_2_Pad));
t316->f0 = v0;
t316->f1 = t314;
t316->f2 = t315;
return t316;
}
static inline uint8_t f__ready(S_2_Haptics * v0, int32_t v1) {
void * v2;
uint8_t t317 = (v1 < 0);
if (!t317) {
t317 = (v1 >= 4);
}
if (t317) {
return 0;
}
void * t318 = f_pads();
void * t319 = f_pad(t318, v1);
v2 = t319;
static const struct { int32_t len; char d[16]; } s320 = { 15, { 101,120,116,101,110,100,101,100,71,97,109,101,112,97,100,0 } };
void * t321 = f_send_objc(v2, ((tn_str *)&s320));
uint8_t t322 = f_is_nil(t321);
if (t322) {
tn_arr * t323 = v0->f0;
int64_t t324 = (int64_t)v1;
if (__builtin_expect((uint64_t)t324 >= (uint64_t)t323->len, 0)) tn_panic(1, 50331737, t324, t323->len);
S_2_Pad * t325 = ((S_2_Pad * *)t323->p)[t324];
void * t326 = t325->f0;
uint8_t t327 = f_is_nil(t326);
if ((!t327)) {
tn_arr * t328 = v0->f0;
int64_t t329 = (int64_t)v1;
S_2_Pad * t330 = f__no_pad();
if (__builtin_expect((uint64_t)t329 >= (uint64_t)t328->len, 0)) tn_panic(1, 50331737, t329, t328->len);
((S_2_Pad * *)t328->p)[t329] = t330;
}
return 0;
}
tn_arr * t331 = v0->f0;
int64_t t332 = (int64_t)v1;
if (__builtin_expect((uint64_t)t332 >= (uint64_t)t331->len, 0)) tn_panic(1, 50331740, t332, t331->len);
S_2_Pad * t333 = ((S_2_Pad * *)t331->p)[t332];
void * t334 = t333->f0;
int64_t t335 = f_key(t334);
int64_t t336 = f_key(v2);
if ((t335 != t336)) {
tn_arr * t337 = v0->f0;
int64_t t338 = (int64_t)v1;
S_2_Pad * t339 = f__open(v2);
if (__builtin_expect((uint64_t)t338 >= (uint64_t)t337->len, 0)) tn_panic(1, 50331740, t338, t337->len);
((S_2_Pad * *)t337->p)[t338] = t339;
}
tn_arr * t340 = v0->f0;
int64_t t341 = (int64_t)v1;
if (__builtin_expect((uint64_t)t341 >= (uint64_t)t340->len, 0)) tn_panic(1, 50331741, t341, t340->len);
S_2_Pad * t342 = ((S_2_Pad * *)t340->p)[t341];
S_2_Motor * t343 = t342->f1;
void * t344 = t343->f1;
uint8_t t345 = f_is_nil(t344);
return (!t345);
}
static void f__set(S_2_Motor * v0, float v1) {
void * v2;
char *mark = tn_mark();
tn_objc_pool();
void * t346 = v0->f1;
uint8_t t347 = f_is_nil(t346);
uint8_t t348 = t347;
if (!t348) {
float t349 = v0->f3;
float t350 = (v1 - t349);
float t351 = fabsf(t350);
t348 = (t351 < (0.005f));
}
if (t348) {
{ tn_release(mark); return; }
}
v0->f3 = v1;
if ((v1 <= (0.0f))) {
uint8_t t352 = v0->f2;
if (t352) {
void * t353 = v0->f1;
void * t354 = f__none();
uint8_t t355 = f_stop_player(t353, (0.0), t354);
}
v0->f2 = 0;
{ tn_release(mark); return; }
}
uint8_t t356 = v0->f2;
if ((!t356)) {
void * t357 = v0->f1;
void * t358 = f__none();
uint8_t t359 = f_play(t357, (0.0), t358);
v0->f2 = t359;
uint8_t t360 = v0->f2;
if ((!t360)) {
void * t361 = v0->f0;
void * t362 = f__none();
uint8_t t363 = f_start_engine(t361, t362);
void * t364 = v0->f1;
void * t365 = f__none();
uint8_t t366 = f_play(t364, (0.0), t365);
v0->f2 = t366;
}
}
uint8_t t367 = v0->f2;
if ((!t367)) {
{ tn_release(mark); return; }
}
void * t368 = f_list();
v2 = t368;
static const struct { int32_t len; char d[25]; } s369 = { 24, { 67,72,72,97,112,116,105,99,68,121,110,97,109,105,99,80,97,114,97,109,101,116,101,114,0 } };
void * t370 = f_cls(((tn_str *)&s369));
static const struct { int32_t len; char d[49]; } s371 = { 48, { 67,72,72,97,112,116,105,99,68,121,110,97,109,105,99,80,97,114,97,109,101,116,101,114,73,68,72,97,112,116,105,99,73,110,116,101,110,115,105,116,121,67,111,110,116,114,111,108,0 } };
void * t372 = f_constant(((tn_str *)&s371));
void * t373 = f_new_change(t370, t372, v1, (0.0));
f_add_api(v2, t373);
void * t374 = v0->f1;
void * t375 = f__none();
uint8_t t376 = f_change(t374, v2, (0.0), t375);
tn_release(mark);
}
static void f__motors(S_2_Haptics * v0, int32_t v1, float v2, float v3) {
float v4;
float v5;
uint8_t t377 = f__ready(v0, v1);
if ((!t377)) {
return;
}
float t378 = tn_min_f32((1.0f), v2);
float t379 = tn_max_f32((0.0f), t378);
v4 = t379;
float t380 = tn_min_f32((1.0f), v3);
float t381 = tn_max_f32((0.0f), t380);
v5 = t381;
tn_arr * t382 = v0->f0;
int64_t t383 = (int64_t)v1;
if (__builtin_expect((uint64_t)t383 >= (uint64_t)t382->len, 0)) tn_panic(1, 50331769, t383, t382->len);
S_2_Pad * t384 = ((S_2_Pad * *)t382->p)[t383];
S_2_Motor * t385 = t384->f2;
void * t386 = t385->f0;
uint8_t t387 = f_is_nil(t386);
if (t387) {
tn_arr * t388 = v0->f0;
int64_t t389 = (int64_t)v1;
if (__builtin_expect((uint64_t)t389 >= (uint64_t)t388->len, 0)) tn_panic(1, 50331770, t389, t388->len);
S_2_Pad * t390 = ((S_2_Pad * *)t388->p)[t389];
S_2_Motor * t391 = t390->f1;
float t392 = tn_max_f32(v4, v5);
f__set(t391, t392);
return;
}
tn_arr * t393 = v0->f0;
int64_t t394 = (int64_t)v1;
if (__builtin_expect((uint64_t)t394 >= (uint64_t)t393->len, 0)) tn_panic(1, 50331773, t394, t393->len);
S_2_Pad * t395 = ((S_2_Pad * *)t393->p)[t394];
S_2_Motor * t396 = t395->f1;
f__set(t396, v4);
tn_arr * t397 = v0->f0;
int64_t t398 = (int64_t)v1;
if (__builtin_expect((uint64_t)t398 >= (uint64_t)t397->len, 0)) tn_panic(1, 50331774, t398, t397->len);
S_2_Pad * t399 = ((S_2_Pad * *)t397->p)[t398];
S_2_Motor * t400 = t399->f2;
f__set(t400, v5);
}
static inline uint8_t f__phone(S_2_Haptics * v0) {
void * v1;
uint8_t t401 = v0->f2;
if (t401) {
void * t402 = v0->f1;
uint8_t t403 = f_is_nil(t402);
return (!t403);
}
v0->f2 = 1;
uint8_t t404 = f_is_desktop();
uint8_t t405 = t404;
if (!t405) {
static const struct { int32_t len; char d[15]; } s406 = { 14, { 67,72,72,97,112,116,105,99,69,110,103,105,110,101,0 } };
void * t407 = f_cls(((tn_str *)&s406));
static const struct { int32_t len; char d[24]; } s408 = { 23, { 99,97,112,97,98,105,108,105,116,105,101,115,70,111,114,72,97,114,100,119,97,114,101,0 } };
void * t409 = f_send_objc(t407, ((tn_str *)&s408));
uint8_t t410 = f_has_haptics(t409);
t405 = (!t410);
}
if (t405) {
return 0;
}
static const struct { int32_t len; char d[15]; } s411 = { 14, { 67,72,72,97,112,116,105,99,69,110,103,105,110,101,0 } };
void * t412 = f_cls(((tn_str *)&s411));
void * t413 = f__none();
void * t414 = f_new_engine(t412, t413);
v1 = t414;
f_set_only(v1, 1);
void * t415 = f__none();
uint8_t t416 = f_start_engine(v1, t415);
if ((!t416)) {
return 0;
}
v0->f1 = v1;
return 1;
}
static void f__add(S_2_Haptics * v0, float v1, float v2, float v3) {
double v4;
v4 = (((double)v1) / (1000.0));
if (((uint8_t)tn_lt_f32((0.0f), v2))) {
void * t417 = v0->f3;
uint8_t t418 = f_is_nil(t417);
if (t418) {
void * t419 = f_list();
v0->f3 = t419;
}
void * t420 = v0->f3;
double t421 = v0->f4;
void * t422 = f__event(v2, v3, t421, v4);
f_add_api(t420, t422);
}
double t423 = v0->f4;
v0->f4 = (t423 + v4);
}
static void f__play(S_2_Haptics * v0) {
void * v1;
void * t424 = v0->f3;
v1 = t424;
void * t425 = f_nil();
v0->f3 = t425;
v0->f4 = (0.0);
void * t426 = v0->f1;
uint8_t t427 = f_is_nil(t426);
uint8_t t428 = t427;
if (!t428) {
uint8_t t429 = f_is_nil(v1);
t428 = t429;
}
if (t428) {
return;
}
void * t430 = v0->f1;
void * t431 = f__none();
uint8_t t432 = f_start_engine(t430, t431);
void * t433 = v0->f1;
void * t434 = f__pattern(v1);
void * t435 = f__none();
void * t436 = f_player_of(t433, t434, t435);
void * t437 = f__none();
uint8_t t438 = f_play(t436, (0.0), t437);
}
static void * f_open(void) {
void * v0;
S_2_Haptics * v1;
int32_t v2;
int32_t v3;
float v4;
float v5;
float v6;
void * t439 = f_nil();
v0 = t439;
S_2_Pad * t440 = f__no_pad();
S_2_Pad * t441 = f__no_pad();
S_2_Pad * t442 = f__no_pad();
S_2_Pad * t443 = f__no_pad();
tn_arr * t444 = tn_arr_new(4, 8, 50331809);
((S_2_Pad * *)t444->p)[0] = t440;
((S_2_Pad * *)t444->p)[1] = t441;
((S_2_Pad * *)t444->p)[2] = t442;
((S_2_Pad * *)t444->p)[3] = t443;
S_2_Haptics * t445 = tn_alloc(sizeof(S_2_Haptics));
t445->f0 = t444;
t445->f1 = v0;
t445->f2 = 0;
t445->f3 = v0;
t445->f4 = (0.0);
v1 = t445;
void * t446 = tn_alloc(16);
*(void **)t446 = (void *)f_open_lambda;
*(S_2_Haptics * *)((char *)t446 + 8) = v1;
return t446;
}
static inline int32_t f__do(S_2_Haptics * v0, int32_t v1, int32_t v2, float v3, float v4, float v5) {
int32_t t447 = v1;
switch (t447) {
case INT64_C(0):
{
uint8_t t448 = f__ready(v0, v2);
if ((!t448)) {
return 0;
}
int32_t t449;
tn_arr * t450 = v0->f0;
int64_t t451 = (int64_t)v2;
if (__builtin_expect((uint64_t)t451 >= (uint64_t)t450->len, 0)) tn_panic(1, 50331817, t451, t450->len);
S_2_Pad * t452 = ((S_2_Pad * *)t450->p)[t451];
S_2_Motor * t453 = t452->f2;
void * t454 = t453->f0;
uint8_t t455 = f_is_nil(t454);
uint8_t t456 = t455;
switch (t456) {
case INT64_C(1):
{
t449 = 1;
break;
}
default: {
t449 = 2;
break;
}
}
return t449;
break;
}
case INT64_C(1):
{
int32_t t457;
uint8_t t458 = f__phone(v0);
uint8_t t459 = t458;
switch (t459) {
case INT64_C(1):
{
t457 = 1;
break;
}
default: {
t457 = 0;
break;
}
}
return t457;
break;
}
case INT64_C(2):
{
f__motors(v0, v2, v3, v4);
break;
}
case INT64_C(3):
{
uint8_t t460 = f__phone(v0);
if (t460) {
f__add(v0, v3, v4, v5);
}
break;
}
case INT64_C(4):
{
f__play(v0);
break;
}
default: {
void * t461 = v0->f1;
uint8_t t462 = f_is_nil(t461);
if ((!t462)) {
void * t463 = v0->f1;
void * t464 = f_nil();
f_end_engine(t463, t464);
}
break;
}
}
return 0;
}
static inline int64_t f__call(void * v0) {
char *mark = tn_mark();
tn_objc_pool();
void * t465 = f_note(v0);
int64_t t466 = f_as_number(t465);
int64_t t467 = t466;
tn_release(mark); return t467;
}
static void f__redirect(void * v0, void * v1, void * v2, void * v3, void * v4, void * v5) {
int64_t t468;
int64_t t469 = f__call(v2);
uint8_t t470 = f_http_redirects(t469);
uint8_t t471 = t470;
switch (t471) {
case INT64_C(1):
{
int64_t t472 = f_key(v4);
t468 = t472;
break;
}
default: {
t468 = INT64_C(0);
break;
}
}
f_answer(v5, t468);
}
static void f__response(void * v0, void * v1, void * v2, void * v3, void * v4) {
int64_t v5;
uint8_t v6;
void * v7;
void * v8;
int32_t v9;
void * v10;
tn_str * v11;
tn_str * v12;
char *mark = tn_mark();
tn_objc_pool();
int64_t t473 = f__call(v2);
v5 = t473;
static const struct { int32_t len; char d[18]; } s474 = { 17, { 78,83,72,84,84,80,85,82,76,82,101,115,112,111,110,115,101,0 } };
uint8_t t475 = f_is_a(v3, ((tn_str *)&s474));
v6 = t475;
int32_t t476;
uint8_t t477 = v6;
switch (t477) {
case INT64_C(1):
{
int64_t t478 = f_status(v3);
if (__builtin_expect((int32_t)t478 != t478, 0)) tn_panic(17, 67108883, t478, 4);
t476 = ((int32_t)t478);
break;
}
default: {
t476 = 0;
break;
}
}
int64_t t479 = f_expected(v3);
uint8_t t480 = f_http_accepts(v5, t476, t479);
if ((!t480)) {
f_answer(v4, INT64_C(0));
{ tn_release(mark); return; }
}
if (v6) {
static const struct { int32_t len; char d[16]; } s481 = { 15, { 97,108,108,72,101,97,100,101,114,70,105,101,108,100,115,0 } };
void * t482 = f_send_objc(v3, ((tn_str *)&s481));
v7 = t482;
static const struct { int32_t len; char d[8]; } s483 = { 7, { 97,108,108,75,101,121,115,0 } };
void * t484 = f_send_objc(v7, ((tn_str *)&s483));
v8 = t484;
int64_t t485 = f_count(v8);
if (__builtin_expect((int32_t)t485 != t485, 0)) tn_panic(17, 67108890, t485, 4);
int32_t t486 = ((int32_t)t485);
void *op487 = tn_objc_loop(); int64_t oc487 = 0;
char *m487 = tn_mark();
{
for (v9 = 0; v9 < t486; v9++) { tn_release(m487); tn_objc_round(op487, &oc487);
void * t489 = f_at(v8, ((int64_t)v9));
v10 = t489;
tn_str * t490 = f_describe(v10);
v11 = t490;
void * t491 = f_header(v7, v10);
tn_str * t492 = f_describe(t491);
v12 = t492;
int32_t t493 = v11->len;
int32_t t494 = v12->len;
f_http_header(v5, v11, ((int64_t)t493), v12, ((int64_t)t494));
}
tn_release(m487); tn_objc_round(op487, &oc487);
}

}
f_answer(v4, INT64_C(1));
tn_release(mark);
}
static void f__data_http(void * v0, void * v1, void * v2, void * v3) {
int64_t t495 = f__call(v2);
void * t496 = f_bytes(v3);
int64_t t497 = f_length(v3);
uint8_t t498 = f_http_body(t495, t496, t497);
if ((!t498)) {
f_cancel_api(v2);
}
}
static void f__ended(void * v0, void * v1, void * v2, void * v3) {
tn_str * v4;
char *mark = tn_mark();
tn_objc_pool();
tn_str * t499;
uint8_t t500 = f_is_nil(v3);
uint8_t t501 = t500;
switch (t501) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s502 = { 0, { 0 } };
t499 = ((tn_str *)&s502);
break;
}
default: {
static const struct { int32_t len; char d[21]; } s503 = { 20, { 108,111,99,97,108,105,122,101,100,68,101,115,99,114,105,112,116,105,111,110,0 } };
void * t504 = f_send_objc(v3, ((tn_str *)&s503));
tn_str * t505 = f_text(t504);
t499 = t505;
break;
}
}
v4 = t499;
int64_t t506 = f__call(v2);
int64_t t507;
uint8_t t508 = f_is_nil(v3);
uint8_t t509 = t508;
switch (t509) {
case INT64_C(1):
{
t507 = INT64_C(0);
break;
}
default: {
int64_t t510 = f_error_code(v3);
t507 = t510;
break;
}
}
int32_t t511 = v4->len;
f_http_ended(t506, t507, v4, ((int64_t)t511));
tn_release(mark);
}
static inline void * f__block_redirect(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void * f__block_response(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void * f__block_four(void * v0) { return x_fdg_objc_block_p_p(v0); }
static void * f_start_http(void * v0) {
void * v1;
void * v2;
void * v3;
void * v4;
void * v5;
void * v6;
void * v7;
void * v8;
void * v9;
void * v10;
void * v11;
void * v12;
void * v13;
void * v14;
void * v15;
void * v16;
void * v17;
void * v18;
void * v19;
void * v20;
void * v21;
f_set_http(v0);
void * t512;
static const struct { int32_t len; char d[9]; } s513 = { 8, { 78,83,79,98,106,101,99,116,0 } };
static const struct { int32_t len; char d[9]; } s514 = { 8, { 78,101,109,105,72,116,116,112,0 } };
static const struct { int32_t len; char d[25]; } s515 = { 24, { 78,83,85,82,76,83,101,115,115,105,111,110,68,97,116,97,68,101,108,101,103,97,116,101,0 } };
tn_arr * t516 = tn_arr_new(1, 8, 67108916);
((tn_str * *)t516->p)[0] = ((tn_str *)&s515);
tn_enum * t517 = f_subclass(((tn_str *)&s513), ((tn_str *)&s514), t516);
tn_enum * t518 = t517;
switch (t518->tag) {
case INT64_C(0):
{
v1 = ((V0_0 *)t518)->f0;
t512 = v1;
break;
}
case INT64_C(1):
{
void * t519 = f_nil();
t512 = t519;
break;
}
default: __builtin_unreachable();
}
v2 = t512;
static const struct { int32_t len; char d[73]; } s520 = { 72, { 85,82,76,83,101,115,115,105,111,110,58,116,97,115,107,58,119,105,108,108,80,101,114,102,111,114,109,72,84,84,80,82,101,100,105,114,101,99,116,105,111,110,58,110,101,119,82,101,113,117,101,115,116,58,99,111,109,112,108,101,116,105,111,110,72,97,110,100,108,101,114,58,0 } };
static const struct { int32_t len; char d[10]; } s521 = { 9, { 118,64,58,64,64,64,64,64,63,0 } };
static void *const k522 = (void *)f_start_lambda_http;
void * t523 = f__block_redirect(((void *)&k522));
void * t524 = f_take(t523);
uint8_t t525 = f_method(v2, ((tn_str *)&s520), ((tn_str *)&s521), t524);
static const struct { int32_t len; char d[58]; } s526 = { 57, { 85,82,76,83,101,115,115,105,111,110,58,100,97,116,97,84,97,115,107,58,100,105,100,82,101,99,101,105,118,101,82,101,115,112,111,110,115,101,58,99,111,109,112,108,101,116,105,111,110,72,97,110,100,108,101,114,58,0 } };
static const struct { int32_t len; char d[9]; } s527 = { 8, { 118,64,58,64,64,64,64,63,0 } };
static void *const k528 = (void *)f_start_lambda_http_567;
void * t529 = f__block_response(((void *)&k528));
void * t530 = f_take(t529);
uint8_t t531 = f_method(v2, ((tn_str *)&s526), ((tn_str *)&s527), t530);
static const struct { int32_t len; char d[36]; } s532 = { 35, { 85,82,76,83,101,115,115,105,111,110,58,100,97,116,97,84,97,115,107,58,100,105,100,82,101,99,101,105,118,101,68,97,116,97,58,0 } };
static const struct { int32_t len; char d[7]; } s533 = { 6, { 118,64,58,64,64,64,0 } };
static void *const k534 = (void *)f_start_lambda_http_568;
void * t535 = f__block_four(((void *)&k534));
void * t536 = f_take(t535);
uint8_t t537 = f_method(v2, ((tn_str *)&s532), ((tn_str *)&s533), t536);
static const struct { int32_t len; char d[38]; } s538 = { 37, { 85,82,76,83,101,115,115,105,111,110,58,116,97,115,107,58,100,105,100,67,111,109,112,108,101,116,101,87,105,116,104,69,114,114,111,114,58,0 } };
static const struct { int32_t len; char d[7]; } s539 = { 6, { 118,64,58,64,64,64,0 } };
static void *const k540 = (void *)f_start_lambda_http_569;
void * t541 = f__block_four(((void *)&k540));
void * t542 = f_take(t541);
uint8_t t543 = f_method(v2, ((tn_str *)&s538), ((tn_str *)&s539), t542);
f_register_objc(v2);
static const struct { int32_t len; char d[9]; } s544 = { 8, { 78,101,109,105,72,116,116,112,0 } };
void * t545 = f_new(((tn_str *)&s544));
void * t546 = f_lend(t545);
return t546;
}
static void * f_common(void * v0) {
char *mark = tn_mark();
tn_objc_pool();
static const struct { int32_t len; char d[26]; } s547 = { 25, { 78,83,85,82,76,83,101,115,115,105,111,110,67,111,110,102,105,103,117,114,97,116,105,111,110,0 } };
void * t548 = f_cls(((tn_str *)&s547));
static const struct { int32_t len; char d[28]; } s549 = { 27, { 100,101,102,97,117,108,116,83,101,115,115,105,111,110,67,111,110,102,105,103,117,114,97,116,105,111,110,0 } };
void * t550 = f_send_objc(t548, ((tn_str *)&s549));
void * t551 = f_borrow(v0);
void * t552 = f_nil();
void * t553 = f_session(t550, t551, t552);
void * t554 = f_lend(t553);
void * t555 = t554;
tn_release(mark); return t555;
}
static void * f_send_http(void * v0, void * v1, int64_t v2, tn_str * v3, tn_str * v4, tn_arr * v5, void * v6, int64_t v7, double v8, uint8_t v9) {
void * v10;
void * v11;
int32_t v12;
void * v13;
void * v14;
void * v15;
void * v16;
char *mark = tn_mark();
tn_objc_pool();
void * t556 = f_nsstr(v3);
void * t557 = f_url(t556);
v10 = t557;
uint8_t t558 = f_is_nil(v10);
if (t558) {
void * t559 = f_no_planes();
void * t560 = t559;
tn_release(mark); return t560;
}
void * t561 = f_request(v10, INT64_C(1), v8);
v11 = t561;
void * t562 = f_nsstr(v4);
f_set_method(v11, t562);
int32_t t563 = v5->len;
int32_t t564 = (t563 / 2);
int64_t l565 = v5->len; void *d565 = (void *)v5->p;
void *op566 = tn_objc_loop(); int64_t oc566 = 0;
char *m566 = tn_mark();
int64_t t567 = INT64_C(0) * 2;
int64_t t568 = 1;
int64_t t569 = t567 + t568;
int64_t t570 = INT64_C(0) * 2;
if (tn_fits(t569, (int64_t)(0) * 2, ((int64_t)(t564) - 1) * 2 + 1, l565) && tn_fits(t570, (int64_t)(0) * 2, ((int64_t)(t564) - 1) * 2 + 1, l565)) {
for (v12 = 0; v12 < t564; v12++) { tn_release(m566); tn_objc_round(op566, &oc566);
tn_str * t572 = ((tn_str * *)d565)[(((int64_t)2 * (int64_t)v12) + (int64_t)1)];
void * t573 = f_nsstr(t572);
tn_str * t574 = ((tn_str * *)d565)[((int64_t)2 * (int64_t)v12)];
void * t575 = f_nsstr(t574);
f_set_header(v11, t573, t575);
}
} else {
for (v12 = 0; v12 < t564; v12++) { tn_release(m566); tn_objc_round(op566, &oc566);
int64_t t577 = (((int64_t)2 * (int64_t)v12) + (int64_t)1);
if (__builtin_expect((uint64_t)t577 >= (uint64_t)l565, 0)) tn_panic(1, 67108937, t577, l565);
tn_str * t578 = ((tn_str * *)d565)[t577];
void * t579 = f_nsstr(t578);
int64_t t580 = ((int64_t)2 * (int64_t)v12);
if (__builtin_expect((uint64_t)t580 >= (uint64_t)l565, 0)) tn_panic(1, 67108937, t580, l565);
tn_str * t581 = ((tn_str * *)d565)[t580];
void * t582 = f_nsstr(t581);
f_set_header(v11, t579, t582);
}
tn_release(m566); tn_objc_round(op566, &oc566);
}

if ((v7 > INT64_C(0))) {
void * t583 = f_data(v6, v7);
f_set_body(v11, t583);
}
void * t584 = f_borrow(v1);
v13 = t584;
if (v9) {
static const struct { int32_t len; char d[26]; } s585 = { 25, { 78,83,85,82,76,83,101,115,115,105,111,110,67,111,110,102,105,103,117,114,97,116,105,111,110,0 } };
void * t586 = f_cls(((tn_str *)&s585));
static const struct { int32_t len; char d[30]; } s587 = { 29, { 101,112,104,101,109,101,114,97,108,83,101,115,115,105,111,110,67,111,110,102,105,103,117,114,97,116,105,111,110,0 } };
void * t588 = f_send_objc(t586, ((tn_str *)&s587));
v14 = t588;
f_set_cookies(v14, 0);
void * t589 = f_nil();
f_set_credentials(v14, t589);
void * t590 = f_nil();
f_set_cache(v14, t590);
f_set_most_time(v14, v8);
void * t591 = f_borrow(v0);
void * t592 = f_nil();
void * t593 = f_session(v14, t591, t592);
v13 = t593;
}
void * t594 = f_data_task(v13, v11);
v15 = t594;
tn_str * t595 = tn_str_int(v2);
void * t596 = f_nsstr(t595);
f_set_note(v15, t596);
void * t597 = f_lend(v15);
v16 = t597;
static const struct { int32_t len; char d[7]; } s598 = { 6, { 114,101,115,117,109,101,0 } };
void * t599 = f_send_objc(v15, ((tn_str *)&s598));
if (v9) {
static const struct { int32_t len; char d[25]; } s600 = { 24, { 102,105,110,105,115,104,84,97,115,107,115,65,110,100,73,110,118,97,108,105,100,97,116,101,0 } };
void * t601 = f_send_objc(v13, ((tn_str *)&s600));
}
void * t602 = v16;
tn_release(mark); return t602;
}
static void f_cancel_http(void * v0) {
char *mark = tn_mark();
tn_objc_pool();
void * t603 = f_borrow(v0);
f_cancel_api(t603);
tn_release(mark);
}
static void f_release_http(void * v0) {
f_release_objc(v0);
}
static inline uint8_t f__truth(S_4_Mac * v0, int32_t v1) {
tn_arr * t604 = v0->f1;
int64_t t605 = (int64_t)v1;
if (__builtin_expect((uint64_t)t605 >= (uint64_t)t604->len, 0)) tn_panic(1, 83886158, t605, t604->len);
double t606 = ((double *)t604->p)[t605];
return (t606 != (0.0));
}
static void f__measure(S_4_Mac * v0, void * v1) {
S_8_Rect v2;
void * v3;
double v4;
S_8_Rect t607 = f_bounds(v1);
v2 = t607;
void * t608 = f_window_of(v1);
v3 = t608;
double t609;
uint8_t t610 = f_is_nil(v3);
uint8_t t611 = t610;
if (!t611) {
uint8_t t612 = f__truth(v0, 8);
t611 = (!t612);
}
uint8_t t613 = t611;
switch (t613) {
case INT64_C(1):
{
t609 = (1.0);
break;
}
default: {
double t614 = f_scale_of(v3);
t609 = t614;
break;
}
}
v4 = t609;
S_4_Host * t615 = v0->f0;
void * t616 = t615->f3;
double t617 = v2.f2;
double t618 = v2.f3;
((void (*)(void *, double, double, double))*(void **)t616)(t616, t617, t618, v4);
void * t619 = f_layer_of(v1);
f_set_layer_scale(t619, v4);
}
static inline S_8_Pair f__point(void * v0, void * v1) {
char *mark = tn_mark();
tn_objc_pool();
S_8_Pair t620 = f_place_of(v1);
double t621 = t620.f0;
S_8_Pair t622 = f_place_of(v1);
double t623 = t622.f1;
void * t624 = f_nil();
S_8_Pair t625 = f_place_in(v0, t621, t623, t624);
S_8_Pair t626 = t625;
tn_release(mark); return t626;
}
static void f__mouse(S_4_Mac * v0, void * v1, void * v2, int32_t v3, int32_t v4) {
S_8_Pair v5;
S_8_Pair t627 = f__point(v1, v2);
v5 = t627;
S_4_Host * t628 = v0->f0;
void * t629 = t628->f4;
double t630 = v5.f0;
double t631 = v5.f1;
double t632 = f_delta_x(v2);
double t633 = f_delta_y(v2);
int64_t t634 = f_flags(v2);
int32_t t635 = f_modifiers(t634);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)t629)(t629, v3, ((float)t630), ((float)t631), ((float)t632), ((float)t633), ((int64_t)v4), t635);
}
static void f__wheel(S_4_Mac * v0, void * v1, void * v2) {
S_8_Pair v3;
float v4;
S_8_Pair t636 = f__point(v1, v2);
v3 = t636;
double t637;
uint8_t t638 = f_is_precise(v2);
uint8_t t639 = t638;
switch (t639) {
case INT64_C(1):
{
t637 = (0.1);
break;
}
default: {
t637 = (1.0);
break;
}
}
v4 = ((float)t637);
S_4_Host * t640 = v0->f0;
void * t641 = t640->f4;
double t642 = v3.f0;
double t643 = v3.f1;
double t644 = f_scroll_x(v2);
double t645 = f_scroll_y(v2);
int64_t t646 = f_flags(v2);
int32_t t647 = f_modifiers(t646);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)t641)(t641, 3, ((float)t642), ((float)t643), (((float)t644) * v4), (((float)t645) * v4), INT64_C(0), t647);
}
static void f__pinch(S_4_Mac * v0, void * v1, void * v2) {
S_8_Pair v3;
S_8_Pair t648 = f__point(v1, v2);
v3 = t648;
S_4_Host * t649 = v0->f0;
void * t650 = t649->f4;
double t651 = v3.f0;
double t652 = v3.f1;
double t653 = f_magnification(v2);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)t650)(t650, 3, ((float)t651), ((float)t652), (0.0f), (((float)t653) * (10.0f)), INT64_C(0), 0);
}
static void f__key(S_4_Mac * v0, void * v1, int32_t v2) {
int64_t v3;
int32_t v4;
void * v5;
int32_t v6;
int32_t v7;
int64_t t654 = f_flags(v1);
v3 = t654;
int32_t t655;
uint8_t t656 = (v2 == 4);
if (t656) {
uint8_t t657 = f_is_repeat(v1);
t656 = t657;
}
uint8_t t658 = t656;
switch (t658) {
case INT64_C(1):
{
t655 = 256;
break;
}
default: {
t655 = 0;
break;
}
}
v4 = t655;
S_4_Host * t659 = v0->f0;
void * t660 = t659->f4;
int32_t t661 = f_key_code(v1);
int32_t t662 = f_modifiers(v3);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)t660)(t660, v2, (0.0f), (0.0f), (0.0f), (0.0f), ((int64_t)t661), (t662 | v4));
uint8_t t663 = (v2 != 4);
if (!t663) {
t663 = ((v3 & INT64_C(1048576)) != INT64_C(0));
}
if (t663) {
return;
}
void * t664 = f_characters(v1);
v5 = t664;
int64_t t665 = f_length(v5);
if (__builtin_expect((int32_t)t665 != t665, 0)) tn_panic(17, 83886194, t665, 4);
int32_t t666 = ((int32_t)t665);
{
for (v6 = 0; v6 < t666; v6++) { 
int32_t t668 = f_unit(v5, ((int64_t)v6));
v7 = t668;
uint8_t t669 = (v7 < 32);
if (!t669) {
t669 = (v7 == 127);
}
uint8_t t670 = t669;
if (!t670) {
uint8_t t671 = (v7 >= 63232);
if (t671) {
t671 = (v7 <= 63743);
}
t670 = t671;
}
if (t670) {
continue;
}
S_4_Host * t672 = v0->f0;
void * t673 = t672->f4;
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)t673)(t673, 6, (0.0f), (0.0f), (0.0f), (0.0f), ((int64_t)v7), 0);
}

}

}
static void f__modifier(S_4_Mac * v0, void * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t t674 = f_key_code(v1);
v2 = t674;
int64_t t675 = f_flags(v1);
int32_t t676 = f_modifiers(t675);
v3 = t676;
int32_t t677;
int32_t t678 = v2;
switch (t678) {
case INT64_C(56):
case INT64_C(60):
{
t677 = 1;
break;
}
case INT64_C(59):
case INT64_C(62):
{
t677 = 2;
break;
}
case INT64_C(58):
case INT64_C(61):
{
t677 = 4;
break;
}
case INT64_C(55):
case INT64_C(54):
{
t677 = 8;
break;
}
default: {
t677 = 0;
break;
}
}
v4 = t677;
if ((v4 != 0)) {
S_4_Host * t679 = v0->f0;
void * t680 = t679->f4;
int32_t t681;
uint8_t t682 = ((v3 & v4) != 0);
switch (t682) {
case INT64_C(1):
{
t681 = 4;
break;
}
default: {
t681 = 5;
break;
}
}
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)t680)(t680, t681, (0.0f), (0.0f), (0.0f), (0.0f), ((int64_t)v2), v3);
}
}
static void * f__cursor_name(void) {
static const struct { int32_t len; char d[11]; } s684 = { 10, { 110,101,109,105,67,117,114,115,111,114,0 } };
static void *sel683;
if (!sel683) sel683 = f_objc_sel_literal(((tn_str *)&s684));
return sel683;
}
static void f__cursors(S_4_Mac * v0, void * v1) {
void * v2;
S_8_Rect v3;
char *mark = tn_mark();
tn_objc_pool();
void * t685 = v0->f8;
static const struct { int32_t len; char d[17]; } s687 = { 16, { 114,101,115,101,116,67,117,114,115,111,114,82,101,99,116,115,0 } };
static void *sel686;
if (!sel686) sel686 = f_objc_sel_literal(((tn_str *)&s687));
f_above(v1, t685, sel686);
void * t688 = f__cursor_name();
void * t689 = f_attached(v1, t688);
v2 = t689;
uint8_t t690 = f_is_nil(v2);
if (t690) {
{ tn_release(mark); return; }
}
S_8_Rect t691 = f_bounds(v1);
v3 = t691;
double t692 = v3.f0;
double t693 = v3.f1;
double t694 = v3.f2;
double t695 = v3.f3;
f_add_cursor_area(v1, t692, t693, t694, t695, v2);
tn_release(mark);
}
static void f__resize(S_4_Mac * v0, void * v1, double v2, double v3) {
void * t696 = v0->f8;
static const struct { int32_t len; char d[14]; } s698 = { 13, { 115,101,116,70,114,97,109,101,83,105,122,101,58,0 } };
static void *sel697;
if (!sel697) sel697 = f_objc_sel_literal(((tn_str *)&s698));
f_above_pair(v1, t696, sel697, v2, v3);
f__measure(v0, v1);
S_4_Host * t699 = v0->f0;
void * t700 = t699->f4;
f_simple(t700, 11);
}
static inline void * f__with_size(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline uint8_t f__yes_mac(void * v0) {
return 1;
}
static void f__on_mac(void * v0, tn_str * v1, void * v2) {
static const struct { int32_t len; char d[5]; } s701 = { 4, { 118,64,58,64,0 } };
void * t702 = f_block2(v2);
uint8_t t703 = f_method(v0, v1, ((tn_str *)&s701), t702);
}
static inline S_8_Pair f__beyond(double v0, double v1) {
void * v2;
double v3;
double v4;
int32_t v5;
S_8_Rect v6;
char *mark = tn_mark();
tn_objc_pool();
static const struct { int32_t len; char d[9]; } s704 = { 8, { 78,83,83,99,114,101,101,110,0 } };
void * t705 = f_cls(((tn_str *)&s704));
static const struct { int32_t len; char d[8]; } s706 = { 7, { 115,99,114,101,101,110,115,0 } };
void * t707 = f_send_objc(t705, ((tn_str *)&s706));
v2 = t707;
v3 = (0.0);
v4 = (0.0);
int64_t t708 = f_count(v2);
if (__builtin_expect((int32_t)t708 != t708, 0)) tn_panic(17, 83886244, t708, 4);
int32_t t709 = ((int32_t)t708);
void *op710 = tn_objc_loop(); int64_t oc710 = 0;
char *m710 = tn_mark();
{
for (v5 = 0; v5 < t709; v5++) { tn_release(m710); tn_objc_round(op710, &oc710);
void * t712 = f_at(v2, ((int64_t)v5));
S_8_Rect t713 = f_frame(t712);
v6 = t713;
double t714 = v6.f0;
double t715 = tn_min_f64(v3, t714);
v3 = t715;
double t716 = v6.f1;
double t717 = tn_min_f64(v4, t716);
v4 = t717;
}
tn_release(m710); tn_objc_round(op710, &oc710);
}

S_8_Pair t718 = ((S_8_Pair){ .f0 = ((v3 - v0) - (4000.0)), .f1 = ((v4 - v1) - (4000.0)) });
tn_release(mark); return t718;
}
static void * f__hidden_class(void) {
void * v0;
void * v1;
tn_str * v2;
void * v3;
void * t719;
static const struct { int32_t len; char d[9]; } s720 = { 8, { 78,83,87,105,110,100,111,119,0 } };
static const struct { int32_t len; char d[21]; } s721 = { 20, { 78,101,109,105,66,97,99,107,103,114,111,117,110,100,87,105,110,100,111,119,0 } };
tn_arr * t722 = tn_arr_new(0, 8, 83886254);
tn_enum * t723 = f_subclass(((tn_str *)&s720), ((tn_str *)&s721), t722);
tn_enum * t724 = t723;
switch (t724->tag) {
case INT64_C(0):
{
v0 = ((V0_0 *)t724)->f0;
t719 = v0;
break;
}
case INT64_C(1):
{
void * t725 = f_nil();
t719 = t725;
break;
}
default: __builtin_unreachable();
}
v1 = t719;
f_keep_place(v1);
static const struct { int32_t len; char d[19]; } s726 = { 18, { 99,97,110,66,101,99,111,109,101,75,101,121,87,105,110,100,111,119,0 } };
static const struct { int32_t len; char d[20]; } s727 = { 19, { 99,97,110,66,101,99,111,109,101,77,97,105,110,87,105,110,100,111,119,0 } };
tn_arr * t728 = tn_arr_new(2, 8, 83886256);
((tn_str * *)t728->p)[0] = ((tn_str *)&s726);
((tn_str * *)t728->p)[1] = ((tn_str *)&s727);
tn_arr * t729 = t728;
int32_t t730 = t729->len;
for (int64_t it729 = 0; it729 < t730; it729++) { 
v2 = ((tn_str * *)t729->p)[it729];
static const struct { int32_t len; char d[4]; } s732 = { 3, { 99,64,58,0 } };
static void *const k733 = (void *)f__hidden_class_lambda;
void * t734 = f_block1_bool(((void *)&k733));
uint8_t t735 = f_method(v1, v2, ((tn_str *)&s732), t734);
}


f_register_objc(v1);
return v1;
}
static void f__start(S_4_Mac * v0, void * v1) {
int32_t v2;
tn_arr * v3;
uint8_t v4;
int32_t v5;
void * v6;
void * v7;
void * v8;
S_8_Rect v9;
S_8_Pair v10;
S_4_Host * t736 = v0->f0;
void * t737 = t736->f0;
((void (*)(void *))*(void **)t737)(t737);
{
for (v2 = 0; v2 < 14; v2++) { 
tn_arr * t739 = v0->f1;
S_4_Host * t740 = v0->f0;
void * t741 = t740->f1;
double t742 = ((double (*)(void *, int32_t))*(void **)t741)(t741, v2);
if (__builtin_expect(t739->len == t739->cap, 0)) tn_grow(t739, 8);
((double *)t739->p)[t739->len++] = t742;
}

}

tn_arr * t743 = v0->f1;
v3 = t743;
int64_t t744 = (int64_t)6;
if (__builtin_expect((uint64_t)t744 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886265, t744, v3->len);
double t745 = ((double *)v3->p)[t744];
v4 = (t745 == (2.0));
int32_t t746;
uint8_t t747 = f__truth(v0, 4);
uint8_t t748 = t747;
if (!t748) {
t748 = v4;
}
uint8_t t749 = t748;
switch (t749) {
case INT64_C(1):
{
t746 = 8;
break;
}
default: {
t746 = 0;
break;
}
}
v5 = (((1 | 2) | 4) | t746);
void * t750;
int32_t t751 = v0->f2;
uint8_t t752 = (t751 == 2);
switch (t752) {
case INT64_C(1):
{
void * t753 = f__hidden_class();
t750 = t753;
break;
}
default: {
static const struct { int32_t len; char d[9]; } s754 = { 8, { 78,83,87,105,110,100,111,119,0 } };
void * t755 = f_cls(((tn_str *)&s754));
t750 = t755;
break;
}
}
v6 = t750;
int64_t t756 = (int64_t)0;
if (__builtin_expect((uint64_t)t756 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886268, t756, v3->len);
double t757 = ((double *)v3->p)[t756];
int64_t t758 = (int64_t)1;
if (__builtin_expect((uint64_t)t758 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886268, t758, v3->len);
double t759 = ((double *)v3->p)[t758];
void * t760 = f_new_window(v6, (0.0), (0.0), t757, t759, ((int64_t)v5), INT64_C(2), 0);
v7 = t760;
v0->f4 = v7;
int64_t t761 = (int64_t)2;
if (__builtin_expect((uint64_t)t761 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886270, t761, v3->len);
double t762 = ((double *)v3->p)[t761];
uint8_t t763 = ((uint8_t)tn_lt_f64((0.0), t762));
if (!t763) {
int64_t t764 = (int64_t)3;
if (__builtin_expect((uint64_t)t764 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886270, t764, v3->len);
double t765 = ((double *)v3->p)[t764];
t763 = ((uint8_t)tn_lt_f64((0.0), t765));
}
if (t763) {
int64_t t766 = (int64_t)2;
if (__builtin_expect((uint64_t)t766 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886270, t766, v3->len);
double t767 = ((double *)v3->p)[t766];
double t768 = tn_max_f64(t767, (1.0));
int64_t t769 = (int64_t)3;
if (__builtin_expect((uint64_t)t769 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886270, t769, v3->len);
double t770 = ((double *)v3->p)[t769];
double t771 = tn_max_f64(t770, (1.0));
f_set_least_size(v7, t768, t771);
}
uint8_t t772 = f__truth(v0, 5);
uint8_t t773 = t772;
if (t773) {
uint8_t t774 = f__truth(v0, 4);
t773 = t774;
}
if (t773) {
int64_t t775 = (int64_t)0;
if (__builtin_expect((uint64_t)t775 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886271, t775, v3->len);
double t776 = ((double *)v3->p)[t775];
int64_t t777 = (int64_t)1;
if (__builtin_expect((uint64_t)t777 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886271, t777, v3->len);
double t778 = ((double *)v3->p)[t777];
f_set_aspect(v7, t776, t778);
}
int64_t t779;
uint8_t t780 = f__truth(v0, 7);
uint8_t t781 = t780;
if (!t781) {
t781 = v4;
}
uint8_t t782 = t781;
switch (t782) {
case INT64_C(1):
{
t779 = INT64_C(128);
break;
}
default: {
t779 = INT64_C(512);
break;
}
}
f_set_behavior(v7, t779);
f_set_delegate(v7, v1);
f_set_released(v7, 0);
f_set_moves(v7, 1);
int64_t t783 = (int64_t)9;
if (__builtin_expect((uint64_t)t783 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886276, t783, v3->len);
double t784 = ((double *)v3->p)[t783];
int64_t t785 = (int64_t)10;
if (__builtin_expect((uint64_t)t785 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886276, t785, v3->len);
double t786 = ((double *)v3->p)[t785];
int64_t t787 = (int64_t)11;
if (__builtin_expect((uint64_t)t787 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886276, t787, v3->len);
double t788 = ((double *)v3->p)[t787];
void * t789 = f_color(t784, t786, t788, (1.0));
f_set_background(v7, t789);
static const struct { int32_t len; char d[9]; } s790 = { 8, { 78,101,109,105,86,105,101,119,0 } };
void * t791 = f_cls(((tn_str *)&s790));
int64_t t792 = (int64_t)0;
if (__builtin_expect((uint64_t)t792 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886277, t792, v3->len);
double t793 = ((double *)v3->p)[t792];
int64_t t794 = (int64_t)1;
if (__builtin_expect((uint64_t)t794 >= (uint64_t)v3->len, 0)) tn_panic(1, 83886277, t794, v3->len);
double t795 = ((double *)v3->p)[t794];
void * t796 = f_new_view(t791, (0.0), (0.0), t793, t795);
v8 = t796;
v0->f5 = v8;
f_set_wants_layer(v8, 1);
f_set_redraw(v8, INT64_C(2));
static const struct { int32_t len; char d[15]; } s797 = { 14, { 78,83,84,114,97,99,107,105,110,103,65,114,101,97,0 } };
void * t798 = f_cls(((tn_str *)&s797));
void * t799 = f_nil();
void * t800 = f_new_area(t798, (0.0), (0.0), (0.0), (0.0), INT64_C(642), v8, t799);
f_add_area(v8, t800);
f_set_view(v7, v8);
int32_t t801 = v0->f2;
if ((t801 == 2)) {
S_8_Rect t802 = f_frame(v7);
v9 = t802;
double t803 = v9.f2;
double t804 = v9.f3;
S_8_Pair t805 = f__beyond(t803, t804);
v10 = t805;
double t806 = v10.f0;
double t807 = v10.f1;
f_set_origin(v7, t806, t807);
} else {
f_center(v7);
}
f__measure(v0, v8);
S_4_Host * t808 = v0->f0;
void * t809 = t808->f2;
void * t810 = f_raw(v7);
void * t811 = f_layer_of(v8);
void * t812 = f_raw(t811);
((void (*)(void *, void *, void *))*(void **)t809)(t809, t810, t812);
v0->f9 = 1;
f__show_mac(v0);
f__measure(v0, v8);
f__begin(v0, v1);
}
static void f__show_mac(S_4_Mac * v0) {
void * v1;
void * v2;
S_8_Rect v3;
char *mark = tn_mark();
tn_objc_pool();
void * t813 = v0->f4;
v1 = t813;
int32_t t814 = v0->f2;
if ((t814 == 2)) {
void * t815 = f_nil();
f_order_back(v1, t815);
void * t816 = v0->f5;
uint8_t t817 = f_make_first(v1, t816);
{ tn_release(mark); return; }
}
int32_t t818 = v0->f2;
if ((t818 != 0)) {
f_first_front(v1);
void * t819 = v0->f5;
uint8_t t820 = f_make_first(v1, t819);
void * t821 = v0->f3;
uint8_t t822 = f_is_active(t821);
if (t822) {
void * t823 = v0->f3;
static const struct { int32_t len; char d[11]; } s824 = { 10, { 100,101,97,99,116,105,118,97,116,101,0 } };
void * t825 = f_send_objc(t823, ((tn_str *)&s824));
}
{ tn_release(mark); return; }
}
void * t826 = f_screen_of(v1);
v2 = t826;
tn_arr * t827 = v0->f1;
int64_t t828 = (int64_t)6;
if (__builtin_expect((uint64_t)t828 >= (uint64_t)t827->len, 0)) tn_panic(1, 83886310, t828, t827->len);
double t829 = ((double *)t827->p)[t828];
uint8_t t830 = (t829 == (1.0));
if (t830) {
uint8_t t831 = f__truth(v0, 4);
t830 = t831;
}
uint8_t t832 = t830;
if (t832) {
uint8_t t833 = f_is_nil(v2);
t832 = (!t833);
}
if (t832) {
S_8_Rect t834 = f_visible_frame(v2);
v3 = t834;
double t835 = v3.f0;
double t836 = v3.f1;
double t837 = v3.f2;
double t838 = v3.f3;
f_set_frame(v1, t835, t836, t837, t838, 0);
}
void * t839 = f_nil();
f_order_front(v1, t839);
void * t840 = v0->f5;
uint8_t t841 = f_make_first(v1, t840);
void * t842 = v0->f3;
f_activate(t842, 1);
tn_arr * t843 = v0->f1;
int64_t t844 = (int64_t)6;
if (__builtin_expect((uint64_t)t844 >= (uint64_t)t843->len, 0)) tn_panic(1, 83886317, t844, t843->len);
double t845 = ((double *)t843->p)[t844];
if ((t845 == (2.0))) {
void * t846 = f_nil();
f_toggle_fullscreen(v1, t846);
}
tn_release(mark);
}
static void f__begin(S_4_Mac * v0, void * v1) {
uint8_t v2;
void * v3;
uint8_t t847 = f__truth(v0, 13);
v2 = t847;
if (v2) {
void * t848 = v0->f5;
void * t849 = f_layer_of(t848);
f_set_sync(t849, 0);
static const struct { int32_t len; char d[14]; } s850 = { 13, { 78,83,80,114,111,99,101,115,115,73,110,102,111,0 } };
void * t851 = f_cls(((tn_str *)&s850));
static const struct { int32_t len; char d[12]; } s852 = { 11, { 112,114,111,99,101,115,115,73,110,102,111,0 } };
void * t853 = f_send_objc(t851, ((tn_str *)&s852));
static const struct { int32_t len; char d[22]; } s854 = { 21, { 78,101,109,105,32,114,101,110,100,101,114,32,98,101,110,99,104,109,97,114,107,0 } };
void * t855 = f_nsstr(((tn_str *)&s854));
void * t856 = f_begin_activity(t853, INT64_C(1095233437695), t855);
v0->f7 = t856;
}
double t857;
uint8_t t858 = v2;
switch (t858) {
case INT64_C(1):
{
t857 = (0.001);
break;
}
default: {
tn_arr * t859 = v0->f1;
int64_t t860 = (int64_t)12;
if (__builtin_expect((uint64_t)t860 >= (uint64_t)t859->len, 0)) tn_panic(1, 83886327, t860, t859->len);
double t861 = ((double *)t859->p)[t860];
t857 = ((1.0) / t861);
break;
}
}
static const struct { int32_t len; char d[5]; } s863 = { 4, { 116,105,99,107,0 } };
static void *sel862;
if (!sel862) sel862 = f_objc_sel_literal(((tn_str *)&s863));
void * t864 = f_nil();
void * t865 = f_timer(t857, v1, sel862, t864, 1);
v3 = t865;
v0->f6 = v3;
static const struct { int32_t len; char d[10]; } s866 = { 9, { 78,83,82,117,110,76,111,111,112,0 } };
void * t867 = f_cls(((tn_str *)&s866));
static const struct { int32_t len; char d[15]; } s868 = { 14, { 99,117,114,114,101,110,116,82,117,110,76,111,111,112,0 } };
void * t869 = f_send_objc(t867, ((tn_str *)&s868));
static const struct { int32_t len; char d[21]; } s870 = { 20, { 78,83,82,117,110,76,111,111,112,67,111,109,109,111,110,77,111,100,101,115,0 } };
void * t871 = f_constant(((tn_str *)&s870));
f_add_timer(t869, v3, t871);
}
static void f__still(S_4_Mac * v0) {
char *mark = tn_mark();
tn_objc_pool();
void * t872 = v0->f6;
uint8_t t873 = f_is_nil(t872);
if ((!t873)) {
void * t874 = v0->f6;
static const struct { int32_t len; char d[11]; } s875 = { 10, { 105,110,118,97,108,105,100,97,116,101,0 } };
void * t876 = f_send_objc(t874, ((tn_str *)&s875));
}
tn_release(mark);
}
static void f__turn_mac(S_4_Mac * v0) {
void * v1;
S_4_Host * t877 = v0->f0;
void * t878 = t877->f8;
uint8_t t879 = ((uint8_t (*)(void *))*(void **)t878)(t878);
if (t879) {
f__still(v0);
void * t880 = v0->f3;
static const struct { int32_t len; char d[11]; } s881 = { 10, { 116,101,114,109,105,110,97,116,101,58,0 } };
void * t882 = f_nil();
void * t883 = f_send1(t880, ((tn_str *)&s881), t882);
return;
}
void * t884 = v0->f4;
uint8_t t885 = f_is_miniaturized(t884);
uint8_t t886 = t885;
if (!t886) {
void * t887 = v0->f4;
uint8_t t888 = f_is_visible(t887);
t886 = (!t888);
}
if (t886) {
return;
}
void * t889 = f_pool();
v1 = t889;
S_4_Host * t890 = v0->f0;
void * t891 = t890->f9;
((void (*)(void *))*(void **)t891)(t891);
f_drain(v1);
}
static void f__edges_mac(S_4_Mac * v0) {
S_8_Rect v1;
void * t892 = v0->f4;
void * t893 = f_content_view(t892);
S_8_Rect t894 = f_safe_insets(t893);
v1 = t894;
S_4_Host * t895 = v0->f0;
void * t896 = t895->f6;
double t897 = v1.f1;
double t898 = v1.f0;
double t899 = v1.f3;
double t900 = v1.f2;
((void (*)(void *, double, double, double, double))*(void **)t896)(t896, t897, t898, t899, t900);
}
static void f__files(S_4_Mac * v0, void * v1) {
int32_t v2;
void * v3;
void * v4;
int64_t t901 = f_count(v1);
if (__builtin_expect((int32_t)t901 != t901, 0)) tn_panic(17, 83886352, t901, 4);
int32_t t902 = ((int32_t)t901);
{
for (v2 = 0; v2 < t902; v2++) { 
void * t904 = f_at(v1, ((int64_t)v2));
v3 = t904;
static const struct { int32_t len; char d[5]; } s905 = { 4, { 112,97,116,104,0 } };
void * t906 = f_send_objc(v3, ((tn_str *)&s905));
v4 = t906;
uint8_t t907 = f_is_file(v3);
uint8_t t908 = t907;
if (t908) {
uint8_t t909 = f_is_nil(v4);
t908 = (!t909);
}
if (t908) {
S_4_Host * t910 = v0->f0;
void * t911 = t910->f5;
tn_str * t912 = f_text(v4);
((void (*)(void *, tn_str *))*(void **)t911)(t911, t912);
}
}

}

uint8_t t913 = v0->f9;
uint8_t t914 = t913;
if (t914) {
int32_t t915 = v0->f2;
t914 = (t915 == 0);
}
if (t914) {
void * t916 = v0->f3;
f_activate(t916, 1);
}
}
static void f__finish(S_4_Mac * v0) {
void * t917 = v0->f7;
uint8_t t918 = f_is_nil(t917);
if ((!t918)) {
static const struct { int32_t len; char d[14]; } s919 = { 13, { 78,83,80,114,111,99,101,115,115,73,110,102,111,0 } };
void * t920 = f_cls(((tn_str *)&s919));
static const struct { int32_t len; char d[12]; } s921 = { 11, { 112,114,111,99,101,115,115,73,110,102,111,0 } };
void * t922 = f_send_objc(t920, ((tn_str *)&s921));
void * t923 = v0->f7;
f_end_activity(t922, t923);
void * t924 = f_nil();
v0->f7 = t924;
}
f__still(v0);
uint8_t t925 = v0->f10;
if (t925) {
return;
}
v0->f10 = 1;
S_4_Host * t926 = v0->f0;
void * t927 = t926->f12;
((void (*)(void *))*(void **)t927)(t927);
}
static inline uint8_t f__asked(S_4_Mac * v0) {
S_4_Host * t928 = v0->f0;
void * t929 = t928->f4;
f_simple(t929, 14);
return 1;
}
static void f__closing(S_4_Mac * v0) {
f__still(v0);
S_4_Host * t930 = v0->f0;
void * t931 = t930->f10;
((void (*)(void *))*(void **)t931)(t931);
}
static void f__filled(S_4_Mac * v0, uint8_t v1) {
S_4_Host * t932 = v0->f0;
void * t933 = t932->f7;
((void (*)(void *, uint8_t))*(void **)t933)(t933, v1);
f__edges_mac(v0);
}
static void f__leave(S_4_Mac * v0) {
S_4_Host * t934 = v0->f0;
void * t935 = t934->f11;
((void (*)(void *))*(void **)t935)(t935);
S_4_Host * t936 = v0->f0;
void * t937 = t936->f4;
f_simple(t937, 13);
}
static void * f__menu(void) {
void * v0;
void * v1;
void * v2;
static const struct { int32_t len; char d[7]; } s938 = { 6, { 78,83,77,101,110,117,0 } };
void * t939 = f_new(((tn_str *)&s938));
v0 = t939;
static const struct { int32_t len; char d[11]; } s940 = { 10, { 78,83,77,101,110,117,73,116,101,109,0 } };
void * t941 = f_new(((tn_str *)&s940));
v1 = t941;
static const struct { int32_t len; char d[7]; } s942 = { 6, { 78,83,77,101,110,117,0 } };
void * t943 = f_new(((tn_str *)&s942));
v2 = t943;
f_add_item(v0, v1);
static const struct { int32_t len; char d[11]; } s944 = { 10, { 78,83,77,101,110,117,73,116,101,109,0 } };
void * t945 = f_cls(((tn_str *)&s944));
static const struct { int32_t len; char d[5]; } s946 = { 4, { 81,117,105,116,0 } };
void * t947 = f_nsstr(((tn_str *)&s946));
static const struct { int32_t len; char d[11]; } s949 = { 10, { 116,101,114,109,105,110,97,116,101,58,0 } };
static void *sel948;
if (!sel948) sel948 = f_objc_sel_literal(((tn_str *)&s949));
static const struct { int32_t len; char d[2]; } s950 = { 1, { 113,0 } };
void * t951 = f_nsstr(((tn_str *)&s950));
void * t952 = f_new_menu_item(t945, t947, sel948, t951);
f_add_item(v2, t952);
f_set_submenu(v1, v2);
return v0;
}
static void f_run_mac(int32_t v0, S_4_Host * v1) {
void * v2;
void * v3;
S_4_Mac * v4;
void * v5;
void * v6;
tn_str * v7;
void * v8;
void * v9;
void * v10;
void * v11;
void * v12;
double v13;
double v14;
void * v15;
void * v16;
void * v17;
void * v18;
void * v19;
void * v20;
void * v21;
void * v22;
void * v23;
void * v24;
void * v25;
void * v26;
void * v27;
void * v28;
void * v29;
void * v30;
void * v31;
void * v32;
void * v33;
void * v34;
void * v35;
void * v36;
void * v37;
void * v38;
void * v39;
void * v40;
void * v41;
void * v42;
void * v43;
void * v44;
void * v45;
void * v46;
void * v47;
void * v48;
void * v49;
void * v50;
void * v51;
void * v52;
void * v53;
void * v54;
void * v55;
void * v56;
void * v57;
void * v58;
void * v59;
void * v60;
void * v61;
void * v62;
void * v63;
void * v64;
void * v65;
void * v66;
void * v67;
void * v68;
void * v69;
static const struct { int32_t len; char d[15]; } s953 = { 14, { 78,83,85,115,101,114,68,101,102,97,117,108,116,115,0 } };
void * t954 = f_cls(((tn_str *)&s953));
static const struct { int32_t len; char d[21]; } s955 = { 20, { 115,116,97,110,100,97,114,100,85,115,101,114,68,101,102,97,117,108,116,115,0 } };
void * t956 = f_send_objc(t954, ((tn_str *)&s955));
static const struct { int32_t len; char d[3]; } s957 = { 2, { 78,79,0 } };
void * t958 = f_nsstr(((tn_str *)&s957));
static const struct { int32_t len; char d[30]; } s959 = { 29, { 78,83,84,114,101,97,116,85,110,107,110,111,119,110,65,114,103,117,109,101,110,116,115,65,115,79,112,101,110,0 } };
void * t960 = f_nsstr(((tn_str *)&s959));
void * t961 = f_dictionary_of(t958, t960);
f_register_defaults(t956, t961);
void * t962 = f_application();
v2 = t962;
int64_t t963;
uint8_t t964 = (v0 == 0);
switch (t964) {
case INT64_C(1):
{
t963 = INT64_C(0);
break;
}
default: {
t963 = INT64_C(1);
break;
}
}
uint8_t t965 = f_set_policy(v2, t963);
void * t966 = f__menu();
f_set_menu(v2, t966);
void * t967 = f_nil();
v3 = t967;
tn_arr * t968 = tn_arr_new(0, 8, 83886409);
S_4_Mac * t969 = tn_alloc(sizeof(S_4_Mac));
t969->f0 = v1;
t969->f1 = t968;
t969->f2 = v0;
t969->f3 = v2;
t969->f4 = v3;
t969->f5 = v3;
t969->f6 = v3;
t969->f7 = v3;
t969->f8 = v3;
t969->f9 = 0;
t969->f10 = 0;
v4 = t969;
void * t970;
static const struct { int32_t len; char d[7]; } s971 = { 6, { 78,83,86,105,101,119,0 } };
static const struct { int32_t len; char d[9]; } s972 = { 8, { 78,101,109,105,86,105,101,119,0 } };
tn_arr * t973 = tn_arr_new(0, 8, 83886411);
tn_enum * t974 = f_subclass(((tn_str *)&s971), ((tn_str *)&s972), t973);
tn_enum * t975 = t974;
switch (t975->tag) {
case INT64_C(0):
{
v5 = ((V0_0 *)t975)->f0;
t970 = v5;
break;
}
case INT64_C(1):
{
void * t976 = f_nil();
t970 = t976;
break;
}
default: __builtin_unreachable();
}
v6 = t970;
v4->f8 = v6;
static const struct { int32_t len; char d[10]; } s977 = { 9, { 105,115,70,108,105,112,112,101,100,0 } };
static const struct { int32_t len; char d[22]; } s978 = { 21, { 97,99,99,101,112,116,115,70,105,114,115,116,82,101,115,112,111,110,100,101,114,0 } };
static const struct { int32_t len; char d[17]; } s979 = { 16, { 119,97,110,116,115,85,112,100,97,116,101,76,97,121,101,114,0 } };
tn_arr * t980 = tn_arr_new(3, 8, 83886413);
((tn_str * *)t980->p)[0] = ((tn_str *)&s977);
((tn_str * *)t980->p)[1] = ((tn_str *)&s978);
((tn_str * *)t980->p)[2] = ((tn_str *)&s979);
tn_arr * t981 = t980;
int32_t t982 = t981->len;
for (int64_t it981 = 0; it981 < t982; it981++) { 
v7 = ((tn_str * *)t981->p)[it981];
static const struct { int32_t len; char d[4]; } s984 = { 3, { 99,64,58,0 } };
static void *const k985 = (void *)f_run_lambda_mac;
void * t986 = f_block1_bool(((void *)&k985));
uint8_t t987 = f_method(v6, v7, ((tn_str *)&s984), t986);
}


static const struct { int32_t len; char d[17]; } s988 = { 16, { 109,97,107,101,66,97,99,107,105,110,103,76,97,121,101,114,0 } };
static const struct { int32_t len; char d[4]; } s989 = { 3, { 64,64,58,0 } };
static void *const k990 = (void *)f_run_lambda_mac_572;
void * t991 = f_block1_id(((void *)&k990));
uint8_t t992 = f_method(v6, ((tn_str *)&s988), ((tn_str *)&s989), t991);
static const struct { int32_t len; char d[17]; } s993 = { 16, { 114,101,115,101,116,67,117,114,115,111,114,82,101,99,116,115,0 } };
static const struct { int32_t len; char d[4]; } s994 = { 3, { 118,64,58,0 } };
void * t995 = tn_alloc(16);
*(void **)t995 = (void *)f_run_lambda_mac_573;
*(S_4_Mac * *)((char *)t995 + 8) = v4;
void * t996 = f_block1(t995);
uint8_t t997 = f_method(v6, ((tn_str *)&s993), ((tn_str *)&s994), t996);
static const struct { int32_t len; char d[31]; } s998 = { 30, { 118,105,101,119,68,105,100,67,104,97,110,103,101,66,97,99,107,105,110,103,80,114,111,112,101,114,116,105,101,115,0 } };
static const struct { int32_t len; char d[4]; } s999 = { 3, { 118,64,58,0 } };
void * t1000 = tn_alloc(16);
*(void **)t1000 = (void *)f_run_lambda_mac_574;
*(S_4_Mac * *)((char *)t1000 + 8) = v4;
void * t1001 = f_block1(t1000);
uint8_t t1002 = f_method(v6, ((tn_str *)&s998), ((tn_str *)&s999), t1001);
static const struct { int32_t len; char d[14]; } s1003 = { 13, { 115,101,116,70,114,97,109,101,83,105,122,101,58,0 } };
static const struct { int32_t len; char d[15]; } s1004 = { 14, { 118,64,58,123,67,71,83,105,122,101,61,100,100,125,0 } };
void * t1005 = tn_alloc(16);
*(void **)t1005 = (void *)f_run_lambda_mac_575;
*(S_4_Mac * *)((char *)t1005 + 8) = v4;
void * t1006 = f__with_size(t1005);
void * t1007 = f_take(t1006);
uint8_t t1008 = f_method(v6, ((tn_str *)&s1003), ((tn_str *)&s1004), t1007);
static const struct { int32_t len; char d[11]; } s1009 = { 10, { 109,111,117,115,101,68,111,119,110,58,0 } };
void * t1010 = tn_alloc(16);
*(void **)t1010 = (void *)f_run_lambda_mac_576;
*(S_4_Mac * *)((char *)t1010 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1009), t1010);
static const struct { int32_t len; char d[9]; } s1011 = { 8, { 109,111,117,115,101,85,112,58,0 } };
void * t1012 = tn_alloc(16);
*(void **)t1012 = (void *)f_run_lambda_mac_577;
*(S_4_Mac * *)((char *)t1012 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1011), t1012);
static const struct { int32_t len; char d[16]; } s1013 = { 15, { 114,105,103,104,116,77,111,117,115,101,68,111,119,110,58,0 } };
void * t1014 = tn_alloc(16);
*(void **)t1014 = (void *)f_run_lambda_mac_578;
*(S_4_Mac * *)((char *)t1014 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1013), t1014);
static const struct { int32_t len; char d[14]; } s1015 = { 13, { 114,105,103,104,116,77,111,117,115,101,85,112,58,0 } };
void * t1016 = tn_alloc(16);
*(void **)t1016 = (void *)f_run_lambda_mac_579;
*(S_4_Mac * *)((char *)t1016 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1015), t1016);
static const struct { int32_t len; char d[16]; } s1017 = { 15, { 111,116,104,101,114,77,111,117,115,101,68,111,119,110,58,0 } };
void * t1018 = tn_alloc(16);
*(void **)t1018 = (void *)f_run_lambda_mac_580;
*(S_4_Mac * *)((char *)t1018 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1017), t1018);
static const struct { int32_t len; char d[14]; } s1019 = { 13, { 111,116,104,101,114,77,111,117,115,101,85,112,58,0 } };
void * t1020 = tn_alloc(16);
*(void **)t1020 = (void *)f_run_lambda_mac_581;
*(S_4_Mac * *)((char *)t1020 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1019), t1020);
static const struct { int32_t len; char d[12]; } s1021 = { 11, { 109,111,117,115,101,77,111,118,101,100,58,0 } };
void * t1022 = tn_alloc(16);
*(void **)t1022 = (void *)f_run_lambda_mac_582;
*(S_4_Mac * *)((char *)t1022 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1021), t1022);
static const struct { int32_t len; char d[14]; } s1023 = { 13, { 109,111,117,115,101,68,114,97,103,103,101,100,58,0 } };
void * t1024 = tn_alloc(16);
*(void **)t1024 = (void *)f_run_lambda_mac_583;
*(S_4_Mac * *)((char *)t1024 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1023), t1024);
static const struct { int32_t len; char d[19]; } s1025 = { 18, { 114,105,103,104,116,77,111,117,115,101,68,114,97,103,103,101,100,58,0 } };
void * t1026 = tn_alloc(16);
*(void **)t1026 = (void *)f_run_lambda_mac_584;
*(S_4_Mac * *)((char *)t1026 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1025), t1026);
static const struct { int32_t len; char d[19]; } s1027 = { 18, { 111,116,104,101,114,77,111,117,115,101,68,114,97,103,103,101,100,58,0 } };
void * t1028 = tn_alloc(16);
*(void **)t1028 = (void *)f_run_lambda_mac_585;
*(S_4_Mac * *)((char *)t1028 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1027), t1028);
static const struct { int32_t len; char d[13]; } s1029 = { 12, { 115,99,114,111,108,108,87,104,101,101,108,58,0 } };
void * t1030 = tn_alloc(16);
*(void **)t1030 = (void *)f_run_lambda_mac_586;
*(S_4_Mac * *)((char *)t1030 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1029), t1030);
static const struct { int32_t len; char d[18]; } s1031 = { 17, { 109,97,103,110,105,102,121,87,105,116,104,69,118,101,110,116,58,0 } };
void * t1032 = tn_alloc(16);
*(void **)t1032 = (void *)f_run_lambda_mac_587;
*(S_4_Mac * *)((char *)t1032 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1031), t1032);
static const struct { int32_t len; char d[9]; } s1033 = { 8, { 107,101,121,68,111,119,110,58,0 } };
void * t1034 = tn_alloc(16);
*(void **)t1034 = (void *)f_run_lambda_mac_588;
*(S_4_Mac * *)((char *)t1034 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1033), t1034);
static const struct { int32_t len; char d[7]; } s1035 = { 6, { 107,101,121,85,112,58,0 } };
void * t1036 = tn_alloc(16);
*(void **)t1036 = (void *)f_run_lambda_mac_589;
*(S_4_Mac * *)((char *)t1036 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1035), t1036);
static const struct { int32_t len; char d[14]; } s1037 = { 13, { 102,108,97,103,115,67,104,97,110,103,101,100,58,0 } };
void * t1038 = tn_alloc(16);
*(void **)t1038 = (void *)f_run_lambda_mac_590;
*(S_4_Mac * *)((char *)t1038 + 8) = v4;
f__on_mac(v6, ((tn_str *)&s1037), t1038);
f_register_objc(v6);
void * t1039;
static const struct { int32_t len; char d[9]; } s1040 = { 8, { 78,83,79,98,106,101,99,116,0 } };
static const struct { int32_t len; char d[16]; } s1041 = { 15, { 78,101,109,105,65,112,112,68,101,108,101,103,97,116,101,0 } };
static const struct { int32_t len; char d[22]; } s1042 = { 21, { 78,83,65,112,112,108,105,99,97,116,105,111,110,68,101,108,101,103,97,116,101,0 } };
static const struct { int32_t len; char d[17]; } s1043 = { 16, { 78,83,87,105,110,100,111,119,68,101,108,101,103,97,116,101,0 } };
tn_arr * t1044 = tn_arr_new(2, 8, 83886435);
((tn_str * *)t1044->p)[0] = ((tn_str *)&s1042);
((tn_str * *)t1044->p)[1] = ((tn_str *)&s1043);
tn_enum * t1045 = f_subclass(((tn_str *)&s1040), ((tn_str *)&s1041), t1044);
tn_enum * t1046 = t1045;
switch (t1046->tag) {
case INT64_C(0):
{
v45 = ((V0_0 *)t1046)->f0;
t1039 = v45;
break;
}
case INT64_C(1):
{
void * t1047 = f_nil();
t1039 = t1047;
break;
}
default: __builtin_unreachable();
}
v46 = t1039;
static const struct { int32_t len; char d[31]; } s1048 = { 30, { 97,112,112,108,105,99,97,116,105,111,110,68,105,100,70,105,110,105,115,104,76,97,117,110,99,104,105,110,103,58,0 } };
void * t1049 = tn_alloc(16);
*(void **)t1049 = (void *)f_run_lambda_mac_591;
*(S_4_Mac * *)((char *)t1049 + 8) = v4;
f__on_mac(v46, ((tn_str *)&s1048), t1049);
static const struct { int32_t len; char d[5]; } s1050 = { 4, { 116,105,99,107,0 } };
static const struct { int32_t len; char d[4]; } s1051 = { 3, { 118,64,58,0 } };
void * t1052 = tn_alloc(16);
*(void **)t1052 = (void *)f_run_lambda_mac_592;
*(S_4_Mac * *)((char *)t1052 + 8) = v4;
void * t1053 = f_block1(t1052);
uint8_t t1054 = f_method(v46, ((tn_str *)&s1050), ((tn_str *)&s1051), t1053);
static const struct { int32_t len; char d[49]; } s1055 = { 48, { 97,112,112,108,105,99,97,116,105,111,110,83,104,111,117,108,100,84,101,114,109,105,110,97,116,101,65,102,116,101,114,76,97,115,116,87,105,110,100,111,119,67,108,111,115,101,100,58,0 } };
static const struct { int32_t len; char d[5]; } s1056 = { 4, { 99,64,58,64,0 } };
static void *const k1057 = (void *)f_run_lambda_mac_593;
void * t1058 = f_block2_bool(((void *)&k1057));
uint8_t t1059 = f_method(v46, ((tn_str *)&s1055), ((tn_str *)&s1056), t1058);
static const struct { int32_t len; char d[22]; } s1060 = { 21, { 97,112,112,108,105,99,97,116,105,111,110,58,111,112,101,110,85,82,76,115,58,0 } };
static const struct { int32_t len; char d[6]; } s1061 = { 5, { 118,64,58,64,64,0 } };
void * t1062 = tn_alloc(16);
*(void **)t1062 = (void *)f_run_lambda_mac_594;
*(S_4_Mac * *)((char *)t1062 + 8) = v4;
void * t1063 = f_block3(t1062);
uint8_t t1064 = f_method(v46, ((tn_str *)&s1060), ((tn_str *)&s1061), t1063);
static const struct { int32_t len; char d[19]; } s1065 = { 18, { 119,105,110,100,111,119,83,104,111,117,108,100,67,108,111,115,101,58,0 } };
static const struct { int32_t len; char d[5]; } s1066 = { 4, { 99,64,58,64,0 } };
void * t1067 = tn_alloc(16);
*(void **)t1067 = (void *)f_run_lambda_mac_595;
*(S_4_Mac * *)((char *)t1067 + 8) = v4;
void * t1068 = f_block2_bool(t1067);
uint8_t t1069 = f_method(v46, ((tn_str *)&s1065), ((tn_str *)&s1066), t1068);
static const struct { int32_t len; char d[17]; } s1070 = { 16, { 119,105,110,100,111,119,87,105,108,108,67,108,111,115,101,58,0 } };
void * t1071 = tn_alloc(16);
*(void **)t1071 = (void *)f_run_lambda_mac_596;
*(S_4_Mac * *)((char *)t1071 + 8) = v4;
f__on_mac(v46, ((tn_str *)&s1070), t1071);
static const struct { int32_t len; char d[26]; } s1072 = { 25, { 119,105,110,100,111,119,68,105,100,69,110,116,101,114,70,117,108,108,83,99,114,101,101,110,58,0 } };
void * t1073 = tn_alloc(16);
*(void **)t1073 = (void *)f_run_lambda_mac_597;
*(S_4_Mac * *)((char *)t1073 + 8) = v4;
f__on_mac(v46, ((tn_str *)&s1072), t1073);
static const struct { int32_t len; char d[25]; } s1074 = { 24, { 119,105,110,100,111,119,68,105,100,69,120,105,116,70,117,108,108,83,99,114,101,101,110,58,0 } };
void * t1075 = tn_alloc(16);
*(void **)t1075 = (void *)f_run_lambda_mac_598;
*(S_4_Mac * *)((char *)t1075 + 8) = v4;
f__on_mac(v46, ((tn_str *)&s1074), t1075);
static const struct { int32_t len; char d[20]; } s1076 = { 19, { 119,105,110,100,111,119,68,105,100,66,101,99,111,109,101,75,101,121,58,0 } };
void * t1077 = tn_alloc(16);
*(void **)t1077 = (void *)f_run_lambda_mac_599;
*(S_4_Mac * *)((char *)t1077 + 8) = v4;
f__on_mac(v46, ((tn_str *)&s1076), t1077);
static const struct { int32_t len; char d[20]; } s1078 = { 19, { 119,105,110,100,111,119,68,105,100,82,101,115,105,103,110,75,101,121,58,0 } };
void * t1079 = tn_alloc(16);
*(void **)t1079 = (void *)f_run_lambda_mac_600;
*(S_4_Mac * *)((char *)t1079 + 8) = v4;
f__on_mac(v46, ((tn_str *)&s1078), t1079);
static const struct { int32_t len; char d[26]; } s1080 = { 25, { 97,112,112,108,105,99,97,116,105,111,110,87,105,108,108,84,101,114,109,105,110,97,116,101,58,0 } };
void * t1081 = tn_alloc(16);
*(void **)t1081 = (void *)f_run_lambda_mac_601;
*(S_4_Mac * *)((char *)t1081 + 8) = v4;
f__on_mac(v46, ((tn_str *)&s1080), t1081);
f_register_objc(v46);
static const struct { int32_t len; char d[16]; } s1082 = { 15, { 78,101,109,105,65,112,112,68,101,108,101,103,97,116,101,0 } };
void * t1083 = f_new(((tn_str *)&s1082));
v69 = t1083;
f_set_delegate(v2, v69);
static const struct { int32_t len; char d[4]; } s1084 = { 3, { 114,117,110,0 } };
void * t1085 = f_send_objc(v2, ((tn_str *)&s1084));
}
static void f_title(void * v0, tn_str * v1) {
char *mark = tn_mark();
tn_objc_pool();
void * t1086 = f_borrow(v0);
void * t1087 = f_nsstr(v1);
f_set_title(t1086, t1087);
tn_release(mark);
}
static void f_fill(void * v0, uint8_t v1) {
void * v2;
char *mark = tn_mark();
tn_objc_pool();
void * t1088 = f_borrow(v0);
v2 = t1088;
int64_t t1089 = f_style(v2);
if ((v1 != ((t1089 & INT64_C(16384)) != INT64_C(0)))) {
void * t1090 = f_nil();
f_toggle_fullscreen(v2, t1090);
}
tn_release(mark);
}
static inline uint8_t f_cursor(void * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
void * v6;
void * v7;
void * v8;
void * v9;
void * v10;
void * v11;
char *mark = tn_mark();
tn_objc_pool();
void * t1091 = f_borrow(v0);
v6 = t1091;
void * t1092 = f_content_view(v6);
v7 = t1092;
void * t1093 = f_nil();
v8 = t1093;
int32_t t1094 = v1->len;
if ((t1094 > 0)) {
static const struct { int32_t len; char d[17]; } s1095 = { 16, { 78,83,66,105,116,109,97,112,73,109,97,103,101,82,101,112,0 } };
void * t1096 = f_cls(((tn_str *)&s1095));
void * t1097 = f_no_planes();
static const struct { int32_t len; char d[22]; } s1098 = { 21, { 78,83,68,101,118,105,99,101,82,71,66,67,111,108,111,114,83,112,97,99,101,0 } };
void * t1099 = f_constant(((tn_str *)&s1098));
void * t1100 = f_new_bitmap(t1096, t1097, ((int64_t)v2), ((int64_t)v3), INT64_C(8), INT64_C(4), 1, 0, t1099, INT64_C(2), (INT64_C(4) * ((int64_t)v2)), INT64_C(32));
v9 = t1100;
void * t1101;
uint8_t t1102 = f_is_nil(v9);
uint8_t t1103 = t1102;
switch (t1103) {
case INT64_C(1):
{
void * t1104 = f_no_planes();
t1101 = t1104;
break;
}
default: {
void * t1105 = f_bitmap_data(v9);
t1101 = t1105;
break;
}
}
v10 = t1101;
uint8_t t1106 = f_null_api(v10);
if (t1106) {
uint8_t t1107 = 0;
tn_release(mark); return t1107;
}
int32_t t1108 = v1->len;
f_copy(v10, v1, ((int64_t)t1108));
static const struct { int32_t len; char d[8]; } s1109 = { 7, { 78,83,73,109,97,103,101,0 } };
void * t1110 = f_cls(((tn_str *)&s1109));
void * t1111 = f_new_image(t1110, ((double)v2), ((double)v3));
v11 = t1111;
f_add_picture(v11, v9);
static const struct { int32_t len; char d[9]; } s1112 = { 8, { 78,83,67,117,114,115,111,114,0 } };
void * t1113 = f_cls(((tn_str *)&s1112));
void * t1114 = f_new_cursor(t1113, v11, ((double)v4), ((double)v5));
v8 = t1114;
}
void * t1115 = f__cursor_name();
f_attach(v7, t1115, v8);
f_renew_cursors(v6, v7);
void * t1116;
uint8_t t1117 = f_is_nil(v8);
uint8_t t1118 = t1117;
switch (t1118) {
case INT64_C(1):
{
static const struct { int32_t len; char d[9]; } s1119 = { 8, { 78,83,67,117,114,115,111,114,0 } };
void * t1120 = f_cls(((tn_str *)&s1119));
static const struct { int32_t len; char d[12]; } s1121 = { 11, { 97,114,114,111,119,67,117,114,115,111,114,0 } };
void * t1122 = f_send_objc(t1120, ((tn_str *)&s1121));
t1116 = t1122;
break;
}
default: {
t1116 = v8;
break;
}
}
static const struct { int32_t len; char d[4]; } s1123 = { 3, { 115,101,116,0 } };
void * t1124 = f_send_objc(t1116, ((tn_str *)&s1123));
uint8_t t1125 = 1;
tn_release(mark); return t1125;
}
static inline uint8_t f_lock_mac(uint8_t v0) {
char *mark = tn_mark();
static const struct { int32_t len; char d[39]; } s1126 = { 38, { 67,71,65,115,115,111,99,105,97,116,101,77,111,117,115,101,65,110,100,77,111,117,115,101,67,117,114,115,111,114,80,111,115,105,116,105,111,110,0 } };
int32_t t1127;
uint8_t t1128 = v0;
switch (t1128) {
case INT64_C(1):
{
t1127 = 0;
break;
}
default: {
t1127 = 1;
break;
}
}
int32_t t1129 = f_ask_api(((tn_str *)&s1126), t1127);
if ((t1129 != 0)) {
uint8_t t1130 = 0;
tn_release(mark); return t1130;
}
if (v0) {
f_hide();
} else {
f_unhide();
}
uint8_t t1131 = 1;
tn_release(mark); return t1131;
}
static inline void * f__gives_long(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void * f__with_bool(void * v0) { return x_fdg_objc_block_p_p(v0); }
static void * f__app(void) {
static const struct { int32_t len; char d[14]; } s1132 = { 13, { 85,73,65,112,112,108,105,99,97,116,105,111,110,0 } };
void * t1133 = f_cls(((tn_str *)&s1132));
static const struct { int32_t len; char d[18]; } s1134 = { 17, { 115,104,97,114,101,100,65,112,112,108,105,99,97,116,105,111,110,0 } };
void * t1135 = f_send_objc(t1133, ((tn_str *)&s1134));
return t1135;
}
static void * f__screen(void * v0) {
void * v1;
void * t1136 = f_window_of(v0);
v1 = t1136;
void * t1137;
uint8_t t1138 = f_is_nil(v1);
uint8_t t1139 = t1138;
switch (t1139) {
case INT64_C(1):
{
static const struct { int32_t len; char d[9]; } s1140 = { 8, { 85,73,83,99,114,101,101,110,0 } };
void * t1141 = f_cls(((tn_str *)&s1140));
static const struct { int32_t len; char d[11]; } s1142 = { 10, { 109,97,105,110,83,99,114,101,101,110,0 } };
void * t1143 = f_send_objc(t1141, ((tn_str *)&s1142));
t1137 = t1143;
break;
}
default: {
void * t1144 = f_screen_of(v1);
t1137 = t1144;
break;
}
}
return t1137;
}
static void * f__new_view_phone(S_5_Phone * v0) {
S_8_Rect v1;
void * v2;
void * v3;
void * v4;
static const struct { int32_t len; char d[9]; } s1145 = { 8, { 85,73,83,99,114,101,101,110,0 } };
void * t1146 = f_cls(((tn_str *)&s1145));
static const struct { int32_t len; char d[11]; } s1147 = { 10, { 109,97,105,110,83,99,114,101,101,110,0 } };
void * t1148 = f_send_objc(t1146, ((tn_str *)&s1147));
S_8_Rect t1149 = f_bounds(t1148);
v1 = t1149;
static const struct { int32_t len; char d[14]; } s1150 = { 13, { 78,101,109,105,77,101,116,97,108,86,105,101,119,0 } };
void * t1151 = f_cls(((tn_str *)&s1150));
double t1152 = v1.f0;
double t1153 = v1.f1;
double t1154 = v1.f2;
double t1155 = v1.f3;
void * t1156 = f_new_view(t1151, t1152, t1153, t1154, t1155);
v2 = t1156;
static const struct { int32_t len; char d[21]; } s1157 = { 20, { 78,83,78,111,116,105,102,105,99,97,116,105,111,110,67,101,110,116,101,114,0 } };
void * t1158 = f_cls(((tn_str *)&s1157));
static const struct { int32_t len; char d[14]; } s1159 = { 13, { 100,101,102,97,117,108,116,67,101,110,116,101,114,0 } };
void * t1160 = f_send_objc(t1158, ((tn_str *)&s1159));
v3 = t1160;
static const struct { int32_t len; char d[15]; } s1162 = { 14, { 107,101,121,98,111,97,114,100,70,114,97,109,101,58,0 } };
static void *sel1161;
if (!sel1161) sel1161 = f_objc_sel_literal(((tn_str *)&s1162));
static const struct { int32_t len; char d[38]; } s1163 = { 37, { 85,73,75,101,121,98,111,97,114,100,87,105,108,108,67,104,97,110,103,101,70,114,97,109,101,78,111,116,105,102,105,99,97,116,105,111,110,0 } };
void * t1164 = f_constant(((tn_str *)&s1163));
void * t1165 = f_nil();
f_observe(v3, v2, sel1161, t1164, t1165);
static const struct { int32_t len; char d[14]; } s1167 = { 13, { 107,101,121,98,111,97,114,100,72,105,100,101,58,0 } };
static void *sel1166;
if (!sel1166) sel1166 = f_objc_sel_literal(((tn_str *)&s1167));
static const struct { int32_t len; char d[31]; } s1168 = { 30, { 85,73,75,101,121,98,111,97,114,100,87,105,108,108,72,105,100,101,78,111,116,105,102,105,99,97,116,105,111,110,0 } };
void * t1169 = f_constant(((tn_str *)&s1168));
void * t1170 = f_nil();
f_observe(v3, v2, sel1166, t1169, t1170);
f_set_many_touches(v2, 1);
static const struct { int32_t len; char d[25]; } s1171 = { 24, { 85,73,72,111,118,101,114,71,101,115,116,117,114,101,82,101,99,111,103,110,105,122,101,114,0 } };
void * t1172 = f_cls(((tn_str *)&s1171));
static const struct { int32_t len; char d[7]; } s1174 = { 6, { 104,111,118,101,114,58,0 } };
static void *sel1173;
if (!sel1173) sel1173 = f_objc_sel_literal(((tn_str *)&s1174));
void * t1175 = f_new_recognizer(t1172, v2, sel1173);
f_add_recognizer(v2, t1175);
static const struct { int32_t len; char d[23]; } s1176 = { 22, { 85,73,80,97,110,71,101,115,116,117,114,101,82,101,99,111,103,110,105,122,101,114,0 } };
void * t1177 = f_cls(((tn_str *)&s1176));
static const struct { int32_t len; char d[8]; } s1179 = { 7, { 115,99,114,111,108,108,58,0 } };
static void *sel1178;
if (!sel1178) sel1178 = f_objc_sel_literal(((tn_str *)&s1179));
void * t1180 = f_new_recognizer(t1177, v2, sel1178);
v4 = t1180;
f_set_scrolls(v4, INT64_C(3));
void * t1181 = f_list();
f_set_touches(v4, t1181);
f_add_recognizer(v2, v4);
v0->f3 = v2;
return v2;
}
static void f__edges_phone(S_5_Phone * v0, void * v1) {
S_8_Rect v2;
S_8_Rect t1182 = f_safe_insets(v1);
v2 = t1182;
S_5_Host * t1183 = v0->f0;
void * t1184 = t1183->f1;
double t1185 = v2.f1;
double t1186 = v2.f0;
double t1187 = v2.f3;
double t1188 = v2.f2;
((void (*)(void *, double, double, double, double))*(void **)t1184)(t1184, t1185, t1186, t1187, t1188);
}
static void f__lay(S_5_Phone * v0, void * v1) {
double v2;
S_8_Rect v3;
void * t1189 = v0->f4;
static const struct { int32_t len; char d[15]; } s1191 = { 14, { 108,97,121,111,117,116,83,117,98,118,105,101,119,115,0 } };
static void *sel1190;
if (!sel1190) sel1190 = f_objc_sel_literal(((tn_str *)&s1191));
f_above(v1, t1189, sel1190);
void * t1192 = f__screen(v1);
double t1193 = f_native_scale(t1192);
double t1194 = v0->f1;
v2 = (t1193 * t1194);
f_set_content_scale(v1, v2);
void * t1195 = f_layer_of(v1);
f_set_layer_scale(t1195, v2);
S_8_Rect t1196 = f_bounds(v1);
v3 = t1196;
S_5_Host * t1197 = v0->f0;
void * t1198 = t1197->f0;
double t1199 = v3.f2;
double t1200 = v3.f3;
((void (*)(void *, double, double, double))*(void **)t1198)(t1198, t1199, t1200, v2);
f__edges_phone(v0, v1);
S_5_Host * t1201 = v0->f0;
void * t1202 = t1201->f2;
f_simple(t1202, 11);
}
static void f__new_edges(S_5_Phone * v0, void * v1) {
void * t1203 = v0->f4;
static const struct { int32_t len; char d[24]; } s1205 = { 23, { 115,97,102,101,65,114,101,97,73,110,115,101,116,115,68,105,100,67,104,97,110,103,101,0 } };
static void *sel1204;
if (!sel1204) sel1204 = f_objc_sel_literal(((tn_str *)&s1205));
f_above(v1, t1203, sel1204);
f__edges_phone(v0, v1);
}
static void f__touches(S_5_Phone * v0, void * v1, void * v2, void * v3, int32_t v4) {
void * v5;
int32_t v6;
void * v7;
S_8_Pair v8;
int32_t v9;
static const struct { int32_t len; char d[11]; } s1206 = { 10, { 97,108,108,79,98,106,101,99,116,115,0 } };
void * t1207 = f_send_objc(v2, ((tn_str *)&s1206));
v5 = t1207;
int64_t t1208 = f_count(v5);
if (__builtin_expect((int32_t)t1208 != t1208, 0)) tn_panic(17, 100663389, t1208, 4);
int32_t t1209 = ((int32_t)t1208);
{
for (v6 = 0; v6 < t1209; v6++) { 
void * t1211 = f_at(v5, ((int64_t)v6));
v7 = t1211;
S_8_Pair t1212 = f_place_of_touch(v7, v1);
v8 = t1212;
int64_t t1213 = f_touch_type(v7);
if ((t1213 != INT64_C(3))) {
S_5_Host * t1214 = v0->f0;
void * t1215 = t1214->f2;
double t1216 = v8.f0;
double t1217 = v8.f1;
int64_t t1218 = f_key(v7);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)t1215)(t1215, v4, ((float)t1216), ((float)t1217), (0.0f), (0.0f), t1218, 0);
continue;
}
if ((v4 == 7)) {
int32_t t1219;
int64_t t1220 = f_buttons(v3);
uint8_t t1221 = ((t1220 & INT64_C(2)) != INT64_C(0));
switch (t1221) {
case INT64_C(1):
{
t1219 = 1;
break;
}
default: {
t1219 = 0;
break;
}
}
v0->f2 = t1219;
}
int32_t t1222;
uint8_t t1223 = (v4 == 7);
switch (t1223) {
case INT64_C(1):
{
t1222 = 0;
break;
}
default: {
int32_t t1224;
uint8_t t1225 = (v4 == 8);
switch (t1225) {
case INT64_C(1):
{
t1224 = 2;
break;
}
default: {
t1224 = 1;
break;
}
}
t1222 = t1224;
break;
}
}
v9 = t1222;
S_5_Host * t1226 = v0->f0;
void * t1227 = t1226->f2;
double t1228 = v8.f0;
double t1229 = v8.f1;
int32_t t1230 = v0->f2;
int64_t t1231 = f_flags(v3);
int32_t t1232 = f_modifiers(t1231);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)t1227)(t1227, v9, ((float)t1228), ((float)t1229), (0.0f), (0.0f), ((int64_t)t1230), t1232);
}

}

}
static void f__hover(S_5_Phone * v0, void * v1, void * v2) {
S_8_Pair v3;
S_8_Pair t1233 = f_place_of_touch(v2, v1);
v3 = t1233;
S_5_Host * t1234 = v0->f0;
void * t1235 = t1234->f2;
double t1236 = v3.f0;
double t1237 = v3.f1;
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)t1235)(t1235, 2, ((float)t1236), ((float)t1237), (0.0f), (0.0f), INT64_C(0), 0);
}
static void f__scroll(S_5_Phone * v0, void * v1, void * v2) {
S_8_Pair v3;
S_8_Pair v4;
S_8_Pair t1238 = f_moved_by(v2, v1);
v3 = t1238;
f_set_moved_by(v2, (0.0), (0.0), v1);
S_8_Pair t1239 = f_place_of_touch(v2, v1);
v4 = t1239;
double t1240 = v3.f0;
uint8_t t1241 = (t1240 != (0.0));
if (!t1241) {
double t1242 = v3.f1;
t1241 = (t1242 != (0.0));
}
if (t1241) {
S_5_Host * t1243 = v0->f0;
void * t1244 = t1243->f2;
double t1245 = v4.f0;
double t1246 = v4.f1;
double t1247 = v3.f0;
double t1248 = v3.f1;
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)t1244)(t1244, 3, ((float)t1245), ((float)t1246), (((float)t1247) / (40.0f)), (((float)t1248) / (40.0f)), INT64_C(0), 0);
}
}
static void f__keyboard(S_5_Phone * v0, void * v1, void * v2) {
S_8_Rect v3;
S_8_Rect v4;
S_8_Rect v5;
static const struct { int32_t len; char d[9]; } s1249 = { 8, { 117,115,101,114,73,110,102,111,0 } };
void * t1250 = f_send_objc(v2, ((tn_str *)&s1249));
static const struct { int32_t len; char d[30]; } s1251 = { 29, { 85,73,75,101,121,98,111,97,114,100,70,114,97,109,101,69,110,100,85,115,101,114,73,110,102,111,75,101,121,0 } };
void * t1252 = f_constant(((tn_str *)&s1251));
void * t1253 = f_value_of(t1250, t1252);
S_8_Rect t1254 = f_rect_of(t1253);
v3 = t1254;
double t1255 = v3.f0;
double t1256 = v3.f1;
double t1257 = v3.f2;
double t1258 = v3.f3;
void * t1259 = f__screen(v1);
static const struct { int32_t len; char d[16]; } s1260 = { 15, { 99,111,111,114,100,105,110,97,116,101,83,112,97,99,101,0 } };
void * t1261 = f_send_objc(t1259, ((tn_str *)&s1260));
S_8_Rect t1262 = f_rect_from(v1, t1255, t1256, t1257, t1258, t1261);
v4 = t1262;
S_8_Rect t1263 = f_bounds(v1);
v5 = t1263;
S_5_Host * t1264 = v0->f0;
void * t1265 = t1264->f7;
double t1266 = v5.f1;
double t1267 = v5.f3;
double t1268 = v4.f1;
double t1269 = tn_max_f64((0.0), ((t1266 + t1267) - t1268));
((void (*)(void *, double))*(void **)t1265)(t1265, t1269);
}
static inline uint8_t f__resign(S_5_Phone * v0, void * v1) {
uint8_t v2;
void * t1270 = v0->f4;
static const struct { int32_t len; char d[21]; } s1272 = { 20, { 114,101,115,105,103,110,70,105,114,115,116,82,101,115,112,111,110,100,101,114,0 } };
static void *sel1271;
if (!sel1271) sel1271 = f_objc_sel_literal(((tn_str *)&s1272));
uint8_t t1273 = f_above_yes(v1, t1270, sel1271);
v2 = t1273;
if (v2) {
S_5_Host * t1274 = v0->f0;
void * t1275 = t1274->f6;
((void (*)(void *))*(void **)t1275)(t1275);
}
return v2;
}
static inline uint8_t f__is_text(void * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int64_t t1276 = f_length(v0);
if (__builtin_expect((int32_t)t1276 != t1276, 0)) tn_panic(17, 100663432, t1276, 4);
v1 = ((int32_t)t1276);
int32_t t1277 = v1;
{
for (v2 = 0; v2 < t1277; v2++) { 
int32_t t1279 = f_unit(v0, ((int64_t)v2));
v3 = t1279;
uint8_t t1280 = (v3 < 32);
if (!t1280) {
t1280 = (v3 == 127);
}
uint8_t t1281 = t1280;
if (!t1281) {
uint8_t t1282 = (v3 >= 63232);
if (t1282) {
t1282 = (v3 <= 63743);
}
t1281 = t1282;
}
if (t1281) {
return 0;
}
}

}

return (v1 > 0);
}
static void f__presses(S_5_Phone * v0, void * v1, uint8_t v2) {
void * v3;
int32_t v4;
void * v5;
int64_t v6;
void * v7;
static const struct { int32_t len; char d[11]; } s1283 = { 10, { 97,108,108,79,98,106,101,99,116,115,0 } };
void * t1284 = f_send_objc(v1, ((tn_str *)&s1283));
v3 = t1284;
int64_t t1285 = f_count(v3);
if (__builtin_expect((int32_t)t1285 != t1285, 0)) tn_panic(17, 100663443, t1285, 4);
int32_t t1286 = ((int32_t)t1285);
{
for (v4 = 0; v4 < t1286; v4++) { 
void * t1288 = f_at(v3, ((int64_t)v4));
static const struct { int32_t len; char d[4]; } s1289 = { 3, { 107,101,121,0 } };
void * t1290 = f_send_objc(t1288, ((tn_str *)&s1289));
v5 = t1290;
uint8_t t1291 = f_is_nil(v5);
if (t1291) {
continue;
}
int64_t t1292 = f_flags(v5);
v6 = t1292;
S_5_Host * t1293 = v0->f0;
void * t1294 = t1293->f2;
int32_t t1295;
uint8_t t1296 = v2;
switch (t1296) {
case INT64_C(1):
{
t1295 = 4;
break;
}
default: {
t1295 = 5;
break;
}
}
int64_t t1297 = f_hid_code(v5);
int32_t t1298 = f_modifiers(v6);
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)t1294)(t1294, t1295, (0.0f), (0.0f), (0.0f), (0.0f), t1297, t1298);
uint8_t t1299 = (!v2);
if (!t1299) {
t1299 = ((v6 & INT64_C(1310720)) != INT64_C(0));
}
uint8_t t1300 = t1299;
if (!t1300) {
S_5_Host * t1301 = v0->f0;
void * t1302 = t1301->f5;
uint8_t t1303 = ((uint8_t (*)(void *))*(void **)t1302)(t1302);
t1300 = t1303;
}
if (t1300) {
continue;
}
void * t1304 = f_characters(v5);
v7 = t1304;
uint8_t t1305 = f__is_text(v7);
if (t1305) {
S_5_Host * t1306 = v0->f0;
void * t1307 = t1306->f3;
tn_str * t1308 = f_text(v7);
((void (*)(void *, tn_str *))*(void **)t1307)(t1307, t1308);
}
}

}

}
static void f__seen(S_5_Phone * v0, void * v1, uint8_t v2) {
void * t1309 = v0->f5;
static const struct { int32_t len; char d[15]; } s1311 = { 14, { 118,105,101,119,68,105,100,65,112,112,101,97,114,58,0 } };
static void *sel1310;
if (!sel1310) sel1310 = f_objc_sel_literal(((tn_str *)&s1311));
f_above_bool(v1, t1309, sel1310, v2);
S_5_Host * t1312 = v0->f0;
void * t1313 = t1312->f5;
uint8_t t1314 = ((uint8_t (*)(void *))*(void **)t1313)(t1313);
if ((!t1314)) {
uint8_t t1315 = f_become_first(v1);
}
}
static void f_keyboard(void * v0, uint8_t v1) {
void * v2;
char *mark = tn_mark();
tn_objc_pool();
void * t1316 = f_borrow(v0);
v2 = t1316;
uint8_t t1317 = f_is_first(v2);
if ((v1 == t1317)) {
{ tn_release(mark); return; }
}
if (v1) {
uint8_t t1318 = f_become_first(v2);
{ tn_release(mark); return; }
}
uint8_t t1319 = f_resign_first(v2);
void * t1320 = f_window_of(v2);
static const struct { int32_t len; char d[19]; } s1321 = { 18, { 114,111,111,116,86,105,101,119,67,111,110,116,114,111,108,108,101,114,0 } };
void * t1322 = f_send_objc(t1320, ((tn_str *)&s1321));
uint8_t t1323 = f_become_first(t1322);
tn_release(mark);
}
static void f__loaded(S_5_Phone * v0, void * v1) {
void * v2;
void * v3;
void * t1324 = v0->f5;
static const struct { int32_t len; char d[12]; } s1326 = { 11, { 118,105,101,119,68,105,100,76,111,97,100,0 } };
static void *sel1325;
if (!sel1325) sel1325 = f_objc_sel_literal(((tn_str *)&s1326));
f_above(v1, t1324, sel1325);
static const struct { int32_t len; char d[5]; } s1327 = { 4, { 118,105,101,119,0 } };
void * t1328 = f_send_objc(v1, ((tn_str *)&s1327));
v2 = t1328;
f_layout_now(v2);
S_5_Host * t1329 = v0->f0;
void * t1330 = t1329->f8;
void * t1331 = f_raw(v2);
void * t1332 = f_layer_of(v2);
void * t1333 = f_raw(t1332);
((void (*)(void *, void *, void *))*(void **)t1330)(t1330, t1331, t1333);
S_5_Host * t1334 = v0->f0;
void * t1335 = t1334->f10;
((void (*)(void *))*(void **)t1335)(t1335);
static const struct { int32_t len; char d[5]; } s1337 = { 4, { 116,105,99,107,0 } };
static void *sel1336;
if (!sel1336) sel1336 = f_objc_sel_literal(((tn_str *)&s1337));
void * t1338 = f_display_link(v1, sel1336);
v3 = t1338;
v0->f6 = v3;
f_frame_rate(v3, (30.0f), (120.0f), (60.0f));
static const struct { int32_t len; char d[10]; } s1339 = { 9, { 78,83,82,117,110,76,111,111,112,0 } };
void * t1340 = f_cls(((tn_str *)&s1339));
static const struct { int32_t len; char d[12]; } s1341 = { 11, { 109,97,105,110,82,117,110,76,111,111,112,0 } };
void * t1342 = f_send_objc(t1340, ((tn_str *)&s1341));
static const struct { int32_t len; char d[21]; } s1343 = { 20, { 78,83,82,117,110,76,111,111,112,67,111,109,109,111,110,77,111,100,101,115,0 } };
void * t1344 = f_constant(((tn_str *)&s1343));
f_add_link(v3, t1342, t1344);
}
static void f__turn_phone(S_5_Phone * v0) {
void * v1;
void * t1345 = f_pool();
v1 = t1345;
S_5_Host * t1346 = v0->f0;
void * t1347 = t1346->f9;
((void (*)(void *))*(void **)t1347)(t1347);
f_drain(v1);
}
static void f__connect(S_5_Phone * v0, void * v1, void * v2, void * v3) {
static const struct { int32_t len; char d[14]; } s1348 = { 13, { 85,73,87,105,110,100,111,119,83,99,101,110,101,0 } };
uint8_t t1349 = f_is_a(v2, ((tn_str *)&s1348));
if ((!t1349)) {
return;
}
void * t1350 = v0->f7;
uint8_t t1351 = f_is_nil(t1350);
if (t1351) {
static const struct { int32_t len; char d[9]; } s1352 = { 8, { 85,73,87,105,110,100,111,119,0 } };
void * t1353 = f_cls(((tn_str *)&s1352));
void * t1354 = f_new_phone_window(t1353, v2);
v0->f7 = t1354;
void * t1355 = v0->f7;
static const struct { int32_t len; char d[19]; } s1356 = { 18, { 78,101,109,105,86,105,101,119,67,111,110,116,114,111,108,108,101,114,0 } };
void * t1357 = f_new(((tn_str *)&s1356));
f_set_root(t1355, t1357);
} else {
void * t1358 = v0->f7;
f_set_scene(t1358, v2);
}
void * t1359 = v0->f7;
f_show_window(t1359);
static const struct { int32_t len; char d[11]; } s1361 = { 10, { 110,101,109,105,76,105,110,107,115,58,0 } };
static void *sel1360;
if (!sel1360) sel1360 = f_objc_sel_literal(((tn_str *)&s1361));
f_later(v1, sel1360, v3, 0);
}
static void f__links(void * v0) {
void * v1;
int32_t v2;
static const struct { int32_t len; char d[12]; } s1362 = { 11, { 85,82,76,67,111,110,116,101,120,116,115,0 } };
void * t1363 = f_send_objc(v0, ((tn_str *)&s1362));
f__open_links(t1363);
static const struct { int32_t len; char d[15]; } s1364 = { 14, { 117,115,101,114,65,99,116,105,118,105,116,105,101,115,0 } };
void * t1365 = f_send_objc(v0, ((tn_str *)&s1364));
static const struct { int32_t len; char d[11]; } s1366 = { 10, { 97,108,108,79,98,106,101,99,116,115,0 } };
void * t1367 = f_send_objc(t1365, ((tn_str *)&s1366));
v1 = t1367;
int64_t t1368 = f_count(v1);
if (__builtin_expect((int32_t)t1368 != t1368, 0)) tn_panic(17, 100663507, t1368, 4);
int32_t t1369 = ((int32_t)t1368);
{
for (v2 = 0; v2 < t1369; v2++) { 
void * t1371 = f_at(v1, ((int64_t)v2));
f__activity(t1371);
}

}

}
static void f__open_links(void * v0) {
void * v1;
void * v2;
void * v3;
int32_t v4;
void * v5;
void * v6;
void * v7;
char *mark = tn_mark();
tn_objc_pool();
void * t1372 = f__app();
v1 = t1372;
static const struct { int32_t len; char d[9]; } s1373 = { 8, { 100,101,108,101,103,97,116,101,0 } };
void * t1374 = f_send_objc(v1, ((tn_str *)&s1373));
v2 = t1374;
static const struct { int32_t len; char d[29]; } s1376 = { 28, { 97,112,112,108,105,99,97,116,105,111,110,58,111,112,101,110,85,82,76,58,111,112,116,105,111,110,115,58,0 } };
static void *sel1375;
if (!sel1375) sel1375 = f_objc_sel_literal(((tn_str *)&s1376));
uint8_t t1377 = f_answers(v2, sel1375);
if ((!t1377)) {
{ tn_release(mark); return; }
}
static const struct { int32_t len; char d[11]; } s1378 = { 10, { 97,108,108,79,98,106,101,99,116,115,0 } };
void * t1379 = f_send_objc(v0, ((tn_str *)&s1378));
v3 = t1379;
int64_t t1380 = f_count(v3);
if (__builtin_expect((int32_t)t1380 != t1380, 0)) tn_panic(17, 100663516, t1380, 4);
int32_t t1381 = ((int32_t)t1380);
void *op1382 = tn_objc_loop(); int64_t oc1382 = 0;
char *m1382 = tn_mark();
{
for (v4 = 0; v4 < t1381; v4++) { tn_release(m1382); tn_objc_round(op1382, &oc1382);
void * t1384 = f_at(v3, ((int64_t)v4));
v5 = t1384;
static const struct { int32_t len; char d[8]; } s1385 = { 7, { 111,112,116,105,111,110,115,0 } };
void * t1386 = f_send_objc(v5, ((tn_str *)&s1385));
v6 = t1386;
static const struct { int32_t len; char d[20]; } s1387 = { 19, { 78,83,77,117,116,97,98,108,101,68,105,99,116,105,111,110,97,114,121,0 } };
void * t1388 = f_cls(((tn_str *)&s1387));
static const struct { int32_t len; char d[11]; } s1389 = { 10, { 100,105,99,116,105,111,110,97,114,121,0 } };
void * t1390 = f_send_objc(t1388, ((tn_str *)&s1389));
v7 = t1390;
static const struct { int32_t len; char d[18]; } s1391 = { 17, { 115,111,117,114,99,101,65,112,112,108,105,99,97,116,105,111,110,0 } };
void * t1392 = f_send_objc(v6, ((tn_str *)&s1391));
static const struct { int32_t len; char d[48]; } s1393 = { 47, { 85,73,65,112,112,108,105,99,97,116,105,111,110,79,112,101,110,85,82,76,79,112,116,105,111,110,115,83,111,117,114,99,101,65,112,112,108,105,99,97,116,105,111,110,75,101,121,0 } };
void * t1394 = f_constant(((tn_str *)&s1393));
f_put(v7, t1392, t1394);
static const struct { int32_t len; char d[11]; } s1395 = { 10, { 97,110,110,111,116,97,116,105,111,110,0 } };
void * t1396 = f_send_objc(v6, ((tn_str *)&s1395));
static const struct { int32_t len; char d[41]; } s1397 = { 40, { 85,73,65,112,112,108,105,99,97,116,105,111,110,79,112,101,110,85,82,76,79,112,116,105,111,110,115,65,110,110,111,116,97,116,105,111,110,75,101,121,0 } };
void * t1398 = f_constant(((tn_str *)&s1397));
f_put(v7, t1396, t1398);
uint8_t t1399 = f_open_in_place(v6);
void * t1400 = f_number_of(t1399);
static const struct { int32_t len; char d[42]; } s1401 = { 41, { 85,73,65,112,112,108,105,99,97,116,105,111,110,79,112,101,110,85,82,76,79,112,116,105,111,110,115,79,112,101,110,73,110,80,108,97,99,101,75,101,121,0 } };
void * t1402 = f_constant(((tn_str *)&s1401));
f_put(v7, t1400, t1402);
static const struct { int32_t len; char d[4]; } s1403 = { 3, { 85,82,76,0 } };
void * t1404 = f_send_objc(v5, ((tn_str *)&s1403));
uint8_t t1405 = f_give_url(v2, v1, t1404, v7);
}
tn_release(m1382); tn_objc_round(op1382, &oc1382);
}

tn_release(mark);
}
static inline void f__nothing(void * v0) {
}
static void f__activity(void * v0) {
void * v1;
void * v2;
void * v3;
void * t1406 = f__app();
v1 = t1406;
static const struct { int32_t len; char d[9]; } s1407 = { 8, { 100,101,108,101,103,97,116,101,0 } };
void * t1408 = f_send_objc(v1, ((tn_str *)&s1407));
v2 = t1408;
static const struct { int32_t len; char d[53]; } s1410 = { 52, { 97,112,112,108,105,99,97,116,105,111,110,58,99,111,110,116,105,110,117,101,85,115,101,114,65,99,116,105,118,105,116,121,58,114,101,115,116,111,114,97,116,105,111,110,72,97,110,100,108,101,114,58,0 } };
static void *sel1409;
if (!sel1409) sel1409 = f_objc_sel_literal(((tn_str *)&s1410));
uint8_t t1411 = f_answers(v2, sel1409);
if ((!t1411)) {
return;
}
static void *const k1412 = (void *)f__activity_lambda;
void * t1413 = f_block1(((void *)&k1412));
uint8_t t1414 = f_give_activity(v2, v1, v0, t1413);
}
static void f__away(S_5_Phone * v0) {
void * t1415 = v0->f6;
f_set_paused(t1415, 1);
S_5_Host * t1416 = v0->f0;
void * t1417 = t1416->f2;
f_simple(t1417, 13);
}
static void f__again(S_5_Phone * v0) {
S_5_Host * t1418 = v0->f0;
void * t1419 = t1418->f10;
((void (*)(void *))*(void **)t1419)(t1419);
void * t1420 = v0->f6;
f_set_paused(t1420, 0);
S_5_Host * t1421 = v0->f0;
void * t1422 = t1421->f2;
f_simple(t1422, 12);
}
static void * f__layer_class(void * v0) {
static const struct { int32_t len; char d[13]; } s1423 = { 12, { 67,65,77,101,116,97,108,76,97,121,101,114,0 } };
void * t1424 = f_cls(((tn_str *)&s1423));
return t1424;
}
static inline uint8_t f__yes_phone(void * v0) {
return 1;
}
static inline int64_t f__no(void * v0) {
return INT64_C(1);
}
static inline int64_t f__done(void * v0) {
return INT64_C(9);
}
static inline int64_t f__zero(void * v0) {
return INT64_C(0);
}
static void f__on_phone(void * v0, tn_str * v1, void * v2) {
static const struct { int32_t len; char d[5]; } s1425 = { 4, { 118,64,58,64,0 } };
void * t1426 = f_block2(v2);
uint8_t t1427 = f_method(v0, v1, ((tn_str *)&s1425), t1426);
}
static void f__on2(void * v0, tn_str * v1, void * v2) {
static const struct { int32_t len; char d[6]; } s1428 = { 5, { 118,64,58,64,64,0 } };
void * t1429 = f_block3(v2);
uint8_t t1430 = f_method(v0, v1, ((tn_str *)&s1428), t1429);
}
static void f__gives(void * v0, tn_str * v1, void * v2) {
static const struct { int32_t len; char d[4]; } s1431 = { 3, { 113,64,58,0 } };
void * t1432 = f__gives_long(v2);
void * t1433 = f_take(t1432);
uint8_t t1434 = f_method(v0, v1, ((tn_str *)&s1431), t1433);
}
static inline void * f__four(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void * f__three_yes(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline uint8_t f__launched(void * v0, void * v1, void * v2) {
return 1;
}
static inline int32_t f_run_phone(int32_t v0, void * v1, double v2, S_5_Host * v3) {
void * v4;
S_5_Phone * v5;
void * v6;
void * v7;
void * v8;
tn_str * v9;
void * v10;
tn_str * v11;
void * v12;
void * v13;
void * v14;
void * v15;
void * v16;
void * v17;
void * v18;
void * v19;
void * v20;
void * v21;
void * v22;
void * v23;
void * v24;
void * v25;
void * v26;
void * v27;
void * v28;
void * v29;
void * v30;
void * v31;
void * v32;
void * v33;
void * v34;
void * v35;
void * v36;
void * v37;
void * v38;
void * v39;
void * v40;
void * v41;
void * v42;
void * v43;
void * v44;
tn_str * v45;
void * v46;
void * v47;
uint8_t v48;
void * v49;
void * v50;
void * v51;
void * v52;
void * v53;
void * v54;
void * v55;
void * v56;
void * v57;
void * v58;
void * v59;
void * v60;
void * v61;
void * v62;
void * v63;
void * v64;
void * v65;
void * v66;
void * v67;
void * v68;
void * v69;
void * v70;
void * v71;
void * v72;
void * v73;
void * v74;
void * v75;
void * v76;
void * v77;
void * v78;
void * v79;
void * v80;
void * v81;
void * v82;
void * v83;
void * v84;
void * v85;
void * v86;
void * v87;
void * t1435 = f_nil();
v4 = t1435;
S_5_Phone * t1436 = tn_alloc(sizeof(S_5_Phone));
t1436->f0 = v3;
t1436->f1 = v2;
t1436->f2 = 0;
t1436->f3 = v4;
t1436->f4 = v4;
t1436->f5 = v4;
t1436->f6 = v4;
t1436->f7 = v4;
v5 = t1436;
void * t1437;
static const struct { int32_t len; char d[7]; } s1438 = { 6, { 85,73,86,105,101,119,0 } };
static const struct { int32_t len; char d[14]; } s1439 = { 13, { 78,101,109,105,77,101,116,97,108,86,105,101,119,0 } };
static const struct { int32_t len; char d[11]; } s1440 = { 10, { 85,73,75,101,121,73,110,112,117,116,0 } };
tn_arr * t1441 = tn_arr_new(1, 8, 100663573);
((tn_str * *)t1441->p)[0] = ((tn_str *)&s1440);
tn_enum * t1442 = f_subclass(((tn_str *)&s1438), ((tn_str *)&s1439), t1441);
tn_enum * t1443 = t1442;
switch (t1443->tag) {
case INT64_C(0):
{
v6 = ((V0_0 *)t1443)->f0;
t1437 = v6;
break;
}
case INT64_C(1):
{
t1437 = v4;
break;
}
default: __builtin_unreachable();
}
v7 = t1437;
v5->f4 = v7;
void * t1444 = f_class_of(v7);
static const struct { int32_t len; char d[11]; } s1445 = { 10, { 108,97,121,101,114,67,108,97,115,115,0 } };
static const struct { int32_t len; char d[4]; } s1446 = { 3, { 35,64,58,0 } };
static void *const k1447 = (void *)f_run_lambda_phone;
void * t1448 = f_block1_id(((void *)&k1447));
uint8_t t1449 = f_method(t1444, ((tn_str *)&s1445), ((tn_str *)&s1446), t1448);
static const struct { int32_t len; char d[19]; } s1450 = { 18, { 97,117,116,111,99,111,114,114,101,99,116,105,111,110,84,121,112,101,0 } };
static const struct { int32_t len; char d[18]; } s1451 = { 17, { 115,112,101,108,108,67,104,101,99,107,105,110,103,84,121,112,101,0 } };
static const struct { int32_t len; char d[16]; } s1452 = { 15, { 115,109,97,114,116,81,117,111,116,101,115,84,121,112,101,0 } };
static const struct { int32_t len; char d[16]; } s1453 = { 15, { 115,109,97,114,116,68,97,115,104,101,115,84,121,112,101,0 } };
tn_arr * t1454 = tn_arr_new(4, 8, 100663577);
((tn_str * *)t1454->p)[0] = ((tn_str *)&s1450);
((tn_str * *)t1454->p)[1] = ((tn_str *)&s1451);
((tn_str * *)t1454->p)[2] = ((tn_str *)&s1452);
((tn_str * *)t1454->p)[3] = ((tn_str *)&s1453);
tn_arr * t1455 = t1454;
int32_t t1456 = t1455->len;
for (int64_t it1455 = 0; it1455 < t1456; it1455++) { 
v9 = ((tn_str * *)t1455->p)[it1455];
static void *const k1458 = (void *)f_run_lambda_phone_604;
f__gives(v7, v9, ((void *)&k1458));
}


static const struct { int32_t len; char d[23]; } s1459 = { 22, { 97,117,116,111,99,97,112,105,116,97,108,105,122,97,116,105,111,110,84,121,112,101,0 } };
static const struct { int32_t len; char d[13]; } s1460 = { 12, { 107,101,121,98,111,97,114,100,84,121,112,101,0 } };
tn_arr * t1461 = tn_arr_new(2, 8, 100663578);
((tn_str * *)t1461->p)[0] = ((tn_str *)&s1459);
((tn_str * *)t1461->p)[1] = ((tn_str *)&s1460);
tn_arr * t1462 = t1461;
int32_t t1463 = t1462->len;
for (int64_t it1462 = 0; it1462 < t1463; it1462++) { 
v11 = ((tn_str * *)t1462->p)[it1462];
static void *const k1465 = (void *)f_run_lambda_phone_605;
f__gives(v7, v11, ((void *)&k1465));
}


static const struct { int32_t len; char d[14]; } s1466 = { 13, { 114,101,116,117,114,110,75,101,121,84,121,112,101,0 } };
static void *const k1467 = (void *)f_run_lambda_phone_606;
f__gives(v7, ((tn_str *)&s1466), ((void *)&k1467));
static const struct { int32_t len; char d[24]; } s1468 = { 23, { 99,97,110,66,101,99,111,109,101,70,105,114,115,116,82,101,115,112,111,110,100,101,114,0 } };
static const struct { int32_t len; char d[4]; } s1469 = { 3, { 66,64,58,0 } };
void * t1470 = tn_alloc(16);
*(void **)t1470 = (void *)f_run_lambda_phone_607;
*(S_5_Phone * *)((char *)t1470 + 8) = v5;
void * t1471 = f_block1_bool(t1470);
uint8_t t1472 = f_method(v7, ((tn_str *)&s1468), ((tn_str *)&s1469), t1471);
static const struct { int32_t len; char d[8]; } s1473 = { 7, { 104,97,115,84,101,120,116,0 } };
static const struct { int32_t len; char d[4]; } s1474 = { 3, { 66,64,58,0 } };
static void *const k1475 = (void *)f_run_lambda_phone_608;
void * t1476 = f_block1_bool(((void *)&k1475));
uint8_t t1477 = f_method(v7, ((tn_str *)&s1473), ((tn_str *)&s1474), t1476);
static const struct { int32_t len; char d[12]; } s1478 = { 11, { 105,110,115,101,114,116,84,101,120,116,58,0 } };
void * t1479 = tn_alloc(16);
*(void **)t1479 = (void *)f_run_lambda_phone_609;
*(S_5_Phone * *)((char *)t1479 + 8) = v5;
f__on_phone(v7, ((tn_str *)&s1478), t1479);
static const struct { int32_t len; char d[15]; } s1480 = { 14, { 100,101,108,101,116,101,66,97,99,107,119,97,114,100,0 } };
static const struct { int32_t len; char d[4]; } s1481 = { 3, { 118,64,58,0 } };
void * t1482 = tn_alloc(16);
*(void **)t1482 = (void *)f_run_lambda_phone_610;
*(S_5_Phone * *)((char *)t1482 + 8) = v5;
void * t1483 = f_block1(t1482);
uint8_t t1484 = f_method(v7, ((tn_str *)&s1480), ((tn_str *)&s1481), t1483);
static const struct { int32_t len; char d[21]; } s1485 = { 20, { 114,101,115,105,103,110,70,105,114,115,116,82,101,115,112,111,110,100,101,114,0 } };
static const struct { int32_t len; char d[4]; } s1486 = { 3, { 66,64,58,0 } };
void * t1487 = tn_alloc(16);
*(void **)t1487 = (void *)f_run_lambda_phone_611;
*(S_5_Phone * *)((char *)t1487 + 8) = v5;
void * t1488 = f_block1_bool(t1487);
uint8_t t1489 = f_method(v7, ((tn_str *)&s1485), ((tn_str *)&s1486), t1488);
static const struct { int32_t len; char d[15]; } s1490 = { 14, { 107,101,121,98,111,97,114,100,70,114,97,109,101,58,0 } };
void * t1491 = tn_alloc(16);
*(void **)t1491 = (void *)f_run_lambda_phone_612;
*(S_5_Phone * *)((char *)t1491 + 8) = v5;
f__on_phone(v7, ((tn_str *)&s1490), t1491);
static const struct { int32_t len; char d[14]; } s1492 = { 13, { 107,101,121,98,111,97,114,100,72,105,100,101,58,0 } };
void * t1493 = tn_alloc(16);
*(void **)t1493 = (void *)f_run_lambda_phone_613;
*(S_5_Phone * *)((char *)t1493 + 8) = v5;
f__on_phone(v7, ((tn_str *)&s1492), t1493);
static const struct { int32_t len; char d[15]; } s1494 = { 14, { 108,97,121,111,117,116,83,117,98,118,105,101,119,115,0 } };
static const struct { int32_t len; char d[4]; } s1495 = { 3, { 118,64,58,0 } };
void * t1496 = tn_alloc(16);
*(void **)t1496 = (void *)f_run_lambda_phone_614;
*(S_5_Phone * *)((char *)t1496 + 8) = v5;
void * t1497 = f_block1(t1496);
uint8_t t1498 = f_method(v7, ((tn_str *)&s1494), ((tn_str *)&s1495), t1497);
static const struct { int32_t len; char d[24]; } s1499 = { 23, { 115,97,102,101,65,114,101,97,73,110,115,101,116,115,68,105,100,67,104,97,110,103,101,0 } };
static const struct { int32_t len; char d[4]; } s1500 = { 3, { 118,64,58,0 } };
void * t1501 = tn_alloc(16);
*(void **)t1501 = (void *)f_run_lambda_phone_615;
*(S_5_Phone * *)((char *)t1501 + 8) = v5;
void * t1502 = f_block1(t1501);
uint8_t t1503 = f_method(v7, ((tn_str *)&s1499), ((tn_str *)&s1500), t1502);
static const struct { int32_t len; char d[24]; } s1504 = { 23, { 116,111,117,99,104,101,115,66,101,103,97,110,58,119,105,116,104,69,118,101,110,116,58,0 } };
void * t1505 = tn_alloc(16);
*(void **)t1505 = (void *)f_run_lambda_phone_616;
*(S_5_Phone * *)((char *)t1505 + 8) = v5;
f__on2(v7, ((tn_str *)&s1504), t1505);
static const struct { int32_t len; char d[24]; } s1506 = { 23, { 116,111,117,99,104,101,115,77,111,118,101,100,58,119,105,116,104,69,118,101,110,116,58,0 } };
void * t1507 = tn_alloc(16);
*(void **)t1507 = (void *)f_run_lambda_phone_617;
*(S_5_Phone * *)((char *)t1507 + 8) = v5;
f__on2(v7, ((tn_str *)&s1506), t1507);
static const struct { int32_t len; char d[24]; } s1508 = { 23, { 116,111,117,99,104,101,115,69,110,100,101,100,58,119,105,116,104,69,118,101,110,116,58,0 } };
void * t1509 = tn_alloc(16);
*(void **)t1509 = (void *)f_run_lambda_phone_618;
*(S_5_Phone * *)((char *)t1509 + 8) = v5;
f__on2(v7, ((tn_str *)&s1508), t1509);
static const struct { int32_t len; char d[28]; } s1510 = { 27, { 116,111,117,99,104,101,115,67,97,110,99,101,108,108,101,100,58,119,105,116,104,69,118,101,110,116,58,0 } };
void * t1511 = tn_alloc(16);
*(void **)t1511 = (void *)f_run_lambda_phone_619;
*(S_5_Phone * *)((char *)t1511 + 8) = v5;
f__on2(v7, ((tn_str *)&s1510), t1511);
static const struct { int32_t len; char d[7]; } s1512 = { 6, { 104,111,118,101,114,58,0 } };
void * t1513 = tn_alloc(16);
*(void **)t1513 = (void *)f_run_lambda_phone_620;
*(S_5_Phone * *)((char *)t1513 + 8) = v5;
f__on_phone(v7, ((tn_str *)&s1512), t1513);
static const struct { int32_t len; char d[8]; } s1514 = { 7, { 115,99,114,111,108,108,58,0 } };
void * t1515 = tn_alloc(16);
*(void **)t1515 = (void *)f_run_lambda_phone_621;
*(S_5_Phone * *)((char *)t1515 + 8) = v5;
f__on_phone(v7, ((tn_str *)&s1514), t1515);
f_register_objc(v7);
void * t1516;
static const struct { int32_t len; char d[17]; } s1517 = { 16, { 85,73,86,105,101,119,67,111,110,116,114,111,108,108,101,114,0 } };
static const struct { int32_t len; char d[19]; } s1518 = { 18, { 78,101,109,105,86,105,101,119,67,111,110,116,114,111,108,108,101,114,0 } };
tn_arr * t1519 = tn_arr_new(0, 8, 100663597);
tn_enum * t1520 = f_subclass(((tn_str *)&s1517), ((tn_str *)&s1518), t1519);
tn_enum * t1521 = t1520;
switch (t1521->tag) {
case INT64_C(0):
{
v42 = ((V0_0 *)t1521)->f0;
t1516 = v42;
break;
}
case INT64_C(1):
{
t1516 = v4;
break;
}
default: __builtin_unreachable();
}
v43 = t1516;
v5->f5 = v43;
static const struct { int32_t len; char d[9]; } s1522 = { 8, { 108,111,97,100,86,105,101,119,0 } };
static const struct { int32_t len; char d[4]; } s1523 = { 3, { 118,64,58,0 } };
void * t1524 = tn_alloc(16);
*(void **)t1524 = (void *)f_run_lambda_phone_622;
*(S_5_Phone * *)((char *)t1524 + 8) = v5;
void * t1525 = f_block1(t1524);
uint8_t t1526 = f_method(v43, ((tn_str *)&s1522), ((tn_str *)&s1523), t1525);
static const struct { int32_t len; char d[24]; } s1527 = { 23, { 99,97,110,66,101,99,111,109,101,70,105,114,115,116,82,101,115,112,111,110,100,101,114,0 } };
static const struct { int32_t len; char d[23]; } s1528 = { 22, { 112,114,101,102,101,114,115,83,116,97,116,117,115,66,97,114,72,105,100,100,101,110,0 } };
static const struct { int32_t len; char d[31]; } s1529 = { 30, { 112,114,101,102,101,114,115,72,111,109,101,73,110,100,105,99,97,116,111,114,65,117,116,111,72,105,100,100,101,110,0 } };
tn_arr * t1530 = tn_arr_new(3, 8, 100663600);
((tn_str * *)t1530->p)[0] = ((tn_str *)&s1527);
((tn_str * *)t1530->p)[1] = ((tn_str *)&s1528);
((tn_str * *)t1530->p)[2] = ((tn_str *)&s1529);
tn_arr * t1531 = t1530;
int32_t t1532 = t1531->len;
for (int64_t it1531 = 0; it1531 < t1532; it1531++) { 
v45 = ((tn_str * *)t1531->p)[it1531];
static const struct { int32_t len; char d[4]; } s1534 = { 3, { 66,64,58,0 } };
static void *const k1535 = (void *)f_run_lambda_phone_623;
void * t1536 = f_block1_bool(((void *)&k1535));
uint8_t t1537 = f_method(v43, v45, ((tn_str *)&s1534), t1536);
}


static const struct { int32_t len; char d[15]; } s1538 = { 14, { 118,105,101,119,68,105,100,65,112,112,101,97,114,58,0 } };
static const struct { int32_t len; char d[5]; } s1539 = { 4, { 118,64,58,66,0 } };
void * t1540 = tn_alloc(16);
*(void **)t1540 = (void *)f_run_lambda_phone_624;
*(S_5_Phone * *)((char *)t1540 + 8) = v5;
void * t1541 = f__with_bool(t1540);
void * t1542 = f_take(t1541);
uint8_t t1543 = f_method(v43, ((tn_str *)&s1538), ((tn_str *)&s1539), t1542);
static const struct { int32_t len; char d[24]; } s1544 = { 23, { 112,114,101,115,115,101,115,66,101,103,97,110,58,119,105,116,104,69,118,101,110,116,58,0 } };
void * t1545 = tn_alloc(16);
*(void **)t1545 = (void *)f_run_lambda_phone_625;
*(S_5_Phone * *)((char *)t1545 + 8) = v5;
f__on2(v43, ((tn_str *)&s1544), t1545);
static const struct { int32_t len; char d[24]; } s1546 = { 23, { 112,114,101,115,115,101,115,69,110,100,101,100,58,119,105,116,104,69,118,101,110,116,58,0 } };
void * t1547 = tn_alloc(16);
*(void **)t1547 = (void *)f_run_lambda_phone_626;
*(S_5_Phone * *)((char *)t1547 + 8) = v5;
f__on2(v43, ((tn_str *)&s1546), t1547);
static const struct { int32_t len; char d[28]; } s1548 = { 27, { 112,114,101,115,115,101,115,67,97,110,99,101,108,108,101,100,58,119,105,116,104,69,118,101,110,116,58,0 } };
void * t1549 = tn_alloc(16);
*(void **)t1549 = (void *)f_run_lambda_phone_627;
*(S_5_Phone * *)((char *)t1549 + 8) = v5;
f__on2(v43, ((tn_str *)&s1548), t1549);
static const struct { int32_t len; char d[12]; } s1550 = { 11, { 118,105,101,119,68,105,100,76,111,97,100,0 } };
static const struct { int32_t len; char d[4]; } s1551 = { 3, { 118,64,58,0 } };
void * t1552 = tn_alloc(16);
*(void **)t1552 = (void *)f_run_lambda_phone_628;
*(S_5_Phone * *)((char *)t1552 + 8) = v5;
void * t1553 = f_block1(t1552);
uint8_t t1554 = f_method(v43, ((tn_str *)&s1550), ((tn_str *)&s1551), t1553);
static const struct { int32_t len; char d[5]; } s1555 = { 4, { 116,105,99,107,0 } };
static const struct { int32_t len; char d[4]; } s1556 = { 3, { 118,64,58,0 } };
void * t1557 = tn_alloc(16);
*(void **)t1557 = (void *)f_run_lambda_phone_629;
*(S_5_Phone * *)((char *)t1557 + 8) = v5;
void * t1558 = f_block1(t1557);
uint8_t t1559 = f_method(v43, ((tn_str *)&s1555), ((tn_str *)&s1556), t1558);
f_register_objc(v43);
void * t1560;
static const struct { int32_t len; char d[12]; } s1561 = { 11, { 85,73,82,101,115,112,111,110,100,101,114,0 } };
static const struct { int32_t len; char d[18]; } s1562 = { 17, { 78,101,109,105,83,99,101,110,101,68,101,108,101,103,97,116,101,0 } };
static const struct { int32_t len; char d[22]; } s1563 = { 21, { 85,73,87,105,110,100,111,119,83,99,101,110,101,68,101,108,101,103,97,116,101,0 } };
tn_arr * t1564 = tn_arr_new(1, 8, 100663610);
((tn_str * *)t1564->p)[0] = ((tn_str *)&s1563);
tn_enum * t1565 = f_subclass(((tn_str *)&s1561), ((tn_str *)&s1562), t1564);
tn_enum * t1566 = t1565;
switch (t1566->tag) {
case INT64_C(0):
{
v60 = ((V0_0 *)t1566)->f0;
t1560 = v60;
break;
}
case INT64_C(1):
{
t1560 = v4;
break;
}
default: __builtin_unreachable();
}
v61 = t1560;
static const struct { int32_t len; char d[36]; } s1567 = { 35, { 115,99,101,110,101,58,119,105,108,108,67,111,110,110,101,99,116,84,111,83,101,115,115,105,111,110,58,111,112,116,105,111,110,115,58,0 } };
static const struct { int32_t len; char d[7]; } s1568 = { 6, { 118,64,58,64,64,64,0 } };
void * t1569 = tn_alloc(16);
*(void **)t1569 = (void *)f_run_lambda_phone_630;
*(S_5_Phone * *)((char *)t1569 + 8) = v5;
void * t1570 = f__four(t1569);
void * t1571 = f_take(t1570);
uint8_t t1572 = f_method(v61, ((tn_str *)&s1567), ((tn_str *)&s1568), t1571);
static const struct { int32_t len; char d[11]; } s1573 = { 10, { 110,101,109,105,76,105,110,107,115,58,0 } };
static void *const k1574 = (void *)f_run_lambda_phone_631;
f__on_phone(v61, ((tn_str *)&s1573), ((void *)&k1574));
static const struct { int32_t len; char d[23]; } s1575 = { 22, { 115,99,101,110,101,87,105,108,108,82,101,115,105,103,110,65,99,116,105,118,101,58,0 } };
void * t1576 = tn_alloc(16);
*(void **)t1576 = (void *)f_run_lambda_phone_632;
*(S_5_Phone * *)((char *)t1576 + 8) = v5;
f__on_phone(v61, ((tn_str *)&s1575), t1576);
static const struct { int32_t len; char d[22]; } s1577 = { 21, { 115,99,101,110,101,68,105,100,66,101,99,111,109,101,65,99,116,105,118,101,58,0 } };
void * t1578 = tn_alloc(16);
*(void **)t1578 = (void *)f_run_lambda_phone_633;
*(S_5_Phone * *)((char *)t1578 + 8) = v5;
f__on_phone(v61, ((tn_str *)&s1577), t1578);
static const struct { int32_t len; char d[23]; } s1579 = { 22, { 115,99,101,110,101,58,111,112,101,110,85,82,76,67,111,110,116,101,120,116,115,58,0 } };
static void *const k1580 = (void *)f_run_lambda_phone_634;
f__on2(v61, ((tn_str *)&s1579), ((void *)&k1580));
static const struct { int32_t len; char d[28]; } s1581 = { 27, { 115,99,101,110,101,58,99,111,110,116,105,110,117,101,85,115,101,114,65,99,116,105,118,105,116,121,58,0 } };
static void *const k1582 = (void *)f_run_lambda_phone_635;
f__on2(v61, ((tn_str *)&s1581), ((void *)&k1582));
f_register_objc(v61);
void * t1583;
static const struct { int32_t len; char d[12]; } s1584 = { 11, { 85,73,82,101,115,112,111,110,100,101,114,0 } };
static const struct { int32_t len; char d[16]; } s1585 = { 15, { 78,101,109,105,65,112,112,68,101,108,101,103,97,116,101,0 } };
static const struct { int32_t len; char d[22]; } s1586 = { 21, { 85,73,65,112,112,108,105,99,97,116,105,111,110,68,101,108,101,103,97,116,101,0 } };
tn_arr * t1587 = tn_arr_new(1, 8, 100663619);
((tn_str * *)t1587->p)[0] = ((tn_str *)&s1586);
tn_enum * t1588 = f_subclass(((tn_str *)&s1584), ((tn_str *)&s1585), t1587);
tn_enum * t1589 = t1588;
switch (t1589->tag) {
case INT64_C(0):
{
v78 = ((V0_0 *)t1589)->f0;
t1583 = v78;
break;
}
case INT64_C(1):
{
t1583 = v4;
break;
}
default: __builtin_unreachable();
}
v79 = t1583;
static const struct { int32_t len; char d[43]; } s1590 = { 42, { 97,112,112,108,105,99,97,116,105,111,110,58,100,105,100,70,105,110,105,115,104,76,97,117,110,99,104,105,110,103,87,105,116,104,79,112,116,105,111,110,115,58,0 } };
static const struct { int32_t len; char d[6]; } s1591 = { 5, { 66,64,58,64,64,0 } };
static void *const k1592 = (void *)f_run_lambda_phone_636;
void * t1593 = f__three_yes(((void *)&k1592));
void * t1594 = f_take(t1593);
uint8_t t1595 = f_method(v79, ((tn_str *)&s1590), ((tn_str *)&s1591), t1594);
static const struct { int32_t len; char d[7]; } s1596 = { 6, { 119,105,110,100,111,119,0 } };
static const struct { int32_t len; char d[4]; } s1597 = { 3, { 64,64,58,0 } };
void * t1598 = tn_alloc(16);
*(void **)t1598 = (void *)f_run_lambda_phone_637;
*(S_5_Phone * *)((char *)t1598 + 8) = v5;
void * t1599 = f_block1_id(t1598);
uint8_t t1600 = f_method(v79, ((tn_str *)&s1596), ((tn_str *)&s1597), t1599);
static const struct { int32_t len; char d[11]; } s1601 = { 10, { 115,101,116,87,105,110,100,111,119,58,0 } };
void * t1602 = tn_alloc(16);
*(void **)t1602 = (void *)f_run_lambda_phone_638;
*(S_5_Phone * *)((char *)t1602 + 8) = v5;
f__on_phone(v79, ((tn_str *)&s1601), t1602);
static const struct { int32_t len; char d[26]; } s1603 = { 25, { 97,112,112,108,105,99,97,116,105,111,110,87,105,108,108,84,101,114,109,105,110,97,116,101,58,0 } };
void * t1604 = tn_alloc(16);
*(void **)t1604 = (void *)f_run_lambda_phone_639;
*(S_5_Phone * *)((char *)t1604 + 8) = v5;
f__on_phone(v79, ((tn_str *)&s1603), t1604);
f_register_objc(v79);
static const struct { int32_t len; char d[16]; } s1605 = { 15, { 78,101,109,105,65,112,112,68,101,108,101,103,97,116,101,0 } };
void * t1606 = f_nsstr(((tn_str *)&s1605));
int32_t t1607 = f_start_phone(v0, v1, t1606);
return t1607;
}
static inline void f__keep(S_5_Phone * v0, void * v1) {
v0->f7 = v1;
}
static tn_str * f_json_plugins(void * v0) {
void * v1;
uint8_t t1608 = f_is_nil(v0);
uint8_t t1609 = t1608;
if (!t1609) {
static const struct { int32_t len; char d[7]; } s1610 = { 6, { 78,83,78,117,108,108,0 } };
uint8_t t1611 = f_is_a(v0, ((tn_str *)&s1610));
t1609 = t1611;
}
if (t1609) {
static const struct { int32_t len; char d[5]; } s1612 = { 4, { 110,117,108,108,0 } };
return ((tn_str *)&s1612);
}
void * t1613 = f_no_planes();
void * t1614 = f_json_api(v0, INT64_C(4), t1613);
v1 = t1614;
tn_str * t1615;
uint8_t t1616 = f_is_nil(v1);
uint8_t t1617 = t1616;
switch (t1617) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s1618 = { 4, { 110,117,108,108,0 } };
t1615 = ((tn_str *)&s1618);
break;
}
default: {
tn_str * t1619 = f_utf8_text(v1);
t1615 = t1619;
break;
}
}
return t1615;
}
static void * f__class_name(void * v0) {
void * v1;
void * v2;
static const struct { int32_t len; char d[9]; } s1620 = { 8, { 78,83,66,117,110,100,108,101,0 } };
void * t1621 = f_cls(((tn_str *)&s1620));
static const struct { int32_t len; char d[11]; } s1622 = { 10, { 109,97,105,110,66,117,110,100,108,101,0 } };
void * t1623 = f_send_objc(t1621, ((tn_str *)&s1622));
static const struct { int32_t len; char d[12]; } s1624 = { 11, { 78,101,109,105,80,108,117,103,105,110,115,0 } };
void * t1625 = f_nsstr(((tn_str *)&s1624));
void * t1626 = f_info(t1623, t1625);
v1 = t1626;
static const struct { int32_t len; char d[13]; } s1627 = { 12, { 78,83,68,105,99,116,105,111,110,97,114,121,0 } };
uint8_t t1628 = f_is_a(v1, ((tn_str *)&s1627));
if ((!t1628)) {
void * t1629 = f_nil();
return t1629;
}
void * t1630 = f_value_of(v1, v0);
v2 = t1630;
void * t1631;
static const struct { int32_t len; char d[9]; } s1632 = { 8, { 78,83,83,116,114,105,110,103,0 } };
uint8_t t1633 = f_is_a(v2, ((tn_str *)&s1632));
uint8_t t1634 = t1633;
switch (t1634) {
case INT64_C(1):
{
t1631 = v2;
break;
}
default: {
void * t1635 = f_nil();
t1631 = t1635;
break;
}
}
return t1631;
}
static void * f__class(void * v0) {
void * t1636 = f__class_name(v0);
tn_str * t1637 = f_text(t1636);
void * t1638 = f_cls(t1637);
return t1638;
}
static inline uint8_t f_available(tn_str * v0) {
char *mark = tn_mark();
tn_objc_pool();
void * t1639 = f_nsstr(v0);
void * t1640 = f__class(t1639);
uint8_t t1641 = f_is_nil(t1640);
uint8_t t1642 = (!t1641);
tn_release(mark); return t1642;
}
static void * f__number_plugins(void) {
static const struct { int32_t len; char d[9]; } s1644 = { 8, { 110,101,109,105,67,97,108,108,0 } };
static void *sel1643;
if (!sel1643) sel1643 = f_objc_sel_literal(((tn_str *)&s1644));
return sel1643;
}
static void f__answer_plugins(void * v0, uint8_t v1, tn_str * v2) {
void * v3;
char *mark = tn_mark();
tn_objc_pool();
void * t1645 = f__number_plugins();
void * t1646 = f_claim(v0, t1645);
v3 = t1646;
uint8_t t1647 = f_is_nil(v3);
if ((!t1647)) {
int64_t t1648 = f_as_number(v3);
int32_t t1649 = v2->len;
f_plugin_answered(t1648, v1, v2, ((int64_t)t1649));
}
tn_release(mark);
}
static void f__ok(void * v0, void * v1) {
char *mark = tn_mark();
tn_objc_pool();
tn_str * t1650 = f_json_plugins(v1);
f__answer_plugins(v0, 1, t1650);
tn_release(mark);
}
static void f__fail(void * v0, void * v1) {
char *mark = tn_mark();
tn_objc_pool();
tn_str * t1651;
int64_t t1652 = f_length(v1);
uint8_t t1653 = (t1652 > INT64_C(0));
switch (t1653) {
case INT64_C(1):
{
tn_str * t1654 = f_text(v1);
t1651 = t1654;
break;
}
default: {
static const struct { int32_t len; char d[6]; } s1655 = { 5, { 101,114,114,111,114,0 } };
t1651 = ((tn_str *)&s1655);
break;
}
}
f__answer_plugins(v0, 0, t1651);
tn_release(mark);
}
static void * f__instance(void * v0, void * v1) {
void * v2;
void * v3;
void * v4;
void * v5;
static const struct { int32_t len; char d[9]; } s1657 = { 8, { 110,101,109,105,77,97,100,101,0 } };
static void *sel1656;
if (!sel1656) sel1656 = f_objc_sel_literal(((tn_str *)&s1657));
void * t1658 = f_attached(v0, sel1656);
v2 = t1658;
void * t1659 = f_value_of(v2, v1);
v3 = t1659;
uint8_t t1660 = f_is_nil(v3);
if ((!t1660)) {
return v3;
}
void * t1661 = f__class(v1);
v4 = t1661;
uint8_t t1662 = f_is_nil(v4);
uint8_t t1663 = t1662;
if (!t1663) {
static const struct { int32_t len; char d[11]; } s1664 = { 10, { 78,101,109,105,80,108,117,103,105,110,0 } };
void * t1665 = f_protocol(((tn_str *)&s1664));
uint8_t t1666 = f_conforms(v4, t1665);
t1663 = (!t1666);
}
if (t1663) {
void * t1667 = f_nil();
return t1667;
}
void * t1668 = f_new_object(v4);
v5 = t1668;
f_put(v2, v5, v1);
return v5;
}
static void f__run(void * v0, void * v1) {
void * v2;
void * v3;
void * v4;
void * v5;
void * v6;
void * v7;
void * v8;
char *mark = tn_mark();
tn_objc_pool();
static const struct { int32_t len; char d[16]; } s1669 = { 15, { 78,101,109,105,80,108,117,103,105,110,82,101,112,108,121,0 } };
void * t1670 = f_new(((tn_str *)&s1669));
v2 = t1670;
void * t1671 = f__number_plugins();
void * t1672 = f_at(v1, INT64_C(3));
f_attach(v2, t1671, t1672);
void * t1673 = f_at(v1, INT64_C(0));
v3 = t1673;
void * t1674 = f__instance(v0, v3);
v4 = t1674;
uint8_t t1675 = f_is_nil(v4);
if (t1675) {
static const struct { int32_t len; char d[9]; } s1676 = { 8, { 112,108,117,103,105,110,32,39,0 } };
tn_str * t1677 = f_text(v3);
static const struct { int32_t len; char d[23]; } s1678 = { 22, { 39,32,105,115,32,110,111,116,32,105,110,32,116,104,105,115,32,98,117,105,108,100,0 } };
tn_str * t1679 = tn_concat_n((tn_str *[]){ ((tn_str *)&s1676), t1677, ((tn_str *)&s1678) }, 3);
f__answer_plugins(v2, 0, t1679);
{ tn_release(mark); return; }
}
void * t1680 = f_at(v1, INT64_C(2));
void * t1681 = f_no_planes();
void * t1682 = f_of_json(t1680, INT64_C(0), t1681);
v5 = t1682;
void * t1683;
static const struct { int32_t len; char d[13]; } s1684 = { 12, { 78,83,68,105,99,116,105,111,110,97,114,121,0 } };
uint8_t t1685 = f_is_a(v5, ((tn_str *)&s1684));
uint8_t t1686 = t1685;
switch (t1686) {
case INT64_C(1):
{
t1683 = v5;
break;
}
default: {
static const struct { int32_t len; char d[13]; } s1687 = { 12, { 78,83,68,105,99,116,105,111,110,97,114,121,0 } };
void * t1688 = f_cls(((tn_str *)&s1687));
static const struct { int32_t len; char d[11]; } s1689 = { 10, { 100,105,99,116,105,111,110,97,114,121,0 } };
void * t1690 = f_send_objc(t1688, ((tn_str *)&s1689));
t1683 = t1690;
break;
}
}
v6 = t1683;
void * t1691 = f_at(v1, INT64_C(1));
v7 = t1691;
void * t1692 = f_plugin_call_api(v4, v7, v6, v2);
v8 = t1692;
uint8_t t1693 = f_is_nil(v8);
if ((!t1693)) {
tn_str * t1694 = f_text(v3);
static const struct { int32_t len; char d[2]; } s1695 = { 1, { 46,0 } };
tn_str * t1696 = f_text(v7);
static const struct { int32_t len; char d[3]; } s1697 = { 2, { 58,32,0 } };
tn_str * t1698 = f_text(v8);
tn_str * t1699 = tn_concat_n((tn_str *[]){ t1694, ((tn_str *)&s1695), t1696, ((tn_str *)&s1697), t1698 }, 5);
f__answer_plugins(v2, 0, t1699);
}
tn_release(mark);
}
static void * f_start_plugins(void * v0) {
void * v1;
void * v2;
void * v3;
void * v4;
void * v5;
void * v6;
void * v7;
void * v8;
void * v9;
void * v10;
void * v11;
f_set_plugins(v0);
void * t1700;
static const struct { int32_t len; char d[9]; } s1701 = { 8, { 78,83,79,98,106,101,99,116,0 } };
static const struct { int32_t len; char d[16]; } s1702 = { 15, { 78,101,109,105,80,108,117,103,105,110,82,101,112,108,121,0 } };
tn_arr * t1703 = tn_arr_new(0, 8, 117440583);
tn_enum * t1704 = f_subclass(((tn_str *)&s1701), ((tn_str *)&s1702), t1703);
tn_enum * t1705 = t1704;
switch (t1705->tag) {
case INT64_C(0):
{
v1 = ((V0_0 *)t1705)->f0;
t1700 = v1;
break;
}
case INT64_C(1):
{
void * t1706 = f_nil();
t1700 = t1706;
break;
}
default: __builtin_unreachable();
}
v2 = t1700;
static const struct { int32_t len; char d[4]; } s1707 = { 3, { 111,107,58,0 } };
static const struct { int32_t len; char d[5]; } s1708 = { 4, { 118,64,58,64,0 } };
static void *const k1709 = (void *)f_start_lambda_plugins;
void * t1710 = f_block2(((void *)&k1709));
uint8_t t1711 = f_method(v2, ((tn_str *)&s1707), ((tn_str *)&s1708), t1710);
static const struct { int32_t len; char d[6]; } s1712 = { 5, { 102,97,105,108,58,0 } };
static const struct { int32_t len; char d[5]; } s1713 = { 4, { 118,64,58,64,0 } };
static void *const k1714 = (void *)f_start_lambda_plugins_641;
void * t1715 = f_block2(((void *)&k1714));
uint8_t t1716 = f_method(v2, ((tn_str *)&s1712), ((tn_str *)&s1713), t1715);
f_register_objc(v2);
void * t1717;
static const struct { int32_t len; char d[9]; } s1718 = { 8, { 78,83,79,98,106,101,99,116,0 } };
static const struct { int32_t len; char d[16]; } s1719 = { 15, { 78,101,109,105,80,108,117,103,105,110,67,97,108,108,115,0 } };
tn_arr * t1720 = tn_arr_new(0, 8, 117440587);
tn_enum * t1721 = f_subclass(((tn_str *)&s1718), ((tn_str *)&s1719), t1720);
tn_enum * t1722 = t1721;
switch (t1722->tag) {
case INT64_C(0):
{
v7 = ((V0_0 *)t1722)->f0;
t1717 = v7;
break;
}
case INT64_C(1):
{
void * t1723 = f_nil();
t1717 = t1723;
break;
}
default: __builtin_unreachable();
}
v8 = t1717;
static const struct { int32_t len; char d[5]; } s1724 = { 4, { 114,117,110,58,0 } };
static const struct { int32_t len; char d[5]; } s1725 = { 4, { 118,64,58,64,0 } };
static void *const k1726 = (void *)f_start_lambda_plugins_642;
void * t1727 = f_block2(((void *)&k1726));
uint8_t t1728 = f_method(v8, ((tn_str *)&s1724), ((tn_str *)&s1725), t1727);
f_register_objc(v8);
static const struct { int32_t len; char d[16]; } s1729 = { 15, { 78,101,109,105,80,108,117,103,105,110,67,97,108,108,115,0 } };
void * t1730 = f_new(((tn_str *)&s1729));
v11 = t1730;
static const struct { int32_t len; char d[9]; } s1732 = { 8, { 110,101,109,105,77,97,100,101,0 } };
static void *sel1731;
if (!sel1731) sel1731 = f_objc_sel_literal(((tn_str *)&s1732));
static const struct { int32_t len; char d[20]; } s1733 = { 19, { 78,83,77,117,116,97,98,108,101,68,105,99,116,105,111,110,97,114,121,0 } };
void * t1734 = f_cls(((tn_str *)&s1733));
static const struct { int32_t len; char d[11]; } s1735 = { 10, { 100,105,99,116,105,111,110,97,114,121,0 } };
void * t1736 = f_send_objc(t1734, ((tn_str *)&s1735));
f_attach(v11, sel1731, t1736);
void * t1737 = f_lend(v11);
return t1737;
}
static void f_call(void * v0, tn_str * v1, tn_str * v2, void * v3, int64_t v4, int64_t v5) {
void * v6;
char *mark = tn_mark();
tn_objc_pool();
void * t1738 = f_list();
v6 = t1738;
void * t1739 = f_nsstr(v1);
f_add_api(v6, t1739);
void * t1740 = f_nsstr(v2);
f_add_api(v6, t1740);
void * t1741 = f_data(v3, v4);
f_add_api(v6, t1741);
void * t1742 = f_long_of(v5);
f_add_api(v6, t1742);
void * t1743 = f_borrow(v0);
static const struct { int32_t len; char d[5]; } s1745 = { 4, { 114,117,110,58,0 } };
static void *sel1744;
if (!sel1744) sel1744 = f_objc_sel_literal(((tn_str *)&s1745));
f_later(t1743, sel1744, v6, 0);
tn_release(mark);
}
static void f_event(void * v0, void * v1, void * v2, void * v3) {
void * t1746 = f_borrow(v0);
tn_str * t1747 = f_text(t1746);
void * t1748 = f_borrow(v1);
tn_str * t1749 = f_text(t1748);
void * t1750 = f_borrow(v2);
tn_str * t1751 = f_json_plugins(t1750);
((void (*)(void *, tn_str *, tn_str *, tn_str *))*(void **)v3)(v3, t1747, t1749, t1751);
}
static void * f_presenter(void) {
void * v0;
void * v1;
void * v2;
int32_t v3;
void * v4;
void * v5;
int32_t v6;
void * v7;
char *mark = tn_mark();
tn_objc_pool();
uint8_t t1752 = f_is_desktop();
if (t1752) {
void * t1753 = f_no_planes();
void * t1754 = t1753;
tn_release(mark); return t1754;
}
static const struct { int32_t len; char d[14]; } s1755 = { 13, { 85,73,65,112,112,108,105,99,97,116,105,111,110,0 } };
void * t1756 = f_cls(((tn_str *)&s1755));
static const struct { int32_t len; char d[18]; } s1757 = { 17, { 115,104,97,114,101,100,65,112,112,108,105,99,97,116,105,111,110,0 } };
void * t1758 = f_send_objc(t1756, ((tn_str *)&s1757));
v0 = t1758;
void * t1759 = f_nil();
v1 = t1759;
static const struct { int32_t len; char d[16]; } s1760 = { 15, { 99,111,110,110,101,99,116,101,100,83,99,101,110,101,115,0 } };
void * t1761 = f_send_objc(v0, ((tn_str *)&s1760));
static const struct { int32_t len; char d[11]; } s1762 = { 10, { 97,108,108,79,98,106,101,99,116,115,0 } };
void * t1763 = f_send_objc(t1761, ((tn_str *)&s1762));
v2 = t1763;
int64_t t1764 = f_count(v2);
if (__builtin_expect((int32_t)t1764 != t1764, 0)) tn_panic(17, 117440613, t1764, 4);
int32_t t1765 = ((int32_t)t1764);
void *op1766 = tn_objc_loop(); int64_t oc1766 = 0;
tn_side sv0; tn_side_enter_f(&sv0);
char *m1766 = tn_mark();
{
for (v3 = 0; v3 < t1765; v3++) { tn_release(m1766); tn_side_round(&sv0); tn_objc_round(op1766, &oc1766);
void * t1768 = f_at(v2, ((int64_t)v3));
v4 = t1768;
static const struct { int32_t len; char d[14]; } s1769 = { 13, { 85,73,87,105,110,100,111,119,83,99,101,110,101,0 } };
uint8_t t1770 = f_is_a(v4, ((tn_str *)&s1769));
if ((!t1770)) {
continue;
}
static const struct { int32_t len; char d[8]; } s1771 = { 7, { 119,105,110,100,111,119,115,0 } };
void * t1772 = f_send_objc(v4, ((tn_str *)&s1771));
v5 = t1772;
int64_t t1773 = f_count(v5);
if (__builtin_expect((int32_t)t1773 != t1773, 0)) tn_panic(17, 117440617, t1773, 4);
int32_t t1774 = ((int32_t)t1773);
void *op1775 = tn_objc_loop(); int64_t oc1775 = 0;
tn_side sv1; tn_side_enter(&sv1);
char *m1775 = tn_mark();
{
for (v6 = 0; v6 < t1774; v6++) { tn_release(m1775); tn_objc_round(op1775, &oc1775);
void * t1777 = f_at(v5, ((int64_t)v6));
uint8_t t1778 = f_is_key(t1777);
if (t1778) {
void * t1779 = f_at(v5, ((int64_t)v6));
static const struct { int32_t len; char d[19]; } s1780 = { 18, { 114,111,111,116,86,105,101,119,67,111,110,116,114,111,108,108,101,114,0 } };
void * t1781 = f_send_objc(t1779, ((tn_str *)&s1780));
void * t1782 = tn_keep_obj(t1781, &sv0);
{ static const int32_t D[] = { 0, 7 }; tn_drop_in(&sv0, (void *)(v1), D); }
v1 = t1782;
}
}
tn_release(m1775); tn_objc_round(op1775, &oc1775);
}
tn_side_exit(&sv1);
}
tn_release(m1766); tn_side_round(&sv0); tn_objc_round(op1766, &oc1766);
}
tn_side_exit(&sv0);
uint8_t t1783 = f_is_nil(v1);
if (t1783) {
static const struct { int32_t len; char d[9]; } s1784 = { 8, { 100,101,108,101,103,97,116,101,0 } };
void * t1785 = f_send_objc(v0, ((tn_str *)&s1784));
static const struct { int32_t len; char d[7]; } s1786 = { 6, { 119,105,110,100,111,119,0 } };
void * t1787 = f_send_objc(t1785, ((tn_str *)&s1786));
static const struct { int32_t len; char d[19]; } s1788 = { 18, { 114,111,111,116,86,105,101,119,67,111,110,116,114,111,108,108,101,114,0 } };
void * t1789 = f_send_objc(t1787, ((tn_str *)&s1788));
v1 = t1789;
}
void *op1790 = tn_objc_loop(); int64_t oc1790 = 0;
tn_side sv2; tn_side_enter_f(&sv2);
char *m1790 = tn_mark();
for (;;) { tn_release(m1790); tn_side_round(&sv2); tn_objc_round(op1790, &oc1790);
if (!1) break;
static const struct { int32_t len; char d[24]; } s1792 = { 23, { 112,114,101,115,101,110,116,101,100,86,105,101,119,67,111,110,116,114,111,108,108,101,114,0 } };
void * t1793 = f_send_objc(v1, ((tn_str *)&s1792));
v7 = t1793;
uint8_t t1794 = f_is_nil(v7);
if (t1794) {
break;
}
void * t1795 = tn_keep_obj(v7, &sv2);
{ static const int32_t D[] = { 0, 7 }; tn_drop_in(&sv2, (void *)(v1), D); }
v1 = t1795;
}
tn_release(m1790); tn_side_round(&sv2); tn_objc_round(op1790, &oc1790);
tn_side_exit(&sv2);
void * t1796 = f_raw(v1);
void * t1797 = t1796;
tn_release(mark); return t1797;
}
static void * f__board(void) {
tn_str * t1798;
uint8_t t1799 = f_is_desktop();
uint8_t t1800 = t1799;
switch (t1800) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s1801 = { 12, { 78,83,80,97,115,116,101,98,111,97,114,100,0 } };
t1798 = ((tn_str *)&s1801);
break;
}
default: {
static const struct { int32_t len; char d[13]; } s1802 = { 12, { 85,73,80,97,115,116,101,98,111,97,114,100,0 } };
t1798 = ((tn_str *)&s1802);
break;
}
}
void * t1803 = f_cls(t1798);
static const struct { int32_t len; char d[18]; } s1804 = { 17, { 103,101,110,101,114,97,108,80,97,115,116,101,98,111,97,114,100,0 } };
void * t1805 = f_send_objc(t1803, ((tn_str *)&s1804));
return t1805;
}
static tn_str * f_clipboard_small(void) {
void * t1806;
uint8_t t1807 = f_is_desktop();
uint8_t t1808 = t1807;
switch (t1808) {
case INT64_C(1):
{
void * t1809 = f__board();
static const struct { int32_t len; char d[23]; } s1810 = { 22, { 78,83,80,97,115,116,101,98,111,97,114,100,84,121,112,101,83,116,114,105,110,103,0 } };
void * t1811 = f_constant(((tn_str *)&s1810));
void * t1812 = f_text_of_kind(t1809, t1811);
t1806 = t1812;
break;
}
default: {
void * t1813 = f__board();
static const struct { int32_t len; char d[7]; } s1814 = { 6, { 115,116,114,105,110,103,0 } };
void * t1815 = f_send_objc(t1813, ((tn_str *)&s1814));
t1806 = t1815;
break;
}
}
tn_str * t1816 = f_text(t1806);
return t1816;
}
static void f_copy_text_small(tn_str * v0) {
void * v1;
char *mark = tn_mark();
tn_objc_pool();
void * t1817 = f__board();
v1 = t1817;
uint8_t t1818 = f_is_desktop();
if ((!t1818)) {
void * t1819 = f_nsstr(v0);
f_paste(v1, t1819);
{ tn_release(mark); return; }
}
int64_t t1820 = f_clear(v1);
void * t1821 = f_nsstr(v0);
static const struct { int32_t len; char d[23]; } s1822 = { 22, { 78,83,80,97,115,116,101,98,111,97,114,100,84,121,112,101,83,116,114,105,110,103,0 } };
void * t1823 = f_constant(((tn_str *)&s1822));
uint8_t t1824 = f_set_text(v1, t1821, t1823);
tn_release(mark);
}
static inline uint8_t f_copy_png_small(void * v0, int64_t v1) {
void * v2;
void * v3;
char *mark = tn_mark();
tn_objc_pool();
void * t1825 = f__board();
v2 = t1825;
void * t1826 = f_data(v0, v1);
v3 = t1826;
uint8_t t1827 = f_is_desktop();
if ((!t1827)) {
static const struct { int32_t len; char d[11]; } s1828 = { 10, { 112,117,98,108,105,99,46,112,110,103,0 } };
void * t1829 = f_nsstr(((tn_str *)&s1828));
f_paste_data(v2, v3, t1829);
uint8_t t1830 = 1;
tn_release(mark); return t1830;
}
int64_t t1831 = f_clear(v2);
static const struct { int32_t len; char d[20]; } s1832 = { 19, { 78,83,80,97,115,116,101,98,111,97,114,100,84,121,112,101,80,78,71,0 } };
void * t1833 = f_constant(((tn_str *)&s1832));
uint8_t t1834 = f_set_data(v2, v3, t1833);
uint8_t t1835 = t1834;
tn_release(mark); return t1835;
}
static inline uint8_t f_open_link_small(tn_str * v0) {
void * v1;
char *mark = tn_mark();
tn_objc_pool();
void * t1836 = f_nsstr(v0);
void * t1837 = f_url(t1836);
v1 = t1837;
uint8_t t1838 = f_is_nil(v1);
if (t1838) {
uint8_t t1839 = 0;
tn_release(mark); return t1839;
}
uint8_t t1840 = f_is_desktop();
if (t1840) {
static const struct { int32_t len; char d[12]; } s1841 = { 11, { 78,83,87,111,114,107,115,112,97,99,101,0 } };
void * t1842 = f_cls(((tn_str *)&s1841));
static const struct { int32_t len; char d[16]; } s1843 = { 15, { 115,104,97,114,101,100,87,111,114,107,115,112,97,99,101,0 } };
void * t1844 = f_send_objc(t1842, ((tn_str *)&s1843));
uint8_t t1845 = f_open_url(t1844, v1);
uint8_t t1846 = t1845;
tn_release(mark); return t1846;
}
static const struct { int32_t len; char d[14]; } s1847 = { 13, { 85,73,65,112,112,108,105,99,97,116,105,111,110,0 } };
void * t1848 = f_cls(((tn_str *)&s1847));
static const struct { int32_t len; char d[18]; } s1849 = { 17, { 115,104,97,114,101,100,65,112,112,108,105,99,97,116,105,111,110,0 } };
void * t1850 = f_send_objc(t1848, ((tn_str *)&s1849));
static const struct { int32_t len; char d[13]; } s1851 = { 12, { 78,83,68,105,99,116,105,111,110,97,114,121,0 } };
void * t1852 = f_cls(((tn_str *)&s1851));
static const struct { int32_t len; char d[11]; } s1853 = { 10, { 100,105,99,116,105,111,110,97,114,121,0 } };
void * t1854 = f_send_objc(t1852, ((tn_str *)&s1853));
void * t1855 = f_nil();
f_open_outside(t1850, v1, t1854, t1855);
uint8_t t1856 = 1;
tn_release(mark); return t1856;
}
static tn_str * f_content_small(void) {
void * v0;
static const struct { int32_t len; char d[9]; } s1857 = { 8, { 78,83,66,117,110,100,108,101,0 } };
void * t1858 = f_cls(((tn_str *)&s1857));
static const struct { int32_t len; char d[11]; } s1859 = { 10, { 109,97,105,110,66,117,110,100,108,101,0 } };
void * t1860 = f_send_objc(t1858, ((tn_str *)&s1859));
static const struct { int32_t len; char d[13]; } s1861 = { 12, { 114,101,115,111,117,114,99,101,80,97,116,104,0 } };
void * t1862 = f_send_objc(t1860, ((tn_str *)&s1861));
static const struct { int32_t len; char d[8]; } s1863 = { 7, { 99,111,110,116,101,110,116,0 } };
void * t1864 = f_nsstr(((tn_str *)&s1863));
void * t1865 = f_joined(t1862, t1864);
v0 = t1865;
tn_str * t1866;
uint8_t t1867 = f_is_desktop();
uint8_t t1868 = (!t1867);
if (!t1868) {
static const struct { int32_t len; char d[14]; } s1869 = { 13, { 78,83,70,105,108,101,77,97,110,97,103,101,114,0 } };
void * t1870 = f_cls(((tn_str *)&s1869));
static const struct { int32_t len; char d[15]; } s1871 = { 14, { 100,101,102,97,117,108,116,77,97,110,97,103,101,114,0 } };
void * t1872 = f_send_objc(t1870, ((tn_str *)&s1871));
uint8_t t1873 = f_path_exists(t1872, v0);
t1868 = t1873;
}
uint8_t t1874 = t1868;
switch (t1874) {
case INT64_C(1):
{
tn_str * t1875 = f_text(v0);
t1866 = t1875;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s1876 = { 0, { 0 } };
t1866 = ((tn_str *)&s1876);
break;
}
}
return t1866;
}
static tn_str * f_folder_small(int64_t v0) {
void * v1;
void * t1877 = f_folders(v0);
v1 = t1877;
tn_str * t1878;
int64_t t1879 = f_count(v1);
uint8_t t1880 = (t1879 > INT64_C(0));
switch (t1880) {
case INT64_C(1):
{
void * t1881 = f_at(v1, INT64_C(0));
tn_str * t1882 = f_text(t1881);
t1878 = t1882;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s1883 = { 0, { 0 } };
t1878 = ((tn_str *)&s1883);
break;
}
}
return t1878;
}
static void * f__media(uint8_t v0) {
tn_str * t1884;
uint8_t t1885 = v0;
switch (t1885) {
case INT64_C(1):
{
static const struct { int32_t len; char d[17]; } s1886 = { 16, { 65,86,77,101,100,105,97,84,121,112,101,65,117,100,105,111,0 } };
t1884 = ((tn_str *)&s1886);
break;
}
default: {
static const struct { int32_t len; char d[17]; } s1887 = { 16, { 65,86,77,101,100,105,97,84,121,112,101,86,105,100,101,111,0 } };
t1884 = ((tn_str *)&s1887);
break;
}
}
void * t1888 = f_constant(t1884);
return t1888;
}
static inline int32_t f_allowed_small(uint8_t v0) {
char *mark = tn_mark();
tn_objc_pool();
void * t1889 = f__media(v0);
int64_t t1890 = f_allowed_api(t1889);
if (__builtin_expect((int32_t)t1890 != t1890, 0)) tn_panic(17, 134217787, t1890, 4);
int32_t t1891 = ((int32_t)t1890);
tn_release(mark); return t1891;
}
static inline void * f__answer_small(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void f__answered(uint8_t v0) {
}
static void f_ask_small(uint8_t v0) {
uint8_t v1;
void * t1892 = f__media(v0);
static void *const k1893 = (void *)f_ask_lambda;
void * t1894 = f__answer_small(((void *)&k1893));
void * t1895 = f_take(t1894);
f_ask_for(t1892, t1895);
}
static void * f_new_speaker_small(void) {
char *mark = tn_mark();
tn_objc_pool();
static const struct { int32_t len; char d[20]; } s1896 = { 19, { 65,86,83,112,101,101,99,104,83,121,110,116,104,101,115,105,122,101,114,0 } };
void * t1897 = f_new(((tn_str *)&s1896));
void * t1898 = f_lend(t1897);
void * t1899 = t1898;
tn_release(mark); return t1899;
}
static inline uint8_t f_say_small(void * v0, tn_str * v1, tn_str * v2, uint8_t v3) {
void * v4;
void * v5;
void * v6;
void * v7;
char *mark = tn_mark();
tn_objc_pool();
void * t1900 = f_nsstr(v1);
v4 = t1900;
uint8_t t1901 = f_is_nil(v4);
if (t1901) {
uint8_t t1902 = 0;
tn_release(mark); return t1902;
}
void * t1903 = f_borrow(v0);
v5 = t1903;
uint8_t t1904 = v3;
if (t1904) {
uint8_t t1905 = f_is_speaking(v5);
t1904 = t1905;
}
if (t1904) {
uint8_t t1906 = f_stop_speaking(v5, INT64_C(0));
}
void * t1907 = f_utterance(v4);
v6 = t1907;
int32_t t1908 = v2->len;
if ((t1908 > 0)) {
void * t1909 = f_nsstr(v2);
void * t1910 = f_voice(t1909);
v7 = t1910;
uint8_t t1911 = f_is_nil(v7);
if ((!t1911)) {
f_set_voice(v6, v7);
}
}
f_speak(v5, v6);
uint8_t t1912 = 1;
tn_release(mark); return t1912;
}
static void f_hush_small(void * v0) {
char *mark = tn_mark();
tn_objc_pool();
void * t1913 = f_borrow(v0);
uint8_t t1914 = f_stop_speaking(t1913, INT64_C(0));
tn_release(mark);
}
static inline uint8_t f_reads_screen_small(void) {
char *mark = tn_mark();
tn_objc_pool();
uint8_t t1915;
uint8_t t1916 = f_is_desktop();
uint8_t t1917 = t1916;
switch (t1917) {
case INT64_C(1):
{
static const struct { int32_t len; char d[12]; } s1918 = { 11, { 78,83,87,111,114,107,115,112,97,99,101,0 } };
void * t1919 = f_cls(((tn_str *)&s1918));
static const struct { int32_t len; char d[16]; } s1920 = { 15, { 115,104,97,114,101,100,87,111,114,107,115,112,97,99,101,0 } };
void * t1921 = f_send_objc(t1919, ((tn_str *)&s1920));
uint8_t t1922 = f_voice_over(t1921);
t1915 = t1922;
break;
}
default: {
static const struct { int32_t len; char d[34]; } s1923 = { 33, { 85,73,65,99,99,101,115,115,105,98,105,108,105,116,121,73,115,86,111,105,99,101,79,118,101,114,82,117,110,110,105,110,103,0 } };
int32_t t1924 = f_ask_api(((tn_str *)&s1923), 0);
t1915 = ((t1924 & 255) == 1);
break;
}
}
uint8_t t1925 = t1915;
tn_release(mark); return t1925;
}
static void * f_pads(void) {
static const struct { int32_t len; char d[13]; } s1926 = { 12, { 71,67,67,111,110,116,114,111,108,108,101,114,0 } };
void * t1927 = f_cls(((tn_str *)&s1926));
static const struct { int32_t len; char d[12]; } s1928 = { 11, { 99,111,110,116,114,111,108,108,101,114,115,0 } };
void * t1929 = f_send_objc(t1927, ((tn_str *)&s1928));
return t1929;
}
static void * f_pad(void * v0, int32_t v1) {
void * t1930;
int64_t t1931 = f_count(v0);
if (__builtin_expect((int32_t)t1931 != t1931, 0)) tn_panic(17, 134217824, t1931, 4);
uint8_t t1932 = (v1 < ((int32_t)t1931));
switch (t1932) {
case INT64_C(1):
{
void * t1933 = f_at(v0, ((int64_t)v1));
t1930 = t1933;
break;
}
default: {
void * t1934 = f_nil();
t1930 = t1934;
break;
}
}
return t1930;
}
static tn_str * f_vendor_small(int32_t v0) {
void * v1;
void * t1935 = f_pads();
void * t1936 = f_pad(t1935, v0);
void * t1937 = f_name_of(t1936);
v1 = t1937;
tn_str * t1938;
uint8_t t1939 = f_is_nil(v1);
uint8_t t1940 = t1939;
switch (t1940) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s1941 = { 7, { 71,97,109,101,112,97,100,0 } };
t1938 = ((tn_str *)&s1941);
break;
}
default: {
tn_str * t1942 = f_text(v1);
t1938 = t1942;
break;
}
}
return t1938;
}
static void f__stick(void * v0, tn_str * v1, tn_arr * v2, int32_t v3) {
void * v4;
char *mark = tn_mark();
tn_objc_pool();
void * t1943 = f_send_objc(v0, v1);
v4 = t1943;
int64_t t1944 = (int64_t)v3;
static const struct { int32_t len; char d[6]; } s1945 = { 5, { 120,65,120,105,115,0 } };
void * t1946 = f_send_objc(v4, ((tn_str *)&s1945));
float t1947 = f_value(t1946);
if (__builtin_expect((uint64_t)t1944 >= (uint64_t)v2->len, 0)) tn_panic(1, 134217833, t1944, v2->len);
((float *)v2->p)[t1944] = t1947;
int32_t t1948; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t1948), 0)) tn_panic(217, 134217834, 0, 0);
int64_t t1949 = (int64_t)t1948;
static const struct { int32_t len; char d[6]; } s1950 = { 5, { 121,65,120,105,115,0 } };
void * t1951 = f_send_objc(v4, ((tn_str *)&s1950));
float t1952 = f_value(t1951);
if (__builtin_expect((uint64_t)t1949 >= (uint64_t)v2->len, 0)) tn_panic(1, 134217834, t1949, v2->len);
((float *)v2->p)[t1949] = (- t1952);
tn_release(mark);
}
static void f_read_pads_small(tn_arr * v0, tn_arr * v1) {
void * v2;
int32_t v3;
void * v4;
void * v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
tn_arr * v9;
int32_t v10;
char *mark = tn_mark();
tn_objc_pool();
void * t1953 = f_pads();
v2 = t1953;
int64_t l1954 = v0->len; void *d1954 = (void *)v0->p;
int64_t l1955 = v1->len; void *d1955 = (void *)v1->p;
void *op1956 = tn_objc_loop(); int64_t oc1956 = 0;
char *m1956 = tn_mark();
{
for (v3 = 0; v3 < 4; v3++) { tn_release(m1956); tn_objc_round(op1956, &oc1956);
int64_t t1958 = (int64_t)v3;
if (__builtin_expect((uint64_t)t1958 >= (uint64_t)l1954, 0)) tn_panic(1, 134217841, t1958, l1954);
((int32_t *)d1954)[t1958] = (-1);
void * t1959 = f_pad(v2, v3);
static const struct { int32_t len; char d[16]; } s1960 = { 15, { 101,120,116,101,110,100,101,100,71,97,109,101,112,97,100,0 } };
void * t1961 = f_send_objc(t1959, ((tn_str *)&s1960));
v4 = t1961;
uint8_t t1962 = f_is_nil(v4);
if (t1962) {
continue;
}
static const struct { int32_t len; char d[5]; } s1963 = { 4, { 100,112,97,100,0 } };
void * t1964 = f_send_objc(v4, ((tn_str *)&s1963));
v5 = t1964;
static const struct { int32_t len; char d[8]; } s1965 = { 7, { 98,117,116,116,111,110,65,0 } };
static const struct { int32_t len; char d[8]; } s1966 = { 7, { 98,117,116,116,111,110,66,0 } };
static const struct { int32_t len; char d[8]; } s1967 = { 7, { 98,117,116,116,111,110,88,0 } };
static const struct { int32_t len; char d[8]; } s1968 = { 7, { 98,117,116,116,111,110,89,0 } };
static const struct { int32_t len; char d[13]; } s1969 = { 12, { 108,101,102,116,83,104,111,117,108,100,101,114,0 } };
static const struct { int32_t len; char d[14]; } s1970 = { 13, { 114,105,103,104,116,83,104,111,117,108,100,101,114,0 } };
static const struct { int32_t len; char d[14]; } s1971 = { 13, { 98,117,116,116,111,110,79,112,116,105,111,110,115,0 } };
static const struct { int32_t len; char d[11]; } s1972 = { 10, { 98,117,116,116,111,110,77,101,110,117,0 } };
static const struct { int32_t len; char d[21]; } s1973 = { 20, { 108,101,102,116,84,104,117,109,98,115,116,105,99,107,66,117,116,116,111,110,0 } };
static const struct { int32_t len; char d[22]; } s1974 = { 21, { 114,105,103,104,116,84,104,117,109,98,115,116,105,99,107,66,117,116,116,111,110,0 } };
tn_arr * t1975 = tn_arr_new(10, 8, 134217845);
((tn_str * *)t1975->p)[0] = ((tn_str *)&s1965);
((tn_str * *)t1975->p)[1] = ((tn_str *)&s1966);
((tn_str * *)t1975->p)[2] = ((tn_str *)&s1967);
((tn_str * *)t1975->p)[3] = ((tn_str *)&s1968);
((tn_str * *)t1975->p)[4] = ((tn_str *)&s1969);
((tn_str * *)t1975->p)[5] = ((tn_str *)&s1970);
((tn_str * *)t1975->p)[6] = ((tn_str *)&s1971);
((tn_str * *)t1975->p)[7] = ((tn_str *)&s1972);
((tn_str * *)t1975->p)[8] = ((tn_str *)&s1973);
((tn_str * *)t1975->p)[9] = ((tn_str *)&s1974);
v6 = t1975;
v7 = 0;
int32_t t1976 = v6->len;
int32_t t1977 = t1976;
int64_t l1978 = v6->len; void *d1978 = (void *)v6->p;
void *op1979 = tn_objc_loop(); int64_t oc1979 = 0;
char *m1979 = tn_mark();
if (tn_fits(INT64_C(0), 0, t1977, l1978)) {
for (v8 = 0; v8 < t1977; v8++) { tn_release(m1979); tn_objc_round(op1979, &oc1979);
tn_str * t1981 = ((tn_str * *)d1978)[(int64_t)v8];
void * t1982 = f_send_objc(v4, t1981);
uint8_t t1983 = f_is_pressed(t1982);
if (t1983) {
v7 = (v7 | ((int32_t)((uint32_t)1 << (v8 & 31))));
}
}
} else {
for (v8 = 0; v8 < t1977; v8++) { tn_release(m1979); tn_objc_round(op1979, &oc1979);
int64_t t1985 = (int64_t)v8;
if (__builtin_expect((uint64_t)t1985 >= (uint64_t)l1978, 0)) tn_panic(1, 134217847, t1985, l1978);
tn_str * t1986 = ((tn_str * *)d1978)[t1985];
void * t1987 = f_send_objc(v4, t1986);
uint8_t t1988 = f_is_pressed(t1987);
if (t1988) {
v7 = (v7 | ((int32_t)((uint32_t)1 << (v8 & 31))));
}
}
tn_release(m1979); tn_objc_round(op1979, &oc1979);
}

static const struct { int32_t len; char d[3]; } s1989 = { 2, { 117,112,0 } };
static const struct { int32_t len; char d[5]; } s1990 = { 4, { 100,111,119,110,0 } };
static const struct { int32_t len; char d[5]; } s1991 = { 4, { 108,101,102,116,0 } };
static const struct { int32_t len; char d[6]; } s1992 = { 5, { 114,105,103,104,116,0 } };
tn_arr * t1993 = tn_arr_new(4, 8, 134217848);
((tn_str * *)t1993->p)[0] = ((tn_str *)&s1989);
((tn_str * *)t1993->p)[1] = ((tn_str *)&s1990);
((tn_str * *)t1993->p)[2] = ((tn_str *)&s1991);
((tn_str * *)t1993->p)[3] = ((tn_str *)&s1992);
v9 = t1993;
int64_t l1994 = v9->len; void *d1994 = (void *)v9->p;
void *op1995 = tn_objc_loop(); int64_t oc1995 = 0;
char *m1995 = tn_mark();
if (tn_fits(INT64_C(0), 0, 4, l1994)) {
for (v10 = 0; v10 < 4; v10++) { tn_release(m1995); tn_objc_round(op1995, &oc1995);
tn_str * t1997 = ((tn_str * *)d1994)[(int64_t)v10];
void * t1998 = f_send_objc(v5, t1997);
uint8_t t1999 = f_is_pressed(t1998);
if (t1999) {
v7 = (v7 | ((int32_t)((uint32_t)1 << ((10 + v10) & 31))));
}
}
} else {
for (v10 = 0; v10 < 4; v10++) { tn_release(m1995); tn_objc_round(op1995, &oc1995);
int64_t t2001 = (int64_t)v10;
if (__builtin_expect((uint64_t)t2001 >= (uint64_t)l1994, 0)) tn_panic(1, 134217849, t2001, l1994);
tn_str * t2002 = ((tn_str * *)d1994)[t2001];
void * t2003 = f_send_objc(v5, t2002);
uint8_t t2004 = f_is_pressed(t2003);
if (t2004) {
v7 = (v7 | ((int32_t)((uint32_t)1 << ((10 + v10) & 31))));
}
}
tn_release(m1995); tn_objc_round(op1995, &oc1995);
}

static const struct { int32_t len; char d[11]; } s2005 = { 10, { 98,117,116,116,111,110,72,111,109,101,0 } };
void * t2006 = f_send_objc(v4, ((tn_str *)&s2005));
uint8_t t2007 = f_is_pressed(t2006);
if (t2007) {
v7 = (v7 | ((int32_t)((uint32_t)1 << (14 & 31))));
}
int64_t t2008 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2008 >= (uint64_t)l1954, 0)) tn_panic(1, 134217851, t2008, l1954);
((int32_t *)d1954)[t2008] = v7;
static const struct { int32_t len; char d[15]; } s2009 = { 14, { 108,101,102,116,84,104,117,109,98,115,116,105,99,107,0 } };
f__stick(v4, ((tn_str *)&s2009), v1, (v3 * 6));
static const struct { int32_t len; char d[16]; } s2010 = { 15, { 114,105,103,104,116,84,104,117,109,98,115,116,105,99,107,0 } };
f__stick(v4, ((tn_str *)&s2010), v1, ((v3 * 6) + 2));
int64_t t2011 = (((int64_t)v3 * (int64_t)6) + (int64_t)4);
static const struct { int32_t len; char d[12]; } s2012 = { 11, { 108,101,102,116,84,114,105,103,103,101,114,0 } };
void * t2013 = f_send_objc(v4, ((tn_str *)&s2012));
float t2014 = f_value(t2013);
if (__builtin_expect((uint64_t)t2011 >= (uint64_t)l1955, 0)) tn_panic(1, 134217854, t2011, l1955);
((float *)d1955)[t2011] = t2014;
int64_t t2015 = (((int64_t)v3 * (int64_t)6) + (int64_t)5);
static const struct { int32_t len; char d[13]; } s2016 = { 12, { 114,105,103,104,116,84,114,105,103,103,101,114,0 } };
void * t2017 = f_send_objc(v4, ((tn_str *)&s2016));
float t2018 = f_value(t2017);
if (__builtin_expect((uint64_t)t2015 >= (uint64_t)l1955, 0)) tn_panic(1, 134217855, t2015, l1955);
((float *)d1955)[t2015] = t2018;
}
tn_release(m1956); tn_objc_round(op1956, &oc1956);
}

tn_release(mark);
}
static inline void * f__constant(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_nemi_apple_constant(s0); }
static void * f_constant(tn_str * v0) {
void * t2019 = f__constant(v0);
void * t2020 = f_borrow(t2019);
return t2020;
}
static inline int32_t f_ask_api(tn_str * v0, int32_t v1) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_nemi_apple_ask(s0, v1); }
static inline uint8_t f_is_desktop(void) { return x_nemi_apple_is_desktop() != 0; }
static inline void f_keep_place(void * v0) { x_nemi_apple_keep_place(v0); }
static inline void f_above(void * v0, void * v1, void * v2) { x_nemi_apple_super(v0, v1, v2); }
static inline uint8_t f_above_yes(void * v0, void * v1, void * v2) { return x_nemi_apple_super_yes(v0, v1, v2) != 0; }
static inline void f_above_pair(void * v0, void * v1, void * v2, double v3, double v4) { x_nemi_apple_super_pair(v0, v1, v2, v3, v4); }
static inline void f_above_bool(void * v0, void * v1, void * v2, uint8_t v3) { x_nemi_apple_super_bool(v0, v1, v2, v3); }
static inline void f_attach(void * v0, void * v1, void * v2) { x_nemi_apple_attach(v0, v1, v2); }
static inline void * f__attached(void * v0, void * v1) { return x_nemi_apple_attached(v0, v1); }
static void * f_attached(void * v0, void * v1) {
void * t2021 = f__attached(v0, v1);
void * t2022 = f_take(t2021);
return t2022;
}
static inline void f_copy(void * v0, tn_arr * v1, int64_t v2) { x_nemi_apple_copy(v0, v1->p, v2); }
static inline uint8_t f_null_api(void * v0) { return x_nemi_apple_null(v0) != 0; }
static inline void * f_no_planes(void) { return x_nemi_apple_nothing(); }
static inline void * f__folders(int64_t v0, int64_t v1, uint8_t v2) { return x_NSSearchPathForDirectoriesInDomains(v0, v1, v2); }
static void * f_folders(int64_t v0) {
void * t2023 = f__folders(v0, INT64_C(1), 1);
void * t2024 = f_take(t2023);
return t2024;
}
static inline void f_frame_rate(void * v0, float v1, float v2, float v3) { x_nemi_apple_rate(v0, v1, v2, v3); }
static inline int32_t f_start_phone(int32_t v0, void * v1, void * v2) { return x_nemi_apple_main(v0, v1, v2); }
static inline void * f__class_of(void * v0) { return x_object_getClass(v0); }
static void * f_class_of(void * v0) {
void * t2025 = f__class_of(v0);
void * t2026 = f_borrow(t2025);
return t2026;
}
static inline void f_answer(void * v0, int64_t v1) { x_nemi_apple_answer(v0, v1); }
static inline void f_set_http(void * v0) { x_nemi_apple_set_http(v0); }
static inline uint8_t f_http_redirects(int64_t v0) { return x_nemi_apple_http_redirects(v0) != 0; }
static inline uint8_t f_http_accepts(int64_t v0, int32_t v1, int64_t v2) { return x_nemi_apple_http_accepts(v0, v1, v2) != 0; }
static inline void f_http_header(int64_t v0, tn_str * v1, int64_t v2, tn_str * v3, int64_t v4) { char b1[64]; char *s1 = tn_cstr_at(v1, b1, 1); char b3[64]; char *s3 = tn_cstr_at(v3, b3, 3); x_nemi_apple_http_header(v0, s1, v2, s3, v4); }
static inline uint8_t f_http_body(int64_t v0, void * v1, int64_t v2) { return x_nemi_apple_http_body(v0, v1, v2) != 0; }
static inline void f_http_ended(int64_t v0, int64_t v1, tn_str * v2, int64_t v3) { char b2[64]; char *s2 = tn_cstr_at(v2, b2, 2); x_nemi_apple_http_ended(v0, v1, s2, v3); }
static inline void f_set_plugins(void * v0) { x_nemi_apple_set_plugins(v0); }
static inline void f_plugin_answered(int64_t v0, uint8_t v1, tn_str * v2, int64_t v3) { char b2[64]; char *s2 = tn_cstr_at(v2, b2, 2); x_nemi_apple_plugin_answered(v0, v1, s2, v3); }
static inline void * f__plugin_call(void * v0, void * v1, void * v2, void * v3) { return x_nemi_apple_plugin_call(v0, v1, v2, v3); }
static void * f_plugin_call_api(void * v0, void * v1, void * v2, void * v3) {
void * t2027 = f__plugin_call(v0, v1, v2, v3);
void * t2028 = f_take(t2027);
return t2028;
}
static inline void * f__claim(void * v0, void * v1) { return x_nemi_apple_claim(v0, v1); }
static void * f_claim(void * v0, void * v1) {
void * t2029 = f__claim(v0, v1);
void * t2030 = f_own(t2029);
return t2030;
}
static tn_str * f_utf8_text(void * v0) {
static const struct { int32_t len; char d[9]; } s2031 = { 8, { 78,83,83,116,114,105,110,103,0 } };
void * t2032 = f_cls(((tn_str *)&s2031));
void * t2033 = f_new_text(t2032, v0, INT64_C(4));
tn_str * t2034 = f_text(t2033);
return t2034;
}
static inline void f_transform(void * v0, tn_arr * v1, int32_t v2) { x_nemi_apple_transform(v0, v1->p, v2); }
static inline void f_projection(void * v0, int64_t v1, double v2, double v3, double v4, double v5, tn_arr * v6, int32_t v7) { x_nemi_apple_projection(v0, v1, v2, v3, v4, v5, v6->p, v7); }
static inline void f_picture_place(void * v0, int64_t v1, double v2, double v3, tn_arr * v4) { x_nemi_apple_picture_place(v0, v1, v2, v3, v4->p); }
static inline void f_point(void * v0, void * v1, tn_arr * v2, int32_t v3) { x_nemi_apple_point(v0, v1, v2->p, v3); }
static inline void * f__anchor(void * v0, tn_arr * v1) { return x_nemi_apple_anchor(v0, v1->p); }
static void * f_anchor(void * v0, tn_arr * v1) {
void * t2035 = f__anchor(v0, v1);
void * t2036 = f_own(t2035);
return t2036;
}
static inline int32_t f_outline(void * v0, tn_arr * v1, int32_t v2, int32_t v3) { return x_nemi_apple_outline(v0, v1->p, v2, v3); }
static inline uint8_t f_lock_api(void * v0, uint8_t v1, int64_t v2, tn_arr * v3) { return x_nemi_apple_lock(v0, v1, v2, v3->p) != 0; }
static inline void f_unlock(void * v0) { x_nemi_apple_unlock(v0); }
static inline void * f_pixels(void * v0, uint8_t v1, int32_t v2) { return x_nemi_apple_pixels(v0, v1, v2); }
static inline int64_t f_count(void * v0) { return x_nemi_apple_count(v0); }
static inline void * f__at(void * v0, int64_t v1) { return x_nemi_apple_at(v0, v1); }
static void * f_at(void * v0, int64_t v1) {
void * t2037 = f__at(v0, v1);
void * t2038 = f_take(t2037);
return t2038;
}
static inline void * f__list(void) { return x_nemi_apple_list(); }
static void * f_list(void) {
void * t2039 = f__list();
void * t2040 = f_take(t2039);
return t2040;
}
static inline void f_add_api(void * v0, void * v1) { x_nemi_apple_add(v0, v1); }
static inline void * f__value_of(void * v0, void * v1) { return x_nemi_apple_value_of(v0, v1); }
static void * f_value_of(void * v0, void * v1) {
void * t2041 = f__value_of(v0, v1);
void * t2042 = f_take(t2041);
return t2042;
}
static inline void * f__dictionary_of(void * v0, void * v1) { return x_nemi_apple_dictionary_of(v0, v1); }
static void * f_dictionary_of(void * v0, void * v1) {
void * t2043 = f__dictionary_of(v0, v1);
void * t2044 = f_take(t2043);
return t2044;
}
static inline int64_t f_utf8(void * v0, int64_t v1) { return x_nemi_apple_utf8(v0, v1); }
static inline int64_t f_length(void * v0) { return x_nemi_apple_length(v0); }
static inline int32_t f_unit(void * v0, int64_t v1) { return x_nemi_apple_unit(v0, v1); }
static inline void * f__joined(void * v0, void * v1) { return x_nemi_apple_joined(v0, v1); }
static void * f_joined(void * v0, void * v1) {
void * t2045 = f__joined(v0, v1);
void * t2046 = f_take(t2045);
return t2046;
}
static inline uint8_t f_path_exists(void * v0, void * v1) { return x_nemi_apple_path_exists(v0, v1) != 0; }
static inline void * f__data_api(void * v0, int64_t v1) { return x_nemi_apple_data(v0, v1); }
static void * f_data(void * v0, int64_t v1) {
void * t2047 = f__data_api(v0, v1);
void * t2048 = f_take(t2047);
return t2048;
}
static inline void * f__url(void * v0) { return x_nemi_apple_url(v0); }
static void * f_url(void * v0) {
void * t2049 = f__url(v0);
void * t2050 = f_take(t2049);
return t2050;
}
static inline uint8_t f_is_file(void * v0) { return x_nemi_apple_is_file(v0) != 0; }
static inline void * f__application(void) { return x_nemi_apple_application(); }
static void * f_application(void) {
void * t2051 = f__application();
void * t2052 = f_take(t2051);
return t2052;
}
static inline uint8_t f_set_policy(void * v0, int64_t v1) { return x_nemi_apple_set_policy(v0, v1) != 0; }
static inline void f_set_menu(void * v0, void * v1) { x_nemi_apple_set_menu(v0, v1); }
static inline void f_set_submenu(void * v0, void * v1) { x_nemi_apple_set_submenu(v0, v1); }
static inline void * f__new_menu_item(void * v0, void * v1, void * v2, void * v3) { return x_nemi_apple_new_menu_item(v0, v1, v2, v3); }
static void * f_new_menu_item(void * v0, void * v1, void * v2, void * v3) {
void * t2053 = f__new_menu_item(v0, v1, v2, v3);
void * t2054 = f_own(t2053);
return t2054;
}
static inline void f_add_item(void * v0, void * v1) { x_nemi_apple_add_item(v0, v1); }
static inline void f_set_delegate(void * v0, void * v1) { x_nemi_apple_set_delegate(v0, v1); }
static inline void f_activate(void * v0, uint8_t v1) { x_nemi_apple_activate(v0, v1); }
static inline uint8_t f_is_active(void * v0) { return x_nemi_apple_is_active(v0) != 0; }
static inline void f_register_defaults(void * v0, void * v1) { x_nemi_apple_register_defaults(v0, v1); }
static inline uint8_t f_open_url(void * v0, void * v1) { return x_nemi_apple_open_url(v0, v1) != 0; }
static inline void * f__begin_activity(void * v0, int64_t v1, void * v2) { return x_nemi_apple_begin_activity(v0, v1, v2); }
static void * f_begin_activity(void * v0, int64_t v1, void * v2) {
void * t2055 = f__begin_activity(v0, v1, v2);
void * t2056 = f_take(t2055);
return t2056;
}
static inline void f_end_activity(void * v0, void * v1) { x_nemi_apple_end_activity(v0, v1); }
static inline void * f__timer(double v0, void * v1, void * v2, void * v3, uint8_t v4) { return x_nemi_apple_timer(v0, v1, v2, v3, v4); }
static void * f_timer(double v0, void * v1, void * v2, void * v3, uint8_t v4) {
void * t2057 = f__timer(v0, v1, v2, v3, v4);
void * t2058 = f_take(t2057);
return t2058;
}
static inline void f_add_timer(void * v0, void * v1, void * v2) { x_nemi_apple_add_timer(v0, v1, v2); }
static inline void * f__new_window(void * v0, double v1, double v2, double v3, double v4, int64_t v5, int64_t v6, uint8_t v7) { return x_nemi_apple_new_window(v0, v1, v2, v3, v4, v5, v6, v7); }
static void * f_new_window(void * v0, double v1, double v2, double v3, double v4, int64_t v5, int64_t v6, uint8_t v7) {
void * t2059 = f__new_window(v0, v1, v2, v3, v4, v5, v6, v7);
void * t2060 = f_own(t2059);
return t2060;
}
static inline void * f__new_view_api(void * v0, double v1, double v2, double v3, double v4) { return x_nemi_apple_new_view(v0, v1, v2, v3, v4); }
static void * f_new_view(void * v0, double v1, double v2, double v3, double v4) {
void * t2061 = f__new_view_api(v0, v1, v2, v3, v4);
void * t2062 = f_own(t2061);
return t2062;
}
static inline void * f__new_area(void * v0, double v1, double v2, double v3, double v4, int64_t v5, void * v6, void * v7) { return x_nemi_apple_new_area(v0, v1, v2, v3, v4, v5, v6, v7); }
static void * f_new_area(void * v0, double v1, double v2, double v3, double v4, int64_t v5, void * v6, void * v7) {
void * t2063 = f__new_area(v0, v1, v2, v3, v4, v5, v6, v7);
void * t2064 = f_own(t2063);
return t2064;
}
static inline void f_add_area(void * v0, void * v1) { x_nemi_apple_add_area(v0, v1); }
static inline void f_first_front(void * v0) { x_nemi_apple_first_front(v0); }
static inline void f_center(void * v0) { x_nemi_apple_center(v0); }
static inline void f_hide(void) { x_nemi_apple_hide(); }
static inline void f_unhide(void) { x_nemi_apple_unhide(); }
static inline void f_set_least_size(void * v0, double v1, double v2) { x_nemi_apple_set_least_size(v0, v1, v2); }
static inline void f_set_aspect(void * v0, double v1, double v2) { x_nemi_apple_set_aspect(v0, v1, v2); }
static inline void f_set_behavior(void * v0, int64_t v1) { x_nemi_apple_set_behavior(v0, v1); }
static inline void f_set_title(void * v0, void * v1) { x_nemi_apple_set_title(v0, v1); }
static inline void f_set_released(void * v0, uint8_t v1) { x_nemi_apple_set_released(v0, v1); }
static inline void f_set_moves(void * v0, uint8_t v1) { x_nemi_apple_set_moves(v0, v1); }
static inline void f_set_background(void * v0, void * v1) { x_nemi_apple_set_background(v0, v1); }
static inline void * f__color(double v0, double v1, double v2, double v3) { return x_nemi_apple_color(v0, v1, v2, v3); }
static void * f_color(double v0, double v1, double v2, double v3) {
void * t2065 = f__color(v0, v1, v2, v3);
void * t2066 = f_take(t2065);
return t2066;
}
static inline void f_set_view(void * v0, void * v1) { x_nemi_apple_set_view(v0, v1); }
static inline void * f__content_view(void * v0) { return x_nemi_apple_content_view(v0); }
static void * f_content_view(void * v0) {
void * t2067 = f__content_view(v0);
void * t2068 = f_take(t2067);
return t2068;
}
static inline S_8_Rect f_frame(void * v0) { struct tn_c10 r = x_nemi_apple_frame(v0); return (S_8_Rect){ .f0 = r.f0, .f1 = r.f1, .f2 = r.f2, .f3 = r.f3 }; }
static inline S_8_Rect f_visible_frame(void * v0) { struct tn_c10 r = x_nemi_apple_visible_frame(v0); return (S_8_Rect){ .f0 = r.f0, .f1 = r.f1, .f2 = r.f2, .f3 = r.f3 }; }
static inline S_8_Rect f_bounds(void * v0) { struct tn_c10 r = x_nemi_apple_bounds(v0); return (S_8_Rect){ .f0 = r.f0, .f1 = r.f1, .f2 = r.f2, .f3 = r.f3 }; }
static inline void f_set_origin(void * v0, double v1, double v2) { x_nemi_apple_set_origin(v0, v1, v2); }
static inline void f_set_frame(void * v0, double v1, double v2, double v3, double v4, uint8_t v5) { x_nemi_apple_set_frame(v0, v1, v2, v3, v4, v5); }
static inline void f_order_back(void * v0, void * v1) { x_nemi_apple_order_back(v0, v1); }
static inline void f_order_front(void * v0, void * v1) { x_nemi_apple_order_front(v0, v1); }
static inline uint8_t f_make_first(void * v0, void * v1) { return x_nemi_apple_make_first(v0, v1) != 0; }
static inline void f_toggle_fullscreen(void * v0, void * v1) { x_nemi_apple_toggle_fullscreen(v0, v1); }
static inline int64_t f_style(void * v0) { return x_nemi_apple_style(v0); }
static inline uint8_t f_is_miniaturized(void * v0) { return x_nemi_apple_is_miniaturized(v0) != 0; }
static inline uint8_t f_is_visible(void * v0) { return x_nemi_apple_is_visible(v0) != 0; }
static inline void * f__window_of(void * v0) { return x_nemi_apple_window_of(v0); }
static void * f_window_of(void * v0) {
void * t2069 = f__window_of(v0);
void * t2070 = f_take(t2069);
return t2070;
}
static inline void * f__screen_of(void * v0) { return x_nemi_apple_screen_of(v0); }
static void * f_screen_of(void * v0) {
void * t2071 = f__screen_of(v0);
void * t2072 = f_take(t2071);
return t2072;
}
static inline double f_scale_of(void * v0) { return x_nemi_apple_scale_of(v0); }
static inline void * f__layer_of(void * v0) { return x_nemi_apple_layer_of(v0); }
static void * f_layer_of(void * v0) {
void * t2073 = f__layer_of(v0);
void * t2074 = f_take(t2073);
return t2074;
}
static inline void f_set_layer_scale(void * v0, double v1) { x_nemi_apple_set_layer_scale(v0, v1); }
static inline void f_set_wants_layer(void * v0, uint8_t v1) { x_nemi_apple_set_wants_layer(v0, v1); }
static inline void f_set_redraw(void * v0, int64_t v1) { x_nemi_apple_set_redraw(v0, v1); }
static inline void f_set_sync(void * v0, uint8_t v1) { x_nemi_apple_set_sync(v0, v1); }
static inline S_8_Rect f_safe_insets(void * v0) { struct tn_c10 r = x_nemi_apple_safe_insets(v0); return (S_8_Rect){ .f0 = r.f0, .f1 = r.f1, .f2 = r.f2, .f3 = r.f3 }; }
static inline void f_add_cursor_area(void * v0, double v1, double v2, double v3, double v4, void * v5) { x_nemi_apple_add_cursor_area(v0, v1, v2, v3, v4, v5); }
static inline void f_renew_cursors(void * v0, void * v1) { x_nemi_apple_renew_cursors(v0, v1); }
static inline S_8_Pair f_place_of(void * v0) { struct tn_c9 r = x_nemi_apple_place_of(v0); return (S_8_Pair){ .f0 = r.f0, .f1 = r.f1 }; }
static inline S_8_Pair f_place_in(void * v0, double v1, double v2, void * v3) { struct tn_c9 r = x_nemi_apple_place_in(v0, v1, v2, v3); return (S_8_Pair){ .f0 = r.f0, .f1 = r.f1 }; }
static inline int64_t f_flags(void * v0) { return x_nemi_apple_flags(v0); }
static inline double f_delta_x(void * v0) { return x_nemi_apple_delta_x(v0); }
static inline double f_delta_y(void * v0) { return x_nemi_apple_delta_y(v0); }
static inline double f_scroll_x(void * v0) { return x_nemi_apple_scroll_x(v0); }
static inline double f_scroll_y(void * v0) { return x_nemi_apple_scroll_y(v0); }
static inline uint8_t f_is_precise(void * v0) { return x_nemi_apple_is_precise(v0) != 0; }
static inline double f_magnification(void * v0) { return x_nemi_apple_magnification(v0); }
static inline int32_t f_key_code(void * v0) { return x_nemi_apple_key_code(v0); }
static inline uint8_t f_is_repeat(void * v0) { return x_nemi_apple_is_repeat(v0) != 0; }
static inline void * f__characters(void * v0) { return x_nemi_apple_characters(v0); }
static void * f_characters(void * v0) {
void * t2075 = f__characters(v0);
void * t2076 = f_take(t2075);
return t2076;
}
static inline void * f__new_bitmap(void * v0, void * v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5, uint8_t v6, uint8_t v7, void * v8, int64_t v9, int64_t v10, int64_t v11) { return x_nemi_apple_new_bitmap(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11); }
static void * f_new_bitmap(void * v0, void * v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5, uint8_t v6, uint8_t v7, void * v8, int64_t v9, int64_t v10, int64_t v11) {
void * t2077 = f__new_bitmap(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11);
void * t2078 = f_own(t2077);
return t2078;
}
static inline void * f_bitmap_data(void * v0) { return x_nemi_apple_bitmap_data(v0); }
static inline void * f__new_image(void * v0, double v1, double v2) { return x_nemi_apple_new_image(v0, v1, v2); }
static void * f_new_image(void * v0, double v1, double v2) {
void * t2079 = f__new_image(v0, v1, v2);
void * t2080 = f_own(t2079);
return t2080;
}
static inline void f_add_picture(void * v0, void * v1) { x_nemi_apple_add_picture(v0, v1); }
static inline void * f__new_cursor(void * v0, void * v1, double v2, double v3) { return x_nemi_apple_new_cursor(v0, v1, v2, v3); }
static void * f_new_cursor(void * v0, void * v1, double v2, double v3) {
void * t2081 = f__new_cursor(v0, v1, v2, v3);
void * t2082 = f_own(t2081);
return t2082;
}
static inline void * f__text_of_kind(void * v0, void * v1) { return x_nemi_apple_text_of_kind(v0, v1); }
static void * f_text_of_kind(void * v0, void * v1) {
void * t2083 = f__text_of_kind(v0, v1);
void * t2084 = f_take(t2083);
return t2084;
}
static inline int64_t f_clear(void * v0) { return x_nemi_apple_clear(v0); }
static inline uint8_t f_set_text(void * v0, void * v1, void * v2) { return x_nemi_apple_set_text(v0, v1, v2) != 0; }
static inline uint8_t f_set_data(void * v0, void * v1, void * v2) { return x_nemi_apple_set_data(v0, v1, v2) != 0; }
static inline uint8_t f_is_speaking(void * v0) { return x_nemi_apple_is_speaking(v0) != 0; }
static inline uint8_t f_stop_speaking(void * v0, int64_t v1) { return x_nemi_apple_stop_speaking(v0, v1) != 0; }
static inline void * f__utterance(void * v0) { return x_nemi_apple_utterance(v0); }
static void * f_utterance(void * v0) {
void * t2085 = f__utterance(v0);
void * t2086 = f_take(t2085);
return t2086;
}
static inline void * f__voice(void * v0) { return x_nemi_apple_voice(v0); }
static void * f_voice(void * v0) {
void * t2087 = f__voice(v0);
void * t2088 = f_take(t2087);
return t2088;
}
static inline void f_set_voice(void * v0, void * v1) { x_nemi_apple_set_voice(v0, v1); }
static inline void f_speak(void * v0, void * v1) { x_nemi_apple_speak(v0, v1); }
static inline uint8_t f_voice_over(void * v0) { return x_nemi_apple_voice_over(v0) != 0; }
static inline int64_t f_allowed_api(void * v0) { return x_nemi_apple_allowed(v0); }
static inline void f_ask_for(void * v0, void * v1) { x_nemi_apple_ask_for(v0, v1); }
static inline uint8_t f_is_pressed(void * v0) { return x_nemi_apple_is_pressed(v0) != 0; }
static inline float f_value(void * v0) { return x_nemi_apple_value(v0); }
static inline void * f__name_of(void * v0) { return x_nemi_apple_name_of(v0); }
static void * f_name_of(void * v0) {
void * t2089 = f__name_of(v0);
void * t2090 = f_take(t2089);
return t2090;
}
static inline void * f__new_phone_window(void * v0, void * v1) { return x_nemi_apple_new_phone_window(v0, v1); }
static void * f_new_phone_window(void * v0, void * v1) {
void * t2091 = f__new_phone_window(v0, v1);
void * t2092 = f_own(t2091);
return t2092;
}
static inline void * f__new_recognizer(void * v0, void * v1, void * v2) { return x_nemi_apple_new_recognizer(v0, v1, v2); }
static void * f_new_recognizer(void * v0, void * v1, void * v2) {
void * t2093 = f__new_recognizer(v0, v1, v2);
void * t2094 = f_own(t2093);
return t2094;
}
static inline void f_add_recognizer(void * v0, void * v1) { x_nemi_apple_add_recognizer(v0, v1); }
static inline void f_set_scrolls(void * v0, int64_t v1) { x_nemi_apple_set_scrolls(v0, v1); }
static inline void f_set_touches(void * v0, void * v1) { x_nemi_apple_set_touches(v0, v1); }
static inline void f_set_many_touches(void * v0, uint8_t v1) { x_nemi_apple_set_many_touches(v0, v1); }
static inline void f_set_content_scale(void * v0, double v1) { x_nemi_apple_set_content_scale(v0, v1); }
static inline double f_native_scale(void * v0) { return x_nemi_apple_native_scale(v0); }
static inline S_8_Pair f_place_of_touch(void * v0, void * v1) { struct tn_c9 r = x_nemi_apple_place_of_touch(v0, v1); return (S_8_Pair){ .f0 = r.f0, .f1 = r.f1 }; }
static inline S_8_Pair f_moved_by(void * v0, void * v1) { struct tn_c9 r = x_nemi_apple_moved_by(v0, v1); return (S_8_Pair){ .f0 = r.f0, .f1 = r.f1 }; }
static inline void f_set_moved_by(void * v0, double v1, double v2, void * v3) { x_nemi_apple_set_moved_by(v0, v1, v2, v3); }
static inline int64_t f_touch_type(void * v0) { return x_nemi_apple_touch_type(v0); }
static inline int64_t f_buttons(void * v0) { return x_nemi_apple_buttons(v0); }
static inline int64_t f_hid_code(void * v0) { return x_nemi_apple_hid_code(v0); }
static inline uint8_t f_is_first(void * v0) { return x_nemi_apple_is_first(v0) != 0; }
static inline uint8_t f_become_first(void * v0) { return x_nemi_apple_become_first(v0) != 0; }
static inline uint8_t f_resign_first(void * v0) { return x_nemi_apple_resign_first(v0) != 0; }
static inline void f_observe(void * v0, void * v1, void * v2, void * v3, void * v4) { x_nemi_apple_observe(v0, v1, v2, v3, v4); }
static inline S_8_Rect f_rect_of(void * v0) { struct tn_c10 r = x_nemi_apple_rect_of(v0); return (S_8_Rect){ .f0 = r.f0, .f1 = r.f1, .f2 = r.f2, .f3 = r.f3 }; }
static inline S_8_Rect f_rect_from(void * v0, double v1, double v2, double v3, double v4, void * v5) { struct tn_c10 r = x_nemi_apple_rect_from(v0, v1, v2, v3, v4, v5); return (S_8_Rect){ .f0 = r.f0, .f1 = r.f1, .f2 = r.f2, .f3 = r.f3 }; }
static inline void * f__display_link(void * v0, void * v1) { return x_nemi_apple_display_link(v0, v1); }
static void * f_display_link(void * v0, void * v1) {
void * t2095 = f__display_link(v0, v1);
void * t2096 = f_take(t2095);
return t2096;
}
static inline void f_add_link(void * v0, void * v1, void * v2) { x_nemi_apple_add_link(v0, v1, v2); }
static inline void f_set_paused(void * v0, uint8_t v1) { x_nemi_apple_set_paused(v0, v1); }
static inline void f_layout_now(void * v0) { x_nemi_apple_layout_now(v0); }
static inline void f_set_scene(void * v0, void * v1) { x_nemi_apple_set_scene(v0, v1); }
static inline void f_set_root(void * v0, void * v1) { x_nemi_apple_set_root(v0, v1); }
static inline void f_show_window(void * v0) { x_nemi_apple_show_window(v0); }
static inline void f_later(void * v0, void * v1, void * v2, uint8_t v3) { x_nemi_apple_later(v0, v1, v2, v3); }
static inline uint8_t f_answers(void * v0, void * v1) { return x_nemi_apple_answers(v0, v1) != 0; }
static inline void * f__number_of(uint8_t v0) { return x_nemi_apple_number_of(v0); }
static void * f_number_of(uint8_t v0) {
void * t2097 = f__number_of(v0);
void * t2098 = f_take(t2097);
return t2098;
}
static inline void f_put(void * v0, void * v1, void * v2) { x_nemi_apple_put(v0, v1, v2); }
static inline uint8_t f_open_in_place(void * v0) { return x_nemi_apple_open_in_place(v0) != 0; }
static inline uint8_t f_give_url(void * v0, void * v1, void * v2, void * v3) { return x_nemi_apple_give_url(v0, v1, v2, v3) != 0; }
static inline uint8_t f_give_activity(void * v0, void * v1, void * v2, void * v3) { return x_nemi_apple_give_activity(v0, v1, v2, v3) != 0; }
static inline void f_open_outside(void * v0, void * v1, void * v2, void * v3) { x_nemi_apple_open_outside(v0, v1, v2, v3); }
static inline void f_paste(void * v0, void * v1) { x_nemi_apple_paste(v0, v1); }
static inline void f_paste_data(void * v0, void * v1, void * v2) { x_nemi_apple_paste_data(v0, v1, v2); }
static inline uint8_t f_contains(void * v0, void * v1) { return x_nemi_apple_contains(v0, v1) != 0; }
static inline void f_set_only(void * v0, uint8_t v1) { x_nemi_apple_set_only(v0, v1); }
static inline void f_set_shutdown(void * v0, uint8_t v1) { x_nemi_apple_set_shutdown(v0, v1); }
static inline uint8_t f_start_engine(void * v0, void * v1) { return x_nemi_apple_start_engine(v0, v1) != 0; }
static inline void * f__new_engine(void * v0, void * v1) { return x_nemi_apple_new_engine(v0, v1); }
static void * f_new_engine(void * v0, void * v1) {
void * t2099 = f__new_engine(v0, v1);
void * t2100 = f_own(t2099);
return t2100;
}
static inline void * f__engine_for(void * v0, void * v1) { return x_nemi_apple_engine_for(v0, v1); }
static void * f_engine_for(void * v0, void * v1) {
void * t2101 = f__engine_for(v0, v1);
void * t2102 = f_take(t2101);
return t2102;
}
static inline void * f__new_parameter(void * v0, void * v1, float v2) { return x_nemi_apple_new_parameter(v0, v1, v2); }
static void * f_new_parameter(void * v0, void * v1, float v2) {
void * t2103 = f__new_parameter(v0, v1, v2);
void * t2104 = f_own(t2103);
return t2104;
}
static inline void * f__new_change(void * v0, void * v1, float v2, double v3) { return x_nemi_apple_new_change(v0, v1, v2, v3); }
static void * f_new_change(void * v0, void * v1, float v2, double v3) {
void * t2105 = f__new_change(v0, v1, v2, v3);
void * t2106 = f_own(t2105);
return t2106;
}
static inline void * f__new_event(void * v0, void * v1, void * v2, double v3, double v4) { return x_nemi_apple_new_event(v0, v1, v2, v3, v4); }
static void * f_new_event(void * v0, void * v1, void * v2, double v3, double v4) {
void * t2107 = f__new_event(v0, v1, v2, v3, v4);
void * t2108 = f_own(t2107);
return t2108;
}
static inline void * f__new_pattern(void * v0, void * v1, void * v2, void * v3) { return x_nemi_apple_new_pattern(v0, v1, v2, v3); }
static void * f_new_pattern(void * v0, void * v1, void * v2, void * v3) {
void * t2109 = f__new_pattern(v0, v1, v2, v3);
void * t2110 = f_own(t2109);
return t2110;
}
static inline void * f__looped_player(void * v0, void * v1, void * v2) { return x_nemi_apple_looped_player(v0, v1, v2); }
static void * f_looped_player(void * v0, void * v1, void * v2) {
void * t2111 = f__looped_player(v0, v1, v2);
void * t2112 = f_take(t2111);
return t2112;
}
static inline void * f__player_of(void * v0, void * v1, void * v2) { return x_nemi_apple_player_of(v0, v1, v2); }
static void * f_player_of(void * v0, void * v1, void * v2) {
void * t2113 = f__player_of(v0, v1, v2);
void * t2114 = f_take(t2113);
return t2114;
}
static inline void f_set_loop(void * v0, uint8_t v1) { x_nemi_apple_set_loop(v0, v1); }
static inline uint8_t f_play(void * v0, double v1, void * v2) { return x_nemi_apple_play(v0, v1, v2) != 0; }
static inline uint8_t f_stop_player(void * v0, double v1, void * v2) { return x_nemi_apple_stop_player(v0, v1, v2) != 0; }
static inline uint8_t f_change(void * v0, void * v1, double v2, void * v3) { return x_nemi_apple_change(v0, v1, v2, v3) != 0; }
static inline uint8_t f_has_haptics(void * v0) { return x_nemi_apple_has_haptics(v0) != 0; }
static inline void f_end_engine(void * v0, void * v1) { x_nemi_apple_end_engine(v0, v1); }
static inline void * f__request(void * v0, int64_t v1, double v2) { return x_nemi_apple_request(v0, v1, v2); }
static void * f_request(void * v0, int64_t v1, double v2) {
void * t2115 = f__request(v0, v1, v2);
void * t2116 = f_take(t2115);
return t2116;
}
static inline void f_set_method(void * v0, void * v1) { x_nemi_apple_set_method(v0, v1); }
static inline void f_set_header(void * v0, void * v1, void * v2) { x_nemi_apple_set_header(v0, v1, v2); }
static inline void f_set_body(void * v0, void * v1) { x_nemi_apple_set_body(v0, v1); }
static inline void f_set_cookies(void * v0, uint8_t v1) { x_nemi_apple_set_cookies(v0, v1); }
static inline void f_set_credentials(void * v0, void * v1) { x_nemi_apple_set_credentials(v0, v1); }
static inline void f_set_cache(void * v0, void * v1) { x_nemi_apple_set_cache(v0, v1); }
static inline void f_set_most_time(void * v0, double v1) { x_nemi_apple_set_most_time(v0, v1); }
static inline void * f__session(void * v0, void * v1, void * v2) { return x_nemi_apple_session(v0, v1, v2); }
static void * f_session(void * v0, void * v1, void * v2) {
void * t2117 = f__session(v0, v1, v2);
void * t2118 = f_take(t2117);
return t2118;
}
static inline void * f__data_task(void * v0, void * v1) { return x_nemi_apple_data_task(v0, v1); }
static void * f_data_task(void * v0, void * v1) {
void * t2119 = f__data_task(v0, v1);
void * t2120 = f_take(t2119);
return t2120;
}
static inline void f_set_note(void * v0, void * v1) { x_nemi_apple_set_note(v0, v1); }
static inline void * f__note(void * v0) { return x_nemi_apple_note(v0); }
static void * f_note(void * v0) {
void * t2121 = f__note(v0);
void * t2122 = f_take(t2121);
return t2122;
}
static inline int64_t f_as_number(void * v0) { return x_nemi_apple_as_number(v0); }
static inline int64_t f_expected(void * v0) { return x_nemi_apple_expected(v0); }
static inline int64_t f_status(void * v0) { return x_nemi_apple_status(v0); }
static inline void * f__header(void * v0, void * v1) { return x_nemi_apple_header(v0, v1); }
static void * f_header(void * v0, void * v1) {
void * t2123 = f__header(v0, v1);
void * t2124 = f_take(t2123);
return t2124;
}
static inline void * f_bytes(void * v0) { return x_nemi_apple_bytes(v0); }
static inline int64_t f_error_code(void * v0) { return x_nemi_apple_error_code(v0); }
static inline void f_cancel_api(void * v0) { x_nemi_apple_cancel(v0); }
static inline void * f__info(void * v0, void * v1) { return x_nemi_apple_info(v0, v1); }
static void * f_info(void * v0, void * v1) {
void * t2125 = f__info(v0, v1);
void * t2126 = f_take(t2125);
return t2126;
}
static inline uint8_t f_conforms(void * v0, void * v1) { return x_nemi_apple_conforms(v0, v1) != 0; }
static inline void * f__new_object(void * v0) { return x_nemi_apple_new_object(v0); }
static void * f_new_object(void * v0) {
void * t2127 = f__new_object(v0);
void * t2128 = f_own(t2127);
return t2128;
}
static inline void * f__of_json(void * v0, int64_t v1, void * v2) { return x_nemi_apple_of_json(v0, v1, v2); }
static void * f_of_json(void * v0, int64_t v1, void * v2) {
void * t2129 = f__of_json(v0, v1, v2);
void * t2130 = f_take(t2129);
return t2130;
}
static inline void * f__json(void * v0, int64_t v1, void * v2) { return x_nemi_apple_json(v0, v1, v2); }
static void * f_json_api(void * v0, int64_t v1, void * v2) {
void * t2131 = f__json(v0, v1, v2);
void * t2132 = f_take(t2131);
return t2132;
}
static inline void * f__long_of(int64_t v0) { return x_nemi_apple_long_of(v0); }
static void * f_long_of(int64_t v0) {
void * t2133 = f__long_of(v0);
void * t2134 = f_take(t2133);
return t2134;
}
static inline uint8_t f_is_key(void * v0) { return x_nemi_apple_is_key(v0) != 0; }
static inline void * f__new_text(void * v0, void * v1, int64_t v2) { return x_nemi_apple_new_text(v0, v1, v2); }
static void * f_new_text(void * v0, void * v1, int64_t v2) {
void * t2135 = f__new_text(v0, v1, v2);
void * t2136 = f_own(t2135);
return t2136;
}
static inline uint8_t f_is_supported(void * v0) { return x_nemi_apple_is_supported(v0) != 0; }
static inline uint8_t f_can_see(void * v0, int64_t v1) { return x_nemi_apple_can_see(v0, v1) != 0; }
static inline void f_set_seen(void * v0, int64_t v1) { x_nemi_apple_set_seen(v0, v1); }
static inline void f_set_planes(void * v0, int64_t v1) { x_nemi_apple_set_planes(v0, v1); }
static inline void f_set_light(void * v0, uint8_t v1) { x_nemi_apple_set_light(v0, v1); }
static inline void f_run_session(void * v0, void * v1, int64_t v2) { x_nemi_apple_run_session(v0, v1, v2); }
static inline void f_add_anchor(void * v0, void * v1) { x_nemi_apple_add_anchor(v0, v1); }
static inline void f_remove_anchor(void * v0, void * v1) { x_nemi_apple_remove_anchor(v0, v1); }
static inline double f_taken_at(void * v0) { return x_nemi_apple_taken_at(v0); }
static inline int64_t f_tracking(void * v0) { return x_nemi_apple_tracking(v0); }
static inline double f_brightness(void * v0) { return x_nemi_apple_brightness(v0); }
static inline double f_warmth(void * v0) { return x_nemi_apple_warmth(v0); }
static inline void * f_picture_api(void * v0) { return x_nemi_apple_picture(v0); }
static inline void * f_depth_map(void * v0) { return x_nemi_apple_depth_map(v0); }
static inline void * f_sureness(void * v0) { return x_nemi_apple_sureness(v0); }
static inline int64_t f_alignment(void * v0) { return x_nemi_apple_alignment(v0); }
static inline int64_t f_class_of_plane(void * v0) { return x_nemi_apple_class_of_plane(v0); }
static inline float f_wide(void * v0) { return x_nemi_apple_wide(v0); }
static inline float f_high(void * v0) { return x_nemi_apple_high(v0); }
static inline uint8_t f_is_tracked(void * v0) { return x_nemi_apple_is_tracked(v0) != 0; }
static inline int64_t f_orientation(void * v0) { return x_nemi_apple_orientation(v0); }
static inline void f_remove_api(void * v0, void * v1) { x_nemi_apple_remove(v0, v1); }
static inline void * f_cls(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_objc_getClass(s0); }
static void * f_sel_objc(tn_str * v0) {
int32_t t2137 = v0->len;
void * t2138 = f_sel_core(v0, ((int64_t)((int64_t)t2137)));
return t2138;
}
static inline void * f_protocol(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_objc_getProtocol(s0); }
static inline void * f_take(void * v0) { return x_fdg_objc_take(v0); }
static inline void * f_own(void * v0) { return x_fdg_objc_own(v0); }
static inline void * f_nil(void) { return x_fdg_objc_nil(); }
static inline uint8_t f_is_nil(void * v0) { return x_fdg_objc_is_nil(v0) != 0; }
static inline void * f_raw(void * v0) { return x_fdg_objc_raw(v0); }
static inline void * f_borrow(void * v0) { return x_fdg_objc_raw(v0); }
static inline int64_t f_key(void * v0) { return x_fdg_objc_key(v0); }
static inline void * f_retain(void * v0) { return x_objc_retain(v0); }
static inline void f_release_objc(void * v0) { x_objc_release(v0); }
static inline void * f_autorelease(void * v0) { return x_objc_autorelease(v0); }
static inline int64_t f_retain_count(void * v0) { return x_fdg_objc_retain_count(v0); }
static inline void * f_pool(void) { return x_fdg_objc_pool(); }
static inline void f_drain(void * v0) { x_fdg_objc_drain(v0); }
static inline void * f_lend(void * v0) { return x_objc_retain(v0); }
static void * f_send_objc(void * v0, tn_str * v1) {
uint8_t v2;
int32_t t2139 = v1->len;
int32_t t2140 = f_family(v1, ((int64_t)((int64_t)t2139)));
if ((t2140 == 2)) {
void * t2141 = f_lend(v0);
void * t2142 = f_borrow(t2141);
void * t2143 = f_sel_objc(v1);
void * t2144 = f_send_core(t2142, t2143);
void * t2145 = f_own(t2144);
return t2145;
}
void * t2146 = f_sel_objc(v1);
uint8_t t2147 = f_gives(v0, t2146);
v2 = t2147;
void * t2148 = f_sel_objc(v1);
void * t2149 = f_send_core(v0, t2148);
void * t2150 = f_result(v1, v2, t2149);
return t2150;
}
static void * f_send1(void * v0, tn_str * v1, void * v2) {
uint8_t v3;
int32_t t2151 = v1->len;
int32_t t2152 = f_family(v1, ((int64_t)((int64_t)t2151)));
if ((t2152 == 2)) {
void * t2153 = f_lend(v0);
void * t2154 = f_borrow(t2153);
void * t2155 = f_sel_objc(v1);
void * t2156 = f_send_p(t2154, t2155, v2);
void * t2157 = f_own(t2156);
return t2157;
}
void * t2158 = f_sel_objc(v1);
uint8_t t2159 = f_gives(v0, t2158);
v3 = t2159;
void * t2160 = f_sel_objc(v1);
void * t2161 = f_send_p(v0, t2160, v2);
void * t2162 = f_result(v1, v3, t2161);
return t2162;
}
static void * f_new(tn_str * v0) {
void * t2163 = f_cls(v0);
static const struct { int32_t len; char d[6]; } s2165 = { 5, { 97,108,108,111,99,0 } };
static void *sel2164;
if (!sel2164) sel2164 = f_objc_sel_literal(((tn_str *)&s2165));
void * t2166 = f_send_core(t2163, sel2164);
void * t2167 = f_borrow(t2166);
static const struct { int32_t len; char d[5]; } s2169 = { 4, { 105,110,105,116,0 } };
static void *sel2168;
if (!sel2168) sel2168 = f_objc_sel_literal(((tn_str *)&s2169));
void * t2170 = f_send_core(t2167, sel2168);
void * t2171 = f_own(t2170);
return t2171;
}
static void * f_nsstr(tn_str * v0) {
static const struct { int32_t len; char d[9]; } s2172 = { 8, { 78,83,83,116,114,105,110,103,0 } };
void * t2173 = f_cls(((tn_str *)&s2172));
static const struct { int32_t len; char d[22]; } s2175 = { 21, { 115,116,114,105,110,103,87,105,116,104,85,84,70,56,83,116,114,105,110,103,58,0 } };
static void *sel2174;
if (!sel2174) sel2174 = f_objc_sel_literal(((tn_str *)&s2175));
void * t2176 = f_send_s(t2173, sel2174, v0);
void * t2177 = f_take(t2176);
return t2177;
}
static tn_str * f_text(void * v0) {
uint8_t t2178 = f_is_nil(v0);
if (t2178) {
static const struct { int32_t len; char d[1]; } s2179 = { 0, { 0 } };
return ((tn_str *)&s2179);
}
static const struct { int32_t len; char d[11]; } s2181 = { 10, { 85,84,70,56,83,116,114,105,110,103,0 } };
static void *sel2180;
if (!sel2180) sel2180 = f_objc_sel_literal(((tn_str *)&s2181));
tn_str * t2182 = f_send_text(v0, sel2180);
return t2182;
}
static inline uint8_t f_is_a(void * v0, tn_str * v1) {
char *mark = tn_mark();
tn_objc_pool();
static const struct { int32_t len; char d[15]; } s2184 = { 14, { 105,115,75,105,110,100,79,102,67,108,97,115,115,58,0 } };
static void *sel2183;
if (!sel2183) sel2183 = f_objc_sel_literal(((tn_str *)&s2184));
void * t2185 = f_cls(v1);
uint8_t t2186 = f_send_bool(v0, sel2183, t2185);
uint8_t t2187 = t2186;
tn_release(mark); return t2187;
}
static tn_str * f_describe(void * v0) {
static const struct { int32_t len; char d[12]; } s2188 = { 11, { 100,101,115,99,114,105,112,116,105,111,110,0 } };
void * t2189 = f_send_objc(v0, ((tn_str *)&s2188));
tn_str * t2190 = f_text(t2189);
return t2190;
}
static tn_enum * f_subclass(tn_str * v0, tn_str * v1, tn_arr * v2) {
void * v3;
void * v4;
tn_str * v5;
void * v6;
void * t2191 = f_cls(v0);
v3 = t2191;
uint8_t t2192 = f_is_nil(v3);
if (t2192) {
static const struct { int32_t len; char d[22]; } s2193 = { 21, { 110,111,32,79,98,106,101,99,116,105,118,101,45,67,32,99,108,97,115,115,32,0 } };
tn_str * t2194 = tn_concat(((tn_str *)&s2193), v0);
tn_enum * t2195 = tn_alloc(sizeof(V0_1));
t2195->tag = 1;
((V0_1 *)t2195)->f0 = t2194;
return t2195;
}
void * t2196 = f_new_class(v3, v1, INT64_C(0));
v4 = t2196;
uint8_t t2197 = f_is_nil(v4);
if (t2197) {
static const struct { int32_t len; char d[23]; } s2198 = { 22, { 116,104,101,32,79,98,106,101,99,116,105,118,101,45,67,32,99,108,97,115,115,32,0 } };
static const struct { int32_t len; char d[16]; } s2199 = { 15, { 32,101,120,105,115,116,115,32,97,108,114,101,97,100,121,0 } };
tn_str * t2200 = tn_concat_n((tn_str *[]){ ((tn_str *)&s2198), v1, ((tn_str *)&s2199) }, 3);
tn_enum * t2201 = tn_alloc(sizeof(V0_1));
t2201->tag = 1;
((V0_1 *)t2201)->f0 = t2200;
return t2201;
}
tn_arr * t2202 = v2;
int32_t t2203 = t2202->len;
char *m2204 = tn_mark();
for (int64_t it2202 = 0; it2202 < t2203; it2202++) { tn_release(m2204);
v5 = ((tn_str * *)t2202->p)[it2202];
void * t2206 = f_protocol(v5);
v6 = t2206;
uint8_t t2207 = f_null_core(v6);
if ((!t2207)) {
uint8_t t2208 = f_add_protocol(v4, v6);
}
}
tn_release(m2204);

tn_enum * t2209 = tn_alloc(sizeof(V0_0));
t2209->tag = 0;
((V0_0 *)t2209)->f0 = v4;
return t2209;
}
static void f_register_objc(void * v0) {
f_register_core(v0);
}
static inline uint8_t f_method(void * v0, tn_str * v1, tn_str * v2, void * v3) {
void * t2210 = f_sel_objc(v1);
void * t2211 = f_imp(v3);
uint8_t t2212 = f_add_method(v0, t2210, t2211, v2);
return t2212;
}
static inline void * f_block(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void * f_block1(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void * f_block2(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void * f_block3(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void * f_block1_bool(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void * f_block2_bool(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void * f_block1_id(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void * f_block2_id(void * v0) { return x_fdg_objc_block_p_p(v0); }
static inline void f_struct_f64x2(tn_arr * v0, void * v1, void * v2, uint64_t v3, uint64_t v4) { x_fdg_objc_ret_d2(v0->p, v1, v2, v3, v4); }
static inline void f_struct_f64x4(tn_arr * v0, void * v1, void * v2, uint64_t v3, uint64_t v4) { x_fdg_objc_ret_d4(v0->p, v1, v2, v3, v4); }
static inline void f_struct_u64x2(tn_arr * v0, void * v1, void * v2, uint64_t v3, uint64_t v4) { x_fdg_objc_ret_u2(v0->p, v1, v2, v3, v4); }
static inline void f_struct_u64x3(tn_arr * v0, void * v1, void * v2, uint64_t v3, uint64_t v4) { x_fdg_objc_ret_u3(v0->p, v1, v2, v3, v4); }
static inline void f_struct_u64x4(tn_arr * v0, void * v1, void * v2, uint64_t v3, uint64_t v4) { x_fdg_objc_ret_u4(v0->p, v1, v2, v3, v4); }
static inline void f_struct_u64x6(tn_arr * v0, void * v1, void * v2, uint64_t v3, uint64_t v4) { x_fdg_objc_ret_u6(v0->p, v1, v2, v3, v4); }
static inline double f_f64_at(tn_arr * v0, int64_t v1) { return x_fdg_objc_f64_at(v0->p, v1); }
static inline float f_f32_at(tn_arr * v0, int64_t v1, int64_t v2) { return x_fdg_objc_f32_at(v0->p, v1, v2); }
static inline void * f_out(void) { return x_fdg_objc_out(); }
static inline uint64_t f_word(void * v0, int64_t v1) { return x_fdg_objc_word(v0, v1); }
static inline double f_word_f64(void * v0, int64_t v1) { return x_fdg_objc_word_f64(v0, v1); }
static inline float f_word_f32(void * v0, int64_t v1, int64_t v2) { return x_fdg_objc_word_f32(v0, v1, v2); }
static inline void f_simple(void * v0, int32_t v1) {
((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)v0)(v0, v1, (0.0f), (0.0f), (0.0f), (0.0f), INT64_C(0), 0);
}
static inline int32_t f_modifiers(int64_t v0) {
int32_t t2213;
uint8_t t2214 = ((v0 & INT64_C(131072)) != INT64_C(0));
switch (t2214) {
case INT64_C(1):
{
t2213 = 1;
break;
}
default: {
t2213 = 0;
break;
}
}
int32_t t2215;
uint8_t t2216 = ((v0 & INT64_C(262144)) != INT64_C(0));
switch (t2216) {
case INT64_C(1):
{
t2215 = 2;
break;
}
default: {
t2215 = 0;
break;
}
}
int32_t t2217;
uint8_t t2218 = ((v0 & INT64_C(524288)) != INT64_C(0));
switch (t2218) {
case INT64_C(1):
{
t2217 = 4;
break;
}
default: {
t2217 = 0;
break;
}
}
int32_t t2219;
uint8_t t2220 = ((v0 & INT64_C(1048576)) != INT64_C(0));
switch (t2220) {
case INT64_C(1):
{
t2219 = 8;
break;
}
default: {
t2219 = 0;
break;
}
}
return (((t2213 | t2215) | t2217) | t2219);
}
static inline void * f_sel_core(tn_str * v0, int64_t v1) { return x_fdg_objc_sel((const char *)v0->d, v1); }
static inline void * f_sel_at(tn_str * v0, int64_t v1) { return x_fdg_objc_sel_lit((const char *)v0->d, v1); }
static void * f_objc_sel_literal(tn_str * v0) {
int32_t t2221 = v0->len;
void * t2222 = f_sel_at(v0, ((int64_t)((int64_t)t2221)));
return t2222;
}
static inline void * f_send_core(void * v0, void * v1) { return x_objc_msgSend_p_p_p(v0, v1); }
static inline void * f_send_p(void * v0, void * v1, void * v2) { return x_objc_msgSend_p_p_p_p(v0, v1, v2); }
static inline void * f_send_s(void * v0, void * v1, tn_str * v2) { char b2[64]; char *s2 = tn_cstr_at(v2, b2, 2); return x_objc_msgSend_p_p_s_p(v0, v1, s2); }
static inline tn_str * f_send_text(void * v0, void * v1) { return tn_from_cstr(x_objc_msgSend_p_p_s(v0, v1)); }
static inline uint8_t f_send_bool(void * v0, void * v1, void * v2) { return x_objc_msgSend_p_p_p_b(v0, v1, v2) != 0; }
static inline int32_t f_family(tn_str * v0, int64_t v1) { return x_fdg_objc_family((const char *)v0->d, v1); }
static inline uint8_t f_gives(void * v0, void * v1) { return x_fdg_objc_gives(v0, v1) != 0; }
static void * f_result(tn_str * v0, uint8_t v1, void * v2) {
if ((!v1)) {
void * t2223 = f_nil();
return t2223;
}
void * t2224;
int32_t t2225 = v0->len;
int32_t t2226 = f_family(v0, ((int64_t)((int64_t)t2225)));
uint8_t t2227 = (t2226 == 0);
switch (t2227) {
case INT64_C(1):
{
void * t2228 = f_take(v2);
t2224 = t2228;
break;
}
case INT64_C(0):
{
void * t2229 = f_own(v2);
t2224 = t2229;
break;
}
default: __builtin_unreachable();
}
return t2224;
}
static inline void * f_new_class(void * v0, tn_str * v1, int64_t v2) { char b1[64]; char *s1 = tn_cstr_at(v1, b1, 1); return x_objc_allocateClassPair(v0, s1, v2); }
static inline void f_register_core(void * v0) { x_objc_registerClassPair(v0); }
static inline uint8_t f_add_method(void * v0, void * v1, void * v2, tn_str * v3) { char b3[64]; char *s3 = tn_cstr_at(v3, b3, 3); return x_class_addMethod(v0, v1, v2, s3) != 0; }
static inline uint8_t f_add_protocol(void * v0, void * v1) { return x_class_addProtocol(v0, v1) != 0; }
static inline void * f_imp(void * v0) { return x_imp_implementationWithBlock(v0); }
static inline uint8_t f_null_core(void * v0) { return x_fdg_objc_is_null(v0) != 0; }
static inline int32_t f_open_lambda(void * v0, int32_t v1, int32_t v2, float v3, float v4, float v5) {
S_2_Haptics * t2230 = *(S_2_Haptics * *)((char *)v0 + 8);
int32_t t2231 = f__do(t2230, v1, v2, v3, v4, v5);
return t2231;
}
static void f_start_lambda_http(void * v0, void * v1, void * v2, void * v3, void * v4, void * v5, void * v6) {
tn_cb_hold(v0, v1);
tn_cb_hold(v0, v2);
tn_cb_hold(v0, v3);
tn_cb_hold(v0, v4);
tn_cb_hold(v0, v5);
tn_cb_began(v0);
f__redirect(v1, v2, v3, v4, v5, v6);
}
static void f_start_lambda_http_567(void * v0, void * v1, void * v2, void * v3, void * v4, void * v5) {
tn_cb_hold(v0, v1);
tn_cb_hold(v0, v2);
tn_cb_hold(v0, v3);
tn_cb_hold(v0, v4);
tn_cb_began(v0);
f__response(v1, v2, v3, v4, v5);
}
static void f_start_lambda_http_568(void * v0, void * v1, void * v2, void * v3, void * v4) {
tn_cb_hold(v0, v1);
tn_cb_hold(v0, v2);
tn_cb_hold(v0, v3);
tn_cb_hold(v0, v4);
tn_cb_began(v0);
f__data_http(v1, v2, v3, v4);
}
static void f_start_lambda_http_569(void * v0, void * v1, void * v2, void * v3, void * v4) {
tn_cb_hold(v0, v1);
tn_cb_hold(v0, v2);
tn_cb_hold(v0, v3);
tn_cb_hold(v0, v4);
tn_cb_began(v0);
f__ended(v1, v2, v3, v4);
}
static inline uint8_t f__hidden_class_lambda(void * v0, void * v1) {
tn_cb_hold(v0, v1);
tn_cb_began(v0);
return 0;
}
static inline uint8_t f_run_lambda_mac(void * v0, void * v1) {
tn_cb_hold(v0, v1);
tn_cb_began(v0);
uint8_t t2232 = f__yes_mac(v1);
return t2232;
}
static void * f_run_lambda_mac_572(void * v0, void * v1) {
tn_cb_hold(v0, v1);
tn_cb_frees(v0);
static const struct { int32_t len; char d[13]; } s2233 = { 12, { 67,65,77,101,116,97,108,76,97,121,101,114,0 } };
void * t2234 = f_cls(((tn_str *)&s2233));
static const struct { int32_t len; char d[6]; } s2235 = { 5, { 108,97,121,101,114,0 } };
void * t2236 = f_send_objc(t2234, ((tn_str *)&s2235));
return t2236;
}
static void f_run_lambda_mac_573(void * v0, void * v1) {
tn_cb_hold(v0, v1);
tn_cb_began(v0);
S_4_Mac * t2237 = *(S_4_Mac * *)((char *)v0 + 8);
f__cursors(t2237, v1);
}
static void f_run_lambda_mac_574(void * v0, void * v1) {
tn_objc_take(v1, 0);
S_4_Mac * t2238 = *(S_4_Mac * *)((char *)v0 + 8);
f__measure(t2238, v1);
}
static void f_run_lambda_mac_575(void * v0, void * v1, double v2, double v3) {
tn_objc_take(v1, 0);
S_4_Mac * t2239 = *(S_4_Mac * *)((char *)v0 + 8);
f__resize(t2239, v1, v2, v3);
}
static void f_run_lambda_mac_576(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_4_Mac * t2240 = *(S_4_Mac * *)((char *)v0 + 8);
f__mouse(t2240, v1, v2, 0, 0);
}
static void f_run_lambda_mac_577(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_4_Mac * t2241 = *(S_4_Mac * *)((char *)v0 + 8);
f__mouse(t2241, v1, v2, 1, 0);
}
static void f_run_lambda_mac_578(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_4_Mac * t2242 = *(S_4_Mac * *)((char *)v0 + 8);
f__mouse(t2242, v1, v2, 0, 1);
}
static void f_run_lambda_mac_579(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_4_Mac * t2243 = *(S_4_Mac * *)((char *)v0 + 8);
f__mouse(t2243, v1, v2, 1, 1);
}
static void f_run_lambda_mac_580(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_4_Mac * t2244 = *(S_4_Mac * *)((char *)v0 + 8);
f__mouse(t2244, v1, v2, 0, 2);
}
static void f_run_lambda_mac_581(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_4_Mac * t2245 = *(S_4_Mac * *)((char *)v0 + 8);
f__mouse(t2245, v1, v2, 1, 2);
}
static void f_run_lambda_mac_582(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_4_Mac * t2246 = *(S_4_Mac * *)((char *)v0 + 8);
f__mouse(t2246, v1, v2, 2, 0);
}
static void f_run_lambda_mac_583(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_4_Mac * t2247 = *(S_4_Mac * *)((char *)v0 + 8);
f__mouse(t2247, v1, v2, 2, 0);
}
static void f_run_lambda_mac_584(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_4_Mac * t2248 = *(S_4_Mac * *)((char *)v0 + 8);
f__mouse(t2248, v1, v2, 2, 1);
}
static void f_run_lambda_mac_585(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_4_Mac * t2249 = *(S_4_Mac * *)((char *)v0 + 8);
f__mouse(t2249, v1, v2, 2, 2);
}
static void f_run_lambda_mac_586(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_4_Mac * t2250 = *(S_4_Mac * *)((char *)v0 + 8);
f__wheel(t2250, v1, v2);
}
static void f_run_lambda_mac_587(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_4_Mac * t2251 = *(S_4_Mac * *)((char *)v0 + 8);
f__pinch(t2251, v1, v2);
}
static void f_run_lambda_mac_588(void * v0, void * v1, void * v2) {
tn_objc_take(v2, 0);
S_4_Mac * t2252 = *(S_4_Mac * *)((char *)v0 + 8);
f__key(t2252, v2, 4);
}
static void f_run_lambda_mac_589(void * v0, void * v1, void * v2) {
tn_objc_take(v2, 0);
S_4_Mac * t2253 = *(S_4_Mac * *)((char *)v0 + 8);
f__key(t2253, v2, 5);
}
static void f_run_lambda_mac_590(void * v0, void * v1, void * v2) {
tn_objc_take(v2, 0);
S_4_Mac * t2254 = *(S_4_Mac * *)((char *)v0 + 8);
f__modifier(t2254, v2);
}
static void f_run_lambda_mac_591(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
S_4_Mac * t2255 = *(S_4_Mac * *)((char *)v0 + 8);
f__start(t2255, v1);
}
static void f_run_lambda_mac_592(void * v0, void * v1) {
S_4_Mac * t2256 = *(S_4_Mac * *)((char *)v0 + 8);
f__turn_mac(t2256);
}
static inline uint8_t f_run_lambda_mac_593(void * v0, void * v1, void * v2) {
tn_cb_hold(v0, v1);
tn_cb_hold(v0, v2);
tn_cb_began(v0);
return 1;
}
static void f_run_lambda_mac_594(void * v0, void * v1, void * v2, void * v3) {
tn_objc_take(v3, 0);
S_4_Mac * t2257 = *(S_4_Mac * *)((char *)v0 + 8);
f__files(t2257, v3);
}
static inline uint8_t f_run_lambda_mac_595(void * v0, void * v1, void * v2) {
S_4_Mac * t2258 = *(S_4_Mac * *)((char *)v0 + 8);
uint8_t t2259 = f__asked(t2258);
return t2259;
}
static void f_run_lambda_mac_596(void * v0, void * v1, void * v2) {
S_4_Mac * t2260 = *(S_4_Mac * *)((char *)v0 + 8);
f__closing(t2260);
}
static void f_run_lambda_mac_597(void * v0, void * v1, void * v2) {
S_4_Mac * t2261 = *(S_4_Mac * *)((char *)v0 + 8);
f__filled(t2261, 1);
}
static void f_run_lambda_mac_598(void * v0, void * v1, void * v2) {
S_4_Mac * t2262 = *(S_4_Mac * *)((char *)v0 + 8);
f__filled(t2262, 0);
}
static void f_run_lambda_mac_599(void * v0, void * v1, void * v2) {
S_4_Mac * t2263 = *(S_4_Mac * *)((char *)v0 + 8);
S_4_Host * t2264 = t2263->f0;
void * t2265 = t2264->f4;
f_simple(t2265, 12);
}
static void f_run_lambda_mac_600(void * v0, void * v1, void * v2) {
S_4_Mac * t2266 = *(S_4_Mac * *)((char *)v0 + 8);
f__leave(t2266);
}
static void f_run_lambda_mac_601(void * v0, void * v1, void * v2) {
S_4_Mac * t2267 = *(S_4_Mac * *)((char *)v0 + 8);
f__finish(t2267);
}
static void f__activity_lambda(void * v0, void * v1) {
tn_cb_hold(v0, v1);
tn_cb_began(v0);
f__nothing(v1);
}
static void * f_run_lambda_phone(void * v0, void * v1) {
tn_cb_hold(v0, v1);
tn_cb_frees(v0);
void * t2268 = f__layer_class(v1);
return t2268;
}
static inline int64_t f_run_lambda_phone_604(void * v0, void * v1) {
tn_cb_hold(v0, v1);
tn_cb_began(v0);
int64_t t2269 = f__no(v1);
return t2269;
}
static inline int64_t f_run_lambda_phone_605(void * v0, void * v1) {
tn_cb_hold(v0, v1);
tn_cb_began(v0);
int64_t t2270 = f__zero(v1);
return t2270;
}
static inline int64_t f_run_lambda_phone_606(void * v0, void * v1) {
tn_cb_hold(v0, v1);
tn_cb_began(v0);
int64_t t2271 = f__done(v1);
return t2271;
}
static inline uint8_t f_run_lambda_phone_607(void * v0, void * v1) {
S_5_Phone * t2272 = *(S_5_Phone * *)((char *)v0 + 8);
S_5_Host * t2273 = t2272->f0;
void * t2274 = t2273->f5;
uint8_t t2275 = ((uint8_t (*)(void *))*(void **)t2274)(t2274);
return t2275;
}
static inline uint8_t f_run_lambda_phone_608(void * v0, void * v1) {
tn_cb_hold(v0, v1);
tn_cb_began(v0);
uint8_t t2276 = f__yes_phone(v1);
return t2276;
}
static void f_run_lambda_phone_609(void * v0, void * v1, void * v2) {
tn_objc_take(v2, 0);
S_5_Phone * t2277 = *(S_5_Phone * *)((char *)v0 + 8);
S_5_Host * t2278 = t2277->f0;
void * t2279 = t2278->f3;
tn_str * t2280 = f_text(v2);
((void (*)(void *, tn_str *))*(void **)t2279)(t2279, t2280);
}
static inline void f_run_lambda_phone_610(void * v0, void * v1) {
S_5_Phone * t2281 = *(S_5_Phone * *)((char *)v0 + 8);
S_5_Host * t2282 = t2281->f0;
void * t2283 = t2282->f4;
((void (*)(void *))*(void **)t2283)(t2283);
}
static inline uint8_t f_run_lambda_phone_611(void * v0, void * v1) {
tn_objc_take(v1, 0);
S_5_Phone * t2284 = *(S_5_Phone * *)((char *)v0 + 8);
uint8_t t2285 = f__resign(t2284, v1);
return t2285;
}
static void f_run_lambda_phone_612(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_5_Phone * t2286 = *(S_5_Phone * *)((char *)v0 + 8);
f__keyboard(t2286, v1, v2);
}
static inline void f_run_lambda_phone_613(void * v0, void * v1, void * v2) {
S_5_Phone * t2287 = *(S_5_Phone * *)((char *)v0 + 8);
S_5_Host * t2288 = t2287->f0;
void * t2289 = t2288->f7;
((void (*)(void *, double))*(void **)t2289)(t2289, (0.0));
}
static void f_run_lambda_phone_614(void * v0, void * v1) {
tn_objc_take(v1, 0);
S_5_Phone * t2290 = *(S_5_Phone * *)((char *)v0 + 8);
f__lay(t2290, v1);
}
static void f_run_lambda_phone_615(void * v0, void * v1) {
tn_objc_take(v1, 0);
S_5_Phone * t2291 = *(S_5_Phone * *)((char *)v0 + 8);
f__new_edges(t2291, v1);
}
static void f_run_lambda_phone_616(void * v0, void * v1, void * v2, void * v3) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
tn_objc_take(v3, 0);
S_5_Phone * t2292 = *(S_5_Phone * *)((char *)v0 + 8);
f__touches(t2292, v1, v2, v3, 7);
}
static void f_run_lambda_phone_617(void * v0, void * v1, void * v2, void * v3) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
tn_objc_take(v3, 0);
S_5_Phone * t2293 = *(S_5_Phone * *)((char *)v0 + 8);
f__touches(t2293, v1, v2, v3, 8);
}
static void f_run_lambda_phone_618(void * v0, void * v1, void * v2, void * v3) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
tn_objc_take(v3, 0);
S_5_Phone * t2294 = *(S_5_Phone * *)((char *)v0 + 8);
f__touches(t2294, v1, v2, v3, 9);
}
static void f_run_lambda_phone_619(void * v0, void * v1, void * v2, void * v3) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
tn_objc_take(v3, 0);
S_5_Phone * t2295 = *(S_5_Phone * *)((char *)v0 + 8);
f__touches(t2295, v1, v2, v3, 10);
}
static void f_run_lambda_phone_620(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_5_Phone * t2296 = *(S_5_Phone * *)((char *)v0 + 8);
f__hover(t2296, v1, v2);
}
static void f_run_lambda_phone_621(void * v0, void * v1, void * v2) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
S_5_Phone * t2297 = *(S_5_Phone * *)((char *)v0 + 8);
f__scroll(t2297, v1, v2);
}
static void f_run_lambda_phone_622(void * v0, void * v1) {
tn_objc_take(v1, 0);
static const struct { int32_t len; char d[9]; } s2298 = { 8, { 115,101,116,86,105,101,119,58,0 } };
S_5_Phone * t2299 = *(S_5_Phone * *)((char *)v0 + 8);
void * t2300 = f__new_view_phone(t2299);
void * t2301 = f_send1(v1, ((tn_str *)&s2298), t2300);
}
static inline uint8_t f_run_lambda_phone_623(void * v0, void * v1) {
tn_cb_hold(v0, v1);
tn_cb_began(v0);
uint8_t t2302 = f__yes_phone(v1);
return t2302;
}
static void f_run_lambda_phone_624(void * v0, void * v1, uint8_t v2) {
tn_objc_take(v1, 0);
S_5_Phone * t2303 = *(S_5_Phone * *)((char *)v0 + 8);
f__seen(t2303, v1, v2);
}
static void f_run_lambda_phone_625(void * v0, void * v1, void * v2, void * v3) {
tn_objc_take(v2, 0);
S_5_Phone * t2304 = *(S_5_Phone * *)((char *)v0 + 8);
f__presses(t2304, v2, 1);
}
static void f_run_lambda_phone_626(void * v0, void * v1, void * v2, void * v3) {
tn_objc_take(v2, 0);
S_5_Phone * t2305 = *(S_5_Phone * *)((char *)v0 + 8);
f__presses(t2305, v2, 0);
}
static void f_run_lambda_phone_627(void * v0, void * v1, void * v2, void * v3) {
tn_objc_take(v2, 0);
S_5_Phone * t2306 = *(S_5_Phone * *)((char *)v0 + 8);
f__presses(t2306, v2, 0);
}
static void f_run_lambda_phone_628(void * v0, void * v1) {
tn_objc_take(v1, 0);
S_5_Phone * t2307 = *(S_5_Phone * *)((char *)v0 + 8);
f__loaded(t2307, v1);
}
static void f_run_lambda_phone_629(void * v0, void * v1) {
S_5_Phone * t2308 = *(S_5_Phone * *)((char *)v0 + 8);
f__turn_phone(t2308);
}
static void f_run_lambda_phone_630(void * v0, void * v1, void * v2, void * v3, void * v4) {
tn_objc_take(v1, 0);
tn_objc_take(v2, 0);
tn_objc_take(v4, 0);
S_5_Phone * t2309 = *(S_5_Phone * *)((char *)v0 + 8);
f__connect(t2309, v1, v2, v4);
}
static void f_run_lambda_phone_631(void * v0, void * v1, void * v2) {
tn_objc_take(v2, 0);
f__links(v2);
}
static void f_run_lambda_phone_632(void * v0, void * v1, void * v2) {
S_5_Phone * t2310 = *(S_5_Phone * *)((char *)v0 + 8);
f__away(t2310);
}
static void f_run_lambda_phone_633(void * v0, void * v1, void * v2) {
S_5_Phone * t2311 = *(S_5_Phone * *)((char *)v0 + 8);
f__again(t2311);
}
static void f_run_lambda_phone_634(void * v0, void * v1, void * v2, void * v3) {
tn_cb_hold(v0, v1);
tn_cb_hold(v0, v2);
tn_cb_hold(v0, v3);
tn_cb_began(v0);
f__open_links(v3);
}
static void f_run_lambda_phone_635(void * v0, void * v1, void * v2, void * v3) {
tn_objc_take(v3, 0);
f__activity(v3);
}
static inline uint8_t f_run_lambda_phone_636(void * v0, void * v1, void * v2, void * v3) {
tn_cb_hold(v0, v1);
tn_cb_hold(v0, v2);
tn_cb_hold(v0, v3);
tn_cb_began(v0);
uint8_t t2312 = f__launched(v1, v2, v3);
return t2312;
}
static inline void * f_run_lambda_phone_637(void * v0, void * v1) {
tn_cb_hold(v0, v1);
tn_cb_frees(v0);
S_5_Phone * t2313 = *(S_5_Phone * *)((char *)v0 + 8);
void * t2314 = t2313->f7;
return t2314;
}
static void f_run_lambda_phone_638(void * v0, void * v1, void * v2) {
tn_objc_take(v2, 0);
S_5_Phone * t2315 = *(S_5_Phone * *)((char *)v0 + 8);
f__keep(t2315, v2);
}
static inline void f_run_lambda_phone_639(void * v0, void * v1, void * v2) {
S_5_Phone * t2316 = *(S_5_Phone * *)((char *)v0 + 8);
S_5_Host * t2317 = t2316->f0;
void * t2318 = t2317->f11;
((void (*)(void *))*(void **)t2318)(t2318);
}
static void f_start_lambda_plugins(void * v0, void * v1, void * v2) {
tn_cb_hold(v0, v1);
tn_cb_hold(v0, v2);
tn_cb_began(v0);
f__ok(v1, v2);
}
static void f_start_lambda_plugins_641(void * v0, void * v1, void * v2) {
tn_cb_hold(v0, v1);
tn_cb_hold(v0, v2);
tn_cb_began(v0);
f__fail(v1, v2);
}
static void f_start_lambda_plugins_642(void * v0, void * v1, void * v2) {
tn_cb_hold(v0, v1);
tn_cb_hold(v0, v2);
tn_cb_began(v0);
f__run(v1, v2);
}
static void f_ask_lambda(void * v0, uint8_t v1) {
f__answered(v1);
}
const char nemi_apple_fdg_files[] = {48,32,34,110,101,109,105,95,97,112,112,108,101,95,102,100,103,46,102,100,103,34,10,49,51,52,32,34,97,112,112,108,101,47,97,114,46,102,100,103,34,10,51,52,56,32,34,97,112,112,108,101,47,104,97,112,116,105,99,115,46,102,100,103,34,10,53,50,55,32,34,97,112,112,108,101,47,104,116,116,112,46,102,100,103,34,10,54,50,50,32,34,97,112,112,108,101,47,109,97,99,46,102,100,103,34,10,49,48,51,49,32,34,97,112,112,108,101,47,112,104,111,110,101,46,102,100,103,34,10,49,51,54,52,32,34,97,112,112,108,101,47,112,108,117,103,105,110,115,46,102,100,103,34,10,49,52,55,57,32,34,97,112,112,108,101,47,115,109,97,108,108,46,102,100,103,34,10,49,54,48,57,32,34,97,112,112,108,101,47,97,112,105,46,102,100,103,34,10,49,57,51,53,32,34,60,115,116,100,62,47,111,98,106,99,46,102,100,103,34,10,50,48,56,54,32,34,97,112,112,108,101,47,101,118,101,110,116,115,46,102,100,103,34,10,50,49,49,55,32,34,60,115,116,100,62,47,111,98,106,99,47,105,110,116,101,114,110,97,108,47,99,111,114,101,46,102,100,103,34,10,0};

// ---- exported functions (src/export.rs) ----
/* nemi_apple_fdg.h: the C interface of the Fledge library nemi_apple_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_apple_fdg_keep() keeps it until nemi_apple_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_APPLE_FDG_H
#define FLEDGE_NEMI_APPLE_FDG_H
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
#ifndef FL_TYPE_fl_fn_void__void
#define FL_TYPE_fl_fn_void__void
typedef struct { void (*fn)(void *ctx); void *ctx; } fl_fn_void__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__f64
#define FL_TYPE_fl_fn_int__f64
typedef struct { double (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__f64) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_ptr__void
#define FL_TYPE_fl_fn_ptr_ptr__void
typedef struct { void (*fn)(void *ctx, void *, void *); void *ctx; } fl_fn_ptr_ptr__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_ptr__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f64_f64_f64__void
#define FL_TYPE_fl_fn_f64_f64_f64__void
typedef struct { void (*fn)(void *ctx, double, double, double); void *ctx; } fl_fn_f64_f64_f64__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f64_f64_f64__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_f32_f32_f32_f32_long_int__void
#define FL_TYPE_fl_fn_int_f32_f32_f32_f32_long_int__void
typedef struct { void (*fn)(void *ctx, int32_t, float, float, float, float, int64_t, int32_t); void *ctx; } fl_fn_int_f32_f32_f32_f32_long_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_f32_f32_f32_f32_long_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f64_f64_f64_f64__void
#define FL_TYPE_fl_fn_f64_f64_f64_f64__void
typedef struct { void (*fn)(void *ctx, double, double, double, double); void *ctx; } fl_fn_f64_f64_f64_f64__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f64_f64_f64_f64__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_bool__void
#define FL_TYPE_fl_fn_bool__void
typedef struct { void (*fn)(void *ctx, bool); void *ctx; } fl_fn_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_bool__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__bool
#define FL_TYPE_fl_fn_void__bool
typedef struct { bool (*fn)(void *ctx); void *ctx; } fl_fn_void__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_f64__void
#define FL_TYPE_fl_fn_f64__void
typedef struct { void (*fn)(void *ctx, double); void *ctx; } fl_fn_f64__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f64__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int_f32_f32_f32__int
#define FL_TYPE_fl_fn_int_int_f32_f32_f32__int
typedef struct { int32_t (*fn)(void *ctx, int32_t, int32_t, float, float, float); void *ctx; } fl_fn_int_int_f32_f32_f32__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_f32_f32_f32__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str_str_str__void
#define FL_TYPE_fl_fn_str_str_str__void
typedef struct { void (*fn)(void *ctx, fl_str, fl_str, fl_str); void *ctx; } fl_fn_str_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int__void
#define FL_TYPE_fl_fn_int_int__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f32_f32__void
#define FL_TYPE_fl_fn_f32_f32__void
typedef struct { void (*fn)(void *ctx, float, float); void *ctx; } fl_fn_f32_f32__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_f32__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_int_int__void
#define FL_TYPE_fl_fn_long_int_int__void
typedef struct { void (*fn)(void *ctx, int64_t, int32_t, int32_t); void *ctx; } fl_fn_long_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_bool__void
#define FL_TYPE_fl_fn_long_bool__void
typedef struct { void (*fn)(void *ctx, int64_t, bool); void *ctx; } fl_fn_long_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_bool__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_ptr_int_int_int_int__void
#define FL_TYPE_fl_fn_ptr_ptr_int_int_int_int__void
typedef struct { void (*fn)(void *ctx, void *, void *, int32_t, int32_t, int32_t, int32_t); void *ctx; } fl_fn_ptr_ptr_int_int_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_ptr_int_int_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_int_int_int__void
#define FL_TYPE_fl_fn_ptr_int_int_int__void
typedef struct { void (*fn)(void *ctx, void *, int32_t, int32_t, int32_t); void *ctx; } fl_fn_ptr_int_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int_int_int__void) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_apple_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_APPLE_FDG_ABI_VERSION 1u
uint32_t nemi_apple_fdg_abi_version(void); /* compare before calling the library */
void nemi_apple_fdg_init(void);
void nemi_apple_fdg_keep(void); /* what calls on this thread made so far stays until nemi_apple_fdg_thread_end */
void nemi_apple_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_apple_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_apple_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_apple_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_apple_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_apple_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_apple_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

void nemi_apple_fdg_mac_run(int32_t presence, fl_fn_void__void configure, fl_fn_int__f64 wish, fl_fn_ptr_ptr__void opened, fl_fn_f64_f64_f64__void sized, fl_fn_int_f32_f32_f32_f32_long_int__void happened, fl_fn_str__void file, fl_fn_f64_f64_f64_f64__void edges, fl_fn_bool__void filled, fl_fn_void__bool ended, fl_fn_void__void turn, fl_fn_void__void stop, fl_fn_void__void left, fl_fn_void__void closed);
void nemi_apple_fdg_mac_title(void *window, fl_str text);
void nemi_apple_fdg_mac_fill(void *window, bool on);
bool nemi_apple_fdg_mac_cursor(void *window, fl_arr_u8 pixels, int32_t width, int32_t height, int32_t x, int32_t y);
bool nemi_apple_fdg_mac_lock(bool on);
int32_t nemi_apple_fdg_phone_run(int32_t argc, void *argv, double factor, fl_fn_f64_f64_f64__void laid, fl_fn_f64_f64_f64_f64__void edges, fl_fn_int_f32_f32_f32_f32_long_int__void happened, fl_fn_str__void typed, fl_fn_void__void erased, fl_fn_void__bool typing, fl_fn_void__void hidden, fl_fn_f64__void keyboard, fl_fn_ptr_ptr__void made, fl_fn_void__void turn, fl_fn_void__void back, fl_fn_void__void closed);
void nemi_apple_fdg_phone_keyboard(void *view, bool show);
/* the result lives until the call after next on this thread: copy it, or call nemi_apple_fdg_keep() to keep it until nemi_apple_fdg_thread_end() */
fl_str nemi_apple_fdg_clipboard(void);
void nemi_apple_fdg_copy_text(fl_str text);
bool nemi_apple_fdg_copy_png(void *bytes, int64_t size);
bool nemi_apple_fdg_open_link(fl_str address);
/* the result lives until the call after next on this thread: copy it, or call nemi_apple_fdg_keep() to keep it until nemi_apple_fdg_thread_end() */
fl_str nemi_apple_fdg_content(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_apple_fdg_keep() to keep it until nemi_apple_fdg_thread_end() */
fl_str nemi_apple_fdg_folder(int64_t kind);
int32_t nemi_apple_fdg_allowed(bool sound);
void nemi_apple_fdg_ask(bool sound);
void *nemi_apple_fdg_new_speaker(void);
bool nemi_apple_fdg_say(void *speaker, fl_str text, fl_str language, bool interrupt);
void nemi_apple_fdg_hush(void *speaker);
bool nemi_apple_fdg_reads_screen(void);
void nemi_apple_fdg_read_pads(fl_arr_int buttons, fl_arr_f32 axes);
/* the result lives until the call after next on this thread: copy it, or call nemi_apple_fdg_keep() to keep it until nemi_apple_fdg_thread_end() */
fl_str nemi_apple_fdg_vendor(int32_t slot);
/* the result lives until the call after next on this thread: copy it, or call nemi_apple_fdg_keep() to keep it until nemi_apple_fdg_thread_end() */
fl_fn_int_int_f32_f32_f32__int nemi_apple_fdg_haptics(void);
void *nemi_apple_fdg_http_start(void *host);
void *nemi_apple_fdg_http_common(void *listener);
void *nemi_apple_fdg_http_send(void *listener, void *common, int64_t call, fl_str address, fl_str method, fl_arr_str headers, void *body, int64_t size, double seconds, bool alone);
void nemi_apple_fdg_http_cancel(void *task);
void nemi_apple_fdg_http_release(void *task);
void *nemi_apple_fdg_plugin_start(void *host);
bool nemi_apple_fdg_plugin_available(fl_str name);
void nemi_apple_fdg_plugin_call(void *calls, fl_str name, fl_str method, void *args, int64_t size, int64_t number);
void nemi_apple_fdg_plugin_event(void *plugin, void *event, void *data, fl_fn_str_str_str__void tell);
void *nemi_apple_fdg_plugin_presenter(void);
bool nemi_apple_fdg_ar_supported(void);
void *nemi_apple_fdg_ar_start(bool horizontal, bool vertical, bool light, bool depth);
void nemi_apple_fdg_ar_stop(void *session);
double nemi_apple_fdg_ar_poll(void *session, fl_arr_long next, double last, int32_t width, int32_t height, fl_arr_f32 row, fl_fn_int_int__void head, fl_fn_f32_f32__void light, fl_fn_long_int_int__void plane, fl_fn_long_bool__void anchor);
int64_t nemi_apple_fdg_ar_add(void *session, fl_arr_long next, fl_arr_f32 place);
void nemi_apple_fdg_ar_remove(void *session, int64_t number);
void nemi_apple_fdg_ar_picture(void *session, int32_t width, int32_t height, fl_arr_f32 six, fl_fn_ptr_ptr_int_int_int_int__void take);
void nemi_apple_fdg_ar_depth(void *session, int32_t width, int32_t height, fl_arr_f32 six, fl_fn_ptr_int_int_int__void far, fl_fn_ptr_int_int_int__void sure);

#ifdef __cplusplus
}
#endif
#endif
static void fl_tramp0(void *self) {
	((void (*)(void *))((void **)self)[1])(((void **)self)[2]);
}
static void fl_shim0(void *ctx) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *))*(void **)ctx)(ctx);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static double fl_tramp1(void *self, int32_t b0) {
	double r = ((double (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (double)(r);
}
static double fl_shim1(void *ctx, int32_t a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double x = ((double (*)(void *, int32_t))*(void **)ctx)(ctx, (int32_t)(a0));
		tn_lib_ok();
		double r = (double)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	double r;
	memset(&r, 0, sizeof r);
	return r;
}
static void fl_tramp2(void *self, void * b0, void * b1) {
	((void (*)(void *, void *, void *))((void **)self)[1])(((void **)self)[2], (void *)(b0), (void *)(b1));
}
static void fl_shim2(void *ctx, void * a0, void * a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, void *, void *))*(void **)ctx)(ctx, (void *)(a0), (void *)(a1));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp3(void *self, double b0, double b1, double b2) {
	((void (*)(void *, double, double, double))((void **)self)[1])(((void **)self)[2], (double)(b0), (double)(b1), (double)(b2));
}
static void fl_shim3(void *ctx, double a0, double a1, double a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, double, double, double))*(void **)ctx)(ctx, (double)(a0), (double)(a1), (double)(a2));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp4(void *self, int32_t b0, float b1, float b2, float b3, float b4, int64_t b5, int32_t b6) {
	((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (float)(b1), (float)(b2), (float)(b3), (float)(b4), (int64_t)(b5), (int32_t)(b6));
}
static void fl_shim4(void *ctx, int32_t a0, float a1, float a2, float a3, float a4, int64_t a5, int32_t a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, int32_t, float, float, float, float, int64_t, int32_t))*(void **)ctx)(ctx, (int32_t)(a0), (float)(a1), (float)(a2), (float)(a3), (float)(a4), (int64_t)(a5), (int32_t)(a6));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp5(void *self, tn_str * b0) {
	((void (*)(void *, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len });
}
static void fl_shim5(void *ctx, fl_str a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, tn_str *))*(void **)ctx)(ctx, tn_lib_str((a0).ptr, (a0).len));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp6(void *self, double b0, double b1, double b2, double b3) {
	((void (*)(void *, double, double, double, double))((void **)self)[1])(((void **)self)[2], (double)(b0), (double)(b1), (double)(b2), (double)(b3));
}
static void fl_shim6(void *ctx, double a0, double a1, double a2, double a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, double, double, double, double))*(void **)ctx)(ctx, (double)(a0), (double)(a1), (double)(a2), (double)(a3));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp7(void *self, uint8_t b0) {
	((void (*)(void *, bool))((void **)self)[1])(((void **)self)[2], ((b0) != 0));
}
static void fl_shim7(void *ctx, bool a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, uint8_t))*(void **)ctx)(ctx, (uint8_t)((a0) != 0));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static uint8_t fl_tramp8(void *self) {
	bool r = ((bool (*)(void *))((void **)self)[1])(((void **)self)[2]);
	return (uint8_t)((r) != 0);
}
static bool fl_shim8(void *ctx) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t x = ((uint8_t (*)(void *))*(void **)ctx)(ctx);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
static void fl_tramp9(void *self, double b0) {
	((void (*)(void *, double))((void **)self)[1])(((void **)self)[2], (double)(b0));
}
static void fl_shim9(void *ctx, double a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, double))*(void **)ctx)(ctx, (double)(a0));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static int32_t fl_tramp10(void *self, int32_t b0, int32_t b1, float b2, float b3, float b4) {
	int32_t r = ((int32_t (*)(void *, int32_t, int32_t, float, float, float))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (int32_t)(b1), (float)(b2), (float)(b3), (float)(b4));
	return (int32_t)(r);
}
static int32_t fl_shim10(void *ctx, int32_t a0, int32_t a1, float a2, float a3, float a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t x = ((int32_t (*)(void *, int32_t, int32_t, float, float, float))*(void **)ctx)(ctx, (int32_t)(a0), (int32_t)(a1), (float)(a2), (float)(a3), (float)(a4));
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
static void fl_tramp11(void *self, tn_str * b0, tn_str * b1, tn_str * b2) {
	((void (*)(void *, fl_str, fl_str, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len }, (fl_str){ tn_lib_cstr(b1), (b1)->len }, (fl_str){ tn_lib_cstr(b2), (b2)->len });
}
static void fl_shim11(void *ctx, fl_str a0, fl_str a1, fl_str a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, tn_str *, tn_str *, tn_str *))*(void **)ctx)(ctx, tn_lib_str((a0).ptr, (a0).len), tn_lib_str((a1).ptr, (a1).len), tn_lib_str((a2).ptr, (a2).len));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp12(void *self, int32_t b0, int32_t b1) {
	((void (*)(void *, int32_t, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (int32_t)(b1));
}
static void fl_shim12(void *ctx, int32_t a0, int32_t a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, int32_t, int32_t))*(void **)ctx)(ctx, (int32_t)(a0), (int32_t)(a1));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp13(void *self, float b0, float b1) {
	((void (*)(void *, float, float))((void **)self)[1])(((void **)self)[2], (float)(b0), (float)(b1));
}
static void fl_shim13(void *ctx, float a0, float a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, float, float))*(void **)ctx)(ctx, (float)(a0), (float)(a1));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp14(void *self, int64_t b0, int32_t b1, int32_t b2) {
	((void (*)(void *, int64_t, int32_t, int32_t))((void **)self)[1])(((void **)self)[2], (int64_t)(b0), (int32_t)(b1), (int32_t)(b2));
}
static void fl_shim14(void *ctx, int64_t a0, int32_t a1, int32_t a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, int64_t, int32_t, int32_t))*(void **)ctx)(ctx, (int64_t)(a0), (int32_t)(a1), (int32_t)(a2));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp15(void *self, int64_t b0, uint8_t b1) {
	((void (*)(void *, int64_t, bool))((void **)self)[1])(((void **)self)[2], (int64_t)(b0), ((b1) != 0));
}
static void fl_shim15(void *ctx, int64_t a0, bool a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, int64_t, uint8_t))*(void **)ctx)(ctx, (int64_t)(a0), (uint8_t)((a1) != 0));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp16(void *self, void * b0, void * b1, int32_t b2, int32_t b3, int32_t b4, int32_t b5) {
	((void (*)(void *, void *, void *, int32_t, int32_t, int32_t, int32_t))((void **)self)[1])(((void **)self)[2], (void *)(b0), (void *)(b1), (int32_t)(b2), (int32_t)(b3), (int32_t)(b4), (int32_t)(b5));
}
static void fl_shim16(void *ctx, void * a0, void * a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, void *, void *, int32_t, int32_t, int32_t, int32_t))*(void **)ctx)(ctx, (void *)(a0), (void *)(a1), (int32_t)(a2), (int32_t)(a3), (int32_t)(a4), (int32_t)(a5));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp17(void *self, void * b0, int32_t b1, int32_t b2, int32_t b3) {
	((void (*)(void *, void *, int32_t, int32_t, int32_t))((void **)self)[1])(((void **)self)[2], (void *)(b0), (int32_t)(b1), (int32_t)(b2), (int32_t)(b3));
}
static void fl_shim17(void *ctx, void * a0, int32_t a1, int32_t a2, int32_t a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, void *, int32_t, int32_t, int32_t))*(void **)ctx)(ctx, (void *)(a0), (int32_t)(a1), (int32_t)(a2), (int32_t)(a3));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_apple_fdg_mac_run(int32_t fl_a0, fl_fn_void__void fl_a1, fl_fn_int__f64 fl_a2, fl_fn_ptr_ptr__void fl_a3, fl_fn_f64_f64_f64__void fl_a4, fl_fn_int_f32_f32_f32_f32_long_int__void fl_a5, fl_fn_str__void fl_a6, fl_fn_f64_f64_f64_f64__void fl_a7, fl_fn_bool__void fl_a8, fl_fn_void__bool fl_a9, fl_fn_void__void fl_a10, fl_fn_void__void fl_a11, fl_fn_void__void fl_a12, fl_fn_void__void fl_a13) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		void * q1 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a1).fn, (fl_a1).ctx);
		void * q2 = tn_lib_closure((void *)fl_tramp1, (void *)(fl_a2).fn, (fl_a2).ctx);
		void * q3 = tn_lib_closure((void *)fl_tramp2, (void *)(fl_a3).fn, (fl_a3).ctx);
		void * q4 = tn_lib_closure((void *)fl_tramp3, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp4, (void *)(fl_a5).fn, (fl_a5).ctx);
		void * q6 = tn_lib_closure((void *)fl_tramp5, (void *)(fl_a6).fn, (fl_a6).ctx);
		void * q7 = tn_lib_closure((void *)fl_tramp6, (void *)(fl_a7).fn, (fl_a7).ctx);
		void * q8 = tn_lib_closure((void *)fl_tramp7, (void *)(fl_a8).fn, (fl_a8).ctx);
		void * q9 = tn_lib_closure((void *)fl_tramp8, (void *)(fl_a9).fn, (fl_a9).ctx);
		void * q10 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a10).fn, (fl_a10).ctx);
		void * q11 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a11).fn, (fl_a11).ctx);
		void * q12 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a12).fn, (fl_a12).ctx);
		void * q13 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a13).fn, (fl_a13).ctx);
		f_mac_run(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_apple_fdg_mac_title(void *fl_a0, fl_str fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		f_mac_title(q0, q1);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_apple_fdg_mac_fill(void *fl_a0, bool fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		f_mac_fill(q0, q1);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_apple_fdg_mac_cursor(void *fl_a0, fl_arr_u8 fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		uint8_t x = f_mac_cursor(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_apple_fdg_mac_lock(bool fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q0 = (uint8_t)((fl_a0) != 0);
		uint8_t x = f_mac_lock(q0);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_apple_fdg_phone_run(int32_t fl_a0, void *fl_a1, double fl_a2, fl_fn_f64_f64_f64__void fl_a3, fl_fn_f64_f64_f64_f64__void fl_a4, fl_fn_int_f32_f32_f32_f32_long_int__void fl_a5, fl_fn_str__void fl_a6, fl_fn_void__void fl_a7, fl_fn_void__bool fl_a8, fl_fn_void__void fl_a9, fl_fn_f64__void fl_a10, fl_fn_ptr_ptr__void fl_a11, fl_fn_void__void fl_a12, fl_fn_void__void fl_a13, fl_fn_void__void fl_a14) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		void * q1 = (void *)(fl_a1);
		double q2 = (double)(fl_a2);
		void * q3 = tn_lib_closure((void *)fl_tramp3, (void *)(fl_a3).fn, (fl_a3).ctx);
		void * q4 = tn_lib_closure((void *)fl_tramp6, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp4, (void *)(fl_a5).fn, (fl_a5).ctx);
		void * q6 = tn_lib_closure((void *)fl_tramp5, (void *)(fl_a6).fn, (fl_a6).ctx);
		void * q7 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a7).fn, (fl_a7).ctx);
		void * q8 = tn_lib_closure((void *)fl_tramp8, (void *)(fl_a8).fn, (fl_a8).ctx);
		void * q9 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a9).fn, (fl_a9).ctx);
		void * q10 = tn_lib_closure((void *)fl_tramp9, (void *)(fl_a10).fn, (fl_a10).ctx);
		void * q11 = tn_lib_closure((void *)fl_tramp2, (void *)(fl_a11).fn, (fl_a11).ctx);
		void * q12 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a12).fn, (fl_a12).ctx);
		void * q13 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a13).fn, (fl_a13).ctx);
		void * q14 = tn_lib_closure((void *)fl_tramp0, (void *)(fl_a14).fn, (fl_a14).ctx);
		int32_t x = f_phone_run(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_apple_fdg_phone_keyboard(void *fl_a0, bool fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		f_phone_keyboard(q0, q1);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_str nemi_apple_fdg_clipboard(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * x = f_clipboard_nemi_apple_fdg();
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
__attribute__((visibility("default"))) void nemi_apple_fdg_copy_text(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		f_copy_text_nemi_apple_fdg(q0);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_apple_fdg_copy_png(void *fl_a0, int64_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		uint8_t x = f_copy_png_nemi_apple_fdg(q0, q1);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_apple_fdg_open_link(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t x = f_open_link_nemi_apple_fdg(q0);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_apple_fdg_content(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * x = f_content_nemi_apple_fdg();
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
__attribute__((visibility("default"))) fl_str nemi_apple_fdg_folder(int64_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		tn_str * x = f_folder_nemi_apple_fdg(q0);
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
__attribute__((visibility("default"))) int32_t nemi_apple_fdg_allowed(bool fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q0 = (uint8_t)((fl_a0) != 0);
		int32_t x = f_allowed_nemi_apple_fdg(q0);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_apple_fdg_ask(bool fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q0 = (uint8_t)((fl_a0) != 0);
		f_ask_nemi_apple_fdg(q0);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void *nemi_apple_fdg_new_speaker(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * x = f_new_speaker_nemi_apple_fdg();
		tn_lib_ok();
		void *r = (void *)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	void *r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_apple_fdg_say(void *fl_a0, fl_str fl_a1, fl_str fl_a2, bool fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		uint8_t x = f_say_nemi_apple_fdg(q0, q1, q2, q3);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_apple_fdg_hush(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		f_hush_nemi_apple_fdg(q0);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_apple_fdg_reads_screen(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t x = f_reads_screen_nemi_apple_fdg();
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_apple_fdg_read_pads(fl_arr_int fl_a0, fl_arr_f32 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		f_read_pads_nemi_apple_fdg(q0, q1);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_str nemi_apple_fdg_vendor(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_vendor_nemi_apple_fdg(q0);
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
__attribute__((visibility("default"))) fl_fn_int_int_f32_f32_f32__int nemi_apple_fdg_haptics(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * x = f_open_haptics();
		tn_lib_ok();
		fl_fn_int_int_f32_f32_f32__int r = (fl_fn_int_int_f32_f32_f32__int){ fl_shim10, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_int_int_f32_f32_f32__int r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void *nemi_apple_fdg_http_start(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * x = f_http_start(q0);
		tn_lib_ok();
		void *r = (void *)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	void *r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void *nemi_apple_fdg_http_common(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * x = f_http_common(q0);
		tn_lib_ok();
		void *r = (void *)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	void *r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void *nemi_apple_fdg_http_send(void *fl_a0, void *fl_a1, int64_t fl_a2, fl_str fl_a3, fl_str fl_a4, fl_arr_str fl_a5, void *fl_a6, int64_t fl_a7, double fl_a8, bool fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q1 = (void *)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		tn_str * q3 = tn_lib_str((fl_a3).ptr, (fl_a3).len);
		tn_str * q4 = tn_lib_str((fl_a4).ptr, (fl_a4).len);
		tn_arr * q5 = tn_lib_strs((fl_a5).ptr, (fl_a5).len);
		void * q6 = (void *)(fl_a6);
		int64_t q7 = (int64_t)(fl_a7);
		double q8 = (double)(fl_a8);
		uint8_t q9 = (uint8_t)((fl_a9) != 0);
		void * x = f_http_send(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
		tn_lib_ok();
		void *r = (void *)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	void *r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_apple_fdg_http_cancel(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		f_http_cancel(q0);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_apple_fdg_http_release(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		f_http_release(q0);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void *nemi_apple_fdg_plugin_start(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * x = f_plugin_start(q0);
		tn_lib_ok();
		void *r = (void *)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	void *r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_apple_fdg_plugin_available(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t x = f_plugin_available(q0);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_apple_fdg_plugin_call(void *fl_a0, fl_str fl_a1, fl_str fl_a2, void *fl_a3, int64_t fl_a4, int64_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		void * q3 = (void *)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		int64_t q5 = (int64_t)(fl_a5);
		f_plugin_call_nemi_apple_fdg(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_apple_fdg_plugin_event(void *fl_a0, void *fl_a1, void *fl_a2, fl_fn_str_str_str__void fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q1 = (void *)(fl_a1);
		void * q2 = (void *)(fl_a2);
		void * q3 = tn_lib_closure((void *)fl_tramp11, (void *)(fl_a3).fn, (fl_a3).ctx);
		f_plugin_event(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void *nemi_apple_fdg_plugin_presenter(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * x = f_plugin_presenter();
		tn_lib_ok();
		void *r = (void *)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	void *r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_apple_fdg_ar_supported(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t x = f_ar_supported();
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void *nemi_apple_fdg_ar_start(bool fl_a0, bool fl_a1, bool fl_a2, bool fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q0 = (uint8_t)((fl_a0) != 0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		void * x = f_ar_start(q0, q1, q2, q3);
		tn_lib_ok();
		void *r = (void *)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	void *r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_apple_fdg_ar_stop(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		f_ar_stop(q0);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) double nemi_apple_fdg_ar_poll(void *fl_a0, fl_arr_long fl_a1, double fl_a2, int32_t fl_a3, int32_t fl_a4, fl_arr_f32 fl_a5, fl_fn_int_int__void fl_a6, fl_fn_f32_f32__void fl_a7, fl_fn_long_int_int__void fl_a8, fl_fn_long_bool__void fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		double q2 = (double)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		void * q6 = tn_lib_closure((void *)fl_tramp12, (void *)(fl_a6).fn, (fl_a6).ctx);
		void * q7 = tn_lib_closure((void *)fl_tramp13, (void *)(fl_a7).fn, (fl_a7).ctx);
		void * q8 = tn_lib_closure((void *)fl_tramp14, (void *)(fl_a8).fn, (fl_a8).ctx);
		void * q9 = tn_lib_closure((void *)fl_tramp15, (void *)(fl_a9).fn, (fl_a9).ctx);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(float));
		double x = f_ar_poll(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
		tn_lib_ok();
		double r = (double)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	double r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int64_t nemi_apple_fdg_ar_add(void *fl_a0, fl_arr_long fl_a1, fl_arr_f32 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		int64_t x = f_ar_add(q0, q1, q2);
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
__attribute__((visibility("default"))) void nemi_apple_fdg_ar_remove(void *fl_a0, int64_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		f_ar_remove(q0, q1);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_apple_fdg_ar_picture(void *fl_a0, int32_t fl_a1, int32_t fl_a2, fl_arr_f32 fl_a3, fl_fn_ptr_ptr_int_int_int_int__void fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		void * q4 = tn_lib_closure((void *)fl_tramp16, (void *)(fl_a4).fn, (fl_a4).ctx);
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(float));
		f_ar_picture(q0, q1, q2, q3, q4);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_apple_fdg_ar_depth(void *fl_a0, int32_t fl_a1, int32_t fl_a2, fl_arr_f32 fl_a3, fl_fn_ptr_int_int_int__void fl_a4, fl_fn_ptr_int_int_int__void fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		void * q4 = tn_lib_closure((void *)fl_tramp17, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp17, (void *)(fl_a5).fn, (fl_a5).ctx);
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(float));
		f_ar_depth(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) uint32_t nemi_apple_fdg_abi_version(void) { return 1u; }
__attribute__((visibility("default"))) void nemi_apple_fdg_init(void) { tn_lib_init(); }
__attribute__((visibility("default"))) void nemi_apple_fdg_keep(void) { tn_lib_keep(); }
__attribute__((visibility("default"))) void nemi_apple_fdg_thread_end(void) { tn_lib_thread_end(); }
__attribute__((visibility("default"))) const char *nemi_apple_fdg_error(void) { return tn_lib_error(); }
__attribute__((visibility("default"))) int32_t nemi_apple_fdg_error_code(void) { return tn_lib_error_code(); }
__attribute__((visibility("default"))) void nemi_apple_fdg_on_error(void (*h)(void *, const char *), void *ctx) { tn_lib_on_error(h, ctx); }
__attribute__((visibility("default"))) fl_memory *nemi_apple_fdg_memory_new(int64_t bytes) { return (fl_memory *)tn_lib_memory_new(bytes); }
__attribute__((visibility("default"))) fl_memory *nemi_apple_fdg_memory_use(fl_memory *m) { return (fl_memory *)tn_lib_memory_use((tn_lib_memory *)m); }
__attribute__((visibility("default"))) int32_t nemi_apple_fdg_memory_free(fl_memory *m) { return tn_lib_memory_free((tn_lib_memory *)m); }
extern const char nemi_apple_fdg_files[];
__attribute__((constructor)) static void fl_files(void) { tn_lib_files = nemi_apple_fdg_files; }
#endif
