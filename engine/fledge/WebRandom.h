/* Emscripten has no arc4random, which the runtime of Fledge calls in its form for WebAssembly: included before generated C by
   platform/cmake/Fledge.cmake and tools/fledge/object.sh. Weak, as each unit of the generated code brings it. */
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>
__attribute__((weak)) void arc4random_buf(void* to, size_t count) {
    for (size_t at = 0; at < count; at += 256) (void)!getentropy((char*)to + at, count - at < 256 ? count - at : 256);
}
__attribute__((weak)) uint32_t arc4random(void) {
    uint32_t x = 0;
    arc4random_buf(&x, sizeof x);
    return x;
}
