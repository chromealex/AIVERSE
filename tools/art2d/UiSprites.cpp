#include "UiSprites.h"
#include <aiverselib/app/Theme.h>
#include "engine/core/Random.h"
#include <random>
#include <algorithm>
#include <string_view>
#include <cmath>
#include <fstream>
#include <initializer_list>
#include <numbers>

namespace aiverse::art2d {
namespace {
using branding::Color;
using branding::Image;
using Points = std::vector<std::pair<float, float>>;

Color rgb(unsigned c) {
    return {float(c >> 16) / 255, float((c >> 8) & 255) / 255, float(c & 255) / 255};
}
Color mix(Color a, Color b, float t) {
    return {std::lerp(a.r,b.r,t), std::lerp(a.g,b.g,t), std::lerp(a.b,b.b,t)};
}
const Color white = rgb(0xffffff), ink = rgb(0x100e28);

enum class Finish { Candy, Pixel, Relic, Neon, Generated };
enum class Contour { Round, Bevel, Slant, Notch, Capsule };
enum class Surface { Satin, Glass, Metal, Outline, Flat };
enum class Ornament { None, Studs, Stars, Wings, Stripes, Inlay };
struct Design {
    uint32_t seed = 0;
    Contour contour{};
    Surface surface{};
    Ornament ornament{};
    int radius = 0, stroke = 0, lift = 0, relief = 0;
    int rays = 5, crown = 25;
    bool pixel = false;
};
struct Palette {
    Finish finish;
    Color accent, trim, base, rim;
    Design design{};
    bool pixels() const { return finish == Finish::Pixel || design.pixel; }
};

// Each channel is a 120-degree shift of the same HSV ramp. Quantize at the
// recipe boundary so feeding the exported #RRGGBB back in is lossless.
Color wheel(int angle, int saturation, int value) {
    auto channel = [&](int shift) {
        const int distance = std::abs((angle + shift) % 360 - 180);
        const int ramp = std::clamp(distance - 60, 0, 60);
        return float(value * (6000 - saturation * (60-ramp)) / 6000) / 255;
    };
    return {channel(0),channel(240),channel(120)};
}

// GPU-TWIN: exempt — bounded recipe selection once per offline export.
Palette generatePalette(uint32_t seed) {
    Random rng(seed);
    const int hue = rng.range(0,359);
    const int secondary = hue + (rng.below(2) ? rng.range(140,215) : rng.range(24,62));
    const int ground = rng.below(2) ? hue : secondary;
    const int saturation = rng.range(52,88);
    const int trimSaturation = rng.range(24,68);
    const int baseSaturation = rng.range(35,68);
    Palette p{Finish::Generated,
        wheel(hue,saturation,rng.range(185,253)),
        wheel(secondary,trimSaturation,rng.range(215,255)),
        wheel(ground,baseSaturation,rng.range(49,92)),
        wheel(ground,55,rng.range(22,39))};
    auto& d = p.design;
    d.seed = seed;
    d.contour = Contour(rng.below(5));
    d.surface = Surface(rng.below(5));
    d.ornament = Ornament(rng.below(6));
    d.pixel = rng.below(6)==0;
    d.radius = d.contour==Contour::Capsule ? 21 : rng.range(5,16);
    d.stroke = rng.range(d.pixel ? 2 : 1,4);
    d.lift = rng.range(2,6);
    d.relief = rng.range(20,65);
    d.rays = rng.range(4,8);
    d.crown = rng.range(21,30);
    return p;
}

Json describe(const Palette& p) {
    static constexpr const char* contours[] = {"round","bevel","slant","notch","capsule"};
    static constexpr const char* surfaces[] = {"satin","glass","metal","outline","flat"};
    static constexpr const char* ornaments[] = {"none","studs","stars","wings","stripes","inlay"};
    const auto& d = p.design;
    Json data = Json::object();
    data.set("contour",Json::string(contours[int(d.contour)]));
    data.set("surface",Json::string(surfaces[int(d.surface)]));
    data.set("ornament",Json::string(ornaments[int(d.ornament)]));
    data.set("radius",Json::number(int64_t(d.radius)));
    data.set("stroke",Json::number(int64_t(d.stroke)));
    data.set("lift",Json::number(int64_t(d.lift)));
    data.set("relief",Json::number(int64_t(d.relief)));
    data.set("rays",Json::number(int64_t(d.rays)));
    data.set("crown",Json::number(int64_t(d.crown)));
    data.set("pixel",Json::fromBool(d.pixel));
    data.set("trim",Json::string(splash::colorHex(p.trim)));
    data.set("base",Json::string(splash::colorHex(p.base)));
    data.set("rim",Json::string(splash::colorHex(p.rim)));
    return data;
}

Palette palette(const std::string& style) {
    if (style == "candy") return {Finish::Candy, rgb(0xff5974), rgb(0xffefbb), rgb(0x513792), rgb(0x31194e)};
    if (style == "pixel") return {Finish::Pixel, rgb(0x50d497), rgb(0xffda73), rgb(0x373666), rgb(0x16132f)};
    if (style == "relic") return {Finish::Relic, rgb(0x138578), rgb(0xe4ac52), rgb(0x34232c), rgb(0x210f19)};
    if (style == "neon") return {Finish::Neon, rgb(0x43f8fa), rgb(0xad82ff), rgb(0x121833), rgb(0x081027)};
    throw std::invalid_argument("Unknown UI sprite style");
}

// Shapes are authored in logical pixels relative to the current tile. Paint opaque
// layers on a small supersampled tile, then let BrandImage filter the alpha edge.
struct Tile {
    const Palette& p;
    int w, h, samples;
    Image image;

