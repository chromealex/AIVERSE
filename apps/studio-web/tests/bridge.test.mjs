import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { stripTypeScriptTypes } from 'node:module';
import vm from 'node:vm';
import test from 'node:test';
import { SceneInputQueue } from '../src/sceneInputQueue.ts';

function bridge(range = 1) {
  const sent = [], timers = new Map(), delays = new Map();
  let timerId = 0;
  const window = { crypto: { getRandomValues(array) { array[0]=range; return array; } }, webkit: { messageHandlers: { aiverse: {
    postMessage: request => sent.push(request)
  } } } };
  const context = { window,
    setTimeout: (callback, ms) => { timers.set(++timerId, callback); delays.set(timerId,ms); return timerId; },
    clearTimeout: id => { timers.delete(id); delays.delete(id); }
  };
  // Exercise the actual transport with a native-host and timer test double.
  const source = readFileSync(new URL('../src/bridge.ts', import.meta.url), 'utf8')
    .replace(/^import .*;\r?\n/gm, '').replace(/^export /gm, '');
  vm.runInNewContext(stripTypeScriptTypes(source) + '\nglobalThis.invoke = invoke;', context);
  const expire=()=>{ const [id,callback]=timers.entries().next().value; timers.delete(id);delays.delete(id);callback(); };
  return { ...context, sent, timers, delays, expire };
}

for (const method of ['studio.openProject','studio.openMap','studio.newMap','studio.saveAs','studio.save','studio.assetImportPreview']) {
  test(`${method} waits for native interaction without an RPC timeout`, async () => {
    const b = bridge();
    const result = b.invoke(method, {});
    assert.equal(b.timers.size, 0);
    b.window.__aiverseReceive({ id: b.sent[0].id, result: { cancelled: true } });
    assert.equal((await result).cancelled, true);
  });
}

test('slow native calls are logged, never failed, and late replies still resolve', async () => {
  const b = bridge();
  const result = b.invoke('studio.snapshot', {});
  assert.equal(b.timers.size, 1);
  [...b.timers.values()][0]();
  assert.equal(b.sent.length, 2);
  assert.equal(b.sent[1].method, 'studio.webDiagnostic');
  assert.match(b.sent[1].params.message, /studio.snapshot/);
  b.window.__aiverseReceive({ id: b.sent[0].id, result: { mode: 'edit' } });
  assert.equal((await result).mode, 'edit');
});

test('two WebViews with pending requests resolve only their own broadcast reply',async()=>{
  const first=bridge(0xffffffff), second=bridge(8);
  const atlas=first.invoke('studio.lightBakeAtlas',{}), snapshot=second.invoke('studio.snapshot',{});
  const atlasId=first.sent[0].id, sceneId=second.sent[0].id;
  assert.ok(Number.isSafeInteger(atlasId) && atlasId < 2**47);
  assert.notEqual(atlasId,sceneId);
  for(const web of [first,second])web.window.__aiverseReceive({id:atlasId,result:{png:'atlas'}});
  assert.equal((await atlas).png,'atlas');
  assert.equal(second.timers.size,1);
  second.window.__aiverseReceive({id:sceneId,result:{mode:'edit'}});
  assert.equal((await snapshot).mode,'edit');
});

test('Linux window routes requests and replies through its injected transport', async () => {
  const b = bridge();
  const sent = [];
  b.window.__aiverseLinux = { postMessage: request => sent.push(request) };
  const pending = b.invoke('studio.snapshot', {});
  assert.equal(b.sent.length, 0);
  assert.equal(sent[0].method, 'studio.snapshot');
  b.window.__aiverseReceive({ id: sent[0].id, result: { mode: 'edit' } });
  assert.equal((await pending).mode, 'edit');
  assert.equal(b.timers.size, 0);
});

test('native replies clear ordinary call timers', async () => {
  const b = bridge();
  const result = b.invoke('studio.snapshot', {});
  b.window.__aiverseReceive({ id: b.sent[0].id, result: { mode: 'edit' } });
  assert.equal((await result).mode, 'edit');
  assert.equal(b.timers.size, 0);
});

