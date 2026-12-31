"""Exercise the headless timing comparison without depending on machine load."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from tools.fledge.headless_speed import build_settings, compare, differences, parse


def sample(us, ms=10, checksum="0123456789abcdef"):
    return parse(f"Result: winner=draw  1 game-s  commands=2  sim={ms} ms (100x realtime)\nChecksum: {checksum}\n",
                 f"1 {us}\n2 {us}\n", f"# tickRate 2\n2 {checksum}\n")


class Speed(unittest.TestCase):
    def test_build_settings(self):
        cache = """CMAKE_BUILD_TYPE:STRING=Release
NEMI_NUMERIC_MODE:STRING=deterministic
CMAKE_C_COMPILER:FILEPATH=cc
CMAKE_C_FLAGS_RELEASE:STRING=-O3 -DNDEBUG
CMAKE_CXX_FLAGS_RELEASE:STRING=-O3 -DNDEBUG"""
        self.assertNotEqual(build_settings(cache), build_settings(cache.replace("deterministic", "float")))
        with self.assertRaises(ValueError):
            build_settings(cache.replace("Release", "Debug"))
        with self.assertRaises(ValueError):
            build_settings(cache.replace("-O3", "-O0", 1))

    def test_c_only_release(self):
        common = """CMAKE_BUILD_TYPE:STRING=Release
NEMI_NUMERIC_MODE:STRING=deterministic
CMAKE_C_COMPILER:FILEPATH=cc
CMAKE_C_FLAGS_RELEASE:STRING=-O3 -DNDEBUG
CMAKE_OSX_ARCHITECTURES:STRING=arm64
"""
        desktop = common + """CMAKE_CXX_COMPILER:FILEPATH=c++
CMAKE_CXX_FLAGS_RELEASE:STRING=-O3 -DNDEBUG
NEMI_RELEASE_SIZE:BOOL=OFF
"""
        native = build_settings(desktop)
        only = common + "NEMI_HEADLESS_ONLY:BOOL=ON"
        standalone = build_settings(only)
        self.assertEqual(differences(native, standalone), [])
        with self.assertRaises(ValueError):
            build_settings(common)
        for old, new in (("-O3", "-O0"), ("=cc", "=other"), ("arm64", "x86_64"),
                         ("deterministic", "float")):
            self.assertTrue(differences(native, build_settings(only.replace(old, new))))
        for changed in (desktop.replace("OFF", "ON"), desktop + "CMAKE_CXX_FLAGS:STRING=-Os"):
            self.assertTrue(differences(build_settings(changed), standalone))
        self.assertEqual(differences(native, build_settings(desktop.replace("c++", "other"))),
                         ["CMAKE_CXX_COMPILER"])

    def test_order_and_warmup(self):
        calls = []

        def run(side):
            calls.append(side)
            return sample(300 if len(calls) <= 2 else 100 - side * 50)

        result = compare(run, 4)
        self.assertEqual(calls, [1, 0, 0, 1, 1, 0, 0, 1, 1, 0])
        self.assertEqual(result["speedup"]["step_us"], 2)
        self.assertEqual(result["slower"], [])

    def test_no_tradeoff(self):
        self.assertEqual(compare(lambda side: sample(100 + side, 30 - side), 4)["slower"], ["step_us"])
        self.assertEqual(compare(lambda side: sample(100 - side, 30 + side), 4)["slower"], ["loop_ms"])

    def test_differing_match(self):
        with self.assertRaises(ValueError):
            compare(lambda side: sample(100, checksum=str(side) * 16), 4)

    def test_missing_tick(self):
        with self.assertRaisesRegex(ValueError, "unordered"):
            parse("Result: winner=a  g  sim=10 ms (100x realtime)\nChecksum: 0123456789abcdef\n",
                  "1 10\n3 20\n", "# tickRate 2\n3 0123456789abcdef\n")


if __name__ == "__main__":
    unittest.main()
