# Fledge, Studio and tools, stage 87: icons and launch screens of a build

Before: `docs/agent-handoffs/fledge-apps-plugin-files.md`.

- `tools/nemibuild/fledge/brand_files.fdg` (new) writes the icons and the launch screen of a game for all six platforms, `platforms.fdg` calls it.
  Pictures are drawn and packed on all processors.
- `apps/editor/fledge/icon_set.fdg` (new) draws the icons of a game from its pictures, says what is wrong with them and makes the previews of
  Studio; `launch_look.fdg` (new) says which logo and colour the launch screen has. Both libraries use them.
- Deleted: `tools/nemibuild/Branding.{h,cpp}`, most of `tools/branding/{Icons,Splash}.cpp` and twelve exports of the editor library.
  `BrandFiles.{h,cpp}` is only for tests.
- Reading and packing of PNG are still stb in C++ (`branding::pictureAnswer`): the C that Fledge's `image` needs is not in what `--emit-c` writes.
  With `use image` they are `_picture` and `_png` of `brand_files.fdg`.

## Checked (Linux)

- 240 random games and all platforms with the C++ before and this: same files, pixels, texts and warnings, except the case below.
  `tests/fledge/{brand_files,app_icons,launch_screens}.cpp` give the digests of the C++ before. 48 games: 3.8 s against 5.2 s; previews: 2.6 s
  against 5.8 s.
- 505 commands of `nemibuild` with stand-ins for the compilers against stage 86, 35 of them new with icons and splashes: same files, commands
  and exit codes, except: `iconutil` is run where the host is a Mac at run time (it was where the tool was compiled on one).
- Another result on purpose: with a mistake in the block `icons` the build uses the usual looks (opaque on iOS, round on Android) and not bare
  pictures. It warned and still warns.
- `icons_*` and `splash_*` of `nemi_tests`, linked by hand, pass.

Not run: the whole `nemi_tests` with this stage, real builds for any platform, macOS, Windows, Studio on the web.

Next: `FileRules.cpp` and `TextureCompress.cpp`, the content of the pack (`contentPack` in `main.cpp`).
