# Web build option: which model shader programs link before the first map frame on browsers without
# KHR_parallel_shader_compile (Android Chrome). Set by nemibuild from game.json
# packaging.targets.web.shaderWarmup; docs/startup-loading.md "Web shader warmup".
#   all               - every required type links during loading (default)
#   visible           - only types in the first camera view; the rest link after the first frame
#   after-first-frame - nothing links during loading; draws and the post-load queue link them
if(EMSCRIPTEN)
    set(NEMI_WEB_SHADER_WARMUP "all" CACHE STRING "Web shader warmup: all, visible or after-first-frame")
    set_property(CACHE NEMI_WEB_SHADER_WARMUP PROPERTY STRINGS all visible after-first-frame)
    if(NEMI_WEB_SHADER_WARMUP STREQUAL "all")
        set(_nemi_shader_warmup 0)
    elseif(NEMI_WEB_SHADER_WARMUP STREQUAL "visible")
        set(_nemi_shader_warmup 1)
    elseif(NEMI_WEB_SHADER_WARMUP STREQUAL "after-first-frame")
        set(_nemi_shader_warmup 2)
    else()
        message(FATAL_ERROR "NEMI_WEB_SHADER_WARMUP must be all, visible or after-first-frame")
    endif()
    set_property(SOURCE apps/client/ClientLoading.cpp APPEND PROPERTY
        COMPILE_DEFINITIONS NEMI_WEB_SHADER_WARMUP=${_nemi_shader_warmup})
endif()
