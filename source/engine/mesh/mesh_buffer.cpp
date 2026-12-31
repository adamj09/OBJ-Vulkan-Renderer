#include "mesh_buffer.hpp"
#include <cstdint>
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>

namespace Renderer {
MeshBuffer::MeshBuffer(Device &device) : device{device} {}
MeshBuffer::~MeshBuffer() {}

// Adds all vertices and indices of the provided meshes to a vertex and index
// buffer respectively.
void MeshBuffer::uploadMeshesToBuffers(
    std::unordered_map<uint64_t, std::shared_ptr<Mesh>> &meshes) {
  // If meshes empty, return early
  if (meshes.empty()) {
    return;
  }

  uint32_t totalVertexCount = 0;
  uint32_t totalIndexCount = 0;

  // Find total vertex and index counts
  for (const auto &[key, mesh] : meshes) {
    if (mesh) {
      totalVertexCount += mesh->getVertices().size();

      if (mesh->getIndices().empty()) {
        totalIndexCount += mesh->getVertices().size();
      } else { // Otherwise, get index count usually
        totalIndexCount += mesh->getIndices().size();
      }
    }
  }

  // Skip buffer creation if no vertices
  if (totalVertexCount == 0) {
    return;
  }

  std::vector<Mesh::Vertex> totalVertices{};
  std::vector<uint32_t> totalIndices{};

  totalVertices.reserve(totalVertexCount);
  totalIndices.reserve(totalIndexCount);

  uint32_t currentVertex = 0;
  uint32_t currentIndex = 0;

  for (const auto &[key, mesh] : meshes) {
    if (!mesh) {
      continue;
    }

    uint32_t meshVertexCount =
        static_cast<uint32_t>(mesh->getVertices().size());
    if (meshVertexCount == 0) {
      continue;
    }

    uint32_t meshIndexCount;

    // Add this mesh's indices to total.
    // If mesh not indexed, generate indices, otherwise just use
    // the mesh's own indices.
    if (mesh->getIndices().empty()) {
      for (uint32_t i = 0; i < meshVertexCount; i++) {
        totalIndices.push_back(i);
      }
      meshIndexCount = meshVertexCount;
    } else {
      totalIndices.insert(totalIndices.end(), mesh->getIndices().begin(),
                          mesh->getIndices().end());
      meshIndexCount = static_cast<uint32_t>(mesh->getIndices().size());
    }

    // Add this mesh's vertices to total.
    totalVertices.insert(totalVertices.end(), mesh->getVertices().begin(),
                         mesh->getVertices().end());
    mesh->meshInfo =
        Mesh::MeshInfo{.indexCount = meshIndexCount,
                       .firstIndex = currentIndex,
                       .vertexOffset = static_cast<int32_t>(currentVertex)};

    currentVertex += meshVertexCount;
    currentIndex += meshIndexCount;
  }

  VkDeviceSize vertexBufferSize = sizeof(Mesh::Vertex) * totalVertices.size();
  vertexBuffer = std::make_unique<Buffer>(
      device, totalVertexCount, vertexBufferSize,
      VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
      VK_SHARING_MODE_EXCLUSIVE, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
  vertexBuffer->writeDeviceLocalBuffer((void *)totalVertices.data());

  VkDeviceSize indexBufferSize = sizeof(uint32_t) * totalIndices.size();
  indexBuffer = std::make_unique<Buffer>(
      device, totalIndexCount, indexBufferSize,
      VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
      VK_SHARING_MODE_EXCLUSIVE, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
  indexBuffer->writeDeviceLocalBuffer((void *)totalIndices.data());
}
} // namespace Renderer
