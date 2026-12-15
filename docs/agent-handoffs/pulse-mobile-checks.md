# PULSE mobile checks · 5.0.0 development

Source bb8423d1ef8f17ff620b3254a544bcddf666d389 on codex/pulse-5-investigations.
Recorded by the Studio owner on codex/pulse-map-420. Temporary harness and binaries
remain outside Git. No device installations, shipped apps, settings changes,
physical devices, on-device FPS or GPU performance evidence.

## Results

- Linked tests/pulse/recorder.cpp and tests/pulse/recovery.cpp for arm64 iOS Simulator
  and iPhoneOS with SDK 26.2, deployment target 17.0, and Android arm64-v8a with API 28
  and NDK 27.0.12077973. Compiled PlatformIOS.mm and GfxMetal.mm for both Apple targets,
  PlatformAndroid.cpp for GLES and Vulkan, and GfxVulkan.cpp for Android. The platform and
  graphics checks produced objects only. No full app link or renderer run.
- Headless iOS 26.2 Simulator ran both tests successfully, including wrap, resource
  associations, history, file publication, recovery and tagged timing routing with the
  test double. A separate recorder --emit run produced four synthetic rows. The same
  revision of analyze.py reported a single trigger on frame 3, 45 ms, zero GPU samples.
  The simulator was shut down afterwards. No Android execution because this SDK had
  no emulator system images or configured AVD.
- Compiler warnings concerned the pre-existing iOS window property atomic attribute and
  the unused static runtime link flag on two Android compile-only commands. No errors.
  Follow up with actual representative projects on physical devices and full app builds.

## Reproduce the isolated checks

Use zsh from the checkout. Set BUILD_ROOT to a fresh external build directory on
BUILD_VOLUME, NDK to the installed NDK root and SIM_UDID to an available, stopped
iPhone simulator running iOS 26.2. The commands below use the original invocation
flags. Paths are represented by variables. Compiler logs in the actual run went
to individual files on the build volume.

```zsh
set -eu
rev=bb8423d1ef8f17ff620b3254a544bcddf666d389
export CROSS="$BUILD_ROOT/mobile-bb8423d1ef"
export TMPDIR="$BUILD_ROOT/tmp" CLANG_MODULE_CACHE_PATH="$BUILD_ROOT/modules"
mkdir -p "$CROSS/src" "$CROSS/bin" "$TMPDIR" "$CLANG_MODULE_CACHE_PATH"
git archive "$rev" -- engine apps/client/ClientPulse.h apps/client/ClientPulseRecovery.h apps/client/ClientPulseRoute.h tests/pulse/recorder.cpp tests/pulse/recovery.cpp tests/AlwaysCheck.h tests/TestCheck.h libraries/include | tar -xf - -C "$CROSS/src"
git show "$rev":tools/pulse/analyze.py >"$CROSS/analyze.py"
cd "$CROSS/src"
flags=(-std=c++20 -I. -Ilibraries/include -O1 -fno-omit-frame-pointer "-ffile-prefix-map=$CROSS=.")
for sdk in iphonesimulator iphoneos; do
  target=arm64-apple-ios17.0
  prefix=iosdevice
  platform=DevicePlatformIOS
  metal=DeviceGfxMetal
  if [[ "$sdk" == iphonesimulator ]]; then
    target=arm64-apple-ios17.0-simulator
    prefix=ios
    platform=PlatformIOS
    metal=GfxMetal
  fi
  applecxx=$(xcrun --sdk "$sdk" --find clang++)
  ios=(-target "$target" -isysroot "$(xcrun --sdk "$sdk" --show-sdk-path)")
  for part in recorder recovery; do
    "$applecxx" "${flags[@]}" "${ios[@]}" "tests/pulse/$part.cpp" -o "$CROSS/bin/$prefix-$part"
  done
  "$applecxx" "${flags[@]}" "${ios[@]}" -fobjc-arc -c engine/platform/ios/PlatformIOS.mm -o "$CROSS/bin/$platform.o"
  "$applecxx" "${flags[@]}" "${ios[@]}" -fobjc-arc -c engine/gfx/metal/GfxMetal.mm -o "$CROSS/bin/$metal.o"
done
androidcxx="$NDK/toolchains/llvm/prebuilt/darwin-x86_64/bin/aarch64-linux-android28-clang++"
android=(-I"$NDK/sources/android/native_app_glue" -static-libstdc++)
for part in recorder recovery; do
  "$androidcxx" "${flags[@]}" "${android[@]}" "tests/pulse/$part.cpp" -o "$CROSS/bin/android-$part"
done
"$androidcxx" "${flags[@]}" "${android[@]}" -c engine/platform/android/PlatformAndroid.cpp -o "$CROSS/bin/PlatformAndroid.o"
"$androidcxx" "${flags[@]}" -I"$NDK/sources/android/native_app_glue" -DAIVERSE_WITH_VULKAN -DVK_USE_PLATFORM_ANDROID_KHR -c engine/platform/android/PlatformAndroid.cpp -o "$CROSS/bin/PlatformAndroidVK.o"
"$androidcxx" "${flags[@]}" "${android[@]}" -DAIVERSE_WITH_VULKAN -DVK_USE_PLATFORM_ANDROID_KHR -c engine/gfx/vulkan/GfxVulkan.cpp -o "$CROSS/bin/GfxVulkan.o"
```

The simulator recovery test uses a small constructor to set the temporary working
directory before main. Both test source files come from the specified revision unchanged.

```zsh
cd "$CROSS"
cat > check_dir.cpp <<'EOF'
#include <cstdlib>
#include <unistd.h>
__attribute__((constructor)) static void set_output() {
   const char* dir=std::getenv("PULSE_CWD");
   if (!dir || chdir(dir)!=0) _exit(70);
}
EOF
ios_sdk=$(xcrun --sdk iphonesimulator --show-sdk-path)
xcrun --sdk iphonesimulator clang++ -target arm64-apple-ios17.0-simulator -isysroot "$ios_sdk" -std=c++20 -O1 -Isrc -Isrc/libraries/include src/tests/pulse/recovery.cpp check_dir.cpp -o bin/ios-recovery-local
(
  xcrun simctl boot "$SIM_UDID"
  trap 'xcrun simctl shutdown "$SIM_UDID"' EXIT
  xcrun simctl bootstatus "$SIM_UDID"
  export SIMCTL_CHILD_PULSE_CWD="$CROSS"
  xcrun simctl spawn "$SIM_UDID" "$CROSS/bin/ios-recorder"
  xcrun simctl spawn "$SIM_UDID" "$CROSS/bin/ios-recovery-local"
  xcrun simctl spawn "$SIM_UDID" "$CROSS/bin/ios-recorder" --emit > simulator.jsonl
)
python3 -I -B analyze.py simulator.jsonl >sim-report.json
```
