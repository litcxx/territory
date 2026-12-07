#include "gns.hpp"

#include <chrono>
#include <thread>

#include <steam/steamnetworkingsockets.h>

namespace lit::common {
gns::gns() {
    SteamDatagramErrMsg errMsg;
    if (!GameNetworkingSockets_Init(nullptr, errMsg)) {
        throw std::runtime_error(std::format("GameNetworkingSockets_Init failed.  %s", errMsg));
    }
}

gns::~gns() {
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    GameNetworkingSockets_Kill();
}

}  // namespace lit::common
