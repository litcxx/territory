#pragma once

#include <SDL3/SDL.h>

namespace lit::graphics {
class app {
  public:
    app();
    app(const app&) = delete;
    app& operator=(const app&) = delete;
    ~app();

    void run();

  private:
    void cleanup() noexcept;

    SDL_Window* window_{};
    SDL_Renderer* renderer_{};
    int width_{1600};
    int height_{900};
    int logW_{640};
    int logH_{320};
    const bool* keys_{};
};
}  // namespace lit::graphics
