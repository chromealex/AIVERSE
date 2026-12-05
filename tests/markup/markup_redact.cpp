// MARKUP Stage 7A: paint-over regions and text scrubbing before export.
#include "engine/markup/MarkupRedact.h"
#include <cstdio>
#include <cstdlib>

using namespace aiverse::markup;
static void check(bool ok,const char* why) {
    if(!ok){std::fprintf(stderr,"MARKUP redact: %s\n",why);std::abort();}
}

int main() {
    Redactions r;
    check(r.addRect({{.75f,.5f},{.25f,0}}),"any corner order");
    check(!r.addRect({{.1f,.1f},{.1f,.5f}}),"degenerate refused");
    check(!r.addRect({{-.1f,.1f},{.2f,.5f}}),"outside image refused");
    for(int i=1;i<32;++i)check(r.addRect({{0,0},{.01f,.01f}}),"bounded");
    check(!r.addRect({{0,0},{.5f,.5f}}),"rect cap");
    r.clear();
    check(r.addRect({{.25f,0},{.75f,.5f}}),"rect");

    Image img{8,4,std::vector<std::uint8_t>(8*4*4,200)};
    applyRedactions(img,r.rects());
    int black=0;
    for(int y=0;y<4;++y)for(int x=0;x<8;++x) {
        const auto* p=img.rgba.data()+(y*8+x)*4;
        const bool inside=x>=2&&x<6&&y<2;
        check(inside==(p[0]==0&&p[1]==0&&p[2]==0&&p[3]==255),"exact cover");
        black+=inside;
    }
    check(black==8,"pixel count");
    Image odd{3,3,std::vector<std::uint8_t>(36,9)};
    applyRedactions(odd,std::vector<RedactRect>{{{.4f,.4f},{.5f,.5f}}});
    check(odd.rgba[(1*3+1)*4]==0,"partially touched pixel covered");

    check(r.setTerms(" Alice ,Project Nova,, ")&&r.terms().size()==2&&r.terms()[1]=="Project Nova","terms parsed");
    check(!r.setTerms("a"),"too-short term refused");
    const std::string text="Alice saw it in project nova at /Users/alice/Games/x.json and C:\\Users\\a\\b.txt, "
                           "logs ~/aiverse/log.txt; mail alice@example.com; target material:1:2:3 "
                           "map maps/valley.json url https://example.com/home/page \\\\server\\share\\f";
    const auto out=scrubText(text,r.terms());
    check(out.find("Alice")==std::string::npos&&out.find("nova")==std::string::npos,"terms (case-insensitive)");
    check(out.find("/Users/")==std::string::npos&&out.find("C:\\")==std::string::npos&&
          out.find("~/")==std::string::npos&&out.find("\\\\server")==std::string::npos,"absolute paths");
    check(out.find("example.com;")==std::string::npos&&out.find("[email]")!=std::string::npos,"email");
    check(out.find("material:1:2:3")!=std::string::npos&&out.find("maps/valley.json")!=std::string::npos&&
          out.find("https://example.com/home/page")!=std::string::npos,"logical ids, content paths and URLs kept");
    check(scrubText("/home/x",{})=="[path]","path at start");
    std::puts("markup_redact: all checks passed");
    return 0;
}
