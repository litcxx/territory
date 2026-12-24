#include "app.hpp"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>

#include <atomic>
#include <cassert>
#include <format>
#include <stdexcept>

#include "common/game/state/input.hpp"
#include "common/game/state/unit_body.hpp"
#include "common/game/systems/movement_system.hpp"
#include "common/protocol/messages.hpp"
#include "common/utils/handler.hpp"

namespace {
constexpr Uint64 step_ns = 1'000'000'000ULL / 120ULL;  // 120 Hz
constexpr float tile = 32.f;

template <typename... Args>
void debug_text(SDL_Renderer* renderer, float& y, std::format_string<Args...> fmt, Args&&... args) {
    std::array<char, 256> buffer;
    const auto res =
        std::format_to_n(buffer.begin(), std::ssize(buffer) - 1, fmt, std::forward<Args>(args)...);
    *res.out = '\0';
    y += 15.f;
    SDL_RenderDebugText(renderer, 0.f, y, buffer.data());
}
}  // namespace

namespace lit::cgraphics {
App::App(common::ClientQueue& outgoing_queue) : outgoing_queue_{outgoing_queue} {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error("Error: SDL_Init");
    }
    keys_ = SDL_GetKeyboardState(nullptr);

    if (!SDL_CreateWindowAndRenderer("territory", width_, height_, SDL_WINDOW_RESIZABLE, &window_,
                                     &renderer_)) {
        cleanup();
        throw std::runtime_error("Error: SDL_CreateWindowAndRenderer");
    }
    // SDL_SetRenderVSync(renderer_, 1);
}

App::~App() { cleanup(); }

void App::cleanup() noexcept {
    SDL_DestroyRenderer(renderer_);
    SDL_DestroyWindow(window_);
    SDL_Quit();
}

void App::run() {
    common::UnitBody unit{};
    std::uint32_t tick{};

    Uint64 prev_ns = SDL_GetTicksNS();
    while (!common::quit.test(std::memory_order_relaxed)) {
        // DELTA TIME
        Uint64 now_ns = SDL_GetTicksNS();
        const float dt = static_cast<float>(now_ns - prev_ns) / 1e9f;
        prev_ns = now_ns;

        // HANDLE EVENTS
        SDL_Event event{};
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                common::quit.test_and_set(std::memory_order_relaxed);
            }
        }

        // HANDLE INPUT
        common::Input input{};
        constexpr float speed = 500.f;
        if (keys_[SDL_SCANCODE_A]) {
            input.move_x -= 1;
        }
        if (keys_[SDL_SCANCODE_D]) {
            input.move_x += 1;
        }
        if (keys_[SDL_SCANCODE_W]) {
            input.move_y -= 1;
        }
        if (keys_[SDL_SCANCODE_S]) {
            input.move_y += 1;
        }
        outgoing_queue_.enqueue(common::make_input(tick, input, k_nSteamNetworkingSend_Unreliable));
        common::move_unit(unit, input, speed, dt);

        // CLEAR BACKGROUND
        SDL_SetRenderDrawColor(renderer_, 71, 71, 71, 255);
        SDL_RenderClear(renderer_);

        // DRAW PLAYER
        SDL_FRect rect{.x = unit.x, .y = unit.y, .w = tile, .h = tile};
        SDL_SetRenderDrawColor(renderer_, 145, 63, 63, 255);
        SDL_RenderFillRect(renderer_, &rect);

        // DEBUG
        float debug_y{5.f};
        SDL_SetRenderDrawColor(renderer_, 40, 170, 70, 255);
        debug_text(renderer_, debug_y, "dt: {}", dt);
        debug_text(renderer_, debug_y, "frame: {}ms", dt * 1000.f);
        debug_text(renderer_, debug_y, "x: {}", unit.x);
        debug_text(renderer_, debug_y, "y: {}", unit.y);
        debug_text(renderer_, debug_y, "speed: {}", speed);

        // SWAP BUFFERS
        SDL_RenderPresent(renderer_);

        // LIMIT FPS
        const Uint64 end_ns = SDL_GetTicksNS();
        const Uint64 remainder_ns = now_ns + step_ns - end_ns;
        if (remainder_ns > 0) {
            SDL_DelayPrecise(remainder_ns);
        }
    }
}
}  // namespace lit::cgraphics