    Tile(const Palette& colors, int width, int height, int scale)
        : p(colors), w(width), h(height), samples(p.pixels() ? 1 : 2 * scale),
          image(branding::makeImage(w*samples, h*samples)) {}

    void paint(const Points& points, Color top, Color bottom) {
        float lo = float(h), hi = 0;
        for (auto v : points) { lo = std::min(lo,v.second); hi = std::max(hi,v.second); }
        const int step = p.pixels() ? 2 : 1;
        std::vector<float> hits;
        hits.reserve(points.size());
        for (int row = 0; row < image.height; row += step) {
            float y = (row + step * .5f) / samples;
            if (y < lo || y >= hi) continue;
            hits.clear();
            auto [ax,ay] = points.back();
            for (auto [bx,by] : points) {
                if ((ay > y) != (by > y)) hits.push_back(ax + (y-ay)*(bx-ax)/(by-ay));
                ax = bx; ay = by;
            }
            std::sort(hits.begin(), hits.end());
            float t = (y-lo)/(hi-lo);
            if (step == 2) t = std::floor(t * 4) / 3;
            const auto c = mix(top,bottom,t).rgba8();
            auto edge = [&](float x) {
                return std::clamp(int(std::round(x*samples/step))*step, 0, image.width);
            };
            for (size_t i = 1; i < hits.size(); i += 2) {
                const int left = edge(hits[i-1]), right = edge(hits[i]);
                for (int j = 0; j < step; ++j)
                    for (int x = left; x < right; ++x) {
                        auto* d = image.px(x,row+j);
                        d[0] = uint8_t(c); d[1] = uint8_t(c>>8); d[2] = uint8_t(c>>16); d[3] = 255;
                    }
            }
        }
    }
    void flat(const Points& shape, Color c) { paint(shape,c,c); }

    void oval(float x, float y, float rx, float ry, Color a, Color b) {
        Points path;
        for (int i = 0; i < 48; ++i) {
            float angle = i * std::numbers::pi_v<float> / 24;
            path.emplace_back(x + rx*std::cos(angle), y + ry*std::sin(angle));
        }
        paint(path,a,b);
    }

