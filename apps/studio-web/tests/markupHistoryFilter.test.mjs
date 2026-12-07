import test from 'node:test';
import assert from 'node:assert/strict';
import {filterMarkupHistory} from '../src/panels/markupHistoryFilter.ts';

const rows=[
  {id:'abc123',surface:'game',summary:'Fix wall light'},
  {id:'def456',surface:'scene',summary:'Door alignment'},
  {id:'789abc',surface:'game',summary:'Accepted Object change',comparison:true},
  {id:'bad000',surface:'invalid',summary:'Record damaged'}
];
test('empty filter preserves native ordering and does not mutate rows',()=>{
  assert.deepEqual(filterMarkupHistory(rows,'  ','all'),rows);
  assert.notEqual(filterMarkupHistory(rows,'','all'),rows);
});
test('search combines case-insensitive terms across summary and ID',()=>{
  assert.deepEqual(filterMarkupHistory(rows,'FIX abc','all'),[rows[0]]);
  assert.deepEqual(filterMarkupHistory(rows,'door','game'),[]);
});
test('surface, pair, and invalid filters remain distinct',()=>{
  assert.deepEqual(filterMarkupHistory(rows,'','game'),[rows[0],rows[2]]);
  assert.deepEqual(filterMarkupHistory(rows,'','scene'),[rows[1]]);
  assert.deepEqual(filterMarkupHistory(rows,'','comparison'),[rows[2]]);
  assert.deepEqual(filterMarkupHistory(rows,'','invalid'),[rows[3]]);
  assert.deepEqual(filterMarkupHistory(rows,'AFTER','all'),[rows[2]]);
});
test('no match and empty archive remain empty',()=>{
  assert.deepEqual(filterMarkupHistory(rows,'missing','all'),[]);
  assert.deepEqual(filterMarkupHistory([],'','all'),[]);
});
