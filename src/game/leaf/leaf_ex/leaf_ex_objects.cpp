#include "game/leaf/leaf_ex/minimap_refresh.hpp"
#include "game/ui/named_metadata.hpp"
#include "game/text/font_manager.hpp"
#include "game/ui/component_categories.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/text/font_manager.hpp"
// Leaf group ex: object, string, list and global-table routines. Original names
// are unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_fc/leaf_api_fc.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"

namespace leaf_ex {
namespace {

// Two cached name ids: the game string at +0x2840 with the id at +0x2860, and
// the game string at +0x2890 with the id at +0x28b0.
struct Cached_Name_Owner {
    std::uint8_t Unknown00[0x2840];
    statics::GameString Name_2840;
    std::int32_t Id_2860;
    std::uint8_t Unknown2864[0x2890 - 0x2864];
    statics::GameString Name_2890;
    std::int32_t Id_28B0;
};
static_assert(offsetof(Cached_Name_Owner, Name_2840) == 0x2840);
static_assert(offsetof(Cached_Name_Owner, Id_2860) == 0x2860);
static_assert(offsetof(Cached_Name_Owner, Name_2890) == 0x2890);
static_assert(offsetof(Cached_Name_Owner, Id_28B0) == 0x28b0);

// One 0x28-byte element: an unknown qword, then a game string at +0x8.
struct Named_String_Element {
    std::uint8_t Unknown00[8];
    statics::GameString Text_08;
};
static_assert(sizeof(Named_String_Element) == 0x28);
static_assert(offsetof(Named_String_Element, Text_08) == 0x08);

// Object of 0x18 bytes whose secondary RefCountClass subobject sits at +0x8.
struct Ref_Subobject_Object {
    std::uint8_t Unknown00[8];
    std::uint8_t RefCount_08[0x10];
};
static_assert(sizeof(Ref_Subobject_Object) == 0x18);

// Node of an intrusive list: next at +0, previous at +8, the value at +0x10.
struct List_Node {
    List_Node* Next_00;
    List_Node* Prev_08;
    void* Value_10;
};
static_assert(sizeof(List_Node) == 0x18);

// List head: the sentinel node and the element count.
struct List_Head {
    List_Node* Sentinel_00;
    std::uint64_t Size_08;
};
static_assert(offsetof(List_Head, Size_08) == 0x08);

// Object that stores the list it belongs to at +0x90.
struct Listed_Object {
    std::uint8_t Unknown00[0x90];
    List_Head* Owner_90;
};
static_assert(offsetof(Listed_Object, Owner_90) == 0x90);

// Global table of 965 entries of 0x48 bytes at 0x140a174e0: a name (const char*)
// at +0 and the object bound to it at +8.
struct Named_Table_Entry {
    const char* Name_00;
    void* Object_08;
    std::uint8_t Unknown10[0x38];
};
static_assert(sizeof(Named_Table_Entry) == 0x48);
constexpr std::int32_t kNamedTableCount = 0x3c5;

// Object bound to a named table entry: the entry pointer at +0x98, the entry
// index at +0xa8 and a pointer at +0xc8.
struct Named_Action_View {
    std::uint8_t Unknown00[0x98];
    Named_Table_Entry* Entry_98;
    std::uint8_t Unknown_A0[0xa8 - 0xa0];
    std::int32_t Index_A8;
    std::uint8_t Unknown_AC[0xc8 - 0xac];
    void* Sub_C8;
};
static_assert(offsetof(Named_Action_View, Entry_98) == 0x98);
static_assert(offsetof(Named_Action_View, Index_A8) == 0xa8);
static_assert(offsetof(Named_Action_View, Sub_C8) == 0xc8);

// Object with a float-valued pair: mode at +0x18, value at +0x24.
struct Scaled_Owner {
    std::uint8_t Unknown00[0x18];
    std::int32_t Mode_18;
    std::uint8_t Unknown1C[0x24 - 0x1c];
    std::int32_t Value_24;
};
static_assert(offsetof(Scaled_Owner, Mode_18) == 0x18);
static_assert(offsetof(Scaled_Owner, Value_24) == 0x24);

// Object with a 64-entry dword buffer pointer at +0x60.
struct Palette_Owner {
    std::uint8_t Unknown00[0x60];
    std::uint32_t* Buffer_60;
};
static_assert(offsetof(Palette_Owner, Buffer_60) == 0x60);

// Object with the first pointer at +0 and a flag dword at +0x4e8.
struct Forward_Owner {
    void* First_00;
    std::uint8_t Unknown08[0x4e8 - 0x08];
    std::int32_t Flag_4E8;
};
static_assert(offsetof(Forward_Owner, Flag_4E8) == 0x4e8);

// Object with a sub-object at +0x78.
struct Sub78_Owner {
    std::uint8_t Unknown00[0x78];
    std::uint8_t Sub_78;
};
static_assert(offsetof(Sub78_Owner, Sub_78) == 0x78);

// Object with a mode dword at +0x8 and an owner pointer at +0.
struct Mode_Owner {
    void* Owner_00;
    std::int32_t Mode_08;
};
static_assert(offsetof(Mode_Owner, Mode_08) == 0x08);

}  // namespace

// Original name unknown. Cached name ids, looked up through 0x140427410 on the
// global at 0x140b2f170.
// With a true flag: when the id at +0x28b0 is -1 it stores the lookup of the name
// at +0x2890 there. It then returns the id at +0x2860, which this path never
// refreshes (the original's quirk, kept).
// With a false flag: when the id at +0x2860 is -1 it stores the lookup of the name
// at +0x2840 there and returns that lookup result; otherwise it returns the id.
std::uint32_t Get_Cached_Name_Id(void* self, bool use_second_name) {
    auto* owner = static_cast<Cached_Name_Owner*>(self);
    if (use_second_name) {
        if (owner->Id_28B0 == -1) {
            owner->Id_28B0 = static_cast<std::int32_t>(leaf::Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),
                                                       &owner->Name_2890));
        }
        return static_cast<std::uint32_t>(owner->Id_2860);
    }
    if (owner->Id_2860 == -1) {
        const std::uint32_t id = static_cast<std::uint32_t>(leaf::Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),
                                                             &owner->Name_2840));
        owner->Id_2860 = static_cast<std::int32_t>(id);
        return id;
    }
    return static_cast<std::uint32_t>(owner->Id_2860);
}

