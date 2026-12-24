#include "game/foundation/memory.hpp"
#include <array>
#include <cstring>
#include <new>
namespace leaf_ej {void TransportBehaviorClass_Erase_Holder_List_Until_Empty(void*,void*);}
#include "game/behaviors/simple_d/transport_behavior.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/signals/attachment.hpp"
#include "game/signals/generator.hpp"
#include "game/gameobject/behavior_data.hpp"

#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"

TransportBehaviorClass::TransportBehaviorClass() {
    // Slot 15's recovered owner argument differs from the base placeholder.
    // Keep every compiler-owned slot and install the existing exact adapter.
    static const auto table=[this]{std::array<void*,26> slots;std::memcpy(slots.data(),*reinterpret_cast<void***>(this),sizeof slots);slots[15]=reinterpret_cast<void*>(&leaf_ej::TransportBehaviorClass_Erase_Holder_List_Until_Empty);return slots;}();
    *reinterpret_cast<void***>(this)=const_cast<void**>(table.data());
}

TransportBehaviorClass::~TransportBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1404f3340, TransportBehaviorClass);

void* TransportBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404f3bc0, TransportBehaviorClass, Get_Behavior_Interface);

std::uint32_t TransportBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Same body as the shared copy at 0x14042f140 (registered in shared_slots.cpp).
    BehaviorClass::Update(object, frame);
    return kUpdateResult;
}

void TransportBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Same body as the shared copy at 0x1404f39b0 (registered in shared_slots.cpp):
    // forwards a non-null object whose +0xc8 pointer is null to 0x1403911a0.
    if (object == nullptr) return;
    if (object->TransportData) return;
    gameobject::Create_Transport_Data(object);
}

const char* TransportBehaviorClass::Get_Name() {
    return "TransportBehaviorClass";  // "TransportBehaviorClass"
}
REIMPL_METHOD(0x1404f3b70, TransportBehaviorClass, Get_Name);

void TransportBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0); registered once in shared_slots.cpp.
    BehaviorClass::Attach_To_Object(object);
}

namespace {
constexpr int Passenger_Removed = 0x28;

SignalListenerClass* Transport_Listener(void* behavior) {
    return static_cast<SignalListenerClass*>(static_cast<TransportBehaviorClass*>(behavior));
}

// Registration is unique per passenger and transport. Keep the vector and
// parent unchanged if a second registration is rejected or allocation fails.
std::uint64_t Append_Passenger(void* behavior, GameObjectClass* owner, GameObjectClass* passenger) {
    auto* cargo = gameobject::Get_Transport_Objects(owner);
    if (!cargo || cargo->Count() < 0 || cargo->Count() > cargo->VectorMax ||
        (cargo->VectorMax && !cargo->Vector)) return 0;
    for (int i = 0; i < cargo->Count(); ++i) {
        if ((*cargo)[i] == passenger) return 0;
    }
    if (!leaf::Dynamic_Vector_Add_Pointer(cargo, &passenger)) return 0;
    auto* generator = static_cast<SignalGeneratorClass*>(passenger);
    if (behavior) {
        try {
            if (!engine::signals::Attach_Registered_Listener(generator, Passenger_Removed, Transport_Listener(behavior))) {
                --cargo->ActiveCount;
                return 0;
            }
        } catch (...) {
            --cargo->ActiveCount;
            throw;
        }
    }
    gameobject::Set_Linked_Object(passenger, owner);
    // The original adapter returns the generator itself without a listener.
    return behavior ? 1 : reinterpret_cast<std::uintptr_t>(generator);
}

// A casualty notification arrives during signal delivery and leaves listener
// cleanup to the generator. Transfers have already published the new parent.
void Release_Passenger(GameObjectClass* owner, GameObjectClass* passenger, SignalListenerClass* detach) {
    if (!owner || !passenger) return;
    auto* cargo = gameobject::Get_Transport_Objects(owner);
    if (!cargo || !cargo->Vector) return;
    for (int i = 0; i < cargo->Count(); ++i) {
        if ((*cargo)[i] != passenger) continue;
        if (!leaf::Erase_Pointer_Vector_BP(cargo, i)) return;
        if (passenger->Unknown2B0 == owner) gameobject::Set_Linked_Object(passenger, nullptr);
        if (detach) {
            engine::signals::Detach_Listener(static_cast<SignalGeneratorClass*>(passenger), Passenger_Removed, detach);
        }
        if (!cargo->Count() && !(owner->Flags3A0 & 2)) leaf::Destroy_Object_ZI(owner, true);
        return;
    }
}
}  // namespace

bool leaf::Transfer_Transport_Member_AF(void* sourceBehavior, void* source, void* targetBehavior,
                                       void* target, void* member) {
    auto* from = static_cast<GameObjectClass*>(source);
    auto* to = static_cast<GameObjectClass*>(target);
    auto* passenger = static_cast<GameObjectClass*>(member);
    if (!from || !to || !passenger || !sourceBehavior || !targetBehavior || from == to ||
        passenger == to || passenger == from || passenger->Unknown2B0 != from ||
        from->OwnerIndex != to->OwnerIndex) return false;
    auto* cargo = gameobject::Get_Transport_Objects(from);
    if (!cargo || !cargo->Vector || cargo->Count() > cargo->VectorMax) return false;
    int matches = 0;
    for (int i = 0; i < cargo->Count(); ++i) matches += (*cargo)[i] == passenger;
    // Secure the new slot and listener before emptying a donor can destroy it.
    if (matches != 1 || !Append_Passenger(targetBehavior, to, passenger)) return false;
    Release_Passenger(from, passenger, Transport_Listener(sourceBehavior));
    return true;
}

std::uint64_t leaf::Add_Transport_Member_AF(void* behavior, void* transport, void* member) {
    auto* owner = static_cast<GameObjectClass*>(transport);
    auto* passenger = static_cast<GameObjectClass*>(member);
    if (!owner || !passenger || owner == passenger ||
        (passenger->Unknown2B0 && passenger->Unknown2B0 != owner)) return 0;
    return Append_Passenger(behavior, owner, passenger);
}
REIMPL_REPLACE(0x1404f33a0, leaf::Add_Transport_Member_AF);

void leaf::Remove_Transport_Member_AAC(void* behavior, void* transport, void* member) {
    Release_Passenger(static_cast<GameObjectClass*>(transport), static_cast<GameObjectClass*>(member), Transport_Listener(behavior));
}
REIMPL_REPLACE(0x1404f3fd0, leaf::Remove_Transport_Member_AAC);

void TransportBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    Release_Passenger(owner, static_cast<GameObjectClass*>(sender), nullptr);
}
REIMPL_METHOD(0x1404f3ad0, TransportBehaviorClass, On_Signal_40);

namespace behaviors {
BehaviorClass* Create_Transport_Behavior() {
    void* memory=foundation::Allocate(sizeof(TransportBehaviorClass));
    try{return ::new(memory)TransportBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404f39d0, behaviors::Create_Transport_Behavior);

void TransportBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}
