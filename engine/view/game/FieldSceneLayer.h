// GameScene::fields element without GameFieldView.h (build memory: GameView.h holds GameFieldView
// through Indirect<T> and only needs this value type for GameScene).
#pragma once
#include <cstdint>

namespace aiverse::game {
// One field layer set as the view sees it (GameScene::fields): values of all layers, row-major per layer.
struct FieldSceneLayer {
    int field = 0;
    int w = 0, h = 0, res = 1, layers = 1;
    const int32_t* v = nullptr;
    uint32_t version = 0;
};
}  // namespace aiverse::game
