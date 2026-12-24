#include <array>
#include <algorithm>
#include <new>
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/behaviors/simple_h/tactical_under_construction_behavior.hpp"

#include "game/gameobject/behavior_data.hpp"
#include "game/collision/collision_common.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_j/leaf_api_j.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"

namespace {
void Install_Construction_Primary(TacticalUnderConstructionBehaviorClass* self){
    // Slot11 consumes the object in RDX, unlike the base placeholder.
    static const std::array<void*,26> table=[self]{std::array<void*,26> slots{};
        std::copy_n(*reinterpret_cast<void***>(self),slots.size(),slots.data());
        slots[11]=reinterpret_cast<void*>(&leaf::Initialize_Timed_Object_Animation_YL);return slots;}();
    *reinterpret_cast<void***>(self)=const_cast<void**>(table.data());
}
}
TacticalUnderConstructionBehaviorClass::TacticalUnderConstructionBehaviorClass() {
    Install_Construction_Primary(this);
}

TacticalUnderConstructionBehaviorClass::~TacticalUnderConstructionBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1405d6d60, TacticalUnderConstructionBehaviorClass);

void* TacticalUnderConstructionBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1405d70e0, TacticalUnderConstructionBehaviorClass, Get_Behavior_Interface);

namespace {
// Calls the object's Get_Interface (primary vtable slot 2) with `id`.
void* Object_Get_Interface(void* object, std::int32_t id) {
    void** vtable = *reinterpret_cast<void***>(object);
    return reinterpret_cast<void* (*)(void*, std::int32_t)>(vtable[2])(object, id);
}
}  // namespace

// 0x1405d7350. Does nothing unless `object` is this behavior's owner. The base
// update runs first. With the object's data at +0x138 (whose +0x08 object must
// exist), the height value at +0x5c + data+0x10 is raised or replaced by 0x1403727a0
// (not recovered) as the original decides. When the global at 0x140b15418 is set:
// 0x14035f790 may refresh the value, 0x1403a89d0 (not recovered) takes it, and the
// object's link world (0x1402648b0) gets a rounded index at +0xc4 that is also
// stored at the object's +0x300. Last, when the data's +0x18 is not above the
// global's word at +0x10, the data's +0x08 object's interface 0x29 (if any) is
// handed to 0x14042e890 (not recovered). Always returns kUpdateResult.
std::uint32_t TacticalUnderConstructionBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    if (object == nullptr || object != Owner) return kUpdateResult;
    BehaviorClass::Update(object, frame);
    auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* data = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x138);
    if (data == nullptr || *reinterpret_cast<void**>(data + 0x08) == nullptr) return kUpdateResult;

    void* record = *reinterpret_cast<void**>(object_bytes + 0x298);
    float value = *reinterpret_cast<float*>(object_bytes + 0x5c) + *reinterpret_cast<float*>(data + 0x10);
    const float first = static_cast<float>(leaf::Get_Modified_Speed_RJ(record, object));
    if (!(first > value)) {
        value = static_cast<float>(leaf::Get_Modified_Speed_RJ(record, object));
    }

    auto* global = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    if (global == nullptr) return kUpdateResult;
    if (static_cast<bool>(leaf::Byte_30_Of_Ptr_1F0_Or_Zero(global))) {
        value = static_cast<float>(leaf::Get_Modified_Speed_RJ(record, object));
    }
    leaf::Set_Object_Health_Clamped(object, value);

    void* link = *reinterpret_cast<void**>(object_bytes + 0x2a0);
    if (link != nullptr) {
        void* world = game::Get_Hierarchy_Model( link);
        if (world != nullptr) {
            const std::int32_t last_index = static_cast<std::int32_t>(leaf::Max_Object_Field_C4(world));
            if (last_index != -1) {
                const float fraction = static_cast<float>(leaf::Get_Speed_Fraction_RN(object));
                const float scaled = static_cast<float>(last_index + 1) * (1.0f - fraction) + 0.5f;
                std::int32_t index = static_cast<std::int32_t>(scaled);
                if (index < 0) {
                    index = 0;
                } else if (last_index < index) {
                    index = last_index;
                }
                if (index != *reinterpret_cast<std::int32_t*>(object_bytes + 0x300)) {
                    *reinterpret_cast<std::int32_t*>(object_bytes + 0x300) = index;
                    *reinterpret_cast<std::int32_t*>(static_cast<std::uint8_t*>(world) + 0xc4) = index;
                }
            }
        }
    }

    const std::int32_t threshold_word = *reinterpret_cast<std::int32_t*>(global + 0x10);
    if (*reinterpret_cast<std::int32_t*>(data + 0x18) <= threshold_word) {
        void* target = *reinterpret_cast<void**>(data + 0x08);
        void* interface_object = Object_Get_Interface(target, 0x29);
        if (interface_object != nullptr) {
            leaf::Finish_Tactical_Construction_ZX(interface_object, target, object);
        }
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x1405d7350, TacticalUnderConstructionBehaviorClass, Update);

void TacticalUnderConstructionBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail-jumps to the data creator 0x1403910b0 with the object when non-null.
    if (object != nullptr) gameobject::Create_Tactical_Under_Construction_Data(object);
}
REIMPL_METHOD(0x1405d6dc0, TacticalUnderConstructionBehaviorClass, Initialize_Object);

const char* TacticalUnderConstructionBehaviorClass::Get_Name() {
    return "TacticalUnderConstructionBehaviorClass";
}
REIMPL_METHOD(0x1405d70d0, TacticalUnderConstructionBehaviorClass, Get_Name);

namespace {
// Calls the no-argument virtual slot `index` of `object` (the original's
// vcalls at +0x28, +0x38 and +0xe0 of the objects used by Attach_To_Object).
template <class R>
R call_virtual_no_args(void* object, std::size_t index) {
    auto** vtable = *reinterpret_cast<void***>(object);
    return reinterpret_cast<R (*)(void*)>(vtable[index])(object);
}
}  // namespace

// 0x1405d70f0. Base attach first. The object's data at +0x138 gets the
// construction timing: a value from the owner's +0xa00 word (scaled by a factor
// from the owner's lookup entry for its type), a per-step value from 0x1403727a0,
// a rounded count (plus the registry's int at +0x10), and a rate. Then the
// object's +0x2a0 link gets a 0x4a signal entry (0x1403a92f0) with a fraction
// computed from that entry's virtual queries. The data's +0x8 is cleared last.
void TacticalUnderConstructionBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* data = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x138);
    leaf::Set_Object_Health_Clamped(object, 0.01f);

    // `units` is the owner's +0xa00 word. It is scaled (as a float, truncated to
    // 64 bits) by 1.0, or by the entry's +0x2c (type 2) or +0x30 (type 1) float
    // when the owner has a lookup entry with a non-null +0x360 record.
    auto* owner_298 = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x298);
    std::uint32_t units = *reinterpret_cast<std::uint32_t*>(owner_298 + 0xa00);
    float scale = 1.0f;
    // The original repeats the lookup before each use (four calls).
    const std::int32_t index = *reinterpret_cast<std::int32_t*>(object_bytes + 0x58);
    auto lookup_entry = [&] {
        return static_cast<std::uint8_t*>(collision::Find_Owner_By_Index(collision::Owner_Manager(), index));
    };
    if (lookup_entry() != nullptr && *reinterpret_cast<void**>(lookup_entry() + 0x360) != nullptr) {
        void* type_source = *reinterpret_cast<void**>(
            *reinterpret_cast<std::uint8_t**>(object_bytes + 0x2b8) + 0x20);
        if (call_virtual_no_args<std::int32_t>(type_source, 28) == 2) {
            void* lookup = static_cast<void*>(leaf::Get_Adjustment_KZ(*reinterpret_cast<void**>(lookup_entry() + 0x360)));
            scale = *reinterpret_cast<float*>(static_cast<std::uint8_t*>(lookup) + 0x2c);
        } else if (call_virtual_no_args<std::int32_t>(type_source, 28) == 1) {
            void* lookup = static_cast<void*>(leaf::Get_Adjustment_KZ(*reinterpret_cast<void**>(lookup_entry() + 0x360)));
            scale = *reinterpret_cast<float*>(static_cast<std::uint8_t*>(lookup) + 0x30);
        }
        units = static_cast<std::uint32_t>(
            static_cast<std::int64_t>(static_cast<float>(units) * scale));
    }

    // The timing values. The registry global (0x140b15418) adds its int at
    // +0x10 to the rounded count.
    const float per_unit = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    const float step = static_cast<float>(leaf::Get_Modified_Speed_RJ(owner_298, object));
    *reinterpret_cast<float*>(data + 0x10) = (step / static_cast<float>(units)) / per_unit;
    std::int32_t registry_value = 0;
    if (auto* registry = *engine::modes::Manager_Field<std::uint8_t*,0x38>(); registry != nullptr) {
        registry_value = *reinterpret_cast<std::int32_t*>(registry + 0x10);
    }
    *reinterpret_cast<std::int32_t*>(data + 0x18) = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<float>(units) * per_unit)) +
        static_cast<std::uint32_t>(registry_value));
    const float step_again = static_cast<float>(leaf::Get_Modified_Speed_RJ(owner_298, object));
    *reinterpret_cast<float*>(data + 0x14) = *reinterpret_cast<float*>(data + 0x10) / step_again;

    // The +0x2a0 link: when present, the 0x4a entry of its +0xb0 object gives a
    // fraction (1.0 when absent or zero), and 0x1403a92f0 is then called.
    if (auto* link = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x2a0); link != nullptr) {
        float fraction = 1.0f;
        void* query = static_cast<void*>(leaf::Slot_Pointer_At_Or_Null(*reinterpret_cast<void**>(link + 0xb0), std::int32_t{0x4a}, 0u));
        if (query != nullptr) {
            const float probe = call_virtual_no_args<float>(query, 7);
            if (!(probe == 0.0f)) {
                const std::int32_t numerator = call_virtual_no_args<std::int32_t>(query, 5);
                const float denominator = call_virtual_no_args<float>(query, 7);
                fraction = (static_cast<float>(numerator) / denominator) /
                           static_cast<float>(units);
            }
        }
        static_cast<bool>(leaf::Change_Object_Animation_YF(object, std::int32_t{0x4a}, std::int32_t{0}, false, 0.0f,
                           fraction, std::int32_t{0}, std::int32_t{0}, false, false));
    }
    *reinterpret_cast<void**>(data + 0x08) = nullptr;
}
REIMPL_METHOD(0x1405d70f0, TacticalUnderConstructionBehaviorClass, Attach_To_Object);

void TacticalUnderConstructionBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    // The owner's record at +0x138 holds a pointer at +8; when it is the
    // sender, that pointer is cleared. No null check (as in the original).
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(owner) + 0x138);
    auto** slot = reinterpret_cast<void**>(record + 8);
    if (sender == *slot) *slot = nullptr;
}
REIMPL_METHOD(0x1405d6e20, TacticalUnderConstructionBehaviorClass, On_Signal_40);

void TacticalUnderConstructionBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}

namespace behaviors {
BehaviorClass* Create_TacticalUnderConstruction_Behavior() {
    void* memory=foundation::Allocate(sizeof(TacticalUnderConstructionBehaviorClass));
    try{return ::new(memory)TacticalUnderConstructionBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
}
}  // namespace behaviors
REIMPL_REPLACE(0x1405d6dd0, behaviors::Create_TacticalUnderConstruction_Behavior);
