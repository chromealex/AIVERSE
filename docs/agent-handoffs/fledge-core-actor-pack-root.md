# Disk project roots for actor content

Base `e4c58bf278`, implementation `2bb553df9b`. Plan in `docs/fledge/core.md`, manifest `docs/features/fledge-engine.json`. Last shared progress reading 31.3% switched and 58.4% written.

## Scope and limitation

In pin `7e23e18aa9`, std/fs.read takes a path, offset and count. The lines iterator provides no binary seek, and std/zip/internal is private. No public binary handle with positional reads was available. A pack still uses path reads and can fail verification after an atomic replacement. No whole-file cache, temporary hard links or new native calls were added. The next step for replacement parity is a retained read-at source in the standard library.

A separate difference reproduced against `engine/platform/ContentReader.cpp`. Its constructor calls absolute(projectRoot).lexically_normal() before opening files. A path through an absent component followed by .. found the pack in C++ but failed with world: missing content in Fledge in both numeric modes. The disk reader now takes the current directory and cleans the path once via game_data.clean. This happens before the pack, adjacent chunks and loose files are looked up. Per-asset validation still rejects parent traversal. The injected virtual namespace is preserved. Custom actor_content.Files constructors must specify local:false for virtual names. disk() and memory() set this automatically. Windows drive and UNC strings are covered in module tests on macOS. Other-drive relative names still depend on Windows resolution. No Windows execution here.

The sole caller of pack_reader.read_current now supplies the selected entry and source directly. This avoids repeating the exact name lookup and creating a source callback. Entry failure strings are built on the error path. Chunk headers and per-entry checksums are still verified. The 32 MiB default decoded cap, 33 MiB default stored cap and separate directory limits remain in force.

## Checks

As in [the adjacent mount check](fledge-core-actor-pack-mount.md), use the fixture writer matching the available arm64 libraries and the live Pack.cpp and ContentReader.cpp. Run with a fresh relative directory under BUILD_DIR.

```sh
git show 5d8cc505a4:engine/pack/PackWriter.cpp > "$BUILD_DIR/Writer5d8.cpp"
clang++ -O1 -g0 -std=c++20 -ffp-contract=off -fno-fast-math -Wl,-dead_strip -I. -Iengine/pack \
  tests/fledge/compare/old_sums/actor_pack_root.cpp "$BUILD_DIR/Writer5d8.cpp" \
  engine/pack/Pack.cpp engine/platform/ContentReader.cpp -L"$BUILD_DIR" \
  -lnemi_pack -lnemi_fledge -lnemi_engine -lnemi_apple -framework Foundation \
  -o "$BUILD_DIR/actor_pack_root"
(cd "$BUILD_DIR" && ./actor_pack_root "lexical-$$")
python3 tools/fledge/module_tests.py actor_pack_root
```

The native run printed `inline adjacent local 0` twice, once per relative and absolute disk root. The module command passed. Focused Fledge tests passed per mode (fixed and float) with actor_pack_root 3/3, actor_pack_mount 2/2, pack_reader 3/3 and actor_content 5/5, including cache availability, size rejection and headless restore. No full module pass here.

## Timing

Made the same native fixture in a directory called p. Ran an isolated Fledge main on the build volume with `/usr/bin/time -l fledge run main.fdg`. The initial probe used a throwing main and was corrected to a plain main. Use each revision's game/actor_content and pack_reader. Set DATA to p for the relative test and its absolute path for the second test. The loop retains lengths only.

```fledge
use game/actor_content as content
use time
use process

fn main() {
	let read = content.reader(content.disk(),process.env("DATA")??"p")
	for pass in 0..4 {
		let t = time.monotonic()
		var size = 0
		for i in 0..500 {
			size += len(read("base")??"")
			size += len(read("part")??"")
			size += len(read("loose")??"")
		}
		print($"sum={size} us={(time.monotonic()-t)/1000}")
	}
}
```

A preliminary relative trial with the original entry lookup showed higher latency. After removing that lookup, ran six pairs per path, alternating order and omitting the first timed iteration per run. Every pass returned 9500 bytes. Median microseconds per 1500 reads and median whole-process peak RSS in bytes (includes the compiler) were

| Root | Before us | After us | Before RSS | After RSS |
| --- | ---: | ---: | ---: | ---: |
| Relative | 38093.5 | 35079 | 65478656 | 65216512 |
| Absolute | 37462 | 37204 | 62570496 | 62914560 |

The volume was busy. Absolute-path batches ranged from 22831 to 124657 us before and 25004 to 93943 us after. No speedup claim. The sample measures small verified reads and gives no bound on large-package RSS.
