# REEL · Android clip sync · 2026-12-16

Resumed claude/project-thread-y73jso after merging main into
87509f6e9a9c28a70283d95cf17423f46475100e. The result matched main 7801d63e4e.
The synthetic platform case from tests/video/video_clip_test.cpp ran on
physical ARM64 Android API 35. MediaCodec returned 60 H.264 frames and AAC
at 48 kHz. Minimum PSNR 34.0 dB. Flash at 1.000 s, click at 1.043 s,
outside the 10 ms limit. Independent FFmpeg decode found the first loud
sample at frame 50048 on both channels. The encoder c2.android.aac.encoder
reported no encoder-delay key. Built-in replays passed in both threading modes.

Plan for reel-clip-recording and reel-video-playback in 5.0. Preserve any
reported delay and account for the identified encoder when absent. Check
the MP4 audio edit and the PCM passed to the mixer. Keep Windows outstanding.
