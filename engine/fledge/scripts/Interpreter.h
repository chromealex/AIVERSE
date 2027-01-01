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
NEMI_SCRIPT_API const char *nemi_script_error(NemiScript *);
// Four long inputs, then a result and at most one (seat,amount) pair per
// supplied player. Negative return means the entire call was discarded.
NEMI_SCRIPT_API int32_t nemi_script_tick(NemiScript *, const int64_t *inputs, const int64_t *players,
                                         int32_t count, int64_t *output, int32_t capacity);
NEMI_SCRIPT_API void nemi_script_close(NemiScript *);
#ifdef __cplusplus
}
#endif
