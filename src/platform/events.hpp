#pragma once

#include <optional>
#include <variant>

namespace platform::events {

struct Quit final {};

using Event = std::variant<Quit>;

[[nodiscard]] std::optional<Event> Poll();

} // namespace platform::events
