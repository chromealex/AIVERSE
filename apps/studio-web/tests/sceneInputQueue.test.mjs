import {test} from 'node:test';
import assert from 'node:assert/strict';
import {SceneInputQueue} from '../src/sceneInputQueue.ts';

const acquire=(generation)=>({ok:true,captureGeneration:String(generation)});
const ok={ok:true};
const down={kind:'scenePointer',phase:'down'};
const move={kind:'scenePointer',phase:'move'};
const up={kind:'scenePointer',phase:'up'};
const cancel={kind:'scenePointer',cancel:true};
function fixture(){
  const calls=[], pending=[], errors=[], results=[];
  let resets=0, recover=true;
  const queue=new SceneInputQueue({send(request){calls.push(request);return new Promise((resolve,reject)=>pending.push({resolve,reject}));},
    reset(){++resets;},canRecover:()=>recover,onError:e=>errors.push(e),onResult:r=>results.push(r)});
  const flush=()=>new Promise(resolve=>setImmediate(resolve));
  async function reply(value){assert.equal(pending.length,1);pending.shift().resolve(value);await flush();}
  async function fail(){assert.equal(pending.length,1);pending.shift().reject(new Error('bridge lost'));await flush();}
  return {queue,calls,pending,errors,results,reply,fail,flush,resetCount:()=>resets,disableRecovery:()=>{recover=false;}};
}
const wire=(sample,generation,sequence)=>({...sample,captureGeneration:String(generation),captureSequence:String(sequence)});

test('orphan move and release never acquire a lease',async()=>{
  const f=fixture();f.queue.enqueue(move);f.queue.enqueue(up);await f.queue.whenIdle();
  assert.deepEqual(f.calls,[]);
});
test('serializes pointer and keyboard edges, renews generation on next gesture',async()=>{
  const f=fixture(), key={kind:'sceneKey',key:'w',down:true};
  f.queue.enqueue(down,true,true);f.queue.enqueue(move);f.queue.enqueue(up);f.queue.enqueue(key,true);
  assert.deepEqual(f.calls,[{kind:'sceneCaptureAcquire'}]);
  await f.reply(acquire(10));await f.reply(ok);await f.reply(ok);await f.reply(ok);await f.reply(ok);
  assert.deepEqual(f.calls.slice(1),[wire(down,10,1),wire(move,10,2),wire(up,10,3),wire(key,10,4)]);
  f.queue.enqueue(down,true,true);assert.deepEqual(f.calls.at(-1),{kind:'sceneCaptureAcquire',captureGeneration:'10'});
  await f.reply(acquire(11));assert.deepEqual(f.calls.at(-1),wire(down,11,1));await f.reply(ok);
  assert.equal(f.queue.busy,false);
});
test('blur while acquisition pending skips old sample, cancels lease, preserves next gesture',async()=>{
  const f=fixture();f.queue.enqueue(down,true,true);f.queue.enqueue(move);f.queue.enqueue(cancel);f.queue.enqueue(down,true,true);
  await f.reply(acquire(20));assert.deepEqual(f.calls.at(-1),wire(cancel,20,1));
  await f.reply(ok);assert.deepEqual(f.calls.at(-1),{kind:'sceneCaptureAcquire'});
  await f.reply(acquire(21));assert.deepEqual(f.calls.at(-1),wire(down,21,1));await f.reply(ok);
  assert.equal(f.resetCount(),1);assert.equal(f.calls.filter(c=>c.phase==='down').length,1);
});
test('late rejection cannot erase new gesture after cancellation',async()=>{
  const f=fixture();f.queue.enqueue(down,true,true);await f.reply(acquire(30));
  f.queue.enqueue(cancel);f.queue.enqueue(down,true,true);
  await f.reply({ok:false,captureRejected:true,captureCanRecover:true});
  assert.deepEqual(f.calls.at(-1),{kind:'sceneCaptureAcquire'});
  await f.reply(acquire(31));assert.deepEqual(f.calls.at(-1),wire(down,31,1));await f.reply(ok);
  assert.equal(f.resetCount(),1);
});
test('recovery negotiates idle generation without replay, then accepts fresh input',async()=>{
  const f=fixture();f.queue.enqueue(down,true,true);await f.reply(acquire(40));f.queue.enqueue(up);
  await f.reply({ok:false,captureRejected:true,captureCanRecover:true,captureRecoveryGeneration:'41'});
  assert.deepEqual(f.calls.at(-1),{kind:'sceneCaptureAcquire',captureRecover:true,captureGeneration:'41'});
  await f.reply(acquire(42));assert.equal(f.calls.filter(c=>c.phase==='up').length,0);
  f.queue.enqueue(down,true,true);assert.deepEqual(f.calls.at(-1),{kind:'sceneCaptureAcquire',captureGeneration:'42'});
  await f.reply(acquire(43));await f.reply(ok);assert.equal(f.resetCount(),1);
});
test('blur during idle recovery cancels recovered lease before any new action',async()=>{
  const f=fixture();f.queue.enqueue(down,true,true);await f.reply({ok:false,captureRejected:true,captureCanRecover:true});
  f.queue.enqueue(cancel);await f.reply(acquire(50));assert.deepEqual(f.calls.at(-1),wire(cancel,50,1));await f.reply(ok);
  assert.equal(f.calls.some(c=>c.phase==='down'),false);
});
test('owner conflict / unavailable recovery never retries automatically',async()=>{
  const f=fixture();f.queue.enqueue(down,true,true);await f.reply({ok:false,captureRejected:true,captureCanRecover:false});
  assert.equal(f.calls.length,1);assert.equal(f.resetCount(),1);
  f.queue.enqueue(up);await f.queue.whenIdle();assert.equal(f.calls.length,1);
  f.disableRecovery();f.queue.enqueue(down,true,true);await f.reply({ok:false,captureCanRecover:true});assert.equal(f.calls.length,2);
});
test('overflow is bounded and retains marker across cancel and Escape supersession',async()=>{
  const f=fixture();f.queue.enqueue(down,true,true);await f.reply(acquire(60));
  for(let i=0;i<129;i++)f.queue.enqueue(move);
  assert.equal(f.queue.length,1);f.queue.enqueue(cancel);f.queue.supersedePending();
  f.queue.enqueue(down,true,true);await f.reply(ok);
  assert.deepEqual(f.calls.at(-1),wire({...cancel,captureOverflow:true},60,2));await f.reply(ok);
  assert.deepEqual(f.calls.at(-1),{kind:'sceneCaptureAcquire'});await f.reply(acquire(61));await f.reply(ok);
});
test('transport failure cancels known lease once and never retries the physical command',async()=>{
  const f=fixture();f.queue.enqueue(down,true,true);await f.reply(acquire(70));f.queue.enqueue(up);
  await f.fail();assert.deepEqual(f.calls.at(-1),wire(cancel,70,2));await f.reply(ok);
  assert.equal(f.calls.filter(c=>c.phase==='down').length,1);assert.equal(f.calls.some(c=>c.phase==='up'),false);
  assert.equal(f.errors.length,1);assert.equal(f.resetCount(),1);
});
test('transport failure during acquire does not guess generation',async()=>{
  const f=fixture();f.queue.enqueue(down,true,true);await f.fail();assert.equal(f.calls.length,1);
  f.queue.enqueue(up);await f.queue.whenIdle();assert.equal(f.calls.length,1);assert.equal(f.resetCount(),1);
});

