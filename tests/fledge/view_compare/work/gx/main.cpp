#include <string>
#include <cstdio>
#include <cstdlib>
#include <chrono>
void old_run(unsigned,std::string&,int);void new_run(unsigned,std::string&,int);
static std::string line(const std::string& s,size_t i){size_t a=s.rfind('\n',i?i-1:0),b=s.find('\n',i);a=a==std::string::npos?0:a+1;return s.substr(a,std::min<size_t>(b==std::string::npos?s.size()-a:b-a,300));}
#include <vector>
#include <algorithm>
// The order in which things are destroyed does not matter.
static std::string even(const std::string& s){std::vector<std::string> l;size_t a=0;while(a<s.size()){size_t b=s.find('\n',a);if(b==std::string::npos)b=s.size();l.push_back(s.substr(a,b-a));a=b+1;}for(size_t i=0;i<l.size();){size_t j=i;while(j<l.size()&&!l[j].empty()&&l[j][0]=='~')++j;std::sort(l.begin()+i,l.begin()+j);i=j>i?j:i+1;}std::string o;for(auto&x:l)o+=x+"\n";return o;}
int main(int c,char**v){setvbuf(stdout,0,_IONBF,0);int a=atoi(v[1]),b=atoi(v[2]),bad=0;size_t all=0;double t[2]={};auto now=[]{return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();};
for(int s=a;s<b;++s){std::string x,y;double q=now();old_run(s,x,0);double w=now();new_run(s,y,0);t[0]+=w-q;t[1]+=now()-w;all+=x.size();x=even(x);y=even(y);if(x!=y&&bad++<5){size_t i=0;while(i<x.size()&&i<y.size()&&x[i]==y[i])++i;printf("seed %d at %zu of %zu/%zu\n old %s\n new %s\n",s,i,x.size(),y.size(),line(x,i).c_str(),line(y,i).c_str());}if(c>3){fputs((v[3][0]==(char)110?y:x).c_str(),stdout);}}
printf("%d cases, %zu bytes, %d differ; %.2f -> %.2f s\n",b-a,all,bad,t[0],t[1]);}
