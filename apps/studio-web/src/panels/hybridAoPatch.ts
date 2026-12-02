import type { HybridAoSceneSettings, RenderLightingPatch } from '../types';

// Never re-send the displayed full block: another Studio window or an
// authoring tool may have updated a different field since our read.
export function hybridAoEdit(patch: Partial<HybridAoSceneSettings> | null): RenderLightingPatch {
  return { hybridAo: patch === null ? null : { ...patch } };
}
