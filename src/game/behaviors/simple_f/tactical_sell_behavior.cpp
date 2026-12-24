#include "game/foundation/memory.hpp"
#include <new>
#include "game/behaviors/simple_f/tactical_sell_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"

namespace {

// The object's pointer at +0x140, whose +8 holds a pointer that this class
// clears (its meaning is not recovered).
std::uint8_t* sell_record(GameObjectClass* object) {
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    return *reinterpret_cast<std::uint8_t**>(bytes + 0x140);
}

}  // namespace

TacticalSellBehaviorClass::TacticalSellBehaviorClass() {
    // Keep compiler-owned complete primary/reference/listener tables.
}

TacticalSellBehaviorClass::~TacticalSellBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1405247d0, TacticalSellBehaviorClass);

void* TacticalSellBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140524a40, TacticalSellBehaviorClass, Get_Behavior_Interface);

void TacticalSellBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // The original tail-jumps to 0x140391010 when the object is not null.
    if (object == nullptr) return;
    gameobject::Create_Tactical_Sell_Data(object);
}
REIMPL_METHOD(0x140524830, TacticalSellBehaviorClass, Initialize_Object);

const char* TacticalSellBehaviorClass::Get_Name() {
    return "TacticalSellBehaviorClass";
}
REIMPL_METHOD(0x140524a30, TacticalSellBehaviorClass, Get_Name);

void TacticalSellBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    // Clears the 8-byte field at +8 of the record at object->+0x140 (no null check,
    // as in the original).
    *reinterpret_cast<std::uint64_t*>(sell_record(object) + 8) = 0;
}
REIMPL_METHOD(0x140524a50, TacticalSellBehaviorClass, Attach_To_Object);

void TacticalSellBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    std::uint8_t* record = sell_record(owner);
    void** slot = reinterpret_cast<void**>(record + 8);
    if (*slot == sender) *slot = nullptr;
}
REIMPL_METHOD(0x140524890, TacticalSellBehaviorClass, On_Signal_40);

void TacticalSellBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}

namespace behaviors {
BehaviorClass* Create_TacticalSell_Behavior() {
    void* memory=foundation::Allocate(sizeof(TacticalSellBehaviorClass));
    try{return ::new(memory)TacticalSellBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
}
}  // namespace behaviors
REIMPL_REPLACE(0x140524840, behaviors::Create_TacticalSell_Behavior);
