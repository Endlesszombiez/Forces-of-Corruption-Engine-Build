#include "game/behaviors/simple_i/team_behavior.hpp"

#include "game/gameobject/behavior_data.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"

namespace {

// The owner's team record at +0x110. Its type is not recovered yet.
std::uint8_t* owner_record(GameObjectClass* owner) {
    return *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(owner) + 0x110);
}

}  // namespace

TeamBehaviorClass::TeamBehaviorClass() {
    // Retain compiler-owned primary/refcount/listener tables.
}

TeamBehaviorClass::~TeamBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140404130, TeamBehaviorClass);

void* TeamBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140405200, TeamBehaviorClass, Get_Behavior_Interface);

std::uint32_t TeamBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Retain the existing native bounds-update owner in leaf_pk.
    return static_cast<std::uint32_t>(leaf::TeamBehaviorClass_Update_Bounds_PK(this, object, frame));
}

void TeamBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // A null object does nothing; otherwise the original tail-jumps to the
    // per-behavior data creator (0x140391100), recovered in gameobject.
    if (object != nullptr) gameobject::Create_Team_Data(object);
}
REIMPL_METHOD(0x1404046f0, TeamBehaviorClass, Initialize_Object);

const char* TeamBehaviorClass::Get_Name() {
    return "TeamBehaviorClass";
}
REIMPL_METHOD(0x140404a90, TeamBehaviorClass, Get_Name);

void TeamBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    if (std::uint8_t* record = owner_record(object)) {
        // Six fields of the record take the same 0x5d5e0b6b marker.
        *reinterpret_cast<std::uint32_t*>(record + 0xb0) = 0x5d5e0b6b;
        *reinterpret_cast<std::uint32_t*>(record + 0xb4) = 0x5d5e0b6b;
        *reinterpret_cast<std::uint32_t*>(record + 0xb8) = 0x5d5e0b6b;
        *reinterpret_cast<std::uint32_t*>(record + 0xa4) = 0x5d5e0b6b;
        *reinterpret_cast<std::uint32_t*>(record + 0xa8) = 0x5d5e0b6b;
        *reinterpret_cast<std::uint32_t*>(record + 0xac) = 0x5d5e0b6b;
        // The original tail-jumps here with the object's +0x2b8 pointer and
        // the object itself.
        auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
        void* pointer_2b8 = *reinterpret_cast<void**>(object_bytes + 0x2b8);
        leaf::Add_Item_Once_To_Set_178(pointer_2b8, object);
    }
}
REIMPL_METHOD(0x140405410, TeamBehaviorClass, Attach_To_Object);

