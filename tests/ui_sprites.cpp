#include "tools/art2d/UiSprites.h"
#include "tools/aiversebuild/UiSpriteSheets.h"
#include "tests/AlwaysCheck.h"
#include <RmlUi/Core.h>
#include <RmlUi/Core/FontEngineInterface.h>
#include <RmlUi/Core/Spritesheet.h>
#include <iostream>
#include <set>

using namespace aiverse;
namespace {
// Observe actual decorator submissions. No GPU or app session is required.
struct Sheets : Rml::RenderInterface {
    int scale = 1, draws = 0;
    Rml::CompiledGeometryHandle CompileGeometry(Rml::Span<const Rml::Vertex> v, Rml::Span<const int> i) override {
        AIVERSE_TEST_CHECK(v.size() && i.size());
        return 1;
    }
    void RenderGeometry(Rml::CompiledGeometryHandle, Rml::Vector2f, Rml::TextureHandle texture) override {
        if (texture) ++draws;
    }
    void ReleaseGeometry(Rml::CompiledGeometryHandle) override {}
    Rml::TextureHandle LoadTexture(Rml::Vector2i& size, const Rml::String& source) override {
        AIVERSE_TEST_CHECK(source.ends_with("sprites.png"));
        size = {640*scale,224*scale};
        return 1;
    }
    Rml::TextureHandle GenerateTexture(Rml::Span<const Rml::byte>, Rml::Vector2i) override { return 0; }
    void ReleaseTexture(Rml::TextureHandle) override {}
    void EnableScissorRegion(bool) override {}
    void SetScissorRegion(Rml::Rectanglei) override {}
};

void exercise(const art2d::UiSheet& sheet, int scale) {
    const auto& sprites = sheet.manifest["sprites"];
    AIVERSE_TEST_CHECK(sprites.size()==19 && sprites.has("kit-coin") && sprites.has("kit-disabled"));
    AIVERSE_TEST_CHECK(sheet.image.width==640*scale && sheet.image.height==224*scale);
    auto paths = build::uiSpriteSheetImages(sheet.rcss,"ui/example/sprites.rcss");
    AIVERSE_TEST_CHECK(paths.size()==1 && paths.front()=="ui/example/sprites.png");
    Sheets renderer;
    renderer.scale = scale;
    Rml::FontEngineInterface font;
    Rml::SetFontEngineInterface(&font);
    Rml::SetRenderInterface(&renderer);
    AIVERSE_TEST_CHECK(Rml::Initialise());
    auto* context = Rml::CreateContext("sprites",{800,1800});
    AIVERSE_TEST_CHECK(context);
    std::string html = "<rml><head><style>"+sheet.rcss+"div { display: block; width: 120px; height: 72px; }</style></head><body>";
    for (const auto& entry : sprites.members()) html += "<div class=\""+entry.first+"\"></div>";
    auto* doc = context->LoadDocumentFromMemory(html+"</body></rml>");
    AIVERSE_TEST_CHECK(doc && doc->GetStyleSheet());
    doc->Show();
    context->Update();
    context->Render();
    AIVERSE_TEST_CHECK(renderer.draws==19);
    std::set<std::string> tiles;
    for (const auto& [id,rect] : sprites.members()) {
        auto sprite = doc->GetStyleSheet()->GetSprite(id);
        AIVERSE_TEST_CHECK(sprite && sprite->sprite_sheet->display_scale==1.f/scale);
        int x = int(rect.getInt("x")), y = int(rect.getInt("y"));
        int w = int(rect.getInt("width")), h = int(rect.getInt("height")), b = int(rect.getInt("border"));
        AIVERSE_TEST_CHECK(x>=0 && y>=0 && w>2*b && h>2*b && x+w<=sheet.image.width && y+h<=sheet.image.height);
        auto r = sprite->rectangle;
        AIVERSE_TEST_CHECK(r.Left()==x && r.Top()==y && r.Width()==w && r.Height()==h);
        if (b) {
            auto inner = doc->GetStyleSheet()->GetSprite(id+"-inner");
            AIVERSE_TEST_CHECK(inner && inner->rectangle.Left()==x+b && inner->rectangle.Top()==y+b);
            AIVERSE_TEST_CHECK(inner->rectangle.Width()==w-2*b && inner->rectangle.Height()==h-2*b);
        }
        AIVERSE_TEST_CHECK(sheet.image.px(x,y)[3]==0);
        std::string bytes;
        int filled = 0;
        for (int j=y; j<y+h; ++j) {
            bytes.append(reinterpret_cast<const char*>(sheet.image.px(x,j)),size_t(w)*4);
            for (int i=x; i<x+w; ++i) filled += sheet.image.px(i,j)[3]>0;
        }
        AIVERSE_TEST_CHECK(filled>w*h/10 && tiles.insert(bytes).second);
    }
    Rml::Shutdown();
}
} // namespace

int main() {
    std::set<std::string> pngs;
    for (auto style : {"candy","pixel","relic","neon"}) {
        for (int scale : {1,2}) {
            art2d::UiRecipe recipe{style,{},scale};
            auto sheet = art2d::bakeUiSprites(recipe);
            exercise(sheet,scale);
            AIVERSE_TEST_CHECK(pngs.insert(branding::encodePng(sheet.image)).second);
            AIVERSE_TEST_CHECK(art2d::bakeUiSprites(recipe).image.rgba==sheet.image.rgba);
            std::cout << style << " " << scale << "x: 19 RmlUi decorator draws\n";
        }
    }
    auto tinted = art2d::bakeUiSprites({"candy","#1faacd",1});
    AIVERSE_TEST_CHECK(tinted.manifest.getStr("accent")=="#1faacd");
    AIVERSE_TEST_CHECK(tinted.image.rgba!=art2d::bakeUiSprites({}).image.rgba);
    for (auto invalid : {art2d::UiRecipe{"other",{},1}, {"pixel","blue",1}, {"relic",{},3}}) {
        bool rejected = false;
        try { art2d::bakeUiSprites(invalid); }
        catch (const std::invalid_argument&) { rejected = true; }
        AIVERSE_TEST_CHECK(rejected);
    }
}
