#include <RmlUi/Core.h>
#include <RmlUi/Core/ElementText.h>
#define nemi oldn
#include "old/UiTextFit.cpp"
#include "old/UiScreenReader.cpp"
#undef nemi
std::string oldFit(Rml::Context&c){std::string s;for(auto&f:oldn::ui::collectTextOverflows(c)){char z[64];snprintf(z,sizeof z,"%g %g %d ",f.overflowX,f.overflowY,f.clipped);s+=z+f.document+"|"+f.element+"|"+f.text+"\n";}return s;}
