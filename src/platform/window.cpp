#include "window.hpp"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_video.h>

#include <optional>
#include <unordered_map>
#include <utility>

#include "core/types.hpp"

namespace platform {

Window::~Window() { Reset(); }

Window::Window(Window&& other) noexcept
    : m_handle{std::exchange(other.m_handle, nullptr)} {}

Window& Window::operator=(Window&& other) noexcept {
  if (this != &other) {
    Reset();
    m_handle = std::exchange(other.m_handle, nullptr);
  }

  return *this;
}

std::optional<Window> Window::Create(char const* title, i32 const w, i32 const h) {
  std::unordered_map<SDL_GLAttr, i32> const attributes{
      {SDL_GL_CONTEXT_MAJOR_VERSION, 4},
      {SDL_GL_CONTEXT_MINOR_VERSION, 6},
      {SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE},
      {SDL_GL_DOUBLEBUFFER, 1},
      {SDL_GL_DEPTH_SIZE, 24},
      {SDL_GL_STENCIL_SIZE, 8},
      {SDL_GL_MULTISAMPLEBUFFERS, 1},
      {SDL_GL_MULTISAMPLESAMPLES, 4},
      {SDL_GL_FRAMEBUFFER_SRGB_CAPABLE, 1},
  };

  for (auto const& [key, value] : attributes) {
    if (!SDL_GL_SetAttribute(key, value)) {
      return std::nullopt;
    }
  }

  constexpr SDL_WindowFlags flags{
      SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN | SDL_WINDOW_HIGH_PIXEL_DENSITY,
  };

  SDL_Window* handle{SDL_CreateWindow(title, w, h, flags)};
  if (handle == nullptr) {
    return std::nullopt;
  }

  SDL_SetWindowPosition(handle, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);

  return std::optional<Window>{Window{handle}};
}

void Window::Show() const { SDL_ShowWindow(m_handle); }

void Window::Hide() const { SDL_HideWindow(m_handle); }

std::pair<i32, i32> Window::GetSize() const {
  i32 w{};
  i32 h{};
  SDL_GetWindowSizeInPixels(m_handle, &w, &h);

  return std::pair<i32, i32>{w, h};
}

SDL_Window* Window::GetHandle() const { return m_handle; }

Window::Window(SDL_Window* handle)
    : m_handle{handle} {}

void Window::Reset() {
  if (m_handle == nullptr) {
    return;
  }

  SDL_DestroyWindow(m_handle);
  m_handle = nullptr;
}

} // namespace platform
