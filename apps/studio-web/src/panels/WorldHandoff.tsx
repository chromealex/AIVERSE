import {useState} from 'react';
import {StudioField, StudioInput} from '../ui';
import type {StudioWorldStatus} from '../types';

export function WorldHandoff({handoff}:{handoff:NonNullable<StudioWorldStatus['handoff']>}) {
  const {worldId,seed,minimumTick}=handoff;
  const [cut,setCut]=useState(String(minimumTick+600));
  const [seconds,setSeconds]=useState('120');
  const validTick=/^[0-9]+$/.test(cut)&&Number(cut)>minimumTick&&Number(cut)<=4294967295;
  const validWait=/^[0-9]+$/.test(seconds)&&Number(seconds)>0&&Number(seconds)<=86400;
  if(!/^[a-f0-9]{32}$/.test(worldId)||!/^\d{1,20}$/.test(seed)||!Number.isInteger(minimumTick))return null;
  const base='aiverse_actor_server --loopback --project "$PROJECT" --world-dir "$SHARED_WORLD" --world-id '+worldId+' --world-seed '+seed;
  return <div className="au-stack">
    <strong>Authority handoff</strong>
    <small>Use the same project and shared world directory on both hosts. Storage must enforce exclusive locks across hosts.</small>
    <StudioField label="Transfer at tick" htmlFor="wp-cut" error={validTick?undefined:'Choose a future tick after '+minimumTick}>
      <StudioInput id="wp-cut" value={cut} onChange={e=>setCut(e.target.value)}/>
    </StudioField>
    <StudioField label="Standby timeout (seconds)" htmlFor="wp-wait" error={validWait?undefined:'Choose 1 to 86400 seconds'}>
      <StudioInput id="wp-wait" value={seconds} onChange={e=>setSeconds(e.target.value)}/>
    </StudioField>
    {validTick&&validWait&&<>
      <small>Start the owner first. Wait for its listener before starting the standby.</small>
      <strong>Owner</strong>
      <code style={{overflowWrap:'anywhere'}}>{base+' --world-min-tick '+minimumTick+' --world-handoff-tick '+cut}</code>
      <strong>Standby</strong>
      <code style={{overflowWrap:'anywhere'}}>{base+' --world-standby-seconds '+seconds+' --world-min-tick '+cut}</code>
      <small>Commands bind locally. Route players to the new host after recovery. No processes are started by Studio.</small>
    </>}
  </div>;
}
