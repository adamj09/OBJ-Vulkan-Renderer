#pragma once

#include "engine/buffer/buffer.hpp"
#include "glm/glm.hpp"

#include <memory>

namespace Renderer {
// Class representing a 3D model
class Mesh {
public:
  struct MeshInfo {
    uint32_t indexCount;
    uint32_t firstIndex;
    int32_t vertexOffset;
  } meshInfo;

  struct Vertex {
    glm::vec3 position{};
    glm::vec3 colour{};
    glm::vec3 normal{};
    glm::vec2 texCoords{};

    static std::vector<VkVertexInputBindingDescription>
    getBindingDescriptions();
    static std::vector<VkVertexInputAttributeDescription>
    getAttributeDescriptions();

    bool operator==(const Vertex &other) const {
      return position == other.position && colour == other.colour &&
             normal == other.normal && texCoords == other.texCoords;
    }
  };

  Mesh(Device &device, const std::string &filepath, unsigned int meshId);

  Mesh(const Mesh &) = delete;
  Mesh &operator=(const Mesh &) = delete;

  uint64_t getId() { return meshId; }
  static std::unique_ptr<Mesh>
  createFromFile(Device &device, const std::string &filepath, uint64_t id);

  VkBuffer getVertexBuffer() { return vertexBuffer->getBuffer(); }
  VkBuffer getIndexBuffer() { return indexBuffer->getBuffer(); }

  std::vector<Vertex> getVertices() { return vertices; }
  std::vector<uint32_t> getIndices() { return indices; }

  uint32_t getVertexCount() { return static_cast<uint32_t>(vertices.size()); }
  uint32_t getIndexCount() { return static_cast<uint32_t>(indices.size()); }

private:
  void loadModel(const std::string &filepath);
  void createIndexBuffer();
  void createVertexBuffer();

  Device &device;

  std::unique_ptr<Buffer> vertexBuffer;
  std::unique_ptr<Buffer> indexBuffer;

  bool hasIndexBuffer = false;

  uint32_t indexCount;
  uint32_t vertexCount;

  std::vector<Vertex> vertices{};
  std::vector<uint32_t> indices{};

  uint64_t meshId;
};
} // namespace Renderer
