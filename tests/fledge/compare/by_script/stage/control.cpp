#define main old_main
#include "tests/fledge/controller.cpp"
#undef main
#include "log.h"
int main(int c,char**v){open("control");int N=atoi(v[1]);state=88172645463325252ull;for(int i=0;i<N;i++){rare=i%2;fprintf(S,"new control\n");fprintf(R,"new %d\n",i);
 Model m=random(1+below(16),1+below(4),below(12),false);name(m);model(m);AnimationParameters p;for(int k=0;k<8;++k)p.values["p"+std::to_string(k)]=below(3)?unit():float(below(3));params(p);auto t=settings(m);json("J",t);
 std::shared_ptr<const AnimationController>k;try{k=AnimationController::compile(m,nemi::Json::parse(t),p);}catch(const std::exception&e){out("refused",std::string(e.what()));continue;}
 fprintf(R,"made");for(auto&n:k->layerNames())r(n);fprintf(R,"\n");ControllerPlayback play;AnimationControllerPlayer::reset(play,k);Pose pose;
 for(int f=0;f<24;f++){if(below(2)){const float to=below(30)?below(2)?unit():float(below(3)):INFINITY;std::string n="p"+std::to_string(below(8));p.values[n]=to;op("p",n,to);}
  float dt=float(below(6))*.06f;op("u",dt);AnimationControllerPlayer::update(play,dt,p);if(!below(9)){op("twin");auto q=play;play=q;}if(!below(3))continue;op("r");AnimationControllerPlayer::evaluate(play,pose,p);out("pose",pose);
  fprintf(R,"at");for(size_t l=0;l<3;l++){r(play.state(l));r(play.normalizedTime(l));r(play.transition(l));}for(auto&[key,x]:p.values){r(play.triggerLatched(key));r(x);}fprintf(R,"\n");}}}
