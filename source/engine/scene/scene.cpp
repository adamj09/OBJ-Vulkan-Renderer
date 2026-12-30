#include "scene.hpp"

#include <cassert>

namespace Renderer {
Scene::Scene() {}

void Scene::save() {}

void Scene::load() {}

void Scene::loadModels(Device &device) {
  std::shared_ptr<Renderer::Model> teapot =
      Renderer::Model::createModelFromFile(
          device, std::string(PROJECT_ROOT) + "/source/models/utah_teapot.obj");
  models[teapot->getId()] = teapot;

  std::shared_ptr<Renderer::Model> smoothVase =
      Renderer::Model::createModelFromFile(
          device, std::string(PROJECT_ROOT) + "/source/models/smooth_vase.obj");
  models[smoothVase->getId()] = smoothVase;
}

void Scene::loadTexturesWithSampler(Device &device, unsigned int samplerId) {
  assert(samplers.count(samplerId) != 0 && "No sampler with given ID exists.");

  std::shared_ptr<Renderer::Texture> swiss =
      Renderer::Texture::createTextureFromFile(
          device, std::string(PROJECT_ROOT) +
                      "/source/textures/Falensee_switzerland.jpg");
  swiss->samplerId = samplerId;
  textures[swiss->getId()] = swiss;

  std::shared_ptr<Renderer::Texture> sampleImage =
      Renderer::Texture::createTextureFromFile(
          device, std::string(PROJECT_ROOT) + "/source/textures/milkyway.jpg");
  sampleImage->samplerId = samplerId;
  textures[sampleImage->getId()] = sampleImage;
}

void Scene::createObject() {
  Object newObject = Object::createObject();
  objects.emplace(newObject.getId(), newObject);
}

void Scene::createSampler(Device &device, Sampler::SamplerConfig config) {
  std::shared_ptr<Sampler> newSampler = Sampler::createSampler(device, config);
  samplers[newSampler->getId()] = newSampler;
}
} // namespace Renderer
