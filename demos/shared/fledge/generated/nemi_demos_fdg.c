// Made by tools/fledge/generate.py from demos/shared/fledge. Do not edit.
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
typedef struct S_2_DemosBurst S_2_DemosBurst;
typedef struct S_6_Land S_6_Land;
typedef struct S_8_Mesh S_8_Mesh;
typedef struct S_15_DemosListener S_15_DemosListener;
typedef struct S_17_DemosVault S_17_DemosVault;
typedef struct S_18_Paint S_18_Paint;
typedef struct S_18_Frame S_18_Frame;
typedef struct S_18_Solids S_18_Solids;
typedef struct S_26_Vec S_26_Vec;
typedef struct S_26_Domain S_26_Domain;
typedef struct S_26_Sample S_26_Sample;
typedef struct S_26_Cells S_26_Cells;
typedef struct S_26_Samples S_26_Samples;
typedef struct S_26_Fractal S_26_Fractal;
typedef struct S_26_Warp S_26_Warp;
typedef struct S_vec2 S_vec2;
typedef struct S_vec3 S_vec3;
typedef struct S_vec4 S_vec4;
typedef struct S_ivec2 S_ivec2;
typedef struct S_ivec3 S_ivec3;
typedef struct S_ivec4 S_ivec4;
typedef struct S_uvec2 S_uvec2;
typedef struct S_uvec3 S_uvec3;
typedef struct S_uvec4 S_uvec4;
typedef struct S_bvec2 S_bvec2;
typedef struct S_bvec3 S_bvec3;
typedef struct S_bvec4 S_bvec4;
typedef struct S_half2 S_half2;
typedef struct S_half3 S_half3;
typedef struct S_half4 S_half4;
typedef struct S_mat2 S_mat2;
typedef struct S_mat3 S_mat3;
typedef struct S_mat4 S_mat4;
typedef struct S_texture2d S_texture2d;
typedef struct S_texturecube S_texturecube;
typedef struct S_image2d S_image2d;
typedef struct S_sampler S_sampler;
typedef struct S_texture2d_array S_texture2d_array;
typedef struct S_texture3d S_texture3d;
typedef struct S_depth2d S_depth2d;
typedef struct S_depth2d_array S_depth2d_array;
typedef struct S_sampler_cmp S_sampler_cmp;
typedef struct S_dispatch_args S_dispatch_args;
typedef struct S_draw_args S_draw_args;
typedef struct S_draw_indexed_args S_draw_indexed_args;
typedef struct S_ray_hit S_ray_hit;
typedef struct S_acceleration_structure S_acceleration_structure;
typedef struct S_ray_query S_ray_query;
typedef struct S_buffer_address S_buffer_address;
typedef struct S_draw_commands S_draw_commands;
typedef struct S_0globals S_0globals;
typedef struct { int32_t tag; } tn_enum;
struct S_2_DemosBurst { float f0; float f1; float f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_2_DemosBurst) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_2_DemosBurst, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_2_DemosBurst, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_2_DemosBurst, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_2_DemosBurst, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_2_DemosBurst, f4) == 16, "layout");
_Static_assert(sizeof(struct S_2_DemosBurst) == 20, "layout");
#endif
static inline S_2_DemosBurst *B_S_2_DemosBurst(S_2_DemosBurst v) { S_2_DemosBurst *p = tn_alloc(sizeof(S_2_DemosBurst)); *p = v; return p; }
static inline S_2_DemosBurst *BI_S_2_DemosBurst(S_2_DemosBurst v, tn_side *s) { S_2_DemosBurst *p = tn_alloc_in(s, sizeof(S_2_DemosBurst)); *p = v; return p; }
struct S_6_Land { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_6_Land) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_6_Land, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_6_Land, f1) == 4, "layout");
_Static_assert(sizeof(struct S_6_Land) == 8, "layout");
#endif
static inline S_6_Land *B_S_6_Land(S_6_Land v) { S_6_Land *p = tn_alloc(sizeof(S_6_Land)); *p = v; return p; }
static inline S_6_Land *BI_S_6_Land(S_6_Land v, tn_side *s) { S_6_Land *p = tn_alloc_in(s, sizeof(S_6_Land)); *p = v; return p; }
struct S_15_DemosListener { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_15_DemosListener) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_15_DemosListener, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_15_DemosListener, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_15_DemosListener, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_15_DemosListener, f3) == 12, "layout");
_Static_assert(sizeof(struct S_15_DemosListener) == 16, "layout");
#endif
static inline S_15_DemosListener *B_S_15_DemosListener(S_15_DemosListener v) { S_15_DemosListener *p = tn_alloc(sizeof(S_15_DemosListener)); *p = v; return p; }
static inline S_15_DemosListener *BI_S_15_DemosListener(S_15_DemosListener v, tn_side *s) { S_15_DemosListener *p = tn_alloc_in(s, sizeof(S_15_DemosListener)); *p = v; return p; }
struct S_17_DemosVault { float f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; int32_t f9; int32_t f10; uint8_t f11; uint8_t f12; uint8_t f13; uint8_t f14; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_17_DemosVault) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f12) == 45, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f13) == 46, "layout");
_Static_assert(__builtin_offsetof(struct S_17_DemosVault, f14) == 47, "layout");
_Static_assert(sizeof(struct S_17_DemosVault) == 48, "layout");
#endif
static inline S_17_DemosVault *B_S_17_DemosVault(S_17_DemosVault v) { S_17_DemosVault *p = tn_alloc(sizeof(S_17_DemosVault)); *p = v; return p; }
static inline S_17_DemosVault *BI_S_17_DemosVault(S_17_DemosVault v, tn_side *s) { S_17_DemosVault *p = tn_alloc_in(s, sizeof(S_17_DemosVault)); *p = v; return p; }
struct S_18_Paint { int32_t f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_18_Paint) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_18_Paint, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_18_Paint, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_18_Paint, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_18_Paint, f3) == 12, "layout");
_Static_assert(sizeof(struct S_18_Paint) == 16, "layout");
#endif
static inline S_18_Paint *B_S_18_Paint(S_18_Paint v) { S_18_Paint *p = tn_alloc(sizeof(S_18_Paint)); *p = v; return p; }
static inline S_18_Paint *BI_S_18_Paint(S_18_Paint v, tn_side *s) { S_18_Paint *p = tn_alloc_in(s, sizeof(S_18_Paint)); *p = v; return p; }
struct S_vec3 { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vec3) == 12, "layout");
#endif
static inline S_vec3 *B_S_vec3(S_vec3 v) { S_vec3 *p = tn_alloc(sizeof(S_vec3)); *p = v; return p; }
static inline S_vec3 *BI_S_vec3(S_vec3 v, tn_side *s) { S_vec3 *p = tn_alloc_in(s, sizeof(S_vec3)); *p = v; return p; }
struct S_18_Frame { S_vec3 f0; S_vec3 f1; S_vec3 f2; S_vec3 f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_18_Frame) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_18_Frame, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_18_Frame, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_18_Frame, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_18_Frame, f3) == 36, "layout");
_Static_assert(sizeof(struct S_18_Frame) == 48, "layout");
#endif
static inline S_18_Frame *B_S_18_Frame(S_18_Frame v) { S_18_Frame *p = tn_alloc(sizeof(S_18_Frame)); *p = v; return p; }
static inline S_18_Frame *BI_S_18_Frame(S_18_Frame v, tn_side *s) { S_18_Frame *p = tn_alloc_in(s, sizeof(S_18_Frame)); *p = v; return p; }
struct S_26_Vec { int64_t f0; int64_t f1; int64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_26_Vec) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Vec, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Vec, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Vec, f2) == 16, "layout");
_Static_assert(sizeof(struct S_26_Vec) == 24, "layout");
#endif
static inline S_26_Vec *B_S_26_Vec(S_26_Vec v) { S_26_Vec *p = tn_alloc(sizeof(S_26_Vec)); *p = v; return p; }
static inline S_26_Vec *BI_S_26_Vec(S_26_Vec v, tn_side *s) { S_26_Vec *p = tn_alloc_in(s, sizeof(S_26_Vec)); *p = v; return p; }
struct S_26_Domain { S_26_Vec f1; uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_26_Domain) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Domain, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Domain, f0) == 24, "layout");
_Static_assert(sizeof(struct S_26_Domain) == 32, "layout");
#endif
static inline S_26_Domain *B_S_26_Domain(S_26_Domain v) { S_26_Domain *p = tn_alloc(sizeof(S_26_Domain)); *p = v; return p; }
static inline S_26_Domain *BI_S_26_Domain(S_26_Domain v, tn_side *s) { S_26_Domain *p = tn_alloc_in(s, sizeof(S_26_Domain)); *p = v; return p; }
struct S_26_Sample { int64_t f0; S_26_Vec f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_26_Sample) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Sample, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Sample, f1) == 8, "layout");
_Static_assert(sizeof(struct S_26_Sample) == 32, "layout");
#endif
static inline S_26_Sample *B_S_26_Sample(S_26_Sample v) { S_26_Sample *p = tn_alloc(sizeof(S_26_Sample)); *p = v; return p; }
static inline S_26_Sample *BI_S_26_Sample(S_26_Sample v, tn_side *s) { S_26_Sample *p = tn_alloc_in(s, sizeof(S_26_Sample)); *p = v; return p; }
struct S_26_Cells { int64_t f0; int64_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_26_Cells) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Cells, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Cells, f1) == 8, "layout");
_Static_assert(sizeof(struct S_26_Cells) == 16, "layout");
#endif
static inline S_26_Cells *B_S_26_Cells(S_26_Cells v) { S_26_Cells *p = tn_alloc(sizeof(S_26_Cells)); *p = v; return p; }
static inline S_26_Cells *BI_S_26_Cells(S_26_Cells v, tn_side *s) { S_26_Cells *p = tn_alloc_in(s, sizeof(S_26_Cells)); *p = v; return p; }
struct S_26_Samples { S_26_Sample f0; S_26_Sample f1; S_26_Sample f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_26_Samples) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Samples, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Samples, f1) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Samples, f2) == 64, "layout");
_Static_assert(sizeof(struct S_26_Samples) == 96, "layout");
#endif
static inline S_26_Samples *B_S_26_Samples(S_26_Samples v) { S_26_Samples *p = tn_alloc(sizeof(S_26_Samples)); *p = v; return p; }
static inline S_26_Samples *BI_S_26_Samples(S_26_Samples v, tn_side *s) { S_26_Samples *p = tn_alloc_in(s, sizeof(S_26_Samples)); *p = v; return p; }
struct S_26_Fractal { int64_t f2; int32_t f0; int32_t f1; uint8_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_26_Fractal) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Fractal, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Fractal, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Fractal, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Fractal, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Fractal, f4) == 17, "layout");
_Static_assert(sizeof(struct S_26_Fractal) == 24, "layout");
#endif
static inline S_26_Fractal *B_S_26_Fractal(S_26_Fractal v) { S_26_Fractal *p = tn_alloc(sizeof(S_26_Fractal)); *p = v; return p; }
static inline S_26_Fractal *BI_S_26_Fractal(S_26_Fractal v, tn_side *s) { S_26_Fractal *p = tn_alloc_in(s, sizeof(S_26_Fractal)); *p = v; return p; }
struct S_26_Warp { S_26_Fractal f0; S_26_Fractal f1; int64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_26_Warp) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Warp, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Warp, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_26_Warp, f2) == 48, "layout");
_Static_assert(sizeof(struct S_26_Warp) == 56, "layout");
#endif
static inline S_26_Warp *B_S_26_Warp(S_26_Warp v) { S_26_Warp *p = tn_alloc(sizeof(S_26_Warp)); *p = v; return p; }
static inline S_26_Warp *BI_S_26_Warp(S_26_Warp v, tn_side *s) { S_26_Warp *p = tn_alloc_in(s, sizeof(S_26_Warp)); *p = v; return p; }
struct S_vec2 { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec2) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_vec2, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec2, f1) == 4, "layout");
_Static_assert(sizeof(struct S_vec2) == 8, "layout");
#endif
static inline S_vec2 *B_S_vec2(S_vec2 v) { S_vec2 *p = tn_alloc(sizeof(S_vec2)); *p = v; return p; }
static inline S_vec2 *BI_S_vec2(S_vec2 v, tn_side *s) { S_vec2 *p = tn_alloc_in(s, sizeof(S_vec2)); *p = v; return p; }
struct S_vec4 { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec4) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f3) == 12, "layout");
_Static_assert(sizeof(struct S_vec4) == 16, "layout");
#endif
static inline S_vec4 *B_S_vec4(S_vec4 v) { S_vec4 *p = tn_alloc(sizeof(S_vec4)); *p = v; return p; }
static inline S_vec4 *BI_S_vec4(S_vec4 v, tn_side *s) { S_vec4 *p = tn_alloc_in(s, sizeof(S_vec4)); *p = v; return p; }
struct S_ivec2 { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ivec2) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec2, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec2, f1) == 4, "layout");
_Static_assert(sizeof(struct S_ivec2) == 8, "layout");
#endif
static inline S_ivec2 *B_S_ivec2(S_ivec2 v) { S_ivec2 *p = tn_alloc(sizeof(S_ivec2)); *p = v; return p; }
static inline S_ivec2 *BI_S_ivec2(S_ivec2 v, tn_side *s) { S_ivec2 *p = tn_alloc_in(s, sizeof(S_ivec2)); *p = v; return p; }
struct S_ivec3 { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ivec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_ivec3) == 12, "layout");
#endif
static inline S_ivec3 *B_S_ivec3(S_ivec3 v) { S_ivec3 *p = tn_alloc(sizeof(S_ivec3)); *p = v; return p; }
static inline S_ivec3 *BI_S_ivec3(S_ivec3 v, tn_side *s) { S_ivec3 *p = tn_alloc_in(s, sizeof(S_ivec3)); *p = v; return p; }
struct S_ivec4 { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ivec4) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec4, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec4, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec4, f3) == 12, "layout");
_Static_assert(sizeof(struct S_ivec4) == 16, "layout");
#endif
static inline S_ivec4 *B_S_ivec4(S_ivec4 v) { S_ivec4 *p = tn_alloc(sizeof(S_ivec4)); *p = v; return p; }
static inline S_ivec4 *BI_S_ivec4(S_ivec4 v, tn_side *s) { S_ivec4 *p = tn_alloc_in(s, sizeof(S_ivec4)); *p = v; return p; }
struct S_uvec2 { uint32_t f0; uint32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_uvec2) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_uvec2, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_uvec2, f1) == 4, "layout");
_Static_assert(sizeof(struct S_uvec2) == 8, "layout");
#endif
static inline S_uvec2 *B_S_uvec2(S_uvec2 v) { S_uvec2 *p = tn_alloc(sizeof(S_uvec2)); *p = v; return p; }
static inline S_uvec2 *BI_S_uvec2(S_uvec2 v, tn_side *s) { S_uvec2 *p = tn_alloc_in(s, sizeof(S_uvec2)); *p = v; return p; }
struct S_uvec3 { uint32_t f0; uint32_t f1; uint32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_uvec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_uvec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_uvec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_uvec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_uvec3) == 12, "layout");
#endif
static inline S_uvec3 *B_S_uvec3(S_uvec3 v) { S_uvec3 *p = tn_alloc(sizeof(S_uvec3)); *p = v; return p; }
static inline S_uvec3 *BI_S_uvec3(S_uvec3 v, tn_side *s) { S_uvec3 *p = tn_alloc_in(s, sizeof(S_uvec3)); *p = v; return p; }
struct S_uvec4 { uint32_t f0; uint32_t f1; uint32_t f2; uint32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_uvec4) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_uvec4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_uvec4, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_uvec4, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_uvec4, f3) == 12, "layout");
_Static_assert(sizeof(struct S_uvec4) == 16, "layout");
#endif
static inline S_uvec4 *B_S_uvec4(S_uvec4 v) { S_uvec4 *p = tn_alloc(sizeof(S_uvec4)); *p = v; return p; }
static inline S_uvec4 *BI_S_uvec4(S_uvec4 v, tn_side *s) { S_uvec4 *p = tn_alloc_in(s, sizeof(S_uvec4)); *p = v; return p; }
struct S_bvec2 { uint8_t f0; uint8_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bvec2) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_bvec2, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bvec2, f1) == 1, "layout");
_Static_assert(sizeof(struct S_bvec2) == 2, "layout");
#endif
static inline S_bvec2 *B_S_bvec2(S_bvec2 v) { S_bvec2 *p = tn_alloc(sizeof(S_bvec2)); *p = v; return p; }
static inline S_bvec2 *BI_S_bvec2(S_bvec2 v, tn_side *s) { S_bvec2 *p = tn_alloc_in(s, sizeof(S_bvec2)); *p = v; return p; }
struct S_bvec3 { uint8_t f0; uint8_t f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bvec3) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_bvec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bvec3, f1) == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_bvec3, f2) == 2, "layout");
_Static_assert(sizeof(struct S_bvec3) == 3, "layout");
#endif
static inline S_bvec3 *B_S_bvec3(S_bvec3 v) { S_bvec3 *p = tn_alloc(sizeof(S_bvec3)); *p = v; return p; }
static inline S_bvec3 *BI_S_bvec3(S_bvec3 v, tn_side *s) { S_bvec3 *p = tn_alloc_in(s, sizeof(S_bvec3)); *p = v; return p; }
struct S_bvec4 { uint8_t f0; uint8_t f1; uint8_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bvec4) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_bvec4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bvec4, f1) == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_bvec4, f2) == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_bvec4, f3) == 3, "layout");
_Static_assert(sizeof(struct S_bvec4) == 4, "layout");
#endif
static inline S_bvec4 *B_S_bvec4(S_bvec4 v) { S_bvec4 *p = tn_alloc(sizeof(S_bvec4)); *p = v; return p; }
static inline S_bvec4 *BI_S_bvec4(S_bvec4 v, tn_side *s) { S_bvec4 *p = tn_alloc_in(s, sizeof(S_bvec4)); *p = v; return p; }
struct S_half2 { double f0; double f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_half2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_half2, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_half2, f1) == 8, "layout");
_Static_assert(sizeof(struct S_half2) == 16, "layout");
#endif
static inline S_half2 *B_S_half2(S_half2 v) { S_half2 *p = tn_alloc(sizeof(S_half2)); *p = v; return p; }
static inline S_half2 *BI_S_half2(S_half2 v, tn_side *s) { S_half2 *p = tn_alloc_in(s, sizeof(S_half2)); *p = v; return p; }
struct S_half3 { double f0; double f1; double f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_half3) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_half3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_half3, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_half3, f2) == 16, "layout");
_Static_assert(sizeof(struct S_half3) == 24, "layout");
#endif
static inline S_half3 *B_S_half3(S_half3 v) { S_half3 *p = tn_alloc(sizeof(S_half3)); *p = v; return p; }
static inline S_half3 *BI_S_half3(S_half3 v, tn_side *s) { S_half3 *p = tn_alloc_in(s, sizeof(S_half3)); *p = v; return p; }
struct S_half4 { double f0; double f1; double f2; double f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_half4) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_half4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_half4, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_half4, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_half4, f3) == 24, "layout");
_Static_assert(sizeof(struct S_half4) == 32, "layout");
#endif
static inline S_half4 *B_S_half4(S_half4 v) { S_half4 *p = tn_alloc(sizeof(S_half4)); *p = v; return p; }
static inline S_half4 *BI_S_half4(S_half4 v, tn_side *s) { S_half4 *p = tn_alloc_in(s, sizeof(S_half4)); *p = v; return p; }
struct S_mat2 { S_vec2 f0; S_vec2 f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mat2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_mat2, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mat2, f1) == 8, "layout");
_Static_assert(sizeof(struct S_mat2) == 16, "layout");
#endif
static inline S_mat2 *B_S_mat2(S_mat2 v) { S_mat2 *p = tn_alloc(sizeof(S_mat2)); *p = v; return p; }
static inline S_mat2 *BI_S_mat2(S_mat2 v, tn_side *s) { S_mat2 *p = tn_alloc_in(s, sizeof(S_mat2)); *p = v; return p; }
struct S_mat3 { S_vec3 f0; S_vec3 f1; S_vec3 f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mat3) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_mat3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mat3, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_mat3, f2) == 24, "layout");
_Static_assert(sizeof(struct S_mat3) == 36, "layout");
#endif
static inline S_mat3 *B_S_mat3(S_mat3 v) { S_mat3 *p = tn_alloc(sizeof(S_mat3)); *p = v; return p; }
static inline S_mat3 *BI_S_mat3(S_mat3 v, tn_side *s) { S_mat3 *p = tn_alloc_in(s, sizeof(S_mat3)); *p = v; return p; }
struct S_mat4 { S_vec4 f0; S_vec4 f1; S_vec4 f2; S_vec4 f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mat4) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f3) == 48, "layout");
_Static_assert(sizeof(struct S_mat4) == 64, "layout");
#endif
static inline S_mat4 *B_S_mat4(S_mat4 v) { S_mat4 *p = tn_alloc(sizeof(S_mat4)); *p = v; return p; }
static inline S_mat4 *BI_S_mat4(S_mat4 v, tn_side *s) { S_mat4 *p = tn_alloc_in(s, sizeof(S_mat4)); *p = v; return p; }
struct S_sampler { uint8_t f0; uint8_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sampler) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_sampler, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sampler, f1) == 1, "layout");
_Static_assert(sizeof(struct S_sampler) == 2, "layout");
#endif
static inline S_sampler *B_S_sampler(S_sampler v) { S_sampler *p = tn_alloc(sizeof(S_sampler)); *p = v; return p; }
static inline S_sampler *BI_S_sampler(S_sampler v, tn_side *s) { S_sampler *p = tn_alloc_in(s, sizeof(S_sampler)); *p = v; return p; }
struct S_sampler_cmp { uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sampler_cmp) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_sampler_cmp, f0) == 0, "layout");
_Static_assert(sizeof(struct S_sampler_cmp) == 1, "layout");
#endif
static inline S_sampler_cmp *B_S_sampler_cmp(S_sampler_cmp v) { S_sampler_cmp *p = tn_alloc(sizeof(S_sampler_cmp)); *p = v; return p; }
static inline S_sampler_cmp *BI_S_sampler_cmp(S_sampler_cmp v, tn_side *s) { S_sampler_cmp *p = tn_alloc_in(s, sizeof(S_sampler_cmp)); *p = v; return p; }
struct S_dispatch_args { uint32_t f0; uint32_t f1; uint32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_dispatch_args) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_dispatch_args, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_dispatch_args, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_dispatch_args, f2) == 8, "layout");
_Static_assert(sizeof(struct S_dispatch_args) == 12, "layout");
#endif
static inline S_dispatch_args *B_S_dispatch_args(S_dispatch_args v) { S_dispatch_args *p = tn_alloc(sizeof(S_dispatch_args)); *p = v; return p; }
static inline S_dispatch_args *BI_S_dispatch_args(S_dispatch_args v, tn_side *s) { S_dispatch_args *p = tn_alloc_in(s, sizeof(S_dispatch_args)); *p = v; return p; }
struct S_draw_args { uint32_t f0; uint32_t f1; uint32_t f2; uint32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_draw_args) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_draw_args, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_draw_args, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_draw_args, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_draw_args, f3) == 12, "layout");
_Static_assert(sizeof(struct S_draw_args) == 16, "layout");
#endif
static inline S_draw_args *B_S_draw_args(S_draw_args v) { S_draw_args *p = tn_alloc(sizeof(S_draw_args)); *p = v; return p; }
static inline S_draw_args *BI_S_draw_args(S_draw_args v, tn_side *s) { S_draw_args *p = tn_alloc_in(s, sizeof(S_draw_args)); *p = v; return p; }
struct S_draw_indexed_args { uint32_t f0; uint32_t f1; uint32_t f2; int32_t f3; uint32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_draw_indexed_args) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_draw_indexed_args, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_draw_indexed_args, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_draw_indexed_args, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_draw_indexed_args, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_draw_indexed_args, f4) == 16, "layout");
_Static_assert(sizeof(struct S_draw_indexed_args) == 20, "layout");
#endif
static inline S_draw_indexed_args *B_S_draw_indexed_args(S_draw_indexed_args v) { S_draw_indexed_args *p = tn_alloc(sizeof(S_draw_indexed_args)); *p = v; return p; }
static inline S_draw_indexed_args *BI_S_draw_indexed_args(S_draw_indexed_args v, tn_side *s) { S_draw_indexed_args *p = tn_alloc_in(s, sizeof(S_draw_indexed_args)); *p = v; return p; }
struct S_ray_hit { uint32_t f0; float f1; uint32_t f2; uint32_t f3; uint32_t f4; uint32_t f5; S_vec2 f6; uint8_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ray_hit) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_hit, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_hit, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_hit, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_hit, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_hit, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_hit, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_hit, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_hit, f7) == 32, "layout");
_Static_assert(sizeof(struct S_ray_hit) == 36, "layout");
#endif
static inline S_ray_hit *B_S_ray_hit(S_ray_hit v) { S_ray_hit *p = tn_alloc(sizeof(S_ray_hit)); *p = v; return p; }
static inline S_ray_hit *BI_S_ray_hit(S_ray_hit v, tn_side *s) { S_ray_hit *p = tn_alloc_in(s, sizeof(S_ray_hit)); *p = v; return p; }
typedef struct { int32_t tag; S_26_Sample v0_0; } E2;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E2) == 40, "layout");
_Static_assert(__builtin_offsetof(E2, v0_0) == 8, "layout");
#endif
static inline E2 *B_E2(E2 v) { E2 *p = tn_alloc(sizeof(E2)); *p = v; return p; }
static inline E2 *BI_E2(E2 v, tn_side *s) { E2 *p = tn_alloc_in(s, sizeof(E2)); *p = v; return p; }
typedef struct { int32_t tag; S_26_Cells v0_0; } E3;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E3) == 24, "layout");
_Static_assert(__builtin_offsetof(E3, v0_0) == 8, "layout");
#endif
static inline E3 *B_E3(E3 v) { E3 *p = tn_alloc(sizeof(E3)); *p = v; return p; }
static inline E3 *BI_E3(E3 v, tn_side *s) { E3 *p = tn_alloc_in(s, sizeof(E3)); *p = v; return p; }
typedef struct { int32_t tag; int64_t v0_0; } E5;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E5) == 16, "layout");
_Static_assert(__builtin_offsetof(E5, v0_0) == 8, "layout");
#endif
static inline E5 *B_E5(E5 v) { E5 *p = tn_alloc(sizeof(E5)); *p = v; return p; }
static inline E5 *BI_E5(E5 v, tn_side *s) { E5 *p = tn_alloc_in(s, sizeof(E5)); *p = v; return p; }
typedef struct { int32_t tag; S_26_Vec v0_0; } E6;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E6) == 32, "layout");
_Static_assert(__builtin_offsetof(E6, v0_0) == 8, "layout");
#endif
static inline E6 *B_E6(E6 v) { E6 *p = tn_alloc(sizeof(E6)); *p = v; return p; }
static inline E6 *BI_E6(E6 v, tn_side *s) { E6 *p = tn_alloc_in(s, sizeof(E6)); *p = v; return p; }
struct S_8_Mesh { tn_arr * f0; tn_arr * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_8_Mesh) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_8_Mesh, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_8_Mesh, f1) == 8, "layout");
#endif
struct S_18_Solids { tn_arr * f0; S_18_Frame f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_18_Solids) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_18_Solids, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_18_Solids, f1) == 8, "layout");
struct S_texture2d { tn_arr * f2; int32_t f0; int32_t f1; int32_t f3; };
_Static_assert((sizeof(struct S_texture2d) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_texture2d, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_texture2d, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_texture2d, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_texture2d, f3) == 16, "layout");
struct S_texturecube { tn_arr * f2; int32_t f0; int32_t f1; };
_Static_assert((sizeof(struct S_texturecube) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_texturecube, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_texturecube, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_texturecube, f1) == 12, "layout");
struct S_image2d { tn_arr * f2; int32_t f0; int32_t f1; };
_Static_assert((sizeof(struct S_image2d) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_image2d, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_image2d, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_image2d, f1) == 12, "layout");
struct S_texture2d_array { tn_arr * f3; int32_t f0; int32_t f1; int32_t f2; };
_Static_assert((sizeof(struct S_texture2d_array) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_texture2d_array, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_texture2d_array, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_texture2d_array, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_texture2d_array, f2) == 16, "layout");
struct S_texture3d { tn_arr * f3; int32_t f0; int32_t f1; int32_t f2; };
_Static_assert((sizeof(struct S_texture3d) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_texture3d, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_texture3d, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_texture3d, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_texture3d, f2) == 16, "layout");
struct S_depth2d { tn_arr * f2; int32_t f0; int32_t f1; };
_Static_assert((sizeof(struct S_depth2d) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_depth2d, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_depth2d, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_depth2d, f1) == 12, "layout");
struct S_depth2d_array { tn_arr * f3; int32_t f0; int32_t f1; int32_t f2; };
_Static_assert((sizeof(struct S_depth2d_array) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_depth2d_array, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_depth2d_array, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_depth2d_array, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_depth2d_array, f2) == 16, "layout");
#else
struct S_texture2d { int32_t f0; int32_t f1; tn_arr * f2; int32_t f3; };
struct S_texturecube { int32_t f0; int32_t f1; tn_arr * f2; };
struct S_image2d { int32_t f0; int32_t f1; tn_arr * f2; };
struct S_texture2d_array { int32_t f0; int32_t f1; int32_t f2; tn_arr * f3; };
struct S_texture3d { int32_t f0; int32_t f1; int32_t f2; tn_arr * f3; };
struct S_depth2d { int32_t f0; int32_t f1; tn_arr * f2; };
struct S_depth2d_array { int32_t f0; int32_t f1; int32_t f2; tn_arr * f3; };
#endif
struct S_acceleration_structure { tn_arr * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_acceleration_structure) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_acceleration_structure, f0) == 0, "layout");
struct S_ray_query { S_acceleration_structure * f0; int64_t f5; int64_t f6; S_vec3 f1; S_vec3 f2; float f3; float f4; int32_t f7; S_ray_hit f9; S_ray_hit f10; uint8_t f8; };
_Static_assert((sizeof(struct S_ray_query) + 7) / 8 == 17, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_query, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_query, f5) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_query, f6) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_query, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_query, f2) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_query, f3) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_query, f4) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_query, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_query, f9) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_query, f10) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_ray_query, f8) == 132, "layout");
struct S_buffer_address { tn_arr * f1; tn_arr * f2; int32_t f0; };
_Static_assert((sizeof(struct S_buffer_address) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_buffer_address, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_buffer_address, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_buffer_address, f0) == 16, "layout");
#else
struct S_ray_query { int64_t f5; int64_t f6; S_acceleration_structure * f0; S_vec3 f1; S_vec3 f2; float f3; float f4; int32_t f7; S_ray_hit f9; S_ray_hit f10; uint8_t f8; };
struct S_buffer_address { int32_t f0; tn_arr * f1; tn_arr * f2; };
#endif
struct S_draw_commands { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_draw_commands) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_draw_commands, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_draw_commands, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_draw_commands, f2) == 16, "layout");
#endif
struct S_0globals { tn_arr * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_0globals) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f0) == 0, "layout");
#endif
static const struct { int32_t len; char d[23]; } names0 = { 22, { 86,97,108,117,101,32,71,114,97,100,105,101,110,116,32,83,105,109,112,108,101,120,0 } };
static const struct { int32_t len; char d[29]; } names1 = { 28, { 70,98,109,32,84,117,114,98,117,108,101,110,99,101,32,82,105,100,103,101,100,32,66,105,108,108,111,119,0 } };
static const struct { int32_t len; char d[10]; } names2 = { 9, { 115,111,109,101,32,110,111,110,101,0 } };
static const struct { int32_t len; char d[10]; } names3 = { 9, { 115,111,109,101,32,110,111,110,101,0 } };
static const struct { int32_t len; char d[10]; } names4 = { 9, { 115,111,109,101,32,110,111,110,101,0 } };
typedef struct { int32_t tag; S_26_Samples f0; } V4_0;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V4_0) + 7) / 8 == 13, "layout");
_Static_assert(__builtin_offsetof(V4_0, f0) == 8, "layout");
#endif
static const struct { int32_t len; char d[10]; } names5 = { 9, { 115,111,109,101,32,110,111,110,101,0 } };
static const struct { int32_t len; char d[10]; } names6 = { 9, { 115,111,109,101,32,110,111,110,101,0 } };
static const tn_enum tags[] = { {0}, {1}, {2}, {3} };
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
static S_8_Mesh * f__mesh(int32_t v0, S_vec3 v1, float v2);
static tn_arr * f_corners_nemi_demos_fdg(int32_t v0, float v1, float v2, float v3, float v4);
static tn_arr * f_indices(int32_t v0, float v1, float v2, float v3, float v4);
static tn_arr * f_slabs_nemi_demos_fdg(float v0);
static tn_arr * f_ground(float v0, float v1, float v2, uint8_t v3);
static tn_arr * f_ground_indices(void);
static inline float f_ground_height(float v0, float v1, float v2, float v3);
static tn_arr * f_tufts_nemi_demos_fdg(float v0);
static tn_arr * f_lab_chronos(float v0, float v1, int32_t v2, uint8_t v3, float v4, int32_t v5, uint8_t v6, float v7);
static tn_arr * f_lab_fold(double v0, uint8_t v1, uint8_t v2, uint8_t v3, uint8_t v4, int32_t v5, float v6, float v7);
static tn_arr * f_lab_forensics(float v0, float v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6);
static tn_arr * f_lab_glyph(float v0, uint8_t v1, uint8_t v2, uint8_t v3, uint8_t v4, int32_t v5, int32_t v6);
static tn_arr * f_lab_nexus(float v0, uint8_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6);
static tn_arr * f_lab_oath(float v0, uint8_t v1, uint8_t v2, uint8_t v3, int32_t v4, int32_t v5);
static tn_arr * f_lab_palimpsest(double v0, uint8_t v1, float v2);
static tn_arr * f_lab_parallax(uint8_t v0, float v1, float v2, float v3, float v4, float v5, int32_t v6);
static tn_arr * f_lab_polaris(double v0, float v1, float v2, uint8_t v3, uint8_t v4, uint8_t v5);
static tn_arr * f_lab_resonance(double v0, uint8_t v1, uint8_t v2, float v3, uint8_t v4, float v5, uint8_t v6);
static tn_arr * f_lab_umbra(float v0, float v1, float v2, float v3, tn_arr * v4, tn_arr * v5, float v6, float v7, uint8_t v8, uint8_t v9);
static tn_arr * f_softlock_picture(float v0, S_17_DemosVault v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static tn_arr * f_transmute_picture(float v0, float v1, float v2, float v3, float v4, float v5, float v6);
static tn_arr * f_melting_picture(float v0, int32_t v1, float v2, float v3, float v4, uint8_t v5, float v6);
static tn_arr * f_soft_ground_picture(tn_arr * v0, int32_t v1, float v2, float v3, float v4);
static tn_arr * f_town_picture(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3);
static tn_arr * f_workshop_picture(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, float v4);
static tn_arr * f_rooms_picture(float v0, int32_t v1, tn_arr * v2, tn_arr * v3, S_15_DemosListener v4, tn_arr * v5, tn_arr * v6, tn_arr * v7);
static tn_arr * f_composer_picture(float v0, float v1, tn_str * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_str * v6, S_2_DemosBurst v7, S_2_DemosBurst v8);
static tn_arr * f_plate_stand(float v0);
static tn_arr * f_plinths_nemi_demos_fdg(float v0, float v1);
static void f__actor(S_18_Solids * v0, float v1, float v2, int32_t v3, S_18_Paint v4, float v5);
static void f_picture_chronos(S_18_Solids * v0, float v1, float v2, int32_t v3, uint8_t v4, float v5, int32_t v6, uint8_t v7, float v8);
static inline int32_t f__colour_composer(tn_str * v0);
static void f__unit_composer(S_18_Solids * v0, tn_arr * v1, tn_arr * v2, int32_t v3, float v4, float v5);
static void f_picture_composer(S_18_Solids * v0, float v1, float v2, tn_str * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_str * v7, S_2_DemosBurst v8, S_2_DemosBurst v9);
static inline S_vec3 f__gate(uint8_t v0);
static void f_picture_fold(S_18_Solids * v0, double v1, uint8_t v2, uint8_t v3, uint8_t v4, uint8_t v5, int32_t v6, float v7, float v8);
static void f_picture_forensics(S_18_Solids * v0, float v1, float v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7);
static inline S_vec3 f__arch_glyph(float v0);
static void f__stroke(S_18_Solids * v0, S_18_Paint v1, float v2, float v3, float v4, float v5);
static void f_picture_glyph(S_18_Solids * v0, float v1, uint8_t v2, uint8_t v3, uint8_t v4, uint8_t v5, int32_t v6, int32_t v7);
static inline int64_t f__cell(float v0, int64_t v1);
static inline float f__smooth(float v0, float v1, int64_t v2, uint64_t v3);
static inline S_vec3 f__sloping(float v0, float v1, int64_t v2, uint64_t v3);
static inline float f__unit_hills(float v0);
static inline S_vec3 f__hill(S_6_Land v0, float v1, float v2);
static inline float f_height(S_6_Land v0, float v1, float v2);
static tn_arr * f_corners_hills(S_6_Land v0, float v1, uint8_t v2);
static tn_arr * f_triangles(void);
static tn_arr * f_tufts_hills(float v0);
static void f_picture_melting(S_18_Solids * v0, float v1, int32_t v2, S_vec3 v3, uint8_t v4, float v5);
static inline int32_t f__corner_meshes(S_8_Mesh * v0, S_vec3 v1, S_vec3 v2);
static void f__triangle(S_8_Mesh * v0, int32_t v1, int32_t v2, int32_t v3);
static void f__weave(S_8_Mesh * v0, int32_t v1, int32_t v2, uint8_t v3);
static S_8_Mesh * f_ring_meshes(float v0);
static S_8_Mesh * f_rounded(S_vec3 v0, float v1);
static void f__face(S_8_Mesh * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3);
static S_8_Mesh * f_plate_meshes(void);
static inline float f__chance(int32_t v0, int32_t v1);
static tn_arr * f_slabs_meshes(float v0);
static void f__reactor(S_18_Solids * v0, int32_t v1, int32_t v2, int32_t v3, float v4, float v5, int32_t v6, float v7);
static void f_picture_nexus(S_18_Solids * v0, float v1, uint8_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7);
static inline S_vec3 f__limb(float v0);
static void f__sword(S_18_Solids * v0, S_vec3 v1, S_vec3 v2);
static void f_picture_oath(S_18_Solids * v0, float v1, uint8_t v2, uint8_t v3, uint8_t v4, int32_t v5, int32_t v6);
static void f__deck(S_18_Solids * v0, float v1, uint8_t v2);
static void f_picture_palimpsest(S_18_Solids * v0, double v1, uint8_t v2, float v3);
static inline S_vec3 f__at_parallax(float v0, float v1, float v2);
static inline S_vec3 f__on_parallax(float v0, float v1, float v2, float v3, float v4);
static void f_picture_parallax(S_18_Solids * v0, uint8_t v1, float v2, float v3, float v4, float v5, float v6, int32_t v7);
static inline S_vec3 f__on_polaris(float v0, float v1, float v2);
static void f__coil_polaris(S_18_Solids * v0, float v1, uint8_t v2);
static void f_picture_polaris(S_18_Solids * v0, double v1, float v2, float v3, uint8_t v4, uint8_t v5, uint8_t v6);
static inline S_vec3 f__arch_resonance(float v0, float v1);
static inline S_vec3 f__bend(float v0, float v1, float v2, float v3, float v4);
static void f__fork(S_18_Solids * v0, double v1, float v2, uint8_t v3, uint8_t v4, float v5, int32_t v6);
static void f_picture_resonance(S_18_Solids * v0, double v1, uint8_t v2, uint8_t v3, float v4, uint8_t v5, float v6, uint8_t v7);
static inline int32_t f__tint(int32_t v0);
static inline S_18_Paint f__covering(int32_t v0);
static inline float f__share(float v0, float v1);
static inline float f__flat(S_vec3 v0);
static inline S_vec3 f__place(tn_arr * v0, int32_t v1);
static void f_picture_rooms(S_18_Solids * v0, float v1, int32_t v2, tn_arr * v3, tn_arr * v4, S_15_DemosListener v5, tn_arr * v6, tn_arr * v7, tn_arr * v8);
static void f__rooms(S_18_Solids * v0, int32_t v1, tn_arr * v2, tn_arr * v3);
static void f__things(S_18_Solids * v0, float v1, tn_arr * v2, S_15_DemosListener v3);
static inline S_vec3 f__point(tn_arr * v0, int32_t v1, int32_t v2);
static void f__ways(S_18_Solids * v0, float v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_vec3 v5);
static void f_picture_soft_ground(S_18_Solids * v0, tn_arr * v1, int32_t v2, float v3, float v4, float v5);
static inline S_vec3 f__at_softlock(int32_t v0, int32_t v1, float v2);
static inline S_vec3 f__spot(float v0, float v1, float v2);
static void f__bars(S_18_Solids * v0, S_vec3 v1, float v2);
static void f__plate(S_18_Solids * v0, int32_t v1, int32_t v2, int32_t v3, float v4);
static void f_picture_softlock(S_18_Solids * v0, float v1, S_17_DemosVault v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static tn_arr * f_each(tn_arr * v0);
static S_18_Solids * f_none_yet(void);
static inline S_18_Paint f_plain(int32_t v0);
static inline S_18_Paint f_lit(int32_t v0, float v1);
static inline S_18_Paint f_glass(int32_t v0, float v1, float v2);
static inline S_18_Paint f_paint(int32_t v0, float v1, float v2, float v3);
static inline S_18_Frame f_at(S_vec3 v0);
static inline S_18_Frame f_turned(S_vec3 v0, float v1);
static inline S_18_Frame f_sized(S_vec3 v0, float v1, float v2);
static inline S_18_Frame f_leaned(S_vec3 v0, float v1);
static inline S_vec3 f__along(S_18_Frame v0, S_vec3 v1);
static inline S_18_Frame f_enter(S_18_Solids * v0, S_18_Frame v1);
static inline S_18_Frame f__in_solids(S_18_Frame v0, S_18_Frame v1);
static void f__add(S_18_Solids * v0, int32_t v1, S_18_Frame v2, S_18_Paint v3, S_vec3 v4, float v5);
static inline S_vec3 f__one(void);
static inline float f_sin_solids(float v0);
static inline float f_cos_solids(float v0);
static inline double f_rest_long(double v0, double v1);
static inline float f_rest(float v0, float v1);
static inline S_vec3 f_cross(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_unit(S_vec3 v0);
static inline S_18_Frame f__turn(S_vec3 v0, S_vec3 v1);
static void f_box(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, S_18_Paint v3);
static void f_block(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, S_18_Paint v3, float v4, float v5);
static void f_bar(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, S_18_Paint v3);
static void f__from_to(S_18_Solids * v0, int32_t v1, S_vec3 v2, S_vec3 v3, float v4, S_18_Paint v5);
static void f_rod(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, float v3, S_18_Paint v4);
static void f_cone(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, float v3, S_18_Paint v4);
static void f_crystal(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, float v3, S_18_Paint v4);
static void f_ball(S_18_Solids * v0, S_vec3 v1, float v2, S_18_Paint v3);
static void f_ellipsoid(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, S_18_Paint v3);
static void f_ring_solids(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, float v3, float v4, S_18_Paint v5);
static void f_wedge(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, float v4, S_18_Paint v5);
static void f_arrow(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, float v3, S_18_Paint v4);
static void f_robot(S_18_Solids * v0, S_vec3 v1, float v2, S_18_Paint v3, float v4, float v5);
static inline float f_beat(double v0, float v1);
static void f_plate_stands(S_18_Solids * v0, float v1);
static void f_plinths_stands(S_18_Solids * v0, float v1, float v2);
static inline int32_t f__colour_town(int32_t v0);
static inline S_18_Paint f__paint_town(tn_arr * v0, int32_t v1, float v2);
static inline int32_t f__mix_town(int32_t v0, int32_t v1);
static inline int32_t f__owner(tn_arr * v0, int32_t v1, int32_t v2);
static void f_picture_town(S_18_Solids * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4);
static void f__square(S_18_Solids * v0, tn_arr * v1, tn_arr * v2);
static void f__servers(S_18_Solids * v0, tn_arr * v1, int32_t v2);
static void f__people(S_18_Solids * v0, tn_arr * v1, tn_arr * v2);
static void f_picture_transmute(S_18_Solids * v0, float v1, float v2, float v3, float v4, float v5, float v6, float v7);
static void f__mass(S_18_Solids * v0, float v1, float v2, float v3);
static inline S_18_Paint f__glow(float v0);
static inline S_vec3 f__coil_transmute(float v0, float v1, float v2);
static void f__bounce(S_18_Solids * v0, float v1, float v2, float v3, float v4);
static inline S_vec3 f__corner_umbra(tn_arr * v0, int32_t v1);
static void f_picture_umbra(S_18_Solids * v0, float v1, S_vec3 v2, tn_arr * v3, tn_arr * v4, float v5, float v6, uint8_t v7, uint8_t v8);
static inline S_vec3 f__vec(tn_arr * v0, int32_t v1);
static inline S_18_Frame f__frame(tn_arr * v0, int32_t v1);
static inline S_18_Paint f__paint_workshop(int32_t v0, float v1);
static void f_picture_workshop(S_18_Solids * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, float v4, float v5);
static inline double f_sin_math(double v0);
static inline double f_cos_math(double v0);
static inline double f_tan(double v0);
static inline double f_asin(double v0);
static inline double f_acos(double v0);
static inline double f_atan(double v0);
static inline double f_atan2(double v0, double v1);
static inline double f_pow(double v0, double v1);
static inline double f_exp(double v0);
static inline double f_log(double v0);
static inline double f_log2(double v0);
static inline double f_log10(double v0);
static inline double f_ceil(double v0);
static inline double f_trunc(double v0);
static inline double f_round(double v0);
static inline double f_hypot(double v0, double v1);
static inline float f_sinf(float v0);
static inline float f_cosf(float v0);
static inline float f_tanf(float v0);
static inline float f_asinf(float v0);
static inline float f_acosf(float v0);
static inline float f_atanf(float v0);
static inline float f_atan2f(float v0, float v1);
static inline float f_powf(float v0, float v1);
static inline float f_expf(float v0);
static inline float f_logf(float v0);
static inline float f_log2f(float v0);
static inline float f_log10f(float v0);
static inline float f_ceilf(float v0);
static inline float f_truncf(float v0);
static inline float f_roundf(float v0);
static inline float f_hypotf(float v0, float v1);
static inline uint8_t f_is_nan(double v0);
static inline S_26_Domain f_plane(int64_t v0, int64_t v1);
static inline S_26_Domain f_space(int64_t v0, int64_t v1, int64_t v2);
static inline S_26_Fractal f_fbm(int32_t v0);
static inline uint64_t f__mix_noise(uint64_t v0);
static inline uint64_t f__derive(uint64_t v0, uint64_t v1, uint64_t v2);
static inline uint64_t f__hash(int64_t v0, int64_t v1, int64_t v2, uint64_t v3);
static inline int64_t f__floor(int64_t v0);
static inline int64_t f__wrap(int64_t v0, int64_t v1);
static inline int64_t f__fade(int64_t v0);
static inline int64_t f__lerp(int64_t v0, int64_t v1, int64_t v2);
static inline uint8_t f__in_noise(int64_t v0, int64_t v1);
static inline uint8_t f__valid(S_26_Vec v0, S_26_Domain v1);
static inline int64_t f__signed(int64_t v0, uint8_t v1);
static inline S_26_Vec f__gradient(uint64_t v0, uint8_t v1);
static inline S_26_Sample f__corner_noise(S_26_Vec v0, S_26_Vec v1, uint64_t v2, S_26_Domain v3, uint8_t v4);
static inline S_26_Sample f__between(S_26_Sample v0, S_26_Sample v1, int64_t v2);
static inline S_26_Sample f__layer(S_26_Vec v0, S_26_Vec v1, S_26_Vec v2, S_26_Vec v3, uint64_t v4, S_26_Domain v5, uint8_t v6);
static inline int64_t f__steep(int64_t v0);
static E2 f__lattice(S_26_Vec v0, uint64_t v1, S_26_Domain v2, uint8_t v3);
static E2 f_value(S_26_Vec v0, uint64_t v1, S_26_Domain v2);
static E2 f_gradient(S_26_Vec v0, uint64_t v1, S_26_Domain v2);
static inline S_26_Sample f__simplex(S_26_Vec v0, uint64_t v1, S_26_Domain v2);
static inline uint8_t f__endless(S_26_Domain v0);
static E2 f_simplex(S_26_Vec v0, uint64_t v1, S_26_Domain v2);
static E2 f_simplex_skewed(S_26_Vec v0, uint64_t v1, S_26_Domain v2);
static E3 f_cellular(S_26_Vec v0, uint64_t v1, S_26_Domain v2);
static inline S_26_Sample f__times(S_26_Sample v0, int64_t v1);
static inline S_26_Sample f__shaped(S_26_Sample v0, uint8_t v1);
static E2 f_fractal(S_26_Vec v0, uint64_t v1, S_26_Domain v2, S_26_Fractal v3);
static tn_enum * f_vector(S_26_Vec v0, uint64_t v1, S_26_Domain v2, S_26_Fractal v3);
static E5 f__product(int64_t v0, int64_t v1);
static E6 f__scaled(S_26_Vec v0, int64_t v1);
static E2 f_warp(S_26_Vec v0, uint64_t v1, S_26_Domain v2, S_26_Warp v3);
static E6 f_curl(S_26_Vec v0, uint64_t v1, S_26_Domain v2, S_26_Fractal v3);
static inline S_26_Vec f__at_noise(int64_t v0, int64_t v1, int64_t v2);
static tn_str * f__text(E2 v0);
static inline double f_sin2(double v0);
static inline double f_cos2(double v0);
static inline float f_sin2f(float v0);
static inline float f_cos2f(float v0);
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec4 f_shader_new_vec4_vec3_float(S_vec3 v0, float v1);
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec3 f_shader_neg_vec3(S_vec3 v0);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_copy_vec3(S_vec3 v0);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
static void f_0init18(void);
static inline float f_clamp_f32_(float v0, float v1, float v2);
static S_8_Mesh * f__mesh(int32_t v0, S_vec3 v1, float v2) {
S_8_Mesh * t1;
uint8_t t2 = (v0 == 0);
switch (t2) {
case INT64_C(1):
{
S_8_Mesh * t3 = f_plate_meshes();
t1 = t3;
break;
}
default: {
S_8_Mesh * t4;
uint8_t t5 = (v0 == 1);
switch (t5) {
case INT64_C(1):
{
S_8_Mesh * t6 = f_ring_meshes(v2);
t4 = t6;
break;
}
default: {
S_8_Mesh * t7 = f_rounded(v1, v2);
t4 = t7;
break;
}
}
t1 = t4;
break;
}
}
return t1;
}
static tn_arr * f_corners_nemi_demos_fdg(int32_t v0, float v1, float v2, float v3, float v4) {
S_vec3 t8 = f_shader_new_vec3_float_float_float(v1, v2, v3);
S_8_Mesh * t9 = f__mesh(v0, t8, v4);
tn_arr * t10 = t9->f0;
return t10;
}
static tn_arr * f_indices(int32_t v0, float v1, float v2, float v3, float v4) {
S_vec3 t11 = f_shader_new_vec3_float_float_float(v1, v2, v3);
S_8_Mesh * t12 = f__mesh(v0, t11, v4);
tn_arr * t13 = t12->f1;
return t13;
}
static tn_arr * f_slabs_nemi_demos_fdg(float v0) {
tn_arr * t14 = f_slabs_meshes(v0);
return t14;
}
static tn_arr * f_ground(float v0, float v1, float v2, uint8_t v3) {
tn_arr * t15 = f_corners_hills(((S_6_Land){ .f0 = v0, .f1 = v1 }), v2, v3);
return t15;
}
static tn_arr * f_ground_indices(void) {
tn_arr * t16 = f_triangles();
return t16;
}
static inline float f_ground_height(float v0, float v1, float v2, float v3) {
float t17 = f_height(((S_6_Land){ .f0 = v0, .f1 = v1 }), v2, v3);
return t17;
}
static tn_arr * f_tufts_nemi_demos_fdg(float v0) {
tn_arr * t18 = f_tufts_hills(v0);
return t18;
}
static tn_arr * f_lab_chronos(float v0, float v1, int32_t v2, uint8_t v3, float v4, int32_t v5, uint8_t v6, float v7) {
S_18_Solids * v8;
S_18_Solids * t19 = f_none_yet();
v8 = t19;
f_picture_chronos(v8, v0, v1, v2, v3, v4, v5, v6, v7);
tn_arr * t20 = v8->f0;
return t20;
}
static tn_arr * f_lab_fold(double v0, uint8_t v1, uint8_t v2, uint8_t v3, uint8_t v4, int32_t v5, float v6, float v7) {
S_18_Solids * v8;
S_18_Solids * t21 = f_none_yet();
v8 = t21;
f_picture_fold(v8, v0, v1, v2, v3, v4, v5, v6, v7);
tn_arr * t22 = v8->f0;
return t22;
}
static tn_arr * f_lab_forensics(float v0, float v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6) {
S_18_Solids * v7;
S_18_Solids * t23 = f_none_yet();
v7 = t23;
f_picture_forensics(v7, v0, v1, v2, v3, v4, v5, v6);
tn_arr * t24 = v7->f0;
return t24;
}
static tn_arr * f_lab_glyph(float v0, uint8_t v1, uint8_t v2, uint8_t v3, uint8_t v4, int32_t v5, int32_t v6) {
S_18_Solids * v7;
S_18_Solids * t25 = f_none_yet();
v7 = t25;
f_picture_glyph(v7, v0, v1, v2, v3, v4, v5, v6);
tn_arr * t26 = v7->f0;
return t26;
}
static tn_arr * f_lab_nexus(float v0, uint8_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6) {
S_18_Solids * v7;
S_18_Solids * t27 = f_none_yet();
v7 = t27;
f_picture_nexus(v7, v0, v1, v2, v3, v4, v5, v6);
tn_arr * t28 = v7->f0;
return t28;
}
static tn_arr * f_lab_oath(float v0, uint8_t v1, uint8_t v2, uint8_t v3, int32_t v4, int32_t v5) {
S_18_Solids * v6;
S_18_Solids * t29 = f_none_yet();
v6 = t29;
f_picture_oath(v6, v0, v1, v2, v3, v4, v5);
tn_arr * t30 = v6->f0;
return t30;
}
static tn_arr * f_lab_palimpsest(double v0, uint8_t v1, float v2) {
S_18_Solids * v3;
S_18_Solids * t31 = f_none_yet();
v3 = t31;
f_picture_palimpsest(v3, v0, v1, v2);
tn_arr * t32 = v3->f0;
return t32;
}
static tn_arr * f_lab_parallax(uint8_t v0, float v1, float v2, float v3, float v4, float v5, int32_t v6) {
S_18_Solids * v7;
S_18_Solids * t33 = f_none_yet();
v7 = t33;
f_picture_parallax(v7, v0, v1, v2, v3, v4, v5, v6);
tn_arr * t34 = v7->f0;
return t34;
}
static tn_arr * f_lab_polaris(double v0, float v1, float v2, uint8_t v3, uint8_t v4, uint8_t v5) {
S_18_Solids * v6;
S_18_Solids * t35 = f_none_yet();
v6 = t35;
f_picture_polaris(v6, v0, v1, v2, v3, v4, v5);
tn_arr * t36 = v6->f0;
return t36;
}
static tn_arr * f_lab_resonance(double v0, uint8_t v1, uint8_t v2, float v3, uint8_t v4, float v5, uint8_t v6) {
S_18_Solids * v7;
S_18_Solids * t37 = f_none_yet();
v7 = t37;
f_picture_resonance(v7, v0, v1, v2, v3, v4, v5, v6);
tn_arr * t38 = v7->f0;
return t38;
}
static tn_arr * f_lab_umbra(float v0, float v1, float v2, float v3, tn_arr * v4, tn_arr * v5, float v6, float v7, uint8_t v8, uint8_t v9) {
S_18_Solids * v10;
S_18_Solids * t39 = f_none_yet();
v10 = t39;
S_vec3 t40 = f_shader_new_vec3_float_float_float(v1, v2, v3);
f_picture_umbra(v10, v0, t40, v4, v5, v6, v7, v8, v9);
tn_arr * t41 = v10->f0;
return t41;
}
static tn_arr * f_softlock_picture(float v0, S_17_DemosVault v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
S_18_Solids * v5;
S_18_Solids * t42 = f_none_yet();
v5 = t42;
f_picture_softlock(v5, v0, v1, v2, v3, v4);
tn_arr * t43 = v5->f0;
return t43;
}
static tn_arr * f_transmute_picture(float v0, float v1, float v2, float v3, float v4, float v5, float v6) {
S_18_Solids * v7;
S_18_Solids * t44 = f_none_yet();
v7 = t44;
f_picture_transmute(v7, v0, v1, v2, v3, v4, v5, v6);
tn_arr * t45 = v7->f0;
return t45;
}
static tn_arr * f_melting_picture(float v0, int32_t v1, float v2, float v3, float v4, uint8_t v5, float v6) {
S_18_Solids * v7;
S_18_Solids * t46 = f_none_yet();
v7 = t46;
S_vec3 t47 = f_shader_new_vec3_float_float_float(v2, v3, v4);
f_picture_melting(v7, v0, v1, t47, v5, v6);
tn_arr * t48 = v7->f0;
return t48;
}
static tn_arr * f_soft_ground_picture(tn_arr * v0, int32_t v1, float v2, float v3, float v4) {
S_18_Solids * v5;
S_18_Solids * t49 = f_none_yet();
v5 = t49;
f_picture_soft_ground(v5, v0, v1, v2, v3, v4);
tn_arr * t50 = v5->f0;
return t50;
}
static tn_arr * f_town_picture(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3) {
S_18_Solids * v4;
S_18_Solids * t51 = f_none_yet();
v4 = t51;
f_picture_town(v4, v0, v1, v2, v3);
tn_arr * t52 = v4->f0;
return t52;
}
static tn_arr * f_workshop_picture(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, float v4) {
S_18_Solids * v5;
S_18_Solids * t53 = f_none_yet();
v5 = t53;
f_picture_workshop(v5, v0, v1, v2, v3, v4);
tn_arr * t54 = v5->f0;
return t54;
}
static tn_arr * f_rooms_picture(float v0, int32_t v1, tn_arr * v2, tn_arr * v3, S_15_DemosListener v4, tn_arr * v5, tn_arr * v6, tn_arr * v7) {
S_18_Solids * v8;
S_18_Solids * t55 = f_none_yet();
v8 = t55;
f_picture_rooms(v8, v0, v1, v2, v3, v4, v5, v6, v7);
tn_arr * t56 = v8->f0;
return t56;
}
static tn_arr * f_composer_picture(float v0, float v1, tn_str * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_str * v6, S_2_DemosBurst v7, S_2_DemosBurst v8) {
S_18_Solids * v9;
S_18_Solids * t57 = f_none_yet();
v9 = t57;
f_picture_composer(v9, v0, v1, v2, v3, v4, v5, v6, v7, v8);
tn_arr * t58 = v9->f0;
return t58;
}
static tn_arr * f_plate_stand(float v0) {
S_18_Solids * v1;
S_18_Solids * t59 = f_none_yet();
v1 = t59;
f_plate_stands(v1, v0);
tn_arr * t60 = v1->f0;
return t60;
}
static tn_arr * f_plinths_nemi_demos_fdg(float v0, float v1) {
S_18_Solids * v2;
S_18_Solids * t61 = f_none_yet();
v2 = t61;
f_plinths_stands(v2, v0, v1);
tn_arr * t62 = v2->f0;
return t62;
}
static void f__actor(S_18_Solids * v0, float v1, float v2, int32_t v3, S_18_Paint v4, float v5) {
float v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t63;
float t64 = fabsf(v2);
uint8_t t65 = (t64 < (4.0f));
switch (t65) {
case INT64_C(1):
{
t63 = ((float)v3);
break;
}
default: {
t63 = (0.0f);
break;
}
}
v6 = t63;
S_vec3 t66 = f_shader_new_vec3_float_float_float((v2 * (1.2f)), (0.0f), v5);
float t67;
uint8_t t68 = (v6 != (0.0f));
switch (t68) {
case INT64_C(1):
{
t67 = (v1 * (11.0f));
break;
}
default: {
t67 = (0.0f);
break;
}
}
tn_ks = ks; tn_ksd = 0;
f_robot(v0, t66, ((v6 * (3.1415927f)) / (2.0f)), v4, t67, (1.0f));
}
static void f_picture_chronos(S_18_Solids * v0, float v1, float v2, int32_t v3, uint8_t v4, float v5, int32_t v6, uint8_t v7, float v8) {
uint8_t v9;
uint8_t v10;
float v11;
float v12;
int32_t v13;
int32_t v14;
float v15;
S_18_Frame v16;
int32_t v17;
float v18;
float v19;
float v20;
int32_t v21;
float v22;
int32_t v23;
float v24;
float v25;
uint8_t v26;
S_18_Paint v27;
float v28;
S_vec3 v29;
float v30;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t69 = v7;
if (!t69) {
t69 = (v2 == (-4.0f));
}
uint8_t t70 = t69;
if (!t70) {
uint8_t t71 = v4;
if (t71) {
t71 = (v5 == (-4.0f));
}
t70 = t71;
}
v9 = t70;
v10 = (v2 == (4.0f));
tn_arr * t72 = tn_arr_new(2, 4, 33554447);
((float *)t72->p)[0] = (-2.05f);
((float *)t72->p)[1] = (2.05f);
tn_arr * t73 = f_each(t72);
tn_arr * t74 = t73;
tn_side sv0; tn_side_enter(&sv0);
char *m75 = tn_mark();
for (int64_t it74 = 0; it74 < t74->len; it74++) { tn_release(m75);
v11 = ((float *)t74->p)[it74];
v12 = v11;
S_vec3 t77 = f_shader_new_vec3_float_float_float(v12, (1.9f), (-3.2f));
S_vec3 t78 = f_shader_new_vec3_float_float_float((0.5f), (3.8f), (2.4f));
S_18_Paint t79 = f_plain(5005176);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_block(v0, t77, t78, t79, (0.0f), (0.1f));
}
tn_release(m75);
tn_side_exit(&sv0);
S_vec3 t80 = f_shader_new_vec3_float_float_float((0.0f), (3.75f), (-3.2f));
S_vec3 t81 = f_shader_new_vec3_float_float_float((4.6f), (0.5f), (2.4f));
S_18_Paint t82 = f_plain(5005176);
tn_ks = ks; tn_ksd = 0;
f_block(v0, t80, t81, t82, (0.0f), (0.1f));
S_vec3 t83 = f_shader_new_vec3_float_float_float((0.0f), (0.2f), (-3.2f));
S_vec3 t84 = f_shader_new_vec3_float_float_float((4.6f), (0.4f), (2.4f));
S_18_Paint t85 = f_plain(5005176);
tn_ks = ks; tn_ksd = 0;
f_block(v0, t83, t84, t85, (0.0f), (0.1f));
S_vec3 t86 = f_shader_new_vec3_float_float_float((0.0f), (1.95f), (-4.25f));
S_vec3 t87 = f_shader_new_vec3_float_float_float((4.0f), (3.4f), (0.3f));
S_18_Paint t88 = f_plain(1713720);
tn_ks = ks; tn_ksd = 0;
f_box(v0, t86, t87, t88);
tn_side sv1; tn_side_enter(&sv1);
char *m89 = tn_mark();
{
for (v13 = 0; v13 < 3; v13++) { tn_release(m89);
int32_t t91 = (6 - v13);
tn_side sv2; tn_side_enter(&sv2);
char *m92 = tn_mark();
{
for (v14 = 0; v14 < t91; v14++) { tn_release(m92);
S_vec3 t94 = f_shader_new_vec3_float_float_float((((-1.2f) + ((0.46f) * ((float)v14))) + ((0.23f) * ((float)v13))), ((0.53f) + ((0.25f) * ((float)v13))), (-3.3f));
S_vec3 t95 = f_shader_new_vec3_float_float_float((0.42f), (0.24f), (0.9f));
S_18_Paint t96 = f_paint(15773760, (0.12f), (1.0f), (0.9f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_block(v0, t94, t95, t96, (0.0f), (0.06f));
}
tn_release(m92);
}
tn_side_exit(&sv2);
}
tn_release(m89);
}
tn_side_exit(&sv1);
float t97;
uint8_t t98 = v7;
switch (t98) {
case INT64_C(1):
{
t97 = (1.75f);
break;
}
default: {
t97 = (0.0f);
break;
}
}
v15 = t97;
S_vec3 t99 = f_shader_new_vec3_float_float_float((-1.75f), (2.0f), (-1.95f));
S_18_Frame t100 = f_turned(t99, (- v15));
tn_ks = ks; tn_ksd = 0;
S_18_Frame t101 = f_enter(v0, t100);
v16 = t101;
S_vec3 t102 = f_shader_new_vec3_float_float_float((1.75f), (0.0f), (-0.18f));
S_vec3 t103 = f_shader_new_vec3_float_float_float((1.75f), (0.0f), (0.18f));
S_18_Paint t104 = f_paint(9875145, (0.0f), (1.0f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t102, t103, (1.62f), t104);
S_vec3 t105 = f_shader_new_vec3_float_float_float((1.75f), (0.0f), (0.18f));
S_vec3 t106 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
S_18_Paint t107 = f_paint(5005176, (0.0f), (1.0f), (0.6f));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t105, t106, (1.45f), (0.09f), t107);
S_vec3 t108 = f_shader_new_vec3_float_float_float((1.75f), (0.0f), (0.42f));
S_vec3 t109 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
int32_t t110;
uint8_t t111 = v7;
switch (t111) {
case INT64_C(1):
{
t110 = 6680515;
break;
}
default: {
t110 = 16761960;
break;
}
}
S_18_Paint t112 = f_paint(t110, (0.15f), (1.0f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t108, t109, (0.72f), (0.07f), t112);
tn_side sv3; tn_side_enter(&sv3);
char *m113 = tn_mark();
{
for (v17 = 0; v17 < 3; v17++) { tn_release(m113);
float t115;
uint8_t t116 = v7;
switch (t116) {
case INT64_C(1):
{
t115 = (0.5f);
break;
}
default: {
t115 = (0.0f);
break;
}
}
v18 = (((((float)v17) * (3.1415927f)) / (3.0f)) + t115);
float t117 = f_cos_solids(v18);
v19 = (t117 * (0.7f));
float t118 = f_sin_solids(v18);
v20 = (t118 * (0.7f));
S_vec3 t119 = f_shader_new_vec3_float_float_float(((1.75f) - v19), (- v20), (0.42f));
S_vec3 t120 = f_shader_new_vec3_float_float_float(((1.75f) + v19), v20, (0.42f));
S_18_Paint t121 = f_paint(15922943, (0.0f), (1.0f), (0.7f));
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_rod(v0, t119, t120, (0.05f), t121);
}
tn_release(m113);
}
tn_side_exit(&sv3);
tn_side sv4; tn_side_enter(&sv4);
char *m122 = tn_mark();
{
for (v21 = 0; v21 < 8; v21++) { tn_release(m122);
v22 = ((((float)v21) * (3.1415927f)) / (4.0f));
float t124 = f_cos_solids(v22);
float t125 = f_sin_solids(v22);
S_vec3 t126 = f_shader_new_vec3_float_float_float(((1.75f) + ((1.2f) * t124)), ((1.2f) * t125), (0.19f));
S_18_Paint t127 = f_paint(1713720, (0.0f), (1.0f), (0.6f));
tn_ks = (ks ? ks : &sv4); tn_ksd = 0;
f_ball(v0, t126, (0.09f), t127);
}
tn_release(m122);
}
tn_side_exit(&sv4);
v0->f1 = v16;
tn_side sv5; tn_side_enter(&sv5);
char *m128 = tn_mark();
{
for (v23 = 0; v23 < 2; v23++) { tn_release(m128);
float t130;
uint8_t t131 = (v23 != 0);
switch (t131) {
case INT64_C(1):
{
t130 = (5.9f);
break;
}
default: {
t130 = (-5.9f);
break;
}
}
v24 = t130;
float t132;
uint8_t t133 = (v23 != 0);
switch (t133) {
case INT64_C(1):
{
t132 = (1.0f);
break;
}
default: {
t132 = (-1.0f);
break;
}
}
v25 = t132;
uint8_t t134;
uint8_t t135 = (v23 != 0);
switch (t135) {
case INT64_C(1):
{
t134 = v10;
break;
}
default: {
t134 = v9;
break;
}
}
v26 = t134;
int32_t t136;
uint8_t t137 = v26;
switch (t137) {
case INT64_C(1):
{
t136 = 6680515;
break;
}
default: {
t136 = 16744815;
break;
}
}
float t138;
uint8_t t139 = v26;
switch (t139) {
case INT64_C(1):
{
t138 = (0.8f);
break;
}
default: {
t138 = (0.35f);
break;
}
}
S_18_Paint t140 = f_lit(t136, t138);
v27 = t140;
S_vec3 t141 = f_shader_new_vec3_float_float_float(v24, (0.45f), (0.0f));
S_vec3 t142 = f_shader_new_vec3_float_float_float((0.8f), (0.9f), (0.9f));
S_18_Paint t143 = f_plain(5005176);
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_block(v0, t141, t142, t143, (0.0f), (0.1f));
S_vec3 t144 = f_shader_new_vec3_float_float_float(v24, (0.93f), (0.0f));
S_vec3 t145 = f_shader_new_vec3_float_float_float((0.5f), (0.1f), (0.6f));
S_18_Paint t146 = f_plain(1713720);
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_box(v0, t144, t145, t146);
float t147;
uint8_t t148 = v26;
switch (t148) {
case INT64_C(1):
{
t147 = (1.15f);
break;
}
default: {
t147 = (-0.35f);
break;
}
}
v28 = t147;
float t149 = f_sin_solids(v28);
float t150 = f_cos_solids(v28);
S_vec3 t151 = f_shader_new_vec3_float_float_float((v24 - ((v25 * t149) * (0.9f))), ((0.95f) + (t150 * (0.9f))), (0.0f));
v29 = t151;
S_vec3 t152 = f_shader_new_vec3_float_float_float(v24, (0.95f), (0.0f));
S_18_Paint t153 = f_paint(9875145, (0.0f), (1.0f), (0.7f));
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_rod(v0, t152, v29, (0.06f), t153);
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_ball(v0, v29, (0.15f), v27);
S_vec3 t154 = f_shader_new_vec3_float_float_float(v24, (0.08f), (-0.45f));
S_vec3 t155 = f_shader_new_vec3_float_float_float(v24, (0.08f), (-2.6f));
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_rod(v0, t154, t155, (0.05f), v27);
S_vec3 t156 = f_shader_new_vec3_float_float_float(v24, (0.08f), (-2.6f));
S_vec3 t157 = f_shader_new_vec3_float_float_float((v25 * (2.3f)), (0.08f), (-2.6f));
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_rod(v0, t156, t157, (0.05f), v27);
S_vec3 t158 = f_shader_new_vec3_float_float_float((v25 * (2.05f)), (3.2f), (-1.95f));
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_ball(v0, t158, (0.16f), v27);
}
tn_release(m128);
}
tn_side_exit(&sv5);
if (v4) {
S_18_Paint t159 = f_glass(11639551, (0.25f), (0.6f));
tn_ks = ks; tn_ksd = 0;
f__actor(v0, v1, v5, v6, t159, (1.7f));
}
S_18_Paint t160 = f_plain(16761960);
tn_ks = ks; tn_ksd = 0;
f__actor(v0, v1, v2, v3, t160, (0.7f));
S_vec3 t161 = f_shader_new_vec3_float_float_float((0.0f), (0.06f), (2.3f));
S_vec3 t162 = f_shader_new_vec3_float_float_float((8.2f), (0.1f), (0.5f));
S_18_Paint t163 = f_plain(1713720);
tn_ks = ks; tn_ksd = 0;
f_box(v0, t161, t162, t163);
v30 = ((8.0f) * v8);
S_vec3 t164 = f_shader_new_vec3_float_float_float(((4.0f) - (v30 / (2.0f))), (0.13f), (2.3f));
S_vec3 t165 = f_shader_new_vec3_float_float_float(v30, (0.08f), (0.34f));
int32_t t166;
uint8_t t167 = v7;
switch (t167) {
case INT64_C(1):
{
t166 = 6680515;
break;
}
default: {
t166 = 11639551;
break;
}
}
S_18_Paint t168 = f_lit(t166, (0.6f));
tn_ks = ks; tn_ksd = 0;
f_bar(v0, t164, t165, t168);
v0->f1 = v16;
}
static inline int32_t f__colour_composer(tn_str * v0) {
tn_str * t169 = v0;
static const struct { int32_t len; char d[5]; } s170 = { 4, { 115,108,111,119,0 } };
static const struct { int32_t len; char d[7]; } s171 = { 6, { 115,104,105,101,108,100,0 } };
static const struct { int32_t len; char d[7]; } s172 = { 6, { 112,111,105,115,111,110,0 } };
static const struct { int32_t len; char d[5]; } s173 = { 4, { 115,116,117,110,0 } };
static const struct { int32_t len; char d[11]; } s174 = { 10, { 115,116,114,101,110,103,116,104,101,110,0 } };
static const struct { int32_t len; char d[5]; } s175 = { 4, { 114,111,111,116,0 } };
static const struct { int32_t len; char d[6]; } s176 = { 5, { 114,101,103,101,110,0 } };
static const struct { int32_t len; char d[5]; } s177 = { 4, { 104,101,97,108,0 } };
static const struct { int32_t len; char d[7]; } s178 = { 6, { 119,101,97,107,101,110,0 } };
static const struct { int32_t len; char d[8]; } s179 = { 7, { 99,111,110,118,101,114,116,0 } };
static const struct { int32_t len; char d[10]; } s180 = { 9, { 108,105,102,101,115,116,101,97,108,0 } };
static const struct { int32_t len; char d[7]; } s181 = { 6, { 100,97,109,97,103,101,0 } };
if (tn_streq(t169, ((tn_str *)&s170)) || tn_streq(t169, ((tn_str *)&s171))) {
return 8377599;
} else
if (tn_streq(t169, ((tn_str *)&s172))) {
return 16742954;
} else
if (tn_streq(t169, ((tn_str *)&s173)) || tn_streq(t169, ((tn_str *)&s174))) {
return 16761421;
} else
if (tn_streq(t169, ((tn_str *)&s175)) || tn_streq(t169, ((tn_str *)&s176)) || tn_streq(t169, ((tn_str *)&s177))) {
return 7331962;
} else
if (tn_streq(t169, ((tn_str *)&s178)) || tn_streq(t169, ((tn_str *)&s179))) {
return 13073407;
} else
if (tn_streq(t169, ((tn_str *)&s180)) || tn_streq(t169, ((tn_str *)&s181))) {
return 16734792;
} else
if (1) {
return 6680515;
} else
__builtin_unreachable();
}
static void f__unit_composer(S_18_Solids * v0, tn_arr * v1, tn_arr * v2, int32_t v3, float v4, float v5) {
tn_str * v6;
float v7;
uint8_t v8;
uint8_t v9;
int32_t v10;
float v11;
float v12;
S_18_Frame v13;
int32_t v14;
float v15;
S_18_Frame v16;
float v17;
S_18_Frame v18;
int32_t v19;
tn_str * v20;
int32_t v21;
int32_t v22;
float v23;
int32_t v24;
int32_t v25;
float v26;
float v27;
float v28;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t182 = (int64_t)0;
if (__builtin_expect((uint64_t)t182 >= (uint64_t)v1->len, 0)) tn_panic(1, 50331677, t182, v1->len);
tn_str * t183 = ((tn_str * *)v1->p)[t182];
v6 = t183;
int32_t t184; if (__builtin_expect(__builtin_add_overflow(v3, 5, &t184), 0)) tn_panic(217, 50331678, 0, 0);
int64_t t185 = (int64_t)t184;
if (__builtin_expect((uint64_t)t185 >= (uint64_t)v2->len, 0)) tn_panic(1, 50331678, t185, v2->len);
float t186 = ((float *)v2->p)[t185];
v7 = t186;
int32_t t187; if (__builtin_expect(__builtin_add_overflow(v3, 6, &t187), 0)) tn_panic(217, 50331679, 0, 0);
int64_t t188 = (int64_t)t187;
if (__builtin_expect((uint64_t)t188 >= (uint64_t)v2->len, 0)) tn_panic(1, 50331679, t188, v2->len);
float t189 = ((float *)v2->p)[t188];
v8 = (t189 == (2.0f));
static const struct { int32_t len; char d[19]; } s190 = { 18, { 109,101,99,104,97,110,105,99,95,116,114,105,97,108,95,102,111,101,0 } };
uint8_t t191 = ((uint8_t)!tn_streq(v6, ((tn_str *)&s190)));
if (t191) {
static const struct { int32_t len; char d[20]; } s192 = { 19, { 109,101,99,104,97,110,105,99,95,116,114,105,97,108,95,97,108,108,121,0 } };
t191 = ((uint8_t)!tn_streq(v6, ((tn_str *)&s192)));
}
v9 = t191;
int32_t t193;
uint8_t t194 = v8;
switch (t194) {
case INT64_C(1):
{
t193 = 16734792;
break;
}
default: {
int32_t t195;
uint8_t t196 = v9;
switch (t196) {
case INT64_C(1):
{
t195 = 5219327;
break;
}
default: {
t195 = 6680515;
break;
}
}
t193 = t195;
break;
}
}
v10 = t193;
float t197;
static const struct { int32_t len; char d[5]; } s198 = { 4, { 119,111,108,102,0 } };
uint8_t t199 = ((uint8_t)tn_streq(v6, ((tn_str *)&s198)));
switch (t199) {
case INT64_C(1):
{
t197 = (0.5f);
break;
}
default: {
float t200;
uint8_t t201 = v9;
switch (t201) {
case INT64_C(1):
{
t200 = (0.78f);
break;
}
default: {
t200 = (0.7f);
break;
}
}
t197 = t200;
break;
}
}
v11 = t197;
float t202;
int32_t t203; if (__builtin_expect(__builtin_add_overflow(v3, 7, &t203), 0)) tn_panic(217, 50331683, 0, 0);
int64_t t204 = (int64_t)t203;
if (__builtin_expect((uint64_t)t204 >= (uint64_t)v2->len, 0)) tn_panic(1, 50331683, t204, v2->len);
float t205 = ((float *)v2->p)[t204];
uint8_t t206 = (t205 != (0.0f));
switch (t206) {
case INT64_C(1):
{
t202 = (0.28f);
break;
}
default: {
t202 = (1.0f);
break;
}
}
v12 = t202;
int64_t t207 = (int64_t)v3;
if (__builtin_expect((uint64_t)t207 >= (uint64_t)v2->len, 0)) tn_panic(1, 50331684, t207, v2->len);
float t208 = ((float *)v2->p)[t207];
int32_t t209; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t209), 0)) tn_panic(217, 50331684, 0, 0);
int64_t t210 = (int64_t)t209;
if (__builtin_expect((uint64_t)t210 >= (uint64_t)v2->len, 0)) tn_panic(1, 50331684, t210, v2->len);
float t211 = ((float *)v2->p)[t210];
int32_t t212; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t212), 0)) tn_panic(217, 50331684, 0, 0);
int64_t t213 = (int64_t)t212;
if (__builtin_expect((uint64_t)t213 >= (uint64_t)v2->len, 0)) tn_panic(1, 50331684, t213, v2->len);
float t214 = ((float *)v2->p)[t213];
S_vec3 t215 = f_shader_new_vec3_float_float_float(t208, t211, t214);
S_18_Frame t216 = f_at(t215);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t217 = f_enter(v0, t216);
v13 = t217;
static const struct { int32_t len; char d[6]; } s218 = { 5, { 116,111,119,101,114,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s218)))) {
S_vec3 t219 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t220 = f_shader_new_vec3_float_float_float((0.0f), (1.5f), (0.0f));
S_18_Paint t221 = f_paint(10259576, (0.0f), (1.0f), (0.15f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t219, t220, (0.72f), t221);
tn_side sv0; tn_side_enter(&sv0);
char *m222 = tn_mark();
{
for (v14 = 0; v14 < 6; v14++) { tn_release(m222);
v15 = ((((float)v14) * (3.1415927f)) / (3.0f));
float t224 = f_cos_solids(v15);
float t225 = f_sin_solids(v15);
S_vec3 t226 = f_shader_new_vec3_float_float_float(((0.6f) * t224), (1.62f), ((0.6f) * t225));
S_vec3 t227 = f_shader_new_vec3_float_float_float((0.32f), (0.3f), (0.32f));
S_18_Paint t228 = f_paint(10259576, (0.0f), (1.0f), (0.15f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_block(v0, t226, t227, t228, (- v15), (0.05f));
}
tn_release(m222);
}
tn_side_exit(&sv0);
} else {
S_vec3 t229 = f_shader_new_vec3_float_float_float((0.0f), (0.02f), (0.0f));
int32_t t230; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t230), 0)) tn_panic(217, 50331692, 0, 0);
int64_t t231 = (int64_t)t230;
if (__builtin_expect((uint64_t)t231 >= (uint64_t)v2->len, 0)) tn_panic(1, 50331692, t231, v2->len);
float t232 = ((float *)v2->p)[t231];
S_18_Paint t233 = f_paint(v10, (0.0f), v12, (0.5f));
int32_t t234; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t234), 0)) tn_panic(217, 50331692, 0, 0);
int64_t t235 = (int64_t)t234;
if (__builtin_expect((uint64_t)t235 >= (uint64_t)v2->len, 0)) tn_panic(1, 50331692, t235, v2->len);
float t236 = ((float *)v2->p)[t235];
tn_ks = ks; tn_ksd = 0;
f_robot(v0, t229, t232, t233, t236, v11);
S_vec3 t237 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
int32_t t238; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t238), 0)) tn_panic(217, 50331693, 0, 0);
int64_t t239 = (int64_t)t238;
if (__builtin_expect((uint64_t)t239 >= (uint64_t)v2->len, 0)) tn_panic(1, 50331693, t239, v2->len);
float t240 = ((float *)v2->p)[t239];
S_18_Frame t241 = f_sized(t237, t240, v11);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t242 = f_enter(v0, t241);
v16 = t242;
static const struct { int32_t len; char d[7]; } s243 = { 6, { 97,114,99,104,101,114,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s243)))) {
S_vec3 t244 = f_shader_new_vec3_float_float_float((0.5f), (0.8f), (0.22f));
S_vec3 t245 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
S_18_Paint t246 = f_paint(8014374, (0.0f), v12, (0.4f));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t244, t245, (0.36f), (0.03f), t246);
S_vec3 t247 = f_shader_new_vec3_float_float_float((0.5f), (0.8f), (0.0f));
S_vec3 t248 = f_shader_new_vec3_float_float_float((0.5f), (0.8f), (0.62f));
S_18_Paint t249 = f_glass(15986664, (0.0f), v12);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t247, t248, (0.02f), t249);
} else {
static const struct { int32_t len; char d[7]; } s250 = { 6, { 107,110,105,103,104,116,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s250)))) {
S_vec3 t251 = f_shader_new_vec3_float_float_float((0.5f), (1.1f), (0.24f));
S_vec3 t252 = f_shader_new_vec3_float_float_float((0.05f), (1.0f), (0.12f));
S_18_Paint t253 = f_paint(13621474, (0.0f), v12, (0.9f));
tn_ks = ks; tn_ksd = 0;
f_bar(v0, t251, t252, t253);
S_vec3 t254 = f_shader_new_vec3_float_float_float((0.5f), (0.66f), (0.24f));
S_vec3 t255 = f_shader_new_vec3_float_float_float((0.08f), (0.06f), (0.34f));
S_18_Paint t256 = f_paint(16761421, (0.1f), v12, (0.8f));
tn_ks = ks; tn_ksd = 0;
f_bar(v0, t254, t255, t256);
} else {
static const struct { int32_t len; char d[5]; } s257 = { 4, { 109,97,103,101,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s257)))) {
S_vec3 t258 = f_shader_new_vec3_float_float_float((0.5f), (0.1f), (0.2f));
S_vec3 t259 = f_shader_new_vec3_float_float_float((0.5f), (1.6f), (0.2f));
S_18_Paint t260 = f_glass(8014374, (0.0f), v12);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t258, t259, (0.035f), t260);
S_vec3 t261 = f_shader_new_vec3_float_float_float((0.5f), (1.7f), (0.2f));
S_18_Paint t262 = f_glass(13073407, (0.9f), v12);
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t261, (0.12f), t262);
}
}
}
v0->f1 = v16;
}
float t263;
static const struct { int32_t len; char d[6]; } s264 = { 5, { 116,111,119,101,114,0 } };
uint8_t t265 = ((uint8_t)tn_streq(v6, ((tn_str *)&s264)));
switch (t265) {
case INT64_C(1):
{
t263 = (2.1f);
break;
}
default: {
t263 = (v11 * (2.15f));
break;
}
}
v17 = t263;
S_vec3 t266 = f_shader_new_vec3_float_float_float((0.0f), v17, (0.0f));
S_18_Frame t267 = f_turned(t266, v5);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t268 = f_enter(v0, t267);
v18 = t268;
S_vec3 t269 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t270 = f_shader_new_vec3_float_float_float((0.9f), (0.11f), (0.03f));
S_18_Paint t271 = f_paint(2765372, (0.0f), (1.0f), (0.1f));
tn_ks = ks; tn_ksd = 0;
f_bar(v0, t269, t270, t271);
if ((v7 > (0.01f))) {
S_vec3 t272 = f_shader_new_vec3_float_float_float(((-0.43f) * ((1.0f) - v7)), (0.0f), (0.02f));
S_vec3 t273 = f_shader_new_vec3_float_float_float(((0.86f) * v7), (0.07f), (0.03f));
int32_t t274;
uint8_t t275 = v8;
switch (t275) {
case INT64_C(1):
{
t274 = 16734792;
break;
}
default: {
t274 = 6680515;
break;
}
}
S_18_Paint t276 = f_lit(t274, (0.7f));
tn_ks = ks; tn_ksd = 0;
f_bar(v0, t272, t273, t276);
}
v0->f1 = v18;
int32_t t277 = v1->len;
int32_t t278 = t277;
tn_side sv1; tn_side_enter(&sv1);
char *m279 = tn_mark();
{
for (v19 = 1; v19 < t278; v19++) { tn_release(m279);
int64_t t281 = (int64_t)v19;
if (__builtin_expect((uint64_t)t281 >= (uint64_t)v1->len, 0)) tn_panic(1, 50331715, t281, v1->len);
tn_str * t282 = ((tn_str * *)v1->p)[t281];
v20 = t282;
int32_t t283 = f__colour_composer(v20);
v21 = t283;
static const struct { int32_t len; char d[7]; } s284 = { 6, { 115,104,105,101,108,100,0 } };
uint8_t t285 = ((uint8_t)tn_streq(v20, ((tn_str *)&s284)));
if (!t285) {
static const struct { int32_t len; char d[8]; } s286 = { 7, { 112,114,111,116,101,99,116,0 } };
t285 = ((uint8_t)tn_streq(v20, ((tn_str *)&s286)));
}
if (t285) {
S_vec3 t287 = f_shader_new_vec3_float_float_float((0.0f), (v17 * (0.45f)), (0.0f));
S_vec3 t288 = f_shader_new_vec3_float_float_float((0.62f), (v17 * (0.56f)), (0.62f));
S_18_Paint t289 = f_paint(v21, (0.25f), (0.3f), (1.0f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_ellipsoid(v0, t287, t288, t289);
} else {
static const struct { int32_t len; char d[5]; } s290 = { 4, { 115,108,111,119,0 } };
if (((uint8_t)tn_streq(v20, ((tn_str *)&s290)))) {
tn_side sv2; tn_side_enter(&sv2);
char *m291 = tn_mark();
{
for (v22 = 0; v22 < 5; v22++) { tn_release(m291);
v23 = ((((float)v22) * (1.257f)) + (0.4f));
float t293 = f_cos_solids(v23);
float t294 = f_sin_solids(v23);
S_vec3 t295 = f_shader_new_vec3_float_float_float(((0.34f) * t293), (0.0f), ((0.34f) * t294));
float t296 = f_cos_solids(v23);
float t297 = f_sin_solids(v23);
S_vec3 t298 = f_shader_new_vec3_float_float_float(((0.5f) * t296), ((0.34f) + ((0.08f) * ((float)(v22 % 3)))), ((0.5f) * t297));
S_18_Paint t299 = f_paint(v21, (0.35f), (1.0f), (0.9f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_crystal(v0, t295, t298, (0.09f), t299);
}
tn_release(m291);
}
tn_side_exit(&sv2);
} else {
static const struct { int32_t len; char d[5]; } s300 = { 4, { 114,111,111,116,0 } };
if (((uint8_t)tn_streq(v20, ((tn_str *)&s300)))) {
tn_side sv3; tn_side_enter(&sv3);
char *m301 = tn_mark();
{
for (v24 = 0; v24 < 3; v24++) { tn_release(m301);
S_vec3 t303 = f_shader_new_vec3_float_float_float((0.0f), ((0.12f) + ((0.14f) * ((float)v24))), (0.0f));
S_vec3 t304 = f_shader_new_vec3_float_float_float(((0.2f) * ((float)(v24 - 1))), (1.0f), (0.15f));
S_18_Paint t305 = f_lit(v21, (0.3f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_ring_solids(v0, t303, t304, ((0.38f) - ((0.03f) * ((float)v24))), (0.04f), t305);
}
tn_release(m301);
}
tn_side_exit(&sv3);
} else {
tn_side sv4; tn_side_enter(&sv4);
char *m306 = tn_mark();
{
for (v25 = 0; v25 < 6; v25++) { tn_release(m306);
float t308 = f_rest(((v4 * (0.8f)) + (((float)v25) * (0.167f))), (1.0f));
v26 = t308;
v27 = (((((float)v25) * (2.4f)) + ((float)(v19 - 1))) + v4);
float t309;
static const struct { int32_t len; char d[5]; } s310 = { 4, { 115,116,117,110,0 } };
uint8_t t311 = ((uint8_t)tn_streq(v20, ((tn_str *)&s310)));
switch (t311) {
case INT64_C(1):
{
t309 = (v17 - (0.28f));
break;
}
default: {
t309 = ((0.2f) + ((v26 * v17) * (0.8f)));
break;
}
}
v28 = t309;
float t312 = f_cos_solids(v27);
float t313 = f_sin_solids(v27);
S_vec3 t314 = f_shader_new_vec3_float_float_float(((0.42f) * t312), v28, ((0.42f) * t313));
float t315;
static const struct { int32_t len; char d[5]; } s316 = { 4, { 115,116,117,110,0 } };
uint8_t t317 = ((uint8_t)tn_streq(v20, ((tn_str *)&s316)));
switch (t317) {
case INT64_C(1):
{
t315 = (0.07f);
break;
}
default: {
t315 = ((0.09f) * ((1.0f) - ((0.6f) * v26)));
break;
}
}
S_18_Paint t318 = f_lit(v21, (0.9f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_ball(v0, t314, t315, t318);
}
tn_release(m306);
}
tn_side_exit(&sv4);
}
}
}
}
tn_release(m279);
}
tn_side_exit(&sv1);
v0->f1 = v13;
}
static void f_picture_composer(S_18_Solids * v0, float v1, float v2, tn_str * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_str * v7, S_2_DemosBurst v8, S_2_DemosBurst v9) {
tn_arr * v10;
int32_t v11;
S_2_DemosBurst v12;
float v13;
S_18_Frame v14;
float v15;
float v16;
float v17;
float v18;
S_18_Frame v19;
int32_t v20;
int32_t v21;
S_vec3 v22;
float v23;
float v24;
int32_t v25;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[2]; } s319 = { 1, { 10,0 } };
tn_arr * t320 = tn_split(v3, ((tn_str *)&s319), 50331743);
v10 = t320;
{
for (v11 = 0; v11 < 2; v11++) { 
S_2_DemosBurst t322;
uint8_t t323 = (v11 == 0);
switch (t323) {
case INT64_C(1):
{
t322 = v8;
break;
}
default: {
t322 = v9;
break;
}
}
v12 = t322;
float t324;
uint8_t t325 = (v11 != 0);
switch (t325) {
case INT64_C(1):
{
t324 = (3.6f);
break;
}
default: {
t324 = (- (3.6f));
break;
}
}
v13 = t324;
S_vec3 t326 = f_shader_new_vec3_float_float_float((-1.0f), (0.0f), v13);
S_18_Frame t327 = f_at(t326);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t328 = f_enter(v0, t327);
v14 = t328;
S_vec3 t329 = f_shader_new_vec3_float_float_float((1.0f), (0.03f), (0.0f));
S_vec3 t330 = f_shader_new_vec3_float_float_float((13.0f), (0.06f), (6.6f));
int32_t t331;
uint8_t t332 = (v11 != 0);
switch (t332) {
case INT64_C(1):
{
t331 = 3231818;
break;
}
default: {
t331 = 4867648;
break;
}
}
S_18_Paint t333 = f_paint(t331, (0.0f), (1.0f), (0.1f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t329, t330, t333, (0.0f), (0.02f));
tn_arr * t334 = tn_arr_new(2, 4, 50331749);
((float *)t334->p)[0] = (-3.3f);
((float *)t334->p)[1] = (3.3f);
tn_arr * t335 = f_each(t334);
tn_arr * t336 = t335;
tn_side sv0; tn_side_enter(&sv0);
char *m337 = tn_mark();
for (int64_t it336 = 0; it336 < t336->len; it336++) { tn_release(m337);
v15 = ((float *)t336->p)[it336];
v16 = v15;
S_vec3 t339 = f_shader_new_vec3_float_float_float((1.0f), (0.07f), v16);
S_vec3 t340 = f_shader_new_vec3_float_float_float((13.0f), (0.05f), (0.06f));
int32_t t341;
uint8_t t342 = (v11 != 0);
switch (t342) {
case INT64_C(1):
{
t341 = 6680515;
break;
}
default: {
t341 = 10985362;
break;
}
}
float t343;
uint8_t t344 = (v11 != 0);
switch (t344) {
case INT64_C(1):
{
t343 = (0.7f);
break;
}
default: {
t343 = (0.1f);
break;
}
}
S_18_Paint t345 = f_lit(t341, t343);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_bar(v0, t339, t340, t345);
}
tn_release(m337);
tn_side_exit(&sv0);
tn_arr * t346 = tn_arr_new(2, 4, 50331753);
((float *)t346->p)[0] = (-5.5f);
((float *)t346->p)[1] = (7.5f);
tn_arr * t347 = f_each(t346);
tn_arr * t348 = t347;
tn_side sv1; tn_side_enter(&sv1);
char *m349 = tn_mark();
for (int64_t it348 = 0; it348 < t348->len; it348++) { tn_release(m349);
v17 = ((float *)t348->p)[it348];
v18 = v17;
S_vec3 t351 = f_shader_new_vec3_float_float_float(v18, (0.07f), (0.0f));
S_vec3 t352 = f_shader_new_vec3_float_float_float((0.06f), (0.05f), (6.6f));
int32_t t353;
uint8_t t354 = (v11 != 0);
switch (t354) {
case INT64_C(1):
{
t353 = 6680515;
break;
}
default: {
t353 = 10985362;
break;
}
}
float t355;
uint8_t t356 = (v11 != 0);
switch (t356) {
case INT64_C(1):
{
t355 = (0.7f);
break;
}
default: {
t355 = (0.1f);
break;
}
}
S_18_Paint t357 = f_lit(t353, t355);
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_bar(v0, t351, t352, t357);
}
tn_release(m349);
tn_side_exit(&sv1);
S_vec3 t358 = f_shader_new_vec3_float_float_float((0.0f), (0.06f), (-0.6f));
S_18_Frame t359 = f_at(t358);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t360 = f_enter(v0, t359);
v19 = t360;
int32_t t361;
uint8_t t362 = (v11 == 0);
switch (t362) {
case INT64_C(1):
{
t361 = 0;
break;
}
default: {
int64_t t363 = (int64_t)0;
if (__builtin_expect((uint64_t)t363 >= (uint64_t)v6->len, 0)) tn_panic(1, 50331758, t363, v6->len);
int32_t t364 = ((int32_t *)v6->p)[t363];
t361 = t364;
break;
}
}
int32_t t365;
uint8_t t366 = (v11 == 0);
switch (t366) {
case INT64_C(1):
{
int64_t t367 = (int64_t)0;
if (__builtin_expect((uint64_t)t367 >= (uint64_t)v6->len, 0)) tn_panic(1, 50331758, t367, v6->len);
int32_t t368 = ((int32_t *)v6->p)[t367];
t365 = t368;
break;
}
default: {
int32_t t369 = v4->len;
t365 = (t369 / 8);
break;
}
}
int32_t t370 = t365;
tn_side sv2; tn_side_enter(&sv2);
char *m371 = tn_mark();
{
for (v20 = t361; v20 < t370; v20++) { tn_release(m371);
int64_t t373 = (int64_t)v20;
if (__builtin_expect((uint64_t)t373 >= (uint64_t)v10->len, 0)) tn_panic(1, 50331759, t373, v10->len);
tn_str * t374 = ((tn_str * *)v10->p)[t373];
static const struct { int32_t len; char d[2]; } s375 = { 1, { 32,0 } };
tn_arr * t376 = tn_split(t374, ((tn_str *)&s375), 50331759);
int32_t t377; if (__builtin_expect(__builtin_mul_overflow(v20, 8, &t377), 0)) tn_panic(217, 50331759, 0, 0);
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f__unit_composer(v0, t376, v4, t377, v1, v2);
}
tn_release(m371);
}
tn_side_exit(&sv2);
int32_t t378;
uint8_t t379 = (v11 == 0);
switch (t379) {
case INT64_C(1):
{
t378 = 0;
break;
}
default: {
int64_t t380 = (int64_t)1;
if (__builtin_expect((uint64_t)t380 >= (uint64_t)v6->len, 0)) tn_panic(1, 50331761, t380, v6->len);
int32_t t381 = ((int32_t *)v6->p)[t380];
t378 = t381;
break;
}
}
int32_t t382;
uint8_t t383 = (v11 == 0);
switch (t383) {
case INT64_C(1):
{
int64_t t384 = (int64_t)1;
if (__builtin_expect((uint64_t)t384 >= (uint64_t)v6->len, 0)) tn_panic(1, 50331761, t384, v6->len);
int32_t t385 = ((int32_t *)v6->p)[t384];
t382 = t385;
break;
}
default: {
int32_t t386 = v5->len;
t382 = (t386 / 3);
break;
}
}
int32_t t387 = t382;
tn_side sv3; tn_side_enter(&sv3);
char *m388 = tn_mark();
{
for (v21 = t378; v21 < t387; v21++) { tn_release(m388);
int32_t t390; if (__builtin_expect(__builtin_mul_overflow(v21, 3, &t390), 0)) tn_panic(217, 50331762, 0, 0);
int64_t t391 = (int64_t)t390;
if (__builtin_expect((uint64_t)t391 >= (uint64_t)v5->len, 0)) tn_panic(1, 50331762, t391, v5->len);
float t392 = ((float *)v5->p)[t391];
int32_t t393; if (__builtin_expect(__builtin_mul_overflow(v21, 3, &t393), 0)) tn_panic(217, 50331762, 0, 0);
int32_t t394; if (__builtin_expect(__builtin_add_overflow(t393, 1, &t394), 0)) tn_panic(217, 50331762, 0, 0);
int64_t t395 = (int64_t)t394;
if (__builtin_expect((uint64_t)t395 >= (uint64_t)v5->len, 0)) tn_panic(1, 50331762, t395, v5->len);
float t396 = ((float *)v5->p)[t395];
float t397 = tn_max_f32((0.9f), t396);
int32_t t398; if (__builtin_expect(__builtin_mul_overflow(v21, 3, &t398), 0)) tn_panic(217, 50331762, 0, 0);
int32_t t399; if (__builtin_expect(__builtin_add_overflow(t398, 2, &t399), 0)) tn_panic(217, 50331762, 0, 0);
int64_t t400 = (int64_t)t399;
if (__builtin_expect((uint64_t)t400 >= (uint64_t)v5->len, 0)) tn_panic(1, 50331762, t400, v5->len);
float t401 = ((float *)v5->p)[t400];
S_vec3 t402 = f_shader_new_vec3_float_float_float(t392, t397, t401);
S_18_Paint t403 = f_lit(16761421, (0.9f));
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_ball(v0, t402, (0.08f), t403);
}
tn_release(m388);
}
tn_side_exit(&sv3);
float t404 = v12.f3;
if ((t404 >= (0.0f))) {
float t405 = v12.f0;
float t406 = v12.f1;
float t407 = v12.f2;
S_vec3 t408 = f_shader_new_vec3_float_float_float(t405, t406, t407);
v22 = t408;
float t409 = v12.f3;
v23 = (t409 / (0.9f));
float t410 = v12.f4;
float t411 = sqrtf(v23);
float t412 = tn_max_f32((0.1f), (t410 * t411));
v24 = t412;
int32_t t413 = f__colour_composer(v7);
v25 = t413;
S_vec3 t414 = f_shader_new_vec3_float_float_float((0.0f), (0.08f), (0.0f));
S_vec3 t415 = f_shader_add_vec3_vec3(v22, t414);
S_vec3 t416 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_18_Paint t417 = f_glass(v25, (0.9f), ((1.0f) - ((0.8f) * v23)));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t415, t416, v24, ((0.05f) * ((1.2f) - v23)), t417);
static const struct { int32_t len; char d[7]; } s418 = { 6, { 100,97,109,97,103,101,0 } };
if (((uint8_t)tn_streq(v7, ((tn_str *)&s418)))) {
S_vec3 t419 = f_shader_new_vec3_float_float_float((0.0f), (0.4f), (0.0f));
S_vec3 t420 = f_shader_add_vec3_vec3(v22, t419);
S_18_Paint t421 = f_glass(v25, (0.9f), ((0.5f) * ((1.0f) - v23)));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t420, ((0.2f) + (v24 * (0.45f))), t421);
}
}
v0->f1 = v14;
}

}

}
static inline S_vec3 f__gate(uint8_t v0) {
S_vec3 t422;
uint8_t t423 = v0;
switch (t423) {
case INT64_C(1):
{
S_vec3 t424 = f_shader_new_vec3_float_float_float((1.6f), (0.0f), (0.0f));
t422 = t424;
break;
}
default: {
S_vec3 t425 = f_shader_new_vec3_float_float_float((-3.7f), (0.0f), (-2.5f));
t422 = t425;
break;
}
}
return t422;
}
static void f_picture_fold(S_18_Solids * v0, double v1, uint8_t v2, uint8_t v3, uint8_t v4, uint8_t v5, int32_t v6, float v7, float v8) {
S_18_Paint v9;
int32_t v10;
float v11;
int32_t v12;
float v13;
float v14;
float v15;
float v16;
float v17;
float v18;
float v19;
float v20;
float v21;
S_18_Frame v22;
int32_t v23;
float v24;
S_vec3 v25;
S_vec3 v26;
S_vec3 v27;
float v28;
float v29;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t426;
uint8_t t427 = v2;
switch (t427) {
case INT64_C(1):
{
t426 = 6680515;
break;
}
default: {
t426 = 16744815;
break;
}
}
S_18_Paint t428 = f_lit(t426, (0.7f));
v9 = t428;
{
for (v10 = 0; v10 < 2; v10++) { 
float t430;
uint8_t t431 = (v10 != 0);
switch (t431) {
case INT64_C(1):
{
t430 = (3.9f);
break;
}
default: {
t430 = (-3.7f);
break;
}
}
v11 = t430;
int32_t t432;
uint8_t t433 = (v10 != 0);
switch (t433) {
case INT64_C(1):
{
t432 = 11639551;
break;
}
default: {
t432 = 7649279;
break;
}
}
v12 = t432;
float t434;
uint8_t t435 = (v10 != 0);
if (t435) {
t435 = (!v3);
}
uint8_t t436 = t435;
switch (t436) {
case INT64_C(1):
{
t434 = (0.22f);
break;
}
default: {
t434 = (1.0f);
break;
}
}
v13 = t434;
S_vec3 t437 = f_shader_new_vec3_float_float_float(v11, (0.1f), (0.0f));
S_vec3 t438 = f_shader_new_vec3_float_float_float((5.6f), (0.2f), (6.4f));
int32_t t439;
uint8_t t440 = (v10 != 0);
switch (t440) {
case INT64_C(1):
{
t439 = 4867192;
break;
}
default: {
t439 = 3496058;
break;
}
}
S_18_Paint t441 = f_glass(t439, (0.0f), v13);
tn_ks = ks; tn_ksd = 0;
f_block(v0, t437, t438, t441, (0.0f), (0.06f));
tn_arr * t442 = tn_arr_new(2, 4, 67108882);
((float *)t442->p)[0] = (-2.5f);
((float *)t442->p)[1] = (2.5f);
tn_arr * t443 = f_each(t442);
tn_arr * t444 = t443;
tn_side sv0; tn_side_enter(&sv0);
char *m445 = tn_mark();
for (int64_t it444 = 0; it444 < t444->len; it444++) { tn_release(m445);
v14 = ((float *)t444->p)[it444];
v15 = v14;
tn_arr * t447 = tn_arr_new(2, 4, 67108884);
((float *)t447->p)[0] = (-2.9f);
((float *)t447->p)[1] = (2.9f);
tn_arr * t448 = f_each(t447);
tn_arr * t449 = t448;
tn_side sv1; tn_side_enter(&sv1);
char *m450 = tn_mark();
for (int64_t it449 = 0; it449 < t449->len; it449++) { tn_release(m450);
v16 = ((float *)t449->p)[it449];
v17 = v16;
S_vec3 t452 = f_shader_new_vec3_float_float_float((v11 + v15), (0.2f), v17);
S_vec3 t453 = f_shader_new_vec3_float_float_float((v11 + v15), (2.7f), v17);
S_18_Paint t454 = f_glass(9277593, (0.0f), v13);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t452, t453, (0.2f), t454);
S_vec3 t455 = f_shader_new_vec3_float_float_float((v11 + v15), (2.8f), v17);
S_vec3 t456 = f_shader_new_vec3_float_float_float((0.6f), (0.22f), (0.6f));
S_18_Paint t457 = f_glass(v12, (0.1f), v13);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t455, t456, t457);
}
tn_release(m450);
tn_side_exit(&sv1);
}
tn_release(m445);
tn_side_exit(&sv0);
tn_arr * t458 = tn_arr_new(3, 4, 67108890);
((float *)t458->p)[0] = (-1.6f);
((float *)t458->p)[1] = (0.0f);
((float *)t458->p)[2] = (1.6f);
tn_arr * t459 = f_each(t458);
tn_arr * t460 = t459;
tn_side sv2; tn_side_enter(&sv2);
char *m461 = tn_mark();
for (int64_t it460 = 0; it460 < t460->len; it460++) { tn_release(m461);
v18 = ((float *)t460->p)[it460];
v19 = v18;
S_vec3 t463 = f_shader_new_vec3_float_float_float(v11, (0.215f), v19);
S_vec3 t464 = f_shader_new_vec3_float_float_float((5.2f), (0.03f), (0.05f));
S_18_Paint t465 = f_glass(v12, (0.3f), v13);
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_bar(v0, t463, t464, t465);
}
tn_release(m461);
tn_side_exit(&sv2);
tn_arr * t466 = tn_arr_new(3, 4, 67108894);
((float *)t466->p)[0] = (-1.6f);
((float *)t466->p)[1] = (0.0f);
((float *)t466->p)[2] = (1.6f);
tn_arr * t467 = f_each(t466);
tn_arr * t468 = t467;
tn_side sv3; tn_side_enter(&sv3);
char *m469 = tn_mark();
for (int64_t it468 = 0; it468 < t468->len; it468++) { tn_release(m469);
v20 = ((float *)t468->p)[it468];
v21 = v20;
S_vec3 t471 = f_shader_new_vec3_float_float_float((v11 + v21), (0.215f), (0.0f));
S_vec3 t472 = f_shader_new_vec3_float_float_float((0.05f), (0.03f), (6.0f));
S_18_Paint t473 = f_glass(v12, (0.3f), v13);
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_bar(v0, t471, t472, t473);
}
tn_release(m469);
tn_side_exit(&sv3);
S_vec3 t474 = f__gate((v10 != 0));
float t475;
uint8_t t476 = (v10 != 0);
switch (t476) {
case INT64_C(1):
{
t475 = ((3.1415927f) / (2.0f));
break;
}
default: {
t475 = (0.0f);
break;
}
}
S_18_Frame t477 = f_turned(t474, t475);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t478 = f_enter(v0, t477);
v22 = t478;
S_vec3 t479 = f_shader_new_vec3_float_float_float((0.0f), (1.75f), (0.0f));
S_vec3 t480 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
S_18_Paint t481 = f_paint(v12, (0.15f), v13, (0.7f));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t479, t480, (1.55f), (0.15f), t481);
S_vec3 t482 = f_shader_new_vec3_float_float_float((0.0f), (1.75f), (0.0f));
S_vec3 t483 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
int32_t t484 = v9.f0;
S_18_Paint t485 = f_glass(t484, (0.8f), v13);
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t482, t483, (1.36f), (0.06f), t485);
S_vec3 t486 = f_shader_new_vec3_float_float_float((0.0f), (1.75f), (-0.015f));
S_vec3 t487 = f_shader_new_vec3_float_float_float((0.0f), (1.75f), (0.015f));
int32_t t488;
uint8_t t489 = v2;
switch (t489) {
case INT64_C(1):
{
t488 = 6680515;
break;
}
default: {
t488 = 16744815;
break;
}
}
float t490;
uint8_t t491 = v2;
switch (t491) {
case INT64_C(1):
{
t490 = (0.3f);
break;
}
default: {
t490 = (0.7f);
break;
}
}
S_18_Paint t492 = f_paint(t488, (0.35f), t490, (0.9f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t486, t487, (1.34f), t492);
if (v2) {
tn_side sv4; tn_side_enter(&sv4);
char *m493 = tn_mark();
{
for (v23 = 0; v23 < 3; v23++) { tn_release(m493);
S_vec3 t495 = f_shader_new_vec3_float_float_float((0.0f), (1.75f), (0.02f));
S_vec3 t496 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
float t497 = f_beat(v1, (0.5f));
S_18_Paint t498 = f_glass(15922943, (0.8f), (0.5f));
tn_ks = (ks ? ks : &sv4); tn_ksd = 0;
f_ring_solids(v0, t495, t496, ((0.15f) + ((((float)v23) + t497) * (0.4f))), (0.02f), t498);
}
tn_release(m493);
}
tn_side_exit(&sv4);
}
v0->f1 = v22;
}

}

v24 = ((1.0f) - (((float)v6) / (20.0f)));
S_vec3 t499 = f__gate(v4);
v25 = t499;
S_vec3 t500;
uint8_t t501 = v4;
switch (t501) {
case INT64_C(1):
{
S_vec3 t502 = f_shader_new_vec3_float_float_float((4.4f), (0.0f), (0.0f));
t500 = t502;
break;
}
default: {
S_vec3 t503 = f_shader_new_vec3_float_float_float((-3.7f), (0.0f), (0.6f));
t500 = t503;
break;
}
}
v26 = t500;
float t504 = v25.f0;
float t505 = v26.f0;
float t506 = v25.f0;
float t507 = v25.f2;
float t508 = v26.f2;
float t509 = v25.f2;
S_vec3 t510 = f_shader_new_vec3_float_float_float((t504 + ((t505 - t506) * v24)), (0.2f), (t507 + ((t508 - t509) * v24)));
v27 = t510;
S_18_Paint t511 = f_plain(16761960);
float t512;
uint8_t t513 = (v6 != 0);
switch (t513) {
case INT64_C(1):
{
t512 = (((float)v6) * (0.6f));
break;
}
default: {
t512 = (0.0f);
break;
}
}
tn_ks = ks; tn_ksd = 0;
f_robot(v0, v27, (f_atan2f(v7, v8)), t511, t512, (1.05f));
if (v5) {
float t514 = v27.f0;
float t515 = v27.f2;
S_vec3 t516 = f_shader_new_vec3_float_float_float(t514, (0.25f), t515);
S_vec3 t517 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_18_Paint t518 = f_lit(16744815, (0.9f));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t516, t517, (0.85f), (0.05f), t518);
S_0globals * t519 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t520 = t519->f0;
tn_arr * t521 = t520;
tn_side sv5; tn_side_enter(&sv5);
char *m522 = tn_mark();
for (int64_t it521 = 0; it521 < t521->len; it521++) { tn_release(m522);
v28 = ((float *)t521->p)[it521];
v29 = v28;
float t524 = v27.f0;
float t525 = v27.f2;
S_vec3 t526 = f_shader_new_vec3_float_float_float((t524 - ((0.28f) * v29)), (2.45f), t525);
float t527 = v27.f0;
float t528 = v27.f2;
S_vec3 t529 = f_shader_new_vec3_float_float_float((t527 + ((0.28f) * v29)), (3.0f), t528);
S_18_Paint t530 = f_lit(16744815, (0.9f));
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_rod(v0, t526, t529, (0.06f), t530);
}
tn_release(m522);
tn_side_exit(&sv5);
}
float t531 = v27.f0;
float t532 = v27.f2;
S_vec3 t533 = f_shader_new_vec3_float_float_float((t531 + (v7 * (0.8f))), (0.3f), (t532 + (v8 * (0.8f))));
float t534 = v27.f0;
float t535 = v27.f2;
S_vec3 t536 = f_shader_new_vec3_float_float_float((t534 + (v7 * (1.9f))), (0.3f), (t535 + (v8 * (1.9f))));
S_18_Paint t537 = f_lit(16761960, (0.7f));
tn_ks = ks; tn_ksd = 0;
f_arrow(v0, t533, t536, (0.06f), t537);
}
static void f_picture_forensics(S_18_Solids * v0, float v1, float v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7) {
float v8;
float v9;
float v10;
S_vec3 v11;
S_vec3 v12;
int32_t v13;
float v14;
S_vec3 v15;
S_vec3 v16;
int32_t v17;
int32_t v18;
float v19;
int32_t v20;
int32_t v21;
float v22;
S_vec3 v23;
int32_t v24;
int32_t v25;
int32_t v26;
uint8_t v27;
uint8_t v28;
float v29;
float v30;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t538;
int32_t t539; if (__builtin_expect(__builtin_add_overflow(v3, v4, &t539), 0)) tn_panic(217, 83886089, 0, 0);
uint8_t t540 = (t539 != 0);
switch (t540) {
case INT64_C(1):
{
float t541 = f_clamp_f32_(((v2 - (0.5f)) * (0.7f)), (-0.3f), (0.3f));
t538 = t541;
break;
}
default: {
t538 = (0.0f);
break;
}
}
v8 = t538;
v9 = (3.9f);
v10 = (2.3f);
S_vec3 t542 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (-0.6f));
S_vec3 t543 = f_shader_new_vec3_float_float_float((0.0f), (0.25f), (-0.6f));
S_18_Paint t544 = f_plain(5005176);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t542, t543, (1.1f), t544);
S_vec3 t545 = f_shader_new_vec3_float_float_float((0.0f), (0.25f), (-0.6f));
S_vec3 t546 = f_shader_new_vec3_float_float_float((0.0f), v9, (-0.6f));
S_18_Paint t547 = f_paint(15773760, (0.0f), (1.0f), (0.8f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t545, t546, (0.12f), t547);
S_vec3 t548 = f_shader_new_vec3_float_float_float((0.0f), (v9 + (0.12f)), (-0.6f));
S_18_Paint t549 = f_paint(15773760, (0.1f), (1.0f), (0.8f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t548, (0.22f), t549);
float t550 = f_cos_solids(v8);
float t551 = f_sin_solids(v8);
S_vec3 t552 = f_shader_new_vec3_float_float_float(t550, t551, (0.0f));
v11 = t552;
S_vec3 t553 = f_shader_new_vec3_float_float_float((0.0f), v9, (-0.6f));
v12 = t553;
S_vec3 t554 = f_shader_mul_vec3_float(v11, v10);
S_vec3 t555 = f_shader_sub_vec3_vec3(v12, t554);
S_vec3 t556 = f_shader_mul_vec3_float(v11, v10);
S_vec3 t557 = f_shader_add_vec3_vec3(v12, t556);
S_18_Paint t558 = f_paint(15773760, (0.0f), (1.0f), (0.8f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t555, t557, (0.08f), t558);
tn_side sv0; tn_side_enter(&sv0);
char *m559 = tn_mark();
{
for (v13 = 0; v13 < 2; v13++) { tn_release(m559);
float t561;
uint8_t t562 = (v13 != 0);
switch (t562) {
case INT64_C(1):
{
t561 = (1.0f);
break;
}
default: {
t561 = (-1.0f);
break;
}
}
v14 = t561;
S_vec3 t563 = f_shader_mul_vec3_float(v11, (v14 * v10));
S_vec3 t564 = f_shader_add_vec3_vec3(v12, t563);
v15 = t564;
float t565 = v15.f0;
float t566 = v15.f1;
float t567 = v15.f2;
S_vec3 t568 = f_shader_new_vec3_float_float_float(t565, (t566 - (2.1f)), t567);
v16 = t568;
int32_t t569;
uint8_t t570 = (v13 != 0);
switch (t570) {
case INT64_C(1):
{
t569 = 6680515;
break;
}
default: {
t569 = 16744815;
break;
}
}
v17 = t569;
tn_side sv1; tn_side_enter(&sv1);
char *m571 = tn_mark();
{
for (v18 = 0; v18 < 3; v18++) { tn_release(m571);
v19 = ((((float)v18) * (2.094f)) + (0.5f));
float t573 = v16.f0;
float t574 = f_cos_solids(v19);
float t575 = v16.f1;
float t576 = v16.f2;
float t577 = f_sin_solids(v19);
S_vec3 t578 = f_shader_new_vec3_float_float_float((t573 + ((0.82f) * t574)), t575, (t576 + ((0.82f) * t577)));
S_18_Paint t579 = f_plain(15773760);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, v15, t578, (0.018f), t579);
}
tn_release(m571);
}
tn_side_exit(&sv1);
float t580 = v16.f0;
float t581 = v16.f1;
float t582 = v16.f2;
S_vec3 t583 = f_shader_new_vec3_float_float_float(t580, (t581 - (0.08f)), t582);
float t584 = v16.f0;
float t585 = v16.f1;
float t586 = v16.f2;
S_vec3 t587 = f_shader_new_vec3_float_float_float(t584, t585, t586);
S_18_Paint t588 = f_paint(15773760, (0.0f), (1.0f), (0.8f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t583, t587, (0.9f), t588);
int32_t t589;
uint8_t t590 = (v13 != 0);
switch (t590) {
case INT64_C(1):
{
t589 = v4;
break;
}
default: {
t589 = v3;
break;
}
}
v20 = t589;
int32_t t591 = v20;
tn_side sv2; tn_side_enter(&sv2);
char *m592 = tn_mark();
{
for (v21 = 0; v21 < t591; v21++) { tn_release(m592);
v22 = ((((float)v21) * (2.094f)) + (1.57f));
float t594 = v16.f0;
float t595 = f_cos_solids(v22);
float t596 = v16.f1;
float t597 = v16.f2;
float t598 = f_sin_solids(v22);
S_vec3 t599 = f_shader_new_vec3_float_float_float((t594 + ((0.4f) * t595)), t596, (t597 + ((0.4f) * t598)));
v23 = t599;
float t600 = v23.f0;
float t601 = v23.f1;
float t602 = v23.f2;
S_vec3 t603 = f_shader_new_vec3_float_float_float(t600, (t601 + (0.42f)), t602);
S_18_Paint t604 = f_paint(v17, (0.2f), (1.0f), (0.7f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, v23, t603, (0.24f), t604);
float t605 = v23.f0;
float t606 = v23.f1;
float t607 = v23.f2;
S_vec3 t608 = f_shader_new_vec3_float_float_float(t605, (t606 + (0.5f)), t607);
S_18_Paint t609 = f_paint(v17, (0.2f), (1.0f), (0.7f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ball(v0, t608, (0.1f), t609);
}
tn_release(m592);
}
tn_side_exit(&sv2);
int32_t t610;
uint8_t t611 = (v13 != 0);
switch (t611) {
case INT64_C(1):
{
t610 = v6;
break;
}
default: {
t610 = v5;
break;
}
}
v24 = t610;
int32_t t612;
uint8_t t613 = (v24 != 0);
switch (t613) {
case INT64_C(1):
{
int32_t t614; if (__builtin_expect(__builtin_sub_overflow(v24, 1, &t614), 0)) tn_panic(217, 83886117, 0, 0);
t612 = (t614 % 3);
break;
}
default: {
t612 = (-1);
break;
}
}
v25 = t612;
tn_side sv3; tn_side_enter(&sv3);
char *m615 = tn_mark();
{
for (v26 = 0; v26 < 3; v26++) { tn_release(m615);
uint8_t t617 = (v7 == v13);
if (t617) {
t617 = (v26 == v25);
}
v27 = t617;
v28 = (v26 < v24);
v29 = (v14 * ((3.9f) + ((1.15f) * ((float)v26))));
float t618;
uint8_t t619 = v27;
switch (t619) {
case INT64_C(1):
{
t618 = (0.9f);
break;
}
default: {
t618 = (0.0f);
break;
}
}
v30 = (((0.6f) + ((0.35f) * ((float)v26))) + t618);
S_vec3 t620 = f_shader_new_vec3_float_float_float(v29, (0.0f), v30);
int32_t t621;
uint8_t t622 = v28;
switch (t622) {
case INT64_C(1):
{
t621 = v17;
break;
}
default: {
t621 = 9875145;
break;
}
}
float t623;
uint8_t t624 = v27;
switch (t624) {
case INT64_C(1):
{
t623 = (0.3f);
break;
}
default: {
t623 = (0.0f);
break;
}
}
S_18_Paint t625 = f_lit(t621, t623);
float t626;
uint8_t t627 = v27;
switch (t627) {
case INT64_C(1):
{
t626 = (v1 * (8.0f));
break;
}
default: {
t626 = (0.0f);
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_robot(v0, t620, ((- v14) * (0.5f)), t625, t626, (0.95f));
if (v27) {
S_vec3 t628 = f_shader_new_vec3_float_float_float(v29, (2.15f), v30);
S_vec3 t629 = f_shader_new_vec3_float_float_float(v29, (2.65f), v30);
S_18_Paint t630 = f_lit(v17, (1.0f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_crystal(v0, t628, t629, (0.16f), t630);
}
}
tn_release(m615);
}
tn_side_exit(&sv3);
}
tn_release(m559);
}
tn_side_exit(&sv0);
S_vec3 t631 = f_shader_new_vec3_float_float_float((0.0f), (0.4f), (1.9f));
S_vec3 t632 = f_shader_new_vec3_float_float_float((1.3f), (0.8f), (1.0f));
S_18_Paint t633 = f_plain(11038780);
tn_ks = ks; tn_ksd = 0;
f_box(v0, t631, t632, t633);
S_vec3 t634 = f_shader_new_vec3_float_float_float((0.0f), (0.85f), (1.9f));
S_vec3 t635 = f_shader_new_vec3_float_float_float((0.0f), (1.35f), (1.9f));
S_18_Paint t636 = f_paint(11639551, (0.5f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_crystal(v0, t634, t635, (0.2f), t636);
S_vec3 t637 = f_shader_new_vec3_float_float_float((0.0f), (1.14f), (1.9f));
S_vec3 t638 = f_shader_new_vec3_float_float_float((0.95f), (0.65f), (0.75f));
S_18_Paint t639 = f_paint(15922943, (0.05f), (0.18f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t637, t638, t639);
S_vec3 t640 = f_shader_new_vec3_float_float_float((0.0f), (0.12f), (3.1f));
S_vec3 t641 = f_shader_new_vec3_float_float_float((5.0f), (0.2f), (0.4f));
S_18_Paint t642 = f_plain(1713720);
tn_ks = ks; tn_ksd = 0;
f_box(v0, t640, t641, t642);
S_vec3 t643 = f_shader_new_vec3_float_float_float(((-2.4f) + ((2.4f) * v2)), (0.24f), (3.1f));
S_vec3 t644 = f_shader_new_vec3_float_float_float(((4.8f) * v2), (0.1f), (0.26f));
S_18_Paint t645 = f_lit(16761960, (0.6f));
tn_ks = ks; tn_ksd = 0;
f_bar(v0, t643, t644, t645);
}
static inline S_vec3 f__arch_glyph(float v0) {
float t646 = f_cos_solids(v0);
float t647 = f_sin_solids(v0);
S_vec3 t648 = f_shader_new_vec3_float_float_float(((2.6f) + ((2.2f) * t646)), ((3.7f) + ((1.25f) * t647)), (-1.2f));
return t648;
}
static void f__stroke(S_18_Solids * v0, S_18_Paint v1, float v2, float v3, float v4, float v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t649 = f_shader_new_vec3_float_float_float(v2, ((1.6f) + v3), (0.24f));
S_vec3 t650 = f_shader_new_vec3_float_float_float(v4, ((1.6f) + v5), (0.24f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t649, t650, (0.05f), v1);
S_vec3 t651 = f_shader_new_vec3_float_float_float(v2, ((1.6f) + v3), (0.24f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t651, (0.05f), v1);
S_vec3 t652 = f_shader_new_vec3_float_float_float(v4, ((1.6f) + v5), (0.24f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t652, (0.05f), v1);
}
static void f_picture_glyph(S_18_Solids * v0, float v1, uint8_t v2, uint8_t v3, uint8_t v4, uint8_t v5, int32_t v6, int32_t v7) {
float v8;
S_18_Paint v9;
float v10;
float v11;
float v12;
float v13;
float v14;
int32_t v15;
float v16;
float v17;
float v18;
float v19;
float v20;
float v21;
float v22;
int32_t v23;
float v24;
S_18_Frame v25;
int32_t v26;
float v27;
int32_t v28;
uint8_t v29;
uint8_t v30;
S_18_Paint v31;
float v32;
S_18_Frame v33;
float v34;
float v35;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t653;
uint8_t t654 = v2;
switch (t654) {
case INT64_C(1):
{
t653 = ((1.0f) - (v1 / (27.0f)));
break;
}
default: {
t653 = (v1 / (27.0f));
break;
}
}
v8 = t653;
int32_t t655;
uint8_t t656 = v3;
switch (t656) {
case INT64_C(1):
{
t655 = 16744815;
break;
}
default: {
int32_t t657;
uint8_t t658 = v2;
switch (t658) {
case INT64_C(1):
{
t657 = 6680515;
break;
}
default: {
t657 = 16761960;
break;
}
}
t655 = t657;
break;
}
}
S_18_Paint t659 = f_lit(t655, (0.7f));
v9 = t659;
v10 = (2.6f);
v11 = (-1.2f);
S_0globals * t660 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t661 = t660->f0;
tn_arr * t662 = t661;
tn_side sv0; tn_side_enter(&sv0);
char *m663 = tn_mark();
for (int64_t it662 = 0; it662 < t662->len; it662++) { tn_release(m663);
v12 = ((float *)t662->p)[it662];
v13 = v12;
v14 = (v10 + (v13 * (2.2f)));
tn_side sv1; tn_side_enter(&sv1);
char *m665 = tn_mark();
{
for (v15 = 0; v15 < 6; v15++) { tn_release(m665);
S_vec3 t667 = f_shader_new_vec3_float_float_float(v14, ((0.35f) + ((0.62f) * ((float)v15))), v11);
S_vec3 t668 = f_shader_new_vec3_float_float_float(((1.02f) - ((0.04f) * ((float)(v15 % 2)))), (0.6f), (1.3f));
int32_t t669;
uint8_t t670 = ((v15 % 2) != 0);
switch (t670) {
case INT64_C(1):
{
t669 = 9277593;
break;
}
default: {
t669 = 7830406;
break;
}
}
S_18_Paint t671 = f_plain(t669);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t667, t668, t671);
}
tn_release(m665);
}
tn_side_exit(&sv1);
S_vec3 t672 = f_shader_new_vec3_float_float_float(v14, (0.1f), v11);
S_vec3 t673 = f_shader_new_vec3_float_float_float((1.4f), (0.2f), (1.7f));
S_18_Paint t674 = f_plain(5005176);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t672, t673, t674);
S_vec3 t675 = f_shader_new_vec3_float_float_float(v14, (2.2f), (v11 + (0.66f)));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ball(v0, t675, (0.17f), v9);
v16 = (v10 + (v13 * ((0.86f) + ((1.75f) * v8))));
S_vec3 t676 = f_shader_new_vec3_float_float_float(v16, (1.95f), (v11 - (0.1f)));
S_vec3 t677 = f_shader_new_vec3_float_float_float((1.7f), (3.6f), (0.22f));
S_18_Paint t678 = f_paint(10116916, (0.0f), (1.0f), (0.7f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t676, t677, t678);
tn_arr * t679 = tn_arr_new(2, 4, 100663331);
((float *)t679->p)[0] = (0.9f);
((float *)t679->p)[1] = (2.9f);
tn_arr * t680 = f_each(t679);
tn_arr * t681 = t680;
tn_side sv2; tn_side_enter(&sv2);
char *m682 = tn_mark();
for (int64_t it681 = 0; it681 < t681->len; it681++) { tn_release(m682);
v17 = ((float *)t681->p)[it681];
v18 = v17;
S_vec3 t684 = f_shader_new_vec3_float_float_float(v16, v18, (v11 + (0.04f)));
S_vec3 t685 = f_shader_new_vec3_float_float_float((1.6f), (0.2f), (0.1f));
S_18_Paint t686 = f_paint(15773760, (0.0f), (1.0f), (0.8f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t684, t685, t686);
}
tn_release(m682);
tn_side_exit(&sv2);
tn_arr * t687 = tn_arr_new(2, 4, 100663335);
((float *)t687->p)[0] = (0.9f);
((float *)t687->p)[1] = (2.9f);
tn_arr * t688 = f_each(t687);
tn_arr * t689 = t688;
tn_side sv3; tn_side_enter(&sv3);
char *m690 = tn_mark();
for (int64_t it689 = 0; it689 < t689->len; it689++) { tn_release(m690);
v19 = ((float *)t689->p)[it689];
v20 = v19;
tn_arr * t692 = tn_arr_new(3, 4, 100663337);
((float *)t692->p)[0] = (-0.6f);
((float *)t692->p)[1] = (0.0f);
((float *)t692->p)[2] = (0.6f);
tn_arr * t693 = f_each(t692);
tn_arr * t694 = t693;
tn_side sv4; tn_side_enter(&sv4);
char *m695 = tn_mark();
for (int64_t it694 = 0; it694 < t694->len; it694++) { tn_release(m695);
v21 = ((float *)t694->p)[it694];
v22 = v21;
S_vec3 t697 = f_shader_new_vec3_float_float_float((v16 + v22), v20, (v11 + (0.1f)));
S_18_Paint t698 = f_paint(15773760, (0.1f), (1.0f), (0.8f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ball(v0, t697, (0.07f), t698);
}
tn_release(m695);
tn_side_exit(&sv4);
}
tn_release(m690);
tn_side_exit(&sv3);
S_vec3 t699 = f_shader_new_vec3_float_float_float((v16 - (v13 * (0.55f))), (1.9f), (v11 + (0.12f)));
S_vec3 t700 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
S_18_Paint t701 = f_paint(15773760, (0.0f), (1.0f), (0.8f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ring_solids(v0, t699, t700, (0.2f), (0.04f), t701);
}
tn_release(m663);
tn_side_exit(&sv0);
{
for (v23 = 0; v23 < 9; v23++) { 
v24 = (((((float)v23) + (0.5f)) * (3.1415927f)) / (9.0f));
S_vec3 t703 = f__arch_glyph(v24);
S_18_Frame t704 = f_leaned(t703, (v24 - ((3.1415927f) / (2.0f))));
tn_ks = ks; tn_ksd = 0;
S_18_Frame t705 = f_enter(v0, t704);
v25 = t705;
S_vec3 t706 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t707 = f_shader_new_vec3_float_float_float((0.72f), (0.75f), (1.2f));
int32_t t708;
uint8_t t709 = (v23 == 4);
switch (t709) {
case INT64_C(1):
{
t708 = 5005176;
break;
}
default: {
int32_t t710;
uint8_t t711 = ((v23 % 2) != 0);
switch (t711) {
case INT64_C(1):
{
t710 = 9277593;
break;
}
default: {
t710 = 7830406;
break;
}
}
t708 = t710;
break;
}
}
S_18_Paint t712 = f_plain(t708);
tn_ks = ks; tn_ksd = 0;
f_box(v0, t706, t707, t712);
if ((v23 == 4)) {
S_vec3 t713 = f_shader_new_vec3_float_float_float((0.0f), (-0.28f), (0.66f));
S_vec3 t714 = f_shader_new_vec3_float_float_float((0.0f), (0.3f), (0.66f));
tn_ks = ks; tn_ksd = 0;
f_crystal(v0, t713, t714, (0.17f), v9);
}
v0->f1 = v25;
}

}

S_vec3 t715 = f_shader_new_vec3_float_float_float(v10, (0.05f), (v11 - (2.2f)));
S_vec3 t716 = f_shader_new_vec3_float_float_float((3.2f), (0.1f), (2.6f));
S_18_Paint t717 = f_plain(8364364);
tn_ks = ks; tn_ksd = 0;
f_box(v0, t715, t716, t717);
tn_side sv5; tn_side_enter(&sv5);
char *m718 = tn_mark();
{
for (v26 = 0; v26 < 3; v26++) { tn_release(m718);
v27 = ((v10 - (1.0f)) + ((float)v26));
S_vec3 t720 = f_shader_new_vec3_float_float_float(v27, (0.1f), (v11 - (2.4f)));
S_vec3 t721 = f_shader_new_vec3_float_float_float(v27, (1.2f), (v11 - (2.4f)));
S_18_Paint t722 = f_plain(11038780);
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_rod(v0, t720, t721, (0.07f), t722);
S_vec3 t723 = f_shader_new_vec3_float_float_float(v27, (1.6f), (v11 - (2.4f)));
int32_t t724;
uint8_t t725 = ((v26 % 2) != 0);
switch (t725) {
case INT64_C(1):
{
t724 = 8826954;
break;
}
default: {
t724 = 7313982;
break;
}
}
S_18_Paint t726 = f_plain(t724);
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_ball(v0, t723, (0.52f), t726);
}
tn_release(m718);
}
tn_side_exit(&sv5);
{
for (v28 = 0; v28 < 2; v28++) { 
uint8_t t728;
uint8_t t729 = (v28 == 0);
switch (t729) {
case INT64_C(1):
{
t728 = v4;
break;
}
default: {
t728 = v5;
break;
}
}
v29 = t728;
uint8_t t730 = (v7 != 0);
if (t730) {
t730 = (v6 == (v28 + 1));
}
v30 = t730;
int32_t t731;
uint8_t t732 = v3;
if (t732) {
t732 = (!v29);
}
uint8_t t733 = t732;
switch (t733) {
case INT64_C(1):
{
t731 = 16744815;
break;
}
default: {
int32_t t734;
uint8_t t735 = v29;
switch (t735) {
case INT64_C(1):
{
t734 = 6680515;
break;
}
default: {
t734 = 11639551;
break;
}
}
t731 = t734;
break;
}
}
float t736;
uint8_t t737 = v29;
if (!t737) {
t737 = v3;
}
uint8_t t738 = t737;
switch (t738) {
case INT64_C(1):
{
t736 = (0.8f);
break;
}
default: {
t736 = (0.15f);
break;
}
}
S_18_Paint t739 = f_lit(t731, t736);
v31 = t739;
float t740;
uint8_t t741 = v30;
switch (t741) {
case INT64_C(1):
{
float t742 = f_sin_solids(((((float)v7) * (3.1415927f)) / (52.0f)));
t740 = ((0.18f) * t742);
break;
}
default: {
t740 = (0.0f);
break;
}
}
v32 = t740;
S_vec3 t743 = f_shader_new_vec3_float_float_float(((-4.6f) + ((2.4f) * ((float)v28))), v32, (1.1f));
S_18_Frame t744 = f_turned(t743, (0.18f));
tn_ks = ks; tn_ksd = 0;
S_18_Frame t745 = f_enter(v0, t744);
v33 = t745;
S_vec3 t746 = f_shader_new_vec3_float_float_float((0.0f), (0.1f), (0.0f));
S_vec3 t747 = f_shader_new_vec3_float_float_float((1.9f), (0.2f), (1.0f));
S_18_Paint t748 = f_plain(5005176);
tn_ks = ks; tn_ksd = 0;
f_box(v0, t746, t747, t748);
S_vec3 t749 = f_shader_new_vec3_float_float_float((0.0f), (1.55f), (0.0f));
S_vec3 t750 = f_shader_new_vec3_float_float_float((1.6f), (2.7f), (0.42f));
int32_t t751;
uint8_t t752 = (v28 != 0);
switch (t752) {
case INT64_C(1):
{
t751 = 7172992;
break;
}
default: {
t751 = 9277593;
break;
}
}
S_18_Paint t753 = f_plain(t751);
tn_ks = ks; tn_ksd = 0;
f_block(v0, t749, t750, t753, (0.0f), (0.16f));
if ((v28 == 0)) {
tn_ks = ks; tn_ksd = 0;
f__stroke(v0, v31, (-0.42f), (-0.45f), (0.42f), (0.45f));
tn_ks = ks; tn_ksd = 0;
f__stroke(v0, v31, (-0.08f), (0.45f), (0.42f), (0.45f));
tn_ks = ks; tn_ksd = 0;
f__stroke(v0, v31, (0.42f), (0.45f), (0.42f), (-0.05f));
tn_ks = ks; tn_ksd = 0;
f__stroke(v0, v31, (-0.42f), (0.05f), (-0.42f), (-0.45f));
tn_ks = ks; tn_ksd = 0;
f__stroke(v0, v31, (-0.42f), (-0.45f), (0.08f), (-0.45f));
} else {
tn_ks = ks; tn_ksd = 0;
f__stroke(v0, v31, (-0.42f), (-0.5f), (-0.42f), (0.45f));
tn_ks = ks; tn_ksd = 0;
f__stroke(v0, v31, (0.42f), (-0.5f), (0.42f), (0.45f));
tn_ks = ks; tn_ksd = 0;
f__stroke(v0, v31, (-0.58f), (0.45f), (0.58f), (0.45f));
tn_ks = ks; tn_ksd = 0;
f__stroke(v0, v31, (0.0f), (0.3f), (0.0f), (-0.5f));
}
uint8_t t754 = v29;
if (t754) {
t754 = (v28 == 0);
}
if (t754) {
S_vec3 t755 = f_shader_new_vec3_float_float_float((-0.4f), (3.3f), (0.0f));
S_vec3 t756 = f_shader_new_vec3_float_float_float((0.5f), (3.3f), (0.0f));
tn_ks = ks; tn_ksd = 0;
f_arrow(v0, t755, t756, (0.06f), v31);
} else {
if (v29) {
tn_arr * t757 = tn_arr_new(2, 4, 100663384);
((float *)t757->p)[0] = (-0.22f);
((float *)t757->p)[1] = (0.22f);
tn_arr * t758 = f_each(t757);
tn_arr * t759 = t758;
tn_side sv6; tn_side_enter(&sv6);
char *m760 = tn_mark();
for (int64_t it759 = 0; it759 < t759->len; it759++) { tn_release(m760);
v34 = ((float *)t759->p)[it759];
v35 = v34;
S_vec3 t762 = f_shader_new_vec3_float_float_float(v35, (3.35f), (0.0f));
S_vec3 t763 = f_shader_new_vec3_float_float_float((0.36f), (0.7f), (0.1f));
S_18_Paint t764 = f_paint(15773760, (0.2f), (1.0f), (0.8f));
tn_ks = (ks ? ks : &sv6); tn_ksd = 0;
f_box(v0, t762, t763, t764);
}
tn_release(m760);
tn_side_exit(&sv6);
}
}
v0->f1 = v33;
}

}

S_vec3 t765 = f_shader_new_vec3_float_float_float((-0.6f), (0.0f), (2.3f));
S_18_Paint t766 = f_plain(16761960);
tn_ks = ks; tn_ksd = 0;
f_robot(v0, t765, ((3.1415927f) * (0.8f)), t766, (0.0f), (1.0f));
}
static inline int64_t f__cell(float v0, int64_t v1) {
float t767 = floorf((v0 * (100.0f)));
int64_t t768 = tn_f2i(t767);
int64_t t769 = (t768 * INT64_C(65536));
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 117440526, 0, 0);
if (__builtin_expect(v1 == -1 && t769 == INT64_MIN, 0)) tn_panic(3, 117440526, 0, 0);
return (t769 / v1);
}
static inline float f__smooth(float v0, float v1, int64_t v2, uint64_t v3) {
S_vec3 t770 = f__sloping(v0, v1, v2, v3);
float t771 = t770.f0;
return t771;
}
static inline S_vec3 f__sloping(float v0, float v1, int64_t v2, uint64_t v3) {
S_26_Vec v4;
float v5;
float v6;
S_26_Sample v7;
int64_t t772 = f__cell(v0, v2);
int64_t t773 = f__cell(v1, v2);
v4 = ((S_26_Vec){ .f0 = t772, .f1 = t773, .f2 = INT64_C(0) });
v5 = ((0.5f) / ((float)INT64_C(65536)));
v6 = ((v5 * (100.0f)) / ((float)v2));
S_26_Domain t774 = f_plane(INT64_C(0), INT64_C(0));
E2 t775 = f_value(v4, v3, t774);
E2 t776 = t775;
switch (t776.tag) {
case INT64_C(0):
{
v7 = t776.v0_0;
int64_t t777 = v7.f0;
int64_t t778 = v7.f1.f0;
int64_t t779 = v7.f1.f1;
S_vec3 t780 = f_shader_new_vec3_float_float_float(((0.5f) + (((float)t777) * v5)), (((float)t778) * v6), (((float)t779) * v6));
return t780;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
S_vec3 t781 = f_shader_new_vec3_float_float_float((0.5f), (0.0f), (0.0f));
return t781;
}
static inline float f__unit_hills(float v0) {
float t782 = tn_max_f32(v0, (0.0f));
float t783 = tn_min_f32(t782, (1.0f));
return t783;
}
static inline S_vec3 f__hill(S_6_Land v0, float v1, float v2) {
float v3;
float v4;
S_vec3 v5;
S_vec3 v6;
float v7;
float v8;
float v9;
float t784 = sqrtf(((v1 * v1) + (v2 * v2)));
v3 = t784;
float t785 = v0.f0;
float t786 = f__unit_hills(((v3 - (t785 * (1.1f))) / (90.0f)));
v4 = t786;
if ((v4 <= (0.0f))) {
S_vec3 t787 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
return t787;
}
S_vec3 t788 = f__sloping(v1, v2, INT64_C(7800), UINT64_C(9));
v5 = t788;
S_vec3 t789 = f__sloping(v1, v2, INT64_C(2600), UINT64_C(10));
v6 = t789;
float t790 = v0.f1;
v7 = (((t790 * v4) * v4) * ((3.0f) - ((2.0f) * v4)));
float t791 = v5.f0;
float t792 = v6.f0;
v8 = (((4.0f) + ((26.0f) * t791)) + ((5.0f) * t792));
float t793 = v0.f1;
v9 = ((((((t793 * (6.0f)) * v4) * ((1.0f) - v4)) / (90.0f)) / v3) * v8);
float t794 = v5.f1;
float t795 = v6.f1;
float t796 = v5.f2;
float t797 = v6.f2;
S_vec3 t798 = f_shader_new_vec3_float_float_float((v7 * v8), ((v9 * v1) + (v7 * (((26.0f) * t794) + ((5.0f) * t795)))), ((v9 * v2) + (v7 * (((26.0f) * t796) + ((5.0f) * t797)))));
return t798;
}
static inline float f_height(S_6_Land v0, float v1, float v2) {
S_vec3 t799 = f__hill(v0, v1, v2);
float t800 = t799.f0;
return t800;
}
static tn_arr * f_corners_hills(S_6_Land v0, float v1, uint8_t v2) {
tn_arr * v3;
int32_t v4;
float v5;
float v6;
int32_t v7;
float v8;
float v9;
float v10;
S_vec3 v11;
S_vec3 v12;
float v13;
float v14;
int32_t v15;
float v16;
float v17;
float v18;
tn_arr * t801 = tn_arr_new(0, 4, 117440561);
v3 = t801;
int32_t t802 = (200 + 1);
tn_side sv0; tn_side_enter(&sv0);
char *m803 = tn_mark();
{
for (v4 = 0; v4 < t802; v4++) { tn_release(m803);
v5 = (((float)v4) / ((float)200));
v6 = (((((220.0f) * v5) * v5) * v5) + ((14.0f) * v5));
int32_t t805 = (360 + 1);
tn_side sv1; tn_side_enter(&sv1);
char *m806 = tn_mark();
{
for (v7 = 0; v7 < t805; v7++) { tn_release(m806);
v8 = (((((float)v7) / ((float)360)) * (2.0f)) * (3.1415927f));
float t808 = f_cos_solids(v8);
v9 = (t808 * v6);
float t809 = f_sin_solids(v8);
v10 = (t809 * v6);
S_vec3 t810 = f__hill(v0, v9, v10);
v11 = t810;
float t811 = v11.f1;
float t812 = v11.f2;
S_vec3 t813 = f_shader_new_vec3_float_float_float((- t811), (1.0f), (- t812));
S_vec3 t814 = f_unit(t813);
v12 = t814;
float t815 = v11.f0;
float t816 = v12.f0;
float t817 = v12.f1;
float t818 = v12.f2;
tn_arr * t819 = tn_arr_new(6, 4, 117440571);
((float *)t819->p)[0] = v9;
((float *)t819->p)[1] = t815;
((float *)t819->p)[2] = v10;
((float *)t819->p)[3] = t816;
((float *)t819->p)[4] = t817;
((float *)t819->p)[5] = t818;
tn_arr * t820 = t819;
for (int64_t it820 = 0; it820 < t820->len; it820++) { 
v13 = ((float *)t820->p)[it820];
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
((float *)v3->p)[v3->len++] = v13;
}


if (v2) {
float t822 = f__smooth(v9, v10, INT64_C(160), UINT64_C(4));
v14 = ((0.88f) + ((0.12f) * t822));
{
for (v15 = 0; v15 < 3; v15++) { 
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
((float *)v3->p)[v3->len++] = v14;
}

}

continue;
}
float t824 = f__smooth(v9, v10, INT64_C(420), UINT64_C(1));
float t825 = f__smooth(v9, v10, INT64_C(95), UINT64_C(2));
float t826 = f__smooth(v9, v10, INT64_C(24), UINT64_C(3));
v16 = ((((0.55f) * t824) + ((0.3f) * t825)) + ((0.15f) * t826));
float t827 = f__unit_hills((v1 + ((v16 - (0.5f)) * (1.3f))));
v17 = t827;
float t828 = f__smooth(v9, v10, INT64_C(38), UINT64_C(4));
v18 = ((0.78f) + ((0.44f) * t828));
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
((float *)v3->p)[v3->len++] = (((0.215f) + (((0.33f) - (0.215f)) * v17)) * v18);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
((float *)v3->p)[v3->len++] = (((0.315f) + (((0.29f) - (0.315f)) * v17)) * v18);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
((float *)v3->p)[v3->len++] = (((0.11f) + (((0.165f) - (0.11f)) * v17)) * v18);
}
tn_release(m806);
}
tn_side_exit(&sv1);
}
tn_release(m803);
}
tn_side_exit(&sv0);
return v3;
}
static tn_arr * f_triangles(void) {
tn_arr * v0;
int32_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_arr * t829 = tn_arr_new(0, 4, 117440589);
v0 = t829;
tn_side sv0; tn_side_enter(&sv0);
char *m830 = tn_mark();
{
for (v1 = 0; v1 < 200; v1++) { tn_release(m830);
tn_side sv1; tn_side_enter(&sv1);
char *m832 = tn_mark();
{
for (v2 = 0; v2 < 360; v2++) { tn_release(m832);
v3 = ((v1 * (360 + 1)) + v2);
v4 = ((v3 + 360) + 1);
if ((v1 > 0)) {
tn_arr * t834 = tn_arr_new(3, 4, 117440595);
((int32_t *)t834->p)[0] = v3;
((int32_t *)t834->p)[1] = (v3 + 1);
((int32_t *)t834->p)[2] = v4;
tn_arr * t835 = t834;
for (int64_t it835 = 0; it835 < t835->len; it835++) { 
v5 = ((int32_t *)t835->p)[it835];
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, &sv0);
((int32_t *)v0->p)[v0->len++] = v5;
}


}
tn_arr * t837 = tn_arr_new(3, 4, 117440597);
((int32_t *)t837->p)[0] = (v3 + 1);
((int32_t *)t837->p)[1] = (v4 + 1);
((int32_t *)t837->p)[2] = v4;
tn_arr * t838 = t837;
for (int64_t it838 = 0; it838 < t838->len; it838++) { 
v6 = ((int32_t *)t838->p)[it838];
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, &sv0);
((int32_t *)v0->p)[v0->len++] = v6;
}


}
tn_release(m832);
}
tn_side_exit(&sv1);
}
tn_release(m830);
}
tn_side_exit(&sv0);
return v0;
}
static tn_arr * f_tufts_hills(float v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
int32_t v4;
float v5;
float v6;
float v7;
float v8;
float v9;
tn_arr * t840 = tn_arr_new(0, 4, 117440605);
v1 = t840;
int32_t t841 = tn_f2i32((f_ceilf((v0 / (4.0f)))));
v2 = t841;
int32_t t842; if (__builtin_expect(__builtin_sub_overflow(0, v2, &t842), 0)) tn_panic(217, 117440607, 0, 0);
int32_t t843 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m844 = tn_mark();
{
for (v3 = t842; v3 < t843; v3++) { tn_release(m844);
int32_t t846; if (__builtin_expect(__builtin_sub_overflow(0, v2, &t846), 0)) tn_panic(217, 117440608, 0, 0);
int32_t t847 = v2;
tn_side sv1; tn_side_enter(&sv1);
char *m848 = tn_mark();
{
for (v4 = t846; v4 < t847; v4++) { tn_release(m848);
v5 = ((((float)v4) * (4.0f)) + (2.0f));
v6 = ((((float)v3) * (4.0f)) + (2.0f));
float t850 = sqrtf(((v5 * v5) + (v6 * v6)));
v7 = t850;
if (((uint8_t)tn_lt_f32(v0, v7))) {
continue;
}
uint64_t t851 = f__mix_noise(((((uint64_t)(((int64_t)v4) + INT64_C(64))) * UINT64_C(131)) + ((uint64_t)(((int64_t)v3) + INT64_C(64)))));
uint64_t t852 = UINT64_C(4);
if (__builtin_expect(t852 == 0, 0)) tn_panic(2, 117440613, 0, 0);
v8 = ((((float)(t851 % t852)) * (3.1415927f)) / (2.0f));
tn_arr * t853 = tn_arr_new(4, 4, 117440614);
((float *)t853->p)[0] = v7;
((float *)t853->p)[1] = v5;
((float *)t853->p)[2] = v6;
((float *)t853->p)[3] = v8;
tn_arr * t854 = t853;
for (int64_t it854 = 0; it854 < t854->len; it854++) { 
v9 = ((float *)t854->p)[it854];
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
((float *)v1->p)[v1->len++] = v9;
}


}
tn_release(m848);
}
tn_side_exit(&sv1);
}
tn_release(m844);
}
tn_side_exit(&sv0);
return v1;
}
static void f_picture_melting(S_18_Solids * v0, float v1, int32_t v2, S_vec3 v3, uint8_t v4, float v5) {
uint8_t v6;
S_vec3 v7;
S_vec3 v8;
int32_t v9;
float v10;
float v11;
float v12;
float v13;
S_vec3 v14;
int32_t v15;
float v16;
float v17;
float v18;
float v19;
float v20;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v2 != 2)) {
v6 = (v2 == 0);
S_vec3 t856 = f_shader_new_vec3_float_float_float((0.55f), (0.55f), (1.0f));
S_vec3 t857 = f_unit(t856);
v7 = t857;
S_vec3 t858 = f_shader_mul_vec3_float(v7, (0.42f));
S_vec3 t859 = f_shader_add_vec3_vec3(v3, t858);
v8 = t859;
S_vec3 t860 = f_shader_mul_vec3_float(v7, (0.5f));
S_vec3 t861 = f_shader_add_vec3_vec3(v8, t860);
int32_t t862;
uint8_t t863 = v6;
switch (t863) {
case INT64_C(1):
{
t862 = 11878447;
break;
}
default: {
t862 = 3112885;
break;
}
}
S_18_Paint t864 = f_paint(t862, (0.0f), (1.0f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, v8, t861, (0.045f), t864);
S_vec3 t865 = f_shader_mul_vec3_float(v7, (0.5f));
S_vec3 t866 = f_shader_add_vec3_vec3(v8, t865);
S_vec3 t867 = f_shader_mul_vec3_float(v7, (0.56f));
S_vec3 t868 = f_shader_add_vec3_vec3(v8, t867);
S_18_Paint t869 = f_paint(2106926, (0.0f), (1.0f), (0.5f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t866, t868, (0.06f), t869);
S_vec3 t870 = f_shader_mul_vec3_float(v7, (0.06f));
S_vec3 t871 = f_shader_sub_vec3_vec3(v8, t870);
S_18_Paint t872 = f_paint(13225168, (0.0f), (1.0f), (1.0f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t871, v8, (0.055f), t872);
tn_side sv0; tn_side_enter(&sv0);
char *m873 = tn_mark();
{
for (v9 = 0; v9 < 26; v9++) { tn_release(m873);
float t875 = f_rest(((v1 * (2.6f)) + (((float)v9) * (0.1618f))), (1.0f));
v10 = t875;
v11 = (((float)v9) * (2.4f));
v12 = ((0.02f) + ((((0.11f) * v10) * ((float)(v9 % 5))) / (4.0f)));
float t876;
uint8_t t877 = v6;
switch (t877) {
case INT64_C(1):
{
t876 = (((0.1f) * v10) * v10);
break;
}
default: {
t876 = (0.0f);
break;
}
}
v13 = t876;
float t878 = f_cos_solids(v11);
float t879 = f_sin_solids(v11);
float t880 = f_sin_solids((v11 * (1.3f)));
S_vec3 t881 = f_shader_new_vec3_float_float_float((t878 * v12), ((t879 * v12) + v13), (t880 * v12));
v14 = t881;
S_vec3 t882 = f_shader_mul_vec3_float(v7, ((0.42f) * v10));
S_vec3 t883 = f_shader_sub_vec3_vec3(v8, t882);
S_vec3 t884 = f_shader_add_vec3_vec3(t883, v14);
float t885;
uint8_t t886 = v6;
switch (t886) {
case INT64_C(1):
{
t885 = (0.055f);
break;
}
default: {
t885 = (0.035f);
break;
}
}
int32_t t887;
uint8_t t888 = v6;
switch (t888) {
case INT64_C(1):
{
int32_t t889;
uint8_t t890 = (v10 < (0.35f));
switch (t890) {
case INT64_C(1):
{
t889 = 16773560;
break;
}
default: {
int32_t t891;
uint8_t t892 = (v10 < (0.7f));
switch (t892) {
case INT64_C(1):
{
t891 = 16753980;
break;
}
default: {
t891 = 16734751;
break;
}
}
t889 = t891;
break;
}
}
t887 = t889;
break;
}
default: {
t887 = 13956095;
break;
}
}
float t893;
uint8_t t894 = v6;
switch (t894) {
case INT64_C(1):
{
t893 = (0.95f);
break;
}
default: {
t893 = (0.3f);
break;
}
}
S_18_Paint t895 = f_glass(t887, t893, ((0.8f) - ((0.5f) * v10)));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ball(v0, t884, ((t885 * ((1.0f) - ((0.65f) * v10))) + (0.008f)), t895);
}
tn_release(m873);
}
tn_side_exit(&sv0);
}
if ((v5 <= (0.02f))) {
return;
}
tn_side sv1; tn_side_enter(&sv1);
char *m896 = tn_mark();
{
for (v15 = 0; v15 < 26; v15++) { tn_release(m896);
float t898 = f_rest(((v1 * (0.32f)) + (((float)v15) * (0.381f))), (1.0f));
v16 = t898;
v17 = ((((float)v15) * (2.4f)) + v16);
float t899;
uint8_t t900 = v4;
switch (t900) {
case INT64_C(1):
{
t899 = (-0.3f);
break;
}
default: {
float t901 = v3.f0;
t899 = t901;
break;
}
}
v18 = t899;
float t902;
uint8_t t903 = v4;
switch (t903) {
case INT64_C(1):
{
t902 = (0.0f);
break;
}
default: {
float t904 = v3.f2;
t902 = t904;
break;
}
}
v19 = t902;
float t905;
uint8_t t906 = v4;
switch (t906) {
case INT64_C(1):
{
t905 = (0.7f);
break;
}
default: {
float t907 = v3.f1;
t905 = t907;
break;
}
}
v20 = t905;
float t908 = f_cos_solids(v17);
float t909 = f_sin_solids(v17);
S_vec3 t910 = f_shader_new_vec3_float_float_float((v18 + (t908 * ((0.15f) + ((0.5f) * v16)))), (v20 + ((1.5f) * v16)), (v19 + (t909 * ((0.2f) + ((0.5f) * v16)))));
float t911 = tn_min_f32((1.0f), (v5 * (4.0f)));
S_18_Paint t912 = f_glass(15660022, (0.15f), (((0.34f) * ((1.0f) - v16)) * t911));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_ball(v0, t910, ((0.06f) + ((0.17f) * v16)), t912);
}
tn_release(m896);
}
tn_side_exit(&sv1);
}
static inline int32_t f__corner_meshes(S_8_Mesh * v0, S_vec3 v1, S_vec3 v2) {
S_vec3 v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t913 = tn_arr_new(2, sizeof(S_vec3), 150994956);
((S_vec3 *)t913->p)[0] = v1;
((S_vec3 *)t913->p)[1] = v2;
tn_arr * t914 = t913;
for (int64_t it914 = 0; it914 < t914->len; it914++) { 
v3 = ((S_vec3 *)t914->p)[it914];
tn_arr * t916 = v0->f0;
float t917 = v3.f0;
if (__builtin_expect(t916->len == t916->cap, 0)) tn_grow_in(t916, 4, ks);
((float *)t916->p)[t916->len++] = t917;
tn_arr * t918 = v0->f0;
float t919 = v3.f1;
if (__builtin_expect(t918->len == t918->cap, 0)) tn_grow_in(t918, 4, ks);
((float *)t918->p)[t918->len++] = t919;
tn_arr * t920 = v0->f0;
float t921 = v3.f2;
if (__builtin_expect(t920->len == t920->cap, 0)) tn_grow_in(t920, 4, ks);
((float *)t920->p)[t920->len++] = t921;
}


tn_arr * t922 = v0->f0;
int32_t t923 = t922->len;
return ((t923 / 6) - 1);
}
static inline void f__triangle(S_8_Mesh * v0, int32_t v1, int32_t v2, int32_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t924 = v0->f1;
if (__builtin_expect(t924->len == t924->cap, 0)) tn_grow_in(t924, 4, ks);
((int32_t *)t924->p)[t924->len++] = v1;
tn_arr * t925 = v0->f1;
if (__builtin_expect(t925->len == t925->cap, 0)) tn_grow_in(t925, 4, ks);
((int32_t *)t925->p)[t925->len++] = v2;
tn_arr * t926 = v0->f1;
if (__builtin_expect(t926->len == t926->cap, 0)) tn_grow_in(t926, 4, ks);
((int32_t *)t926->p)[t926->len++] = v3;
}
static void f__weave(S_8_Mesh * v0, int32_t v1, int32_t v2, uint8_t v3) {
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t927 = v1;
tn_side sv0; tn_side_enter(&sv0);
char *m928 = tn_mark();
{
for (v4 = 0; v4 < t927; v4++) { tn_release(m928);
int32_t t930 = v2;
tn_side sv1; tn_side_enter(&sv1);
char *m931 = tn_mark();
{
for (v5 = 0; v5 < t930; v5++) { tn_release(m931);
int32_t t933; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t933), 0)) tn_panic(217, 150994974, 0, 0);
int32_t t934; if (__builtin_expect(__builtin_mul_overflow(v4, t933, &t934), 0)) tn_panic(217, 150994974, 0, 0);
int32_t t935; if (__builtin_expect(__builtin_add_overflow(t934, v5, &t935), 0)) tn_panic(217, 150994974, 0, 0);
v6 = t935;
int32_t t936; if (__builtin_expect(__builtin_add_overflow(v6, v2, &t936), 0)) tn_panic(217, 150994975, 0, 0);
int32_t t937; if (__builtin_expect(__builtin_add_overflow(t936, 1, &t937), 0)) tn_panic(217, 150994975, 0, 0);
v7 = t937;
if (v3) {
int32_t t938; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t938), 0)) tn_panic(217, 150994977, 0, 0);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__triangle(v0, v6, v7, t938);
int32_t t939; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t939), 0)) tn_panic(217, 150994978, 0, 0);
int32_t t940; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t940), 0)) tn_panic(217, 150994978, 0, 0);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__triangle(v0, t939, v7, t940);
} else {
int32_t t941; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t941), 0)) tn_panic(217, 150994980, 0, 0);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__triangle(v0, v6, t941, v7);
int32_t t942; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t942), 0)) tn_panic(217, 150994981, 0, 0);
int32_t t943; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t943), 0)) tn_panic(217, 150994981, 0, 0);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__triangle(v0, t942, t943, v7);
}
}
tn_release(m931);
}
tn_side_exit(&sv1);
}
tn_release(m928);
}
tn_side_exit(&sv0);
}
static S_8_Mesh * f_ring_meshes(float v0) {
S_8_Mesh * v1;
int32_t v2;
int32_t v3;
float v4;
float v5;
S_vec3 v6;
int32_t v7;
tn_arr * t944 = tn_arr_new(0, 4, 150994989);
tn_arr * t945 = tn_arr_new(0, 4, 150994989);
S_8_Mesh * t946 = tn_alloc(sizeof(S_8_Mesh));
t946->f0 = t944;
t946->f1 = t945;
v1 = t946;
tn_side sv0; tn_side_enter(&sv0);
char *m947 = tn_mark();
{
for (v2 = 0; v2 < 57; v2++) { tn_release(m947);
tn_side sv1; tn_side_enter(&sv1);
char *m949 = tn_mark();
{
for (v3 = 0; v3 < 13; v3++) { tn_release(m949);
v4 = (((((float)v2) / (56.0f)) * (2.0f)) * (3.1415927f));
v5 = (((((float)v3) / (12.0f)) * (2.0f)) * (3.1415927f));
float t951 = f_cos_solids(v4);
float t952 = f_cos_solids(v5);
float t953 = f_sin_solids(v5);
float t954 = f_sin_solids(v4);
float t955 = f_cos_solids(v5);
S_vec3 t956 = f_shader_new_vec3_float_float_float((t951 * t952), t953, (t954 * t955));
v6 = t956;
float t957 = f_cos_solids(v4);
float t958 = f_sin_solids(v4);
S_vec3 t959 = f_shader_new_vec3_float_float_float(t957, (0.0f), t958);
S_vec3 t960 = f_shader_mul_vec3_float(v6, v0);
S_vec3 t961 = f_shader_add_vec3_vec3(t959, t960);
tn_ks = &sv0; tn_ksd = 0;
int32_t t962 = f__corner_meshes(v1, t961, v6);
v7 = t962;
}
tn_release(m949);
}
tn_side_exit(&sv1);
}
tn_release(m947);
}
tn_side_exit(&sv0);
f__weave(v1, 56, 12, 0);
return v1;
}
static S_8_Mesh * f_rounded(S_vec3 v0, float v1) {
S_8_Mesh * v2;
int32_t v3;
int32_t v4;
S_vec3 v5;
int32_t v6;
int32_t v7;
int32_t v8;
float v9;
float v10;
S_vec3 v11;
float v12;
float v13;
float v14;
int32_t v15;
int32_t v16;
float v17;
S_vec3 v18;
float v19;
int32_t v20;
int32_t v21;
int32_t v22;
int32_t v23;
tn_arr * t963 = tn_arr_new(0, 4, 150995006);
tn_arr * t964 = tn_arr_new(0, 4, 150995006);
S_8_Mesh * t965 = tn_alloc(sizeof(S_8_Mesh));
t965->f0 = t963;
t965->f1 = t964;
v2 = t965;
v3 = (4 * (3 + 1));
v4 = (2 * (3 + 1));
S_vec3 t966 = f_shader_mul_vec3_float(v0, (0.5f));
S_vec3 t967 = f_shader_new_vec3_float_float_float(v1, v1, v1);
S_vec3 t968 = f_shader_sub_vec3_vec3(t966, t967);
v5 = t968;
int32_t t969 = (v3 + 1);
tn_side sv0; tn_side_enter(&sv0);
char *m970 = tn_mark();
{
for (v6 = 0; v6 < t969; v6++) { tn_release(m970);
int32_t t972 = v4;
tn_side sv1; tn_side_enter(&sv1);
char *m973 = tn_mark();
{
for (v7 = 0; v7 < t972; v7++) { tn_release(m973);
int32_t t975 = (3 + 1);
int32_t t976 = (v6 / t975);
v8 = (t976 % 4);
int32_t t977 = (3 + 1);
v9 = (((((float)v8) + (((float)(v6 % t977)) / ((float)3))) * (3.1415927f)) / (2.0f));
int32_t t978;
uint8_t t979 = (v7 <= 3);
switch (t979) {
case INT64_C(1):
{
t978 = v7;
break;
}
default: {
t978 = (v7 - 1);
break;
}
}
v10 = ((((float)t978) * (3.1415927f)) / ((float)(2 * 3)));
float t980 = f_cos_solids(v9);
float t981 = f_sin_solids(v10);
float t982 = f_cos_solids(v10);
float t983 = f_sin_solids(v9);
float t984 = f_sin_solids(v10);
S_vec3 t985 = f_shader_new_vec3_float_float_float((t980 * t981), t982, (t983 * t984));
v11 = t985;
float t986;
uint8_t t987 = (v8 == 0);
if (!t987) {
t987 = (v8 == 3);
}
uint8_t t988 = t987;
switch (t988) {
case INT64_C(1):
{
float t989 = v5.f0;
t986 = t989;
break;
}
default: {
float t990 = v5.f0;
t986 = (- t990);
break;
}
}
v12 = t986;
float t991;
uint8_t t992 = (v7 <= 3);
switch (t992) {
case INT64_C(1):
{
float t993 = v5.f1;
t991 = t993;
break;
}
default: {
float t994 = v5.f1;
t991 = (- t994);
break;
}
}
v13 = t991;
float t995;
uint8_t t996 = (v8 < 2);
switch (t996) {
case INT64_C(1):
{
float t997 = v5.f2;
t995 = t997;
break;
}
default: {
float t998 = v5.f2;
t995 = (- t998);
break;
}
}
v14 = t995;
S_vec3 t999 = f_shader_new_vec3_float_float_float(v12, v13, v14);
S_vec3 t1000 = f_shader_mul_vec3_float(v11, v1);
S_vec3 t1001 = f_shader_add_vec3_vec3(t999, t1000);
tn_ks = &sv0; tn_ksd = 0;
int32_t t1002 = f__corner_meshes(v2, t1001, v11);
v15 = t1002;
}
tn_release(m973);
}
tn_side_exit(&sv1);
}
tn_release(m970);
}
tn_side_exit(&sv0);
f__weave(v2, v3, (v4 - 1), 1);
tn_side sv2; tn_side_enter(&sv2);
char *m1003 = tn_mark();
{
for (v16 = 0; v16 < 2; v16++) { tn_release(m1003);
float t1005;
uint8_t t1006 = (v16 == 0);
switch (t1006) {
case INT64_C(1):
{
t1005 = (1.0f);
break;
}
default: {
t1005 = (-1.0f);
break;
}
}
v17 = t1005;
S_vec3 t1007 = f_shader_new_vec3_float_float_float((0.0f), v17, (0.0f));
v18 = t1007;
float t1008 = v0.f1;
v19 = ((v17 * t1008) / (2.0f));
float t1009 = v5.f0;
float t1010 = v5.f2;
S_vec3 t1011 = f_shader_new_vec3_float_float_float(t1009, v19, t1010);
tn_ks = &sv2; tn_ksd = 0;
int32_t t1012 = f__corner_meshes(v2, t1011, v18);
v20 = t1012;
float t1013 = v5.f0;
float t1014 = v5.f2;
S_vec3 t1015 = f_shader_new_vec3_float_float_float((- t1013), v19, t1014);
tn_ks = &sv2; tn_ksd = 0;
int32_t t1016 = f__corner_meshes(v2, t1015, v18);
v21 = t1016;
float t1017 = v5.f0;
float t1018 = v5.f2;
S_vec3 t1019 = f_shader_new_vec3_float_float_float((- t1017), v19, (- t1018));
tn_ks = &sv2; tn_ksd = 0;
int32_t t1020 = f__corner_meshes(v2, t1019, v18);
v22 = t1020;
float t1021 = v5.f0;
float t1022 = v5.f2;
S_vec3 t1023 = f_shader_new_vec3_float_float_float(t1021, v19, (- t1022));
tn_ks = &sv2; tn_ksd = 0;
int32_t t1024 = f__corner_meshes(v2, t1023, v18);
v23 = t1024;
if ((v16 == 0)) {
tn_ks = &sv2; tn_ksd = 0;
f__triangle(v2, v20, v22, v21);
tn_ks = &sv2; tn_ksd = 0;
f__triangle(v2, v20, v23, v22);
} else {
tn_ks = &sv2; tn_ksd = 0;
f__triangle(v2, v20, v21, v22);
tn_ks = &sv2; tn_ksd = 0;
f__triangle(v2, v20, v22, v23);
}
}
tn_release(m1003);
}
tn_side_exit(&sv2);
return v2;
}
static void f__face(S_8_Mesh * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3) {
S_vec3 v4;
int32_t v5;
S_vec3 v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t1025 = f_shader_sub_vec3_vec3(v2, v1);
S_vec3 t1026 = f_shader_sub_vec3_vec3(v3, v1);
S_vec3 t1027 = f_cross(t1025, t1026);
S_vec3 t1028 = f_unit(t1027);
v4 = t1028;
tn_side sv0; tn_side_enter(&sv0);
char *m1029 = tn_mark();
{
for (v5 = 0; v5 < 2; v5++) { tn_release(m1029);
S_vec3 t1031;
uint8_t t1032 = (v5 == 0);
switch (t1032) {
case INT64_C(1):
{
t1031 = v4;
break;
}
default: {
S_vec3 t1033 = f_shader_neg_vec3(v4);
t1031 = t1033;
break;
}
}
v6 = t1031;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
int32_t t1034 = f__corner_meshes(v0, v1, v6);
v7 = t1034;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
int32_t t1035 = f__corner_meshes(v0, v2, v6);
v8 = t1035;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
int32_t t1036 = f__corner_meshes(v0, v3, v6);
v9 = t1036;
if ((v5 == 0)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__triangle(v0, v7, v8, v9);
} else {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__triangle(v0, v7, v9, v8);
}
}
tn_release(m1029);
}
tn_side_exit(&sv0);
}
static S_8_Mesh * f_plate_meshes(void) {
S_8_Mesh * v0;
tn_arr * v1;
S_vec3 v2;
int32_t v3;
S_vec3 v4;
S_vec3 v5;
tn_arr * t1037 = tn_arr_new(0, 4, 150995056);
tn_arr * t1038 = tn_arr_new(0, 4, 150995056);
S_8_Mesh * t1039 = tn_alloc(sizeof(S_8_Mesh));
t1039->f0 = t1037;
t1039->f1 = t1038;
v0 = t1039;
S_vec3 t1040 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t1041 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
S_vec3 t1042 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
tn_arr * t1043 = tn_arr_new(3, sizeof(S_vec3), 150995057);
((S_vec3 *)t1043->p)[0] = t1040;
((S_vec3 *)t1043->p)[1] = t1041;
((S_vec3 *)t1043->p)[2] = t1042;
v1 = t1043;
S_vec3 t1044 = f_shader_new_vec3_float_float_float((0.0f), (-1.0f), (0.0f));
v2 = t1044;
int64_t t1045 = (int64_t)0;
if (__builtin_expect((uint64_t)t1045 >= (uint64_t)v1->len, 0)) tn_panic(1, 150995059, t1045, v1->len);
S_vec3 t1046 = ((S_vec3 *)v1->p)[t1045];
int64_t t1047 = (int64_t)2;
if (__builtin_expect((uint64_t)t1047 >= (uint64_t)v1->len, 0)) tn_panic(1, 150995059, t1047, v1->len);
S_vec3 t1048 = ((S_vec3 *)v1->p)[t1047];
int64_t t1049 = (int64_t)1;
if (__builtin_expect((uint64_t)t1049 >= (uint64_t)v1->len, 0)) tn_panic(1, 150995059, t1049, v1->len);
S_vec3 t1050 = ((S_vec3 *)v1->p)[t1049];
f__face(v0, t1046, t1048, t1050);
int64_t t1051 = (int64_t)0;
if (__builtin_expect((uint64_t)t1051 >= (uint64_t)v1->len, 0)) tn_panic(1, 150995060, t1051, v1->len);
S_vec3 t1052 = ((S_vec3 *)v1->p)[t1051];
S_vec3 t1053 = f_shader_add_vec3_vec3(t1052, v2);
int64_t t1054 = (int64_t)1;
if (__builtin_expect((uint64_t)t1054 >= (uint64_t)v1->len, 0)) tn_panic(1, 150995060, t1054, v1->len);
S_vec3 t1055 = ((S_vec3 *)v1->p)[t1054];
S_vec3 t1056 = f_shader_add_vec3_vec3(t1055, v2);
int64_t t1057 = (int64_t)2;
if (__builtin_expect((uint64_t)t1057 >= (uint64_t)v1->len, 0)) tn_panic(1, 150995060, t1057, v1->len);
S_vec3 t1058 = ((S_vec3 *)v1->p)[t1057];
S_vec3 t1059 = f_shader_add_vec3_vec3(t1058, v2);
f__face(v0, t1053, t1056, t1059);
tn_side sv0; tn_side_enter(&sv0);
char *m1060 = tn_mark();
{
for (v3 = 0; v3 < 3; v3++) { tn_release(m1060);
int64_t t1062 = (int64_t)v3;
if (__builtin_expect((uint64_t)t1062 >= (uint64_t)v1->len, 0)) tn_panic(1, 150995062, t1062, v1->len);
S_vec3 t1063 = ((S_vec3 *)v1->p)[t1062];
v4 = t1063;
int32_t t1064 = (v3 + 1);
int64_t t1065 = (int64_t)(t1064 % 3);
if (__builtin_expect((uint64_t)t1065 >= (uint64_t)v1->len, 0)) tn_panic(1, 150995063, t1065, v1->len);
S_vec3 t1066 = ((S_vec3 *)v1->p)[t1065];
v5 = t1066;
S_vec3 t1067 = f_shader_add_vec3_vec3(v5, v2);
tn_ks = &sv0; tn_ksd = 0;
f__face(v0, v4, v5, t1067);
S_vec3 t1068 = f_shader_add_vec3_vec3(v5, v2);
S_vec3 t1069 = f_shader_add_vec3_vec3(v4, v2);
tn_ks = &sv0; tn_ksd = 0;
f__face(v0, v4, t1068, t1069);
}
tn_release(m1060);
}
tn_side_exit(&sv0);
return v0;
}
static inline float f__chance(int32_t v0, int32_t v1) {
uint64_t t1070 = f__mix_noise(((((uint64_t)(((int64_t)v0) + INT64_C(500))) * UINT64_C(1009)) + ((uint64_t)(((int64_t)v1) + INT64_C(500)))));
uint64_t t1071 = UINT64_C(1000);
if (__builtin_expect(t1071 == 0, 0)) tn_panic(2, 150995070, 0, 0);
return (((float)(t1070 % t1071)) * (0.001f));
}
static tn_arr * f_slabs_meshes(float v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
int32_t v4;
float v5;
float v6;
float v7;
float v8;
float v9;
float v10;
float v11;
tn_arr * t1072 = tn_arr_new(0, 4, 150995074);
v1 = t1072;
int32_t t1073 = tn_f2i32(v0);
int32_t t1074; if (__builtin_expect(__builtin_add_overflow(t1073, 1, &t1074), 0)) tn_panic(217, 150995075, 0, 0);
v2 = t1074;
int32_t t1075 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m1076 = tn_mark();
int32_t t1077 = (- v2);
{
for (v3 = t1077; v3 < t1075; v3++) { tn_release(m1076);
int32_t t1079 = v2;
tn_side sv1; tn_side_enter(&sv1);
char *m1080 = tn_mark();
int32_t t1081 = (- v2);
{
for (v4 = t1081; v4 < t1079; v4++) { tn_release(m1080);
v5 = (((float)v4) + (0.5f));
v6 = (((float)v3) + (0.5f));
float t1083 = fabsf(v5);
v7 = (t1083 + (0.5f));
float t1084 = fabsf(v6);
v8 = (t1084 + (0.5f));
float t1085 = sqrtf(((v7 * v7) + (v8 * v8)));
if (((uint8_t)tn_lt_f32(v0, t1085))) {
continue;
}
float t1086 = f__chance(v4, v3);
v9 = ((0.34f) + ((0.08f) * t1086));
float t1087 = f__chance(v3, v4);
v10 = ((0.015f) * t1087);
int32_t t1088; if (__builtin_expect(__builtin_add_overflow(v4, 7, &t1088), 0)) tn_panic(217, 150995085, 0, 0);
float t1089 = f__chance(t1088, v3);
tn_arr * t1090 = tn_arr_new(6, 4, 150995085);
((float *)t1090->p)[0] = v5;
((float *)t1090->p)[1] = v6;
((float *)t1090->p)[2] = ((0.08f) + ((0.012f) * t1089));
((float *)t1090->p)[3] = (v9 + v10);
((float *)t1090->p)[4] = v9;
((float *)t1090->p)[5] = (v9 - (0.02f));
tn_arr * t1091 = t1090;
for (int64_t it1091 = 0; it1091 < t1091->len; it1091++) { 
v11 = ((float *)t1091->p)[it1091];
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
((float *)v1->p)[v1->len++] = v11;
}


}
tn_release(m1080);
}
tn_side_exit(&sv1);
}
tn_release(m1076);
}
tn_side_exit(&sv0);
return v1;
}
static void f__reactor(S_18_Solids * v0, int32_t v1, int32_t v2, int32_t v3, float v4, float v5, int32_t v6, float v7) {
float v8;
float v9;
float v10;
int32_t v11;
float v12;
uint8_t v13;
S_vec3 v14;
int32_t v15;
float v16;
float v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t1093;
uint8_t t1094 = (v3 != 0);
if (t1094) {
t1094 = (v2 != 0);
}
uint8_t t1095 = t1094;
switch (t1095) {
case INT64_C(1):
{
t1093 = (((float)v3) / (58.0f));
break;
}
default: {
t1093 = (0.0f);
break;
}
}
v8 = t1093;
float t1096 = f_sin_solids((v4 * (70.0f)));
v9 = ((v8 * (0.07f)) * t1096);
S_vec3 t1097 = f_shader_new_vec3_float_float_float(v5, (0.0f), (0.0f));
S_vec3 t1098 = f_shader_new_vec3_float_float_float(v5, (0.35f), (0.0f));
S_18_Paint t1099 = f_plain(5005176);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1097, t1098, (1.25f), t1099);
S_vec3 t1100 = f_shader_new_vec3_float_float_float(v5, (0.35f), (0.0f));
S_vec3 t1101 = f_shader_new_vec3_float_float_float(v5, (0.6f), (0.0f));
S_18_Paint t1102 = f_plain(1713720);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1100, t1101, (0.95f), t1102);
S_vec3 t1103 = f_shader_new_vec3_float_float_float(v5, (0.36f), (0.0f));
S_vec3 t1104 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_18_Paint t1105 = f_lit(v6, (0.6f));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t1103, t1104, (1.12f), (0.05f), t1105);
float t1106 = f_sin_solids(((v4 * (2.0f)) + v7));
v10 = ((2.5f) + ((0.09f) * t1106));
S_vec3 t1107 = f_shader_new_vec3_float_float_float((v5 + v9), (v10 - (1.15f)), (0.0f));
S_vec3 t1108 = f_shader_new_vec3_float_float_float((v5 + v9), (v10 + (1.25f)), (0.0f));
int32_t t1109;
uint8_t t1110 = (v8 > (0.5f));
switch (t1110) {
case INT64_C(1):
{
t1109 = 16744815;
break;
}
default: {
t1109 = v6;
break;
}
}
S_18_Paint t1111 = f_paint(t1109, ((0.35f) + ((0.4f) * v8)), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_crystal(v0, t1107, t1108, (0.68f), t1111);
tn_side sv0; tn_side_enter(&sv0);
char *m1112 = tn_mark();
{
for (v11 = 0; v11 < 10; v11++) { tn_release(m1112);
v12 = ((((((float)v11) + (0.5f)) * (3.1415927f)) / (5.0f)) + ((3.1415927f) / (2.0f)));
int32_t t1114; if (__builtin_expect(__builtin_add_overflow(v1, 9, &t1114), 0)) tn_panic(217, 167772178, 0, 0);
v13 = (v11 < (t1114 / 10));
float t1115 = f_cos_solids(v12);
float t1116 = f_sin_solids(v12);
S_vec3 t1117 = f_shader_new_vec3_float_float_float((v5 + ((1.5f) * t1115)), v10, ((1.5f) * t1116));
v14 = t1117;
S_vec3 t1118 = f_shader_new_vec3_float_float_float((0.16f), (0.62f), (0.34f));
int32_t t1119;
uint8_t t1120 = v13;
switch (t1120) {
case INT64_C(1):
{
t1119 = v6;
break;
}
default: {
t1119 = 1713720;
break;
}
}
float t1121;
uint8_t t1122 = v13;
switch (t1122) {
case INT64_C(1):
{
t1121 = (0.55f);
break;
}
default: {
t1121 = (0.0f);
break;
}
}
S_18_Paint t1123 = f_lit(t1119, t1121);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_block(v0, v14, t1118, t1123, (- v12), (0.05f));
}
tn_release(m1112);
}
tn_side_exit(&sv0);
if (((uint8_t)tn_lt_f32((0.0f), v8))) {
int32_t t1124 = (v2 / 5);
tn_side sv1; tn_side_enter(&sv1);
char *m1125 = tn_mark();
{
for (v15 = 0; v15 < t1124; v15++) { tn_release(m1125);
v16 = ((((float)v15) * (2.1f)) + (0.6f));
v17 = ((1.0f) + (((1.0f) - v8) * (2.2f)));
float t1127 = f_cos_solids(v16);
float t1128 = f_sin_solids(v16);
S_vec3 t1129 = f_shader_new_vec3_float_float_float((v5 + (t1127 * v17)), ((v10 + (0.6f)) + (((1.0f) - v8) * (1.2f))), (t1128 * v17));
float t1130 = f_cos_solids(v16);
float t1131 = f_sin_solids(v16);
S_vec3 t1132 = f_shader_new_vec3_float_float_float((v5 + (t1130 * v17)), ((v10 + (1.0f)) + (((1.0f) - v8) * (1.2f))), (t1131 * v17));
S_18_Paint t1133 = f_lit(16744815, (0.9f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_crystal(v0, t1129, t1132, (0.11f), t1133);
}
tn_release(m1125);
}
tn_side_exit(&sv1);
}
if (((uint8_t)tn_lt_f32((0.0f), v8))) {
S_vec3 t1134 = f_shader_new_vec3_float_float_float(v5, v10, (0.0f));
S_vec3 t1135 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_18_Paint t1136 = f_glass(16744815, (0.9f), ((0.3f) + ((0.6f) * v8)));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t1134, t1135, ((1.7f) + (((1.0f) - v8) * (1.4f))), (0.03f), t1136);
}
}
static void f_picture_nexus(S_18_Solids * v0, float v1, uint8_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7) {
float v8;
float v9;
float v10;
float v11;
float v12;
int32_t v13;
float v14;
float v15;
int32_t v16;
float v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v8 = (2.5f);
v9 = (3.6f);
S_0globals * t1137 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1138 = t1137->f0;
tn_arr * t1139 = t1138;
tn_side sv0; tn_side_enter(&sv0);
char *m1140 = tn_mark();
for (int64_t it1139 = 0; it1139 < t1139->len; it1139++) { tn_release(m1140);
v10 = ((float *)t1139->p)[it1139];
v11 = v10;
float t1142;
uint8_t t1143 = v2;
switch (t1143) {
case INT64_C(1):
{
t1142 = (0.0f);
break;
}
default: {
t1142 = v11;
break;
}
}
v12 = t1142;
S_vec3 t1144 = f_shader_new_vec3_float_float_float((v11 * (2.6f)), v8, (0.0f));
S_vec3 t1145 = f_shader_new_vec3_float_float_float(v12, v8, (0.0f));
int32_t t1146;
uint8_t t1147 = v2;
switch (t1147) {
case INT64_C(1):
{
t1146 = 6680515;
break;
}
default: {
t1146 = 9875145;
break;
}
}
float t1148;
uint8_t t1149 = v2;
switch (t1149) {
case INT64_C(1):
{
t1148 = (0.25f);
break;
}
default: {
t1148 = (0.0f);
break;
}
}
S_18_Paint t1150 = f_paint(t1146, t1148, (0.35f), (0.8f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t1144, t1145, (0.16f), t1150);
S_vec3 t1151 = f_shader_new_vec3_float_float_float((v11 * (2.55f)), v8, (0.0f));
S_vec3 t1152 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
S_18_Paint t1153 = f_paint(9875145, (0.0f), (1.0f), (0.7f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ring_solids(v0, t1151, t1152, (0.3f), (0.08f), t1153);
if ((!v2)) {
S_vec3 t1154 = f_shader_new_vec3_float_float_float((v11 * (1.0f)), v8, (0.0f));
S_vec3 t1155 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
S_18_Paint t1156 = f_lit(16744815, (0.7f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ring_solids(v0, t1154, t1155, (0.19f), (0.05f), t1156);
tn_side sv1; tn_side_enter(&sv1);
char *m1157 = tn_mark();
{
for (v13 = 0; v13 < 4; v13++) { tn_release(m1157);
v14 = ((((float)v13) * (1.57f)) + v11);
float t1159 = f_sin_solids(((v1 * (9.0f)) + (((float)v13) * (2.0f))));
float t1160 = fabsf(t1159);
v15 = ((0.12f) + ((0.1f) * t1160));
S_vec3 t1161 = f_shader_new_vec3_float_float_float((v11 * (0.98f)), v8, (0.0f));
float t1162 = f_sin_solids(v14);
float t1163 = f_cos_solids(v14);
S_vec3 t1164 = f_shader_new_vec3_float_float_float((v11 * (0.72f)), (v8 + (t1162 * v15)), (t1163 * v15));
S_18_Paint t1165 = f_lit(16744815, (0.9f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t1161, t1164, (0.018f), t1165);
}
tn_release(m1157);
}
tn_side_exit(&sv1);
}
}
tn_release(m1140);
tn_side_exit(&sv0);
if (v2) {
tn_side sv2; tn_side_enter(&sv2);
char *m1166 = tn_mark();
{
for (v16 = 0; v16 < 6; v16++) { tn_release(m1166);
float t1168 = f_rest(((v1 * (1.6f)) + (((float)v16) * (0.833f))), (5.0f));
S_vec3 t1169 = f_shader_new_vec3_float_float_float(((-2.5f) + t1168), v8, (0.0f));
S_18_Paint t1170 = f_lit(15922943, (1.0f));
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_ball(v0, t1169, (0.1f), t1170);
}
tn_release(m1166);
}
tn_side_exit(&sv2);
}
tn_ks = ks; tn_ksd = 0;
f__reactor(v0, v3, v4, v7, v1, (- v9), 7649279, (0.0f));
tn_ks = ks; tn_ksd = 0;
f__reactor(v0, v5, v6, v7, v1, v9, 11639551, (1.0f));
float t1171;
uint8_t t1172 = (v7 > 48);
switch (t1172) {
case INT64_C(1):
{
t1171 = (0.25f);
break;
}
default: {
t1171 = (0.0f);
break;
}
}
v17 = t1171;
S_vec3 t1173 = f_shader_new_vec3_float_float_float((- v9), (0.0f), (4.6f));
S_vec3 t1174 = f_shader_new_vec3_float_float_float((- v9), (1.0f), (4.6f));
S_18_Paint t1175 = f_plain(5005176);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1173, t1174, (0.35f), t1175);
S_vec3 t1176 = f_shader_new_vec3_float_float_float((- v9), (1.4f), ((4.7f) + v17));
S_vec3 t1177 = f_shader_new_vec3_float_float_float((0.7f), (0.6f), (1.2f));
S_18_Paint t1178 = f_paint(9875145, (0.0f), (1.0f), (0.6f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1176, t1177, t1178, (0.0f), (0.12f));
S_vec3 t1179 = f_shader_new_vec3_float_float_float((- v9), (1.45f), ((4.2f) + v17));
S_vec3 t1180 = f_shader_new_vec3_float_float_float((- v9), (1.6f), ((3.3f) + v17));
S_18_Paint t1181 = f_paint(1713720, (0.0f), (1.0f), (0.6f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1179, t1180, (0.13f), t1181);
if ((v7 > 46)) {
S_vec3 t1182 = f_shader_new_vec3_float_float_float((- v9), (1.6f), (3.3f));
S_vec3 t1183 = f_shader_new_vec3_float_float_float((- v9), v8, (0.4f));
S_18_Paint t1184 = f_lit(16744815, (1.0f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1182, t1183, (0.07f), t1184);
}
}
static inline S_vec3 f__limb(float v0) {
S_vec3 t1185 = f_shader_new_vec3_float_float_float((((-5.2f) + (1.25f)) - (((0.55f) * v0) * v0)), ((1.35f) + ((1.15f) * v0)), (0.18f));
return t1185;
}
static void f__sword(S_18_Solids * v0, S_vec3 v1, S_vec3 v2) {
S_vec3 v3;
S_vec3 v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t1186 = f_shader_sub_vec3_vec3(v2, v1);
S_vec3 t1187 = f_unit(t1186);
v3 = t1187;
S_vec3 t1188 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.01f));
S_vec3 t1189 = f_cross(v3, t1188);
S_vec3 t1190 = f_unit(t1189);
v4 = t1190;
S_vec3 t1191 = f_shader_mul_vec3_float(v3, (0.18f));
S_vec3 t1192 = f_shader_sub_vec3_vec3(v1, t1191);
S_vec3 t1193 = f_shader_mul_vec3_float(v3, (0.18f));
S_vec3 t1194 = f_shader_add_vec3_vec3(v1, t1193);
S_18_Paint t1195 = f_plain(11038780);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1192, t1194, (0.05f), t1195);
S_vec3 t1196 = f_shader_mul_vec3_float(v3, (0.2f));
S_vec3 t1197 = f_shader_add_vec3_vec3(v1, t1196);
S_vec3 t1198 = f_shader_mul_vec3_float(v4, (0.24f));
S_vec3 t1199 = f_shader_sub_vec3_vec3(t1197, t1198);
S_vec3 t1200 = f_shader_mul_vec3_float(v3, (0.2f));
S_vec3 t1201 = f_shader_add_vec3_vec3(v1, t1200);
S_vec3 t1202 = f_shader_mul_vec3_float(v4, (0.24f));
S_vec3 t1203 = f_shader_add_vec3_vec3(t1201, t1202);
S_18_Paint t1204 = f_plain(15773760);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1199, t1203, (0.045f), t1204);
S_vec3 t1205 = f_shader_mul_vec3_float(v3, (0.2f));
S_vec3 t1206 = f_shader_add_vec3_vec3(v1, t1205);
S_18_Paint t1207 = f_paint(15922943, (0.1f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_cone(v0, t1206, v2, (0.075f), t1207);
S_vec3 t1208 = f_shader_mul_vec3_float(v3, (0.2f));
S_vec3 t1209 = f_shader_sub_vec3_vec3(v1, t1208);
S_18_Paint t1210 = f_plain(15773760);
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t1209, (0.07f), t1210);
}
static void f_picture_oath(S_18_Solids * v0, float v1, uint8_t v2, uint8_t v3, uint8_t v4, int32_t v5, int32_t v6) {
int32_t v7;
float v8;
float v9;
float v10;
float v11;
int32_t v12;
float v13;
float v14;
float v15;
int32_t v16;
float v17;
float v18;
int32_t v19;
float v20;
int32_t v21;
float v22;
float v23;
float v24;
S_vec3 v25;
float v26;
float v27;
float v28;
float v29;
float v30;
float v31;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t1211;
uint8_t t1212 = v2;
switch (t1212) {
case INT64_C(1):
{
t1211 = 6680515;
break;
}
default: {
t1211 = 16744815;
break;
}
}
v7 = t1211;
v8 = (-5.2f);
v9 = (3.6f);
v10 = (1.35f);
float t1213;
uint8_t t1214 = (v5 != 0);
switch (t1214) {
case INT64_C(1):
{
float t1215 = tn_min_f32((1.0f), (((54.0f) - ((float)v5)) / (24.0f)));
t1213 = t1215;
break;
}
default: {
t1213 = (0.0f);
break;
}
}
v11 = t1213;
S_vec3 t1216 = f_shader_new_vec3_float_float_float(v8, (0.0f), (0.0f));
S_18_Paint t1217 = f_plain(16761960);
tn_ks = ks; tn_ksd = 0;
f_robot(v0, t1216, ((3.1415927f) / (2.0f)), t1217, (0.0f), (1.1f));
tn_side sv0; tn_side_enter(&sv0);
char *m1218 = tn_mark();
int32_t t1219 = (-6);
{
for (v12 = t1219; v12 < 6; v12++) { tn_release(m1218);
S_vec3 t1221 = f__limb((((float)v12) / (6.0f)));
S_vec3 t1222 = f__limb((((float)(v12 + 1)) / (6.0f)));
float t1223 = ((float)v12);
float t1224 = fabsf(t1223);
S_18_Paint t1225 = f_plain(11038780);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t1221, t1222, ((0.055f) - ((0.004f) * t1224)), t1225);
}
tn_release(m1218);
}
tn_side_exit(&sv0);
float t1226;
uint8_t t1227 = (v5 != 0);
switch (t1227) {
case INT64_C(1):
{
t1226 = (0.0f);
break;
}
default: {
t1226 = (0.42f);
break;
}
}
v13 = t1226;
S_0globals * t1228 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1229 = t1228->f0;
tn_arr * t1230 = t1229;
tn_side sv1; tn_side_enter(&sv1);
char *m1231 = tn_mark();
for (int64_t it1230 = 0; it1230 < t1230->len; it1230++) { tn_release(m1231);
v14 = ((float *)t1230->p)[it1230];
v15 = v14;
S_vec3 t1233 = f__limb(v15);
S_vec3 t1234 = f_shader_new_vec3_float_float_float(((v8 + (0.7f)) - v13), v10, (0.18f));
S_18_Paint t1235 = f_plain(15922943);
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_rod(v0, t1233, t1234, (0.012f), t1235);
}
tn_release(m1231);
tn_side_exit(&sv1);
S_vec3 t1236 = f_shader_new_vec3_float_float_float((v8 - (0.9f)), (0.3f), (-1.0f));
S_vec3 t1237 = f_shader_new_vec3_float_float_float((0.5f), (0.6f), (0.5f));
S_18_Paint t1238 = f_plain(11038780);
tn_ks = ks; tn_ksd = 0;
f_box(v0, t1236, t1237, t1238);
tn_side sv2; tn_side_enter(&sv2);
char *m1239 = tn_mark();
{
for (v16 = 0; v16 < 4; v16++) { tn_release(m1239);
S_vec3 t1241 = f_shader_new_vec3_float_float_float(((v8 - (1.0f)) + ((0.08f) * ((float)v16))), (0.4f), (-1.0f));
S_vec3 t1242 = f_shader_new_vec3_float_float_float(((v8 - (1.05f)) + ((0.12f) * ((float)v16))), (1.3f), (-1.05f));
S_18_Paint t1243 = f_plain(9875145);
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_rod(v0, t1241, t1242, (0.02f), t1243);
}
tn_release(m1239);
}
tn_side_exit(&sv2);
S_vec3 t1244 = f_shader_new_vec3_float_float_float(v9, (0.0f), (0.0f));
S_vec3 t1245 = f_shader_new_vec3_float_float_float(v9, (0.16f), (0.0f));
S_18_Paint t1246 = f_plain(5005176);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1244, t1245, (1.35f), t1246);
S_vec3 t1247 = f_shader_new_vec3_float_float_float(v9, (0.16f), (0.0f));
S_18_Paint t1248 = f_paint(8300250, (0.0f), (1.0f), (0.8f));
tn_ks = ks; tn_ksd = 0;
f_robot(v0, t1247, ((- (3.1415927f)) / (2.0f)), t1248, (0.0f), (1.25f));
S_vec3 t1249 = f_shader_new_vec3_float_float_float(v9, (2.62f), (0.0f));
S_vec3 t1250 = f_shader_new_vec3_float_float_float((0.62f), (0.22f), (0.12f));
S_18_Paint t1251 = f_plain(16761960);
tn_ks = ks; tn_ksd = 0;
f_box(v0, t1249, t1250, t1251);
tn_arr * t1252 = tn_arr_new(2, 4, 184549423);
((float *)t1252->p)[0] = (-0.55f);
((float *)t1252->p)[1] = (0.55f);
tn_arr * t1253 = f_each(t1252);
tn_arr * t1254 = t1253;
tn_side sv3; tn_side_enter(&sv3);
char *m1255 = tn_mark();
for (int64_t it1254 = 0; it1254 < t1254->len; it1254++) { tn_release(m1255);
v17 = ((float *)t1254->p)[it1254];
v18 = v17;
S_vec3 t1257 = f_shader_new_vec3_float_float_float(v9, (1.68f), v18);
S_18_Paint t1258 = f_paint(9875145, (0.0f), (1.0f), (0.9f));
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_ball(v0, t1257, (0.24f), t1258);
}
tn_release(m1255);
tn_side_exit(&sv3);
S_vec3 t1259 = f_shader_new_vec3_float_float_float((v9 - (0.36f)), (1.36f), (0.0f));
S_18_Paint t1260 = f_lit(v7, (0.9f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t1259, (0.15f), t1260);
if (v2) {
S_vec3 t1261 = f_shader_new_vec3_float_float_float(v9, (1.55f), (0.0f));
S_18_Paint t1262 = f_paint(6680515, (0.35f), (0.16f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t1261, (2.05f), t1262);
tn_side sv4; tn_side_enter(&sv4);
char *m1263 = tn_mark();
{
for (v19 = 0; v19 < 3; v19++) { tn_release(m1263);
v20 = ((v1 * (0.5f)) + (((float)v19) * (1.047f)));
S_vec3 t1265 = f_shader_new_vec3_float_float_float(v9, (1.55f), (0.0f));
float t1266 = f_cos_solids(v20);
float t1267 = f_sin_solids(v20);
S_vec3 t1268 = f_shader_new_vec3_float_float_float(t1266, (0.45f), t1267);
S_18_Paint t1269 = f_lit(6680515, (0.9f));
tn_ks = (ks ? ks : &sv4); tn_ksd = 0;
f_ring_solids(v0, t1265, t1268, (2.06f), (0.02f), t1269);
}
tn_release(m1263);
}
tn_side_exit(&sv4);
}
if (v3) {
S_vec3 t1270 = f_shader_new_vec3_float_float_float((v9 - (0.35f)), (1.05f), (0.72f));
S_vec3 t1271 = f_shader_new_vec3_float_float_float((v9 - (1.1f)), (2.75f), (0.95f));
tn_ks = ks; tn_ksd = 0;
f__sword(v0, t1270, t1271);
} else {
S_vec3 t1272 = f_shader_new_vec3_float_float_float((v9 + (0.4f)), (0.3f), (2.6f));
S_vec3 t1273 = f_shader_new_vec3_float_float_float((0.8f), (0.6f), (0.5f));
S_18_Paint t1274 = f_plain(9277593);
tn_ks = ks; tn_ksd = 0;
f_box(v0, t1272, t1273, t1274);
S_vec3 t1275 = f_shader_new_vec3_float_float_float((v9 + (0.4f)), (1.75f), (2.6f));
S_vec3 t1276 = f_shader_new_vec3_float_float_float((v9 + (0.4f)), (0.45f), (2.6f));
tn_ks = ks; tn_ksd = 0;
f__sword(v0, t1275, t1276);
}
if ((v6 != 0)) {
tn_side sv5; tn_side_enter(&sv5);
char *m1277 = tn_mark();
{
for (v21 = 0; v21 < 14; v21++) { tn_release(m1277);
v22 = (((float)v21) * (0.449f));
float t1279 = f_sin_solids((((float)v21) * (2.3f)));
v23 = t1279;
int32_t t1280; if (__builtin_expect(__builtin_sub_overflow(40, v6, &t1280), 0)) tn_panic(217, 184549447, 0, 0);
v24 = ((2.05f) + (((float)t1280) * (0.035f)));
float t1281 = f_cos_solids(v22);
float t1282 = f_sin_solids(v22);
S_vec3 t1283 = f_shader_new_vec3_float_float_float((v9 + (v24 * t1281)), ((1.7f) + ((v23 * v24) * (0.6f))), (v24 * t1282));
v25 = t1283;
float t1284 = v25.f0;
float t1285 = v25.f1;
float t1286 = v25.f2;
S_vec3 t1287 = f_shader_new_vec3_float_float_float(t1284, (t1285 + (0.35f)), t1286);
S_18_Paint t1288 = f_lit(16744815, (0.9f));
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_crystal(v0, v25, t1287, (0.1f), t1288);
}
tn_release(m1277);
}
tn_side_exit(&sv5);
}
float t1289;
uint8_t t1290 = v4;
switch (t1290) {
case INT64_C(1):
{
t1289 = (v9 - (2.05f));
break;
}
default: {
t1289 = (v9 - (0.5f));
break;
}
}
v26 = t1289;
v27 = (v8 + (1.3f));
v28 = (v27 + (v11 * (v26 - v27)));
uint8_t t1291 = (v5 == 0);
if (!t1291) {
t1291 = (v11 < (1.0f));
}
uint8_t t1292 = t1291;
if (!t1292) {
t1292 = (v5 > 8);
}
if (t1292) {
float t1293;
uint8_t t1294 = v4;
if (t1294) {
t1294 = (v11 == (1.0f));
}
uint8_t t1295 = t1294;
switch (t1295) {
case INT64_C(1):
{
int32_t t1296; if (__builtin_expect(__builtin_sub_overflow(30, v5, &t1296), 0)) tn_panic(217, 184549457, 0, 0);
t1293 = (((float)t1296) * (0.035f));
break;
}
default: {
t1293 = (0.0f);
break;
}
}
v29 = t1293;
S_vec3 t1297 = f_shader_new_vec3_float_float_float((v28 - (1.1f)), (v10 - (v29 * (0.6f))), (0.18f));
S_vec3 t1298 = f_shader_new_vec3_float_float_float((v28 - (0.1f)), (v10 - v29), (0.18f));
S_18_Paint t1299 = f_plain(11038780);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1297, t1298, (0.022f), t1299);
S_vec3 t1300 = f_shader_new_vec3_float_float_float((v28 - (0.12f)), (v10 - v29), (0.18f));
S_vec3 t1301 = f_shader_new_vec3_float_float_float((v28 + (0.05f)), (v10 - v29), (0.18f));
S_18_Paint t1302 = f_paint(15922943, (0.0f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_cone(v0, t1300, t1301, (0.055f), t1302);
S_0globals * t1303 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1304 = t1303->f0;
tn_arr * t1305 = t1304;
tn_side sv6; tn_side_enter(&sv6);
char *m1306 = tn_mark();
for (int64_t it1305 = 0; it1305 < t1305->len; it1305++) { tn_release(m1306);
v30 = ((float *)t1305->p)[it1305];
v31 = v30;
S_vec3 t1308 = f_shader_new_vec3_float_float_float((v28 - (1.02f)), ((v10 - (v29 * (0.6f))) + (v31 * (0.05f))), (0.18f));
S_vec3 t1309 = f_shader_new_vec3_float_float_float((0.2f), (0.08f), (0.015f));
S_18_Paint t1310 = f_plain(16744815);
tn_ks = (ks ? ks : &sv6); tn_ksd = 0;
f_box(v0, t1308, t1309, t1310);
}
tn_release(m1306);
tn_side_exit(&sv6);
}
uint8_t t1311 = (v5 != 0);
if (t1311) {
t1311 = (v11 == (1.0f));
}
if (t1311) {
S_vec3 t1312 = f_shader_new_vec3_float_float_float(v26, v10, (0.1f));
S_vec3 t1313 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
int32_t t1314; if (__builtin_expect(__builtin_sub_overflow(30, v5, &t1314), 0)) tn_panic(217, 184549466, 0, 0);
int32_t t1315;
uint8_t t1316 = v4;
switch (t1316) {
case INT64_C(1):
{
t1315 = 6680515;
break;
}
default: {
t1315 = 16744815;
break;
}
}
S_18_Paint t1317 = f_glass(t1315, (1.0f), (((float)v5) / (30.0f)));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t1312, t1313, ((0.2f) + (((float)t1314) * (0.035f))), (0.03f), t1317);
}
}
static void f__deck(S_18_Solids * v0, float v1, uint8_t v2) {
S_18_Paint v3;
float v4;
float v5;
int32_t v6;
float v7;
float v8;
float v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t1318;
uint8_t t1319 = v2;
switch (t1319) {
case INT64_C(1):
{
t1318 = 6680515;
break;
}
default: {
t1318 = 2921606;
break;
}
}
float t1320;
uint8_t t1321 = v2;
switch (t1321) {
case INT64_C(1):
{
t1320 = (0.3f);
break;
}
default: {
t1320 = (0.0f);
break;
}
}
float t1322;
uint8_t t1323 = v2;
switch (t1323) {
case INT64_C(1):
{
t1322 = (0.16f);
break;
}
default: {
t1322 = (1.0f);
break;
}
}
S_18_Paint t1324 = f_glass(t1318, t1320, t1322);
v3 = t1324;
S_vec3 t1325 = f_shader_new_vec3_float_float_float((3.0f), (v1 - (0.14f)), (1.0f));
S_vec3 t1326 = f_shader_new_vec3_float_float_float((6.9f), (0.26f), (2.0f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t1325, t1326, v3);
if (v2) {
return;
}
tn_arr * t1327 = tn_arr_new(2, 4, 201326603);
((float *)t1327->p)[0] = (0.08f);
((float *)t1327->p)[1] = (1.92f);
tn_arr * t1328 = f_each(t1327);
tn_arr * t1329 = t1328;
tn_side sv0; tn_side_enter(&sv0);
char *m1330 = tn_mark();
for (int64_t it1329 = 0; it1329 < t1329->len; it1329++) { tn_release(m1330);
v4 = ((float *)t1329->p)[it1329];
v5 = v4;
tn_side sv1; tn_side_enter(&sv1);
char *m1332 = tn_mark();
{
for (v6 = 0; v6 < 8; v6++) { tn_release(m1332);
v7 = ((-0.2f) + ((0.8f) * ((float)v6)));
S_vec3 t1334 = f_shader_new_vec3_float_float_float(v7, (v1 - (0.95f)), v5);
S_vec3 t1335 = f_shader_new_vec3_float_float_float((v7 + (0.4f)), (v1 - (0.2f)), v5);
S_18_Paint t1336 = f_plain(9875145);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t1334, t1335, (0.045f), t1336);
S_vec3 t1337 = f_shader_new_vec3_float_float_float((v7 + (0.4f)), (v1 - (0.2f)), v5);
S_vec3 t1338 = f_shader_new_vec3_float_float_float((v7 + (0.8f)), (v1 - (0.95f)), v5);
S_18_Paint t1339 = f_plain(9875145);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t1337, t1338, (0.045f), t1339);
S_vec3 t1340 = f_shader_new_vec3_float_float_float((v7 + (0.4f)), v1, v5);
S_vec3 t1341 = f_shader_new_vec3_float_float_float((v7 + (0.4f)), (v1 + (0.5f)), v5);
S_18_Paint t1342 = f_plain(9875145);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t1340, t1341, (0.035f), t1342);
}
tn_release(m1332);
}
tn_side_exit(&sv1);
}
tn_release(m1330);
tn_side_exit(&sv0);
tn_arr * t1343 = tn_arr_new(2, 4, 201326612);
((float *)t1343->p)[0] = (0.08f);
((float *)t1343->p)[1] = (1.92f);
tn_arr * t1344 = f_each(t1343);
tn_arr * t1345 = t1344;
tn_side sv2; tn_side_enter(&sv2);
char *m1346 = tn_mark();
for (int64_t it1345 = 0; it1345 < t1345->len; it1345++) { tn_release(m1346);
v8 = ((float *)t1345->p)[it1345];
v9 = v8;
S_vec3 t1348 = f_shader_new_vec3_float_float_float((-0.2f), (v1 - (0.95f)), v9);
S_vec3 t1349 = f_shader_new_vec3_float_float_float((6.2f), (v1 - (0.95f)), v9);
S_18_Paint t1350 = f_plain(9875145);
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_rod(v0, t1348, t1349, (0.055f), t1350);
S_vec3 t1351 = f_shader_new_vec3_float_float_float((-0.2f), (v1 + (0.5f)), v9);
S_vec3 t1352 = f_shader_new_vec3_float_float_float((6.2f), (v1 + (0.5f)), v9);
S_18_Paint t1353 = f_plain(16761960);
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_rod(v0, t1351, t1352, (0.045f), t1353);
}
tn_release(m1346);
tn_side_exit(&sv2);
}
static void f_picture_palimpsest(S_18_Solids * v0, double v1, uint8_t v2, float v3) {
S_18_Paint v4;
S_18_Frame v5;
int32_t v6;
float v7;
float v8;
float v9;
float v10;
int32_t v11;
float v12;
float v13;
float v14;
int32_t v15;
float v16;
float v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t1354;
uint8_t t1355 = v2;
switch (t1355) {
case INT64_C(1):
{
t1354 = 6680515;
break;
}
default: {
t1354 = 16744815;
break;
}
}
S_18_Paint t1356 = f_lit(t1354, (0.6f));
v4 = t1356;
S_vec3 t1357 = f_shader_new_vec3_float_float_float((-3.75f), (0.0f), (-1.2f));
S_18_Frame t1358 = f_sized(t1357, (0.0f), (1.25f));
tn_ks = ks; tn_ksd = 0;
S_18_Frame t1359 = f_enter(v0, t1358);
v5 = t1359;
S_vec3 t1360 = f_shader_new_vec3_float_float_float((3.0f), (0.02f), (1.0f));
S_vec3 t1361 = f_shader_new_vec3_float_float_float((5.6f), (0.12f), (9.0f));
S_18_Paint t1362 = f_paint(4032173, (0.08f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t1360, t1361, t1362);
tn_side sv0; tn_side_enter(&sv0);
char *m1363 = tn_mark();
{
for (v6 = 0; v6 < 26; v6++) { tn_release(m1363);
double t1365 = f_rest_long((((1.7) * ((double)v6)) + (v1 * ((0.9) + ((0.05) * ((double)(v6 % 5)))))), (8.4));
v7 = ((-3.3f) + ((float)t1365));
int32_t t1366 = (v6 * 11);
v8 = ((0.45f) + ((0.2f) * ((float)(t1366 % 26))));
S_vec3 t1367 = f_shader_new_vec3_float_float_float(v8, (0.085f), v7);
S_vec3 t1368 = f_shader_new_vec3_float_float_float((0.045f), (0.02f), (0.32f));
S_18_Paint t1369 = f_lit(14217727, (0.25f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ellipsoid(v0, t1367, t1368, t1369);
}
tn_release(m1363);
}
tn_side_exit(&sv0);
tn_arr * t1370 = tn_arr_new(2, 4, 201326632);
((float *)t1370->p)[0] = (-0.35f);
((float *)t1370->p)[1] = (6.35f);
tn_arr * t1371 = f_each(t1370);
tn_arr * t1372 = t1371;
tn_side sv1; tn_side_enter(&sv1);
char *m1373 = tn_mark();
for (int64_t it1372 = 0; it1372 < t1372->len; it1372++) { tn_release(m1373);
v9 = ((float *)t1372->p)[it1372];
v10 = v9;
tn_side sv2; tn_side_enter(&sv2);
char *m1375 = tn_mark();
{
for (v11 = 0; v11 < 9; v11++) { tn_release(m1375);
float t1377 = f_sin_solids((((float)v11) * (7.0f)));
S_vec3 t1378 = f_shader_new_vec3_float_float_float((v10 + ((0.12f) * t1377)), (0.08f), ((-3.2f) + (((float)v11) * (1.02f))));
S_vec3 t1379 = f_shader_new_vec3_float_float_float((0.32f), (0.22f), (0.42f));
int32_t t1380;
uint8_t t1381 = ((v11 % 2) != 0);
switch (t1381) {
case INT64_C(1):
{
t1380 = 9277593;
break;
}
default: {
t1380 = 5005176;
break;
}
}
S_18_Paint t1382 = f_plain(t1380);
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_ellipsoid(v0, t1378, t1379, t1382);
}
tn_release(m1375);
}
tn_side_exit(&sv2);
}
tn_release(m1373);
tn_side_exit(&sv1);
S_0globals * t1383 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1384 = t1383->f0;
tn_arr * t1385 = t1384;
tn_side sv3; tn_side_enter(&sv3);
char *m1386 = tn_mark();
for (int64_t it1385 = 0; it1385 < t1385->len; it1385++) { tn_release(m1386);
v12 = ((float *)t1385->p)[it1385];
v13 = v12;
float t1388;
uint8_t t1389 = ((uint8_t)tn_lt_f32(v13, (0.0f)));
switch (t1389) {
case INT64_C(1):
{
t1388 = (-0.5f);
break;
}
default: {
t1388 = (6.5f);
break;
}
}
v14 = t1388;
tn_side sv4; tn_side_enter(&sv4);
char *m1390 = tn_mark();
{
for (v15 = 0; v15 < 6; v15++) { tn_release(m1390);
S_vec3 t1392 = f_shader_new_vec3_float_float_float(v14, ((0.25f) + ((0.5f) * ((float)v15))), (1.0f));
S_vec3 t1393 = f_shader_new_vec3_float_float_float(((1.0f) - ((0.02f) * ((float)(v15 % 2)))), (0.48f), ((2.05f) - ((0.04f) * ((float)(v15 % 2)))));
int32_t t1394;
uint8_t t1395 = ((v15 % 2) != 0);
switch (t1395) {
case INT64_C(1):
{
t1394 = 9277593;
break;
}
default: {
t1394 = 8093578;
break;
}
}
S_18_Paint t1396 = f_plain(t1394);
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_box(v0, t1392, t1393, t1396);
}
tn_release(m1390);
}
tn_side_exit(&sv4);
S_vec3 t1397 = f_shader_new_vec3_float_float_float((v14 + (v13 * (1.6f))), (3.5f), (1.0f));
S_vec3 t1398 = f_shader_new_vec3_float_float_float((4.2f), (1.0f), (2.2f));
S_18_Paint t1399 = f_plain(5005176);
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_block(v0, t1397, t1398, t1399, (0.0f), (0.08f));
S_vec3 t1400 = f_shader_new_vec3_float_float_float((v14 + (v13 * (2.6f))), (1.5f), (1.0f));
S_vec3 t1401 = f_shader_new_vec3_float_float_float((1.2f), (3.0f), (1.6f));
S_18_Paint t1402 = f_plain(7041664);
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_box(v0, t1400, t1401, t1402);
tn_arr * t1403 = tn_arr_new(2, 4, 201326647);
((float *)t1403->p)[0] = (0.15f);
((float *)t1403->p)[1] = (1.85f);
tn_arr * t1404 = f_each(t1403);
tn_arr * t1405 = t1404;
tn_side sv5; tn_side_enter(&sv5);
char *m1406 = tn_mark();
for (int64_t it1405 = 0; it1405 < t1405->len; it1405++) { tn_release(m1406);
v16 = ((float *)t1405->p)[it1405];
v17 = v16;
S_vec3 t1408 = f_shader_new_vec3_float_float_float((v14 + (v13 * (0.6f))), (4.0f), v17);
S_vec3 t1409 = f_shader_new_vec3_float_float_float((v14 + (v13 * (0.6f))), (5.0f), v17);
S_18_Paint t1410 = f_plain(1713720);
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_rod(v0, t1408, t1409, (0.06f), t1410);
S_vec3 t1411 = f_shader_new_vec3_float_float_float((v14 + (v13 * (0.6f))), (5.1f), v17);
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_ball(v0, t1411, (0.16f), v4);
}
tn_release(m1406);
tn_side_exit(&sv5);
}
tn_release(m1386);
tn_side_exit(&sv3);
float t1412;
uint8_t t1413 = v2;
switch (t1413) {
case INT64_C(1):
{
t1412 = (4.0f);
break;
}
default: {
t1412 = v3;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f__deck(v0, t1412, 0);
if ((!v2)) {
tn_ks = ks; tn_ksd = 0;
f__deck(v0, (4.0f), 1);
}
v0->f1 = v5;
}
static inline S_vec3 f__at_parallax(float v0, float v1, float v2) {
S_vec3 t1414 = f_shader_new_vec3_float_float_float(v0, (v1 + (1.2f)), ((4.2f) - v2));
return t1414;
}
static inline S_vec3 f__on_parallax(float v0, float v1, float v2, float v3, float v4) {
S_vec3 t1415 = f__at_parallax(((v0 * v4) * (0.25f)), (((v1 * v4) / v2) + ((v3 * v4) / (8.0f))), v4);
return t1415;
}
static void f_picture_parallax(S_18_Solids * v0, uint8_t v1, float v2, float v3, float v4, float v5, float v6, int32_t v7) {
S_18_Paint v8;
float v9;
float v10;
float v11;
float v12;
float v13;
float v14;
uint8_t v15;
float v16;
float v17;
float v18;
int32_t v19;
float v20;
S_vec3 v21;
float v22;
int32_t v23;
float v24;
float v25;
int32_t v26;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t1416;
uint8_t t1417 = v1;
switch (t1417) {
case INT64_C(1):
{
t1416 = 6680515;
break;
}
default: {
t1416 = 16761960;
break;
}
}
S_18_Paint t1418 = f_lit(t1416, (0.6f));
v8 = t1418;
tn_arr * t1419 = tn_arr_new(3, 4, 218103825);
((float *)t1419->p)[0] = (0.0f);
((float *)t1419->p)[1] = (2.1f);
((float *)t1419->p)[2] = (4.2f);
tn_arr * t1420 = f_each(t1419);
tn_arr * t1421 = t1420;
tn_side sv0; tn_side_enter(&sv0);
char *m1422 = tn_mark();
for (int64_t it1421 = 0; it1421 < t1421->len; it1421++) { tn_release(m1422);
v9 = ((float *)t1421->p)[it1421];
v10 = v9;
S_vec3 t1424 = f__at_parallax((0.0f), (-0.15f), (0.0f));
float t1425 = f_sin_solids(v10);
float t1426 = f_cos_solids(v10);
S_vec3 t1427 = f_shader_new_vec3_float_float_float(((0.5f) * t1425), (0.0f), ((4.2f) + ((0.5f) * t1426)));
S_18_Paint t1428 = f_plain(1713720);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t1424, t1427, (0.04f), t1428);
}
tn_release(m1422);
tn_side_exit(&sv0);
S_vec3 t1429 = f__at_parallax((0.0f), (0.0f), (-0.1f));
S_vec3 t1430 = f_shader_new_vec3_float_float_float((0.5f), (0.36f), (0.55f));
S_18_Paint t1431 = f_paint(1713720, (0.0f), (1.0f), (0.6f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1429, t1430, t1431, (0.0f), (0.06f));
S_vec3 t1432 = f__at_parallax((0.0f), (0.0f), (0.15f));
S_vec3 t1433 = f__at_parallax((0.0f), (0.0f), (0.36f));
S_18_Paint t1434 = f_paint(9875145, (0.0f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1432, t1433, (0.13f), t1434);
S_vec3 t1435 = f__at_parallax((0.0f), (0.0f), (0.34f));
S_18_Paint t1436 = f_lit(7649279, (0.6f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t1435, (0.1f), t1436);
S_vec3 t1437 = f_shader_new_vec3_float_float_float((0.0f), (0.55f), (0.2f));
S_vec3 t1438 = f_shader_new_vec3_float_float_float((2.2f), (1.1f), (1.7f));
S_18_Paint t1439 = f_plain(5005176);
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1437, t1438, t1439, (0.0f), (0.08f));
S_vec3 t1440 = f_shader_new_vec3_float_float_float((0.0f), (1.13f), (0.2f));
S_vec3 t1441 = f_shader_new_vec3_float_float_float((2.4f), (0.12f), (1.9f));
S_18_Paint t1442 = f_plain(9875145);
tn_ks = ks; tn_ksd = 0;
f_box(v0, t1440, t1441, t1442);
S_0globals * t1443 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1444 = t1443->f0;
tn_arr * t1445 = t1444;
tn_side sv1; tn_side_enter(&sv1);
char *m1446 = tn_mark();
for (int64_t it1445 = 0; it1445 < t1445->len; it1445++) { tn_release(m1446);
v11 = ((float *)t1445->p)[it1445];
v12 = v11;
S_vec3 t1448 = f_shader_new_vec3_float_float_float((v12 * (3.6f)), (1.1f), (-3.8f));
S_vec3 t1449 = f_shader_new_vec3_float_float_float((3.2f), (2.2f), (2.2f));
S_18_Paint t1450 = f_plain(5005176);
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_block(v0, t1448, t1449, t1450, (0.0f), (0.08f));
S_vec3 t1451 = f_shader_new_vec3_float_float_float((v12 * (3.6f)), (2.21f), (-3.8f));
S_vec3 t1452 = f_shader_new_vec3_float_float_float((3.3f), (0.06f), (2.3f));
S_18_Paint t1453 = f_lit(7649279, (0.08f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_box(v0, t1451, t1452, t1453);
S_vec3 t1454 = f_shader_new_vec3_float_float_float((v12 * (4.8f)), (2.2f), (-4.6f));
S_vec3 t1455 = f_shader_new_vec3_float_float_float((v12 * (4.8f)), (3.3f), (-4.6f));
S_18_Paint t1456 = f_plain(1713720);
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_rod(v0, t1454, t1455, (0.06f), t1456);
S_vec3 t1457 = f_shader_new_vec3_float_float_float((v12 * (4.8f)), (3.4f), (-4.6f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_ball(v0, t1457, (0.18f), v8);
}
tn_release(m1446);
tn_side_exit(&sv1);
S_vec3 t1458 = f_shader_new_vec3_float_float_float((0.0f), (0.04f), (-3.8f));
S_vec3 t1459 = f_shader_new_vec3_float_float_float((3.9f), (0.06f), (2.2f));
S_18_Paint t1460 = f_paint(1910579, (0.0f), (1.0f), (0.6f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t1458, t1459, t1460);
S_vec3 t1461 = f_shader_new_vec3_float_float_float((0.0f), (0.6f), (-3.8f));
S_vec3 t1462 = f_shader_new_vec3_float_float_float((1.0f), (1.2f), (1.6f));
S_18_Paint t1463 = f_plain(9277593);
tn_ks = ks; tn_ksd = 0;
f_box(v0, t1461, t1462, t1463);
v13 = v2;
v14 = v3;
v15 = (v6 > (6.0f));
float t1464;
uint8_t t1465 = v15;
switch (t1465) {
case INT64_C(1):
{
t1464 = (1.04f);
break;
}
default: {
t1464 = (0.0f);
break;
}
}
v16 = t1464;
S_0globals * t1466 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1467 = t1466->f0;
tn_arr * t1468 = t1467;
tn_side sv2; tn_side_enter(&sv2);
char *m1469 = tn_mark();
for (int64_t it1468 = 0; it1468 < t1468->len; it1468++) { tn_release(m1469);
v17 = ((float *)t1468->p)[it1468];
v18 = v17;
tn_side sv3; tn_side_enter(&sv3);
char *m1471 = tn_mark();
{
for (v19 = 0; v19 < 16; v19++) { tn_release(m1471);
v20 = ((0.4f) + (((float)v19) * (0.5f)));
S_vec3 t1473 = f__on_parallax(v18, v5, v6, v16, v20);
S_vec3 t1474 = f__on_parallax(v18, v5, v6, v16, (v20 + (0.25f)));
S_18_Paint t1475 = f_glass(16761960, (0.8f), (0.8f));
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_rod(v0, t1473, t1474, (0.014f), t1475);
}
tn_release(m1471);
}
tn_side_exit(&sv3);
}
tn_release(m1469);
tn_side_exit(&sv2);
S_vec3 t1476 = f__at_parallax((0.0f), (v5 + v16), v6);
v21 = t1476;
v22 = (v14 / (0.25f));
S_vec3 t1477 = f_shader_new_vec3_float_float_float((v13 * (2.0f)), (v14 * (2.0f)), (v4 * (2.0f)));
S_18_Paint t1478 = f_lit(15773760, (0.04f));
tn_ks = ks; tn_ksd = 0;
f_bar(v0, v21, t1477, t1478);
tn_side sv4; tn_side_enter(&sv4);
char *m1479 = tn_mark();
{
for (v23 = 1; v23 < 5; v23++) { tn_release(m1479);
float t1481 = v21.f0;
float t1482 = v21.f1;
float t1483 = v21.f2;
S_vec3 t1484 = f_shader_new_vec3_float_float_float(((t1481 - v13) + ((v13 * (0.4f)) * ((float)v23))), t1482, t1483);
S_vec3 t1485 = f_shader_new_vec3_float_float_float(((0.03f) * v22), ((v14 * (2.0f)) + (0.012f)), ((v4 * (2.0f)) + (0.012f)));
S_18_Paint t1486 = f_plain(11038780);
tn_ks = (ks ? ks : &sv4); tn_ksd = 0;
f_bar(v0, t1484, t1485, t1486);
}
tn_release(m1479);
}
tn_side_exit(&sv4);
S_0globals * t1487 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1488 = t1487->f0;
tn_arr * t1489 = t1488;
tn_side sv5; tn_side_enter(&sv5);
char *m1490 = tn_mark();
for (int64_t it1489 = 0; it1489 < t1489->len; it1489++) { tn_release(m1490);
v24 = ((float *)t1489->p)[it1489];
v25 = v24;
float t1492 = v21.f0;
float t1493 = v21.f1;
float t1494 = v21.f2;
S_vec3 t1495 = f_shader_new_vec3_float_float_float((t1492 + ((v25 * v13) * (0.93f))), t1493, t1494);
S_vec3 t1496 = f_shader_new_vec3_float_float_float(((0.07f) * v22), ((v14 * (2.0f)) + (0.02f)), ((v4 * (2.0f)) + (0.02f)));
S_18_Paint t1497 = f_plain(1713720);
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_bar(v0, t1495, t1496, t1497);
}
tn_release(m1490);
tn_side_exit(&sv5);
int32_t t1498 = 16 < v7 ? 16 : v7;
int32_t t1499 = t1498;
tn_side sv6; tn_side_enter(&sv6);
char *m1500 = tn_mark();
{
for (v26 = 0; v26 < t1499; v26++) { tn_release(m1500);
S_vec3 t1502 = f_shader_new_vec3_float_float_float(((2.4f) + ((0.5f) * ((float)(v26 % 4)))), ((0.28f) * ((float)(v26 / 4))), (2.2f));
S_vec3 t1503 = f_shader_new_vec3_float_float_float(((2.4f) + ((0.5f) * ((float)(v26 % 4)))), (((0.28f) * ((float)(v26 / 4))) + (0.25f)), (2.2f));
int32_t t1504;
uint8_t t1505 = (v26 < 1);
switch (t1505) {
case INT64_C(1):
{
t1504 = 16761960;
break;
}
default: {
t1504 = 9875145;
break;
}
}
S_18_Paint t1506 = f_paint(t1504, (0.0f), (1.0f), (0.7f));
tn_ks = (ks ? ks : &sv6); tn_ksd = 0;
f_rod(v0, t1502, t1503, (0.2f), t1506);
}
tn_release(m1500);
}
tn_side_exit(&sv6);
}
static inline S_vec3 f__on_polaris(float v0, float v1, float v2) {
float v3;
v3 = ((0.5f) + (((v1 * (4.0f)) * v2) * ((1.0f) - v2)));
float t1507 = f_sin_solids(v0);
float t1508 = f_cos_solids(v0);
S_vec3 t1509 = f_shader_new_vec3_float_float_float(((-5.0f) + ((10.0f) * v2)), ((1.9f) + (t1507 * v3)), ((- t1508) * v3));
return t1509;
}
static void f__coil_polaris(S_18_Solids * v0, float v1, uint8_t v2) {
float v3;
S_18_Paint v4;
int32_t v5;
float v6;
float v7;
S_18_Frame v8;
tn_arr * v9;
int32_t v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v3 = (1.9f);
int32_t t1510;
uint8_t t1511 = v2;
switch (t1511) {
case INT64_C(1):
{
t1510 = 16744815;
break;
}
default: {
t1510 = 7649279;
break;
}
}
S_18_Paint t1512 = f_paint(t1510, (0.12f), (1.0f), (0.6f));
v4 = t1512;
S_vec3 t1513 = f_shader_new_vec3_float_float_float(v1, (0.35f), (0.0f));
S_vec3 t1514 = f_shader_new_vec3_float_float_float((1.7f), (0.7f), (2.2f));
S_18_Paint t1515 = f_plain(5005176);
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1513, t1514, t1515, (0.0f), (0.1f));
S_vec3 t1516 = f_shader_new_vec3_float_float_float((v1 - (0.75f)), v3, (0.0f));
S_vec3 t1517 = f_shader_new_vec3_float_float_float((v1 + (0.75f)), v3, (0.0f));
S_18_Paint t1518 = f_paint(1713720, (0.0f), (1.0f), (0.6f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1516, t1517, (0.62f), t1518);
tn_side sv0; tn_side_enter(&sv0);
char *m1519 = tn_mark();
{
for (v5 = 0; v5 < 7; v5++) { tn_release(m1519);
S_vec3 t1521 = f_shader_new_vec3_float_float_float(((v1 - (0.6f)) + ((0.2f) * ((float)v5))), v3, (0.0f));
S_vec3 t1522 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ring_solids(v0, t1521, t1522, (0.86f), (0.12f), v4);
}
tn_release(m1519);
}
tn_side_exit(&sv0);
tn_arr * t1523 = tn_arr_new(2, 4, 234881044);
((float *)t1523->p)[0] = (-0.8f);
((float *)t1523->p)[1] = (0.8f);
tn_arr * t1524 = f_each(t1523);
tn_arr * t1525 = t1524;
tn_side sv1; tn_side_enter(&sv1);
char *m1526 = tn_mark();
for (int64_t it1525 = 0; it1525 < t1525->len; it1525++) { tn_release(m1526);
v6 = ((float *)t1525->p)[it1525];
v7 = v6;
S_vec3 t1528 = f_shader_new_vec3_float_float_float(((v1 + v7) - (0.06f)), v3, (0.0f));
S_vec3 t1529 = f_shader_new_vec3_float_float_float(((v1 + v7) + (0.06f)), v3, (0.0f));
S_18_Paint t1530 = f_paint(9875145, (0.0f), (1.0f), (0.7f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_rod(v0, t1528, t1529, (1.08f), t1530);
}
tn_release(m1526);
tn_side_exit(&sv1);
S_vec3 t1531 = f_shader_new_vec3_float_float_float(v1, (0.36f), (1.14f));
S_18_Frame t1532 = f_at(t1531);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t1533 = f_enter(v0, t1532);
v8 = t1533;
if (v2) {
S_vec3 t1534 = f_shader_new_vec3_float_float_float((-0.16f), (-0.2f), (0.0f));
S_vec3 t1535 = f_shader_new_vec3_float_float_float((-0.16f), (0.2f), (0.0f));
S_18_Paint t1536 = f_lit(15922943, (0.5f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1534, t1535, (0.04f), t1536);
S_vec3 t1537 = f_shader_new_vec3_float_float_float((0.16f), (-0.2f), (0.0f));
S_vec3 t1538 = f_shader_new_vec3_float_float_float((0.16f), (0.2f), (0.0f));
S_18_Paint t1539 = f_lit(15922943, (0.5f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1537, t1538, (0.04f), t1539);
S_vec3 t1540 = f_shader_new_vec3_float_float_float((-0.16f), (0.2f), (0.0f));
S_vec3 t1541 = f_shader_new_vec3_float_float_float((0.16f), (-0.2f), (0.0f));
S_18_Paint t1542 = f_lit(15922943, (0.5f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1540, t1541, (0.04f), t1542);
} else {
S_vec3 t1543 = f_shader_new_vec3_float_float_float((0.15f), (0.2f), (0.0f));
S_vec3 t1544 = f_shader_new_vec3_float_float_float((-0.15f), (0.2f), (0.0f));
S_vec3 t1545 = f_shader_new_vec3_float_float_float((-0.15f), (0.0f), (0.0f));
S_vec3 t1546 = f_shader_new_vec3_float_float_float((0.15f), (0.0f), (0.0f));
S_vec3 t1547 = f_shader_new_vec3_float_float_float((0.15f), (-0.2f), (0.0f));
S_vec3 t1548 = f_shader_new_vec3_float_float_float((-0.15f), (-0.2f), (0.0f));
tn_arr * t1549 = tn_arr_new(6, sizeof(S_vec3), 234881055);
((S_vec3 *)t1549->p)[0] = t1543;
((S_vec3 *)t1549->p)[1] = t1544;
((S_vec3 *)t1549->p)[2] = t1545;
((S_vec3 *)t1549->p)[3] = t1546;
((S_vec3 *)t1549->p)[4] = t1547;
((S_vec3 *)t1549->p)[5] = t1548;
v9 = t1549;
tn_side sv2; tn_side_enter(&sv2);
char *m1550 = tn_mark();
{
for (v10 = 0; v10 < 5; v10++) { tn_release(m1550);
int64_t t1552 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1552 >= (uint64_t)v9->len, 0)) tn_panic(1, 234881057, t1552, v9->len);
S_vec3 t1553 = ((S_vec3 *)v9->p)[t1552];
int64_t t1554 = ((int64_t)v10 + (int64_t)1);
if (__builtin_expect((uint64_t)t1554 >= (uint64_t)v9->len, 0)) tn_panic(1, 234881057, t1554, v9->len);
S_vec3 t1555 = ((S_vec3 *)v9->p)[t1554];
S_18_Paint t1556 = f_lit(15922943, (0.5f));
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_rod(v0, t1553, t1555, (0.04f), t1556);
}
tn_release(m1550);
}
tn_side_exit(&sv2);
}
v0->f1 = v8;
}
static void f_picture_polaris(S_18_Solids * v0, double v1, float v2, float v3, uint8_t v4, uint8_t v5, uint8_t v6) {
float v7;
float v8;
float v9;
float v10;
float v11;
int32_t v12;
float v13;
float v14;
int32_t v15;
int32_t v16;
float v17;
float v18;
float v19;
int32_t v20;
float v21;
float v22;
float v23;
float v24;
float v25;
float v26;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v7 = (1.9f);
v8 = (1.15f);
v9 = (v2 * v8);
float t1557;
uint8_t t1558 = ((uint8_t)tn_lt_f32(v3, (0.0f)));
switch (t1558) {
case INT64_C(1):
{
t1557 = (-1.0f);
break;
}
default: {
t1557 = (1.0f);
break;
}
}
v10 = t1557;
float t1559 = fabsf(v3);
v11 = t1559;
tn_side sv0; tn_side_enter(&sv0);
char *m1560 = tn_mark();
{
for (v12 = 0; v12 < 6; v12++) { tn_release(m1560);
v13 = (((((float)v12) + (0.5f)) * (3.1415927f)) / (6.0f));
float t1562;
uint8_t t1563 = ((v12 % 2) != 0);
switch (t1563) {
case INT64_C(1):
{
t1562 = (1.5f);
break;
}
default: {
t1562 = (2.3f);
break;
}
}
v14 = t1562;
tn_side sv1; tn_side_enter(&sv1);
char *m1564 = tn_mark();
{
for (v15 = 0; v15 < 22; v15++) { tn_release(m1564);
S_vec3 t1566 = f__on_polaris(v13, v14, (((float)v15) / (22.0f)));
S_vec3 t1567 = f__on_polaris(v13, v14, (((float)(v15 + 1)) / (22.0f)));
float t1568;
uint8_t t1569 = v4;
switch (t1569) {
case INT64_C(1):
{
t1568 = (0.028f);
break;
}
default: {
t1568 = (0.016f);
break;
}
}
int32_t t1570;
uint8_t t1571 = v4;
switch (t1571) {
case INT64_C(1):
{
t1570 = 6680515;
break;
}
default: {
t1570 = 7649279;
break;
}
}
S_18_Paint t1572 = f_glass(t1570, (0.5f), (0.7f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t1566, t1567, t1568, t1572);
}
tn_release(m1564);
}
tn_side_exit(&sv1);
tn_side sv2; tn_side_enter(&sv2);
char *m1573 = tn_mark();
{
for (v16 = 0; v16 < 4; v16++) { tn_release(m1573);
float t1575;
uint8_t t1576 = v4;
switch (t1576) {
case INT64_C(1):
{
t1575 = (1.2f);
break;
}
default: {
t1575 = (0.6f);
break;
}
}
float t1577 = f_beat(v1, t1575);
v17 = ((((float)v16) + t1577) / (4.0f));
if (((uint8_t)tn_lt_f32(v10, (0.0f)))) {
v17 = ((1.0f) - v17);
}
S_vec3 t1578 = f__on_polaris(v13, v14, v17);
float t1579;
uint8_t t1580 = v4;
switch (t1580) {
case INT64_C(1):
{
t1579 = (0.085f);
break;
}
default: {
t1579 = (0.06f);
break;
}
}
int32_t t1581;
uint8_t t1582 = v4;
switch (t1582) {
case INT64_C(1):
{
t1581 = 6680515;
break;
}
default: {
t1581 = 7649279;
break;
}
}
S_18_Paint t1583 = f_lit(t1581, (1.0f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ball(v0, t1578, t1579, t1583);
}
tn_release(m1573);
}
tn_side_exit(&sv2);
}
tn_release(m1560);
}
tn_side_exit(&sv0);
tn_ks = ks; tn_ksd = 0;
f__coil_polaris(v0, (-6.1f), v5);
tn_ks = ks; tn_ksd = 0;
f__coil_polaris(v0, (6.1f), v6);
tn_arr * t1584 = tn_arr_new(2, 4, 234881089);
((float *)t1584->p)[0] = (-0.42f);
((float *)t1584->p)[1] = (0.42f);
tn_arr * t1585 = f_each(t1584);
tn_arr * t1586 = t1585;
tn_side sv3; tn_side_enter(&sv3);
char *m1587 = tn_mark();
for (int64_t it1586 = 0; it1586 < t1586->len; it1586++) { tn_release(m1587);
v18 = ((float *)t1586->p)[it1586];
v19 = v18;
S_vec3 t1589 = f_shader_new_vec3_float_float_float((-5.2f), (0.95f), v19);
S_vec3 t1590 = f_shader_new_vec3_float_float_float((5.2f), (0.95f), v19);
S_18_Paint t1591 = f_paint(9875145, (0.0f), (1.0f), (0.8f));
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_rod(v0, t1589, t1590, (0.07f), t1591);
}
tn_release(m1587);
tn_side_exit(&sv3);
tn_side sv4; tn_side_enter(&sv4);
char *m1592 = tn_mark();
int32_t t1593 = (-5);
{
for (v20 = t1593; v20 < 6; v20++) { tn_release(m1592);
S_vec3 t1595 = f_shader_new_vec3_float_float_float(((float)v20), (0.85f), (0.0f));
S_vec3 t1596 = f_shader_new_vec3_float_float_float((0.16f), (0.1f), (1.3f));
S_18_Paint t1597 = f_plain(11038780);
tn_ks = (ks ? ks : &sv4); tn_ksd = 0;
f_box(v0, t1595, t1596, t1597);
if (((v20 % 2) != 0)) {
S_vec3 t1598 = f_shader_new_vec3_float_float_float(((float)v20), (0.0f), (0.0f));
S_vec3 t1599 = f_shader_new_vec3_float_float_float(((float)v20), (0.8f), (0.0f));
S_18_Paint t1600 = f_plain(5005176);
tn_ks = (ks ? ks : &sv4); tn_ksd = 0;
f_rod(v0, t1598, t1599, (0.08f), t1600);
}
}
tn_release(m1592);
}
tn_side_exit(&sv4);
S_0globals * t1601 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1602 = t1601->f0;
tn_arr * t1603 = t1602;
tn_side sv5; tn_side_enter(&sv5);
char *m1604 = tn_mark();
for (int64_t it1603 = 0; it1603 < t1603->len; it1603++) { tn_release(m1604);
v21 = ((float *)t1603->p)[it1603];
v22 = v21;
S_vec3 t1606 = f_shader_new_vec3_float_float_float((v22 * (((3.0f) * v8) + (0.85f))), (1.25f), (0.0f));
S_vec3 t1607 = f_shader_new_vec3_float_float_float((0.2f), (0.55f), (1.1f));
S_18_Paint t1608 = f_lit(16761960, (0.1f));
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_box(v0, t1606, t1607, t1608);
}
tn_release(m1604);
tn_side_exit(&sv5);
tn_arr * t1609 = tn_arr_new(2, 4, 234881103);
((float *)t1609->p)[0] = (-0.42f);
((float *)t1609->p)[1] = (0.42f);
tn_arr * t1610 = f_each(t1609);
tn_arr * t1611 = t1610;
tn_side sv6; tn_side_enter(&sv6);
char *m1612 = tn_mark();
for (int64_t it1611 = 0; it1611 < t1611->len; it1611++) { tn_release(m1612);
v23 = ((float *)t1611->p)[it1611];
v24 = v23;
tn_arr * t1614 = tn_arr_new(2, 4, 234881105);
((float *)t1614->p)[0] = (-0.42f);
((float *)t1614->p)[1] = (0.42f);
tn_arr * t1615 = f_each(t1614);
tn_arr * t1616 = t1615;
tn_side sv7; tn_side_enter(&sv7);
char *m1617 = tn_mark();
for (int64_t it1616 = 0; it1616 < t1616->len; it1616++) { tn_release(m1617);
v25 = ((float *)t1616->p)[it1616];
v26 = v25;
S_vec3 t1619 = f_shader_new_vec3_float_float_float((v9 + v24), (1.12f), (v26 - (0.07f)));
S_vec3 t1620 = f_shader_new_vec3_float_float_float((v9 + v24), (1.12f), (v26 + (0.07f)));
S_18_Paint t1621 = f_paint(1713720, (0.0f), (1.0f), (0.5f));
tn_ks = (ks ? ks : &sv6); tn_ksd = 0;
f_rod(v0, t1619, t1620, (0.15f), t1621);
}
tn_release(m1617);
tn_side_exit(&sv7);
}
tn_release(m1612);
tn_side_exit(&sv6);
S_vec3 t1622 = f_shader_new_vec3_float_float_float(v9, (1.5f), (0.0f));
S_vec3 t1623 = f_shader_new_vec3_float_float_float((1.4f), (0.55f), (0.9f));
S_18_Paint t1624 = f_plain(15922943);
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1622, t1623, t1624, (0.0f), (0.1f));
S_vec3 t1625 = f_shader_new_vec3_float_float_float((v9 - (0.62f)), (v7 + (0.12f)), (0.0f));
S_vec3 t1626 = f_shader_new_vec3_float_float_float((v9 + (0.62f)), (v7 + (0.12f)), (0.0f));
S_18_Paint t1627 = f_paint(16744815, (0.1f), (1.0f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1625, t1626, (0.34f), t1627);
S_vec3 t1628 = f_shader_new_vec3_float_float_float(v9, (3.0f), (0.0f));
S_vec3 t1629 = f_shader_new_vec3_float_float_float((v9 + (v10 * ((0.7f) + (v11 * (0.11f))))), (3.0f), (0.0f));
S_18_Paint t1630 = f_lit(6680515, (0.7f));
tn_ks = ks; tn_ksd = 0;
f_arrow(v0, t1628, t1629, (0.09f), t1630);
}
static inline S_vec3 f__arch_resonance(float v0, float v1) {
float t1631 = f_cos_solids(v1);
float t1632 = f_sin_solids(v1);
S_vec3 t1633 = f_shader_new_vec3_float_float_float((v0 + ((0.55f) * t1631)), ((2.15f) + ((0.55f) * t1632)), (0.0f));
return t1633;
}
static inline S_vec3 f__bend(float v0, float v1, float v2, float v3, float v4) {
S_vec3 t1634 = f_shader_new_vec3_float_float_float((v0 + (v1 * ((0.55f) + (((v2 * (0.22f)) * v4) * v4)))), ((2.15f) + (v3 * v4)), (0.0f));
return t1634;
}
static void f__fork(S_18_Solids * v0, double v1, float v2, uint8_t v3, uint8_t v4, float v5, int32_t v6) {
float v7;
float v8;
S_18_Paint v9;
float v10;
int32_t v11;
float v12;
float v13;
int32_t v14;
int32_t v15;
float v16;
int32_t v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v7 = ((float)v1);
float t1635;
uint8_t t1636 = v3;
switch (t1636) {
case INT64_C(1):
{
t1635 = (16.0f);
break;
}
default: {
t1635 = (32.0f);
break;
}
}
float t1637 = f_sin_solids((v7 * t1635));
v8 = (t1637 * v5);
int32_t t1638;
uint8_t t1639 = v4;
switch (t1639) {
case INT64_C(1):
{
t1638 = v6;
break;
}
default: {
t1638 = 9875145;
break;
}
}
float t1640;
uint8_t t1641 = v4;
switch (t1641) {
case INT64_C(1):
{
t1640 = (0.25f);
break;
}
default: {
t1640 = (0.0f);
break;
}
}
S_18_Paint t1642 = f_paint(t1638, t1640, (1.0f), (0.9f));
v9 = t1642;
float t1643;
uint8_t t1644 = v3;
switch (t1644) {
case INT64_C(1):
{
t1643 = (3.2f);
break;
}
default: {
t1643 = (2.3f);
break;
}
}
v10 = t1643;
S_vec3 t1645 = f_shader_new_vec3_float_float_float(v2, (0.8f), (0.0f));
S_vec3 t1646 = f_shader_new_vec3_float_float_float(v2, (1.6f), (0.0f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1645, t1646, (0.13f), v9);
tn_side sv0; tn_side_enter(&sv0);
char *m1647 = tn_mark();
{
for (v11 = 0; v11 < 10; v11++) { tn_release(m1647);
S_vec3 t1649 = f__arch_resonance(v2, ((3.1415927f) + ((((float)v11) * (3.1415927f)) / (10.0f))));
S_vec3 t1650 = f__arch_resonance(v2, ((3.1415927f) + ((((float)(v11 + 1)) * (3.1415927f)) / (10.0f))));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t1649, t1650, (0.14f), v9);
}
tn_release(m1647);
}
tn_side_exit(&sv0);
S_0globals * t1651 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1652 = t1651->f0;
tn_arr * t1653 = t1652;
tn_side sv1; tn_side_enter(&sv1);
char *m1654 = tn_mark();
for (int64_t it1653 = 0; it1653 < t1653->len; it1653++) { tn_release(m1654);
v12 = ((float *)t1653->p)[it1653];
v13 = v12;
tn_side sv2; tn_side_enter(&sv2);
char *m1656 = tn_mark();
{
for (v14 = 0; v14 < 6; v14++) { tn_release(m1656);
S_vec3 t1658 = f__bend(v2, v13, v8, v10, (((float)v14) / (6.0f)));
S_vec3 t1659 = f__bend(v2, v13, v8, v10, (((float)(v14 + 1)) / (6.0f)));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_rod(v0, t1658, t1659, (0.14f), v9);
S_vec3 t1660 = f__bend(v2, v13, v8, v10, (((float)(v14 + 1)) / (6.0f)));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_ball(v0, t1660, (0.14f), v9);
}
tn_release(m1656);
}
tn_side_exit(&sv2);
}
tn_release(m1654);
tn_side_exit(&sv1);
tn_side sv3; tn_side_enter(&sv3);
char *m1661 = tn_mark();
{
for (v15 = 0; v15 < 3; v15++) { tn_release(m1661);
if ((v5 > (0.04f))) {
float t1663 = f_beat(v1, (1.4f));
v16 = ((((float)v15) + t1663) / (3.0f));
S_vec3 t1664 = f_shader_new_vec3_float_float_float(v2, ((2.15f) + (v10 * (0.8f))), (0.0f));
S_vec3 t1665 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_18_Paint t1666 = f_glass(v6, (0.8f), (v5 * ((1.0f) - v16)));
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_ring_solids(v0, t1664, t1665, ((0.9f) + (v16 * (1.3f))), (0.02f), t1666);
}
}
tn_release(m1661);
}
tn_side_exit(&sv3);
tn_side sv4; tn_side_enter(&sv4);
char *m1667 = tn_mark();
{
for (v17 = 0; v17 < 10; v17++) { tn_release(m1667);
S_vec3 t1669 = f_shader_new_vec3_float_float_float(((v2 - (0.99f)) + ((0.22f) * ((float)v17))), (0.16f), (1.5f));
S_vec3 t1670 = f_shader_new_vec3_float_float_float((0.17f), (0.32f), (0.3f));
int32_t t1671;
uint8_t t1672 = ((uint8_t)tn_lt_f32((((float)v17) + (0.5f)), (v5 * (10.0f))));
switch (t1672) {
case INT64_C(1):
{
t1671 = v6;
break;
}
default: {
t1671 = 1713720;
break;
}
}
float t1673;
uint8_t t1674 = ((uint8_t)tn_lt_f32((((float)v17) + (0.5f)), (v5 * (10.0f))));
switch (t1674) {
case INT64_C(1):
{
t1673 = (0.7f);
break;
}
default: {
t1673 = (0.0f);
break;
}
}
S_18_Paint t1675 = f_lit(t1671, t1673);
tn_ks = (ks ? ks : &sv4); tn_ksd = 0;
f_box(v0, t1669, t1670, t1675);
}
tn_release(m1667);
}
tn_side_exit(&sv4);
}
static void f_picture_resonance(S_18_Solids * v0, double v1, uint8_t v2, uint8_t v3, float v4, uint8_t v5, float v6, uint8_t v7) {
float v8;
float v9;
float v10;
float v11;
float v12;
float v13;
int32_t v14;
float v15;
float v16;
float v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v8 = ((float)v1);
float t1676;
uint8_t t1677 = v3;
switch (t1677) {
case INT64_C(1):
{
t1676 = (16.0f);
break;
}
default: {
t1676 = (32.0f);
break;
}
}
v9 = (v8 * t1676);
tn_arr * t1678 = tn_arr_new(3, 4, 251658287);
((float *)t1678->p)[0] = (-5.0f);
((float *)t1678->p)[1] = (0.0f);
((float *)t1678->p)[2] = (5.0f);
tn_arr * t1679 = f_each(t1678);
tn_arr * t1680 = t1679;
tn_side sv0; tn_side_enter(&sv0);
char *m1681 = tn_mark();
for (int64_t it1680 = 0; it1680 < t1680->len; it1680++) { tn_release(m1681);
v10 = ((float *)t1680->p)[it1680];
v11 = v10;
S_vec3 t1683 = f_shader_new_vec3_float_float_float(v11, (0.3f), (0.0f));
S_vec3 t1684 = f_shader_new_vec3_float_float_float((0.8f), (0.6f), (1.4f));
S_18_Paint t1685 = f_plain(5005176);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_block(v0, t1683, t1684, t1685, (0.0f), (0.08f));
}
tn_release(m1681);
tn_side_exit(&sv0);
S_vec3 t1686 = f_shader_new_vec3_float_float_float((0.0f), (0.72f), (0.0f));
S_vec3 t1687 = f_shader_new_vec3_float_float_float((11.2f), (0.24f), (0.8f));
S_18_Paint t1688 = f_paint(9875145, (0.0f), (1.0f), (0.8f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t1686, t1687, t1688);
S_vec3 t1689 = f_shader_new_vec3_float_float_float((0.0f), (0.8f), (0.0f));
S_vec3 t1690 = f_shader_new_vec3_float_float_float((0.0f), (1.5f), (0.0f));
S_18_Paint t1691 = f_paint(9875145, (0.0f), (1.0f), (0.8f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1689, t1690, (0.17f), t1691);
float t1692;
uint8_t t1693 = v2;
switch (t1693) {
case INT64_C(1):
{
t1692 = (0.0f);
break;
}
default: {
t1692 = (0.5f);
break;
}
}
v12 = t1692;
S_vec3 t1694 = f_shader_new_vec3_float_float_float((0.0f), (1.45f), (0.0f));
S_vec3 t1695 = f_shader_new_vec3_float_float_float((0.0f), (1.62f), (0.0f));
int32_t t1696;
uint8_t t1697 = v2;
switch (t1697) {
case INT64_C(1):
{
t1696 = 16761960;
break;
}
default: {
t1696 = 16744815;
break;
}
}
S_18_Paint t1698 = f_lit(t1696, (0.4f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1694, t1695, (0.34f), t1698);
S_vec3 t1699 = f_shader_new_vec3_float_float_float((0.0f), ((1.62f) + v12), (0.0f));
S_vec3 t1700 = f_shader_new_vec3_float_float_float((0.0f), ((1.8f) + v12), (0.0f));
int32_t t1701;
uint8_t t1702 = v2;
switch (t1702) {
case INT64_C(1):
{
t1701 = 16761960;
break;
}
default: {
t1701 = 16744815;
break;
}
}
S_18_Paint t1703 = f_lit(t1701, (0.4f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1699, t1700, (0.34f), t1703);
S_vec3 t1704 = f_shader_new_vec3_float_float_float((0.0f), ((1.8f) + v12), (0.0f));
S_vec3 t1705 = f_shader_new_vec3_float_float_float((0.0f), ((2.3f) + v12), (0.0f));
S_18_Paint t1706 = f_paint(9875145, (0.0f), (1.0f), (0.8f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1704, t1705, (0.17f), t1706);
S_vec3 t1707 = f_shader_new_vec3_float_float_float((0.0f), ((3.1f) + v12), (-0.45f));
S_vec3 t1708 = f_shader_new_vec3_float_float_float((0.0f), ((3.1f) + v12), (0.26f));
S_18_Paint t1709 = f_paint(1713720, (0.0f), (1.0f), (0.6f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1707, t1708, (0.95f), t1709);
S_vec3 t1710 = f_shader_new_vec3_float_float_float((0.0f), ((3.1f) + v12), (0.32f));
S_vec3 t1711 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
S_18_Paint t1712 = f_paint(16761960, (0.35f), (1.0f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t1710, t1711, (0.9f), (0.08f), t1712);
float t1713 = f_sin_solids(v9);
v13 = ((0.09f) * t1713);
S_vec3 t1714 = f_shader_new_vec3_float_float_float((0.0f), ((3.1f) + v12), (0.2f));
S_vec3 t1715 = f_shader_new_vec3_float_float_float((0.0f), ((3.1f) + v12), ((0.3f) + (v13 * (0.4f))));
S_18_Paint t1716 = f_paint(6965804, (0.0f), (1.0f), (0.1f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1714, t1715, (0.78f), t1716);
S_vec3 t1717 = f_shader_new_vec3_float_float_float((0.0f), ((3.1f) + v12), ((0.34f) + v13));
S_18_Paint t1718 = f_lit(16761960, (0.6f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t1717, (0.26f), t1718);
if (v2) {
tn_side sv1; tn_side_enter(&sv1);
char *m1719 = tn_mark();
{
for (v14 = 0; v14 < 6; v14++) { tn_release(m1719);
float t1721 = f_beat(v1, (1.5f));
v15 = ((((float)v14) + t1721) * (0.95f));
S_0globals * t1722 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1723 = t1722->f0;
tn_arr * t1724 = t1723;
tn_side sv2; tn_side_enter(&sv2);
char *m1725 = tn_mark();
for (int64_t it1724 = 0; it1724 < t1724->len; it1724++) { tn_release(m1725);
v16 = ((float *)t1724->p)[it1724];
v17 = v16;
S_vec3 t1727 = f_shader_new_vec3_float_float_float((v17 * v15), (0.9f), (0.3f));
S_18_Paint t1728 = f_lit(16761960, (1.0f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_ball(v0, t1727, (0.09f), t1728);
}
tn_release(m1725);
tn_side_exit(&sv2);
}
tn_release(m1719);
}
tn_side_exit(&sv1);
}
tn_ks = ks; tn_ksd = 0;
f__fork(v0, v1, (-4.4f), 1, v5, v4, 6680515);
tn_ks = ks; tn_ksd = 0;
f__fork(v0, v1, (4.4f), 0, v7, v6, 11639551);
}
static inline int32_t f__tint(int32_t v0) {
int32_t t1729;
uint8_t t1730 = (v0 == 0);
switch (t1730) {
case INT64_C(1):
{
t1729 = 16757596;
break;
}
default: {
int32_t t1731;
uint8_t t1732 = (v0 == 1);
switch (t1732) {
case INT64_C(1):
{
t1731 = 8376575;
break;
}
default: {
t1731 = 6680515;
break;
}
}
t1729 = t1731;
break;
}
}
return t1729;
}
static inline S_18_Paint f__covering(int32_t v0) {
if ((v0 == 0)) {
S_18_Paint t1733 = f_paint(13223099, (0.0f), (1.0f), (0.1f));
return t1733;
}
if ((v0 == 1)) {
S_18_Paint t1734 = f_paint(12158803, (0.0f), (1.0f), (0.25f));
return t1734;
}
if ((v0 == 2)) {
S_18_Paint t1735 = f_paint(12576490, (0.04f), (0.38f), (1.0f));
return t1735;
}
S_18_Paint t1736 = f_paint(10571098, (0.0f), (1.0f), (0.02f));
return t1736;
}
static inline float f__share(float v0, float v1) {
float t1737 = tn_min_f32((1.0f), v0);
float t1738 = tn_max_f32(v1, t1737);
return t1738;
}
static inline float f__flat(S_vec3 v0) {
float t1739 = v0.f0;
float t1740 = v0.f0;
float t1741 = v0.f2;
float t1742 = v0.f2;
float t1743 = sqrtf(((t1739 * t1740) + (t1741 * t1742)));
return t1743;
}
static inline S_vec3 f__place(tn_arr * v0, int32_t v1) {
int64_t t1744 = (int64_t)v1;
if (__builtin_expect((uint64_t)t1744 >= (uint64_t)v0->len, 0)) tn_panic(1, 268435481, t1744, v0->len);
float t1745 = ((float *)v0->p)[t1744];
int32_t t1746; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t1746), 0)) tn_panic(217, 268435481, 0, 0);
int64_t t1747 = (int64_t)t1746;
if (__builtin_expect((uint64_t)t1747 >= (uint64_t)v0->len, 0)) tn_panic(1, 268435481, t1747, v0->len);
float t1748 = ((float *)v0->p)[t1747];
S_vec3 t1749 = f_shader_new_vec3_float_float_float(t1745, (0.0f), t1748);
return t1749;
}
static void f_picture_rooms(S_18_Solids * v0, float v1, int32_t v2, tn_arr * v3, tn_arr * v4, S_15_DemosListener v5, tn_arr * v6, tn_arr * v7, tn_arr * v8) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__rooms(v0, v2, v3, v4);
tn_ks = ks; tn_ksd = 0;
f__things(v0, v1, v6, v5);
float t1750 = v5.f0;
float t1751 = v5.f1;
S_vec3 t1752 = f_shader_new_vec3_float_float_float(t1750, (1.6f), t1751);
tn_ks = ks; tn_ksd = 0;
f__ways(v0, v1, v6, v7, v8, t1752);
}
static void f__rooms(S_18_Solids * v0, int32_t v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
float v5;
S_18_Paint v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
uint8_t v11;
float v12;
float v13;
float v14;
float v15;
S_18_Frame v16;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t1753 = f_shader_new_vec3_float_float_float((0.0f), (-0.06f), (0.0f));
S_vec3 t1754 = f_shader_new_vec3_float_float_float((12.4f), (0.14f), (9.6f));
S_18_Paint t1755 = f_paint(9071180, (0.0f), (1.0f), (0.35f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1753, t1754, t1755, (0.0f), (0.02f));
S_vec3 t1756 = f_shader_new_vec3_float_float_float((0.0f), (0.012f), (0.0f));
S_vec3 t1757 = f_shader_new_vec3_float_float_float((11.7f), (0.02f), (1.5f));
S_18_Paint t1758 = f_paint(7820362, (0.0f), (1.0f), (0.1f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1756, t1757, t1758, (0.0f), (0.005f));
tn_side sv0; tn_side_enter(&sv0);
char *m1759 = tn_mark();
{
for (v4 = 0; v4 < 15; v4++) { tn_release(m1759);
v5 = ((-4.2f) + ((0.6f) * ((float)v4)));
S_vec3 t1761 = f_shader_new_vec3_float_float_float((0.0f), (0.0105f), v5);
S_vec3 t1762 = f_shader_new_vec3_float_float_float((12.0f), (0.004f), (0.015f));
S_18_Paint t1763 = f_plain(6112819);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_bar(v0, t1761, t1762, t1763);
}
tn_release(m1759);
}
tn_side_exit(&sv0);
S_18_Paint t1764 = f__covering(v1);
v6 = t1764;
int32_t t1765 = v2->len;
int32_t t1766 = (t1765 / 4);
tn_side sv1; tn_side_enter(&sv1);
char *m1767 = tn_mark();
{
for (v7 = 0; v7 < t1766; v7++) { tn_release(m1767);
v8 = (v7 * 4);
int64_t t1769 = (int64_t)v8;
if (__builtin_expect((uint64_t)t1769 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435502, t1769, v2->len);
float t1770 = ((float *)v2->p)[t1769];
int64_t t1771 = ((int64_t)v8 + (int64_t)1);
if (__builtin_expect((uint64_t)t1771 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435502, t1771, v2->len);
float t1772 = ((float *)v2->p)[t1771];
S_vec3 t1773 = f_shader_new_vec3_float_float_float(t1770, ((1.15f) / (2.0f)), t1772);
int64_t t1774 = ((int64_t)v8 + (int64_t)2);
if (__builtin_expect((uint64_t)t1774 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435502, t1774, v2->len);
float t1775 = ((float *)v2->p)[t1774];
int64_t t1776 = ((int64_t)v8 + (int64_t)3);
if (__builtin_expect((uint64_t)t1776 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435502, t1776, v2->len);
float t1777 = ((float *)v2->p)[t1776];
S_vec3 t1778 = f_shader_new_vec3_float_float_float(t1775, (1.15f), t1777);
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_block(v0, t1773, t1778, v6, (0.0f), (0.02f));
int64_t t1779 = (int64_t)v8;
if (__builtin_expect((uint64_t)t1779 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435503, t1779, v2->len);
float t1780 = ((float *)v2->p)[t1779];
int64_t t1781 = ((int64_t)v8 + (int64_t)1);
if (__builtin_expect((uint64_t)t1781 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435503, t1781, v2->len);
float t1782 = ((float *)v2->p)[t1781];
S_vec3 t1783 = f_shader_new_vec3_float_float_float(t1780, ((1.15f) + (0.02f)), t1782);
int64_t t1784 = ((int64_t)v8 + (int64_t)2);
if (__builtin_expect((uint64_t)t1784 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435503, t1784, v2->len);
float t1785 = ((float *)v2->p)[t1784];
int64_t t1786 = ((int64_t)v8 + (int64_t)3);
if (__builtin_expect((uint64_t)t1786 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435503, t1786, v2->len);
float t1787 = ((float *)v2->p)[t1786];
S_vec3 t1788 = f_shader_new_vec3_float_float_float((t1785 + (0.03f)), (0.04f), (t1787 + (0.03f)));
S_18_Paint t1789 = f_paint(2831165, (0.0f), (1.0f), (0.4f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_block(v0, t1783, t1788, t1789, (0.0f), (0.008f));
}
tn_release(m1767);
}
tn_side_exit(&sv1);
int32_t t1790 = v3->len;
int32_t t1791 = (t1790 / 4);
{
for (v9 = 0; v9 < t1791; v9++) { 
v10 = (v9 * 4);
int64_t t1793 = ((int64_t)v10 + (int64_t)2);
if (__builtin_expect((uint64_t)t1793 >= (uint64_t)v3->len, 0)) tn_panic(1, 268435507, t1793, v3->len);
float t1794 = ((float *)v3->p)[t1793];
v11 = (t1794 != (0.0f));
float t1795;
uint8_t t1796 = v11;
switch (t1796) {
case INT64_C(1):
{
t1795 = (0.0f);
break;
}
default: {
t1795 = ((3.1415927f) / (2.0f));
break;
}
}
v12 = t1795;
int64_t t1797 = ((int64_t)v10 + (int64_t)3);
if (__builtin_expect((uint64_t)t1797 >= (uint64_t)v3->len, 0)) tn_panic(1, 268435509, t1797, v3->len);
float t1798 = ((float *)v3->p)[t1797];
v13 = (v12 + (t1798 * (1.75f)));
float t1799;
uint8_t t1800 = v11;
switch (t1800) {
case INT64_C(1):
{
t1799 = ((1.3f) / (2.0f));
break;
}
default: {
t1799 = (0.0f);
break;
}
}
v14 = t1799;
float t1801;
uint8_t t1802 = v11;
switch (t1802) {
case INT64_C(1):
{
t1801 = (0.0f);
break;
}
default: {
t1801 = ((1.3f) / (2.0f));
break;
}
}
v15 = t1801;
int64_t t1803 = (int64_t)v10;
if (__builtin_expect((uint64_t)t1803 >= (uint64_t)v3->len, 0)) tn_panic(1, 268435512, t1803, v3->len);
float t1804 = ((float *)v3->p)[t1803];
int64_t t1805 = ((int64_t)v10 + (int64_t)1);
if (__builtin_expect((uint64_t)t1805 >= (uint64_t)v3->len, 0)) tn_panic(1, 268435512, t1805, v3->len);
float t1806 = ((float *)v3->p)[t1805];
S_vec3 t1807 = f_shader_new_vec3_float_float_float((t1804 - v14), (0.0f), (t1806 + v15));
S_18_Frame t1808 = f_turned(t1807, v13);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t1809 = f_enter(v0, t1808);
v16 = t1809;
S_vec3 t1810 = f_shader_new_vec3_float_float_float(((1.3f) / (2.0f)), ((1.15f) / (2.0f)), (0.0f));
S_vec3 t1811 = f_shader_new_vec3_float_float_float(((1.3f) - (0.06f)), ((1.15f) - (0.06f)), (0.07f));
S_18_Paint t1812 = f_paint(14711359, (0.0f), (1.0f), (0.4f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1810, t1811, t1812, (0.0f), (0.02f));
S_vec3 t1813 = f_shader_new_vec3_float_float_float(((1.3f) - (0.2f)), (0.7f), (0.07f));
S_18_Paint t1814 = f_paint(15260080, (0.1f), (1.0f), (1.0f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t1813, (0.05f), t1814);
v0->f1 = v16;
}

}

}
static void f__things(S_18_Solids * v0, float v1, tn_arr * v2, S_15_DemosListener v3) {
S_18_Frame v4;
S_18_Frame v5;
float v6;
S_18_Frame v7;
float v8;
float v9;
S_18_Frame v10;
int32_t v11;
float v12;
float v13;
float v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_18_Frame t1815 = v0->f1;
v4 = t1815;
S_vec3 t1816 = f__place(v2, 0);
S_18_Frame t1817 = f_at(t1816);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t1818 = f_enter(v0, t1817);
v5 = t1818;
int64_t t1819 = (int64_t)3;
if (__builtin_expect((uint64_t)t1819 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435523, t1819, v2->len);
float t1820 = ((float *)v2->p)[t1819];
v6 = t1820;
S_vec3 t1821 = f_shader_new_vec3_float_float_float((0.0f), (0.4f), (-0.1f));
S_vec3 t1822 = f_shader_new_vec3_float_float_float((1.3f), (0.8f), (0.55f));
S_18_Paint t1823 = f_paint(5979180, (0.0f), (1.0f), (0.4f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t1821, t1822, t1823);
S_vec3 t1824 = f_shader_new_vec3_float_float_float((0.0f), (1.02f), (-0.05f));
S_vec3 t1825 = f_shader_new_vec3_float_float_float((0.8f), (0.42f), (0.3f));
S_18_Paint t1826 = f_paint(11878447, (0.0f), (1.0f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1824, t1825, t1826, (0.0f), (0.06f));
S_vec3 t1827 = f_shader_new_vec3_float_float_float((-0.2f), (1.02f), (0.09f));
S_vec3 t1828 = f_shader_new_vec3_float_float_float((-0.2f), (1.02f), ((0.11f) + ((0.025f) * v6)));
S_18_Paint t1829 = f_paint(1907225, (0.0f), (1.0f), (0.2f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1827, t1828, (0.14f), t1829);
S_vec3 t1830 = f_shader_new_vec3_float_float_float((0.18f), (1.08f), (0.105f));
S_vec3 t1831 = f_shader_new_vec3_float_float_float((0.3f), (0.12f), (0.02f));
int32_t t1832 = f__tint(0);
S_18_Paint t1833 = f_lit(t1832, ((0.5f) + ((0.4f) * v6)));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1830, t1831, t1833, (0.0f), (0.008f));
S_vec3 t1834 = f_shader_new_vec3_float_float_float((0.32f), (1.2f), (-0.1f));
S_vec3 t1835 = f_shader_new_vec3_float_float_float((0.5f), (1.75f), (-0.1f));
S_18_Paint t1836 = f_paint(14212578, (0.0f), (1.0f), (1.0f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1834, t1835, (0.01f), t1836);
v0->f1 = v4;
S_vec3 t1837 = f__place(v2, 9);
S_18_Frame t1838 = f_at(t1837);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t1839 = f_enter(v0, t1838);
v7 = t1839;
int64_t t1840 = ((int64_t)9 + (int64_t)3);
if (__builtin_expect((uint64_t)t1840 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435532, t1840, v2->len);
float t1841 = ((float *)v2->p)[t1840];
v8 = t1841;
S_vec3 t1842 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t1843 = f_shader_new_vec3_float_float_float((0.0f), (0.52f), (0.0f));
S_18_Paint t1844 = f_paint(7031344, (0.0f), (1.0f), (0.1f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1842, t1843, (0.28f), t1844);
S_vec3 t1845 = f_shader_new_vec3_float_float_float((0.0f), (0.6f), (0.0f));
S_vec3 t1846 = f_shader_new_vec3_float_float_float((0.42f), (0.16f), (0.24f));
S_18_Paint t1847 = f_paint(4870748, (0.0f), (1.0f), (0.8f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1845, t1846, t1847, (0.0f), (0.03f));
S_vec3 t1848 = f_shader_new_vec3_float_float_float((0.0f), (0.74f), (0.0f));
S_vec3 t1849 = f_shader_new_vec3_float_float_float((0.72f), (0.14f), (0.26f));
S_18_Paint t1850 = f_paint(6055537, (v8 * (0.3f)), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1848, t1849, t1850, (0.0f), (0.03f));
S_vec3 t1851 = f_shader_new_vec3_float_float_float((0.34f), (0.75f), (0.0f));
S_vec3 t1852 = f_shader_new_vec3_float_float_float((0.66f), (0.78f), (0.0f));
S_18_Paint t1853 = f_paint(6055537, (0.0f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_cone(v0, t1851, t1852, (0.08f), t1853);
v9 = ((0.1f) + (((0.9f) * ((1.0f) - v8)) * (0.9f)));
S_vec3 t1854 = f_shader_new_vec3_float_float_float((-0.75f), ((0.95f) + (v9 * (0.3f))), (0.0f));
S_vec3 t1855 = f_shader_new_vec3_float_float_float((0.0f), ((0.87f) + v9), (0.0f));
S_18_Paint t1856 = f_plain(10121798);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1854, t1855, (0.025f), t1856);
S_vec3 t1857 = f_shader_new_vec3_float_float_float((0.0f), ((0.87f) + v9), (0.0f));
S_vec3 t1858 = f_shader_new_vec3_float_float_float((0.14f), (0.16f), (0.26f));
S_18_Paint t1859 = f_paint(10134702, (0.0f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t1857, t1858, t1859, (0.0f), (0.02f));
v0->f1 = v4;
S_vec3 t1860 = f__place(v2, (9 * 2));
S_18_Frame t1861 = f_at(t1860);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t1862 = f_enter(v0, t1861);
v10 = t1862;
S_vec3 t1863 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t1864 = f_shader_new_vec3_float_float_float((0.0f), (0.3f), (0.0f));
S_18_Paint t1865 = f_paint(10985619, (0.0f), (1.0f), (0.15f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1863, t1864, (0.85f), t1865);
S_vec3 t1866 = f_shader_new_vec3_float_float_float((0.0f), (0.3f), (0.0f));
S_vec3 t1867 = f_shader_new_vec3_float_float_float((0.0f), (0.32f), (0.0f));
S_18_Paint t1868 = f_paint(4166581, (0.1f), (1.0f), (1.0f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1866, t1867, (0.74f), t1868);
S_vec3 t1869 = f_shader_new_vec3_float_float_float((0.0f), (0.3f), (0.0f));
S_vec3 t1870 = f_shader_new_vec3_float_float_float((0.0f), (0.95f), (0.0f));
S_18_Paint t1871 = f_paint(10985619, (0.0f), (1.0f), (0.15f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t1869, t1870, (0.09f), t1871);
tn_side sv0; tn_side_enter(&sv0);
char *m1872 = tn_mark();
{
for (v11 = 0; v11 < 40; v11++) { tn_release(m1872);
float t1874 = f_rest(((v1 * (0.9f)) + (((float)v11) * (0.137f))), (1.0f));
v12 = t1874;
v13 = (((float)v11) * (2.4f));
v14 = ((0.62f) * v12);
float t1875 = f_cos_solids(v13);
float t1876 = f_sin_solids(v13);
S_vec3 t1877 = f_shader_new_vec3_float_float_float((v14 * t1875), (((0.95f) + ((1.5f) * v12)) - (((2.2f) * v12) * v12)), (v14 * t1876));
S_18_Paint t1878 = f_paint(13956095, (0.3f), (0.85f), (1.0f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ball(v0, t1877, (0.03f), t1878);
}
tn_release(m1872);
}
tn_side_exit(&sv0);
v0->f1 = v4;
float t1879 = v3.f0;
float t1880 = v3.f1;
S_vec3 t1881 = f_shader_new_vec3_float_float_float(t1879, (0.0f), t1880);
float t1882 = v3.f2;
S_18_Paint t1883 = f_paint(15330802, (0.0f), (1.0f), (0.5f));
float t1884 = v3.f3;
tn_ks = ks; tn_ksd = 0;
f_robot(v0, t1881, t1882, t1883, t1884, (0.82f));
}
static inline S_vec3 f__point(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t t1885; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t1885), 0)) tn_panic(217, 268435556, 0, 0);
int32_t t1886; if (__builtin_expect(__builtin_mul_overflow(t1885, 3, &t1886), 0)) tn_panic(217, 268435556, 0, 0);
int64_t t1887 = (int64_t)t1886;
if (__builtin_expect((uint64_t)t1887 >= (uint64_t)v0->len, 0)) tn_panic(1, 268435556, t1887, v0->len);
float t1888 = ((float *)v0->p)[t1887];
int32_t t1889; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t1889), 0)) tn_panic(217, 268435556, 0, 0);
int32_t t1890; if (__builtin_expect(__builtin_mul_overflow(t1889, 3, &t1890), 0)) tn_panic(217, 268435556, 0, 0);
int32_t t1891; if (__builtin_expect(__builtin_add_overflow(t1890, 2, &t1891), 0)) tn_panic(217, 268435556, 0, 0);
int64_t t1892 = (int64_t)t1891;
if (__builtin_expect((uint64_t)t1892 >= (uint64_t)v0->len, 0)) tn_panic(1, 268435556, t1892, v0->len);
float t1893 = ((float *)v0->p)[t1892];
S_vec3 t1894 = f_shader_new_vec3_float_float_float(t1888, (1.35f), t1893);
return t1894;
}
static void f__ways(S_18_Solids * v0, float v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_vec3 v5) {
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
float v10;
float v11;
float v12;
float v13;
S_18_Paint v14;
float v15;
float v16;
float v17;
float v18;
float v19;
uint8_t v20;
S_vec3 v21;
S_vec3 v22;
S_vec3 v23;
float v24;
float v25;
float v26;
int32_t v27;
float v28;
float v29;
int32_t v30;
S_vec3 v31;
S_vec3 v32;
float v33;
float v34;
float v35;
S_vec3 v36;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v6 = 0;
int32_t t1895 = v4->len;
int32_t t1896 = t1895;
tn_side sv0; tn_side_enter(&sv0);
char *m1897 = tn_mark();
{
for (v7 = 0; v7 < t1896; v7++) { tn_release(m1897);
int32_t t1899; if (__builtin_expect(__builtin_mul_overflow(v7, 9, &t1899), 0)) tn_panic(217, 268435563, 0, 0);
v8 = t1899;
int64_t t1900 = (int64_t)v7;
if (__builtin_expect((uint64_t)t1900 >= (uint64_t)v4->len, 0)) tn_panic(1, 268435564, t1900, v4->len);
int32_t t1901 = ((int32_t *)v4->p)[t1900];
v9 = t1901;
int32_t t1902; if (__builtin_expect(__builtin_add_overflow(v8, 4, &t1902), 0)) tn_panic(217, 268435565, 0, 0);
int64_t t1903 = (int64_t)t1902;
if (__builtin_expect((uint64_t)t1903 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435565, t1903, v2->len);
float t1904 = ((float *)v2->p)[t1903];
v10 = t1904;
int32_t t1905; if (__builtin_expect(__builtin_add_overflow(v8, 5, &t1905), 0)) tn_panic(217, 268435566, 0, 0);
int64_t t1906 = (int64_t)t1905;
if (__builtin_expect((uint64_t)t1906 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435566, t1906, v2->len);
float t1907 = ((float *)v2->p)[t1906];
v11 = t1907;
float t1908 = tn_max_f32((1e-5f), v10);
float t1909 = f__share(((1.0f) + (((20.0f) * (f_log10f(t1908))) / (42.0f))), (0.06f));
v12 = t1909;
float t1910;
uint8_t t1911 = ((uint8_t)tn_lt_f32((0.0f), v11));
switch (t1911) {
case INT64_C(1):
{
float t1912 = f__share(((1.0f) - (v11 / (5000.0f))), (0.0f));
t1910 = t1912;
break;
}
default: {
t1910 = (0.0f);
break;
}
}
v13 = t1910;
int32_t t1913 = f__tint(v7);
S_18_Paint t1914 = f_glass(t1913, ((0.35f) + ((0.55f) * v12)), ((0.25f) + ((0.7f) * v12)));
v14 = t1914;
int32_t t1915; if (__builtin_expect(__builtin_add_overflow(v8, 6, &t1915), 0)) tn_panic(217, 268435570, 0, 0);
int64_t t1916 = (int64_t)t1915;
if (__builtin_expect((uint64_t)t1916 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435570, t1916, v2->len);
float t1917 = ((float *)v2->p)[t1916];
float t1918 = v5.f0;
v15 = (t1917 - t1918);
int32_t t1919; if (__builtin_expect(__builtin_add_overflow(v8, 8, &t1919), 0)) tn_panic(217, 268435571, 0, 0);
int64_t t1920 = (int64_t)t1919;
if (__builtin_expect((uint64_t)t1920 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435571, t1920, v2->len);
float t1921 = ((float *)v2->p)[t1920];
float t1922 = v5.f2;
v16 = (t1921 - t1922);
int64_t t1923 = (int64_t)v8;
if (__builtin_expect((uint64_t)t1923 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435572, t1923, v2->len);
float t1924 = ((float *)v2->p)[t1923];
float t1925 = v5.f0;
v17 = (t1924 - t1925);
int32_t t1926; if (__builtin_expect(__builtin_add_overflow(v8, 2, &t1926), 0)) tn_panic(217, 268435573, 0, 0);
int64_t t1927 = (int64_t)t1926;
if (__builtin_expect((uint64_t)t1927 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435573, t1927, v2->len);
float t1928 = ((float *)v2->p)[t1927];
float t1929 = v5.f2;
v18 = (t1928 - t1929);
v19 = ((v15 * v18) - (v16 * v17));
uint8_t t1930 = (v9 == 0);
if (!t1930) {
uint8_t t1931 = (v9 > 2);
if (t1931) {
t1931 = (v19 < (0.001f));
}
uint8_t t1932 = t1931;
if (t1932) {
t1932 = (v19 > (-0.001f));
}
t1930 = t1932;
}
v20 = t1930;
if (v20) {
float t1933 = v5.f0;
float t1934 = v5.f2;
S_vec3 t1935 = f_shader_new_vec3_float_float_float(t1933, (1.35f), t1934);
v21 = t1935;
int64_t t1936 = (int64_t)v8;
if (__builtin_expect((uint64_t)t1936 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435578, t1936, v2->len);
float t1937 = ((float *)v2->p)[t1936];
int32_t t1938; if (__builtin_expect(__builtin_add_overflow(v8, 2, &t1938), 0)) tn_panic(217, 268435578, 0, 0);
int64_t t1939 = (int64_t)t1938;
if (__builtin_expect((uint64_t)t1939 >= (uint64_t)v2->len, 0)) tn_panic(1, 268435578, t1939, v2->len);
float t1940 = ((float *)v2->p)[t1939];
S_vec3 t1941 = f_shader_new_vec3_float_float_float(t1937, (1.35f), t1940);
v22 = t1941;
S_vec3 t1942 = f_shader_sub_vec3_vec3(v22, v21);
v23 = t1942;
float t1943 = f_shader_fn_dot_vec3_vec3(v23, v23);
float t1944 = sqrtf(t1943);
v24 = t1944;
v25 = (0.6f);
tn_side sv1; tn_side_enter(&sv1);
char *m1945 = tn_mark();
for (;;) { tn_release(m1945);
if (!((uint8_t)tn_lt_f32(v25, v24))) break;
S_vec3 t1947 = f_shader_mul_vec3_float(v23, (v25 / v24));
S_vec3 t1948 = f_shader_add_vec3_vec3(v21, t1947);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ball(v0, t1948, ((0.028f) + ((0.03f) * v12)), v14);
v25 = (v25 + (0.34f));
}
tn_release(m1945);
tn_side_exit(&sv1);
} else {
v26 = (0.0f);
int32_t t1949 = v9;
{
for (v27 = 1; v27 < t1949; v27++) { 
S_vec3 t1951 = f__point(v3, v6, v27);
S_vec3 t1952 = f__point(v3, v6, (v27 - 1));
S_vec3 t1953 = f_shader_sub_vec3_vec3(t1951, t1952);
float t1954 = f__flat(t1953);
v26 = (v26 + t1954);
}

}

v28 = (0.0f);
float t1955 = f_rest(((v1 * (5.0f)) + (((float)v7) * (2.0f))), (v26 + (2.0f)));
v29 = t1955;
int32_t t1956 = v9;
tn_side sv2; tn_side_enter(&sv2);
char *m1957 = tn_mark();
{
for (v30 = 1; v30 < t1956; v30++) { tn_release(m1957);
S_vec3 t1959 = f__point(v3, v6, (v30 - 1));
v31 = t1959;
S_vec3 t1960 = f__point(v3, v6, v30);
v32 = t1960;
S_vec3 t1961 = f_shader_sub_vec3_vec3(v32, v31);
float t1962 = f__flat(t1961);
v33 = t1962;
v34 = (v26 - v29);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, v31, v32, ((0.014f) + ((0.034f) * v12)), v14);
if (((v30 + 1) < v9)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ball(v0, v32, ((0.02f) + ((0.036f) * v12)), v14);
}
uint8_t t1963 = ((uint8_t)tn_lt_f32((0.0f), v33));
if (t1963) {
t1963 = (v34 >= v28);
}
uint8_t t1964 = t1963;
if (t1964) {
t1964 = ((uint8_t)tn_lt_f32(v34, (v28 + v33)));
}
if (t1964) {
S_vec3 t1965 = f_shader_sub_vec3_vec3(v32, v31);
S_vec3 t1966 = f_shader_mul_vec3_float(t1965, ((v34 - v28) / v33));
S_vec3 t1967 = f_shader_add_vec3_vec3(v31, t1966);
int32_t t1968 = f__tint(v7);
S_18_Paint t1969 = f_lit(t1968, (1.0f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ball(v0, t1967, ((0.05f) + ((0.07f) * v12)), t1969);
}
v28 = (v28 + v33);
}
tn_release(m1957);
}
tn_side_exit(&sv2);
}
S_vec3 t1970 = f_shader_new_vec3_float_float_float(v15, (0.0f), v16);
float t1971 = f__flat(t1970);
float t1972 = tn_max_f32((0.01f), t1971);
v35 = t1972;
float t1973 = v5.f0;
float t1974 = v5.f2;
S_vec3 t1975 = f_shader_new_vec3_float_float_float((t1973 + ((v15 / v35) * (0.62f))), (1.95f), (t1974 + ((v16 / v35) * (0.62f))));
v36 = t1975;
float t1976 = v36.f0;
float t1977 = v36.f1;
float t1978 = v36.f2;
S_vec3 t1979 = f_shader_new_vec3_float_float_float((t1976 + ((v15 / v35) * ((0.12f) + ((0.3f) * v12)))), t1977, (t1978 + ((v16 / v35) * ((0.12f) + ((0.3f) * v12)))));
int32_t t1980 = f__tint(v7);
S_18_Paint t1981 = f_lit(t1980, ((0.9f) - ((0.5f) * v13)));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_cone(v0, v36, t1979, ((0.05f) + ((0.06f) * v12)), t1981);
int32_t t1982; if (__builtin_expect(__builtin_add_overflow(v6, v9, &t1982), 0)) tn_panic(217, 268435610, 0, 0);
v6 = t1982;
}
tn_release(m1897);
}
tn_side_exit(&sv0);
}
static void f_picture_soft_ground(S_18_Solids * v0, tn_arr * v1, int32_t v2, float v3, float v4, float v5) {
S_18_Paint v6;
int32_t v7;
float v8;
float v9;
int32_t v10;
float v11;
int32_t v12;
float v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_18_Paint t1983 = f_paint(9069112, (0.0f), (1.0f), (0.15f));
v6 = t1983;
tn_side sv0; tn_side_enter(&sv0);
char *m1984 = tn_mark();
{
for (v7 = 0; v7 < 5; v7++) { tn_release(m1984);
S_vec3 t1986 = f_shader_new_vec3_float_float_float(((((float)v7) - (2.0f)) * ((2.0f) + (0.12f))), (((0.45f) / (2.0f)) + (0.03f)), (0.0f));
S_vec3 t1987 = f_shader_new_vec3_float_float_float((0.12f), ((0.45f) + (0.06f)), ((4.0f) + ((2.0f) * (0.12f))));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t1986, t1987, v6);
}
tn_release(m1984);
}
tn_side_exit(&sv0);
S_0globals * t1988 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t1989 = t1988->f0;
tn_arr * t1990 = t1989;
tn_side sv1; tn_side_enter(&sv1);
char *m1991 = tn_mark();
for (int64_t it1990 = 0; it1990 < t1990->len; it1990++) { tn_release(m1991);
v8 = ((float *)t1990->p)[it1990];
v9 = v8;
S_vec3 t1993 = f_shader_new_vec3_float_float_float((0.0f), (((0.45f) / (2.0f)) + (0.02f)), (v9 * (((4.0f) / (2.0f)) + ((0.12f) / (2.0f)))));
S_vec3 t1994 = f_shader_new_vec3_float_float_float(((4.0f) * ((2.0f) + (0.12f))), ((0.45f) + (0.04f)), (0.12f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_box(v0, t1993, t1994, v6);
}
tn_release(m1991);
tn_side_exit(&sv1);
int32_t t1995 = v1->len;
int32_t t1996 = (t1995 / 3);
tn_side sv2; tn_side_enter(&sv2);
char *m1997 = tn_mark();
{
for (v10 = 0; v10 < t1996; v10++) { tn_release(m1997);
int64_t t1999 = ((int64_t)v10 * (int64_t)3);
if (__builtin_expect((uint64_t)t1999 >= (uint64_t)v1->len, 0)) tn_panic(1, 285212694, t1999, v1->len);
float t2000 = ((float *)v1->p)[t1999];
int64_t t2001 = (((int64_t)v10 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t2001 >= (uint64_t)v1->len, 0)) tn_panic(1, 285212694, t2001, v1->len);
float t2002 = ((float *)v1->p)[t2001];
int64_t t2003 = (((int64_t)v10 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t2003 >= (uint64_t)v1->len, 0)) tn_panic(1, 285212694, t2003, v1->len);
float t2004 = ((float *)v1->p)[t2003];
S_vec3 t2005 = f_shader_new_vec3_float_float_float(t2000, t2002, t2004);
S_18_Paint t2006 = f_paint(8225416, (0.0f), (1.0f), (0.3f));
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_ball(v0, t2005, (0.19f), t2006);
}
tn_release(m1997);
}
tn_side_exit(&sv2);
if ((v2 == 1)) {
S_vec3 t2007 = f_shader_new_vec3_float_float_float(v3, v5, v4);
S_18_Paint t2008 = f_paint(14715438, (0.0f), (1.0f), (0.4f));
tn_ks = ks; tn_ksd = 0;
f_robot(v0, t2007, (1.5708f), t2008, (v3 * (5.0f)), (1.1f));
}
if ((v2 == 2)) {
v11 = (v5 + (0.42f));
S_vec3 t2009 = f_shader_new_vec3_float_float_float(v3, v11, (v4 - (0.12f)));
S_vec3 t2010 = f_shader_new_vec3_float_float_float(v3, v11, (v4 + (0.12f)));
S_18_Paint t2011 = f_paint(2764081, (0.0f), (1.0f), (0.25f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2009, t2010, (0.42f), t2011);
S_vec3 t2012 = f_shader_new_vec3_float_float_float(v3, v11, (v4 - (0.125f)));
S_vec3 t2013 = f_shader_new_vec3_float_float_float(v3, v11, (v4 + (0.125f)));
S_18_Paint t2014 = f_paint(12830925, (0.0f), (1.0f), (0.8f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2012, t2013, ((0.42f) * (0.6f)), t2014);
tn_side sv3; tn_side_enter(&sv3);
char *m2015 = tn_mark();
{
for (v12 = 0; v12 < 5; v12++) { tn_release(m2015);
v13 = ((((float)v12) * (1.2566f)) - (v3 / (0.42f)));
float t2017 = f_cos_solids(v13);
float t2018 = f_sin_solids(v13);
S_vec3 t2019 = f_shader_new_vec3_float_float_float((v3 + (t2017 * (0.16f))), (v11 + (t2018 * (0.16f))), (v4 + (0.125f)));
S_18_Paint t2020 = f_paint(4869973, (0.0f), (1.0f), (0.6f));
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_ball(v0, t2019, (0.035f), t2020);
}
tn_release(m2015);
}
tn_side_exit(&sv3);
}
}
static inline S_vec3 f__at_softlock(int32_t v0, int32_t v1, float v2) {
S_vec3 t2021 = f_shader_new_vec3_float_float_float((((float)v0) - (9.5f)), v2, (((float)v1) - (4.0f)));
return t2021;
}
static inline S_vec3 f__spot(float v0, float v1, float v2) {
S_vec3 t2022 = f_shader_new_vec3_float_float_float((v0 - (10.0f)), v2, (v1 - (4.5f)));
return t2022;
}
static void f__bars(S_18_Solids * v0, S_vec3 v1, float v2) {
float v3;
float v4;
float v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_0globals * t2023 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t2024 = t2023->f0;
tn_arr * t2025 = t2024;
tn_side sv0; tn_side_enter(&sv0);
char *m2026 = tn_mark();
for (int64_t it2025 = 0; it2025 < t2025->len; it2025++) { tn_release(m2026);
v3 = ((float *)t2025->p)[it2025];
v4 = v3;
float t2028 = v1.f0;
float t2029 = v1.f2;
S_vec3 t2030 = f_shader_new_vec3_float_float_float(t2028, (0.72f), (t2029 + (v4 * (0.47f))));
S_vec3 t2031 = f_shader_new_vec3_float_float_float((0.26f), (1.44f), (0.12f));
S_18_Paint t2032 = f_paint(2765372, (0.0f), (1.0f), (0.6f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t2030, t2031, t2032);
}
tn_release(m2026);
tn_side_exit(&sv0);
float t2033 = v1.f0;
float t2034 = v1.f2;
S_vec3 t2035 = f_shader_new_vec3_float_float_float(t2033, (1.46f), t2034);
S_vec3 t2036 = f_shader_new_vec3_float_float_float((0.3f), (0.16f), (1.06f));
S_18_Paint t2037 = f_paint(2765372, (0.0f), (1.0f), (0.6f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t2035, t2036, t2037);
v5 = (((1.0f) - v2) * (1.16f));
tn_side sv1; tn_side_enter(&sv1);
char *m2038 = tn_mark();
int32_t t2039 = (-2);
{
for (v6 = t2039; v6 < 3; v6++) { tn_release(m2038);
if ((v2 > (0.02f))) {
float t2041 = v1.f0;
float t2042 = v1.f2;
S_vec3 t2043 = f_shader_new_vec3_float_float_float(t2041, (v5 + (0.02f)), (t2042 + (((float)v6) * (0.17f))));
float t2044 = v1.f0;
float t2045 = v1.f2;
S_vec3 t2046 = f_shader_new_vec3_float_float_float(t2044, (1.38f), (t2045 + (((float)v6) * (0.17f))));
S_18_Paint t2047 = f_paint(9280168, (0.0f), (1.0f), (0.8f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_rod(v0, t2043, t2046, (0.035f), t2047);
}
}
tn_release(m2038);
}
tn_side_exit(&sv1);
float t2048 = v1.f0;
float t2049 = v1.f2;
S_vec3 t2050 = f_shader_new_vec3_float_float_float(t2048, (1.62f), t2049);
int32_t t2051;
uint8_t t2052 = (v2 > (0.5f));
switch (t2052) {
case INT64_C(1):
{
t2051 = 16734792;
break;
}
default: {
t2051 = 6680515;
break;
}
}
S_18_Paint t2053 = f_lit(t2051, (0.9f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t2050, (0.09f), t2053);
}
static void f__plate(S_18_Solids * v0, int32_t v1, int32_t v2, int32_t v3, float v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t2054 = f__at_softlock(v1, v2, (0.02f));
S_vec3 t2055 = f__at_softlock(v1, v2, (0.07f));
S_18_Paint t2056 = f_paint(2765372, (0.0f), (1.0f), (0.5f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2054, t2055, (0.4f), t2056);
S_vec3 t2057 = f__at_softlock(v1, v2, (0.07f));
S_vec3 t2058 = f__at_softlock(v1, v2, (0.09f));
S_18_Paint t2059 = f_lit(v3, v4);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2057, t2058, (0.32f), t2059);
}
static void f_picture_softlock(S_18_Solids * v0, float v1, S_17_DemosVault v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
int32_t v6;
int32_t v7;
uint8_t v8;
float v9;
int32_t v10;
S_vec3 v11;
float v12;
float v13;
float v14;
S_18_Frame v15;
float v16;
float v17;
S_vec3 v18;
float v19;
S_vec3 v20;
S_vec3 v21;
S_18_Frame v22;
int32_t v23;
float v24;
float v25;
int32_t v26;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_side sv0; tn_side_enter(&sv0);
char *m2060 = tn_mark();
{
for (v6 = 0; v6 < 9; v6++) { tn_release(m2060);
tn_side sv1; tn_side_enter(&sv1);
char *m2062 = tn_mark();
{
for (v7 = 0; v7 < 20; v7++) { tn_release(m2062);
int64_t t2064 = (((int64_t)v6 * (int64_t)20) + (int64_t)v7);
if (__builtin_expect((uint64_t)t2064 >= (uint64_t)v3->len, 0)) tn_panic(1, 301989938, t2064, v3->len);
int32_t t2065 = ((int32_t *)v3->p)[t2064];
if ((t2065 == 0)) {
continue;
}
uint8_t t2066 = (v7 == 0);
if (!t2066) {
t2066 = (v6 == 0);
}
uint8_t t2067 = t2066;
if (!t2067) {
t2067 = (v7 == (20 - 1));
}
uint8_t t2068 = t2067;
if (!t2068) {
t2068 = (v6 == (9 - 1));
}
v8 = t2068;
int32_t t2069 = ((v7 * 7) + (v6 * 13));
v9 = ((0.95f) + (((0.06f) * ((float)(t2069 % 5))) * (0.5f)));
S_vec3 t2070 = f__at_softlock(v7, v6, (v9 / (2.0f)));
S_vec3 t2071 = f_shader_new_vec3_float_float_float((0.98f), v9, (0.98f));
int32_t t2072;
uint8_t t2073 = v8;
switch (t2073) {
case INT64_C(1):
{
t2072 = 10259576;
break;
}
default: {
t2072 = 12035468;
break;
}
}
S_18_Paint t2074 = f_paint(t2072, (0.0f), (1.0f), (0.15f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_block(v0, t2070, t2071, t2074, (0.0f), (0.06f));
}
tn_release(m2062);
}
tn_side_exit(&sv1);
}
tn_release(m2060);
}
tn_side_exit(&sv0);
float t2075 = v2.f5;
if ((t2075 > (0.02f))) {
int32_t t2076 = v4->len;
int32_t t2077 = (t2076 / 2);
tn_side sv2; tn_side_enter(&sv2);
char *m2078 = tn_mark();
{
for (v10 = 0; v10 < t2077; v10++) { tn_release(m2078);
int64_t t2080 = ((int64_t)v10 * (int64_t)2);
if (__builtin_expect((uint64_t)t2080 >= (uint64_t)v4->len, 0)) tn_panic(1, 301989948, t2080, v4->len);
int32_t t2081 = ((int32_t *)v4->p)[t2080];
int64_t t2082 = (((int64_t)v10 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t2082 >= (uint64_t)v4->len, 0)) tn_panic(1, 301989948, t2082, v4->len);
int32_t t2083 = ((int32_t *)v4->p)[t2082];
S_vec3 t2084 = f__at_softlock(t2081, t2083, (0.035f));
S_vec3 t2085 = f_shader_new_vec3_float_float_float((0.94f), (0.03f), (0.94f));
float t2086 = v2.f5;
S_18_Paint t2087 = f_glass(16734792, ((0.25f) + ((0.3f) * t2086)), (1.0f));
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_bar(v0, t2084, t2085, t2087);
}
tn_release(m2078);
}
tn_side_exit(&sv2);
}
tn_ks = ks; tn_ksd = 0;
f__plate(v0, 9, 3, 16734792, (0.5f));
int32_t t2088;
uint8_t t2089 = v2.f11;
uint8_t t2090 = t2089;
switch (t2090) {
case INT64_C(1):
{
t2088 = 6680515;
break;
}
default: {
t2088 = 16761421;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f__plate(v0, 14, 4, t2088, (0.5f));
S_vec3 t2091 = f__at_softlock(7, 3, (0.0f));
float t2092 = v2.f0;
tn_ks = ks; tn_ksd = 0;
f__bars(v0, t2091, t2092);
S_vec3 t2093 = f__at_softlock(15, 4, (0.0f));
float t2094 = v2.f1;
tn_ks = ks; tn_ksd = 0;
f__bars(v0, t2093, t2094);
float t2095 = v2.f3;
if ((t2095 > (0.03f))) {
int32_t t2096 = v2.f9;
int32_t t2097 = v2.f10;
S_vec3 t2098 = f__at_softlock(t2096, t2097, (0.0f));
v11 = t2098;
float t2099 = f_sin_solids((v1 * (2.0f)));
v12 = ((0.55f) + ((0.06f) * t2099));
v13 = (v1 * (1.2f));
float t2100 = v2.f3;
v14 = t2100;
float t2101 = v11.f0;
float t2102 = v11.f2;
S_vec3 t2103 = f_shader_new_vec3_float_float_float(t2101, v12, t2102);
S_18_Frame t2104 = f_sized(t2103, v13, v14);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t2105 = f_enter(v0, t2104);
v15 = t2105;
S_vec3 t2106 = f_shader_new_vec3_float_float_float((0.0f), (0.22f), (0.0f));
S_vec3 t2107 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
S_18_Paint t2108 = f_paint(16761421, (0.45f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t2106, t2107, (0.13f), (0.04f), t2108);
S_vec3 t2109 = f_shader_new_vec3_float_float_float((0.0f), (0.1f), (0.0f));
S_vec3 t2110 = f_shader_new_vec3_float_float_float((0.0f), (-0.26f), (0.0f));
S_18_Paint t2111 = f_paint(16761421, (0.45f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2109, t2110, (0.035f), t2111);
tn_arr * t2112 = tn_arr_new(2, 4, 301989965);
((float *)t2112->p)[0] = (-0.12f);
((float *)t2112->p)[1] = (-0.22f);
tn_arr * t2113 = f_each(t2112);
tn_arr * t2114 = t2113;
tn_side sv3; tn_side_enter(&sv3);
char *m2115 = tn_mark();
for (int64_t it2114 = 0; it2114 < t2114->len; it2114++) { tn_release(m2115);
v16 = ((float *)t2114->p)[it2114];
v17 = v16;
S_vec3 t2117 = f_shader_new_vec3_float_float_float((0.07f), v17, (0.0f));
S_vec3 t2118 = f_shader_new_vec3_float_float_float((0.13f), (0.05f), (0.05f));
S_18_Paint t2119 = f_paint(16761421, (0.45f), (1.0f), (0.9f));
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_block(v0, t2117, t2118, t2119, (0.0f), (0.01f));
}
tn_release(m2115);
tn_side_exit(&sv3);
v0->f1 = v15;
}
int32_t t2120 = v2.f9;
int32_t t2121 = v2.f10;
S_vec3 t2122 = f__at_softlock(t2120, t2121, (0.05f));
S_vec3 t2123 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_18_Paint t2124 = f_lit(16761421, (0.6f));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t2122, t2123, (0.34f), (0.02f), t2124);
uint8_t t2125 = v2.f12;
if (t2125) {
S_vec3 t2126 = f__at_softlock(12, 1, (0.0f));
v18 = t2126;
float t2127 = v18.f0;
float t2128 = v18.f2;
S_vec3 t2129 = f_shader_new_vec3_float_float_float(t2127, (0.14f), (t2128 - (0.2f)));
S_vec3 t2130 = f_shader_new_vec3_float_float_float((0.46f), (0.28f), (0.34f));
S_18_Paint t2131 = f_paint(2765372, (0.0f), (1.0f), (0.6f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t2129, t2130, t2131);
float t2132 = v2.f4;
v19 = ((-0.6f) + ((1.2f) * t2132));
float t2133 = v18.f0;
float t2134 = f_sin_solids(v19);
float t2135 = f_cos_solids(v19);
float t2136 = v18.f2;
S_vec3 t2137 = f_shader_new_vec3_float_float_float((t2133 + ((0.5f) * t2134)), ((0.28f) + ((0.5f) * t2135)), (t2136 - (0.2f)));
v20 = t2137;
float t2138 = v18.f0;
float t2139 = v18.f2;
S_vec3 t2140 = f_shader_new_vec3_float_float_float(t2138, (0.26f), (t2139 - (0.2f)));
S_18_Paint t2141 = f_paint(9280168, (0.0f), (1.0f), (0.8f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2140, v20, (0.04f), t2141);
S_18_Paint t2142 = f_lit(6680515, (0.7f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, v20, (0.09f), t2142);
}
S_vec3 t2143 = f__at_softlock(17, 4, (0.0f));
v21 = t2143;
float t2144 = v21.f0;
float t2145 = v21.f2;
S_vec3 t2146 = f_shader_new_vec3_float_float_float((t2144 + (0.1f)), (0.2f), t2145);
S_vec3 t2147 = f_shader_new_vec3_float_float_float((0.5f), (0.4f), (0.74f));
S_18_Paint t2148 = f_paint(8014374, (0.0f), (1.0f), (0.4f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t2146, t2147, t2148);
float t2149 = v21.f0;
float t2150 = v21.f2;
S_vec3 t2151 = f_shader_new_vec3_float_float_float((t2149 + (0.35f)), (0.4f), t2150);
float t2152 = v2.f2;
S_18_Frame t2153 = f_leaned(t2151, ((-1.3f) * t2152));
tn_ks = ks; tn_ksd = 0;
S_18_Frame t2154 = f_enter(v0, t2153);
v22 = t2154;
S_vec3 t2155 = f_shader_new_vec3_float_float_float((-0.25f), (0.08f), (0.0f));
S_vec3 t2156 = f_shader_new_vec3_float_float_float((0.52f), (0.16f), (0.76f));
S_18_Paint t2157 = f_paint(9394736, (0.0f), (1.0f), (0.4f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t2155, t2156, t2157);
S_vec3 t2158 = f_shader_new_vec3_float_float_float((-0.5f), (0.02f), (0.0f));
S_vec3 t2159 = f_shader_new_vec3_float_float_float((0.05f), (0.16f), (0.14f));
S_18_Paint t2160 = f_paint(16761421, (0.3f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t2158, t2159, t2160);
v0->f1 = v22;
float t2161 = v2.f2;
if ((t2161 > (0.05f))) {
tn_side sv4; tn_side_enter(&sv4);
char *m2162 = tn_mark();
{
for (v23 = 0; v23 < 9; v23++) { tn_release(m2162);
v24 = ((((float)v23) * (2.4f)) + (v1 * (0.7f)));
v25 = ((0.1f) + ((0.035f) * ((float)v23)));
float t2164 = v21.f0;
float t2165 = f_cos_solids(v24);
float t2166 = v2.f2;
float t2167 = v21.f2;
float t2168 = f_sin_solids(v24);
S_vec3 t2169 = f_shader_new_vec3_float_float_float(((t2164 + (0.1f)) + (v25 * t2165)), ((0.42f) + (t2166 * ((0.12f) + ((0.1f) * ((float)v23))))), (t2167 + (v25 * t2168)));
S_18_Paint t2170 = f_paint(16761421, (0.8f), (1.0f), (0.9f));
tn_ks = (ks ? ks : &sv4); tn_ksd = 0;
f_ball(v0, t2169, (0.055f), t2170);
}
tn_release(m2162);
}
tn_side_exit(&sv4);
}
int32_t t2171 = v5->len;
int32_t t2172 = (t2171 / 2);
tn_side sv5; tn_side_enter(&sv5);
char *m2173 = tn_mark();
{
for (v26 = 0; v26 < t2172; v26++) { tn_release(m2173);
int64_t t2175 = ((int64_t)v26 * (int64_t)2);
if (__builtin_expect((uint64_t)t2175 >= (uint64_t)v5->len, 0)) tn_panic(1, 301989995, t2175, v5->len);
float t2176 = ((float *)v5->p)[t2175];
int64_t t2177 = (((int64_t)v26 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t2177 >= (uint64_t)v5->len, 0)) tn_panic(1, 301989995, t2177, v5->len);
float t2178 = ((float *)v5->p)[t2177];
S_vec3 t2179 = f__spot(t2176, t2178, (0.05f));
int64_t t2180 = ((int64_t)v26 * (int64_t)2);
if (__builtin_expect((uint64_t)t2180 >= (uint64_t)v5->len, 0)) tn_panic(1, 301989995, t2180, v5->len);
float t2181 = ((float *)v5->p)[t2180];
int64_t t2182 = (((int64_t)v26 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t2182 >= (uint64_t)v5->len, 0)) tn_panic(1, 301989995, t2182, v5->len);
float t2183 = ((float *)v5->p)[t2182];
S_vec3 t2184 = f__spot(t2181, t2183, (0.075f));
S_18_Paint t2185 = f_lit(16777215, (0.5f));
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f_rod(v0, t2179, t2184, (0.07f), t2185);
}
tn_release(m2173);
}
tn_side_exit(&sv5);
float t2186 = v2.f6;
float t2187 = v2.f7;
S_vec3 t2188 = f__spot(t2186, t2187, (0.02f));
float t2189 = v2.f8;
int32_t t2190;
uint8_t t2191 = v2.f13;
uint8_t t2192 = t2191;
switch (t2192) {
case INT64_C(1):
{
t2190 = 6680515;
break;
}
default: {
t2190 = 5219327;
break;
}
}
S_18_Paint t2193 = f_paint(t2190, (0.0f), (1.0f), (0.5f));
float t2194;
uint8_t t2195 = v2.f14;
uint8_t t2196 = t2195;
switch (t2196) {
case INT64_C(1):
{
t2194 = (v1 * (9.0f));
break;
}
default: {
t2194 = (0.0f);
break;
}
}
tn_ks = ks; tn_ksd = 0;
f_robot(v0, t2188, t2189, t2193, t2194, (0.55f));
v0->f1 = v22;
}
static inline tn_arr * f_each(tn_arr * v0) {
return v0;
}
static S_18_Solids * f_none_yet(void) {
tn_arr * t2197 = tn_arr_new(0, sizeof(S_vec4), 318767139);
S_vec3 t2198 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_18_Frame t2199 = f_at(t2198);
S_18_Solids * t2200 = tn_alloc(sizeof(S_18_Solids));
t2200->f0 = t2197;
t2200->f1 = t2199;
return t2200;
}
static inline S_18_Paint f_plain(int32_t v0) {
return ((S_18_Paint){ .f0 = v0, .f1 = (0.0f), .f2 = (1.0f), .f3 = (0.25f) });
}
static inline S_18_Paint f_lit(int32_t v0, float v1) {
return ((S_18_Paint){ .f0 = v0, .f1 = v1, .f2 = (1.0f), .f3 = (0.25f) });
}
static inline S_18_Paint f_glass(int32_t v0, float v1, float v2) {
return ((S_18_Paint){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = (0.25f) });
}
static inline S_18_Paint f_paint(int32_t v0, float v1, float v2, float v3) {
return ((S_18_Paint){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3 });
}
static inline S_18_Frame f_at(S_vec3 v0) {
S_vec3 t2201 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
S_vec3 t2202 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_vec3 t2203 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
return ((S_18_Frame){ .f0 = t2201, .f1 = t2202, .f2 = t2203, .f3 = v0 });
}
static inline S_18_Frame f_turned(S_vec3 v0, float v1) {
S_18_Frame t2204 = f_sized(v0, v1, (1.0f));
return t2204;
}
static inline S_18_Frame f_sized(S_vec3 v0, float v1, float v2) {
float v3;
float v4;
v3 = ((f_cos2f(v1)) * v2);
v4 = ((f_sin2f(v1)) * v2);
S_vec3 t2205 = f_shader_new_vec3_float_float_float(v3, (0.0f), (- v4));
S_vec3 t2206 = f_shader_new_vec3_float_float_float((0.0f), v2, (0.0f));
S_vec3 t2207 = f_shader_new_vec3_float_float_float(v4, (0.0f), v3);
return ((S_18_Frame){ .f0 = t2205, .f1 = t2206, .f2 = t2207, .f3 = v0 });
}
static inline S_18_Frame f_leaned(S_vec3 v0, float v1) {
float v2;
float v3;
v2 = (f_cos2f(v1));
v3 = (f_sin2f(v1));
S_vec3 t2208 = f_shader_new_vec3_float_float_float(v2, v3, (0.0f));
S_vec3 t2209 = f_shader_new_vec3_float_float_float((- v3), v2, (0.0f));
S_vec3 t2210 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
return ((S_18_Frame){ .f0 = t2208, .f1 = t2209, .f2 = t2210, .f3 = v0 });
}
static inline S_vec3 f__along(S_18_Frame v0, S_vec3 v1) {
S_vec3 t2211 = v0.f0;
float t2212 = v1.f0;
S_vec3 t2213 = f_shader_mul_vec3_float(t2211, t2212);
S_vec3 t2214 = v0.f1;
float t2215 = v1.f1;
S_vec3 t2216 = f_shader_mul_vec3_float(t2214, t2215);
S_vec3 t2217 = f_shader_add_vec3_vec3(t2213, t2216);
S_vec3 t2218 = v0.f2;
float t2219 = v1.f2;
S_vec3 t2220 = f_shader_mul_vec3_float(t2218, t2219);
S_vec3 t2221 = f_shader_add_vec3_vec3(t2217, t2220);
return t2221;
}
static inline S_18_Frame f_enter(S_18_Solids * v0, S_18_Frame v1) {
S_18_Frame v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_18_Frame t2222 = v0->f1;
v2 = t2222;
S_18_Frame t2223 = f__in_solids(v2, v1);
v0->f1 = t2223;
return v2;
}
static inline S_18_Frame f__in_solids(S_18_Frame v0, S_18_Frame v1) {
S_vec3 t2224 = v1.f0;
S_vec3 t2225 = f__along(v0, t2224);
S_vec3 t2226 = v1.f1;
S_vec3 t2227 = f__along(v0, t2226);
S_vec3 t2228 = v1.f2;
S_vec3 t2229 = f__along(v0, t2228);
S_vec3 t2230 = v1.f3;
S_vec3 t2231 = f__along(v0, t2230);
S_vec3 t2232 = v0.f3;
S_vec3 t2233 = f_shader_add_vec3_vec3(t2231, t2232);
return ((S_18_Frame){ .f0 = t2225, .f1 = t2227, .f2 = t2229, .f3 = t2233 });
}
static void f__add(S_18_Solids * v0, int32_t v1, S_18_Frame v2, S_18_Paint v3, S_vec3 v4, float v5) {
S_18_Frame v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_18_Frame t2234 = v0->f1;
S_18_Frame t2235 = f__in_solids(t2234, v2);
v6 = t2235;
tn_arr * t2236 = v0->f0;
S_vec3 t2237 = v6.f0;
S_vec4 t2238 = f_shader_new_vec4_vec3_float(t2237, (0.0f));
if (__builtin_expect(t2236->len == t2236->cap, 0)) tn_grow_in(t2236, sizeof(S_vec4), ks);
((S_vec4 *)t2236->p)[t2236->len++] = t2238;
tn_arr * t2239 = v0->f0;
S_vec3 t2240 = v6.f1;
S_vec4 t2241 = f_shader_new_vec4_vec3_float(t2240, (0.0f));
if (__builtin_expect(t2239->len == t2239->cap, 0)) tn_grow_in(t2239, sizeof(S_vec4), ks);
((S_vec4 *)t2239->p)[t2239->len++] = t2241;
tn_arr * t2242 = v0->f0;
S_vec3 t2243 = v6.f2;
S_vec4 t2244 = f_shader_new_vec4_vec3_float(t2243, (0.0f));
if (__builtin_expect(t2242->len == t2242->cap, 0)) tn_grow_in(t2242, sizeof(S_vec4), ks);
((S_vec4 *)t2242->p)[t2242->len++] = t2244;
tn_arr * t2245 = v0->f0;
S_vec3 t2246 = v6.f3;
S_vec4 t2247 = f_shader_new_vec4_vec3_float(t2246, (1.0f));
if (__builtin_expect(t2245->len == t2245->cap, 0)) tn_grow_in(t2245, sizeof(S_vec4), ks);
((S_vec4 *)t2245->p)[t2245->len++] = t2247;
tn_arr * t2248 = v0->f0;
S_vec4 t2249 = f_shader_new_vec4_vec3_float(v4, v5);
if (__builtin_expect(t2248->len == t2248->cap, 0)) tn_grow_in(t2248, sizeof(S_vec4), ks);
((S_vec4 *)t2248->p)[t2248->len++] = t2249;
tn_arr * t2250 = v0->f0;
int32_t t2251 = v3.f0;
float t2252 = v3.f1;
float t2253 = v3.f2;
float t2254 = v3.f3;
S_vec4 t2255 = f_shader_new_vec4_float_float_float_float(((float)t2251), t2252, t2253, t2254);
if (__builtin_expect(t2250->len == t2250->cap, 0)) tn_grow_in(t2250, sizeof(S_vec4), ks);
((S_vec4 *)t2250->p)[t2250->len++] = t2255;
tn_arr * t2256 = v0->f0;
S_vec4 t2257 = f_shader_new_vec4_float_float_float_float(((float)v1), (0.0f), (0.0f), (0.0f));
if (__builtin_expect(t2256->len == t2256->cap, 0)) tn_grow_in(t2256, sizeof(S_vec4), ks);
((S_vec4 *)t2256->p)[t2256->len++] = t2257;
}
static inline S_vec3 f__one(void) {
S_vec3 t2258 = f_shader_new_vec3_float_float_float((1.0f), (1.0f), (1.0f));
return t2258;
}
static inline float f_sin_solids(float v0) {
return (f_sinf(v0));
}
static inline float f_cos_solids(float v0) {
return (f_cosf(v0));
}
static inline double f_rest_long(double v0, double v1) {
return (v0 - ((f_trunc((v0 / v1))) * v1));
}
static inline float f_rest(float v0, float v1) {
double t2259 = f_rest_long(((double)v0), ((double)v1));
return ((float)t2259);
}
static inline S_vec3 f_cross(S_vec3 v0, S_vec3 v1) {
float t2260 = v0.f1;
float t2261 = v1.f2;
float t2262 = v0.f2;
float t2263 = v1.f1;
float t2264 = v0.f2;
float t2265 = v1.f0;
float t2266 = v0.f0;
float t2267 = v1.f2;
float t2268 = v0.f0;
float t2269 = v1.f1;
float t2270 = v0.f1;
float t2271 = v1.f0;
S_vec3 t2272 = f_shader_new_vec3_float_float_float(((t2260 * t2261) - (t2262 * t2263)), ((t2264 * t2265) - (t2266 * t2267)), ((t2268 * t2269) - (t2270 * t2271)));
return t2272;
}
static inline S_vec3 f_unit(S_vec3 v0) {
float v1;
float t2273 = f_shader_fn_dot_vec3_vec3(v0, v0);
float t2274 = sqrtf(t2273);
v1 = t2274;
if ((v1 <= (0.0f))) {
S_vec3 t2275 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
return t2275;
}
S_vec3 t2276 = f_shader_mul_vec3_float(v0, ((1.0f) / v1));
return t2276;
}
static inline S_18_Frame f__turn(S_vec3 v0, S_vec3 v1) {
S_vec3 v2;
S_vec3 v3;
S_vec3 v4;
S_vec3 t2277 = f_unit(v0);
v2 = t2277;
S_vec3 t2278;
float t2279 = v2.f1;
float t2280 = fabsf(t2279);
uint8_t t2281 = (t2280 > (0.99f));
switch (t2281) {
case INT64_C(1):
{
S_vec3 t2282 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
t2278 = t2282;
break;
}
default: {
S_vec3 t2283 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
t2278 = t2283;
break;
}
}
v3 = t2278;
S_vec3 t2284 = f_cross(v3, v2);
S_vec3 t2285 = f_unit(t2284);
v4 = t2285;
S_vec3 t2286 = f_cross(v4, v2);
return ((S_18_Frame){ .f0 = v4, .f1 = v2, .f2 = t2286, .f3 = v1 });
}
static void f_box(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, S_18_Paint v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_block(v0, v1, v2, v3, (0.0f), (0.05f));
}
static void f_block(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, S_18_Paint v3, float v4, float v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t2287 = v2.f0;
uint8_t t2288 = (t2287 <= (0.0f));
if (!t2288) {
float t2289 = v2.f1;
t2288 = (t2289 <= (0.0f));
}
uint8_t t2290 = t2288;
if (!t2290) {
float t2291 = v2.f2;
t2290 = (t2291 <= (0.0f));
}
if (t2290) {
return;
}
S_18_Frame t2292 = f_turned(v1, v4);
float t2293 = v2.f0;
float t2294 = tn_min_f32(v5, (t2293 * (0.45f)));
float t2295 = v2.f1;
float t2296 = v2.f2;
float t2297 = tn_min_f32((t2295 * (0.45f)), (t2296 * (0.45f)));
float t2298 = tn_min_f32(t2294, t2297);
tn_ks = ks; tn_ksd = 0;
f__add(v0, 1, t2292, v3, v2, t2298);
}
static void f_bar(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, S_18_Paint v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t2299 = v2.f0;
uint8_t t2300 = (t2299 <= (0.0f));
if (!t2300) {
float t2301 = v2.f1;
t2300 = (t2301 <= (0.0f));
}
uint8_t t2302 = t2300;
if (!t2302) {
float t2303 = v2.f2;
t2302 = (t2303 <= (0.0f));
}
if (t2302) {
return;
}
float t2304 = v2.f0;
S_vec3 t2305 = f_shader_new_vec3_float_float_float(t2304, (0.0f), (0.0f));
float t2306 = v2.f1;
S_vec3 t2307 = f_shader_new_vec3_float_float_float((0.0f), t2306, (0.0f));
float t2308 = v2.f2;
S_vec3 t2309 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), t2308);
S_vec3 t2310 = f__one();
tn_ks = ks; tn_ksd = 0;
f__add(v0, 0, ((S_18_Frame){ .f0 = t2305, .f1 = t2307, .f2 = t2309, .f3 = v1 }), v3, t2310, (0.0f));
}
static void f__from_to(S_18_Solids * v0, int32_t v1, S_vec3 v2, S_vec3 v3, float v4, S_18_Paint v5) {
S_vec3 v6;
float v7;
S_18_Frame v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t2311 = f_shader_sub_vec3_vec3(v3, v2);
v6 = t2311;
float t2312 = f_shader_fn_dot_vec3_vec3(v6, v6);
float t2313 = sqrtf(t2312);
v7 = t2313;
if ((v7 <= (0.0001f))) {
return;
}
S_18_Frame t2314 = f__turn(v6, v2);
v8 = t2314;
S_vec3 t2315 = v8.f0;
S_vec3 t2316 = f_shader_mul_vec3_float(t2315, v4);
S_vec3 t2317 = v8.f1;
S_vec3 t2318 = f_shader_mul_vec3_float(t2317, v7);
S_vec3 t2319 = v8.f2;
S_vec3 t2320 = f_shader_mul_vec3_float(t2319, v4);
S_vec3 t2321 = f__one();
tn_ks = ks; tn_ksd = 0;
f__add(v0, v1, ((S_18_Frame){ .f0 = t2316, .f1 = t2318, .f2 = t2320, .f3 = v2 }), v5, t2321, (0.0f));
}
static void f_rod(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, float v3, S_18_Paint v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__from_to(v0, 2, v1, v2, v3, v4);
}
static void f_cone(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, float v3, S_18_Paint v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__from_to(v0, 3, v1, v2, v3, v4);
}
static void f_crystal(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, float v3, S_18_Paint v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__from_to(v0, 6, v1, v2, v3, v4);
}
static void f_ball(S_18_Solids * v0, S_vec3 v1, float v2, S_18_Paint v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t2322 = f_shader_new_vec3_float_float_float(v2, v2, v2);
tn_ks = ks; tn_ksd = 0;
f_ellipsoid(v0, v1, t2322, v3);
}
static void f_ellipsoid(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, S_18_Paint v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t2323 = v2.f0;
S_vec3 t2324 = f_shader_new_vec3_float_float_float(t2323, (0.0f), (0.0f));
float t2325 = v2.f1;
S_vec3 t2326 = f_shader_new_vec3_float_float_float((0.0f), t2325, (0.0f));
float t2327 = v2.f2;
S_vec3 t2328 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), t2327);
S_vec3 t2329 = f__one();
tn_ks = ks; tn_ksd = 0;
f__add(v0, 4, ((S_18_Frame){ .f0 = t2324, .f1 = t2326, .f2 = t2328, .f3 = v1 }), v3, t2329, (0.0f));
}
static void f_ring_solids(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, float v3, float v4, S_18_Paint v5) {
S_18_Frame v6;
float v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_18_Frame t2330 = f__turn(v2, v1);
v6 = t2330;
float t2331 = floorf((((v4 / v3) * (100.0f)) + (0.5f)));
v7 = t2331;
S_vec3 t2332 = v6.f0;
S_vec3 t2333 = f_shader_mul_vec3_float(t2332, v3);
S_vec3 t2334 = v6.f1;
S_vec3 t2335 = f_shader_mul_vec3_float(t2334, v3);
S_vec3 t2336 = v6.f2;
S_vec3 t2337 = f_shader_mul_vec3_float(t2336, v3);
S_vec3 t2338 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
tn_ks = ks; tn_ksd = 0;
f__add(v0, 5, ((S_18_Frame){ .f0 = t2333, .f1 = t2335, .f2 = t2337, .f3 = v1 }), v5, t2338, (v7 * (0.01f)));
}
static void f_wedge(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, float v4, S_18_Paint v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t2339 = f_shader_sub_vec3_vec3(v2, v1);
S_vec3 t2340 = f_shader_new_vec3_float_float_float((0.0f), v4, (0.0f));
S_vec3 t2341 = f_shader_sub_vec3_vec3(v3, v1);
S_vec3 t2342 = f__one();
tn_ks = ks; tn_ksd = 0;
f__add(v0, 7, ((S_18_Frame){ .f0 = t2339, .f1 = t2340, .f2 = t2341, .f3 = v1 }), v5, t2342, (0.0f));
}
static void f_arrow(S_18_Solids * v0, S_vec3 v1, S_vec3 v2, float v3, S_18_Paint v4) {
S_vec3 v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t2343 = f_shader_sub_vec3_vec3(v2, v1);
S_vec3 t2344 = f_unit(t2343);
S_vec3 t2345 = f_shader_mul_vec3_float(t2344, (v3 * (5.0f)));
S_vec3 t2346 = f_shader_sub_vec3_vec3(v2, t2345);
v5 = t2346;
tn_ks = ks; tn_ksd = 0;
f_rod(v0, v1, v5, v3, v4);
tn_ks = ks; tn_ksd = 0;
f_cone(v0, v5, v2, (v3 * (2.6f)), v4);
}
static void f_robot(S_18_Solids * v0, S_vec3 v1, float v2, S_18_Paint v3, float v4, float v5) {
S_18_Frame v6;
S_18_Paint v7;
S_18_Paint v8;
float v9;
float v10;
float v11;
int32_t v12;
float v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_18_Frame t2347 = f_sized(v1, v2, v5);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t2348 = f_enter(v0, t2347);
v6 = t2348;
float t2349 = v3.f2;
S_18_Paint t2350 = f_paint(1450028, (0.0f), t2349, (0.5f));
v7 = t2350;
float t2351 = v3.f2;
S_18_Paint t2352 = f_glass(15398655, (0.9f), t2351);
v8 = t2352;
v9 = (f_sinf(v4));
v10 = (v9 * (0.22f));
float t2353 = fabsf(v9);
v11 = (t2353 * (0.04f));
tn_side sv0; tn_side_enter(&sv0);
char *m2354 = tn_mark();
{
for (v12 = 0; v12 < 2; v12++) { tn_release(m2354);
float t2356;
uint8_t t2357 = (v12 == 0);
switch (t2357) {
case INT64_C(1):
{
t2356 = (-1.0f);
break;
}
default: {
t2356 = (1.0f);
break;
}
}
v13 = t2356;
S_vec3 t2358 = f_shader_new_vec3_float_float_float((v13 * (0.17f)), ((0.62f) + v11), (0.0f));
S_vec3 t2359 = f_shader_new_vec3_float_float_float((v13 * (0.17f)), (0.1f), (v13 * v10));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t2358, t2359, (0.085f), v3);
S_vec3 t2360 = f_shader_new_vec3_float_float_float((v13 * (0.17f)), (0.06f), ((v13 * v10) + (0.05f)));
S_vec3 t2361 = f_shader_new_vec3_float_float_float((0.21f), (0.12f), (0.34f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t2360, t2361, v7);
S_vec3 t2362 = f_shader_new_vec3_float_float_float((v13 * (0.4f)), ((1.12f) + v11), (0.0f));
S_vec3 t2363 = f_shader_new_vec3_float_float_float((v13 * (0.48f)), ((0.7f) + v11), ((- v13) * v10));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t2362, t2363, (0.075f), v3);
S_vec3 t2364 = f_shader_new_vec3_float_float_float((v13 * (0.48f)), ((0.68f) + v11), ((- v13) * v10));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ball(v0, t2364, (0.1f), v7);
}
tn_release(m2354);
}
tn_side_exit(&sv0);
S_vec3 t2365 = f_shader_new_vec3_float_float_float((0.0f), ((0.92f) + v11), (0.0f));
S_vec3 t2366 = f_shader_new_vec3_float_float_float((0.68f), (0.66f), (0.46f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t2365, t2366, v3, (0.0f), (0.14f));
S_vec3 t2367 = f_shader_new_vec3_float_float_float((0.0f), ((0.96f) + v11), (0.23f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t2367, (0.08f), v8);
S_vec3 t2368 = f_shader_new_vec3_float_float_float((0.0f), ((1.2f) + v11), (0.0f));
S_vec3 t2369 = f_shader_new_vec3_float_float_float((0.0f), ((1.34f) + v11), (0.0f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2368, t2369, (0.09f), v7);
S_vec3 t2370 = f_shader_new_vec3_float_float_float((0.0f), ((1.58f) + v11), (0.0f));
S_vec3 t2371 = f_shader_new_vec3_float_float_float((0.74f), (0.54f), (0.56f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t2370, t2371, v3, (0.0f), (0.17f));
S_vec3 t2372 = f_shader_new_vec3_float_float_float((0.0f), ((1.58f) + v11), (0.245f));
S_vec3 t2373 = f_shader_new_vec3_float_float_float((0.58f), (0.3f), (0.12f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t2372, t2373, v7, (0.0f), (0.06f));
S_vec3 t2374 = f_shader_new_vec3_float_float_float((-0.14f), ((1.59f) + v11), (0.3f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t2374, (0.055f), v8);
S_vec3 t2375 = f_shader_new_vec3_float_float_float((0.14f), ((1.59f) + v11), (0.3f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t2375, (0.055f), v8);
v0->f1 = v6;
}
static inline float f_beat(double v0, float v1) {
double t2376 = f_rest_long((v0 * ((double)v1)), (1.0));
return ((float)t2376);
}
static void f_plate_stands(S_18_Solids * v0, float v1) {
S_18_Paint v2;
int32_t v3;
float v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_18_Paint t2377 = f_paint(9875145, (0.0f), (1.0f), (0.7f));
v2 = t2377;
tn_side sv0; tn_side_enter(&sv0);
char *m2378 = tn_mark();
{
for (v3 = 0; v3 < 2; v3++) { tn_release(m2378);
float t2380;
uint8_t t2381 = (v3 == 0);
switch (t2381) {
case INT64_C(1):
{
t2380 = (-2.5f);
break;
}
default: {
t2380 = (2.5f);
break;
}
}
v4 = t2380;
S_vec3 t2382 = f_shader_new_vec3_float_float_float(v4, (0.12f), (-0.75f));
S_vec3 t2383 = f_shader_new_vec3_float_float_float((0.9f), (0.24f), (1.7f));
S_18_Paint t2384 = f_plain(5005176);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_block(v0, t2382, t2383, t2384, (0.0f), (0.06f));
S_vec3 t2385 = f_shader_new_vec3_float_float_float(v4, (0.2f), (-0.75f));
S_vec3 t2386 = f_shader_new_vec3_float_float_float(v4, v1, (-0.75f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t2385, t2386, (0.12f), v2);
S_vec3 t2387 = f_shader_new_vec3_float_float_float(v4, v1, (-0.75f));
S_vec3 t2388 = f_shader_new_vec3_float_float_float(v4, v1, (-0.1f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t2387, t2388, (0.09f), v2);
S_vec3 t2389 = f_shader_new_vec3_float_float_float(v4, (0.5f), (-1.45f));
S_vec3 t2390 = f_shader_new_vec3_float_float_float(v4, (v1 - (0.5f)), (-0.75f));
S_18_Paint t2391 = f_plain(5005176);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t2389, t2390, (0.06f), t2391);
}
tn_release(m2378);
}
tn_side_exit(&sv0);
}
static void f_plinths_stands(S_18_Solids * v0, float v1, float v2) {
tn_arr * v3;
int32_t v4;
float v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t2392 = tn_arr_new(3, 4, 335544339);
((int32_t *)t2392->p)[0] = 15262422;
((int32_t *)t2392->p)[1] = 7268288;
((int32_t *)t2392->p)[2] = 16757596;
v3 = t2392;
int32_t t2393 = v3->len;
int32_t t2394 = t2393;
tn_side sv0; tn_side_enter(&sv0);
char *m2395 = tn_mark();
{
for (v4 = 0; v4 < t2394; v4++) { tn_release(m2395);
v5 = (((float)(v4 - 1)) * v1);
S_vec3 t2397 = f_shader_new_vec3_float_float_float(v5, (v2 / (2.0f)), (0.0f));
S_vec3 t2398 = f_shader_new_vec3_float_float_float((0.98f), v2, (0.98f));
S_18_Paint t2399 = f_paint(7038559, (0.0f), (1.0f), (0.3f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t2397, t2398, t2399);
S_vec3 t2400 = f_shader_new_vec3_float_float_float(v5, (v2 - (0.06f)), (0.0f));
S_vec3 t2401 = f_shader_new_vec3_float_float_float((1.0f), (0.05f), (1.0f));
int64_t t2402 = (int64_t)v4;
if (__builtin_expect((uint64_t)t2402 >= (uint64_t)v3->len, 0)) tn_panic(1, 335544343, t2402, v3->len);
int32_t t2403 = ((int32_t *)v3->p)[t2402];
S_18_Paint t2404 = f_lit(t2403, (0.25f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_block(v0, t2400, t2401, t2404, (0.0f), (0.02f));
}
tn_release(m2395);
}
tn_side_exit(&sv0);
}
static inline int32_t f__colour_town(int32_t v0) {
int32_t t2405;
uint8_t t2406 = (v0 == 0);
switch (t2406) {
case INT64_C(1):
{
t2405 = 4034528;
break;
}
default: {
int32_t t2407;
uint8_t t2408 = (v0 == 1);
switch (t2408) {
case INT64_C(1):
{
t2407 = 15238702;
break;
}
default: {
int32_t t2409;
uint8_t t2410 = (v0 == 2);
switch (t2410) {
case INT64_C(1):
{
t2409 = 3519339;
break;
}
default: {
t2409 = 12868304;
break;
}
}
t2407 = t2409;
break;
}
}
t2405 = t2407;
break;
}
}
return t2405;
}
static inline S_18_Paint f__paint_town(tn_arr * v0, int32_t v1, float v2) {
S_18_Paint t2411;
int64_t t2412 = (int64_t)v1;
if (__builtin_expect((uint64_t)t2412 >= (uint64_t)v0->len, 0)) tn_panic(1, 352321549, t2412, v0->len);
int32_t t2413 = ((int32_t *)v0->p)[t2412];
uint8_t t2414 = (t2413 != 0);
switch (t2414) {
case INT64_C(1):
{
int32_t t2415 = f__colour_town(v1);
S_18_Paint t2416 = f_paint(t2415, v2, (1.0f), (0.35f));
t2411 = t2416;
break;
}
default: {
S_18_Paint t2417 = f_paint(7041142, (0.0f), (1.0f), (0.35f));
t2411 = t2417;
break;
}
}
return t2411;
}
static inline int32_t f__mix_town(int32_t v0, int32_t v1) {
int32_t t2418 = tn_f2i32(((((float)((v0 >> (v1 & 31)) & 255)) * (0.42f)) + (87.0f)));
return ((int32_t)((uint32_t)t2418 << (v1 & 31)));
}
static inline int32_t f__owner(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t t2419; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t2419), 0)) tn_panic(217, 352321554, 0, 0);
int32_t t2420; if (__builtin_expect(__builtin_mul_overflow(t2419, 3, &t2420), 0)) tn_panic(217, 352321554, 0, 0);
int32_t t2421; if (__builtin_expect(__builtin_mul_overflow(t2420, 2, &t2421), 0)) tn_panic(217, 352321554, 0, 0);
int32_t t2422; if (__builtin_expect(__builtin_add_overflow(t2421, v2, &t2422), 0)) tn_panic(217, 352321554, 0, 0);
int32_t t2423; if (__builtin_expect(__builtin_add_overflow(t2422, 3, &t2423), 0)) tn_panic(217, 352321554, 0, 0);
int64_t t2424 = (int64_t)t2423;
if (__builtin_expect((uint64_t)t2424 >= (uint64_t)v0->len, 0)) tn_panic(1, 352321554, t2424, v0->len);
int32_t t2425 = ((int32_t *)v0->p)[t2424];
return t2425;
}
static void f_picture_town(S_18_Solids * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__square(v0, v1, v2);
tn_ks = ks; tn_ksd = 0;
f__servers(v0, v2, v3);
tn_ks = ks; tn_ksd = 0;
f__people(v0, v2, v4);
}
static void f__square(S_18_Solids * v0, tn_arr * v1, tn_arr * v2) {
float v3;
int32_t v4;
int32_t v5;
int32_t v6;
float v7;
float v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
float v13;
float v14;
float v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v3 = (((float)3) * (8.0f));
S_vec3 t2426 = f_shader_new_vec3_float_float_float((0.0f), (-0.12f), (0.0f));
S_vec3 t2427 = f_shader_new_vec3_float_float_float(((v3 * (2.0f)) + (1.2f)), (0.2f), ((v3 * (2.0f)) + (1.2f)));
S_18_Paint t2428 = f_paint(5591886, (0.0f), (1.0f), (0.15f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t2426, t2427, t2428);
tn_side sv0; tn_side_enter(&sv0);
char *m2429 = tn_mark();
int32_t t2430 = (- 3);
{
for (v4 = t2430; v4 < 3; v4++) { tn_release(m2429);
tn_side sv1; tn_side_enter(&sv1);
char *m2432 = tn_mark();
int32_t t2433 = (- 3);
{
for (v5 = t2433; v5 < 3; v5++) { tn_release(m2432);
int32_t t2435 = f__owner(v1, v4, v5);
v6 = t2435;
v7 = ((((float)v4) + (0.5f)) * (8.0f));
v8 = ((((float)v5) + (0.5f)) * (8.0f));
int32_t t2436;
int64_t t2437 = (int64_t)v6;
if (__builtin_expect((uint64_t)t2437 >= (uint64_t)v2->len, 0)) tn_panic(1, 352321571, t2437, v2->len);
int32_t t2438 = ((int32_t *)v2->p)[t2437];
uint8_t t2439 = (t2438 != 0);
switch (t2439) {
case INT64_C(1):
{
int32_t t2440 = f__colour_town(v6);
t2436 = t2440;
break;
}
default: {
t2436 = 7041142;
break;
}
}
v9 = t2436;
S_vec3 t2441 = f_shader_new_vec3_float_float_float(v7, (0.0f), v8);
S_vec3 t2442 = f_shader_new_vec3_float_float_float(((8.0f) - (0.12f)), (0.1f), ((8.0f) - (0.12f)));
int32_t t2443 = f__mix_town(v9, 16);
int32_t t2444 = f__mix_town(v9, 8);
int32_t t2445 = f__mix_town(v9, 0);
S_18_Paint t2446 = f_paint(((t2443 | t2444) | t2445), (0.0f), (1.0f), (0.2f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t2441, t2442, t2446);
tn_side sv2; tn_side_enter(&sv2);
char *m2447 = tn_mark();
{
for (v10 = 0; v10 < 2; v10++) { tn_release(m2447);
v11 = (1 - v10);
v12 = v10;
uint8_t t2449 = ((v4 + v11) >= 3);
if (!t2449) {
t2449 = ((v5 + v12) >= 3);
}
uint8_t t2450 = t2449;
if (!t2450) {
int32_t t2451 = f__owner(v1, (v4 + v11), (v5 + v12));
t2450 = (t2451 == v6);
}
if (t2450) {
continue;
}
v13 = ((8.0f) / (2.0f));
float t2452;
uint8_t t2453 = (v11 != 0);
switch (t2453) {
case INT64_C(1):
{
t2452 = (0.22f);
break;
}
default: {
t2452 = (8.0f);
break;
}
}
v14 = t2452;
float t2454;
uint8_t t2455 = (v12 != 0);
switch (t2455) {
case INT64_C(1):
{
t2454 = (0.22f);
break;
}
default: {
t2454 = (8.0f);
break;
}
}
v15 = t2454;
S_vec3 t2456 = f_shader_new_vec3_float_float_float((v7 + (((float)v11) * v13)), (0.06f), (v8 + (((float)v12) * v13)));
S_vec3 t2457 = f_shader_new_vec3_float_float_float(v14, (0.08f), v15);
S_18_Paint t2458 = f_lit(16773576, (0.8f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t2456, t2457, t2458);
}
tn_release(m2447);
}
tn_side_exit(&sv2);
}
tn_release(m2432);
}
tn_side_exit(&sv1);
}
tn_release(m2429);
}
tn_side_exit(&sv0);
}
static void f__servers(S_18_Solids * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
float v4;
float v5;
float v6;
int32_t v7;
uint8_t v8;
float v9;
float v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_side sv0; tn_side_enter(&sv0);
char *m2459 = tn_mark();
{
for (v3 = 0; v3 < 4; v3++) { tn_release(m2459);
v4 = ((((float)3) * (8.0f)) + (2.2f));
float t2461;
uint8_t t2462 = ((v3 % 2) != 0);
switch (t2462) {
case INT64_C(1):
{
t2461 = v4;
break;
}
default: {
t2461 = (- v4);
break;
}
}
v5 = t2461;
float t2463;
uint8_t t2464 = ((v3 / 2) != 0);
switch (t2464) {
case INT64_C(1):
{
t2463 = v4;
break;
}
default: {
t2463 = (- v4);
break;
}
}
v6 = t2463;
S_vec3 t2465 = f_shader_new_vec3_float_float_float(v5, (2.6f), v6);
S_vec3 t2466 = f_shader_new_vec3_float_float_float((2.4f), (5.2f), (2.4f));
S_18_Paint t2467 = f_paint(2830392, (0.0f), (1.0f), (0.5f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_block(v0, t2465, t2466, t2467, (0.0f), (0.15f));
tn_side sv1; tn_side_enter(&sv1);
char *m2468 = tn_mark();
{
for (v7 = 0; v7 < 6; v7++) { tn_release(m2468);
int64_t t2470 = (int64_t)v3;
if (__builtin_expect((uint64_t)t2470 >= (uint64_t)v1->len, 0)) tn_panic(1, 352321597, t2470, v1->len);
int32_t t2471 = ((int32_t *)v1->p)[t2470];
uint8_t t2472 = (t2471 != 0);
if (t2472) {
int32_t t2473 = (((v2 / 3) + (v7 * 5)) + v3);
t2472 = ((t2473 % 7) != 0);
}
v8 = t2472;
S_0globals * t2474 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t2475 = t2474->f0;
tn_arr * t2476 = t2475;
tn_side sv2; tn_side_enter(&sv2);
char *m2477 = tn_mark();
for (int64_t it2476 = 0; it2476 < t2476->len; it2476++) { tn_release(m2477);
v9 = ((float *)t2476->p)[it2476];
v10 = v9;
S_vec3 t2479 = f_shader_new_vec3_float_float_float(v5, ((0.8f) + (((float)v7) * (0.75f))), (v6 + (v10 * (1.21f))));
S_vec3 t2480 = f_shader_new_vec3_float_float_float((1.8f), (0.34f), (0.06f));
int32_t t2481;
uint8_t t2482 = v8;
switch (t2482) {
case INT64_C(1):
{
int32_t t2483 = f__colour_town(v3);
t2481 = t2483;
break;
}
default: {
t2481 = 3817286;
break;
}
}
float t2484;
uint8_t t2485 = v8;
switch (t2485) {
case INT64_C(1):
{
t2484 = (0.9f);
break;
}
default: {
t2484 = (0.0f);
break;
}
}
S_18_Paint t2486 = f_paint(t2481, t2484, (1.0f), (0.4f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t2479, t2480, t2486);
S_vec3 t2487 = f_shader_new_vec3_float_float_float((v5 + (v10 * (1.21f))), ((0.8f) + (((float)v7) * (0.75f))), v6);
S_vec3 t2488 = f_shader_new_vec3_float_float_float((0.06f), (0.34f), (1.8f));
int32_t t2489;
uint8_t t2490 = v8;
switch (t2490) {
case INT64_C(1):
{
int32_t t2491 = f__colour_town(v3);
t2489 = t2491;
break;
}
default: {
t2489 = 3817286;
break;
}
}
float t2492;
uint8_t t2493 = v8;
switch (t2493) {
case INT64_C(1):
{
t2492 = (0.9f);
break;
}
default: {
t2492 = (0.0f);
break;
}
}
S_18_Paint t2494 = f_paint(t2489, t2492, (1.0f), (0.4f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_box(v0, t2487, t2488, t2494);
}
tn_release(m2477);
tn_side_exit(&sv2);
}
tn_release(m2468);
}
tn_side_exit(&sv1);
S_vec3 t2495 = f_shader_new_vec3_float_float_float(v5, (5.35f), v6);
S_vec3 t2496 = f_shader_new_vec3_float_float_float((2.6f), (0.3f), (2.6f));
S_18_Paint t2497 = f__paint_town(v1, v3, (0.25f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_block(v0, t2495, t2496, t2497, (0.0f), (0.1f));
}
tn_release(m2459);
}
tn_side_exit(&sv0);
}
static void f__people(S_18_Solids * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
S_18_Frame v5;
S_18_Paint v6;
S_18_Paint v7;
S_18_Paint v8;
float v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t2498 = v2->len;
int32_t t2499 = (t2498 / 6);
{
for (v3 = 0; v3 < t2499; v3++) { 
v4 = (v3 * 6);
int64_t t2501 = (int64_t)v4;
if (__builtin_expect((uint64_t)t2501 >= (uint64_t)v2->len, 0)) tn_panic(1, 352321610, t2501, v2->len);
float t2502 = ((float *)v2->p)[t2501];
int64_t t2503 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t2503 >= (uint64_t)v2->len, 0)) tn_panic(1, 352321610, t2503, v2->len);
float t2504 = ((float *)v2->p)[t2503];
S_vec3 t2505 = f_shader_new_vec3_float_float_float(t2502, (0.05f), t2504);
int64_t t2506 = ((int64_t)v4 + (int64_t)2);
if (__builtin_expect((uint64_t)t2506 >= (uint64_t)v2->len, 0)) tn_panic(1, 352321610, t2506, v2->len);
float t2507 = ((float *)v2->p)[t2506];
int64_t t2508 = ((int64_t)v4 + (int64_t)5);
if (__builtin_expect((uint64_t)t2508 >= (uint64_t)v2->len, 0)) tn_panic(1, 352321610, t2508, v2->len);
float t2509 = ((float *)v2->p)[t2508];
S_18_Frame t2510 = f_sized(t2505, t2507, t2509);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t2511 = f_enter(v0, t2510);
v5 = t2511;
int64_t t2512 = ((int64_t)v4 + (int64_t)4);
if (__builtin_expect((uint64_t)t2512 >= (uint64_t)v2->len, 0)) tn_panic(1, 352321611, t2512, v2->len);
float t2513 = ((float *)v2->p)[t2512];
int32_t t2514 = tn_f2i32(t2513);
S_18_Paint t2515 = f__paint_town(v1, t2514, (0.0f));
v6 = t2515;
S_18_Paint t2516 = f_paint(2895670, (0.0f), (1.0f), (0.3f));
v7 = t2516;
S_18_Paint t2517 = f_paint(15318423, (0.0f), (1.0f), (0.3f));
v8 = t2517;
int64_t t2518 = ((int64_t)v4 + (int64_t)3);
if (__builtin_expect((uint64_t)t2518 >= (uint64_t)v2->len, 0)) tn_panic(1, 352321614, t2518, v2->len);
float t2519 = ((float *)v2->p)[t2518];
float t2520 = f_sin_solids(t2519);
v9 = (t2520 * (0.16f));
S_vec3 t2521 = f_shader_new_vec3_float_float_float((-0.12f), (0.62f), (0.0f));
S_vec3 t2522 = f_shader_new_vec3_float_float_float((-0.12f), (0.04f), v9);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2521, t2522, (0.085f), v7);
S_vec3 t2523 = f_shader_new_vec3_float_float_float((0.12f), (0.62f), (0.0f));
S_vec3 t2524 = f_shader_new_vec3_float_float_float((0.12f), (0.04f), (- v9));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2523, t2524, (0.085f), v7);
S_vec3 t2525 = f_shader_new_vec3_float_float_float((0.0f), (0.52f), (0.0f));
S_vec3 t2526 = f_shader_new_vec3_float_float_float((0.0f), (1.62f), (0.0f));
tn_ks = ks; tn_ksd = 0;
f_cone(v0, t2525, t2526, (0.36f), v6);
S_vec3 t2527 = f_shader_new_vec3_float_float_float((0.0f), (1.5f), (0.02f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t2527, (0.2f), v8);
v0->f1 = v5;
}

}

}
static void f_picture_transmute(S_18_Solids * v0, float v1, float v2, float v3, float v4, float v5, float v6, float v7) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__mass(v0, v1, v2, v3);
tn_ks = ks; tn_ksd = 0;
f__bounce(v0, v4, v5, v6, v7);
}
static void f__mass(S_18_Solids * v0, float v1, float v2, float v3) {
S_vec3 v4;
S_vec3 v5;
S_18_Paint v6;
int32_t v7;
uint8_t v8;
float v9;
float v10;
S_vec3 v11;
float v12;
float v13;
float v14;
int32_t v15;
float v16;
float v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t2528 = f_shader_new_vec3_float_float_float((-6.4f), (1.5f), (1.2f));
v4 = t2528;
S_vec3 t2529 = f_shader_new_vec3_float_float_float((-3.2f), ((0.52f) - ((0.14f) * v3)), (1.2f));
v5 = t2529;
S_vec3 t2530 = f_shader_new_vec3_float_float_float((-6.4f), (0.4f), (1.2f));
S_vec3 t2531 = f_shader_new_vec3_float_float_float((1.8f), (0.8f), (1.6f));
S_18_Paint t2532 = f_plain(5005176);
tn_ks = ks; tn_ksd = 0;
f_block(v0, t2530, t2531, t2532, (0.0f), (0.08f));
S_vec3 t2533 = f_shader_new_vec3_float_float_float((-6.4f), (0.8f), (1.2f));
S_vec3 t2534 = f_shader_new_vec3_float_float_float((-6.4f), (1.7f), (1.2f));
S_18_Paint t2535 = f_paint(6121076, (0.0f), (1.0f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2533, t2534, (0.6f), t2535);
S_vec3 t2536 = f_shader_new_vec3_float_float_float((-6.4f), (1.98f), (1.2f));
S_vec3 t2537 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
S_18_Paint t2538 = f_paint(6121076, (0.0f), (1.0f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t2536, t2537, (0.34f), (0.1f), t2538);
int32_t t2539;
uint8_t t2540 = (v3 > (0.5f));
switch (t2540) {
case INT64_C(1):
{
t2539 = 6680515;
break;
}
default: {
t2539 = 16761960;
break;
}
}
S_18_Paint t2541 = f_lit(t2539, (0.5f));
v6 = t2541;
S_vec3 t2542 = f_shader_new_vec3_float_float_float((-3.2f), (0.12f), (1.2f));
S_vec3 t2543 = f_shader_new_vec3_float_float_float((2.2f), (0.24f), (2.0f));
S_18_Paint t2544 = f_plain(1713720);
tn_ks = ks; tn_ksd = 0;
f_block(v0, t2542, t2543, t2544, (0.0f), (0.06f));
S_vec3 t2545 = f_shader_new_vec3_float_float_float((-3.2f), ((0.3f) - ((0.14f) * v3)), (1.2f));
S_vec3 t2546 = f_shader_new_vec3_float_float_float((1.8f), (0.16f), (1.6f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t2545, t2546, v6, (0.0f), (0.05f));
S_vec3 t2547 = f_shader_new_vec3_float_float_float((0.0f), (-0.14f), (0.0f));
S_vec3 t2548 = f_shader_add_vec3_vec3(v5, t2547);
S_vec3 t2549 = f_shader_new_vec3_float_float_float((0.0f), (0.06f), (0.0f));
S_vec3 t2550 = f_shader_add_vec3_vec3(v5, t2549);
S_18_Paint t2551 = f_paint(15773760, (0.05f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2548, t2550, (0.6f), t2551);
S_vec3 t2552 = f_shader_new_vec3_float_float_float((0.0f), (0.06f), (0.0f));
S_vec3 t2553 = f_shader_add_vec3_vec3(v5, t2552);
S_vec3 t2554 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_18_Paint t2555 = f_paint(16769162, (0.1f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t2553, t2554, (0.53f), (0.05f), t2555);
tn_side sv0; tn_side_enter(&sv0);
char *m2556 = tn_mark();
{
for (v7 = 0; v7 < 10; v7++) { tn_release(m2556);
v8 = (v7 == 9);
float t2558;
uint8_t t2559 = v8;
switch (t2559) {
case INT64_C(1):
{
t2558 = ((1.0f) - v2);
break;
}
default: {
t2558 = v2;
break;
}
}
v9 = t2558;
v10 = ((((float)v7) * (0.698f)) + (v1 * (0.7f)));
S_vec3 t2560 = f_shader_mul_vec3_float(v4, ((1.0f) - v9));
S_vec3 t2561 = f_shader_mul_vec3_float(v5, v9);
S_vec3 t2562 = f_shader_add_vec3_vec3(t2560, t2561);
S_vec3 t2563 = f_shader_new_vec3_float_float_float((0.0f), ((0.28f) + (((5.0f) * v9) * ((1.0f) - v9))), (0.0f));
S_vec3 t2564 = f_shader_add_vec3_vec3(t2562, t2563);
v11 = t2564;
float t2565 = f_cos_solids(v10);
float t2566 = f_sin_solids((v10 * (2.0f)));
float t2567 = f_sin_solids(v10);
S_vec3 t2568 = f_shader_new_vec3_float_float_float((t2565 * (1.0f)), ((0.08f) * t2566), (t2567 * (1.0f)));
S_vec3 t2569 = f_shader_add_vec3_vec3(v11, t2568);
int32_t t2570;
uint8_t t2571 = v8;
switch (t2571) {
case INT64_C(1):
{
t2570 = 15773760;
break;
}
default: {
t2570 = 15922943;
break;
}
}
S_18_Paint t2572 = f_paint(t2570, (0.5f), (1.0f), (0.8f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_ball(v0, t2569, (0.12f), t2572);
}
tn_release(m2556);
}
tn_side_exit(&sv0);
S_vec3 t2573 = f_shader_new_vec3_float_float_float((-3.2f), (0.06f), (0.2f));
S_vec3 t2574 = f_shader_new_vec3_float_float_float((-3.2f), (0.06f), (-2.4f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2573, t2574, (0.05f), v6);
S_0globals * t2575 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t2576 = t2575->f0;
tn_arr * t2577 = t2576;
tn_side sv1; tn_side_enter(&sv1);
char *m2578 = tn_mark();
for (int64_t it2577 = 0; it2577 < t2577->len; it2577++) { tn_release(m2578);
v12 = ((float *)t2577->p)[it2577];
v13 = v12;
S_vec3 t2580 = f_shader_new_vec3_float_float_float(((-4.2f) + (v13 * (1.7f))), (1.7f), (-2.8f));
S_vec3 t2581 = f_shader_new_vec3_float_float_float((0.6f), (3.4f), (0.8f));
S_18_Paint t2582 = f_plain(5005176);
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_block(v0, t2580, t2581, t2582, (0.0f), (0.07f));
S_vec3 t2583 = f_shader_new_vec3_float_float_float(((-4.2f) + (v13 * (1.7f))), (3.65f), (-2.8f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_ball(v0, t2583, (0.22f), v6);
}
tn_release(m2578);
tn_side_exit(&sv1);
S_vec3 t2584 = f_shader_new_vec3_float_float_float((-4.2f), (3.2f), (-2.8f));
S_vec3 t2585 = f_shader_new_vec3_float_float_float((2.9f), (0.5f), (0.7f));
S_18_Paint t2586 = f_plain(5005176);
tn_ks = ks; tn_ksd = 0;
f_block(v0, t2584, t2585, t2586, (0.0f), (0.07f));
v14 = ((2.35f) * v3);
tn_side sv2; tn_side_enter(&sv2);
char *m2587 = tn_mark();
{
for (v15 = 0; v15 < 7; v15++) { tn_release(m2587);
S_vec3 t2589 = f_shader_new_vec3_float_float_float(((-5.3f) + ((0.37f) * ((float)v15))), ((0.1f) + v14), (-2.8f));
S_vec3 t2590 = f_shader_new_vec3_float_float_float(((-5.3f) + ((0.37f) * ((float)v15))), ((2.95f) + v14), (-2.8f));
S_18_Paint t2591 = f_paint(9875145, (0.0f), (1.0f), (0.8f));
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_rod(v0, t2589, t2590, (0.055f), t2591);
}
tn_release(m2587);
}
tn_side_exit(&sv2);
tn_arr * t2592 = tn_arr_new(3, 4, 369098796);
((float *)t2592->p)[0] = (0.5f);
((float *)t2592->p)[1] = (1.4f);
((float *)t2592->p)[2] = (2.3f);
tn_arr * t2593 = f_each(t2592);
tn_arr * t2594 = t2593;
tn_side sv3; tn_side_enter(&sv3);
char *m2595 = tn_mark();
for (int64_t it2594 = 0; it2594 < t2594->len; it2594++) { tn_release(m2595);
v16 = ((float *)t2594->p)[it2594];
v17 = v16;
S_vec3 t2597 = f_shader_new_vec3_float_float_float((-5.5f), (v17 + v14), (-2.8f));
S_vec3 t2598 = f_shader_new_vec3_float_float_float((-2.9f), (v17 + v14), (-2.8f));
S_18_Paint t2599 = f_paint(9875145, (0.0f), (1.0f), (0.8f));
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_rod(v0, t2597, t2598, (0.045f), t2599);
}
tn_release(m2595);
tn_side_exit(&sv3);
}
static inline S_18_Paint f__glow(float v0) {
int32_t t2600;
uint8_t t2601 = (v0 > (0.5f));
switch (t2601) {
case INT64_C(1):
{
t2600 = 6680515;
break;
}
default: {
t2600 = 16761960;
break;
}
}
S_18_Paint t2602 = f_lit(t2600, ((0.15f) + ((0.55f) * v0)));
return t2602;
}
static inline S_vec3 f__coil_transmute(float v0, float v1, float v2) {
float t2603 = f_cos_solids((v2 * (31.4f)));
float t2604 = f_sin_solids((v2 * (31.4f)));
S_vec3 t2605 = f_shader_new_vec3_float_float_float((v0 + ((0.5f) * t2603)), ((0.25f) + ((1.5f) * v2)), (v1 + ((0.5f) * t2604)));
return t2605;
}
static void f__bounce(S_18_Solids * v0, float v1, float v2, float v3, float v4) {
float v5;
float v6;
float v7;
float v8;
float v9;
int32_t v10;
float v11;
int32_t v12;
int32_t v13;
int32_t v14;
float v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v5 = (5.0f);
v6 = (0.4f);
v7 = (1.6f);
S_vec3 t2606 = f_shader_new_vec3_float_float_float(v5, (0.0f), v6);
S_vec3 t2607 = f_shader_new_vec3_float_float_float(v5, (0.12f), v6);
S_18_Paint t2608 = f_plain(1713720);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2606, t2607, (1.75f), t2608);
S_vec3 t2609 = f_shader_new_vec3_float_float_float(v5, (0.02f), v6);
S_vec3 t2610 = f_shader_new_vec3_float_float_float(v5, (0.18f), v6);
S_18_Paint t2611 = f__glow(v1);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2609, t2610, (1.6f), t2611);
float t2612 = tn_max_f32((0.0f), v2);
v8 = t2612;
float t2613;
uint8_t t2614 = (v8 < (0.06f));
switch (t2614) {
case INT64_C(1):
{
t2613 = (0.88f);
break;
}
default: {
t2613 = (1.0f);
break;
}
}
v9 = t2613;
S_vec3 t2615 = f_shader_new_vec3_float_float_float(v5, (((0.18f) + ((0.32f) * v9)) + v8), v6);
S_vec3 t2616 = f_shader_new_vec3_float_float_float((0.32f), ((0.32f) * v9), (0.32f));
S_18_Paint t2617 = f_paint(16744815, (0.05f), (1.0f), (0.8f));
tn_ks = ks; tn_ksd = 0;
f_ellipsoid(v0, t2615, t2616, t2617);
S_vec3 t2618 = f_shader_new_vec3_float_float_float((v5 + (1.9f)), (0.0f), (v6 - (0.9f)));
S_vec3 t2619 = f_shader_new_vec3_float_float_float((v5 + (1.9f)), (3.9f), (v6 - (0.9f)));
S_18_Paint t2620 = f_paint(9875145, (0.0f), (1.0f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2618, t2619, (0.05f), t2620);
tn_side sv0; tn_side_enter(&sv0);
char *m2621 = tn_mark();
{
for (v10 = 0; v10 < 7; v10++) { tn_release(m2621);
float t2623;
uint8_t t2624 = ((v10 % 2) != 0);
switch (t2624) {
case INT64_C(1):
{
t2623 = (1.6f);
break;
}
default: {
t2623 = (1.35f);
break;
}
}
v11 = t2623;
S_vec3 t2625 = f_shader_new_vec3_float_float_float((v5 + (1.9f)), ((0.18f) + ((0.5f) * ((float)v10))), (v6 - (0.9f)));
S_vec3 t2626 = f_shader_new_vec3_float_float_float((v5 + v11), ((0.18f) + ((0.5f) * ((float)v10))), (v6 - (0.9f)));
int32_t t2627;
uint8_t t2628 = ((v10 % 2) != 0);
switch (t2628) {
case INT64_C(1):
{
t2627 = 9875145;
break;
}
default: {
t2627 = 15922943;
break;
}
}
S_18_Paint t2629 = f_plain(t2627);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t2625, t2626, (0.03f), t2629);
}
tn_release(m2621);
}
tn_side_exit(&sv0);
if ((v3 > (0.01f))) {
S_vec3 t2630 = f_shader_new_vec3_float_float_float(v5, ((0.5f) + v3), v6);
S_vec3 t2631 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_18_Paint t2632 = f_lit(6680515, (0.9f));
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t2630, t2631, (0.62f), (0.025f), t2632);
}
S_vec3 t2633 = f_shader_new_vec3_float_float_float(v7, (0.0f), v6);
S_vec3 t2634 = f_shader_new_vec3_float_float_float(v7, (0.2f), v6);
S_18_Paint t2635 = f_plain(5005176);
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2633, t2634, (0.8f), t2635);
tn_side sv1; tn_side_enter(&sv1);
char *m2636 = tn_mark();
{
for (v12 = 0; v12 < 80; v12++) { tn_release(m2636);
S_vec3 t2638 = f__coil_transmute(v7, v6, (((float)v12) / (80.0f)));
S_vec3 t2639 = f__coil_transmute(v7, v6, (((float)(v12 + 1)) / (80.0f)));
S_18_Paint t2640 = f__glow(((1.0f) - v1));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_rod(v0, t2638, t2639, (0.065f), t2640);
}
tn_release(m2636);
}
tn_side_exit(&sv1);
S_vec3 t2641 = f_shader_new_vec3_float_float_float(v7, (1.78f), v6);
S_vec3 t2642 = f_shader_new_vec3_float_float_float(v7, (1.92f), v6);
S_18_Paint t2643 = f_paint(9875145, (0.0f), (1.0f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2641, t2642, (0.68f), t2643);
int32_t t2644 = tn_f2i32((f_ceilf((v4 * (2.0f)))));
v13 = t2644;
tn_side sv2; tn_side_enter(&sv2);
char *m2645 = tn_mark();
{
for (v14 = 0; v14 < 12; v14++) { tn_release(m2645);
v15 = ((3.1415927f) * ((1.5f) - (((float)v14) / (6.0f))));
float t2647 = f_cos_solids(v15);
float t2648 = f_sin_solids(v15);
S_vec3 t2649 = f_shader_new_vec3_float_float_float((v5 + ((1.95f) * t2647)), (0.08f), (v6 + ((1.95f) * t2648)));
int32_t t2650;
uint8_t t2651 = (v14 < v13);
switch (t2651) {
case INT64_C(1):
{
t2650 = 6680515;
break;
}
default: {
t2650 = 1713720;
break;
}
}
float t2652;
uint8_t t2653 = (v14 < v13);
switch (t2653) {
case INT64_C(1):
{
t2652 = (0.9f);
break;
}
default: {
t2652 = (0.0f);
break;
}
}
S_18_Paint t2654 = f_lit(t2650, t2652);
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_ball(v0, t2649, (0.09f), t2654);
}
tn_release(m2645);
}
tn_side_exit(&sv2);
}
static inline S_vec3 f__corner_umbra(tn_arr * v0, int32_t v1) {
int32_t t2655; if (__builtin_expect(__builtin_mul_overflow(v1, 3, &t2655), 0)) tn_panic(217, 385875973, 0, 0);
int64_t t2656 = (int64_t)t2655;
if (__builtin_expect((uint64_t)t2656 >= (uint64_t)v0->len, 0)) tn_panic(1, 385875973, t2656, v0->len);
float t2657 = ((float *)v0->p)[t2656];
int32_t t2658; if (__builtin_expect(__builtin_mul_overflow(v1, 3, &t2658), 0)) tn_panic(217, 385875973, 0, 0);
int32_t t2659; if (__builtin_expect(__builtin_add_overflow(t2658, 1, &t2659), 0)) tn_panic(217, 385875973, 0, 0);
int64_t t2660 = (int64_t)t2659;
if (__builtin_expect((uint64_t)t2660 >= (uint64_t)v0->len, 0)) tn_panic(1, 385875973, t2660, v0->len);
float t2661 = ((float *)v0->p)[t2660];
int32_t t2662; if (__builtin_expect(__builtin_mul_overflow(v1, 3, &t2662), 0)) tn_panic(217, 385875973, 0, 0);
int32_t t2663; if (__builtin_expect(__builtin_add_overflow(t2662, 2, &t2663), 0)) tn_panic(217, 385875973, 0, 0);
int64_t t2664 = (int64_t)t2663;
if (__builtin_expect((uint64_t)t2664 >= (uint64_t)v0->len, 0)) tn_panic(1, 385875973, t2664, v0->len);
float t2665 = ((float *)v0->p)[t2664];
S_vec3 t2666 = f_shader_new_vec3_float_float_float(t2657, t2661, t2665);
return t2666;
}
static void f_picture_umbra(S_18_Solids * v0, float v1, S_vec3 v2, tn_arr * v3, tn_arr * v4, float v5, float v6, uint8_t v7, uint8_t v8) {
float v9;
float v10;
tn_arr * v11;
tn_arr * v12;
int32_t v13;
float v14;
float v15;
float v16;
float v17;
S_vec3 v18;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t2667 = tn_arr_new(2, 4, 385875978);
((float *)t2667->p)[0] = (-4.6f);
((float *)t2667->p)[1] = (4.6f);
tn_arr * t2668 = f_each(t2667);
tn_arr * t2669 = t2668;
tn_side sv0; tn_side_enter(&sv0);
char *m2670 = tn_mark();
for (int64_t it2669 = 0; it2669 < t2669->len; it2669++) { tn_release(m2670);
v9 = ((float *)t2669->p)[it2669];
v10 = v9;
S_vec3 t2672 = f_shader_new_vec3_float_float_float(v10, (0.0f), (-3.4f));
S_vec3 t2673 = f_shader_new_vec3_float_float_float(v10, (6.3f), (-3.4f));
S_18_Paint t2674 = f_plain(5005176);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rod(v0, t2672, t2673, (0.1f), t2674);
}
tn_release(m2670);
tn_side_exit(&sv0);
S_vec3 t2675 = f_shader_new_vec3_float_float_float((-4.6f), (6.3f), (-3.4f));
S_vec3 t2676 = f_shader_new_vec3_float_float_float((4.6f), (6.3f), (-3.4f));
S_18_Paint t2677 = f_paint(9875145, (0.0f), (1.0f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2675, t2676, (0.08f), t2677);
float t2678 = v2.f0;
S_vec3 t2679 = f_shader_new_vec3_float_float_float(t2678, (6.3f), (-3.4f));
float t2680 = v2.f0;
S_vec3 t2681 = f_shader_new_vec3_float_float_float(t2680, (6.05f), (0.0f));
S_18_Paint t2682 = f_paint(9875145, (0.0f), (1.0f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_rod(v0, t2679, t2681, (0.06f), t2682);
float t2683 = v2.f0;
S_vec3 t2684 = f_shader_new_vec3_float_float_float(t2683, (5.72f), (0.0f));
float t2685 = v2.f0;
S_vec3 t2686 = f_shader_new_vec3_float_float_float(t2685, (6.35f), (0.0f));
S_18_Paint t2687 = f_plain(1713720);
tn_ks = ks; tn_ksd = 0;
f_cone(v0, t2684, t2686, (0.42f), t2687);
S_18_Paint t2688 = f_lit(16772528, (1.0f));
tn_ks = ks; tn_ksd = 0;
f_ball(v0, v2, (0.27f), t2688);
S_vec3 t2689 = f__corner_umbra(v3, 0);
S_vec3 t2690 = f__corner_umbra(v3, 1);
S_vec3 t2691 = f__corner_umbra(v3, 2);
tn_arr * t2692 = tn_arr_new(3, sizeof(S_vec3), 385875986);
((S_vec3 *)t2692->p)[0] = t2689;
((S_vec3 *)t2692->p)[1] = t2690;
((S_vec3 *)t2692->p)[2] = t2691;
v11 = t2692;
S_vec3 t2693 = f__corner_umbra(v4, 0);
S_vec3 t2694 = f__corner_umbra(v4, 1);
S_vec3 t2695 = f__corner_umbra(v4, 2);
tn_arr * t2696 = tn_arr_new(3, sizeof(S_vec3), 385875987);
((S_vec3 *)t2696->p)[0] = t2693;
((S_vec3 *)t2696->p)[1] = t2694;
((S_vec3 *)t2696->p)[2] = t2695;
v12 = t2696;
int64_t t2697 = (int64_t)0;
if (__builtin_expect((uint64_t)t2697 >= (uint64_t)v11->len, 0)) tn_panic(1, 385875989, t2697, v11->len);
S_vec3 t2698 = ((S_vec3 *)v11->p)[t2697];
int64_t t2699 = (int64_t)1;
if (__builtin_expect((uint64_t)t2699 >= (uint64_t)v11->len, 0)) tn_panic(1, 385875989, t2699, v11->len);
S_vec3 t2700 = ((S_vec3 *)v11->p)[t2699];
int64_t t2701 = (int64_t)2;
if (__builtin_expect((uint64_t)t2701 >= (uint64_t)v11->len, 0)) tn_panic(1, 385875989, t2701, v11->len);
S_vec3 t2702 = ((S_vec3 *)v11->p)[t2701];
S_18_Paint t2703 = f_paint(9875145, (0.0f), (0.97f), (0.7f));
tn_ks = ks; tn_ksd = 0;
f_wedge(v0, t2698, t2700, t2702, (0.12f), t2703);
tn_side sv1; tn_side_enter(&sv1);
char *m2704 = tn_mark();
{
for (v13 = 0; v13 < 3; v13++) { tn_release(m2704);
int64_t t2706 = (int64_t)v13;
if (__builtin_expect((uint64_t)t2706 >= (uint64_t)v11->len, 0)) tn_panic(1, 385875992, t2706, v11->len);
S_vec3 t2707 = ((S_vec3 *)v11->p)[t2706];
int64_t t2708 = (int64_t)v13;
if (__builtin_expect((uint64_t)t2708 >= (uint64_t)v11->len, 0)) tn_panic(1, 385875992, t2708, v11->len);
float t2709 = ((S_vec3 *)v11->p)[t2708].f0;
S_vec3 t2710 = f_shader_new_vec3_float_float_float(t2709, (6.3f), (-3.4f));
S_18_Paint t2711 = f_plain(15922943);
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_rod(v0, t2707, t2710, (0.012f), t2711);
int64_t t2712 = (int64_t)v13;
if (__builtin_expect((uint64_t)t2712 >= (uint64_t)v12->len, 0)) tn_panic(1, 385875993, t2712, v12->len);
S_vec3 t2713 = ((S_vec3 *)v12->p)[t2712];
S_18_Paint t2714 = f_glass(16761960, (0.8f), (0.55f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_rod(v0, v2, t2713, (0.02f), t2714);
int64_t t2715 = (int64_t)v13;
if (__builtin_expect((uint64_t)t2715 >= (uint64_t)v12->len, 0)) tn_panic(1, 385875994, t2715, v12->len);
S_vec3 t2716 = ((S_vec3 *)v12->p)[t2715];
int32_t t2717 = (v13 + 1);
int64_t t2718 = (int64_t)(t2717 % 3);
if (__builtin_expect((uint64_t)t2718 >= (uint64_t)v12->len, 0)) tn_panic(1, 385875994, t2718, v12->len);
S_vec3 t2719 = ((S_vec3 *)v12->p)[t2718];
S_18_Paint t2720 = f_lit(11639551, (0.8f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_rod(v0, t2716, t2719, (0.05f), t2720);
}
tn_release(m2704);
}
tn_side_exit(&sv1);
S_vec3 t2721 = f_shader_new_vec3_float_float_float((0.0f), (0.02f), (1.0f));
S_vec3 t2722 = f_shader_new_vec3_float_float_float((13.4f), (0.05f), (7.2f));
S_18_Paint t2723 = f_paint(3108760, (0.05f), (1.0f), (0.9f));
tn_ks = ks; tn_ksd = 0;
f_box(v0, t2721, t2722, t2723);
tn_arr * t2724 = tn_arr_new(2, 4, 385875998);
((float *)t2724->p)[0] = (-6.4f);
((float *)t2724->p)[1] = (6.4f);
tn_arr * t2725 = f_each(t2724);
tn_arr * t2726 = t2725;
tn_side sv2; tn_side_enter(&sv2);
char *m2727 = tn_mark();
for (int64_t it2726 = 0; it2726 < t2726->len; it2726++) { tn_release(m2727);
v14 = ((float *)t2726->p)[it2726];
v15 = v14;
S_vec3 t2729 = f_shader_new_vec3_float_float_float(v15, (0.05f), (1.0f));
S_vec3 t2730 = f_shader_new_vec3_float_float_float((0.7f), (0.12f), (7.2f));
S_18_Paint t2731 = f_plain(9277593);
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_box(v0, t2729, t2730, t2731);
}
tn_release(m2727);
tn_side_exit(&sv2);
int64_t t2732 = (int64_t)0;
if (__builtin_expect((uint64_t)t2732 >= (uint64_t)v12->len, 0)) tn_panic(1, 385876002, t2732, v12->len);
S_vec3 t2733 = ((S_vec3 *)v12->p)[t2732];
int64_t t2734 = (int64_t)1;
if (__builtin_expect((uint64_t)t2734 >= (uint64_t)v12->len, 0)) tn_panic(1, 385876002, t2734, v12->len);
S_vec3 t2735 = ((S_vec3 *)v12->p)[t2734];
int64_t t2736 = (int64_t)2;
if (__builtin_expect((uint64_t)t2736 >= (uint64_t)v12->len, 0)) tn_panic(1, 385876002, t2736, v12->len);
S_vec3 t2737 = ((S_vec3 *)v12->p)[t2736];
S_18_Paint t2738 = f_lit(3814000, (0.15f));
tn_ks = ks; tn_ksd = 0;
f_wedge(v0, t2733, t2735, t2737, (0.05f), t2738);
S_vec3 t2739 = f_shader_new_vec3_float_float_float(v5, (0.09f), v6);
float t2740;
uint8_t t2741 = v7;
switch (t2741) {
case INT64_C(1):
{
t2740 = (0.0f);
break;
}
default: {
float t2742;
uint8_t t2743 = v8;
switch (t2743) {
case INT64_C(1):
{
t2742 = ((3.1415927f) / (2.0f));
break;
}
default: {
t2742 = ((- (3.1415927f)) / (2.0f));
break;
}
}
t2740 = t2742;
break;
}
}
int32_t t2744;
uint8_t t2745 = v7;
switch (t2745) {
case INT64_C(1):
{
t2744 = 16744815;
break;
}
default: {
t2744 = 6680515;
break;
}
}
S_18_Paint t2746 = f_plain(t2744);
float t2747;
uint8_t t2748 = v7;
switch (t2748) {
case INT64_C(1):
{
t2747 = (0.0f);
break;
}
default: {
t2747 = (v1 * (9.0f));
break;
}
}
tn_ks = ks; tn_ksd = 0;
f_robot(v0, t2739, t2740, t2746, t2747, (0.95f));
if (v7) {
tn_arr * t2749 = tn_arr_new(4, 4, 385876005);
((float *)t2749->p)[0] = (0.8f);
((float *)t2749->p)[1] = (2.3f);
((float *)t2749->p)[2] = (3.9f);
((float *)t2749->p)[3] = (5.5f);
tn_arr * t2750 = f_each(t2749);
tn_arr * t2751 = t2750;
tn_side sv3; tn_side_enter(&sv3);
char *m2752 = tn_mark();
for (int64_t it2751 = 0; it2751 < t2751->len; it2751++) { tn_release(m2752);
v16 = ((float *)t2751->p)[it2751];
v17 = v16;
float t2754 = f_cos_solids(v17);
float t2755 = f_sin_solids(v17);
S_vec3 t2756 = f_shader_new_vec3_float_float_float((v5 + ((0.6f) * t2754)), (0.09f), (v6 + ((0.6f) * t2755)));
v18 = t2756;
float t2757 = v18.f0;
float t2758 = v18.f2;
S_vec3 t2759 = f_shader_new_vec3_float_float_float(t2757, (0.55f), t2758);
S_18_Paint t2760 = f_paint(15922943, (0.1f), (1.0f), (0.8f));
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_cone(v0, t2759, v18, (0.07f), t2760);
float t2761 = v18.f0;
float t2762 = v18.f2;
S_vec3 t2763 = f_shader_new_vec3_float_float_float(t2761, (0.6f), t2762);
S_18_Paint t2764 = f_lit(16744815, (0.7f));
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_ball(v0, t2763, (0.12f), t2764);
}
tn_release(m2752);
tn_side_exit(&sv3);
}
}
static inline S_vec3 f__vec(tn_arr * v0, int32_t v1) {
int64_t t2765 = (int64_t)v1;
if (__builtin_expect((uint64_t)t2765 >= (uint64_t)v0->len, 0)) tn_panic(1, 402653193, t2765, v0->len);
float t2766 = ((float *)v0->p)[t2765];
int32_t t2767; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t2767), 0)) tn_panic(217, 402653193, 0, 0);
int64_t t2768 = (int64_t)t2767;
if (__builtin_expect((uint64_t)t2768 >= (uint64_t)v0->len, 0)) tn_panic(1, 402653193, t2768, v0->len);
float t2769 = ((float *)v0->p)[t2768];
int32_t t2770; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t2770), 0)) tn_panic(217, 402653193, 0, 0);
int64_t t2771 = (int64_t)t2770;
if (__builtin_expect((uint64_t)t2771 >= (uint64_t)v0->len, 0)) tn_panic(1, 402653193, t2771, v0->len);
float t2772 = ((float *)v0->p)[t2771];
S_vec3 t2773 = f_shader_new_vec3_float_float_float(t2766, t2769, t2772);
return t2773;
}
static inline S_18_Frame f__frame(tn_arr * v0, int32_t v1) {
S_vec3 t2774 = f__vec(v0, v1);
int32_t t2775; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t2775), 0)) tn_panic(217, 402653196, 0, 0);
S_vec3 t2776 = f__vec(v0, t2775);
int32_t t2777; if (__builtin_expect(__builtin_add_overflow(v1, 6, &t2777), 0)) tn_panic(217, 402653196, 0, 0);
S_vec3 t2778 = f__vec(v0, t2777);
int32_t t2779; if (__builtin_expect(__builtin_add_overflow(v1, 9, &t2779), 0)) tn_panic(217, 402653196, 0, 0);
S_vec3 t2780 = f__vec(v0, t2779);
return ((S_18_Frame){ .f0 = t2774, .f1 = t2776, .f2 = t2778, .f3 = t2780 });
}
static inline S_18_Paint f__paint_workshop(int32_t v0, float v1) {
float v2;
v2 = ((0.75f) * v1);
if ((v0 == 0)) {
float t2781 = tn_min_f32((1.0f), v2);
S_18_Paint t2782 = f_paint(11450820, t2781, (1.0f), (0.95f));
return t2782;
}
if ((v0 == 1)) {
float t2783 = tn_min_f32((1.0f), ((0.05f) + v2));
S_18_Paint t2784 = f_paint(10478560, t2783, (0.5f), (1.0f));
return t2784;
}
if ((v0 == 2)) {
float t2785 = tn_min_f32((1.0f), v2);
S_18_Paint t2786 = f_paint(11565637, t2785, (1.0f), (0.3f));
return t2786;
}
if ((v0 == 3)) {
float t2787 = tn_min_f32((1.0f), v2);
S_18_Paint t2788 = f_paint(9341572, t2787, (1.0f), (0.12f));
return t2788;
}
if ((v0 == 4)) {
float t2789 = tn_min_f32((1.0f), v2);
S_18_Paint t2790 = f_paint(16739146, t2789, (1.0f), (0.6f));
return t2790;
}
float t2791 = tn_min_f32((1.0f), v2);
S_18_Paint t2792 = f_paint(3356220, t2791, (1.0f), (0.15f));
return t2792;
}
static void f_picture_workshop(S_18_Solids * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, float v4, float v5) {
int32_t v6;
int32_t v7;
S_18_Frame v8;
S_18_Paint v9;
S_vec3 v10;
int32_t v11;
int32_t v12;
float v13;
float v14;
float v15;
float v16;
float v17;
float v18;
int32_t v19;
int32_t v20;
S_18_Frame v21;
int32_t v22;
int32_t v23;
float v24;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t2793 = v1->len;
int32_t t2794 = (t2793 / 18);
{
for (v6 = 0; v6 < t2794; v6++) { 
v7 = (v6 * 18);
S_18_Frame t2796 = f__frame(v1, v7);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t2797 = f_enter(v0, t2796);
v8 = t2797;
int64_t t2798 = ((int64_t)v7 + (int64_t)15);
if (__builtin_expect((uint64_t)t2798 >= (uint64_t)v1->len, 0)) tn_panic(1, 402653215, t2798, v1->len);
float t2799 = ((float *)v1->p)[t2798];
int32_t t2800 = tn_f2i32(t2799);
int64_t t2801 = ((int64_t)v7 + (int64_t)17);
if (__builtin_expect((uint64_t)t2801 >= (uint64_t)v1->len, 0)) tn_panic(1, 402653215, t2801, v1->len);
float t2802 = ((float *)v1->p)[t2801];
S_18_Paint t2803 = f__paint_workshop(t2800, t2802);
v9 = t2803;
S_vec3 t2804 = f__vec(v1, (v7 + 12));
v10 = t2804;
int64_t t2805 = ((int64_t)v7 + (int64_t)16);
if (__builtin_expect((uint64_t)t2805 >= (uint64_t)v1->len, 0)) tn_panic(1, 402653217, t2805, v1->len);
float t2806 = ((float *)v1->p)[t2805];
int32_t t2807 = tn_f2i32(t2806);
v11 = t2807;
if ((v11 == 2)) {
S_vec3 t2808 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
float t2809 = v10.f0;
tn_ks = ks; tn_ksd = 0;
f_ball(v0, t2808, (t2809 / (2.0f)), v9);
float t2810 = v10.f0;
if ((t2810 > (0.1f))) {
S_vec3 t2811 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t2812 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
float t2813 = v10.f0;
S_18_Paint t2814 = f_plain(2106926);
tn_ks = ks; tn_ksd = 0;
f_ring_solids(v0, t2811, t2812, (t2813 / (2.0f)), (0.004f), t2814);
}
}
if ((v11 == 3)) {
S_vec3 t2815 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t2816 = f_shader_mul_vec3_float(v10, (0.96f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t2815, t2816, v9, (0.0f), (0.02f));
tn_side sv0; tn_side_enter(&sv0);
char *m2817 = tn_mark();
{
for (v12 = 0; v12 < 4; v12++) { tn_release(m2817);
float t2819;
uint8_t t2820 = (v12 < 2);
switch (t2820) {
case INT64_C(1):
{
t2819 = (-1.0f);
break;
}
default: {
t2819 = (1.0f);
break;
}
}
v13 = t2819;
float t2821;
uint8_t t2822 = ((v12 % 2) == 0);
switch (t2822) {
case INT64_C(1):
{
t2821 = (-1.0f);
break;
}
default: {
t2821 = (1.0f);
break;
}
}
v14 = t2821;
float t2823 = v10.f0;
float t2824 = v10.f2;
S_vec3 t2825 = f_shader_new_vec3_float_float_float((v13 * ((t2823 / (2.0f)) - (0.02f))), (0.0f), (v14 * ((t2824 / (2.0f)) - (0.02f))));
float t2826 = v10.f1;
S_vec3 t2827 = f_shader_new_vec3_float_float_float((0.045f), t2826, (0.045f));
S_18_Paint t2828 = f_paint(2765372, (0.0f), (1.0f), (0.5f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_block(v0, t2825, t2827, t2828, (0.0f), (0.01f));
}
tn_release(m2817);
}
tn_side_exit(&sv0);
}
uint8_t t2829 = (v11 != 2);
if (t2829) {
t2829 = (v11 != 3);
}
if (t2829) {
S_vec3 t2830 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
tn_ks = ks; tn_ksd = 0;
f_block(v0, t2830, v10, v9, (0.0f), (0.008f));
}
v0->f1 = v8;
}

}

S_0globals * t2831 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t2832 = t2831->f0;
tn_arr * t2833 = t2832;
tn_side sv1; tn_side_enter(&sv1);
char *m2834 = tn_mark();
for (int64_t it2833 = 0; it2833 < t2833->len; it2833++) { tn_release(m2834);
v15 = ((float *)t2833->p)[it2833];
v16 = v15;
S_vec3 t2836 = f_shader_new_vec3_float_float_float((0.0f), ((0.55f) - (0.045f)), (v4 + (v16 * (0.105f))));
S_vec3 t2837 = f_shader_new_vec3_float_float_float((((2.0f) * v5) + (0.1f)), (0.05f), (0.03f));
S_18_Paint t2838 = f_paint(4863271, (0.0f), (1.0f), (0.4f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_block(v0, t2836, t2837, t2838, (0.0f), (0.008f));
S_0globals * t2839 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t2840 = t2839->f0;
tn_arr * t2841 = t2840;
tn_side sv2; tn_side_enter(&sv2);
char *m2842 = tn_mark();
for (int64_t it2841 = 0; it2841 < t2841->len; it2841++) { tn_release(m2842);
v17 = ((float *)t2841->p)[it2841];
v18 = v17;
S_vec3 t2844 = f_shader_new_vec3_float_float_float((v18 * v5), (((0.55f) - (0.07f)) / (2.0f)), (v4 + (v16 * (0.105f))));
S_vec3 t2845 = f_shader_new_vec3_float_float_float((0.05f), ((0.55f) - (0.07f)), (0.05f));
S_18_Paint t2846 = f_paint(4863271, (0.0f), (1.0f), (0.4f));
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f_block(v0, t2844, t2845, t2846, (0.0f), (0.008f));
}
tn_release(m2842);
tn_side_exit(&sv2);
}
tn_release(m2834);
tn_side_exit(&sv1);
int32_t t2847 = v2->len;
int32_t t2848 = (t2847 / 18);
{
for (v19 = 0; v19 < t2848; v19++) { 
v20 = (v19 * 18);
S_18_Frame t2850 = f__frame(v2, v20);
tn_ks = ks; tn_ksd = 0;
S_18_Frame t2851 = f_enter(v0, t2850);
v21 = t2851;
S_vec3 t2852 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t2853 = f__vec(v2, (v20 + 12));
int64_t t2854 = ((int64_t)v20 + (int64_t)15);
if (__builtin_expect((uint64_t)t2854 >= (uint64_t)v2->len, 0)) tn_panic(1, 402653248, t2854, v2->len);
float t2855 = ((float *)v2->p)[t2854];
int32_t t2856 = tn_f2i32(t2855);
int64_t t2857 = ((int64_t)v20 + (int64_t)17);
if (__builtin_expect((uint64_t)t2857 >= (uint64_t)v2->len, 0)) tn_panic(1, 402653248, t2857, v2->len);
float t2858 = ((float *)v2->p)[t2857];
S_18_Paint t2859 = f__paint_workshop(t2856, t2858);
tn_ks = ks; tn_ksd = 0;
f_block(v0, t2852, t2853, t2859, (0.0f), (0.006f));
v0->f1 = v21;
}

}

int32_t t2860 = v3->len;
int32_t t2861 = (t2860 / 5);
tn_side sv3; tn_side_enter(&sv3);
char *m2862 = tn_mark();
{
for (v22 = 0; v22 < t2861; v22++) { tn_release(m2862);
v23 = (v22 * 5);
int64_t t2864 = ((int64_t)v23 + (int64_t)3);
if (__builtin_expect((uint64_t)t2864 >= (uint64_t)v3->len, 0)) tn_panic(1, 402653253, t2864, v3->len);
float t2865 = ((float *)v3->p)[t2864];
v24 = (t2865 / (0.5f));
int64_t t2866 = (int64_t)v23;
if (__builtin_expect((uint64_t)t2866 >= (uint64_t)v3->len, 0)) tn_panic(1, 402653254, t2866, v3->len);
float t2867 = ((float *)v3->p)[t2866];
int64_t t2868 = ((int64_t)v23 + (int64_t)1);
if (__builtin_expect((uint64_t)t2868 >= (uint64_t)v3->len, 0)) tn_panic(1, 402653254, t2868, v3->len);
float t2869 = ((float *)v3->p)[t2868];
int64_t t2870 = ((int64_t)v23 + (int64_t)2);
if (__builtin_expect((uint64_t)t2870 >= (uint64_t)v3->len, 0)) tn_panic(1, 402653254, t2870, v3->len);
float t2871 = ((float *)v3->p)[t2870];
S_vec3 t2872 = f_shader_new_vec3_float_float_float(t2867, (t2869 + (0.015f)), t2871);
S_vec3 t2873 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
int64_t t2874 = ((int64_t)v23 + (int64_t)4);
if (__builtin_expect((uint64_t)t2874 >= (uint64_t)v3->len, 0)) tn_panic(1, 402653254, t2874, v3->len);
float t2875 = ((float *)v3->p)[t2874];
S_18_Paint t2876 = f_lit(6680515, ((0.9f) * ((1.0f) - v24)));
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f_ring_solids(v0, t2872, t2873, ((0.05f) + (((0.7f) * v24) * t2875)), (((0.012f) * ((1.0f) - v24)) + (0.001f)), t2876);
}
tn_release(m2862);
}
tn_side_exit(&sv3);
}
static inline double f_sin_math(double v0) { return x_sin(v0); }
static inline double f_cos_math(double v0) { return x_cos(v0); }
static inline double f_tan(double v0) { return x_tan(v0); }
static inline double f_asin(double v0) { return x_asin(v0); }
static inline double f_acos(double v0) { return x_acos(v0); }
static inline double f_atan(double v0) { return x_atan(v0); }
static inline double f_atan2(double v0, double v1) { return x_atan2(v0, v1); }
static inline double f_pow(double v0, double v1) { return x_pow(v0, v1); }
static inline double f_exp(double v0) { return x_exp(v0); }
static inline double f_log(double v0) { return x_log(v0); }
static inline double f_log2(double v0) { return x_log2(v0); }
static inline double f_log10(double v0) { return x_log10(v0); }
static inline double f_ceil(double v0) { return x_ceil(v0); }
static inline double f_trunc(double v0) { return x_trunc(v0); }
static inline double f_round(double v0) { return x_round(v0); }
static inline double f_hypot(double v0, double v1) { return x_hypot(v0, v1); }
static inline float f_sinf(float v0) { return x_sinf(v0); }
static inline float f_cosf(float v0) { return x_cosf(v0); }
static inline float f_tanf(float v0) { return x_tanf(v0); }
static inline float f_asinf(float v0) { return x_asinf(v0); }
static inline float f_acosf(float v0) { return x_acosf(v0); }
static inline float f_atanf(float v0) { return x_atanf(v0); }
static inline float f_atan2f(float v0, float v1) { return x_atan2f(v0, v1); }
static inline float f_powf(float v0, float v1) { return x_powf(v0, v1); }
static inline float f_expf(float v0) { return x_expf(v0); }
static inline float f_logf(float v0) { return x_logf(v0); }
static inline float f_log2f(float v0) { return x_log2f(v0); }
static inline float f_log10f(float v0) { return x_log10f(v0); }
static inline float f_ceilf(float v0) { return x_ceilf(v0); }
static inline float f_truncf(float v0) { return x_truncf(v0); }
static inline float f_roundf(float v0) { return x_roundf(v0); }
static inline float f_hypotf(float v0, float v1) { return x_hypotf(v0, v1); }
static inline uint8_t f_is_nan(double v0) {
return (v0 != v0);
}
static inline S_26_Domain f_plane(int64_t v0, int64_t v1) {
return ((S_26_Domain){ .f0 = 1, .f1 = ((S_26_Vec){ .f0 = v0, .f1 = v1, .f2 = INT64_C(0) }) });
}
static inline S_26_Domain f_space(int64_t v0, int64_t v1, int64_t v2) {
return ((S_26_Domain){ .f0 = 0, .f1 = ((S_26_Vec){ .f0 = v0, .f1 = v1, .f2 = v2 }) });
}
static inline S_26_Fractal f_fbm(int32_t v0) {
return ((S_26_Fractal){ .f0 = v0, .f1 = 2, .f2 = INT64_C(32768), .f3 = 1, .f4 = 0 });
}
static inline uint64_t f__mix_noise(uint64_t v0) {
uint64_t v1;
uint64_t v2;
v1 = ((v0 ^ (v0 >> (30 & 63))) * UINT64_C(13787848793156543929));
v2 = ((v1 ^ (v1 >> (27 & 63))) * UINT64_C(10723151780598845931));
return (v2 ^ (v2 >> (31 & 63)));
}
static inline uint64_t f__derive(uint64_t v0, uint64_t v1, uint64_t v2) {
uint64_t t2877 = f__mix_noise((v0 + UINT64_C(11400714819323198485)));
uint64_t t2878 = f__mix_noise(v1);
uint64_t t2879 = f__mix_noise((v2 + UINT64_C(15111065706836454659)));
uint64_t t2880 = f__mix_noise(((t2877 ^ t2878) ^ t2879));
return t2880;
}
static inline uint64_t f__hash(int64_t v0, int64_t v1, int64_t v2, uint64_t v3) {
uint64_t v4;
uint64_t v5;
uint64_t v6;
uint64_t t2881 = f__mix_noise((((uint64_t)v0) + UINT64_C(11400714819323198485)));
v4 = t2881;
uint64_t t2882 = f__mix_noise((((uint64_t)v1) + UINT64_C(15111065706836454659)));
v5 = t2882;
uint64_t t2883 = f__mix_noise((((uint64_t)v2) + UINT64_C(10723151780598845931)));
v6 = t2883;
uint64_t t2884 = f__mix_noise(v3);
uint64_t t2885 = f__mix_noise((((t2884 ^ v4) ^ v5) ^ v6));
return t2885;
}
static inline int64_t f__floor(int64_t v0) {
int64_t t2886 = INT64_C(65536);
if (((v0 % t2886) < INT64_C(0))) {
int64_t t2887 = INT64_C(65536);
return ((v0 / t2887) - INT64_C(1));
}
int64_t t2888 = INT64_C(65536);
return (v0 / t2888);
}
static inline int64_t f__wrap(int64_t v0, int64_t v1) {
int64_t v2;
if ((v1 == INT64_C(0))) {
return v0;
}
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 452984921, 0, 0);
if (__builtin_expect(v1 == -1 && v0 == INT64_MIN, 0)) tn_panic(3, 452984921, 0, 0);
v2 = (v0 % v1);
if ((v2 < INT64_C(0))) {
return (v2 + v1);
}
return v2;
}
static inline int64_t f__fade(int64_t v0) {
int64_t t2889 = (v0 * v0);
int64_t t2890 = INT64_C(65536);
int64_t t2891 = ((t2889 / t2890) * ((INT64_C(3) * INT64_C(65536)) - (INT64_C(2) * v0)));
int64_t t2892 = INT64_C(65536);
return (t2891 / t2892);
}
static inline int64_t f__lerp(int64_t v0, int64_t v1, int64_t v2) {
int64_t t2893 = ((v1 - v0) * v2);
int64_t t2894 = INT64_C(65536);
return (v0 + (t2893 / t2894));
}
static inline uint8_t f__in_noise(int64_t v0, int64_t v1) {
uint8_t t2895 = (v0 >= (- INT64_C(70368744177664)));
if (t2895) {
t2895 = (v0 <= INT64_C(70368744177664));
}
uint8_t t2896 = t2895;
if (t2896) {
t2896 = (v1 >= INT64_C(0));
}
uint8_t t2897 = t2896;
if (t2897) {
t2897 = (v1 <= INT64_C(100000000));
}
return t2897;
}
static inline uint8_t f__valid(S_26_Vec v0, S_26_Domain v1) {
int64_t t2898 = v0.f0;
int64_t t2899 = v1.f1.f0;
uint8_t t2900 = f__in_noise(t2898, t2899);
uint8_t t2901 = t2900;
if (t2901) {
int64_t t2902 = v0.f1;
int64_t t2903 = v1.f1.f1;
uint8_t t2904 = f__in_noise(t2902, t2903);
t2901 = t2904;
}
uint8_t t2905 = t2901;
if (t2905) {
uint8_t t2906 = v1.f0;
uint8_t t2907 = t2906;
if (!t2907) {
int64_t t2908 = v0.f2;
int64_t t2909 = v1.f1.f2;
uint8_t t2910 = f__in_noise(t2908, t2909);
t2907 = t2910;
}
t2905 = t2907;
}
return t2905;
}
static inline int64_t f__signed(int64_t v0, uint8_t v1) {
if (v1) {
return (- v0);
}
return v0;
}
static inline S_26_Vec f__gradient(uint64_t v0, uint8_t v1) {
int32_t v2;
int32_t v3;
int64_t v4;
int64_t v5;
if (v1) {
uint64_t t2911 = UINT64_C(8);
if (__builtin_expect(t2911 == 0, 0)) tn_panic(2, 452984951, 0, 0);
uint64_t t2912 = (v0 % t2911);
if (__builtin_expect(t2912 > INT32_MAX, 0)) tn_panic(117, 452984951, t2912, 4);
v2 = ((int32_t)t2912);
if ((v2 < 2)) {
int64_t t2913 = f__signed(INT64_C(65536), (v2 == 1));
return ((S_26_Vec){ .f0 = t2913, .f1 = INT64_C(0), .f2 = INT64_C(0) });
}
if ((v2 < 4)) {
int64_t t2914 = f__signed(INT64_C(65536), (v2 == 3));
return ((S_26_Vec){ .f0 = INT64_C(0), .f1 = t2914, .f2 = INT64_C(0) });
}
int64_t t2915 = f__signed(INT64_C(46341), ((v2 & 1) != 0));
int64_t t2916 = f__signed(INT64_C(46341), ((v2 & 2) != 0));
return ((S_26_Vec){ .f0 = t2915, .f1 = t2916, .f2 = INT64_C(0) });
}
uint64_t t2917 = UINT64_C(12);
if (__builtin_expect(t2917 == 0, 0)) tn_panic(2, 452984956, 0, 0);
uint64_t t2918 = (v0 % t2917);
if (__builtin_expect(t2918 > INT32_MAX, 0)) tn_panic(117, 452984956, t2918, 4);
v3 = ((int32_t)t2918);
int64_t t2919 = f__signed(INT64_C(46341), ((v3 & 1) != 0));
v4 = t2919;
int64_t t2920 = f__signed(INT64_C(46341), ((v3 & 2) != 0));
v5 = t2920;
if ((v3 < 4)) {
return ((S_26_Vec){ .f0 = v4, .f1 = v5, .f2 = INT64_C(0) });
}
if ((v3 < 8)) {
return ((S_26_Vec){ .f0 = INT64_C(0), .f1 = v4, .f2 = v5 });
}
return ((S_26_Vec){ .f0 = v5, .f1 = INT64_C(0), .f2 = v4 });
}
static inline S_26_Sample f__corner_noise(S_26_Vec v0, S_26_Vec v1, uint64_t v2, S_26_Domain v3, uint8_t v4) {
uint64_t v5;
S_26_Vec v6;
int64_t t2921 = v0.f0;
int64_t t2922 = v3.f1.f0;
int64_t t2923 = f__wrap(t2921, t2922);
int64_t t2924 = v0.f1;
int64_t t2925 = v3.f1.f1;
int64_t t2926 = f__wrap(t2924, t2925);
int64_t t2927 = v0.f2;
int64_t t2928 = v3.f1.f2;
int64_t t2929 = f__wrap(t2927, t2928);
uint64_t t2930 = f__hash(t2923, t2926, t2929, v2);
v5 = t2930;
if ((!v4)) {
S_26_Sample t2931 = (S_26_Sample){ .f0 = (((int64_t)(v5 >> (47 & 63))) - INT64_C(65536)), .f1 = ((S_26_Vec){ .f0 = INT64_C(0), .f1 = INT64_C(0), .f2 = INT64_C(0) }) };
return t2931;
}
uint8_t t2932 = v3.f0;
S_26_Vec t2933 = f__gradient(v5, t2932);
v6 = t2933;
int64_t t2934 = v6.f0;
int64_t t2935 = v1.f0;
int64_t t2936 = v6.f1;
int64_t t2937 = v1.f1;
int64_t t2938 = v6.f2;
int64_t t2939 = v1.f2;
int64_t t2940 = (((t2934 * t2935) + (t2936 * t2937)) + (t2938 * t2939));
int64_t t2941 = INT64_C(65536);
return ((S_26_Sample){ .f0 = (t2940 / t2941), .f1 = v6 });
}
static inline S_26_Sample f__between(S_26_Sample v0, S_26_Sample v1, int64_t v2) {
S_26_Vec v3;
int64_t t2942 = v0.f1.f0;
int64_t t2943 = v1.f1.f0;
int64_t t2944 = f__lerp(t2942, t2943, v2);
int64_t t2945 = v0.f1.f1;
int64_t t2946 = v1.f1.f1;
int64_t t2947 = f__lerp(t2945, t2946, v2);
int64_t t2948 = v0.f1.f2;
int64_t t2949 = v1.f1.f2;
int64_t t2950 = f__lerp(t2948, t2949, v2);
v3 = ((S_26_Vec){ .f0 = t2944, .f1 = t2947, .f2 = t2950 });
int64_t t2951 = v0.f0;
int64_t t2952 = v1.f0;
int64_t t2953 = f__lerp(t2951, t2952, v2);
return ((S_26_Sample){ .f0 = t2953, .f1 = v3 });
}
static inline S_26_Sample f__layer(S_26_Vec v0, S_26_Vec v1, S_26_Vec v2, S_26_Vec v3, uint64_t v4, S_26_Domain v5, uint8_t v6) {
S_26_Vec v7;
S_26_Vec v8;
S_26_Sample v9;
S_26_Sample v10;
S_26_Sample v11;
S_26_Sample v12;
S_26_Sample v13;
S_26_Sample v14;
S_26_Sample v15;
int64_t t2954 = v0.f0;
int64_t t2955 = v0.f1;
int64_t t2956 = v0.f2;
v7 = ((S_26_Vec){ .f0 = (t2954 + INT64_C(1)), .f1 = t2955, .f2 = t2956 });
int64_t t2957 = v1.f0;
int64_t t2958 = v1.f1;
int64_t t2959 = v1.f2;
v8 = ((S_26_Vec){ .f0 = (t2957 - INT64_C(65536)), .f1 = t2958, .f2 = t2959 });
S_26_Sample t2960 = f__corner_noise(v0, v1, v4, v5, v6);
v9 = t2960;
S_26_Sample t2961 = f__corner_noise(v7, v8, v4, v5, v6);
v10 = t2961;
int64_t t2962 = v2.f0;
S_26_Sample t2963 = f__between(v9, v10, t2962);
v11 = t2963;
int64_t t2964 = v11.f1.f0;
int64_t t2965 = v10.f0;
int64_t t2966 = v9.f0;
int64_t t2967 = v3.f0;
int64_t t2968 = ((t2965 - t2966) * t2967);
int64_t t2969 = INT64_C(65536);
v11.f1.f0 = (t2964 + (t2968 / t2969));
int64_t t2970 = v0.f0;
int64_t t2971 = v0.f1;
int64_t t2972 = v0.f2;
int64_t t2973 = v1.f0;
int64_t t2974 = v1.f1;
int64_t t2975 = v1.f2;
S_26_Sample t2976 = f__corner_noise(((S_26_Vec){ .f0 = t2970, .f1 = (t2971 + INT64_C(1)), .f2 = t2972 }), ((S_26_Vec){ .f0 = t2973, .f1 = (t2974 - INT64_C(65536)), .f2 = t2975 }), v4, v5, v6);
v12 = t2976;
int64_t t2977 = v0.f0;
int64_t t2978 = v0.f1;
int64_t t2979 = v0.f2;
int64_t t2980 = v1.f0;
int64_t t2981 = v1.f1;
int64_t t2982 = v1.f2;
S_26_Sample t2983 = f__corner_noise(((S_26_Vec){ .f0 = (t2977 + INT64_C(1)), .f1 = (t2978 + INT64_C(1)), .f2 = t2979 }), ((S_26_Vec){ .f0 = (t2980 - INT64_C(65536)), .f1 = (t2981 - INT64_C(65536)), .f2 = t2982 }), v4, v5, v6);
v13 = t2983;
int64_t t2984 = v2.f0;
S_26_Sample t2985 = f__between(v12, v13, t2984);
v14 = t2985;
int64_t t2986 = v14.f1.f0;
int64_t t2987 = v13.f0;
int64_t t2988 = v12.f0;
int64_t t2989 = v3.f0;
int64_t t2990 = ((t2987 - t2988) * t2989);
int64_t t2991 = INT64_C(65536);
v14.f1.f0 = (t2986 + (t2990 / t2991));
int64_t t2992 = v2.f1;
S_26_Sample t2993 = f__between(v11, v14, t2992);
v15 = t2993;
int64_t t2994 = v15.f1.f1;
int64_t t2995 = v14.f0;
int64_t t2996 = v11.f0;
int64_t t2997 = v3.f1;
int64_t t2998 = ((t2995 - t2996) * t2997);
int64_t t2999 = INT64_C(65536);
v15.f1.f1 = (t2994 + (t2998 / t2999));
return v15;
}
static inline int64_t f__steep(int64_t v0) {
int64_t t3000 = ((INT64_C(6) * v0) * (INT64_C(65536) - v0));
int64_t t3001 = INT64_C(65536);
return (t3000 / t3001);
}
static E2 f__lattice(S_26_Vec v0, uint64_t v1, S_26_Domain v2, uint8_t v3) {
S_26_Vec v4;
S_26_Vec v5;
S_26_Vec v6;
S_26_Vec v7;
S_26_Sample v8;
S_26_Sample v9;
S_26_Sample v10;
uint8_t t3002 = f__valid(v0, v2);
if ((!t3002)) {
return ((E2){ .tag = 1 });
}
int64_t t3003 = v0.f0;
int64_t t3004 = f__floor(t3003);
int64_t t3005 = v0.f1;
int64_t t3006 = f__floor(t3005);
v4 = ((S_26_Vec){ .f0 = t3004, .f1 = t3006, .f2 = INT64_C(0) });
int64_t t3007 = v0.f0;
int64_t t3008 = v4.f0;
int64_t t3009 = v0.f1;
int64_t t3010 = v4.f1;
v5 = ((S_26_Vec){ .f0 = (t3007 - (t3008 * INT64_C(65536))), .f1 = (t3009 - (t3010 * INT64_C(65536))), .f2 = INT64_C(0) });
uint8_t t3011 = v2.f0;
if ((!t3011)) {
int64_t t3012 = v0.f2;
int64_t t3013 = f__floor(t3012);
v4.f2 = t3013;
int64_t t3014 = v0.f2;
int64_t t3015 = v4.f2;
v5.f2 = (t3014 - (t3015 * INT64_C(65536)));
}
int64_t t3016 = v5.f0;
int64_t t3017 = f__fade(t3016);
int64_t t3018 = v5.f1;
int64_t t3019 = f__fade(t3018);
int64_t t3020 = v5.f2;
int64_t t3021 = f__fade(t3020);
v6 = ((S_26_Vec){ .f0 = t3017, .f1 = t3019, .f2 = t3021 });
int64_t t3022 = v5.f0;
int64_t t3023 = f__steep(t3022);
int64_t t3024 = v5.f1;
int64_t t3025 = f__steep(t3024);
int64_t t3026 = v5.f2;
int64_t t3027 = f__steep(t3026);
v7 = ((S_26_Vec){ .f0 = t3023, .f1 = t3025, .f2 = t3027 });
S_26_Sample t3028 = f__layer(v4, v5, v6, v7, v1, v2, v3);
v8 = t3028;
uint8_t t3029 = v2.f0;
if (t3029) {
return ((E2){ .tag = 0, .v0_0 = v8 });
}
int64_t t3030 = v4.f2;
v4.f2 = (t3030 + INT64_C(1));
int64_t t3031 = v5.f2;
v5.f2 = (t3031 - INT64_C(65536));
S_26_Sample t3032 = f__layer(v4, v5, v6, v7, v1, v2, v3);
v9 = t3032;
int64_t t3033 = v6.f2;
S_26_Sample t3034 = f__between(v8, v9, t3033);
v10 = t3034;
int64_t t3035 = v10.f1.f2;
int64_t t3036 = v9.f0;
int64_t t3037 = v8.f0;
int64_t t3038 = v7.f2;
int64_t t3039 = ((t3036 - t3037) * t3038);
int64_t t3040 = INT64_C(65536);
v10.f1.f2 = (t3035 + (t3039 / t3040));
return ((E2){ .tag = 0, .v0_0 = v10 });
}
static E2 f_value(S_26_Vec v0, uint64_t v1, S_26_Domain v2) {
E2 t3041 = f__lattice(v0, v1, v2, 0);
return t3041;
}
static E2 f_gradient(S_26_Vec v0, uint64_t v1, S_26_Domain v2) {
E2 t3042 = f__lattice(v0, v1, v2, 1);
return t3042;
}
static inline S_26_Sample f__simplex(S_26_Vec v0, uint64_t v1, S_26_Domain v2) {
S_26_Vec v3;
S_26_Vec v4;
int32_t v5;
int64_t v6;
int64_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int64_t v11;
S_26_Sample v12;
int32_t v13;
int64_t v14;
int64_t v15;
int64_t v16;
int64_t v17;
int64_t v18;
int64_t v19;
int64_t v20;
int64_t v21;
uint64_t v22;
S_26_Vec v23;
int64_t v24;
int64_t v25;
int64_t v26;
int64_t v27;
int64_t v28;
int64_t v29;
int64_t t3043 = v0.f0;
int64_t t3044 = f__floor(t3043);
int64_t t3045 = v0.f1;
int64_t t3046 = f__floor(t3045);
v3 = ((S_26_Vec){ .f0 = t3044, .f1 = t3046, .f2 = INT64_C(0) });
int64_t t3047 = v0.f0;
int64_t t3048 = v3.f0;
int64_t t3049 = v0.f1;
int64_t t3050 = v3.f1;
v4 = ((S_26_Vec){ .f0 = (t3047 - (t3048 * INT64_C(65536))), .f1 = (t3049 - (t3050 * INT64_C(65536))), .f2 = INT64_C(0) });
v5 = 3;
v6 = INT64_C(23988);
v7 = INT64_C(113512);
uint8_t t3051 = v2.f0;
if ((!t3051)) {
int64_t t3052 = v0.f2;
int64_t t3053 = f__floor(t3052);
v3.f2 = t3053;
int64_t t3054 = v0.f2;
int64_t t3055 = v3.f2;
v4.f2 = (t3054 - (t3055 * INT64_C(65536)));
v5 = 4;
v6 = INT64_C(1);
v7 = INT64_C(6);
}
int64_t t3056 = v4.f1;
int64_t t3057 = v4.f0;
int64_t t3058 = v4.f2;
int64_t t3059 = v4.f0;
int32_t t3060; if (__builtin_expect(__builtin_add_overflow(((int32_t)((t3056 > t3057))), ((int32_t)((t3058 > t3059))), &t3060), 0)) tn_panic(217, 452985047, 0, 0);
v8 = t3060;
int64_t t3061 = v4.f0;
int64_t t3062 = v4.f1;
int64_t t3063 = v4.f2;
int64_t t3064 = v4.f1;
int32_t t3065; if (__builtin_expect(__builtin_add_overflow(((int32_t)((t3061 >= t3062))), ((int32_t)((t3063 > t3064))), &t3065), 0)) tn_panic(217, 452985048, 0, 0);
v9 = t3065;
int64_t t3066 = v4.f0;
int64_t t3067 = v4.f2;
int64_t t3068 = v4.f1;
int64_t t3069 = v4.f2;
int32_t t3070; if (__builtin_expect(__builtin_add_overflow(((int32_t)((t3066 >= t3067))), ((int32_t)((t3068 >= t3069))), &t3070), 0)) tn_panic(217, 452985049, 0, 0);
v10 = t3070;
int64_t t3071 = v4.f0;
int64_t t3072 = v4.f1;
int64_t t3073 = v4.f2;
v11 = ((t3071 + t3072) + t3073);
v12 = ((S_26_Sample){ .f0 = INT64_C(0), .f1 = ((S_26_Vec){ .f0 = INT64_C(0), .f1 = INT64_C(0), .f2 = INT64_C(0) }) });
int32_t t3074 = v5;
{
for (v13 = 0; v13 < t3074; v13++) { 
int64_t t3076 = ((v11 - (((int64_t)v13) * INT64_C(65536))) * v6);
v14 = (t3076 / v7);
v15 = ((int64_t)((v13 > v8)));
v16 = ((int64_t)((v13 > v9)));
v17 = INT64_C(0);
int64_t t3077 = v4.f0;
v18 = ((t3077 - (v15 * INT64_C(65536))) - v14);
int64_t t3078 = v4.f1;
v19 = ((t3078 - (v16 * INT64_C(65536))) - v14);
v20 = INT64_C(0);
uint8_t t3079 = v2.f0;
if ((!t3079)) {
v17 = ((int64_t)((v13 > v10)));
int64_t t3080 = v4.f2;
v20 = ((t3080 - (v17 * INT64_C(65536))) - v14);
}
v21 = (((v18 * v18) + (v19 * v19)) + (v20 * v20));
if ((v21 >= INT64_C(2146959360))) {
continue;
}
int64_t t3081 = v3.f0;
int64_t t3082 = v2.f1.f0;
int64_t t3083 = f__wrap((t3081 + v15), t3082);
int64_t t3084 = v3.f1;
int64_t t3085 = v2.f1.f1;
int64_t t3086 = f__wrap((t3084 + v16), t3085);
int64_t t3087 = v3.f2;
int64_t t3088 = v2.f1.f2;
int64_t t3089 = f__wrap((t3087 + v17), t3088);
uint64_t t3090 = f__hash(t3083, t3086, t3089, v1);
v22 = t3090;
uint8_t t3091 = v2.f0;
S_26_Vec t3092 = f__gradient(v22, t3091);
v23 = t3092;
int64_t t3093 = v23.f0;
int64_t t3094 = v23.f1;
int64_t t3095 = v23.f2;
v24 = (((t3093 * v18) + (t3094 * v19)) + (t3095 * v20));
int64_t t3096 = (INT64_C(2146959360) - v21);
int64_t t3097 = INT64_C(4);
v25 = (t3096 / t3097);
int64_t t3098 = (v25 * v25);
int64_t t3099 = INT64_C(1073741824);
v26 = (t3098 / t3099);
int64_t t3100 = (v26 * v25);
int64_t t3101 = INT64_C(1073741824);
v27 = (t3100 / t3101);
int64_t t3102 = (v27 * v25);
int64_t t3103 = INT64_C(1073741824);
v28 = (t3102 / t3103);
int64_t t3104 = v12.f0;
int64_t t3105 = (v28 * v24);
int64_t t3106 = INT64_C(4294967296);
v12.f0 = (t3104 + (t3105 / t3106));
int64_t t3107 = v12.f1.f0;
int64_t t3108 = v23.f0;
int64_t t3109 = (v28 * t3108);
int64_t t3110 = INT64_C(65536);
int64_t t3111 = (v24 * v18);
int64_t t3112 = INT64_C(65536);
int64_t t3113 = (v27 * (t3111 / t3112));
int64_t t3114 = INT64_C(4294967296);
v12.f1.f0 = (t3107 + ((t3109 / t3110) - (INT64_C(8) * (t3113 / t3114))));
int64_t t3115 = v12.f1.f1;
int64_t t3116 = v23.f1;
int64_t t3117 = (v28 * t3116);
int64_t t3118 = INT64_C(65536);
int64_t t3119 = (v24 * v19);
int64_t t3120 = INT64_C(65536);
int64_t t3121 = (v27 * (t3119 / t3120));
int64_t t3122 = INT64_C(4294967296);
v12.f1.f1 = (t3115 + ((t3117 / t3118) - (INT64_C(8) * (t3121 / t3122))));
int64_t t3123 = v12.f1.f2;
int64_t t3124 = v23.f2;
int64_t t3125 = (v28 * t3124);
int64_t t3126 = INT64_C(65536);
int64_t t3127 = (v24 * v20);
int64_t t3128 = INT64_C(65536);
int64_t t3129 = (v27 * (t3127 / t3128));
int64_t t3130 = INT64_C(4294967296);
v12.f1.f2 = (t3123 + ((t3125 / t3126) - (INT64_C(8) * (t3129 / t3130))));
}

}

int64_t t3131 = INT64_C(1073741824);
int64_t t3132 = INT64_C(65536);
v29 = (t3131 / t3132);
int64_t t3133 = v12.f0;
int64_t t3134 = (t3133 * INT64_C(48));
v12.f0 = (t3134 / v29);
int64_t t3135 = v12.f1.f0;
int64_t t3136 = (t3135 * INT64_C(48));
int64_t t3137 = v12.f1.f1;
int64_t t3138 = (t3137 * INT64_C(48));
int64_t t3139 = v12.f1.f2;
int64_t t3140 = (t3139 * INT64_C(48));
v12.f1 = ((S_26_Vec){ .f0 = (t3136 / v29), .f1 = (t3138 / v29), .f2 = (t3140 / v29) });
return v12;
}
static inline uint8_t f__endless(S_26_Domain v0) {
int64_t t3141 = v0.f1.f0;
uint8_t t3142 = (t3141 == INT64_C(0));
if (t3142) {
int64_t t3143 = v0.f1.f1;
t3142 = (t3143 == INT64_C(0));
}
uint8_t t3144 = t3142;
if (t3144) {
uint8_t t3145 = v0.f0;
uint8_t t3146 = t3145;
if (!t3146) {
int64_t t3147 = v0.f1.f2;
t3146 = (t3147 == INT64_C(0));
}
t3144 = t3146;
}
return t3144;
}
static E2 f_simplex(S_26_Vec v0, uint64_t v1, S_26_Domain v2) {
int64_t v3;
int64_t v4;
uint8_t t3148 = f__valid(v0, v2);
uint8_t t3149 = (!t3148);
if (!t3149) {
uint8_t t3150 = f__endless(v2);
t3149 = (!t3150);
}
if (t3149) {
return ((E2){ .tag = 1 });
}
v3 = INT64_C(0);
uint8_t t3151 = v2.f0;
if (t3151) {
int64_t t3152 = v0.f0;
int64_t t3153 = v0.f1;
int64_t t3154 = f__floor(((t3152 + t3153) * INT64_C(23988)));
v3 = t3154;
} else {
int64_t t3155 = v0.f0;
int64_t t3156 = v0.f1;
int64_t t3157 = v0.f2;
v4 = ((t3155 + t3156) + t3157);
int64_t t3158 = INT64_C(3);
int64_t t3159 = INT64_C(3);
v3 = ((v4 / t3158) - ((int64_t)(((v4 % t3159) < INT64_C(0)))));
}
int64_t t3160 = v0.f0;
int64_t t3161 = v0.f1;
int64_t t3162 = v0.f2;
S_26_Sample t3163 = f__simplex(((S_26_Vec){ .f0 = (t3160 + v3), .f1 = (t3161 + v3), .f2 = (t3162 + v3) }), v1, v2);
return ((E2){ .tag = 0, .v0_0 = t3163 });
}
static E2 f_simplex_skewed(S_26_Vec v0, uint64_t v1, S_26_Domain v2) {
S_26_Sample v3;
S_26_Vec v4;
int64_t v5;
int64_t v6;
uint8_t t3164 = f__valid(v0, v2);
if ((!t3164)) {
return ((E2){ .tag = 1 });
}
S_26_Sample t3165 = f__simplex(v0, v1, v2);
v3 = t3165;
S_26_Vec t3166 = v3.f1;
v4 = t3166;
uint8_t t3167 = v2.f0;
if (t3167) {
int64_t t3168 = v4.f0;
int64_t t3169 = v4.f1;
int64_t t3170 = ((t3168 + t3169) * INT64_C(23988));
int64_t t3171 = INT64_C(113512);
v5 = (t3170 / t3171);
int64_t t3172 = v4.f0;
int64_t t3173 = v4.f1;
v3.f1 = ((S_26_Vec){ .f0 = (t3172 - v5), .f1 = (t3173 - v5), .f2 = INT64_C(0) });
} else {
int64_t t3174 = v4.f0;
int64_t t3175 = v4.f1;
int64_t t3176 = v4.f2;
int64_t t3177 = ((t3174 + t3175) + t3176);
int64_t t3178 = INT64_C(6);
v6 = (t3177 / t3178);
int64_t t3179 = v4.f0;
int64_t t3180 = v4.f1;
int64_t t3181 = v4.f2;
v3.f1 = ((S_26_Vec){ .f0 = (t3179 - v6), .f1 = (t3180 - v6), .f2 = (t3181 - v6) });
}
return ((E2){ .tag = 0, .v0_0 = v3 });
}
static E3 f_cellular(S_26_Vec v0, uint64_t v1, S_26_Domain v2) {
int64_t v3;
int64_t v4;
int64_t v5;
int32_t v6;
int64_t v7;
int64_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
uint64_t v12;
int64_t v13;
int64_t v14;
int64_t v15;
int64_t v16;
uint8_t t3182 = f__valid(v0, v2);
if ((!t3182)) {
return ((E3){ .tag = 1 });
}
int64_t t3183 = v0.f0;
int64_t t3184 = f__floor(t3183);
v3 = t3184;
int64_t t3185 = v0.f1;
int64_t t3186 = f__floor(t3185);
v4 = t3186;
v5 = INT64_C(0);
v6 = 0;
uint8_t t3187 = v2.f0;
if ((!t3187)) {
int64_t t3188 = v0.f2;
int64_t t3189 = f__floor(t3188);
v5 = t3189;
v6 = 3;
}
v7 = INT64_C(9223372036854775807);
v8 = v7;
int32_t t3190 = (-3);
{
for (v9 = t3190; v9 < 4; v9++) { 
int32_t t3192 = (-3);
{
for (v10 = t3192; v10 < 4; v10++) { 
int32_t t3194 = (v6 + 1);
int32_t t3195 = (- v6);
{
for (v11 = t3195; v11 < t3194; v11++) { 
int64_t t3197 = v2.f1.f0;
int64_t t3198 = f__wrap((v3 + ((int64_t)v9)), t3197);
int64_t t3199 = v2.f1.f1;
int64_t t3200 = f__wrap((v4 + ((int64_t)v10)), t3199);
int64_t t3201 = v2.f1.f2;
int64_t t3202 = f__wrap((v5 + ((int64_t)v11)), t3201);
uint64_t t3203 = f__hash(t3198, t3200, t3202, v1);
v12 = t3203;
int64_t t3204 = v0.f0;
v13 = ((((v3 + ((int64_t)v9)) * INT64_C(65536)) + ((int64_t)(v12 & UINT64_C(65535)))) - t3204);
int64_t t3205 = v0.f1;
v14 = ((((v4 + ((int64_t)v10)) * INT64_C(65536)) + ((int64_t)((v12 >> (16 & 63)) & UINT64_C(65535)))) - t3205);
v15 = ((v13 * v13) + (v14 * v14));
uint8_t t3206 = v2.f0;
if ((!t3206)) {
int64_t t3207 = v0.f2;
v16 = ((((v5 + ((int64_t)v11)) * INT64_C(65536)) + ((int64_t)((v12 >> (32 & 63)) & UINT64_C(65535)))) - t3207);
v15 = (v15 + (v16 * v16));
}
if ((v15 < v7)) {
v8 = v7;
v7 = v15;
} else {
if ((v15 < v8)) {
v8 = v15;
}
}
}

}

}

}

}

}

return ((E3){ .tag = 0, .v0_0 = ((S_26_Cells){ .f0 = v7, .f1 = v8 }) });
}
static inline S_26_Sample f__times(S_26_Sample v0, int64_t v1) {
int64_t t3208 = v0.f0;
int64_t t3209 = v0.f1.f0;
int64_t t3210 = v0.f1.f1;
int64_t t3211 = v0.f1.f2;
return ((S_26_Sample){ .f0 = (t3208 * v1), .f1 = ((S_26_Vec){ .f0 = (t3209 * v1), .f1 = (t3210 * v1), .f2 = (t3211 * v1) }) });
}
static inline S_26_Sample f__shaped(S_26_Sample v0, uint8_t v1) {
S_26_Sample v2;
if ((v1 == 0)) {
return v0;
}
int64_t t3212 = v0.f0;
int64_t t3213 = v0.f0;
S_26_Sample t3214 = f__times(v0, (((int64_t)((t3212 > INT64_C(0)))) - ((int64_t)((t3213 < INT64_C(0))))));
v2 = t3214;
if ((v1 == 3)) {
S_26_Sample t3215 = f__times(v2, INT64_C(2));
v2 = t3215;
int64_t t3216 = v2.f0;
v2.f0 = (t3216 - INT64_C(65536));
}
if ((v1 == 2)) {
int64_t t3217 = v2.f0;
if ((t3217 >= INT64_C(65536))) {
S_26_Sample t3218 = f__times(v2, INT64_C(0));
return t3218;
}
S_26_Sample t3219 = f__times(v2, INT64_C(-1));
v2 = t3219;
int64_t t3220 = v2.f0;
v2.f0 = (t3220 + INT64_C(65536));
}
return v2;
}
static E2 f_fractal(S_26_Vec v0, uint64_t v1, S_26_Domain v2, S_26_Fractal v3) {
int64_t v4;
S_26_Vec v5;
S_26_Domain v6;
S_26_Sample v7;
int64_t v8;
int64_t v9;
int64_t v10;
int32_t v11;
uint64_t v12;
S_26_Sample v13;
S_26_Sample v14;
S_26_Sample v15;
S_26_Sample v16;
S_26_Sample v17;
S_26_Vec v18;
uint8_t t3221 = f__valid(v0, v2);
uint8_t t3222 = (!t3221);
if (!t3222) {
int32_t t3223 = v3.f0;
t3222 = (t3223 < 1);
}
uint8_t t3224 = t3222;
if (!t3224) {
int32_t t3225 = v3.f0;
t3224 = (t3225 > 16);
}
uint8_t t3226 = t3224;
if (!t3226) {
int32_t t3227 = v3.f1;
t3226 = (t3227 < 1);
}
uint8_t t3228 = t3226;
if (!t3228) {
int32_t t3229 = v3.f1;
t3228 = (t3229 > 8);
}
uint8_t t3230 = t3228;
if (!t3230) {
int64_t t3231 = v3.f2;
t3230 = (t3231 < INT64_C(0));
}
uint8_t t3232 = t3230;
if (!t3232) {
int64_t t3233 = v3.f2;
t3232 = (t3233 > INT64_C(65536));
}
if (t3232) {
return ((E2){ .tag = 1 });
}
uint8_t t3234 = v3.f3;
uint8_t t3235 = (t3234 == 2);
if (t3235) {
uint8_t t3236 = f__endless(v2);
t3235 = (!t3236);
}
if (t3235) {
return ((E2){ .tag = 1 });
}
int32_t t3237 = v3.f1;
v4 = ((int64_t)((int64_t)t3237));
v5 = v0;
uint8_t t3238 = v2.f0;
if (t3238) {
v5.f2 = INT64_C(0);
}
v6 = v2;
v7 = ((S_26_Sample){ .f0 = INT64_C(0), .f1 = ((S_26_Vec){ .f0 = INT64_C(0), .f1 = INT64_C(0), .f2 = INT64_C(0) }) });
v8 = INT64_C(0);
v9 = INT64_C(65536);
v10 = INT64_C(1);
int32_t t3239 = v3.f0;
int32_t t3240 = t3239;
{
for (v11 = 0; v11 < t3240; v11++) { 
if ((v11 > 0)) {
int64_t t3242 = INT64_C(65536);
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 452985182, 0, 0);
if ((v10 > (t3242 / v4))) {
return ((E2){ .tag = 1 });
}
v10 = (v10 * v4);
int64_t t3243 = v5.f0;
int64_t t3244 = v5.f1;
int64_t t3245 = v5.f2;
v5 = ((S_26_Vec){ .f0 = (t3243 * v4), .f1 = (t3244 * v4), .f2 = (t3245 * v4) });
int64_t t3246 = v6.f1.f0;
int64_t t3247 = v6.f1.f1;
int64_t t3248 = v6.f1.f2;
v6.f1 = ((S_26_Vec){ .f0 = (t3246 * v4), .f1 = (t3247 * v4), .f2 = (t3248 * v4) });
int64_t t3249 = v3.f2;
int64_t t3250 = (v9 * t3249);
int64_t t3251 = INT64_C(65536);
v9 = (t3250 / t3251);
}
v12 = v1;
if ((v11 > 0)) {
uint64_t t3252 = f__derive(v1, UINT64_C(5642809480111866445), ((uint64_t)((int64_t)v11)));
v12 = t3252;
}
S_26_Sample t3253;
uint8_t t3254 = v3.f3;
uint8_t t3255 = t3254;
switch (t3255) {
case INT64_C(0):
{
S_26_Sample t3256;
E2 t3257 = f_value(v5, v12, v6);
E2 t3258 = t3257;
switch (t3258.tag) {
case INT64_C(0):
{
v13 = t3258.v0_0;
t3256 = v13;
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
t3253 = t3256;
break;
}
case INT64_C(1):
{
S_26_Sample t3259;
E2 t3260 = f_gradient(v5, v12, v6);
E2 t3261 = t3260;
switch (t3261.tag) {
case INT64_C(0):
{
v14 = t3261.v0_0;
t3259 = v14;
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
t3253 = t3259;
break;
}
case INT64_C(2):
{
S_26_Sample t3262;
E2 t3263 = f_simplex(v5, v12, v6);
E2 t3264 = t3263;
switch (t3264.tag) {
case INT64_C(0):
{
v15 = t3264.v0_0;
t3262 = v15;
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
t3253 = t3262;
break;
}
default: __builtin_unreachable();
}
v16 = t3253;
uint8_t t3265 = v3.f4;
S_26_Sample t3266 = f__shaped(v16, t3265);
v17 = t3266;
int64_t t3267 = v7.f0;
int64_t t3268 = v17.f0;
v7.f0 = (t3267 + (t3268 * v9));
int64_t t3269 = v7.f1.f0;
int64_t t3270 = v17.f1.f0;
v7.f1.f0 = (t3269 + ((t3270 * v10) * v9));
int64_t t3271 = v7.f1.f1;
int64_t t3272 = v17.f1.f1;
v7.f1.f1 = (t3271 + ((t3272 * v10) * v9));
int64_t t3273 = v7.f1.f2;
int64_t t3274 = v17.f1.f2;
v7.f1.f2 = (t3273 + ((t3274 * v10) * v9));
v8 = (v8 + v9);
}

}

int64_t t3275 = v7.f1.f0;
if (__builtin_expect(v8 == 0, 0)) tn_panic(2, 452985202, 0, 0);
if (__builtin_expect(v8 == -1 && t3275 == INT64_MIN, 0)) tn_panic(3, 452985202, 0, 0);
int64_t t3276 = v7.f1.f1;
if (__builtin_expect(v8 == 0, 0)) tn_panic(2, 452985202, 0, 0);
if (__builtin_expect(v8 == -1 && t3276 == INT64_MIN, 0)) tn_panic(3, 452985202, 0, 0);
int64_t t3277 = v7.f1.f2;
if (__builtin_expect(v8 == 0, 0)) tn_panic(2, 452985202, 0, 0);
if (__builtin_expect(v8 == -1 && t3277 == INT64_MIN, 0)) tn_panic(3, 452985202, 0, 0);
v18 = ((S_26_Vec){ .f0 = (t3275 / v8), .f1 = (t3276 / v8), .f2 = (t3277 / v8) });
int64_t t3278 = v7.f0;
if (__builtin_expect(v8 == 0, 0)) tn_panic(2, 452985203, 0, 0);
if (__builtin_expect(v8 == -1 && t3278 == INT64_MIN, 0)) tn_panic(3, 452985203, 0, 0);
return ((E2){ .tag = 0, .v0_0 = ((S_26_Sample){ .f0 = (t3278 / v8), .f1 = v18 }) });
}
static tn_enum * f_vector(S_26_Vec v0, uint64_t v1, S_26_Domain v2, S_26_Fractal v3) {
S_26_Sample v4;
S_26_Sample v5;
S_26_Sample v6;
S_26_Sample v7;
S_26_Sample v8;
S_26_Sample t3279;
uint64_t t3280 = f__derive(v1, UINT64_C(5642809480112915779), UINT64_C(0));
E2 t3281 = f_fractal(v0, t3280, v2, v3);
E2 t3282 = t3281;
switch (t3282.tag) {
case INT64_C(0):
{
v4 = t3282.v0_0;
t3279 = v4;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t3279;
S_26_Sample t3283;
uint64_t t3284 = f__derive(v1, UINT64_C(5642809480112915779), UINT64_C(1));
E2 t3285 = f_fractal(v0, t3284, v2, v3);
E2 t3286 = t3285;
switch (t3286.tag) {
case INT64_C(0):
{
v6 = t3286.v0_0;
t3283 = v6;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v7 = t3283;
uint8_t t3287 = v2.f0;
if (t3287) {
S_26_Sample t3288 = f__times(v5, INT64_C(0));
tn_enum * t3289 = tn_alloc(sizeof(V4_0));
t3289->tag = 0;
((V4_0 *)t3289)->f0 = ((S_26_Samples){ .f0 = v5, .f1 = v7, .f2 = t3288 });
return t3289;
}
S_26_Sample t3290;
uint64_t t3291 = f__derive(v1, UINT64_C(5642809480112915779), UINT64_C(2));
E2 t3292 = f_fractal(v0, t3291, v2, v3);
E2 t3293 = t3292;
switch (t3293.tag) {
case INT64_C(0):
{
v8 = t3293.v0_0;
t3290 = v8;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_enum * t3294 = tn_alloc(sizeof(V4_0));
t3294->tag = 0;
((V4_0 *)t3294)->f0 = ((S_26_Samples){ .f0 = v5, .f1 = v7, .f2 = t3290 });
return t3294;
}
static inline E5 f__product(int64_t v0, int64_t v1) {
int64_t v2;
v2 = INT64_C(274877906944);
uint8_t t3295 = (v0 < (- v2));
if (!t3295) {
t3295 = (v0 > v2);
}
uint8_t t3296 = t3295;
if (!t3296) {
t3296 = (v1 < (- v2));
}
uint8_t t3297 = t3296;
if (!t3297) {
t3297 = (v1 > v2);
}
if (t3297) {
return ((E5){ .tag = 1 });
}
int64_t t3298 = INT64_C(65536);
int64_t t3299 = INT64_C(65536);
int64_t t3300 = ((v0 % t3299) * v1);
int64_t t3301 = INT64_C(65536);
return ((E5){ .tag = 0, .v0_0 = (((v0 / t3298) * v1) + (t3300 / t3301)) });
}
static E6 f__scaled(S_26_Vec v0, int64_t v1) {
int64_t v2;
int64_t v3;
int64_t v4;
int64_t t3302;
int64_t t3303 = v0.f0;
E5 t3304 = f__product(t3303, v1);
E5 t3305 = t3304;
switch (t3305.tag) {
case INT64_C(0):
{
v2 = t3305.v0_0;
t3302 = v2;
break;
}
case INT64_C(1):
{
return ((E6){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
int64_t t3306;
int64_t t3307 = v0.f1;
E5 t3308 = f__product(t3307, v1);
E5 t3309 = t3308;
switch (t3309.tag) {
case INT64_C(0):
{
v3 = t3309.v0_0;
t3306 = v3;
break;
}
case INT64_C(1):
{
return ((E6){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
int64_t t3310;
int64_t t3311 = v0.f2;
E5 t3312 = f__product(t3311, v1);
E5 t3313 = t3312;
switch (t3313.tag) {
case INT64_C(0):
{
v4 = t3313.v0_0;
t3310 = v4;
break;
}
case INT64_C(1):
{
return ((E6){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
return ((E6){ .tag = 0, .v0_0 = ((S_26_Vec){ .f0 = t3302, .f1 = t3306, .f2 = t3310 }) });
}
static E2 f_warp(S_26_Vec v0, uint64_t v1, S_26_Domain v2, S_26_Warp v3) {
S_26_Samples v4;
S_26_Samples v5;
int64_t v6;
int64_t v7;
int64_t v8;
int64_t v9;
S_26_Vec v10;
S_26_Vec v11;
S_26_Vec v12;
S_26_Vec v13;
S_26_Vec v14;
S_26_Vec v15;
S_26_Sample v16;
S_26_Sample v17;
S_26_Vec v18;
S_26_Vec v19;
S_26_Vec v20;
S_26_Vec v21;
S_26_Vec v22;
S_26_Vec v23;
uint8_t t3314 = f__valid(v0, v2);
uint8_t t3315 = (!t3314);
if (!t3315) {
int64_t t3316 = v3.f2;
t3315 = (t3316 < (INT64_C(-8) * INT64_C(65536)));
}
uint8_t t3317 = t3315;
if (!t3317) {
int64_t t3318 = v3.f2;
t3317 = (t3318 > (INT64_C(8) * INT64_C(65536)));
}
if (t3317) {
return ((E2){ .tag = 1 });
}
int64_t t3319 = v3.f2;
if ((t3319 == INT64_C(0))) {
S_26_Fractal t3320 = v3.f0;
E2 t3321 = f_fractal(v0, v1, v2, t3320);
return t3321;
}
S_26_Samples t3322;
uint64_t t3323 = f__derive(v1, UINT64_C(5642809480112980306), UINT64_C(0));
S_26_Fractal t3324 = v3.f1;
tn_enum * t3325 = f_vector(v0, t3323, v2, t3324);
tn_enum * t3326 = t3325;
switch (t3326->tag) {
case INT64_C(0):
{
v4 = ((V4_0 *)t3326)->f0;
t3322 = v4;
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
v5 = t3322;
v6 = (INT64_C(8) * INT64_C(65536));
int64_t t3327 = v5.f0.f0;
int64_t t3328 = t3327 < 0 ? -t3327 : t3327;
uint8_t t3329 = (t3328 > v6);
if (!t3329) {
int64_t t3330 = v5.f1.f0;
int64_t t3331 = t3330 < 0 ? -t3330 : t3330;
t3329 = (t3331 > v6);
}
uint8_t t3332 = t3329;
if (!t3332) {
int64_t t3333 = v5.f2.f0;
int64_t t3334 = t3333 < 0 ? -t3333 : t3333;
t3332 = (t3334 > v6);
}
if (t3332) {
return ((E2){ .tag = 1 });
}
int64_t t3335 = v0.f0;
int64_t t3336 = v5.f0.f0;
int64_t t3337 = v3.f2;
int64_t t3338 = (t3336 * t3337);
int64_t t3339 = INT64_C(65536);
v7 = (t3335 + (t3338 / t3339));
int64_t t3340 = v0.f1;
int64_t t3341 = v5.f1.f0;
int64_t t3342 = v3.f2;
int64_t t3343 = (t3341 * t3342);
int64_t t3344 = INT64_C(65536);
v8 = (t3340 + (t3343 / t3344));
int64_t t3345 = v0.f2;
int64_t t3346 = v5.f2.f0;
int64_t t3347 = v3.f2;
int64_t t3348 = (t3346 * t3347);
int64_t t3349 = INT64_C(65536);
v9 = (t3345 + (t3348 / t3349));
S_26_Vec t3350;
S_26_Vec t3351 = v5.f0.f1;
int64_t t3352 = v3.f2;
E6 t3353 = f__scaled(t3351, t3352);
E6 t3354 = t3353;
switch (t3354.tag) {
case INT64_C(0):
{
v10 = t3354.v0_0;
t3350 = v10;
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
v11 = t3350;
S_26_Vec t3355;
S_26_Vec t3356 = v5.f1.f1;
int64_t t3357 = v3.f2;
E6 t3358 = f__scaled(t3356, t3357);
E6 t3359 = t3358;
switch (t3359.tag) {
case INT64_C(0):
{
v12 = t3359.v0_0;
t3355 = v12;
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
v13 = t3355;
S_26_Vec t3360;
S_26_Vec t3361 = v5.f2.f1;
int64_t t3362 = v3.f2;
E6 t3363 = f__scaled(t3361, t3362);
E6 t3364 = t3363;
switch (t3364.tag) {
case INT64_C(0):
{
v14 = t3364.v0_0;
t3360 = v14;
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
v15 = t3360;
int64_t t3365 = v11.f0;
v11.f0 = (t3365 + INT64_C(65536));
int64_t t3366 = v13.f1;
v13.f1 = (t3366 + INT64_C(65536));
int64_t t3367 = v15.f2;
v15.f2 = (t3367 + INT64_C(65536));
S_26_Sample t3368;
S_26_Fractal t3369 = v3.f0;
E2 t3370 = f_fractal(((S_26_Vec){ .f0 = v7, .f1 = v8, .f2 = v9 }), v1, v2, t3369);
E2 t3371 = t3370;
switch (t3371.tag) {
case INT64_C(0):
{
v16 = t3371.v0_0;
t3368 = v16;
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
v17 = t3368;
S_26_Vec t3372;
int64_t t3373 = v17.f1.f0;
E6 t3374 = f__scaled(v11, t3373);
E6 t3375 = t3374;
switch (t3375.tag) {
case INT64_C(0):
{
v18 = t3375.v0_0;
t3372 = v18;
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
v19 = t3372;
S_26_Vec t3376;
int64_t t3377 = v17.f1.f1;
E6 t3378 = f__scaled(v13, t3377);
E6 t3379 = t3378;
switch (t3379.tag) {
case INT64_C(0):
{
v20 = t3379.v0_0;
t3376 = v20;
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
v21 = t3376;
S_26_Vec t3380;
int64_t t3381 = v17.f1.f2;
E6 t3382 = f__scaled(v15, t3381);
E6 t3383 = t3382;
switch (t3383.tag) {
case INT64_C(0):
{
v22 = t3383.v0_0;
t3380 = v22;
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
v23 = t3380;
int64_t t3384 = v17.f0;
int64_t t3385 = v19.f0;
int64_t t3386 = v21.f0;
int64_t t3387 = v23.f0;
int64_t t3388 = v19.f1;
int64_t t3389 = v21.f1;
int64_t t3390 = v23.f1;
int64_t t3391 = v19.f2;
int64_t t3392 = v21.f2;
int64_t t3393 = v23.f2;
S_26_Sample t3394 = (S_26_Sample){ .f0 = t3384, .f1 = ((S_26_Vec){ .f0 = ((t3385 + t3386) + t3387), .f1 = ((t3388 + t3389) + t3390), .f2 = ((t3391 + t3392) + t3393) }) };
return ((E2){ .tag = 0, .v0_0 = t3394 });
}
static E6 f_curl(S_26_Vec v0, uint64_t v1, S_26_Domain v2, S_26_Fractal v3) {
S_26_Sample v4;
S_26_Sample v5;
S_26_Samples v6;
S_26_Samples v7;
char *mark = tn_mark();
uint8_t t3395 = v2.f0;
if (t3395) {
S_26_Sample t3396;
E2 t3397 = f_fractal(v0, v1, v2, v3);
E2 t3398 = t3397;
switch (t3398.tag) {
case INT64_C(0):
{
v4 = t3398.v0_0;
t3396 = v4;
break;
}
case INT64_C(1):
{
E6 t3399 = ((E6){ .tag = 1 });
tn_release(mark); return t3399;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t3396;
int64_t t3400 = v5.f1.f1;
int64_t t3401 = v5.f1.f0;
E6 t3402 = ((E6){ .tag = 0, .v0_0 = ((S_26_Vec){ .f0 = t3400, .f1 = (- t3401), .f2 = INT64_C(0) }) });
tn_release(mark); return t3402;
}
S_26_Samples t3403;
tn_enum * t3404 = f_vector(v0, v1, v2, v3);
tn_enum * t3405 = t3404;
switch (t3405->tag) {
case INT64_C(0):
{
v6 = ((V4_0 *)t3405)->f0;
t3403 = v6;
break;
}
case INT64_C(1):
{
E6 t3406 = ((E6){ .tag = 1 });
tn_release(mark); return t3406;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v7 = t3403;
int64_t t3407 = v7.f2.f1.f1;
int64_t t3408 = v7.f1.f1.f2;
int64_t t3409 = v7.f0.f1.f2;
int64_t t3410 = v7.f2.f1.f0;
int64_t t3411 = v7.f1.f1.f0;
int64_t t3412 = v7.f0.f1.f1;
E6 t3413 = ((E6){ .tag = 0, .v0_0 = ((S_26_Vec){ .f0 = (t3407 - t3408), .f1 = (t3409 - t3410), .f2 = (t3411 - t3412) }) });
tn_release(mark); return t3413;
}
static inline S_26_Vec f__at_noise(int64_t v0, int64_t v1, int64_t v2) {
return ((S_26_Vec){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline tn_str * f__text(E2 v0) {
S_26_Sample v1;
E2 t3414 = v0;
switch (t3414.tag) {
case INT64_C(0):
{
v1 = t3414.v0_0;
int64_t t3415 = v1.f0;
_Alignas(8) char b3416[72];
tn_str * t3417 = tn_str_int_at(b3416, t3415);
static const struct { int32_t len; char d[2]; } s3418 = { 1, { 32,0 } };
int64_t t3419 = v1.f1.f0;
_Alignas(8) char b3420[72];
tn_str * t3421 = tn_str_int_at(b3420, t3419);
static const struct { int32_t len; char d[2]; } s3422 = { 1, { 32,0 } };
int64_t t3423 = v1.f1.f1;
_Alignas(8) char b3424[72];
tn_str * t3425 = tn_str_int_at(b3424, t3423);
static const struct { int32_t len; char d[2]; } s3426 = { 1, { 32,0 } };
int64_t t3427 = v1.f1.f2;
_Alignas(8) char b3428[72];
tn_str * t3429 = tn_str_int_at(b3428, t3427);
tn_str * t3430 = tn_concat_n((tn_str *[]){ t3417, ((tn_str *)&s3418), t3421, ((tn_str *)&s3422), t3425, ((tn_str *)&s3426), t3429 }, 7);
return t3430;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[5]; } s3431 = { 4, { 110,111,110,101,0 } };
return ((tn_str *)&s3431);
}
static inline double f_sin2(double v0) { return x_fdg_math_sin2(v0); }
static inline double f_cos2(double v0) { return x_fdg_math_cos2(v0); }
static inline float f_sin2f(float v0) { return x_fdg_math_sin2f(v0); }
static inline float f_cos2f(float v0) { return x_fdg_math_cos2f(v0); }
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t3432 = v0.f0;
float t3433 = v1.f0;
float t3434 = v0.f1;
float t3435 = v1.f1;
float t3436 = v0.f2;
float t3437 = v1.f2;
return ((S_vec3){ .f0 = (t3432 - t3433), .f1 = (t3434 - t3435), .f2 = (t3436 - t3437) });
}
static inline S_vec4 f_shader_new_vec4_vec3_float(S_vec3 v0, float v1) {
float t3438 = v0.f0;
float t3439 = v0.f1;
float t3440 = v0.f2;
return ((S_vec4){ .f0 = t3438, .f1 = t3439, .f2 = t3440, .f3 = v1 });
}
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3) {
return ((S_vec4){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3 });
}
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_vec3 f_shader_neg_vec3(S_vec3 v0) {
float t3441 = v0.f0;
float t3442 = v0.f1;
float t3443 = v0.f2;
return ((S_vec3){ .f0 = (- t3441), .f1 = (- t3442), .f2 = (- t3443) });
}
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1) {
float t3444 = v0.f0;
float t3445 = v0.f1;
float t3446 = v0.f2;
return ((S_vec3){ .f0 = (t3444 * v1), .f1 = (t3445 * v1), .f2 = (t3446 * v1) });
}
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t3447 = v0.f0;
float t3448 = v1.f0;
float t3449 = v0.f1;
float t3450 = v1.f1;
float t3451 = v0.f2;
float t3452 = v1.f2;
return (((t3447 * t3448) + (t3449 * t3450)) + (t3451 * t3452));
}
static inline S_vec3 f_shader_copy_vec3(S_vec3 v0) {
float t3453 = v0.f0;
float t3454 = v0.f1;
float t3455 = v0.f2;
return ((S_vec3){ .f0 = t3453, .f1 = t3454, .f2 = t3455 });
}
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t3456 = v0.f0;
float t3457 = v1.f0;
float t3458 = v0.f1;
float t3459 = v1.f1;
float t3460 = v0.f2;
float t3461 = v1.f2;
return ((S_vec3){ .f0 = (t3456 + t3457), .f1 = (t3458 + t3459), .f2 = (t3460 + t3461) });
}
static inline void f_0init18(void) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_0globals * t3462 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t3463 = tn_arr_new_in(ks, 2, 4, 318767120);
((float *)t3463->p)[0] = (-1.0f);
((float *)t3463->p)[1] = (1.0f);
{ static const int32_t D[] = { 0, 2, 4, 0 }; tn_drop_ks(ks, ksd, (void *)(t3462->f0), D); }
t3462->f0 = t3463;
}
static inline float f_clamp_f32_(float v0, float v1, float v2) {
if (((uint8_t)tn_lt_f32(v0, v1))) {
return v1;
}
if (((uint8_t)tn_lt_f32(v2, v0))) {
return v2;
}
return v0;
}
const char nemi_demos_fdg_files[] = {48,32,34,110,101,109,105,95,100,101,109,111,115,95,102,100,103,46,102,100,103,34,10,49,56,56,32,34,99,104,114,111,110,111,115,46,102,100,103,34,10,50,53,55,32,34,99,111,109,112,111,115,101,114,46,102,100,103,34,10,51,56,54,32,34,102,111,108,100,46,102,100,103,34,10,52,52,55,32,34,102,111,114,101,110,115,105,99,115,46,102,100,103,34,10,53,48,52,32,34,103,108,121,112,104,46,102,100,103,34,10,54,48,49,32,34,104,105,108,108,115,46,102,100,103,34,10,55,48,56,32,34,109,101,108,116,105,110,103,46,102,100,103,34,10,55,52,48,32,34,109,101,115,104,101,115,46,102,100,103,34,10,56,56,54,32,34,110,101,120,117,115,46,102,100,103,34,10,57,53,54,32,34,111,97,116,104,46,102,100,103,34,10,49,48,52,57,32,34,112,97,108,105,109,112,115,101,115,116,46,102,100,103,34,10,49,49,49,55,32,34,112,97,114,97,108,108,97,120,46,102,100,103,34,10,49,49,56,51,32,34,112,111,108,97,114,105,115,46,102,100,103,34,10,49,50,55,52,32,34,114,101,115,111,110,97,110,99,101,46,102,100,103,34,10,49,51,52,57,32,34,114,111,111,109,115,46,102,100,103,34,10,49,53,48,54,32,34,115,111,102,116,95,103,114,111,117,110,100,46,102,100,103,34,10,49,53,52,51,32,34,115,111,102,116,108,111,99,107,46,102,100,103,34,10,49,54,53,53,32,34,115,111,108,105,100,115,46,102,100,103,34,10,49,56,52,54,32,34,115,116,97,110,100,115,46,102,100,103,34,10,49,56,55,50,32,34,116,111,119,110,46,102,100,103,34,10,49,57,53,56,32,34,116,114,97,110,115,109,117,116,101,46,102,100,103,34,10,50,48,52,55,32,34,117,109,98,114,97,46,102,100,103,34,10,50,48,57,50,32,34,119,111,114,107,115,104,111,112,46,102,100,103,34,10,50,49,54,53,32,34,112,97,108,101,116,116,101,46,102,100,103,34,10,50,49,55,57,32,34,60,115,116,100,62,47,109,97,116,104,46,102,100,103,34,10,50,50,51,56,32,34,60,112,97,99,107,97,103,101,62,47,110,111,105,115,101,46,102,100,103,34,10,50,55,49,55,32,34,60,115,116,100,62,47,109,97,116,104,47,105,110,116,101,114,110,97,108,47,99,111,114,101,46,102,100,103,34,10,0};

// ---- exported functions (src/export.rs) ----
/* nemi_demos_fdg.h: the C interface of the Fledge library nemi_demos_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_demos_fdg_keep() keeps it until nemi_demos_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_DEMOS_FDG_H
#define FLEDGE_NEMI_DEMOS_FDG_H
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
typedef struct vec4 { float x; float y; float z; float w; } vec4; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vec4) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(vec4) == 4);
FL_STATIC_ASSERT(offsetof(vec4, x) == 0);
FL_STATIC_ASSERT(offsetof(vec4, y) == 4);
FL_STATIC_ASSERT(offsetof(vec4, z) == 8);
FL_STATIC_ASSERT(offsetof(vec4, w) == 12);
typedef struct DemosVault { float grille; float gate; float treasure; float key; float pull; float red; float hero_x; float hero_z; float heading; int32_t key_x; int32_t key_z; bool has_key; bool lever; bool finished; bool walking; } DemosVault; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DemosVault) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(DemosVault) == 4);
FL_STATIC_ASSERT(offsetof(DemosVault, grille) == 0);
FL_STATIC_ASSERT(offsetof(DemosVault, gate) == 4);
FL_STATIC_ASSERT(offsetof(DemosVault, treasure) == 8);
FL_STATIC_ASSERT(offsetof(DemosVault, key) == 12);
FL_STATIC_ASSERT(offsetof(DemosVault, pull) == 16);
FL_STATIC_ASSERT(offsetof(DemosVault, red) == 20);
FL_STATIC_ASSERT(offsetof(DemosVault, hero_x) == 24);
FL_STATIC_ASSERT(offsetof(DemosVault, hero_z) == 28);
FL_STATIC_ASSERT(offsetof(DemosVault, heading) == 32);
FL_STATIC_ASSERT(offsetof(DemosVault, key_x) == 36);
FL_STATIC_ASSERT(offsetof(DemosVault, key_z) == 40);
FL_STATIC_ASSERT(offsetof(DemosVault, has_key) == 44);
FL_STATIC_ASSERT(offsetof(DemosVault, lever) == 45);
FL_STATIC_ASSERT(offsetof(DemosVault, finished) == 46);
FL_STATIC_ASSERT(offsetof(DemosVault, walking) == 47);
typedef struct DemosListener { float x; float z; float yaw; float stride; } DemosListener; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DemosListener) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(DemosListener) == 4);
FL_STATIC_ASSERT(offsetof(DemosListener, x) == 0);
FL_STATIC_ASSERT(offsetof(DemosListener, z) == 4);
FL_STATIC_ASSERT(offsetof(DemosListener, yaw) == 8);
FL_STATIC_ASSERT(offsetof(DemosListener, stride) == 12);
typedef struct DemosBurst { float x; float y; float z; float age; float radius; } DemosBurst; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DemosBurst) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(DemosBurst) == 4);
FL_STATIC_ASSERT(offsetof(DemosBurst, x) == 0);
FL_STATIC_ASSERT(offsetof(DemosBurst, y) == 4);
FL_STATIC_ASSERT(offsetof(DemosBurst, z) == 8);
FL_STATIC_ASSERT(offsetof(DemosBurst, age) == 12);
FL_STATIC_ASSERT(offsetof(DemosBurst, radius) == 16);
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_vec4
#define FL_TYPE_fl_arr_vec4
typedef struct { vec4 *ptr; int64_t len; } fl_arr_vec4;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_vec4) == FL_ALIGNOF(int64_t));
#endif

/* the library: nemi_demos_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_DEMOS_FDG_ABI_VERSION 1u
uint32_t nemi_demos_fdg_abi_version(void); /* compare before calling the library */
void nemi_demos_fdg_init(void);
void nemi_demos_fdg_keep(void); /* what calls on this thread made so far stays until nemi_demos_fdg_thread_end */
void nemi_demos_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_demos_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_demos_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_demos_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_demos_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_demos_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_demos_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_corners(int32_t shape, float x, float y, float z, float detail);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_int nemi_demos_indices(int32_t shape, float x, float y, float z, float detail);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_slabs(float radius);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_ground(float radius, float height, float dirt, bool plain);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_int nemi_demos_ground_indices(void);
float nemi_demos_ground_height(float radius, float height, float x, float z);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_tufts(float radius);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_chronos(float time, float player, int32_t running, bool echo, float echo_at, int32_t echo_running, bool unlocked, float share);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_fold(double seconds, bool open, bool loaded, bool in_b, bool blocked, int32_t arrival, float to_x, float to_z);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_forensics(float time, float weight, int32_t testimony, int32_t alibis, int32_t asked_testimony, int32_t asked_alibis, int32_t speaker);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_glyph(float motion, bool open, bool refused, bool first_known, bool second_known, int32_t selected, int32_t glow);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_nexus(float t, bool linked, int32_t health, int32_t loss, int32_t other_health, int32_t other_loss, int32_t flash);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_oath(float time, bool ward, bool equipped, bool stopped, int32_t flight, int32_t burst);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_palimpsest(double seconds, bool intact, float top);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_parallax(bool ready, float half_x, float half_y, float half_z, float at_y, float depth, int32_t kilos);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_polaris(double seconds, float at, float pull, bool strong, bool left_north, bool right_north);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_resonance(double seconds, bool joined, bool slow, float low, bool low_sounds, float high, bool high_sounds);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_umbra(float time, float lamp_x, float lamp_y, float lamp_z, fl_arr_f32 plate_at, fl_arr_f32 ground_at, float x, float z, bool held, bool right);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_softlock(float time, DemosVault now, fl_arr_int walls, fl_arr_int trapped, fl_arr_f32 trail);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_transmute(float time, float swapped, float pressed, float lent, float height, float peak, float left);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_melting(float t, int32_t tool, float at_x, float at_y, float at_z, bool lava, float steam);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_soft_ground(fl_arr_f32 stones, int32_t crossing, float x, float z, float carried);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_town(fl_arr_int owners, fl_arr_int up, int32_t tick, fl_arr_f32 people);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_workshop(fl_arr_f32 things, fl_arr_f32 bars, fl_arr_f32 ripples, float z, float half);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_rooms(float time, int32_t material, fl_arr_f32 walls, fl_arr_f32 doors, DemosListener who, fl_arr_f32 sources, fl_arr_f32 ways, fl_arr_int points);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_composer(float t, float camera, fl_str names, fl_arr_f32 bodies, fl_arr_f32 shots, fl_arr_int counts, fl_str effect, DemosBurst first, DemosBurst second);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_plate_stand(float middle);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_plinths(float gap, float high);

#ifdef __cplusplus
}
#endif
#endif
static inline vec4 fl_out_vec4(S_vec4 v) { vec4 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_vec4 fl_in_vec4(vec4 v) { S_vec4 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec4) == sizeof(S_vec4));
static inline DemosVault fl_out_DemosVault(S_17_DemosVault v) { DemosVault r; memcpy(&r, &v, sizeof r); return r; }
static inline S_17_DemosVault fl_in_DemosVault(DemosVault v) { S_17_DemosVault r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(DemosVault) == sizeof(S_17_DemosVault));
static inline DemosListener fl_out_DemosListener(S_15_DemosListener v) { DemosListener r; memcpy(&r, &v, sizeof r); return r; }
static inline S_15_DemosListener fl_in_DemosListener(DemosListener v) { S_15_DemosListener r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(DemosListener) == sizeof(S_15_DemosListener));
static inline DemosBurst fl_out_DemosBurst(S_2_DemosBurst v) { DemosBurst r; memcpy(&r, &v, sizeof r); return r; }
static inline S_2_DemosBurst fl_in_DemosBurst(DemosBurst v) { S_2_DemosBurst r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(DemosBurst) == sizeof(S_2_DemosBurst));
__attribute__((visibility("default"))) fl_arr_f32 nemi_demos_corners(int32_t fl_a0, float fl_a1, float fl_a2, float fl_a3, float fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		tn_arr * x = f_corners_nemi_demos_fdg(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_f32 r = (fl_arr_f32){ (float *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_f32 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_int nemi_demos_indices(int32_t fl_a0, float fl_a1, float fl_a2, float fl_a3, float fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		tn_arr * x = f_indices(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_int r = (fl_arr_int){ (int32_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_int r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_f32 nemi_demos_slabs(float fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		tn_arr * x = f_slabs_nemi_demos_fdg(q0);
		tn_lib_ok();
		fl_arr_f32 r = (fl_arr_f32){ (float *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_f32 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_f32 nemi_demos_ground(float fl_a0, float fl_a1, float fl_a2, bool fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		tn_arr * x = f_ground(q0, q1, q2, q3);
		tn_lib_ok();
		fl_arr_f32 r = (fl_arr_f32){ (float *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_f32 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_int nemi_demos_ground_indices(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * x = f_ground_indices();
		tn_lib_ok();
		fl_arr_int r = (fl_arr_int){ (int32_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_int r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) float nemi_demos_ground_height(float fl_a0, float fl_a1, float fl_a2, float fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float x = f_ground_height(q0, q1, q2, q3);
		tn_lib_ok();
		float r = (float)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	float r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_f32 nemi_demos_tufts(float fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		tn_arr * x = f_tufts_nemi_demos_fdg(q0);
		tn_lib_ok();
		fl_arr_f32 r = (fl_arr_f32){ (float *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_f32 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_lab_chronos(float fl_a0, float fl_a1, int32_t fl_a2, bool fl_a3, float fl_a4, int32_t fl_a5, bool fl_a6, float fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		float q4 = (float)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		float q7 = (float)(fl_a7);
		tn_arr * x = f_lab_chronos(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_lab_fold(double fl_a0, bool fl_a1, bool fl_a2, bool fl_a3, bool fl_a4, int32_t fl_a5, float fl_a6, float fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q0 = (double)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		int32_t q5 = (int32_t)(fl_a5);
		float q6 = (float)(fl_a6);
		float q7 = (float)(fl_a7);
		tn_arr * x = f_lab_fold(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_lab_forensics(float fl_a0, float fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		tn_arr * x = f_lab_forensics(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_lab_glyph(float fl_a0, bool fl_a1, bool fl_a2, bool fl_a3, bool fl_a4, int32_t fl_a5, int32_t fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		tn_arr * x = f_lab_glyph(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_lab_nexus(float fl_a0, bool fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		tn_arr * x = f_lab_nexus(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_lab_oath(float fl_a0, bool fl_a1, bool fl_a2, bool fl_a3, int32_t fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		tn_arr * x = f_lab_oath(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_lab_palimpsest(double fl_a0, bool fl_a1, float fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q0 = (double)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		float q2 = (float)(fl_a2);
		tn_arr * x = f_lab_palimpsest(q0, q1, q2);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_lab_parallax(bool fl_a0, float fl_a1, float fl_a2, float fl_a3, float fl_a4, float fl_a5, int32_t fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q0 = (uint8_t)((fl_a0) != 0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		tn_arr * x = f_lab_parallax(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_lab_polaris(double fl_a0, float fl_a1, float fl_a2, bool fl_a3, bool fl_a4, bool fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q0 = (double)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		tn_arr * x = f_lab_polaris(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_lab_resonance(double fl_a0, bool fl_a1, bool fl_a2, float fl_a3, bool fl_a4, float fl_a5, bool fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q0 = (double)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		float q3 = (float)(fl_a3);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		float q5 = (float)(fl_a5);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		tn_arr * x = f_lab_resonance(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_lab_umbra(float fl_a0, float fl_a1, float fl_a2, float fl_a3, fl_arr_f32 fl_a4, fl_arr_f32 fl_a5, float fl_a6, float fl_a7, bool fl_a8, bool fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q6 = (float)(fl_a6);
		float q7 = (float)(fl_a7);
		uint8_t q8 = (uint8_t)((fl_a8) != 0);
		uint8_t q9 = (uint8_t)((fl_a9) != 0);
		int room = tn_lib_room(2);
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(float));
		tn_arr * x = f_lab_umbra(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_softlock(float fl_a0, DemosVault fl_a1, fl_arr_int fl_a2, fl_arr_int fl_a3, fl_arr_f32 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		S_17_DemosVault q1 = fl_in_DemosVault(fl_a1);
		int room = tn_lib_room(3);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * x = f_softlock_picture(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_transmute(float fl_a0, float fl_a1, float fl_a2, float fl_a3, float fl_a4, float fl_a5, float fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		float q6 = (float)(fl_a6);
		tn_arr * x = f_transmute_picture(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_melting(float fl_a0, int32_t fl_a1, float fl_a2, float fl_a3, float fl_a4, bool fl_a5, float fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		float q6 = (float)(fl_a6);
		tn_arr * x = f_melting_picture(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_soft_ground(fl_arr_f32 fl_a0, int32_t fl_a1, float fl_a2, float fl_a3, float fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * x = f_soft_ground_picture(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_town(fl_arr_int fl_a0, fl_arr_int fl_a1, int32_t fl_a2, fl_arr_f32 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * x = f_town_picture(q0, q1, q2, q3);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_workshop(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2, float fl_a3, float fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * x = f_workshop_picture(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_rooms(float fl_a0, int32_t fl_a1, fl_arr_f32 fl_a2, fl_arr_f32 fl_a3, DemosListener fl_a4, fl_arr_f32 fl_a5, fl_arr_f32 fl_a6, fl_arr_int fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		S_15_DemosListener q4 = fl_in_DemosListener(fl_a4);
		int room = tn_lib_room(5);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(int32_t));
		tn_arr * x = f_rooms_picture(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_composer(float fl_a0, float fl_a1, fl_str fl_a2, fl_arr_f32 fl_a3, fl_arr_f32 fl_a4, fl_arr_int fl_a5, fl_str fl_a6, DemosBurst fl_a7, DemosBurst fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		tn_str * q6 = tn_lib_str((fl_a6).ptr, (fl_a6).len);
		S_2_DemosBurst q7 = fl_in_DemosBurst(fl_a7);
		S_2_DemosBurst q8 = fl_in_DemosBurst(fl_a8);
		int room = tn_lib_room(3);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		tn_arr * x = f_composer_picture(q0, q1, q2, q3, q4, q5, q6, q7, q8);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_plate_stand(float fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		tn_arr * x = f_plate_stand(q0);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_vec4 nemi_demos_plinths(float fl_a0, float fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		tn_arr * x = f_plinths_nemi_demos_fdg(q0, q1);
		tn_lib_ok();
		fl_arr_vec4 r = (fl_arr_vec4){ (vec4 *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_vec4 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) uint32_t nemi_demos_fdg_abi_version(void) { return 1u; }
__attribute__((visibility("default"))) void nemi_demos_fdg_init(void) { tn_lib_init(); }
__attribute__((visibility("default"))) void nemi_demos_fdg_keep(void) { tn_lib_keep(); }
__attribute__((visibility("default"))) void nemi_demos_fdg_thread_end(void) { tn_lib_thread_end(); }
__attribute__((visibility("default"))) const char *nemi_demos_fdg_error(void) { return tn_lib_error(); }
__attribute__((visibility("default"))) int32_t nemi_demos_fdg_error_code(void) { return tn_lib_error_code(); }
__attribute__((visibility("default"))) void nemi_demos_fdg_on_error(void (*h)(void *, const char *), void *ctx) { tn_lib_on_error(h, ctx); }
__attribute__((visibility("default"))) fl_memory *nemi_demos_fdg_memory_new(int64_t bytes) { return (fl_memory *)tn_lib_memory_new(bytes); }
__attribute__((visibility("default"))) fl_memory *nemi_demos_fdg_memory_use(fl_memory *m) { return (fl_memory *)tn_lib_memory_use((tn_lib_memory *)m); }
__attribute__((visibility("default"))) int32_t nemi_demos_fdg_memory_free(fl_memory *m) { return tn_lib_memory_free((tn_lib_memory *)m); }
static void fl_globals(void) { f_0init18(); }
__attribute__((constructor)) static void fl_globals_set(void) { tn_lib_globals = fl_globals; }
extern const char nemi_demos_fdg_files[];
__attribute__((constructor)) static void fl_files(void) { tn_lib_files = nemi_demos_fdg_files; }
