export type PreviewQuality = 'performance' | 'balanced' | 'detail';

// Limits are local presentation policy, not renderer or package capabilities.
const limits = {
  performance: { idle: [256, 192], motion: [128, 96] },
  balanced: { idle: [512, 384], motion: [256, 192] },
  detail: { idle: [1024, 768], motion: [512, 384] },
} as const;

export function qualityExtent(width: number, height: number, moving: boolean, quality: PreviewQuality) {
  if (!Number.isFinite(width) || !Number.isFinite(height) || width < 2 || height < 2)
    return { width: 2, height: 2 };
  const policy = limits[quality] ?? limits.balanced;
  const [side, square] = moving ? policy.motion : policy.idle;
  // Normalize first to avoid overflow on extreme but finite dimensions.
  const longest = Math.max(width, height);
  const x = width / longest, y = height / longest;
  const size = Math.min(longest, side, square / Math.sqrt(x * y));
  return { width: Math.max(2, Math.floor(x * size)), height: Math.max(2, Math.floor(y * size)) };
}

// Disabling periodic refresh never suppresses a missing or invalidated frame,
// an explicit camera change, or a resize/quality change.
export function shouldSubmitPreview(now: number, retryAt: number, needsFrame: boolean,
                                    autoRefresh: boolean, hovered: boolean, lastFrameAt: number, idleMs: number) {
  return now >= retryAt && (needsFrame || (autoRefresh && !hovered && now - lastFrameAt >= idleMs));
}
