#include "program.hpp"

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <spdlog/spdlog.h>

#include <filesystem>
#include <fstream>
#include <ios>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>

#include "core/scope_exit.hpp"
#include "core/types.hpp"

namespace platform {

namespace {

[[nodiscard]] std::optional<u32> CompileShader(u32 type, char const* source) {
  u32 const handle{glCreateShader(type)};
  if (handle == 0) {
    return std::nullopt;
  }
  ScopeExit shader_guard{[handle] { glDeleteShader(handle); }};

  glShaderSource(handle, 1, &source, nullptr);

  glCompileShader(handle);

  i32 success{};
  glGetShaderiv(handle, GL_COMPILE_STATUS, &success);
  if (success == 0) {
    i32 info_log_length{};
    glGetShaderiv(handle, GL_INFO_LOG_LENGTH, &info_log_length);
    std::string info_log(static_cast<usize>(info_log_length), '\0');
    glGetShaderInfoLog(handle, info_log_length, nullptr, info_log.data());
    if (info_log_length > 0) {
      info_log.resize(static_cast<usize>(info_log_length) - 1);
    }

    SPDLOG_ERROR("{}", info_log);
    return std::nullopt;
  }

  shader_guard.Release();

  return std::optional<u32>{handle};
}

[[nodiscard]] std::optional<u32> LinkProgram(u32 vs_handle, u32 fs_handle) {
  u32 const handle{glCreateProgram()};
  if (handle == 0) {
    return std::nullopt;
  }
  ScopeExit program_guard{[handle] { glDeleteProgram(handle); }};

  glAttachShader(handle, vs_handle);
  glAttachShader(handle, fs_handle);

  glLinkProgram(handle);

  glDetachShader(handle, vs_handle);
  glDetachShader(handle, fs_handle);

  i32 success{};
  glGetProgramiv(handle, GL_LINK_STATUS, &success);
  if (success == 0) {
    i32 info_log_length{};
    glGetProgramiv(handle, GL_INFO_LOG_LENGTH, &info_log_length);
    std::string info_log(static_cast<usize>(info_log_length), '\0');
    glGetProgramInfoLog(handle, info_log_length, nullptr, info_log.data());
    if (info_log_length > 0) {
      info_log.resize(static_cast<usize>(info_log_length) - 1);
    }

    SPDLOG_ERROR("{}", info_log);
    return std::nullopt;
  }

  program_guard.Release();

  return std::optional<u32>{handle};
}

[[nodiscard]] std::optional<std::string> ReadFile(std::filesystem::path const& path) {
  std::ifstream const file{path, std::ios::in | std::ios::binary};
  if (!file) {
    return std::nullopt;
  }

  std::stringstream buffer;
  buffer << file.rdbuf();

  return std::optional<std::string>{buffer.str()};
}

} // namespace

Program::~Program() { Reset(); }

Program::Program(Program&& other) noexcept
    : m_handle{std::exchange(other.m_handle, 0)},
      m_uniform_locations{std::move(other.m_uniform_locations)} {}

Program& Program::operator=(Program&& other) noexcept {
  if (this != &other) {
    Reset();
    m_handle = std::exchange(other.m_handle, 0);
    m_uniform_locations = std::move(other.m_uniform_locations);
  }

  return *this;
}

std::optional<Program> Program::Create(char const* vs_source, char const* fs_source) {
  auto const vs_handle{CompileShader(GL_VERTEX_SHADER, vs_source)};
  if (!vs_handle) {
    return std::nullopt;
  }
  ScopeExit vs_guard{[&vs_handle] { glDeleteShader(*vs_handle); }};

  auto const fs_handle{CompileShader(GL_FRAGMENT_SHADER, fs_source)};
  if (!fs_handle) {
    return std::nullopt;
  }
  ScopeExit fs_guard{[&fs_handle] { glDeleteShader(*fs_handle); }};

  auto const handle{LinkProgram(*vs_handle, *fs_handle)};
  if (!handle) {
    return std::nullopt;
  }

  return std::optional<Program>{Program{*handle}};
}

std::optional<Program> Program::Create(std::filesystem::path const& vs_path, std::filesystem::path const& fs_path) {
  auto const vs_source{ReadFile(vs_path)};
  if (!vs_source) {
    return std::nullopt;
  }

  auto const fs_source{ReadFile(fs_path)};
  if (!fs_source) {
    return std::nullopt;
  }

  auto program{Create(vs_source->c_str(), fs_source->c_str())};
  if (!program) {
    return std::nullopt;
  }

  return program;
}

void Program::Use() const { glUseProgram(m_handle); }

void Program::SetUniform(std::string_view name, f32 value) const {
  glProgramUniform1f(m_handle, GetUniformLocation(name), value);
}

void Program::SetUniform(std::string_view name, i32 value) const {
  glProgramUniform1i(m_handle, GetUniformLocation(name), value);
}

void Program::SetUniform(std::string_view name, u32 value) const {
  glProgramUniform1ui(m_handle, GetUniformLocation(name), value);
}

void Program::SetUniform(std::string_view name, glm::vec2 const& value) const {
  glProgramUniform2fv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view name, glm::vec3 const& value) const {
  glProgramUniform3fv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view name, glm::vec4 const& value) const {
  glProgramUniform4fv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view name, glm::ivec2 const& value) const {
  glProgramUniform2iv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view name, glm::ivec3 const& value) const {
  glProgramUniform3iv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view name, glm::ivec4 const& value) const {
  glProgramUniform4iv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view name, glm::uvec2 const& value) const {
  glProgramUniform2uiv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view name, glm::uvec3 const& value) const {
  glProgramUniform3uiv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view name, glm::uvec4 const& value) const {
  glProgramUniform4uiv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view name, glm::mat2 const& value) const {
  glProgramUniformMatrix2fv(m_handle, GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view name, glm::mat3 const& value) const {
  glProgramUniformMatrix3fv(m_handle, GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view name, glm::mat4 const& value) const {
  glProgramUniformMatrix4fv(m_handle, GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}

u32 Program::GetHandle() const { return m_handle; }

Program::Program(u32 handle)
    : m_handle{handle} {}

i32 Program::GetUniformLocation(std::string_view name) const {
  if (auto const it{m_uniform_locations.find(name)}; it != m_uniform_locations.end()) {
    return it->second;
  }

  auto const it{m_uniform_locations.emplace(std::string{name}, -1).first};
  it->second = glGetUniformLocation(m_handle, it->first.c_str());
  if (it->second == -1) {
    SPDLOG_WARN("Uniform '{}' not found", name);
  }

  return it->second;
}

void Program::Reset() {
  if (m_handle == 0) {
    return;
  }

  glDeleteProgram(m_handle);
  m_handle = 0;
}

} // namespace platform
