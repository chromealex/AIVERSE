import test from 'node:test';
import assert from 'node:assert/strict';
import { gpuMode, gpuPlatform } from '../src/panels/buildGpuLogic.ts';

test('the powerful card is the default; unknown values fall back to it', () => {
  assert.equal(gpuMode(undefined, 'windows'), 'high-performance');
  assert.equal(gpuMode({windows: 'low-power'}, 'windows'), 'low-power');
  assert.equal(gpuMode({windows: 'low-power'}, 'macos'), 'high-performance');
  assert.equal(gpuMode({web: 'fastest'}, 'web'), 'high-performance');
});

test('phones have one GPU and get no setting', () => {
  assert.equal(gpuPlatform('android'), null);
  assert.equal(gpuPlatform('ios'), null);
  assert.equal(gpuPlatform('web'), 'web');
});
