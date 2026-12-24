#include "game/ui/custom_image.hpp"
#include "game/ui/ui_scenes.hpp"
// Leaf group fm: dialog control action and state routines. Original names are
// unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include <bit>
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_vk/leaf_api_vk.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"

namespace leaf_fm {
namespace {

// The list object at +0xe0. Its element vector is 8-byte entries with begin at
// +0xa8 and end at +0xb0.
struct PendingList {
    std::uint8_t Unknown00[0xa8];
    std::uintptr_t Begin_a8;
    std::uintptr_t End_b0;
};
static_assert(offsetof(PendingList, Begin_a8) == 0xa8);
static_assert(offsetof(PendingList, End_b0) == 0xb0);

// The control object shared by the routines below. +0x98 is a std::wstring
// (union of an 8-wchar inline buffer and a heap pointer; size at +0xa8,
// capacity at +0xb0). +0xd8 is a dword, +0xe0 a pointer to a PendingList,
// +0x150 a member, and +0x2a8 a flag byte.
struct DialogControlFields {
    std::uint8_t Unknown00[0x98];
    union {
        wchar_t* Heap_98;
        wchar_t Inline_98[8];
    } Name_98;
    std::uint64_t Name_Size_a8;
    std::uint64_t Name_Capacity_b0;
    std::uint8_t Unknown_b8[0x10];
    std::uint8_t Unknown_c8[0x10];
    std::uint32_t Dword_d8;
    PendingList* Pending_e0;
    std::uint8_t Unknown_e8[0x150 - 0xe8];
    std::uint8_t Member_150[0x158];
    std::uint8_t Flag_2a8;
};
static_assert(sizeof(DialogControlFields::Name_98) == 0x10);
static_assert(offsetof(DialogControlFields, Name_Size_a8) == 0xa8);
static_assert(offsetof(DialogControlFields, Name_Capacity_b0) == 0xb0);
static_assert(offsetof(DialogControlFields, Dword_d8) == 0xd8);
static_assert(offsetof(DialogControlFields, Pending_e0) == 0xe0);
static_assert(offsetof(DialogControlFields, Member_150) == 0x150);
static_assert(offsetof(DialogControlFields, Flag_2a8) == 0x2a8);

// The clear used by the routines below: size = 0, and the first wchar is
// zeroed only for a heap buffer (capacity 8 or more). The inline case writes
// nothing, as in the original.
void Clear_Name_Wide_String(DialogControlFields* self) {
    self->Name_Size_a8 = 0;
    // The terminator goes to the heap buffer or, below capacity 8, to the
    // inline buffer (fixed in review: the original writes it on both paths).
    if (self->Name_Capacity_b0 >= 8) {
        self->Name_98.Heap_98[0] = L'\0';
    } else {
        self->Name_98.Inline_98[0] = L'\0';
    }
}

// The reset tail of 0x1401e94d0, 0x1401e9540 and 0x1401e9860: clear the name,
// store the dword constant at 0x14084ec78 (-1 in .rdata) and tail-call the
// update routine 0x1401e8520 on the control.
void Reset_Control_And_Update(DialogControlFields* self) {
    Clear_Name_Wide_String(self);
    self->Dword_d8 = 0xffffffffu;
    leaf::Refresh_Label_Text_WH(self);
}

// ---- 0x1401e9860 -----------------------------------------------------------
// Original name unknown. Does nothing when the list pointer at +0xe0 is null;
// otherwise resets the control (see Reset_Control_And_Update).
void Reset_Control_If_Has_List(void* self) {
    auto* control = static_cast<DialogControlFields*>(self);
    if (control->Pending_e0 == nullptr) {
        return;
    }
    Reset_Control_And_Update(control);
}

// ---- 0x1401e94d0 -----------------------------------------------------------
// Original name unknown. When the list pointer at +0xe0 is set and its element
// count ((end - begin) >> 3, low dword) is nonzero, calls 0x1401cdd60 on the
// list with dl = 1, then resets the control. Otherwise does nothing.
void Flush_List_And_Reset_Control(void* self) {
    auto* control = static_cast<DialogControlFields*>(self);
    PendingList* list = control->Pending_e0;
    if (list == nullptr) {
        return;
    }
    const auto count = static_cast<std::int64_t>(list->End_b0 - list->Begin_a8) >> 3;
    if (static_cast<std::uint32_t>(count) == 0) {
        return;
    }
    leaf::Clear_Listbox_Rows_VK(static_cast<void*>(list), true);
    Reset_Control_And_Update(control);
}

// ---- 0x1401e9540 -----------------------------------------------------------
// Original name unknown. When the list pointer at +0xe0 is set, calls
// 0x1401d0c90 on the list with the dword argument and dl = 1. Then, only when
// the argument equals the dword at +0xd8 read before the reset, resets the
// control.
void Dispatch_Value_And_Reset_If_Current(void* self, std::int32_t value) {
    auto* control = static_cast<DialogControlFields*>(self);
    PendingList* list = control->Pending_e0;
    if (list == nullptr) {
        return;
    }
    leaf::Remove_Listbox_Row_VX(static_cast<void*>(list), value, true);
    if (static_cast<std::uint32_t>(value) != control->Dword_d8) {
        return;
    }
    Reset_Control_And_Update(control);
}

// ---- 0x1401ea980 -----------------------------------------------------------
// Original name unknown. If the flag at +0x2a8 is set, clears it and calls
// 0x14025c490 with the global object at 0x140a619f0 and the member at +0x150.
void Release_Member_150_If_Flagged(void* self) {
    engine::ui::Hide_Custom_Image_Background(self);
}

// ---- 0x1401eaa30 -----------------------------------------------------------
// Original name unknown. If the flag at +0x2a8 is clear, calls 0x14025c100 with
// the global object at 0x140a619f0, the member at +0x150 and the name at +0x98,
// then sets the flag.
void Register_Member_150_Once(void* self) {
    engine::ui::Show_Custom_Image_Background(self);
}

}  // namespace
}  // namespace leaf_fm

REIMPL_REPLACE(0x1401e9860, leaf_fm::Reset_Control_If_Has_List);
REIMPL_REPLACE(0x1401e94d0, leaf_fm::Flush_List_And_Reset_Control);
REIMPL_REPLACE(0x1401e9540, leaf_fm::Dispatch_Value_And_Reset_If_Current);
REIMPL_REPLACE(0x1401ea980, leaf_fm::Release_Member_150_If_Flagged);
REIMPL_REPLACE(0x1401eaa30, leaf_fm::Register_Member_150_Once);

namespace engine::ui {
void Reset_Named_Combobox_Selection(void* manager,std::uint32_t id,const void* name) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))
        leaf_fm::Reset_Control_If_Has_List(control);
}
void Clear_Named_Combobox_Items(void* manager,std::uint32_t id,const void* name) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))
        leaf_fm::Flush_List_And_Reset_Control(control);
}
void Remove_Named_Combobox_Item(void* manager,std::uint32_t id,const void* name,std::uint32_t item) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))
        leaf_fm::Dispatch_Value_And_Reset_If_Current(control,std::bit_cast<std::int32_t>(item));
}
}
