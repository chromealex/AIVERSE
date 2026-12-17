import {test} from 'node:test';
import assert from 'node:assert/strict';
import {sceneFields,validateFields} from '../src/panels/replicaFields.ts';

const row={key:'Bag.slot',read:'owner',write:'owner',min:0,max:5,initial:2};
test('Place editing preserves unrelated JSON bytes and nested sections',()=>{
  const text='{"bodies":[],"id":9007199254740993,"extra":{"replication":[]},"s":"[} \\""}';
  const saved=sceneFields(text).replace([row]);
  assert.ok(saved.endsWith(text.slice(1)));
  assert.deepEqual(sceneFields(saved).rows,[row]);
  const again=sceneFields(saved).replace([]);
  assert.ok(again.endsWith(text.slice(1)));
  assert.deepEqual(sceneFields(again).rows,[]);
  assert.throws(()=>sceneFields('{"bodies":[],"replication":[],"replication":[]}'));
});
test('Place policy rejects unknown keys, unsafe owner writes and invalid ranges',()=>{
  for(const delta of [{read:'server'},{read:'all'},{key:'../../x'},{initial:6},{initial:1.5},
      {max:2147483648},{extra:1},{min:4},{key:'x'.repeat(65)+'.a'}])
    assert.throws(()=>validateFields([{...row,...delta}]));
  assert.throws(()=>validateFields([row,row]));
  assert.throws(()=>validateFields(Array.from({length:33},(_,i)=>({...row,key:'Bag.f'+i}))));
});
