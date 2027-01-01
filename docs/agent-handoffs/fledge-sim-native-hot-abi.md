# Native ABI descriptor policy

Base 6d5948df1b, plan 23fa8b3e32, code 4bef98dbd8. Last shared measurement was 31.4% switched and 58.6% written.

`engine/fledge/game/native_hot.fdg` follows the descriptor checks in `engine/game/NativeHotReload.cpp::loadNativeCode` and the constants in `NativeAbi.h`. A trusted host supplies its actual C++ layout and compiler identity. The export symbol stays at v1 while the table ABI is 3. `check_abi` distinguishes a missing symbol, null table, ABI mismatch, either size mismatch, toolchain, expected module id and missing create/destroy. It returns the module version unchanged. C strings end at their first NUL, while expectedId is a full string. After successful validation, a host with permission to call the factory can check the result with `check_instance`.

- `tests/fledge/modules/native_hot_abi_test.fdg` passed 3/3 in both modes. `native_hot_test.fdg` passed 4/4 in each. Initial check caught u32 in a return type and a duplicated helper. Stored fields retain u32, results widen to long. Ran the two suites separately because Fledge accepts one test entry per command.
- `python3 -B tests/tools/fledge_native_hot_abi.py` and the same command with `--float` compiled the actual checks extracted from the C++ source with NativeAbi.h and inert static tables. The ABI symbol and all 4,096 combinations matched per mode on macOS, including exact refusal reasons, factory call count and the unsigned maximum module version.

No external library was loaded. The platform gate, OS symbol lookup, compiler macros, ownership and destruction remain native. No new runtime path invokes the policy yet. Neither C++ file is marked Ready. A future host integration can forward trusted descriptor snapshots before invoking the existing factory on supported hosts. No whole-project build ran.
