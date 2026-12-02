import loadEngine from './engine.js';
const $ = selector => document.querySelector(selector);
async function start() {
  const engine = await loadEngine();
  const canvas = $('canvas'), gl = canvas.getContext('webgl2', {antialias:true});
  if (!gl) throw Error('This viewer requires WebGL2.');
  const program = gl.createProgram();
  function shader(type, source) {
    const item = gl.createShader(type);
    gl.shaderSource(item, source); gl.compileShader(item);
    if (!gl.getShaderParameter(item, gl.COMPILE_STATUS)) throw Error(gl.getShaderInfoLog(item));
    gl.attachShader(program, item);
  }
  shader(gl.VERTEX_SHADER, `#version 300 es
    layout(location=0) in vec2 lattice;
    uniform vec2 origin; uniform float spacing, aspect;
    out float height;
    void main() {
      vec2 p=origin+lattice*spacing;
      height=1.5*sin(p.x*.22)+1.2*cos(p.y*.18)+.6*sin(dot(p,vec2(.48,.31)));
      vec2 v=vec2(dot(p,vec2(.92,-.39)),dot(p,vec2(.39,.92)));
      gl_Position=vec4(v.x/(36.*aspect),(height*.86-v.y*.52)/36.,(-v.y*.86-height*.52)/65.,1.);
    }`);
  shader(gl.FRAGMENT_SHADER, `#version 300 es
    precision highp float; in float height; uniform vec3 tint; out vec4 color;
    void main(){color=vec4(tint*(.84+.045*height),1.);}`);
  gl.linkProgram(program);
  if (!gl.getProgramParameter(program,gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(program));
  gl.useProgram(program);
  const loc = name => gl.getUniformLocation(program, name);
  const uniforms = Object.fromEntries(['origin','spacing','aspect','tint'].map(n=>[n,loc(n)]));
  function buffer(type, data) {
    const b=gl.createBuffer(); gl.bindBuffer(type,b); gl.bufferData(type,data,gl.STATIC_DRAW); return b;
  }
  const lattice = new Uint16Array(engine.HEAPU32.buffer,engine._lattice(),2*engine._vertexCount());
  buffer(gl.ARRAY_BUFFER,lattice); gl.enableVertexAttribArray(0); gl.vertexAttribPointer(0,2,gl.UNSIGNED_SHORT,false,0,0);
  const variants = Array.from({length:5}, (_,i)=>{
    const count=engine._indexCount(i), start=engine._indices(i)/4;
    const mesh=engine.HEAPU32.subarray(start,start+count), lines=[];
    for (let j=0;j<count;j+=3) lines.push(mesh[j],mesh[j+1],mesh[j+1],mesh[j+2],mesh[j+2],mesh[j]);
    return {faces:buffer(gl.ELEMENT_ARRAY_BUFFER,mesh),edges:buffer(gl.ELEMENT_ARRAY_BUFFER,new Uint32Array(lines)),count};
  });
  const colors=[[.88,.75,.47],[.63,.71,.45],[.42,.60,.45],[.32,.49,.42]];
  function render() {
    const x=Number($('#east').value), z=Number($('#north').value), levels=Number($('#count').value);
    const scale=Math.min(devicePixelRatio,2);
    canvas.width=Math.round(canvas.clientWidth*scale); canvas.height=Math.round(canvas.clientHeight*scale);
    gl.viewport(0,0,canvas.width,canvas.height); gl.clearColor(.11,.17,.15,1); gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);
    gl.enable(gl.DEPTH_TEST);gl.uniform1f(uniforms.aspect,canvas.width/canvas.height);
    engine._moveCamera(Math.round(x*100),Math.round(z*100),levels);
    let triangles=0;
    for (let i=0;i<levels;i++) {
      const v=variants[engine._topology(i)];
      gl.uniform2f(uniforms.origin,engine._levelX(i)/100,engine._levelZ(i)/100);
      gl.uniform1f(uniforms.spacing,engine._spacing(i)/100);gl.uniform3fv(uniforms.tint,colors[i]);
      gl.enable(gl.POLYGON_OFFSET_FILL);gl.polygonOffset(1,1);
      gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,v.faces);gl.drawElements(gl.TRIANGLES,v.count,gl.UNSIGNED_INT,0);
      gl.disable(gl.POLYGON_OFFSET_FILL); triangles+=v.count/3;
      if ($('#wire').checked) {
        gl.uniform3f(uniforms.tint,.17,.24,.20);gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,v.edges);
        gl.drawElements(gl.LINES,2*v.count,gl.UNSIGNED_INT,0);
      }
    }
    $('#metrics').textContent=`Observer (${x}, ${z}) m · ${levels} rings · ${triangles.toLocaleString('en')} triangles · spacing 0.25–${engine._spacing(levels-1)/100} m`;
    if(gl.getError()!==gl.NO_ERROR)throw Error('WebGL draw failed');
  }
  $('fieldset').addEventListener('input',render);window.addEventListener('resize',render);
  render();$('fieldset').disabled=false;$('[role=status]').hidden=true;
}
start().catch(e=>{document.querySelector('[role=status]').textContent=String(e);});
