#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/ui/targeting_lines.hpp"
#include "game/modes/manager.hpp"
#include "game/text/mutable_text.hpp"
#include "game/net/connection.hpp"
// Leaf group q: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted.
#include <cstddef>
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include <string>

#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include <bit>
#include "game/leaf/leaf_api.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_y/leaf_api_y.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"

namespace {

// The game's allocator (WORKER_GUIDE: operator new 0x140769c58).
constexpr std::uintptr_t kOperatorNew = 0x140769c58;

// ---- 0x1400337b0 ----------------------------------------------------------
// Original name unknown. Owner of a pointer array (+0x88, count +0x90). When
// the flag byte at +0xe4 is set, each non-null element is released through
// 0x140046f10 with flag 1 and cleared, then +0x78 and +0xa0 are zeroed.
struct PointerArrayOwner {
    std::uint8_t Pad0[0x78];
    void* Field_78;
    std::uint8_t Pad80[0x8];
    void** Items_88;
    std::int32_t Count_90;
    std::uint8_t Pad94[0xc];
    void* Field_a0;
    std::uint8_t PadA8[0x3c];
    std::uint8_t Flag_e4;
};
static_assert(offsetof(PointerArrayOwner, Field_78) == 0x78);
static_assert(offsetof(PointerArrayOwner, Items_88) == 0x88);
static_assert(offsetof(PointerArrayOwner, Count_90) == 0x90);
static_assert(offsetof(PointerArrayOwner, Field_a0) == 0xa0);
static_assert(offsetof(PointerArrayOwner, Flag_e4) == 0xe4);

void Release_Pointer_Array_And_Reset(void* self) {
    auto* owner = static_cast<PointerArrayOwner*>(self);
    if (owner->Flag_e4 == 0) {
        return;
    }
    owner->Flag_e4 = 0;
    // The original re-reads the array pointer and the count on every pass,
    // because the release call may change them.
    if (0 < owner->Count_90) {
        std::int32_t index = 0;
        do {
            void* item = owner->Items_88[index];
            if (item != nullptr) {
                leaf::Delete_Line_Holder_PG(item, std::int32_t{1});
                owner->Items_88[index] = nullptr;
            }
            index += 1;
        } while (index < owner->Count_90);
    }
    owner->Field_a0 = nullptr;
    owner->Field_78 = nullptr;
}
REIMPL_REPLACE(0x1400337b0, Release_Pointer_Array_And_Reset);

// ---- 0x1400354d0 ----------------------------------------------------------
// Original name unknown. Releases the object at +0x860 when the global state
// int (0x140b153fc, or the result of virtual slot 0xe0 of the global object at
// 0x140b15418 when that is set) equals 1. Before the release the global
// object's +0x338 pointer is passed to 0x140136ba0.
struct OptionalObjectOwner {
    std::uint8_t Pad0[0x860];
    void* Object_860;
};
static_assert(offsetof(OptionalObjectOwner, Object_860) == 0x860);

struct GlobalManager {
    std::uint8_t Pad0[0x338];
    void* Field_338;
};
static_assert(offsetof(GlobalManager, Field_338) == 0x338);


void Release_Object_860_When_State_One(void* self) {
    auto* owner = static_cast<OptionalObjectOwner*>(self);
    if (owner->Object_860 == nullptr) {
        return;
    }
    std::int32_t state = *engine::modes::Manager_Field<std::int32_t,0x1c>();
    if (*engine::modes::Manager_Field<void*,0x38>() != nullptr) {
        void* manager = *engine::modes::Manager_Field<void*,0x38>();
        void** vtable = *static_cast<void***>(manager);
        auto state_fn = reinterpret_cast<std::int32_t (*)(void*)>(vtable[0xe0 / sizeof(void*)]);
        state = state_fn(manager);
    }
    if (state == 1 && *engine::modes::Manager_Field<void*,0x38>() != nullptr &&
        owner->Object_860 != nullptr) {
        GlobalManager* manager = static_cast<GlobalManager*>(*engine::modes::Manager_Field<void*,0x38>());
        if (manager->Field_338 != nullptr) {
            leaf::Remove_Reference_NT(manager->Field_338, owner->Object_860);  // rdx = +0x860 at 0x140035511
        }
        if (owner->Object_860 != nullptr) {
            void** vtable = *static_cast<void***>(owner->Object_860);
            reinterpret_cast<void (*)(void*)>(vtable[1])(owner->Object_860);
            owner->Object_860 = nullptr;
        }
    }
}
REIMPL_REPLACE(0x1400354d0, Release_Object_860_When_State_One);

// ---- 0x140048560 ----------------------------------------------------------
// Original name unknown. Destroys a range of object pointers: for each non-null
// pointer in [first, last) the virtual slot 1 (deleting-style, no flags) is
// called. The first argument (rcx) is not used.
void Release_Pointer_Range(void* /*unused*/, void** first, void** last) {
    for (void** it = first; it != last; ++it) {
        if (*it != nullptr) {
            void** vtable = *static_cast<void***>(*it);
            reinterpret_cast<void (*)(void*)>(vtable[1])(*it);
        }
    }
}
REIMPL_REPLACE(0x140048560, Release_Pointer_Range);

// ---- 0x14013cf40 ----------------------------------------------------------
// Original name unknown. Packs three floats in [0, 1] (scaled by 255, truncated
// to int) into an ARGB value with alpha 0xff and stores it through 0x140178470
// (a plain setter of a global DWORD). Red is not masked before the shift, as in
// the original.
void Store_Packed_Rgb_Color(const float* rgb) {
    constexpr float kScale = 255.0f;  // .rdata constant at 0x1408054e8
    const std::uint32_t green = static_cast<std::uint32_t>(static_cast<std::int32_t>(rgb[1] * kScale)) & 0xffu;
    const std::uint32_t red = static_cast<std::uint32_t>(static_cast<std::int32_t>(rgb[0] * kScale));
    const std::uint32_t blue = static_cast<std::uint32_t>(static_cast<std::int32_t>(rgb[2] * kScale)) & 0xffu;
    const std::uint32_t rg = (green | (red << 8)) << 8;
    leaf::Set_Render_Global_RW(rg | blue | 0xff000000u);
}
REIMPL_REPLACE(0x14013cf40, Store_Packed_Rgb_Color);

// ---- 0x14013d060 and 0x14013d180 -----------------------------------------
// Original names unknown. Allocate a 0x68-byte (resp. 0x60-byte) object,
// construct it through 0x140197f80 (resp. 0x140198890) and initialize it
// through 0x1401981b0 (resp. 0x140198aa0) with the two int arguments and a
// type code of 0x15 (resp. 0x4b). The initializer is called even when the
// allocation failed (with a null object), as the original does.




// ---- 0x14013e0f0 ----------------------------------------------------------
// Original name unknown. Allocates and constructs a 0x60-byte object (0x14018b120),
// keeps it when 0x14018b4d0(object, arg) succeeds, and otherwise destroys it
// through virtual slots 0 and 1 and returns null.


// ---- 0x140173400 ----------------------------------------------------------
// Original name unknown. Returns the address of one of four fields of the
// object by index (0 -> +0x2d0, 1 -> +0x2a8, 2 -> +0x2bc, 4 -> +0x2e4), or null
// for every other index.
struct SlotOwner {
    std::uint8_t Pad0[0x2a8];
    std::uint8_t Slot_2a8;
    std::uint8_t Pad2a9[0x13];
    std::uint8_t Slot_2bc;
    std::uint8_t Pad2bd[0x13];
    std::uint8_t Slot_2d0;
    std::uint8_t Pad2d1[0x13];
    std::uint8_t Slot_2e4;
};
static_assert(offsetof(SlotOwner, Slot_2a8) == 0x2a8);
static_assert(offsetof(SlotOwner, Slot_2bc) == 0x2bc);
static_assert(offsetof(SlotOwner, Slot_2d0) == 0x2d0);
static_assert(offsetof(SlotOwner, Slot_2e4) == 0x2e4);


// ---- 0x140185d30 ----------------------------------------------------------
// Constructor body of alD3dTexture (texture.hpp): sets the two vtables (primary
// at +0 and the MultiLinkedListMember vtable at +0x10), zeroes the count and
// the other fields, and gives the name "unnamed" in the inline buffer of the
// std::string at +0x20 (length 7, capacity 0xf). Returns the object.
struct TextureLayout {
    void* VTable_0;
    std::int32_t Count_8;
    std::uint8_t Pad_c[4];
    void* VTable_10;
    void* Field_18;
    std::uint8_t Name_20[0x10];
    std::uint64_t NameSize_30;
    std::uint64_t NameCapacity_38;
    void* Field_40;
    std::uint8_t Label_48[0x10];
    std::uint64_t LabelSize_58;
    std::uint64_t LabelCapacity_60;
    std::uint8_t Flag_68;
    std::uint8_t Pad69[7];
    void* Field_70;
};
static_assert(offsetof(TextureLayout, VTable_10) == 0x10);
static_assert(offsetof(TextureLayout, Name_20) == 0x20);
static_assert(offsetof(TextureLayout, NameSize_30) == 0x30);
static_assert(offsetof(TextureLayout, NameCapacity_38) == 0x38);
static_assert(offsetof(TextureLayout, Label_48) == 0x48);
static_assert(offsetof(TextureLayout, LabelSize_58) == 0x58);
static_assert(offsetof(TextureLayout, LabelCapacity_60) == 0x60);
static_assert(offsetof(TextureLayout, Flag_68) == 0x68);
static_assert(offsetof(TextureLayout, Field_70) == 0x70);
static_assert(sizeof(TextureLayout) == 0x78);

void* alD3dTexture_Init_Unnamed(void* self) {
    auto* texture = static_cast<TextureLayout*>(self);
    reimpl::use_original_vtable(texture, 0x14081b060);
    texture->Count_8 = 0;
    reimpl::use_original_vtable(&texture->VTable_10, 0x14081b0b8);
    texture->Field_18 = nullptr;
    std::memset(texture->Name_20, 0, 8);
    std::memcpy(texture->Name_20, "unnamed", 7);
    texture->NameSize_30 = 7;
    texture->NameCapacity_38 = 0xf;
    texture->Name_20[7] = 0;
    texture->Field_40 = nullptr;
    std::memset(texture->Label_48, 0, 8);
    texture->LabelSize_58 = 0;
    texture->LabelCapacity_60 = 0xf;
    texture->Flag_68 = 1;
    texture->Field_70 = nullptr;
    return texture;
}
REIMPL_REPLACE(0x140185d30, alD3dTexture_Init_Unnamed);

// Shared CRT scanner is owned by foundation/scanning.cpp.

// ---- shared list lookup (0x1401c2aa0, 0x1401c2d10, 0x1401c4270, 0x1401c46d0,
// 0x1401c91b0) --------------------------------------------------------------
// Owner with an intrusive list of entries: the sentinel node is at +0x90 and
// the owner counts as populated when +0x98 is nonzero. Each node holds its
// entry at +0x10. An entry is usable when its flag byte at +0xe0 is zero and its
// id (int at +0) matches the key.
struct ListNode {
    ListNode* Next_0;
    ListNode* Prev_8;
    void* Entry_10;
};
static_assert(offsetof(ListNode, Entry_10) == 0x10);

struct EntryListOwner {
    std::uint8_t Pad0[0x90];
    ListNode* Head_90;
    std::uint64_t Count_98;
};
static_assert(offsetof(EntryListOwner, Head_90) == 0x90);
static_assert(offsetof(EntryListOwner, Count_98) == 0x98);

struct ListEntry {
    std::int32_t Id_0;
    std::uint8_t Pad4[0xdc];
    std::uint8_t Flag_e0;
};
static_assert(offsetof(ListEntry, Flag_e0) == 0xe0);

// Object returned by leaf::Find_Entry_By_Name (0x1401e1ef0) for a matched entry.
struct FoundObject {
    std::uint8_t Pad0[0x78];
    std::uint8_t Byte_78;
    std::uint8_t Pad79[0x90 - 0x79];
    std::uint8_t Value_90;
    std::uint8_t Mark_91;
    std::uint8_t Pad92[0xa0 - 0x92];
    float Float_a0;
};
static_assert(offsetof(FoundObject, Byte_78) == 0x78);
static_assert(offsetof(FoundObject, Value_90) == 0x90);
static_assert(offsetof(FoundObject, Mark_91) == 0x91);
static_assert(offsetof(FoundObject, Float_a0) == 0xa0);

// First unflagged entry with the given id in list order, or null.
ListEntry* Find_Unflagged_Entry_By_Id(void* self, std::int32_t id) {
    auto* owner = static_cast<EntryListOwner*>(self);
    if (owner->Count_98 == 0) {
        return nullptr;
    }
    ListNode* head = owner->Head_90;
    for (ListNode* node = head->Next_0; node != head; node = node->Next_0) {
        auto* entry = static_cast<ListEntry*>(node->Entry_10);
        if (entry->Flag_e0 == 0 && entry->Id_0 == id) {
            return entry;
        }
    }
    return nullptr;
}

// Original name unknown. Looks up the entry by id and key, then returns the
// byte at +0x90 of the found object and sets that byte and the byte at +0x91
// to 1. Returns 0 when nothing is found.
std::uint32_t Take_Value_90_And_Mark(void* self, std::int32_t id, const std::string* key) {
    ListEntry* entry = Find_Unflagged_Entry_By_Id(self, id);
    if (entry == nullptr) {
        return 0;
    }
    auto* found = static_cast<FoundObject*>(leaf::Find_Entry_By_Name(entry, key));
    std::uint32_t value = 0;
    if (found != nullptr) {
        value = found->Value_90;
        found->Value_90 = 1;
        found->Mark_91 = 1;
    }
    return value;
}
REIMPL_REPLACE(0x1401c2aa0, Take_Value_90_And_Mark);

// Original name unknown. Returns the byte at +0x78 of the found object, or 0.
std::uint32_t Read_Byte_78_By_Id(void* self, std::int32_t id, const std::string* key) {
    ListEntry* entry = Find_Unflagged_Entry_By_Id(self, id);
    if (entry == nullptr) {
        return 0;
    }
    auto* found = static_cast<FoundObject*>(leaf::Find_Entry_By_Name(entry, key));
    if (found == nullptr) {
        return 0;
    }
    return found->Byte_78;
}
REIMPL_REPLACE(0x1401c2d10, Read_Byte_78_By_Id);

// Original name unknown. Returns the value that 0x1401ce8c0 (a getter of the
// dword at +0x198) yields for the found object, or 0 when nothing is found.
std::uint32_t Get_Dword_198_By_Id(void* self, std::int32_t id, const std::string* key) {
    ListEntry* entry = Find_Unflagged_Entry_By_Id(self, id);
    if (entry == nullptr) {
        return 0;
    }
    void* found = leaf::Find_Entry_By_Name(entry, key);
    if (found == nullptr) {
        return 0;
    }
    return static_cast<std::uint32_t>(tiny::Get_Dword_Field<0x198>(found));
}
REIMPL_REPLACE(0x1401c4270, Get_Dword_198_By_Id);

// Original name unknown. Finds the entry by id and key, then forwards the
// object, the 32-bit value and the flag byte to 0x1401d0c90.
void Forward_Value_And_Flag_To_Found(void* self, std::int32_t id, const std::string* key,
                                     std::uint32_t value, std::uint8_t flag) {
    ListEntry* entry = Find_Unflagged_Entry_By_Id(self, id);
    if (entry == nullptr) {
        return;
    }
    void* found = leaf::Find_Entry_By_Name(entry, key);
    if (found == nullptr) {
        return;
    }
    leaf::Remove_Listbox_Row_VX(found, value, flag);
}
REIMPL_REPLACE(0x1401c46d0, Forward_Value_And_Flag_To_Found);

// Original name unknown. Finds the entry by id and key and stores the float at
// +0xa0 of the found object.
void Set_Float_A0_By_Id(void* self, std::int32_t id, const std::string* key, float value) {
    ListEntry* entry = Find_Unflagged_Entry_By_Id(self, id);
    if (entry == nullptr) {
        return;
    }
    auto* found = static_cast<FoundObject*>(leaf::Find_Entry_By_Name(entry, key));
    if (found == nullptr) {
        return;
    }
    found->Float_a0 = value;
}
REIMPL_REPLACE(0x1401c91b0, Set_Float_A0_By_Id);

// ---- 0x1401d22e0 ----------------------------------------------------------
// Original name unknown. Clears *out, then (unless the gate flag at +0x18 is set
// and 0x1401d2210 returns a negative value) calls the global function pointer
// at 0x140a13618 with the context at +0x20, the two 32-bit values and out.
struct HookOwner {
    std::uint8_t Pad0[0x18];
    std::uint8_t Gate_18;
    std::uint8_t Pad19[7];
    void* Context_20;
};
static_assert(offsetof(HookOwner, Gate_18) == 0x18);
static_assert(offsetof(HookOwner, Context_20) == 0x20);

using GlobalHookFn = void (*)(void* context, std::uint32_t a, std::uint32_t b, std::uint32_t* out);

void Forward_To_Global_Hook(void* self, std::uint32_t a, std::uint32_t b, std::uint32_t* out) {
    engine::text::Position(self,a,b,out);
}

// ---- 0x1401f9a60 ----------------------------------------------------------
// Original name unknown. Calls 0x1401fabc0(flag, key, id); on success sets the
// byte at *flag to 1 and returns true.


// ---- 0x14020a020 ----------------------------------------------------------
// Original name unknown. A tagged value: type 4 at +0 with a payload pointer at
// +0x20. With a null record the payload is passed to 0x14023cb40. Otherwise the
// payload is passed to 0x14023cc10 and the result is checked against the record
// through 0x1402074d0 before 0x14023cb40 is applied to the payload.
struct TaggedValue {
    std::int32_t Tag_0;
    std::uint8_t Pad4[0x1c];
    void* Payload_20;
};
static_assert(offsetof(TaggedValue, Payload_20) == 0x20);


// Entry implemented by game/net/connection.cpp.

}  // namespace