test('project navigation carries the exact opaque version and reports native conflict', async () => {
  const b = bridge();
  const result = b.invoke('studio.projectHistoryStep', {direction:'undo',expectedVersion:'/game|project|17'});
  assert.equal(b.sent[0].method,'studio.projectHistoryStep');
  assert.equal(b.sent[0].params.direction,'undo');
  assert.equal(b.sent[0].params.expectedVersion,'/game|project|17');
  b.window.__aiverseReceive({id:b.sent[0].id,error:'Project document changed'});
  await assert.rejects(result,/Project document changed/);
  assert.equal(b.timers.size,0);
});

for(const kind of ['sceneCaptureAcquire','sceneCaptureHeartbeat','scenePointer','sceneKey','cameraDevice','cameraPhysical']){
  test(`physical ${kind} times out and late reply cannot resolve another RPC`,async()=>{
    const b=bridge();const old=b.invoke('studio.viewportInput',{kind});
    const rejected=assert.rejects(old,/Scene input RPC timed out/);
    const oldId=b.sent[0].id;
    assert.deepEqual([...b.delays.values()],[1500]);
    b.expire();await rejected;assert.equal(b.timers.size,0);
    const next=b.invoke('studio.viewportInput',{kind});
    b.window.__aiverseReceive({id:oldId,result:{obsolete:true}});
    assert.equal(b.timers.size,1);
    b.window.__aiverseReceive({id:b.sent[1].id,result:{ok:true}});
    assert.equal((await next).ok,true);assert.equal(b.timers.size,0);
  });
}
test('programmatic viewport command retains diagnostic-only timeout',async()=>{
  const b=bridge();const result=b.invoke('studio.viewportInput',{kind:'tool',tool:'move'});
  assert.deepEqual([...b.delays.values()],[30000]);b.expire();
  assert.equal(b.sent[1].method,'studio.webDiagnostic');
  b.window.__aiverseReceive({id:b.sent[0].id,result:{ok:true}});assert.equal((await result).ok,true);
});
test('real bridge deadline releases FIFO even when best-effort cancellation never answers',async()=>{
  const b=bridge();let resets=0;const errors=[];
  const queue=new SceneInputQueue({send:sample=>b.invoke('studio.viewportInput',sample),
    reset:()=>++resets,canRecover:()=>true,onError:e=>errors.push(e)});
  const flush=()=>new Promise(resolve=>setImmediate(resolve));
  queue.enqueue({kind:'scenePointer',phase:'down'},true,true);
  b.window.__aiverseReceive({id:b.sent[0].id,result:{ok:true,captureGeneration:'7'}});await flush();
  const expiredId=b.sent[1].id;
  queue.enqueue({kind:'scenePointer',phase:'up'});
  b.expire();await flush();
  assert.equal(b.sent[2].params.cancel,true);assert.equal(b.sent[2].params.captureSequence,'2');
  b.expire();await queue.whenIdle();
  assert.equal(queue.busy,false);assert.equal(queue.length,0);assert.equal(resets,1);assert.equal(errors.length,2);
  assert.equal(b.timers.size,0);
  queue.enqueue({kind:'scenePointer',phase:'down'},true,true);
  b.window.__aiverseReceive({id:expiredId,result:{ok:true}});await flush();
  assert.equal(b.sent[3].params.kind,'sceneCaptureAcquire');
  b.window.__aiverseReceive({id:b.sent[3].id,result:{ok:true,captureGeneration:'8'}});await flush();
  assert.equal(b.sent[4].params.captureGeneration,'8');
  b.window.__aiverseReceive({id:b.sent[4].id,result:{ok:true}});await queue.whenIdle();
  assert.equal(b.sent.filter(r=>r.params.phase==='up').length,0);
});
test('lost acquire reply never guesses a lease or leaves a pending request',async()=>{
  const b=bridge();const queue=new SceneInputQueue({send:sample=>b.invoke('studio.viewportInput',sample),reset:()=>{},canRecover:()=>true});
  queue.enqueue({kind:'scenePointer',phase:'down'},true,true);b.expire();await queue.whenIdle();
  assert.equal(queue.busy,false);assert.equal(b.timers.size,0);assert.equal(b.sent.length,1);
  b.window.__aiverseReceive({id:b.sent[0].id,result:{ok:true,captureGeneration:'99'}});
  queue.enqueue({kind:'scenePointer',phase:'up'});await queue.whenIdle();assert.equal(b.sent.length,1);
});
