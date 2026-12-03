import test from 'node:test';
import assert from 'node:assert/strict';
import {camera,pick} from '../src/graphs/inspectorView.ts';

test('nearest visible face follows orbit, clipping and shell visibility',()=>{
 const layer=(node,z)=>({node,min:[-1,-1,z],max:[1,1,z],alpha:1,triangles:[-1,-1,z,1,-1,z,0,1,z]});
 const parts=[layer('front',1),layer('back',-1)],frame={parts,planes:[]};
 const hit=yaw=>pick(frame,camera(parts,yaw,0,1),0,0)?.anchor;
 assert.deepEqual(hit(0),{node:'front',face:0,weights:[.25,.25,.5]});
 assert.equal(hit(Math.PI).node,'back');
 frame.planes=[0,0,1,0];
 assert.equal(hit(0).node,'back');
 parts[1].alpha=0;
 assert.equal(hit(0),undefined);
});
