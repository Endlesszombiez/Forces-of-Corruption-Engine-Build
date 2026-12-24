#include "game/foundation/movie_database.hpp"
#include "game/render/surface_fx_database.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/modes/manager.hpp"
// Leaf group fz: routines on object fields, entry tables and node lists. Original
// names are unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
#include "game/leaf/leaf_fz/leaf_api_fz.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"

namespace leaf {

// Recovered in leaf_b (misc_helpers.cpp) as the entry point for 0x14028a950.
void* Find_Child_By_Id(void* owner, std::int32_t id);

namespace {

// MSVC std::string layout at +8 of an owner: 16 bytes of buffer or heap pointer,
// then size and capacity. Only the fields are touched; nothing is freed.
struct Text_Field {
    union {
        char Buffer[16];
        char* Pointer;
    };
    std::uint64_t Size;
    std::uint64_t Capacity;
};
static_assert(sizeof(Text_Field) == 0x20);

// ---- 0x14041b6c0 -----------------------------------------------------------
// Original name unknown. Counts the entries of the 0x68-byte array [+0xf8,
// +0x100) whose dword at +0x48 has bit 3 set. The original walks the low 32 bits
// of the signed quotient (end - begin) / 0x68. Its cmov fallback to the global
// at 0x140a28950 is never taken: the index is always below the quotient.
struct Flagged_Entry {
    std::uint8_t Pad_0[0x48];
    std::uint32_t Flags_48;
    std::uint8_t Pad_4c[0x68 - 0x4c];
};
static_assert(sizeof(Flagged_Entry) == 0x68);
static_assert(offsetof(Flagged_Entry, Flags_48) == 0x48);

struct Flagged_Entry_Owner {
    std::uint8_t Pad_0[0xf8];
    Flagged_Entry* Begin_f8;
    Flagged_Entry* End_100;
};
static_assert(offsetof(Flagged_Entry_Owner, Begin_f8) == 0xf8);
static_assert(offsetof(Flagged_Entry_Owner, End_100) == 0x100);

// ---- 0x140422150 -----------------------------------------------------------
// Original name unknown. Calls eight stream helpers on the object's stream in
// this order: 0x14021fe20(1), 0x14021ffa0(0), 0x1402200b0(&local, 8), 0x140220030,
// 0x1401fec80(local), 0x14021feb0, 0x14021fe20(0), 0x140422200(+0x10), 0x14021feb0.
// The result is the AND of the byte results, with the first one masked to bit 0.
// local holds the object pointer and may be rewritten by 0x1402200b0 before it
// is passed to 0x1401fec80.
struct Subobject_Owner {
    std::uint8_t Pad_0[0x10];
    std::uint8_t Subobject_10[1];
};
static_assert(offsetof(Subobject_Owner, Subobject_10) == 0x10);

// ---- 0x140429e60 -----------------------------------------------------------
// Original name unknown. Copies up to 0x7f 32-bit values from the element list
// into the table at +0x50 (the count is min(list count, 0x7f)), then stores the
// mask 0x3fffff, the two arguments, zero and the three dwords at the triple. The
// table is written only when kind is in [1, 0x4c].
struct Entry_Source_Element {
    std::uint8_t Pad_0[0x50];
    std::uint32_t Value_50;
};
static_assert(offsetof(Entry_Source_Element, Value_50) == 0x50);

struct Entry_Source_List {
    std::uint8_t Pad_0[8];
    Entry_Source_Element* const* Items_8;
    std::int32_t Count_10;
};
static_assert(offsetof(Entry_Source_List, Items_8) == 8);
static_assert(offsetof(Entry_Source_List, Count_10) == 0x10);

struct Entry_Table {
    std::uint8_t Pad_0[0x48];
    std::uint32_t Mask_48;
    std::int32_t Count_4c;
    std::uint32_t Values_50[0x7f];
    std::uint32_t Arg_24c;
    std::int32_t Kind_250;
    std::uint32_t Zero_254;
    std::uint32_t Triple_258[3];
    std::uint32_t Last_264;
};
static_assert(offsetof(Entry_Table, Mask_48) == 0x48);
static_assert(offsetof(Entry_Table, Count_4c) == 0x4c);
static_assert(offsetof(Entry_Table, Values_50) == 0x50);
static_assert(offsetof(Entry_Table, Arg_24c) == 0x24c);
static_assert(offsetof(Entry_Table, Kind_250) == 0x250);
static_assert(offsetof(Entry_Table, Zero_254) == 0x254);
static_assert(offsetof(Entry_Table, Triple_258) == 0x258);
static_assert(offsetof(Entry_Table, Last_264) == 0x264);

// ---- 0x140470d20 -----------------------------------------------------------
// Original name unknown. When the flag at +0 is 1: destroys each non-null entry
// of the 0x1298-byte array at +0x30 and clears its slot, for index 0 through the
// global's count at +0x88 (inclusive, as the original loops), frees the array
// with size 8 (the pointer is left dangling), then clears the name and the flag.
struct Entry_Count_Holder {
    std::uint8_t Pad_0[0x88];
    std::int32_t Count_88;
};
static_assert(offsetof(Entry_Count_Holder, Count_88) == 0x88);

struct Entry_Array_Owner {
    std::uint8_t Active_0;
    std::uint8_t Pad_1[7];
    Text_Field Name_8;
    std::uint8_t Pad_28[8];
    void** Entries_30;
};
static_assert(offsetof(Entry_Array_Owner, Name_8) == 8);
static_assert(offsetof(Entry_Array_Owner, Entries_30) == 0x30);

// ---- 0x1404809d0 -----------------------------------------------------------
// Original name unknown. While the count at +0x30 is nonzero, takes the first
// node of the list whose object is at +0x28, destroys its payload (0x1405db720
// and a sized free of 0xd8 bytes), unlinks the node with 0x140069ba0 and frees
// it with size 0x30. Then it clears the name at +8.
struct List_Node {
    List_Node* Next_0;
    List_Node* Prev_8;
    std::uint8_t Pad_10[0x18];
    void* Payload_28;
};
static_assert(sizeof(List_Node) == 0x30);
static_assert(offsetof(List_Node, Payload_28) == 0x28);

struct Node_List_Owner {
    std::uint8_t Pad_0[8];
    Text_Field Name_8;
    List_Node* Sentinel_28;
    std::uint64_t Size_30;
};
static_assert(offsetof(Node_List_Owner, Name_8) == 8);
static_assert(offsetof(Node_List_Owner, Sentinel_28) == 0x28);
static_assert(offsetof(Node_List_Owner, Size_30) == 0x30);

// ---- 0x140497460 -----------------------------------------------------------
// Original name unknown. For each object in the two pointer lists (+0 to +8 and
// +0x18 to +0x20), when its dword at +0x2c equals the dword at +0x50 of the
// first argument, it is set to the dword at +0x50 of the second argument.
struct Id_Keyed_Object {
    std::uint8_t Pad_0[0x2c];
    std::int32_t Id_2c;
    std::uint8_t Pad_30[0x50 - 0x30];
    std::int32_t Id_50;
};
static_assert(offsetof(Id_Keyed_Object, Id_2c) == 0x2c);
static_assert(offsetof(Id_Keyed_Object, Id_50) == 0x50);

struct Id_Lists {
    Id_Keyed_Object** First_Begin_0;
    Id_Keyed_Object** First_End_8;
    std::uint8_t Pad_10[8];
    Id_Keyed_Object** Second_Begin_18;
    Id_Keyed_Object** Second_End_20;
};
static_assert(offsetof(Id_Lists, First_End_8) == 8);
static_assert(offsetof(Id_Lists, Second_Begin_18) == 0x18);
static_assert(offsetof(Id_Lists, Second_End_20) == 0x20);

void Replace_Id_In_Range(Id_Keyed_Object** first, Id_Keyed_Object** last, const Id_Keyed_Object* from,
                         const Id_Keyed_Object* to) {
    for (Id_Keyed_Object** it = first; it != last; ++it) {
        if ((*it)->Id_2c == from->Id_50) (*it)->Id_2c = to->Id_50;
    }
}

// ---- 0x1404b0310 and 0x1404b0d20 -------------------------------------------
// Original names unknown. Both search the element vector at +0x38 to +0x40 for
// the element whose 0x1405f55e0(element) equals a global key, and act on the
// child held by that element: +0x40 for 0x1404b0310, +0x38 for 0x1404b0d20.
struct Child_Element {
    std::uint8_t Pad_0[0x38];
    void* Child_38;
    void* Child_40;
};
static_assert(offsetof(Child_Element, Child_38) == 0x38);
static_assert(offsetof(Child_Element, Child_40) == 0x40);

struct Child_List_Owner {
    std::uint8_t Pad_0[0x38];
    Child_Element** Begin_38;
    Child_Element** End_40;
};
static_assert(offsetof(Child_List_Owner, Begin_38) == 0x38);
static_assert(offsetof(Child_List_Owner, End_40) == 0x40);

struct Float_Target {
    std::uint8_t Pad_0[0x190];
    std::uint8_t Block_190[1];
};
static_assert(offsetof(Float_Target, Block_190) == 0x190);

// ---- 0x1404c1830 -----------------------------------------------------------
// Original name unknown. For each index below the count at +0x20: when the
// uint16 at Shorts[i] is 0, Bytes_0[i] and Bytes_10[i] are cleared, and when
// other is not null, other's arrays are updated (other.Shorts[i] 0 clears its
// bytes; nonzero sets its Bytes_0 to 0xff, clears Bytes_10 and sets Shorts to 1).
// When Shorts[i] is nonzero, Bytes_0[i] becomes 0xff, Bytes_10[i] is cleared, and
// other's Bytes_0 and Bytes_10 are cleared with its Shorts[i] set to 0.
struct Flag_Arrays {
    std::uint8_t* Bytes_0;
    std::uint16_t* Shorts_8;
    std::uint8_t* Bytes_10;
    std::uint8_t Pad_18[8];
    std::int32_t Count_20;
};
static_assert(offsetof(Flag_Arrays, Shorts_8) == 8);
static_assert(offsetof(Flag_Arrays, Bytes_10) == 0x10);
static_assert(offsetof(Flag_Arrays, Count_20) == 0x20);

}  // namespace

// ---- entry points ------------------------------------------------------------

std::uint32_t Count_Flagged_Entries(void* self) {
    const auto* owner = static_cast<const Flagged_Entry_Owner*>(self);
    const std::ptrdiff_t quotient = owner->End_100 - owner->Begin_f8;
    const auto remaining = static_cast<std::uint32_t>(quotient);
    std::uint32_t count = 0;
    for (std::uint32_t i = 0; i < remaining; ++i) {
        const Flagged_Entry* entry = owner->Begin_f8 + i;
        if (((entry->Flags_48 >> 3) & 1u) != 0) ++count;
    }
    return count;
}

std::uint8_t Process_Object_With_Subobject(void* self, void* stream) {
    auto* owner = static_cast<Subobject_Owner*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(stream);
    void* local = self;
    std::uint8_t acc = static_cast<std::uint8_t>(writer->Begin_Chunk(1) & 1);
    acc &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0));
    acc &= static_cast<std::uint8_t>(writer->Write(&local, 8, nullptr));
    acc &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uintptr_t>(local));
    acc &= static_cast<std::uint8_t>(writer->End_Chunk());
    acc &= static_cast<std::uint8_t>(writer->Begin_Chunk(0));
    acc &= static_cast<std::uint8_t>(leaf::Save_Selection_PZ(static_cast<void*>(owner->Subobject_10), static_cast<ChunkWriterClass*>(stream)));
    return static_cast<std::uint8_t>(static_cast<std::uint8_t>(writer->End_Chunk()) & acc);
}

