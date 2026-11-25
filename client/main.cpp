#include <print>

#include "net/session.hpp"
#include "signal/handler.hpp"

int main() {
    std::println("client");

    lit::common::set_sigaction();

    lit::net::client().run();
}
