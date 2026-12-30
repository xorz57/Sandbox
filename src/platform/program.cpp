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

[[nodiscard]] std::optional<u32> CompileShader(u32 const type, char const* source) {
  u32 const shader{glCreateShader(type)};
  if (shader == 0) {
    return std::nullopt;
  }
  ScopeExit shader_guard{[shader] { glDeleteShader(shader); }};

  glShaderSource(shader, 1, &source, nullptr);

  glCompileShader(shader);

  i32 success{};
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (success == 0) {
    i32 info_log_length{};
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &info_log_length);
    std::string info_log(static_cast<usize>(info_log_length), '\0');
    glGetShaderInfoLog(shader, info_log_length, nullptr, info_log.data());
    if (info_log_length > 0) {
      info_log.resize(static_cast<usize>(info_log_length) - 1);
    }

    SPDLOG_ERROR("{}", info_log);
    return std::nullopt;
  }

  shader_guard.Release();

  return std::optional<u32>{shader};
}

[[nodiscard]] std::optional<u32> LinkProgram(u32 const vs_handle, u32 const fs_handle) {
  u32 const program{glCreateProgram()};
  if (program == 0) {
    return std::nullopt;
  }
  ScopeExit program_guard{[program] { glDeleteProgram(program); }};

  glAttachShader(program, vs_handle);
  glAttachShader(program, fs_handle);

  glLinkProgram(program);

  glDetachShader(program, vs_handle);
  glDetachShader(program, fs_handle);

  i32 success{};
  glGetProgramiv(program, GL_LINK_STATUS, &success);
  if (success == 0) {
    i32 info_log_length{};
    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &info_log_length);
    std::string info_log(static_cast<usize>(info_log_length), '\0');
    glGetProgramInfoLog(program, info_log_length, nullptr, info_log.data());
    if (info_log_length > 0) {
      info_log.resize(static_cast<usize>(info_log_length) - 1);
    }

    SPDLOG_ERROR("{}", info_log);
    return std::nullopt;
  }

  program_guard.Release();

  return std::optional<u32>{program};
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

std::optional<Program> Program::Create(std::filesystem::path const& vs_path, std::filesystem::path const& fs_path) {
  auto const vs_source{ReadFile(vs_path)};
  if (!vs_source) {
    return std::nullopt;
  }

  auto const fs_source{ReadFile(fs_path)};
  if (!fs_source) {
    return std::nullopt;
  }

  auto const vs_handle{CompileShader(GL_VERTEX_SHADER, vs_source->c_str())};
  if (!vs_handle) {
    return std::nullopt;
  }
  ScopeExit vs_guard{[&vs_handle] { glDeleteShader(*vs_handle); }};

  auto const fs_handle{CompileShader(GL_FRAGMENT_SHADER, fs_source->c_str())};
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

void Program::Use() const { glUseProgram(m_handle); }

void Program::SetUniform(std::string_view const name, f32 const value) const {
  glProgramUniform1f(m_handle, GetUniformLocation(name), value);
}

void Program::SetUniform(std::string_view const name, i32 const value) const {
  glProgramUniform1i(m_handle, GetUniformLocation(name), value);
}

void Program::SetUniform(std::string_view const name, u32 const value) const {
  glProgramUniform1ui(m_handle, GetUniformLocation(name), value);
}

void Program::SetUniform(std::string_view const name, glm::vec2 const& value) const {
  glProgramUniform2fv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view const name, glm::vec3 const& value) const {
  glProgramUniform3fv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view const name, glm::vec4 const& value) const {
  glProgramUniform4fv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view const name, glm::ivec2 const& value) const {
  glProgramUniform2iv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view const name, glm::ivec3 const& value) const {
  glProgramUniform3iv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view const name, glm::ivec4 const& value) const {
  glProgramUniform4iv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view const name, glm::uvec2 const& value) const {
  glProgramUniform2uiv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view const name, glm::uvec3 const& value) const {
  glProgramUniform3uiv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view const name, glm::uvec4 const& value) const {
  glProgramUniform4uiv(m_handle, GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view const name, glm::mat2 const& value) const {
  glProgramUniformMatrix2fv(m_handle, GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view const name, glm::mat3 const& value) const {
  glProgramUniformMatrix3fv(m_handle, GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}

void Program::SetUniform(std::string_view const name, glm::mat4 const& value) const {
  glProgramUniformMatrix4fv(m_handle, GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}

u32 Program::GetHandle() const { return m_handle; }

Program::Program(u32 const handle)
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
