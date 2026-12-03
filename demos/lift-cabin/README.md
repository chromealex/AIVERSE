# Lift cabin and landing doors

Choose the other floor, pause while the cabin travels and resume. The
cutaway isolates one cabin and four sliding panels. The layout and timing
come from the shared vertical circulation recipe and controller.

With Emscripten active, first build an AIVERSE client with
`aiversebuild --target web` using the Makefiles generator. Run
`bash demos/lift-cabin/build.sh <web-build>/.temp/build/web <output>`
to link the example against the client libraries. Serve the output over HTTP.
The native capture mode takes an engine asset directory and output prefix.
