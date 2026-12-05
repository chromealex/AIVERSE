#pragma once
// Host side of studio.panelInput: one StudioPanelInput per (WebView, panel,
// viewport), JSON sample validation, DOM key codes and the user rebinding
// profile. Panels in the trusted shell (Studio's own and installed packages)
// send normalised device samples and receive resolved InputFlow events.
#include "apps/studio-native/StudioPanelInput.h"
#include "engine/data/Json.h"
#include <cstdint>
#include <map>
#include <string>
#include <tuple>
namespace aiverse::studio {
class StudioPanelInputOwners {
public:
    using View=std::uintptr_t;
    static constexpr size_t maxOwners=64;
    static platform::Key domKey(const std::string& code){
        using K=platform::Key;
        if(code.size()==4&&code.rfind("Key",0)==0&&code[3]>='A'&&code[3]<='Z')return K(int(K::A)+code[3]-'A');
        if(code.size()==6&&code.rfind("Digit",0)==0&&code[5]>='0'&&code[5]<='9')return K(int(K::Num0)+code[5]-'0');
        if(code.size()>=2&&code.size()<=3&&code[0]=='F'){
            int n=0;for(size_t i=1;i<code.size();++i){if(code[i]<'0'||code[i]>'9')return K::Unknown;n=n*10+code[i]-'0';}
            if(n>=1&&n<=12)return K(int(K::F1)+n-1);
        }
        static const std::map<std::string,K> named{{"Escape",K::Escape},{"Backspace",K::Backspace},{"Delete",K::Delete},
            {"Insert",K::Insert},{"ShiftLeft",K::LeftShift},{"ShiftRight",K::RightShift},
            {"ControlLeft",K::LeftCtrl},{"ControlRight",K::RightCtrl},{"MetaLeft",K::LeftSuper},{"MetaRight",K::RightSuper}};
        const auto it=named.find(code);
        return it==named.end()?K::Unknown:it->second;
    }
    static std::string domCode(platform::Key k){
        using K=platform::Key;
        if(k>=K::A&&k<=K::Z)return std::string("Key")+char('A'+int(k)-int(K::A));
        if(k>=K::Num0&&k<=K::Num9)return std::string("Digit")+char('0'+int(k)-int(K::Num0));
        if(k>=K::F1&&k<=K::F12)return "F"+std::to_string(int(k)-int(K::F1)+1);
        switch(k){case K::Escape:return "Escape";case K::Backspace:return "Backspace";case K::Delete:return "Delete";
            case K::Insert:return "Insert";default:return "";}
    }
    static std::string identity(const Json& p,const char* key){
        const auto v=p.getStr(key);
        if(!p[key].isString()||v.empty()||v.size()>96||v.find_first_of("\r\n\t")!=std::string::npos||v.find('\0')!=std::string::npos)
            throw std::invalid_argument(std::string("Invalid panel input ")+key);
        return v;
    }
    static std::vector<StudioPanelInput::Sample> readSamples(const Json& p){
        const auto& samples=p["samples"];
        if(!samples.isArray()||samples.size()>64)throw std::invalid_argument("Invalid panel input batch");
        std::vector<StudioPanelInput::Sample> out;
        for(const auto& item:samples.items()){
            if(!item.isObject()||item["cancel"].type()!=Json::Type::Bool)throw std::invalid_argument("Invalid panel input sample");
            StudioPanelInput::Sample s;s.cancel=item.getBool("cancel");
            if(s.cancel){out.push_back(s);continue;}
            auto number=[&](const char* k,double def)->double{
                if(!item.has(k))return def;
                if(!item[k].isNumber())throw std::invalid_argument("Invalid panel input field");
                return item[k].toDouble();
            };
            const double buttons=number("buttons",0);
            if(!std::isfinite(buttons)||buttons<0||buttons>7||std::floor(buttons)!=buttons)throw std::invalid_argument("Invalid panel buttons");
            s.buttons=unsigned(buttons);
            s.hasPointer=item.has("x")||item.has("y");
            if(s.hasPointer&&(!item["x"].isNumber()||!item["y"].isNumber()))throw std::invalid_argument("Invalid panel pointer");
            s.x=number("x",0);s.y=number("y",0);s.wheel=number("wheel",0);s.seconds=number("seconds",0);
            const auto& keys=item["keys"];
            if(item.has("keys")&&(!keys.isArray()||keys.size()>32))throw std::invalid_argument("Invalid panel input keys");
            for(const auto& key:keys.items()){
                const auto code=key.isString()?domKey(key.str()):platform::Key::Unknown;
                if(code==platform::Key::Unknown)continue; // unmapped keys stay with ordinary widgets
                s.keys[size_t(code)]=true;
            }
            out.push_back(s);
        }
        StudioPanelInput::validate(out);
        return out;
    }
    static Json eventsJson(const std::vector<StudioPanelInput::Event>& events){
        Json list=Json::array();
        for(const auto& e:events){
            Json j=Json::object();j.set("kind",Json::string(e.kind));
            j.set("x",Json::number(e.x,3));j.set("y",Json::number(e.y,3));
            if(e.dx!=0||e.dy!=0){j.set("dx",Json::number(e.dx,3));j.set("dy",Json::number(e.dy,3));}
            if(e.amount!=0)j.set("amount",Json::number(e.amount,3));
            if(e.shift)j.set("shift",Json::fromBool(true));
            list.push(std::move(j));
        }
        return list;
    }
    // A blurred or unfocused WebView never advances a gesture; it cancels it.
    Json handle(View sender,bool focused,const Json& p){
        if(!sender||!p.isObject())throw std::invalid_argument("Panel input requires a trusted WebView");
        const auto panel=identity(p,"panel"),viewport=identity(p,"viewport");
        auto samples=readSamples(p);
        auto& owner=acquire(sender,panel,viewport);
        Json result=Json::object();
        if(!focused){
            result.set("events",eventsJson(owner.input.cancel()));
            result.set("focused",Json::fromBool(false));
            return result;
        }
        result.set("events",eventsJson(owner.input.apply(samples)));
        return result;
    }
    // Profile changes apply to every open panel at once, cancelling held gestures.
    bool applyProfile(const StudioPanelInput::Profile& profile){
        StudioPanelInput probe;
        if(!probe.applyKeyboardProfile(profile))return false;
        profile_=profile;
        for(auto& [key,owner]:owners_)owner.input.applyKeyboardProfile(profile_);
        return true;
    }
    void closeSender(View sender){
        for(auto it=owners_.begin();it!=owners_.end();)it=std::get<0>(it->first)==sender?owners_.erase(it):std::next(it);
    }
    void cancelAll(){for(auto& [key,owner]:owners_)owner.input.cancel();}
    size_t size()const{return owners_.size();}
private:
    struct Owner{StudioPanelInput input;uint64_t used=0;};
    std::map<std::tuple<View,std::string,std::string>,Owner> owners_;
    StudioPanelInput::Profile profile_;
    uint64_t clock_=0;
    Owner& acquire(View sender,const std::string& panel,const std::string& viewport){
        const auto key=std::make_tuple(sender,panel,viewport);
        auto it=owners_.find(key);
        if(it==owners_.end()){
            if(owners_.size()>=maxOwners){
                auto oldest=owners_.begin();
                for(auto o=owners_.begin();o!=owners_.end();++o)if(o->second.used<oldest->second.used)oldest=o;
                owners_.erase(oldest);
            }
            it=owners_.try_emplace(key).first;
            if(!profile_.rebindings.empty())it->second.input.applyKeyboardProfile(profile_);
        }
        it->second.used=++clock_;
        return it->second;
    }
};
}