// Original name unknown. Destroys a range of 0x28-byte elements: each game string
// at +0x8 is tidied (its heap buffer freed and the string left empty). The first
// argument is not read by the original.
void Tidy_Strings_In_Range_0x28(void* unused, Named_String_Element* first, Named_String_Element* last) {
    (void)unused;
    for (; first != last; ++first) statics::Tidy_Game_String(&first->Text_08);
}

// Original name unknown. Scalar deleting destructor of a 0x18-byte object whose
// RefCountClass subobject is at +0x8 (vtable 0x1407ff8b8). Only that subobject's
// vtable is set; the object's own first vtable is not touched by the original.
// The object is freed with the sized operator delete when bit 0 of the flags is set.
void* Deleting_Destroy_Ref_Subobject(void* self, std::uint8_t flags) {
    auto* object = static_cast<Ref_Subobject_Object*>(self);
    reimpl::use_original_vtable(object->RefCount_08, 0x1407ff8b8);
    if ((flags & 1) != 0) reimpl::call<void>(0x140769c94, self, std::uintptr_t{0x18});
    return self;
}

// Original name unknown. Appends an object to the intrusive list `list`: a node
// holding the object is allocated (0x18 bytes) and linked before the sentinel. The
// object's +0x90 receives the list. A full list (size 0xaaaaaaaaaaaaaaa) raises
// the "list too long" exception through 0x1407408dc, which does not return.
void Push_Back_Listed_Object(List_Head* list, Listed_Object* object) { engine::ui::Append_Component_Category(list,object); }

// Original name unknown. Returns mode/value ratio: when the mode at +0x18 is 1, the
// value at +0x24 divided by the int global at 0x140b0a340 (as floats); otherwise 0.
float Get_Value_Over_Global_Scale(void* self) {
    auto* owner = static_cast<Scaled_Owner*>(self);
    if (owner->Mode_18 != 1) return 0.0f;
    return static_cast<float>(owner->Value_24) /
           static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
}

// Original name unknown. Zeroes the object pointer (+8) of every entry of the
// named table at 0x140a174e0.
void Clear_Named_Table_Objects() {
    engine::ui::Clear_Named_Bindings();
}

// Original name unknown. For named table entry `index` with an object bound to it,
// calls 0x1402647c0 on the object's +0xc8 pointer to get a count, then calls
// 0x140265490 with count - 1 and the float (uint 0x140b0a320) / (int 0x140b0a340).
void Update_Named_Table_Scale(std::int32_t index) {
    void* binding=engine::ui::Named_Binding(index);
    if (!binding) return;
    auto* action = static_cast<Named_Action_View*>(binding);
    void* sub = action->Sub_C8;
    const std::int32_t count = static_cast<std::int32_t>(leaf::Model_Get_Animation_Frame_Count_LX(sub));
    const float scale = static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) /
                        static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    leaf::Set_Animation_Frame_Integer_ML(sub, count - 1, scale);
}