    void box(float x, float y, float r, float b, float radius, Color top, Color bottom) {
        float k = std::min({radius, (r-x)/2, (b-y)/2});
        if (p.finish == Finish::Candy || (p.finish==Finish::Generated &&
            (p.design.contour==Contour::Round || p.design.contour==Contour::Capsule))) {
            Points path;
            for (int i = 0; i < 4; ++i) {
                for (int j = 0; j <= 10; ++j) {
                    const float a = (i + j*.1f) * std::numbers::pi_v<float> / 2;
                    path.emplace_back((i==0 || i==3 ? r-k : x+k) + k*std::cos(a),
                                      (i<2 ? b-k : y+k) + k*std::sin(a));
                }
            }
            paint(path,top,bottom);
        } else {
            if (p.finish==Finish::Generated && p.design.contour==Contour::Notch) {
                float n = k*.55f;
                paint({{x+n,y},{r-n,y},{r-n,y+n},{r,y+n},{r,b-n},{r-n,b-n},
                       {r-n,b},{x+n,b},{x+n,b-n},{x,b-n},{x,y+n},{x+n,y+n}},top,bottom);
                return;
            }
            float q = p.finish==Finish::Neon || p.design.contour==Contour::Slant ? 0 : k;
            paint({{x+k,y},{r-q,y},{r,y+q},{r,b-k},{r-k,b},{x+q,b},{x,b-q},{x,y+k}},top,bottom);
        }
    }
    void diamond(float x, float y, float r, Color a, Color b) {
        paint({{x,y-r},{x+r,y},{x,y+r},{x-r,y}},a,b);
    }

    // Ornaments stay inside the fixed ends of the nine-patch. No motif is
    // stamped into the horizontal stretch region.
    void ornament(float x, float y, float side, Color trim, Color gem) {
        const Color shine = mix(trim,white,.76f);
        switch (p.design.ornament) {
        case Ornament::None: break;
        case Ornament::Studs:
            oval(x,y,5,5,p.rim,shine);
            oval(x,y,3,3,shine,trim);
            break;
        case Ornament::Stars:
            paint({{x,y-8},{x+2,y-2},{x+6,y},{x+2,y+2},
                   {x,y+8},{x-2,y+2},{x-6,y},{x-2,y-2}},shine,trim);
            diamond(x,y,2,gem,gem);
            break;
        case Ornament::Wings:
            for (float dy : {-1.f,1.f})
                paint({{x-side*4,y},{x+side*2,y+dy*10},{x+side*4,y+dy*11},
                       {x,y},{x+side*4,y+dy*4}},shine,trim);
            diamond(x+side*3,y,3,shine,gem);
            break;
        case Ornament::Stripes:
            for (float offset : {-3.f,2.f}) {
                float a = x+side*offset;
                flat({{a-2,y+5},{a+1,y+5},{a+5,y-5},{a+2,y-5}},trim);
            }
            break;
        case Ornament::Inlay:
            diamond(x,y,7,shine,trim);
            diamond(x,y,5,p.rim,trim);
            diamond(x,y,3,white,gem);
            break;
        }
    }

    void generatedControl(Color face, Color trim, bool inset, bool pressed, bool hover) {
        const auto& d = p.design;
        const float drop = pressed ? d.lift : 0;
        const float depth = inset || pressed ? 0 : d.lift;
        const float relief = d.relief*.01f;
        const Color bright = mix(face,white,relief), shade = mix(face,p.rim,relief);
        const Color line = inset ? mix(trim,p.base,.28f) : trim;
        auto frame = [&](float insetPx, Color a, Color b, float lift) {
            box(insetPx,insetPx+drop,w-insetPx,h-insetPx-lift,
                std::max(0.f,d.radius-insetPx+2),a,b);
        };
        frame(2,p.rim,p.rim,0);
        const float edge = 2+d.stroke, inner = edge+2;
        frame(edge,shade,mix(face,p.rim,.68f),0);
        frame(edge,mix(line,white,.52f),mix(line,p.rim,.25f),depth);
        const float mid = (h+drop-depth)*.5f;
        switch (d.surface) {
        case Surface::Flat:
            frame(edge,face,face,depth);
            break;
        case Surface::Satin:
            frame(inner,inset ? shade : bright,inset ? face : shade,depth);
            break;
        case Surface::Metal:
            frame(inner,p.rim,p.rim,depth);
            frame(inner+2,shade,bright,depth);
            box(inner+3,inner+3+drop,w-inner-3,mid,std::max(1.f,d.radius-inner-2),
                face,mix(bright,white,.22f));
            break;
        case Surface::Glass:
            frame(inner,bright,shade,depth);
            box(inner+2,inner+2+drop,w-inner-2,mid+1,std::max(1.f,d.radius-inner),
                mix(bright,white,.45f),mix(face,white,.14f));
            break;
        case Surface::Outline:
            frame(edge,mix(face,white,.55f),inset ? line : face,depth);
            frame(edge+d.stroke,p.rim,mix(p.rim,face,hover ? .60f : .32f),depth);
            break;
        }
        // Keep the decorative end caps away from the narrow bar fill.
        if (h >= 64) {
            const float x = 16;
            for (float side : {1.f,-1.f})
                ornament(side>0 ? x : w-x,mid,side,line,face);
        }
    }

