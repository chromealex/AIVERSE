// Offline conversion of Nobody goz/yama.ts and cizici/yama.wgsl (MIT).
// Insert the dense lid into the existing skin primitive so every material,
// morph, shadow and identity edit sees the same surface.
import assert from 'node:assert/strict';
import {readFileSync,writeFileSync,mkdirSync,copyFileSync,readdirSync,lstatSync} from 'node:fs';
import {join,resolve,basename} from 'node:path';
import {pathToFileURL} from 'node:url';

const [checkout,live,out] = process.argv.slice(2);
assert(checkout && live && out,'Expected Nobody checkout, measured live folder and new output');
const up = file => import(pathToFileURL(resolve(checkout,'src',file)));
const {kafaKur} = await up('kafes/kafa.ts');
const {ADAM} = await up('sozlesme/kisi.ts');
const {yamaKur} = await up('goz/yama.ts');
const {yamaUv} = await up('cizici/yamauv.ts');
const head = kafaKur({...ADAM,yas:58});
const coarse = head.asil.length;
const doc = JSON.parse(readFileSync(join(live,'head.gltf')));
const mesh = doc.meshes[0], skin = mesh.primitives[0];
assert(mesh.name==='VividHead' && doc.materials[skin.material].name==='VIVID_AGE_Skin');
assert.equal(doc.accessors[skin.attributes.POSITION].count,coarse);
assert.equal(doc.buffers[0].uri,'head.bin');
assert.deepEqual(mesh.extras.targetNames,[8,24,90].map(a=>'VIVID_AGE_'+a)
  .concat([8,24,58,90].map(a=>'VIVID_BLINK_'+a)));
const data = readFileSync(join(live,'head.bin'));
assert.equal(data.length,doc.buffers[0].byteLength);
const replacements = new Map();
function read(view,Type) {
  const v=doc.bufferViews[view];
  assert(v.buffer===0 && !v.byteStride && v.byteOffset+v.byteLength<=data.length);
  return new Type(data.buffer,data.byteOffset+v.byteOffset,v.byteLength/4);
}
function get(id) {
  const a=doc.accessors[id];
  assert(a.componentType===5126 && !a.byteOffset);
  if (!a.sparse) return read(a.bufferView,Float32Array);
  assert(a.sparse.indices.componentType===5125 && a.type==='VEC3');
  const indices=read(a.sparse.indices.bufferView,Uint32Array);
  const values=read(a.sparse.values.bufferView,Float32Array);
  const result=new Float32Array(3*coarse);
  indices.forEach((v,i)=>result.set(values.subarray(3*i,3*i+3),3*v));
  return result;
}
const oldIndex=doc.accessors[skin.indices];
assert(oldIndex.componentType===5125 && !oldIndex.byteOffset);
const visible=read(oldIndex.bufferView,Uint32Array);
assert.deepEqual(get(skin.attributes.TEXCOORD_0),head.uv);
const patch=yamaKur(head);
const extra=patch.kose.length/4;
const fineUV=yamaUv(patch,head);
const ids=[];
let cursor=0,removed=0;
for(let t=0;t<head.ucgen.length/3;t++) {
  const i=3*t, covered=patch.sil[t>>>5] & (1<<(t&31));
  // The shirt exporter removes hidden torso faces in source order.
  if(visible[cursor]!==head.ucgen[i] || visible[cursor+1]!==head.ucgen[i+1] ||
      visible[cursor+2]!==head.ucgen[i+2]) {
    assert(!covered,'Missing lid triangle');
    continue;
  }
  if(covered) removed++;
  else ids.push(visible[cursor],visible[cursor+1],visible[cursor+2]);
  cursor+=3;
}
assert(cursor===visible.length && removed>0,'Expected measured topology');
for(const i of patch.ucgen) ids.push(coarse+i);
oldIndex.count=ids.length;
replacements.set(oldIndex.bufferView,Uint32Array.from(ids));

