import test from 'node:test';
import assert from 'node:assert/strict';
import {createPanelInput} from '../src/ui/panelInput.ts';
const tick=()=>new Promise(resolve=>setImmediate(resolve));

test('cancel drops a late gesture reply and waits for the new native neutral handshake',async()=>{
  const requests=[],events=[],pending=[];let cancels=0;
  const input=createPanelInput((_method,args)=>new Promise(resolve=>requests.push({args,resolve})),{
    panel:'markup',viewport:'game',gestureOnly:true,
    onEvents:e=>events.push(...e),onPending:p=>pending.push(p),onCancel:()=>++cancels
  });
  input.cancel();input.cancel();
  assert.equal(requests.length,1);
  requests[0].resolve({events:[{kind:'dragStart',x:1,y:2}]});
  await tick();
  assert.equal(requests.length,2);
  assert.deepEqual(requests[1].args.samples,[{cancel:true}]);
  assert.deepEqual(events,[]);
  requests[1].resolve({events:[{kind:'dragCancel',x:0,y:0}]});
  await tick();
  assert.deepEqual(events.map(e=>e.kind),['dragCancel']);
  assert.equal(cancels,2);assert.equal(pending.at(-1),false);
});
test('unfocused and rejected input cannot publish semantic gestures',async()=>{
  const events=[],errors=[];let cancels=0,calls=0;
  const input=createPanelInput(async()=>{
    if(++calls===1)return {events:[{kind:'dragStart',x:0,y:0}],focused:false};
    throw Error('stale lease');
  },{panel:'markup',viewport:'scene',onEvents:e=>events.push(...e),onCancel:()=>++cancels,onError:e=>errors.push(String(e))});
  input.cancel();await tick();
  assert.deepEqual(events,[]);assert.equal(cancels,2);
  input.cancel();await tick();
  assert.deepEqual(events,[]);assert.equal(errors.length,1);assert.match(errors[0],/stale lease/);
});
