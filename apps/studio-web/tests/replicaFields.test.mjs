import {test} from 'node:test';
import assert from 'node:assert/strict';
import {parsePrefabDrafts,sceneFields,updateField,validateFields,changeType,fieldTypes,bindings} from '../src/panels/replicaFields.ts';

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

const part={model:'models/a.glb'};
const sprite={sprite:'icons/name.png',parent:0,offset:[0,1,0],scale:[1,1,1],rotation:[0,0,0,1]};
const asset={id:'crate',parts:[part,sprite]};
const pose={...row,...changeType('vec3','Transform.pos'),target:'crate',read:'public',
  visual:'prefab',prefab:'crate',clip:'Run',loop:false,speed:0,fade:0.15};
const call={name:'setPower',target:'crate',field:pose.key,event:'powerChanged'};

test('RPC and prefab sections edit independently without rewriting unrelated bytes',()=>{
  const text='{"bodies":[],"id":9007199254740993,"other":{"rpc":[],"prefabs":[]},"text":"[} \\""}';
  const saved=sceneFields(text).replace([pose],[call],[asset]);
  assert.ok(saved.endsWith(text.slice(1)));
  const scene=sceneFields(saved);
  assert.deepEqual(scene.rows,[pose]);
  assert.deepEqual(scene.rpc,[call]);
  assert.deepEqual(scene.prefabs,[asset]);
  assert.equal(scene.replace([pose],[call],[asset]),saved);
  const compact='{"bodies":[],"prefabs":'+JSON.stringify([asset])+',"replication":'+JSON.stringify([pose])+',"rpc":'+JSON.stringify([call])+'}';
  const edit=sceneFields(compact).replace([pose],[{...call,event:'changed'}]);
  assert.ok(edit.startsWith(compact.split('"rpc":')[0]));
  const cleared=sceneFields(edit).replace([],[],[]);
  assert.deepEqual(JSON.parse(cleared),{bodies:[],prefabs:[],replication:[],rpc:[]});
  for(const key of ['rpc','prefabs']){
    assert.throws(()=>sceneFields('{"bodies":[],"'+key+'":[],"'+key+'":[]}'));
    assert.throws(()=>sceneFields(JSON.stringify({bodies:[],[key]:null})));
  }
  assert.throws(()=>sceneFields('{"bodies":[],"r\\u0070c":[],"rpc":[]}'));
});

test('RPC signatures resolve owner writes within the correct entity or player',()=>{
  const player={...call,target:undefined};
  validateFields([row],[player]);
  validateFields([row],[{...player,target:''}]);
  validateFields([row],[{...player,name:'_'.repeat(48),event:'a'.repeat(48)}]);
  for(const delta of [{name:''},{name:'1first'},{event:'bad-name'},{event:'я'},{name:'a'.repeat(49)},
    {field:'Bag.other'},{target:null},{target:'missing'},{method:'post'}])
    assert.throws(()=>validateFields([row],[{...player,...delta}]));
  for(const delta of [{event:'different'},{name:'other'}])
    assert.throws(()=>validateFields([row],[player,{...player,...delta}]));
  assert.throws(()=>validateFields([row,{...row,write:'server',target:'crate'}],[call]));
  const many=Array.from({length:33},(_,i)=>({...player,name:'n'+i,event:'e'+i}));
  validateFields([row],many.slice(1));
  assert.throws(()=>validateFields([row],many));
});

test('prefab visuals require the referenced prefab and bounded animation options',()=>{
  const basic={...row,...changeType('vec3','LocalTransform.position'),read:'public',target:'crate',visual:'prefab',prefab:'crate'};
  const text=sceneFields('{"bodies":[]}').replace([basic],[],[asset]);
  assert.deepEqual(sceneFields(text).rows,[basic]);
  validateFields([{...pose,speed:8,fade:5,clip:'ы'.repeat(32)}],[],[asset]);
  for(const delta of [{visual:'box'},{visual:undefined},{read:'owner'},{prefab:'other'},{prefab:undefined},
    {clip:'ы'.repeat(33)},{clip:null},{loop:0},{speed:8.1},{speed:null},{fade:5.1},{fade:-1}])
    assert.throws(()=>validateFields([{...pose,...delta}],[],[asset]));
  assert.throws(()=>sceneFields(text).replace([basic],[],[]));
  for(const delta of [{read:'owner'},{visual:'sphere'},{binding:undefined}]){
    const changed=updateField(pose,delta);
    for(const key of ['prefab','speed','clip','fade','loop'])assert.ok(!(key in changed));
    validateFields([changed]);
  }
});

test('prefab drafts check content paths, earlier parents, vectors and collection bounds',()=>{
  assert.deepEqual(parsePrefabDrafts([{id:'crate',parts:JSON.stringify(asset.parts)}]),[asset]);
  assert.throws(()=>parsePrefabDrafts([{id:'crate',parts:'['}]));
  const check=parts=>validateFields([],[],[{...asset,parts}]);
  check([part,{...sprite,offset:[-1024,0,1024],scale:[0.01,1,100]}]);
  check(Array(32).fill({model:'ы'.repeat(120)}));
  for(const path of ['','/abs','a/../b','a//b','./b','a/.','foo/','a\\b','C:/b','a\0b','ы'.repeat(121)])
    assert.throws(()=>check([{model:path}]));
  for(const parts of [[],[{}],[null],[sprite],[{...part,sprite:'b'}],Array(33).fill(part)])
    assert.throws(()=>check(parts));
  for(const delta of [{parent:1},{parent:-1},{parent:0.5},{extra:1},{offset:[0,1]},{offset:[0,1,1025]},
    {rotation:[0,0,0,0]},{rotation:[0,0,1]},{scale:[0,1,1]},{scale:[1,1,101]}])
    assert.throws(()=>check([part,{...sprite,...delta}]));
  for(const id of ['','*','x'.repeat(65)])assert.throws(()=>validateFields([],[],[{...asset,id}]));
  assert.throws(()=>validateFields([],[],[asset,asset]));
  const many=Array.from({length:65},(_,i)=>({...asset,id:'a'+i}));
  validateFields([],[],many.slice(1));
  assert.throws(()=>validateFields([],[],many));
});
