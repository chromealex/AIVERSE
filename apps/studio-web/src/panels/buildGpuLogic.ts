/** Graphics card of computers with two of them (docs/gpu-choice.md): game.json gpu, edited through studio.buildGpu. */
export type GpuMode = 'high-performance' | 'low-power' | 'system';
export type GpuPlatform = 'windows' | 'linux' | 'macos' | 'web';
export type GpuInfo = Partial<Record<GpuPlatform, GpuMode>> | null | undefined;

export const GPU_MODES: readonly GpuMode[] = ['high-performance', 'low-power', 'system'];
export const GPU_LABELS: Record<GpuMode, string> = {
  'high-performance': 'Powerful (discrete)',
  'low-power': 'Power saving (integrated)',
  system: 'Let the system decide',
};
export const GPU_INFO = 'Used on computers with two graphics cards, such as laptops. Players can still pick a card for the game in their driver or system settings.';

/** The platform a build target sets, or null where devices have a single GPU (phones). */
export function gpuPlatform(target: string): GpuPlatform | null {
  return target === 'windows' || target === 'linux' || target === 'macos' || target === 'web' ? target : null;
}
export function gpuMode(info: GpuInfo, platform: GpuPlatform): GpuMode {
  const mode = info?.[platform];
  return mode && GPU_MODES.includes(mode) ? mode : 'high-performance';
}
