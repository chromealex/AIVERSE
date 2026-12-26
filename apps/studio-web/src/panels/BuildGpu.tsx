import { useState } from 'react';
import { Cpu } from 'lucide-react';
import { invoke } from '../bridge';
import type { StudioBuildInfo, StudioSnapshot } from '../types';
import { StudioBadge, StudioField, StudioSelect } from '../ui';
import { GPU_INFO, GPU_LABELS, GPU_MODES, gpuMode, gpuPlatform, type GpuMode } from './buildGpuLogic';

type Props = {
  info: StudioBuildInfo; project: string; target: string; disabled: boolean;
  saved: (snapshot: StudioSnapshot) => Promise<void>; failed: (message: string) => void;
};

/** Which graphics card the game asks for on the selected platform: game.json gpu (docs/gpu-choice.md). */
export default function BuildGpu({info, project, target, disabled, saved, failed}: Props) {
  const [working, setWorking] = useState(false);
  const platform = gpuPlatform(target);
  if (!platform) return null;
  const current = gpuMode(info.gpu, platform);
  const locked = disabled || working || info.gpuRevision === undefined;
  const choose = async (mode: GpuMode) => {
    if (locked || mode === current) return;
    setWorking(true);
    try { await saved(await invoke('studio.buildGpu', {project, revision: info.gpuRevision!, platform, mode})); }
    catch (e) { failed(e instanceof Error ? e.message : String(e)); }
    finally { setWorking(false); }
  };
  return <details className="build__card build__protection build__gpu-card">
    <summary><Cpu size={13}/> Graphics card <StudioBadge tone="neutral">{GPU_LABELS[current]}</StudioBadge></summary>
    <fieldset className="build__protection-form" disabled={locked}>
      <StudioField label="On computers with two cards" htmlFor="build-gpu">
        <StudioSelect id="build-gpu" value={current} onChange={e => void choose(e.currentTarget.value as GpuMode)}>
          {GPU_MODES.map(mode => <option key={mode} value={mode}>{GPU_LABELS[mode]}</option>)}
        </StudioSelect>
      </StudioField>
      <small className="build__note">{GPU_INFO}</small>
    </fieldset>
  </details>;
}
