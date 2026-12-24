#include "game/gameobject/lifetime_resources.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/owner_groups.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group jc: small original routines from leaf_jc/ASSIGNMENT.txt that earlier
// workers skipped. Callees are called directly through their public names or the
// leaf:: entry points (leaf_api_jc.hpp), the msvc_stl helpers, or original runtime
// code with reimpl::call. Original names are unknown for most of them; the names
// describe what each routine does.
#include "game/players/registry_access.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_b/garrison_data_pack.hpp"
#include "game/datapack/dp_c/light_effect_data_pack.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"

namespace {

// ---- 0x14032fcd0 and 0x14037b3b0 -------------------------------------------
// Moves [first, last) into dest, element by element (0x28 bytes each). Each
// element is a game std::string (0x20 bytes) followed by a tail: 8 bytes for
// 0x14032fcd0, only the low 4 bytes for 0x14037b3b0 (the upper half of dest
// keeps its old contents). The source string is reset to an empty small string.
// Ends with Destroy_Range_Strings on the empty range [end, end); its third
// argument (r9, passed through by the original) is ignored by that helper.
// Returns the end of the written range.
struct String_Tail_Element_28 {
    game_stl::String Text_00;
    std::uint8_t Tail_20[8];
};
static_assert(sizeof(String_Tail_Element_28) == 0x28);
static_assert(offsetof(String_Tail_Element_28, Tail_20) == 0x20);

template <std::size_t TailBytes>
std::uint8_t* Move_String_Records_28(String_Tail_Element_28* first, String_Tail_Element_28* last,
                                     String_Tail_Element_28* dest, std::uintptr_t extra) {
    for (; first != last; ++first, ++dest) {
        std::memcpy(&dest->Text_00, &first->Text_00, sizeof(game_stl::String));
        game_stl::Construct_Empty(&first->Text_00);
        std::memcpy(dest->Tail_20, first->Tail_20, TailBytes);
    }
    (void)extra;
    statics::Destroy_Range_Strings<0x28>(reinterpret_cast<std::uint8_t*>(dest), reinterpret_cast<std::uint8_t*>(dest));
    return reinterpret_cast<std::uint8_t*>(dest);
}
REIMPL_REPLACE(0x14032fcd0, (Move_String_Records_28<8>));
REIMPL_REPLACE(0x14037b3b0, (Move_String_Records_28<4>));

// ---- 0x1403303d0 ------------------------------------------------------------
// Looks up an element by name in a pointer table. The table is case-insensitive
// compared (_stricmp, 0x140775fec) with each element's name, which is a game
// string at the element's start. Returns the first match, or null.
struct Named_Element_Table {
    std::uint8_t Pad_00[0x10];
    void** Items_10;
    std::int32_t Count_18;
};
static_assert(offsetof(Named_Element_Table, Items_10) == 0x10);
static_assert(offsetof(Named_Element_Table, Count_18) == 0x18);

void* Find_Named_Element_Case_Insensitive(Named_Element_Table* self, game_stl::String* key) {
    std::int32_t index = 0;
    if (0 < self->Count_18) {
        do {
            auto* element = static_cast<game_stl::String*>(self->Items_10[index]);
            if (foundation::Compare_Case_Insensitive(element->c_str(), key->c_str()) == 0) {
                return self->Items_10[index];
            }
            ++index;
        } while (index < self->Count_18);
    }
    return nullptr;
}

// ---- 0x140365c00 ------------------------------------------------------------
// Allocates storage for `count` pointers of a std::vector<void*> (count * 8
// bytes, with the game's 32-byte aligned block for 4 KiB and larger). Throws
// length_error for counts that overflow. The vector ends with size = capacity =
// count. The caller ignores the return value.
void Allocate_Pointer_Vector_Storage(game_stl::Vector<void*>* vector, std::uint64_t count) {
    if (count >= 0x2000000000000000ULL) {
        leaf::Throw_Bad_Array_New_Length_Entry();
    }
    const std::uint64_t bytes = count * 8;
    auto** storage = static_cast<void**>(game_stl::Allocate_Bytes(bytes));
    vector->First = storage;
    vector->Last = storage;
    vector->End = storage + count;
}
REIMPL_REPLACE(0x140365c00, Allocate_Pointer_Vector_Storage);

// Native pointer-vector destruction369d70/3bcb40 moved to foundation/nested_pointer_vectors.cpp.
// ---- 0x14039a230 and 0x14039a450 --------------------------------------------
// Finds the owner object for `key` in the owner table at 0x140a16fd0 (index is
// the low dword of the key argument, rdx). The second object is found by index
// too: index +0x58 when the byte at +0x335 is 0xff, else the sub-record at +0xb8
// (+0x6c when the flag argument is zero, +0x74 otherwise). Returns the relation
// between the two objects, or 0 when either lookup fails.
// ---- 0x14039f2a0 ------------------------------------------------------------
// Ensures the 0x40-byte light-effect data object at +0x1a8 exists (created with
// its constructor, 0x1404ee420) and stores the ratio of two globals as a float
// in its dword at +0x28: (float)(uint32 at 0x140b0a320) / (float)(int32 at
// 0x140b0a340). If the game allocator returns null, the original would write
// through the null pointer; this port skips the store in that case.
struct Ratio_Holder_Owner {
    std::uint8_t Pad_00[0x1a8];
    LightEffectDataPackClass* Holder_1a8;
};
static_assert(offsetof(Ratio_Holder_Owner, Holder_1a8) == 0x1a8);

void Ensure_Holder_And_Set_Ratio(Ratio_Holder_Owner* self) {
    LightEffectDataPackClass* holder = self->Holder_1a8;
    if (holder == nullptr) {
        void* memory = game_stl::Game_New(0x40);
        holder = memory != nullptr ? new (memory) LightEffectDataPackClass() : nullptr;
        self->Holder_1a8 = holder;
    }
    if (holder == nullptr) {
        return;
    }
    const float ratio = static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) /
                        static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    std::memcpy(&holder->Value28, &ratio, sizeof ratio);
}

