import test from 'node:test';
import assert from 'node:assert/strict';
import {projectCells, readPulse, frameId} from '../src/panels/pulse.ts';

test('PULSE keeps Y and yaw groups distinct, maps a peak to the matching full group', () => {
  const groups = [
    {cell:[-1,2,1], yawDeg:0, peakMs:11}, {cell:[-1,2,1], yawDeg:45, peakMs:18},
    {cell:[-1,-3,1], peakMs:21}, {cell:[1,2,1], peakMs:10}, {cell:null, peakMs:999},
  ];
  const all = projectCells(groups, null);
  assert.deepEqual(all.layers, [-3,2]);
  assert.deepEqual(all.xs, [-1,0,1]);
  assert.equal(all.cells.size,2);
  assert.equal(all.cells.get('-1,1').index,2);
  const slice = projectCells(groups,2);
  assert.equal(slice.cells.get('-1,1').index,1);
  assert.equal(slice.cells.has('0,1'),false);
  assert.deepEqual(projectCells([],null).xs,[]);
  assert.deepEqual(projectCells([{cell:[0,0,0]}, {cell:[1000000000,0,0]}],null).xs,[0,1000000000]);
});

test('PULSE checks the capture digest, operation and exact frame before linking to a result', () => {
  const sha='a'.repeat(64);
  const report={schema:1,view:'frame',snapshotOnly:true,captureSha256:sha,coverage:{},summary:{worstFrame:0},
    frame:{f:0,gpu:null},contrast:{}};
  assert.equal(readPulse('pulse_frame',report,sha,0).frame.gpu,null);
  assert.throws(()=>readPulse('pulse_frame',report,'b'.repeat(64),0),/changed/);
  assert.throws(()=>readPulse('pulse_frame',report,sha,1),/incompatible/);
  assert.throws(()=>readPulse('pulse_compare',report,sha),/incompatible/);
  assert.throws(()=>readPulse('pulse_frame',{...report, schema:2},sha,0),/incompatible/);
  assert.throws(()=>readPulse('pulse_frame',{...report, snapshotOnly:false},sha,0),/incompatible/);
  assert.throws(()=>readPulse('pulse_frame',{...report, summary:{worstFrame:2**53}},sha,0),/incompatible/);
  for (const bad of ['', ' ', '-1', '+1', '1.0', 'NaN', '1e3', '9007199254740992']) assert.equal(frameId(bad),undefined);
  assert.equal(frameId('0'),0);
  assert.equal(frameId('123'),123);
});
