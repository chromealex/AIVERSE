# fledge-apps, stage 32: the sounds of a game in a build

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-atlas-package.md, target `6.0.0`.

`apps/editor/fledge/audio_bank.fdg` (`AudioBank.h`) has the rules of tools/audiopack: the codecs of a profile and what "build" of
audio.json changes, the codec, quality and channels of each file that the bank names, names of the new files, the bank with these names
and the report. The C++ that is left reads files, decodes, resamples and runs the Vorbis coder (libvorbis).
`game_data.indented` writes a document over several lines without going back to C++.

Old and new code on random banks with small real files, 3 seeds, 50070 checks (settings, errors, encoded files, bank, report) and
300000 sizes: 0 differences. A whole conversion takes the same time (19.4 s and 19.3 s for the three runs). The rules alone for a bank of
500 sounds: 0.57 ms before, 0.63 ms now, once in a build.

Checks: tests/fledge/editor_audio_bank.cpp (built by hand) and `fledge test` of the module pass. Not run on this commit: the full build
and nemibuild on a game.

Next step: other rules of tools/nemibuild and operations of the editor.
