#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/behaviors/simple_c/corrupt_systems_behavior.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/root_class.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"

CorruptSystemsBehaviorClass::CorruptSystemsBehaviorClass() = default;

CorruptSystemsBehaviorClass::~CorruptSystemsBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140637c00, CorruptSystemsBehaviorClass);

void* CorruptSystemsBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140637cd0, CorruptSystemsBehaviorClass, Get_Behavior_Interface);

namespace {
// Byte-offset access to game objects and their records, whose types are not
// recovered yet.
template <class T>
T& corrupt_field(void* base, std::uintptr_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}
}  // namespace

// 0x140637ce0. The owner's record at +0x230 holds a countdown at +0x10 (its
// per-step amount is the float at +0x8, divided by the int at 0x140b0a340).
// Each frame the countdown drops by this->Get_Update_Period(); when it does
// not stay positive the owner's corruption is finished: 0x1403a54c0 runs,
// 0x1402aca60 finds a target from the record's id at +0xc and gets 0x140391310
// with true, then the owner's Get_Interface(0x46) is checked against the
// type ids from 0x140374b50 (0 and 1). Returns kUpdateResult, or 0x80650002 if
// the object or its record is missing. The base Update is not called.
std::uint32_t CorruptSystemsBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    (void)frame;
    if (object == nullptr) return 0x80650002;
    void* record = corrupt_field<void*>(object, 0x230);
    if (record == nullptr) return 0x80650002;
    if (corrupt_field<std::int32_t>(record, 0x10) <= 0) return kUpdateResult;

    const float per_step = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    const float step = corrupt_field<float>(record, 0x8) / per_step;
    const float lead = static_cast<float>(leaf::Read_Float_FC_Or_Zero(object));
    if (lead > 0.0f) {
        const float remaining = lead - step;
        // maxss(0, remaining): the second operand wins unless 0 > remaining.
        const float clamped = (0.0f > remaining) ? 0.0f : remaining;
        leaf::Set_Object_Shield_ZH(object, clamped);
    }
    corrupt_field<std::int32_t>(record, 0x10) -= Get_Update_Period();
    if (corrupt_field<std::int32_t>(record, 0x10) > 0) return kUpdateResult;

    leaf::Remove_Object_Attachment_TC(object, this);
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    void* found = collision::Find_Object_By_Id(corrupt_field<void*>(manager, 0x18),
                                               static_cast<std::uint32_t>(corrupt_field<std::int32_t>(record, 0xc)));
    if (found != nullptr) leaf::Destroy_Object_ZI(found, true);

    const auto first = static_cast<std::int32_t>(
        collision::Type_Behavior_Index(corrupt_field<void*>(object, 0x298), 0));
    void* interface_part = reinterpret_cast<IRootClass*>(object)->Get_Interface(0x46);
    if (interface_part == nullptr) return kUpdateResult;
    if (first != 0 && static_cast<char>(leaf::Slot_Value_Nonpositive(interface_part, first)) != 0) {
        void* entry = static_cast<void*>(leaf::Scan_Records_From_Index_Entry(object, first));
        if (corrupt_field<float>(entry, 0x24) > 0.0f) leaf::Set_Interface_46_Value(object, first);
    }
    const auto second = static_cast<std::int32_t>(
        collision::Type_Behavior_Index(corrupt_field<void*>(object, 0x298), 1));
    if (second != 0 && static_cast<char>(leaf::Slot_Value_Nonpositive(interface_part, second)) != 0) {
        void* entry = static_cast<void*>(leaf::Scan_Records_From_Index_Entry(object, second));
        if (corrupt_field<float>(entry, 0x24) > 0.0f) leaf::Set_Interface_46_Value(object, second);
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x140637ce0, CorruptSystemsBehaviorClass, Update);

void CorruptSystemsBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) gameobject::Create_Corrupt_Systems_Data(object);
}
REIMPL_METHOD(0x140637c60, CorruptSystemsBehaviorClass, Initialize_Object);

const char* CorruptSystemsBehaviorClass::Get_Name() {
    return "CorruptSystemsBehaviorClass";
}
REIMPL_METHOD(0x140637cc0, CorruptSystemsBehaviorClass, Get_Name);

void CorruptSystemsBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0, a jmp to BehaviorClass::Attach_To_Object);
    // not registered.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_CorruptSystems_Behavior() {
    return new CorruptSystemsBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140637c70, behaviors::Create_CorruptSystems_Behavior);
