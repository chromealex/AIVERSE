# AUTO for projects with generated game maps

Implementation c9a82a64fa.

Base 10ba777d43, compiler 7e23e18aa9. Last shared measurement
31.3% switched and 58.4% written.

Native Tiles.cpp calls MapGen::prepareGenerate. The standalone
battle_map.prepare_loaded calls the same map_request.prepare. Both read
game.json and use the project-relative template only when templateData
is absent. The map check now allows a generation object on a game map
and tracks an external template as another local JSON input. This
does not broaden the actor, voxel or native installer checks.

tests/tools/fledge_headless_data.py passed against the pinned checkout.
The second map covers a self-contained request and a local template.
Missing, traversing and self-referencing paths kept AUTO off. A same-time
change to an unbound script in the template failed the build check.

Compared deterministic arm64 Release C++ 257968fad3, the compatibility
host 10ba777d43 and standalone with be417af3f4. Used the two-hall fixture
with a field preset, two players, seed 7, 36 by 24, 3 seconds, zero workers.
Ran the request alone, with layout.json and with embedded templateData.
Every exported map was byte-identical across runners. Map hash was
5c60962bee7424b2 and final checksum fcd5ec00cd77ac64. All 27 pairings
of writers, readers and requests returned Replay OK. Replay bytes differed
only in the trailing build identifier. Float replay requires a matching
build and was not tested. No timing code changed in the selector.
