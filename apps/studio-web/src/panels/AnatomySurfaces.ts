import type {Frame,Part} from '../graphs/inspectorView';

// BP3D1 stores three indexed meshes in the same local coordinate system.
// Native MotionWeave supplies the final transform including the physical radii.
export function decodeSurfaces(binary:string) {
  const raw=atob(binary);
  if(!raw.startsWith('BP3D1'))throw Error('Unsupported BodyParts3D archive');
  const view=new DataView(Uint8Array.from(raw,c=>c.charCodeAt(0)).buffer);
  let offset=5;
  const u32=()=>{offset+=4;return view.getUint32(offset-4,true)};
  const u16=()=>{offset+=2;return view.getUint16(offset-2,true)};
  const meshes=new Map<string,{xyz:Float32Array;indices:Uint16Array;bounds:number[]}>();
  while(offset<raw.length){
    const length=view.getUint8(offset++),id=raw.slice(offset,offset+length);
    offset+=length;
    const bounds=Array.from({length:6},(_,i)=>view.getFloat32(offset+4*i,true));
    offset+=24;
    for(let level=0;level<3;level++){
      const count=u32(),faces=u32();
      if(count>65535||offset+6*(count+faces)>raw.length)throw Error('Invalid surface '+id);
      if(level){offset+=6*(count+faces);continue;}
      const xyz=new Float32Array(3*count),indices=new Uint16Array(3*faces);
      for(let i=0;i<xyz.length;i++)xyz[i]=u16()/32767.5-1;
      for(let i=0;i<indices.length;i++){
        indices[i]=u16();
        if(indices[i]>=count)throw Error('Invalid index '+id);
      }
      meshes.set(id,{xyz,indices,bounds});
    }
  }
  return meshes;
}
export type Surfaces=ReturnType<typeof decodeSurfaces>;
export type ViewMode='window'|'body'|'organs'|'all';
const colors:Record<string,string>={
  skin:'d99c78',fat:'e4b559',muscle:'ad4941',bone:'e5cfac',tendon:'e2d7bc',organ:'d77d71',
  nerve:'eab658',lymph:'709976',vessel:'b52c32',brain:'d6a698',eye:'e9d4bc',heart:'a83938',
  lung:'cf817c',liver:'863c35',kidney:'993d35',gall:'718352',spleen:'863945',trachea:'efc7a9',
  colon:'bc7963',bowel:'e69982',pancreas:'da9b64',stomach:'cb6c60',bronchi:'a05461'
};

type Mesh=NonNullable<ReturnType<Surfaces['get']>>;
const smooth=(a:number,b:number,v:number)=>{
  const t=Math.max(0,Math.min(1,(v-a)/(b-a)));return t*t*(3-2*t);
};
// BP3D1 stores normalized vertices per structure. Map a common rest-space
// point through either skin transform, irrespective of triangle ownership.
function bind(m:Mesh,w:number[]){
  const b=m.bounds;
  const a=w.map((v,i)=>i<12?v/b[3+Math.floor(i/4)]:v);
  for(let k=0;k<3;k++)a[12+k]-=a[k]*b[0]+a[4+k]*b[1]+a[8+k]*b[2];
  return a;
}
function shoulderSkin(frame:Frame,meshes:Surfaces){
  const matrix=(id:string)=>{
    const m=meshes.get(id),w=frame.parts.find(p=>p.node===id&&p.alpha)?.world;
    return m&&w?bind(m,w):undefined;
  };
  const chest=matrix('torso'),arms=[matrix('arm.R'),matrix('arm.L')];
  if(!chest)return;
  return (vertices:Float32Array,j:number,x:number,y:number,z:number)=>{
    const side=x>0?1:-1,arm=arms[x>0?1:0],r=Math.abs(x);
    if(!arm||r<.085||y<1.085||y>1.475)return;
    const elevation=Math.max(0,-side*arm[4]/Math.hypot(arm[4],arm[5],arm[6]));
    const raised=smooth(.02,.95,elevation);
    if(!raised)return;
    const cap=smooth(1.28,1.44,y);
    const width=.006+.031*smooth(1.155,1.255,y)+.022*cap;
    const split=.154-.009*cap+.010*smooth(1.22,1.10,y);
    const w=smooth(split-width,split+width,r);
    const pull=raised*smooth(1.095,1.192,y)*(1-smooth(1.28,1.365,y));
    // Lift the clavicle as the arm rises, tapering towards neck and deltoid.
    const lift=.053*raised*elevation*cap*smooth(.085,.16,r)*(1-smooth(.165,.22,r));
    const l=(1-w)**(1+4*pull),h=w**(1+4*pull);
    for(let k=0;k<3;k++){
      const a=chest[k]*x+chest[4+k]*y+chest[8+k]*z+chest[12+k];
      const b=arm[k]*x+arm[4+k]*y+arm[8+k]*z+arm[12+k];
      const fold=chest[k]*side*.145+chest[4+k]*1.337+chest[8+k]*z+chest[12+k];
      vertices[2*j+k]=a*l+b*h+fold*(1-l-h)+chest[4+k]*lift;
    }
  };
}
function surface(p:Part,mesh:Mesh,deform?:ReturnType<typeof shoulderSkin>){
  const m=p.world!,{xyz,indices}=mesh;
  const vertices=new Float32Array(xyz.length*2);
  for(let j=0;j<xyz.length;j+=3){
    for(let k=0;k<3;k++)vertices[2*j+k]=m[k]*xyz[j]+m[4+k]*xyz[j+1]+m[8+k]*xyz[j+2]+m[12+k];
    if(deform){
      const b=mesh.bounds;
      deform(vertices,j,b[0]+b[3]*xyz[j],b[1]+b[4]*xyz[j+1],b[2]+b[5]*xyz[j+2]);
    }
  }
  // Area weighted normals in world space also handle nonuniform muscle scaling.
  for(let i=0;i<indices.length;i+=3){
    const a=6*indices[i],b=6*indices[i+1],c=6*indices[i+2];
    const u=vertices[b]-vertices[a],v=vertices[b+1]-vertices[a+1],w=vertices[b+2]-vertices[a+2];
    const x=vertices[c]-vertices[a],y=vertices[c+1]-vertices[a+1],z=vertices[c+2]-vertices[a+2];
    for(let j=i;j<i+3;j++){
      const k=6*indices[j]+3;
      vertices[k]+=v*z-w*y;vertices[k+1]+=w*x-u*z;vertices[k+2]+=u*y-v*x;
    }
  }
  for(let j=3;j<vertices.length;j+=6){
    const d=Math.hypot(vertices[j],vertices[j+1],vertices[j+2])||1;
    vertices[j]/=d;vertices[j+1]/=d;vertices[j+2]/=d;
  }
  return {vertices,indices};
}

