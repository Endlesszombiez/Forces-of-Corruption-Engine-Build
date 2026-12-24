#include "game/leaf/leaf_ge/typed_check.hpp"
#include "game/leaf/leaf_ae/record13.hpp"
#include "game/leaf/leaf_ge/membership_bridge.hpp"
// Leaf group ge: object-level routines that are same-shape twins of recovered
// functions in other groups (object typed checks, set insertion, notification,
// gadget message dispatch).
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include <bit>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"

namespace {

// Owner whose byte at +0x20 suppresses the typed checks when it is 1.
struct FlaggedOwnerGe {
    std::uint8_t Pad0[0x20];
    std::uint8_t Flag_20;
};
static_assert(offsetof(FlaggedOwnerGe, Flag_20) == 0x20);

// Local 0x20-byte temporary: the value at +0x8 and the flag at +0x10.
struct BoolTempGe {
    std::uint8_t Pad0[8];
    void* Value_08;
    bool Flag_10;
    std::uint8_t Pad11[0x0f];
};
static_assert(sizeof(BoolTempGe) == 0x20);
static_assert(offsetof(BoolTempGe, Value_08) == 0x8);
static_assert(offsetof(BoolTempGe, Flag_10) == 0x10);

struct SetOwner130Ge {
    std::uint8_t Pad0[0x130];
    std::uint8_t Set_130[1];
};
static_assert(offsetof(SetOwner130Ge, Set_130) == 0x130);

struct ListItemKeyGe {
    void* Vtable_0;
    std::uint8_t Pad8[0x10];
    std::uint8_t Key_18[1];
};
static_assert(offsetof(ListItemKeyGe, Key_18) == 0x18);

// Gadget message as the gadget dispatch builds it (layout of the recovered
// GadgetMessage in leaf_bs/gadget_dispatch.cpp).
struct GadgetMessageGe {
    std::int32_t Type;
    std::uint32_t Sender;
    std::uint32_t Value;
    std::uint8_t Flag;
    std::uint8_t Unknown0D[3];
    std::uint32_t First;
    std::uint32_t Second;
    float Scalar;
    std::uint8_t Unknown1C[4];
    std::wstring Text;
    GadgetMessageGe(std::int32_t type, std::uint8_t flag)
        : Type(type), Sender(0), Value(0), Flag(flag), First(0), Second(0), Scalar(0.0f), Text() {}
    ~GadgetMessageGe() {
        Sender = 0; Value = 0; Flag = 0; First = 0; Second = 0; Scalar = 0.0f;
        Type = -1; Text.clear();
    }
};
static_assert(offsetof(GadgetMessageGe, Scalar) == 0x18);
static_assert(offsetof(GadgetMessageGe, Text) == 0x20);
static_assert(sizeof(GadgetMessageGe) == 0x40);

struct GadgetInterfaceGe {
    virtual void Slot00() = 0; virtual void Slot01() = 0;
    virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0;
    virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Handle_Message(GadgetMessageGe* message) = 0;
};

struct EntryGe {
    std::int32_t Id;
    std::uint8_t Unknown04[0xdc];
    std::uint8_t Disabled;
};
static_assert(offsetof(EntryGe, Disabled) == 0xe0);
struct EntryNodeGe {
    EntryNodeGe* Next;
    EntryNodeGe* Previous;
    EntryGe* Value;
};
static_assert(offsetof(EntryNodeGe, Value) == 0x10);
struct EntryOwnerGe {
    std::uint8_t Unknown00[0x90];
    EntryNodeGe* Head;
    std::uint64_t Count;
};
static_assert(offsetof(EntryOwnerGe, Head) == 0x90);
static_assert(offsetof(EntryOwnerGe, Count) == 0x98);

GadgetInterfaceGe* Find_Gadget_Ge(void* object, std::int32_t id, const std::string* key) {
    auto* self = static_cast<EntryOwnerGe*>(object);
    if (self->Count == 0) return nullptr;
    for (auto* node = self->Head->Next; node != self->Head; node = node->Next) {
        EntryGe* entry = node->Value;
        if (entry->Disabled == 0 && entry->Id == id) {
            return static_cast<GadgetInterfaceGe*>(leaf::Find_Entry_By_Name(entry, key));
        }
    }
    return nullptr;
}

}  // namespace

namespace leaf_ge {

// 0x14037c9a0. Type-9 ability check with a 19-byte initialized record.
// Canonical cleanup clears the record only after a normal dispatcher return.
// The remaining local padding is not initialized; no exception cleanup is added.
bool Object_Typed_Check_9_With_Temp(void* self_void, void* object, std::uintptr_t value, bool flag) {
    if (static_cast<FlaggedOwnerGe*>(self_void)->Flag_20 == 1) {
        return false;
    }
    BoolTempGe temp;
    leaf::Zero_Record13_Return_Self_Entry(&temp);
    temp.Value_08 = reinterpret_cast<void*>(value);
    temp.Flag_10 = flag;
    const std::int32_t result = leaf::Execute_Matching_Abilities_AAC(self_void, std::int32_t{9}, object, &temp,
                                                                  nullptr, false);
    leaf::Zero_Record13_Entry(&temp);
    return result > 0;
}
REIMPL_REPLACE(0x14037c9a0, leaf_ge::Object_Typed_Check_9_With_Temp);

// 0x14029bfa0. Original name unknown. Same as Add_Item_To_Set_E8 (0x14029bfe0)
// with the set at owner+0x130 instead of +0xe8.
void Add_Item_To_Set_130(void* self, void* item) {
    if (item == nullptr) {
        return;
    }
    auto* set_owner = static_cast<SetOwner130Ge*>(self);
    auto* list_item = static_cast<ListItemKeyGe*>(item);
    if (static_cast<std::uint8_t>(leaf::Attach_Intrusive_Membership_BP(static_cast<void*>(&set_owner->Set_130),
                                   static_cast<void*>(&list_item->Key_18), std::uint8_t{1})) == 1) {
        void** vtable = *static_cast<void***>(item);
        reinterpret_cast<void (*)(void*)>(vtable[0])(item);
    }
}
REIMPL_REPLACE(0x14029bfa0, leaf_ge::Add_Item_To_Set_130);

// 0x1401c73d0. Original name unknown. Same as Dispatch_Gadget_Float23_BS
// (0x1401c9080) except the message type is 0x18 instead of 0x17.
void Dispatch_Gadget_Float24_Ge(void* self, std::int32_t id, const std::string* key, float value) {
    if (auto* gadget = Find_Gadget_Ge(self, id, key)) {
        GadgetMessageGe message(0x18, 0);
        message.Scalar = value;
        gadget->Handle_Message(&message);
    }
}
REIMPL_REPLACE(0x1401c73d0, leaf_ge::Dispatch_Gadget_Float24_Ge);

}  // namespace leaf_ge

namespace leaf {
void Add_Item_To_Set_130(void* owner, void* item) {
    leaf_ge::Add_Item_To_Set_130(owner, item);
}
}

namespace engine::ui {
void Set_Named_Progressbar_Progress(void* manager,std::uint32_t id,const void* name,float value) {
    leaf_ge::Dispatch_Gadget_Float24_Ge(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name),value);
}
}
