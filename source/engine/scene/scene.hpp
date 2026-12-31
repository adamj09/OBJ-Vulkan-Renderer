#pragma once

#include "asset_manager/asset_manager.hpp"
#include "engine/object/object.hpp"

namespace Renderer {
class Scene {
public:
  struct SceneUniform {
    glm::mat4 projection{1.f};
    glm::mat4 view{1.f};
    glm::mat4 inverseView{1.f};
  } sceneUniform;

  Scene(Device &device, AssetManager &assetManager);
  void createObject();
  // Total objects in scene, can contain copies
  Object::Map objects;

  std::vector<VkDrawIndexedIndirectCommand> drawIndexedCommands;

private:
  Device &device;
  AssetManager &assetManager;
};
} // namespace Renderer
