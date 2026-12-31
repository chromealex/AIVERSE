import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {join} from 'node:path';

const read=(dir,file)=>readFileSync(join(dir,'live',file));
const [before,after]=process.argv.slice(2);
const gltf=JSON.parse(read(after,'head.gltf'));
const mesh=gltf.meshes[0], data=read(after,'head.bin');
const base=read(before,'head.bin');
assert.equal(data.length,gltf.buffers[0].byteLength);
assert(data.subarray(0,base.length).equals(base));
for(const file of ['LeftEye.png','RightEye.png','pigment.png','appearance.json'])
  assert(read(before,file).equals(read(after,file)),file);
assert.deepEqual(mesh.extras.targetNames,[
  'VIVID_AGE_8','VIVID_AGE_24','VIVID_AGE_90',
  'VIVID_BLINK_8','VIVID_BLINK_24','VIVID_BLINK_58','VIVID_BLINK_90'
]);
assert.deepEqual(mesh.weights,Array(7).fill(0));
function block(view,n){
  const v=gltf.bufferViews[view.bufferView];
  assert.equal(v.byteLength,n*4);
  assert(v.byteOffset>=base.length && v.byteOffset+v.byteLength<=data.length);
  return v.byteOffset;
}
for(const p of mesh.primitives){
  const name=gltf.materials[p.material].name;
  const eye=['LeftEye','RightEye'].includes(name);
  const lid=['VIVID_AGE_Skin','Lashes'].includes(name);
  assert.equal(p.targets.length,7);
  for(const target of p.targets.slice(3)){
    assert.equal('NORMAL' in target,lid);
    for(const [key,index] of Object.entries(target)){
      const a=gltf.accessors[index], s=a.sparse;
      assert.equal(a.count,gltf.accessors[p.attributes.POSITION].count);
      assert.equal(a.bufferView,undefined);
      assert.equal(Boolean(s),eye||lid,name);
      if(!s)continue;
      assert.equal(s.indices.componentType,5125);
      assert(s.count>0 && s.count<=a.count);
      const ids=block(s.indices,s.count), vals=block(s.values,s.count*3);
      let prev=-1;
      const lo=[0,0,0],hi=[0,0,0];
      for(let j=0;j<s.count;j++){
        const id=data.readUInt32LE(ids+4*j);
        assert(id>prev && id<a.count);
        prev=id;
        for(let k=0;k<3;k++){
          const v=data.readFloatLE(vals+12*j+4*k);
          assert(Number.isFinite(v));
          lo[k]=Math.min(lo[k],v);
          hi[k]=Math.max(hi[k],v);
          if(eye)assert.equal(v,k===2?Math.fround(-.0007):0);
        }
      }
      if(key==='POSITION'){
        if(eye)assert.equal(s.count,a.count);
        if(lid)assert(lo[1]<-.001,name);
        assert.deepEqual(lo,a.min);
        assert.deepEqual(hi,a.max);
        if(lid)console.log(name,s.count,'vertices, vertical mm',lo[1]*1000,hi[1]*1000);
      }
    }
  }
}
console.log('Blink data added',data.length-base.length,'bytes');
