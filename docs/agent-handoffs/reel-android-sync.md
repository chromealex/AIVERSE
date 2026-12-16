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

## Device and mixer checks

Plan 186d22af6152d30d490db182b8fccb0db7e2da6a. Tested implementation
af4af64fa8493016bcdbf0ea48a6362ca0e3e3ef on the merged 7801d63e4e code.
engine/video/android/VideoEncoderAndroid.cpp reads encoder-delay or uses
the measured fallback only for c2.android.aac.encoder. API 28 functions
are dynamically resolved. engine/video/VideoPlayer.cpp applies audio
edits to the PCM delivered to the game voice. The first corrected MP4 had
a synchronized click but the rolling replay lost its first click.
engine/video/ClipRecorder.cpp now keeps AAC pre-roll and uses an exact
edit for a replay cut instead of rounding to the nearest packet.

Tests in tests/video/video_clip_test.cpp and tests/video/video_player_test.cpp.
See docs/evidence/reel-android-sync.json and its paired log. The Android
standalone probe ran the platform and replay cases on a physical ARM64
API 35 phone from an API 26 NDK build. The 60-picture synthetic H.264
clip with stereo 48 kHz AAC had 34.0 dB minimum PSNR and flash, click
and mixer transient at 1.000 s. FFmpeg decoded both channels at frame
48000. The replay retained all three pulses at 0, 1 and 2 s. The Mac
targets reused unchanged Mac quick libraries and recompiled all modified
Mac objects. Both complete test binaries passed, with 34.2 dB minimum
PSNR and the mixer click at 1.000 s. Layer, numeric and twin checks passed.
No camera or microphone used. No evidence yet for other Android codecs,
Windows Media Foundation or interactive phone playback. Next verify those
platforms before closing the 5.0 roadmap items. The Mac integration gate
must include this implementation before it enters main.

## Device verification follow-up

Synced main at 726af54fc21e05459532d9407fb713147a0b5258 on the same REEL branch.
The ordinary clip test permits built-in codecs on machines without a native
encoder. Add an explicit mode requiring H.264 and AAC for clip and replay,
exercise success and fallback, and check Windows x64 Media Foundation linkage.
Keep native Windows playback unverified until the test runs on Windows.

## Strict platform checks cb682bece8efe007c27d30c08642478a6a9f18a2

tests/video/video_clip_test.cpp and docs/video.md add --require-mp4.
The standard portable test still passes with a built-in encoder. The
strict test rejects that fallback and inspects actual tracks and samples
of both the clip and its rolling replay. docs/evidence/reel-strict-mp4.json
records the three macOS runs, Windows linkage and the site check.

The Mac test translation unit was compiled against the integration build's
libraries with the same REEL sources. The negative control links a built-in
only VideoCodec.cpp ahead of the archive. Native VideoToolbox/AudioToolbox
passed 60 pictures, mixer click 1.000 s and 74 replay pictures with first
flash and click at 0.000 s. The control passed normally and failed in strict
mode as intended. No camera, microphone or personal media used.

MinGW x64 GCC 16.2 compiled and linked the seven common video sources
and both Windows codec files with -Wall -Wextra -Werror, MFPlat and ole32.
Next run the strict test on Windows with Media Foundation enabled and
repeat it on the target Android devices. No Windows execution claimed.

## Game-clock capture on Metal

Main 87dc304cd1 merged at 2ae2b5689bcf9ad1ff3fe6f5adf41bc844322900.
The standalone game client on the combined tree 64d0e210cf returned 29
or 30 of 45 requested frames at 30 Hz. No encoder drops. A pending
readback can last three game frames. The original CTest expects 44 or 45.
Keep ordinary real-time capture asynchronous. Verify the existing
clip_record and replay operations with early and late drawable acquisition.
Use only demos/video-screen in temporary projects.
