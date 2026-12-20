#pragma once

#include <cstddef>
#include <optional>
#include <span>

#include "core/types.hpp"

namespace platform {

class Buffer final {
public:
  ~Buffer();

  Buffer(Buffer const&) = delete;
  Buffer(Buffer&& other) noexcept;

  Buffer& operator=(Buffer const&) = delete;
  Buffer& operator=(Buffer&& other) noexcept;

  [[nodiscard]] static std::optional<Buffer> Create(std::span<std::byte const> data);

  template <typename T>
  [[nodiscard]] static std::optional<Buffer> Create(std::span<T const> data) {
    return Create(std::as_bytes(data));
  }

  [[nodiscard]] usize GetSize() const;

  [[nodiscard]] u32 GetHandle() const;

private:
  Buffer(u32 handle, usize size);

  void Reset();

  u32 m_handle;
  usize m_size;
};

} // namespace platform
