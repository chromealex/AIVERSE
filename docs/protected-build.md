# Protected build

Opt-in protection that raises the cost of unpacking a shipped AIVERSE game and copying it. It is a build
option: the engine stays neutral, ordinary and Debug builds are unchanged, and nothing is enabled by default.

**Honest scope.** Anything that runs on a player's device can, with enough effort, be read. Protection makes the
cheap attacks fail — generic and AI-assisted unpackers, a bare copy of the game folder — and makes the expensive
ones expensive. Game logic and economy that must not be cheated belong on a server (the engine's authority
servers), not here.

## Settings — `game.json` "protection"

| Field | Default | Meaning |
|---|---|---|
| `encryptAssets` | `false` | Turns protection on for Release builds. |
| `keySource` | `"derived"` | `"derived"`: offline key hidden in the binary. `"server"`: online key from your key server. |
| `keyServer` | — | Key server URL for `"server"`: `https://…` (plain `http://` only for `localhost` / `127.0.0.1`). |
| `offlineAfterActivation` | `true` | `"server"`: keep the activation on the device so later launches work offline. `false`: every launch asks the server. |
| `stripSymbols` | `true` | While protected: hidden symbol visibility and stripped symbol tables. |

Edit them in Studio (Build panel → **Protection** card: mode, symbol strip, key server, with a description of
what each mode does and costs), through MCP `set_manifest {path: "protection"}`, or by hand. A one-off
protected build without changing `game.json`: `aiversebuild --protect` / MCP `build_start {protect: true}`.

Release only: a Debug build of a protected project is built unprotected (MARKUP, LivePatch and the Agent
Bridge keep working); an explicit `--protect` with Debug is an error.

## Modes

| Studio mode | Fields | What it does | Result | Cost |
|---|---|---|---|---|
| Off | `encryptAssets: false` | Ordinary build. | Any `.rpak` tool unpacks the content. | — |
| Basic · offline key | `encryptAssets: true`, `keySource: "derived"` | Every packed file is AEAD-encrypted (XChaCha20-Poly1305), decrypted in memory on read. A fresh key per build, compiled in scrambled. | Generic unpackers get nothing; tampered files are rejected. The key can be recovered from the binary by a determined reverse engineer. | +16 bytes per file; works offline; all platforms. |
| Strengthened · online key | `keySource: "server"`, `keyServer` | Content encrypted; the key is not in the game. First launch on a device activates with your key server. | A copied build does not start without your server; leaked builds can be revoked. Neither the binary nor the server data alone opens the content. | Internet on first launch per device; you run a key server; not for Web yet. |

## How it works

**Pack encryption** (`engine/pack/PackCrypto`, Stage 1). Each blob's stored payload is sealed with
XChaCha20-Poly1305; the nonce is derived from the build's content hash and the blob's location, so builds stay
byte-reproducible and the pack holds no key or salt. The table of contents stays readable (paths, not bytes).

**Offline key** (`engine/pack/ProtectedKey`, Stage 2). `aiversebuild` draws a random key K per build, seals the
pack and passes a scrambled copy to the native build (`AIVERSE_PROTECTED_KEY`); `protectedBuildKey()` restores it.

**Symbols** (Stage 3). `AIVERSE_PROTECT_STRIP`: `-fvisibility=hidden` and a stripped symbol table (ELF `-s`,
Mach-O `-x`, Web `-g0`). JNI entry points are `JNIEXPORT`, so Android libraries still load.

**Online key — split key** (Stage 4). The build draws K, a build secret S and a 16-byte build id. Only S
(scrambled), the build id, an 8-byte key check `kcv = BLAKE2b("aiverse-protect-kcv-v1" | K)[0..8]` and the key
server URL go into the binary (`AIVERSE_PROTECT_SERVER_URL`, `_BUILD_ID`, `_KCV`, `_CACHE`). The build writes a
**grant** for the server to `<out>/protected-keys/<id>-<version>-<build>-<build id prefix>.json` — outside every
target folder, so it is never uploaded with the game:

    wrapped = K xor BLAKE2b-256(key = S, "aiverse-protect-grant-v1" | build id | nonce)

Before the first pack is mounted (`platform::protectedContentKey()`; `ContentReader` reads the result through `pack::activatedContentKey()`)
the game uses a grant cached on the device (`<userDataDir>/protected/<build id>.grant`, if allowed), otherwise
asks the server over the platform HTTP stack (no redirects, reply ≤ 4 KiB, 15 s timeout), unwraps K with S and
checks the kcv. On failure the pack mounts without a key, every read fails, and
`platform::protectionStatus().error` explains it (the client shows it instead of "game.json not found").

### Key server protocol

    POST <keyServer>
    Content-Type: application/json
    {"schema":1,"build":"<32 hex>","game":"<game id>"}

    200 {"schema":1,"build":"<32 hex>","nonce":"<48 hex>","wrapped":"<64 hex>"}
    4xx/5xx  activation refused (the game shows "key server refused activation (HTTP n)")

`tools/protected_build/key_server.py --grants <Builds>/protected-keys [--revoke <build id>]` is the reference
implementation (local testing, and the protocol a production server follows). A production server should add
HTTPS, licence or store-receipt checks, rate limits and logging; it never needs S, and its grants alone do not
open the content.

## Not yet

- Online key for Web (the loader would have to activate before the module starts); Web builds with
  `keySource: "server"` stop with an error — use Basic for Web.
- Table-of-contents encryption (file names are visible), executable self-check and signature, anti-debug,
  LLVM control-flow obfuscation of marked native modules.
