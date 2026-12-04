import {useEffect,useRef,useState} from 'react';
import {invoke,nativeConnected} from './bridge';
import type {GraphObject} from './graphs/nativeGraphAdapters';

export type ExtensionProps={projectPath:string}&({slot:'modeling'|'simulation_profiler'|'package'}|{
  slot:'inspector';inspector:{name:string;doc:GraphObject;edit:(doc:GraphObject)=>void;op:(name:string,params:GraphObject)=>Promise<unknown>}
});
type Mount={update:(props:ExtensionProps)=>void;dispose:()=>void};
type Extension={demo:GraphObject;mount:(node:HTMLElement,call:typeof invoke)=>Mount};
let pending:Promise<Extension|undefined>|undefined;

export async function discover(panel:string,extensionId?:string,expectedProject?:string):Promise<Extension|undefined>{
  // Only the native host may supply an installed package, never a project document.
  const {extension}=await invoke('studio.ops',{panel,includeExtension:true,extensionId,expectedProject});
  if(!extension)return;
  const url=URL.createObjectURL(new Blob([extension.script],{type:'text/javascript'}));
  try{
    const module=await import(/* @vite-ignore */ url);
    if(typeof module.mount!=='function')throw Error('Invalid Studio extension');
    const style=document.createElement('style');
    style.textContent=extension.style;
    document.head.appendChild(style);
    return module;
  }finally{URL.revokeObjectURL(url);}
}

export function useStudioExtension(panel:string,projectPath:string){
  const [plugin,setPlugin]=useState<Extension>();
  useEffect(()=>{
    if(!projectPath||!nativeConnected())return;
    let active=true;
    (pending??=discover(panel)).then(p=>{if(active)setPlugin(p);}).catch(e=>{
      pending=undefined;console.warn('Studio extension unavailable',e);
    });
    return ()=>{active=false;};
  },[panel,projectPath]);
  return plugin;
}

export function StudioExtension({plugin,...props}:{plugin:Extension}&ExtensionProps){
  const node=useRef<HTMLDivElement>(null),root=useRef<Mount|undefined>(undefined);
  useEffect(()=>{
    const instance=plugin.mount(node.current!,invoke);
    root.current=instance;
    return ()=>{root.current=undefined;queueMicrotask(()=>instance.dispose());};
  },[plugin]);
  useEffect(()=>root.current?.update(props),[props]);
  return <div ref={node} style={{display:'contents'}}/>;
}