void TeamBehaviorClass::Unknown_Slot_11(GameObjectClass* /*object*/) {
    // 0x1404047d0. Works on the owner's team record; a missing record does
    // nothing. The original's CFG guard call on the owner (0x14001fa90) is a
    // plain return and is not repeated.
    std::uint8_t* record = owner_record(Owner);
    if (record == nullptr) return;

    // With an object at record+0x30 and a nonzero id at record+0x3c, 0x140394e10
    // looks the id up in that object's table (+0x2d0). A found entry's int at
    // +0x18 goes to record+0x38; a null result leaves +0x38 unchanged.
    void* linked = *reinterpret_cast<void**>(record + 0x30);
    if (linked != nullptr) {
        const std::int32_t id = *reinterpret_cast<std::int32_t*>(record + 0x3c);
        if (id != 0) {
            auto* found = static_cast<std::uint8_t*>(leaf::Find_Listed_Entry_By_Id(linked, id));
            if (found != nullptr) {
                *reinterpret_cast<std::int32_t*>(record + 0x38) =
                    *reinterpret_cast<std::int32_t*>(found + 0x18);
            }
        }
    }
    *reinterpret_cast<std::int32_t*>(record + 0x3c) = 0;

    // The owner's +0x2b8 pointer and the owner go to 0x14029bc60, as in Attach.
    auto* owner_bytes = reinterpret_cast<std::uint8_t*>(Owner);
    void* pointer_2b8 = *reinterpret_cast<void**>(owner_bytes + 0x2b8);
    leaf::Add_Item_Once_To_Set_178(pointer_2b8, Owner);

    // Signal 0x28 goes from the signal generator to each entry of the list at
    // record+0x10 (count at +0x18). The entry's +0x38 is the target, or null
    // for a null entry. The count and list are read again on every pass, as
    // the original does.
    for (std::int32_t i = 0; i < *reinterpret_cast<std::int32_t*>(record + 0x18); ++i) {
        void** list = *reinterpret_cast<void***>(record + 0x10);
        auto* entry = static_cast<std::uint8_t*>(list[i]);
        std::uint8_t* target = entry != nullptr ? entry + 0x38 : nullptr;
        void* generator = statics::Signal_Generator();
        leaf::Attach_Signal_If_Present_QP(generator, target,
                           reinterpret_cast<void*>(reinterpret_cast<std::uint8_t*>(this) + 0x18),
                           std::int32_t{0x28});
    }

    // The node at record+0x50 moves to record+0x58 and its successor at
    // node+0x1e58 becomes record+0x50, when that successor exists.
    std::uint8_t* node = *reinterpret_cast<std::uint8_t**>(record + 0x50);
    if (node != nullptr && *reinterpret_cast<std::uint8_t**>(node + 0x1e58) != nullptr) {
        *reinterpret_cast<std::uint8_t**>(record + 0x58) = node;
        *reinterpret_cast<std::uint8_t**>(record + 0x50) = *reinterpret_cast<std::uint8_t**>(node + 0x1e58);
    }
}
REIMPL_METHOD(0x1404047d0, TeamBehaviorClass, Unknown_Slot_11);

void TeamBehaviorClass::Unknown_Slot_15() {
    // Clears the record's count at +0x18 when it is positive. No null check
    // on the record, as in the original.
    std::uint8_t* record = owner_record(Owner);
    auto* count = reinterpret_cast<std::int32_t*>(record + 0x18);
    if (*count > 0) *count = 0;
}
REIMPL_METHOD(0x1404064f0, TeamBehaviorClass, Unknown_Slot_15);

