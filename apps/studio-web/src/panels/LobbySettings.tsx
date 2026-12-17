import {useEffect,useId,useRef,useState} from 'react';
import {invoke} from '../bridge';
import {StudioAlert,StudioBadge,StudioButton,StudioField,StudioInput,StudioSection,StudioSelect} from '../ui';
import {hostingWrite,lobbyWrite,queueCapacity,readLobby,roomSizeValid,type LobbyPolicy} from './lobbyPolicy';

export function LobbySettings({project,onChanged}:{project:string;onChanged?:()=>void}){
  const id=useId();
  const request=useRef(0);
  const [policy,setPolicy]=useState<LobbyPolicy>();
  const [size,setSize]=useState(4);
  const [open,setOpen]=useState(false);
  const [busy,setBusy]=useState(false);
  const [error,setError]=useState('');
  const [saved,setSaved]=useState(false);
  async function run(write?:LobbyPolicy,queueId?:string){
    const sequence=++request.current;
    setBusy(true);setError('');setSaved(false);
    try{
      const {result}=await invoke('studio.op',{expectedProject:project,
        op:write?'online_rooms_set':'online_rooms_get',params:write?(queueId?hostingWrite(write,queueId):lobbyWrite(write,size,open)):{}});
      if(sequence!==request.current)return;
      const next=readLobby(result);
      setPolicy(next);setSize(next.maxSize||4);setOpen(next.publicRooms);
      if(write){setSaved(true);onChanged?.();}
    }catch(e){
      if(sequence===request.current)setError(e instanceof Error?e.message:String(e));
    }finally{
      if(sequence===request.current)setBusy(false);
    }
  }
  useEffect(()=>{
    setPolicy(undefined);
    void run();
    return ()=>{++request.current;};
  },[project]);
  const edited=policy&&(size!==(policy.maxSize||4)||open!==policy.publicRooms);
  const dirty=policy&&(size!==policy.maxSize||open!==policy.publicRooms);
  return <StudioSection title="Lobby settings" actions={
    <StudioButton size="sm" disabled={busy} onClick={()=>void run()}>Reload</StudioButton>}>
    <div className="au-stack">
      {error&&<StudioAlert tone="danger">{error}</StudioAlert>}
      {!policy&&busy&&<StudioBadge>Loading rooms…</StudioBadge>}
      {policy&&<>
        {!policy.maxSize&&<StudioAlert>Saving enables parties for this project.</StudioAlert>}
        <StudioField label="Room size" htmlFor={id+'-size'} error={roomSizeValid(size)?undefined:'Choose a whole number from 2 to 64.'}>
          <StudioInput id={id+'-size'} type="number" step={1} min={2} max={64} disabled={busy}
            value={Number.isNaN(size)?'':size} onChange={e=>{setSize(e.target.valueAsNumber);setSaved(false);}}/>
        </StudioField>
        <StudioField label="Room discovery" htmlFor={id+'-discovery'} hint={open?
          'Leaders can list rooms for compatible players in a queue. Private rooms still use invite codes.':
          'Players need an invite code to join a room.'}>
          <StudioSelect id={id+'-discovery'} disabled={busy} value={open?'public':'private'}
            onChange={e=>{setOpen(e.target.value==='public');setSaved(false);}}>
            <option value="private">Invite only</option>
            <option value="public">Allow public listings</option>
          </StudioSelect>
        </StudioField>
        {policy.queues.length===0?<StudioAlert>Add a queue in server configuration to match players.</StudioAlert>:
          <div className="au-stack au-stack--tight">
            <strong>Queue capacity</strong>
            <small>A party must fit on one team.</small>
            {policy.queues.map(q=>{
              const cap=queueCapacity(size,q.teamSize);
              return <div key={q.id} className="au-row">
                <span style={{overflowWrap:'anywhere'}}>{q.id}</span>
                <small>{q.teams} × {q.teamSize}</small>
                <StudioBadge tone={cap===1?'warning':'neutral'}>{!cap?'—':cap===1?'Solo only':cap+' per room'}</StudioBadge>
              </div>;
            })}
          </div>}
        <StudioButton variant="primary" disabled={busy||!dirty||!roomSizeValid(size)} onClick={()=>void run(policy)}>Save lobby settings</StudioButton>
        {policy.queues.length>0&&<div className="au-stack au-stack--tight">
          <strong>Dedicated servers</strong>
          <small>Managed queues start local workers on demand. Configure --worker-binary on the online server.</small>
          {policy.queues.map(q=><div key={q.id} className="au-row">
            <span style={{overflowWrap:'anywhere'}}>{q.id}</span>
            {q.managed&&<StudioBadge>{q.mode==='lockstep'?'Checkpoint recovery':'New match on loss'}</StudioBadge>}
            <StudioBadge>{q.external?'External':q.managed?'Managed':'Game hosted'}</StudioBadge>
            {!q.external&&<StudioButton size="sm" disabled={busy||edited} onClick={()=>void run(policy,q.id)}>
              {q.managed?'Use game host':'Enable pool'}
            </StudioButton>}
          </div>)}
          {policy.queues.some(q=>q.managed&&q.mode==='lockstep')&&
            <small>Players resume from a recent agreed tick. Without a usable checkpoint they requeue.</small>}
          {edited&&<small>Save lobby edits or reload before changing hosting.</small>}
        </div>}
        {saved&&<StudioAlert tone="success">Saved. Restart the online server to apply.</StudioAlert>}
      </>}
    </div>
  </StudioSection>;
}
