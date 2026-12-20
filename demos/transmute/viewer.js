"use strict";
const byId = id => document.getElementById(id);
const ru = (new URLSearchParams(location.search).get("lang") || navigator.language).startsWith("ru");
const choose = (a,b) => ru ? a : b;
if (!ru) {
  document.documentElement.lang = "en";
  for (const [id,label] of Object.entries({
    reset:"↺ Reset", lede:"Swap the properties of objects and see how their behaviour changes.",
    massTitle:"Object mass", floorTitle:"Floor elasticity", swap:"Swap mass",
    spring:"Swap for 6 s", drop:"Drop ball", credits:"Licences",
    massHint:"The coin rests on a pressure plate. Give it the weight’s mass to open the gate.",
    bounceHint:"Give the floor the spring’s elasticity for 6 seconds. Compare how high the ball bounces before and after the swap."
  })) byId(id).textContent = label;
}
const kg = choose(" кг"," kg"), metre = choose(" м"," m");
const decimal = v => ru ? v.toFixed(2).replace(".",",") : v.toFixed(2);
const amber="#ffbd56", mint="#6af1cb", steel="#94acb6";
function stage(id) {
  const c=byId(id).getContext("2d");
  c.setTransform(2,0,0,2,0,0);
  const bg=c.createLinearGradient(0,0,0,270);
  bg.addColorStop(0,"#102633"); bg.addColorStop(1,"#183845");
  c.fillStyle=bg; c.fillRect(0,0,500,270);
  c.fillStyle="#aac5ce35";
  for(let y=10;y<270;y+=20) for(let x=10;x<500;x+=20) c.fillRect(x,y,1.5,1.5);
  return c;
}
function box(c,x,y,w,h,r,fill) {
  c.fillStyle=fill; c.beginPath(); c.roundRect(x,y,w,h,r); c.fill();
}
function text(c,x,y,value,color="#edf7f6",size=15) {
  c.fillStyle=color; c.textAlign="center"; c.font="600 "+size+"px system-ui"; c.fillText(value,x,y);
}
function line(c,x,y,x2,y2,color,width=2) {
  c.strokeStyle=color; c.lineWidth=width; c.beginPath(); c.moveTo(x,y); c.lineTo(x2,y2); c.stroke();
}
function circle(c,x,y,r,fill) {
  c.fillStyle=fill; c.beginPath(); c.arc(x,y,r,0,Math.PI*2); c.fill();
}
function metal(c,x,y,w,colors) {
  const gradient=c.createLinearGradient(x,y,x+w,y);
  colors.forEach((v,i)=>gradient.addColorStop(i/(colors.length-1),v));
  return gradient;
}
function arrows(c,x,y) {
  for(const s of [-1,1]) {
    const yy=y-6*s;
    line(c,x-21*s,yy,x+21*s,yy,steel);
    line(c,x+21*s,yy,x+14*s,yy+6*s,steel);
    line(c,x+21*s,yy,x+14*s,yy-6*s,steel);
  }
}
function drawMass(coin,weight,open,progress) {
  const c=stage("mass");
  const accent=open?mint:amber;
  box(c,25,209,450,9,3,"#79929b");
  box(c,25,218,450,8,2,"#09222a");
  // A steel weight, brass coin, pressure plate and sliding gate.
  const body=metal(c,34,0,108,["#3e5b6b","#92b2c2","#628296","#375263"]);
  c.strokeStyle=body;c.lineWidth=13;c.beginPath();c.arc(88,136,26,0,Math.PI*2);c.stroke();
  box(c,34,142,108,67,13,body);box(c,45,158,86,33,8,"#193441");
  text(c,88,181,weight+kg,"#f1ffff",19);
  text(c,88,71,choose("Гиря","Weight"),steel);
  arrows(c,179,128);
  const y=151+progress*11;
  box(c,210,187,115,22,4,"#0b202a");
  box(c,208,184+progress*11,119,12,4,accent);
  box(c,250,197+progress*11,35,12,2,"#4f6974");
  circle(c,267,y,33,"#a55d19");
  circle(c,267,y-2,32,metal(c,235,0,64,["#ffbd42","#ffe6a4","#ffb433"]));
  c.strokeStyle="#bf7e22";c.lineWidth=2;c.beginPath();c.arc(267,y-2,26,0,Math.PI*2);c.stroke();
  text(c,267,y+4,coin+kg,"#654219",16);
  text(c,267,71,choose("Монета","Coin"),steel);
  line(c,267,226,267,242,accent);line(c,267,242,407,242,accent);line(c,407,242,407,226,accent);
  box(c,357,64,100,145,5,"#061c28");
  if (progress>.2) {
    c.globalAlpha=progress;
    text(c,407,157,"→",mint,36); c.globalAlpha=1;
  }
  c.save(); c.beginPath(); c.rect(358,68,99,141); c.clip();
  for(let j=0;j<7;j++) box(c,364,79+j*19-progress*135,86,17,2,"#526e7c");
  c.restore();
  box(c,352,58,110,23,6,"#8097a4");box(c,355,77,9,132,2,"#94adb8");box(c,450,77,9,132,2,"#94adb8");
  box(c,391,65,32,8,4,accent);
  text(c,407,39,choose("Порог 5 кг","5 kg threshold"),accent,14);
}
function drawBounce(h,peak,floor,spring,remaining) {
  const c=stage("bounce"), active=remaining>0;
  const accent=active?mint:amber;
  const axis=205;
  for(let i=0;i<4;i++) {
    const y=axis-52*i;
    line(c,205,y,463,y,"#60848f65",1);line(c,450,y,461,y,steel);
    text(c,476,y+5,String(i),steel,13);
  }
  text(c,86,47,choose("Пружина","Spring"),steel);
  text(c,86,76,Math.round(spring*100)+"%",active?amber:mint,20);
  box(c,37,206,98,12,4,"#76919d");
  const coil=metal(c,53,0,66,["#7297a8","#ddfafa","#496974"]);
  for(let i=0;i<6;i++) {
    const y=200-i*17;
    c.lineWidth=7;c.strokeStyle=coil;c.beginPath();c.ellipse(86,y,34,8,-.12,0,Math.PI*2);c.stroke();
  }
  box(c,38,100,96,10,4,coil);
  arrows(c,172,150);
  box(c,210,222,230,9,3,"#0a1e2b");
  box(c,210,205,230,17,5,accent);
  for(let x=221;x<430;x+=15) line(c,x,218,x+7,209,"#132a3440",3);
  const y=188-52*Math.max(0,h);
  c.fillStyle="#051a26a0"; c.beginPath();c.ellipse(329,203,21-h*3,3,0,0,Math.PI*2);c.fill();
  if (peak>.01) {
    const py=axis-52*peak;
    c.setLineDash([6,5]);line(c,222,py,446,py,mint);c.setLineDash([]);
    text(c,265,py-9,decimal(peak)+metre,mint,14);
  }
  const ball=c.createRadialGradient(323,y-7,1,329,y,19);
  ball.addColorStop(0,"#fff8df");ball.addColorStop(.25,"#ffbf90");ball.addColorStop(.68,"#ff7452");ball.addColorStop(1,"#b53a2c");
  circle(c,329,y,17,ball);
  text(c,326,254,choose("Пол","Floor")+"  "+Math.round(floor*100)+"%",accent);
  if (active) box(c,0,0,500*remaining/6,4,0,mint);
}
function startDemo() {
  if (!Module._initialize()) return Module.onAbort();
  const read=Module._readLab;
  let last=performance.now(), elapsed=0, progress=0;
  const label=byId("spring").textContent;
  for(const button of document.querySelectorAll("button")) {
    button.disabled=false;
    let key="Enter";
    button.onkeydown=e=>{key=e.code};
    button.onclick=e=>{
      const family=e.pointerType==="touch"?1:e.detail?0:key==="Space"?3:2;
      Module._pulse(family,Number(button.dataset.widget));
    };
  }
  window.addEventListener("blur",()=>Module._cancelInput());
  document.addEventListener("pointercancel",()=>Module._cancelInput());
  let previous="";
  function frame(now) {
    const dt=Math.max(0,Math.min((now-last)/1000,.1));
    elapsed+=dt;last=now;
    while(elapsed>=1/60) {Module._tick();elapsed-=1/60;}
    const v=Array.from({length:8},(_,i)=>read(i));
    const [coin,weight,open,floor,spring,h,peak,remaining]=v;
    progress+=Math.sign(open-progress)*Math.min(Math.abs(open-progress),dt*2.7);
    const signature=v.join()+","+progress;
    if(signature!==previous) {
      previous=signature;
      drawMass(coin,weight,open,progress);
      drawBounce(h,peak,floor,spring,remaining);
      byId("load").textContent=choose("На плите ","Plate load ")+coin+kg;
      byId("gate").textContent=open?choose("Ворота открыты","Gate open"):choose("Ворота закрыты","Gate closed");
      byId("retention").textContent=choose("Пол ","Floor ")+Math.round(floor*100)+"%";
      byId("peak").textContent=choose("Отскок ","Rebound ")+decimal(peak)+metre;
      byId("spring").disabled=remaining>0;
      byId("spring").textContent=remaining>0?choose("Возврат через ","Restores in ")+(ru?remaining.toFixed(1).replace(".",","):remaining.toFixed(1))+choose(" с"," s"):label;
    }
    requestAnimationFrame(frame);
  }
  frame(performance.now());
  byId("status").textContent="AIVERSE 5.1.0  /  ECS  ·  WASM";
  document.body.dataset.ready="true";
}
