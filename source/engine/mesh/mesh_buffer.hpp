#pragma once
#include "mesh.hpp"

namespace Renderer {
class MeshBuffer {
public:
  MeshBuffer(Device &device);
  ~MeshBuffer();
  void uploadMeshesToBuffers(
      std::unordered_map<uint64_t, std::shared_ptr<Mesh>> &meshes);

private:
  Device &device;

  std::unique_ptr<Buffer> vertexBuffer;
  std::unique_ptr<Buffer> indexBuffer;

  uint32_t totalVertices = 0;
  uint32_t totalIndices = 0;
};
} // namespace Renderer
