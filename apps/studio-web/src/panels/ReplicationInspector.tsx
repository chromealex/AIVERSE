import {useState} from 'react';
import {invoke} from '../bridge';
import {StudioButton,StudioInput,StudioSelect} from '../ui';
import {bindings,canShowVisual,changeType,fieldTypes,sceneFields,type FieldType,type ReplicaField} from './replicaFields';

export function ReplicationInspector({project,disabled}:{project:string;disabled:boolean}){
  const [files,setFiles]=useState<string[]>([]);
  const [file,setFile]=useState('');
  const [source,setSource]=useState('');
  const [rows,setRows]=useState<ReplicaField[]>([]);
  const [busy,setBusy]=useState(false);
  const [dirty,setDirty]=useState(false);
  const [message,setMessage]=useState('');
  async function run(task:()=>Promise<void>){
    setBusy(true);setMessage('');
    try{await task();}catch(e){setMessage(e instanceof Error?e.message:'Could not update replication fields.');}
    finally{setBusy(false);}
  }
  async function refresh(){
    const group=await invoke('studio.placeGroup',{action:'status',project});
    setFiles(group.scenes);
    if(!group.scenes.length)setMessage(['idle','failed'].includes(group.state)?
      'Add a Place JSON scene under place/ in this project.':'Stop the Place group before choosing a scene.');
  }
  async function load(name:string){
    setFile(name);setSource('');setRows([]);setDirty(false);
    if(!name)return;
    const {result}=await invoke('studio.op',{expectedProject:project,op:'game_file_read',params:{path:'place/'+name}});
    const text=(result as {text:string}).text;
    setRows(sceneFields(text).rows);setSource(text);
  }
  async function save(){
    const text=sceneFields(source).replace(rows);
    await invoke('studio.op',{expectedProject:project,op:'game_file_write',
      params:{path:'place/'+file,text,expectedText:source}});
    setSource(text);setDirty(false);setMessage('Saved. Start a new group in Game to apply.');
  }
  function change(next:ReplicaField[]){setRows(next);setDirty(true);setMessage('');}
  function patch(index:number,delta:Partial<ReplicaField>){
    const next={...rows[index],...delta};
    if(!canShowVisual(next)) delete next.visual;
    change(rows.map((r,i)=>i===index?next:r));
  }
  return <details className="insp-replica" onToggle={e=>{
    if(e.currentTarget.open&&!file&&!busy)void run(refresh);
  }}>
    <summary>Network · Place replication{dirty?' •':''}</summary>
    <fieldset disabled={disabled||busy}>
      <div className="insp-comp__hint">Leave Entity blank for players. Matching entity names share one object. Owner ID is the authenticated player ID.</div>
      <StudioSelect aria-label="Replication scene" value={file} disabled={dirty}
        onChange={e=>void run(()=>load(e.target.value))}>
        <option value="">Choose project scene</option>
        {files.map(name=><option key={name} value={name}>place/{name}</option>)}
      </StudioSelect>
      {!file&&<StudioButton onClick={()=>void run(refresh)}>Refresh</StudioButton>}
      {rows.map((r,i)=><fieldset key={i}>
        <label>Entity<StudioInput placeholder="Each player" value={r.target??''}
          onChange={e=>{
            const target=e.target.value||undefined;
            const owner=target?rows.find(row=>row.target===target)?.owner:undefined;
            patch(i,{target,owner,binding:target?r.binding:undefined});
          }}/></label>
        {r.target&&<label>Owner ID<StudioInput placeholder="Server" value={r.owner??''}
          onChange={e=>change(rows.map(row=>row.target===r.target?{...row,owner:e.target.value||undefined}:row))}/></label>}
        <label>Field<StudioInput value={r.key} placeholder="Stats.score" onChange={e=>patch(i,{key:e.target.value})}/></label>
        {r.target&&<label>Binding<StudioSelect value={r.binding??''} onChange={e=>{
          const name=e.target.value;
          patch(i,name?changeType(bindings[name],name):{binding:undefined});
        }}>
          <option value="">Dynamic field</option>
          {Object.keys(bindings).map(k=><option key={k}>{k}</option>)}
        </StudioSelect></label>}
        <label>Type<StudioSelect value={r.type??'int'} disabled={!!r.binding}
          onChange={e=>patch(i,changeType(e.target.value as FieldType))}>
          {fieldTypes.map(t=><option key={t}>{t}</option>)}
        </StudioSelect></label>
        <label>Visible to<StudioSelect value={r.read} onChange={e=>{
          const read=e.target.value as ReplicaField['read'];
          patch(i,{read,write:read==='server'?'server':r.write});
        }}>
          <option value="server">Server only</option><option value="owner">Owner</option><option value="public">All observers</option>
        </StudioSelect></label>
        {canShowVisual(r)&&<>
          <label>Visual shape<StudioSelect value={r.visual??''}
            onChange={e=>patch(i,{visual:(e.target.value||undefined) as ReplicaField['visual']})}>
            <option value="">None</option><option value="box">Box</option><option value="sphere">Sphere</option>
          </StudioSelect></label>
          {r.visual&&<small>Interpolated on clients. No collider. Position limits −1024 to 1024.</small>}
        </>}
        <label>Write access<StudioSelect disabled={r.read==='server'} value={r.write}
          onChange={e=>patch(i,{write:e.target.value as ReplicaField['write']})}>
          <option value="server">Server only</option><option value="owner">Server + owner</option>
        </StudioSelect></label>
        {!['string','bool','quat'].includes(r.type??'int')&&(['min','max'] as const).map(k=>
          <label key={k}>{k}<StudioInput type="number" step="any" value={Number.isNaN(r[k])?'':r[k]}
            onChange={e=>patch(i,{[k]:e.target.valueAsNumber})}/></label>)}
        {r.binding==='Transform.yaw'&&<small>Turns from 0 up to 1, exclusive</small>}
        {typeof r.initial==='boolean'?<label>Initial<StudioSelect value={String(r.initial)}
          onChange={e=>patch(i,{initial:e.target.value==='true'})}><option>true</option><option>false</option></StudioSelect></label>
        :typeof r.initial==='string'?<label>Initial<StudioInput value={r.initial} onChange={e=>patch(i,{initial:e.target.value})}/></label>
        :Array.isArray(r.initial)?r.initial.map((v,axis,all)=><label key={axis}>Initial {'XYZW'[axis]}
          <StudioInput type="number" step="any" value={Number.isNaN(v)?'':v}
            onChange={e=>patch(i,{initial:all.map((old,j)=>j===axis?e.target.valueAsNumber:old)})}/></label>)
        :<label>Initial<StudioInput type="number" step={r.type==='float'?'any':1}
            value={Number.isNaN(r.initial)?'':r.initial} onChange={e=>patch(i,{initial:e.target.valueAsNumber})}/></label>}
        {r.type==='quat'&&<small>Nonzero XYZW rotation, normalized on the server</small>}
        <StudioButton onClick={()=>change(rows.filter((_,n)=>n!==i))}>Remove field</StudioButton>
      </fieldset>)}
      {source&&<div>
        <StudioButton onClick={()=>change([...rows,
          {key:'',read:'server',write:'server',initial:0,min:0,max:100}])}>Add field</StudioButton>
        <StudioButton disabled={!dirty} onClick={()=>void run(save)}>Save fields</StudioButton>
      </div>}
      {file&&<StudioButton onClick={()=>void run(()=>load(file))}>{dirty?'Discard and reload':'Reload'}</StudioButton>}
      {message&&<div role="status">{message}</div>}
    </fieldset>
  </details>;
}
