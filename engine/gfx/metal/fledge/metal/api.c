// Written by bind.py from messages.txt. Do not edit.
#include <stdint.h>
#include <stdlib.h>
#if defined(__APPLE__)
#include <TargetConditionals.h>
#include <objc/message.h>
#include <objc/runtime.h>
typedef struct { int64_t a, b, c; } Size3;
typedef struct { Size3 at, size; } Region6;
typedef struct { int64_t a, b; } Range2;
typedef struct { double a, b, c, d; } Color4;
typedef struct { double a, b, c, d, e, f; } Viewport6;
typedef struct { int64_t a, b, c, d; } Scissor4;
typedef struct { double a, b; } Extent2;
int64_t nemi_mtl_get(const int64_t *p, int32_t i) { return p[i]; }
void nemi_mtl_put(int64_t *p, int32_t i, int64_t v) { p[i] = v; }
double nemi_mtl_get_double(const double *p, int32_t i) { return p[i]; }
void nemi_mtl_put_double(double *p, int32_t i, double v) { p[i] = v; }
float nemi_mtl_get_float(const float *p, int32_t i) { return p[i]; }
void nemi_mtl_put_float(float *p, int32_t i, float v) { p[i] = v; }
void *nemi_mtl_pointer(int64_t v) { return (void *)(intptr_t)v; }
int64_t nemi_mtl_address(void *p) { return (int64_t)(intptr_t)p; }
void *nemi_mtl_offset(char *p, int64_t n) { return p + n; }
_Bool nemi_mtl_is_null(const void *p) { return !p; }
int32_t nemi_mtl_get_int(const int32_t *p, int64_t i) { return p[i]; }
void nemi_mtl_put_int(int32_t *p, int64_t i, int32_t v) { p[i] = v; }

