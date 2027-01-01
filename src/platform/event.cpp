#include "platform/event.hpp"

#include <SDL3/SDL_events.h>
#include <backends/imgui_impl_sdl3.h>

namespace platform {

std::vector<Event> PollEvents() {
  std::vector<Event> events;
  SDL_Event sdl_event{};

  while (SDL_PollEvent(&sdl_event)) {
    ImGui_ImplSDL3_ProcessEvent(&sdl_event);
    switch (sdl_event.type) {
    case SDL_EVENT_QUIT:
      events.emplace_back(event::Quit{});
      break;
    case SDL_EVENT_MOUSE_MOTION:
      events.emplace_back(event::MouseMotion{
          .x = sdl_event.motion.x,
          .y = sdl_event.motion.y,
      });
      break;
    default:
      break;
    }
  }

  return events;
}

} // namespace platform
