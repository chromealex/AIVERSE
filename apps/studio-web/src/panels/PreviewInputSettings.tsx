import { useState } from 'react';
import { invoke, nativeConnected } from '../bridge';
import type { StudioPreviewInputSettings, StudioNavigationDevices, StudioSceneCaptureDiagnostics } from '../types';

const letters=Array.from('ABCDEFGHIJKLMNOPQRSTUVWXYZ');
const defaults=['W','S','A','D','E','Q','F'];
const defaultDevices=():StudioNavigationDevices=>({swapMouse:false,swapSticks:false,swapTriggers:false,padButtons:[5,4,3]});
const padLabels=['A / Cross','B / Circle','X / Square','Y / Triangle','LB / L1','RB / R1','Back / Share','Start / Options','L3','R3','D-pad up','D-pad down','D-pad left','D-pad right','Guide'];
export default function PreviewInputSettings(){
  const [info,setInfo]=useState<StudioPreviewInputSettings|null>(null);
  const [keys,setKeys]=useState<string[]>([]);
  const [devices,setDevices]=useState<StudioNavigationDevices>(defaultDevices);
  const [busy,setBusy]=useState(false);
  const [status,setStatus]=useState('');
  const [diagnostics,setDiagnostics]=useState<StudioSceneCaptureDiagnostics|null>(null);
  const [diagnosticStatus,setDiagnosticStatus]=useState('');
  const refreshDiagnostics=async()=>{
    setDiagnosticStatus('');
    try{
      const data=await invoke('studio.sceneInput.get',{});
      setDiagnostics(data.captureDiagnostics??null);
      if(!data.captureDiagnostics)setDiagnosticStatus('Capture diagnostics unavailable in this host.');
    }catch(e){setDiagnosticStatus(e instanceof Error?e.message:String(e));}
  };
  const load=async()=>{
    setBusy(true);setStatus('');
    try{
      const data=await invoke('studio.previewInput.get',{});
      setInfo(data);setKeys(data.bindings.map(b=>b.key));setDevices(data.devices??defaultDevices());
      if(data.invalidProfile)setStatus('Invalid saved profile; defaults shown. Save to repair it.');
    }catch(e){setStatus(e instanceof Error?e.message:String(e));}
    finally{setBusy(false);}
  };
  const save=async()=>{
    setBusy(true);setStatus('');
    try{
      const data=await invoke('studio.previewInput.set',{keys,devices});
      setInfo(data);setKeys(data.bindings.map(b=>b.key));setDevices(data.devices??defaultDevices());
      setStatus('Saved. Restart Studio and reopen preview windows to apply.');
    }catch(e){setStatus(e instanceof Error?e.message:String(e));}
    finally{setBusy(false);}
  };
  const duplicate=new Set(keys).size!==keys.length;
  const duplicatePad=new Set(devices.padButtons).size!==devices.padButtons.length;
  return <details className="ptp__ctx" onToggle={e=>{if(e.currentTarget.open&&!info&&!busy&&nativeConnected())void load();}}>
    <summary>Studio camera navigation · local user profile</summary>
    <p className="ptp__hint">Shared by Scene and native SDK/Studio previews, separate from gameplay. Scene uses the profile at Studio startup; previews use it on open. Focus overrides an overlapping Scene tool shortcut. Primary mouse selection and Shift+right-click context menu stay fixed. Gamepad bindings apply to Scene and previews when the input device is available.</p>
    {!nativeConnected()?<p>Native Studio required.</p>:<>
      {info?.bindings.map((b,i)=><label className="ptp__row" key={b.id}><span>{b.label}</span>
        <select className="au-input" disabled={busy} value={keys[i]} onChange={e=>setKeys(old=>old.map((k,n)=>n===i?e.target.value:k))}>
          {letters.map(k=><option key={k}>{k}</option>)}
        </select></label>)}
      {duplicate&&<p role="alert">Use a different key for every action.</p>}
      {info&&<>
        <h4>Mouse</h4>
        <label className="ptp__row"><span>Look / Fly, Pan</span>
          <select className="au-input" disabled={busy} value={devices.swapMouse?'swap':'default'} onChange={e=>setDevices(old=>({...old,swapMouse:e.target.value==='swap'}))}>
            <option value="default">Right / Middle</option><option value="swap">Middle / Right</option>
          </select></label>
        <h4>Gamepad</h4>
        <label className="ptp__row"><span>Move / Look</span>
          <select className="au-input" disabled={busy} value={devices.swapSticks?'swap':'default'} onChange={e=>setDevices(old=>({...old,swapSticks:e.target.value==='swap'}))}>
            <option value="default">Left stick / Right stick</option><option value="swap">Right stick / Left stick</option>
          </select></label>
        <label className="ptp__row"><span>Zoom out / in</span>
          <select className="au-input" disabled={busy} value={devices.swapTriggers?'swap':'default'} onChange={e=>setDevices(old=>({...old,swapTriggers:e.target.value==='swap'}))}>
            <option value="default">LT / RT</option><option value="swap">RT / LT</option>
          </select></label>
        {['Up','Down','Focus'].map((label,i)=><label className="ptp__row" key={label}><span>{label}</span>
          <select className="au-input" disabled={busy} value={devices.padButtons[i]} onChange={e=>setDevices(old=>({...old,padButtons:old.padButtons.map((b,n)=>n===i?Number(e.target.value):b)}))}>
            {padLabels.map((name,n)=><option value={n} key={n}>{name}</option>)}
          </select></label>)}
        {duplicatePad&&<p role="alert">Use a different gamepad button for every action.</p>}
      </>}
      <button type="button" className="au-button au-button--sm" disabled={busy} onClick={()=>void load()}>Reload</button>
      <button type="button" className="au-button au-button--sm" disabled={busy||!info} onClick={()=>{setKeys([...defaults]);setDevices(defaultDevices());}}>Restore defaults</button>
      <button type="button" className="au-button au-button--sm au-button--primary" disabled={busy||!info||duplicate||duplicatePad} onClick={()=>void save()}>Save camera profile</button>
      {status&&<p role="status">{status}</p>}
      <details className="ptp__ctx" onToggle={e=>{if(e.currentTarget.open)void refreshDiagnostics();}}>
        <summary>Scene InputFlow diagnostics</summary>
        <p className="ptp__hint">Native process lifetime admission counters. Accepted means generation/sequence validated, not necessarily an applied action. Rejected samples are never replayed. Overflow counts include only generation-validated notifications.</p>
        {diagnostics&&<>
          <p>Capture: {diagnostics.active?'Active':'Idle'}</p>
          {([['Accepted','accepted'],['Rejected','rejected'],['Owner conflicts','ownerConflicts'],
             ['Stale generation','stale'],['Reordered / replayed','reordered'],['Unavailable','unavailable'],
             ['Malformed','malformed'],['Queue overflows','overflows'],['Acquisitions','acquired'],
             ['Retirements','retired'],['Recoveries','recovered'],['Heartbeats','heartbeats'],['Watchdog expirations','watchdogExpirations']] as const).map(([label,key])=>
            <div className="ptp__row" key={key}><span>{label}</span><span>{diagnostics[key]??'—'}</span></div>)}
        </>}
        <button type="button" className="au-button au-button--sm" onClick={()=>void refreshDiagnostics()}>Refresh diagnostics</button>
        {diagnosticStatus&&<p role="status">{diagnosticStatus}</p>}
      </details>
    </>}
  </details>;
}
