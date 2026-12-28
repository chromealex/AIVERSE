import test from 'node:test';
import assert from 'node:assert/strict';
import { buildSizeDiff, buildSizeSettings, buildSizeSummary } from '../src/panels/buildSizeLogic.ts';

test('size defaults match aiversebuild: optimised, automatic modules, every Android ABI', () => {
  assert.deepEqual(buildSizeSettings(undefined), {optimizeSize:true,engineModules:'auto',androidEmulatorAbi:true});
  assert.deepEqual(buildSizeSettings({optimizeSize:false,engineModules:'auto',androidAbis:['arm64-v8a','armeabi-v7a']}),
    {optimizeSize:false,engineModules:'auto',androidEmulatorAbi:false});
  assert.equal(buildSizeSettings({engineModules:'bogus'}).engineModules, 'auto');
  assert.equal(buildSizeSummary(buildSizeSettings(null)), 'On');
  assert.equal(buildSizeSummary(buildSizeSettings({engineModules:'all'})), 'On · all modules');
  assert.equal(buildSizeSummary(buildSizeSettings({optimizeSize:false})), 'Off');
});

test('only changed fields go to studio.buildSize; a custom module list is never rewritten', () => {
  const saved = buildSizeSettings(null);
  assert.deepEqual(buildSizeDiff(saved, saved), {});
  assert.deepEqual(buildSizeDiff(saved, {...saved, engineModules:'all'}), {autoModules:false});
  assert.deepEqual(buildSizeDiff({...saved, engineModules:'all'}, saved), {autoModules:true});
  assert.deepEqual(buildSizeDiff(saved, {...saved, optimizeSize:false, androidEmulatorAbi:false}), {optimizeSize:false,androidEmulatorAbi:false});
  const custom = buildSizeSettings({engineModules:'custom'});
  assert.deepEqual(buildSizeDiff(custom, custom), {});
});
