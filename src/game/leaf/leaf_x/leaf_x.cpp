#include "game/modes/terrain_grid.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_x/planet_progress.hpp"
#include "game/io/story_log.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/sfx_event_reference.hpp"
// Leaf group x: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <xmmintrin.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <string>

#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"

class GameObjectTypeClass;

namespace {

// Global pointer at 0x140b15418 to a game record that is not recovered yet.
// Only the fields used by this group are named.
struct GlobalGameRecord {
    std::uint8_t Pad_00[0x10];
    std::int32_t Int_10;
    std::uint8_t Pad_14[0x4];
    void* Ptr_18;
    void* Ptr_20;
};
static_assert(offsetof(GlobalGameRecord, Int_10) == 0x10);
static_assert(offsetof(GlobalGameRecord, Ptr_18) == 0x18);
static_assert(offsetof(GlobalGameRecord, Ptr_20) == 0x20);

GlobalGameRecord* Global_Game_Record() {
    return *engine::modes::Manager_Field<GlobalGameRecord*,0x38>();
}

// Destroys the std::string at `self` (the destructor frees heap storage the
// same way the original tidy does) and leaves it as an empty small string:
// size 0, capacity 15, first byte 0.
using StringType = std::string;
void Tidy_String_At(void* self) {
    auto* text = static_cast<StringType*>(self);
    text->~StringType();
    new (self) std::string();
}

// ---- 0x1404b7e20 ----------------------------------------------------------
// Original name unknown. Returns how far `value` lies between the counters at
// +0x2e8 (lower) and +0x2ec (upper), as a float clamped to [0, 1]. Returns 1.0
// when upper is 0 or equal to lower, and 0.0 when lower is above upper. When
// value is 0 and the global record exists, its +0x10 int is used instead. The
// differences are 32-bit unsigned and converted as zero-extended values, so a
// value below lower gives a huge quotient that clamps to 1.0.
struct RatioCounters {
    std::uint8_t Pad_00[0x2e8];
    std::uint32_t Lower_2e8;
    std::uint32_t Upper_2ec;
};
static_assert(offsetof(RatioCounters, Lower_2e8) == 0x2e8);
static_assert(offsetof(RatioCounters, Upper_2ec) == 0x2ec);

float Progress_Between_Lower_And_Upper(void* self, std::uint32_t value) {
    auto* counters = static_cast<RatioCounters*>(self);
    const std::uint32_t upper = counters->Upper_2ec;
    const std::uint32_t lower = counters->Lower_2e8;
    if (upper == 0 || lower == upper) {
        return 1.0f;  // the constant at 0x1407ffaf8 is 1.0f
    }
    if (lower > upper) {
        return 0.0f;
    }
    if (value == 0) {
        GlobalGameRecord* record = Global_Game_Record();
        if (record != nullptr) {
            value = static_cast<std::uint32_t>(record->Int_10);
        }
    }
    const auto numerator_bits = static_cast<std::uint32_t>(value - lower);
    const auto denominator_bits = static_cast<std::uint32_t>(upper - lower);
    const float numerator = static_cast<float>(static_cast<std::int64_t>(numerator_bits));
    const float denominator = static_cast<float>(static_cast<std::int64_t>(denominator_bits));
    const float ratio = numerator / denominator;
    if (0.0f > ratio) {
        return 0.0f;
    }
    // minss xmm0 (1.0f), ratio: the smaller of the two, NaN gives ratio.
    const float one = 1.0f;
    return one < ratio ? one : ratio;
}
REIMPL_REPLACE(0x1404b7e20, Progress_Between_Lower_And_Upper);

// ---- 0x1404c4920 ----------------------------------------------------------
// Original name unknown. Assigns `source` to the object through 0x1404c4880
// (rdx is passed through untouched), sets the byte at +0x18 to 1 and returns
// the object.
struct FlagOwner18 {
    std::uint8_t Pad_00[0x18];
    std::uint8_t Flag_18;
};
static_assert(offsetof(FlagOwner18, Flag_18) == 0x18);

void* Assign_And_Set_Flag_18(void* self, const void* source) {
    leaf::Assign_String_Entry_Vector_BX(self, source);
    static_cast<FlagOwner18*>(self)->Flag_18 = 1;
    return self;
}
REIMPL_REPLACE(0x1404c4920, Assign_And_Set_Flag_18);

// ---- 0x1404c4640 and 0x1404c46f0 ------------------------------------------
// Original names unknown. Each removes the object's address from one global
// registry (0x140a2bb78 or 0x140a2bb60, through 0x1400474a0), then destroys the
// std::string stored at the start of the object.
void Unregister_From_Registry_And_Tidy_String(void* registry, void* self) {
    void* key = self;
    leaf::Remove_First_Vector_Pointer_BV(registry, &key);
    Tidy_String_At(self);
}

void Unregister_From_Registry_A_And_Clear_String(void* self) {
    foundation::Destroy_Named_Reference(self,foundation::Named_Reference_Kind::Faction);
}
REIMPL_REPLACE(0x1404c4640, Unregister_From_Registry_A_And_Clear_String);

void Unregister_From_Registry_B_And_Clear_String(void* self) {
    audio::Destroy_Music_Reference(self);
}
REIMPL_REPLACE(0x1404c46f0, Unregister_From_Registry_B_And_Clear_String);

// 0x1404c4800: SpeechEventReferenceClass uses its own registry.
void Unregister_From_Registry_C_And_Clear_String(void* self) {
    foundation::Destroy_Named_Reference(self,foundation::Named_Reference_Kind::Speech);
}
REIMPL_REPLACE(0x1404c4800, Unregister_From_Registry_C_And_Clear_String);

// ---- 0x140522d70 ----------------------------------------------------------
// Original name unknown. Initializes an object with two DynamicVectorClass
// members of GameObjectTypeClass pointers (vtable 0x1408159d8) and an empty
// std::string. Returns the object.
struct TwoVectorRecord {
    std::int32_t Field_00;
    std::int32_t Field_04;
    DynamicVectorClass<const GameObjectTypeClass*> First_08;
    std::int32_t Field_20;
    std::int32_t Field_24;
    std::int32_t Field_28;
    DynamicVectorClass<const GameObjectTypeClass*> Second_30;
    std::uint64_t Name_Buf_48;      // first qword of the string buffer
    std::uint8_t Name_Buf_Rest_50[8];  // never written by the original
    std::uint64_t Name_Size_58;
    std::uint64_t Name_Capacity_60;
};
static_assert(offsetof(TwoVectorRecord, First_08) == 0x8);
static_assert(offsetof(TwoVectorRecord, Field_20) == 0x20);
static_assert(offsetof(TwoVectorRecord, Field_24) == 0x24);
static_assert(offsetof(TwoVectorRecord, Field_28) == 0x28);
static_assert(offsetof(TwoVectorRecord, Second_30) == 0x30);
static_assert(offsetof(TwoVectorRecord, Name_Buf_48) == 0x48);
static_assert(offsetof(TwoVectorRecord, Name_Size_58) == 0x58);
static_assert(offsetof(TwoVectorRecord, Name_Capacity_60) == 0x60);

void Init_Empty_Vector(DynamicVectorClass<const GameObjectTypeClass*>* vector) {
    engine::ui::Install_Command_Vector(vector,engine::ui::CommandVector::Types);
    vector->Vector = nullptr;
    vector->ActiveCount = 0;
    vector->VectorMax = 0;
    vector->IsAllocated = -1;  // one-bit field holding the bit pattern 1 (bit 31 set)
}

void* Init_Object_With_Two_Vectors_And_Name(void* self) {
    auto* record = static_cast<TwoVectorRecord*>(self);
    record->Field_00 = -1;
    record->Field_04 = 0;
    Init_Empty_Vector(&record->First_08);
    record->Field_20 = 0;
    record->Field_24 = -1;
    record->Field_28 = 0;
    Init_Empty_Vector(&record->Second_30);
    record->Name_Buf_48 = 0;
    record->Name_Size_58 = 0;
    record->Name_Capacity_60 = 0xf;
    return self;
}
REIMPL_REPLACE(0x140522d70, Init_Object_With_Two_Vectors_And_Name);

// ---- 0x140530aa0 ----------------------------------------------------------
// Body of LogWindowItem's destructor (RTTI-confirmed vtable 0x140890ba0): sets
// the vtable, tidies the string at +0x80, calls 0x140066600 on the member at
// +0x68, then tail-calls the base destructor 0x1405f5eb0.
struct LogWindowItemLayout {
    void* VTable_00;
    std::uint8_t Pad_08[0x60];
    std::uint8_t Member_68[0x18];  // size not established; only its address is used
    std::uint8_t Name_80[0x20];    // std::string storage
};
static_assert(offsetof(LogWindowItemLayout, Member_68) == 0x68);
static_assert(offsetof(LogWindowItemLayout, Name_80) == 0x80);

void LogWindowItem_Base_Dtor_Body(void* self) {engine::story_log::Destroy_Window(self);}
REIMPL_REPLACE(0x140530aa0, LogWindowItem_Base_Dtor_Body);

// ---- 0x140539470 ----------------------------------------------------------
// Original name unknown. Looks up `object`'s mask record (0x140538460(self,
// object), +0x50). When `object` passes 0x1405394e0 against `self`, it
// calls 0x140220eb0 with the value from 0x140058570, object+0x38, self and 16,
// then applies the mask found through 0x140538460 (+0x50) with 0x140539040.
struct MaskLookup {
    std::uint8_t Pad_00[0x50];
    std::uint32_t Mask_50;
};
static_assert(offsetof(MaskLookup, Mask_50) == 0x50);

struct MaskedObject {
    std::uint8_t Pad_00[0x38];
    std::uint8_t Block_38[0x10];  // size not established; only its address is used
};
static_assert(offsetof(MaskedObject, Block_38) == 0x38);

void Apply_Mask_When_Object_Matches(void* self, void* object) {
    if (object == nullptr) {
        return;
    }
    auto* lookup = static_cast<MaskLookup*>(static_cast<void*>(leaf::Find_Int_Keyed_Value_By_Object_JM(self, object)));
    std::uint32_t mask = 0;
    if (lookup != nullptr) {
        mask = lookup->Mask_50;
    }
    if (!static_cast<bool>(leaf::Remove_Waypoint_Entry_WA(self, object))) {
        return;
    }
    const auto value = reinterpret_cast<std::uintptr_t>(engine::signals::Get_Dispatcher());
    auto* masked = static_cast<MaskedObject*>(object);
    leaf::Find_Dword_Key_Or_Return_Self_JZ_Call(value, static_cast<void*>(masked->Block_38), self, std::uint32_t{16});
    leaf::Mark_First_Entry_For_Each_Bit(self, mask);
}
REIMPL_REPLACE(0x140539470, Apply_Mask_When_Object_Matches);

// ---- 0x140540140 ----------------------------------------------------------
// Original name unknown. Returns true when `object` is null, its type record
// (from 0x1403973b0) is null, or the type record's mask at +0x1648 shares a bit
// with the mask at self+0x408. A zero type mask also prints an error (the
// Debug_Printf call is empty in retail; its argument is still computed).
struct TypeRecord {
    std::uint8_t Pad_00[0xf8];
    std::string Name_f8;
    std::uint8_t Pad_118[0x1648 - 0x118];
    std::uint64_t Mask_1648;
};
static_assert(offsetof(TypeRecord, Mask_1648) == 0x1648);

struct CategoryMaskOwner {
    std::uint8_t Pad_00[0x408];
    std::uint64_t Mask_408;
};
static_assert(offsetof(CategoryMaskOwner, Mask_408) == 0x408);

bool Object_Category_Mask_Check(void* self, void* object) {
    if (object == nullptr) {
        return true;
    }
    if (static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(object)) == nullptr) {
        return true;
    }
    auto* type = static_cast<TypeRecord*>(static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(object)));
    const std::uint64_t type_mask = type->Mask_1648;
    if (type_mask == 0) {
        auto* type_again = static_cast<TypeRecord*>(static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(object)));
        Debug_Printf("Error: Object type %s has no XML category mask assigned to it.\012", type_again->Name_f8.c_str());
    }
    return (static_cast<CategoryMaskOwner*>(self)->Mask_408 & type_mask) != 0;
}
REIMPL_REPLACE(0x140540140, Object_Category_Mask_Check);

