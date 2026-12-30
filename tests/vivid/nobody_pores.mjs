// Compare a full export before and after --pores, then an independent bake.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {join} from 'node:path';
import {inflateSync} from 'node:zlib';

const [, , old, current, repeated]=process.argv;
const read=(dir,file)=>readFileSync(join(dir,'live',file));
const model=dir=>JSON.parse(read(dir,'head.gltf'));
const before=model(old), after=model(current);
const skin=after.materials[0], pbr=skin.pbrMetallicRoughness;
assert.equal(skin.name,'VIVID_AGE_Skin');
assert.equal(pbr.metallicFactor,0);
function decode(info,name,n) {
  assert.equal(after.images[after.textures[info.index].source].uri,name);
  const bytes=read(current,name);
  assert(bytes.equals(read(repeated,name)),name+' varies between exports');
  assert.equal(bytes.readUInt32BE(16),n);
  assert.equal(bytes.readUInt32BE(20),n);
  assert.equal(bytes.readUInt16BE(24),0x0802);
  assert.equal(bytes.toString('ascii',37,41),'IDAT');
  const data=inflateSync(bytes.subarray(41,41+bytes.readUInt32BE(33)));
  assert.equal(data.length,n*(1+3*n));
  for(let i=0;i<n;i++)assert.equal(data[i*(1+3*n)],0);
  return data;
}
const normal=decode(skin.normalTexture,'pores.png',2048);
const oil=decode(pbr.metallicRoughnessTexture,'oil.png',256);
delete skin.normalTexture;
delete pbr.metallicRoughnessTexture;
after.images.splice(-2);
after.textures.splice(-2);
assert.deepEqual(before,after);
for(const name of ['head.bin','pigment.png','appearance.json','LeftEye.png','RightEye.png'])
  assert(read(old,name).equals(read(current,name)),name+' changed');
let active=0, min=255, max=0, sx=0, sy=0;
for(let i=0;i<2048*2048;i++) {
  const pos=1+3*i+(i>>11);
  const x=normal[pos]-127.5,y=normal[pos+1]-127.5,z=normal[pos+2]-127.5;
  assert(z>0 && Math.abs(Math.hypot(x,y,z)-127.5)<.87);
  if(x*x+y*y>64)active++;
  sx+=x; sy+=y;
}
for(let i=0;i<256*256;i++) {
  const pos=1+3*i+(i>>8);
  assert.equal(oil[pos],255);
  assert.equal(oil[pos+2],0);
  min=Math.min(min,oil[pos+1]);max=Math.max(max,oil[pos+1]);
}
assert(active>10000 && active<2048*2048*.8);
assert(Math.abs(sx)<2048*2048 && Math.abs(sy)<2048*2048);
assert(min>=173 && min<200 && max>225);
console.log('Reproducible tangent samples',active,'regional roughness',min,max);
