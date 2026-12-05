import {createRoot} from 'react-dom/client';
import ModelGraphPanel from '../src/graphs/ModelGraphPanel';
import {invoke} from '../src/bridge';
import {exerciseViewer} from './medicalViewer';
import {exerciseAtlas} from './anatomyAtlas';

const sleep=(ms:number)=>new Promise(resolve=>setTimeout(resolve,ms));

// Mount the production graph panel, never import any SDK component here.
export async function exercisePlugin(node:HTMLElement,path:string,installed:boolean){
  const ops=await invoke('studio.ops',{panel:'modeling',includeExtension:true});
  for(const name of ['medical_viewer_preview','anatomy_atlas_preview']){
    if(ops.ops.some(o=>o.name===name&&o.readOnly)!==installed)throw Error('Discovery '+name);
  }
  if(!!ops.extension!==installed)throw Error('Unexpected plugin assets');
  createRoot(node).render(<ModelGraphPanel projectPath={path}/>);
  const button=(text:string)=>Array.from(node.querySelectorAll('button')).find(b=>b.textContent===text);
  for(let i=0;i<150;i++){
    if(button('Inspect building report')&&(!installed||button('Anatomy Atlas')))break;
    await sleep(100);
  }
  if(!button('Inspect building report'))throw Error('Base panel missing');
  if(!installed)await sleep(500);
  for(const name of ['Anatomy Atlas','Medical Viewer','3D Inspector']){
    if(!!button(name)!==installed)throw Error('Panel visibility '+name+' '+node.innerText.slice(0,140));
  }
  if(!installed)return 'Base Studio without SDK';
  button('Anatomy Atlas')!.click();await sleep(250);
  const atlas=await exerciseAtlas(node.querySelector<HTMLElement>('.anatomy-atlas')!);
  button('Medical Viewer')!.click();await sleep(250);
  const viewer=await exerciseViewer(node.querySelector<HTMLElement>('.medical-viewer')!);
  return {atlas,viewer};
}
