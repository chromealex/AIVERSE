import { useCallback, useEffect, useState, type ReactNode } from 'react';
import { FilePlus2, RefreshCw } from 'lucide-react';
import { invoke } from '../bridge';
import type { StudioExtensionWidget, StudioExtensions, StudioSnapshot } from '../types';
import type { StudioPanel } from '../nestedDock';
import { useLuaMenu } from './useLuaMenu';
import NativePreviewViewport from '../components/NativePreviewViewport';
import './ToolPanel.css';
import './ProjectToolPanels.css';

const message = (e: unknown) => e instanceof Error ? e.message : String(e);

/** Extensions: the project's editor/extensions.lua (declarative widgets, actions, Scene gizmos). */
export default function ExtensionsPanel({ snapshot, commitSnapshot, showPanel }: {
  snapshot: StudioSnapshot | null; commitSnapshot: (s: StudioSnapshot) => void; showPanel: (p: StudioPanel) => void;
}) {
  const path = snapshot?.project.path ?? '';
  const [ext, setExt] = useState<StudioExtensions | null>(null);
  const [values, setValues] = useState<Record<string, string | number | boolean>>({});
  const [status, setStatus] = useState('');
  const [error, setError] = useState('');
  const [packageId,setPackageId]=useState('');
  const [packageMaps,setPackageMaps]=useState('');
  const [packagePicking,setPackagePicking]=useState(false);
  const [packageBusy,setPackageBusy]=useState(false);
  useEffect(()=>{setPackageMaps('');setPackagePicking(false);},[path]);
  const openPackage=async()=>{
    setPackageBusy(true);setError('');setStatus('');
    try{
      const result=await invoke('studio.previewPackage.openInstalled',{
        package:packageId.trim(),expectedProject:path,
        maps:packageMaps.split('\n').map(s=>s.trim()).filter(Boolean),picking:packagePicking});
      setStatus(result.opened?'SDK preview window requested: '+result.package+' '+result.version:'SDK preview cancelled');
    }catch(e){setError(message(e));}finally{setPackageBusy(false);}
  };
  const read = useCallback(() => void invoke('studio.extensions', {}).then(r => { setExt(r); setError(''); }).catch(e => setError(message(e))), []);
  useEffect(() => { if (path) read(); }, [path, snapshot, read]);
  const lua = useLuaMenu(commitSnapshot, showPanel, setStatus, setError, read);
  const run = async (id: string, value?: string | number | boolean) => {
    try {
      const { command } = await invoke('studio.extensionAction', value === undefined ? { id } : { id, value });
      await lua.dispatch(command);
      read();
    } catch (e) { setError(message(e)); }
  };
  const change = (id: string, value: string | number | boolean) => {
    setValues(previous => ({ ...previous, [id]: value }));
    void run(id, value);
  };
  const create = async () => { try { setExt(await invoke('studio.extensionCreate', {})); } catch (e) { setError(message(e)); } };
  if (!path) return <div className="tool__empty">Open a project to use its editor extensions.</div>;
  const widget = (w: StudioExtensionWidget, key: string, index: number): ReactNode => {
    const id = w.id ?? `item${index + 1}`, label = w.label ?? id;
    switch (w.kind) {
      case 'preview3d': return <NativePreviewViewport key={key} project={path} map={typeof w.map==='string'?w.map:''}
        title={label} initialCamera={w.camera} cameraRevision={w.cameraRevision} extensionWidget={id}/>;
      case 'label': return <p key={key} data-lua-widget={id} className="ext__label">{label}</p>;
      case 'help': return <p key={key} data-lua-widget={id} className="ptp__hint">{label}</p>;
      case 'separator': return <h4 key={key} data-lua-widget={id}>{label}</h4>;
      case 'button': return <button key={key} data-lua-widget={id} type="button" className="au-button au-button--sm" onClick={() => void run(id)}>{label}</button>;
      case 'checkbox': {
        const v = (values[id] ?? !!w.value) as boolean;
        return <label key={key} data-lua-widget={id} className="ptp__check"><input type="checkbox" checked={v} onChange={e => change(id, e.currentTarget.checked)}/>{label}</label>;
      }
      case 'slider': case 'number': {
        const v = Number(values[id] ?? w.value ?? 0);
        return <label key={key} data-lua-widget={id} className="ptp__row"><span>{label}</span>
          <input type={w.kind === 'slider' ? 'range' : 'number'} min={w.min ?? (w.kind === 'slider' ? 0 : undefined)} max={w.max ?? (w.kind === 'slider' ? 1 : undefined)} step={w.step ?? (w.kind === 'slider' ? ((w.max ?? 1) - (w.min ?? 0)) / 100 : 0.1)}
            value={v} onChange={e => {
              const value = e.currentTarget.valueAsNumber;
              if (!Number.isFinite(value)) return;
              change(id, value);
            }}/>
          <output>{Math.round(v * 100) / 100}</output></label>;
      }
      case 'text': {
        const v = String(values[id] ?? w.value ?? '');
        return <label key={key} data-lua-widget={id} className="ptp__row"><span>{label}</span>
          <input className="au-input" value={v} onChange={e => change(id, e.currentTarget.value)}/></label>;
      }
      case 'group': case 'foldout': return <details key={key} data-lua-widget={id} open className="ext__group"><summary>{label}</summary>
        {(w.children ?? []).map((c, i) => widget(c, key + '.' + i, i))}</details>;
      case 'row': return <div key={key} data-lua-widget={id} className="ext__row">{(w.children ?? []).map((c, i) => widget(c, key + '.' + i, i))}</div>;
      default: return null;
    }
  };
  return <div className="ptp">
    <div className="ptp__edhead">
      <b>{ext?.path ?? 'editor/extensions.lua'}</b>
      {!ext?.exists && <button type="button" className="au-button au-button--sm" onClick={() => void create()}><FilePlus2 size={13}/>Create example</button>}
      <button type="button" className="au-button au-button--icon au-button--ghost au-button--sm" title="Reload" onClick={read}><RefreshCw size={13}/></button>
    </div>
    {(error || ext?.error) && <div className="tool__error" role="alert">{error || ext?.error}</div>}
    {status && <div className="ptp__status is-ok" role="status">{status}</div>}
    {lua.popup}
    <div className="ptp__scroll" onContextMenu={event => {
      const element = (event.target as Element).closest<HTMLElement>('[data-lua-widget]')?.dataset.luaWidget;
      if (element) void lua.open(event, 'lua.widget', element);
    }}>
      <details className="ext__group">
        <summary>Installed SDK preview</summary>
        <p className="ptp__hint">Open a compatible installed package in a separate window. Approve only the saved maps it should see.</p>
        <label className="ptp__row"><span>Package ID</span><input className="au-input" value={packageId} placeholder="installed-package-id" onChange={e=>setPackageId(e.currentTarget.value)}/></label>
        <label className="ptp__row"><span>Saved maps</span><textarea className="au-input" value={packageMaps} placeholder="maps/scene.json" rows={3} onChange={e=>setPackageMaps(e.currentTarget.value)}/></label>
        <label className="ptp__check"><input type="checkbox" checked={packagePicking} onChange={e=>setPackagePicking(e.currentTarget.checked)}/>Allow picking and read-only Inspector</label>
        <button type="button" className="au-button au-button--sm" disabled={packageBusy||!packageId.trim()||!packageMaps.trim()} onClick={()=>void openPackage()}>Review and open SDK preview</button>
      </details>
      {!ext?.exists && <p className="ptp__hint">A project can add its own editor panel: editor/extensions.lua defines window(ctx) (widgets), on_action / on_change (commands) and scene_gizmos(ctx) (Scene shapes). Lua runs sandboxed and edits the editor only through commands.</p>}
      {(ext?.widgets ?? []).map((w, i) => widget(w, String(i), i))}
      {!!ext?.gizmos?.length && <p className="ptp__hint">{ext.gizmos.length} Scene gizmo{ext.gizmos.length > 1 ? 's' : ''} drawn</p>}
    </div>
  </div>;
}
