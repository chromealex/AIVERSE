import { useEffect, useRef, useState } from 'react';
import { invoke } from '../bridge';
import { networkSummary, reconcileSimulation, simulationCommand, simulationProfiles, simulationSummary, type SimulationRequest } from './replicaFields';
import type { StudioParams, StudioResult } from '../types';
import { StudioBadge, StudioButton, StudioSelect } from '../ui';

// Semantic Studio widget actions only. No raw device bindings in the toolbar.
export function PlaceGroup({disabled,project}:{disabled:boolean;project:string}) {
  const [selection,select]=useState<{name:string;lifetime:string}>();
  const [group,setGroup]=useState<StudioResult['studio.placeGroup']>();
  const [error,setError]=useState('');
  const [statusUnavailable,setStatusUnavailable]=useState(false);
  const [busy,setBusy]=useState(false);
  const [expanded,setExpanded]=useState<string>();
  const [pending,setPending]=useState<SimulationRequest>();
  const sequence=useRef(0);
  const sending=useRef(false);
  useEffect(()=>{
    let timer:number;
    let live=true;
    async function refresh() {
      const current=sequence.current;
      try {
        if(sending.current)return;
        const status=await invoke('studio.placeGroup',{action:'status',project});
        if(live&&current===sequence.current){
          setGroup(status);
          setStatusUnavailable(false);
          setPending(request=>reconcileSimulation(request,status));
        }
      } catch {
        if(live&&current===sequence.current)setStatusUnavailable(true);
      } finally {
        if(live)timer=window.setTimeout(refresh,1000);
      }
    }
    void refresh();
    return ()=>{live=false;window.clearTimeout(timer);};
  },[project]);
  const scene=selection?.name??'';
  const unavailable=!!scene && (selection?.lifetime!==group?.lifetime||!group?.scenes.includes(scene));
  const active=group?.state==='starting'||group?.state==='reconnecting'||group?.state==='ready'||group?.state==='stopping';
  const network=active&&!statusUnavailable&&group.network?networkSummary(group.network):undefined;
  const simulation=simulationSummary(group?.network?.simulation);
  const waiting=pending&&pending.pollsLeft>0;
  async function send(command:StudioParams['studio.placeGroup']) {
    if(sending.current)return;
    sending.current=true;
    ++sequence.current;
    setBusy(true);
    setError('');
    try {
      const result=await invoke('studio.placeGroup',command);
      if(command.action==='simulate'){
        if(result.error)throw Error(result.error);
        setPending({generation:command.generation,profile:command.profile,pollsLeft:10});
      }else{
        setGroup(result);
        if(command.action!=='reconnect')setPending(undefined);
      }
    } catch(e) {setError(e instanceof Error?e.message:'Could not control the Place session.');}
    finally {++sequence.current;sending.current=false;setBusy(false);}
  }
  function change(reconnect=false){
    if(!group||busy)return;
    void send(active?{action:reconnect?'reconnect':'stop',generation:group.generation}:
      scene?{action:'start',scene,project,lifetime:group.lifetime}:{action:'start'});
  }
  return <>
    {!active&&group&&<StudioSelect aria-label="Place scene" value={scene} disabled={busy||disabled}
      title="Project scenes are JSON files in the place folder. Use the Place scene format."
      onChange={event=>select({name:event.target.value,lifetime:group.lifetime})}>
      <option value="">Place · Bundled sample</option>
      {unavailable&&<option value={scene} disabled>Choose scene again</option>}
      {group.scenes.filter(name=>!unavailable||name!==scene).map(name=><option key={name} value={name}>place/{name}</option>)}
    </StudioSelect>}
    <StudioButton disabled={busy||!group||group.state==='stopping'||(!active&&(disabled||unavailable))}
      title={active?'Stop only this Place server and its two clients':'Launch the selected Place scene with a dedicated server and two client windows'}
      onClick={()=>change()}>{active?'Stop all · Place':'Place · Dedicated + 2 clients'}</StudioButton>
    {group?.state==='ready'&&<StudioButton disabled={busy||disabled} onClick={()=>change(true)}>Reconnect client 2</StudioButton>}
    {active&&group.scene&&<StudioBadge>{group.previousProject?'Previous project · ':''}{group.scene}</StudioBadge>}
    {active&&<StudioBadge role="status">{group?.state==='ready'?`2 clients joined · UDP ${group.port}`:
      group?.state==='reconnecting'?'Reconnecting client 2…':group?.state==='starting'?'Waiting for both clients…':'Stopping Place…'}</StudioBadge>}
    {network&&group&&<details className="au-scroll" open={expanded===group.generation}
      onToggle={e=>setExpanded(e.currentTarget.open?group.generation:undefined)}>
      <summary><StudioBadge tone="accent">Network · {network.timing}</StudioBadge></summary>
      <div className="au-stack au-stack--tight au-scroll" style={{maxHeight:'35vh',maxWidth:'28rem'}}>
        {simulation&&<>
          <label>Simulate both directions · both clients
            <StudioSelect value={simulation.preset.id} disabled={disabled||busy||waiting||group.state!=='ready'}
              onChange={event=>{
                const command=simulationCommand(group,event.target.value);
                if(command&&!waiting&&!disabled&&!busy)void send(command);
              }}>
              {simulationProfiles.map(p=><option key={p.id} value={p.id} title={p.hint}>{p.label}</option>)}
            </StudioSelect>
          </label>
          {pending&&<small role="status">{waiting?'Waiting for server confirmation':'No confirmation yet'} · {pending.profile}</small>}
          <small>{simulation.preset.hint}</small>
          <small>Group packets · {simulation.counts}</small>
        </>}
        <small>{network.server}</small>
        {network.peers.map(peer=><div key={peer.slot}>
          <div className="au-row"><StudioBadge>Slot {peer.slot}</StudioBadge><small>{peer.current}</small></div>
          <small>Session · {peer.totals}</small>
        </div>)}
      </div>
    </details>}
    {statusUnavailable&&<StudioBadge role="alert">Could not read Place status.</StudioBadge>}
    {(error||group?.error)&&<StudioBadge role="alert">{error||group?.error}</StudioBadge>}
  </>;
}
