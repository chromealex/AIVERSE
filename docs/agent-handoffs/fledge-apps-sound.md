# fledge-apps, stages 88-89: sound, speech and voice of the editor

Owner: apps. Branch `claude/project-thread-cysi54`, target `6.0.0`.

- `apps/editor/fledge/sound_ops.fdg`: 9 operations `audio_*`, programs of a game that make sounds, their replies.
- `apps/editor/fledge/voice_ops.fdg`: `speech_*` and `voice_*`. C++ keeps synthesis, WAV, the voice pipeline and running programs
  (`SoundGenOps.cpp`, `SoundSpaceOps.cpp`, `SpeechOps.cpp`, `VoiceOps.cpp`).

Checks (Linux container, GCC, -O3): descriptions and schemas of all 772 operations equal those of before. Random calls on random
projects, the old server against the new one: 600 calls `audio_*`, then speech and voice with the ones of the next stage in 300 calls.
What differs: with two mistakes at once (a broken `audio.json` and a wrong parameter) another one is named first; the members of
`voice_simulate` with sound are in another order. The comparison found one mistake, fixed here: programs of `audio/providers.json` were
not seen, because a loop went over a value that was gone. Tests that pass: audio_sound_gen_mcp, audio_contact_sound_mcp,
audio_sound_space_mcp, speech_mcp, voice_mcp.

Next step: docs/agent-handoffs/fledge-apps-buildings.md.
