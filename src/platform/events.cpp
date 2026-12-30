#include "platform/events.hpp"

#include <SDL3/SDL_events.h>

namespace platform::events {

namespace {

std::optional<Event> ToEvent(SDL_Event const& event) {
  switch (event.type) {
  case SDL_EVENT_QUIT:
    return Quit{};
  default:
    return std::nullopt;
  }
}

} // namespace

std::optional<Event> Poll() {
  SDL_Event event{};
  while (SDL_PollEvent(&event)) {
    if (std::optional<Event> converted{ToEvent(event)}) {
      return converted;
    }
  }

  return std::nullopt;
}

} // namespace platform::events
