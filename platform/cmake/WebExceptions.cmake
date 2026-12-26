# Shared Web build policy; include before creating any C/C++ targets.
if(EMSCRIPTEN)
    set(NEMI_WEB_EXCEPTIONS "off" CACHE STRING "Web exception mode: off or wasm")
    set_property(CACHE NEMI_WEB_EXCEPTIONS PROPERTY STRINGS off wasm)
    if(NEMI_WEB_EXCEPTIONS STREQUAL "wasm")
        # Use the same exception/longjmp ABI across C (Lua), C++ and the linker.
        add_compile_options(-fwasm-exceptions)
        add_link_options(-fwasm-exceptions)
    elseif(NOT NEMI_WEB_EXCEPTIONS STREQUAL "off")
        message(FATAL_ERROR "NEMI_WEB_EXCEPTIONS must be off or wasm")
    endif()
endif()
