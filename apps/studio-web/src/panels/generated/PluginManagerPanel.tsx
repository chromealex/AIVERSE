import { useEffect, useState } from 'react';
import { Activity, Download, RefreshCw, Trash2 } from 'lucide-react';
import { invoke, nativeConnected } from '../../bridge';
import type { StudioParams, StudioResult } from '../../types';
import { StudioPanel, StudioSection, StudioBadge, StudioAlert, StudioButton } from '../../ui';
import {discover,StudioExtension} from '../../StudioExtension';
import './PluginManagerPanel.css';

type Action = StudioParams['studio.pluginManager']['action'];
type Status = StudioResult['studio.pluginManager'];
const progress: Partial<Record<Action,string>> = {
  status:'Reading plugins…', refresh:'Checking releases…', download:'Downloading and verifying…',
  install:'Installing…', update:'Updating…', remove:'Removing…', removeDependent:'Removing dependent package…'
};

export default function PluginManagerPanel({projectPath=''}:{projectPath?:string}={}) {
  const [panel,setPanel]=useState<Status["panel"]>();
  const [plugin,setPlugin]=useState<Awaited<ReturnType<typeof discover>>>();
  const [state,setState] = useState<Status>();
  const [busy,setBusy] = useState<Action>();
  const [error,setError] = useState('');
  const [message,setMessage] = useState('');
  const [confirm,setConfirm] = useState(false);
  const mac = !!window.webkit?.messageHandlers?.aiverse && !window.__aiverseLinux;
  async function run(action: Action) {
    setBusy(action);
    setConfirm(false);
    setError('');
    setMessage('');
    try {
      const next = await invoke('studio.pluginManager',{action});
      setState(next);
      setPanel(next.panel);
      if (action === 'refresh' && !next.update && next.latest) setMessage('No newer release found.');
      if (action === 'removeDependent') setMessage('Hospital SDK removed. Restart Studio and MCP. Projects and Medical SDK are unchanged.');
      if (action === 'remove') setMessage('Medical SDK removed. Project files are unchanged.');
    } catch (e) {
      setError(e instanceof Error ? e.message : String(e));
    } finally { setBusy(undefined); }
  }
  useEffect(() => { if (nativeConnected()) void run('status'); },[]);
  const s = state;
  const restart = s && s.installed !== (s.active || '');
  const item=s?.dependent;
  if(panel) return <div className="offline-panel" style={{height:'100%',display:'grid',gridTemplateRows:'auto minmax(0,1fr)'}}>
    <div><StudioButton size="sm" onClick={()=>{setPanel(undefined);void run('status')}}>‹ Plugin Manager</StudioButton> {panel.title}</div>
    <iframe title={panel.title} style={{width:'100%',height:'100%',border:0}} sandbox="allow-scripts allow-downloads"
      referrerPolicy="no-referrer" srcDoc={panel.html}/>
  </div>;
  if(plugin) return <div style={{height:'100%',display:'grid',gridTemplateRows:'auto minmax(0,1fr)'}}>
    <StudioButton size="sm" onClick={()=>setPlugin(undefined)}>‹ Plugin Manager</StudioButton>
    <StudioExtension plugin={plugin} slot="package" projectPath={projectPath}/>
  </div>;
  return <StudioPanel title="Plugin Manager" className="plugin-manager" data-mac-window={mac || undefined}
    eyebrow="STUDIO" subtitle="Installed for this user across all projects">
    <div className="pm-stack">
      {!nativeConnected() ? <StudioAlert title="Desktop Studio required">Open this panel in the desktop app to manage native plugins.</StudioAlert> :
        <div className="pm-row">
          <StudioButton disabled={!!busy} onClick={()=>run(s?'refresh':'status')}><RefreshCw size={14}/>{s?'Check for updates':'Reload'}</StudioButton>
          {s && <StudioButton disabled={!!busy} onClick={()=>run('status')}>Reload installed</StudioButton>}
          <span role="status">{busy ? (progress[busy] ?? "Opening panel…") : message}</span>
        </div>}
      {error && <StudioAlert tone="danger" title="Plugin operation failed">{error}</StudioAlert>}
      {s?.panels?.map(p=><StudioSection key={p.id} title={p.title}>
        <div className="pm-stack"><StudioBadge>{p.version}</StudioBadge><p>{p.description}</p>
          <StudioButton disabled={!!busy} onClick={()=>run(`openPanel:${p.id}`)}>Open {p.title}</StudioButton>
        </div>
      </StudioSection>)}
      {item && <StudioSection title={item.name}>
        <div className="pm-stack"><span>{item.active} · Requires {item.requires}</span>
          {item.active ? <StudioButton variant="primary" disabled={!projectPath}
            onClick={()=>discover('modeling',item.id,projectPath).then(setPlugin).catch(e=>setError(String(e)))}>
            {projectPath?'Open '+item.name:'Open a project first'}</StudioButton> : <StudioAlert>{item.reason}</StudioAlert>}
          <StudioButton disabled={!!busy} onClick={()=>{if(window.confirm('Remove '+item.name+'? Project files will be kept.')) void run('removeDependent')}}>Remove {item.name}</StudioButton>
        </div>
      </StudioSection>}
      {s && <StudioSection title="Medical SDK">
        <div className="pm-stack" aria-busy={!!busy}>
          <div className="pm-row"><Activity size={20} className="pm-icon"/>
            <StudioBadge tone={s.update?'accent':s.installed?'success':'neutral'}>
              {s.update?'Update available':s.installed?'Installed':s.cached?'Downloaded':'Not installed'}
            </StudioBadge>
            <span>{s.target}</span>
          </div>
          <p>Explore the Anatomy Atlas, inspect medical volumes and review simulation timelines.</p>
          <dl>
            <dt>Installed</dt><dd>{s.installed || '—'}</dd>
            <dt>Running</dt><dd>{s.active || '—'}</dd>
            <dt>Available</dt><dd>{s.latest || '—'} {s.size>0 && ' · '+(s.size/1048576).toFixed(1)+' MB'}</dd>
            {s.source && <><dt>Source</dt><dd>{s.source}</dd></>}
          </dl>
          {s.warning && <StudioAlert tone="warning" title="Check installation">{s.warning}</StudioAlert>}
          {!s.latest && !s.warning && <StudioAlert>No compatible release for this platform.</StudioAlert>}
          {restart && <StudioAlert tone="warning" title="Restart required">Restart Studio and any running MCP servers to apply the change.</StudioAlert>}
          {confirm ? <StudioAlert tone="warning" title="Remove Medical SDK?">
            All projects will lose access after restart. Project files and downloaded archives will be kept.
            <div className="pm-row pm-confirm">
              <StudioButton onClick={()=>setConfirm(false)}>Cancel</StudioButton>
              <StudioButton variant="danger" onClick={()=>run('remove')}>Confirm removal</StudioButton>
            </div>
          </StudioAlert> : <div className="pm-row">
            {s.latest && (!s.installed || s.update) && <>
              <StudioButton disabled={!!busy} variant="primary" onClick={()=>run(s.update?'update':'install')}>
                {s.update?'Update to '+s.latest:s.cached?'Install':'Download and install'}
              </StudioButton>
              {!s.cached && <StudioButton disabled={!!busy} onClick={()=>run('download')}><Download size={14}/>Download</StudioButton>}
            </>}
            {s.installed && <StudioButton disabled={!!busy} onClick={()=>setConfirm(true)}><Trash2 size={14}/>Remove</StudioButton>}
          </div>}
          <small>Educational use only. This plugin runs native code.</small>
        </div>
      </StudioSection>}
    </div>
  </StudioPanel>;
}
