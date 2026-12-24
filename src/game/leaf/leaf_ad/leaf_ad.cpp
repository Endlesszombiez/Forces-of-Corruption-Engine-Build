#include "game/gameobject/game_object.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/events/ev_c/set_gui_index_event.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/statics/tiny_templates.hpp"
#include <bit>
#include "game/config/game_constants.hpp"
#include "game/events/queue.hpp"
// Leaf group ad: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include "game/players/registry_access.hpp"
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include "game/datapack/dp_c/radar_map_data_pack.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"

namespace {

// Shared: an object whose pointer at +0x100 is a child object (0x14039a350,
// 0x1403a04d0).
struct Owner_100 {
    std::uint8_t Pad0[0x100];
    void* Object_100;
};
static_assert(offsetof(Owner_100, Object_100) == 0x100);

// ---- 0x140373b30 ------------------------------------------------------------
// Original name unknown. Passes its own rcx through to 0x140373b50 (which
// returns a float), then scales the result by 0.5 and by 20.0.
float Scaled_Child_Value(void* self) {
    const float value = static_cast<float>(leaf::Get_Type_Footprint_YZ(self));
    return value * 0.5f * 20.0f;  // .rdata constants 0.5 and 20.0
}
REIMPL_REPLACE(0x140373b30, Scaled_Child_Value);

// ---- 0x140373ee0 / 0x140373fd0 ----------------------------------------------
// Original names unknown. Six range entries of 0x18 bytes at +0xad0. Each
// range runs over 0x18-byte records; the 8-byte value sits at record +8.
struct SlotRecord {
    std::uint64_t Field_0;
    std::uint64_t Value_8;
    std::uint64_t Field_10;
};
static_assert(sizeof(SlotRecord) == 0x18);

struct SlotRange {
    SlotRecord* Begin_0;
    SlotRecord* End_8;
    void* Unknown_10;
};
static_assert(sizeof(SlotRange) == 0x18);

struct SlotTableOwner {
    std::uint8_t Pad0[0xad0];
    SlotRange Slots_ad0[6];
};
static_assert(offsetof(SlotTableOwner, Slots_ad0) == 0xad0);

// Returns the record count of slot `slot` (0 for slot > 5). The count is the
// signed 64-bit quotient (End - Begin) / 0x18.
std::int64_t Slot_Record_Count(void* self, std::uint32_t slot) {
    if (slot > 5) {
        return 0;
    }
    auto* owner = static_cast<SlotTableOwner*>(self);
    const SlotRange& range = owner->Slots_ad0[slot];
    return static_cast<std::int64_t>(range.End_8 - range.Begin_0);
}
REIMPL_REPLACE(0x140373fd0, Slot_Record_Count);

// Returns Value_8 of record `index` in slot `slot`; 0 when the slot is
// invalid, the index is negative, or the index is past the end.
std::uint64_t Slot_Record_Value_At(void* self, std::uint32_t slot, std::int32_t index) {
    if (slot > 5 || index < 0) {
        return 0;
    }
    auto* owner = static_cast<SlotTableOwner*>(self);
    const SlotRange& range = owner->Slots_ad0[slot];
    const std::int32_t count = static_cast<std::int32_t>(range.End_8 - range.Begin_0);
    if (index >= count) {
        return 0;
    }
    return range.Begin_0[index].Value_8;
}
REIMPL_REPLACE(0x140373ee0, Slot_Record_Value_At);

// ---- 0x140374b90 ------------------------------------------------------------
// Original name unknown. Pointer vector at +0x1ab0 (begin) and +0x1ab8 (end).
// Returns element `index`, or null when the vector is empty, the index is
// negative or past the end, or the element is null.
struct PointerVectorOwner {
    std::uint8_t Pad0[0x1ab0];
    void** Begin_1ab0;
    void** End_1ab8;
};
static_assert(offsetof(PointerVectorOwner, Begin_1ab0) == 0x1ab0);
static_assert(offsetof(PointerVectorOwner, End_1ab8) == 0x1ab8);

void* Pointer_Vector_1ab0_At(void* self, std::int32_t index) {
    auto* owner = static_cast<PointerVectorOwner*>(self);
    const std::int64_t count = owner->End_1ab8 - owner->Begin_1ab0;
    if (count == 0 || index < 0 || static_cast<std::int32_t>(count) <= index) {
        return nullptr;
    }
    return owner->Begin_1ab0[index];  // a null element is returned as null
}
REIMPL_REPLACE(0x140374b90, Pointer_Vector_1ab0_At);

// ---- 0x140386120 ------------------------------------------------------------
// Original name unknown. index -1 returns the byte at +0x6f. Otherwise returns
// 1 when `index` is one of the int32 values in the array at +0x78 (count at
// +0x80), else 0.
struct IdListOwner {
    std::uint8_t Pad0[0x6f];
    std::uint8_t Byte_6f;
    std::uint8_t Pad70[0x78 - 0x70];
    std::int32_t* Ids_78;
    std::int32_t Count_80;
};
static_assert(offsetof(IdListOwner, Byte_6f) == 0x6f);
static_assert(offsetof(IdListOwner, Ids_78) == 0x78);
static_assert(offsetof(IdListOwner, Count_80) == 0x80);

std::uint32_t Byte_6f_Or_Id_Contained(void* self, std::int32_t index) {
    auto* owner = static_cast<IdListOwner*>(self);
    if (index == -1) {
        return owner->Byte_6f;
    }
    if (owner->Ids_78 != nullptr) {
        for (std::int32_t i = 0; i < owner->Count_80; ++i) {
            if (owner->Ids_78[i] == index) {
                return 1;
            }
        }
    }
    return 0;
}
REIMPL_REPLACE(0x140386120, Byte_6f_Or_Id_Contained);

// ---- 0x140387d20 ------------------------------------------------------------
// Original name unknown. When the object at +0x20 exists and its byte at +0x50
// is nonzero, stores `value` into the byte at +0xd0.
struct FlagTarget {
    std::uint8_t Pad0[0x50];
    std::uint8_t Flag_50;
};
static_assert(offsetof(FlagTarget, Flag_50) == 0x50);

struct FlagOwner_d0 {
    std::uint8_t Pad0[0x20];
    FlagTarget* Target_20;
    std::uint8_t Pad28[0xd0 - 0x28];
    std::uint8_t Byte_d0;
};
static_assert(offsetof(FlagOwner_d0, Target_20) == 0x20);
static_assert(offsetof(FlagOwner_d0, Byte_d0) == 0xd0);

void Set_Byte_d0_If_Target_Flag_50(void* self, std::uint8_t value) {
    auto* owner = static_cast<FlagOwner_d0*>(self);
    if (owner->Target_20 != nullptr && owner->Target_20->Flag_50 != 0) {
        owner->Byte_d0 = value;
    }
}
REIMPL_REPLACE(0x140387d20, Set_Byte_d0_If_Target_Flag_50);

// ---- 0x140390d90 ------------------------------------------------------------
// Original name unknown. Creates a 0x20-byte object at +0x200 when that
// pointer is null. The object is a RadarMapDataPackClass (constructor
// 0x140532990, recovered in datapack/dp_c), whose `this` is stored. A failed allocation stores null.
struct Owner_200 {
    std::uint8_t Pad0[0x200];
    void* Object_200;
};
static_assert(offsetof(Owner_200, Object_200) == 0x200);

void* Ensure_Object_200(void* self) {
    auto* owner = static_cast<Owner_200*>(self);
    if (owner->Object_200 != nullptr) return owner->Object_200;
    void* memory = reimpl::call<void*>(0x140769c58, std::size_t{0x20});
    void* result = memory ? ::new (memory) RadarMapDataPackClass() : nullptr;
    owner->Object_200 = result;
    return result;
}
REIMPL_REPLACE(0x140390d90, Ensure_Object_200);

// ---- 0x140392570 ------------------------------------------------------------
// Original name unknown. For each item of the list at +0x2d0 (count at +0x10,
// items at +8), if the item's kind (object at +0x20, int at +0x48) is in
// 5..10, clears the byte at item +0x6c and calls 0x140387b70(item, 0, 0).
struct KindRecord {
    std::uint8_t Pad0[0x48];
    std::int32_t Kind_48;
};
static_assert(offsetof(KindRecord, Kind_48) == 0x48);

struct ItemRecord {
    std::uint8_t Pad0[0x20];
    KindRecord* Kind_20;
    std::uint8_t Pad28[0x6c - 0x28];
    std::uint8_t Byte_6c;
};
static_assert(offsetof(ItemRecord, Kind_20) == 0x20);
static_assert(offsetof(ItemRecord, Byte_6c) == 0x6c);

struct ItemList {
    std::uint8_t Pad0[0x8];
    ItemRecord** Items_8;
    std::int32_t Count_10;
};
static_assert(offsetof(ItemList, Items_8) == 0x8);
static_assert(offsetof(ItemList, Count_10) == 0x10);

struct ItemListOwner {
    std::uint8_t Pad0[0x2d0];
    ItemList* List_2d0;
};
static_assert(offsetof(ItemListOwner, List_2d0) == 0x2d0);

void Clear_Byte_6c_For_Kinds_5_To_10(void* self) {
    auto* owner = static_cast<ItemListOwner*>(self);
    if (owner->List_2d0 == nullptr) {
        return;
    }
    const std::int32_t count = owner->List_2d0->Count_10;
    for (std::int32_t i = 0; i < count; ++i) {
        // The list pointer is reloaded on every pass, as in the original.
        ItemRecord* item = owner->List_2d0->Items_8[i];
        // (kind - 5) as unsigned <= 5 means kind is in 5..10.
        const std::uint32_t kind_offset = static_cast<std::uint32_t>(item->Kind_20->Kind_48) - 5u;
        if (kind_offset <= 5) {
            item->Byte_6c = 0;
            leaf::Set_Target_State_KR(static_cast<void*>(item), nullptr, nullptr);
        }
    }
}
REIMPL_REPLACE(0x140392570, Clear_Byte_6c_For_Kinds_5_To_10);

// ---- 0x140395b10 ------------------------------------------------------------
// Original name unknown. Returns -1 when the object at +0x2a0 is null;
// otherwise tail-calls 0x140264860 on that object (it returns the int at +0xf4).
struct Owner_2a0 {
    std::uint8_t Pad0[0x2a0];
    void* Object_2a0;
};
static_assert(offsetof(Owner_2a0, Object_2a0) == 0x2a0);

std::int32_t Object_2a0_Int_F4_Or_Minus_One(void* self) {
    auto* owner = static_cast<Owner_2a0*>(self);
    if (owner->Object_2a0 == nullptr) {
        return -1;
    }
    return (+[](void* receiver) -> std::int32_t { return std::bit_cast<std::int32_t>(::tiny::Get_Dword_Field<0xf4>(receiver)); })(owner->Object_2a0);
}
REIMPL_REPLACE(0x140395b10, Object_2a0_Int_F4_Or_Minus_One);

// ---- 0x14039a350 ------------------------------------------------------------
// Original name unknown. Returns 0 when the object at +0x100 is null; otherwise
// tail-calls 0x14037c520 with (object + 8). Only al is significant.
std::uint8_t Object_100_Flag_Plus8(void* self) {
    auto* owner = static_cast<Owner_100*>(self);
    if (owner->Object_100 == nullptr) {
        return 0;
    }
    return static_cast<std::uint8_t>(leaf::Any_Special_Ability_Accepts_MC(static_cast<std::uint8_t*>(owner->Object_100) + 8));
}
REIMPL_REPLACE(0x14039a350, Object_100_Flag_Plus8);

// ---- 0x14039b050 ------------------------------------------------------------
// Original name unknown. True when 0x1403972c0(self) returns a positive value.
bool Child_Total_Is_Positive(void* self) {
    return static_cast<std::int32_t>(leaf::Sum_Object_Value_VN(self)) > 0;
}
REIMPL_REPLACE(0x14039b050, Child_Total_Is_Positive);

// ---- 0x140397350 ------------------------------------------------------------
// Original name unknown. Ors together 0x1404c36b0(child) over the non-null
// entries of the child pointer array at +0x278 (count, a signed byte, at
// +0x288).
struct ChildOwner_278 {
    std::uint8_t Pad0[0x278];
    void** Children_278;
    std::uint8_t Pad280[0x288 - 0x280];
    std::int8_t Count_288;
};
static_assert(offsetof(ChildOwner_278, Children_278) == 0x278);
static_assert(offsetof(ChildOwner_278, Count_288) == 0x288);

std::uint32_t Or_Of_Child_Results(void* self) {
    auto* owner = static_cast<ChildOwner_278*>(self);
    std::uint32_t result = 0;
    for (std::int32_t i = 0; i < owner->Count_288; ++i) {
        void* child = owner->Children_278[i];
        if (child != nullptr) {
            result |= static_cast<std::uint32_t>(static_cast<std::int32_t>(leaf::BehaviorClass_Get_Override_MM(child)));
        }
    }
    return result;
}
REIMPL_REPLACE(0x140397350, Or_Of_Child_Results);

// ---- 0x14039fe20 ------------------------------------------------------------
// Original name unknown ("defeated the hero" report). When `other` has a hero
// whose byte at +0x13 or +0x14 is set, and self's int at +0x58 equals the id
// from 0x140294a70 over the global list at 0x140a16fd0, prints
// "%s defeated the hero %s!" with self's hero name and other's hero name.
// Debug_Printf is empty in the retail build; the call is kept.
struct HeroName {
    std::uint8_t Buf_0[0x10];
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
};
static_assert(sizeof(HeroName) == 0x20);

struct Hero {
    std::uint8_t Pad0[0x13];
    std::uint8_t Flag_13;
    std::uint8_t Flag_14;
    std::uint8_t Pad15[0xf8 - 0x15];
    HeroName Name_f8;
};
static_assert(offsetof(Hero, Flag_13) == 0x13);
static_assert(offsetof(Hero, Name_f8) == 0xf8);

struct HeroOwner {
    std::uint8_t Pad0[0x58];
    std::int32_t Int_58;
    std::uint8_t Pad5c[0x298 - 0x5c];
    Hero* Hero_298;
};
static_assert(offsetof(HeroOwner, Int_58) == 0x58);
static_assert(offsetof(HeroOwner, Hero_298) == 0x298);

// MSVC std::string layout: characters inline below 16, heap pointer otherwise.
const char* Hero_Name_Text(const Hero* hero) {
    const HeroName& name = hero->Name_f8;
    if (name.Capacity_18 > 0xf) {
        return *reinterpret_cast<const char* const*>(name.Buf_0);
    }
    return reinterpret_cast<const char*>(name.Buf_0);
}

void Report_Hero_Defeated(void* self, void* other) {
    auto* owner = static_cast<HeroOwner*>(self);
    auto* other_owner = static_cast<HeroOwner*>(other);
    if (other_owner == nullptr) {
        return;
    }
    Hero* other_hero = other_owner->Hero_298;
    if (other_hero == nullptr) {
        return;
    }
    if (other_hero->Flag_14 == 0 && other_hero->Flag_13 == 0) {
        return;
    }
    const std::int32_t id = static_cast<std::int32_t>(leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()));
    if (owner->Int_58 != id) {
        return;
    }
    Hero* self_hero = owner->Hero_298;
    if (self_hero == nullptr) {
        return;
    }
    Debug_Printf("%s defeated the hero %s!\012", Hero_Name_Text(self_hero), Hero_Name_Text(other_hero));
}
REIMPL_REPLACE(0x14039fe20, Report_Hero_Defeated);

