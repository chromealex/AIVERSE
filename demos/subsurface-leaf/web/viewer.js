const canvas = document.querySelector("canvas");
const status = document.querySelector("#status");
const controls = document.querySelector("fieldset");
const angle = document.querySelector("#angle");
const enabled = document.querySelector("#enabled");
async function start() {
    const gl = canvas.getContext("webgl2", {alpha:false});
    if (!gl) throw Error("WebGL 2 is required to display the leaf.");
    const program = gl.createProgram();
    async function shader(type, source) {
        const shader = gl.createShader(type);
        gl.shaderSource(shader, source);
        gl.compileShader(shader);
        if (!gl.getShaderParameter(shader,gl.COMPILE_STATUS)) throw Error(gl.getShaderInfoLog(shader));
        gl.attachShader(program,shader);
    }
    const response = await fetch("leaf.frag");
    if (!response.ok) throw Error("Could not load the leaf shader.");
    await shader(gl.FRAGMENT_SHADER,await response.text());
    await shader(gl.VERTEX_SHADER,`#version 300 es
    out vec2 pos;
    void main() {
        pos=vec2(float((gl_VertexID<<1)&2),float(gl_VertexID&2))*2.-1.;
        gl_Position=vec4(pos,0,1);
    }`);
    gl.linkProgram(program);
    if (!gl.getProgramParameter(program,gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(program));
    gl.useProgram(program);
    const uniform = name => gl.getUniformLocation(program, name);
    const maps = [["pigment","pigment.png"],["normals","normal.png"],["thicknessMap","thickness.png"]];
    await Promise.all(maps.map(async ([name,path],unit) => {
        const img = new Image();
        img.src=path;
        await img.decode();
        gl.activeTexture(gl.TEXTURE0+unit);
        gl.bindTexture(gl.TEXTURE_2D,gl.createTexture());
        gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,gl.RGBA,gl.UNSIGNED_BYTE,img);
        gl.generateMipmap(gl.TEXTURE_2D);
        gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE);
        gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE);
        gl.uniform1i(uniform(name),unit);
    }));
    function draw() {
        const ratio=Math.min(2,window.devicePixelRatio || 1);
        canvas.width=Math.round(canvas.clientWidth*ratio);
        canvas.height=Math.round(canvas.clientHeight*ratio);
        const fit=Math.min(canvas.width/40,canvas.height/71)*.88;
        gl.viewport(0,0,canvas.width,canvas.height);
        gl.clearColor(.145,.169,.157,1);
        gl.clear(gl.COLOR_BUFFER_BIT);
        gl.uniform2f(uniform("chartScale"),canvas.width/(80*fit),canvas.height/(142*fit));
        gl.uniform1f(uniform("angle"),Number(angle.value)*Math.PI/180);
        gl.uniform1i(uniform("enabled"),enabled.checked?1:0);
        gl.drawArrays(gl.TRIANGLES,0,3);
        document.querySelector("output").value=angle.value+"°";
    }
    controls.disabled=false;
    controls.addEventListener("input",draw);
    new ResizeObserver(draw).observe(canvas);
    draw();
    status.textContent="";
}
start().catch(e=>{status.textContent=e.message;});
