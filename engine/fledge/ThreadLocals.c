// GCC for Windows (MinGW-w64) has no variables of a thread: it calls __emutls_get_address of its library for every use, which asks
// pthreads and takes about 20 ns, and Fledge code looks at some of them in every call. This is the same function with a look at one slot of
// the thread and at a table: about 1 ns. It takes the place of the one in libgcc wherever this file is linked. Memory goes at the end of
// the thread, after the functions that FlsAlloc knows (engine/fledge/ThreadEnd.h).
#if defined(__MINGW32__) && defined(__x86_64__) && !defined(__clang__)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// What GCC makes for each variable; `number` is 0 until the first use.
typedef struct {
    size_t size, align;
    size_t number;
    const void *first;
} variable;

typedef struct {
    size_t most;
    void *at[];
} table;

static DWORD slot = TLS_OUT_OF_INDEXES;
static size_t count;
static SRWLOCK lock = SRWLOCK_INIT;

static table *mine(void) { return slot < 64 ? (table *)__readgsqword(0x1480 + slot * 8) : (table *)TlsGetValue(slot); }

static __attribute__((noinline, cold)) void *make(variable *v) {
    const DWORD error = GetLastError();
    size_t n = __atomic_load_n(&v->number, __ATOMIC_ACQUIRE);
    if (!n) {
        AcquireSRWLockExclusive(&lock);
        if (slot == TLS_OUT_OF_INDEXES) __atomic_store_n(&slot, TlsAlloc(), __ATOMIC_RELEASE);
        if (slot == TLS_OUT_OF_INDEXES) abort();
        n = v->number;
        if (!n) __atomic_store_n(&v->number, n = ++count, __ATOMIC_RELEASE);
        ReleaseSRWLockExclusive(&lock);
    }
    table *t = mine();
    const size_t old = t ? t->most : 0;
    if (n >= old) {
        const size_t most = n + 32;
        t = (table *)realloc(t, sizeof(table) + most * sizeof(void *));
        if (!t) abort();
        memset(t->at + old, 0, (most - old) * sizeof(void *));
        t->most = most;
        TlsSetValue(slot, t);
    }
    void *p = _aligned_malloc(v->size, v->align < 16 ? 16 : v->align);
    if (!p) abort();
    if (v->first) memcpy(p, v->first, v->size);
    else memset(p, 0, v->size);
    t->at[n] = p;
    SetLastError(error);
    return p;
}

void *__emutls_get_address(void *of) {
    variable *v = (variable *)of;
    const size_t n = __atomic_load_n(&v->number, __ATOMIC_ACQUIRE);
    if (__builtin_expect(n != 0, 1)) { // so there is a slot
        table *t = mine();
        if (__builtin_expect(t && n < t->most && t->at[n], 1)) return t->at[n];
    }
    return make(v);
}

static void NTAPI ended(void *module, DWORD why, void *all) {
    (void)module;
    (void)all;
    if (why != DLL_THREAD_DETACH || slot == TLS_OUT_OF_INDEXES) return;
    table *t = mine();
    if (!t) return;
    for (size_t i = 0; i < t->most; ++i) _aligned_free(t->at[i]);
    free(t);
    TlsSetValue(slot, NULL);
}
// The last of the functions that Windows calls at the end of a thread
__attribute__((section(".CRT$XLY"), used)) static const PIMAGE_TLS_CALLBACK at_end = ended;
#endif
