#include "world.hpp"

#include <cassert>
#include <chrono>
#include <thread>

#include "game.pb.h"
#include "proto/messages.hpp"
#include "signal/handler.hpp"
#include "utils/types.hpp"

namespace lit::game {

world::world(common::client_queue& incoming_queue, common::server_queue& outgoing_queue,
             common::game_config config)
    : incoming_queue_{incoming_queue}, outgoing_queue_{outgoing_queue}, config_{config} {}

void world::run() {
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

void world::tick(double) {
    ++state_.tick;

    dequeue_batch();

    for (auto& msg : incoming_msgs_) {
        process(msg);
    }

    enqueue_batch();
}

void world::dequeue_batch() {
    const std::size_t size = incoming_queue_.size_approx();
    incoming_msgs_.resize(size);

    const std::size_t n = incoming_queue_.try_dequeue_bulk(incoming_msgs_.begin(), size);
    incoming_msgs_.resize(n);
}

void world::enqueue_batch() {
    const bool result = outgoing_queue_.enqueue_bulk(outgoing_msgs_.begin(), outgoing_msgs_.size());
    assert(result);
    outgoing_msgs_.clear();
}

void world::process(common::client_msg& client_msg) {
    switch (client_msg.payload.payload_case()) {
        case ::game::ClientMessage::kPing: {
            on_ping(client_msg);
            break;
        }
        default: {
            assert(true);
        }
    }
}

void world::on_ping(common::client_msg& client_msg) {
    outgoing_msgs_.push_back(common::make_pong(client_msg.payload.ping().client_time_ms(),
                                               client_msg.conn, common::net_flag::kReliable));
}
}  // namespace lit::game
