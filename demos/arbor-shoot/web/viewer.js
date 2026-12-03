const $=s=>document.querySelector(s);
async function start(){
 const canvas=$('canvas'), gl=canvas.getContext('webgl2',{antialias:true});
 if(!gl)throw Error('WebGL2 is required.');
 const [source,data]=await Promise.all([fetch('shoot.json').then(r=>r.json()),fetch('shoot.bin').then(r=>r.arrayBuffer())]);
 const program=gl.createProgram();
 function shader(type,src){const s=gl.createShader(type);gl.shaderSource(s,src);gl.compileShader(s);
  if(!gl.getShaderParameter(s,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(s));gl.attachShader(program,s);}
 shader(gl.VERTEX_SHADER,`#version 300 es
 layout(location=0)in vec3 pos;layout(location=1)in vec3 normal;layout(location=2)in vec2 tex;
 uniform vec3 eye;uniform float width,aspect;out vec2 uv;out vec3 n;
 void main(){vec3 right=normalize(cross(vec3(0,1,0),eye)),up=cross(eye,right);
 gl_Position=vec4(2.*dot(pos,right)/width,2.*dot(pos,up)*aspect/width,-dot(pos,eye)/160.,1.);n=normal;uv=tex;}`);
 shader(gl.FRAGMENT_SHADER,`#version 300 es
 precision highp float;in vec2 uv;in vec3 n;uniform sampler2D pigment;out vec4 color;
 void main(){vec3 base=texture(pigment,uv).rgb;float lit=max(0.,dot(normalize(n),normalize(vec3(.6,.75,.3))));color=vec4(base*(.55+.58*lit),1.);}`);
 gl.linkProgram(program);if(!gl.getProgramParameter(program,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(program));
 gl.useProgram(program);
 function buffer(target,bytes){const b=gl.createBuffer();gl.bindBuffer(target,b);gl.bufferData(target,bytes,gl.STATIC_DRAW);}
 buffer(gl.ARRAY_BUFFER,data);buffer(gl.ELEMENT_ARRAY_BUFFER,data);
 const textures=new Map();
 await Promise.all([...new Set(source.groups.map(g=>g.texture))].map(async name=>{
  const image=new Image();image.src=name;await image.decode();
  const t=gl.createTexture();gl.bindTexture(gl.TEXTURE_2D,t);gl.texImage2D(gl.TEXTURE_2D,0,gl.RGB,gl.RGB,gl.UNSIGNED_BYTE,image);gl.generateMipmap(gl.TEXTURE_2D);textures.set(name,t);
 }));
 const [x,y,z]=source.eye, elevation=Math.atan2(y,Math.hypot(x,z)),azimuth=Math.atan2(x,z);
 const uniform=name=>gl.getUniformLocation(program,name);
 function draw(){
  const dpi=Math.min(devicePixelRatio,2);canvas.width=Math.round(canvas.clientWidth*dpi);canvas.height=Math.round(canvas.clientHeight*dpi);
  gl.viewport(0,0,canvas.width,canvas.height);gl.clearColor(.14,.20,.16,1);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);gl.enable(gl.DEPTH_TEST);
  const a=azimuth+Number($('#orbit').value)*Math.PI/180;
  gl.uniform3f(uniform('eye'),Math.sin(a)*Math.cos(elevation),Math.sin(elevation),Math.cos(a)*Math.cos(elevation));
  gl.uniform1f(uniform('width'),Number($('#width').value));gl.uniform1f(uniform('aspect'),canvas.width/canvas.height);
  for(const g of source.groups){
   if(g.name.includes('seed_cone')&&!$('#cone').checked)continue;
   for(const [i,n,off] of [[0,3,0],[1,3,12],[2,2,24]]){gl.enableVertexAttribArray(i);gl.vertexAttribPointer(i,n,gl.FLOAT,false,32,g.offset+off);}
   gl.bindTexture(gl.TEXTURE_2D,textures.get(g.texture));gl.drawElements(gl.TRIANGLES,g.indices,gl.UNSIGNED_INT,g.start);
  }
  if(gl.getError()!==gl.NO_ERROR)throw Error('WebGL draw failed');
 }
 draw();$('fieldset').disabled=false;$('[role=status]').hidden=true;
 $('fieldset').addEventListener('input',draw);window.addEventListener('resize',draw);
}
start().catch(e=>{$('[role=status]').textContent=String(e);});
