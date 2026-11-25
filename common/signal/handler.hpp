#pragma once

#include <signal.h>

#include <atomic>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <stdexcept>

namespace lit::common {
inline std::atomic_flag quit;
inline void handler(int) { quit.test_and_set(std::memory_order_relaxed); }

inline void set_sigaction() {
    struct sigaction act{};
    act.sa_handler = handler;
    act.sa_flags = 0;
    sigemptyset(&act.sa_mask);

    if (sigaction(SIGINT, &act, nullptr) == -1) {
        std::perror("sigaction");
        throw std::runtime_error(strerror(errno));
    }
}
}  // namespace lit::common
