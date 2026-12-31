// Inspect a complete --groom portrait. Optionally compare an earlier
// export with the same options to isolate changes to the hair ribbons.
import {inflateSync} from 'node:zlib';
import assert from 'node:assert/strict';
import {readFileSync as read} from 'node:fs';
import {join} from 'node:path';

function load(folder) {
  const file = name => read(join(folder,'live',name));
  const gltf=JSON.parse(file('head.gltf')), data=file('head.bin');
  assert.equal(data.length,gltf.buffers[0].byteLength);
  const mesh=gltf.meshes[0];
  assert.deepEqual(mesh.extras.targetNames.slice(0,3),['VIVID_AGE_8','VIVID_AGE_24','VIVID_AGE_90']);
  const parts=new Map(mesh.primitives.map(p=>[gltf.materials[p.material].name,{...p,targets:p.targets.slice(0,3)}]));
  function view(i) {
    const a=gltf.accessors[i], v=gltf.bufferViews[a.bufferView];
    assert.equal(a.byteOffset??0,0);
    return data.subarray(v.byteOffset,v.byteOffset+v.byteLength);
  }
  function array(i,Type=Float32Array) {
    const b=view(i);
    assert.equal(gltf.accessors[i].componentType,Type===Uint32Array?5125:5126);
    return new Type(b.buffer,b.byteOffset,b.length/4);
  }
  return {parts,array,view,file,size:data.length};
}

const [folder,baseline]=process.argv.slice(2);
assert(folder,'Expected a full portrait export directory');
const head=load(folder);
if(baseline) {
  const old=load(baseline);
  for(const name of ['LeftEye.png','RightEye.png','appearance.json'])
    assert(head.file(name).equals(old.file(name)),name);
  for(const [name,p] of old.parts) {
    if(name==='Ash'||name==='Chestnut')continue;
    assert.deepEqual(head.parts.get(name),p);
    for(const i of [p.indices,...Object.values(p.attributes),...p.targets.flatMap(Object.values)])
      assert(head.view(i).equals(old.view(i)),name+' changed');
  }
  // The exporter emits one IDAT with unfiltered RGB scanlines.
  const atlas=asset=>{
    const bytes=asset.file('pigment.png');
    assert.equal(bytes.toString('ascii',37,41),'IDAT');
    const raw=inflateSync(bytes.subarray(41,41+bytes.readUInt32BE(33)));
    assert.equal(raw.length,1024*3073);
    return raw;
  };
  const before=atlas(old), after=atlas(head), changed=[0,0];
  assert(before.subarray(512*3073).equals(after.subarray(512*3073)),'adult pigment changed');
  for(let y=0;y<512;y++){
    for(let x=0;x<1024;x++){
      const i=3073*y+1+3*x;
      assert(after[i]<=before[i] && after[i+1]<=before[i+1] && after[i+2]<=before[i+2]);
      if(after[i]<before[i])changed[x>>9]++;
    }
  }
  assert(changed.every(n=>n>0 && n<512*512/2),'young scalp shadow');
  console.log('Shadowed pixels at 8 and 24',changed);
  console.log('Geometry bytes before and after',old.size,head.size);
}
const counts={stubble:0,adult:0,crown:0,moustache:0,scalp:0};
for(const name of ['Chestnut','Ash']) {
  const p=head.parts.get(name);
  const coords=head.array(p.attributes.POSITION);
  const offsets=p.targets.map(t=>head.array(t.POSITION));
  const triangles=head.array(p.indices,Uint32Array);
  const normal=head.array(p.attributes.NORMAL);
  for(const delta of [null,...p.targets.map(t=>head.array(t.NORMAL))]) {
    for(let i=0;i<normal.length;i+=3) {
      const component=k=>normal[i+k]+(delta?delta[i+k]:0);
      assert(Math.abs(Math.hypot(component(0),component(1),component(2))-1)<1e-4);
    }
  }
  let first=0;
  for(let j=0;j<triangles.length;) {
    let v=first;
    do {
      assert.deepEqual(triangles.subarray(j,j+6),Uint32Array.of(v,v+1,v+2,v+1,v+3,v+2));
      v+=2;
      j+=6;
    } while(triangles[j]===v);
    const steps=(v-first)/2;
    const width=delta=>{
      const at=k=>coords[first*3+k]+(delta?delta[first*3+k]:0);
      return 1e6*Math.hypot(at(0)-at(3),at(1)-at(4),at(2)-at(5));
    };
    const [child,young,old]=offsets.map(width);
    const adult=width(null);
    if(steps<=2) {
      assert(child<1,'child beard');
      if(young>1) {
        assert(adult<1 && old<1,'young stubble survived');
        counts.stubble++;
      } else if(adult>1)counts.adult++;
    } else if(steps===5) {
      assert(child<1 && young<1 && adult<1 && old>1,'elder curl visibility');
      if(coords[3*first+1]<0)counts.moustache++;
      else counts.crown++;
    } else if(steps===3 && young>1)counts.scalp++;
    first=v+2;
  }
  assert.equal(first*3,coords.length);
}
console.log(counts);
for(const [kind,count] of Object.entries(counts))assert(count>0,kind);
