#include "game/saves/metadata_storage.hpp"
#include "game/render/render_references.hpp"
#include "game/render/texture_loading.hpp"
// Leaf group leaf_cz: small original routines called from many places. Each
// struct below declares only the fields the disassembly touches, at the
// offsets the original uses. Original names are unknown; the names describe
// what each routine does.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"

namespace leaf {

namespace {

// ---- helpers ----------------------------------------------------------------

// Original holder lookup 0x140612bd0 (not recovered): returns the holder record
// stored under `key` in the table at `self`. Both arguments are passed through
// unchanged by every caller in this group.
void* Find_Holder(void* self, void* key) {
    return static_cast<void*>(leaf::Find_Entry_For_Object_KM(self, key));
}

// Calls virtual slot `slot` of an object with only `this` as argument; the
// original discards the result. The vtable is read from the object at run time.
void Call_Virtual_Void(void* object, std::size_t slot) {
    void** vtable = *static_cast<void***>(object);
    reinterpret_cast<void (*)(void*)>(vtable[slot])(object);
}

// Holder record returned by 0x140612bd0.
struct HolderRaw {
    std::uint8_t pad_00[0x28];
    float Value_28;
    float Value_2c;
    float Value_30;
    std::uint8_t pad_34[4];
    float Value_38;
    float Value_3c;
    float Value_40;
};
static_assert(offsetof(HolderRaw, Value_28) == 0x28);
static_assert(offsetof(HolderRaw, Value_2c) == 0x2c);
static_assert(offsetof(HolderRaw, Value_30) == 0x30);
static_assert(offsetof(HolderRaw, Value_38) == 0x38);
static_assert(offsetof(HolderRaw, Value_3c) == 0x3c);
static_assert(offsetof(HolderRaw, Value_40) == 0x40);

// Node of the intrusive list used by the owners below (next pointer at +0,
// the entry object at +0x18; the list head is a sentinel node).
struct ListNodeRaw {
    ListNodeRaw* Next_00;
    std::uint8_t pad_08[0x10];
    void* Object_18;
};
static_assert(offsetof(ListNodeRaw, Object_18) == 0x18);

struct SumLevel3Raw {
    std::uint8_t pad_00[0x1a8];
    std::int32_t Int_1a8;
};
static_assert(offsetof(SumLevel3Raw, Int_1a8) == 0x1a8);

struct SumLevel2Raw {
    std::uint8_t pad_00[0x68];
    SumLevel3Raw* Ptr_68;
};
static_assert(offsetof(SumLevel2Raw, Ptr_68) == 0x68);

struct SumLevel1Raw {
    std::uint8_t pad_00[0x48];
    SumLevel2Raw* Ptr_48;
};
static_assert(offsetof(SumLevel1Raw, Ptr_48) == 0x48);

// List entry object (object at ListNodeRaw::Object_18).
struct ListEntryRaw {
    std::uint8_t pad_00[0x30];
    void* Ptr_30;
    std::uint8_t pad_38[4];
    float Float_3c;
    std::int32_t Int_40;
    std::uint8_t pad_44[8];
    float Float_4c;
    std::uint8_t pad_50[0x18];
    SumLevel1Raw** Begin_68;
    SumLevel1Raw** End_70;
};
static_assert(offsetof(ListEntryRaw, Ptr_30) == 0x30);
static_assert(offsetof(ListEntryRaw, Float_3c) == 0x3c);
static_assert(offsetof(ListEntryRaw, Int_40) == 0x40);
static_assert(offsetof(ListEntryRaw, Float_4c) == 0x4c);
static_assert(offsetof(ListEntryRaw, Begin_68) == 0x68);
static_assert(offsetof(ListEntryRaw, End_70) == 0x70);

struct ChildRaw {
    std::uint8_t pad_00[0x34];
    std::int32_t Int_34;
};
static_assert(offsetof(ChildRaw, Int_34) == 0x34);

// Owner of a list (head sentinel at +0x30) with a flag at +0x74 and a child at
// +0x78.
struct ListOwnerRaw {
    std::uint8_t pad_00[0x30];
    ListNodeRaw* Head_30;
    std::uint8_t pad_38[0x74 - 0x38];
    std::uint8_t Flag_74;
    std::uint8_t pad_75[0x78 - 0x75];
    ChildRaw* Child_78;
};
static_assert(offsetof(ListOwnerRaw, Head_30) == 0x30);
static_assert(offsetof(ListOwnerRaw, Flag_74) == 0x74);
static_assert(offsetof(ListOwnerRaw, Child_78) == 0x78);

// Chain node: the owner at +0x78 leads to the tail through two +0x28 hops.
struct ChainNodeRaw {
    std::uint8_t pad_00[0x28];
    ChainNodeRaw* Next_28;
    std::uint8_t pad_30[0x70 - 0x30];
    float Value_70;
};
static_assert(offsetof(ChainNodeRaw, Next_28) == 0x28);
static_assert(offsetof(ChainNodeRaw, Value_70) == 0x70);

// Owner with a chain at +0x78, a flag byte at +0x84 and two floats at +0x88
// and +0x8c.
struct ClampOwnerRaw {
    std::uint8_t pad_00[0x78];
    ChainNodeRaw* Chain_78;
    std::uint8_t pad_80[4];
    std::uint8_t Flag_84;
    std::uint8_t pad_85[3];
    float Value_88;
    float Value_8c;
};
static_assert(offsetof(ClampOwnerRaw, Chain_78) == 0x78);
static_assert(offsetof(ClampOwnerRaw, Flag_84) == 0x84);
static_assert(offsetof(ClampOwnerRaw, Value_88) == 0x88);
static_assert(offsetof(ClampOwnerRaw, Value_8c) == 0x8c);

// ---- 0x1402d41b0 ------------------------------------------------------------
struct CountEntryRaw {
    std::uint8_t pad_00[8];
    std::int32_t Type_08;
};
static_assert(offsetof(CountEntryRaw, Type_08) == 0x8);

struct CountOwnerRaw {
    std::uint8_t pad_00[0x70];
    CountEntryRaw** Items_70;
    std::int32_t Count_78;
};
static_assert(offsetof(CountOwnerRaw, Items_70) == 0x70);
static_assert(offsetof(CountOwnerRaw, Count_78) == 0x78);

// ---- 0x1403c2670 / 0x1405f8370 / 0x140630d60 -------------------------------
struct ValueOwnerRaw {
    std::uint8_t pad_00[0x44];
    float Value_44;
    float Value_48;
};
static_assert(offsetof(ValueOwnerRaw, Value_44) == 0x44);
static_assert(offsetof(ValueOwnerRaw, Value_48) == 0x48);

struct RefOwnerRaw {
    std::uint8_t pad_00[0x48];
    void* Source_48;
    std::uint8_t pad_50[8];
    void* Ref_58;
};
static_assert(offsetof(RefOwnerRaw, Source_48) == 0x48);
static_assert(offsetof(RefOwnerRaw, Ref_58) == 0x58);

struct DeltaChildRaw {
    std::uint8_t pad_00[8];
    std::int32_t Int_08;
};
static_assert(offsetof(DeltaChildRaw, Int_08) == 0x8);

struct DeltaParentRaw {
    std::uint8_t pad_00[0x1f8];
    DeltaChildRaw* Child_1f8;
};
static_assert(offsetof(DeltaParentRaw, Child_1f8) == 0x1f8);

struct DeltaOwnerRaw {
    std::uint8_t pad_00[0x28];
    DeltaParentRaw* Parent_28;
};
static_assert(offsetof(DeltaOwnerRaw, Parent_28) == 0x28);

// ---- 0x14006ed20 ------------------------------------------------------------
struct IdOwnerRaw {
    std::uint8_t pad_00[0x228];
    std::int32_t Int_228;
    std::uint8_t pad_22c[0x340 - 0x22c];
    std::int32_t Int_340;
    std::uint8_t Flag_344;
};
static_assert(offsetof(IdOwnerRaw, Int_228) == 0x228);
static_assert(offsetof(IdOwnerRaw, Int_340) == 0x340);
static_assert(offsetof(IdOwnerRaw, Flag_344) == 0x344);

}  // namespace

// ---- 0x14006ed20 ------------------------------------------------------------
// Original name unknown. The id at +0x340 and +0x228 is the value passed in,
// except that a value other than -1 is first mapped through 0x140055650 (which
// is handed the address of a global and the id).
void Set_Id_And_Refresh(void* self, std::int32_t id) {
    auto* owner = static_cast<IdOwnerRaw*>(self);
    if (owner->Flag_344 == 0) return;
    if (id != -1) {
        id = static_cast<std::int32_t>(
            leaf::Find_Enabled_Entry_Ordinal(&engine::saves::Metadata(), id));
    }
    owner->Int_340 = id;
    owner->Int_228 = id;
    leaf::Set_Load_Game_Title_UZ(id);
    leaf::Update_Sum_Of_Spans_Div_472(self);
}
REIMPL_REPLACE(0x14006ed20, Set_Id_And_Refresh);

// ---- 0x14013edd0 ------------------------------------------------------------
// Original name unknown. The global object at 0x140a626b0 is released through
// its vtable slot 1 and cleared, then four shutdown routines run.
void Release_Global_Object_And_Shutdown() {
    engine::graphics::Release_Fallback_Texture();
    leaf::Release_Draw_Primitives_NM();
    engine::graphics::Clear_Render_References();
    leaf::Clear_Vertex_Interfaces_OJ();
    leaf::Shutdown_Render_Device_YA();
}
REIMPL_REPLACE(0x14013edd0, Release_Global_Object_And_Shutdown);

// ---- 0x1402d41b0 ------------------------------------------------------------
// Original name unknown. Counts the elements whose type is 2 or 3 (the
// unsigned test "type - 2 <= 1"). Returns 0 for a count that is not positive.
std::int32_t Count_Entries_Type_2_Or_3(void* self) {
    auto* owner = static_cast<CountOwnerRaw*>(self);
    const std::int32_t count = owner->Count_78;
    if (count <= 0) return 0;
    std::int32_t matches = 0;
    CountEntryRaw* const* item = owner->Items_70;
    for (std::int32_t i = 0; i < count; ++i, ++item) {
        const std::uint32_t kind = static_cast<std::uint32_t>((*item)->Type_08) - 2u;
        if (kind <= 1u) ++matches;
    }
    return matches;
}
REIMPL_REPLACE(0x1402d41b0, Count_Entries_Type_2_Or_3);

// ---- 0x1403c2670 ------------------------------------------------------------
// Original name unknown. The comparison is against the float constant 1.0f
// (bits 0x3f800000 at 0x1407ffaf8); a NaN value never matches.
void Set_Value_48_And_Mirror_44_If_One(void* self, float value) {
    auto* owner = static_cast<ValueOwnerRaw*>(self);
    owner->Value_48 = value;
    if (value == 1.0f) owner->Value_44 = value;
}
REIMPL_REPLACE(0x1403c2670, Set_Value_48_And_Mirror_44_If_One);

// ---- 0x1405f8370 ------------------------------------------------------------
// Original name unknown. The new reference comes from 0x1406019f0 with the
// argument and the owner's +0x48 pointer; the old reference is released
// through slot 1 and the new one is entered through slot 0, as in the original.
void Replace_Ref_58_With_Lookup(void* self, void* arg) {
    auto* owner = static_cast<RefOwnerRaw*>(self);
    void* found = static_cast<void*>(leaf::Get_Player_Result_QQ(arg, owner->Source_48));
    void* old = owner->Ref_58;
    if (old == found) return;
    if (old != nullptr) Call_Virtual_Void(old, 1);
    owner->Ref_58 = found;
    if (found != nullptr) Call_Virtual_Void(found, 0);
}
REIMPL_REPLACE(0x1405f8370, Replace_Ref_58_With_Lookup);

// ---- 0x1406110b0 ------------------------------------------------------------
// Adds value to the holder's float at +0x28 (the holder is the record for key).
void Add_Float_28_To_Holder(void* self, void* key, float value) {
    auto* holder = static_cast<HolderRaw*>(Find_Holder(self, key));
    holder->Value_28 = value + holder->Value_28;
}
REIMPL_REPLACE(0x1406110b0, Add_Float_28_To_Holder);

// ---- 0x1406110e0 ------------------------------------------------------------
// Moves value from the holder's +0x28 to its +0x2c.
void Move_Float_28_Down_And_2c_Up(void* self, void* key, float value) {
    auto* holder = static_cast<HolderRaw*>(Find_Holder(self, key));
    const float new_28 = holder->Value_28 - value;
    const float new_2c = value + holder->Value_2c;
    holder->Value_28 = new_28;
    holder->Value_2c = new_2c;
}
REIMPL_REPLACE(0x1406110e0, Move_Float_28_Down_And_2c_Up);

// ---- 0x140612ac0 ------------------------------------------------------------
// Original name unknown. Each entry of the list is detached (+0x30 cleared)
// and marked (+0x40 = 1); then the owner's flag at +0x74 is set. The loop is
// entered only when the list is non-empty, which matches a plain while loop.
void Reset_Entries_And_Set_Flag_74(void* self) {
    auto* owner = static_cast<ListOwnerRaw*>(self);
    ListNodeRaw* head = owner->Head_30;
    for (ListNodeRaw* node = head->Next_00; node != head; node = node->Next_00) {
        auto* entry = static_cast<ListEntryRaw*>(node->Object_18);
        entry->Ptr_30 = nullptr;
        entry->Int_40 = 1;
    }
    owner->Flag_74 = 1;
}
REIMPL_REPLACE(0x140612ac0, Reset_Entries_And_Set_Flag_74);

// ---- 0x140613570 ------------------------------------------------------------
// Original name unknown. Sums the int at +0x1a8 of each third-level object
// reached from the entries' pointer vectors; null links are skipped. The
// unsigned sum is returned as a signed 32-bit value.
std::int32_t Sum_Level3_Int_1a8_Over_Entries(void* self) {
    auto* owner = static_cast<ListOwnerRaw*>(self);
    if (owner->Child_78->Int_34 != 0) return 0;
    ListNodeRaw* head = owner->Head_30;
    std::uint32_t sum = 0;
    for (ListNodeRaw* node = head->Next_00; node != head; node = node->Next_00) {
        auto* entry = static_cast<ListEntryRaw*>(node->Object_18);
        for (SumLevel1Raw** it = entry->Begin_68; it != entry->End_70; ++it) {
            SumLevel2Raw* level2 = (*it)->Ptr_48;
            if (level2 == nullptr) continue;
            SumLevel3Raw* level3 = level2->Ptr_68;
            if (level3 == nullptr) continue;
            sum += static_cast<std::uint32_t>(level3->Int_1a8);
        }
    }
    return static_cast<std::int32_t>(sum);
}
REIMPL_REPLACE(0x140613570, Sum_Level3_Int_1a8_Over_Entries);

// ---- 0x140613690 ------------------------------------------------------------
// minss semantics: the result is the first operand only when it is below the
// second (NaN or equal values give the second operand).
float Get_Min_Of_Sum_3c_38_And_2c(void* self, void* key) {
    auto* holder = static_cast<HolderRaw*>(Find_Holder(self, key));
    const float sum = holder->Value_3c + holder->Value_38;
    return (sum < holder->Value_2c) ? sum : holder->Value_2c;
}
REIMPL_REPLACE(0x140613690, Get_Min_Of_Sum_3c_38_And_2c);

// ---- 0x1406136b0 ------------------------------------------------------------
// Original name unknown. With the flag at +0x84 set, returns the available
// amount (+0x88 - +0x8c) floored at zero; otherwise returns the float at +0x70
// of the chain tail.
float Get_Clamped_Available_Or_Tail_70(void* self) {
    auto* owner = static_cast<ClampOwnerRaw*>(self);
    if (owner->Flag_84 != 0) {
        const float available = owner->Value_88 - owner->Value_8c;
        const float zero = 0.0f;
        return (zero > available) ? zero : available;  // maxss xmm0 (0), xmm1
    }
    return owner->Chain_78->Next_28->Next_28->Value_70;
}
REIMPL_REPLACE(0x1406136b0, Get_Clamped_Available_Or_Tail_70);

// ---- 0x1406136f0 ------------------------------------------------------------
// Returns max(holder +0x30, 0), or 0 when the holder is null.
float Get_Positive_Holder_30(void* self, void* key) {
    auto* holder = static_cast<HolderRaw*>(Find_Holder(self, key));
    if (holder == nullptr) return 0.0f;
    const float zero = 0.0f;
    return (holder->Value_30 > zero) ? holder->Value_30 : zero;
}
REIMPL_REPLACE(0x1406136f0, Get_Positive_Holder_30);

// ---- 0x140613720 ------------------------------------------------------------
// Original name unknown. Computes x = value + holder +0x40 - min(holder
// +0x3c + holder +0x38, holder +0x2c). A non-positive truncated x returns 0.
// Otherwise e = max(holder +0x2c - holder +0x3c - holder +0x38, x) and, when
// holder +0x30 is positive, the result is x / (e / holder +0x30); when it is
// not positive, x is returned unchanged.
float Compute_Clamped_Quotient(void* self, void* key, float value) {
    auto* holder = static_cast<HolderRaw*>(Find_Holder(self, key));
    const float top = holder->Value_3c + holder->Value_38;
    float x = value + holder->Value_40;
    const float m = (top < holder->Value_2c) ? top : holder->Value_2c;
    x = x - m;
    // cvttss2si(x) > 0 exactly when 1.0 <= x < 2^31 (NaN and overflow give
    // INT_MIN, which the original treats as not positive).
    if (!(x >= 1.0f && x < 2147483648.0f)) return 0.0f;
    const float rest = (holder->Value_2c - holder->Value_3c) - holder->Value_38;
    float e = (rest > x) ? rest : x;  // maxss xmm2 (rest), xmm6 (x)
    if (holder->Value_30 > 0.0f) {
        e = e / holder->Value_30;
        x = x / e;
    }
    return x;
}
REIMPL_REPLACE(0x140613720, Compute_Clamped_Quotient);

// ---- 0x140613790 ------------------------------------------------------------
float Get_Holder_Value_28(void* self, void* key) {
    auto* holder = static_cast<HolderRaw*>(Find_Holder(self, key));
    return holder->Value_28;
}
REIMPL_REPLACE(0x140613790, Get_Holder_Value_28);

// ---- 0x140614310 ------------------------------------------------------------
void Add_Float_40_To_Holder(void* self, void* key, float value) {
    auto* holder = static_cast<HolderRaw*>(Find_Holder(self, key));
    holder->Value_40 = value + holder->Value_40;
}
REIMPL_REPLACE(0x140614310, Add_Float_40_To_Holder);

// ---- 0x140614840 ------------------------------------------------------------
// holder +0x2c -= min(holder +0x2c, value), with minss operand order.
void Subtract_Min_From_Holder_2c(void* self, void* key, float value) {
    auto* holder = static_cast<HolderRaw*>(Find_Holder(self, key));
    const float m = (holder->Value_2c < value) ? holder->Value_2c : value;
    holder->Value_2c = holder->Value_2c - m;
}
REIMPL_REPLACE(0x140614840, Subtract_Min_From_Holder_2c);

// ---- 0x140614a70 ------------------------------------------------------------
// Original name unknown. Clears the flag at +0x84; the chain tail's float at
// +0x70 receives the dword bits of +0x88 and the old tail value minus +0x8c
// goes to 0x14027f370 as a tail call, with the bool argument 1. The early exit
// (flag clear) leaves rax untouched in the original; 0 is returned here.
std::uint32_t Flush_Pending_Value_88(void* self) {
    auto* owner = static_cast<ClampOwnerRaw*>(self);
    if (owner->Flag_84 == 0) return 0;
    owner->Flag_84 = 0;
    ChainNodeRaw* tail = owner->Chain_78->Next_28->Next_28;
    const float old_value = tail->Value_70;
    // The original copies the 32-bit pattern of +0x88 (an integer move).
    std::memcpy(&tail->Value_70, &owner->Value_88, sizeof(float));
    const float delta = old_value - owner->Value_8c;
    return static_cast<std::uint32_t>(leaf::Player_Add_Credits_NF(static_cast<void*>(tail), delta,
                                       static_cast<char>(1)));
}
REIMPL_REPLACE(0x140614a70, Flush_Pending_Value_88);

// ---- 0x140615b40 ------------------------------------------------------------
// Original name unknown. For each list entry: entry +0x4c = value * entry
// +0x3c + entry +0x4c. The original's rax at return is the sentinel, unused.
void Scale_Add_Float_4c_For_Entries(void* self, float value) {
    auto* owner = static_cast<ListOwnerRaw*>(self);
    ListNodeRaw* head = owner->Head_30;
    for (ListNodeRaw* node = head->Next_00; node != head; node = node->Next_00) {
        auto* entry = static_cast<ListEntryRaw*>(node->Object_18);
        entry->Float_4c = value * entry->Float_3c + entry->Float_4c;
    }
}
REIMPL_REPLACE(0x140615b40, Scale_Add_Float_4c_For_Entries);

// ---- 0x14061b380 ------------------------------------------------------------
// Original name unknown. Zeroes 16-byte records: qword +0, dword +8, byte +0xc.
// The first argument is unused (rcx is not read by the original).
struct RecordRaw16 {
    std::uint64_t Qword_00;
    std::uint32_t Dword_08;
    std::uint8_t Byte_0c;
    std::uint8_t pad_0d[3];
};
static_assert(sizeof(RecordRaw16) == 0x10);
static_assert(offsetof(RecordRaw16, Dword_08) == 0x8);
static_assert(offsetof(RecordRaw16, Byte_0c) == 0xc);

void Zero_Range_16_Byte_Records(void* unused, void* first, void* last) {
    (void)unused;
    const std::uintptr_t end = reinterpret_cast<std::uintptr_t>(last);
    for (std::uintptr_t p = reinterpret_cast<std::uintptr_t>(first); p != end; p += sizeof(RecordRaw16)) {
        auto* record = reinterpret_cast<RecordRaw16*>(p);
        record->Qword_00 = 0;
        record->Dword_08 = 0;
        record->Byte_0c = 0;
    }
}
REIMPL_REPLACE(0x14061b380, Zero_Range_16_Byte_Records);

// ---- 0x140630d60 ------------------------------------------------------------
// Original name unknown. The child is read from the parent before the parent's
// null test, as in the original. A positive delta is added to the child's int
// and the new value returned; otherwise the current value is returned.
std::int32_t Add_Positive_Delta_To_Child_Int(void* self, std::int32_t delta) {
    auto* owner = static_cast<DeltaOwnerRaw*>(self);
    DeltaParentRaw* parent = owner->Parent_28;
    DeltaChildRaw* child = parent->Child_1f8;
    std::int32_t value = child->Int_08;
    if (parent != nullptr && delta > 0) {
        value = static_cast<std::int32_t>(static_cast<std::uint32_t>(value) +
                                          static_cast<std::uint32_t>(delta));
        child->Int_08 = value;
    }
    return value;
}
REIMPL_REPLACE(0x140630d60, Add_Positive_Delta_To_Child_Int);

// ---- 0x1406147d0 ------------------------------------------------------------
// Original name unknown. amount is value, unless value is negative or the
// available room (+0x88 - +0x8c) is not above it (NaN also clamps); then the
// room is used. amount goes to 0x14027f370 with the bool argument false, then
// +0x8c becomes min(+0x8c + amount, +0x88).
void Add_Clamped_Amount_8c(void* self, float value) {
    auto* owner = static_cast<ClampOwnerRaw*>(self);
    const float available = owner->Value_88 - owner->Value_8c;
    float amount = value;
    if ((0.0f > value) || !(available > value)) amount = available;
    ChainNodeRaw* tail = owner->Chain_78->Next_28->Next_28;
    static_cast<std::uint32_t>(leaf::Player_Add_Credits_NF(static_cast<void*>(tail), amount,
                                static_cast<char>(0)));
    const float sum = amount + owner->Value_8c;
    owner->Value_8c = (sum < owner->Value_88) ? sum : owner->Value_88;
}
REIMPL_REPLACE(0x1406147d0, Add_Clamped_Amount_8c);

}  // namespace leaf
