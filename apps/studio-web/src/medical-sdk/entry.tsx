import './series.css';
import {useState} from 'react';
import {createRoot} from 'react-dom/client';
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
  const [atlas,showAtlas]=useState<boolean|null>(null);
  const [medical,showMedical]=useState<boolean|null>(null);
  return <>
    <div className="medical-fields"><div className="au-row" style={{flexWrap:'wrap'}}>
      <StudioButton aria-expanded={medical??false} onClick={()=>{showMedical(!medical);if(!medical&&atlas)showAtlas(false)}}>{medical?'Hide Medical Viewer':'Medical Viewer'}</StudioButton>
      <StudioButton aria-expanded={atlas??false} onClick={()=>{showAtlas(!atlas);if(!atlas&&medical)showMedical(false)}}>{atlas?'Hide Anatomy Atlas':'Anatomy Atlas'}</StudioButton>
    </div></div>
    {atlas!==null&&<div hidden={!atlas}><AnatomyAtlas projectPath={projectPath} active={atlas}/></div>}
    {medical!==null&&<div hidden={!medical}><MedicalViewer projectPath={projectPath}/></div>}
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