// ---- 0x1405680b0 ----------------------------------------------------------
// Original name unknown. Returns true when the object is not excluded: the
// byte at +0x348 is 0xff or the sub-object at +0x298 has nonzero bytes at +0x41
// and +0x6b; the byte at +0x3a7 is not 1; flag 0x40 of +0x3a0 is clear; 0x140397060
// returns false; +0x3b4 is not 1; and either +0x361 is 0xff or +0x38e is not 0xff.
struct FlagSub {
    std::uint8_t Pad_00[0x41];
    std::uint8_t Byte_41;
    std::uint8_t Pad_42[0x29];
    std::uint8_t Byte_6b;
};
static_assert(offsetof(FlagSub, Byte_41) == 0x41);
static_assert(offsetof(FlagSub, Byte_6b) == 0x6b);

struct FlagObject {
    std::uint8_t Pad_000[0x298];
    FlagSub* Sub_298;
    std::uint8_t Pad_2a0[0xa8];
    std::uint8_t Byte_348;
    std::uint8_t Pad_349[0x18];
    std::uint8_t Byte_361;
    std::uint8_t Pad_362[0x2c];
    std::uint8_t Byte_38e;
    std::uint8_t Pad_38f[0x11];
    std::uint8_t Byte_3a0;
    std::uint8_t Pad_3a1[0x6];
    std::uint8_t Byte_3a7;
    std::uint8_t Pad_3a8[0xc];
    std::uint8_t Byte_3b4;
};
static_assert(offsetof(FlagObject, Sub_298) == 0x298);
static_assert(offsetof(FlagObject, Byte_348) == 0x348);
static_assert(offsetof(FlagObject, Byte_361) == 0x361);
static_assert(offsetof(FlagObject, Byte_38e) == 0x38e);
static_assert(offsetof(FlagObject, Byte_3a0) == 0x3a0);
static_assert(offsetof(FlagObject, Byte_3a7) == 0x3a7);
static_assert(offsetof(FlagObject, Byte_3b4) == 0x3b4);

