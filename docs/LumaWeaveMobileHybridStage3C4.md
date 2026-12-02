# Stage 3C.4

cd24a1e26cb581a41c39ca3de4103e2da95cbe75 adds CPU spatial radiance provider interface with grid-local double position, normal, outgoing direction, roughness and geometry revision. Ordered providers return finite nonnegative linear HDR and confidence; packing premultiplies confidence, not receiver BRDF. Provider priority is caller-defined. No GPU provider implementation, material lookup, DDGI or PBR shader integration yet. No builds/tests or main merge. Next: GPU radiance query ABI and probe provider.

# Stage 3C.4

Commit 2cda057e3dcc00732f0116822fba94acfbf8e6ad adds double-buffered immutable GPU page/sample storage snapshots through Metal/Vulkan RHI. Samples are packed two signed INT16 per uint32. Budget includes retained active and replacement snapshot. Explicit markUse before encoding and markSubmitted after submission cover uploads and consumers, including partial allocation failure. Zero fence quarantines until idle. Host validates page references and supplies packed payload; no partial uploads, pool exporter, shader binding or native host integration yet. No builds/tests or main merge.
