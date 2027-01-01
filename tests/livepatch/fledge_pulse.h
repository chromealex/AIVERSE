// Test host for the Pulse scripts. Both entry points borrow the caller's data.
#pragma once
#include <fledge.h>

#ifdef __cplusplus
extern "C" {
#endif

// Release a successful result with fledge_free. Release diagnostics with fledge_free_error.
fledge_program* pulse_open(const char* source, char** error);
int pulse_tick(fledge_program* program, uint32_t now, int64_t period, int64_t amount,
               int64_t* pulse, char** error);

#ifdef __cplusplus
}
#endif
