import {StudioInput} from '../ui';

export type MeshBody={
  box3dMeshCCD?:boolean;
  box3dMeshPairs?:boolean;
  box3dDynamic?:boolean;
  box3dMass?:number;
  box3dInertia?:number;
  box3dGravity?:number;
};

const parameters=[
  ['box3dMass','Mass (kg)',.001,1000000,1],
  ['box3dInertia','Inertia (kg·m²)',.001,1000000,1],
  ['box3dGravity','Gravity scale',-100,100,0],
] as const;

export function validBody(body:MeshBody){
  return !body.box3dDynamic||parameters.every(([key,,min,max,initial])=>{
    const value=body[key]??initial;
    return Number.isFinite(value)&&value>=min&&value<=max;
  });
}

export function DeformationBody({body,change}:{body:MeshBody;change:(patch:MeshBody)=>void}){
  return <>
    <label><input type="checkbox" checked={body.box3dMeshPairs??true}
      onChange={event=>change({box3dMeshPairs:event.target.checked})}/>Collide with triangle meshes</label>
    <small>Enable on both surfaces. At least one body must be dynamic.</small>
    {(body.box3dMeshPairs??true)&&<>
      <label><input type="checkbox" checked={body.box3dMeshCCD??false}
        onChange={event=>change({box3dMeshCCD:event.target.checked})}/>Continuous mesh collision (CCD)</label>
      <small>Enable on both surfaces to catch fast motion between ticks. Vertex sweeps require unchanged topology.</small>
    </>}
    <label><input type="checkbox" checked={body.box3dDynamic??false}
      onChange={event=>change({box3dDynamic:event.target.checked})}/>Dynamic Box3D body</label>
    {body.box3dDynamic&&<>
      {parameters.map(([key,title,min,max,initial])=><label key={key}>{title}
        <StudioInput type="number" step="any" min={min} max={max} value={String(body[key]??initial)}
          onChange={e=>{const n=e.target.valueAsNumber;if(Number.isFinite(n))change({[key]:n});}}/>
      </label>)}
      {!validBody(body)&&<small role="alert">Mass and inertia must be 0.001–1,000,000. Gravity scale must be −100 to 100.</small>}
      <small>Motion comes from Box3D.</small>
    </>}
  </>;
}
