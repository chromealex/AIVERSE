// Native oracle for modules/rigid_walker_test.fdg. Link with NEMI::physics.
// Query an unchanged pre-step scene, as a predictor does between snapshots.
#include "engine/physics/Character.h"
#include <bit>
#include <chrono>
#include <cstdio>

using namespace nemi::physics;

static void trial(int mode, int repeats) {
    Scene scene;
    CharacterParams p;
    BodyDesc floor;
    floor.motion = mode == 3 ? Motion::Kinematic : Motion::Static;
    floor.size = {30, 1, 30};
    floor.position = {0, -.5f, 0};
    if (mode == 3) {
        floor.linearVelocity = {.5f, 0, 0};
        floor.angularVelocity = {0, .25f, 0};
    }
    scene.create(floor);
    BodyDesc block;
    block.motion = mode == 2 ? Motion::Dynamic : Motion::Static;
    block.size = {3, mode == 1 ? .2f : 4.f, 1};
    block.position = {0, block.size.y * .5f, -2};
    block.sensor = mode == 4;
    if (mode == 4) p.mask |= kCategorySensor;
    if (mode == 7) p.mask = kCategoryDynamic;
    scene.create(block);
    auto self = scene.createCharacter(p, {0, 0, 0});
    if (mode == 6) scene.createCharacter(p, {0, 0, 0});
    Pushes pushes;
    uint64_t hash = 0;
    int hits = 0;
    auto start = std::chrono::steady_clock::now();
    for (int j = 0; j < repeats; ++j) {
        CharacterState s;
        hash = 14695981039346656037ull;
        hits = 0;
        auto add = [&](uint32_t x) { hash = (hash ^ x) * 1099511628211ull; };
        for (int i = 0; i < 120; ++i) {
            CharacterInput input{0, 1, 0, i == 30, i >= 60};
            if (mode == 5) sweepCharacterVelocityOriented(scene.world(), p, s, {0, 0, -4}, scene.dt(), b3Quat_identity, self);
            else if (mode == 8) stepCharacterOriented(scene.world(), p, s, input, scene.dt(), {{0, 0, 1}, 0}, false, &pushes, self);
            else stepCharacter(scene.world(), p, s, input, scene.dt(), &pushes, self);
            for (float x : {s.position.x, s.position.y, s.position.z, s.velocity.x, s.velocity.y, s.velocity.z, s.yaw, s.groundTurn})
                add(std::bit_cast<uint32_t>(x));
            add(s.grounded);
            add(s.ground);
            add(uint32_t(pushes.size()));
            hits += int(pushes.size());
            for (const Push& v : pushes) {
                add(v.body);
                for (float x : {v.point.x, v.point.y, v.point.z, v.direction.x, v.direction.y, v.direction.z, v.speed, v.maxImpulse})
                    add(std::bit_cast<uint32_t>(x));
            }
        }
    }
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - start).count();
    std::printf("%d %llu %d %lld\n", mode, (unsigned long long)hash, hits, (long long)(ns / (120 * repeats)));
}

int main(int argc, char**) {
    for (int i = 0; i <= 8; ++i) trial(i, argc > 1 ? 100 : 1);
}
