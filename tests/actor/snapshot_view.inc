// apps/actor/SnapshotView.h: a car driving at constant speed must move the same distance in every drawn frame,
// although snapshots come every third tick and a frame holds no, one or two ticks.
void snapshotView() {
    client::SnapshotView view;net::authority::Snapshot now;now.vehicles.resize(1);now.vehicles[0].id=7;
    const auto shown=[&]{
        const auto [a,b]=view.around(&net::authority::Snapshot::vehicles,[](const actor::Vehicle& v){return v.id==7;});
        CHECK(a&&b);const double from=a->pos.x.toDouble(),to=b->pos.x.toDouble();return from+(to-from)*view.blend();};
    double accumulated=0,before=0;uint32_t tick=0;
    for(int frame=0;frame<900;++frame){
        const double dt=frame%7==3?1.0/45:frame%5==1?1.0/75:1.0/60;   // uneven frames
        for(accumulated+=dt;accumulated>=1.0/60;accumulated-=1.0/60)
            if(++tick%3==0){now.tick=tick;now.vehicles[0].pos.x=Real::fromRatio(int(tick),2);}   // 30 m/s
        view.update(now,60,20,dt);const double at=shown();
        if(frame>240){CHECK(std::abs(at-before-dt*30)<0.05);CHECK(view.tick()<=double(now.tick)&&view.tick()>double(tick)-9);}
        before=at;
    }
    const double held=view.tick();
    for(int frame=0;frame<120;++frame)view.update(now,60,20,1.0/60);   // the connection stalls: stop at the newest
    CHECK(view.tick()>=held&&view.tick()<=double(now.tick)&&std::abs(shown()-now.vehicles[0].pos.x.toDouble())<1e-6);
    now.tick=3;view.update(now,60,20,1.0/60);CHECK(view.tick()<=3);   // another match starts over
    CHECK(!view.around(&net::authority::Snapshot::vehicles,[](const actor::Vehicle& v){return v.id==8;}).second);
}
