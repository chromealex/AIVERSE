#include <string>
#include <vector>
#include <cstdio>
#include <fstream>
#include <algorithm>
#include <cstdint>
struct Res{bool ok;std::vector<std::string> errors;std::string back;std::vector<uint8_t> bytes;double read,write,file;};
Res old_side(const std::string&,int);Res new_side(const std::string&,int);
static std::string norm(std::string s){auto p=s.find("must be in");if(p!=s.npos){size_t q;while((q=s.find("1e+06",p))!=s.npos)s.replace(q,5,"1000000");}return s;}
int main(int c,char**v){std::ifstream f(v[1]);int reps=c>2?atoi(v[2]):1;std::string l;int n=0,good=0,bad=0;double a=0,b=0,x=0,y=0,fa=0,fb=0;while(std::getline(f,l)){++n;auto o=old_side(l,reps),w=new_side(l,reps);fa+=o.file;fb+=w.file;a+=o.read;b+=w.read;x+=o.write;y+=w.write;good+=o.ok;
 for(auto&e:o.errors)e=norm(e);std::sort(o.errors.begin(),o.errors.end());std::sort(w.errors.begin(),w.errors.end());
 int k=(o.ok!=w.ok)|(o.errors!=w.errors)*2|(o.bytes!=w.bytes)*4|(o.back!=w.back)*8;
 if(k&&bad++<3){printf("line %d kind %d\n",n,k);for(size_t i=0;i<std::max(o.errors.size(),w.errors.size());++i){auto p=i<o.errors.size()?o.errors[i]:"",q=i<w.errors.size()?w.errors[i]:"";if(p!=q)printf(" O %s\n N %s\n",p.c_str(),q.c_str());}
  if(o.back!=w.back){size_t i=0;while(i<o.back.size()&&o.back[i]==w.back[i])++i;i=i>60?i-60:0;printf(" o %s\n n %s\n",o.back.substr(i,160).c_str(),w.back.substr(i,160).c_str());}
  size_t i=0;while(i<o.bytes.size()&&i<w.bytes.size()&&o.bytes[i]==w.bytes[i])++i;printf(" bytes %zu %zu at %zu\n",o.bytes.size(),w.bytes.size(),i);}}
 printf("%d effects, %d good, bad %d; read ms %.1f %.1f write %.1f %.1f file %.1f %.1f\n",n,good,bad,a*1e3,b*1e3,x*1e3,y*1e3,fa*1e3,fb*1e3);}
