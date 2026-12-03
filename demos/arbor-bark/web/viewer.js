const canvas=document.querySelector('canvas'),status=document.querySelector('[role=status]');
const get=id=>document.getElementById(id);
if(navigator.language.startsWith('ru')){
  document.documentElement.lang='ru';
  document.querySelectorAll('[data-ru]').forEach(el=>{el.textContent=el.dataset.ru;});
}
async function start(){
  const gl=canvas.getContext('webgl2',{alpha:false,antialias:true});
  if(!gl)throw Error('WebGL 2 is required.');
  const settings=await (await fetch('surface.json')).json();
  const program=gl.createProgram();
  function shader(type,source){
    const sh=gl.createShader(type);gl.shaderSource(sh,'#version 300 es\nprecision highp float;\n'+source);
    gl.compileShader(sh);if(!gl.getShaderParameter(sh,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(sh));
    gl.attachShader(program,sh);
  }
  shader(gl.VERTEX_SHADER,`in vec2 uv;out vec2 chart;uniform sampler2D elevation;uniform vec2 mm;
    uniform float tilt,width,bound;void main(){chart=uv;vec2 p=(uv-.5)*mm;
    float z=(2.*textureLod(elevation,uv,0.).r-1.)*bound;
    gl_Position=vec4((cos(tilt)*p.x+sin(tilt)*z)*2./width,p.y*3.5/width,
       (sin(tilt)*p.x-cos(tilt)*z)/100.,1);}`);
  shader(gl.FRAGMENT_SHADER,`in vec2 chart;out vec4 color;uniform sampler2D albedo,normalMap;uniform float light,detail;
    void main(){vec3 n=normalize(mix(vec3(0,0,1),texture(normalMap,chart).rgb*2.-1.,detail));
    vec3 l=normalize(vec3(cos(light),sin(light),.48));
    vec3 pigment=texture(albedo,chart).rgb;
    color=vec4(pow(pow(pigment,vec3(2.2))*(.21+1.35*max(dot(l,n),0.)),vec3(1./2.2)),1);}`);
  gl.linkProgram(program);if(!gl.getProgramParameter(program,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(program));
  gl.useProgram(program);const loc=name=>gl.getUniformLocation(program,name);
  const names=[['albedo','albedo'],['normalMap','normal'],['elevation','height']];
  for(const [unit,[uniform,file]] of names.entries()){
    const img=new Image();img.src=file+'.png';await img.decode();
    gl.activeTexture(gl.TEXTURE0+unit);gl.bindTexture(gl.TEXTURE_2D,gl.createTexture());
    gl.pixelStorei(gl.UNPACK_COLORSPACE_CONVERSION_WEBGL,gl.NONE);
    gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,gl.RGBA,gl.UNSIGNED_BYTE,img);
    gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.LINEAR_MIPMAP_LINEAR);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAG_FILTER,gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE);
    gl.generateMipmap(gl.TEXTURE_2D);gl.uniform1i(loc(uniform),unit);
  }
  // One geometric interval per texel of the cropped 256-square height source.
  const side=257, vertices=new Float32Array(side*side*2), indices=new Uint32Array(256*256*6);
  for(let y=0;y<side;y++)for(let x=0;x<side;x++){const i=y*side+x;vertices[2*i]=x/256;vertices[2*i+1]=y/256;
    if(x<256&&y<256)indices.set([i,i+1,i+side,i+1,i+side+1,i+side],(y*256+x)*6);}
  gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ARRAY_BUFFER,vertices,gl.STATIC_DRAW);
  const at=gl.getAttribLocation(program,'uv');gl.enableVertexAttribArray(at);gl.vertexAttribPointer(at,2,gl.FLOAT,false,0,0);
  gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,indices,gl.STATIC_DRAW);
  gl.enable(gl.DEPTH_TEST);gl.clearColor(.11,.105,.10,1);gl.uniform2f(loc('mm'),settings.widthMm,settings.heightMm);
  function draw(){gl.uniform1f(loc('tilt'),+get('tilt').value*Math.PI/180);gl.uniform1f(loc('light'),+get('light').value*Math.PI/180);
    gl.uniform1f(loc('width'),+get('width').value);gl.uniform1f(loc('bound'),get('height').checked?settings.heightBoundMm:0);
    gl.uniform1f(loc('detail'),Number(get('normals').checked));gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);
    gl.drawElements(gl.TRIANGLES,indices.length,gl.UNSIGNED_INT,0);}
  document.querySelectorAll('input').forEach(el=>el.addEventListener('input',draw));
  document.querySelector('fieldset').disabled=false;draw();status.hidden=true;
}
start().catch(e=>{status.textContent=String(e);});
