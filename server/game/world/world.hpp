#pragma once

#include "config/game_config.hpp"
#include "utils/types.hpp"
#include "world/game_state.hpp"

namespace lit::game {
class world {
  public:
    explicit world(common::client_queue& incoming_queue, common::server_queue& outgoing_queue,
                   common::game_config config);

    void run();

  private:
    void tick(double dt);
    void dequeue_batch();
    void enqueue_batch();
    void process(common::client_msg& client_msg);
    void on_ping(common::client_msg& client_msg);

    // SHARED DATA
    common::client_queue& incoming_queue_;
    common::server_queue& outgoing_queue_;

    common::game_config config_;
    game_state state_;

    std::vector<common::client_msg> incoming_msgs_;
    std::vector<common::server_msg> outgoing_msgs_;
};
}  // namespace lit::game
