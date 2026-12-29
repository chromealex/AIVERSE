#define private public
#include "engine/i18n/Localization.h"
#undef private
#include "engine/platform/Platform.h"
namespace nemi::i18n{Args&Args::str(std::string n,std::string v){args_.push_back({n,v});return *this;}Args&Args::num(std::string n,int64_t v){args_.push_back({n,std::to_string(v),v,true});return *this;}
Localization::Localization(){}
std::string Localization::trOr(std::string_view,std::string_view f,const Args&a)const{std::string s(f);for(auto&x:a.args_){auto p=s.find("{"+x.name+"}");if(p!=s.npos)s.replace(p,x.name.size()+2,x.text);}return s;}}
namespace nemi::platform{const char*name(){return "linux";}Insets safeAreaInsets(){return {};}void startTextInput(const TextInputArea&){}void stopTextInput(){}float softKeyboardHeight(){return 0;}std::string userDataDir(){return "/tmp/mkdata";}void syncUserData(){}}
