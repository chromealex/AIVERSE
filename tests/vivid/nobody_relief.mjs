// Compare the measured --relief export with the same options without
// --relief. Accept only shading changes on the first primitive.
import {readFileSync as read} from 'node:fs';
import {join} from 'node:path';
import assert from 'node:assert/strict';

function asset(folder) {
  const file=name=>read(join(folder,'live',name));
  const gltf=JSON.parse(file('head.gltf'));
  const buffer=file('head.bin');
  assert.equal(buffer.length,gltf.buffers[0].byteLength);
  const values=index=>{
    const a=gltf.accessors[index], view=gltf.bufferViews[a.bufferView];
    assert.equal(a.componentType,5126);
    assert.equal(a.type,'VEC3');
    assert.equal(a.count*12,view.byteLength);
    return new Float32Array(buffer.buffer,buffer.byteOffset+view.byteOffset,3*a.count);
  };
  return {file,gltf,buffer,values};
}

const [plain,raised]=process.argv.slice(2);
assert(plain && raised,'Expected two export directories');
const a=asset(plain),b=asset(raised);
assert.deepEqual(a.gltf,b.gltf);
assert(!a.file('pigment.png').equals(b.file('pigment.png')),'Missing colour marks');
const mesh=a.gltf.meshes[0], skin=mesh.primitives[0];
const base=skin.attributes.NORMAL;
const changed=new Set([base,...skin.targets.map(t=>t.NORMAL)]);
for(const [i,accessor] of a.gltf.accessors.entries()){
  if(changed.has(i))continue;
  const {byteOffset:o,byteLength:n}=a.gltf.bufferViews[accessor.bufferView];
  assert(a.buffer.subarray(o,o+n).equals(b.buffer.subarray(o,o+n)),'Unexpected change in accessor '+i);
}
for(const age of [8,24,58,90]){
  const anchor=mesh.extras.targetNames.indexOf('VIVID_AGE_'+age);
  assert(age===58 || anchor>=0);
  const clay=join(String(age),'head.bin');
  assert(read(join(plain,clay)).equals(read(join(raised,clay))),'Clay baseline changed');
  const normal=asset=>{
    const n=asset.values(base);
    if(age===58)return n;
    const delta=asset.values(skin.targets[anchor].NORMAL);
    return n.map((v,i)=>v+delta[i]);
  };
  const n=normal(a),m=normal(b);
  let count=0,min=1;
  for(let i=0;i<n.length;i+=3){
    assert(Math.abs(Math.hypot(m[i],m[i+1],m[i+2])-1)<1e-5,'Invalid endpoint normal');
    const dot=n[i]*m[i]+n[i+1]*m[i+1]+n[i+2]*m[i+2];
    min=Math.min(min,dot);
    if(dot<.99999)count++;
  }
  console.log(age,'adjusted normals',count,'minimum dot',min.toFixed(5));
  assert(count>0 && min>=Math.cos(22*Math.PI/180)-1e-5,'Missing relief or excessive tilt');
}