export function present(frame:Frame,items:{id:string;layer:string}[],meshes:Surfaces,mode:ViewMode,isolated:boolean,skin:number[],lod:number):Frame{
  const layers=new Map(items.map(i=>[i.id,i.layer]));
  const shoulder=isolated?undefined:shoulderSkin(frame,meshes);
  const parts=frame.parts.map(p=>{
    if(!p.alpha)return p;
    const id=p.node,key=id.split('.')[0],layer=layers.get(id)!;
    if(!isolated){
      const internal=(layer==='organ'||layer==='vessel')&&key!=='eye'&&key!=='brachial';
      if(mode==='organs'&&!internal||mode==='body'&&layer!=='skin'||
         mode==='window'&&!internal&&layer!=='skin')return {...p,alpha:0};
    }
    const mesh=meshes.get(id),rgb=colors[key]??colors[layer];
    const color=[0,2,4].map(i=>parseInt(rgb.slice(i,i+2),16)/255);
    if(layer==='skin')for(let i=0;i<3;i++)color[i]=Math.sqrt(skin[i]);
    const windowed=mode==='window'&&!isolated&&layer==='skin'&&(id==='torso'||id==='hips');
    return {...p,alpha:!isolated&&mode==='all'?p.alpha:1,color:color.map(c=>c**2.2),
      windowed,surface:mesh&&p.world&&(!frame.planes.length||(isolated&&lod===0))?surface(p,mesh,layer==='skin'&&(key==='arm'||key==='torso'||key==='neck')?shoulder:undefined):undefined,
      gloss:layer==='skin'?.055:layer==='organ'?.21:.105};
  });
  if(!isolated&&!frame.planes.length)joinSkin(parts,meshes,layers);
  return {...frame,parts};
}

// Match the original shared boundary vertices before applying the joint transforms.
// Both sides follow the midpoint of the joint, even as the chest expands.
const seams=new WeakMap<Surfaces,Map<string,[string,number][]>>();
function joinSkin(parts:Part[],meshes:Surfaces,layers:Map<string,string>){
  let pairs=seams.get(meshes);
  if(!pairs){
    pairs=new Map();
    for(const [id,{xyz,bounds:b}] of meshes){
      if(layers.get(id)!=='skin')continue;
      for(let i=0;i<xyz.length;i+=3){
        const k=[0,1,2].map(j=>Math.round((b[j]+b[j+3]*xyz[i+j])*1000)).join('/');
        if(!pairs.has(k))pairs.set(k,[]);
        pairs.get(k)!.push([id,2*i]);
      }
    }
    for(const [k,v] of pairs)if(v.every(([id])=>id===v[0][0]))pairs.delete(k);
    seams.set(meshes,pairs);
  }
  const buffers=new Map(parts.map(p=>[p.node,p.surface?.vertices]));
  for(const matches of pairs.values()){
    const visible=matches.filter(([id])=>buffers.get(id));
    if(visible.length<2)continue;
    for(let i=0;i<6;i++){
      let mean=0;
      for(const [id,j] of visible)mean+=buffers.get(id)![j+i]/visible.length;
      for(const [id,j] of visible)buffers.get(id)![j+i]=mean;
    }
  }
}