// ---- 0x14040bb70 ------------------------------------------------------------
// Destroys a 0x30-byte object whose vector storage (+0x18: First, Last, End) is
// freed first (the same release as Free_Pointer_Vector_Storage), then the object
// itself is freed with the sized operator delete, 0x30 bytes.
struct Owned_Vector_Object_30 {
    std::uint8_t Pad_00[0x18];
    game_stl::Vector<void*> Items_18;
};
static_assert(sizeof(Owned_Vector_Object_30) == 0x30);
static_assert(offsetof(Owned_Vector_Object_30, Items_18) == 0x18);

void Destroy_Vector_Object_30(std::uintptr_t ignored, Owned_Vector_Object_30* self) {
    (void)ignored;
    foundation::Destroy_Pointer_Vector(&self->Items_18);
    game_stl::Game_Delete(self, 0x30);
}
REIMPL_REPLACE(0x14040bb70, Destroy_Vector_Object_30);

// ---- 0x1403fa420 ------------------------------------------------------------
// Returns 1 when the global-kind test at 0x140b153e0 passes. Otherwise returns 0
// when the object's sub-record at +0xb8 is missing or flagged at +0x2e0; when
// the child found by id 0 at 0x140b153e0 is not flagged at +0x340, the sub-record
// flag at +0x2c9 is returned; else 1.
struct Kind_Flag_Owner_Record {
    std::uint8_t Pad_00[0x2c9];
    std::uint8_t Flag_2c9;
    std::uint8_t Pad_2ca[0x2e0 - 0x2ca];
    std::uint8_t Flag_2e0;
};
static_assert(offsetof(Kind_Flag_Owner_Record, Flag_2c9) == 0x2c9);
static_assert(offsetof(Kind_Flag_Owner_Record, Flag_2e0) == 0x2e0);

struct Kind_Flag_Object {
    std::uint8_t Pad_00[0xb8];
    Kind_Flag_Owner_Record* Owner_b8;
};
static_assert(offsetof(Kind_Flag_Object, Owner_b8) == 0xb8);