function extend(id,base,fine) {
  const a=doc.accessors[id], width=a.type==='VEC2'?2:3;
  assert(base.length===coarse*width && fine.length===extra*width && fine.every(Number.isFinite));
  a.count=coarse+extra;
  if(a.min) for(let j=0;j<fine.length;j++) {
    const k=j%width;
    a.min[k]=Math.min(a.min[k],fine[j]);
    a.max[k]=Math.max(a.max[k],fine[j]);
  }
  if(!a.sparse) {
    const all=new Float32Array(a.count*width);
    all.set(base);all.set(fine,base.length);
    replacements.set(a.bufferView,all);
    return;
  }
  const sparse=a.sparse;
  const src=read(sparse.indices.bufferView,Uint32Array);
  const values=read(sparse.values.bufferView,Float32Array);
  const keys=new Uint32Array(src.length+extra), vals=new Float32Array(values.length+fine.length);
  keys.set(src);vals.set(values);
  for(let i=0;i<extra;i++){
    const j=3*i;
    if(fine[j] || fine[j+1] || fine[j+2]){
      keys[sparse.count]=coarse+i;
      vals.set(fine.subarray(j,j+3),3*sparse.count++);
    }
  }
  replacements.set(sparse.indices.bufferView,keys.subarray(0,sparse.count));
  replacements.set(sparse.values.bufferView,vals.subarray(0,3*sparse.count));
}
extend(skin.attributes.TEXCOORD_0,head.uv,fineUV);

