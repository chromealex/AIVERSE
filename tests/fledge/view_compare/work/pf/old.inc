void coastDistance(const std::vector<uint8_t>& sea,int w,int h,std::vector<uint8_t>& out){
 std::vector<float> d(size_t(w)*h);
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){
  const size_t i=size_t(y)*w+x;const bool s=sea[i]!=0;
  const bool edge=(x>0&&(sea[i-1]!=0)!=s)||(x+1<w&&(sea[i+1]!=0)!=s)||(y>0&&(sea[i-size_t(w)]!=0)!=s)||(y+1<h&&(sea[i+size_t(w)]!=0)!=s);
  d[i]=edge?.5f:32.f;
 }
 for(int pass=0;pass<2;++pass){const int st=pass==0?1:-1;
  for(int y=pass==0?0:h-1;y>=0&&y<h;y+=st)for(int x=pass==0?0:w-1;x>=0&&x<w;x+=st){
   const size_t i=size_t(y)*w+x;const int px=x-st,py=y-st;float v=d[i];
   if(px>=0&&px<w)v=std::min(v,d[size_t(y)*w+px]+1.f);
   if(py>=0&&py<h){v=std::min(v,d[size_t(py)*w+x]+1.f);if(x>0)v=std::min(v,d[size_t(py)*w+x-1]+1.414214f);if(x+1<w)v=std::min(v,d[size_t(py)*w+x+1]+1.414214f);}
   d[i]=v;
  }}
 for(size_t i=0;i<d.size();++i)if(!sea[i])d[i]=-d[i];
 out.assign(size_t(w)*h*4,255);
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){
  float v=0;for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx){
   const int sx=std::clamp(x+dx,0,w-1),sy=std::clamp(y+dy,0,h-1);v+=d[size_t(sy)*w+sx]*(dx==0?2.f:1.f)*(dy==0?2.f:1.f)/16.f;}
  const uint8_t b=uint8_t(std::lround(std::clamp(.5f+v/64.f,0.f,1.f)*255.f));
  const size_t i=(size_t(y)*w+x)*4;out[i]=out[i+1]=out[i+2]=b;
 }
}