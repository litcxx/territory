#pragma once

namespace lit::common {
class GNS {
  public:
    GNS();
    GNS(const GNS&) = delete;
    GNS& operator=(const GNS&) = delete;
    ~GNS();
};
}  // namespace lit::common
