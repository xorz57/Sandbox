#include "renderer.hpp"

#include <glad/gl.h>

#include <utility>

#include "core/types.hpp"
#include "vertex_array.hpp"

namespace platform {

namespace {

void SetCapability(u32 capability, bool enabled) { enabled ? glEnable(capability) : glDisable(capability); }

[[nodiscard]] u32 ToGLPrimitiveType(Renderer::PrimitiveType const primitive_type) {
  switch (primitive_type) {
    using enum Renderer::PrimitiveType;
  case Points:
    return GL_POINTS;
  case Lines:
    return GL_LINES;
  case LineStrip:
    return GL_LINE_STRIP;
  case LineLoop:
    return GL_LINE_LOOP;
  case Triangles:
    return GL_TRIANGLES;
  case TriangleStrip:
    return GL_TRIANGLE_STRIP;
  case TriangleFan:
    return GL_TRIANGLE_FAN;
  }

  std::unreachable();
}

[[nodiscard]] u32 ToGLIndexType(Renderer::IndexType index_type) {
  switch (index_type) {
    using enum Renderer::IndexType;
  case U8:
    return GL_UNSIGNED_BYTE;
  case U16:
    return GL_UNSIGNED_SHORT;
  case U32:
    return GL_UNSIGNED_INT;
  }

  std::unreachable();
}

[[nodiscard]] u32 ToGLBlendFactor(Renderer::BlendFactor blend_factor) {
  switch (blend_factor) {
    using enum Renderer::BlendFactor;
  case Zero:
    return GL_ZERO;
  case One:
    return GL_ONE;
  case SourceColor:
    return GL_SRC_COLOR;
  case OneMinusSourceColor:
    return GL_ONE_MINUS_SRC_COLOR;
  case DestinationColor:
    return GL_DST_COLOR;
  case OneMinusDestinationColor:
    return GL_ONE_MINUS_DST_COLOR;
  case SourceAlpha:
    return GL_SRC_ALPHA;
  case OneMinusSourceAlpha:
    return GL_ONE_MINUS_SRC_ALPHA;
  case DestinationAlpha:
    return GL_DST_ALPHA;
  case OneMinusDestinationAlpha:
    return GL_ONE_MINUS_DST_ALPHA;
  }

  std::unreachable();
}

} // namespace

void Renderer::SetViewport(i32 x, i32 y, i32 w, i32 h) { glViewport(x, y, w, h); }

void Renderer::SetClearColor(glm::vec4 const& color) {
  // NOLINTNEXTLINE(cppcoreguidelines-pro-type-union-access)
  glClearColor(color.r, color.g, color.b, color.a);
}

void Renderer::SetMultisamplingEnabled(bool enabled) { SetCapability(GL_MULTISAMPLE, enabled); }

void Renderer::SetFaceCullingEnabled(bool enabled) { SetCapability(GL_CULL_FACE, enabled); }

void Renderer::SetFaceCullingMode(FaceCullingMode mode) {
  switch (mode) {
    using enum FaceCullingMode;
  case Front:
    glCullFace(GL_FRONT);
    return;
  case Back:
    glCullFace(GL_BACK);
    return;
  case FrontAndBack:
    glCullFace(GL_FRONT_AND_BACK);
    return;
  }
}

void Renderer::SetWinding(Winding winding) {
  switch (winding) {
    using enum Winding;
  case Clockwise:
    glFrontFace(GL_CW);
    return;
  case CounterClockwise:
    glFrontFace(GL_CCW);
    return;
  }
}

void Renderer::SetWireframeEnabled(bool enabled) { glPolygonMode(GL_FRONT_AND_BACK, enabled ? GL_LINE : GL_FILL); }

void Renderer::SetDepthTestingEnabled(bool enabled) { SetCapability(GL_DEPTH_TEST, enabled); }

void Renderer::SetFramebufferSRGBEnabled(bool enabled) { SetCapability(GL_FRAMEBUFFER_SRGB, enabled); }

void Renderer::SetBlendingEnabled(bool enabled) { SetCapability(GL_BLEND, enabled); }

void Renderer::SetBlendFunction(BlendFactor source, BlendFactor destination) {
  glBlendFunc(ToGLBlendFactor(source), ToGLBlendFactor(destination));
}

void Renderer::Clear() { glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); }

void Renderer::DrawIndexed(VertexArray const& vertex_array,
                           PrimitiveType primitive_type,
                           IndexType index_type,
                           i32 index_count) {
  auto const mode{ToGLPrimitiveType(primitive_type)};
  auto const type{ToGLIndexType(index_type)};

  vertex_array.Bind();

  glDrawElements(mode, index_count, type, nullptr);
}

} // namespace platform
