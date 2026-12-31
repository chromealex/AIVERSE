// Compare otherwise identical full exports without and with --age-groom.
import assert from 'node:assert/strict';
import {inflateSync} from 'node:zlib';
import {readFileSync} from 'node:fs';
import {join} from 'node:path';

function load(dir) {
  const file=name=>readFileSync(join(dir,'live',name));
  const g=JSON.parse(file('head.gltf')), data=file('head.bin');
  assert.equal(g.buffers[0].byteLength,data.length);
  const parts=new Map(g.meshes[0].primitives.map(p=>[g.materials[p.material].name,p]));
  const view=id=>{
    if(id===undefined)return Buffer.alloc(0);
    const v=g.bufferViews[id];
    return data.subarray(v.byteOffset,v.byteOffset+v.byteLength);
  };
  function buffers(id) {
    const a=g.accessors[id];
    return [a.bufferView,a.sparse?.indices.bufferView,a.sparse?.values.bufferView].map(view);
  }
  function array(id,type,width) {
    const a=g.accessors[id], b=view(a.bufferView);
    assert.equal(a.type,type);
    assert.equal(a.componentType,5126);
    assert.equal(a.count*width*4,b.length);
    return new Float32Array(b.buffer,b.byteOffset,b.byteLength/4);
  }
  return {file,g,parts,buffers,array};
}
const [before,after,table]=process.argv.slice(2);
assert(before && after && table,'Expected plain and aged exports and the GPU input directory');
const old=load(before), now=load(after);
for(const name of ['LeftEye.png','RightEye.png','pores.png','oil.png'])
  assert(old.file(name).equals(now.file(name)),name);
// The fringe shadow is accumulated from the union of active young roots.
// Adult and elder tiles are independent of that fringe.
function pigment(asset) {
  const b=asset.file('pigment.png');
  assert.equal(b.readUInt32BE(16),2048);
  const data=inflateSync(b.subarray(41,41+b.readUInt32BE(33)));
  assert.equal(data.length,2048*(2048*3+1));
  return data;
}
const aSkin=pigment(old), bSkin=pigment(now);
assert(aSkin.subarray(aSkin.length/2).equals(bSkin.subarray(bSkin.length/2)));
let changedSkin=0;
for(let i=0;i<aSkin.length/2;i++)if(aSkin[i]!==bSkin[i])changedSkin++;
console.log('Youth fringe shadow changed channels',changedSkin);
const {vividPortraitFibres, ...extras}=now.g.meshes[0].extras;
assert(vividPortraitFibres===undefined || vividPortraitFibres===true);
assert.deepEqual(old.g.meshes[0].extras,extras);
function same(a,b) {
  const bytes=now.buffers(b);
  old.buffers(a).forEach((buffer,i)=>assert(buffer.equals(bytes[i]),'unrelated geometry or blink changed'));
}
for(const [name,p] of old.parts) {
  if(name==='Ash' || name==='Chestnut')continue;
  const q=now.parts.get(name);
  same(p.indices,q.indices);
  for(const [key,id] of Object.entries(p.attributes))same(id,q.attributes[key]);
  assert.equal(q.targets.length,p.targets.length);
  p.targets.forEach((t,i)=>{
    for(const [key,id] of Object.entries(t))same(id,q.targets[i][key]);
  });
}
const file=name=>readFileSync(join(table,name));
const base=file('roots.bin');
for(const age of [8,24,90]) {
  const row=file(age+'.uniform'),data=file(age+'.bin');
  assert.equal(row.readFloatLE(16),age);
  assert.equal(row.readUInt32LE(24)*48,base.length);
  assert.equal(data.length,base.length);
  const changed=[0,0,0], live=[0,0,0];
  for(let i=0;i<base.length;i+=48) {
    assert.equal(base.readBigUInt64LE(i),data.readBigUInt64LE(i));
    const type=base[i+28];
    if(type!==0 && type!==2)continue;
    if(data.readUInt16LE(i+18)>0 && data.readUInt16LE(i+16)>0) {
      live[type]++;
      if(data.readUInt32LE(i+8)!==base.readUInt32LE(i+8))changed[type]++;
    }
  }
  assert(live[0]>50000 && live[2]>1500 && changed[0]>10000);
  console.log('GPU age',age,'scalp',live[0],'brows',live[2],'direction changes',changed[0],changed[2]);
}
for(const name of ['VIVID_AGE_Chestnut','VIVID_AGE_Ash']) {
  const p=now.parts.get(name), a=p.attributes;
  const shade=now.array(a.COLOR_0,'VEC4',4), positions=now.array(a.POSITION,'VEC3',3);
  assert(shade.every(v=>Number.isFinite(v) && v>=0 && v<=1));
  assert.equal(shade.length*3,positions.length*4);
  const poses=[0,1,null,2].map(k=>k===null?null:now.array(p.targets[k].POSITION,'VEC3',3));
  const active=[0,0,0,0],pigment=[0,0,0,0];
  let changed=0;
  for(let i=0;i<positions.length;i+=6) {
    const off=i/6*8;
    if(shade[off]!==shade[off+1])changed++;
    for(let k=0;k<4;k++) {
      const delta=poses[k];
      const at=j=>positions[i+j]+(delta?delta[i+j]:0);
      assert.equal(shade[off+k],shade[off+k+4]);
      const size=Math.hypot(at(3)-at(0),at(4)-at(1),at(5)-at(2));
      assert(Number.isFinite(size) && size<.01);
      if(size>.000005) {
        active[k]++;
        pigment[k]+=shade[off+k];
      }
    }
  }
  const mean=pigment.map((sum,k)=>sum/active[k]);
  assert(active.every(n=>n>1000) && changed>1000);
  assert(mean[0]>mean[1] && mean[3]>mean[1]);
  console.log(name,'visible edge pairs',active,'transmission',mean.map(n=>n.toFixed(3)));
  for(const age of [8,24,34,58,90])assert.equal(JSON.parse(now.file(age+'.json')).materials[name],'hair');
}
