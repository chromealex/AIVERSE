#ifndef NEMI_RENDER_SDK_H
#define NEMI_RENDER_SDK_H
#include <stddef.h>
#include <stdint.h>
#ifdef _WIN32
#ifdef NEMI_RENDER_EXPORTS
#define NEMI_RENDER_API __declspec(dllexport)
#else
#define NEMI_RENDER_API __declspec(dllimport)
#endif
#else
#define NEMI_RENDER_API __attribute__((visibility("default")))
#endif
#ifdef __cplusplus
extern "C" {
#endif
typedef struct nemi_render_model nemi_render_model;
NEMI_RENDER_API uint32_t nemi_render_abi_version(void);
// Error message for the last failed call on this thread.
NEMI_RENDER_API const char* nemi_render_last_error(void);
// Path is UTF-8. On failure returns NULL. Release the immutable model after all calls finish.
NEMI_RENDER_API nemi_render_model* nemi_render_open(const char* path);
NEMI_RENDER_API void nemi_render_close(nemi_render_model* model);
// Returns 0 on success. Writes width*height*4 bytes of top-down RGBA8, only on success.
NEMI_RENDER_API int nemi_render_rgba8(const nemi_render_model* model,const char* backend,
    int width,int height,float yaw,float pitch,uint8_t* pixels,size_t capacity);
#ifdef __cplusplus
}
#endif
#endif
