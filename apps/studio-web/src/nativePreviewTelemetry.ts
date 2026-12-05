// Client-observed delivery metrics; no GPU timing or global scheduler access.
const windowMs = 5000;
const maxSamples = 256;
const pngPrefix = 'data:image/png;base64,';

type Delivery = { at: number; latency: number; bytes: number; image: boolean };
export type PreviewTelemetrySnapshot = {
  accepted: number; backpressured: number; delivered: number; retired: number;
  failed: number; rpcErrors: number; pending: boolean; unchanged: number;
  lastLatencyMs: number | null; meanLatencyMs: number | null;
  deliveryHz: number; imageHz: number; pngBytesPerSecond: number;
  totalPngBytes: number;
};

// The native PNG data URL contains base64; do not decode/copy image buffers.
export function previewPngBytes(url?: string): number {
  if (!url?.startsWith(pngPrefix)) return 0;
  const length = url.length - pngPrefix.length;
  if (length <= 0 || length % 4 !== 0) return 0;
  return length / 4 * 3 - (url.endsWith('==') ? 2 : url.endsWith('=') ? 1 : 0);
}

export class PreviewTelemetry {
  private samples: Delivery[] = [];
  private startedAt: number | null = null;
  private accepted = 0;
  private backpressured = 0;
  private delivered = 0;
  private retired = 0;
  private failed = 0;
  private rpcErrors = 0;
  private unchanged = 0;
  private totalPngBytes = 0;
  private lastLatencyMs: number | null = null;

  admit(startedAt: number) {
    if (this.startedAt !== null || !Number.isFinite(startedAt)) return;
    this.accepted++;
    this.startedAt = startedAt;
  }
  reject() { this.backpressured++; }
  deliver(now: number, url?: string) {
    if (this.startedAt === null || !Number.isFinite(now)) return;
    const latency = Math.max(0, now - this.startedAt);
    this.startedAt = null;
    this.delivered++;
    const bytes = previewPngBytes(url);
    if (!url) this.unchanged++;
    this.totalPngBytes += bytes;
    this.lastLatencyMs = latency;
    this.samples.push({ at: now, latency, bytes, image: !!url });
    this.prune(now);
  }
  retire() {
    if (this.startedAt === null) return;
    this.startedAt = null;
    this.retired++;
  }
  fail() {
    if (this.startedAt === null) return;
    this.startedAt = null;
    this.failed++;
  }
  rpcError() { this.rpcErrors++; this.fail(); }
  private prune(now: number) {
    while (this.samples.length && (this.samples[0].at <= now - windowMs || this.samples.length > maxSamples))
      this.samples.shift();
  }
  snapshot(now: number): PreviewTelemetrySnapshot {
    this.prune(now);
    const count = this.samples.length;
    let latency = 0, bytes = 0, images = 0;
    for (const sample of this.samples) {
      latency += sample.latency;
      bytes += sample.bytes;
      if (sample.image) images++;
    }
    return {
      accepted: this.accepted, backpressured: this.backpressured, delivered: this.delivered,
      retired: this.retired, failed: this.failed, rpcErrors: this.rpcErrors,
      pending: this.startedAt !== null, unchanged: this.unchanged,
      lastLatencyMs: this.lastLatencyMs, meanLatencyMs: count ? latency / count : null,
      deliveryHz: count / (windowMs / 1000), imageHz: images / (windowMs / 1000),
      pngBytesPerSecond: bytes / (windowMs / 1000), totalPngBytes: this.totalPngBytes,
    };
  }
}
