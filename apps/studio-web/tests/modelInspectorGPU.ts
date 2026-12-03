// Run in a Vite browser with the real projection supplied by the native bridge or modeling CLI.
import {camera,renderer} from '../src/graphs/inspectorView';
import type {Frame} from '../src/graphs/inspectorView';
import demo from '../src/graphs/inspectorDemo.json';

export async function verifySection(project:(params:unknown)=>Promise<Frame>){
 const canvas=document.createElement('canvas');
 canvas.width=canvas.height=512;
 const view=renderer(canvas);
 const gl=canvas.getContext('webgl2')!;
 const results=[];
 try{
  for(const time of [0,1]){
   const document={...demo,inspector:{isolate:'Core',planes:[{normal:[1,0,0],offset:0,speed:.05}]}};
   const frame=await project({document,clip:'Slide',time});
   const part=frame.parts.find(p=>p.node==='Core')!;
   if(!part.contour.length||!part.caps.length)throw Error('Missing section geometry');
   const cam=camera(frame.parts,0,0,1.35);
   const projected=256*(1+cam.project(part.contour.slice(0,3))[0]);
   view.draw(frame,cam,{});
   const pixels=new Uint8Array(512*4);
   gl.readPixels(0,256,512,1,gl.RGBA,gl.UNSIGNED_BYTE,pixels);
   let last=-1;
   for(let i=0;i<512;i++)if(pixels[4*i+3]>127)last=i;
   if(gl.getError()!==gl.NO_ERROR||Math.abs(last+.5-projected)>1.5)throw Error('GPU boundary mismatch');
   // Face the cut and verify the orange cap at the projected centre, including after translation.
   const side=camera(frame.parts,Math.PI/2,0,1.35);
   view.draw(frame,side,{});
   gl.readPixels(256,256,1,1,gl.RGBA,gl.UNSIGNED_BYTE,pixels);
   if(pixels[0]<250||Math.abs(pixels[1]-143)>2||Math.abs(pixels[2]-59)>2)throw Error('Missing cap fill');
   results.push({time,projected,lastPixel:last,cap:Array.from(pixels.slice(0,4))});
  }
 }finally{view.dispose()}
 return results;
}
