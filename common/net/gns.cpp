#include "common/net/gns.hpp"

#include <steam/steamnetworkingsockets.h>

#include <chrono>
#include <thread>

namespace lit::common {
GNS::GNS() {
    SteamDatagramErrMsg error;
    if (!GameNetworkingSockets_Init(nullptr, error)) {
        throw std::runtime_error(std::format("GameNetworkingSockets_Init failed.  %s", error));
    }
}

GNS::~GNS() {
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    GameNetworkingSockets_Kill();
}

}  // namespace lit::common
