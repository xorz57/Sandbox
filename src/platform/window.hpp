#pragma once

#include <SDL3/SDL_video.h>

#include <optional>
#include <utility>

#include "core/types.hpp"

namespace platform {

class Window final {
public:
  ~Window();

  Window(Window const&) = delete;
  Window(Window&& other) noexcept;

  Window& operator=(Window const&) = delete;
  Window& operator=(Window&& other) noexcept;

  [[nodiscard]] static std::optional<Window> Create(char const* title, i32 w, i32 h);

  void Show() const;

  void Hide() const;

  [[nodiscard]] std::pair<i32, i32> GetSize() const;

  [[nodiscard]] SDL_Window* GetHandle() const;

private:
  explicit Window(SDL_Window* handle);

  void Reset();

  SDL_Window* m_handle;
};

} // namespace platform