// PN triangle evaluated relative to the linear surface. The two
// projected endpoint tangents per edge also determine the interior
// cubic control. The original boundary mask leaves the rim welded.
function surface(p,n) {
  const points=new Float32Array(3*extra), normals=new Float32Array(3*extra);
  const w=new Float64Array(3), v=new Uint32Array(3);
  const point=new Float64Array(3), normal=new Float64Array(3);
  for(let i=0;i<extra;i++) {
    const t=patch.kose[4*i]*3, packed=patch.kose[4*i+1];
    const e=(patch.kose[4*i+3]&65535)/65535;
    w[1]=(packed&65535)/65535;w[2]=(packed>>>16)/65535;w[0]=1-w[1]-w[2];
    point.fill(0);normal.fill(0);
    for(let j=0;j<3;j++){
      v[j]=3*head.ucgen[t+j];
      for(let k=0;k<3;k++){
        point[k]+=w[j]*p[v[j]+k];
        normal[k]+=w[j]*(1-e+e*w[j])*n[v[j]+k];
      }
    }
    const center=.5*w[0]*w[1]*w[2];
    for(let a=0;a<3;a++){
      const b=(a+1)%3, x=v[a], y=v[b];
      const dx=p[y]-p[x],dy=p[y+1]-p[x+1],dz=p[y+2]-p[x+2];
      const da=dx*n[x]+dy*n[x+1]+dz*n[x+2], db=dx*n[y]+dy*n[y+1]+dz*n[y+2];
      const f=2*(da+db)/Math.max(1e-14,dx*dx+dy*dy+dz*dz);
      const nx=n[x]+n[y]-f*dx, ny=n[x+1]+n[y+1]-f*dy,nz=n[x+2]+n[y+2]-f*dz;
      const weight=2*e*w[a]*w[b]/Math.max(1e-12,Math.hypot(nx,ny,nz));
      normal[0]+=weight*nx;normal[1]+=weight*ny;normal[2]+=weight*nz;
      const ca=e*da*(w[a]*w[a]*w[b]+center), cb=e*db*(w[b]*w[b]*w[a]+center);
      for(let k=0;k<3;k++)point[k]+=cb*n[y+k]-ca*n[x+k];
    }
    const len=Math.hypot(...normal);
    assert(len>1e-8);
    for(let k=0;k<3;k++){
      points[3*i+k]=point[k];normals[3*i+k]=normal[k]/len;
    }
  }
  return {POSITION:points,NORMAL:normals};
}
const keys=['POSITION','NORMAL'];
function layer(attrs) {return Object.fromEntries(keys.map(k=>[k,get(attrs[k])]))}
function sum(a,b) {return Object.fromEntries(keys.map(k=>[k,a[k].map((x,i)=>x+b[k][i])]))}
// Closing the eye unfolds the upper lid. Diffuse the closed shading
// normals along its surface, keeping lash roots and the patch rim fixed.
// Never average across the gap to the other lid or change its positions.
function relaxClosed(n) {
  const edges=patch.ucgen, mask=new Float32Array(extra);
  const mm=new Float16Array(patch.kose.buffer,patch.kose.byteOffset,8*extra);
  const ramp=x=>Math.min(1,Math.max(0,x));
  for(let i=0;i<extra;i++){
    const packed=patch.kose[4*i+3], lid=packed>>>16;
    if(lid!==0 && lid!==2)continue;
    const s=mm[8*i+5];
    mask[i]=(packed&65535)/65535*ramp((s-.6)/1.2)*ramp((12-s)/3);
  }
  const count=new Uint32Array(extra), sum=new Float32Array(n.length);
  for(const a of edges)count[a]+=2;
  for(let step=0;step<64;step++){
    sum.fill(0);
    for(let i=0;i<edges.length;i+=3)for(let k=0;k<3;k++){
      const a=3*edges[i]+k,b=3*edges[i+1]+k,c=3*edges[i+2]+k;
      sum[a]+=n[b]+n[c];sum[b]+=n[a]+n[c];sum[c]+=n[a]+n[b];
    }
    for(let i=0;i<extra;i++)if(mask[i] && count[i]){
      const j=3*i;
      for(let k=j;k<j+3;k++)n[k]+=.65*mask[i]*(sum[k]/count[i]-n[k]);
      const len=Math.hypot(n[j],n[j+1],n[j+2]);
      assert(len>1e-6);
      for(let k=j;k<j+3;k++)n[k]/=len;
    }
  }
}
function emit(attrs,base,pose,relative,shut=false) {
  const fine=surface(pose.POSITION,pose.NORMAL);
  if(shut)relaxClosed(fine.NORMAL);
  for(const k of keys)extend(attrs[k],base[k],relative?fine[k].map((x,i)=>x-relative[k][i]):fine[k]);
  return fine;
}
const rest=layer(skin.attributes);
const mature=emit(skin.attributes,rest,rest);
for(const age of [8,24,58,90]) {
  const at=name=>skin.targets[mesh.extras.targetNames.indexOf(name+age)];
  let pose=rest,open=mature;
  if(age!==58) {
    const target=at('VIVID_AGE_'), delta=layer(target);
    pose=sum(rest,delta);
    open=emit(target,delta,pose,mature);
  }
  const blink=at('VIVID_BLINK_'), move=layer(blink);
  const closed=sum(pose,move);
  const n=closed.NORMAL;
  for(let j=0;j<n.length;j+=3) {
    const length=Math.hypot(n[j],n[j+1],n[j+2]);
    assert(length>1e-6);
    for(let k=0;k<3;k++)n[j+k]/=length;
  }
  emit(blink,move,closed,open,true);
}
// Give the groom its own node in the same VividHead selection. It shares
// age channels but never blinks. Do not reserve four empty GPU layers.
assert.deepEqual(doc.nodes,[{name:'Head',mesh:0}]);
assert.deepEqual(doc.scenes,[{nodes:[0]}]);
const hair=mesh.primitives.splice(6,2);
assert.deepEqual(hair.map(p=>doc.materials[p.material].name),['VIVID_AGE_Chestnut','VIVID_AGE_Ash']);
for(const p of hair)for(const t of p.targets.splice(3)){
  assert.deepEqual(Object.keys(t),['POSITION']);
  const a=doc.accessors[t.POSITION];
  assert(a.bufferView===undefined && !a.sparse);
}
doc.meshes.push({name:mesh.name,primitives:hair,weights:mesh.weights.slice(0,3),
  extras:{targetNames:mesh.extras.targetNames.slice(0,3)}});
doc.nodes.push({name:'Groom',mesh:1});
doc.nodes[0].children=[1];
const chunks=[];
let size=0;
for(const [id,view] of doc.bufferViews.entries()){
  if(view.buffer!==0)continue;
  const arr=replacements.get(id);
  const chunk=arr?Buffer.from(arr.buffer,arr.byteOffset,arr.byteLength):
    data.subarray(view.byteOffset,view.byteOffset+view.byteLength);
  view.byteOffset=size;view.byteLength=chunk.length;size+=chunk.length;
  chunks.push(chunk);
}
doc.buffers[0].byteLength=size;
const files=readdirSync(live);
assert(files.every(name=>basename(name)===name && lstatSync(join(live,name)).isFile()));
mkdirSync(out);
for(const name of files)if(!['head.gltf','head.bin'].includes(name))copyFileSync(join(live,name),join(out,name));
writeFileSync(join(out,'head.bin'),Buffer.concat(chunks));
writeFileSync(join(out,'head.gltf'),JSON.stringify(doc));
console.log('Lid vertices',extra,'replaced triangles',removed,'patch triangles',patch.ucgen.length/3);
