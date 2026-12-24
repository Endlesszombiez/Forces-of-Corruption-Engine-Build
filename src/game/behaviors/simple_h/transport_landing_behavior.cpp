#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_lp/leaf_api_lp.hpp"
#include <new>
#include "game/modes/manager.hpp"
#include "game/behaviors/simple_h/transport_landing_behavior.hpp"

#include "game/gameobject/behavior_data.hpp"

#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"

TransportLandingBehaviorClass::TransportLandingBehaviorClass() {
    // Compiler-owned complete primary, reference and listener tables.
}

TransportLandingBehaviorClass::~TransportLandingBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140642c10, TransportLandingBehaviorClass);

void* TransportLandingBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140643af0, TransportLandingBehaviorClass, Get_Behavior_Interface);

std::uint32_t TransportLandingBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet; forwards to the original 0x140643c30. Not registered.
    return static_cast<std::uint32_t>(leaf::Update_Transport_Deployment_AAS(this, object, frame));
}

void TransportLandingBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Same body as the folded copy at 0x1404f39b0 (shared by two behaviors,
    // not registered here): tail-jumps to the data creator 0x1403911a0 when the object is
    // non-null and its +0xc8 field is still null.
    if (object != nullptr && *reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0xc8) == nullptr) {
        gameobject::Create_Transport_Data(object);
    }
}

const char* TransportLandingBehaviorClass::Get_Name() {
    return "TransportLandingBehaviorClass";
}
REIMPL_METHOD(0x140643ae0, TransportLandingBehaviorClass, Get_Name);

namespace {
// Calls the object's Get_Interface (primary vtable slot 2) with `id`.
void* Object_Get_Interface(GameObjectClass* object, std::int32_t id) {
    void** vtable = *reinterpret_cast<void***>(object);
    return reinterpret_cast<void* (*)(void*, std::int32_t)>(vtable[2])(object, id);
}
}  // namespace

// 0x140643b00. Base attach. The object's landing data at +0xc8, when present,
// gets mode 4 at +0x50 and the global word's value (0 without the global) at
// +0xb8. 0x1403a92f0 (the 10-argument check, 103 callers) must then succeed;
// if not, 0x140643130 and 0x140644330 (not recovered) run and the function
// ends. Otherwise the owner's interface 0x19 (when its +0x34b is not -1)
// gets its slot 24 call, the owner's +0x2a0 object gets 0x140264c80 and
// 0x140265b70 with true, the owner's flags are set, and the owner's +0x3a0
// gets bit 0x20.
void TransportLandingBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* record = *reinterpret_cast<std::uint8_t**>(object_bytes + 0xc8);
    if (record != nullptr) {
        *reinterpret_cast<std::int32_t*>(record + 0x50) = 4;
        auto* global = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
        *reinterpret_cast<std::uint32_t*>(record + 0xb8) =
            global == nullptr ? 0u : *reinterpret_cast<std::uint32_t*>(global + 0x10);
        // Arguments: 0x2b, 0, 0, 0.0f, 0x3f933333 (1.15f), then zeros.
        const bool ok = static_cast<bool>(leaf::Change_Object_Animation_YF(object, std::int32_t{0x2b}, std::int32_t{0},
                                           std::uint8_t{0}, 0.0f, 1.15f /* 0x3f933333 */,
                                           std::int32_t{0}, std::uint32_t{0}, false, false));
        if (!ok) {
            leaf::Generate_Rotated_Formation_ZC(this, record);
            leaf::Spawn_Deployment_Objects_AAL(this);
            return;
        }
    }
    auto* owner = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(this) + 0x28);
    if (*reinterpret_cast<std::uint8_t*>(owner + 0x34b) != 0xff) {
        auto* interface_object = static_cast<std::uint8_t*>(
            Object_Get_Interface(reinterpret_cast<GameObjectClass*>(owner), 0x19));
        if (interface_object != nullptr) {
            void** interface_vtable = *reinterpret_cast<void***>(interface_object);
            reinterpret_cast<void (*)(void*)>(interface_vtable[24])(interface_object);
        }
    }
    auto* link = *reinterpret_cast<std::uint8_t**>(owner + 0x2a0);
    if (link != nullptr) {
        leaf::Set_Flag_Pair(link, true);
        *(owner + 0x3a2) |= 1;
        leaf::Set_Hierarchy_Model_Flag_OS(*reinterpret_cast<void**>(owner + 0x2a0), true);
        *(owner + 0x3a7) = 1;
    }
    *(owner + 0x3a0) |= 0x20;
}
REIMPL_METHOD(0x140643b00, TransportLandingBehaviorClass, Attach_To_Object);

namespace behaviors {
BehaviorClass* Create_TransportLanding_Behavior() {
    void* memory=foundation::Allocate(sizeof(TransportLandingBehaviorClass));
    try{return ::new(memory)TransportLandingBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
}
}  // namespace behaviors
REIMPL_REPLACE(0x1406436e0, behaviors::Create_TransportLanding_Behavior);

void TransportLandingBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}
void TransportLandingBehaviorClass::Unknown_Slot_11(GameObjectClass* object){leaf::Begin_Special_Animation_YM(this,object);}
void TransportLandingBehaviorClass::Unknown_Slot_15(){leaf::TransportLandingBehaviorClass_Cancel_AAU(this);}
void TransportLandingBehaviorClass::On_Signal_40(GameObjectClass* context,void* object){leaf::TransportLandingBehaviorClass_Remove_Object_LP(this,context,object);}
