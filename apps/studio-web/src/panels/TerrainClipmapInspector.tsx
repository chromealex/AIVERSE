import { useState } from 'react';
import { invoke } from '../bridge';

export interface TerrainClipmapState {
  map: string;
  asyncWorld: boolean;
  authored: boolean;
  mode: string;
  quarterCells: number;
  levels: number;
  baseSpacingCm: number;
}

export default function TerrainClipmapInspector({ value, onChanged }: {
  value: TerrainClipmapState; onChanged: () => void;
}) {
  const [busy, setBusy] = useState(false);
  const [error, setError] = useState('');
  async function edit(patch: Record<string, unknown>) {
    setBusy(true);
    setError('');
    try {
      const { result } = await invoke('studio.op', { op: 'terraweave_clipmap_set', params: { expectedMap: value.map, ...patch } });
      if (result && typeof result === 'object' && 'error' in result) throw new Error(String(result.error));
      onChanged();
    } catch (e) { setError(e instanceof Error ? e.message : String(e)); }
    finally { setBusy(false); }
  }
  return <details className="water-shores__operations" open><summary>Terrain clipmap</summary>
    <fieldset disabled={busy || !value.map}>
      <label className="tool__field">Routing<select value={value.mode} onChange={e => void edit({ mode: e.target.value })}>
        <option value="disabled">Disabled</option><option value="auto">Automatic</option><option value="preferClipmap">Prefer clipmap</option>
      </select></label>
      <label className="tool__field">Quarter-grid cells<select value={value.quarterCells} onChange={e => void edit({ quarterCells: Number(e.target.value) })}>
        {[4,8,16,32,64].map(n => <option key={n}>{n}</option>)}
      </select></label>
      {([['levels','Levels',16],['baseSpacingCm','Base spacing (cm)',1000000]] as const).map(([field,label,max]) =>
        <label key={field} className="tool__field">{label}<input type="number" key={value[field]} defaultValue={value[field]} min={1} max={max} step={1}
          onBlur={e => { if (e.currentTarget.validity.valid && Number.isInteger(e.currentTarget.valueAsNumber) && e.currentTarget.valueAsNumber !== value[field]) void edit({ [field]: e.currentTarget.valueAsNumber }); }}/></label>)}
      {value.authored && <button className="au-button au-button--sm" onClick={() => void edit({ clear: true })}>Clear map override</button>}
    </fieldset>
    {!value.asyncWorld && <p>This map has streaming disabled. Its clipmap settings take effect when the streamed world is active.</p>}
    {error && <p role="alert">{error}</p>}
  </details>;
}
