import { useState } from 'react';
import { invoke, nativeConnected } from '../bridge';
import type { StudioPreviewInputSettings } from '../types';

const letters=Array.from('ABCDEFGHIJKLMNOPQRSTUVWXYZ');
const defaults=['W','S','A','D','E','Q','F'];
export default function PreviewInputSettings(){
  const [info,setInfo]=useState<StudioPreviewInputSettings|null>(null);
  const [keys,setKeys]=useState<string[]>([]);
  const [busy,setBusy]=useState(false);
  const [status,setStatus]=useState('');
  const load=async()=>{
    setBusy(true);setStatus('');
    try{
      const data=await invoke('studio.previewInput.get',{});
      setInfo(data);setKeys(data.bindings.map(b=>b.key));
      if(data.invalidProfile)setStatus('Invalid saved profile; defaults shown. Save to repair it.');
    }catch(e){setStatus(e instanceof Error?e.message:String(e));}
    finally{setBusy(false);}
  };
  const save=async()=>{
    setBusy(true);setStatus('');
    try{
      const data=await invoke('studio.previewInput.set',{keys});
      setInfo(data);setKeys(data.bindings.map(b=>b.key));
      setStatus('Saved. Reopen preview windows to apply.');
    }catch(e){setStatus(e instanceof Error?e.message:String(e));}
    finally{setBusy(false);}
  };
  const duplicate=new Set(keys).size!==keys.length;
  return <details className="ptp__ctx" onToggle={e=>{if(e.currentTarget.open&&!info&&!busy&&nativeConnected())void load();}}>
    <summary>Studio preview navigation · local user profile</summary>
    <p className="ptp__hint">Separate from game bindings. Applies to native SDK and Studio previews opened after saving. Mouse bindings remain unchanged.</p>
    {!nativeConnected()?<p>Native Studio required.</p>:<>
      {info?.bindings.map((b,i)=><label className="ptp__row" key={b.id}><span>{b.label}</span>
        <select className="au-input" disabled={busy} value={keys[i]} onChange={e=>setKeys(old=>old.map((k,n)=>n===i?e.target.value:k))}>
          {letters.map(k=><option key={k}>{k}</option>)}
        </select></label>)}
      {duplicate&&<p role="alert">Use a different key for every action.</p>}
      <button type="button" className="au-button au-button--sm" disabled={busy} onClick={()=>void load()}>Reload</button>
      <button type="button" className="au-button au-button--sm" disabled={busy||!info} onClick={()=>setKeys([...defaults])}>Restore defaults</button>
      <button type="button" className="au-button au-button--sm au-button--primary" disabled={busy||!info||duplicate} onClick={()=>void save()}>Save preview keys</button>
      {status&&<p role="status">{status}</p>}
    </>}
  </details>;
}
