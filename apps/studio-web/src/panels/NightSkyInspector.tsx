export interface NightSkyState {
  values: Record<string,number|boolean>;
  fields: Record<string,{type:string;minimum?:number;maximum?:number}>;
  overrides: Record<string,unknown>|null;
}

const labels: Record<string,string> = {
  enabled:'Physical sky', stars:'Stars', moon:'Moon', starBrightness:'Star brightness',
  starDensity:'Star density', twinkle:'Star twinkle', milkyWay:'Milky Way brightness',
  nightGlow:'Airglow', latitude:'Latitude (°)', north:'North azimuth (°)',
  starRotation:'Star rotation (°)', moonPhase:'Moon phase (0 new, 0.5 full)',
  moonSize:'Moon size multiplier', moonBrightness:'Moon brightness', moonTilt:'Moon tilt (°)',
};

export default function NightSkyInspector({sky,change}:{sky:NightSkyState;change:(p:Record<string,unknown>)=>void}) {
  if(!sky)return null;
  return <details className="pfx__fx"><summary>Night sky</summary>
    {Object.entries(sky.fields).map(([field,range])=>{
      const value=sky.values[field];
      return <div key={field} className="pfx__param"><label>{labels[field]??field}
        {typeof value==='boolean'
          ? <input type="checkbox" checked={value} onChange={e=>change({settings:{[field]:e.target.checked}})}/>
          : <input key={value} type="number" step="any" min={range.minimum} max={range.maximum} defaultValue={value}
              onBlur={e=>{const n=e.currentTarget.valueAsNumber;if(e.currentTarget.validity.valid&&Number.isFinite(n)&&n!==value)change({settings:{[field]:n}});}}/>}
        </label>
        {Object.hasOwn(sky.overrides??{},field)&&<button type="button" className="au-button au-button--sm"
          aria-label={'Reset '+labels[field]} onClick={()=>change({inherit:[field]})}>Reset</button>}
      </div>;
    })}
  </details>;
}
