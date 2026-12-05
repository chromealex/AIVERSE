import { test } from 'node:test';
import assert from 'node:assert/strict';
import { qualityExtent, shouldSubmitPreview } from '../src/nativePreviewQuality.ts';

test('quality tiers preserve aspect and reduce moving pixel cost', () => {
  for (const [quality, idle, motion] of [['performance', 192, 96], ['balanced', 384, 192], ['detail', 768, 384]]) {
    assert.deepEqual(qualityExtent(2000, 2000, false, quality), { width: idle, height: idle });
    assert.deepEqual(qualityExtent(2000, 2000, true, quality), { width: motion, height: motion });
  }
  assert.deepEqual(qualityExtent(2000, 1000, false, 'detail'), { width: 1024, height: 512 });
});
test('small, invalid and extreme dimensions stay bounded', () => {
  assert.deepEqual(qualityExtent(100, 50, false, 'detail'), { width: 100, height: 50 });
  assert.deepEqual(qualityExtent(NaN, 50, false, 'detail'), { width: 2, height: 2 });
  assert.deepEqual(qualityExtent(Number.MAX_VALUE, 2, false, 'detail'), { width: 1024, height: 2 });
  assert.deepEqual(qualityExtent(2000, 2000, false, 'unknown'), { width: 384, height: 384 });
});
test('idle refresh toggle preserves required frames and backoff', () => {
  assert.equal(shouldSubmitPreview(1200, 0, false, true, false, 0, 1200), true);
  assert.equal(shouldSubmitPreview(1199, 0, false, true, false, 0, 1200), false);
  assert.equal(shouldSubmitPreview(1200, 0, false, false, false, 0, 1200), false);
  assert.equal(shouldSubmitPreview(1200, 0, false, true, true, 0, 1200), false);
  assert.equal(shouldSubmitPreview(1200, 0, true, false, true, 0, 1200), true);
  assert.equal(shouldSubmitPreview(1200, 1201, true, true, false, 0, 1200), false);
});
