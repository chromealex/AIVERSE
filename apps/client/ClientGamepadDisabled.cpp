#include "GameClient.h"

namespace nemi::client {

void GameClient::updateGamepad(float) {
    padPanX_ = padPanY_ = 0;
}
void GameClient::runPadAction(const ClientGamepad::Action&) {}
void GameClient::drawGamepadCursor() {}

} // namespace nemi::client
