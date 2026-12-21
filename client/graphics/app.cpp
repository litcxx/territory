#include "app.hpp"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>

#include <atomic>
#include <cassert>
#include <stdexcept>

#include "signal/handler.hpp"

namespace lit::cgraphics {
App::App() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error("Error: SDL_Init");
    }
    keys_ = SDL_GetKeyboardState(nullptr);

    window_ = SDL_CreateWindow("territory", width_, height_, SDL_WINDOW_RESIZABLE);
    if (!window_) {
        cleanup();
        throw std::runtime_error("Error: SDL_CreateWindow");
    }

    renderer_ = SDL_CreateRenderer(window_, nullptr);
    if (!renderer_) {
        cleanup();
        throw std::runtime_error("Error: SDL_CreateRenderer");
    }
}

App::~App() { cleanup(); }

void App::cleanup() noexcept {
    SDL_DestroyRenderer(renderer_);
    SDL_DestroyWindow(window_);
    SDL_Quit();
}

void App::run() {
    while (!common::quit.test(std::memory_order_relaxed)) {
        SDL_Event event{};
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT: {
                    common::quit.test_and_set(std::memory_order_relaxed);
                    break;
                }
                case SDL_EVENT_WINDOW_RESIZED: {
                    width_ = event.window.data1;
                    height_ = event.window.data2;
                    break;
                }
                default: {
                }
            }
        }

        SDL_SetRenderDrawColor(renderer_, 255, 255, 255, 255);
        SDL_RenderClear(renderer_);

        SDL_FRect rect{.x = 55.f, .y = 55.f, .w = 32.f, .h = 32.f};
        SDL_SetRenderDrawColor(renderer_, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer_, &rect);

        SDL_RenderPresent(renderer_);
    }
}
}  // namespace lit::cgraphics
