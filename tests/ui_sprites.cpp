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
    int scale = 1, height = 224, draws = 0;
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
        size = {640*scale,height*scale};
        return 1;
    }
    Rml::TextureHandle GenerateTexture(Rml::Span<const Rml::byte>, Rml::Vector2i) override { return 0; }
    void ReleaseTexture(Rml::TextureHandle) override {}
    void EnableScissorRegion(bool) override {}
    void SetScissorRegion(Rml::Rectanglei) override {}
};

void exercise(const art2d::UiSheet& sheet, int scale) {
    const auto& sprites = sheet.manifest["sprites"];
    const bool expanded = sheet.manifest.getBool("expanded");
    const int count = expanded ? 59 : 19;
    const int height = expanded ? 480 : 224;
    AIVERSE_TEST_CHECK(sprites.size()==size_t(count) && sprites.has("kit-coin") && sprites.has("kit-disabled"));
    AIVERSE_TEST_CHECK(sheet.image.width==640*scale && sheet.image.height==height*scale);
    auto paths = build::uiSpriteSheetImages(sheet.rcss,"ui/example/sprites.rcss");
    AIVERSE_TEST_CHECK(paths.size()==1 && paths.front()=="ui/example/sprites.png");
    Sheets renderer;
    renderer.scale = scale;
    renderer.height = height;
    Rml::FontEngineInterface font;
    Rml::SetFontEngineInterface(&font);
    Rml::SetRenderInterface(&renderer);
    AIVERSE_TEST_CHECK(Rml::Initialise());
    auto* context = Rml::CreateContext("sprites",{800,72*count+100});
    AIVERSE_TEST_CHECK(context);
    std::string html = "<rml><head><style>"+sheet.rcss+"div { display: block; width: 120px; height: 72px; }</style></head><body>";
    for (const auto& entry : sprites.members()) html += "<div class=\""+entry.first+"\"></div>";
    auto* doc = context->LoadDocumentFromMemory(html+"</body></rml>");
    AIVERSE_TEST_CHECK(doc && doc->GetStyleSheet());
    doc->Show();
    context->Update();
    context->Render();
    AIVERSE_TEST_CHECK(renderer.draws==count);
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
        if (sheet.manifest.has("seed")) {
            for (int i=x; i<x+w; ++i)
                AIVERSE_TEST_CHECK(!sheet.image.px(i,y)[3] && !sheet.image.px(i,y+h-1)[3]);
            for (int j=y; j<y+h; ++j)
                AIVERSE_TEST_CHECK(!sheet.image.px(x,j)[3] && !sheet.image.px(x+w-1,j)[3]);
        }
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
    std::set<std::string> silhouettes, designs;
    for (uint32_t seed : {0u,1u,2u,3u,4u,5u,6u,7u,UINT32_MAX}) {
        auto sheet = art2d::bakeUiSprites({"auto","#3377ab",1,seed});
        const auto& meta = sheet.manifest;
        AIVERSE_TEST_CHECK(meta.getInt("seed",-1)==seed && meta.getStr("accent")=="#3377ab");
        AIVERSE_TEST_CHECK(designs.insert(meta["design"].dump()).second);
        std::string alpha;
        for (size_t i=3; i<sheet.image.rgba.size(); i+=4) alpha.push_back(char(sheet.image.rgba[i]));
        silhouettes.insert(alpha);
        exercise(sheet,1);
    }
    AIVERSE_TEST_CHECK(silhouettes.size()>=5);
    auto fresh = art2d::bakeUiSprites({"auto",{},2});
    exercise(fresh,2);
    auto replay = art2d::bakeUiSprites({"auto",fresh.manifest.getStr("accent"),2,
                                       uint32_t(fresh.manifest.getInt("seed"))});
    AIVERSE_TEST_CHECK(replay.image.rgba==fresh.image.rgba && replay.rcss==fresh.rcss && replay.manifest==fresh.manifest);
    auto small = art2d::bakeUiSprites({"auto",{},1,uint32_t(fresh.manifest.getInt("seed"))});
    AIVERSE_TEST_CHECK(small.manifest["design"]==fresh.manifest["design"]);
    std::cout << "Auto: " << silhouettes.size() << " distinct alpha masks at one accent, exact seed replay and scale stability\n";
    for (auto style : {"auto","candy","neon","relic","pixel","illustrated"}) {
        art2d::UiRecipe recipe{style,{},1};
        if (recipe.style=="auto" || recipe.style=="illustrated") recipe.seed=7;
        auto basic=art2d::bakeUiSprites(recipe);
        recipe.expanded=true;
        auto full=art2d::bakeUiSprites(recipe);
        exercise(full,1);
        AIVERSE_TEST_CHECK(std::equal(basic.image.rgba.begin(),basic.image.rgba.end(),full.image.rgba.begin()));
        for (auto id : {"kit-coal","kit-iron-ore","kit-apple","kit-gear","kit-orb"})
            AIVERSE_TEST_CHECK(full.manifest["sprites"].has(id));
        if (recipe.style=="illustrated") {
            AIVERSE_TEST_CHECK(pngs.insert(branding::encodePng(full.image)).second);
            AIVERSE_TEST_CHECK(art2d::bakeUiSprites(recipe).image.rgba==full.image.rgba);
            recipe.scale=2;
            exercise(art2d::bakeUiSprites(recipe),2);
        }
        std::cout << style << " expanded: 59 distinct RmlUi draws, basic cells preserved\n";
    }
    auto gallery=art2d::bakeUiIllustratedGallery();
    std::set<std::string> designsRgba;
    for (int i=0;i<100;++i) {
        std::string bytes;
        for (int y=0;y<64;++y) {
            auto* row=gallery.px((i%5)*160,(i/5)*64+y);
            bytes.append(reinterpret_cast<const char*>(row),160*4);
        }
        AIVERSE_TEST_CHECK(designsRgba.insert(bytes).second);
        AIVERSE_TEST_CHECK(gallery.px((i%5)*160+80,(i/5)*64+32)[3]>128);
        if (i%5==0 || i==99) {
            auto pack=art2d::bakeUiSprites({"illustrated",{},1,uint32_t(i+1),i+1});
            AIVERSE_TEST_CHECK(pack.manifest.getInt("variant")==i+1);
            for (int y=0;y<64;++y)
                AIVERSE_TEST_CHECK(std::equal(pack.image.px(0,y),pack.image.px(160,y),gallery.px((i%5)*160,(i/5)*64+y)));
        }
    }
    std::cout << "100 unique designs, gallery matches atlas across 20 families\n";
    auto tinted = art2d::bakeUiSprites({"candy","#1faacd",1});
    AIVERSE_TEST_CHECK(tinted.manifest.getStr("accent")=="#1faacd");
    AIVERSE_TEST_CHECK(tinted.image.rgba!=art2d::bakeUiSprites({}).image.rgba);
    for (auto invalid : {art2d::UiRecipe{"other",{},1}, {"pixel","blue",1}, {"relic",{},3}, {"candy",{},1,0u}, {"illustrated",{},1,0u,101}, {"auto",{},1,0u,7}}) {
        bool rejected = false;
        try { art2d::bakeUiSprites(invalid); }
        catch (const std::invalid_argument&) { rejected = true; }
        AIVERSE_TEST_CHECK(rejected);
    }
}
