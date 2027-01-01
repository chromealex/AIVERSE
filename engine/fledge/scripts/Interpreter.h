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
#define NEMI_SCRIPT_API __attribute__((visibility("default")))
NEMI_SCRIPT_API NemiScript *nemi_script_compile(const char *, const NemiScriptBinding *, int32_t);
NEMI_SCRIPT_API NemiScript *nemi_script_open(const char *);
// Only open_live joins the current thread's CLI scope. A live handle belongs to
// this thread until close (cache eviction) or close_live (all remaining handles,
// including failed compilations). Call close_live before leaving the thread.
// On exhaustion open_live returns a diagnostic handle that consumes no slot.
enum { NEMI_SCRIPT_MAX_LIVE = 64 };
NEMI_SCRIPT_API NemiScript *nemi_script_open_live(const char *);
NEMI_SCRIPT_API void nemi_script_close_live(void);
NEMI_SCRIPT_API const char *nemi_script_error(NemiScript *);
// Four long inputs, then a result and at most one (seat,amount) pair per
// supplied player. Negative return means the entire call was discarded.
NEMI_SCRIPT_API int32_t nemi_script_tick(NemiScript *, const int64_t *inputs, const int64_t *players,
                                         int32_t count, int64_t *output, int32_t capacity);
NEMI_SCRIPT_API void nemi_script_close(NemiScript *);
#ifdef __cplusplus
}
#endif
