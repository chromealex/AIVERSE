/* What vulkan/shaders.fdg and tools/webgpu/fledge call in glslang. The library can be a DLL of its own (NEMI_FLEDGE_DLL), which cannot see the glslang of the
 * program, so the program gives it this table. Everywhere else the linker finds the functions and nobody needs these two files. */
#ifndef NEMI_GFX_FLEDGE_GLSLANG_HOST_H
#define NEMI_GFX_FLEDGE_GLSLANG_HOST_H
#include <stdint.h>

/* X(result, name, parameters, arguments); V: without a result */
#define NEMI_GLSLANG_HOST(X, V) \
    X(int, initialize_process, (void), ()) \
    X(const void *, default_resource, (void), ()) \
    X(void *, shader_create, (const void *input), (input)) \
    V(shader_delete, (void *shader), (shader)) \
    V(shader_set_options, (void *shader, int options), (shader, options)) \
    V(shader_set_preprocessed_code, (void *shader, const char *code), (shader, code)) \
    X(int, shader_parse, (void *shader, const void *input), (shader, input)) \
    X(const char *, shader_get_info_log, (void *shader), (shader)) \
    X(void *, program_create, (void), ()) \
    V(program_delete, (void *program), (program)) \
    V(program_add_shader, (void *program, void *shader), (program, shader)) \
    X(int, program_link, (void *program, int messages), (program, messages)) \
    X(const char *, program_get_info_log, (void *program), (program)) \
    X(int, program_map_io, (void *program), (program)) \
    X(int, program_map_io_with_resolver_and_mapper, (void *program, void *resolver, void *mapper), (program, resolver, mapper)) \
    V(program_SPIRV_generate_with_options, (void *program, int stage, void *options), (program, stage, options)) \
    X(uint64_t, program_SPIRV_get_size, (void *program), (program)) \
    X(unsigned *, program_SPIRV_get_ptr, (void *program), (program)) \
    X(void *, glsl_mapper_create, (void), ()) \
    V(glsl_mapper_delete, (void *mapper), (mapper)) \
    X(void *, glsl_resolver_create, (void *program, int stage), (program, stage)) \
    V(glsl_resolver_delete, (void *resolver), (resolver))

#define NEMI_X(result, name, parameters, arguments) result (*name) parameters;
#define NEMI_V(name, parameters, arguments) void (*name) parameters;
typedef struct nemi_glslang_host {
    NEMI_GLSLANG_HOST(NEMI_X, NEMI_V)
} nemi_glslang_host;
#undef NEMI_X
#undef NEMI_V

#ifdef __cplusplus
extern "C"
#endif
void nemi_glslang_bind(const nemi_glslang_host *host);
#endif
