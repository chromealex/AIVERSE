// Functions of libraries that a program looks for while it runs, for native.fdg: numbers and pointers in, one number out.
#ifndef __EMSCRIPTEN__
#ifndef _GNU_SOURCE
#define _GNU_SOURCE // RTLD_DEFAULT
#endif
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif
#include <errno.h>
#include <stdint.h>
#include <string.h>

typedef intptr_t cell;

int64_t nemi_system_library(const char *name) {
#ifdef _WIN32
    return (int64_t)(cell)LoadLibraryA(name);
#else
    return (int64_t)(cell)dlopen(name, RTLD_NOW | RTLD_GLOBAL);
#endif
}

int64_t nemi_system_symbol(int64_t library, const char *name) {
#ifdef _WIN32
    const FARPROC p = GetProcAddress((HMODULE)(cell)library, name);
    return (int64_t)(cell)p;
#else
    return (int64_t)(cell)dlsym(library ? (void *)(cell)library : RTLD_DEFAULT, name);
#endif
}

// In all calling conventions of the 64-bit systems and of 32-bit ARM a function leaves the arguments that it does not have alone, and
// numbers of 32 bits travel like pointers. The upper half of a 32-bit result is undefined: Fledge takes the lower one.
int64_t nemi_system_call(int64_t f, int64_t a, int64_t b, int64_t c, int64_t d, int64_t e) {
    return (int64_t)((cell(*)(cell, cell, cell, cell, cell))(cell)f)((cell)a, (cell)b, (cell)c, (cell)d, (cell)e);
}

// Function `i` of an object that begins with the address of a table, as those of Java do
int64_t nemi_system_call_table(int64_t of, int32_t i, int64_t a, int64_t b, int64_t c, int64_t d) {
    const cell *table = *(const cell *const *)(cell)of;
    return (int64_t)((cell(*)(cell, cell, cell, cell, cell))table[i])((cell)of, (cell)a, (cell)b, (cell)c, (cell)d);
}

// A function that gives a float
float nemi_system_call_float(int64_t f, int64_t a, int64_t b, int64_t c) { return ((float(*)(cell, cell, cell))(cell)f)((cell)a, (cell)b, (cell)c); }

// A function that takes two floats among its numbers
void nemi_system_call_floats(int64_t f, int64_t a, int64_t b, float x, float y, int64_t c) { ((void (*)(cell, cell, float, float, cell))(cell)f)((cell)a, (cell)b, x, y, (cell)c); }

// The same for the long lists of Windows: 12 numbers
int64_t nemi_system_call_row(int64_t f, const int64_t *a) {
    typedef cell (*many)(cell, cell, cell, cell, cell, cell, cell, cell, cell, cell, cell, cell);
    return (int64_t)((many)(cell)f)((cell)a[0], (cell)a[1], (cell)a[2], (cell)a[3], (cell)a[4], (cell)a[5], (cell)a[6], (cell)a[7], (cell)a[8],
                                    (cell)a[9], (cell)a[10], (cell)a[11]);
}

// Many questions about one thing at the price of one call: rows of a function and its three arguments, of which 0 as the second is `item`
void nemi_system_call_all(const int64_t *rows, int32_t n, int64_t item) {
    typedef void (*question)(cell, cell, cell);
    for (const int64_t *r = rows, *end = rows + 4 * (int64_t)n; r < end; r += 4) ((question)(cell)r[0])((cell)r[1], (cell)(r[2] ? r[2] : item), (cell)r[3]);
}

int32_t nemi_system_cell(void) { return sizeof(cell); }

int32_t nemi_system_errno(void) { return errno; }

int64_t nemi_system_peek(int64_t address, int32_t bytes) {
    int64_t out = 0; // the systems are all little-endian
    memcpy(&out, (const void *)(cell)address, (size_t)bytes);
    return out;
}

void nemi_system_copy(int64_t to, int64_t from, int64_t bytes) { memcpy((void *)(cell)to, (const void *)(cell)from, (size_t)bytes); }

int64_t nemi_system_address(const void *p) { return (int64_t)(cell)p; }

void *nemi_system_pointer(int64_t address) { return (void *)(cell)address; }

// Text up to a zero or `most` bytes; gives how many there are.
int32_t nemi_system_text(int64_t from, uint8_t *to, int32_t most) {
    const char *text = (const char *)(cell)from;
    int32_t n = 0;
    while (text && n < most && text[n]) to[n] = (uint8_t)text[n], ++n;
    return n;
}

// What OpenSSL asks a server for: the first name of ours (`arg`: the size in 4 bytes, then the names) that the client has too
int nemi_system_pick_protocol(void *ssl, const unsigned char **out, unsigned char *size, const unsigned char *theirs, unsigned int count, void *arg) {
    (void)ssl;
    uint32_t most;
    memcpy(&most, arg, 4);
    const unsigned char *ours = (const unsigned char *)arg + 4;
    for (uint32_t i = 0; i < most; i += ours[i] + 1u)
        for (unsigned int k = 0; k < count; k += theirs[k] + 1u)
            if (theirs[k] == ours[i] && k + 1 + theirs[k] <= count && memcmp(theirs + k + 1, ours + i + 1, theirs[k]) == 0) {
                *out = theirs + k + 1;
                *size = theirs[k];
                return 0;
            }
    return 3; // SSL_TLSEXT_ERR_NOACK
}
int64_t nemi_system_picker(void) { return (int64_t)(cell)nemi_system_pick_protocol; }
#endif
