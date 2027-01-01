R"written(createBuffer 2 1 4096 {} room no yes
createBuffer 0 0 4 {1 2 3 250} bytes no no
createBuffer 1 1 8 {7 0 0 0 0 40 107 238} words yes no
createBuffer 3 0 8 {0 0 0 63 0 0 0 192} floats no no
updateBuffer #100 {9 8} 16
updateBuffer #100 {5 0 0 0 6 0 0 0} 20
updateBuffer #100 {0 0 192 63} 24
updateShared #100 {1 2} 3
updateStorage #100 {1 0 0 0} 4
copyStorage #100 #101 100 8 12
destroyBuffer #101
createCompute (kernel) (kernel) kernel 0 2 64 1 8 9 0 yes 3 0 no no
createCompute (kernel) (kernel) kernel 1 2 64 1 8 9 0 yes 3 0 no yes
createCompute (kernel) (kernel) kernel 2 0 64 1 8 19 0 yes 3 0 no no
createCompute glsl text metal text texts 2 8 4 12 9 1024 yes 7 3 yes yes
beginCompute #107
setComputeBuffer 0 #11
setComputeBuffer 1 #12
setComputeUniforms {1 0 0 0 2 0 0 0 3 0 0 0}
dispatch 640 2
endCompute
beginCompute #107
bindComputeGeometryRead 3 #14 yes
bindComputeStorageTexture 1 #16
setComputeTexture 2 #15
setComputeUniforms {0 0 128 62 0 0 128 64}
useComputeBuffers 2 #21 #22
bindComputeAccel 0 #31
bindComputeTextureTable #32
dispatchGpuIndirect #13 256
endCompute
destroyCompute #107
readBuffer #41 8
readBuffer #42 4
readBufferRangeAsync #43 64 8
readTextureAsync #44 2 3
readColorTextureAsync #45
readDepthTextureAsync #46
readTexturePixelAsync #47 5 6
readTextureDepthPixelAsync #0 7 8
captureTexture #48
captureNextFrame
beginFrame 320 200
endFrame
beginOffscreenFrame
waitIdle
waitForSubmittedGpuWork
waitForResourceIdle
endResourceRetirement 88
abandonRetirementTokenAfterIdle 88
timeGpuFrame 71
beginGpuScope 72
endGpuScope
setAsyncPipelineVariants yes
setScreenReadable yes
setDeferredShaderBuild yes
setBindingCacheEnabled yes
beginLoadingShaderWarmup 1
setGpuIcbUniformBinding yes
endLoadingShaderWarmup
createTexture 4 2 0 1 no yes no no yes 1 1 1 0 1 0 target no
createTexture 8 8 6 0 yes no no no no 1 1 1 0 1 2 blocks no
  level 32 0
  level 8 32
createTexture 16 16 2 0 no no yes yes no 5 1 12 5 1 0 cube no
updateTexture #108 1 0 2 1 {1 2 3 4 5 6 7 8} 8
updateTextureRegion #108 1 2 3 4 5 1 2 1 4 8 {1 1 1 1 2 2 2 2} no
copyStorageBufferToTexture2D #51 #108 4 2 256 512 yes 8
copyColor #0 #108
copyColorDepth #52 #53 #54 #55
createTextureView #108 1 0 1 2 3 4
createSampler 1 1 1 2 2 2 0 1000 -0.5 8 yes 4
bindTextureView 3 #111 #112
destroyTextureView #111
destroySampler #112
destroyTexture #108
setGlslPrelude #define A 1
createShader vertex fragment metal nine eleven shader 2 3 yes yes 2
createShader vertex fragment metal nine eleven shader 2 3 yes yes 2
createPipeline #113 12 0 1 1 0 yes yes yes no no no no 0 0 1 1 0 0 0 0 pipeline
  attribute 0 0 0
  attribute 5 3 8
createPipeline #113 12 1 2 2 6 no no no yes yes yes yes 1.5 -2.5 4 3 12 0 1 0 pipeline
  attribute 0 0 0
  attribute 5 3 8
