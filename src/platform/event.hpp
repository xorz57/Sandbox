#pragma once

#include <variant>
#include <vector>

#include "core/types.hpp"

namespace platform::event {

struct Quit final {};

struct MouseMotion final {
  f32 x;
  f32 y;
};

} // namespace platform::event

namespace platform {

using Event = std::variant<event::Quit, event::MouseMotion>;

std::vector<Event> PollEvents();

} // namespace platform
