#include "mesh.hpp"

#include <cstddef>
#include <optional>
#include <span>
#include <utility>

#include "core/types.hpp"
#include "mesh_data.hpp"
#include "platform/buffer.hpp"
#include "platform/renderer.hpp"
#include "platform/vertex_array.hpp"
#include "vertex.hpp"

using platform::Buffer;
using platform::Renderer;
using platform::VertexArray;

std::optional<Mesh> Mesh::Create(MeshData const& data) {
  std::span<Vertex const> const vertices{data.vertices};
  std::span<u32 const> const indices{data.indices};

  if (vertices.empty()) {
    return std::nullopt;
  }

  if (indices.empty()) {
    return std::nullopt;
  }

  auto vertex_buffer{Buffer::Create(std::as_bytes(vertices))};
  if (!vertex_buffer) {
    return std::nullopt;
  }

  auto index_buffer{Buffer::Create(std::as_bytes(indices))};
  if (!index_buffer) {
    return std::nullopt;
  }

  auto vertex_array{VertexArray::Create()};
  if (!vertex_array) {
    return std::nullopt;
  }

  vertex_array->SetVertexBuffer(0, *vertex_buffer, 0, static_cast<i32>(sizeof(Vertex)));
  vertex_array->SetIndexBuffer(*index_buffer);

  vertex_array->SetAttribute({
      .location = 0,
      .format = VertexArray::Attribute::Format::F32x3,
      .offset = static_cast<u32>(offsetof(Vertex, position)),
  });
  vertex_array->SetAttribute({
      .location = 1,
      .format = VertexArray::Attribute::Format::F32x3,
      .offset = static_cast<u32>(offsetof(Vertex, normal)),
  });
  vertex_array->SetAttribute({
      .location = 2,
      .format = VertexArray::Attribute::Format::F32x2,
      .offset = static_cast<u32>(offsetof(Vertex, uv)),
  });

  return std::optional<Mesh>{Mesh{
      std::move(*vertex_buffer),
      std::move(*index_buffer),
      std::move(*vertex_array),
      static_cast<i32>(indices.size()),
  }};
}

void Mesh::Draw() const {
  Renderer::DrawIndexed(m_vertex_array, Renderer::PrimitiveType::Triangles, Renderer::IndexType::U32, m_index_count);
}

Mesh::Mesh(Buffer vertex_buffer, Buffer index_buffer, VertexArray vertex_array, i32 index_count)
    : m_vertex_buffer{std::move(vertex_buffer)},
      m_index_buffer{std::move(index_buffer)},
      m_vertex_array{std::move(vertex_array)},
      m_index_count{index_count} {}
