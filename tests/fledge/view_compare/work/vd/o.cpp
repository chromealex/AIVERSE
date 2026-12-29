#include "old/GameTerrainLook.cpp"
#include "old/Marks.cpp"
#define SIDE oldS
#define SIDET oldST
#define SIDEM oldSM
#include "side.inc"
int nemi::game::Rules::findDiggable(char c)const{for(size_t i=0;i<diggables.size();++i)if(diggables[i].ch==c)return int(i);return -1;}
