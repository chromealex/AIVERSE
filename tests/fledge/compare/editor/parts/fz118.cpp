#include "apps/editor/core/NativeBuild.h"
#include "apps/editor/core/McpInstall.h"
#include "apps/editor/core/Projects.h"
#include "engine/data/Json.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <algorithm>
#include <map>
#include <cstdlib>
using namespace nemi; using namespace nemi::editor; namespace fs=std::filesystem;
std::mt19937 R; template<class T> T c(std::vector<T> v){return v[R()%v.size()];} using S=std::string; bool b(int n=2){return R()%n==0;}
void put(const fs::path&p,const S&t){fs::create_directories(p.parent_path());std::ofstream(p,std::ios::binary)<<t;}
S join(const std::vector<S>&v){S o;for(auto&x:v)o+="["+x+"]";return o;}
S root; S cl(S s){for(size_t i;(i=s.find(root))!=S::npos;)s.replace(i,root.size(),"@");return s;}
int main(int n,char**a){ S dir=a[1]; R.seed(atoi(a[2])); int N=atoi(a[3]); S eng=a[4]; root=fs::absolute(dir).string(); fs::remove_all(root); fs::create_directories(root);
 S home=root+"/home"; setenv("HOME",home.c_str(),1); setenv("NEMI_PACKAGES_OFFLINE","1",1); setenv("PATH",(root+"/bin:/usr/bin:/bin").c_str(),1);
 auto out=[&](const S&k,const S&v){std::cout<<k<<": "<<cl(v)<<std::endl;};
 for(int i=0;i<N;++i){ int k=R()%12;
  std::vector<S> hosts{"linux","macos","windows"}, dirs{"/g/My Game","/g/x","g","/g/it's",root+"/p1",root+"/p2"};
  if(k==0){ Json r=Json::parse(c<S>({"{}",R"({"nativeModules":["a","b","a",{"id":"c"},{},5,"",{"id":""}]})",R"({"nativeModules":"a"})",R"({"nativeModules":["a","z"]})"})); out("req",join(requiredNativeModules(r))+join(missingNativeModules(r,c<std::vector<S>>({{},{"a"},{"b","c"}})))); }
  if(k==1){ S pr=c(dirs),h=c(hosts); S bd=nativeBuildDir(pr,h); if(pr[0]=='/'&&pr.starts_with(root)&&b()) put(bd+"/CMakeCache.txt",c<S>({"","X=1\nCMAKE_GENERATOR:INTERNAL=Ninja\r\nCMAKE_HOME_DIRECTORY:INTERNAL=/old \r\n","CMAKE_GENERATOR:INTERNAL=Xcode","CMAKE_GENERATOR:INTERNAL=\nCMAKE_HOME_DIRECTORY:INTERNAL="+eng+"\n","CMAKE_GENERATOR:INTERNAL=Visual Studio 17 2022\n"}));
   if(b(4))setenv("CMAKE_GENERATOR",c<S>({"Xcode","Ninja","Ninja Multi-Config",""}).c_str(),1); else unsetenv("CMAKE_GENERATOR");
   auto p=planNativeBuild(c<S>({eng,"/e'n g"}),pr,h,c<S>({"","/u/cmake"}),c<S>({"","/u/nin ja"}),b(),c<int>({0,3,-1})); out("plan",p.host+"|"+p.engineDir+"|"+p.projectDir+"|"+p.buildDir+"|"+p.cmake+join(p.configureArgs)+join(p.buildArgs)+p.editorBinary+"|"+p.launchTarget+"|"+p.headlessBinary+"|"+p.clientBinary+"|"+nativeBuildCommand(p));
   S old; bool d=dropForeignCMakeCache(bd,eng,&old); out("drop",std::to_string(d)+old+std::to_string(fs::exists(bd+"/CMakeCache.txt"))); }
  if(k==2){ S e=c<S>({root+"/eng",root}); out("where",nativeBuildDirProblem(e,c<S>({root+"/eng",root+"/eng/build/x",root+"/eng/build-a",root+"/eng/dist/q",root+"/eng/t/Builds/x",root+"/eng/t/x",root+"/engine/x","/else",root+"/eng/../eng/t",root+"/eng/Builds"}))); }
  if(k==3){ S pr=root+"/n"+std::to_string(R()%3); S bin=pr+"/bin"; auto t0=fs::file_time_type::clock::now(); S why="?";
   if(b()){put(bin,"x");fs::last_write_time(bin,t0-std::chrono::seconds(R()%5));} if(b()){put(pr+"/native/a/"+c<S>({"x.cpp"}),"x");fs::last_write_time(pr+"/native/a/x.cpp",t0-std::chrono::seconds(R()%5));} S en=c<S>({"",root+"/en","/nope"}); put(root+"/en","x");fs::last_write_time(root+"/en",t0-std::chrono::seconds(R()%5));
   bool u=nativeBuildUpToDate(bin,pr,en,b()?&why:nullptr); out("fresh",std::to_string(u)+why); }
  if(k==4){ S bd=root+"/bd"+std::to_string(R()%2); if(b())put(bd+"/gen/NativeRegistry.cpp",c<S>({"","x\n  {\"income\", 1},\n {\"b\"\n{\"zz","r.push_back({\"war\",2});{\"no\"}\n"})); S why="?"; bool h=nativeBuildHasModules(bd,c<std::vector<S>>({{},{"income"},{"war","b","q"}}),b(3)?nullptr:&why); out("mods",join(nativeBuildModules(bd))+std::to_string(h)+why); }
  if(k==5){ out("start",nativeRestartCommand(c(hosts),c<S>({"/a b/N.app","/it's"}),c(dirs))+std::to_string(int(nativeOpenAction(b(),b(),b())))+std::to_string(isProjectBuildExe(c<S>({"/g/Builds/.temp/editor-linux/x","/g/Builds/editor-x","/g/.temp/a/editor-x/y","/e/editor-x/y","","Builds/editor-","/g/Builds/./editor-q/x"})))); }
  if(k==6){ McpServerSpec sp; sp.command=c<S>({root+"/en",root+"/en","/nope",""}); put(root+"/en","x"); sp.args={"--engine","/e'n g","q\"\\"}; if(b(4)){put(root+"/bin/claude","#!/bin/sh\necho \"$@\" >> "+root+"/claude.log\nexit "+c<S>({"0","1"})+"\n");fs::permissions(root+"/bin/claude",fs::perms::all);} else fs::remove(root+"/bin/claude");
   if(b(3)) put(home+c<S>({"/.claude.json","/.cursor/mcp.json","/.codeium/windsurf/mcp_config.json","/.config/Claude/claude_desktop_config.json"}),c<S>({"","{","[]","{\"a\":1}\n","{\n \"mcpServers\": {\"nemi\": {\"command\": \""+root+"/en\"}, \"x\":{}}}","{\"mcpServers\":{\"nemi\":{\"args\":[]}}}","{\"mcpServers\":5}"})); if(b(3)) put(home+"/.codex/config.toml",c<S>({"","a=1","[mcp_servers.nemi]\ncommand = \""+root+"/en\"\n[b]\n","[mcp_servers.nemi]\ncommand=\"/z\""}));
   fs::create_directories(root+"/eng"); S id=c<S>({"claude-code","claude-desktop","cursor","windsurf","codex","project","zz"}),e="?"; bool ok=b(3)?mcpUninstall(id,sp,root+"/eng",&e):mcpInstall(id,sp,root+"/eng",&e); out("mcp",id+std::to_string(ok)+e); for(auto&x:mcpClients(sp,root+"/eng"))out("  ",x.id+x.name+x.configPath+std::to_string(x.present)+std::to_string(x.installed)+std::to_string(x.upToDate)); }
  if(k==7){ if(b(5))put(home+c<S>({"/.nemi/projects.json","/.aiverse/projects.json"}),c<S>({"{","{\"projects\":5}","{\"v\":1,\"projects\":[{\"dir\":\"/a/b\",\"opened\":5},{\"dir\":\"\"},{\"dir\":\"/a/../a/b\",\"name\":\"Q\",\"opened\":7,\"zz\":1},{\"dir\":\"/x/\",\"opened\":5}]}"})); if(b(9))fs::remove_all(home+"/.nemi"); S d=c<S>({root+"/p1",root+"/pr0/Моя",root+"/../"+fs::path(root).filename().string()+"/p1","/a/b","rel"}); if(b(3))forgetProject(d); else rememberProject(d,c<S>({"N","Имя",""}),c<S>({"",root+"/p1/./x.nemi"})); }
  if(k==8||k==7){ S r=projectsRegistry(); out("reg",r); std::ifstream f(r); for(S l;std::getline(f,l);)if(l.find("\"opened\"")==S::npos)out(" ",l); for(auto&x:recentProjects())out(" r",x.dir+"|"+x.name+"|"+x.file+"|"+std::to_string(x.lastOpened>100)+std::to_string(x.exists)); }
  if(k==9) out("name",projectFolderName(c<S>({"Моя стратегия"," a/b:c ","***","","  ","x_-1","日本 !"})));
  if(k==10){ S t=c<S>({"empty","empty","skirmish","nope","new_game","tower-defense","pkg:none"}),e="?"; S d=createProject(eng,t,c<S>({"Моя игра","Game 1","","A!B"}),c<S>({root+"/pr0",root+"/pr1",root+"/pr2",root+"/pr3",""}),c<S>({"","","f","a/b","..","Ab-1"}),&e); if(e.find("не удалось создать")!=S::npos||e.find("каталога")!=S::npos)e="E"; out("new",t+"|"+d+"|"+e); if(!d.empty()&&b(4))fs::remove_all(d); }
  if(k==11){ if(R()%4==0)for(auto&x:listTemplates(eng))out("tpl",x.id+"|"+x.dir+"|"+x.name+"|"+x.description+"|"+x.genre+"|"+x.preview+"|"+std::to_string(x.maps)+x.source+std::to_string(x.official)); for(auto&x:hubTemplates(eng,true))out("hub",x.id+x.version+x.engineTemplate+std::to_string(x.size)+x.previewUrl+x.preview); }
 }
 S all; std::vector<S> names; for(auto&e:fs::recursive_directory_iterator(root))names.push_back(e.path().string()); std::sort(names.begin(),names.end()); for(auto&x:names){ if(fs::is_regular_file(x)&&x.find("projects.json")==S::npos&&x.find("/.nemi/packages")==S::npos){std::ifstream f(x,std::ios::binary);std::stringstream q;q<<f.rdbuf();out("F",x+" "+std::to_string(std::hash<S>{}(cl(q.str()))));} else out("D",x);} }
