#pragma once

#include <glm/glm.hpp>

#include <cstddef>

#include "core/types.hpp"

struct DirectionalLight final {
  alignas(16) glm::vec3 direction{};
  alignas(16) glm::vec3 color{};
  f32 intensity{};
};

static_assert(sizeof(DirectionalLight) == 32);
static_assert(offsetof(DirectionalLight, direction) == 0);
static_assert(offsetof(DirectionalLight, color) == 16);
static_assert(offsetof(DirectionalLight, intensity) == 28);
