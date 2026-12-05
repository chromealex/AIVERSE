import assert from 'node:assert/strict';
import test from 'node:test';
import {readAiSettingsDraft,applyAiSettings} from '../src/graphs/aiRuntimeSettings.ts';
const graph={schema:1,tickCredits:128,definitions:[{id:1,kind:'goap',workBudget:128,actions:[]}]};
test('legacy documents keep settings opt-in',()=>{
 const draft=readAiSettingsDraft(graph);
 assert.equal(draft.shared,false);assert.equal(draft.capture,false);
 const next=applyAiSettings(graph,draft);
 assert.equal(next.sharedBudget,undefined);assert.equal(next.capture,undefined);
 assert.equal(next.desiredPeriod,1);assert.equal(draft.caps.planning,'128');
});
test('shared budget and recording settings roundtrip without altering definitions',()=>{
 const draft=readAiSettingsDraft(graph);
 draft.shared=true;draft.tickCredits='512';draft.caps.environment='256';
 draft.capture=true;draft.capacity='8';draft.labels='4294967295, 1';
 const next=applyAiSettings(graph,draft);
 assert.equal(next.sharedBudget.planning,128);assert.equal(next.sharedBudget.environment,256);
 assert.deepEqual(next.capture,{capacity:8,labels:[1,4294967295]});
 assert.equal(next.definitions,graph.definitions);assert.equal(graph.capture,undefined);
 assert.deepEqual(applyAiSettings(next,readAiSettingsDraft(next)),next);
});
test('reject invalid budgets, adapter minima, fractional and exponent values',()=>{
 const draft=readAiSettingsDraft(graph);draft.shared=true;draft.caps.environment='1';
 assert.throws(()=>applyAiSettings(graph,draft),/caps/);
 draft.tickCredits='10000';draft.caps.influence='4096';
 assert.throws(()=>applyAiSettings(graph,draft),/minimum/);
 draft.caps.influence='4097';draft.caps.learned='31';
 assert.throws(()=>applyAiSettings(graph,draft),/minimum/);
 draft.caps.learned='32';draft.caps.planning='127';
 assert.throws(()=>applyAiSettings(graph,draft),/planner/);
 for(const value of ['1.0','1e3','001','-1','']){
  draft.tickCredits=value;assert.throws(()=>applyAiSettings(graph,draft),/integer/);
 }
});
test('capture requires explicit unique vocabulary and disabling removes settings',()=>{
 const draft=readAiSettingsDraft(graph);draft.capture=true;
 for(const labels of ['', '1,1','4294967296','0']){
  draft.labels=labels;assert.throws(()=>applyAiSettings(graph,draft));
 }
 draft.labels='1';const next=applyAiSettings(graph,draft);
 draft.capture=false;assert.equal(applyAiSettings(next,draft).capture,undefined);
});

test('living-world advisory caps opt in and share total credits',()=>{
 const draft=readAiSettingsDraft(graph);draft.shared=true;draft.tickCredits='256';
 assert.equal(draft.caps.motivation,'0');assert.equal(draft.caps.group,'0');
 draft.caps.motivation='32';draft.caps.group='64';
 const next=applyAiSettings(graph,draft);
 assert.equal(next.sharedBudget.motivation,32);assert.equal(next.sharedBudget.group,64);
 assert.deepEqual(applyAiSettings(next,readAiSettingsDraft(next)),next);
 draft.caps.group='128';assert.throws(()=>applyAiSettings(graph,draft),/caps/);
});