bool Object_Action_Allowed_Check(void* self) {
    if (self == nullptr) {
        return false;
    }
    auto* object = static_cast<FlagObject*>(self);
    if (object->Byte_348 == 0xff) {
        const FlagSub* sub = object->Sub_298;
        if (sub->Byte_41 == 0 || sub->Byte_6b == 0) {
            return false;
        }
    }
    if (object->Byte_3a7 == 1) {
        return false;
    }
    if ((object->Byte_3a0 & 0x40) != 0) {
        return false;
    }
    if (static_cast<bool>(leaf::Is_In_2b0_C8_List(self))) {
        return false;
    }
    if (object->Byte_3b4 == 1) {
        return false;
    }
    if (object->Byte_361 == 0xff) {
        return true;
    }
    return object->Byte_38e != 0xff;
}
REIMPL_REPLACE(0x1405680b0, Object_Action_Allowed_Check);

// ---- 0x140556960 ----------------------------------------------------------
// Original name unknown. The owner holds a vector of 0x70-byte elements (begin
// at +0x138, end at +0x140). Let n be the signed element count. Returns the
// element at index n-2 when n is above 1 (unsigned compare), else null.
struct Element112Owner {
    std::uint8_t Pad_000[0x138];
    std::uint8_t* Begin_138;
    std::uint8_t* End_140;
};
static_assert(offsetof(Element112Owner, Begin_138) == 0x138);
static_assert(offsetof(Element112Owner, End_140) == 0x140);

