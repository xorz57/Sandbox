#include "camera.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "core/types.hpp"

namespace {

constexpr glm::vec3 world_up{0.0F, 1.0F, 0.0F};
constexpr glm::vec3 world_forward{0.0F, 0.0F, -1.0F};

} // namespace

glm::mat4 Camera::ComputeProjectionMatrix(f32 const aspect_ratio) const {
  return glm::perspective(fov, aspect_ratio, near, far);
}

glm::mat4 Camera::ComputeViewMatrix() const {
  glm::quat const normalized_orientation{glm::normalize(orientation)};
  glm::vec3 const forward{normalized_orientation * world_forward};
  glm::vec3 const up{normalized_orientation * world_up};
  return glm::lookAt(position, position + forward, up);
}
