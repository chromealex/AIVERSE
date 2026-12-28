#include "libraries/adapters/rmlui/ScreenBinding.h"
void compileRmlBinding(Rml::Element& root){
    nemi::lib::app::ScreenStack stack;nemi::lib::app::Actions actions;
    nemi::lib::app::RmlScreenBinding binding(root,stack,actions,"hud");
    binding.show({"hud","hud.title",nemi::lib::app::ScreenKind::Hud,false,{}},[](const std::string& key){return key;});
}
