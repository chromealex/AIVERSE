import assert from 'node:assert/strict';
import { makeEyePigment } from '../../tools/vivid-creator/eye-pigment.mjs';

const p = [.525,.466,.412,1, .48,.385,.30,0, .95,.82,.74,.8,.3224];
assert.throws(() => makeEyePigment(p.slice(0,12)));
const bytes = new Uint8Array(5).fill(37);
const rgb = () => {
  assert.equal(bytes[0],37);
  assert.equal(bytes[4],37);
  return [...bytes.slice(1,4)];
};
const eye = makeEyePigment(p);
const iris = (ao,r) => {
  eye.iris(bytes,1,[0,160,120,100,ao],1,r);
  return rgb();
};
const decode = v => ((v/255+.055)/1.055)**2.4;
const open = iris(255,3).map(decode);
for (const visibility of [0,64,128,192,255]) {
  const shaded = iris(visibility,3).map(decode);
  shaded.forEach((v,i) => assert(Math.abs(v/open[i]-(.55+.45*(visibility/255)**2))<.021));
}
iris(255,5.8).map(decode).forEach((v,i) =>
  assert(Math.abs(v/open[i]-(1-p[12]*1.22*[.92,1,1.06][i]))<.021));
const neutral = makeEyePigment([...p.slice(0,8),1,1,1,1,0]);
neutral.iris(bytes,1,[1,128,255,255],0,4);
assert.deepEqual(rgb(),[1,128,255]);
function white(x,side=1,red=0,green=0,blue=0) {
  const map = (...v) => ({w:1,h:1,v});
  const vessels = {keskin:[null,map(red)],yumusak:[map(green,blue,71,255)]};
  makeEyePigment(p,{radius:12,halfExtent:18,side,vessels}).sclera(bytes,1,x,0);
  return rgb();
}
assert(white(6).every((v,k) => v<white(7.5)[k]));
assert(white(11).every((v,k) => v>white(-11)[k]));
assert.deepEqual(white(11),white(-11,-1));
for(const layers of [[110,0,0],[0,110,0],[0,0,110]]) {
  const vessel = white(8,1,...layers);
  assert(vessel.every((v,k) => v<white(8)[k]));
  assert(vessel[0]/vessel[1]>white(8)[0]/white(8)[1]);
}
console.log('PASS iris cavity, limbus, linear colour, three vessel layers and asymmetric sclera');