    void control(std::string_view name) {
        const bool disabled = name=="disabled", pressed = name=="pressed", hover = name=="hover";
        const bool inset = name=="track" || name=="slot" || name=="panel";
        const Color accent = disabled ? rgb(0x818397) :
            hover ? mix(p.accent,white,.28f) : pressed ? mix(p.accent,ink,.28f) : p.accent;
        const Color face = inset ? p.base : accent;
        const Color trim = disabled ? rgb(0xaaaabb) : p.trim;
        float offset = pressed ? 4 : 0;
        auto frame = [&](float d, float k, Color a, Color b, float lift=0) {
            box(d,d+offset,w-d,h-d-lift,k,a,b);
        };
        switch (p.finish) {
        case Finish::Generated:
            generatedControl(face,trim,inset,pressed,hover);
            break;
        case Finish::Candy: {
            const float k = name=="panel" ? 19 : 21;
            float lift = inset || pressed ? 1 : 5;
            frame(3,k,p.rim,p.rim);
            frame(6,k-3,mix(face,ink,.26f),mix(face,ink,.55f));
            frame(6,k-3,inset ? trim : mix(face,white,.8f),mix(face,white,.12f),lift);
            frame(9,k-6,mix(face,white,inset ? .06f : .28f),mix(face,ink,.16f),lift);
            if (!inset) {
                box(12,11+offset,w-12,h*.48f+offset,11,mix(face,white,.6f),mix(face,white,.24f));
                oval(21,15+offset,4,2,white,white);
            }
            break;
        }
        case Finish::Pixel:
            frame(2,8,p.rim,p.rim);
            frame(6,6,mix(face,ink,.2f),mix(face,ink,.55f));
            frame(6,6,inset ? trim : mix(face,white,.66f),face,pressed ? 0 : 4);
            frame(10,4,mix(face,white,.12f),mix(face,ink,.18f),pressed ? 0 : 4);
            for (float x : {12.f,w-16.f})
                box(x,8+offset,x+4,12+offset,0,white,trim);
            break;
        case Finish::Relic:
            frame(2,12,p.rim,p.rim);
            frame(4,11,mix(trim,white,.65f),mix(trim,ink,.48f));
            frame(7,9,p.rim,p.rim);
            frame(9,8,trim,mix(trim,ink,.36f));
            frame(10,7,mix(face,ink,.44f),mix(face,white,.09f));
            for (float x : {10.f,w-10.f}) {
                for (float y : {10+offset,h-10.f}) {
                    diamond(x,y,7,white,mix(trim,ink,.35f));
                    diamond(x,y,4,ink,trim);
                    diamond(x,y,2,white,accent);
                }
            }
            break;
        case Finish::Neon: {
            Color line = inset ? trim : accent;
            frame(2,16,mix(p.rim,line,.2f),p.rim);
            frame(5,14,mix(line,white,.38f),line);
            frame(7,13,p.rim,mix(p.base,line,hover ? .55f : inset ? .06f : .23f));
            for (float x : {9.f,13.f,17.f})
                flat({{x,h-10.f},{x+3,h-10.f},{x+5,h-15.f},{x+3,h-15.f}},line);
            flat({{w-20.f,5+offset},{w-11.f,5+offset},{w-14.f,9+offset},{w-22.f,9+offset}},line);
            break;
        }
        }
    }