struct Child_Flag_Record {
    std::uint8_t Pad_00[0x340];
    std::uint8_t Flag_340;
};
static_assert(offsetof(Child_Flag_Record, Flag_340) == 0x340);

std::uint8_t Global_Kind_Or_Owner_Flag(std::uintptr_t ignored, Kind_Flag_Object* object) {
    (void)ignored;
    if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
        return 1;
    }
    Kind_Flag_Owner_Record* owner = object->Owner_b8;
    if (owner == nullptr || owner->Flag_2e0 != 0) {
        return 0;
    }
    auto* child = static_cast<Child_Flag_Record*>(leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
    if (child->Flag_340 == 0) {
        return owner->Flag_2c9;
    }
    return 1;
}
REIMPL_REPLACE(0x1403fa420, Global_Kind_Or_Owner_Flag);

// ---- 0x1404903c0 ------------------------------------------------------------
// Copies the values of a source list into the record at param_1: the source
// count (capped at 0x7f) into +0x244 and each source element's int at +0x50
// into the table at +0x48. Then sets +0x248 from `other` (+0x50), stores the
// flag byte at +0x24c, and sets +0x24 unless index is -1. A count below one
// copies nothing.
struct Value_Table_Record {
    std::uint8_t Pad_00[0x24];
    std::int32_t Index_24;
    std::uint8_t Pad_28[0x48 - 0x28];
    std::int32_t Values_48[0x7f];
    std::int32_t Count_244;
    std::int32_t Value_248;
    std::uint8_t Flag_24c;
};
static_assert(offsetof(Value_Table_Record, Index_24) == 0x24);
static_assert(offsetof(Value_Table_Record, Values_48) == 0x48);
static_assert(offsetof(Value_Table_Record, Count_244) == 0x244);
static_assert(offsetof(Value_Table_Record, Value_248) == 0x248);
static_assert(offsetof(Value_Table_Record, Flag_24c) == 0x24c);

struct Value_Source_Element {
    std::uint8_t Pad_00[0x50];
    std::int32_t Value_50;
};
static_assert(offsetof(Value_Source_Element, Value_50) == 0x50);

struct Value_Source_List {
    std::uint8_t Pad_00[8];
    Value_Source_Element** Items_08;
    std::int32_t Count_10;
};
static_assert(offsetof(Value_Source_List, Items_08) == 0x8);
static_assert(offsetof(Value_Source_List, Count_10) == 0x10);

void Copy_Values_Into_Table_Record(Value_Table_Record* self, Value_Source_List* source, Value_Source_Element* other,
                                   std::int32_t index, std::uint8_t flag) {
    const std::int32_t count = source->Count_10;
    self->Flag_24c = flag;
    bool copy = true;
    if (count < 0x7f) {
        self->Count_244 = count;
        copy = count >= 1;
    } else {
        self->Count_244 = 0x7f;
    }
    if (copy) {
        std::int32_t k = 0;
        do {
            self->Values_48[k] = source->Items_08[k]->Value_50;
            ++k;
        } while (k < self->Count_244);
    }
    self->Value_248 = other->Value_50;
    if (index != -1) {
        self->Index_24 = index;
    }
}
REIMPL_REPLACE(0x1404903c0, Copy_Values_Into_Table_Record);

// ---- 0x1404c19f0 and 0x1404c1a60 --------------------------------------------
// Initializes a 0xc04-byte table of 0x301 dwords: word 0 = -1, word 1 = 0,
// word 2 = 0 and the last word (index 0x300) = -1. Then the dwords are copied
// forward by three positions in order (word[n + 3] = word[n] for n = 0 .. 0x2fc),
// an overlapping copy in which later reads see earlier writes. 0x1404c19f0 returns
// the table; 0x1404c1a60 returns nothing.
struct Dword_Shift_Table {
    std::uint32_t Words[0x301];
};
static_assert(sizeof(Dword_Shift_Table) == 0xc04);

void Initialize_Dword_Shift_Table(Dword_Shift_Table* table) {
 engine::simulation::Reset_Frame_History(table);
}

