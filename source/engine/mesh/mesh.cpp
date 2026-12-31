#include "mesh.hpp"

#include "engine/utils.hpp"

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/hash.hpp>

#include <cassert>
#include <iostream>
#include <unordered_map>

namespace std {
template <> struct hash<Renderer::Mesh::Vertex> {
  size_t operator()(Renderer::Mesh::Vertex const &vertex) const {
    size_t seed = 0;
    Renderer::hashCombine(seed, vertex.position, vertex.colour, vertex.normal,
                          vertex.texCoords);
    return seed;
  }
};
} // namespace std

namespace Renderer {
Mesh::Mesh(Device &device, const std::string &filepath, unsigned int meshId)
    : device{device}, meshId{meshId} {
  loadModel(filepath);
  createVertexBuffer();
  createIndexBuffer();
  std::cout << filepath << " vertex count: " << vertexCount << '\n';
  std::cout << filepath << " index count: " << indexCount << '\n';
}

std::unique_ptr<Mesh>
Mesh::createFromFile(Device &device, const std::string &filepath, uint64_t id) {
  return std::make_unique<Mesh>(device, filepath, id);
}

void Mesh::loadModel(const std::string &filepath) {
  tinyobj::attrib_t attrib;
  std::vector<tinyobj::shape_t> shapes;
  std::vector<tinyobj::material_t> materials;
  std::string warn, err;

  if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err,
                        filepath.c_str())) {
    throw std::runtime_error(warn + err);
  }

  vertices.clear();
  indices.clear();

  std::unordered_map<Vertex, uint32_t> uniqueVertices{};
  for (const auto &shape : shapes) {
    for (const auto &index : shape.mesh.indices) {
      Vertex vertex{};
      if (index.vertex_index >= 0) {
        vertex.position = {
            attrib.vertices[3 * index.vertex_index + 0],
            attrib.vertices[3 * index.vertex_index + 1],
            attrib.vertices[3 * index.vertex_index + 2],
        };
        vertex.colour = {
            attrib.colors[3 * index.vertex_index + 0],
            attrib.colors[3 * index.vertex_index + 1],
            attrib.colors[3 * index.vertex_index + 2],
        };
      }
      if (index.normal_index >= 0) {
        vertex.normal = {
            attrib.normals[3 * index.normal_index + 0],
            attrib.normals[3 * index.normal_index + 1],
            attrib.normals[3 * index.normal_index + 2],
        };
      }
      if (index.texcoord_index >= 0) {
        vertex.texCoords = {attrib.texcoords[2 * index.texcoord_index + 0],
                            1.0f -
                                attrib.texcoords[2 * index.texcoord_index + 1]};
      }
      if (uniqueVertices.count(vertex) == 0) {
        uniqueVertices[vertex] = static_cast<uint32_t>(vertices.size());
        vertices.push_back(vertex);
      }
      indices.push_back(uniqueVertices[vertex]);
    }
  }
}

void Mesh::createVertexBuffer() {
  vertexCount = static_cast<uint32_t>(vertices.size());
  assert(vertices.size() >= 3 && "Vertex count must be at least 3.");
  VkDeviceSize bufferSize = sizeof(Mesh::Vertex) * vertices.size();

  vertexBuffer = std::make_unique<Buffer>(
      device, vertices.size(), bufferSize,
      VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
      VK_SHARING_MODE_EXCLUSIVE, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
  vertexBuffer->writeDeviceLocalBuffer((void *)vertices.data());
}

void Mesh::createIndexBuffer() {
  indexCount = static_cast<uint32_t>(indices.size());
  hasIndexBuffer = indexCount > 0;
  if (!hasIndexBuffer)
    return;

  VkDeviceSize bufferSize = sizeof(indices[0]) * indexCount;

  indexBuffer = std::make_unique<Buffer>(
      device, indexCount, bufferSize,
      VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
      VK_SHARING_MODE_EXCLUSIVE, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
  indexBuffer->writeDeviceLocalBuffer((void *)indices.data());
}

std::vector<VkVertexInputBindingDescription>
Mesh::Vertex::getBindingDescriptions() {
  std::vector<VkVertexInputBindingDescription> bindingDescriptions(1);
  bindingDescriptions[0].binding = 0;
  bindingDescriptions[0].stride = sizeof(Vertex);
  bindingDescriptions[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

  return bindingDescriptions;
}

std::vector<VkVertexInputAttributeDescription>
Mesh::Vertex::getAttributeDescriptions() {
  std::vector<VkVertexInputAttributeDescription> attributeDescriptions(4);
  attributeDescriptions[0] = {0, 0, VK_FORMAT_R32G32B32_SFLOAT,
                              offsetof(Vertex, position)}; // Vertex position
  attributeDescriptions[1] = {1, 0, VK_FORMAT_R32G32B32_SFLOAT,
                              offsetof(Vertex, colour)}; // Vertex Colour
  attributeDescriptions[2] = {2, 0, VK_FORMAT_R32G32B32_SFLOAT,
                              offsetof(Vertex, normal)}; // Normals
  attributeDescriptions[3] = {3, 0, VK_FORMAT_R32G32_SFLOAT,
                              offsetof(Vertex, texCoords)}; // TexCoords/UV

  return attributeDescriptions;
}
} // namespace Renderer
