#pragma once
#include <stdint.h>
#include <fledge.h>

#ifdef __cplusplus
extern "C" {
#endif

// Context-local bindings supplied by a trusted C or C++ extension. The
// callback and its data must remain valid until nemi_script_close.
typedef struct NemiScript NemiScript;
typedef struct { const char *signature; fledge_host_fn call; void *user; } NemiScriptBinding;
#if defined(NEMI_SCRIPT_HAS_BINDINGS) && NEMI_SCRIPT_HAS_BINDINGS
// Supplied at link time by the trusted project. The ID is borrowed only
// during this call. Return a binding count, zero for none, negative on error.
int32_t nemi_script_bindings(const char *id, const NemiScriptBinding **bindings);
#endif
#define NEMI_SCRIPT_API __attribute__((visibility("default")))
NEMI_SCRIPT_API NemiScript *nemi_script_compile(const char *, const NemiScriptBinding *, int32_t);
NEMI_SCRIPT_API NemiScript *nemi_script_open(const char *);
// open_live and open_module join the current thread's CLI scope. A live handle belongs to
// this thread until close (cache eviction) or close_live (all remaining handles,
// including failed compilations). Call close_live before leaving the thread.
// On exhaustion both return a diagnostic handle that consumes no slot.
enum { NEMI_SCRIPT_MAX_LIVE = 64 };
NEMI_SCRIPT_API NemiScript *nemi_script_open_live(const char *);
// Only open_module consults the optional project provider. Callers must
// reject embedded NULs before converting their IDs to C strings.
NEMI_SCRIPT_API NemiScript *nemi_script_open_module(const char *id, const char *source);
NEMI_SCRIPT_API void nemi_script_close_live(void);
NEMI_SCRIPT_API const char *nemi_script_error(NemiScript *);
// Four long inputs, then a result and at most one (seat,amount) pair per
// supplied player. Negative return means the entire call was discarded.
NEMI_SCRIPT_API int32_t nemi_script_tick(NemiScript *, const int64_t *inputs, const int64_t *players,
                                         int32_t count, int64_t *output, int32_t capacity);
// hooks() is optional for existing tick-only programs. For order callbacks,
// use a detached packet from script_order.words, valid only during the call.
// On success output follows the tick layout and accepted receives 0 or 1.
NEMI_SCRIPT_API int32_t nemi_script_hooks(NemiScript *);
NEMI_SCRIPT_API int32_t nemi_script_order(NemiScript *, int32_t hook, const char *name,
    const int64_t *words, int32_t length, const int64_t *inputs, const int64_t *players,
    int32_t count, int64_t *output, int32_t capacity, int64_t *accepted);
NEMI_SCRIPT_API void nemi_script_close(NemiScript *);
#ifdef __cplusplus
}
#endif
