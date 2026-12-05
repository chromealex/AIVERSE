import {test} from 'node:test';
import assert from 'node:assert/strict';
import {readFunctionalDraft,functionalProperties,replaceRecord,addRecord,removeRecord,removeMaskBit,curveValue,spatialMove,activePartCount,gizmoBasis,gizmoPoint,gizmoAxisEdit} from '../src/panels/spectraFunctionalModel.ts';
const minimal=()=>({format:'aiverse.spectrafx.functional-volume',version:1,asset:{definition:{parts:[{}]}}});
test('native defaults, preservation, immutable edits',()=>{
  const doc=minimal(),before=JSON.stringify(doc),d=readFunctionalDraft(doc);
  assert.equal(d.parts[0].shape,'ellipsoid');assert.equal(d.parts[0].strength.peakAt,.25);
  assert.equal(d.definition.transport.sootAbsorption,0);assert.equal(d.asset.level,3);
  const a=replaceRecord(d,'parts',0,'density',2);
  assert.equal(d.parts[0].density,0);assert.equal(a.parts[0].density,2);assert.equal(JSON.stringify(doc),before);
  const p=functionalProperties(a);assert.deepEqual(functionalProperties(readFunctionalDraft(p)),p);
  doc.asset.definition.unknown=5;assert.equal(functionalProperties(readFunctionalDraft(doc)).asset.definition.unknown,5);
  assert.equal(readFunctionalDraft({...doc,version:2}),null);
  assert.equal(readFunctionalDraft({...doc,asset:{definition:{parts:[null]}}}),null);
});
test('capacity, clone and references',()=>{
  let d=readFunctionalDraft(minimal());d=addRecord(d,'parts',0);
  d.parts[1].radius[0]=4;assert.equal(d.parts[0].radius[0],1);
  for(let i=0;i<80;i++)d=addRecord(d,'parts');assert.equal(d.parts.length,64);
  for(let i=0;i<20;i++)d=addRecord(d,'masks');assert.equal(d.masks.length,16);
  d=replaceRecord(d,'parts',0,'maskBits',0x8005);d=replaceRecord(d,'definition',0,'globalMaskBits',0x8003);
  const next=removeRecord(d,'masks',1);
  assert.equal(next.masks.length,15);assert.equal(next.parts[0].maskBits,0x4003);assert.equal(next.definition.globalMaskBits,0x4001);
  assert.equal(d.parts[0].maskBits,0x8005);assert.equal(removeRecord(d,'parts',0).parts.length,63);
  assert.equal(removeRecord(d,'masks',-1),d);assert.equal(addRecord(d,'parts',-2),d);
});
test('all 16-bit masks remap correctly at every removed index',()=>{
  for(let bits=0;bits<65536;bits++)for(let index=0;index<16;index++){
    const expected=Number.parseInt(bits.toString(2).padStart(16,'0').split('').filter((_,i)=>i!==15-index).join(''),2);
    assert.equal(removeMaskBit(bits,index),expected);
  }
});
test('smooth curve and spatial plane edit',()=>{
  const c={begin:0,peak:4,end:2,peakAt:.25};
  assert.equal(curveValue(c,0),0);assert.equal(curveValue(c,.25),4);assert.equal(curveValue(c,1),2);
  assert.equal(curveValue(c,.125),2);assert.equal(curveValue(c,.625),3);assert.equal(curveValue(c,2),2);
  assert.equal(curveValue({...c,peakAt:0},.2),0);
  const center=[1,2,3];assert.deepEqual(spatialMove(center,[0,2],.5,-1),[1.5,2,2]);assert.deepEqual(center,[1,2,3]);
  assert.equal(spatialMove(center,[0,1],1e6,0),null);assert.equal(spatialMove(center,[0,1],NaN,0),null);
});
test('authored timeline estimates repeat gaps and tier thresholds',()=>{
  let d=readFunctionalDraft(minimal());d=replaceRecord(d,'parts',0,'start',1);d=replaceRecord(d,'parts',0,'duration',2);d=replaceRecord(d,'parts',0,'period',4);d=replaceRecord(d,'parts',0,'minDetail',2);
  assert.equal(activePartCount(d,0,3),0);assert.equal(activePartCount(d,1.5,1),0);assert.equal(activePartCount(d,1.5,1.5),1);
  assert.equal(activePartCount(d,3.5,3),0);assert.equal(activePartCount(d,5.5,3),1);
  d=replaceRecord(d,'definition',0,'timeScale',2);assert.equal(activePartCount(d,2.75,3),1);
});

test('three-dimensional gizmo edits only the chosen local axis',()=>{
  const base=[1,2,3],close=(a,b)=>Math.abs(a-b)<1e-8;
  for(let yaw=-3;yaw<=3;yaw+=.15)for(let pitch=-.8;pitch<=.8;pitch+=.1){
    const basis=gizmoBasis(yaw,pitch);
    const origin=gizmoPoint(base,basis,42);
    for(let axis=0;axis<3;axis++){
      const target=[...base];target[axis]+=.25;
      const end=gizmoPoint(target,basis,42);
      const dir=basis[axis];
      const v=gizmoAxisEdit(base,axis,dir,42,end[0]-origin[0],end[1]-origin[1],false);
      if(dir[0]**2+dir[1]**2<.025){assert.equal(v,null);continue;}
      assert.ok(v.every((x,i)=>close(x,target[i])));
      assert.deepEqual(base,[1,2,3]);
    }
  }
  assert.equal(gizmoAxisEdit(base,0,[0,0],1,1,1,false),null);
  assert.equal(gizmoAxisEdit(base,0,[1,0],0,1,1,false),null);
  assert.deepEqual(gizmoAxisEdit(base,0,[1,0],1,-10000,0,true),[.01,2,3]);
  assert.deepEqual(gizmoAxisEdit(base,2,[0,-1],1,0,-2000,true),[1,2,1000]);
});
