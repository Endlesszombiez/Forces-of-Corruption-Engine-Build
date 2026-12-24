#include "game/behaviors/simple_b/terrain_texture_modification_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"

TerrainTextureModificationBehaviorClass::TerrainTextureModificationBehaviorClass() = default;

TerrainTextureModificationBehaviorClass::~TerrainTextureModificationBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140624240, TerrainTextureModificationBehaviorClass);

void* TerrainTextureModificationBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140624300, TerrainTextureModificationBehaviorClass, Get_Behavior_Interface);

const char* TerrainTextureModificationBehaviorClass::Get_Name() {
    return "TerrainTextureModificationBehaviorClass";
}
REIMPL_METHOD(0x1406242f0, TerrainTextureModificationBehaviorClass, Get_Name);

void TerrainTextureModificationBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
}

void TerrainTextureModificationBehaviorClass::Reattach_To_Object(GameObjectClass* object) {
    // Not recovered yet: runs the original body (not registered).
    leaf::Paint_Object_Terrain_ZF(this, object);
}

namespace behaviors {
BehaviorClass* Create_Terrain_Texture_Modification_Behavior() {
    return new TerrainTextureModificationBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1406242a0, behaviors::Create_Terrain_Texture_Modification_Behavior);
