#pragma once

#include <filesystem>
#include <optional>

#include "core/types.hpp"

namespace platform {

class Texture final {
public:
  enum class ColorSpace : u8 {
    SRGB,
    Linear,
  };

  ~Texture();

  Texture(Texture const&) = delete;
  Texture(Texture&& other) noexcept;

  Texture& operator=(Texture const&) = delete;
  Texture& operator=(Texture&& other) noexcept;

  [[nodiscard]] static std::optional<Texture> Create(std::filesystem::path const& path,
                                                     ColorSpace color_space = Texture::ColorSpace::SRGB);

  void Bind(u32 unit) const;

  static void Unbind(u32 unit);

  [[nodiscard]] u32 GetHandle() const;

private:
  explicit Texture(u32 handle);

  void Reset();

  u32 m_handle;
};

} // namespace platform
