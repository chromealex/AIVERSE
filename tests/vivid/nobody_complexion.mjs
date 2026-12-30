// Compare otherwise identical full exports, without and with --complexion.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {join} from 'node:path';
import {inflateSync} from 'node:zlib';

const [compact,full]=process.argv.slice(2);
assert(compact && full,'Supply compact and detailed portrait directories');
const read=(dir,name)=>readFileSync(join(dir,'live',name));
for(const file of ['head.gltf','head.bin','appearance.json','LeftEye.png','RightEye.png'])
  assert(read(compact,file).equals(read(full,file)),file);

function atlas(dir,n) {
  // rgbPng writes one unfiltered RGB8 IDAT.
  const data=read(dir,'pigment.png'), width=n*2, stride=1+3*width;
  assert.equal(data.readUInt32BE(16),width);
  assert.equal(data.readUInt32BE(20),width);
  assert.equal(data.toString('ascii',37,41),'IDAT');
  const raw=inflateSync(data.subarray(41,41+data.readUInt32BE(33)));
  assert.equal(raw.length,stride*width);
  for(let y=0;y<width;y++)assert.equal(raw[y*stride],0);
  return (tile,x,y)=>{
    const i=1+stride*(y+n*(tile>>1))+3*(x+n*(tile%2));
    return (raw[i]+2*raw[i+1]+raw[i+2])/4;
  };
}

const old=atlas(compact,512), current=atlas(full,1024);
for(const [tile,age] of [8,24,58,90].entries()) {
  let total=0, delta=0, fine=0, count=0;
  // Within each compact texel check variation and average exposure.
  for(let y=266;y<354;y++)for(let x=179;x<333;x++) {
    const a=current(tile,2*x,2*y), b=current(tile,2*x+1,2*y);
    const c=current(tile,2*x,2*y+1), d=current(tile,2*x+1,2*y+1);
    const value=(a+b+c+d)/4;
    total+=value;
    delta+=Math.abs(value-old(tile,x,y));
    fine+=Math.abs(a-b)+Math.abs(c-d);
    count++;
  }
  const mean=total/count, change=delta/count, detail=fine/(2*count);
  console.log(age, {mean,change,detail});
  assert(mean>60 && mean<230 && change>.01 && change<15 && detail>.05);
}
