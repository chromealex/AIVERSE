# fledge-gfx — stage 13: streaming of textures and of pages in Fledge

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

Queues of uploads, levels of textures, the atlas of virtual pages, its files and the feedback of the GPU are objects of Fledge
(`stream_object.fdg`, `feedback_object.fdg`) with a memory of their own; they reach the device through `DeviceDoor`. The headers in `engine/gfx`
keep their classes for callers in C++ (`engine/gfx/fledge/{TextureStreams,PageFeedback}.cpp`).

Still C++: the threads that read files (`TextureStreams.cpp`), as Fledge code may not give them memory of C yet.

Checked: `fledge_texture_streams` (random work on queues, levels, atlas and files; hashes recorded with the C++ before) and the ten ctests of
`tests/render/{texture_*,virtual_texture_*,render_target_set}.cpp`.

Slower than the C++, to do before 6.0.0: see "Streaming" in docs/fledge/gfx.md.
