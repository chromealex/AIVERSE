#include "GameClient.h"

#include <cstdlib>
#include <stdexcept>

namespace aiverse::client {

std::shared_ptr<RemoteMatch> GameClient::joinCity(Json&, Json&) {
    if (const char* address = std::getenv("AIVERSE_CITY"); address && *address)
        throw std::runtime_error("AIVERSE_CITY requires the city-client engine module");
    return {};
}

} // namespace aiverse::client
