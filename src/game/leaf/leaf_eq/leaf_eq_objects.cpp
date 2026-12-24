#include "game/ai/scoring_manager.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/foundation/memory.hpp"
#include "game/text/font_manager.hpp"
// Leaf group eq: small object routines. Original names are unknown for all of
// them; the names describe what each routine does.

#include "core/hook.hpp"
#include <windows.h>
#include <commctrl.h>
#pragma comment(lib,"comctl32.lib")

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"

// Recovered logger at 0x14027d370 (leaf_f_objects.cpp): a mask, then printf-style
// arguments. Only the mask is tested against the global bit set.
namespace leaf_f {
void Log_Masked_Formatted(std::uint32_t mask, const char* format, ...);
}  // namespace leaf_f

namespace leaf_eq {
namespace {

// Owner with a pointer at +0x10 that is released through 0x140260f10 (a
// global at 0x140b0a130 is passed as its first argument).
struct OwnedPointerOwner {
    std::uint8_t Unknown00[0x10];
    void* Pointer10;
};
static_assert(offsetof(OwnedPointerOwner, Pointer10) == 0x10);

// Float fields and two owner pointers used by Get_Float_Field_By_Key.
struct FloatKeyOwner {
    std::uint8_t Unknown00[0x80];
    float Float80;
    float Float84;
    std::uint8_t Unknown88[0x8];
    void* Pointer90;
    std::uint8_t Unknown98[0x18];
    void* PointerB0;
};
static_assert(offsetof(FloatKeyOwner, Float80) == 0x80);
static_assert(offsetof(FloatKeyOwner, Float84) == 0x84);
static_assert(offsetof(FloatKeyOwner, Pointer90) == 0x90);
static_assert(offsetof(FloatKeyOwner, PointerB0) == 0xb0);

// Owner of a map keyed by a 32-bit integer. The map object is the field at +8
// (its first qword is the head pointer that the 0x1402dc560 lookup reads),
// and the element count sits at +0x10.
struct IntKeyMapOwner {
    std::uint8_t Unknown00[0x8];
    void* MapHead08;
    std::size_t Count10;
};
static_assert(offsetof(IntKeyMapOwner, MapHead08) == 0x8);
static_assert(offsetof(IntKeyMapOwner, Count10) == 0x10);

// List of entries (same layout as leaf_ef's entry list). The list holder at +8
// holds the first node in its first qword; the count at +0x10 is re-read after
// every removal. Each node's object at +0x28 is 0x380 bytes.
struct EntryListNode {
    std::uint8_t Unknown00[0x28];
    void* Value28;
};
static_assert(offsetof(EntryListNode, Value28) == 0x28);

struct EntryListHead {
    EntryListNode* FirstNode00;
};
static_assert(offsetof(EntryListHead, FirstNode00) == 0x0);

struct EntryListOwner {
    std::uint8_t Flag00;  // 1 while the list is live; Clear_Entry_List only acts then
    std::uint8_t Unknown01[0x7];
    EntryListHead* ListHead08;
    std::size_t Count10;
};
static_assert(offsetof(EntryListOwner, Flag00) == 0x0);
static_assert(offsetof(EntryListOwner, ListHead08) == 0x8);
static_assert(offsetof(EntryListOwner, Count10) == 0x10);

// Scoring manager object: a child object pointer at +0x10. The child has a
// std::string at +0x68 (MSVC layout: buffer or pointer at +0, size at +0x10,
// capacity at +0x18 of the string).
struct ScoringChild {
    std::uint8_t Unknown00[0x68];
    std::uint8_t Name68[0x10];  // buffer, or pointer to the heap text when capacity > 15
    std::size_t Size78;
    std::size_t Capacity80;
};
static_assert(offsetof(ScoringChild, Name68) == 0x68);
static_assert(offsetof(ScoringChild, Size78) == 0x78);
static_assert(offsetof(ScoringChild, Capacity80) == 0x80);

struct ScoringManager {
    std::uint8_t Unknown00[0x10];
    ScoringChild* Child10;
};
static_assert(offsetof(ScoringManager, Child10) == 0x10);

// Clears the pointer at +0x10 after 0x140476440 has run (that helper walks
// the pointer vector at +0x58 and is not recovered). The object is released
// through 0x140260f10 with the global at 0x140b0a130 as its first argument.
// Both calls are made in the original's order and the pointer is then zeroed.
void Release_Owned_Pointer_10(void* self_void) {
    auto* self = static_cast<OwnedPointerOwner*>(self_void);
    leaf::Clear_Diagnostics_Nodes_OD(self_void);
    if (self->Pointer10 != nullptr) {
        leaf::Release_Cached_Raster_QJ(engine::text::Font_Manager(), self->Pointer10);
        self->Pointer10 = nullptr;
    }
}

// Destroys every entry of a live list (flag at +0 is 1): each node's 0x380-byte
// object at +0x28 goes through 0x1404ae7a0 and a sized delete, the node comes
// off through 0x140069ba0 and is freed as 0x30 bytes, and the list keeps going
// while the count at +0x10 is nonzero. Finally 0x140479810 runs (it clears the
// flag). Nothing happens when the flag is not 1. Original name unknown.
void Clear_Entry_List(void* self_void) {
    auto* self = static_cast<EntryListOwner*>(self_void);
    if (self->Flag00 != 1) {
        return;
    }
    while (self->Count10 != 0) {
        EntryListNode* node = self->ListHead08->FirstNode00;
        void* value = node->Value28;
        if (value != nullptr) {
            leaf::Destroy_Planner_Members_OH(value);
            foundation::Deallocate_Sized(value, 0x380);
        }
        void* removed = static_cast<void*>(leaf::Extract_Tree_Node_LH(static_cast<void*>(&self->ListHead08),
                                            static_cast<void*>(node)));
        foundation::Deallocate_Sized(removed, 0x30);
    }
    leaf::Clear_Name_And_Two_Maps_B_Entry(self_void);
}

// Looks up a 32-bit key in the map at +8 and returns the qword stored at the
// node the lookup gives back (the original reads it without an end check).
// Returns 0 when the map is empty. The key is passed to the lookup by address,
// as the original stores it in its home slot. Original name unknown.
std::uint64_t Find_Value_By_Int_Key(void* self_void, std::uint32_t key) {
    auto* self = static_cast<IntKeyMapOwner*>(self_void);
    if (self->Count10 == 0) {
        return 0;
    }
    std::uint32_t local_key = key;
    void* found = static_cast<void*>(leaf::Tree_Qword_Value_TB(static_cast<void*>(&self->MapHead08),
                                      reinterpret_cast<const std::uint32_t*>(&local_key)));
    return *static_cast<std::uint64_t*>(found);
}

// Returns the float stored for a pointer key: +0x80 when the key equals the
// pointer at +0x90, +0x84 when it equals the pointer at +0xb0, and 0.0f
// otherwise (a null key always gives 0.0f). Original name unknown.
float Get_Float_Field_By_Key(void* self_void, void* key) {
    auto* self = static_cast<FloatKeyOwner*>(self_void);
    if (key != nullptr) {
        if (key == self->Pointer90) {
            return self->Float80;
        }
        if (key == self->PointerB0) {
            return self->Float84;
        }
    }
    return 0.0f;
}

// TheGameScoringManagerClass::Get_CRC (the name comes from the debug text the
// original prints). With no child object it returns the caller's fallback.
// Otherwise it takes the child's CRC through 0x140243630 (seeded with the
// untouched fallback in edx), prints it with the
// child's name through 0x14027d370 (channel 8) and returns the CRC.
std::uint32_t Get_CRC(void* self_void, std::uint32_t fallback) {
    auto* self = static_cast<ScoringManager*>(self_void);
    ScoringChild* child = self->Child10;
    if (child == nullptr) {
        return fallback;
    }
    std::uint32_t crc = static_cast<std::uint32_t>(leaf::Lua_State_Checksum_RX(static_cast<void*>(child), fallback));
    // Name text: heap pointer (stored at +0x68) when the capacity exceeds 15,
    // otherwise the inline buffer at +0x68.
    const char* name = (child->Capacity80 > 0xf)
                           ? *reinterpret_cast<const char* const*>(child->Name68)
                           : reinterpret_cast<const char*>(child->Name68);
    leaf_f::Log_Masked_Formatted(8, "TheGameScoringManagerClass::Get_CRC -- %s, CRC: 0x%8.8X\n", name, crc);
    return crc;
}

// Window pair and common-controls setup (original name unknown). When both
// pointers are given it stores them at +0x10 and +0x18, sets the flag at +0x38,
// and returns whether InitCommonControlsEx succeeded. A null pointer returns
// false without storing anything.
struct InitCommonControlsLayout {
    std::uint32_t dwSize;
    std::uint32_t dwICC;
};

struct WindowPairOwner {
    std::uint8_t Unknown00[0x10];
    void* Pointer10;
    void* Pointer18;
    std::uint8_t Unknown20[0x18];
    std::uint8_t Flag38;
};
static_assert(offsetof(WindowPairOwner, Pointer10) == 0x10);
static_assert(offsetof(WindowPairOwner, Pointer18) == 0x18);
static_assert(offsetof(WindowPairOwner, Flag38) == 0x38);

bool Set_Pointer_Pair_And_Init_Controls(void* self_void, void* first, void* second) {
    auto* self = static_cast<WindowPairOwner*>(self_void);
    if (first != nullptr && second != nullptr) {
        using Init_Fn = std::int32_t (*)(const InitCommonControlsLayout*);
        InitCommonControlsLayout icc{8, 2};  // dwSize 8 and dwICC 2, as the original stores them
        std::int32_t result = InitCommonControlsEx(reinterpret_cast<const INITCOMMONCONTROLSEX*>(&icc));
        self->Pointer10 = first;
        self->Pointer18 = second;
        self->Flag38 = 1;
        return result == 1;
    }
    return false;
}

}  // namespace
}  // namespace leaf_eq

REIMPL_REPLACE(0x140476820, leaf_eq::Release_Owned_Pointer_10);
REIMPL_REPLACE(0x14047add0, leaf_eq::Clear_Entry_List);
REIMPL_REPLACE(0x1404792f0, leaf_eq::Find_Value_By_Int_Key);
REIMPL_REPLACE(0x140480ed0, leaf_eq::Get_Float_Field_By_Key);
REIMPL_REPLACE(0x140485700, leaf_eq::Get_CRC);
REIMPL_REPLACE(0x14047fd10, leaf_eq::Set_Pointer_Pair_And_Init_Controls);

namespace leaf_eq {bool Initialize_Debug_Controls(void* p,void* instance,void* window){return Set_Pointer_Pair_And_Init_Controls(p,instance,window);}}

namespace leaf_eq {void Release_Diagnostics_Font(void* p){Release_Owned_Pointer_10(p);}}

namespace engine::resources {
void Clear_Ready_Campaign_Database(Campaign_Database& self) { leaf_eq::Clear_Entry_List(&self); }
}

namespace engine::ai { std::uint32_t Scoring_Checksum(void* self,std::uint32_t seed) { return leaf_eq::Get_CRC(self,seed); } }