void Fill_Entry_Table_From_List(void* self, void* source, std::uint32_t arg3, std::int32_t kind,
                                const std::uint32_t* triple, std::uint32_t last) {
    auto* table = static_cast<Entry_Table*>(self);
    const auto* list = static_cast<const Entry_Source_List*>(source);
    if (static_cast<std::uint32_t>(kind) - 1u < 0x4c) {
        const std::int32_t count = list->Count_10 < 0x7f ? list->Count_10 : 0x7f;
        table->Count_4c = count;
        for (std::int32_t i = 0; i < count; ++i) {
            table->Values_50[i] = list->Items_8[i]->Value_50;
        }
        table->Mask_48 = 0x3fffff;
        table->Arg_24c = arg3;
        table->Kind_250 = kind;
        table->Zero_254 = 0;
    }
    table->Triple_258[0] = triple[0];
    table->Triple_258[1] = triple[1];
    table->Triple_258[2] = triple[2];
    table->Last_264 = last;
}

void Release_Entry_Array(void* self) {engine::graphics::Clear_Surface_FX_Manager(*static_cast<engine::graphics::Surface_FX_Manager*>(self));}

void Drain_Node_List(void* self) {engine::resources::Clear_Movie_Database(*static_cast<engine::resources::Movie_Database*>(self));}