// Compiling on threads of Metal: the block writes down what came, and says so last.
typedef struct { int64_t done; void *result, *error; } Job;
extern void *objc_retain(void *);
extern void objc_release(void *);
void *nemi_mtl_job(void) { return calloc(1, sizeof(Job)); }
int32_t nemi_mtl_job_done(Job *j) { return (int32_t)__atomic_load_n(&j->done, __ATOMIC_ACQUIRE); }
void *nemi_mtl_job_result(Job *j) { return j->result; }
void *nemi_mtl_job_error(Job *j) { return j->error; }
void nemi_mtl_job_free(Job *j) { if (j->result) objc_release(j->result); if (j->error) objc_release(j->error); free(j); }
static void finish(Job *j, void *result, void *error) {
    j->result = result ? objc_retain(result) : 0;
    j->error = error ? objc_retain(error) : 0;
    __atomic_store_n(&j->done, 1, __ATOMIC_RELEASE);
}
void nemi_mtl_job_library(void *device, void *source, Job *j) {
    ((void (*)(id, SEL, id, id, id))objc_msgSend)((id)device, sel_registerName("newLibraryWithSource:options:completionHandler:"), (id)source, 0,
        (id)^(void *library, void *error) { finish(j, library, error); });
}
void nemi_mtl_job_pipeline(void *device, void *desc, int64_t options, Job *j) {
    ((void (*)(id, SEL, id, uint64_t, id))objc_msgSend)((id)device,
        sel_registerName("newRenderPipelineStateWithDescriptor:options:completionHandler:"), (id)desc, (uint64_t)options,
        (id)^(void *state, void *reflection, void *error) { (void)reflection; finish(j, state, error); });
}
extern void *MTLCreateSystemDefaultDevice(void);
#if TARGET_OS_OSX
extern void *MTLCopyAllDevices(void);
void *nemi_mtl_all_devices(void) { return MTLCopyAllDevices(); }
#else
void *nemi_mtl_all_devices(void) { return 0; }
#endif
extern id const MTLCommonCounterSetTimestamp __attribute__((weak_import));
void *nemi_mtl_timestamps(void) { return &MTLCommonCounterSetTimestamp ? (void *)MTLCommonCounterSetTimestamp : 0; }
#define SELECTOR(name) static SEL s; if (!s) s = sel_registerName(name)
void *nemi_mtl_new_buffer(void *o, int64_t a0, int64_t a1) { SELECTOR("newBufferWithLength:options:"); return (void *)((id (*)(id, SEL, int64_t, int64_t))objc_msgSend)((id)o, s, (int64_t)a0, (int64_t)a1); }
void *nemi_mtl_new_buffer_with(void *o, void *a0, int64_t a1, int64_t a2) { SELECTOR("newBufferWithBytes:length:options:"); return (void *)((id (*)(id, SEL, void *, int64_t, int64_t))objc_msgSend)((id)o, s, (void *)a0, (int64_t)a1, (int64_t)a2); }
void *nemi_mtl_new_queue(void *o) { SELECTOR("newCommandQueue"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_new_texture(void *o, void *a0) { SELECTOR("newTextureWithDescriptor:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_mtl_new_sampler(void *o, void *a0) { SELECTOR("newSamplerStateWithDescriptor:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_mtl_new_depth_state(void *o, void *a0) { SELECTOR("newDepthStencilStateWithDescriptor:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_mtl_new_library(void *o, void *a0, void *a1, void *a2) { SELECTOR("newLibraryWithSource:options:error:"); return (void *)((id (*)(id, SEL, id, id, void *))objc_msgSend)((id)o, s, (id)a0, (id)a1, (void *)a2); }
void *nemi_mtl_new_packed(void *o, void *a0, void *a1) { SELECTOR("newLibraryWithData:error:"); return (void *)((id (*)(id, SEL, id, void *))objc_msgSend)((id)o, s, (id)a0, (void *)a1); }
void *nemi_mtl_new_archive(void *o, void *a0, void *a1) { SELECTOR("newBinaryArchiveWithDescriptor:error:"); return (void *)((id (*)(id, SEL, id, void *))objc_msgSend)((id)o, s, (id)a0, (void *)a1); }
void *nemi_mtl_new_function(void *o, void *a0) { SELECTOR("newFunctionWithName:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_mtl_new_compute_state(void *o, void *a0, void *a1) { SELECTOR("newComputePipelineStateWithFunction:error:"); return (void *)((id (*)(id, SEL, id, void *))objc_msgSend)((id)o, s, (id)a0, (void *)a1); }
void *nemi_mtl_new_render_state(void *o, void *a0, int64_t a1, void *a2, void *a3) { SELECTOR("newRenderPipelineStateWithDescriptor:options:reflection:error:"); return (void *)((id (*)(id, SEL, id, int64_t, void *, void *))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (void *)a2, (void *)a3); }
void *nemi_mtl_new_argument_encoder(void *o, int64_t a0) { SELECTOR("newArgumentEncoderWithBufferIndex:"); return (void *)((id (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
_Bool nemi_mtl_supports_samples(void *o, int64_t a0) { SELECTOR("supportsTextureSampleCount:"); return (_Bool)((BOOL (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
_Bool nemi_mtl_supports_family(void *o, int64_t a0) { SELECTOR("supportsFamily:"); return (_Bool)((BOOL (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
_Bool nemi_mtl_supports_bc(void *o) { SELECTOR("supportsBCTextureCompression"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_mtl_argument_buffers(void *o) { SELECTOR("argumentBuffersSupport"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_name(void *o) { SELECTOR("name"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_mtl_responds(void *o, void *a0) { SELECTOR("respondsToSelector:"); return (_Bool)((BOOL (*)(id, SEL, void *))objc_msgSend)((id)o, s, (void *)a0); }
int64_t nemi_mtl_max_threads(void *o) { SELECTOR("maxTotalThreadsPerThreadgroup"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_mtl_low_power(void *o) { SELECTOR("isLowPower"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_mtl_headless(void *o) { SELECTOR("isHeadless"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_mtl_removable(void *o) { SELECTOR("isRemovable"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_mtl_working_set(void *o) { SELECTOR("recommendedMaxWorkingSetSize"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_description(void *o) { SELECTOR("localizedDescription"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_contents(void *o) { SELECTOR("contents"); return ((void * (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_mtl_length(void *o) { SELECTOR("length"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_label(void *o, void *a0) { SELECTOR("setLabel:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
int64_t nemi_mtl_gpu_address(void *o) { SELECTOR("gpuAddress"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_mtl_resource_id(void *o) { SELECTOR("gpuResourceID"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_at_index(void *o, int64_t a0) { SELECTOR("objectAtIndexedSubscript:"); return (void *)((id (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
int64_t nemi_mtl_count(void *o) { SELECTOR("count"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_object_at(void *o, int64_t a0) { SELECTOR("objectAtIndex:"); return (void *)((id (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_mtl_command_buffer(void *o) { SELECTOR("commandBuffer"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_commit(void *o) { SELECTOR("commit"); ((void (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_mtl_status(void *o) { SELECTOR("status"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_error(void *o) { SELECTOR("error"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
double nemi_mtl_gpu_start(void *o) { SELECTOR("GPUStartTime"); return ((double (*)(id, SEL))objc_msgSend)((id)o, s); }
double nemi_mtl_gpu_end(void *o) { SELECTOR("GPUEndTime"); return ((double (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_present(void *o, void *a0) { SELECTOR("presentDrawable:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_mtl_blit_encoder(void *o) { SELECTOR("blitCommandEncoder"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_compute_encoder(void *o) { SELECTOR("computeCommandEncoder"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_render_encoder(void *o, void *a0) { SELECTOR("renderCommandEncoderWithDescriptor:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_end_encoding(void *o) { SELECTOR("endEncoding"); ((void (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_use_resource(void *o, void *a0, int64_t a1) { SELECTOR("useResource:usage:"); ((void (*)(id, SEL, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1); }
void nemi_mtl_copy_buffer(void *o, void *a0, int64_t a1, void *a2, int64_t a3, int64_t a4) { SELECTOR("copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:"); ((void (*)(id, SEL, id, int64_t, id, int64_t, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (id)a2, (int64_t)a3, (int64_t)a4); }
void nemi_mtl_copy_texture_to_buffer(void *o, void *a0, int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, int64_t a7, int64_t a8, void *a9, int64_t a10, int64_t a11, int64_t a12) { SELECTOR("copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:"); ((void (*)(id, SEL, id, int64_t, int64_t, Size3, Size3, id, int64_t, int64_t, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (int64_t)a2, (Size3){a3, a4, a5}, (Size3){a6, a7, a8}, (id)a9, (int64_t)a10, (int64_t)a11, (int64_t)a12); }
void nemi_mtl_copy_buffer_to_texture(void *o, void *a0, int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, void *a7, int64_t a8, int64_t a9, int64_t a10, int64_t a11, int64_t a12) { SELECTOR("copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:"); ((void (*)(id, SEL, id, int64_t, int64_t, int64_t, Size3, id, int64_t, int64_t, Size3))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (int64_t)a2, (int64_t)a3, (Size3){a4, a5, a6}, (id)a7, (int64_t)a8, (int64_t)a9, (Size3){a10, a11, a12}); }
void nemi_mtl_copy_texture(void *o, void *a0, int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, int64_t a7, int64_t a8, void *a9, int64_t a10, int64_t a11, int64_t a12, int64_t a13, int64_t a14) { SELECTOR("copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:"); ((void (*)(id, SEL, id, int64_t, int64_t, Size3, Size3, id, int64_t, int64_t, Size3))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (int64_t)a2, (Size3){a3, a4, a5}, (Size3){a6, a7, a8}, (id)a9, (int64_t)a10, (int64_t)a11, (Size3){a12, a13, a14}); }
void nemi_mtl_generate_mips(void *o, void *a0) { SELECTOR("generateMipmapsForTexture:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_replace(void *o, int64_t a0, int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, void *a7, int64_t a8) { SELECTOR("replaceRegion:mipmapLevel:withBytes:bytesPerRow:"); ((void (*)(id, SEL, Region6, int64_t, void *, int64_t))objc_msgSend)((id)o, s, (Region6){{a0, a1, a2}, {a3, a4, a5}}, (int64_t)a6, (void *)a7, (int64_t)a8); }
void nemi_mtl_replace_slice(void *o, int64_t a0, int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, int64_t a7, void *a8, int64_t a9, int64_t a10) { SELECTOR("replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:"); ((void (*)(id, SEL, Region6, int64_t, int64_t, void *, int64_t, int64_t))objc_msgSend)((id)o, s, (Region6){{a0, a1, a2}, {a3, a4, a5}}, (int64_t)a6, (int64_t)a7, (void *)a8, (int64_t)a9, (int64_t)a10); }
void *nemi_mtl_new_view(void *o, int64_t a0, int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5) { SELECTOR("newTextureViewWithPixelFormat:textureType:levels:slices:"); return (void *)((id (*)(id, SEL, int64_t, int64_t, Range2, Range2))objc_msgSend)((id)o, s, (int64_t)a0, (int64_t)a1, (Range2){a2, a3}, (Range2){a4, a5}); }
int64_t nemi_mtl_pixel_format(void *o) { SELECTOR("pixelFormat"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_mtl_texture_type(void *o) { SELECTOR("textureType"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_mtl_width(void *o) { SELECTOR("width"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_mtl_height(void *o) { SELECTOR("height"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_mtl_framebuffer_only(void *o) { SELECTOR("isFramebufferOnly"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_type(void *o, int64_t a0) { SELECTOR("setTextureType:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_pixel_format(void *o, int64_t a0) { SELECTOR("setPixelFormat:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_sample_count(void *o, int64_t a0) { SELECTOR("setSampleCount:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_width(void *o, int64_t a0) { SELECTOR("setWidth:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_height(void *o, int64_t a0) { SELECTOR("setHeight:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_depth(void *o, int64_t a0) { SELECTOR("setDepth:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_array_length(void *o, int64_t a0) { SELECTOR("setArrayLength:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_mip_count(void *o, int64_t a0) { SELECTOR("setMipmapLevelCount:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_usage(void *o, int64_t a0) { SELECTOR("setUsage:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_storage_mode(void *o, int64_t a0) { SELECTOR("setStorageMode:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_argument_buffers(void *o, _Bool a0) { SELECTOR("setSupportArgumentBuffers:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_mtl_set_min_filter(void *o, int64_t a0) { SELECTOR("setMinFilter:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_mag_filter(void *o, int64_t a0) { SELECTOR("setMagFilter:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_mip_filter(void *o, int64_t a0) { SELECTOR("setMipFilter:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_s(void *o, int64_t a0) { SELECTOR("setSAddressMode:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_t(void *o, int64_t a0) { SELECTOR("setTAddressMode:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_r(void *o, int64_t a0) { SELECTOR("setRAddressMode:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_lod_min(void *o, float a0) { SELECTOR("setLodMinClamp:"); ((void (*)(id, SEL, float))objc_msgSend)((id)o, s, (float)a0); }
void nemi_mtl_set_lod_max(void *o, float a0) { SELECTOR("setLodMaxClamp:"); ((void (*)(id, SEL, float))objc_msgSend)((id)o, s, (float)a0); }
void nemi_mtl_set_anisotropy(void *o, int64_t a0) { SELECTOR("setMaxAnisotropy:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_compare(void *o, int64_t a0) { SELECTOR("setCompareFunction:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_vertex_function(void *o, void *a0) { SELECTOR("setVertexFunction:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_fragment_function(void *o, void *a0) { SELECTOR("setFragmentFunction:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_vertex_descriptor(void *o, void *a0) { SELECTOR("setVertexDescriptor:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_mtl_vertex_descriptor(void *o) { SELECTOR("vertexDescriptor"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_attributes(void *o) { SELECTOR("attributes"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_layouts(void *o) { SELECTOR("layouts"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_colors(void *o) { SELECTOR("colorAttachments"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_format(void *o, int64_t a0) { SELECTOR("setFormat:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_offset(void *o, int64_t a0) { SELECTOR("setOffset:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_buffer_index(void *o, int64_t a0) { SELECTOR("setBufferIndex:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_stride(void *o, int64_t a0) { SELECTOR("setStride:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_step(void *o, int64_t a0) { SELECTOR("setStepFunction:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_raster_samples(void *o, int64_t a0) { SELECTOR("setRasterSampleCount:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_indirect(void *o, _Bool a0) { SELECTOR("setSupportIndirectCommandBuffers:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
_Bool nemi_mtl_takes_indirect(void *o) { SELECTOR("supportIndirectCommandBuffers"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_depth_format(void *o, int64_t a0) { SELECTOR("setDepthAttachmentPixelFormat:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_write_mask(void *o, int64_t a0) { SELECTOR("setWriteMask:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_blending(void *o, _Bool a0) { SELECTOR("setBlendingEnabled:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_mtl_set_blend_op(void *o, int64_t a0) { SELECTOR("setRgbBlendOperation:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_alpha_op(void *o, int64_t a0) { SELECTOR("setAlphaBlendOperation:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_from(void *o, int64_t a0) { SELECTOR("setSourceRGBBlendFactor:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_to(void *o, int64_t a0) { SELECTOR("setDestinationRGBBlendFactor:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_alpha_from(void *o, int64_t a0) { SELECTOR("setSourceAlphaBlendFactor:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_alpha_to(void *o, int64_t a0) { SELECTOR("setDestinationAlphaBlendFactor:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_depth_compare(void *o, int64_t a0) { SELECTOR("setDepthCompareFunction:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_depth_write(void *o, _Bool a0) { SELECTOR("setDepthWriteEnabled:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void *nemi_mtl_pass_descriptor(void *o) { SELECTOR("renderPassDescriptor"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_depth_attachment(void *o) { SELECTOR("depthAttachment"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_texture(void *o, void *a0) { SELECTOR("setTexture:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_level(void *o, int64_t a0) { SELECTOR("setLevel:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_slice(void *o, int64_t a0) { SELECTOR("setSlice:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_load(void *o, int64_t a0) { SELECTOR("setLoadAction:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_store(void *o, int64_t a0) { SELECTOR("setStoreAction:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_resolve_texture(void *o, void *a0) { SELECTOR("setResolveTexture:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_resolve_level(void *o, int64_t a0) { SELECTOR("setResolveLevel:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_resolve_slice(void *o, int64_t a0) { SELECTOR("setResolveSlice:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_clear_color(void *o, double a0, double a1, double a2, double a3) { SELECTOR("setClearColor:"); ((void (*)(id, SEL, Color4))objc_msgSend)((id)o, s, (Color4){a0, a1, a2, a3}); }
void nemi_mtl_set_clear_depth(void *o, double a0) { SELECTOR("setClearDepth:"); ((void (*)(id, SEL, double))objc_msgSend)((id)o, s, (double)a0); }
void nemi_mtl_set_winding(void *o, int64_t a0) { SELECTOR("setFrontFacingWinding:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_viewport(void *o, double a0, double a1, double a2, double a3, double a4, double a5) { SELECTOR("setViewport:"); ((void (*)(id, SEL, Viewport6))objc_msgSend)((id)o, s, (Viewport6){a0, a1, a2, a3, a4, a5}); }
void nemi_mtl_set_scissor(void *o, int64_t a0, int64_t a1, int64_t a2, int64_t a3) { SELECTOR("setScissorRect:"); ((void (*)(id, SEL, Scissor4))objc_msgSend)((id)o, s, (Scissor4){a0, a1, a2, a3}); }
void nemi_mtl_set_render_state(void *o, void *a0) { SELECTOR("setRenderPipelineState:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_depth_state(void *o, void *a0) { SELECTOR("setDepthStencilState:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_cull(void *o, int64_t a0) { SELECTOR("setCullMode:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_bias(void *o, float a0, float a1, float a2) { SELECTOR("setDepthBias:slopeScale:clamp:"); ((void (*)(id, SEL, float, float, float))objc_msgSend)((id)o, s, (float)a0, (float)a1, (float)a2); }
void nemi_mtl_set_vertex_buffer(void *o, void *a0, int64_t a1, int64_t a2) { SELECTOR("setVertexBuffer:offset:atIndex:"); ((void (*)(id, SEL, id, int64_t, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (int64_t)a2); }
void nemi_mtl_set_fragment_buffer(void *o, void *a0, int64_t a1, int64_t a2) { SELECTOR("setFragmentBuffer:offset:atIndex:"); ((void (*)(id, SEL, id, int64_t, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (int64_t)a2); }
void nemi_mtl_set_vertex_bytes(void *o, void *a0, int64_t a1, int64_t a2) { SELECTOR("setVertexBytes:length:atIndex:"); ((void (*)(id, SEL, void *, int64_t, int64_t))objc_msgSend)((id)o, s, (void *)a0, (int64_t)a1, (int64_t)a2); }
void nemi_mtl_set_fragment_bytes(void *o, void *a0, int64_t a1, int64_t a2) { SELECTOR("setFragmentBytes:length:atIndex:"); ((void (*)(id, SEL, void *, int64_t, int64_t))objc_msgSend)((id)o, s, (void *)a0, (int64_t)a1, (int64_t)a2); }
void nemi_mtl_set_vertex_texture(void *o, void *a0, int64_t a1) { SELECTOR("setVertexTexture:atIndex:"); ((void (*)(id, SEL, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1); }
void nemi_mtl_set_fragment_texture(void *o, void *a0, int64_t a1) { SELECTOR("setFragmentTexture:atIndex:"); ((void (*)(id, SEL, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1); }
void nemi_mtl_set_vertex_sampler(void *o, void *a0, int64_t a1) { SELECTOR("setVertexSamplerState:atIndex:"); ((void (*)(id, SEL, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1); }
void nemi_mtl_set_fragment_sampler(void *o, void *a0, int64_t a1) { SELECTOR("setFragmentSamplerState:atIndex:"); ((void (*)(id, SEL, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1); }
void nemi_mtl_draw(void *o, int64_t a0, int64_t a1, int64_t a2) { SELECTOR("drawPrimitives:vertexStart:vertexCount:"); ((void (*)(id, SEL, int64_t, int64_t, int64_t))objc_msgSend)((id)o, s, (int64_t)a0, (int64_t)a1, (int64_t)a2); }
void nemi_mtl_draw_indexed(void *o, int64_t a0, int64_t a1, int64_t a2, void *a3, int64_t a4, int64_t a5, int64_t a6, int64_t a7) { SELECTOR("drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:"); ((void (*)(id, SEL, int64_t, int64_t, int64_t, id, int64_t, int64_t, int64_t, int64_t))objc_msgSend)((id)o, s, (int64_t)a0, (int64_t)a1, (int64_t)a2, (id)a3, (int64_t)a4, (int64_t)a5, (int64_t)a6, (int64_t)a7); }
void nemi_mtl_draw_indirect(void *o, int64_t a0, int64_t a1, void *a2, int64_t a3, void *a4, int64_t a5) { SELECTOR("drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:"); ((void (*)(id, SEL, int64_t, int64_t, id, int64_t, id, int64_t))objc_msgSend)((id)o, s, (int64_t)a0, (int64_t)a1, (id)a2, (int64_t)a3, (id)a4, (int64_t)a5); }
void nemi_mtl_use_resource_in(void *o, void *a0, int64_t a1, int64_t a2) { SELECTOR("useResource:usage:stages:"); ((void (*)(id, SEL, id, int64_t, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (int64_t)a2); }
void nemi_mtl_push_group(void *o, void *a0) { SELECTOR("pushDebugGroup:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_pop_group(void *o) { SELECTOR("popDebugGroup"); ((void (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_mesh_function(void *o, void *a0) { SELECTOR("setMeshFunction:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_mesh_threads(void *o, int64_t a0) { SELECTOR("setMaxTotalThreadsPerMeshThreadgroup:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_language(void *o, int64_t a0) { SELECTOR("setLanguageVersion:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_mtl_new_mesh_state(void *o, void *a0, int64_t a1, void *a2, void *a3) { SELECTOR("newRenderPipelineStateWithMeshDescriptor:options:reflection:error:"); return (void *)((id (*)(id, SEL, id, int64_t, void *, void *))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (void *)a2, (void *)a3); }
void nemi_mtl_set_mesh_buffer(void *o, void *a0, int64_t a1, int64_t a2) { SELECTOR("setMeshBuffer:offset:atIndex:"); ((void (*)(id, SEL, id, int64_t, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (int64_t)a2); }
void nemi_mtl_set_mesh_bytes(void *o, void *a0, int64_t a1, int64_t a2) { SELECTOR("setMeshBytes:length:atIndex:"); ((void (*)(id, SEL, void *, int64_t, int64_t))objc_msgSend)((id)o, s, (void *)a0, (int64_t)a1, (int64_t)a2); }
void nemi_mtl_draw_mesh(void *o, int64_t a0, int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, int64_t a7, int64_t a8) { SELECTOR("drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:"); ((void (*)(id, SEL, Size3, Size3, Size3))objc_msgSend)((id)o, s, (Size3){a0, a1, a2}, (Size3){a3, a4, a5}, (Size3){a6, a7, a8}); }
void nemi_mtl_timestamps_of(void *o, void *a0, void *a1) { SELECTOR("sampleTimestamps:gpuTimestamp:"); ((void (*)(id, SEL, void *, void *))objc_msgSend)((id)o, s, (void *)a0, (void *)a1); }
_Bool nemi_mtl_supports_counters(void *o, int64_t a0) { SELECTOR("supportsCounterSampling:"); return (_Bool)((BOOL (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_mtl_counter_sets(void *o) { SELECTOR("counterSets"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_mtl_equals(void *o, void *a0) { SELECTOR("isEqual:"); return (_Bool)((BOOL (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_counter_set(void *o, void *a0) { SELECTOR("setCounterSet:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_count(void *o, int64_t a0) { SELECTOR("setSampleCount:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_mtl_new_samples(void *o, void *a0, void *a1) { SELECTOR("newCounterSampleBufferWithDescriptor:error:"); return (void *)((id (*)(id, SEL, id, void *))objc_msgSend)((id)o, s, (id)a0, (void *)a1); }
void *nemi_mtl_resolve(void *o, int64_t a0, int64_t a1) { SELECTOR("resolveCounterRange:"); return (void *)((id (*)(id, SEL, Range2))objc_msgSend)((id)o, s, (Range2){a0, a1}); }
void *nemi_mtl_bytes(void *o) { SELECTOR("bytes"); return ((void * (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_sample_attachments(void *o) { SELECTOR("sampleBufferAttachments"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_samples(void *o, void *a0) { SELECTOR("setSampleBuffer:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_vertex_start(void *o, int64_t a0) { SELECTOR("setStartOfVertexSampleIndex:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_vertex_end(void *o, int64_t a0) { SELECTOR("setEndOfVertexSampleIndex:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_fragment_start(void *o, int64_t a0) { SELECTOR("setStartOfFragmentSampleIndex:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_fragment_end(void *o, int64_t a0) { SELECTOR("setEndOfFragmentSampleIndex:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_encoder_start(void *o, int64_t a0) { SELECTOR("setStartOfEncoderSampleIndex:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_encoder_end(void *o, int64_t a0) { SELECTOR("setEndOfEncoderSampleIndex:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_mtl_compute_pass(void *o) { SELECTOR("computePassDescriptor"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_dispatch_type(void *o, int64_t a0) { SELECTOR("setDispatchType:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_mtl_compute_encoder_with(void *o, void *a0) { SELECTOR("computeCommandEncoderWithDescriptor:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_mtl_blit_pass(void *o) { SELECTOR("blitPassDescriptor"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_blit_encoder_with(void *o, void *a0) { SELECTOR("blitCommandEncoderWithDescriptor:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_fill_buffer(void *o, void *a0, int64_t a1, int64_t a2, int64_t a3) { SELECTOR("fillBuffer:range:value:"); ((void (*)(id, SEL, id, Range2, uint8_t))objc_msgSend)((id)o, s, (id)a0, (Range2){a1, a2}, (uint8_t)a3); }
void nemi_mtl_sample(void *o, void *a0, int64_t a1, _Bool a2) { SELECTOR("sampleCountersInBuffer:atSampleIndex:withBarrier:"); ((void (*)(id, SEL, id, int64_t, BOOL))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (BOOL)a2); }
void *nemi_mtl_next_drawable(void *o) { SELECTOR("nextDrawable"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_drawable_texture(void *o) { SELECTOR("texture"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_drawable_size(void *o, double a0, double a1) { SELECTOR("setDrawableSize:"); ((void (*)(id, SEL, Extent2))objc_msgSend)((id)o, s, (Extent2){a0, a1}); }
void nemi_mtl_set_framebuffer_only(void *o, _Bool a0) { SELECTOR("setFramebufferOnly:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_mtl_set_device(void *o, void *a0) { SELECTOR("setDevice:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_mtl_device_of(void *o) { SELECTOR("device"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_shared_captures(void *o) { SELECTOR("sharedCaptureManager"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_mtl_supports_destination(void *o, int64_t a0) { SELECTOR("supportsDestination:"); return (_Bool)((BOOL (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_capture_object(void *o, void *a0) { SELECTOR("setCaptureObject:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_destination(void *o, int64_t a0) { SELECTOR("setDestination:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_output(void *o, void *a0) { SELECTOR("setOutputURL:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_mtl_file_url(void *o, void *a0) { SELECTOR("fileURLWithPath:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
_Bool nemi_mtl_start_capture(void *o, void *a0, void *a1) { SELECTOR("startCaptureWithDescriptor:error:"); return (_Bool)((BOOL (*)(id, SEL, id, void *))objc_msgSend)((id)o, s, (id)a0, (void *)a1); }
void nemi_mtl_stop_capture(void *o) { SELECTOR("stopCapture"); ((void (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_fast_math(void *o, _Bool a0) { SELECTOR("setFastMathEnabled:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_mtl_set_math_mode(void *o, int64_t a0) { SELECTOR("setMathMode:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_mtl_new_compute_from(void *o, void *a0, void *a1) { SELECTOR("newComputePipelineStateWithFunction:error:"); return (void *)((id (*)(id, SEL, id, void *))objc_msgSend)((id)o, s, (id)a0, (void *)a1); }
void nemi_mtl_set_compute_state(void *o, void *a0) { SELECTOR("setComputePipelineState:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_buffer(void *o, void *a0, int64_t a1, int64_t a2) { SELECTOR("setBuffer:offset:atIndex:"); ((void (*)(id, SEL, id, int64_t, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (int64_t)a2); }
void nemi_mtl_set_compute_texture(void *o, void *a0, int64_t a1) { SELECTOR("setTexture:atIndex:"); ((void (*)(id, SEL, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1); }
void nemi_mtl_set_bytes(void *o, void *a0, int64_t a1, int64_t a2) { SELECTOR("setBytes:length:atIndex:"); ((void (*)(id, SEL, void *, int64_t, int64_t))objc_msgSend)((id)o, s, (void *)a0, (int64_t)a1, (int64_t)a2); }
void nemi_mtl_dispatch(void *o, int64_t a0, int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5) { SELECTOR("dispatchThreadgroups:threadsPerThreadgroup:"); ((void (*)(id, SEL, Size3, Size3))objc_msgSend)((id)o, s, (Size3){a0, a1, a2}, (Size3){a3, a4, a5}); }
void nemi_mtl_dispatch_indirect(void *o, void *a0, int64_t a1, int64_t a2, int64_t a3, int64_t a4) { SELECTOR("dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:"); ((void (*)(id, SEL, id, int64_t, Size3))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (Size3){a2, a3, a4}); }
void nemi_mtl_barrier(void *o, int64_t a0) { SELECTOR("memoryBarrierWithScope:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_command_types(void *o, int64_t a0) { SELECTOR("setCommandTypes:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_inherit_buffers(void *o, _Bool a0) { SELECTOR("setInheritBuffers:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_mtl_set_inherit_state(void *o, _Bool a0) { SELECTOR("setInheritPipelineState:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_mtl_set_vertex_most(void *o, int64_t a0) { SELECTOR("setMaxVertexBufferBindCount:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_fragment_most(void *o, int64_t a0) { SELECTOR("setMaxFragmentBufferBindCount:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_mtl_new_commands(void *o, void *a0, int64_t a1, int64_t a2) { SELECTOR("newIndirectCommandBufferWithDescriptor:maxCommandCount:options:"); return (void *)((id (*)(id, SEL, id, int64_t, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1, (int64_t)a2); }
void nemi_mtl_reset_commands(void *o, int64_t a0, int64_t a1) { SELECTOR("resetWithRange:"); ((void (*)(id, SEL, Range2))objc_msgSend)((id)o, s, (Range2){a0, a1}); }
void *nemi_mtl_command_at(void *o, int64_t a0) { SELECTOR("indirectRenderCommandAtIndex:"); return (void *)((id (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_execute(void *o, void *a0, int64_t a1, int64_t a2) { SELECTOR("executeCommandsInBuffer:withRange:"); ((void (*)(id, SEL, id, Range2))objc_msgSend)((id)o, s, (id)a0, (Range2){a1, a2}); }
void nemi_mtl_execute_gpu(void *o, void *a0, void *a1, int64_t a2) { SELECTOR("executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:"); ((void (*)(id, SEL, id, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (id)a1, (int64_t)a2); }
int64_t nemi_mtl_encoded_length(void *o) { SELECTOR("encodedLength"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_argument_buffer(void *o, void *a0, int64_t a1) { SELECTOR("setArgumentBuffer:offset:"); ((void (*)(id, SEL, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1); }
void nemi_mtl_set_commands(void *o, void *a0, int64_t a1) { SELECTOR("setIndirectCommandBuffer:atIndex:"); ((void (*)(id, SEL, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1); }
void nemi_mtl_set_sampler(void *o, void *a0, int64_t a1) { SELECTOR("setSamplerState:atIndex:"); ((void (*)(id, SEL, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1); }
int64_t nemi_mtl_sample_count(void *o) { SELECTOR("sampleCount"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_mtl_array_length(void *o) { SELECTOR("arrayLength"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_mtl_supports_rays(void *o) { SELECTOR("supportsRaytracing"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_new_accel(void *o, int64_t a0) { SELECTOR("newAccelerationStructureWithSize:"); return (void *)((id (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_mtl_accel_encoder(void *o) { SELECTOR("accelerationStructureCommandEncoder"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_build_accel(void *o, void *a0, void *a1, void *a2, int64_t a3) { SELECTOR("buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:"); ((void (*)(id, SEL, id, id, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (id)a1, (id)a2, (int64_t)a3); }
void nemi_mtl_refit_accel(void *o, void *a0, void *a1, void *a2, void *a3, int64_t a4) { SELECTOR("refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:"); ((void (*)(id, SEL, id, id, id, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (id)a1, (id)a2, (id)a3, (int64_t)a4); }
void nemi_mtl_write_compact_size(void *o, void *a0, void *a1, int64_t a2) { SELECTOR("writeCompactedAccelerationStructureSize:toBuffer:offset:"); ((void (*)(id, SEL, id, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (id)a1, (int64_t)a2); }
void nemi_mtl_compact_accel(void *o, void *a0, void *a1) { SELECTOR("copyAndCompactAccelerationStructure:toAccelerationStructure:"); ((void (*)(id, SEL, id, id))objc_msgSend)((id)o, s, (id)a0, (id)a1); }
int64_t nemi_mtl_size(void *o) { SELECTOR("size"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_accel(void *o, void *a0, int64_t a1) { SELECTOR("setAccelerationStructure:atBufferIndex:"); ((void (*)(id, SEL, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1); }
void nemi_mtl_add_object(void *o, void *a0) { SELECTOR("addObject:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_vertices(void *o, void *a0) { SELECTOR("setVertexBuffer:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_vertices_at(void *o, int64_t a0) { SELECTOR("setVertexBufferOffset:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_vertex_stride(void *o, int64_t a0) { SELECTOR("setVertexStride:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_indices(void *o, void *a0) { SELECTOR("setIndexBuffer:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_indices_at(void *o, int64_t a0) { SELECTOR("setIndexBufferOffset:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_index_type(void *o, int64_t a0) { SELECTOR("setIndexType:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_triangles(void *o, int64_t a0) { SELECTOR("setTriangleCount:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_opaque(void *o, _Bool a0) { SELECTOR("setOpaque:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_mtl_set_duplicates(void *o, _Bool a0) { SELECTOR("setAllowDuplicateIntersectionFunctionInvocation:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_mtl_set_geometries(void *o, void *a0) { SELECTOR("setGeometryDescriptors:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_bottoms(void *o, void *a0) { SELECTOR("setInstancedAccelerationStructures:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_instance_count(void *o, int64_t a0) { SELECTOR("setInstanceCount:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_instance_buffer(void *o, void *a0) { SELECTOR("setInstanceDescriptorBuffer:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_instance_buffer_at(void *o, int64_t a0) { SELECTOR("setInstanceDescriptorBufferOffset:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_instance_stride(void *o, int64_t a0) { SELECTOR("setInstanceDescriptorStride:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_mtl_set_instance_type(void *o, int64_t a0) { SELECTOR("setInstanceDescriptorType:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_mtl_copied(void *o) { SELECTOR("copy"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_mtl_set_url(void *o, void *a0) { SELECTOR("setUrl:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_mtl_set_archives(void *o, void *a0) { SELECTOR("setBinaryArchives:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
_Bool nemi_mtl_add_pipeline(void *o, void *a0, void *a1) { SELECTOR("addRenderPipelineFunctionsWithDescriptor:error:"); return (_Bool)((BOOL (*)(id, SEL, id, void *))objc_msgSend)((id)o, s, (id)a0, (void *)a1); }
_Bool nemi_mtl_write_archive(void *o, void *a0, void *a1) { SELECTOR("serializeToURL:error:"); return (_Bool)((BOOL (*)(id, SEL, id, void *))objc_msgSend)((id)o, s, (id)a0, (void *)a1); }
void *nemi_mtl_vertex_function(void *o) { SELECTOR("vertexFunction"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_fragment_function(void *o) { SELECTOR("fragmentFunction"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_mtl_new_data(void *o, void *a0, int64_t a1) { SELECTOR("dataWithBytes:length:"); return (void *)((id (*)(id, SEL, void *, int64_t))objc_msgSend)((id)o, s, (void *)a0, (int64_t)a1); }
_Bool nemi_mtl_write_file(void *o, void *a0, _Bool a1) { SELECTOR("writeToFile:atomically:"); return (_Bool)((BOOL (*)(id, SEL, id, BOOL))objc_msgSend)((id)o, s, (id)a0, (BOOL)a1); }
#endif
