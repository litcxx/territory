#pragma once

#include "common/config/game_config.hpp"
#include "common/protocol/types.hpp"
#include "server/game/world/world_state.hpp"

namespace lit::sgame {
class World {
  public:
    explicit World(common::ClientQueue& incoming_queue, common::ServerQueue& outgoing_queue,
                   common::GameConfig config);

    void run();

  private:
    void tick(double dt);

    void dequeue_batch();
    void enqueue_batch();

    void process(common::ClientMessage& message);
    void on_ping(common::ClientMessage& message);
    void on_input(common::ClientMessage& message);

    // SHARED DATA
    common::ClientQueue& incoming_queue_;
    common::ServerQueue& outgoing_queue_;

    common::GameConfig config_;
    WorldState state_;

    std::vector<common::ClientMessage> incoming_msgs_;
    std::vector<common::ServerMessage> outgoing_msgs_;
};
}  // namespace lit::sgame
