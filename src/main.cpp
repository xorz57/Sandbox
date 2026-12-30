#include <SDL3/SDL_events.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_timer.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <spdlog/spdlog.h>

#include <cstdlib>
#include <filesystem>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

#include "camera.hpp"
#include "core/scope_exit.hpp"
#include "core/types.hpp"
#include "directional_light.hpp"
#include "mesh.hpp"
#include "mesh_data.hpp"
#include "platform/context.hpp"
#include "platform/program.hpp"
#include "platform/renderer.hpp"
#include "platform/texture.hpp"
#include "platform/window.hpp"
#include "point_light.hpp"
#include "transform.hpp"

namespace {

struct Quit final {};

struct MouseMotion final {
  f32 x;
  f32 y;
};

using Event = std::variant<std::monostate, Quit, MouseMotion>;

std::vector<Event> PollEvents() {
  std::vector<Event> events;
  SDL_Event sdl_event{};

  while (SDL_PollEvent(&sdl_event)) {
    switch (sdl_event.type) {
    case SDL_EVENT_QUIT:
      events.emplace_back(Quit{});
      break;
    case SDL_EVENT_MOUSE_MOTION:
      events.emplace_back(MouseMotion{
          .x = sdl_event.motion.x,
          .y = sdl_event.motion.y,
      });
      break;
    default:
      break;
    }
  }

  return events;
}

Event ToEvent(SDL_Event const& event) {
  switch (event.type) {
  case SDL_EVENT_QUIT:
    return Quit{};
  case SDL_EVENT_MOUSE_MOTION:
    return MouseMotion{.x = event.motion.x, .y = event.motion.y};
  default:
    return std::monostate{};
  }
}

glm::mat4 ComputeModelMatrix(Transform const& transform) {
  glm::mat4 matrix{glm::translate(glm::mat4{1.0F}, transform.position)};
  matrix *= glm::mat4_cast(glm::normalize(transform.rotation));
  return glm::scale(matrix, transform.scale);
}

glm::mat3 ComputeNormalMatrix(glm::mat4 const& model_matrix) {
  return glm::transpose(glm::inverse(glm::mat3{model_matrix}));
}

} // namespace

using platform::Context;
using platform::Program;
using platform::Renderer;
using platform::Texture;
using platform::Window;

