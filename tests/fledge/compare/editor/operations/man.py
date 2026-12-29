import json,struct,math
def glb(path):
    B=[("Hips",None,(0,1,0)),("Spine",0,(0,.2,0)),("Chest",1,(0,.2,0)),("Neck",2,(0,.2,0)),("Head",3,(0,.1,0)),
     ("LeftUpperArm",2,(.2,.1,0)),("LeftLowerArm",5,(.25,0,0)),("LeftHand",6,(.25,0,0)),("RightUpperArm",2,(-.2,.1,0)),("RightLowerArm",8,(-.25,0,0)),("RightHand",9,(-.25,0,0)),
     ("LeftUpperLeg",0,(.1,-.05,0)),("LeftLowerLeg",11,(0,-.45,.02)),("LeftFoot",12,(0,-.45,0)),("RightUpperLeg",0,(-.1,-.05,0)),("RightLowerLeg",14,(0,-.45,.02)),("RightFoot",15,(0,-.45,0))]
    buf=b"";views=[];acc=[]
    def add(f,t,n,**k):
        nonlocal buf
        d=struct.pack("<%df"%len(f),*f) if k.pop("fl",1) else struct.pack("<%dH"%len(f),*f)
        while len(buf)%4: buf+=b"\0"
        views.append({"buffer":0,"byteOffset":len(buf),"byteLength":len(d)}); buf+=d
        acc.append({"bufferView":len(views)-1,"componentType":5126 if len(d)==4*len(f) else 5123,"count":n,"type":t,**k}); return len(acc)-1
    nodes=[{"name":n,"translation":list(t),"children":[]} for n,p,t in B]
    for i,(n,p,t) in enumerate(B):
        if p is not None: nodes[p]["children"].append(i)
    for x in nodes:
        if not x["children"]: del x["children"]
    pos=add([0,0,0,.3,0,0,0,1.8,0],"VEC3",3,min=[0,0,0],max=[.3,1.8,0]); nor=add([0,0,1]*3,"VEC3",3); idx=add([0,1,2],"SCALAR",3,fl=0)
    nodes.append({"name":"Body","mesh":0})
    an=[]
    for name,sec,dz in (("Walk",1.0,1.4),("Idle",2.0,0.0)):
        k=5; ts=add([sec*i/(k-1) for i in range(k)],"SCALAR",k,min=[0],max=[sec])
        tr=add([v for i in range(k) for v in (0,1+.02*math.sin(i),dz*i/(k-1))],"VEC3",k)
        ro=add([v for i in range(k) for v in (math.sin(.2*math.sin(i*1.57)),0,0,math.cos(.2*math.sin(i*1.57)))],"VEC4",k)
        an.append({"name":name,"samplers":[{"input":ts,"output":tr},{"input":ts,"output":ro}],"channels":[{"sampler":0,"target":{"node":0,"path":"translation"}},{"sampler":1,"target":{"node":11,"path":"rotation"}}]})
    j={"asset":{"version":"2.0"},"scene":0,"scenes":[{"nodes":[0,len(nodes)-1]}],"nodes":nodes,"meshes":[{"primitives":[{"attributes":{"POSITION":pos,"NORMAL":nor},"indices":idx}]}],"animations":an,"accessors":acc,"bufferViews":views,"buffers":[{"byteLength":len(buf)}]}
    while len(buf)%4: buf+=b"\0"
    t=json.dumps(j).encode(); t+=b" "*(-len(t)%4)
    open(path,"wb").write(struct.pack("<4sII",b"glTF",2,12+8+len(t)+8+len(buf))+struct.pack("<I4s",len(t),b"JSON")+t+struct.pack("<I4s",len(buf),b"BIN\0")+buf)
if __name__=="__main__": glb("@WORK@/man.glb")
