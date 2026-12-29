#pragma once

#include <SDL3/SDL_video.h>

#include <optional>

#include "platform/window.hpp"

namespace platform {

class Context final {
public:
  ~Context();

  Context(Context const&) = delete;
  Context(Context&& other) noexcept;

  Context& operator=(Context const&) = delete;
  Context& operator=(Context&& other) noexcept;

  [[nodiscard]] static std::optional<Context> Create(Window const& window);

  void MakeCurrent(Window const& window) const;

  [[nodiscard]] static bool SetVSyncEnabled(bool enabled);

  static void SwapBuffers(Window const& window);

  [[nodiscard]] SDL_GLContext GetHandle() const;

private:
  explicit Context(SDL_GLContext handle);

  void Reset();

  SDL_GLContext m_handle;
};

} // namespace platform