    Image finish(int scale) const {
        if (p.finish != Finish::Pixel || scale == 1) return branding::resize(image,w*scale,h*scale);
        Image out = branding::makeImage(w*scale,h*scale);
        for (int y=0; y<out.height; ++y)
            for (int x=0; x<out.width; ++x)
                std::copy_n(image.px(x/scale,y/scale),4,out.px(x,y));
        return out;
    }
};

// The same silhouettes remain recognizable across themes. Different material
// ramps, silhouette bevels, highlights and pixel grids carry the style.
void icon(Tile& tile, std::string_view name, Color hue) {
    auto& p = tile.p;
    const bool generated = p.finish==Finish::Generated;
    const bool neon = p.finish==Finish::Neon || (generated && p.design.surface==Surface::Outline);
    const bool relic = p.finish==Finish::Relic || (generated && p.design.surface==Surface::Metal);
    if (generated) {
        hue = mix(hue,p.accent,p.design.relief*.0035f);
        if (p.design.surface==Surface::Flat) hue = mix(hue,p.trim,.36f);
    }
    const Color edge = neon ? mix(hue,white,.5f) : relic ? p.trim : p.rim;
    const Color light = mix(hue,white,relic ? .42f : .65f);
    const Color dark = mix(hue,ink,neon ? .82f : .54f);
    const Color high = neon ? mix(hue,ink,.5f) : light;
    const Color low = neon ? p.rim : mix(hue,ink,relic ? .48f : .18f);
    auto body = [&](Points path) {
        auto layer = [&](float k, float dy, Color a, Color b) {
            Points shape = path;
            for (auto& [x,y] : shape) { x = 32+(x-32)*k; y = 32+(y-32)*k+dy; }
            tile.paint(shape,a,b);
        };
        if (generated) {
            layer(1.08f+p.design.stroke*.027f,p.design.lift*.25f,p.rim,p.rim);
            layer(1.06f+p.design.stroke*.022f,0,neon ? light : p.trim,relic ? p.trim : edge);
            layer(1,0,high,low);
            return;
        }
        layer(1.18f,1,p.rim,p.rim);
        layer(neon ? 1.16f : 1.12f,0,edge,neon ? hue : edge);
        layer(neon ? .98f : 1.f,0,high,low);
    };
    if (name=="coin") {
        tile.oval(32,33,25,26,p.rim,p.rim);
        tile.oval(32,33,22,23,edge,dark);
        tile.oval(32,30,22,21,light,hue);
        tile.oval(32,30,17,16,dark,white);
        tile.oval(32,30,15,14,low,high);
        if (generated && p.design.ornament != Ornament::None) {
            tile.oval(32,30,11,11,dark,hue);
            tile.ornament(32,30,1,light,p.accent);
        } else {
            tile.diamond(32,30,11,white,hue);
            tile.diamond(32,30,6,dark,hue);
        }
    } else if (name=="gem") {
        const float crown = float(p.design.crown);
        body({{8,crown},{19,12},{45,12},{56,crown},{32,54}});
        tile.flat({{8,crown},{22,crown},{32,54}},dark);
        tile.flat({{22,crown},{42,crown},{32,54}},neon ? dark : hue);
        tile.flat({{42,crown},{56,crown},{32,54}},mix(hue,ink,.35f));
        tile.flat({{19,12},{22,crown},{32,12}},white);
        tile.flat({{32,12},{42,crown},{45,12}},hue);
        tile.flat({{22,crown},{32,12},{42,crown}},light);
    } else if (name=="energy") {
        body({{31,9},{49,9},{37,26},{51,26},{20,56},{27,36},{13,36}});
        tile.flat({{13,36},{34,14},{49,9},{31,9}},light);
        tile.flat({{20,56},{37,31},{51,26}},hue);
    } else if (name=="heart") {
        body({{32,54},{12,35},{9,28},{9,21},{14,14},{20,12},{26,13},{32,19},
              {38,13},{44,12},{50,14},{55,21},{55,28},{52,35}});
        tile.paint({{12,35},{27,41},{40,37},{53,32},{32,54}},hue,dark);
        tile.oval(20,21,5,3,white,light);
    } else if (name=="star") {
        Points star;
        const int count = 2 * p.design.rays;
        for (int i=0; i<count; ++i) {
            float a = i*std::numbers::pi_v<float>/p.design.rays;
            float radius = i%2 ? 13 : (generated ? 23 : 25);
            star.emplace_back(32+radius*std::sin(a),33-radius*std::cos(a));
        }
        body(star);
        for (int i=0; i<count; i+=2)
            tile.paint({star[i],star[i+1],{32,33}},hue,dark);
    } else if (name=="wood") {
        body({{9,36},{32,11},{41,10},{52,18},{55,28},{31,53},{19,53},{11,47}});
        tile.flat({{23,40},{51,17},{54,28},{30,52}},dark);
        tile.flat({{19,33},{40,12},{44,15},{23,35}},light);
        tile.oval(21,41,13,13,edge,dark);
        tile.oval(21,41,10,10,light,hue);
        tile.oval(21,41,7,7,dark,low);
        tile.oval(21,41,5,5,light,hue);
        tile.oval(21,41,2,2,dark,dark);
    } else if (name=="stone") {
        body({{8,39},{16,21},{35,12},{48,18},{56,40},{46,50},{19,50}});
        tile.flat({{8,39},{16,21},{35,12},{26,31}},light);
        tile.flat({{26,31},{48,18},{56,40},{46,50}},dark);
        tile.flat({{8,39},{26,31},{46,50},{19,50}},low);
        tile.flat({{34,26},{42,22},{37,28},{43,31},{32,42},{37,32},{30,30}},p.trim);
    } else if (name=="potion") {
        body({{23,10},{41,10},{41,23},{49,31},{52,42},{46,51},{38,55},{26,55},
              {18,51},{12,42},{15,31},{23,23}});
        tile.paint({{16,35},{26,33},{40,36},{48,34},{49,42},{42,50},{24,50},{15,42}},hue,dark);
        tile.box(20,13,44,20,3,white,hue);
        tile.box(24,7,40,14,2,p.trim,rgb(0x995137));
        tile.oval(24,39,3,4,white,light);
        tile.oval(36,43,2,2,white,hue);
    } else if (name=="shield") {
        body({{32,9},{53,17},{51,36},{45,46},{32,55},{19,46},{13,36},{11,17}});
        tile.paint({{32,15},{47,21},{45,36},{40,43},{32,49},{24,43},{19,36},{17,21}},dark,hue);
        tile.paint({{32,15},{47,21},{45,36},{40,43},{32,49}},hue,low);
        tile.diamond(32,31,10,white,p.trim);
    } else if (name=="leaf") {
        body({{11,51},{16,42},{15,31},{21,20},{34,15},{53,9},{51,30},{45,43},{33,48},{21,47},{16,54}});
        tile.paint({{15,51},{26,32},{47,16},{33,34},{43,33},{27,41}},high,dark);
    }
    if (generated && !neon && !relic)
        tile.ornament(51,13,-1,p.trim,hue);
    if (p.finish==Finish::Candy && name!="heart") {
        tile.diamond(49,12,5,white,light);
        tile.diamond(55,18,2,white,light);
    }
    if (relic && (name=="shield" || name=="gem" || name=="heart"))
        tile.diamond(32,52,4,white,p.trim);
    if (neon) {
        tile.diamond(52,12,3,white,hue);
        tile.diamond(10,48,2,hue,white);
    }
}
} // namespace

// GPU-TWIN: exempt — bounded offline authoring of a fixed sprite set, never a runtime pass.
UiSheet bakeUiSprites(const UiRecipe& recipe) {
    const bool automatic = recipe.style=="auto";
    if (!automatic && recipe.seed) throw std::invalid_argument("Seed requires auto style");
    Palette p = automatic ? generatePalette(recipe.seed ? *recipe.seed : std::random_device{}()) : palette(recipe.style);
    if (!recipe.accent.empty() && (!lib::app::colorToken(recipe.accent) || !splash::parseColor(recipe.accent,p.accent)))
        throw std::invalid_argument("Accent must be #RRGGBB");
    const int s = recipe.scale;
    if (s != 1 && s != 2) throw std::invalid_argument("Scale must be 1 or 2");
    UiSheet sheet;
    sheet.image = branding::makeImage(640*s,224*s);
    Json sprites = Json::object();
    auto number = [](int v){ return Json::number(int64_t(v)); };
    std::string rules;
    sheet.rcss = "@spritesheet kit {\n  src: sprites.png;\n  resolution: " + std::to_string(s) + "x;\n";
    auto add = [&](std::string name, int x, int y, int w, int h, int border, unsigned hue=0) {
        Tile tile(p,w,h,s);
        if (border) tile.control(name);
        else icon(tile,name,rgb(hue));
        branding::blit(sheet.image,tile.finish(s),x*s,y*s);
        const std::string id = "kit-" + name;
        auto rect = [&](std::string key, int inset) {
            sheet.rcss += "  " + key + ":";
            for (int value : {x+inset,y+inset,w-2*inset,h-2*inset})
                sheet.rcss += " " + std::to_string(value*s) + "px";
            sheet.rcss += ";\n";
        };
        rect(id,0);
        if (border) rect(id+"-inner",border);
        std::string selector = "." + id;
        if (name=="hover") selector += ", .kit-button:hover";
        if (name=="pressed") selector += ", .kit-button:active";
        if (name=="disabled") selector += ", .kit-button:disabled";
        rules += selector + " { decorator: " + (border ? "ninepatch("+id+", "+id+"-inner)" : "image("+id+" contain)") + "; }\n";
        Json entry = Json::object();
        entry.set("x",number(x*s));
        entry.set("y",number(y*s));
        entry.set("width",number(w*s));
        entry.set("height",number(h*s));
        entry.set("border",number(border*s));
        sprites.set(id,std::move(entry));
    };
    int x = 0;
    for (auto name : {"button","hover","pressed","disabled"}) {
        add(name,x,0,160,64,26);
        x += 160;
    }
    add("panel",0,64,160,96,26);
    add("slot",160,72,80,80,26);
    add("selected",240,72,80,80,26);
    add("track",320,64,320,48,22);
    add("fill",320,112,320,48,22);
    x = 0;
    for (auto [name,hue] : std::initializer_list<std::pair<const char*, unsigned>>{
        {"coin",0xffad16},{"gem",0x28c8ff},{"energy",0xffce22},{"heart",0xff345a},{"star",0xff9734},
        {"wood",0xc37538},{"stone",0x859ec1},{"potion",0xd45aff},{"shield",0x388fff},{"leaf",0x59d957}}) {
        add(name,x,160,64,64,0,hue);
        x += 64;
    }
    sheet.rcss += "}\n\n" + rules;
    sheet.manifest = Json::object();
    sheet.manifest.set("version",number(1));
    sheet.manifest.set("style",Json::string(recipe.style));
    if (automatic) {
        sheet.manifest.set("seed",Json::number(int64_t(p.design.seed)));
        sheet.manifest.set("design",describe(p));
    }
    sheet.manifest.set("accent",Json::string(splash::colorHex(p.accent)));
    sheet.manifest.set("scale",number(s));
    sheet.manifest.set("image",Json::string("sprites.png"));
    sheet.manifest.set("sprites",std::move(sprites));
    return sheet;
}

void exportUiSprites(const UiSheet& sheet, const std::filesystem::path& directory) {
    namespace fs = std::filesystem;
    const auto png = branding::encodePng(sheet.image);
    if (png.empty()) throw std::runtime_error("Cannot encode sprite sheet");
    std::error_code ec;
    if (!fs::create_directory(directory,ec))
        throw std::runtime_error("Cannot create sprite pack. Choose a new name in a writable folder.");
    auto write = [&](const char* name, const std::string& data) {
        std::ofstream out(directory/name,std::ios::binary);
        out.write(data.data(),std::streamsize(data.size()));
        out.close();
        if (!out) throw std::runtime_error("Cannot write sprite pack");
    };
    try {
        write("sprites.png",png);
        write("sprites.rcss",sheet.rcss);
        write("sprites.json",sheet.manifest.dump(2)+"\n");
    } catch (...) {
        for (auto name : {"sprites.png","sprites.rcss","sprites.json"}) fs::remove(directory/name,ec);
        fs::remove(directory,ec);
        throw;
    }
}
} // namespace aiverse::art2d
