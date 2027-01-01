# Select standalone headless for public actor packs
Apps, claude/project-thread-85kgdi.
Implementation fec3988c8d.


Compared engine/platform/ContentReader.cpp and engine/pack/Pack.h
with game/actor_content.fdg and pack_file.fdg. AUTO now recognizes
public version 1 and 2 actor packs. The check reads only the fixed
header. Validation of the directory, chunks and payloads stays with
the runtime. Protected builds still use their platform reader.

The CMake headless_data test passed with both layouts, a non-actor
game, truncated header and unsupported flags including same-time
edits. Ran fledge_headless_actor_content.py with the deterministic
x86-64 standalone executable and native C++. Loose, single pack
and split pack each produced 16446338482562249221 at tick 20.
Each side restored the other's save. The executable was built with
the mapped lab registration, not configured from the actor fixture.
The selection test separately exercised CMake on the fixture.
Next verify project-specific actor modules with packed assets.
