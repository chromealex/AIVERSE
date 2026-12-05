import { test } from 'node:test';
import assert from 'node:assert/strict';
import { PreviewTelemetry, previewPngBytes } from '../src/nativePreviewTelemetry.ts';

const png = 'data:image/png;base64,AQIDBA==';
test('PNG payload bytes exclude base64 expansion and unchanged replies', () => {
  assert.equal(previewPngBytes(png), 4);
  assert.equal(previewPngBytes('data:image/png;base64,AQI='), 2);
  assert.equal(previewPngBytes('data:image/png;base64,AQID'), 3);
  assert.equal(previewPngBytes(undefined), 0);
  assert.equal(previewPngBytes('data:image/jpeg;base64,AQID'), 0);
  assert.equal(previewPngBytes('data:image/png;base64,A'), 0);
});
test('delivery, suppression, backpressure and latency accounting', () => {
  const t = new PreviewTelemetry();
  t.reject(); t.admit(100); t.admit(101);
  assert.equal(t.snapshot(150).pending, true);
  t.deliver(200, png); t.deliver(201, png);
  t.admit(300); t.deliver(500);
  const s = t.snapshot(500);
  assert.equal(s.accepted, 2); assert.equal(s.delivered, 2);
  assert.equal(s.backpressured, 1); assert.equal(s.unchanged, 1);
  assert.equal(s.pending, false); assert.equal(s.lastLatencyMs, 200);
  assert.equal(s.meanLatencyMs, 150); assert.equal(s.totalPngBytes, 4);
  assert.equal(s.deliveryHz, .4); assert.equal(s.imageHz, .2);
  assert.equal(s.pngBytesPerSecond, .8);
});
test('retired and failed accepted requests are counted once', () => {
  const t = new PreviewTelemetry();
  t.admit(0); t.retire(); t.retire();
  t.admit(1); t.fail(); t.fail();
  t.admit(2); t.rpcError(); t.rpcError();
  const s = t.snapshot(3);
  assert.equal(s.accepted, 3); assert.equal(s.retired, 1);
  assert.equal(s.failed, 2); assert.equal(s.rpcErrors, 2);
  assert.equal(s.delivered, 0); assert.equal(s.pending, false);
});
test('five-second window decays at idle and retains lifetime totals', () => {
  const t = new PreviewTelemetry();
  t.admit(0); t.deliver(100, png);
  assert.equal(t.snapshot(5099).deliveryHz, .2);
  const s = t.snapshot(5100);
  assert.equal(s.deliveryHz, 0); assert.equal(s.imageHz, 0);
  assert.equal(s.pngBytesPerSecond, 0); assert.equal(s.meanLatencyMs, null);
  assert.equal(s.lastLatencyMs, 100); assert.equal(s.totalPngBytes, 4);
});
test('sessions are independent and sample storage is bounded', () => {
  const a = new PreviewTelemetry(), b = new PreviewTelemetry();
  for (let i = 0; i < 300; i++) { a.admit(i); a.deliver(i, png); }
  const s = a.snapshot(300);
  assert.equal(s.delivered, 300); assert.equal(s.totalPngBytes, 1200);
  assert.equal(s.deliveryHz, 256 / 5);
  assert.equal(b.snapshot(300).delivered, 0);
});
