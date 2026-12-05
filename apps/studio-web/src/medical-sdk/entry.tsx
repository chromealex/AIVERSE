import './series.css';
import {useState} from 'react';
import {createRoot} from 'react-dom/client';
import {HospitalLab} from './HospitalLab';
import {PatientLab} from './PatientLab';
import {SoftBodyLab} from './SoftBodyLab';
import {RehabLab} from './RehabLab';
import {MotionLab} from './MotionLab';
import {connect} from './host';
import type {ExtensionProps} from '../StudioExtension';
import {StudioButton} from '../ui';
import Inspector from '../graphs/Inspector';
import {AnatomyAtlas} from '../panels/AnatomyAtlas';
import {MedicalViewer} from '../panels/MedicalViewer';
import {ScenarioTimeline} from '../panels/ScenarioTimeline';
import {TimeSeriesView} from '../panels/TimeSeriesView';
export {default as demo} from '../graphs/inspectorDemo.json';

function Tools({projectPath}:{projectPath:string}){
  const [active,show]=useState('');
  const [opened,remember]=useState<string[]>([]);
  const tools=['Medical Viewer','Anatomy Atlas','Motion Lab','Rehab Lab','Soft Body Lab','Virtual Patient','Hospital Lab'];
  return <>
    <div className="medical-fields"><div className="au-row" style={{flexWrap:'wrap'}}>
      {tools.map(name=><StudioButton key={name} aria-expanded={active===name} onClick={()=>{
        if(!opened.includes(name))remember([...opened,name]);
        show(active===name?'':name);
      }}>{active===name?'Hide '+name:name}</StudioButton>)}
    </div></div>
    {opened.map(name=><div key={name} hidden={active!==name}>
      {name==='Hospital Lab'?<HospitalLab key={projectPath} projectPath={projectPath}/>:
       name==='Virtual Patient'?<PatientLab key={projectPath} projectPath={projectPath} active={active===name}/>:
       name==='Soft Body Lab'?<SoftBodyLab key={projectPath} projectPath={projectPath} active={active===name}/>:
       name==='Rehab Lab'?<RehabLab key={projectPath} projectPath={projectPath} active={active===name}/>:
       name==='Motion Lab'?<MotionLab key={projectPath} projectPath={projectPath} active={active===name}/>:
       name==='Anatomy Atlas'?<AnatomyAtlas projectPath={projectPath} active={active===name}/>:
       <MedicalViewer projectPath={projectPath}/>}
    </div>)}
  </>;
}

export function mount(node:HTMLElement,call:Parameters<typeof connect>[0]){
  connect(call);
  const root=createRoot(node);
  return {
    update(props:ExtensionProps){
      const {projectPath}=props;
      root.render(props.slot==='inspector'?<Inspector {...props.inspector}/>:
        props.slot==='simulation_profiler'?<div className="au-stack"><ScenarioTimeline projectPath={projectPath}/><TimeSeriesView projectPath={projectPath}/></div>:
        <Tools projectPath={projectPath}/>);
    },
    dispose(){root.unmount();}
  };
}
