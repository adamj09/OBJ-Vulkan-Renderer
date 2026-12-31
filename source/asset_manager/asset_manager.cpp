#include "asset_manager.hpp"
#include "engine/mesh/mesh.hpp"

#include <glm/fwd.hpp>
#include <iostream>
#include <memory>

namespace Renderer {
void AssetManager::loadMeshes() {
  loadMesh(std::string(PROJECT_ROOT) + "/source/models/utah_teapot.obj");
  loadMesh(std::string(PROJECT_ROOT) + "/source/models/smooth_vase.obj");

  meshBuffer.uploadMeshesToBuffers(meshes);
}

void AssetManager::loadTextures() {
  loadTexture(std::string(PROJECT_ROOT) +
              "/source/textures/Falensee_switzerland.jpg");
  loadTexture(std::string(PROJECT_ROOT) + "/source/textures/milkyway.jpg");
}

void AssetManager::loadMesh(const std::string &path) {
  if (meshPathToID.contains(path)) {
    std::cerr << "Warning: mesh already loaded, skipping: " << path << "\n";
    return;
  }
  std::shared_ptr<Renderer::Mesh> mesh =
      Renderer::Mesh::createFromFile(device, path, generateUniqueAssetID());

  meshPathToID.emplace(path, mesh->getId());
  meshes.emplace(mesh->getId(), mesh);
}

void AssetManager::loadTexture(const std::string &path) {
  if (texturePathToID.contains(path)) {
    std::cerr << "Warning: texture already loaded, skipping: " << path << "\n";
    return;
  }
  std::shared_ptr<Renderer::Texture> texture =
      Renderer::Texture::createTextureFromFile(device, path,
                                               generateUniqueAssetID());
  texture->samplerId = sampler->getId();

  texturePathToID.emplace(path, texture->getId());
  textures.emplace(texture->getId(), texture);
}

void AssetManager::createSampler(Sampler::SamplerConfig config) {
  sampler = Sampler::createSampler(device, config);
}

uint64_t AssetManager::getMeshIDFromPath(const std::string &path) {
  if (meshPathToID.contains(path)) {
    return meshPathToID.at(path);
  }
  std::cerr << "Warning: mesh not found: " << path << "\n";
  return 0;
}

uint64_t AssetManager::getTextureIDFromPath(const std::string &path) {
  if (texturePathToID.contains(path)) {
    return texturePathToID.at(path);
  }
  std::cerr << "Warning: texture not found: " << path << "\n";
  return 0;
}

uint64_t AssetManager::generateUniqueAssetID() {
  uint64_t id;

  do {
    id = randDist(randEngine);
  } while (meshes.contains(id) || textures.contains(id));

  return id;
}
} // namespace Renderer
