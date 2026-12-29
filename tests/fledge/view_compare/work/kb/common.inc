#include <random>
#include <chrono>
static const char* kWords[]={"a","z","й","ё","џ","ÿ","þ","÷","ß","é","1","\\\"","{","}","{}","{a}","{shift}","{back}","{enter}","{space}","{lang}","{sym}","{hide}","{left}","{right}","abc","ab я","€","😀","Ж","{abc}","p","q",""};
static std::string file(std::mt19937& g){ auto i=[&](int n){return int(g()%unsigned(n));}; const char* ids[]={"en","ru","sym","pt-BR","pt","de"};
 auto line=[&]{ std::string s; int n=i(8); if(i(3)==0){ s="["; for(int k=0;k<n;++k)s+=std::string(k?",":"")+(i(12)?"\""+std::string(kWords[i(34)])+"\"":"7"); return s+"]"; } s="\""; for(int k=0;k<n;++k)s+=std::string(i(4)?"":" ")+kWords[i(34)]+" "; return i(15)?s+"\"":std::string("null"); };
 auto lines=[&]{ std::string s="["; int n=1+i(4); for(int k=0;k<n;++k)s+=(k?",":"")+line(); return s+"]"; };
 std::string s="{"; if(i(6)){ s+="\"order\":["; int n=i(4); for(int k=0;k<n;++k)s+=std::string(k?",":"")+"\""+ids[i(6)]+"\""; s+="],"; } if(i(3)==0)s+=std::string("\"symbols\":\"")+ids[i(6)]+"\",";
 if(i(4)){ s+="\"names\":{\"en\":\"EN\",\"ru\":\"RU\"},\"labels\":{\"lang\":\"{next}\",\"abc\":\"abc\",\"shift\":\"Aa\",\"sym\":\"123\""; if(i(3)==0)s+=",\"back\":3"; s+="},"; }
 s+="\"layouts\":{"; int n=i(6); bool f=true; for(int k=0;k<6;++k)if(i(6)<n){ s+=std::string(f?"":",")+"\""+ids[k]+"\":"; f=false; if(i(3)==0)s+="{\"keys\":"+lines()+(i(3)?",\"shift\":"+lines():"")+"}"; else s+=lines(); }
 return s+"}}"+(i(40)?"":"x"); }
using namespace nemi::ui;
static void show(UiKeyboard& k,std::string& o){ for(auto& x:k.keys_)o+=x.label+"|"+x.cls+"|"+std::to_string(x.id)+"\n"; }
void NAME(unsigned seed,std::string& o){ std::mt19937 g(seed); gFile=file(g); gHas=g()%20!=0; gNow=g()%5; Rml::Context c; c.focus.tag="input"; UiKeyboard k; k.init(c); show(k,o); const char* tags[]={"ru-RU","en","pt-BR","pt_PT","sym","de-DE",""};
 k.setEnabled(true); k.activate(700); for(int s=0;s<30;++s){ gNow+=(g()%8)*.1; int w=g()%10; if(w==0)k.setLanguage(tags[g()%7]); else if(w==1){k.activate(g()%800);k.update();o+=k.top_?"T":"t";} else if(w==2){k.deactivate();k.update();} else { int n=0; for(auto& x:k.keys_)n=std::max(n,x.id); int id=int(g()%unsigned(n+2)); 
   bool drawn=false; for(auto& x:k.keys_)drawn|=x.id==id; if(drawn&&id>=0)k.press(id); } show(k,o); o+=c.typed; o+=c.focus.blurred?"B":"b"; } }
double TIME(){ std::string t; FILE* f=fopen("@REPO@/engine/assets/ui/keyboard.json","rb"); char b[4096]; size_t n; while((n=fread(b,1,4096,f))>0)t.append(b,n); fclose(f); gFile=t; gHas=true; Rml::Context c; UiKeyboard k; k.init(c); double best=1e9; for(int r=0;r<9;++r){ auto a=std::chrono::steady_clock::now(); for(int i=0;i<200;++i){gNow+=1;k.press(33);} best=std::min(best,std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-a).count()/200);} return best; }
