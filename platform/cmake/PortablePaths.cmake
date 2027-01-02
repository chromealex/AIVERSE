# Packaged builds must not carry configure-time paths of the machine that built them (path privacy rule,
# AGENTS.md): the source tree, the build tree or the user's home. NEMI_PORTABLE_PATHS=ON (set by the
# release packaging, docs/agents/contracts/release-site.md §8):
#   - NEMI_BAKED_SOURCE_DIR is empty, so NEMI_SOURCE_DIR / NEMI_STUDIO_SOURCE_DIR are "" and
#     platform::resolveEngineDir finds the engine next to the executable;
#   - NEMI_TEMPLATES_DIR is not compiled in (platform::templatesDir resolves it from the environment);
#   - __FILE__ and debug info name files relative to the source tree (build tree as build/).
# tools/release/package_engine.py refuses to package binaries that still contain such paths.
option(NEMI_PORTABLE_PATHS "Bake no source, build or home paths into binaries (release packages)" OFF)
if(NEMI_PORTABLE_PATHS)
    set(NEMI_BAKED_SOURCE_DIR "")
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" OR (NEMI_HEADLESS_ONLY AND CMAKE_C_COMPILER_ID MATCHES "GNU|Clang"))
        add_compile_options("-ffile-prefix-map=${PROJECT_SOURCE_DIR}/=" "-ffile-prefix-map=${CMAKE_BINARY_DIR}/=build/")
    elseif(MSVC)
        file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}/" _nemi_src_native)
        file(TO_NATIVE_PATH "${CMAKE_BINARY_DIR}/" _nemi_bin_native)
        add_compile_options("/d1trimfile:${_nemi_bin_native}" "/d1trimfile:${_nemi_src_native}")
    endif()
else()
    set(NEMI_BAKED_SOURCE_DIR "${PROJECT_SOURCE_DIR}")
endif()
