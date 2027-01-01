#pragma once
#include "engine/fledge/Font.h"
#include <RmlUi/Core/StringUtilities.h>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

namespace nemi::studio {
// Small labels share the UI's TrueType rasterizer. A glyph's horizontal runs
// can be submitted to the native Scene overlay pass, including Scene exports.
class StudioCaptionFont {
public:
    struct Run { int x,y,width; unsigned alpha; };
    struct Glyph { float advance=0; std::vector<Run> runs; };
    struct Item { float x; const Glyph* glyph; };
    struct Layout { float advance=0; std::vector<Item> glyphs; };

    explicit StudioCaptionFont(const std::string& assets) {
        if(assets.empty())return;
        std::ifstream file(std::filesystem::path(assets)/"fonts"/"ui.ttf",std::ios::binary|std::ios::ate);
        if(!file)return;
        const auto size=file.tellg();
        if(size<=0 || size>16*1024*1024)return;
        bytes_.resize(size_t(size));
        file.seekg(0);
        if(!file.read(bytes_.data(),size) || !font_.open(bytes_))return;
        scale_=font_.scale(16);
        const auto lines=font_.oldLines();
        baseline_=(lines.ascent+lines.descent)*scale_*.5f;
    }
    StudioCaptionFont(const StudioCaptionFont&)=delete;
    StudioCaptionFont& operator=(const StudioCaptionFont&)=delete;
    float baselineOffset() const { return baseline_; }

    // Bound a single-line gizmo label once on submission, never inside a UTF-8 character.
    static void limitLabel(std::string& text) {
        constexpr int maxCharacters=64;
        if(text.size()>maxCharacters)
            text.resize(Rml::StringUtilities::ConvertCharacterOffsetToByteOffset(text,maxCharacters));
    }

    Layout layout(const std::string& text) {
        Layout result;
        if(scale_==0)return result;
        int previous=0;
        for(Rml::StringIteratorU8 it(text);it;++it){
            const int id=font_.glyph(uint32_t(*it));
            auto [entry,inserted]=glyphs_.try_emplace(id);
            if(inserted)entry->second=rasterize(id);
            result.advance+=font_.kern(previous,id)*scale_;
            result.glyphs.push_back({result.advance,&entry->second});
            result.advance+=entry->second.advance;
            previous=id;
        }
        return result;
    }
private:
    Glyph rasterize(int id) const {
        Glyph glyph;glyph.advance=font_.space(id).advance*scale_;
        const auto picture=font_.draw(id,scale_);
        const int width=picture.width;
        for(int y=0;y<picture.height;++y){
            const auto coverage=[&](int x){return (unsigned(picture.pixels[size_t(y)*width+x])+32)/64;};
            for(int x=0;x<width;){
                const unsigned level=coverage(x);
                const int start=x++;
                while(x<width && coverage(x)==level)++x;
                if(level)glyph.runs.push_back({picture.left+start,picture.top+y,x-start,level*255/4});
            }
        }
        return glyph;
    }
    std::string bytes_;
    fledge::Font font_;
    float scale_=0,baseline_=0;
    std::map<int,Glyph> glyphs_;
};
}
