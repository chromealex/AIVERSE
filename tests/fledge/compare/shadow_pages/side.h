#pragma once
#include "engine/render/VirtualShadowLocalCasterPages.h"
using P3=decltype(nemi::render::SunVsmWorldBounds::lo);
struct Given { std::vector<int32_t> rows; std::vector<P3> ways; nemi::render::SunVsmCasterRecords records; std::vector<int32_t> ofParts; std::vector<P3> boxes; std::vector<int32_t> parts; std::vector<nemi::render::SunVsmStrataLeaf> leaves; std::vector<nemi::render::SunVsmStrataPageRange> held; std::vector<nemi::render::VirtualShadowWish> wishes; std::vector<int64_t> names; std::vector<std::array<float,15>> views; };
struct Host { virtual void say(int64_t)=0; virtual bool draw(int64_t,int,int,int,int64_t)=0; virtual void rest(int)=0; virtual int64_t begin()=0; virtual void end()=0; virtual void cancel(int64_t)=0; virtual void poll()=0; virtual double take(int64_t)=0; virtual bool reserve(int64_t)=0; virtual void back(int64_t,int64_t)=0; };