Dword_Shift_Table* Initialize_Dword_Shift_Table_Return_Self(Dword_Shift_Table* table) {
    Initialize_Dword_Shift_Table(table);
    return table;
}
REIMPL_REPLACE(0x1404c19f0, Initialize_Dword_Shift_Table_Return_Self);
REIMPL_REPLACE(0x1404c1a60, Initialize_Dword_Shift_Table);

// ---- 0x1404cce30 ------------------------------------------------------------
// Appends a pointer to the global pointer vector at 0x140a2bb90 (a
// DynamicVectorClass<void*>: vtable, data at +8, count at +0x10, capacity at
// +0x14 with its top bit kept as a flag). When the count reaches the capacity the
// vector grows to capacity + max(capacity / 10, 10) through the resize helper.
struct Global_Pointer_Vector {
    void* Vtable_00;
    void** Data_08;
    std::int32_t Count_10;
    std::int32_t Max_14;
};
static_assert(offsetof(Global_Pointer_Vector, Data_08) == 0x8);
static_assert(offsetof(Global_Pointer_Vector, Count_10) == 0x10);
static_assert(offsetof(Global_Pointer_Vector, Max_14) == 0x14);

void Append_To_Global_Pointer_Vector(void* value) {
    auto* vector = static_cast<Global_Pointer_Vector*>(gameobject::Radius_Objects());
    // The original doubles the dword and shifts back: the capacity is the low 31 bits, sign-extended.
    const std::int32_t capacity = static_cast<std::int32_t>(static_cast<std::uint32_t>(vector->Max_14) << 1) >> 1;
    if (capacity <= vector->Count_10) {
        std::int32_t grow = capacity / 10;
        if (grow < 10) {
            grow = 10;
        }
        leaf::Resize_Pointer_Vector_BV(vector, static_cast<std::uint32_t>(grow + capacity), 0, 1);
    }
    vector->Data_08[vector->Count_10] = value;
    ++vector->Count_10;
}
REIMPL_REPLACE(0x1404cce30, Append_To_Global_Pointer_Vector);

// ---- 0x14046ff50 and 0x14048b820 -------------------------------------------
// Both start the same way: the flag byte at +0 is cleared, and the game string at
// +8 is emptied in place (size 0, first byte 0; its capacity and heap buffer stay).
// They then clear a std::_Tree whose head pointer is in the object. The tree is
// emptied the way std::_Tree::_Erase walks it: the root is taken from head->Parent,
// each left-spine node's right subtree is erased, the node is freed with the
// sized operator delete (0x30 bytes), and the walk continues left. The head is reset to point
// to itself and the count is cleared.
void Clear_Game_String_In_Place(game_stl::String* text) {
    text->Size = 0;
    char* data = text->Capacity > 0xf ? text->Pointer : text->Buffer;
    data[0] = 0;
}

// 0x14046ff50: tree at +0x30 (head pointer) with count at +0x38.
struct Flagged_Name_Tree_Owner {
    std::uint8_t Flag_00;
    game_stl::String Name_08;
    std::uint8_t Pad_28[0x30 - 0x28];
    statics::TreeNodeLayout* Map_Head_30;
    std::uint64_t Map_Size_38;
};
static_assert(offsetof(Flagged_Name_Tree_Owner, Name_08) == 0x8);
static_assert(offsetof(Flagged_Name_Tree_Owner, Map_Head_30) == 0x30);
static_assert(offsetof(Flagged_Name_Tree_Owner, Map_Size_38) == 0x38);

void Clear_Flagged_Name_And_Tree_Owner(Flagged_Name_Tree_Owner* self) {
    self->Flag_00 = 0;
    Clear_Game_String_In_Place(&self->Name_08);
    statics::TreeNodeLayout* head = self->Map_Head_30;
    statics::TreeNodeLayout* node = head->Parent;
    while (node->IsNil == 0) {
        statics::Erase_Tree_Trivial<0x30>(&self->Map_Head_30, &self->Map_Head_30, node->Right);
        statics::TreeNodeLayout* left = node->Left;
        game_stl::Game_Delete(node, 0x30);
        node = left;
    }
    head->Parent = head;
    head->Left = head;
    head->Right = head;
    self->Map_Size_38 = 0;
}
REIMPL_REPLACE(0x14046ff50, Clear_Flagged_Name_And_Tree_Owner);

