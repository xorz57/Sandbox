#pragma once

#include <glm/glm.hpp>

#include <cstddef>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>

#include "core/types.hpp"

namespace platform {

class Program final {
public:
  ~Program();

  Program(Program const&) = delete;
  Program(Program&& other) noexcept;

  Program& operator=(Program const&) = delete;
  Program& operator=(Program&& other) noexcept;

  [[nodiscard]] static std::optional<Program> Create(char const* vs_source, char const* fs_source);
  [[nodiscard]] static std::optional<Program> Create(std::filesystem::path const& vs_path,
                                                     std::filesystem::path const& fs_path);

  void Use() const;

  void SetUniform(std::string_view name, f32 value) const;
  void SetUniform(std::string_view name, i32 value) const;
  void SetUniform(std::string_view name, u32 value) const;
  void SetUniform(std::string_view name, glm::vec2 const& value) const;
  void SetUniform(std::string_view name, glm::vec3 const& value) const;
  void SetUniform(std::string_view name, glm::vec4 const& value) const;
  void SetUniform(std::string_view name, glm::ivec2 const& value) const;
  void SetUniform(std::string_view name, glm::ivec3 const& value) const;
  void SetUniform(std::string_view name, glm::ivec4 const& value) const;
  void SetUniform(std::string_view name, glm::uvec2 const& value) const;
  void SetUniform(std::string_view name, glm::uvec3 const& value) const;
  void SetUniform(std::string_view name, glm::uvec4 const& value) const;
  void SetUniform(std::string_view name, glm::mat2 const& value) const;
  void SetUniform(std::string_view name, glm::mat3 const& value) const;
  void SetUniform(std::string_view name, glm::mat4 const& value) const;

  [[nodiscard]] u32 GetHandle() const;

private:
  explicit Program(u32 handle);

  [[nodiscard]] i32 GetUniformLocation(std::string_view name) const;

  void Reset();

  struct StringHash {
    using is_transparent = void;
    [[nodiscard]] std::size_t operator()(std::string_view value) const noexcept {
      return std::hash<std::string_view>{}(value);
    }
  };

  u32 m_handle;
  mutable std::unordered_map<std::string, i32, StringHash, std::equal_to<>> m_uniform_locations;
};

} // namespace platform
