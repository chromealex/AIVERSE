import {test} from 'node:test';
import assert from 'node:assert/strict';
import {readLobby,lobbyWrite,queueCapacity} from '../src/panels/lobbyPolicy.ts';

const config={maxSize:0,publicRooms:false,revision:'9007199254740993',queues:[]};
test('enable rooms without rewriting queues or losing revision precision',()=>{
  const policy=readLobby(config);
  assert.deepEqual(lobbyWrite(policy,4,true),{expectedRevision:config.revision,maxSize:4,publicRooms:true});
  for(const size of [NaN,1,1.5,65])assert.throws(()=>lobbyWrite(policy,size,false));
  for(const size of [2,64])assert.equal(lobbyWrite(policy,size,false).maxSize,size);
});
test('invalid server state cannot be resubmitted',()=>{
  for(const delta of [{revision:1},{revision:''},{publicRooms:true},{queues:[null]},{maxSize:67}]){
    assert.throws(()=>readLobby({...config,...delta}));
  }
});
test('queue capacity is limited by the team and the room',()=>{
  const q={id:'coop',teams:2,teamSize:4,mode:'authoritative'};
  assert.equal(readLobby({...config,queues:[q]}).queues[0].teamSize,4);
  assert.equal(queueCapacity(8,q.teamSize),4);
  assert.equal(queueCapacity(2,q.teamSize),2);
  assert.equal(queueCapacity(8,1),1);
});
