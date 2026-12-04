import test from 'node:test';
import assert from 'node:assert/strict';
import {projectAiTrace} from '../src/graphs/aiGraphTrace.ts';

const event=(kind,id)=>({kind,id,related:0,status:0,facts:'0',cost:'0'});
const trace={available:true,status:'captured',definition:7,definitionHash:'18446744073709551615',plannerKind:0,
 events:[event('definition',7),event('goap-action-queued',1),event('goap-action-rejected',2),event('goap-action-queued',1)]};
const def={id:7,kind:'goap'},hash=trace.definitionHash;
test('exact model identity and event-to-node projection',()=>{
 const all=projectAiTrace(trace,def,hash,['action:1','action:2']);
 assert.equal(all.matched,true);assert.deepEqual(all.highlighted,['action:1','action:2']);
 assert.equal(all.heat['action:1'],1);assert.equal(all.heat['action:2'],0.5);
 const cursor=projectAiTrace(trace,def,hash,['action:1','action:2'],2);
 assert.deepEqual(cursor.highlighted,['action:2']);assert.equal(cursor.event.id,2);
 for(const wrong of ['18446744073709551614','18446744073709551616',Number(hash)])
  assert.equal(projectAiTrace(trace,def,wrong,['action:1']).matched,false);
 assert.equal(projectAiTrace(trace,{...def,id:8},hash,['action:1']).matched,false);
 assert.equal(projectAiTrace(trace,{...def,kind:'htn'},hash,['action:1']).matched,false);
});
test('bounded events and stale/non-node trace records',()=>{
 assert.equal(projectAiTrace({...trace,status:'invalidated'},def,hash,['action:1']).matched,false);
 assert.equal(projectAiTrace({...trace,events:Array(513).fill(event('goap-action-queued',1))},def,hash,['action:1']).matched,false);
 assert.deepEqual(projectAiTrace(trace,def,hash,['action:1'],0).highlighted,[]);
 assert.deepEqual(projectAiTrace(trace,def,hash,['action:1'],2).highlighted,[]);
});
