#pragma once

#include "engine/mesh/mesh.hpp"
#include "engine/mesh/mesh_buffer.hpp"
#include "engine/sampler/sampler.hpp"
#include "engine/texture/texture.hpp"

#include <memory>
#include <random>

namespace Renderer {
class AssetManager {
public:
  AssetManager(Device &device);

  void loadMesh(const std::string &path);
  void loadMeshes();

  void loadTexture(const std::string &path);
  void loadTextures();
  void createSampler(Sampler::SamplerConfig config);

  uint64_t getMeshIDFromPath(const std::string &path);
  uint64_t getTextureIDFromPath(const std::string &path);

  std::shared_ptr<Mesh> getMeshFromID(uint64_t id) { return meshes.at(id); }
  std::shared_ptr<Texture> getTextureFromID(uint64_t id) {
    return textures.at(id);
  }

  std::shared_ptr<Mesh> getMeshFromPath(std::string path) {
    if (getMeshIDFromPath(path) == 0) {
      return nullptr;
    }
    return meshes.at(getMeshIDFromPath(path));
  }

  std::shared_ptr<Texture> getTextureFromPath(std::string path) {
    if (getTextureIDFromPath(path) == 0) {
      return nullptr;
    }
    return textures.at(getTextureIDFromPath(path));
  }

private:
  uint64_t generateUniqueAssetID();

  Device &device;
  MeshBuffer meshBuffer{device};

  std::unordered_map<uint64_t, std::shared_ptr<Mesh>> meshes;
  std::unordered_map<uint64_t, std::shared_ptr<Texture>> textures;
  std::shared_ptr<Sampler> sampler;

  std::unordered_map<std::string, uint64_t> meshPathToID;
  std::unordered_map<std::string, uint64_t> texturePathToID;

  std::mt19937_64 randEngine{std::random_device{}()};
  std::uniform_int_distribution<uint64_t> randDist{1, UINT64_MAX};
};
} // namespace Renderer