// 0x14048b820: flag and name as above, an identity map at +0x28 (0x40 bytes), two
// qwords at +0x68 and +0x70 (the second takes the first), and a tree head at +0x80
// with count at +0x88. The tree is erased with the value destructor 0x14001ec10
// (value at node +0x20, node size 0x50).
struct Tree_Identity_Owner {
    std::uint8_t Flag_00;
    game_stl::String Name_08;
    std::uint8_t Identity_28[0x40];
    std::uint64_t Field_68;
    std::uint64_t Field_70;
    std::uint8_t Pad_78[8];
    statics::TreeNodeLayout* Map_Head_80;
    std::uint64_t Map_Size_88;
};
static_assert(offsetof(Tree_Identity_Owner, Identity_28) == 0x28);
static_assert(offsetof(Tree_Identity_Owner, Field_68) == 0x68);
static_assert(offsetof(Tree_Identity_Owner, Field_70) == 0x70);
static_assert(offsetof(Tree_Identity_Owner, Map_Head_80) == 0x80);
static_assert(offsetof(Tree_Identity_Owner, Map_Size_88) == 0x88);

void Clear_Tree_And_Identity_Owner(Tree_Identity_Owner* self) {
    self->Flag_00 = 0;
    Clear_Game_String_In_Place(&self->Name_08);
    statics::TreeNodeLayout* head = self->Map_Head_80;
    statics::Erase_Tree<0x14001ec10, 0x20, 0x50>(&self->Map_Head_80, &self->Map_Head_80, head->Parent);
    head->Parent = head;
    head->Left = head;
    head->Right = head;
    self->Map_Size_88 = 0;
    foundation::clear_identity_map(reinterpret_cast<foundation::IdentityMap*>(self->Identity_28));
    self->Field_70 = self->Field_68;
}
REIMPL_REPLACE(0x14048b820, Clear_Tree_And_Identity_Owner);

// ---- 0x14038f7b0 ------------------------------------------------------------
// For the link at +0x210 of the object (kind at +8 must be 1 or 2): finds the
// registry object with the link's id (collision::Find_Object_By_Id, registry at
// +0x18 of the global at 0x140b15418). That object's garrison data pack at +0x210
// is created when missing (0x38 bytes, GarrisonDataPackClass), and the pack's
// Field_34 is decremented once. If the game allocator returns null, the original
// decrements through the null pointer; this port returns without that write.
struct Garrison_Link {
    std::uint8_t Pad_00[8];
    std::int32_t Kind_08;
    std::uint32_t Id_0c;
    std::uint8_t Pad_10[0x210 - 0x10];
    GarrisonDataPackClass* Pack_210;
};
static_assert(offsetof(Garrison_Link, Kind_08) == 0x8);
static_assert(offsetof(Garrison_Link, Id_0c) == 0xc);
static_assert(offsetof(Garrison_Link, Pack_210) == 0x210);

struct Garrison_Link_Owner {
    std::uint8_t Pad_00[0x210];
    Garrison_Link* Link_210;
};
static_assert(offsetof(Garrison_Link_Owner, Link_210) == 0x210);

struct Garrison_Registry_Holder {
    std::uint8_t Pad_00[0x18];
    void* Registry_18;
};
static_assert(offsetof(Garrison_Registry_Holder, Registry_18) == 0x18);

void Ensure_Garrison_Pack_And_Release(Garrison_Link_Owner* self) {
    Garrison_Link* link = self->Link_210;
    if (link == nullptr || static_cast<std::uint32_t>(link->Kind_08) - 1 >= 2) {
        return;
    }
    void* registry = (*engine::modes::Manager_Field<Garrison_Registry_Holder*,0x38>())->Registry_18;
    void* found = collision::Find_Object_By_Id(registry, link->Id_0c);
    if (found == nullptr) {
        return;
    }
    auto* target = static_cast<Garrison_Link*>(found);
    GarrisonDataPackClass* pack = target->Pack_210;
    if (pack == nullptr) {
        void* memory = game_stl::Game_New(0x38);
        pack = memory != nullptr ? new (memory) GarrisonDataPackClass() : nullptr;
        target->Pack_210 = pack;
        if (pack == nullptr) {
            return;
        }
    }
    pack->Field_34 -= 1;
}

}  // namespace

