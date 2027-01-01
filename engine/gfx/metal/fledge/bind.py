#!/usr/bin/env python3
"""Writes metal/api.fdg and metal/api.c from messages.txt: python3 bind.py. Run `fledge fmt metal/api.fdg` after it.

A line of messages.txt is `name = selector arguments -> result`; a line without `=` is a comment or `# group`. The C sends the message, as
only a C compiler knows how each processor takes structs. Arguments, one letter each: o object, p pointer, l NSInteger or NSUInteger,
b BOOL, c uint8_t, f float, d double, and structs that are given number by number: S MTLSize, O MTLOrigin, R MTLRegion, N NSRange,
C MTLClearColor, V MTLViewport, K MTLScissorRect, Z CGSize. Results: `new` an object the caller owns, `get` one it does not, `raw` one
that something else keeps, and p, l, b, d; `-` none. `class Name` before the selector: a message to a class."""
from pathlib import Path

HERE = Path(__file__).resolve().parent
C = {"o": "void *", "p": "void *", "l": "int64_t", "b": "_Bool", "c": "int64_t", "f": "float", "d": "double"}
SENT = {"o": "id", "p": "void *", "l": "int64_t", "b": "BOOL", "c": "uint8_t", "f": "float", "d": "double"}
FDG = {"o": "objc.id", "p": "ptr", "l": "long", "b": "bool", "c": "long", "f": "f32", "d": "f64"}
STRUCTS = {"S": ("Size3", "lll"), "O": ("Size3", "lll"), "R": ("Region6", "llllll"), "N": ("Range2", "ll"), "C": ("Color4", "dddd"),
           "V": ("Viewport6", "dddddd"), "K": ("Scissor4", "llll"), "Z": ("Extent2", "dd")}
RESULTS = {"new": ("void *", "id", "ptr"), "get": ("void *", "id", "ptr"), "raw": ("void *", "id", "ptr"), "p": ("void *", "void *", "ptr"),
           "l": ("int64_t", "int64_t", "long"), "b": ("_Bool", "BOOL", "bool"), "d": ("double", "double", "f64"), "-": ("void", "void", "")}
