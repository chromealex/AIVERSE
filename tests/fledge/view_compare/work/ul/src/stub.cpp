#include <RmlUi/Core.h>
#include <fstream>
#include <sstream>
#include "engine/ui/UiInternal.h"
#include "engine/ui/UiLinear.h"
#include "engine/ui/UiPatch.h"
extern std::string LOG; long g_ticks=64; float g_scale=1; bool g_typing=false;
namespace nemi::platform{float dpiScale(){return g_scale;}int framebufferWidth(){return int(640*g_scale);}int framebufferHeight(){return int(480*g_scale);}bool isTouchDevice(){return true;}void setClipboardText(const std::string&){}std::string clipboardText(){return "clip";}
void stopTextInput(){g_typing=false;LOG+="stop\n";}bool textInputActive(){return g_typing;}bool readContentFile(const std::string&,std::string&){return false;}}
#ifdef OLD
#endif
namespace nemi::platform{void startTextInput(const TextInputArea&a){g_typing=true;const float*f=reinterpret_cast<const float*>(&a);char z[90];snprintf(z,90,"start %g %g %g %g\n",f[0],f[1],f[2],f[3]);LOG+=z;}}
namespace nemi::ui{
void registerUiPatch(){}
struct UiRenderer::State{};struct UiFontEngine::State{Rml::FontMetrics m{};};
UiRenderer::UiRenderer(){}UiRenderer::~UiRenderer(){}bool UiRenderer::init(gfx::Device&){return true;}void UiRenderer::shutdown(){}void UiRenderer::beginFrame(int,int){}void UiRenderer::setDynamicTexture(const std::string&,gfx::TextureHandle,int,int,bool){}bool UiRenderer::usesDynamicTexture(const std::string&)const{return false;}bool UiRenderer::setLinear(bool){return false;}bool UiRenderer::linear()const{return false;}uint32_t UiRenderer::draws()const{return 0;}
Rml::CompiledGeometryHandle UiRenderer::CompileGeometry(Rml::Span<const Rml::Vertex>,Rml::Span<const int>){return 1;}void UiRenderer::RenderGeometry(Rml::CompiledGeometryHandle,Rml::Vector2f,Rml::TextureHandle){}void UiRenderer::ReleaseGeometry(Rml::CompiledGeometryHandle){}Rml::TextureHandle UiRenderer::LoadTexture(Rml::Vector2i&,const Rml::String&){return 0;}Rml::TextureHandle UiRenderer::GenerateTexture(Rml::Span<const Rml::byte>,Rml::Vector2i){return 1;}void UiRenderer::ReleaseTexture(Rml::TextureHandle){}void UiRenderer::EnableScissorRegion(bool){}void UiRenderer::SetScissorRegion(Rml::Rectanglei){}void UiRenderer::SetTransform(const Rml::Matrix4f*){}void UiRenderer::EnableClipMask(bool){}void UiRenderer::RenderToClipMask(Rml::ClipMaskOperation,Rml::CompiledGeometryHandle,Rml::Vector2f){}
bool UiLinearComposite::init(gfx::Device&){return false;}void UiLinearComposite::shutdown(){}bool UiLinearComposite::beginLayer(int,int){return false;}void UiLinearComposite::composite(gfx::TextureHandle,gfx::TextureHandle,int,int,bool){}
UiFontEngine::UiFontEngine():state_(new State){}UiFontEngine::~UiFontEngine(){}bool UiFontEngine::addFont(std::string,const std::string&,Rml::Style::FontStyle,Rml::Style::FontWeight){return true;}bool UiFontEngine::addFallbackFont(std::string,const std::string&){return true;}bool UiFontEngine::hasFallbackFont(const std::string&)const{return true;}void UiFontEngine::addLazyFallbackFont(const std::string&,std::function<bool(std::string&)>){}
bool UiFontEngine::LoadFontFace(const Rml::String&,int,bool,Rml::Style::FontWeight){return true;}bool UiFontEngine::LoadFontFace(const Rml::String&,int,const Rml::String&,Rml::Style::FontStyle,Rml::Style::FontWeight,bool){return true;}bool UiFontEngine::LoadFontFace(Rml::Span<const Rml::byte>,int,const Rml::String&,Rml::Style::FontStyle,Rml::Style::FontWeight,bool){return true;}
Rml::FontFaceHandle UiFontEngine::GetFontFaceHandle(const Rml::String&,Rml::Style::FontStyle,Rml::Style::FontWeight,int s){return size_t(s);}Rml::FontEffectsHandle UiFontEngine::PrepareFontEffects(Rml::FontFaceHandle,const Rml::FontEffectList&){return 0;}const Rml::FontMetrics&UiFontEngine::GetFontMetrics(Rml::FontFaceHandle h){auto&m=state_->m;m.size=int(h);m.ascent=h*.8f;m.descent=h*.2f;m.line_spacing=h*1.2f;m.x_height=h*.5f;return m;}
int UiFontEngine::GetStringWidth(Rml::FontFaceHandle h,Rml::StringView s,const Rml::TextShapingContext&,Rml::Character){return int(s.size()*h/2);}int UiFontEngine::GenerateString(Rml::RenderManager&,Rml::FontFaceHandle h,Rml::FontEffectsHandle,Rml::StringView s,Rml::Vector2f,Rml::ColourbPremultiplied,float,const Rml::TextShapingContext&,Rml::TexturedMeshList&){return int(s.size()*h/2);}int UiFontEngine::GetVersion(Rml::FontFaceHandle){return 1;}void UiFontEngine::ReleaseFontResources(){}void UiFontEngine::Shutdown(){}
}
namespace Rml::Lua{void Initialise(lua_State*){}}
