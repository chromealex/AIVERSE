// Included by Scene.cpp inside aiverse::physics.
// GPU-TWIN: exempt — Box3D tree queries, filter and pose orchestration.
// MeshSweep.inl shares the triangle advancement kernel with the GPU.
namespace {
struct SweepBody {
    b3BodyId id;
    b3Transform start,end;
    const std::vector<b3Vec3>& from;
    const std::vector<b3Vec3>& to;
    const std::vector<int32_t>& indices;
    b3ShapeId shape;
    float inverseMass;
    float travel=0, curvature=0;
    b3AABB bounds{};

    b3Transform at(float t) const {
        return {b3Lerp(start.p,end.p,t),b3NLerp(start.q,end.q,t)};
    }
    void prepare(){
        float radius=0,edit=0;
        for(size_t i=0;i<to.size();++i){
            radius=std::max({radius,b3Length(from[i]),b3Length(to[i])});
            edit=std::max(edit,b3Length(b3Sub(to[i],from[i])));
        }
        // Upper bounds on angular speed and acceleration for shortest NLerp.
        float cosine=std::min(1.f,std::abs(b3DotQuat(start.q,end.q)));
        float omega=4.f*std::sqrt((1-cosine)/(1+cosine));
        travel=omega*radius+edit+b3Length(b3Sub(end.p,start.p));
        curvature=2*omega*(omega*radius+edit);
        bounds=b3AABB_Inflate(b3AABB_Union({start.p,start.p},{end.p,end.p}),radius+.001f);
    }
    void triangle(size_t base,float t,b3Vec3* out) const {
        auto pose=at(t);
        for(int i=0;i<3;++i){
            int k=indices[base+i];
            out[i]=b3TransformPoint(pose,b3Lerp(from[k],to[k],t));
        }
    }
};

struct SweepHit {
    SweepBody *a,*b;
    float time=1;
    b3Vec3 normal{};
    size_t ia=0,ib=0;
};

struct SweepSegment {
    SweepHit& hit;
    float t0,t1,skin;
    size_t index=0;
    b3Vec3 p[6],q[6];

    b3AABB load(const SweepBody& body,size_t base,int offset){
        body.triangle(base,t0,p+offset);
        body.triangle(base,t1,q+offset);
        return b3AABB_Union(b3MakeAABB(p+offset,3,skin),b3MakeAABB(q+offset,3,skin));
    }
    static bool visit(int,uint64_t other,void* context){
        auto& s=*static_cast<SweepSegment*>(context);
        s.load(*s.hit.b,other,3);
        b3Vec3 axis;
        float f=meshSweep(s.p,s.q,s.skin,axis);
        float time=s.t0+f*(s.t1-s.t0);
        if(f<1 && time<s.hit.time && b3LengthSquared(axis)>.99f)
            s.hit={s.hit.a,s.hit.b,time,axis,s.index,size_t(other)};
        return true;
    }
};

SweepHit firstImpact(SweepBody& a,SweepBody& b){
    SweepHit hit{&a,&b};
    // Linear interpolation error <= max |x''| h² / 8. Retain the residual
    // as a margin even if an unusually large rotating asset reaches the cap.
    float curve=a.curvature+b.curvature;
    int count=int(std::clamp(std::ceil(std::sqrt(curve/.004f)),1.f,128.f));
    float skin=.0001f+curve/(8*count*count);
    for(int k=0;k<count && hit.time==1;++k){
        SweepSegment s{hit,float(k)/count,float(k+1)/count,skin,0,{},{}};
        auto tree=b3DynamicTree_Create(int(b.indices.size()/3));
        for(size_t j=0;j<b.indices.size();j+=3)
            b3DynamicTree_CreateProxy(&tree,s.load(b,j,3),1,j);
        for(;s.index<a.indices.size();s.index+=3)
            b3DynamicTree_Query(&tree,s.load(a,s.index,0),1,false,SweepSegment::visit,&s);
        b3DynamicTree_Destroy(&tree);
    }
    return hit;
}

// Keep the authored final geometry. Transfer any remaining normal displacement
// of the two contacting triangles to their bodies, weighted by inverse mass.
float finalSupport(const SweepBody& body,size_t base,float t,b3Vec3 direction){
    b3Transform pose=body.at(t);
    float support=-1e30f;
    for(int i=0;i<3;++i)
        support=std::max(support,b3Dot(direction,b3TransformPoint(pose,body.to[body.indices[base+i]])));
    return support;
}
}

void Scene::finishMeshSweeps(){
    std::vector<SweepBody> bodies;
    for(auto& s:slots_){
        if(s.indices.empty()||!b3Body_IsEnabled(s.id))continue;
        b3ShapeId shape=b3_nullShapeId;
        if(b3Body_GetShapes(s.id,&shape,1)!=1)continue;
        bodies.push_back({s.id,s.start,b3Body_GetTransform(s.id),s.previous.empty()?s.vertices:s.previous,
                          s.vertices,s.indices,shape,
                          s.motion==Motion::Dynamic?1.f/b3Body_GetMass(s.id):0.f});
        bodies.back().prepare();
    }
    std::vector<SweepHit> hits;
    std::vector<SweepBody*> order;
    for(auto& body:bodies)order.push_back(&body);
    std::stable_sort(order.begin(),order.end(),[](auto* a,auto* b){
        return a->bounds.lowerBound.x<b->bounds.lowerBound.x;
    });
    for(size_t i=0;i<order.size();++i)for(size_t j=i+1;j<order.size();++j){
        auto& a=*order[i];auto& b=*order[j];
        if(b.bounds.lowerBound.x>a.bounds.upperBound.x)break;
        if(!(a.inverseMass+b.inverseMass)||!(a.travel+b.travel)||
           !b3AABB_Overlaps(a.bounds,b.bounds)||!b3Shape_CanSweepMeshPair(a.shape,b.shape))continue;
        auto hit=firstImpact(a,b);
        if(hit.time<1)hits.push_back(hit);
    }
    std::stable_sort(hits.begin(),hits.end(),[](auto& a,auto& b){return a.time<b.time;});
    std::set<BodyHandle> stopped;
    for(auto& h:hits){
        auto& a=*h.a;auto& b=*h.b;
        if(stopped.count(handleOf(a.id))||stopped.count(handleOf(b.id)))continue;
        float overlap=finalSupport(a,h.ia,h.time,h.normal)+finalSupport(b,h.ib,h.time,b3Neg(h.normal));
        float correction=std::max(0.f,overlap+.0001f)/(a.inverseMass+b.inverseMass);
        for(auto* body:{&a,&b}){
            if(!body->inverseMass)continue;
            auto pose=body->at(h.time);
            auto shift=b3MulSV((body==&a?-1.f:1.f)*correction*body->inverseMass,h.normal);
            b3Body_SetTransform(body->id,b3Add(pose.p,shift),pose.q);
            b3Body_SetAwake(body->id,true);
            auto id=handleOf(body->id);
            stopped.insert(id);
            auto moved=std::find_if(moved_.begin(),moved_.end(),[id](auto& e){return e.body==id;});
            if(moved==moved_.end())moved_.push_back({id,false});
            else *moved={id,false};
        }
    }
    for(auto& s:slots_)s.previous.clear();
}