// ---- 0x1403c2bf0 ------------------------------------------------------------
// Original name unknown. Returns the float at +0x3c, or 0.0 when the int at
// +0x44 is zero (the original returns through xmm0, so the result is float).
struct Float_Owner_3c {
    std::uint8_t Pad0[0x3c];
    float Float_3c;
    std::uint8_t Pad40[0x44 - 0x40];
    std::int32_t Int_44;
};
static_assert(offsetof(Float_Owner_3c, Float_3c) == 0x3c);
static_assert(offsetof(Float_Owner_3c, Int_44) == 0x44);

float Float_3c_If_Int_44_Nonzero(void* self) {
    auto* owner = static_cast<Float_Owner_3c*>(self);
    if (owner->Int_44 == 0) {
        return 0.0f;
    }
    return owner->Float_3c;
}
REIMPL_REPLACE(0x1403c2bf0, Float_3c_If_Int_44_Nonzero);

void Create_Record_And_Dispatch(void*, void* object, std::int32_t index) {
    leaf::Dispatch_GUI_Index_AD(object,index);
}
REIMPL_REPLACE(0x1403df5a0, Create_Record_And_Dispatch);

}  // namespace

namespace leaf {

void Dispatch_GUI_Index_AD(void* object, std::int32_t index) {
    auto* unit = static_cast<GameObjectClass*>(object);
    if (!unit) return;
    // The special slot is always synchronized. Other slots only replicate
    // when requested by the unit's GUI pack, including clears to -1.
    if (index == *engine::config::Game_Constants_Field<std::int32_t,0x120b0>() ||
        (unit->GUIData && unit->GUIData->Bytes_30[2])) {
        auto* event = events::Create_Set_GUI_Index_Event();
        Set_Dword_Pair_RV(event,unit->Unknown50,index);
        Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    }
    gameobject::Set_GUI_Index(unit,index);
}

// Tail-forwards to 0x14037cf20 with (object at self->+0x100 + 8, first).
// `first` is the rcx value on entry, which the original passes through. The
// original loads rax with `first` before the null tests, so the early exits
// return `first`.
void* Forward_To_Child_100_Plus8(void* first, void* self) {
    auto* owner = static_cast<Owner_100*>(self);
    if (owner == nullptr || owner->Object_100 == nullptr) {
        return first;
    }
    // Tail jump to 0x14037cf20, recovered as void (its rax is a leftover): 0.
    leaf::Notify_Abilities_UU(static_cast<std::uint8_t*>(owner->Object_100) + 8, first);
    return nullptr;
}
REIMPL_REPLACE(0x1403a04d0, Forward_To_Child_100_Plus8);

// Flags shared by 0x1403bed70: the init flag at +0x35 and the result at +0x36.
struct Flags_35 {
    std::uint8_t Pad0[0x35];
    std::uint8_t Init_35;
    std::uint8_t Result_36;
};
static_assert(offsetof(Flags_35, Init_35) == 0x35);
static_assert(offsetof(Flags_35, Result_36) == 0x36);

// Global vector at 0x140a16fd0 (begin at +0, end at +8, 8-byte entries).
struct GlobalList {
    std::uint64_t Begin_0;
    std::uint64_t End_8;
};
static_assert(sizeof(GlobalList) == 0x10);

struct GlobalEntry {
    std::uint8_t Pad0[0x62];
    std::uint8_t Flag_62;
    std::uint8_t Pad63[0x184 - 0x63];
    std::uint8_t Flag_184;
};
static_assert(offsetof(GlobalEntry, Flag_62) == 0x62);
static_assert(offsetof(GlobalEntry, Flag_184) == 0x184);

std::int32_t Global_List_Count() {
    const GlobalList* list = ::players::Primary_Field<GlobalList>();
    const std::int64_t bytes = static_cast<std::int64_t>(list->End_8) - static_cast<std::int64_t>(list->Begin_0);
    return static_cast<std::int32_t>(bytes >> 3);
}

void Update_Global_List_Flag_36(void* self) {
    auto* owner = static_cast<Flags_35*>(self);
    if (owner->Init_35 == 0) {
        // movss xmm1 holds the float at 0x140b169c8, a writable global read at run time.
        leaf::Set_Registry_Value_And_Scaled(static_cast<std::uint8_t*>(self) + 0x20, *engine::config::Game_Constants_Field<float,0x11c8>());
        owner->Init_35 = 1;
    }
    std::uint8_t all = 1;
    for (std::int32_t i = 0; i < Global_List_Count(); ++i) {
        auto* entry = static_cast<GlobalEntry*>(
            collision::Find_Owner_By_Index(::players::Primary_Field<void>(), i));
        if (entry != nullptr && entry->Flag_62 != 0) {
            all = static_cast<std::uint8_t>(all & entry->Flag_184);
        }
    }
    owner->Result_36 = all;
}
REIMPL_REPLACE(0x1403bed70, Update_Global_List_Flag_36);

// Pending object at +0xb0 with its flag byte at +8.
struct Pending_b0 {
    std::uint8_t Pad0[0x8];
    std::uint8_t Flag_8;
};
static_assert(offsetof(Pending_b0, Flag_8) == 0x8);

struct Owner_b0 {
    std::uint8_t Pad0[0xb0];
    Pending_b0* Pending_Ptr_b0;
};
static_assert(offsetof(Owner_b0, Pending_Ptr_b0) == 0xb0);

void Clear_Pending_If_Count_Matches(void* first, void* self, std::int32_t id) {
    auto* owner = static_cast<Owner_b0*>(self);
    Pending_b0* pending = owner->Pending_Ptr_b0;
    if (pending == nullptr || pending->Flag_8 == 0) {
        return;
    }
    if (id != static_cast<std::int32_t>(leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()))) {
        return;
    }
    leaf::Release_Selection_Models_PT(first, self);
    pending->Flag_8 = 0;
}
REIMPL_REPLACE(0x1403c1ce0, Clear_Pending_If_Count_Matches);

}  // namespace leaf

namespace leaf {
void* Pointer_Vector_1ab0_At(void* self, std::int32_t index) { return ::Pointer_Vector_1ab0_At(self, index); }
}

namespace leaf {
void Report_Hero_Defeated(void* self, void* other) { ::Report_Hero_Defeated(self, other); }
}
namespace leaf { std::uint32_t Or_Of_Child_Results(void* self) { return ::Or_Of_Child_Results(self); } }  // 0x140397350
namespace leaf { void Clear_Byte_6c_For_Kinds_5_To_10_Entry(void* self) { ::Clear_Byte_6c_For_Kinds_5_To_10(self); } }  // 0x140392570
namespace leaf { float Scaled_Child_Value_KY_Entry(void* self) { return ::Scaled_Child_Value(self); } }  // 0x140373b30

namespace leaf { std::uint32_t Byte_6f_Or_Id_Contained_LH(void* self, std::int32_t index) { return ::Byte_6f_Or_Id_Contained(self,index); } } // 0x140386120

namespace leaf { float Float_3c_If_Int_44_Nonzero_AD(void* self) { return ::Float_3c_If_Int_44_Nonzero(self); } }

std::uint8_t gameobject::Special_Ability_Accepts(void* object) { return ::Object_100_Flag_Plus8(object); }
