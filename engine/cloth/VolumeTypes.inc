struct Node {
    Packed p; float w;
    Packed before; float drag;
    Packed rest; float returnK;
    Packed v; float force;
    Packed delta; uint hits;
    uint pairs;
};
struct Constraint { uint a,b,c,d; float rest,alpha,lambda; };
struct Sample { Packed p; float speed,force; uint hits,pairs; };
struct Control {
    uint count,total,groups,frame;
    float h,scale,separation,exclude2;
    float x,y,z,radius;
    float tx,ty,tz;
    int attached;
};
