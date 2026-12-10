// Android NDK opt-in. Link GfxGL.cpp, EGL, GLESv3 and log with static libc++.
#include "engine/render/ModelVertexPlanes.h"
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <array>
#include <cstdio>
#include <cstdlib>

using namespace aiverse;
namespace {
void check(bool ok, const char* reason) {
    if (!ok) { std::fprintf(stderr, "FAIL %s\n", reason); std::exit(1); }
}
struct Context {
 EGLDisplay display=EGL_NO_DISPLAY;
 EGLSurface surface=EGL_NO_SURFACE;
 EGLContext context=EGL_NO_CONTEXT;
 bool init(){
  display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
  if(display==EGL_NO_DISPLAY||!eglInitialize(display,nullptr,nullptr)||!eglBindAPI(EGL_OPENGL_ES_API))return false;
  const EGLint ca[]={EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,0x40,EGL_NONE};
  EGLConfig config=nullptr;EGLint count=0;
  if(!eglChooseConfig(display,ca,&config,1,&count)||count<1)return false;
  const EGLint sa[]={EGL_WIDTH,16,EGL_HEIGHT,16,EGL_NONE};
  surface=eglCreatePbufferSurface(display,config,sa);
  const EGLint attrs[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
  context=eglCreateContext(display,config,EGL_NO_CONTEXT,attrs);
  return surface!=EGL_NO_SURFACE&&context!=EGL_NO_CONTEXT&&eglMakeCurrent(display,surface,surface,context);
 }
 ~Context(){
  if(display==EGL_NO_DISPLAY)return;
  eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
  if(context!=EGL_NO_CONTEXT)eglDestroyContext(display,context);
  if(surface!=EGL_NO_SURFACE)eglDestroySurface(display,surface);
  eglTerminate(display);
 }
};
}

int main() {
    Context context;
    check(context.init(), "EGL initialization");
    auto device = gfx::createGLDevice(gfx::Backend::GLES3);
    check(bool(device), "GL device");
    gfx::ShaderDesc sd;
    sd.uniformSlots = 0;
    sd.glslVertex = R"(
        layout(location=0) in vec3 p;
        layout(location=1) in vec3 n;
        layout(location=2) in vec2 uv;
        layout(location=3) in vec4 tangent;
        layout(location=4) in vec4 color;
        layout(location=5) in vec4 joints;
        layout(location=6) in vec4 weights;
        out vec4 value;
        void main() {
            gl_Position = vec4(p, 1.);
            value = (vec4(n,1.) + uv.xyxy + tangent + color + joints/255. + weights)/6.;
        })";
    sd.glslFragment = "in vec4 value; out vec4 result; void main(){ result=value; }";
    gfx::PipelineDesc pd;
    pd.shader = device->createShader(sd);
    check(pd.shader.valid(), "shader");
    pd.depthTest = pd.depthWrite = false;
    pd.cull = gfx::CullMode::None;
    pd.stride = sizeof(render::ModelVertex);
    pd.attrCount = 7;
    using F = gfx::VertexFormat;
    pd.attrs[0]={0,F::Float3,0}; pd.attrs[1]={1,F::Float3,12};
    pd.attrs[2]={2,F::Float2,24}; pd.attrs[3]={3,F::Float4,32};
    pd.attrs[4]={4,F::UByte4N,48}; pd.attrs[5]={5,F::UByte4,52};
    pd.attrs[6]={6,F::UByte4N,56};
    auto pipeline = device->createPipeline(pd);
    check(pipeline.valid(), "pipeline");
    static std::array<render::ModelVertex, 30003> vertices{};
    for (size_t i=0; i<vertices.size(); ++i) {
        auto& v=vertices[i];
        v.pos = {i%3==1 ? 3.f : -1.f, i%3==2 ? 3.f : -1.f, 0.f};
        const float t=float(i%127)/127.f;
        v.nrm={t, .1f, .4f}; v.uv={.3f,t}; v.tangent={.6f,t,.3f,1.f};
        v.color=0xff402010u+unsigned(i%200);
        v.joints[2]=uint8_t(i); v.weights[0]=uint8_t(i*7);
    }
    gfx::BufferDesc bd;
    bd.data=vertices.data(); bd.size=sizeof(vertices);
    auto interleaved=device->createBuffer(bd);
    bd.vertexPlanes=&render::modelVertexPlanes;
    auto planar=device->createBuffer(bd);
    check(interleaved.valid() && planar.valid(), "buffers");
    device->beginFrame(16,16);
    auto draw=[&](gfx::BufferHandle vb, size_t first) {
        device->beginPass({});
        device->setPipeline(pipeline);
        device->setVertexBuffer(vb,first*pd.stride);
        device->draw(3);
        GLint stride=0;
        glGetVertexAttribiv(0,GL_VERTEX_ATTRIB_ARRAY_STRIDE,&stride);
        check(stride==(vb==planar ? 12 : 60), "active vertex stride");
        std::array<unsigned char,16*16*4> pixels{};
        glReadPixels(0,0,16,16,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
        check(glGetError()==GL_NO_ERROR, "read pixels");
        device->endPass();
        return pixels;
    };
    auto initial=draw(interleaved,0);
    for (size_t base : {0,3,300,30000}) {
        auto reference=draw(interleaved,base);
        check(!base || reference!=initial,"reference varies with offset");
        check(reference==draw(planar,base),"RGBA8 mismatch");
    }
    device->endFrame();
    device->destroyBuffer(planar);
    device->destroyBuffer(interleaved);
    device->destroyPipeline(pipeline);
    device->destroyShader(pd.shader);
    std::printf("%s: 4 exact RGBA8 comparisons, vertex strides 60 and 12\n",glGetString(GL_RENDERER));
}
