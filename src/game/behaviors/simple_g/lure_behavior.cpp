#include "game/modes/manager.hpp"
#include "game/behaviors/simple_g/lure_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"

namespace behaviors {
void Shared_Attach_Virtual_Count_Up(BehaviorClass* self, GameObjectClass* object);
}

LureBehaviorClass::LureBehaviorClass() {
    // Retain compiler-owned primary/refcount/listener tables.
}

LureBehaviorClass::~LureBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14062af20, LureBehaviorClass);

void* LureBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14062b260, LureBehaviorClass, Get_Behavior_Interface);

void LureBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail-calls 0x140390b20 only for a non-null object.
    if (object != nullptr) {
        gameobject::Create_Lure_Data(object);
    }
}
REIMPL_METHOD(0x14062b010, LureBehaviorClass, Initialize_Object);

void LureBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    behaviors::Shared_Attach_Virtual_Count_Up(this, object);
}

namespace {
// The owner's LURE data (owner->+0x1d8), or null.
std::uint8_t* Lure_Data_Of(GameObjectClass* owner) {
    return *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(owner) + 0x1d8);
}
}  // namespace

// 0x14062b190. The owner must have LURE data, else nothing happens. The LURE
// unit ability (0x140397d90, not recovered) must exist, or the message is
// reported and the function returns before the base call.
void LureBehaviorClass::Count_Down() {
    std::uint8_t* data = Lure_Data_Of(Owner);
    if (data == nullptr) return;
    // The global at 0x140b15418 supplies a word at +0x10 (0 without it).
    auto* global = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    const std::uint32_t player_word =
        global == nullptr ? 0u : *reinterpret_cast<std::uint32_t*>(global + 0x10);
    if (static_cast<void*>(leaf::Scan_Records_From_Index_Entry(Owner, std::int32_t{10})) == nullptr) {
        leaf::Log_Warn_Message_Popup("Object is trying to activate LURE behavior but does not have LURE unit ability!");
        return;
    }
    BehaviorClass::Count_Down();
    *reinterpret_cast<std::int32_t*>(data + 0x08) = 0;
    *reinterpret_cast<std::uint32_t*>(data + 0x0c) = player_word;
    // The unit to test is owner+0x2b0 when set, else the owner itself. Its
    // +0x348 byte of -1 (or a match with 0x1404ec820's result, when the unit's
    // +0x110 is set) makes this call Create_Lure_Entry.
    auto* owner_bytes = reinterpret_cast<std::uint8_t*>(Owner);
    auto* alternate = *reinterpret_cast<std::uint8_t**>(owner_bytes + 0x2b0);
    auto* unit = alternate != nullptr ? alternate : owner_bytes;
    if (*reinterpret_cast<std::uint8_t*>(unit + 0x348) == 0xff ||
        (*reinterpret_cast<void**>(unit + 0x110) != nullptr &&
         static_cast<void*>(leaf::Get_First_Node_Link(*reinterpret_cast<void**>(unit + 0x110))) == static_cast<void*>(Owner))) {
        Create_Lure_Entry();
    }
}
REIMPL_METHOD(0x14062b190, LureBehaviorClass, Count_Down);

// 0x14062af80. Does nothing unless the owner's LURE data has no entry yet at
// +0x18 and the unit ability (0x140397d90) exists with a non-zero qword at its
// +0x60. The entry is made by 0x14029f810 (not recovered) from the global's
// +0x18 target, the ability's +0x60 qword, the owner's dword at +0x58 and the
// owner pointers at +0x78 and +0x84; the flag arguments are both 0. Then
// 0x14062b6f0 (not recovered) runs on this behavior.
void LureBehaviorClass::Create_Lure_Entry() {
    std::uint8_t* data = Lure_Data_Of(Owner);
    if (data == nullptr || *reinterpret_cast<void**>(data + 0x18) != nullptr) return;
    auto* ability = static_cast<std::uint8_t*>(leaf::Scan_Records_From_Index_Entry(Owner, std::int32_t{10}));
    if (ability == nullptr) return;
    const auto ability_value = *reinterpret_cast<std::uint64_t*>(ability + 0x60);
    if (ability_value == 0) return;
    auto* owner_bytes = reinterpret_cast<std::uint8_t*>(Owner);
    auto* global = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    void* target = *reinterpret_cast<void**>(global + 0x18);
    void* entry = static_cast<void*>(leaf::Create_Object_ZI(target, reinterpret_cast<void*>(ability_value),
        *reinterpret_cast<std::uint32_t*>(owner_bytes + 0x58),
        static_cast<void*>(owner_bytes + 0x78), static_cast<void*>(owner_bytes + 0x84),
        std::uint8_t{0}, std::uint8_t{0}));
    *reinterpret_cast<void**>(data + 0x18) = entry;
    leaf::Update_Linked_Render_Transition_ZC(this);
}
REIMPL_METHOD(0x14062af80, LureBehaviorClass, Create_Lure_Entry);

// 0x14062b100. When the owner has LURE data, the ability must exist (else the
// message is reported and nothing else runs). A pending entry at data+0x18 is
// released through 0x1402a6280 (not recovered) and cleared. The base Count_Up
// always runs last when the owner check passes.
void LureBehaviorClass::Count_Up() {
    if (Owner != nullptr) {
        if (Lure_Data_Of(Owner) == nullptr) return;
        if (static_cast<void*>(leaf::Scan_Records_From_Index_Entry(Owner, std::int32_t{10})) == nullptr) {
            leaf::Log_Warn_Message_Popup("Object is trying to deactivate LURE behavior but does not have LURE unit ability!");
            return;
        }
    }
    std::uint8_t* data = Owner != nullptr ? Lure_Data_Of(Owner) : nullptr;
    if (data != nullptr) {
        auto* entry = *reinterpret_cast<std::uint8_t**>(data + 0x18);
        if (entry != nullptr) {
            auto* global = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
            void* target = *reinterpret_cast<void**>(global + 0x18);
            leaf::Remove_Object_By_Id_AAG(target,
                               *reinterpret_cast<std::uint32_t*>(entry + 0x50));
            *reinterpret_cast<void**>(data + 0x18) = nullptr;
        }
    }
    BehaviorClass::Count_Up();
}
REIMPL_METHOD(0x14062b100, LureBehaviorClass, Count_Up);

const char* LureBehaviorClass::Get_Name() {
    return "LureBehaviorClass";  // "LureBehaviorClass"
}
REIMPL_METHOD(0x14062b250, LureBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Lure_Behavior() {
    auto* behavior = new LureBehaviorClass();
    // The original calls BehaviorClass::Count_Up (0x1404c30b0) after the
    // vtables are installed. Before that call it also reads the owner's
    // unit record and may report "does not have LURE unit ability"; for a new
    // object the owner (+0x28) is zeroed by the base constructor, so that
    // branch is never taken and is not reproduced.
    behavior->BehaviorClass::Count_Up();
    return behavior;
}
}  // namespace behaviors
REIMPL_REPLACE(0x14062b020, behaviors::Create_Lure_Behavior);
