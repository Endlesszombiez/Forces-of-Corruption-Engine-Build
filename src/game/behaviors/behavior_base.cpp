#include "game/simulation/random_state.hpp"
// BehaviorClass base methods. Each slot below is shared by every
// BehaviorClass-derived class that does not override it (checked against
// Types/virtual_methods.tsv), so one copy serves all of them.
#include "game/behaviors/behavior.hpp"
#include <cstdlib>

#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"

namespace {

// The game's frame counter, read through the owner exactly as the original
// does: owner->+0x2b8 -> +0x20 -> int at +0x10. The owner's type is not
// recovered yet.
std::int32_t owner_frame(GameObjectClass* owner) {
    auto* bytes = reinterpret_cast<std::uint8_t*>(owner);
    auto* level1 = *reinterpret_cast<std::uint8_t**>(bytes + 0x2b8);
    auto* level2 = *reinterpret_cast<std::uint8_t**>(level1 + 0x20);
    return *reinterpret_cast<std::int32_t*>(level2 + 0x10);
}

// The owner's primary base is IRootClass at offset 0.
IRootClass* owner_root(GameObjectClass* owner) {
    return reinterpret_cast<IRootClass*>(owner);
}

// Random state shared by the behavior scheduling (0x140a13e24).

}  // namespace

BehaviorClass::BehaviorClass() : Owner(nullptr), NextUpdateFrame(0), UpdateDelay(1), Counter(0) {
    // The compiled bases leave these uninitialized; the original zeroes them.
    // Unknown38 is not touched, as in the original.
    RefCount = 0;
    Chain = nullptr;
    // Compiler-owned base tables remain in place during construction/destruction.
}
REIMPL_CONSTRUCTOR(0x1404c32d0, BehaviorClass);

void BehaviorClass::Use_Original_VTables(std::uintptr_t primary, std::uintptr_t ref_count,
                                         std::uintptr_t listener) {
    reimpl::use_original_vtable(static_cast<IRootClass*>(this), primary);
    reimpl::use_original_vtable(static_cast<RefCountClass*>(this), ref_count);
    reimpl::use_original_vtable(static_cast<SignalListenerClass*>(this), listener);
}

// The two pure slots of the original call _purecall (0x14076af38).
void* BehaviorClass::Get_Behavior_Interface(std::int32_t) {
    ::_purecall();
    return nullptr;
}

const char* BehaviorClass::Get_Name() {
    ::_purecall();
    return nullptr;
}

BehaviorClass::~BehaviorClass() {
    // Compiler-owned base tables support native destruction.
}
REIMPL_DESTRUCTOR(0x1404c3310, BehaviorClass);
REIMPL_DELETING_DESTRUCTOR(0x1404c3360, BehaviorClass);

std::uint32_t BehaviorClass::AddRef() {
    if (Owner != nullptr) return owner_root(Owner)->AddRef();
    return 0;
}
REIMPL_METHOD(0x1404c2ee0, BehaviorClass, AddRef);

std::uint32_t BehaviorClass::Release() {
    if (Owner != nullptr) return owner_root(Owner)->Release();
    return 0;
}
REIMPL_METHOD(0x1404c2f00, BehaviorClass, Release);

void* BehaviorClass::Get_Interface(std::int32_t id) {
    if (void* found = Get_Behavior_Interface(id)) return found;
    if (Owner != nullptr) return owner_root(Owner)->Get_Interface(id);
    return nullptr;
}
REIMPL_METHOD(0x1404c2f20, BehaviorClass, Get_Interface);

std::uint32_t BehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    (void)object;
    NextUpdateFrame = UpdateDelay + frame;
    return kUpdateResult;
}
REIMPL_METHOD(0x1404c2f70, BehaviorClass, Update);

// Behaviors with a period above one frame start at a random phase so that
// equal behaviors on many objects do not all update on the same frame.
void BehaviorClass::Attach_To_Object(GameObjectClass* object) {
    Owner = object;
    if (Get_Update_Period() > 1) {
        const std::int32_t offset = foundation::random_integer(
            engine::simulation::Random_State_Field<>(), 0, Get_Update_Period() - 1);
        NextUpdateFrame = offset + owner_frame(object);
    } else {
        NextUpdateFrame = 0;
    }
    Counter = 0;
}
REIMPL_METHOD(0x1404c2f90, BehaviorClass, Attach_To_Object);

void BehaviorClass::Reattach_To_Object(GameObjectClass* object) {
    Owner = object;
    if (NextUpdateFrame != 0) return;
    if (Get_Update_Period() > 1) {
        const std::int32_t offset = foundation::random_integer(
            engine::simulation::Random_State_Field<>(), 0, Get_Update_Period() - 1);
        NextUpdateFrame = offset + owner_frame(object);
    } else {
        NextUpdateFrame = 0;
    }
}
REIMPL_METHOD(0x1404c3000, BehaviorClass, Reattach_To_Object);

const void* BehaviorClass::Get_Owner_Record() {
    return static_cast<const void*>(leaf::Get_Cached_Owner_Value_KR(Owner));
}
REIMPL_METHOD(0x1404c3090, BehaviorClass, Get_Owner_Record);

void BehaviorClass::Count_Down() {
    std::int32_t next = Counter - 1;
    if (next < 1) next = 0;
    Counter = next;
}
REIMPL_METHOD(0x1404c30a0, BehaviorClass, Count_Down);

void BehaviorClass::Count_Up() {
    std::int32_t next = Counter + 1;
    if (next < 1) next = 0;
    Counter = next;
}
REIMPL_METHOD(0x1404c30b0, BehaviorClass, Count_Up);

// The generator subobject sits at +0x38 in the sending object; a null
// generator is passed on as a null sender.
void BehaviorClass::Receive_Signal(void* generator, std::int32_t signal, void* data) {
    void* sender = generator != nullptr ? static_cast<std::uint8_t*>(generator) - 0x38 : nullptr;
    if (signal == 1) {
        On_Signal_1(sender, data);
    } else if (signal == 0x28) {
        On_Signal_40(Owner, sender);
    }
}

// Receive_Signal lives in the SignalListenerClass vtable, which the load-time
// slot check does not cover, so it is registered through a free function that
// receives the listener subobject like the original and calls the method
// non-virtually.
namespace behaviors {
void Behavior_Receive_Signal(SignalListenerClass* listener, void* generator, std::int32_t signal,
                             void* data) {
    static_cast<BehaviorClass*>(listener)->BehaviorClass::Receive_Signal(generator, signal, data);
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c30c0, behaviors::Behavior_Receive_Signal);
