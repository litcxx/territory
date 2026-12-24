#include "world.hpp"

#include <cassert>
#include <chrono>
#include <print>
#include <thread>

#include "common/protocol/messages.hpp"
#include "common/protocol/types.hpp"
#include "common/utils/handler.hpp"
#include "game.pb.h"

namespace lit::sgame {
World::World(common::ClientQueue& incoming_queue, common::ServerQueue& outgoing_queue,
             common::GameConfig config)
    : incoming_queue_{incoming_queue}, outgoing_queue_{outgoing_queue}, config_{config} {}

void World::run() {
    const double dt = 1.0 / static_cast<double>(config_.tick_rate);
    const auto step = std::chrono::duration_cast<std::chrono::steady_clock::duration>(
        std::chrono::duration<double>(dt));
    auto last = std::chrono::steady_clock::now();

    while (!common::quit.test(std::memory_order_relaxed)) {
        const auto now = std::chrono::steady_clock::now();
        last = now;

        tick(dt);

        std::this_thread::sleep_until(now + step);
    }
}

void World::tick(double) {
    ++state_.tick;

    dequeue_batch();

    for (auto& msg : incoming_msgs_) {
        process(msg);
    }

    enqueue_batch();
}

void World::dequeue_batch() {
    const std::size_t size = incoming_queue_.size_approx();
    incoming_msgs_.resize(size);

    const std::size_t n = incoming_queue_.try_dequeue_bulk(incoming_msgs_.begin(), size);
    incoming_msgs_.resize(n);
}

void World::enqueue_batch() {
    const bool result = outgoing_queue_.enqueue_bulk(outgoing_msgs_.begin(), outgoing_msgs_.size());
    assert(result);
    outgoing_msgs_.clear();
}

void World::process(common::ClientMessage& message) {
    switch (message.payload.payload_case()) {
        case ::game::ClientMessage::kPing: {
            on_ping(message);
            break;
        }
        case ::game::ClientMessage::kInput: {
            on_input(message);
            break;
        }
        default: {
        }
    }
}

void World::on_ping(common::ClientMessage& message) {
    outgoing_msgs_.push_back(common::make_pong(state_.tick, message.payload.ping().client_time_ms(),
                                               message.conn, k_nSteamNetworkingSend_Reliable));
}

void World::on_input(common::ClientMessage& message) { std::println("on input: {}", message.conn); }
}  // namespace lit::sgame
