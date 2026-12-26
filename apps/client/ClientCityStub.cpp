#include "GameClient.h"

#include <cstdlib>
#include <stdexcept>

namespace nemi::client {

std::shared_ptr<RemoteMatch> GameClient::joinCity(Json&, Json&) {
    if (const char* address = std::getenv("NEMI_CITY"); address && *address)
        throw std::runtime_error("NEMI_CITY requires the city-client engine module");
    return {};
}

} // namespace nemi::client
