// Exercise the shipping native client protocol without opening a renderer.
#include "games/voxel-sandbox/native/Project.h"
#include "games/voxel-sandbox/native/VoxelSession.h"
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <thread>

int main(int argc, char** argv) {
    if (argc != 4) return 2;
    const auto project = nemi::voxelgame::readProject([&](const std::string& path, std::string& text) {
        std::ifstream in(std::string(argv[1]) + "/" + path);
        if (!in) return false;
        text.assign(std::istreambuf_iterator<char>(in), {});
        return true;
    });
    const std::string protocol = argv[2];
    if (protocol != "udp" && protocol != "ws") return 2;
    auto link = nemi::net::connectTo(protocol + "://127.0.0.1:" + argv[3]);
    if (!link) return 3;
    nemi::voxelgame::Client client(project.rules, project.map, std::move(link));
    const auto start = nemi::net::nowMs();
    bool submitted = false;
    while (client.connected() && nemi::net::nowMs() - start < 15000) {
        client.poll(nemi::net::nowMs());
        if (!submitted && client.ready()) {
            nemi::voxelgame::Input input{};
            input.forward = 1000;
            submitted = client.submit(input);
        }
        const auto& snapshot = client.snapshot();
        if (submitted && snapshot.tick && snapshot.ack == 1 && client.receivedChunks() > 200 &&
            client.slot() == 1 && snapshot.own.slot == 1 && snapshot.own.health > 0) {
            std::printf("slot=1 ack=1 chunks=%llu\n", (unsigned long long)client.receivedChunks());
            return 0;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    std::fprintf(stderr, "ready=%d tick=%u ack=%u chunks=%llu\n", int(client.ready()),
                 client.snapshot().tick, client.snapshot().ack, (unsigned long long)client.receivedChunks());
    return 1;
}