// NOLINTNEXTLINE(readability-function-cognitive-complexity)
int main([[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) {
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
    return EXIT_FAILURE;
  }
  auto const sdl_guard{ScopeExit{[] { SDL_Quit(); }}};

  char const* base_path{SDL_GetBasePath()};
  if (base_path == nullptr) {
    return EXIT_FAILURE;
  }

  auto const assets{std::filesystem::path{base_path} / "assets"};

  auto window{Window::Create("Sandbox", 1'280, 720)};
  if (!window) {
    return EXIT_FAILURE;
  }

  auto const context{Context::Create(*window)};
  if (!context) {
    return EXIT_FAILURE;
  }

  if (!Context::SetVSyncEnabled(true)) {
    return EXIT_FAILURE;
  }

  window->Show();

  Renderer::SetMultisamplingEnabled(true);

  Renderer::SetBlendingEnabled(true);
  Renderer::SetBlendFunction(Renderer::BlendFactor::SourceAlpha, Renderer::BlendFactor::OneMinusSourceAlpha);

  auto const cube_mesh{Mesh::Create(MeshData::Cube())};
  if (!cube_mesh) {
    return EXIT_FAILURE;
  }

  auto const plane_mesh{Mesh::Create(MeshData::Plane())};
  if (!plane_mesh) {
    return EXIT_FAILURE;
  }

  auto const plane_texture{Texture::Create(assets / "textures/oak_veneer_01/diffuse.jpg")};
  if (!plane_texture) {
    return EXIT_FAILURE;
  }

  auto const cube_texture{Texture::Create(assets / "textures/metal_plate_02/diffuse.jpg")};
  if (!cube_texture) {
    return EXIT_FAILURE;
  }

  auto const lit_program{Program::Create(assets / "shaders/lit.vert.glsl", assets / "shaders/lit.frag.glsl")};
  if (!lit_program) {
    return EXIT_FAILURE;
  }

  auto const unlit_program{Program::Create(assets / "shaders/unlit.vert.glsl", assets / "shaders/unlit.frag.glsl")};
  if (!unlit_program) {
    return EXIT_FAILURE;
  }

  constexpr glm::vec3 ambient_light{0.01F, 0.01F, 0.01F};

  std::vector<PointLight> const point_lights{
      PointLight{
          .position = {2.0F, 1.0F, 2.0F},
          .range = 8.0F,
          .color = {1.0F, 1.0F, 1.0F},
          .intensity = 1.0F,
      },
      PointLight{
          .position = {-2.0F, 1.0F, -2.0F},
          .range = 8.0F,
          .color = {1.0F, 1.0F, 1.0F},
          .intensity = 1.0F,
      },
  };

  std::vector<DirectionalLight> const directional_lights{
      // DirectionalLight{
      //     .direction = {0.0F, -1.0F, 0.0F},
      //     .color = {1.0F, 1.0F, 1.0F},
      //     .intensity = 1.0F,
      // },
  };

  Camera camera{
      .position = {0.0F, 4.0F, 6.0F},
      .orientation = glm::angleAxis(glm::radians(-30.0F), glm::vec3{1.0F, 0.0F, 0.0F}),
  };

  bool running{true};

  while (running) {
    f32 const time{static_cast<f32>(SDL_GetTicks()) / SDL_MS_PER_SECOND};

    for (Event const& event : PollEvents()) {
      std::visit(
          [&running](auto const& value) {
            using T = std::decay_t<decltype(value)>;

            if constexpr (std::is_same_v<T, Quit>) {
              running = false;
            } else if constexpr (std::is_same_v<T, MouseMotion>) {
              SPDLOG_INFO("Mouse Motion: {}, {}", value.x, value.y);
            }
          },
          event);
    }

    Renderer::SetFaceCullingEnabled(true);
    Renderer::SetDepthTestingEnabled(true);
    Renderer::SetFramebufferSRGBEnabled(true);

    auto const [w, h]{window->GetSize()};

    Renderer::SetViewport(0, 0, w, h);
    Renderer::SetClearColor({0.0F, 0.0F, 0.0F, 1.0F});
    Renderer::Clear();

    f32 const aspect_ratio{static_cast<f32>(w) / static_cast<f32>(h)};

    glm::mat4 const view_matrix{camera.ComputeViewMatrix()};
    glm::mat4 const projection_matrix{camera.ComputeProjectionMatrix(aspect_ratio)};

    lit_program->Use();

    lit_program->SetUniform("u_projection_matrix", projection_matrix);
    lit_program->SetUniform("u_view_matrix", view_matrix);

    lit_program->SetUniform("u_camera_position", camera.position);

    lit_program->SetUniform("u_diffuse_texture", 0);

    lit_program->SetUniform("u_ambient_light", ambient_light);

    lit_program->SetUniform("u_point_light_count", static_cast<i32>(point_lights.size()));
    for (usize i{}; i < point_lights.size(); ++i) {
      std::string const light_uniform{"u_point_lights[" + std::to_string(i) + "]."};
      lit_program->SetUniform(light_uniform + "position", point_lights.at(i).position);
      lit_program->SetUniform(light_uniform + "color", point_lights.at(i).color);
      lit_program->SetUniform(light_uniform + "intensity", point_lights.at(i).intensity);
      lit_program->SetUniform(light_uniform + "range", point_lights.at(i).range);
    }

    lit_program->SetUniform("u_directional_light_count", static_cast<i32>(directional_lights.size()));
    for (usize i{}; i < directional_lights.size(); ++i) {
      std::string const light_uniform{"u_directional_lights[" + std::to_string(i) + "]."};
      lit_program->SetUniform(light_uniform + "direction", directional_lights.at(i).direction);
      lit_program->SetUniform(light_uniform + "color", directional_lights.at(i).color);
      lit_program->SetUniform(light_uniform + "intensity", directional_lights.at(i).intensity);
    }

    {
      constexpr Transform transform{
          .position = {},
          .rotation = {1.0F, 0.0F, 0.0F, 0.0F},
          .scale = {10.0F, 1.0F, 10.0F},
      };
      glm::mat4 const model_matrix{ComputeModelMatrix(transform)};
      lit_program->SetUniform("u_model_matrix", model_matrix);
      lit_program->SetUniform("u_normal_matrix", ComputeNormalMatrix(model_matrix));
      plane_texture->Bind(0);
      plane_mesh->Draw();
    }

    {
      Transform const transform{
          .position = {0.0F, 2.0F, 0.0F},
          .rotation = glm::angleAxis(time, glm::normalize(glm::vec3{1.0F, 1.0F, 1.0F})),
          .scale = {1.0F, 1.0F, 1.0F},
      };
      glm::mat4 const model_matrix{ComputeModelMatrix(transform)};
      lit_program->SetUniform("u_model_matrix", model_matrix);
      lit_program->SetUniform("u_normal_matrix", ComputeNormalMatrix(model_matrix));
      cube_texture->Bind(0);
      cube_mesh->Draw();
    }

    unlit_program->Use();

    unlit_program->SetUniform("u_projection_matrix", projection_matrix);
    unlit_program->SetUniform("u_view_matrix", view_matrix);

    for (usize i{}; i < point_lights.size(); ++i) {
      Transform const transform{
          .position = point_lights.at(i).position,
      };
      unlit_program->SetUniform("u_model_matrix", ComputeModelMatrix(transform));
      unlit_program->SetUniform("u_color", point_lights.at(i).color);
      cube_mesh->Draw();
    }

    Context::SwapBuffers(*window);
  }

  return EXIT_SUCCESS;
}