void* Element_Before_Last_Or_Null(void* self) {
    auto* owner = static_cast<Element112Owner*>(self);
    const auto bytes = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(owner->End_140) -
                                                 reinterpret_cast<std::uintptr_t>(owner->Begin_138));
    const std::int64_t count = bytes / 0x70;
    if (static_cast<std::uint64_t>(count) > 1) {
        return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(owner->Begin_138) +
                                       static_cast<std::uint64_t>(count - 2) * 0x70);
    }
    return nullptr;
}
REIMPL_REPLACE(0x140556960, Element_Before_Last_Or_Null);

// ---- 0x14066fca0 ----------------------------------------------------------
// Original name unknown. Returns the 32-bit field at +0x18 of the element at
// `index` in the pointer table at owner+0x10 (index is sign-extended).
struct PointerTableOwner {
    std::uint8_t Pad_00[0x10];
    void** Items_10;
};
static_assert(offsetof(PointerTableOwner, Items_10) == 0x10);

struct PointerTableItem {
    std::uint8_t Pad_00[0x18];
    std::int32_t Field_18;
};
static_assert(offsetof(PointerTableItem, Field_18) == 0x18);

std::int32_t Pointer_Table_Item_Field_18(void* self, std::int32_t index) {
    auto* owner = static_cast<PointerTableOwner*>(self);
    auto* item = static_cast<PointerTableItem*>(owner->Items_10[static_cast<std::int64_t>(index)]);
    return item->Field_18;
}
REIMPL_REPLACE(0x14066fca0, Pointer_Table_Item_Field_18);

