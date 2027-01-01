# Named start callback precedence

Plan f5fd7cc0a0, implementation 6a637845b0. The static catalog cannot combine raid.lua with rules.lua. The compiler can now admit the full project using project_hooks. Like ScriptEngine.cpp, that module reads the final on_start after registration.

The old fledge_headless_catalog_auto fixture expected OFF and failed when the progression port admitted all four scripts. Confirmed both script orders against the original native runners first. In tests/tools/fledge_headless_raid.py, raid first yielded 7f47f937f4297ca7 and bcd2027f5a6e88e7. Rules first yielded bd2942a8be87d4d2 and 93ad824f29f664d2. The compiled Fledge runners matched each checksum and log. The mixed-map CTest now checks selection, the build guard and rejection of an unsupported registration. Its focused rerun passed, completing the 32 desktop tests with one rerun. No static binding or runtime dispatch change here.

Next exercise cross-replay when a nested callback installs a delayed event.