void Replace_Id_In_Lists(void* self, void* from, void* to) {
    auto* lists = static_cast<Id_Lists*>(self);
    const auto* from_object = static_cast<const Id_Keyed_Object*>(from);
    const auto* to_object = static_cast<const Id_Keyed_Object*>(to);
    Replace_Id_In_Range(lists->First_Begin_0, lists->First_End_8, from_object, to_object);
    Replace_Id_In_Range(lists->Second_Begin_18, lists->Second_End_20, from_object, to_object);
}

void Set_Float_On_Matching_Child(void* self, float value) {
    auto* list = static_cast<Child_List_Owner*>(self);
    void* key = Find_Child_By_Id(static_cast<void*>(engine::modes::Manager_Field<std::uint8_t,0x0>()), 0);
    if (key == nullptr) return;
    for (Child_Element** it = list->Begin_38; it != list->End_40; ++it) {
        if (static_cast<void*>(leaf::Find_Global_Child_SF(*it)) != key) continue;
        if (it == list->End_40) return;
        Child_Element* element = *it;
        if (element == nullptr) return;
        if (element->Child_40 == nullptr) return;
        auto* target = static_cast<Float_Target*>(element->Child_40);
        Scale_Add_Float_4c_For_Entries(static_cast<void*>(target->Block_190), value);
        return;
    }
}