// ---- 0x14067f080 ----------------------------------------------------------
// Original name unknown. Resolves the objects whose ids are at +0x7c and +0x80
// through 0x1402aca60 (on the global record's +0x18 pointer). Each found object
// gives a float from 0x140370f00 stored at +0x84 and +0x88 (0.0 when not found);
// the word at +0xbd is cleared.
struct IdPairOwner {
    std::uint8_t Pad_00[0x7c];
    std::int32_t Id_7c;
    std::int32_t Id_80;
    float Value_84;
    float Value_88;
    std::uint8_t Pad_8c[0x31];
    std::uint8_t Word_bd_Lo;  // the original stores a 16-bit zero at +0xbd
    std::uint8_t Word_be_Hi;
};
static_assert(offsetof(IdPairOwner, Id_7c) == 0x7c);
static_assert(offsetof(IdPairOwner, Value_84) == 0x84);
static_assert(offsetof(IdPairOwner, Value_88) == 0x88);
static_assert(offsetof(IdPairOwner, Word_bd_Lo) == 0xbd);

struct ResolvedObject {
    std::uint8_t Pad_000[0x298];
    void* Sub_298;
};
static_assert(offsetof(ResolvedObject, Sub_298) == 0x298);

void Resolve_Two_Ids_To_Float_Values(void* self) {
    auto* owner = static_cast<IdPairOwner*>(self);
    void* first = collision::Find_Object_By_Id(Global_Game_Record()->Ptr_18, static_cast<std::uint32_t>(owner->Id_7c));
    void* second = collision::Find_Object_By_Id(Global_Game_Record()->Ptr_18, static_cast<std::uint32_t>(owner->Id_80));
    owner->Value_84 = 0.0f;
    if (first != nullptr) {
        auto* object = static_cast<ResolvedObject*>(first);
        owner->Value_84 = collision::Collision_Type_Speed(object->Sub_298, first);
    }
    owner->Value_88 = 0.0f;
    if (second != nullptr) {
        auto* object = static_cast<ResolvedObject*>(second);
        owner->Value_88 = collision::Collision_Type_Speed(object->Sub_298, second);
    }
    owner->Word_bd_Lo = 0;
    owner->Word_be_Hi = 0;
}
REIMPL_REPLACE(0x14067f080, Resolve_Two_Ids_To_Float_Values);

// ---- 0x14073cab0 ----------------------------------------------------------
// Original name unknown. When the byte at +0x55 is set, calls 0x14073bc50 with
// edx 0, then returns the byte at +0x40 zero-extended.
struct ByteFlagOwner {
    std::uint8_t Pad_00[0x40];
    std::uint8_t Byte_40;
    std::uint8_t Pad_41[0x14];
    std::uint8_t Byte_55;
};
static_assert(offsetof(ByteFlagOwner, Byte_40) == 0x40);
static_assert(offsetof(ByteFlagOwner, Byte_55) == 0x55);

std::uint32_t Get_Byte_40_After_Optional_Refresh(void* self) {
    auto* owner = static_cast<ByteFlagOwner*>(self);
    if (owner->Byte_55 != 0) {
        leaf::Recompute_Group_Path_AAF(self, std::uint32_t{0});
    }
    return static_cast<std::uint32_t>(owner->Byte_40);
}
REIMPL_REPLACE(0x14073cab0, Get_Byte_40_After_Optional_Refresh);

// ---- 0x1404f4610 (leaf) ---------------------------------------------------
// Returns true when every non-null entry of the pointer list at object+0xc8 passes
// the predicate 0x1403a9760. An empty or missing list gives false. The first
// argument is never read by the original (it is rcx); it is kept for the ABI.
struct PointerItemList {
    std::uint8_t Pad_00[0x10];
    void** Items_10;
    std::int32_t Count_18;
};
static_assert(offsetof(PointerItemList, Items_10) == 0x10);
static_assert(offsetof(PointerItemList, Count_18) == 0x18);

struct PointerListHolder {
    std::uint8_t Pad_00[0xc8];
    PointerItemList* List_c8;
};
static_assert(offsetof(PointerListHolder, List_c8) == 0xc8);

