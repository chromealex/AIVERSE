# Shared match

One map with characters and with units, buildings and terrain. Open it from the character:

    AiverseGame --project demos/shared-match

or from above, with the units under your control:

    AiverseGame --project demos/shared-match --module game --map 0

Both are the same match with the same rules. The first team has a hall, a tower, a barracks and grunts at one edge of
the map, the second one at the opposite edge. Characters and units see, block and hurt each other. The concrete boxes are colliders of the
character map: they stop characters and their shots, and units do not shoot through them.

To play over a network, start one client with `--listen` and the other with `--connect udp://HOST:27100`. The second one
may play from above and give orders to its units:

    AiverseGame --project demos/shared-match --listen
    AiverseGame --project demos/shared-match --module game --connect udp://127.0.0.1:27100

Format and limits: [game-format.md](../../docs/game-format.md), "Characters or voxels on a grid map".
