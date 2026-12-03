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
function surface(p:Part,mesh:NonNullable<ReturnType<Surfaces['get']>>){
  const m=p.world!,{xyz,indices}=mesh;
  const vertices=new Float32Array(xyz.length*2);
  for(let j=0;j<xyz.length;j+=3){
    for(let k=0;k<3;k++)vertices[2*j+k]=m[k]*xyz[j]+m[4+k]*xyz[j+1]+m[8+k]*xyz[j+2]+m[12+k];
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
      windowed,surface:mesh&&p.world&&(!frame.planes.length||(isolated&&lod===0))?surface(p,mesh):undefined,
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
