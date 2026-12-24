#pragma once

#include <glm/glm.hpp>

#include "core/types.hpp"

namespace platform {

class VertexArray;

class Renderer final {
public:
  enum class PrimitiveType : u8 {
    Points,
    Lines,
    LineStrip,
    LineLoop,
    Triangles,
    TriangleStrip,
    TriangleFan,
  };

  enum class IndexType : u8 {
    U8,
    U16,
    U32,
  };

  enum class FaceCullingMode : u8 {
    Front,
    Back,
    FrontAndBack,
  };

  enum class Winding : u8 {
    Clockwise,
    CounterClockwise,
  };

  enum class BlendFactor : u8 {
    Zero,
    One,
    SourceColor,
    OneMinusSourceColor,
    DestinationColor,
    OneMinusDestinationColor,
    SourceAlpha,
    OneMinusSourceAlpha,
    DestinationAlpha,
    OneMinusDestinationAlpha,
  };

  static void SetViewport(i32 x, i32 y, i32 w, i32 h);

  static void SetClearColor(glm::vec4 const& color);

  static void SetMultisamplingEnabled(bool enabled);

  static void SetFaceCullingEnabled(bool enabled);

  static void SetFaceCullingMode(FaceCullingMode mode);

  static void SetWinding(Winding winding);

  static void SetWireframeEnabled(bool enabled);

  static void SetDepthTestingEnabled(bool enabled);

  static void SetFramebufferSRGBEnabled(bool enabled);

  static void SetBlendingEnabled(bool enabled);

  static void SetBlendFunction(BlendFactor source, BlendFactor destination);

  static void Clear();

  static void
  DrawIndexed(VertexArray const& vertex_array, PrimitiveType primitive_type, IndexType index_type, i32 index_count);
};

} // namespace platform