C_HEAD = """// Written by bind.py from messages.txt. Do not edit.
#include <stdint.h>
#include <stdlib.h>
#if defined(__APPLE__)
#include <TargetConditionals.h>
#include <objc/message.h>
#include <objc/runtime.h>
typedef struct { int64_t a, b, c; } Size3;
typedef struct { Size3 at, size; } Region6;
typedef struct { int64_t a, b; } Range2;
typedef struct { double a, b, c, d; } Color4;
typedef struct { double a, b, c, d, e, f; } Viewport6;
typedef struct { int64_t a, b, c, d; } Scissor4;
typedef struct { double a, b; } Extent2;
int64_t nemi_mtl_get(const int64_t *p, int32_t i) { return p[i]; }
void nemi_mtl_put(int64_t *p, int32_t i, int64_t v) { p[i] = v; }
double nemi_mtl_get_double(const double *p, int32_t i) { return p[i]; }
void nemi_mtl_put_double(double *p, int32_t i, double v) { p[i] = v; }
float nemi_mtl_get_float(const float *p, int32_t i) { return p[i]; }
void nemi_mtl_put_float(float *p, int32_t i, float v) { p[i] = v; }
void *nemi_mtl_pointer(int64_t v) { return (void *)(intptr_t)v; }
int64_t nemi_mtl_address(void *p) { return (int64_t)(intptr_t)p; }
void *nemi_mtl_offset(char *p, int64_t n) { return p + n; }
_Bool nemi_mtl_is_null(const void *p) { return !p; }
int32_t nemi_mtl_get_int(const int32_t *p, int64_t i) { return p[i]; }
void nemi_mtl_put_int(int32_t *p, int64_t i, int32_t v) { p[i] = v; }

// Compiling on threads of Metal: the block writes down what came, and says so last.
typedef struct { int64_t done; void *result, *error; } Job;
extern void *objc_retain(void *);
extern void objc_release(void *);
void *nemi_mtl_job(void) { return calloc(1, sizeof(Job)); }
int32_t nemi_mtl_job_done(Job *j) { return (int32_t)__atomic_load_n(&j->done, __ATOMIC_ACQUIRE); }
void *nemi_mtl_job_result(Job *j) { return j->result; }
void *nemi_mtl_job_error(Job *j) { return j->error; }
void nemi_mtl_job_free(Job *j) { if (j->result) objc_release(j->result); if (j->error) objc_release(j->error); free(j); }
static void finish(Job *j, void *result, void *error) {
    j->result = result ? objc_retain(result) : 0;
    j->error = error ? objc_retain(error) : 0;
    __atomic_store_n(&j->done, 1, __ATOMIC_RELEASE);
}
void nemi_mtl_job_library(void *device, void *source, Job *j) {
    ((void (*)(id, SEL, id, id, id))objc_msgSend)((id)device, sel_registerName("newLibraryWithSource:options:completionHandler:"), (id)source, 0,
        (id)^(void *library, void *error) { finish(j, library, error); });
}
void nemi_mtl_job_pipeline(void *device, void *desc, int64_t options, Job *j) {
    ((void (*)(id, SEL, id, uint64_t, id))objc_msgSend)((id)device,
        sel_registerName("newRenderPipelineStateWithDescriptor:options:completionHandler:"), (id)desc, (uint64_t)options,
        (id)^(void *state, void *reflection, void *error) { (void)reflection; finish(j, state, error); });
}
extern void *MTLCreateSystemDefaultDevice(void);
#if TARGET_OS_OSX
extern void *MTLCopyAllDevices(void);
void *nemi_mtl_all_devices(void) { return MTLCopyAllDevices(); }
#else
void *nemi_mtl_all_devices(void) { return 0; }
#endif
extern id const MTLCommonCounterSetTimestamp __attribute__((weak_import));
void *nemi_mtl_timestamps(void) { return &MTLCommonCounterSetTimestamp ? (void *)MTLCommonCounterSetTimestamp : 0; }
#define SELECTOR(name) static SEL s; if (!s) s = sel_registerName(name)
"""
FDG_HEAD = """// Written by bind.py from messages.txt. Do not edit.
use objc

link "api.c"

extern fn get(p: ptr, i: int) -> long = "nemi_mtl_get"
extern fn put(p: ptr, i: int, v: long) = "nemi_mtl_put"
extern fn get_float(p: ptr, i: int) -> f32 = "nemi_mtl_get_float"
extern fn put_float(p: ptr, i: int, v: f32) = "nemi_mtl_put_float"
extern fn get_int(p: ptr, i: long) -> int = "nemi_mtl_get_int"
extern fn put_int(p: ptr, i: long, v: int) = "nemi_mtl_put_int"
extern fn pointer(v: long) -> ptr = "nemi_mtl_pointer"
extern fn number_of(p: ptr) -> long = "nemi_mtl_address"
extern fn offset(p: ptr, n: long) -> ptr = "nemi_mtl_offset"
extern fn is_null(p: ptr) -> bool = "nemi_mtl_is_null"
extern fn copy(to, from: ptr, n: long) = "memcpy"
extern fn compare(a, b: ptr, n: long) -> int = "memcmp"
extern fn fill(p: ptr, v: int, n: long) = "memset"
// owned by the caller; all GPUs of a Mac as an NSArray, null on a phone
extern fn default_device() -> ptr = "MTLCreateSystemDefaultDevice"
extern fn all_devices() -> ptr = "nemi_mtl_all_devices"
// the name of the counters of time, an NSString; null: this system has none
extern fn timestamps() -> ptr = "nemi_mtl_timestamps"
extern fn get_double(p: ptr, i: int) -> f64 = "nemi_mtl_get_double"
extern fn put_double(p: ptr, i: int, v: f64) = "nemi_mtl_put_double"
extern fn seconds() -> f64 = "CACurrentMediaTime"
extern fn pause(us: int) -> int = "usleep"

// A library or a pipeline that Metal compiles on its threads: done, then the object or the NSError, both the job's own until job_free.
extern fn job() -> ptr = "nemi_mtl_job"
extern fn job_done(j: ptr) -> int = "nemi_mtl_job_done"
extern fn job_result(j: ptr) -> ptr = "nemi_mtl_job_result"
extern fn job_error(j: ptr) -> ptr = "nemi_mtl_job_error"
extern fn job_free(j: ptr) = "nemi_mtl_job_free"
extern fn job_library(device, source: objc.id, j: ptr) = "nemi_mtl_job_library"
extern fn job_pipeline(device, desc: objc.id, options: long, j: ptr) = "nemi_mtl_job_pipeline"

"""


