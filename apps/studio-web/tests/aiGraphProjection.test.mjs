import assert from 'node:assert/strict';
import test from 'node:test';
import {projectAiDefinition,replaceAiEntry,connectAiTree,appendAiTreeLeaf,deleteAiTreeLeaf} from '../src/graphs/aiGraphProjection.ts';

test('GOAP projects exact high fact bits and distinguishes positive/negative effects',()=>{
 const d={kind:'goap',actions:[
  {id:1,cost:1,set:'9223372036854775808',clear:'1'},
  {id:2,cost:2,requires:{yes:'9223372036854775808',no:'1'}}
 ]};
 const v=projectAiDefinition(d);
 assert.equal(v.notice,undefined);
 assert.ok(v.nodes.some(n=>n.id==='fact:63'));
 assert.equal(v.links.length,4);
 assert.ok(v.links.some(e=>e.from==='fact:63'&&e.to==='action:2'&&e.input==='yes'));
 assert.ok(v.links.some(e=>e.from==='action:1'&&e.to==='fact:0'&&e.output==='clear'));
 assert.throws(()=>replaceAiEntry(d,'action:1',{id:2}),/stable ID/);
 assert.equal(replaceAiEntry(d,'action:1',{id:1,cost:4}).actions[0].cost,4);
 assert.equal(d.actions[0].cost,1);
});
test('HTN projects methods separately from primitive and compound tasks',()=>{
 const d={kind:'htn',root:100,actions:[{id:1}],methods:[{id:1,task:100,subtasks:[1,100]}]};
 const v=projectAiDefinition(d);
 assert.equal(v.nodes.length,3);
 assert.equal(v.links.length,3);
 assert.ok(v.nodes.some(n=>n.id==='task:100'&&n.label.includes('root')));
 assert.ok(v.links.some(e=>e.from==='method:1'&&e.to==='task:100'));
});
test('BT reparent is immutable and preserves root, order and indices',()=>{
 const d={kind:'tree',nodes:[
  {kind:'sequence',children:[1,2]},
  {kind:'selector',children:[3,4]},
  {kind:'condition',condition:{yes:'1'}},
  {kind:'intent',action:1},
  {kind:'intent',action:2}
 ]};
 const v=projectAiDefinition(d);
 assert.equal(v.nodes.length,5);assert.equal(v.links.length,4);
 assert.equal(v.nodes[0].inputs.length,0);
 const moved=connectAiTree(d,'node:0','node:3');
 assert.deepEqual(moved.nodes[0].children,[1,2,3]);
 assert.deepEqual(moved.nodes[1].children,[4]);
 assert.deepEqual(d.nodes[1].children,[3,4]);
 assert.throws(()=>connectAiTree(d,'node:1','node:0'),/Invalid parent/);
 assert.throws(()=>connectAiTree(d,'node:2','node:3'),/Invalid parent/);
 assert.equal(replaceAiEntry(d,'node:3',{kind:'intent',action:2}).nodes[3].action,2);
});
test('projection bounds and duplicate IDs fail visibly without a partial canvas',()=>{
 const over=projectAiDefinition({kind:'goap',actions:Array.from({length:257},(_,i)=>({id:i+1}))});
 assert.match(over.notice,/Canvas limit/);assert.equal(over.nodes.length,0);
 const duplicate=projectAiDefinition({kind:'goap',actions:[{id:1},{id:1}]});
 assert.match(duplicate.notice,/Duplicate/);assert.equal(duplicate.links.length,0);
});
test('BT leaf insertion and deletion remap indices without mutating other entries',()=>{
 const d={kind:'tree',nodes:[
  {kind:'sequence',children:[1,2]},
  {kind:'intent',action:1},
  {kind:'selector',children:[3]},
  {kind:'condition',condition:{yes:'1'}}
 ]};
 const added=appendAiTreeLeaf(d,'node:2',{kind:'intent',action:2});
 assert.deepEqual(added.nodes[2].children,[3,4]);
 assert.equal(added.nodes.length,5);
 assert.equal(d.nodes.length,4);
 const removed=deleteAiTreeLeaf(added,'node:1');
 assert.deepEqual(removed.nodes[0].children,[1]);
 assert.deepEqual(removed.nodes[1].children,[2,3]);
 assert.throws(()=>deleteAiTreeLeaf(d,'node:3'),/without children/);
 assert.throws(()=>deleteAiTreeLeaf(d,'node:0'),/non-root leaf/);
 assert.throws(()=>appendAiTreeLeaf(d,'node:1',{kind:'intent',action:2}),/composite/);
});