// Entry points for callers in other groups (declared in leaf_api_jc.hpp). These
// routines are reached through reimpl::call from other files, so they take
// untyped object pointers and cast them inside.
namespace leaf {
void* Move_Name_Dword_Records_JC(void* first,void* last,void* dest){return Move_String_Records_28<4>(static_cast<String_Tail_Element_28*>(first),static_cast<String_Tail_Element_28*>(last),static_cast<String_Tail_Element_28*>(dest),0);}
void* Move_Name_Qword_Records_JC(void* first,void* last,void* dest){return Move_String_Records_28<8>(static_cast<String_Tail_Element_28*>(first),static_cast<String_Tail_Element_28*>(last),static_cast<String_Tail_Element_28*>(dest),0);}

// 0x1403303d0: first element of the table whose name matches the key (case-insensitive).
void* Find_Named_Element_Entry(void* self, void* key) {
    return Find_Named_Element_Case_Insensitive(static_cast<Named_Element_Table*>(self),
                                               static_cast<game_stl::String*>(key));
}
REIMPL_REPLACE(0x1403303d0, leaf::Find_Named_Element_Entry);

// 0x1403bcb40: frees the pointer vector storage for each vector in [first, last).


// 0x14039a230: owner pair test through leaf::Flag_Table_Is_Clear_For_Entry.
// 0x14039f2a0: ensures the light-effect holder at +0x1a8 and stores the ratio at its +0x28.
void Ensure_Holder_And_Set_Ratio_Entry(void* self) {
    Ensure_Holder_And_Set_Ratio(static_cast<Ratio_Holder_Owner*>(self));
}
REIMPL_REPLACE(0x14039f2a0, leaf::Ensure_Holder_And_Set_Ratio_Entry);



// 0x14038f7b0: ensures the garrison pack of the linked object and releases one count.
void Ensure_Garrison_Pack_And_Release_Entry(void* self) {
    Ensure_Garrison_Pack_And_Release(static_cast<Garrison_Link_Owner*>(self));
}
REIMPL_REPLACE(0x14038f7b0, leaf::Ensure_Garrison_Pack_And_Release_Entry);

}  // namespace leaf
namespace leaf { std::uint8_t Global_Kind_Or_Owner_Flag_Entry(std::uintptr_t ignored, void* object) { return Global_Kind_Or_Owner_Flag(ignored, static_cast<Kind_Flag_Object*>(object)); } }  // 0x1403fa420
namespace leaf { void Copy_Values_Into_Table_Record_Entry(void* self, void* source, void* other, std::int32_t index, std::uint8_t flag) { ::Copy_Values_Into_Table_Record(static_cast<Value_Table_Record*>(self), static_cast<Value_Source_List*>(source), static_cast<Value_Source_Element*>(other), index, flag); } }  // 0x1404903c0
namespace leaf { void Initialize_Dword_Shift_Table_KK_Entry(void* table) { Initialize_Dword_Shift_Table(static_cast<Dword_Shift_Table*>(table)); } }  // 0x1404c1a60
namespace leaf { void Clear_Tree_And_Identity_Owner_KS_Entry(void* self) { Clear_Tree_And_Identity_Owner(static_cast<Tree_Identity_Owner*>(self)); } }  // 0x14048b820
namespace leaf { void Destroy_Vector_Object_30_KY_Entry(std::uintptr_t ignored, void* self) { ::Destroy_Vector_Object_30(ignored, static_cast<Owned_Vector_Object_30*>(self)); } }  // 0x14040bb70

namespace leaf {
void Append_Radius_Object_JC(void* value) {
    ::Append_To_Global_Pointer_Vector(value);
}
}  // namespace leaf
