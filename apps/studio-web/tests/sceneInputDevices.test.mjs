import test from 'node:test';
import assert from 'node:assert/strict';
import {ScenePressedEdges,ScenePadGate} from '../src/sceneInputDevices.ts';
const pad=(index=0,axis=0,button=0)=>({index,axes:[axis,0,0,0],buttons:Array.from({length:17},(_,i)=>({value:i===0?button:0}))});
test('shortcut repeat and release require a local press after reset',()=>{
  const keys=new ScenePressedEdges();
  assert.equal(keys.down('bracketleft',true),false);
  assert.equal(keys.down('bracketleft',false),true);
  assert.equal(keys.down('bracketleft',true),true);
  keys.clear();
  assert.equal(keys.down('bracketleft',true),false);
  assert.equal(keys.up('bracketleft'),false);
  assert.equal(keys.down('bracketleft',false),true);
  assert.equal(keys.up('bracketleft'),true);
  assert.equal(keys.up('bracketleft'),false);
});
test('gamepad acquisition requires neutral after reset',()=>{
  const gate=new ScenePadGate();
  assert.equal(gate.poll(pad(0,.8)),undefined);
  assert.equal(gate.poll(pad(0,0,1)),undefined);
  assert.equal(gate.poll(pad()).connected,true);
  assert.equal(gate.poll(pad(0,.8)).axes[0],.8);
  gate.reset();assert.equal(gate.poll(pad(0,.8)),undefined);
  assert.equal(gate.poll(pad()).connected,true);
});
test('controller switch emits disconnect and reacquires neutral',()=>{
  const gate=new ScenePadGate();
  gate.poll(pad(0));
  assert.deepEqual(gate.poll(pad(1,.8)),{connected:false});
  assert.equal(gate.poll(pad(1,.8)),undefined);
  assert.equal(gate.poll(pad(1)).connected,true);
  assert.deepEqual(gate.poll(),{connected:false});
  assert.equal(gate.poll(),undefined);
});
test('invalid gamepad values invalidate acquisition',()=>{
  const gate=new ScenePadGate();gate.poll(pad());
  assert.deepEqual(gate.poll(pad(0,NaN)),{connected:false});
  assert.equal(gate.poll(pad(0,.8)),undefined);
  assert.equal(gate.poll(pad()).connected,true);
});
