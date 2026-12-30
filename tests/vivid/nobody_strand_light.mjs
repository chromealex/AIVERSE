// Compare otherwise identical full exports without and with --strand-light.
import assert from 'node:assert/strict';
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
const [before,after]=process.argv.slice(2);
assert(before && after,'Supply two portrait export directories');
const old=load(before), current=load(after);
for(const name of ['LeftEye.png','RightEye.png','pigment.png'])
  assert(old.file(name).equals(current.file(name)),name);
assert.deepEqual(old.g.materials,current.g.materials);
assert.deepEqual(old.g.meshes[0].extras,current.g.meshes[0].extras);
function same(a,b) {
  const bytes=current.buffers(b);
  old.buffers(a).forEach((buffer,i)=>assert(buffer.equals(bytes[i]),'geometry or blink changed'));
}
for(const [name,p] of old.parts) {
  const q=current.parts.get(name);
  same(p.indices,q.indices);
  for(const [key,id] of Object.entries(p.attributes))same(id,q.attributes[key]);
  assert.equal(q.targets.length,p.targets.length);
  p.targets.forEach((t,i)=>{
    for(const [key,id] of Object.entries(t))same(id,q.targets[i][key]);
  });
  const a=q.attributes;
  if(name!=='Chestnut' && name!=='Ash') {
    assert.equal(a.TANGENT,undefined);
    continue;
  }
  const normals=current.array(a.NORMAL,'VEC3',3);
  const axes=current.array(a.TANGENT,'VEC4',4);
  const uv=current.array(a.TEXCOORD_0,'VEC2',2);
  assert.equal(axes.length/4,normals.length/3);
  assert.equal(uv.length*2,axes.length);
  let fibres=0;
  for(let i=0;i<axes.length/4;i++) {
    const x=axes[4*i],y=axes[4*i+1],z=axes[4*i+2];
    assert(Math.abs(Math.hypot(x,y,z)-1)<1e-5);
    assert(Math.abs(x*normals[3*i]+y*normals[3*i+1]+z*normals[3*i+2])<1e-5);
    assert.equal(Math.abs(axes[4*i+3]),1);
    const u=uv[2*i],v=uv[2*i+1];
    assert(u>=0 && u<=1 && v>0 && v<1);
    if(i%2) {
      assert.equal(u,uv[2*i-2]);
      assert(v>uv[2*i-1]);
    } else if(u===0) {
      if(i)assert.equal(uv[2*i-4],1);
      fibres++;
    } else {
      assert(u>uv[2*i-4]);
      assert.equal(v,uv[2*i-3]);
    }
  }
  console.log(name,fibres,'fibres',axes.length/4,'tangents');
  assert(fibres>0);
}
for(const stem of ['appearance',8,16,24,34,58,70,90]) {
  const look=JSON.parse(current.file(stem+'.json'));
  assert.equal(look.materials.Chestnut,'hair');
  assert.equal(look.materials.Ash,'hair');
  assert(look.values['hair.shine']>0);
}
