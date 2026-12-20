#pragma once

#include <concepts>
#include <type_traits>
#include <utility>

template <typename F>
  requires std::invocable<F&> && std::is_nothrow_move_constructible_v<F>
class [[nodiscard]] ScopeExit {
public:
  explicit ScopeExit(F f) noexcept
      : m_f{std::move(f)} {}

  ~ScopeExit() noexcept {
    if (m_active) {
      m_f();
    }
  }

  ScopeExit(ScopeExit const&) = delete;
  ScopeExit(ScopeExit&&) = delete;

  ScopeExit& operator=(ScopeExit const&) = delete;
  ScopeExit& operator=(ScopeExit&&) = delete;

  void Release() noexcept { m_active = false; }

private:
  F m_f;
  bool m_active{true};
};