test('stress: 256 complete gestures with delayed acknowledgements preserve FIFO and sequences',async()=>{
  const f=fixture();
  for(let n=1;n<=256;n++){
    f.queue.enqueue(down,true,true);f.queue.enqueue(move);f.queue.enqueue(up);
    await f.reply(acquire(n));await f.reply(ok);await f.reply(ok);await f.reply(ok);
    assert.deepEqual(f.calls.slice(-3),[wire(down,n,1),wire(move,n,2),wire(up,n,3)]);
    assert.equal(f.queue.busy,false);assert.equal(f.queue.length,0);
  }
  assert.equal(f.calls.length,1024);assert.equal(f.resetCount(),0);
});

test('heartbeat never acquires or queues behind an outstanding authored sample',async()=>{
  const f=fixture();f.queue.heartbeat();await f.queue.whenIdle();assert.equal(f.calls.length,0);
  f.queue.enqueue(down,true,true);f.queue.heartbeat();
  await f.reply(acquire(80));f.queue.heartbeat();assert.equal(f.queue.length,0);
  await f.reply(ok);f.queue.heartbeat();f.queue.heartbeat();
  assert.deepEqual(f.calls.at(-1),wire({kind:'sceneCaptureHeartbeat'},80,2));
  f.queue.enqueue(up);await f.reply(ok);assert.deepEqual(f.calls.at(-1),wire(up,80,3));await f.reply(ok);
  assert.equal(f.calls.length,4);f.disableRecovery();f.queue.heartbeat();assert.equal(f.calls.length,4);
});
test('expired heartbeat clears local capture without automatically reacquiring',async()=>{
  const f=fixture();f.queue.enqueue(down,true,true);await f.reply(acquire(90));await f.reply(ok);
  f.queue.heartbeat();await f.reply({ok:false,captureRejected:true,captureCanRecover:true});
  f.queue.heartbeat();f.queue.enqueue(up);await f.queue.whenIdle();
  assert.equal(f.calls.length,3);assert.equal(f.resetCount(),1);
  f.queue.enqueue(down,true,true);assert.deepEqual(f.calls.at(-1),{kind:'sceneCaptureAcquire'});
  await f.reply(acquire(91));await f.reply(ok);assert.equal(f.queue.busy,false);
});
test('blur while heartbeat is in flight orders cancellation before a fresh gesture',async()=>{
  const f=fixture();f.queue.enqueue(down,true,true);await f.reply(acquire(100));await f.reply(ok);
  f.queue.heartbeat();f.queue.enqueue(cancel);f.queue.enqueue(down,true,true);
  await f.reply(ok);assert.deepEqual(f.calls.at(-1),wire(cancel,100,3));await f.reply(ok);
  await f.reply(acquire(101));assert.deepEqual(f.calls.at(-1),wire(down,101,1));await f.reply(ok);
  assert.equal(f.resetCount(),1);
});
