import { useEffect, useRef, useState } from 'react';
import { invoke } from '../bridge';
import type { StudioResult } from '../types';
import { StudioBadge, StudioButton } from '../ui';

// Semantic Studio widget actions only. No raw device bindings in the toolbar.
export function PlaceGroup({disabled}:{disabled:boolean}) {
  const [group,setGroup]=useState<StudioResult['studio.placeGroup']>();
  const [error,setError]=useState('');
  const [busy,setBusy]=useState(false);
  const sequence=useRef(0);
  useEffect(()=>{
    let timer:number;
    let live=true;
    async function refresh() {
      const current=sequence.current;
      try {
        const status=await invoke('studio.placeGroup',{action:'status'});
        if(live&&current===sequence.current)setGroup(status);
      } catch {
        if(live&&current===sequence.current)setError('Could not read Place status.');
      } finally {
        if(live)timer=window.setTimeout(refresh,1000);
      }
    }
    void refresh();
    return ()=>{live=false;window.clearTimeout(timer);};
  },[]);
  const active=group?.state==='starting'||group?.state==='reconnecting'||group?.state==='ready'||group?.state==='stopping';
  async function change(reconnect=false) {
    if(!group||busy)return;
    ++sequence.current;
    setBusy(true);
    setError('');
    try {
      setGroup(await invoke('studio.placeGroup',active?{action:reconnect?'reconnect':'stop',generation:group.generation}:{action:'start'}));
    } catch(e) {setError(e instanceof Error?e.message:'Could not control the Place session.');}
    finally {++sequence.current;setBusy(false);}
  }
  return <>
    <StudioButton disabled={busy||!group||group.state==='stopping'||(!active&&disabled)}
      title={active?'Stop only this Place server and its two clients':'Launch the bundled Place sample with a dedicated server and two client windows'}
      onClick={()=>void change()}>{active?'Stop all · Place':'Place · Dedicated + 2 clients'}</StudioButton>
    {group?.state==='ready'&&<StudioButton disabled={busy||disabled} onClick={()=>void change(true)}>Reconnect client 2</StudioButton>}
    {active&&<StudioBadge role="status">{group?.state==='ready'?`2 clients joined · UDP ${group.port}`:
      group?.state==='reconnecting'?'Reconnecting client 2…':group?.state==='starting'?'Waiting for both clients…':'Stopping Place…'}</StudioBadge>}
    {(error||group?.error)&&<StudioBadge role="alert">{error||group?.error}</StudioBadge>}
  </>;
}
