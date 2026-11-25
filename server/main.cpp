#include <print>

#include "net/server.hpp"
#include "signal/handler.hpp"

int main() {
    std::println("server");

    lit::common::set_sigaction();

    lit::net::server().run();
}
