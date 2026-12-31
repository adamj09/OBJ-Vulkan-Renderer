#include "scene.hpp"

#include <cassert>

namespace Renderer {
Scene::Scene(Device &device, AssetManager &assetManager)
    : device{device}, assetManager{assetManager} {}

void Scene::createObject() {
  Object newObject = Object::createObject();
  objects.emplace(newObject.getId(), newObject);
}

} // namespace Renderer