warm #115 12
destroyPipeline #115
destroyShader #113
pushGpuDebugGroup group
beginPass #61 #62 0.1 0.1 0.12 0.25 yes no 0.5 yes
setViewport -1 2 300 400
setScissor 5 6 7 8
setPipeline #63
setPipelineChecked #64
setVertexBuffer #65 8589934592
setIndexBuffer #66 12
setTexture 4 #67
setUniforms 1 {0 0 128 63 0 0 0 64 0 0 64 64}
setUniforms 2 {1 0 0 0}
draw 3 6
drawIndexed 36 12 -5 7
drawIndexedCanonical 3000000000 1 -2 1
drawIndexedChecked 6 3 -1 2 yes
drawIndexedIndirect #68 40 9 20
drawIndexedGpuIndirect #69 4294967296
drawMeshTriangles 9 3 -4 {1 2} #70 71 72
endPass
popGpuDebugGroup
beginRenderTargets 2 [#73 1 2 1 0 0.5 0 0 #74 3 4] [#75 0 0 0 0 0 0 0 #0 0 0] [#76 0 5 1 0 0 0 0 #0 0 0] 0.75 yes
endPass
createBottomLevelAccel 1 #81 12 24 100 1 #82 4294967296 2 300 no 5 bottom 1000
refit #117
  with 1 #81 12 24 100 1 #82 4294967296 2 300 no 4 - 0
compact #117
createTopLevelAccel 50 2 top 2000
buildTopLevelAccel #118 2 yes #0 1 5 7 11259375 3 4 #117
destroyAccel #118
createTextureTable 1024 table
writeTextureTable #119 5 #91 #0 #92 3
destroyTextureTable #119
prepareIcb #93 #94 #95 4 9 2 {0 0 128 63 0 0 0 64 0 0 64 64}
executeIcb 201
prepareIcbVirtual 9 2 #56 #57 #58 59 62 yes yes #65 #70 71 106 107 #108 #111
executeIcb 202
prepareIcbPbr 9 2 #65 #70 71 106 107 #108 #111
executeIcb 0
finishIcb
enableGpuPassTimeline yes
enableModelGpuCounters yes
sampleModelGpuCounter 1 yes
setGpuPassLabel shadows
nativeVulkanImageBarrier #96 5 1
----
shared true storage false copy true
info 4096 3 true
fits true false false stats 1 2 3 4 5 6 7 8 9 10 11 address 68719476836
readable true false true
run true
bound true used true accel true table true indirect true
now true 50462976 117835012 false
waiting -1
words 33686018 33686018 then 0
24 bytes 3x1 format 12 frame 0
8 bytes 1x2 format 0 frame 0
0 bytes 0x0 format 2 frame 0
4 bytes 1x1 format 0 frame 0
4 bytes 1x1 format 2 frame 0
0 bytes 0x0 format 0 frame 0
4 bytes 1x1 format 0 frame 77
bytes 9 8 7 6 depth 0.625
dropped 0 never 0
Writer: 10101010110110100110110100 true facts 3 0 1 3 32 17 8192 512 0 1000 2000 3000 256 1 0 error an error
offscreen true healthy true frame 12 10 fence 22 20
dispatched true shared false ms 1.25 size 320x200
waits true false true
mark 88 is 2
times true true
time 3 1e-06 true
time 1 0.5 true
time 2 0.0 false
region true
texture 4x2 17 8 false
copies true false true
view 111 sampler 112 bound true
there is 5 2 1 1x2x3 4 5 6 true false 1099511627776
there is 0 1 0 0x0x1 1 1 1 false false 0
later -1 114 0
pipeline 116 warm 2
built 1 2 3 4 5.5 6.25 7
checked true
draws true true false true 5 6
targets true
refit true compact false
top true
accel true 3 1 2 3 4 5 6
rays 1 2 3 4 5 6 7 8 9 10 11
table true
icb 201 true
icb 202 false
icb 0 false
icb bytes 1234
timeline true counters true true
frame 4 2.5 3 1 sky 0.5 0.25, sun 1.0 2.0
frame 5 1.0 0 0 
counter 1 2 3 true
native 1 2 3 4 5 6 image 96 8 37 4 2 0 1 barrier true
)written"