void Dispatch_To_Matching_Child(void* self, std::uintptr_t arg2, std::uintptr_t arg3, std::uint8_t flag) {
    auto* list = static_cast<Child_List_Owner*>(self);
    void* key = *engine::modes::Manager_Field<void*,0x38>();
    if (key == nullptr) return;
    for (Child_Element** it = list->Begin_38; it != list->End_40; ++it) {
        if (static_cast<void*>(leaf::Find_Global_Child_SF(*it)) != key) continue;
        if (it == list->End_40) return;
        Child_Element* element = *it;
        if (element->Child_38 == nullptr) return;
        leaf::Set_Composite_Flag_QL(element->Child_38, reinterpret_cast<const void*>(arg2), arg3, static_cast<std::uint8_t>(flag));
        return;
    }
}

void Update_Flag_Arrays(void* self, void* other) {
    auto* a = static_cast<Flag_Arrays*>(self);
    auto* b = static_cast<Flag_Arrays*>(other);
    for (std::int32_t i = 0; i < a->Count_20; ++i) {
        if (a->Shorts_8[i] == 0) {
            a->Bytes_0[i] = 0;
            a->Bytes_10[i] = 0;
            if (b != nullptr) {
                if (b->Shorts_8[i] == 0) {
                    b->Bytes_0[i] = 0;
                    b->Bytes_10[i] = 0;
                } else {
                    b->Bytes_0[i] = 0xff;
                    b->Bytes_10[i] = 0;
                    b->Shorts_8[i] = 1;
                }
            }
        } else {
            a->Bytes_0[i] = 0xff;
            a->Bytes_10[i] = 0;
            if (b != nullptr) {
                b->Bytes_0[i] = 0;
                b->Bytes_10[i] = 0;
                b->Shorts_8[i] = 0;
            }
        }
    }
}

}  // namespace leaf

REIMPL_REPLACE(0x14041b6c0, leaf::Count_Flagged_Entries);
REIMPL_REPLACE(0x140422150, leaf::Process_Object_With_Subobject);
REIMPL_REPLACE(0x140429e60, leaf::Fill_Entry_Table_From_List);
REIMPL_REPLACE(0x140470d20, leaf::Release_Entry_Array);
REIMPL_REPLACE(0x1404809d0, leaf::Drain_Node_List);
REIMPL_REPLACE(0x140497460, leaf::Replace_Id_In_Lists);
REIMPL_REPLACE(0x1404b0310, leaf::Set_Float_On_Matching_Child);
REIMPL_REPLACE(0x1404b0d20, leaf::Dispatch_To_Matching_Child);
REIMPL_REPLACE(0x1404c1830, leaf::Update_Flag_Arrays);
