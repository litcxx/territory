#pragma once

#include <SDL3/SDL.h>

namespace lit::cgraphics {
// Class for graphics-related tasks
// Base on SDL3 library
class App {
  public:
    App();
    App(const App&) = delete;
    App& operator=(const App&) = delete;
    ~App();

    void run();

  private:
    void cleanup() noexcept;

    SDL_Window* window_{};
    SDL_Renderer* renderer_{};
    int width_{1600};
    int height_{900};
    const bool* keys_{};
};
}  // namespace lit::cgraphics
