#include "mesh_data.hpp"

#include "core/types.hpp"

MeshData MeshData::Triangle() {
  // clang-format off
  return MeshData{
      .vertices =
          {
              // +z Front
              {.position = {-0.5F, -0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 0.0F,  0.0F}},
              {.position = { 0.5F, -0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 1.0F,  0.0F}},
              {.position = { 0.0F,  0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 0.5F,  1.0F}},
          },
      .indices = {0, 1, 2}, // +z Front
  };
  // clang-format on
}

MeshData MeshData::Quad() {
  // clang-format off
  return MeshData{
      .vertices =
          {
              // +z Front
              {.position = {-0.5F, -0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 0.0F,  0.0F}},
              {.position = { 0.5F, -0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 1.0F,  0.0F}},
              {.position = { 0.5F,  0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 1.0F,  1.0F}},
              {.position = {-0.5F,  0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 0.0F,  1.0F}},
          },
      .indices = {0, 1, 2, 2, 3, 0}, // +z Front
  };
  // clang-format on
}

MeshData MeshData::Plane() {
  constexpr u32 segments{10};
  constexpr u32 stride{segments + 1};

  MeshData plane;
  plane.vertices.reserve(static_cast<usize>(stride) * stride);
  plane.indices.reserve(static_cast<usize>(segments) * segments * 6);

  for (u32 z{}; z <= segments; ++z) {
    for (u32 x{}; x <= segments; ++x) {
      plane.vertices.push_back({
          .position = {(static_cast<f32>(x) / segments) - 0.5F, 0.0F, 0.5F - (static_cast<f32>(z) / segments)},
          .normal = {0.0F, 1.0F, 0.0F},
          .uv = {static_cast<f32>(x) / segments, static_cast<f32>(z) / segments},
      });
    }
  }

  for (u32 z{}; z < segments; ++z) {
    for (u32 x{}; x < segments; ++x) {
      u32 const tl{(z * stride) + x};
      u32 const tr{tl + 1};
      u32 const bl{tl + stride};
      u32 const br{bl + 1};
      plane.indices.insert(plane.indices.end(), {tl, tr, br, br, bl, tl});
    }
  }

  return plane;
}

MeshData MeshData::Cube() {
  MeshData cube;
  cube.vertices.reserve(24);
  cube.indices.reserve(36);

  auto const unit = [](u32 const axis) {
    return glm::vec3{axis == 0 ? 1.0F : 0.0F, axis == 1 ? 1.0F : 0.0F, axis == 2 ? 1.0F : 0.0F};
  };

  for (u32 axis{}; axis < 3; ++axis) {
    for (f32 const sign : {1.0F, -1.0F}) {
      glm::vec3 const normal{unit(axis) * sign};
      glm::vec3 const up{axis == 1 ? unit(2) * -sign : unit(1)};
      glm::vec3 const right{glm::cross(up, normal)};

      auto const base{static_cast<u32>(cube.vertices.size())};
      for (u32 y{}; y <= 1; ++y) {
        for (u32 x{}; x <= 1; ++x) {
          auto const u{static_cast<f32>(x)};
          auto const v{static_cast<f32>(y)};
          cube.vertices.push_back({
              .position = (normal * 0.5F) + (right * (u - 0.5F)) + (up * (v - 0.5F)),
              .normal = normal,
              .uv = {u, v},
          });
        }
      }

      cube.indices.insert(cube.indices.end(), {base, base + 1, base + 3, base + 3, base + 2, base});
    }
  }

  return cube;
}
