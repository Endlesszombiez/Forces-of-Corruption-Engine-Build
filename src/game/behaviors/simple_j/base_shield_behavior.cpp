#include "game/simulation/frame_synchronizer.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include <array>
#include <algorithm>
#include "game/foundation/string_case.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/behaviors/simple_j/base_shield_behavior.hpp"

#include "game/gameobject/behavior_data.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"

namespace {

// Byte-offset access to game objects and their sub-objects, whose types are
// not recovered yet.
template <class T>
T& shield_field(void* base, std::uintptr_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}

// The owner's shield record at owner+0x1c8 (null until allocated).
std::uint8_t* shield_record(GameObjectClass* object) {
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    return *reinterpret_cast<std::uint8_t**>(bytes + 0x1c8);
}

}  // namespace

// Shared refresh of the owner's mesh-shield items (0x14056ad00). `self` is
// not read by the original. For each entry of the owner's list (0x1402648b0,
// count 0x14012d6d0, entries 0x14012d6f0) whose type chain (virtual slot 4,
// linked at +8) contains 0x140a12540, every item of the entry (array at +0xf0,
// count at +0xf8, 16-byte records with the item at +8) is compared by name
// (virtual slot 6, case-insensitive _stricmp) with the string pointer stored at
// 0x140a43b00, and matching items are set through 0x14014d4a0. Only the first
// matching type-chain entry is processed.
void refresh_shield_meshes(void* self, GameObjectClass* object) {
    (void)self;
    if (object == nullptr) return;
    if (shield_field<void*>(object, 0x2a0) == nullptr) return;
    if (game::Get_Hierarchy_Model(shield_field<void*>(object, 0x2a0)) == nullptr) return;
    void* list = game::Get_Hierarchy_Model(shield_field<void*>(object, 0x2a0));
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(statics::Vector_Size<0xf0, 4>(static_cast<std::uint8_t*>(list))); ++i) {
        void* entry = static_cast<void*>(leaf::Pair16_Value_At(list, i));
        if (entry == nullptr) continue;
        auto** entry_vtable = *reinterpret_cast<void***>(entry);
        void* node = reinterpret_cast<void* (*)(void*)>(entry_vtable[4])(entry);
        for (; node != nullptr; node = shield_field<void*>(node, 0x8)) {
            if (node != engine::graphics::Mesh_Type<void>()) continue;
            for (std::int32_t k = 0; k < shield_field<std::int32_t>(entry, 0xf8); ++k) {
                std::uint8_t* record = shield_field<std::uint8_t*>(entry, 0xf0) + static_cast<std::ptrdiff_t>(k) * 0x10;
                void* item = shield_field<void*>(record, 0x8);
                if (item == nullptr) continue;
                auto** item_vtable = *reinterpret_cast<void***>(item);
                const char* name = reinterpret_cast<const char* (*)(void*)>(item_vtable[6])(item);
                if (foundation::Compare_Case_Insensitive(name, "MeshShield") == 0) {
                    leaf::Clone_Material_Shader_OY(entry, k);
                }
            }
            break;
        }
    }
}
REIMPL_REPLACE(0x14056ad00, refresh_shield_meshes);

BaseShieldBehaviorClass::BaseShieldBehaviorClass() {
    // Preserve compiler-owned ref/listener thunks; only slot15 has a different ABI.
    static const auto table=[this]{std::array<void*,26> result;std::copy_n(*reinterpret_cast<void***>(this),26,result.begin());result[15]=reinterpret_cast<void*>(+[](BaseShieldBehaviorClass* p,GameObjectClass* object){leaf::Set_Shield_Border_TX(p,object);});return result;}();
    *reinterpret_cast<void***>(this)=const_cast<void**>(table.data());
}

BaseShieldBehaviorClass::~BaseShieldBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14056ab40, BaseShieldBehaviorClass);

void* BaseShieldBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14056ac90, BaseShieldBehaviorClass, Get_Behavior_Interface);

std::int32_t BaseShieldBehaviorClass::Get_Update_Period() {
    // The original computes a signed 32-bit division by two (cdq / sar).
    return *engine::simulation::Synchronizer_Field<std::int32_t,0x20>() / 2;
}
REIMPL_METHOD(0x14056ac80, BaseShieldBehaviorClass, Get_Update_Period);

std::uint32_t BaseShieldBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    // 0x14056bb00 takes a bool; the original passes false. Its result is
    // ignored here.
    leaf::Update_Shield_State_YV(this, object, false);
    return kUpdateResult;
}
REIMPL_METHOD(0x14056b290, BaseShieldBehaviorClass, Update);

void BaseShieldBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) {
        gameobject::Create_Base_Shield_Data(object);
    }
}
REIMPL_METHOD(0x14056aba0, BaseShieldBehaviorClass, Initialize_Object);

const char* BaseShieldBehaviorClass::Get_Name() {
    return "BaseShieldBehaviorClass";
}
REIMPL_METHOD(0x14056ac70, BaseShieldBehaviorClass, Get_Name);

void BaseShieldBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // The original tests the owner's shield record before anything else;
    // without one the call does nothing at all (no base attach either).
    if (shield_record(object) == nullptr) {
        return;
    }
    BehaviorClass::Attach_To_Object(object);
    // Re-read after the base attach, as the original does.
    *reinterpret_cast<std::int32_t*>(shield_record(object) + 0x10) = 0;
    refresh_shield_meshes(this, object);
    leaf::Update_Shield_State_YV(this, object, false);
}
REIMPL_METHOD(0x14056aca0, BaseShieldBehaviorClass, Attach_To_Object);

void BaseShieldBehaviorClass::Reattach_To_Object(GameObjectClass* object) {
    BehaviorClass::Reattach_To_Object(object);
    refresh_shield_meshes(this, object);
    leaf::Update_Shield_State_YV(this, object, false);
}
REIMPL_METHOD(0x14056af30, BaseShieldBehaviorClass, Reattach_To_Object);

void BaseShieldBehaviorClass::Unknown_Slot_11(GameObjectClass* object){leaf::Refresh_Base_Shield_ZC(this,object);}

namespace behaviors {
BehaviorClass* Create_BaseShield_Behavior() {
    return new BaseShieldBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14056abb0, behaviors::Create_BaseShield_Behavior);
