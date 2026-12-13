#pragma once

#include <vector>

#include "core/types.hpp"
#include "vertex.hpp"

struct MeshData final {
  [[nodiscard]] static MeshData Triangle();
  [[nodiscard]] static MeshData Quad();
  [[nodiscard]] static MeshData Plane();
  [[nodiscard]] static MeshData Cube();

  std::vector<Vertex> vertices;
  std::vector<u32> indices;
};
