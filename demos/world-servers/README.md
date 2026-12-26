# One world, four servers

Four world servers of the engine (`engine/net/shard`) run in one page and keep one square with people together. A fifth
runs the same square alone; the page compares both after every tick. Stop a server and it loses everything but its
journal. How it works: [docs/distributed-world.md](../../docs/distributed-world.md).

    demos/world-servers/build.sh EMSCRIPTEN_CMAKE_BUILD OUT
    node demos/world-servers/check.cjs http://localhost:PORT/ FRAMES