def main():
    code, api = [C_HEAD], [FDG_HEAD]
    for line in (HERE / "messages.txt").read_text().splitlines():
        if line.startswith("const "):
            api.append(line + "\n")
            continue
        if " = " not in line:
            continue
        name, _, rest = line.partition(" = ")
        rest, _, result = rest.partition(" -> ")
        words = rest.split()
        of_class = words.pop(1) if words[0] == "class" else ""
        if of_class:
            words.pop(0)
        selector, letters = words[0], words[1] if len(words) > 1 else ""
        result = result.strip() or "-"
        parameters, taken, sent, types, given = [], [], [], [], []
        for letter in letters:
            if letter in STRUCTS:
                kind, parts = STRUCTS[letter]
                names = [f"a{len(taken) + i}" for i in range(len(parts))]
                fields = f"{{{', '.join(names[:3])}}}, {{{', '.join(names[3:])}}}" if letter == "R" else ", ".join(names)
                types.append(kind)
                sent.append(f"({kind}){{{fields}}}")
            else:
                names, parts = [f"a{len(taken)}"], letter
                types.append(SENT[letter])
                sent.append(f"({SENT[letter]}){names[0]}")
            for n, part in zip(names, parts):
                taken.append(f"{C[part]} {n}".replace("* ", "*"))
                parameters.append(f"{n}: {FDG[part]}")
                given.append(n)
        c_result, c_sent, f_result = RESULTS[result]
        target = f'(id)objc_getClass("{of_class}")' if of_class else "(id)o"
        first = [] if of_class else ["void *o"]
        cast = f"(({c_sent} (*)({', '.join(['id', 'SEL'] + types)}))objc_msgSend)"
        value = "" if result == "-" else f"return ({c_result})" if c_result != c_sent else "return "
        code.append(f"{c_result} nemi_mtl_{name}({', '.join(first + taken) or 'void'}) {{ SELECTOR(\"{selector}\"); "
                    f"{value}{cast}({', '.join([target, 's'] + sent)}); }}\n".replace("* nemi", "*nemi"))
        f_first = [] if of_class else ["o: objc.id"]
        arrow = f" -> {f_result}" if f_result else ""
        if result in ("new", "get", "raw"):
            how = {"new": "own", "get": "take", "raw": "borrow"}[result]
            call = ", ".join(([] if of_class else ["o"]) + given)
            api.append(f'extern fn _{name}({", ".join(f_first + parameters)}) -> ptr = "nemi_mtl_{name}"\n'
                       f'fn {name}({", ".join(f_first + parameters)}) -> objc.id {{ return objc.{how}(_{name}({call})) }}\n')
        else:
            api.append(f'extern fn {name}({", ".join(f_first + parameters)}){arrow} = "nemi_mtl_{name}"\n')
    code.append("#endif\n")
    (HERE / "metal/api.c").write_text("".join(code))
    (HERE / "metal/api.fdg").write_text("".join(api))


if __name__ == "__main__":
    main()
