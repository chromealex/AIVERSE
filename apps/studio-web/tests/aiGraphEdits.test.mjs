import assert from 'node:assert/strict';
import test from 'node:test';
import {editAiFact,addGoapAction,deleteGoapAction,appendHtnSubtask,editHtnSubtask,addHtnMethod,deleteHtnMethod,setHtnRoot} from '../src/graphs/aiGraphEdits.ts';
const goap={kind:'goap',actions:[{id:2,cost:1,set:'0'}]};
const htn={kind:'htn',root:100,actions:[{id:1,cost:1},{id:2,cost:1}],methods:[{id:1,task:100,subtasks:[1,2,1]}]};
test('GOAP edits exact bit 63 and preserves input',()=>{
 const next=editAiFact(goap,2,63,'yes',true);
 assert.equal(next.actions[0].requires.yes,'9223372036854775808');
 assert.equal(goap.actions[0].requires,undefined);
 assert.equal(editAiFact(next,2,63,'yes',false).actions[0].requires.yes,'0');
 assert.throws(()=>editAiFact(next,2,63,'no',true),/Conflicting/);
 const effect=editAiFact(goap,2,63,'set',true);
 assert.throws(()=>editAiFact(effect,2,63,'clear',true),/Conflicting/);
 assert.throws(()=>editAiFact(goap,2,64,'set',true),/Invalid/);
});
test('GOAP adds a unique stable ID and deletes only the selected action',()=>{
 const next=addGoapAction(goap);
 assert.equal(next.actions[1].id,1);
 assert.deepEqual(deleteGoapAction(next,1),goap);
 assert.throws(()=>deleteGoapAction(goap,1),/Unknown/);
});
test('HTN preserves repeated task occurrences and authored order',()=>{
 const next=appendHtnSubtask(htn,1,100);
 assert.deepEqual(next.methods[0].subtasks,[1,2,1,100]);
 const moved=editHtnSubtask(next,1,3,'up');
 assert.deepEqual(moved.methods[0].subtasks,[1,2,100,1]);
 assert.deepEqual(editHtnSubtask(moved,1,0,'remove').methods[0].subtasks,[2,100,1]);
 assert.deepEqual(htn.methods[0].subtasks,[1,2,1]);
 assert.throws(()=>appendHtnSubtask(htn,1,999),/Unknown/);
 assert.throws(()=>editHtnSubtask(htn,1,0,'up'),/Invalid/);
});
test('HTN adds methods, switches root and refuses orphaning references',()=>{
 const next=addHtnMethod(htn,101);
 assert.equal(next.methods[1].id,2);
 const rooted=setHtnRoot(next,101);
 assert.equal(rooted.root,101);
 assert.throws(()=>deleteHtnMethod(rooted,2),/orphan/);
 assert.deepEqual(deleteHtnMethod(next,2),htn);
 assert.throws(()=>addHtnMethod(htn,1),/compound/);
 assert.throws(()=>setHtnRoot(htn,999),/Unknown/);
});