// ---- 0x14050eeb0 ----------------------------------------------------------
// Original name unknown. Converts a point and the object's +0x78/+0x7c position
// to grid cells (cell = int((bias + coordinate) / scale), with the constants at
// 0x140b36ba0/ba4 (bias) and 0x140b36b98/b9c (scale), read at run time), then
// calls 0x14050ecd0 with the object's two ints from its sub-object at +0x298
// (+0x1688 and +0x1698). Returns the result of 0x14050ecd0.
struct CellSubRecord {
    std::uint8_t Pad_000[0x1688];
    std::int32_t Int_1688;
    std::uint8_t Pad_168c[0xc];
    std::int32_t Int_1698;
};
static_assert(offsetof(CellSubRecord, Int_1688) == 0x1688);
static_assert(offsetof(CellSubRecord, Int_1698) == 0x1698);

struct CellSourceObject {
    std::uint8_t Pad_00[0x78];
    float X_78;
    float Y_7c;
    std::uint8_t Pad_80[0x218];
    CellSubRecord* Sub_298;
};
static_assert(offsetof(CellSourceObject, X_78) == 0x78);
static_assert(offsetof(CellSourceObject, Y_7c) == 0x7c);
static_assert(offsetof(CellSourceObject, Sub_298) == 0x298);

std::int32_t Truncate_To_Int(float value) {
    return _mm_cvttss_si32(_mm_set_ss(value));
}

bool Convert_Point_And_Object_To_Cells_And_Test(void* context, void* object, const float* point) {
    auto* source = static_cast<CellSourceObject*>(object);
    const float bias_x = engine::modes::Terrain_Grid().Offset_X;
    const float bias_y = engine::modes::Terrain_Grid().Offset_Y;
    const float scale_x = engine::modes::Terrain_Grid().Cell_Width;
    const float scale_y = engine::modes::Terrain_Grid().Cell_Height;

    std::int32_t point_cells[2];
    point_cells[0] = Truncate_To_Int((bias_x + point[0]) / scale_x);
    point_cells[1] = Truncate_To_Int((bias_y + point[1]) / scale_y);

    std::int32_t object_cells[2];
    object_cells[0] = Truncate_To_Int((bias_x + source->X_78) / scale_x);
    object_cells[1] = Truncate_To_Int((bias_y + source->Y_7c) / scale_y);

    const CellSubRecord* sub = source->Sub_298;
    return static_cast<bool>(leaf::Same_Connectivity_Region_VY(context, object_cells, point_cells, sub->Int_1688,
                              sub->Int_1698));
}
REIMPL_REPLACE(0x14050eeb0, Convert_Point_And_Object_To_Cells_And_Test);

// ---- 0x1405c4b80 and 0x1404fafd0 ------------------------------------------
// Not recovered: both begin with a function-local static guard
// (_Init_thread_header/footer on a TLS epoch at gs:[0x58]) and register an
// atexit destructor; the guard is not reproduced exactly.

// ---- 0x140692780 ----------------------------------------------------------
// Not recovered: calls a virtual slot (0xf0) of the object in the global at
// 0x140b15418, whose class is not identified, and tail-calls 0x140612f90 whose
// return width is not confirmed.

}  // namespace

// ---- Leaf routines other recovered code calls directly --------------------
// Each is declared in leaf_api_x.hpp.

// Original name unknown. Returns the uint32 at owner+0x230, capped at 5.
std::uint32_t leaf::Count_230_Capped_At_5(void* owner) {
    struct CountOwner {
        std::uint8_t Pad_00[0x230];
        std::uint32_t Count_230;
    };
    static_assert(offsetof(CountOwner, Count_230) == 0x230);
    const auto count = static_cast<CountOwner*>(owner)->Count_230;
    return count < 5 ? count : 5;
}
REIMPL_REPLACE(0x1404b7eb0, leaf::Count_230_Capped_At_5);

// Original name unknown. Owner+0 receives the handle for the name at owner+8:
// 0 when the name is "None" (case-insensitive), else the value of 0x1402d48e0.
void leaf::Lookup_Named_Handle_Unless_None(void* owner) {
    struct NamedHandleOwner {
        std::uintptr_t Handle_00;
        const char* Name_08;
    };
    static_assert(offsetof(NamedHandleOwner, Name_08) == 0x8);
    auto* named = static_cast<NamedHandleOwner*>(owner);
    if (named->Name_08 == nullptr) {
        return;
    }
    if (_stricmp(named->Name_08, "none") != 0) {
        named->Handle_00 =
            reinterpret_cast<std::uintptr_t>(leaf::Find_Name_Hash_KQ(audio::Primary_Sound_Manager_Field<void,0x0>(), named->Name_08));
    } else {
        named->Handle_00 = 0;
    }
}
REIMPL_REPLACE(0x1404c4f10, leaf::Lookup_Named_Handle_Unless_None);

