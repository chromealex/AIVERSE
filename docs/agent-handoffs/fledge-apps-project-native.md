# Compiled project installers in headless

Implementation 2f4eef43ab.

Base dcd1a8f7bf or later (d298a10f31). 31.3% switched and 55.8% written.
Compared native/Build.cmake, the project registry, and PlanetDemoModule.h.
Program.cmake selects project_native.fdg from the existing native directory.
Direct builds use tools/fledge/build_battle.py --app headless --native FILE.
This replaces the generic project_native.fdg only in the staged package.
project_modules validates the returned ID, command, version and config.
The planet example requires a surface and PHYSIS, then removes the baseline.
There is no second PHYSIS installation. No runtime source loading.

project_native_test.fdg passed 1/1 fixed and 1/1 float in the default package
and again in a separate package prepared with stage_sources and the demo.
Flat maps succeeded in the default and failed in the demo as intended.
Unknown IDs were refused by both. Builder help and project_modules check
passed. Next run the complete planet after its Surface groups and exercise
CMake after the quiet period. No native binary was built at this stage.
