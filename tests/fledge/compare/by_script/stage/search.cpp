#define main old_main
#include "tests/fledge/pose_search.cpp"
#undef main
#include "log.h"
int main(int c,char**v){open("search");int N=atoi(v[1]);state=88172645463325252ull;for(int i=0;i<N;i++){bool faults=i%3==0;fprintf(S,"new search\n");fprintf(R,"new %d\n",i);const Model m=named(faults);model(m);
 AnimationParameters p;for(const char*n:{"a","b","c"})p.vectors[n]=arrow();params(p);std::shared_ptr<const MotionDatabase>db;auto t=settings(m,faults);json("J",t);
 try{db=MotionDatabase::compile(m,Json::parse(t),p);}catch(const std::exception&e){out("refused",std::string(e.what()));continue;}
 out("made",db->frames.size(),db->root,db->stripRoot,db->weights);std::vector<float>row;
 for(int k=0;k<4;k++){int f=below(int(db->frames.size()));float t2=db->frames[f].time+(below(3)?0:std::fabs(unit())*.1f);op("f",f,t2);db->features(db->frames[f].clip,t2,row);out("f",row);}
 MotionPlayback play;MotionPlayer::reset(play,db);Pose pose;
 for(int k=0;k<25;k++){for(auto&[n,x]:p.vectors){if(below(4))continue;const float3 to=arrow();x=to*float(below(4));op("v",n,x);}
  if(faults&&!below(20)){p.vectors.erase("c");op("e",std::string("c"));}
  float dt=float(below(6))*.03f;op("u",dt);MotionPlayer::update(play,dt,p);if(!below(9)){op("twin");auto q=play;play=q;}op("r");MotionPlayer::evaluate(play,pose);out("pose",play.clip(),play.time(),play.cost(),pose);}}}
