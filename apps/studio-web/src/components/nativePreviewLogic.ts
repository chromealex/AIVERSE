import type { StudioPreviewCamera } from '../types';

const finite=(v:unknown,fallback:number,min:number,max:number):number=>
  typeof v==='number'&&Number.isFinite(v)?Math.max(min,Math.min(max,v)):fallback;
export function previewCamera(value?:Partial<StudioPreviewCamera>):StudioPreviewCamera {
  return {x:finite(value?.x,0,-1e6,1e6),y:finite(value?.y,0,-1e6,1e6),z:finite(value?.z,0,-1e6,1e6),
    distance:finite(value?.distance,10,.1,1e6),yaw:finite(value?.yaw,35,-1e6,1e6),
    pitch:finite(value?.pitch,35,-89,89),ortho:value?.ortho===true};
}
export function previewExtent(width:number,height:number,moving=false):{width:number;height:number}{
  if(!Number.isFinite(width)||!Number.isFinite(height)||width<2||height<2)return {width:2,height:2};
  const side=moving?256:512,area=moving?192*192:384*384;
  const scale=Math.min(1,side/Math.max(width,height),Math.sqrt(area/(width*height)));
  return {width:Math.max(2,Math.floor(width*scale)),height:Math.max(2,Math.floor(height*scale))};
}
export function orbitPreview(camera:StudioPreviewCamera,dx:number,dy:number):StudioPreviewCamera{
  return previewCamera({...camera,yaw:((camera.yaw-dx*.35)%360+360)%360,pitch:camera.pitch-dy*.35});
}
export function zoomPreview(camera:StudioPreviewCamera,delta:number):StudioPreviewCamera{
  return previewCamera({...camera,distance:camera.distance*Math.exp(Math.max(-2,Math.min(2,delta*.0015)))});
}

// CSS object-fit:contain; letterbox bars do not identify rendered pixels.
export function previewPickPoint(x:number,y:number,width:number,height:number,frameWidth:number,frameHeight:number):{u:number;v:number}|null{
  if(![x,y,width,height,frameWidth,frameHeight].every(Number.isFinite)||
     width<=0||height<=0||frameWidth<=0||frameHeight<=0)return null;
  const scale=Math.min(width/frameWidth,height/frameHeight);
  const w=frameWidth*scale,h=frameHeight*scale;
  const u=(x-(width-w)/2)/w,v=(y-(height-h)/2)/h;
  return u>=0&&u<1&&v>=0&&v<1?{u,v}:null;
}

const radians=Math.PI/180;
export function panPreview(camera:StudioPreviewCamera,dx:number,dy:number,height:number):StudioPreviewCamera{
  const yaw=camera.yaw*radians,pitch=camera.pitch*radians;
  const speed=2*camera.distance*Math.tan(.75/2)/Math.max(2,height);
  const sx=-dx*speed,sy=dy*speed;
  return previewCamera({...camera,
    x:camera.x+Math.cos(yaw)*sx-Math.sin(yaw)*Math.sin(pitch)*sy,
    y:camera.y+Math.cos(pitch)*sy,
    z:camera.z-Math.sin(yaw)*sx-Math.cos(yaw)*Math.sin(pitch)*sy});
}
// World-up Q/E and camera-oriented WASD; normalize diagonals.
export function movePreview(camera:StudioPreviewCamera,right:number,up:number,forward:number,seconds:number,fast=false):StudioPreviewCamera{
  const yaw=camera.yaw*radians,pitch=camera.pitch*radians;
  const speed=Math.max(.5,camera.distance*.75)*Math.max(0,Math.min(.1,seconds))*(fast?3:1)/
    Math.max(1,Math.hypot(right,up,forward));
  return previewCamera({...camera,
    x:camera.x+speed*(Math.cos(yaw)*right-Math.sin(yaw)*Math.cos(pitch)*forward),
    y:camera.y+speed*(up-Math.sin(pitch)*forward),
    z:camera.z+speed*(-Math.sin(yaw)*right-Math.cos(yaw)*Math.cos(pitch)*forward)});
}
// Free-look rotates around the current eye rather than the target.
export function lookPreview(camera:StudioPreviewCamera,dx:number,dy:number):StudioPreviewCamera{
  const offset=(c:StudioPreviewCamera)=>{
    const yaw=c.yaw*radians,pitch=c.pitch*radians,cp=Math.cos(pitch);
    return [Math.sin(yaw)*cp*c.distance,Math.sin(pitch)*c.distance,Math.cos(yaw)*cp*c.distance];
  };
  const old=offset(camera);
  const next=previewCamera({...camera,yaw:((camera.yaw-dx*.35)%360+360)%360,pitch:camera.pitch+dy*.35});
  const now=offset(next);
  return previewCamera({...next,x:camera.x+old[0]-now[0],y:camera.y+old[1]-now[1],z:camera.z+old[2]-now[2]});
}
export function focusPreview(camera:StudioPreviewCamera,bounds:{x:number;y:number;z:number;radius:number},width:number,height:number):StudioPreviewCamera{
  const tangent=Math.tan(.75/2)*Math.min(1,Math.max(.01,width/Math.max(2,height)));
  return previewCamera({...camera,x:bounds.x,y:bounds.y,z:bounds.z,
    distance:Math.max(.1,bounds.radius*1.25/Math.sin(Math.atan(tangent)))});
}

// One outstanding frame: never cancel it just because input moved again.
// A moving view uses quarter pixel area, then upgrades after the settle window.
export const previewMotionMs=220;
export const previewIdleMs=1200;
export function previewPollDelay(pending:boolean,moving:boolean):number{
  return pending?60:moving?80:350;
}