namespace leaf {
void Store_Packed_Rgb_Color_Components(const float* rgb) {
    Store_Packed_Rgb_Color(rgb);
}
} // namespace leaf

namespace leaf {
void Release_Object_860_When_State_One(void* self) { ::Release_Object_860_When_State_One(self); }
}
namespace leaf { void* alD3dTexture_Init_Unnamed_Entry(void* self) { return ::alD3dTexture_Init_Unnamed(self); } }  // 0x140185d30


namespace leaf { void Forward_To_Global_Hook_KW_Entry(void* self, std::uint32_t a, std::uint32_t b, std::uint32_t* out) { Forward_To_Global_Hook(self, a, b, out); } }  // 0x1401d22e0

namespace engine::ui {void Clear_Targeting_HUD_Lines(void* self){::Release_Pointer_Array_And_Reset(self);}}

namespace leaf {
std::uint32_t Take_Value_90_And_Mark_Q(void* self,std::int32_t id,const void* key){return ::Take_Value_90_And_Mark(self,id,static_cast<const std::string*>(key));}
}

namespace engine::ui {
std::uint32_t Named_Listbox_Row_Count(void* manager,std::uint32_t id,const void* name) {
    return ::Get_Dword_198_By_Id(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name));
}
std::int32_t Named_Listbox_Row_Count_Signed(void* manager,std::uint32_t id,const void* name) {
    return std::bit_cast<std::int32_t>(Named_Listbox_Row_Count(manager,id,name));
}
void Remove_Named_Listbox_Row(void* manager,std::uint32_t id,const void* name,std::uint32_t row,std::uint8_t refresh) {
    ::Forward_Value_And_Flag_To_Found(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name),row,refresh);
}
}

namespace engine::ui {
void Set_Named_Slider_Steps(void* manager,std::uint32_t id,const void* name,float steps) {
    ::Set_Float_A0_By_Id(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name),steps);
}
}

namespace engine::ui {
static_assert(sizeof(bool)==sizeof(std::uint8_t));
std::uint32_t Named_Control_Active_Value(void* manager,std::uint32_t id,const void* name) {
    return ::Read_Byte_78_By_Id(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name));
}
std::uint8_t Named_Control_Active_Byte(void* manager,std::uint32_t id,const void* name) {
    return static_cast<std::uint8_t>(Named_Control_Active_Value(manager,id,name));
}
bool Named_Control_Active_Bool(void* manager,std::uint32_t id,const void* name) {
    return std::bit_cast<bool>(static_cast<std::uint8_t>(Named_Control_Active_Value(manager,id,name)));
}
}
