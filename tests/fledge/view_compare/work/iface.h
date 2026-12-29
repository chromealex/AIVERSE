#pragma once
#include <vector>
#include <string>
#include <array>
#include <cstdint>
struct Node{std::string role,name,value,about;int level;bool a,b,c,d;};
struct MapArgs{float b[4];int w,h,cw,ch;const std::vector<uint8_t>*cells,*img;int iw,ih;const std::vector<uint8_t>*seen;std::vector<float> dots;std::vector<uint32_t> dc;std::vector<float> marks;std::vector<uint32_t> mc;std::vector<uint8_t> rings;float quad[8];bool rect;};
void old_map(const MapArgs&,std::vector<uint32_t>&base,std::vector<uint32_t>&px);
