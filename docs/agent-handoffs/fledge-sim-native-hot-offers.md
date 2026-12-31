# Hot module offers and version selection

Base ad5e3064e2, implementation ab23390d92. Last coordinated
progress.py reading was 31.4% switched and 59.1% written.

## Scope

Compared NativeHotReload.cpp and NativeHotReload.h with the existing
game/native_hot image, ABI and folder checks. The new scan entry receives
trusted build facts from the host. It checks the platform before the first
host callback for each eligible file, continues after failure and retains
the last diagnostic even when later offers succeed. Empty folders have
no error. Web requires dynamic linking and mobile targets never dispatch.
The existing offer function remains a basename filter for trusted callers.

Native.cpp checks compatibility before rejecting duplicate hashes and
again when folding an edit, before the state probe. game/native_code now
does both and reports missing state and wrong payload shape separately.
The code owner operates on linked Fledge callbacks. A host revising a
candidate should touch only that detached declaration, as revision also
runs for duplicate keys. The live Lua exclusion still belongs to match_run,
which may report an active twin before checking malformed code payloads.

## Verification

A temporary C++20 probe compiled the platform gate, offerNativeCodeFolder
and NativeModules::offerCode from the original sources. It used regular
files in an isolated folder and inert module, compatibility and loader
fixtures. Desktop and opt-in dynamic Web each made three calls and
accepted one offer after two failures. Android, iPhone and ordinary Web
made no calls. The macro variants ran locally, without mobile or browser
builds. Incompatible duplicates reported compatibility before duplication.
The first probe inherited an Apple target macro and failed to compile.
Isolating the macro before selecting each variant fixed the fixture.

Fledge 7e23e18aa9 passed 22 selected tests per mode, fixed and float,
across native_hot, native_hot_abi, native_code, native_relink, native_config,
native_fallback and static_code. Tests cover callback order, diagnostics,
rejected adoption with zero probes, successful retry and replay.

Neither C++ file is marked ready. Directory enumeration, library staging
for execution, platform loading and lifetime remain host responsibilities.
No library was loaded. The new scan API awaits a trusted debug host.