void TeamBehaviorClass::Remove_Team_Member(void* sender) {
    // 0x1404058c0. The owner's team record (+0x110) holds the member list at
    // +0x10 (count at +0x18); the sender is removed from it when listed. The
    // CFG guard call on the owner (0x14001fa90) is a plain return and is not
    // repeated.
    std::uint8_t* record = owner_record(Owner);
    if (record == nullptr) return;
    auto* self_bytes = reinterpret_cast<std::uint8_t*>(this);

    std::int32_t index = -1;
    void** list = *reinterpret_cast<void***>(record + 0x10);
    if (list != nullptr) {
        const std::int32_t count = *reinterpret_cast<std::int32_t*>(record + 0x18);
        for (std::int32_t k = 0; k < count; ++k) {
            if (list[k] == sender) {
                index = k;
                break;
            }
        }
    }

    if (index != -1) {
        // Signal 0x28 goes from the generator to the sender (null when the
        // sender is null), with this behavior's listener at +0x18.
        std::uint8_t* target =
            sender != nullptr ? static_cast<std::uint8_t*>(sender) + 0x38 : nullptr;
        void* generator = statics::Signal_Generator();
        leaf::Find_Dword_Key_Or_Return_Self_JZ_Call(generator, target, self_bytes + 0x18, std::int32_t{0x28});

        // A sender still in the record's list at +0x8 base (that is, +0x10 with
        // count +0x18) loses its linked object (0x1403a8f80 with null).
        void* item = sender;
        if (static_cast<bool>(leaf::Remove_First_Vector_Pointer_BV(record + 8, &item))) {
            gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(sender), nullptr);
        }

        if (index == 0) {
            // The first member leaving: 0x140406230 runs when the count is not
            // negative.
            if (*reinterpret_cast<std::int32_t*>(record + 0x18) >= 0) {
                leaf::Ensure_Squad_Leader_Locomotor_PY(this);
            }
        } else if (*reinterpret_cast<std::int8_t*>(static_cast<std::uint8_t*>(sender) + 0x333) != -1) {
            // Otherwise the first member's Get_Interface(0x15) runs (its result
            // only goes to the CFG guard).
            void** current = *reinterpret_cast<void***>(record + 0x10);
            reinterpret_cast<IRootClass*>(current[0])->Get_Interface(0x15);
        }

        // Average update. Non-empty team: the record's point at +0x60 (three
        // floats) is scaled by (count+1), the entry at index count+1 of the
        // vector at +0x50 is subtracted, and the result is divided by count.
        // Empty team: the point is cleared.
        const std::int32_t count = *reinterpret_cast<std::int32_t*>(record + 0x18);
        if (count == 0) {
            *reinterpret_cast<std::uint64_t*>(record + 0x60) = 0;
            *reinterpret_cast<std::uint32_t*>(record + 0x68) = 0;
        } else {
            float* point = reinterpret_cast<float*>(record + 0x60);
            const float scale = static_cast<float>(count + 1);
            point[0] = scale * point[0];
            point[1] = scale * point[1];
            point[2] = scale * point[2];
            float removed_buffer[3];
            // 0x1403742c0 copies element count+1 of the 12-byte array held at
            // record+0x50 into the buffer and returns the buffer.
            const float* removed = static_cast<float*>(leaf::Int_Triple_Table_Get(*reinterpret_cast<void**>(record + 0x50),
                                                        removed_buffer, std::int32_t{count + 1}));
            point[0] = point[0] - removed[0];
            point[1] = point[1] - removed[1];
            point[2] = point[2] - removed[2];
            const float inverse = 1.0f / static_cast<float>(count);
            point[0] = inverse * point[0];
            point[1] = inverse * point[1];
            point[2] = inverse * point[2];

            // The entry at `index` leaves the 12-byte vector at +0x70 (count
            // at +0x80) through 0x140405550, and the count drops by one.
            const std::int32_t size_80 = *reinterpret_cast<std::int32_t*>(record + 0x80);
            if (index >= 0 && index < size_80) {
                leaf::Relocate_Triples_QK(record + 0x70, index, index + 1,
                                   std::int32_t{size_80 - index - 1});
                --*reinterpret_cast<std::int32_t*>(record + 0x80);
            }
        }
    }

    // With no members left, 0x140220ed0 runs on the generator with the owner's
    // +0x38 (null for no owner) and 0x25, then 0x140391310 with the owner.
    if (*reinterpret_cast<std::int32_t*>(record + 0x18) == 0) {
        auto* owner_bytes = reinterpret_cast<std::uint8_t*>(Owner);
        std::uint8_t* target = owner_bytes != nullptr ? owner_bytes + 0x38 : nullptr;
        void* generator = statics::Signal_Generator();
        leaf::Dispatch_Optional_Signal_UB(generator, target, std::int32_t{0x25}, 0);  // r9 = 0
        leaf::Destroy_Object_ZI(Owner, true);
    }
}
REIMPL_METHOD(0x1404058c0, TeamBehaviorClass, Remove_Team_Member);

void TeamBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    std::uint8_t* record = owner_record(owner);
    // The list at record+0x10 holds pointers, its count at record+0x18. When
    // the sender is in the list, Remove_Team_Member (0x1404058c0) runs.
    auto* list = *reinterpret_cast<void***>(record + 0x10);
    if (list != nullptr) {
        const std::int32_t count = *reinterpret_cast<std::int32_t*>(record + 0x18);
        for (std::int32_t i = 0; i < count; ++i) {
            if (list[i] == sender) {
                Remove_Team_Member(sender);
                break;
            }
        }
    }
    // A link at record+0x30 to the sender is cleared; its record+0x38 becomes -1.
    if (*reinterpret_cast<void**>(record + 0x30) == sender) {
        *reinterpret_cast<void**>(record + 0x30) = nullptr;
        *reinterpret_cast<std::int32_t*>(record + 0x38) = -1;
    }
}
REIMPL_METHOD(0x140404750, TeamBehaviorClass, On_Signal_40);

namespace behaviors {
BehaviorClass* Create_Team_Behavior() {
    return new TeamBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140404700, behaviors::Create_Team_Behavior);
