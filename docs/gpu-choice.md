# Which GPU a game uses

Many laptops have two GPUs: an integrated one that saves the battery and a discrete one for games. A program that
says nothing usually gets the integrated one. Nemi games ask for the discrete GPU by default.

## Setting

| Where | How |
|---|---|
| game.json | `"gpu": "low-power"`, or per platform: `"gpu": {"macos": "low-power"}` (keys `windows`, `linux`, `macos`, `web`) |
| Studio | Build window, card **Graphics card**, for the selected target |
| MCP | `gpu_preference`: `{}` reports, `{"mode": "low-power", "platform": "macos"}` saves; without `platform` for all |
| Command line | `--gpu low-power`; wins over game.json |
| Environment | `NEMI_GPU=low-power`; wins over both |

| Value | Meaning |
|---|---|
| `high-performance` | default: the discrete GPU |
| `low-power` | the integrated GPU, for quiet games that should spare the battery |
| `system` | the engine does not choose: the driver and the operating system decide |

With one GPU in the machine the setting changes nothing. Phones and tablets have one GPU and no setting.

## How each platform chooses

| Platform | Mechanism |
|---|---|
| Windows, OpenGL | The .exe exports `NvOptimusEnablement` and `AmdPowerXpressRequestHighPerformance`, which the NVIDIA and AMD drivers look for. OpenGL has no call to choose a GPU |
| Windows, Linux, Vulkan | `chooseGpu` (`engine/gfx/GpuPreference.h`): the kind of GPU, then the larger memory of two equal kinds. `NEMI_VK_DEVICE` names one and wins |
| Windows, Direct3D 11 target | `IDXGIFactory6::EnumAdapterByGpuPreference`, the default adapter before Windows 10 1803 |
| Linux, OpenGL | `DRI_PRIME=pci-<address>` (Mesa) or `__NV_PRIME_RENDER_OFFLOAD=1` (NVIDIA's driver), set before EGL starts (`engine/platform/linux/GpuOffload.h`, rules in `engine/fledge/host_rules.fdg`). Only when the boot GPU is surely an integrated one and a discrete one has a driver. Values set by the person stay |
| macOS | Metal's default device is the discrete GPU on Macs with two; `low-power` takes the integrated one from `MTLCopyAllDevices`. Apple silicon has one GPU |
| Web | `powerPreference` of the WebGL2 context and the WebGPU adapter. The browser treats it as a hint |

nemibuild passes the value for the target as CMake `NEMI_GPU_PREFERENCE`. The web page needs it before the content
is there, and the Windows .exe is linked with the exports only for `high-performance`: NVIDIA documents 0 as "ignored",
but developers report drivers that only check whether the symbol exists.

## Limits

- **Windows, OpenGL:** the exports are part of the file, so `--gpu` and `NEMI_GPU` cannot take them back. They act on
  Vulkan and Direct3D 11. To change an installed OpenGL game, use Windows Settings > System > Display > Graphics or the
  driver's panel. A profile there wins over the exports.
- **Linux, OpenGL:** `low-power` and `system` both leave the X server's GPU. NVIDIA's offload needs X.Org 1.20.7 or newer.
- The name of the GPU in use is in `DeviceInfo::name`.

References: [NVIDIA Optimus](https://docs.nvidia.com/gameworks/content/technologies/desktop/optimus.htm),
[NVIDIA PRIME render offload](https://download.nvidia.com/XFree86/Linux-x86_64/535.98/README/primerenderoffload.html),
[Metal default GPU](https://developer.apple.com/documentation/metal/getting-the-default-gpu).

Tests: CTest `gpu_preference`, `tools/mcp/test_gpu_preference_stdio.py`, `apps/studio-web/tests/buildGpu.test.mjs`.
