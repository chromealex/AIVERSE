// Sculpt brushes for the Modeling workbench (docs/modeling.md, "Sculpting"). The workbench forwards InputFlow drag
// events from the preview (studio.panelInput: positions and, for a pen, pressure); one finished stroke is one
// modeling_sculpt call, which saves a revision, so the model's undo/redo removes and restores strokes.
import {StudioButton,StudioCheckbox,StudioField,StudioInput,StudioSection,StudioTabs} from '../ui';

export type SculptBrush='pull'|'push'|'smooth'|'flatten'|'mask'|'unmask';
export type SculptSettings={brush:SculptBrush;radius:number;strength:number;symmetry:{x:boolean;y:boolean;z:boolean}};
export const SCULPT_DEFAULTS:SculptSettings={brush:'pull',radius:.06,strength:.5,symmetry:{x:false,y:false,z:false}};
export const SCULPT_BRUSHES:ReadonlyArray<{id:SculptBrush;label:string}>=[
  {id:'pull',label:'Pull'},{id:'push',label:'Push'},{id:'smooth',label:'Smooth'},
  {id:'flatten',label:'Flatten'},{id:'mask',label:'Mask'},{id:'unmask',label:'Unmask'}];
// Stroke points [x, y, pressure] in 0..1 of the preview; at most 4096 (the operation's limit), thinned evenly.
export type SculptPoint=[number,number,number];
export function sculptRequest(s:SculptSettings,points:SculptPoint[]){
  const step=Math.max(1,Math.ceil(points.length/4096));
  const kept=points.filter((_,i)=>i%step===0||i===points.length-1);
  const symmetry=(['x','y','z'] as const).filter(a=>s.symmetry[a]).join('');
  return {brush:s.brush,radiusView:s.radius,strength:s.strength,...(symmetry?{symmetry}:{}),points:kept};
}

export default function ModelingSculptControls({settings,onChange,node,busy,onMask,onPrepare,showMask,onShowMask}:{
  settings:SculptSettings;onChange:(s:SculptSettings)=>void;node:string;busy:boolean;
  onMask:(brush:'maskInvert'|'maskClear')=>void;onPrepare:(resolution:number)=>void;showMask:boolean;onShowMask:(on:boolean)=>void;
}){
  const set=(patch:Partial<SculptSettings>)=>onChange({...settings,...patch});
  return <StudioSection title="Sculpt">
    <StudioTabs label="Sculpt brush" items={SCULPT_BRUSHES} selected={settings.brush} onChange={brush=>set({brush})}/>
    <div className="au-row">
      <StudioField label="Radius (view)" htmlFor="modeling-sculpt-radius">
        <StudioInput id="modeling-sculpt-radius" type="range" min={0.01} max={0.3} step={0.005} value={settings.radius}
          onChange={e=>set({radius:Number(e.target.value)})}/>
      </StudioField>
      <StudioField label="Strength" htmlFor="modeling-sculpt-strength">
        <StudioInput id="modeling-sculpt-strength" type="range" min={0.05} max={1} step={0.05} value={settings.strength}
          onChange={e=>set({strength:Number(e.target.value)})}/>
      </StudioField>
    </div>
    <div className="au-row" role="group" aria-label="Symmetry">
      {(['x','y','z'] as const).map(a=><StudioCheckbox key={a} label={'Mirror '+a.toUpperCase()} checked={settings.symmetry[a]}
        onChange={e=>set({symmetry:{...settings.symmetry,[a]:e.target.checked}})}/>)}
    </div>
    <div className="au-row">
      <StudioButton size="sm" disabled={busy||!node} onClick={()=>onMask('maskInvert')}>Invert mask</StudioButton>
      <StudioButton size="sm" disabled={busy||!node} onClick={()=>onMask('maskClear')}>Clear mask</StudioButton>
      <StudioCheckbox label="Show mask" checked={showMask} disabled={busy||!node} onChange={e=>onShowMask(e.target.checked)}/>
    </div>
    <div className="au-row">
      <StudioButton size="sm" disabled={busy||!node} title="Adds a remesh modifier so the surface has enough vertices to sculpt"
        onClick={()=>onPrepare(96)}>Prepare mesh for sculpting</StudioButton>
    </div>
    <p className="modeling-workbench__hint">{node?`Sculpting ${node}. Drag on the preview to stroke; a pen's pressure scales the brush. Undo removes the last stroke.`:
      'Drag on the preview to sculpt the node under the stroke. Low-poly nodes need "Prepare mesh" first.'}</p>
  </StudioSection>;
}
// Whether a node's trailing sculpt modifier shows its mask (vertex tint in the preview).
export function sculptMaskShown(nodes:Record<string,unknown>[],node:string){
  const n=nodes.find(x=>x.id===node);
  const g=n&&typeof n.geometry==='object'&&n.geometry?n.geometry as Record<string,unknown>:null;
  const m=g&&Array.isArray(g.modifiers)?g.modifiers:[];
  const last=m.length?m[m.length-1] as Record<string,unknown>:null;
  return !!last&&last.kind==='sculpt'&&last.showMask===true;
}
