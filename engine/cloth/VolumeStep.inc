// Shared CPU / Metal step. One 64-lane workgroup owns a complete sample.
// Groups have disjoint write sets. Only the self-contact pass uses Jacobi deltas.
for(uint i=lane;i<u.count;i+=stride){
    Vec p=nodes[i].p;
    nodes[i].before=p;
    nodes[i].force=0;
    nodes[i].hits=0;
    nodes[i].pairs=0;
    if(nodes[i].w>0){
        Vec v=nodes[i].v,r=nodes[i].rest;
        v=v*nodes[i].drag+(r-p)*(nodes[i].returnK*u.h);
        nodes[i].p=p+v*u.h;
    }
}
for(uint j=lane;j<u.total;j+=stride)constraints[j].lambda=0;
SYNC();
for(uint iter=0;iter<4;++iter){
    for(uint group=0;group<u.groups;++group){
        for(uint j=offsets[group]+lane;j<offsets[group+1];j+=stride){
            Constraint e=constraints[j];
            Vec a=nodes[e.a].p,b=nodes[e.b].p;
            float wa=nodes[e.a].w,wb=nodes[e.b].w;
            if(e.c==e.d){
                Vec diff=a-b;float len=length(diff);
                if(wa+wb==0||len<1e-8f)continue;
                float dl=multiplier(len-e.rest,e.alpha,wa+wb,e.lambda);
                constraints[j].lambda+=dl;
                Vec q=diff*(dl/len);
                nodes[e.a].p=a+q*wa;nodes[e.b].p=b-q*wb;
            }else{
                Vec c=nodes[e.c].p,d=nodes[e.d].p;
                float wc=nodes[e.c].w,wd=nodes[e.d].w;
                Vec gb=cross(c-a,d-a)*u.scale,gc=cross(d-a,b-a)*u.scale,gd=cross(b-a,c-a)*u.scale;
                Vec ga=-(gb+gc+gd);
                float w=wa*dot(ga,ga)+wb*dot(gb,gb)+wc*dot(gc,gc)+wd*dot(gd,gd);
                if(w<=1e-12f)continue;
                float dl=multiplier(dot(b-a,gb)-e.rest,e.alpha,w,e.lambda);
                constraints[j].lambda+=dl;
                nodes[e.a].p=a+ga*(dl*wa);nodes[e.b].p=b+gb*(dl*wb);
                nodes[e.c].p=c+gc*(dl*wc);nodes[e.d].p=d+gd*(dl*wd);
            }
        }
        SYNC();
    }
    if(u.separation>0){
        for(uint i=lane;i<u.count;i+=stride){
            Vec p=nodes[i].p,ri=nodes[i].rest,shift=Vec{0,0,0};
            if(nodes[i].w>0)for(uint j=0;j<u.count;++j){
                Vec q=nodes[j].p,d=p-q;
                float d2=dot(d,d);
                if(i==j||d2>=u.separation*u.separation)continue;
                Vec rj=nodes[j].rest,r=ri-rj;
                if(dot(r,r)<u.exclude2)continue;
                float len=length(d);
                Vec axis=len>1e-8f?d*(1.0f/len):normalize(r);
                shift+=axis*((u.separation-len)*nodes[i].w/(nodes[i].w+nodes[j].w));
                nodes[i].pairs=1;
            }
            nodes[i].delta=shift;
        }
        SYNC();
        for(uint i=lane;i<u.count;i+=stride){
            Vec p=nodes[i].p,s=nodes[i].delta;
            nodes[i].p=p+s;
        }
        SYNC();
    }
    for(uint i=lane;i<u.count;i+=stride){
        if(nodes[i].w==0||u.radius<=0)continue;
        Vec p=nodes[i].p;
        // The same positional constraint and reaction accounting on both
        // backends. Released nodes keep the velocity of their previous tick.
        Vec delta=int(i)==u.attached ? Vec{u.tx,u.ty,u.tz}-p :
            contact(p,Probe{Vec{u.x,u.y,u.z},u.radius});
        if(dot(delta,delta)>0){
            nodes[i].p=p+delta;
            nodes[i].hits=1;
            nodes[i].force+=length(delta)/(nodes[i].w*u.h*u.h);
        }
    }
    SYNC();
}
for(uint i=lane;i<u.count;i+=stride){
    Vec p=nodes[i].p,old=nodes[i].before;
    Vec v=(p-old)*(1.0f/u.h);
    nodes[i].v=v;
    uint at=u.frame*u.count+i;
    output[at].p=p;output[at].speed=length(v);
    output[at].force=nodes[i].force;output[at].hits=nodes[i].hits;output[at].pairs=nodes[i].pairs;
}