// Original name unknown. Frees the owned C string at owner+8 and replaces it
// with a new copy of the string in `source` (a std::string).
void leaf::Assign_Owned_Cstr_From_String(void* owner, const std::string* source) {
    audio::Set_SFX_Reference_Name(owner, *source);
}
REIMPL_REPLACE(0x1404c5490, leaf::Assign_Owned_Cstr_From_String);

// Returns true when every non-null entry of the pointer list at object+0xc8
// passes 0x1403a9760. The first argument is not read (it is rcx in the original).
bool leaf::All_Pointer_Items_Pass_Predicate(void* unused_rcx, void* object) {
    (void)unused_rcx;
    if (object == nullptr) {
        return false;
    }
    auto* holder = static_cast<PointerListHolder*>(object);
    PointerItemList* list = holder->List_c8;
    if (list == nullptr || list->Count_18 <= 0) {
        return false;
    }
    for (std::int32_t i = 0; i < list->Count_18; ++i) {
        void* item = list->Items_10[i];
        if (item != nullptr && !static_cast<bool>(leaf::Get_Object_Gate(item))) {
            return false;
        }
    }
    return true;
}
REIMPL_REPLACE(0x1404f4610, leaf::All_Pointer_Items_Pass_Predicate);

// Original name unknown. Calls 0x14050c550 with `value` (passed by address) and
// returns true when the result has bit 3 set in its low byte or bit 15 set.
bool leaf::Result_Has_Flag_8_Or_15(void* owner, std::uint32_t value) {
    std::uint32_t local = value;
    const auto result = static_cast<std::uint32_t>(leaf::Get_Player_Visibility_NT(owner, &local));
    return (result & 0x8) != 0 || (result & 0x8000) != 0;
}
REIMPL_REPLACE(0x14050b2a0, leaf::Result_Has_Flag_8_Or_15);

// Original name unknown. Sets the defaults of a record: +0x10 = 0x3fffff,
// +0x38 = 1, +0x3c = -1, and clears the qwords at +0x8, +0x18, +0x30, +0x40,
// +0x48 and the dword at +0x28.
void leaf::Init_Record_3c_Defaults(void* owner) {
    struct Record3c {
        std::uint8_t Pad_00[0x8];
        std::uint64_t A_08;
        std::int32_t B_10;
        std::uint8_t Pad_14[0x4];
        std::uint64_t C_18;
        std::uint8_t Pad_20[0x8];
        std::int32_t D_28;
        std::uint8_t Pad_2c[0x4];
        std::uint64_t E_30;
        std::int32_t F_38;
        std::int32_t G_3c;
        std::uint64_t H_40;
        std::uint64_t I_48;
    };
    static_assert(offsetof(Record3c, A_08) == 0x8);
    static_assert(offsetof(Record3c, B_10) == 0x10);
    static_assert(offsetof(Record3c, C_18) == 0x18);
    static_assert(offsetof(Record3c, D_28) == 0x28);
    static_assert(offsetof(Record3c, E_30) == 0x30);
    static_assert(offsetof(Record3c, F_38) == 0x38);
    static_assert(offsetof(Record3c, G_3c) == 0x3c);
    static_assert(offsetof(Record3c, H_40) == 0x40);
    static_assert(offsetof(Record3c, I_48) == 0x48);
    auto* record = static_cast<Record3c*>(owner);
    record->A_08 = 0;
    record->B_10 = 0x3fffff;
    record->C_18 = 0;
    record->D_28 = 0;
    record->E_30 = 0;
    record->F_38 = 1;
    record->G_3c = -1;
    record->H_40 = 0;
    record->I_48 = 0;
}
REIMPL_REPLACE(0x1405528b0, leaf::Init_Record_3c_Defaults);

