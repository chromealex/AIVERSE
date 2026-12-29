# CTests of the Fledge parts of this area: nemi_fledge_test(name [sources...]).
nemi_fledge_test(glsl_text)
nemi_fledge_test(virtual_pages engine/data/Json.cpp engine/core/Fixed.cpp)
nemi_fledge_test(gpu_shares)
nemi_fledge_test(gpu_choice)
nemi_fledge_test(texture_streams)
if(NOT EMSCRIPTEN)
    add_executable(nemi_fledge_gfx_cpu_tests tests/fledge/gfx_cpu.cpp)
    target_link_libraries(nemi_fledge_gfx_cpu_tests PRIVATE nemi_gfx_cpu)
    add_test(NAME fledge_gfx_cpu COMMAND nemi_fledge_gfx_cpu_tests)
endif()
# Graphics from Fledge (engine/fledge/gpu.fdg): what each call gives to a device, and a picture where there is Vulkan.
nemi_fledge_test(gpu_door)
