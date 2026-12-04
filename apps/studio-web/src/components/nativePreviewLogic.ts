import type { StudioPreviewCamera } from '../types';

const finite=(v:unknown,fallback:number,min:number,max:number):number=>
  typeof v==='number'&&Number.isFinite(v)?Math.max(min,Math.min(max,v)):fallback;
export function previewCamera(value?:Partial<StudioPreviewCamera>):StudioPreviewCamera {
  return {x:finite(value?.x,0,-1e6,1e6),y:finite(value?.y,0,-1e6,1e6),z:finite(value?.z,0,-1e6,1e6),
    distance:finite(value?.distance,10,.1,1e6),yaw:finite(value?.yaw,35,-1e6,1e6),
    pitch:finite(value?.pitch,35,-89,89),ortho:value?.ortho===true};
}
export function previewExtent(width:number,height:number):{width:number;height:number}{
  if(!Number.isFinite(width)||!Number.isFinite(height)||width<2||height<2)return {width:2,height:2};
  const scale=Math.min(1,512/Math.max(width,height),Math.sqrt(384*384/(width*height)));
  return {width:Math.max(2,Math.floor(width*scale)),height:Math.max(2,Math.floor(height*scale))};
}
export function orbitPreview(camera:StudioPreviewCamera,dx:number,dy:number):StudioPreviewCamera{
  return previewCamera({...camera,yaw:((camera.yaw-dx*.35)%360+360)%360,pitch:camera.pitch-dy*.35});
}
export function zoomPreview(camera:StudioPreviewCamera,delta:number):StudioPreviewCamera{
  return previewCamera({...camera,distance:camera.distance*Math.exp(Math.max(-2,Math.min(2,delta*.0015)))});
}
