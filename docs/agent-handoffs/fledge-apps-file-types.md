# Fledge, apps: stage 54, project files on Linux and words of documents

- `apps/editor/fledge/file_types.fdg`: the MIME type, the entry in the menu, how the menu starts a program, the list of programs that open
  a type (reading and changing) and what the state means. `apps/editor/core/FileAssoc.cpp` reads and writes the files and runs the tools of
  the desktop.
- `apps/editor/fledge/markup_words.fdg`: words in documents of the interface that no translation reaches; `tools/i18n/main.cpp` prints them.
- C++ side: `apps/editor/fledge/FileTypes.{h,cpp}`. `nemi_i18n` links `nemi_editor_fledge`.

`tests/fledge/file_types.cpp`: 20000 random programs, lists, states and documents give the digest aaf9d11dc1780188 with the C++ from before
(run outside of the tree) and with the new code. The whole run: 0.135 s before, 0.093 s now.

Not run for this stage: the full build, CTest, `nemi_i18n` on the games, Windows, macOS. The parts of Windows and macOS stay in C++: they are
calls of the system.

Next: other rules of the editor and `tools`.
