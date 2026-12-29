struct Dev:Recorder{gfx::BufferHandle createBuffer(const gfx::BufferDesc&d)override{auto e=d;if(!e.label)e.label="";return Recorder::createBuffer(e);}uint64_t many=0;Dev(){about.backend=gfx::Backend::Vulkan;}void destroyCompute(gfx::ComputeHandle h)override{many+=h.id*7919ull;}
 void destroyBuffer(gfx::BufferHandle h)override{many+=h.id*31ull;}};
inline void prep(Dev&d,int k){state=88172645463325252ull+uint64_t(k)*104729;digest=2166136261u;d.refuses=k%3==0?0:k%3==1?300:40;}
