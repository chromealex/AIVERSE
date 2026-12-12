import test from 'node:test';
import assert from 'node:assert/strict';
import { buildSizeDiff, buildSizeSettings, buildSizeSummary } from '../src/panels/buildSizeLogic.ts';

test('size defaults match aiversebuild: optimised, every module, arm64 only', () => {
  assert.deepEqual(buildSizeSettings(undefined), {optimizeSize:true,engineModules:'all',androidEmulatorAbi:false});
  assert.deepEqual(buildSizeSettings({optimizeSize:false,engineModules:'auto',androidAbis:['arm64-v8a','x86_64']}),
    {optimizeSize:false,engineModules:'auto',androidEmulatorAbi:true});
  assert.equal(buildSizeSettings({engineModules:'bogus'}).engineModules, 'all');
  assert.equal(buildSizeSummary(buildSizeSettings(null)), 'On · all modules');
  assert.equal(buildSizeSummary(buildSizeSettings({optimizeSize:false})), 'Off');
});

test('only changed fields go to studio.buildSize; a custom module list is never rewritten', () => {
  const saved = buildSizeSettings(null);
  assert.deepEqual(buildSizeDiff(saved, saved), {});
  assert.deepEqual(buildSizeDiff(saved, {...saved, engineModules:'auto'}), {autoModules:true});
  assert.deepEqual(buildSizeDiff({...saved, engineModules:'auto'}, saved), {autoModules:false});
  assert.deepEqual(buildSizeDiff(saved, {...saved, optimizeSize:false, androidEmulatorAbi:true}), {optimizeSize:false,androidEmulatorAbi:true});
  const custom = buildSizeSettings({engineModules:'custom'});
  assert.deepEqual(buildSizeDiff(custom, custom), {});
});
