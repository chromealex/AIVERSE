import {useState} from 'react';
import {StudioField, StudioInput, StudioSelect} from '../ui';
import type {StudioWorldStatus} from '../types';

export function WorldHandoff({handoff}:{handoff:NonNullable<StudioWorldStatus['handoff']>}) {
  const {worldId,seed,minimumTick}=handoff;
  const [cut,setCut]=useState(String(minimumTick+600));
  const [seconds,setSeconds]=useState('120');
  const [mode,setMode]=useState('planned');
  const [primary,setPrimary]=useState('27100');
  const [backup,setBackup]=useState('27200');
  const [silence,setSilence]=useState('3000');
  const planned=mode==='planned';
  const port=(s:string)=>/^\d{1,5}$/.test(s)&&Number(s)>0&&Number(s)<65535;
  const validBackup=port(backup)&&Math.abs(Number(primary)-Number(backup))>1;
  const validSilence=/^\d{1,5}$/.test(silence)&&Number(silence)>=500&&Number(silence)<=60000;
  const validTick=/^[0-9]+$/.test(cut)&&Number(cut)>minimumTick&&Number(cut)<=4294967295;
  const validWait=/^[0-9]+$/.test(seconds)&&Number(seconds)>0&&Number(seconds)<=86400;
  if(!/^[a-f0-9]{32}$/.test(worldId)||!/^\d{1,20}$/.test(seed)||!Number.isInteger(minimumTick))return null;
  const base='aiverse_actor_server --loopback --project "$PROJECT" --world-dir "$SHARED_WORLD" --world-id '+worldId+' --world-seed '+seed;
  return <div className="au-stack">
    <strong>Authority handoff</strong>
    <small>Use the same project and shared world directory on both hosts. Storage must enforce exclusive locks across hosts.</small>
    <StudioField label="Standby mode" htmlFor="wp-mode">
      <StudioSelect id="wp-mode" value={mode} onChange={e=>setMode(e.target.value)}>
        <option value="planned">Transfer at tick</option>
        <option value="crash">Recover on owner loss</option>
      </StudioSelect>
    </StudioField>
    {planned&&<StudioField label="Transfer at tick" htmlFor="wp-cut" error={validTick?undefined:'Choose a future tick after '+minimumTick}>
      <StudioInput id="wp-cut" value={cut} onChange={e=>setCut(e.target.value)}/>
    </StudioField>}
    <StudioField label="Owner UDP port" htmlFor="wp-primary" error={port(primary)?undefined:'Choose 1 to 65534'}>
      <StudioInput id="wp-primary" value={primary} onChange={e=>setPrimary(e.target.value)}/>
    </StudioField>
    <StudioField label="Standby UDP port" htmlFor="wp-backup" error={validBackup?undefined:'Use a separate port pair between 1 and 65535'}>
      <StudioInput id="wp-backup" value={backup} onChange={e=>setBackup(e.target.value)}/>
    </StudioField>
    <StudioField label="Snapshot timeout (ms)" htmlFor="wp-silence" error={validSilence?undefined:'Choose 500 to 60000 ms'}>
      <StudioInput id="wp-silence" value={silence} onChange={e=>setSilence(e.target.value)}/>
    </StudioField>
    <StudioField label="Standby timeout (seconds)" htmlFor="wp-wait" error={validWait?undefined:'Choose 1 to 86400 seconds'}>
      <StudioInput id="wp-wait" value={seconds} onChange={e=>setSeconds(e.target.value)}/>
    </StudioField>
    {(!planned||validTick)&&validWait&&validBackup&&port(primary)&&validSilence&&<>
      <small>Start the owner first. Wait for its listener before starting the standby.</small>
      <strong>Owner</strong>
      <code style={{overflowWrap:'anywhere'}}>{base+' --port '+primary+' --world-min-tick '+minimumTick+(planned?' --world-handoff-tick '+cut:' --world-checkpoint-ticks 300')}</code>
      <strong>Standby</strong>
      <code style={{overflowWrap:'anywhere'}}>{base+' --port '+backup+' --world-standby-seconds '+seconds+' --world-min-tick '+(planned?cut:minimumTick)}</code>
      <strong>Game client</strong>
      <code style={{overflowWrap:'anywhere'}}>{'AiverseGame --project "$PROJECT" --connect udp://127.0.0.1:'+primary+
        ' --standby udp://127.0.0.1:'+backup+' --world-id '+worldId+' --failover-ms '+silence}</code>
      <small>Local single-player connection test. Start all three commands manually. The standby exits when its wait expires. Use authenticated seats for multiple players.</small>
    </>}
  </div>;
}