// Original name unknown. Binds the named table: for each entry, the named action
// with that name (looked up in the registry at 0x140b27f60) gets the entry pointer
// at +0x98 and the entry index at +0xa8, and the entry records the object.
void Bind_Named_Table_To_Actions() {
    engine::ui::Bind_Named_Metadata();
}

// Original name unknown. Replaces the global pointer at 0x140b2bc88: the old value
// (if any) is released through 0x140260f10 with the lock global 0x140b0a130, then
// the new value is stored.
void Replace_Global_Object_140B2BC88(void* object) {engine::text::Adopt_Component_Fallback_Font(object);}

// Original name unknown. Tail-forwards to 0x140355e00 with the same first two
// arguments, the sub-object at +0x78 of the third, and the third as the fourth.
// Nothing is done for a null third argument. The tail call's rax is passed
// on (0x140532aa0 tail-jumps here); the target is void and the only caller
// (leaf_in Forward_Count_To_Sub78) ignores rax, so this is void too.
void Forward_Sub78_Call(void* first, std::uint64_t second, void* third) {
    if (third == nullptr) return;
    auto* owner = static_cast<Sub78_Owner*>(third);
    leaf::Spawn_Panel_Model_YW(first, static_cast<std::uint32_t>(second), reinterpret_cast<const float*>(&owner->Sub_78), third);
}

// Original name unknown. When the flag at +0x4e8 is zero and the first pointer is
// set, forwards that pointer to 0x140268ea0.
void Forward_First_Pointer_If_Enabled(void* self) {
    auto* owner = static_cast<Forward_Owner*>(self);
    if (owner->Flag_4E8 != 0) return;
    if (owner->First_00 == nullptr) return;
    leaf::Release_Pending_Handle_470(owner->First_00);
}

// Original name unknown. Mode dword at +8: when it is not 1 the owner pointer at +0
// goes to 0x140269a30; when it is 1, the object itself goes to 0x140359ae0.
void Dispatch_By_Mode_Count(void* self) {
    auto* owner = static_cast<Mode_Owner*>(self);
    if (owner->Mode_08 != 1) {
        leaf::Clear_Minimap_Pixels_WA(owner->Owner_00);
        return;
    }
    leaf::Refresh_Minimap_Colors_WI(self);
}

// Original name unknown. Fills the 64 dwords at the buffer pointer +0x60 with
// 0xff000000 (opaque alpha). Does nothing when the buffer pointer is null.
void Fill_Opaque_Palette_64(void* self) {
    auto* owner = static_cast<Palette_Owner*>(self);
    if (owner->Buffer_60 == nullptr) return;
    for (std::int32_t i = 0; i < 64; ++i) owner->Buffer_60[i] = 0xff000000u;
}

}  // namespace leaf_ex

REIMPL_REPLACE(0x14033e6f0, leaf_ex::Get_Cached_Name_Id);
REIMPL_REPLACE(0x14033f570, leaf_ex::Tidy_Strings_In_Range_0x28);
REIMPL_REPLACE(0x14033fb20, leaf_ex::Deleting_Destroy_Ref_Subobject);
REIMPL_REPLACE(0x14034b2c0, leaf_ex::Push_Back_Listed_Object);
REIMPL_REPLACE(0x140340030, leaf_ex::Get_Value_Over_Global_Scale);
REIMPL_REPLACE(0x140347c10, leaf_ex::Clear_Named_Table_Objects);
REIMPL_REPLACE(0x140347c70, leaf_ex::Update_Named_Table_Scale);
REIMPL_REPLACE(0x140347da0, leaf_ex::Bind_Named_Table_To_Actions);
REIMPL_REPLACE(0x140351d20, leaf_ex::Replace_Global_Object_140B2BC88);
REIMPL_REPLACE(0x140355de0, leaf_ex::Forward_Sub78_Call);
REIMPL_REPLACE(0x140356b80, leaf_ex::Forward_First_Pointer_If_Enabled);
REIMPL_REPLACE(0x1403585f0, leaf_ex::Dispatch_By_Mode_Count);
REIMPL_REPLACE(0x140358a80, leaf_ex::Fill_Opaque_Palette_64);