// Original name unknown. Resizes a vector of 8-byte (float, float) elements
// (begin +0, end +8, capacity +0x10) to `count`. Shrinking only moves the end.
// Growing within capacity fills the new elements with (1.0f, 1.0f); growing
// beyond capacity goes through 0x1405c4480.
void leaf::Float2_Vector_Resize_Filled(void* owner, std::uint64_t count) {
    struct Float2 {
        float X;
        float Y;
    };
    static_assert(sizeof(Float2) == 8);
    struct Float2Vector {
        Float2* Begin_00;
        Float2* End_08;
        Float2* Cap_10;
    };
    static_assert(offsetof(Float2Vector, End_08) == 0x8);
    static_assert(offsetof(Float2Vector, Cap_10) == 0x10);

    auto* vector = static_cast<Float2Vector*>(owner);
    Float2* end = vector->End_08;
    const auto current = static_cast<std::uint64_t>(end - vector->Begin_00);
    if (count < current) {
        vector->End_08 = vector->Begin_00 + count;
        return;
    }
    if (count == current) {
        return;
    }
    const auto capacity = static_cast<std::uint64_t>(vector->Cap_10 - vector->Begin_00);
    if (count > capacity) {
        leaf::Grow_Float_Pairs_TE(owner, count);  // r8 is not read
        return;
    }
    Float2* fill = end;
    for (std::uint64_t remaining = count - current; remaining != 0; --remaining) {
        fill->X = 1.0f;
        fill->Y = 1.0f;
        ++fill;
    }
    vector->End_08 = fill;
}
REIMPL_REPLACE(0x1405c5ef0, leaf::Float2_Vector_Resize_Filled);

// Original name unknown. Releases the handle at owner+0 through the global
// record's +0x20 pointer (0x1402a64f0(Ptr_20, handle)), then clears the handle, the byte at +0x29
// and sets the dword at +0x2c to -1. Without a handle only the dword is set.
void leaf::Release_Handle_29(void* owner) {
    struct HandleRecord {
        std::uintptr_t Handle_00;
        std::uint8_t Pad_08[0x21];
        std::uint8_t Flag_29;
        std::uint8_t Pad_2a[0x2];
        std::int32_t Index_2c;
    };
    static_assert(offsetof(HandleRecord, Flag_29) == 0x29);
    static_assert(offsetof(HandleRecord, Index_2c) == 0x2c);
    auto* record = static_cast<HandleRecord*>(owner);
    if (record->Handle_00 != 0) {
        GlobalGameRecord* global = Global_Game_Record();
        leaf::Queue_Object_Removal_ZJ(global->Ptr_20, reinterpret_cast<void*>(record->Handle_00));
        record->Handle_00 = 0;
        record->Flag_29 = 0;
        record->Index_2c = -1;
        return;
    }
    record->Index_2c = -1;
}
REIMPL_REPLACE(0x1405efe00, leaf::Release_Handle_29);

void leaf::Unregister_From_Registry_C_And_Clear_String(void* self) {
    ::Unregister_From_Registry_C_And_Clear_String(self);
}
namespace leaf { std::int32_t Pointer_Table_Item_Field_18_Entry(void* self, std::int32_t index) { return ::Pointer_Table_Item_Field_18(self, index); } }  // 0x14066fca0
namespace leaf { std::uint32_t Get_Byte_40_After_Optional_Refresh_Entry(void* self) { return ::Get_Byte_40_After_Optional_Refresh(self); } }  // 0x14073cab0
namespace leaf { bool Convert_Point_And_Object_To_Cells_And_Test_KT_Entry(void* context, void* object, const float* point) { return ::Convert_Point_And_Object_To_Cells_And_Test(context, object, point); } } // 0x14050eeb0
namespace leaf { void* Init_Object_With_Two_Vectors_And_Name_LE_Entry(void* self) { return ::Init_Object_With_Two_Vectors_And_Name(self); } }  // 0x140522d70
namespace leaf { void* Assign_And_Set_Flag_LS_Entry(void* self, const void* source) { return Assign_And_Set_Flag_18(self, source); } } // 0x1404c4920

namespace leaf { bool Object_Category_Mask_Check_X(void* self, void* object) { return ::Object_Category_Mask_Check(self, object); } }

namespace leaf {void Apply_Mask_When_Object_Matches_Entry(void* self,void* object) {::Apply_Mask_When_Object_Matches(self,object);}}

namespace leaf {
float Planet_Transition_Progress_X(void* data,std::uint32_t frame){return ::Progress_Between_Lower_And_Upper(data,frame);}
float Lerp_Planet_Transition_X(void* data,std::size_t offset,std::uint32_t frame){
 const float t=::Progress_Between_Lower_And_Upper(data,frame);
 float low,high;auto* bytes=static_cast<const unsigned char*>(data);
 std::memcpy(&low,bytes+offset,sizeof low);std::memcpy(&high,bytes+offset+4,sizeof high);
 return (high-low)*t+low;
}
}
