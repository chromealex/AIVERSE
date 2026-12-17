import {test} from 'node:test';
import assert from 'node:assert/strict';
import {sceneFields,validateFields,changeType,fieldTypes,bindings} from '../src/panels/replicaFields.ts';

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

test('typed fields round trip without mixing entity scopes',()=>{
  const rows=fieldTypes.map(type=>({...row,key:'Bag.'+type,...changeType(type)}));
  const bound=Object.entries(bindings).map(([name,type],i)=>({...row,target:'gate',owner:'studio-1',
    key:'Pose.f'+i,...changeType(type,name)}));
  const src=sceneFields('{"bodies":[]}').replace([...rows,...bound]);
  const saved=sceneFields(src).rows;
  assert.equal(saved.length,13);
  assert.deepEqual(saved.find(r=>r.type==='quat').initial,[0,0,0,1]);
  assert.equal(saved.at(-1).binding,'LocalTransform.rotation');
  validateFields([row,{...row,target:'other'}]);
});
test('native fields reject aliases, type confusion and invalid vectors',()=>{
  const r={...row,target:'gate',...changeType('vec3','Transform.pos')};
  for(const delta of [{binding:'Owner.player'},{target:undefined},{initial:[0,1]},{type:'float'},
    {initial:[0,0,Infinity]},{target:'../test'},{initial:[0,0,101]}])
    assert.throws(()=>validateFields([{...r,...delta}]));
  assert.throws(()=>validateFields([r,{...r,key:'Pose.other'}]));
  assert.throws(()=>validateFields([r,{...r,binding:undefined,key:'Pose.other',owner:'another'}]));
  assert.throws(()=>validateFields([{...row,type:'quat',initial:[0,0,0,0]}]));
  assert.throws(()=>validateFields([{...row,type:'string',initial:'ы'.repeat(128)}]));
  assert.throws(()=>validateFields(Array.from({length:18},(_,i)=>({...row,key:'K.x'+i,type:'string',initial:''}))));
});

test('visuals require one public native position and survive save and reopen',()=>{
  const pose={...row,...changeType('vec3','LocalTransform.position'),read:'public',target:'gate',visual:'box'};
  for(const visual of ['box','sphere']){
    const text=sceneFields('{"bodies":[]}').replace([{...pose,visual}]);
    assert.deepEqual(sceneFields(text).rows,[{...pose,visual}]);
  }
  for(const delta of [{visual:'other'},{read:'owner'},{read:'server',write:'server'},
    {binding:'LocalTransform.scale'},{binding:undefined},{max:1025},{min:-1025}])
    assert.throws(()=>validateFields([{...pose,...delta}]));
  assert.throws(()=>validateFields([pose,{...pose,key:'Gate.second',binding:'Transform.pos'}]));
  validateFields([pose,{...pose,target:'other'}]);
});
