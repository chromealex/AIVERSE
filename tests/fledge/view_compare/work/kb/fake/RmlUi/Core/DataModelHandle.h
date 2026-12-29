#pragma once
#include <string>
#include <vector>
#include <functional>
#include <cstdint>
namespace Rml {
using String=std::string; using Character=char32_t;
struct Element { std::string tag, type; bool blurred=false; const std::string& GetTagName(){return tag;} template<class T> T GetAttribute(const char*,const char* d){return type.empty()?T(d):T(type);} void Blur(){blurred=true;} };
struct Event { void StopPropagation(){} };
struct Variant { int v; template<class T> T Get(T)const{return T(v);} }; using VariantList=std::vector<Variant>;
struct DataModelHandle { bool on=true; explicit operator bool()const{return on;} void DirtyVariable(const char*){} };
struct Member { template<class T> void RegisterMember(const char*,T){} explicit operator bool()const{return true;} };
struct DataModelConstructor { explicit operator bool()const{return true;} template<class T> Member RegisterStruct(){return {};} template<class T> void RegisterArray(){} template<class T> void Bind(const char*,T*){} template<class F> void BindEventCallback(const char*,F){} DataModelHandle GetModelHandle(){return {};} };
enum class ModalFlag{None}; enum class FocusFlag{None};
struct ElementDocument { void Show(ModalFlag,FocusFlag){} void PullToFront(){} };
namespace Input { enum KeyIdentifier{KI_BACK=1,KI_RETURN,KI_LEFT,KI_RIGHT}; }
struct Context { std::string typed; Element focus; ElementDocument doc; struct D{int x,y;}; void ProcessTextInput(const std::string& s){typed+=s;} void ProcessKeyDown(Input::KeyIdentifier k,int){typed+="<"+std::to_string(k)+">";} void ProcessKeyUp(Input::KeyIdentifier,int){} Element* GetFocusElement(){return &focus;} D GetDimensions(){return {1000,800};} DataModelConstructor CreateDataModel(const char*){return {};} ElementDocument* LoadDocument(const char*){return &doc;} };
}
