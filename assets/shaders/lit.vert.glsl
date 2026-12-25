#version 460 core

layout (location = 0) in vec3 a_position;
layout (location = 1) in vec3 a_normal;
layout (location = 2) in vec2 a_uv;

uniform mat4 u_projection_matrix;
uniform mat4 u_view_matrix;
uniform mat4 u_model_matrix;

uniform mat3 u_normal_matrix;

out vec3 v_world_position;
out vec3 v_world_normal;
out vec2 v_uv;

void main() {
  const vec4 world_position = u_model_matrix * vec4(a_position, 1.0);
  v_world_position = world_position.xyz;
  v_world_normal = u_normal_matrix * a_normal;
  v_uv = a_uv;
  gl_Position = u_projection_matrix * u_view_matrix * world_position;
}
